#include "Stats.h"

#include <AUI/Json/AJson.h>
#include <AUI/Logging/ALogger.h>

#include <algorithm>
#include <cmath>
#include <random>

namespace kn::stats {

namespace {
constexpr auto LOG_TAG = "Stats";

template <typename... Fs>
struct Overloaded : Fs... {
    using Fs::operator()...;
};

/// At most MAX_TEXT characters (code points of UTF-8, not bytes).
AString cut(const AString& s) {
    size_t chars = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        if ((uint8_t(s[i]) & 0xC0) == 0x80) continue;   // a continuation byte
        if (chars++ == MAX_TEXT) return AString(s.substr(0, i));
    }
    return s;
}

/// Seconds with one decimal: «7.5».
double tenths(double seconds) { return std::round(std::max(0.0, seconds) * 10.0) / 10.0; }

AJson eventJson(const Event& e) {
    AJson::Object o;
    o.push_back({ "t", AJson(e.t) });
    const auto text = [&](AString key, const AString& value) { o.push_back({ std::move(key), AJson(cut(value)) }); };
    std::visit(Overloaded {
                   [&](const ChapterEvent& c) {
                       text("type", "chapter");
                       text("chapter", c.chapter);
                   },
                   [&](const ChoiceEvent& c) {
                       text("type", "choice");
                       text("chapter", c.chapter);
                       text("prompt", c.prompt);
                       text("option", c.option);
                       AJson::Array options;
                       for (const auto& option : c.options) options.push_back(cut(option));
                       o.push_back({ "options", std::move(options) });
                       o.push_back({ "decide_s", AJson(tenths(c.decideS)) });
                   },
                   [&](const MinigameEvent& m) {
                       text("type", "minigame");
                       text("game", m.game);
                       text("chapter", m.chapter);
                       text("result", m.result);
                       if (m.place) o.push_back({ "place", AJson(int(*m.place)) });
                       if (m.attempts) o.push_back({ "attempts", AJson(int(*m.attempts)) });
                       if (m.durationS) o.push_back({ "duration_s", AJson(tenths(*m.durationS)) });
                   },
                   [&](const AchievementEvent& a) {
                       text("type", "achievement");
                       text("id", a.id);
                   },
                   [&](const LoadEvent& l) {
                       text("type", "load");
                       text("chapter", l.chapter);
                   },
                   [&](const EndingEvent& e) {
                       text("type", "ending");
                       text("ending", e.ending);
                   },
                   [&](const QuitEvent& q) {
                       text("type", "quit");
                       text("chapter", q.chapter);
                       text("page", q.page);
                   },
               },
               e.data);
    return o;
}

AString str(const AJson& o, const AString& key) {
    if (auto v = o.containsOpt(key)) return v->asStringOpt().valueOr(AString {});
    return {};
}
int64_t integer(const AJson& o, const AString& key) {
    if (auto v = o.containsOpt(key); v && v->isNumber()) return int64_t(std::llround(v->asNumber()));
    return 0;
}
AOptional<double> number(const AJson& o, const AString& key) {
    if (auto v = o.containsOpt(key); v && v->isNumber()) return v->asNumber();
    return std::nullopt;
}

AOptional<EventData> eventData(const AJson& o) {
    const AString type = str(o, "type");
    if (type == "chapter") return ChapterEvent { .chapter = str(o, "chapter") };
    if (type == "choice") {
        ChoiceEvent c { .chapter = str(o, "chapter"), .prompt = str(o, "prompt"), .option = str(o, "option") };
        if (auto options = o.containsOpt("options"); options && options->isArray()) {
            for (const auto& option : options->asArray()) c.options.push_back(option.asStringOpt().valueOr(AString {}));
        }
        c.decideS = float(number(o, "decide_s").valueOr(0));
        return c;
    }
    if (type == "minigame") {
        MinigameEvent m { .game = str(o, "game"), .chapter = str(o, "chapter"), .result = str(o, "result") };
        if (auto p = number(o, "place")) m.place = unsigned(*p);
        if (auto a = number(o, "attempts")) m.attempts = unsigned(*a);
        if (auto d = number(o, "duration_s")) m.durationS = float(*d);
        return m;
    }
    if (type == "achievement") return AchievementEvent { .id = str(o, "id") };
    if (type == "load") return LoadEvent { .chapter = str(o, "chapter") };
    if (type == "ending") return EndingEvent { .ending = str(o, "ending") };
    if (type == "quit") return QuitEvent { .chapter = str(o, "chapter"), .page = str(o, "page") };
    return std::nullopt;
}

AJson::Object sessionJson(const Session& session, const AVector<Event>& events) {
    AJson::Array list;
    for (const auto& e : events) list.push_back(eventJson(e));
    return AJson::Object {
        { "v", AJson(1) },
        { "session_id", AJson(session.sessionId) },
        { "started_at", AJson(session.startedAt) },
        { "finished", AJson(session.finished) },
        { "events", std::move(list) },
    };
}
}   // namespace

