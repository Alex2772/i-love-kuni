// Monte Carlo of story::start() for the balance tests (GameBalanceTest.cpp): whole playthroughs by a «uniform random
// player» (every option shown at a choice equally likely, a fixed seed per playthrough, so the sample is the same on every
// run and on any number of threads), the routes saved in the tests replayed choice by choice, and a search that climbs to
// a goal for the «possible» claims (the route it finds is pasted into GameBalanceRoutes.h and replayed as the proof).
//
// The story is far too big to walk exhaustively (states do not merge: each chapter's result is part of the state by design,
// docs/STORY_ARCH.md), so a share is measured on the sample and comes with its Wilson 95% interval.
//
// A clicker (kn::clicker) is decided by the player's pace, not played: at `clickerCps` clicks a second and Papik's strength
// he beats the foe iff kn::clicks::timeToWin is within the foe's clock (the mean hit, as ClickerTest.cpp reckons). A foe
// he can beat offers him its buttons as an ordinary choice: win or «…а, ну его», and after a win with a sequel «в бой» or
// «отступить». A foe he can not beat in time knocks him down: the only outcome is GAVE_UP.
#pragma once

#include <kn/Director.h>
#include <story/events/Ch7.h>
#include <story/events/Ledger.h>

#include <AUI/Common/AOptional.h>
#include <AUI/Common/AString.h>
#include <AUI/Common/AVector.h>

#include <functional>
#include <span>

namespace balance {

/// Clicks a second: a human clicking hard by hand, and the autoclicker cheat («читериш?», achievements::CHEATIN). The same
/// paces «одиночество» is tuned for (events/Ch7.h, ALONE_HONEST_CPS / ALONE_CHEAT_CPS).
inline constexpr double HUMAN_CPS = story::beforeparty::not_two_days::ALONE_HONEST_CPS;
inline constexpr double AUTOCLICKER_CPS = story::beforeparty::not_two_days::ALONE_CHEAT_CPS;

/// The nights with the romanceable girls as the story itself keeps them, by its rule of the XXX achievement
/// (99_endings/jump_nika/EpilogueJumpNika.cpp qualifiesForXXX): Kuni's and Yara's are moments of the ledger, raised where the
/// night begins; Nika's is the first panel of her night in the epilogue. What the player was shown of it is apart
/// (Playthrough::sawScene).
enum class Night {
    KUNI,   // chapter 10 «Ночь»: she comes to his door herself (04_crisis/01_crisis/Night.cpp, nightOpens)
    YARA,   // the Friday: «…поедешь ко мне?» — «поеду» (06_finale/01_friday/PartyYara.cpp, YaraHome)
    NIKA,   // 🪂 Ника: the first night in Moscow (99_endings/jump_nika/EpilogueJumpNika.cpp)
};

/// A threshold of story::Thresholds as the editor names it under a page («Thresholds::yaraInvite»). Made by KN_THRESHOLD, so
/// the compiler checks the name against story::Thresholds.
struct Threshold {
    AStringView name;
    int value = 0;
};
#define KN_THRESHOLD(field) (::balance::Threshold { .name = #field, .value = ::story::Thresholds::field })

/// The clickers by the name on their screen (`.name` of kn::clicker in the story): the story gives them no other id.
namespace foe {
inline constexpr AStringView ALONE = "одиночество";   // 05_beforeparty/10_not_two_days/MoscowRelocation.cpp
inline constexpr AStringView MOVE = "страх переезда"; // 06_finale/02_saturday/MoveFight.cpp, before «одиночество»
}

/// The chapter card the search measures her self at (Playthrough::bondsAt).
inline constexpr AStringView CABINET = "кабинет";
/// The card of chapter 15 «Утро» (06_finale/03_morning/Chapter8.cpp); the 💀 morning has the same one (99_endings/skull/SkullMorning.cpp).
inline constexpr AStringView MORNING = "Глава 15. Утро";

/// A threshold check as the editor shows it under a page (KN_IF / KN_WHY on a threshold): which one, on which bond, the
/// bond right before the check and the verdict.
struct Check {
    AString threshold;   // «yaraGoesHome»
    AString bond;        // «papikBondToYara»; empty if the check is not on a bond
    int value = 0;
    bool pass = false;
};

/// A clicker as it was offered and how it ended.
struct Fight {
    AString name;          // «одиночество»
    float hp = 0;          // with the bonuses
    float damage = 0;      // his strength
    float timeLimit = 0;   // his clock, seconds
    bool beatable = false; // at the playthrough's pace
    int yaraBond = 0;      // papikBondToYara at the fight («одиночество» grows with it)
    kn::clicks::Outcome outcome = kn::clicks::Outcome::GAVE_UP;

