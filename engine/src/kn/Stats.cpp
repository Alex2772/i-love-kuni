#include "Stats.h"

#include <AUI/Json/AJson.h>
#include <AUI/Logging/ALogger.h>

#include <algorithm>
#include <cmath>
#include <map>
#include <random>
#include <ranges>
#include <set>
#include <span>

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

AJson::Object sessionJson(const Session& session, std::span<const Event> events) {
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

/// Fit the snapshot into the body without ever dropping its mandatory fields or the final session event.
AOptional<AJson> unlocksJson(const Unlocks& unlocks, AJson::Object smallestBody) {
    smallestBody.push_back({ "unlocks", AJson::Object { { "endings", AJson::Array {} }, { "achievements", AJson::Array {} } } });
    size_t bytes = AJson::toString(smallestBody).size();
    if (bytes > MAX_BODY) return std::nullopt;

    auto& snapshot = smallestBody.back().second;
    const auto append = [&](const AVector<AString>& values, AJson::Array& array) {
        std::set<AString> seen;
        for (const auto& value : values) {
            if (array.size() == MAX_UNLOCKS) break;
            if (value.empty() || cut(value) != value || !seen.insert(value).second) continue;
            const auto entryBytes = AJson::toString(AJson(value)).size() + (array.empty() ? 0 : 1);
            if (entryBytes > MAX_BODY - bytes) continue;
            array.push_back(value);
            bytes += entryBytes;
        }
    };
    append(unlocks.endings, snapshot["endings"].asArray());
    append(unlocks.achievements, snapshot["achievements"].asArray());
    return std::move(snapshot);
}
}   // namespace

AString toJson(const Session& session, const Envelope& envelope) {
    AVector<Event> events = session.events;
    const auto object = [&](std::span<const Event> selected) {
        auto o = sessionJson(session, selected);
        // the order of docs/ANALYTICS.md: the envelope between the ids and the session's own fields
        o.insert(o.begin() + 2, { "install_id", AJson(cut(envelope.installId)) });
        o.insert(o.begin() + 3, { "build", AJson(cut(envelope.build)) });
        o.insert(o.begin() + 4, { "platform", AJson(envelope.platform) });
        o.insert(o.begin() + 5, { "lang", AJson(envelope.lang) });
        o.insert(o.begin() + 6, { "sent_at", AJson(envelope.sentAt) });
        return o;
    };
    const auto unlocks = envelope.unlocks
        ? unlocksJson(*envelope.unlocks, object(std::span<const Event>(events).last(std::min<size_t>(1, events.size()))))
        : std::nullopt;
    // Keep each unlocked ending and achievement, the oldest ordinary events, and the final event.
    const auto dropBeforeLast = [&](size_t count) {
        count = std::min(count, events.size() - 1);
        std::set<AString> endings;
        std::set<AString> achievements;
        AVector<Event> kept;
        for (auto& event : std::views::reverse(events)) {
            const bool unlock = std::visit(Overloaded {
                [&](const EndingEvent& e) { return endings.insert(cut(e.ending)).second; },
                [&](const AchievementEvent& a) { return achievements.insert(cut(a.id)).second; },
                [](const auto&) { return false; },
            }, event.data);
            if (!kept.empty() && count > 0 && !unlock) {
                --count;
                continue;
            }
            kept.push_back(std::move(event));
        }
        std::ranges::reverse(kept);
        // Even a log consisting entirely of distinct unlocks must fit the server's limits.
        kept.erase(kept.end() - 1 - std::ptrdiff_t(count), kept.end() - 1);
        events = std::move(kept);
    };
    if (events.size() > MAX_EVENTS) dropBeforeLast(events.size() - MAX_EVENTS);
    for (;;) {
        auto o = object(events);
        if (unlocks) o.push_back({ "unlocks", *unlocks });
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
        if (auto players = o.containsOpt("players"); players && players->isNumber()) r.players = integer(o, "players");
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
        if (auto achievements = o.containsOpt("achievements"); achievements && achievements->isArray()) {
            r.achievements = AVector<AchievementCount> {};
            for (const auto& a : achievements->asArray()) {
                r.achievements->push_back({ .id = str(a, "id"), .count = integer(a, "count") });
            }
        }
        return r;
    } catch (const AException& e) {
        ALogger::warn(LOG_TAG) << "not an answer of the server: " << e.getMessage();
    }
    return std::nullopt;
}

namespace {
unsigned unlockPercent(int64_t count, int64_t players) {
    return unsigned(std::llround(100.0 * double(std::clamp<int64_t>(count, 0, players)) / double(players)));
}
}   // namespace

AOptional<unsigned> Response::endingPercent(AStringView key) const {
    if (!players || *players <= 0) return std::nullopt;
    const auto ending = std::ranges::find_if(endings, [&](const EndingCount& e) { return e.ending.view() == key; });
    return unlockPercent(ending == endings.end() ? 0 : ending->count, *players);
}