AString toJson(const Session& session, const Envelope& envelope) {
    AVector<Event> events = session.events;
    // the oldest ones stay, and the last one (the ending, the quit): it says how the playthrough ended
    const auto dropBeforeLast = [&](size_t count) {
        count = std::min(count, events.size() - 1);
        events.erase(events.end() - 1 - std::ptrdiff_t(count), events.end() - 1);
    };
    if (events.size() > MAX_EVENTS) dropBeforeLast(events.size() - MAX_EVENTS);
    for (;;) {
        auto o = sessionJson(session, events);
        // the order of docs/ANALYTICS.md: the envelope between the ids and the session's own fields
        o.insert(o.begin() + 2, { "install_id", AJson(cut(envelope.installId)) });
        o.insert(o.begin() + 3, { "build", AJson(cut(envelope.build)) });
        o.insert(o.begin() + 4, { "platform", AJson(envelope.platform) });
        o.insert(o.begin() + 5, { "lang", AJson(envelope.lang) });
        o.insert(o.begin() + 6, { "sent_at", AJson(envelope.sentAt) });
        AString body = AJson::toString(o);
        if (body.size() <= MAX_BODY || events.size() <= 1) return body;
        dropBeforeLast(std::max<size_t>(1, events.size() / 10));
    }
}

AString toLocalJson(const Session& session) {
    auto o = sessionJson(session, session.events);
    o.push_back({ "active_s", AJson(session.activeS) });
    return AJson::toString(o);
}

AOptional<Session> sessionFromJson(const AString& json) {
    try {
        const AJson o = AJson::fromString(json);
        if (!o.isObject()) return std::nullopt;
        Session s {
            .sessionId = str(o, "session_id"),
            .startedAt = integer(o, "started_at"),
            .finished = o.contains("finished") && o["finished"].asBool(),
            .activeS = number(o, "active_s").valueOr(0),
        };
        if (s.sessionId.empty()) return std::nullopt;
        if (auto events = o.containsOpt("events"); events && events->isArray()) {
            for (const auto& e : events->asArray()) {
                if (auto data = eventData(e)) s.events.push_back({ .t = integer(e, "t"), .data = std::move(*data) });
            }
        }
        return s;
    } catch (const AException& e) {
        ALogger::warn(LOG_TAG) << "not a session: " << e.getMessage();
    }
    return std::nullopt;
}

AOptional<Response> parseResponse(const AString& json) {
    try {
        const AJson o = AJson::fromString(json);
        if (!o.isObject() || !o.contains("ok") || !o["ok"].asBool()) return std::nullopt;
        Response r { .sessions = integer(o, "sessions"), .receivedAt = integer(o, "received_at") };
        if (auto choices = o.containsOpt("choices"); choices && choices->isArray()) {
            for (const auto& c : choices->asArray()) {
                ChoiceStats stats { .chapter = str(c, "chapter"), .prompt = str(c, "prompt"), .total = integer(c, "total") };
                if (auto options = c.containsOpt("options"); options && options->isArray()) {
                    for (const auto& option : options->asArray()) {
                        stats.options.push_back({ .option = str(option, "option"), .count = integer(option, "count") });
                    }
                }
                r.choices.push_back(std::move(stats));
            }
        }
        if (auto endings = o.containsOpt("endings"); endings && endings->isArray()) {
            for (const auto& e : endings->asArray()) r.endings.push_back({ .ending = str(e, "ending"), .count = integer(e, "count") });
        }
        return r;
    } catch (const AException& e) {
        ALogger::warn(LOG_TAG) << "not an answer of the server: " << e.getMessage();
    }
    return std::nullopt;
}

AString withReceivedAt(const AString& json, int64_t receivedAt) {
    try {
        AJson o = AJson::fromString(json);
        if (!o.isObject()) return json;
        o.asObject()["received_at"] = receivedAt;
        return AJson::toString(o);
    } catch (const AException& e) {
        ALogger::warn(LOG_TAG) << "not an answer of the server: " << e.getMessage();
    }
    return json;
}

AString checkinBody(const AString& installId, int64_t sentAt) {
    return AJson::toString(AJson::Object { { "install_id", installId }, { "sent_at", sentAt } });
}

