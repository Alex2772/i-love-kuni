#pragma once

/**
 * @file
 * @brief The log of a playthrough (a session) and its JSON, as docs/ANALYTICS.md has them.
 * @details
 * No UI and no network here: GameWindow feeds PlayLog with what happens, StatsNet.h sends the JSON. Every text is the
 * Russian one (the keys of kn::tr), whatever the language on screen.
 */

#include <AUI/Common/AOptional.h>
#include <AUI/Common/AString.h>
#include <AUI/Common/AVector.h>

#include <chrono>
#include <cstdint>
#include <variant>

namespace kn::stats {

using namespace std::chrono_literals;

/// A pause between two actions of the player longer than this is not playing: it adds nothing to the active time.
inline constexpr auto MAX_GAP = 120s;
/// The limits of the server (docs/ANALYTICS.md «Протокол»): the JSON is cut to them before it goes.
inline constexpr size_t MAX_EVENTS = 2'000;
inline constexpr size_t MAX_TEXT = 300;   // characters of a string
inline constexpr size_t MAX_BODY = 64 * 1'024;
inline constexpr size_t MAX_UNLOCKS = 128;   // entries of each kind in a snapshot

struct ChapterEvent {
    AString chapter;
    bool operator==(const ChapterEvent&) const = default;
};
struct ChoiceEvent {
    AString chapter;
    AString prompt;   // the prompt of the choice or the last line before it
    AString option;
    AVector<AString> options;
    float decideS = 0;
    bool operator==(const ChoiceEvent&) const = default;
};
struct MinigameEvent {
    AString game;     // "race" | "clicker" | "tictactoe"
    AString chapter;
    AString result;   // "win" | "lose" | "draw"
    AOptional<unsigned> place;
    AOptional<unsigned> attempts;
    AOptional<float> durationS;
    bool operator==(const MinigameEvent&) const = default;
};
struct AchievementEvent {
    AString id;
    bool operator==(const AchievementEvent&) const = default;
};
struct LoadEvent {
    AString chapter;
    bool operator==(const LoadEvent&) const = default;
};
struct EndingEvent {
    AString ending;   // endingKey(): "BAD:Удобная"
    bool operator==(const EndingEvent&) const = default;
};
struct QuitEvent {
    AString chapter;
    AString page;     // "Глава 3 · стр. 12"
    bool operator==(const QuitEvent&) const = default;
};
using EventData = std::variant<ChapterEvent, ChoiceEvent, MinigameEvent, AchievementEvent, LoadEvent, EndingEvent, QuitEvent>;

struct Event {
    int64_t t = 0;   // seconds of active time since the session began
    EventData data;
    bool operator==(const Event&) const = default;
};

/// One playthrough from a new game to its ending.
struct Session {
    AString sessionId;
    int64_t startedAt = 0;   // unix seconds
    bool finished = false;
    double activeS = 0;      // not sent: the clock of a session continued after a relaunch
    AVector<Event> events;
    bool operator==(const Session&) const = default;
};

/// A player's opened endings and achievements, independent of the current playthrough.
struct Unlocks {
    AVector<AString> endings;
    AVector<AString> achievements;
};

/// What goes with a session but is not its own: the machine, the build, the moment of sending.
struct Envelope {
    AString installId;
    AString build;
    AString platform;   // "linux" | "windows" | "macos" | "web"
    AString lang;       // "ru" | "en"
    int64_t sentAt = 0;
    /// Included for automatic statistics uploads. A one-off submission sends only session events.
    AOptional<Unlocks> unlocks;
};

/// The body of `POST /kuni/api/session`, cut to the limits of the server (the oldest events are kept: the start of a
/// playthrough is what all the players share).
[[nodiscard]] AString toJson(const Session& session, const Envelope& envelope);
/// The session kept on disk between launches: toJson() plus the active clock.
[[nodiscard]] AString toLocalJson(const Session& session);
/// Back from toLocalJson() (or a body of toJson()); none if it is not one.
[[nodiscard]] AOptional<Session> sessionFromJson(const AString& json);

/// The answer of the server: what the other players chose.
struct OptionCount {
    AString option;
    int64_t count = 0;
    bool operator==(const OptionCount&) const = default;
};
struct ChoiceStats {
    AString chapter;
    AString prompt;
    int64_t total = 0;
    AVector<OptionCount> options;
    bool operator==(const ChoiceStats&) const = default;
};
struct EndingCount {
    AString ending;
    int64_t count = 0;
    bool operator==(const EndingCount&) const = default;
};
struct AchievementCount {
    AString id;
    int64_t count = 0;
    bool operator==(const AchievementCount&) const = default;
};
struct Response {
    int64_t sessions = 0;
    /// Old cached boards have only `sessions`, which did not count unique installations.
    AOptional<int64_t> players;
    AVector<ChoiceStats> choices;
    AVector<EndingCount> endings;
    /// An empty array means no recorded achievements; absent on older boards.
    AOptional<AVector<AchievementCount>> achievements;
    /// Unix seconds the answer came at: the `received_at` key of the cache file (withReceivedAt), 0 for a raw answer.
    int64_t receivedAt = 0;
    bool operator==(const Response&) const = default;