    /// The engine's rule on the mean hit: beaten within his clock at `cps` clicks a second.
    [[nodiscard]] constexpr bool beatableAt(double cps) const { return kn::clicks::timeToWin({ .hp = hp }, damage, float(cps)) <= timeLimit; }
    /// The pace that beats him right on the clock.
    [[nodiscard]] constexpr float cpsNeeded() const { return kn::clicks::timeToWin({ .hp = hp }, damage, 1) / timeLimit; }
    /// He did not give up and was not knocked down.
    [[nodiscard]] constexpr bool won() const { return outcome != kn::clicks::Outcome::GAVE_UP; }
};

/// An option taken: its text (choiceText) and which of how many it was (a saved Route lists only the not-first ones).
struct Taken {
    uint32_t text = 0;
    uint16_t index = 0;    // of the options shown
    uint16_t options = 0;  // how many there were
    bool fight = false;
};

/// The bonds of the ledger at a chapter card.
struct ChapterCard {
    AString title;
    story::Bonds bonds;
};

/// One whole playthrough: where it ended and what it met on the way.
struct Playthrough {
    double clickerCps = HUMAN_CPS;
    AString ending;                       // kn::endingKey («BAD:DELta»), or «(меню)», «(конец без карточки)», «(сломано)»
    AOptional<story::EndingId> endingId;
    story::Ledger ledger;                 // the story's own ledger (`Ledger L` of story::start()) as the last event left it
    story::Flags<Night> nights;       // the story's fact of each night (the rule of the XXX achievement)
    story::Flags<Night> nightScenes;  // a panel of the night's scene was on a page: what the player was shown
    AVector<AString> achievements;        // kn::Achievement::id, in the order given
    AVector<Check> checks;
    AVector<Fight> fights;
    AVector<Taken> choices;               // at every choice of 2+ options and every fight
    AVector<story::Ledger> ledgerAtChoice; // the main ledger as each choice met it, then as the story ended (replays only): what each button changed
    AVector<ChapterCard> chapters;        // in the order met
    AOptional<AString> broken;            // the story threw (a broken invariant, KN_RECALLS): what it said; the play ends there
    AOptional<story::Ledger> atNightDoor; // the ledger at the last page of the hug (ch6Hug), where nightOpens decides her night

