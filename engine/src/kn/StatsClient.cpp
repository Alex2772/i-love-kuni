#include "StatsClient.h"
#include "Lang.h"
#include "Paths.h"
#include "StatsNet.h"

#include <AUI/Common/ATimer.h>
#include <AUI/Logging/ALogger.h>
#include <AUI/Thread/AThread.h>

#include <algorithm>
#include <cctype>
#include <chrono>

namespace kn {

namespace {
using namespace std::chrono_literals;
constexpr auto LOG_TAG = "Stats";

/// Between two sessions of the outbox: the server lets an address post 10 a minute (docs/ANALYTICS.md), a backlog must
/// not run into that limit and get refused.
constexpr auto DRAIN_GAP = 10s;

int64_t unixNow() {
    return std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count();
}

/// A uuid and nothing else: it names a file of the outbox.
bool safeId(const AString& id) {
    return !id.empty() && id.size() <= 64 &&
           std::ranges::all_of(id, [](char c) { return std::isxdigit(uint8_t(c)) || c == '-'; });
}

/// Writes, logs a failure instead of throwing: the statistics never break the game.
void write(const APath& file, const AString& text) {
    try {
        file.parent().makeDirs();
        writeTextFile(file, text);
    } catch (const AException& e) {
        ALogger::warn(LOG_TAG) << "can't write " << file << ": " << e;
    }
}

AOptional<AString> read(const APath& file) {
    try {
        if (file.isRegularFileExists()) return readTextFile(file);
    } catch (const AException& e) {
        ALogger::warn(LOG_TAG) << "can't read " << file << ": " << e;
    }
    return std::nullopt;
}

AOptional<stats::Session> readSession(const APath& file) {
    if (auto text = read(file)) return stats::sessionFromJson(*text);
    return std::nullopt;
}

void remove(const APath& file) {
    try {
        if (file.isRegularFileExists()) file.removeFile();
    } catch (const AException& e) {
        ALogger::warn(LOG_TAG) << "can't remove " << file << ": " << e;
    }
}
}   // namespace

StatsClient::StatsClient(Config config) : mConfig(std::move(config)) {}

void StatsClient::newSession(Clock::time_point now) {
    mLog.start(stats::uuid4(), unixNow(), now);
    mLastSession = mLog.session();
    mAnswer = Answer::NONE;
}

void StatsClient::continueSession(const AString& sessionId, AString chapter, Clock::time_point now) {
    enter(sessionId, now);
    mLog.add(stats::LoadEvent { .chapter = std::move(chapter) }, now);
}

void StatsClient::enter(const AString& sessionId, Clock::time_point now) {
    if (!mLog.live() || mLog.session()->sessionId != sessionId) resume(sessionId, now);
}

void StatsClient::resume(const AString& sessionId, Clock::time_point now) {
    if (!safeId(sessionId)) {
        newSession(now);   // a save of a version without the statistics: the playthrough gets its id now
        return;
    }
    // over an ending too: a load of an earlier save goes on with the same playthrough
    if (auto stored = readSession(sessionFile(sessionId)); stored && stored->sessionId == sessionId) {
        mLog.resume(std::move(*stored), now);
    } else {
        mLog.start(sessionId, unixNow(), now);   // its file is gone: what comes from here on
    }
    mLastSession = mLog.session();
    mAnswer = Answer::NONE;
}

AOptional<AString> StatsClient::sessionId() const {
    if (!mLog.live()) return std::nullopt;
    return mLog.session()->sessionId;
}

void StatsClient::reconstructChoices(const AVector<stats::ChoiceEvent>& choices, Clock::time_point now) {
    if (!mLog.live()) return;
    // the dedup rule (docs/ANALYTICS.md): only into a session that has no choice event yet; a save already played in a
    // stats session still carries its own, and must not be doubled
    const bool hasChoices = std::ranges::any_of(mLog.session()->events, [](const stats::Event& e) {
        return std::holds_alternative<stats::ChoiceEvent>(e.data);
    });
    if (hasChoices) return;
    for (const auto& c : choices) mLog.add(c, now);
    mLastSession = mLog.session();
}

void StatsClient::store() const {
    const auto& session = mLog.session();
    if (!session || !safeId(session->sessionId)) return;
    write(sessionFile(session->sessionId), stats::toLocalJson(*session));
    if (mLog.live()) write(liveFile(), session->sessionId);
}

AOptional<stats::Unlocks> StatsClient::unlockSnapshot(bool includeUnlocks) const {
    if (!includeUnlocks || !mConfig.unlockSnapshot) return std::nullopt;
    return mConfig.unlockSnapshot();
}

AString StatsClient::body(const stats::Session& session, bool includeUnlocks) const {
    return stats::toJson(session, {
        .installId = mConfig.installId,
        .build = mConfig.build,
        .platform = AString(stats::platform()),
        .lang = AString(toString(lang())),
        .sentAt = unixNow(),
        .unlocks = unlockSnapshot(includeUnlocks),
    });
}

void StatsClient::send(std::function<void()> onAnswer, bool includeUnlocks) {
    const auto& session = mLog.session() ? mLog.session() : mLastSession;
    if (!session || !safeId(session->sessionId)) return;
    mLastSession = session;
    AString text = body(*session, includeUnlocks);
    write(outbox().file(session->sessionId + ".json"), text);
    persistSaves();
    mAnswer = Answer::WAITING;
    post(session->sessionId, std::move(text), [this, onAnswer = std::move(onAnswer)](const stats::Answer& answer) {
        mAnswer = answer && stats::parseResponse(*answer) ? Answer::GOT : Answer::FAILED;
        if (onAnswer) onAnswer();
    });
}

void StatsClient::post(AString sessionId, AString text, std::function<void(const stats::Answer&)> onAnswer) {
    if (!mConfig.url) {
        onAnswer(std::nullopt);
        return;
    }
    const std::weak_ptr<StatsClient> weak = weak_from_this();
    // the answer comes on the network's thread: everything else of the client lives on the main one
    mAsync << netPost(*mConfig.url, std::move(text)).onValue([weak, sessionId, onAnswer = std::move(onAnswer)](const stats::Answer& answer) {
        auto board = answer ? stats::parseResponse(*answer) : std::nullopt;
        // the files are touched here, off the main thread: the client may be gone, the folder is not
        if (const auto self = weak.lock(); self && answer) {
            remove(self->outbox().file(sessionId + ".json"));
            if (board) {
                board->receivedAt = unixNow();
                write(self->cacheFile(), stats::withReceivedAt(*answer, board->receivedAt));
            }
            persistSaves();
        }
        AThread::main()->enqueue([weak, onAnswer, answer, board = std::move(board)] {
            const auto self = weak.lock();
            if (!self) return;
            if (board) self->mResponse = board;
            onAnswer(answer);
            if (board && self->mConfig.onBoard) self->mConfig.onBoard();
        });
    });
}

AFuture<stats::Answer> StatsClient::netPost(const AString& url, AString body) const {
    if (mConfig.poster) return mConfig.poster(url, std::move(body));
    return stats::post(url, std::move(body));
}

void StatsClient::checkin(bool includeUnlocks) {
    if (!mConfig.url || mConfig.installId.empty() || std::exchange(mCheckedIn, true)) return;
    const std::weak_ptr<StatsClient> weak = weak_from_this();
    mAsync << netPost(stats::checkinUrl(*mConfig.url), stats::checkinBody(mConfig.installId, unixNow(), unlockSnapshot(includeUnlocks)))
                  .onValue([weak](const stats::Answer& answer) {
                      // `contribute_first`, a refusal, the network: no board, nothing to say
                      auto board = answer ? stats::parseResponse(*answer) : std::nullopt;
                      const auto self = weak.lock();
                      if (!board || !self) return;
                      board->receivedAt = unixNow();
                      write(self->cacheFile(), stats::withReceivedAt(*answer, board->receivedAt));
                      persistSaves();
                      AThread::main()->enqueue([weak, board = std::move(*board)] {
                          const auto self = weak.lock();
                          if (!self) return;
                          self->mResponse = board;
                          if (self->mConfig.onBoard) self->mConfig.onBoard();
                      });
                  });
}

void StatsClient::flush() {
    if (!mConfig.url || !mDrain.empty() || !outbox().isDirectoryExists()) return;
    try {
        for (const auto& file : outbox().listDir()) {
            if (AString id = file.filenameWithoutExtension(); safeId(id)) mDrain << std::move(id);
        }
    } catch (const AException& e) {
        ALogger::warn(LOG_TAG) << "can't read the outbox: " << e;
    }
    drainNext();
}

void StatsClient::drainNext() {
    while (!mDrain.empty()) {
        const AString id = std::exchange(mDrain.front(), {});
        mDrain.erase(mDrain.begin());
        auto text = read(outbox().file(id + ".json"));
        if (!text) continue;   // gone with an answer to send() meanwhile
        post(id, std::move(*text), [this](const stats::Answer& answer) {
            if (!answer) {
                // 429, the network, the server down: everything stays queued for the next launch
                mDrain.clear();
                return;
            }
            const std::weak_ptr<StatsClient> weak = weak_from_this();
            ATimer::scheduler().enqueue(DRAIN_GAP, [weak] {
                AThread::main()->enqueue([weak] {
                    if (const auto self = weak.lock()) self->drainNext();
                });
            });
        });
        return;
    }
}

void StatsClient::dropOutbox() {
    mDrain.clear();
    try {
        if (outbox().isDirectoryExists()) outbox().removeFileRecursive();
        persistSaves();
    } catch (const AException& e) {
        ALogger::warn(LOG_TAG) << "can't drop the outbox: " << e;
    }
}

void StatsClient::queueLeftover() {
    const auto id = read(liveFile());
    remove(liveFile());
    if (!id || !safeId(*id)) return;
    auto stored = readSession(sessionFile(*id));
    if (!stored || stored->events.empty() || stored->sessionId != *id) return;
    write(outbox().file(*id + ".json"), body(*stored, true));
}

void StatsClient::prune(const std::set<AString>& kept) {
    if (!sessions().isDirectoryExists()) return;
    try {
        for (const auto& file : sessions().listDir()) {
            if (!kept.contains(file.filenameWithoutExtension())) remove(file);
        }
    } catch (const AException& e) {
        ALogger::warn(LOG_TAG) << "can't prune the sessions: " << e;
    }
}

AOptional<stats::Response> StatsClient::response() const {
    if (mResponse) return mResponse;
    if (auto text = read(cacheFile())) return stats::parseResponse(*text);
    return std::nullopt;
}

void StatsClient::close() {
    if (mLog.session()) mLastSession = mLog.session();
    mLog.stop();
    remove(liveFile());
}

}   // namespace kn