    /// Shares of all contributing players; unavailable if the board does not have the relevant data.
    [[nodiscard]] AOptional<unsigned> endingPercent(AStringView key) const;
    [[nodiscard]] AOptional<unsigned> achievementPercent(AStringView id) const;
};
/// None if it is not an `"ok": true` answer (`{"ok":false,"error":"contribute_first"}` of the check-in is not a board).
[[nodiscard]] AOptional<Response> parseResponse(const AString& json);
/// The answer of the server with the `received_at` key added, the way the board is cached on disk.
[[nodiscard]] AString withReceivedAt(const AString& json, int64_t receivedAt);
/// The body of the install check-in, optionally with the player's unlock snapshot.
[[nodiscard]] AString checkinBody(const AString& installId, int64_t sentAt, const AOptional<Unlocks>& unlocks = std::nullopt);

/// The picture of a choice's plate: the image id of its panel (Panel::bg) and the crop the panel shows (Cover).
struct Art {
    AString image;
    float x = 0.5f, y = 0.5f;   // the focus, image fractions
    float zoom = 1.f;
    bool operator==(const Art&) const = default;
};

/**
 * @brief A choice of the game as the game itself has it: data/stats/catalog.json, made by a walk of every branch
 * (story/tests/mechanics/ChoiceCatalogTest.cpp). The board shows only these, with these texts and pictures: the server gives numbers
 * and nothing else (anyone can sign a session with any text in it, the key is in the binary).
 */
struct CatalogChoice {
    AString chapter;
    AString prompt;
    AVector<AString> options;
    AOptional<Art> art;
    bool operator==(const CatalogChoice&) const = default;
};
using Catalog = AVector<CatalogChoice>;
[[nodiscard]] AString catalogJson(const Catalog& catalog);
/// Empty if it is not one.
[[nodiscard]] Catalog parseCatalog(const AString& json);

/// A line of the «Глобальная статистика» screen: a choice the player met in this session and how everyone chose there.
struct SeenChoice {
    AString chapter;
    AString prompt;
    AString picked;   // the player's own option
    AVector<AString> options;   // as the player saw them
    AVector<unsigned> percent;  // of each option, in the order of `options`
    int64_t total = 0;
    AOptional<Art> art;         // from the catalog
};
/// The choices of `session` the server has numbers for, in the order the player met them (each one once, the last pick).
/// The texts are the session's own (it never left this machine), the numbers the server's, the picture the catalog's.
[[nodiscard]] AVector<SeenChoice> seenChoices(const Session& session, const Response& response, const Catalog& catalog);

/// The whole board: every choice of the catalog the server has numbers for, in the catalog's order, with the catalog's
/// texts (options nobody took at 0%). What the server knows and the catalog does not is not shown. `picked` is the
/// player's own option where `session` has one, empty otherwise.
[[nodiscard]] AVector<SeenChoice> allChoices(const Response& response, const Session& session, const Catalog& catalog);

/// A new random UUID (version 4): a session id, the install id.
[[nodiscard]] AString uuid4();

/// "linux" | "windows" | "macos" | "web": the platform of this build.
[[nodiscard]] AStringView platform() noexcept;

/**
 * @brief Records a session: the events with their active time.
 * @details The active time runs between two actions of the player (touch()), unless the gap is over MAX_GAP or the game
 * is paused (the game menu). The clock is passed in, so a test runs it at any speed.
 */
class PlayLog {
public:
    using Clock = std::chrono::steady_clock;

    /// A new game: a new session.
    void start(AString sessionId, int64_t startedAt, Clock::time_point now);
    /// A session of an earlier launch goes on (its clock too).
    void resume(Session session, Clock::time_point now);
    /// The session is over or dropped: nothing more is recorded until the next start().
    void stop() { mSession.reset(); }

    [[nodiscard]] bool live() const noexcept { return mSession.hasValue(); }
    [[nodiscard]] const AOptional<Session>& session() const noexcept { return mSession; }

    /// The player did something: the time since the last action counts if it was short enough.
    void touch(Clock::time_point now);
    /// The game menu is open (true) / closed: the time under it does not count.
    void setPaused(bool paused, Clock::time_point now);
    /// The event at the active time `now` (a touch too). Nothing without a live session.
    void add(EventData data, Clock::time_point now);
    void finish() {
        if (mSession) mSession->finished = true;
    }

    [[nodiscard]] double activeSeconds() const noexcept { return mSession ? mSession->activeS : 0; }
    /// Seconds of real time since start() with the pauses taken out, gaps or not: how long a choice was thought over.
    [[nodiscard]] double unpausedSeconds(Clock::time_point now) const;

private:
    AOptional<Session> mSession;
    Clock::time_point mLast;
    Clock::time_point mStart;
    Clock::duration mPausedTotal {};
    AOptional<Clock::time_point> mPausedSince;
};

}   // namespace kn::stats