AOptional<unsigned> Response::achievementPercent(AStringView id) const {
    if (!players || *players <= 0 || !achievements) return std::nullopt;
    const auto achievement = std::ranges::find_if(*achievements, [&](const AchievementCount& a) { return a.id.view() == id; });
    return unlockPercent(achievement == achievements->end() ? 0 : achievement->count, *players);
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

AString checkinBody(const AString& installId, int64_t sentAt, const AOptional<Unlocks>& unlocks) {
    AJson::Object body { { "install_id", installId }, { "sent_at", sentAt } };
    const auto encoded = unlocks ? unlocksJson(*unlocks, body) : std::nullopt;
    if (encoded) body.push_back({ "unlocks", *encoded });
    return AJson::toString(body);
}

namespace {
/// The numbers of the server for a choice, by the texts as they were sent (cut).
const ChoiceStats* statsOf(const Response& response, const AString& chapter, const AString& prompt) {
    const auto found = std::ranges::find_if(response.choices, [&, c = cut(chapter), p = cut(prompt)](const ChoiceStats& s) {
        return s.chapter == c && s.prompt == p;
    });
    return found == response.choices.end() || found->total <= 0 ? nullptr : &*found;
}

const CatalogChoice* catalogOf(const Catalog& catalog, const AString& chapter, const AString& prompt) {
    const auto found = std::ranges::find_if(catalog, [&](const CatalogChoice& c) { return c.chapter == chapter && c.prompt == prompt; });
    return found == catalog.end() ? nullptr : &*found;
}

/// The votes of `option`, never below zero whatever the answer says.
int64_t countOf(const ChoiceStats& stats, const AString& option) {
    const auto counted = std::ranges::find(stats.options, cut(option), &OptionCount::option);
    return counted == stats.options.end() ? 0 : std::max<int64_t>(counted->count, 0);
}

/// The shares of `options` among the votes for them only: votes for texts the game does not have (an old cached board,
/// a server that does not filter) neither show nor shrink the real ones. Empty when nobody voted for any of them.
AVector<unsigned> percentsOf(const ChoiceStats& stats, const AVector<AString>& options, int64_t& total) {
    total = 0;
    for (const auto& o : options) total += countOf(stats, o);
    AVector<unsigned> out;
    if (total <= 0) return out;
    for (const auto& o : options) out.push_back(unsigned(std::llround(100.0 * double(countOf(stats, o)) / double(total))));
    return out;
}

AJson artJson(const Art& art) {
    return AJson::Object { { "image", art.image }, { "focus", AJson::Array { AJson(double(art.x)), AJson(double(art.y)) } },
                           { "zoom", AJson(double(art.zoom)) } };
}
}   // namespace

AString catalogJson(const Catalog& catalog) {
    AJson::Array choices;
    for (const auto& c : catalog) {
        AJson::Array options;
        for (const auto& o : c.options) options.push_back(o);
        AJson::Object o { { "chapter", c.chapter }, { "prompt", c.prompt }, { "options", std::move(options) } };
        if (c.art) o.push_back({ "art", artJson(*c.art) });
        choices.push_back(std::move(o));
    }
    return AJson::toString(AJson::Object { { "v", 1 }, { "choices", std::move(choices) } });
}

Catalog parseCatalog(const AString& json) {
    Catalog out;
    try {
        const AJson root = AJson::fromString(json);
        const auto choices = root.isObject() ? root.containsOpt("choices") : std::nullopt;
        if (!choices || !choices->isArray()) return {};
        for (const auto& c : choices->asArray()) {
            CatalogChoice choice { .chapter = str(c, "chapter"), .prompt = str(c, "prompt") };
            if (auto options = c.containsOpt("options"); options && options->isArray()) {
                for (const auto& o : options->asArray()) choice.options.push_back(o.asStringOpt().valueOr(AString {}));
            }
            if (auto art = c.containsOpt("art"); art && art->isObject()) {
                Art a { .image = str(*art, "image"), .zoom = float(number(*art, "zoom").valueOr(1)) };
                if (auto focus = art->containsOpt("focus"); focus && focus->isArray() && focus->asArray().size() == 2) {
                    a.x = float(focus->asArray()[0].asNumber());
                    a.y = float(focus->asArray()[1].asNumber());
                }
                if (!a.image.empty()) choice.art = std::move(a);
            }
            out.push_back(std::move(choice));
        }
    } catch (const AException& e) {
        ALogger::warn(LOG_TAG) << "not a choice catalog: " << e.getMessage();
        return {};
    }
    return out;
}

AVector<SeenChoice> seenChoices(const Session& session, const Response& response, const Catalog& catalog) {
    AVector<SeenChoice> out;
    for (const auto& e : session.events) {
        const auto* choice = std::get_if<ChoiceEvent>(&e.data);
        if (!choice) continue;
        const auto* stats = statsOf(response, choice->chapter, choice->prompt);
        if (!stats) continue;
        const auto* known = catalogOf(catalog, choice->chapter, choice->prompt);
        SeenChoice seen { .chapter = choice->chapter, .prompt = choice->prompt, .picked = choice->option,
                          .options = choice->options, .art = known ? known->art : std::nullopt };
        seen.percent = percentsOf(*stats, seen.options, seen.total);
        if (seen.percent.empty()) continue;
        // a choice met again (a load, a loop): its last pick, at the place it was first met
        const auto same = std::ranges::find_if(out, [&](const SeenChoice& s) { return s.chapter == seen.chapter && s.prompt == seen.prompt; });
        if (same != out.end()) *same = std::move(seen);
        else out.push_back(std::move(seen));
    }
    return out;
}

AVector<SeenChoice> allChoices(const Response& response, const Session& session, const Catalog& catalog) {
    // the player's own pick per (chapter, prompt), to mark it on the board
    std::map<std::pair<AString, AString>, AString> mine;
    for (const auto& e : session.events) {
        if (const auto* choice = std::get_if<ChoiceEvent>(&e.data)) mine[{ choice->chapter, choice->prompt }] = choice->option;
    }
    AVector<SeenChoice> out;
    for (const auto& c : catalog) {
        const auto* stats = statsOf(response, c.chapter, c.prompt);
        if (!stats) continue;
        SeenChoice board { .chapter = c.chapter, .prompt = c.prompt, .options = c.options, .art = c.art };
        board.percent = percentsOf(*stats, board.options, board.total);
        if (board.percent.empty()) continue;
        if (const auto picked = mine.find({ c.chapter, c.prompt }); picked != mine.end()) board.picked = picked->second;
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