AVector<SeenChoice> seenChoices(const Session& session, const Response& response) {
    AVector<SeenChoice> out;
    for (const auto& e : session.events) {
        const auto* choice = std::get_if<ChoiceEvent>(&e.data);
        if (!choice) continue;
        // the server knows the texts as they were sent: cut
        const AString chapter = cut(choice->chapter);
        const AString prompt = cut(choice->prompt);
        const auto stats = std::ranges::find_if(response.choices, [&](const ChoiceStats& c) {
            return c.chapter == chapter && c.prompt == prompt;
        });
        if (stats == response.choices.end() || stats->total <= 0) continue;
        SeenChoice seen { .chapter = choice->chapter, .prompt = choice->prompt, .picked = choice->option,
                          .options = choice->options, .total = stats->total };
        for (const auto& option : choice->options) {
            const auto counted = std::ranges::find(stats->options, cut(option), &OptionCount::option);
            const int64_t count = counted == stats->options.end() ? 0 : counted->count;
            seen.percent.push_back(unsigned(std::llround(100.0 * double(count) / double(stats->total))));
        }
        // a choice met again (a load, a loop): its last pick, at the place it was first met
        const auto same = std::ranges::find_if(out, [&](const SeenChoice& s) { return s.chapter == seen.chapter && s.prompt == seen.prompt; });
        if (same != out.end()) *same = std::move(seen);
        else out.push_back(std::move(seen));
    }
    return out;
}

AVector<SeenChoice> allChoices(const Response& response, const Session& session) {
    // the player's own pick per (chapter, prompt), in the server's cut texts, to mark it white on the board
    std::map<std::pair<AString, AString>, AString> mine;
    for (const auto& e : session.events) {
        if (const auto* choice = std::get_if<ChoiceEvent>(&e.data)) {
            mine[{ cut(choice->chapter), cut(choice->prompt) }] = cut(choice->option);
        }
    }
    AVector<SeenChoice> out;
    for (const auto& c : response.choices) {
        if (c.total <= 0 || c.options.empty()) continue;   // nothing to draw for a prompt with no counted options
        SeenChoice board { .chapter = c.chapter, .prompt = c.prompt, .total = c.total };
        const auto picked = mine.find({ c.chapter, c.prompt });
        for (const auto& option : c.options) {
            board.options.push_back(option.option);
            board.percent.push_back(unsigned(std::llround(100.0 * double(option.count) / double(c.total))));
            if (picked != mine.end() && picked->second == option.option) board.picked = option.option;
        }
        out.push_back(std::move(board));
    }
    return out;
}

AString uuid4() {
    static std::mt19937_64 rng = [] {
        std::random_device device;
        std::seed_seq seed { device(), device(), device(), device(), device(), device(), device(), device() };
        return std::mt19937_64(seed);
    }();
    std::array<uint8_t, 16> b {};
    for (size_t i = 0; i < b.size(); i += 8) {
        const uint64_t r = rng();
        for (size_t j = 0; j < 8; ++j) b[i + j] = uint8_t(r >> (8 * j));
    }
    b[6] = (b[6] & 0x0F) | 0x40;   // version 4
    b[8] = (b[8] & 0x3F) | 0x80;   // the variant of RFC 4122
    static constexpr std::string_view DIGITS = "0123456789abcdef";
    AString out;
    for (size_t i = 0; i < b.size(); ++i) {
        if (i == 4 || i == 6 || i == 8 || i == 10) out += '-';
        out += DIGITS[b[i] >> 4];
        out += DIGITS[b[i] & 0xF];
    }
    return out;
}

AStringView platform() noexcept {
#if AUI_PLATFORM_EMSCRIPTEN
    return "web";
#elif AUI_PLATFORM_WIN
    return "windows";
#elif AUI_PLATFORM_APPLE
    return "macos";
#else
    return "linux";
#endif
}

void PlayLog::start(AString sessionId, int64_t startedAt, Clock::time_point now) {
    resume(Session { .sessionId = std::move(sessionId), .startedAt = startedAt }, now);
}

void PlayLog::resume(Session session, Clock::time_point now) {
    mSession = std::move(session);
    mSession->finished = false;
    mLast = now;
    mStart = now;
    mPausedTotal = {};
    mPausedSince.reset();
}

void PlayLog::touch(Clock::time_point now) {
    if (!mSession || mPausedSince) return;
    if (const auto gap = now - mLast; gap > Clock::duration::zero() && gap <= MAX_GAP) {
        mSession->activeS += std::chrono::duration<double>(gap).count();
    }
    mLast = now;
}

void PlayLog::setPaused(bool paused, Clock::time_point now) {
    if (paused == mPausedSince.hasValue()) return;
    if (paused) {
        touch(now);
        mPausedSince = now;
        return;
    }
    mPausedTotal += now - *mPausedSince;
    mPausedSince.reset();
    mLast = now;   // the time under the menu is not a gap between two actions either
}

void PlayLog::add(EventData data, Clock::time_point now) {
    if (!mSession) return;
    touch(now);
    mSession->events.push_back({ .t = int64_t(mSession->activeS), .data = std::move(data) });
}

double PlayLog::unpausedSeconds(Clock::time_point now) const {
    auto paused = mPausedTotal;
    if (mPausedSince) paused += now - *mPausedSince;
    return std::chrono::duration<double>(now - mStart - paused).count();
}

}   // namespace kn::stats