    [[nodiscard]] bool saw(Night night) const { return nights.has(night); }
    [[nodiscard]] bool sawScene(Night night) const { return nightScenes.has(night); }
    [[nodiscard]] bool has(story::Moment moment) const { return ledger.moments.has(moment); }
    [[nodiscard]] bool gave(const kn::Achievement& a) const;
    [[nodiscard]] bool endedIn(story::EndingId id) const { return endingId == id; }
    [[nodiscard]] AOptional<const Fight&> fight(AStringView name) const;
    [[nodiscard]] AOptional<const Check&> check(AStringView threshold) const;
    /// The threshold was checked and passed.
    [[nodiscard]] bool passed(Threshold threshold) const;
    /// The bonds at the card of the chapter whose title contains `title` (CABINET), if the playthrough came to it.
    [[nodiscard]] AOptional<story::Bonds> bondsAt(AStringView title) const;
    /// The button texts of `choices`, in order.
    [[nodiscard]] AVector<AString> choiceTexts() const;
};

/// The text of a choice taken, by its id in Playthrough::choices.
const AString& choiceText(uint32_t id);

/// What changed in the ledger from `before` to `after`, one entry per bond that moved («Яра +2»), then the flirts and the
/// strength: what a button gave (Playthrough::ledgerAtChoice).
AVector<AString> ledgerChanges(const story::Ledger& before, const story::Ledger& after);

/// A question about a playthrough: what `measure` counts, what the search climbs to.
using Predicate = std::function<bool(const Playthrough&)>;

/// The words predicates are said in: `measure({ .outcome = saw(Night::KUNI), .among = has(Moment::KUNI_KEPT_PINK_HAIR) })`.
inline Predicate saw(Night night) {
    return [night](const Playthrough& p) { return p.saw(night); };
}
/// A panel of the night's scene was shown (the night's fact and its scene are apart: Playthrough::nightScenes).
inline Predicate sawScene(Night night) {
    return [night](const Playthrough& p) { return p.sawScene(night); };
}
inline Predicate has(story::Moment moment) {
    return [moment](const Playthrough& p) { return p.has(moment); };
}
inline Predicate gave(const kn::Achievement& a) {
    return [&a](const Playthrough& p) { return p.gave(a); };
}
inline Predicate endedIn(story::EndingId id) {
    return [id](const Playthrough& p) { return p.endedIn(id); };
}
inline Predicate passed(Threshold threshold) {
    return [threshold](const Playthrough& p) { return p.passed(threshold); };
}
/// The threshold was checked at all: the playthrough came to it.
inline Predicate checked(Threshold threshold) {
    return [threshold](const Playthrough& p) { return bool(p.check(threshold.name)); };
}
/// «3x»: all three intimate scenes in one playthrough.
inline bool sawThreeNights(const Playthrough& p) { return p.saw(Night::KUNI) && p.saw(Night::YARA) && p.saw(Night::NIKA); }

/// One condition of an outcome that needs several at once (her night: the pink hair, the bond, no daughter, the flirts):
/// what it is, with the predicate the story checks («связь с Куни ≥ 7 (nightBond)»), and the test of it.
struct Gate {
    AString label;
    Predicate pass;
};
/// How many whole playthroughs of the sample at `clickerCps` pass each gate together with all the gates before it: the
/// last one is the outcome itself, the same sample as `measure`.
AVector<size_t> funnel(const AVector<Gate>& gates, double clickerCps = HUMAN_CPS);

/// A choice as the player sees it: the options (a fight's are its outcomes, «⚔ одиночество: победа»), and how many choices
/// of the playthrough came before it.
struct Offer {
    std::span<const AString> options;
    size_t at = 0;
    bool fight = false;   // a fight is offered even with one outcome (a foe he can't beat in time)
};
/// Picks an option of an offer: an index into Offer::options.
using Chooser = std::function<size_t(const Offer&)>;

/// A whole playthrough at `clickerCps`, `choose` deciding every choice of 2+ options and every fight.
Playthrough play(double clickerCps, const Chooser& choose);

/// A route saved in a test: the options taken that were not the first one shown, in order (every fight is listed); every
/// other choice takes its first option. The search prints routes in this format.
using Route = AVector<AString>;
struct Replay {
    Route route;
    Playthrough playthrough;
    AOptional<AString> diverged;   // the route's next option was never offered, or a fight it wins can't be beaten at this pace
};
/// `draws`: the dice a save kept (kn::Director::roll: «🎴n» lines), in order — a saved play draws what it drew then.
Replay replay(const Route& route, double clickerCps = HUMAN_CPS, std::span<const uint32_t> draws = {});

/// N uniform random playthroughs at one pace (seeds 1..N), played once per process on KN_TEST_THREADS threads and shared
/// by every test that asks. N is KN_BALANCE_N (default DEFAULT_N: a Debug run of the suite in a minute and a half).
/// The samples of all paces are paired: playthrough i of each is the same player (seed i). A player draws one number
/// per choice, a fight too, so he makes the same choices at any pace until a fight is beatable at one pace and not at the
/// other: only those playthroughs are played again at another pace, the rest are the HUMAN_CPS ones.
inline constexpr size_t DEFAULT_N = 20'000;
struct Sample {
    double clickerCps = HUMAN_CPS;
    AVector<Playthrough> playthroughs;   // broken ones included (Playthrough::broken)
    double seconds = 0;                  // wall time to play them
    size_t played = 0;                   // played for this pace (the others are the HUMAN_CPS ones, see above)
    [[nodiscard]] size_t whole() const;  // not broken
};
const Sample& sample(double clickerCps = HUMAN_CPS);

struct Measure {
    double clickerCps = HUMAN_CPS;
    Predicate outcome;
    Predicate among = {};   // a conditional share: only the playthroughs where this holds (none: all)
};

/// A share with its 95% Wilson interval: `count` of `of` whole playthroughs (broken ones never count either way).
struct Share {
    double clickerCps = HUMAN_CPS;
    Measure measured;   // what was counted, for a chart drawn next to its tile (BalanceReport.h)
    size_t count = 0;
    size_t of = 0;
    AVector<std::reference_wrapper<const Playthrough>> routes;   // the playthroughs counted
    [[nodiscard]] double percent() const { return of == 0 ? 0 : 100.0 * double(count) / double(of); }
    [[nodiscard]] double lowPercent() const;
    [[nodiscard]] double highPercent() const;
};

/// The share of `outcome` in the sample at `clickerCps`.
Share measure(const Measure& args);
/// … in other playthroughs (Aimed).
Share measure(std::span<const Playthrough> playthroughs, const Measure& args);

/// Players aimed at a saved route: each follows `route` as replay() does, but at every choice takes a random other option
/// with probability `deviation` (a fight too). How many of them still reach the goal says how fragile the road is, where
/// uniform random players never assemble it (the 3x). Player i has seed i + 1, so the sample is the same on every run.
struct Aimed {
    Route route;
    double deviation = 0.1;
    size_t players = 2'000;
    double clickerCps = AUTOCLICKER_CPS;
};
AVector<Playthrough> aimed(const Aimed& args);

/// A climb to a goal for the «possible» claims: random players, then a hill climb over single choices of the best route
/// (each other option tried, the rest played on by the old route) until `score` stops growing or `goal` holds; out of a
/// local top, kicks (iterated local search). Runs on KN_TEST_THREADS threads. Returns the best route and its playthrough.
struct Search {
    double clickerCps = HUMAN_CPS;
    std::function<double(const Playthrough&)> score;
    Predicate goal;
    size_t randomPlayers = 400;
    AOptional<Route> from;   // climb from this route instead of the best random player
    size_t maxRounds = 60;
    size_t kicks = 0;        // out of a local top: this many times a few random changes and a climb from there
    uint64_t seed = 1;
};
struct Found {
    Route route;
    Playthrough playthrough;
    bool reached = false;
};
Found search(const Search& args);

/// A playthrough's route in the saved format.
Route routeOf(const Playthrough& p);
/// A route as C++ lines to paste into GameBalanceRoutes.h.
AString routeAsCode(const Route& route);

/// An environment variable (KN_BALANCE_N, KN_TEST_THREADS…), if it is set.
AOptional<AString> env(AStringView name);

}   // namespace balance
