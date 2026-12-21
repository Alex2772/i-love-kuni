#pragma once

/**
 * @file
 * @brief The play statistics of this machine (docs/ANALYTICS.md): the session being played, its file, the queue of the
 * sessions to send, the sending and the last answer of the server.
 * @details A session is a playthrough: from a new game on, over any number of launches, loads and endings. Its id is in
 * every save of it (SaveSlot::session), so loading a save goes on with that playthrough.
 * Files, all in `dir` (saveDir()/stats):
 * - `sessions/<session_id>.json`: the log of a playthrough (stats::toLocalJson), as long as a save refers to it (prune);
 * - `live`: the id of the session being played; it stays only if the game was not left properly (a crash, a closed tab,
 *   a killed process), and the next launch queues that session (queueLeftover);
 * - `outbox/<session_id>.json`: request bodies that may go and have not gone yet; a newer body of a session replaces
 *   its older one (the server replaces it too). Sent at the next launch, dropped when the player turns sending off;
 * - `others.json`: the last answer of the server (a /session or a /checkin board) with
 *   its `received_at` (unix seconds), for «Глобальная статистика» when the network is down.
 */

#include "Stats.h"
#include "StatsNet.h"

#include <AUI/IO/APath.h>
#include <AUI/Thread/AAsyncHolder.h>

#include <functional>
#include <memory>
#include <set>

namespace kn {

class StatsClient : public std::enable_shared_from_this<StatsClient> {
public:
    using Clock = stats::PlayLog::Clock;

    struct Config {
        APath dir;
        AString installId;
        AString build;
        /// stats::endpoint(): none, and nothing is sent (the log is still kept).
        AOptional<AString> url;
        /// How a signed body goes to an address; empty: stats::post (the network). The tests put their own here.
        std::function<AFuture<stats::Answer>(const AString& url, AString body)> poster;
        /// A new board was received (session, outbox or check-in), on the main thread after response() was updated.
        std::function<void()> onBoard;
        /// The unlocks of this installation, read on the main thread for automatic statistics uploads.
        std::function<stats::Unlocks()> unlockSnapshot;
    };

    /// How the sending of the session asked for last goes (the button of the ending card follows it).
    enum class Answer { NONE, WAITING, GOT, FAILED };

    explicit StatsClient(Config config);

    [[nodiscard]] stats::PlayLog& log() noexcept { return mLog; }
    [[nodiscard]] const stats::PlayLog& log() const noexcept { return mLog; }

    /// A new game: a new session.
    void newSession(Clock::time_point now);
    /// A load of a save of the playthrough `sessionId` (empty: a save older than the statistics, it gets a new id). The
    /// session goes on from its file, over the time and the events it had. A «load» event either way.
    void continueSession(const AString& sessionId, AString chapter, Clock::time_point now);
    /// The first half of continueSession(): the playthrough is the one being played from now on, no event yet.
    void enter(const AString& sessionId, Clock::time_point now);
    /// The id of the session being played, for the saves made now.
    [[nodiscard]] AOptional<AString> sessionId() const;
    /// The choices a load replayed (Director::replayedChoices, mapped), rebuilt into the session so a playthrough
    /// continued from a save carries the choice history it made in an earlier launch (docs/ANALYTICS.md). Added only
    /// when the session has no choice event yet — a save already played in a stats session keeps its own — so a
    /// playthrough is never double-counted. No session: nothing.
    void reconstructChoices(const AVector<stats::ChoiceEvent>& choices, Clock::time_point now);
    /// The session being played to its file (nothing if none).
    void store() const;

    /// The session being played into the outbox and off to the server. `onAnswer` on the main thread, if it came.
    /// Include the snapshot only for automatic statistics uploads; a one-off upload sends only its session events.
    void send(std::function<void()> onAnswer = {}, bool includeUnlocks = false);
    /// The install check-in (docs/ANALYTICS.md): tells the server this install is alive and fetches the board by
    /// `install_id`. Once per client, whatever the answer; nothing visible on any failure or on `contribute_first`, the
    /// cached board stays. A board answer replaces response() and is cached with its time. Normal automatic uploads
    /// include an unlock snapshot; editor check-ins can fetch the board without sending it.
    void checkin(bool includeUnlocks = false);
    /// The outbox, at the start of the game: one session at a time, DRAIN_GAP apart. A session that did not get `200`
    /// (a refusal, `429`, no network) stays, and with it the rest: they go at the next launch.
    void flush();
    /// The player turned the sending off: nothing queued goes.
    void dropOutbox();
    /// The session in `session.json` that a crash, a closed tab or a killed process left unsent, into the outbox (it
    /// goes on unchanged if the player continues it).
    void queueLeftover();
    /// Forgets the logs of the playthroughs no save refers to any more.
    void prune(const std::set<AString>& kept);

    [[nodiscard]] Answer answer() const noexcept { return mAnswer; }
    /// The answer to the last send, or the one cached on disk from before.
    [[nodiscard]] AOptional<stats::Response> response() const;
    /// The session the stats screen is about: the one being played, or the one just finished.
    [[nodiscard]] const AOptional<stats::Session>& lastSession() const noexcept { return mLastSession; }
    /// The game left the session (its ending, a quit): nothing more is recorded till a load of it. Its file stays.
    void close();

private:
    Config mConfig;
    stats::PlayLog mLog;
    AOptional<stats::Session> mLastSession;
    Answer mAnswer = Answer::NONE;
    AOptional<stats::Response> mResponse;
    /// The sessions of the outbox flush() has yet to post.
    AVector<AString> mDrain;
    AAsyncHolder mAsync;
    bool mCheckedIn = false;

    [[nodiscard]] APath sessions() const { return mConfig.dir.file("sessions"); }
    [[nodiscard]] APath sessionFile(const AString& id) const { return sessions().file(id + ".json"); }
    [[nodiscard]] APath liveFile() const { return mConfig.dir.file("live"); }
    [[nodiscard]] APath outbox() const { return mConfig.dir.file("outbox"); }
    [[nodiscard]] APath cacheFile() const { return mConfig.dir.file("others.json"); }
    [[nodiscard]] AOptional<stats::Unlocks> unlockSnapshot(bool includeUnlocks) const;
    [[nodiscard]] AString body(const stats::Session& session, bool includeUnlocks) const;
    /// Posts one body of the outbox; on `200` it leaves the outbox, the answer is cached. Anything else leaves it there.
    /// `onAnswer`: on the main thread, with the body of the `200` or nothing.
    void post(AString sessionId, AString body, std::function<void(const stats::Answer&)> onAnswer);
    [[nodiscard]] AFuture<stats::Answer> netPost(const AString& url, AString body) const;
    void drainNext();
    void resume(const AString& sessionId, Clock::time_point now);
};

}   // namespace kn
