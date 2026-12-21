#include "Balance.h"

#include <kn/Race.h>
#include <AUI/Traits/strings.h>
#include <story/Entry.h>

#include "story/04_crisis/01_crisis/Images.h"
#include "story/06_finale/01_friday/Images.h"
#include "story/99_endings/jump_nika/Images.h"

#include <magic_enum.hpp>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <deque>
#include <limits>
#include <map>
#include <mutex>
#include <random>
#include <regex>
#include <set>
#include <string_view>
#include <thread>
#include <unordered_map>

namespace balance {

namespace {

using Clock = std::chrono::steady_clock;
using kn::clicks::Outcome;
using story::Bonds;

// ---------------------------------------------------------------------------------------------------------------------
// The texts of the options taken, interned: a playthrough keeps ids, the sample is tens of thousands of them

class Texts {
public:
    uint32_t id(AStringView text) {
        std::unique_lock lock(mMutex);
        const auto [it, fresh] = mIds.try_emplace(AString(text).toStdString(), uint32_t(mTexts.size()));
        if (fresh) mTexts.emplace_back(text);
        return it->second;
    }
    const AString& text(uint32_t id) {
        std::unique_lock lock(mMutex);
        return mTexts[id];   // a deque: the reference stays valid while others are added
    }

private:
    std::mutex mMutex;
    std::unordered_map<std::string, uint32_t> mIds;
    std::deque<AString> mTexts;
};

Texts& texts() {
    static Texts t;
    return t;
}

// ---------------------------------------------------------------------------------------------------------------------
// The threshold checks as the editor writes them under a page («L.bonds.papikBondToYara >= Thresholds::yaraInvite = true»)

/// Every bond by its name in the hints.
constexpr std::array<std::pair<std::string_view, int Bonds::*>, 8> BONDS { {
    { "papikBondToKuni", &Bonds::papikBondToKuni },
    { "papikPerceivesKuniAsDaughter", &Bonds::papikPerceivesKuniAsDaughter },
    { "kunisCharacterDevelopment", &Bonds::kunisCharacterDevelopment },
    { "papikBondToNika", &Bonds::papikBondToNika },
    { "papikBondToYara", &Bonds::papikBondToYara },
    { "papikBondToMei", &Bonds::papikBondToMei },
    { "papikSelfCare", &Bonds::papikSelfCare },
    { "papikOpenToWorld", &Bonds::papikOpenToWorld },
} };

/// The same bonds as the report names them (ledgerChanges), in the order of BONDS.
constexpr std::array<AStringView, 8> BOND_NAMES { "Куни", "«дочка»", "её «я»", "Ника", "Яра", "Мэй", "забота о себе", "мир" };

constexpr std::string_view bondName(int Bonds::*bond) {
    const auto it = std::ranges::find(BONDS, bond, &std::pair<std::string_view, int Bonds::*>::second);
    return it == BONDS.end() ? std::string_view {} : it->first;
}

/// The bond named `name`, 0 if there is no such bond.
int bondValue(const Bonds& b, std::string_view name) {
    const auto it = std::ranges::find(BONDS, name, &std::pair<std::string_view, int Bonds::*>::first);
    return it == BONDS.end() ? 0 : b.*it->second;
}

/// story::yaraCalls(L) names neither the threshold nor the bond: it is papikBondToYara ≥ yaraCall.
struct ThresholdCall {
    std::string_view call;
    Threshold threshold;
    int Bonds::*bond;
};
constexpr ThresholdCall YARA_CALLS { .call = "yaraCalls(", .threshold = KN_THRESHOLD(yaraCall), .bond = &Bonds::papikBondToYara };

/// A check whose KN_IF shows only on the branch that fails it (it returns before any page): its pass is the first page of
/// the scene behind it, with the bond as it was there.
struct QuietCheck {
    Threshold threshold;
    AStringView origin;   // a panel made in this file
    int Bonds::*bond;
};
constexpr std::array QUIET_CHECKS {
    QuietCheck { .threshold = KN_THRESHOLD(nikaVisit), .origin = "05_one_shirt/Nika.cpp", .bond = &Bonds::papikBondToNika },          // c7NikaVisit
    QuietCheck { .threshold = KN_THRESHOLD(yaraCall), .origin = "03_yara_garage/YaraGarage.cpp", .bond = &Bonds::papikBondToYara },   // c7YaraGarage
};

/// The nights as the story keeps them: moments of the ledger, raised where each night begins, and the story's rule of the
/// XXX achievement (99_endings/jump_nika/EpilogueJumpNika.cpp qualifiesForXXX).
constexpr std::array<std::pair<Night, story::Moment>, 2> NIGHT_MOMENTS { {
    { Night::KUNI, story::Moment::KUNI_CAME_TO_PAPIKS_DOOR_AT_NIGHT },   // ch6Night, 04_crisis/01_crisis/Night.cpp
    { Night::YARA, story::Moment::PAPIK_AND_YARA_WENT_HOME },            // her «поеду», 06_finale/01_friday/PartyYara.cpp
} };

bool isQuiet(std::string_view threshold) {
    return std::ranges::any_of(QUIET_CHECKS, [&](const QuietCheck& q) { return q.threshold.name == AStringView(threshold); });
}

/// An editor hint split into the expression and its verdict.
struct Hint {
    std::string expression;
    bool verdict = false;

    [[nodiscard]] bool mentions(std::string_view text) const { return expression.find(text) != std::string::npos; }
};

Hint parse(std::string text) {
    constexpr std::string_view TRUE = " = true", FALSE = " = false";
    const bool verdict = text.ends_with(TRUE);
    for (const auto suffix : { TRUE, FALSE }) {
        if (text.ends_with(suffix)) text.resize(text.size() - suffix.size());
    }
    return { .expression = std::move(text), .verdict = verdict };
}

/// The thresholds an expression is a check of.
AVector<std::string> thresholdsIn(const Hint& hint) {
    static const std::regex NAME(R"((?:Thresholds|T)::(\w+))");
    const auto& e = hint.expression;
    AVector<std::string> names;
    for (std::sregex_iterator it(e.begin(), e.end(), NAME), end; it != end; ++it) names.push_back((*it)[1].str());
    if (hint.mentions(YARA_CALLS.call)) names.emplace_back(AString(YARA_CALLS.threshold.name).toStdString());
    return names;
}

/// The bond an expression checks, empty if none.
std::string bondIn(const Hint& hint) {
    static const std::regex BOND(R"(bonds\.(\w+))");
    if (std::smatch match; std::regex_search(hint.expression, match, BOND)) return match[1].str();
    if (hint.mentions(YARA_CALLS.call)) return std::string(bondName(YARA_CALLS.bond));
    return {};
}

/// Whether the threshold passed: KN_IF(!yaraCalls(L)) co_return … is a plain negation, it passes when it is false.
bool passes(const Hint& hint) {
    const bool negated = hint.expression.starts_with("!") && !hint.mentions("&&") && !hint.mentions("||");
    return hint.verdict != negated;
}

// ---------------------------------------------------------------------------------------------------------------------
// What a play records while the story runs: the ledger (through story::detail::ledgerObserver) and the threshold checks

struct Recorder {
    Playthrough& out;
    const story::Ledger* main = nullptr;   // identity of the first ledger an event is applied to: `Ledger L` of story::start()
    story::Ledger last;                    // as the last `apply` left it (any ledger: a scene may work on a copy)
    std::set<std::string> seenHints;
    std::set<AStringView> quietSeen;

    /// The checks the page shows that were not recorded yet, with the bonds of `before` (the ledger they were made on).
    void checks(const kn::Page& page, const story::Ledger& before) {
        for (const auto& h : page.hints) {
            const auto hint = parse(h.text.toStdString());
            if (!seenHints.insert(hint.expression).second) continue;
            const auto bond = bondIn(hint);
            for (auto& threshold : thresholdsIn(hint)) {
                // a KN_IF of a quiet check guards the failing branch, whichever way it is written (`!yaraCalls(L)`,
                // `bond < T::nikaVisit`): true is the fail. On a pass its scene's own first page is recorded (quietChecks)
                const bool quiet = isQuiet(threshold);
                const bool pass = quiet ? !hint.verdict : passes(hint);
                if (pass && quiet) continue;
                out.checks.push_back({ .threshold = AString(threshold),
                                       .bond = AString(bond),
                                       .value = bond.empty() ? 0 : bondValue(before.bonds, bond),
                                       .pass = pass });
            }
        }
    }

    /// The passes of QUIET_CHECKS: the first page of their scene.
    void quietChecks(const kn::Page& page) {
        for (const auto& q : QUIET_CHECKS) {
            if (quietSeen.contains(q.threshold.name)) continue;
            if (std::ranges::any_of(out.checks, [&](const Check& c) { return c.threshold == q.threshold.name; })) continue;   // failed: its page is the quiet branch
            if (!std::ranges::any_of(page.panels, [&](const kn::Panel& p) { return p.origin.contains(q.origin); })) continue;
            quietSeen.insert(q.threshold.name);
            out.checks.push_back({ .threshold = AString(q.threshold.name), .bond = AString(bondName(q.bond)), .value = last.bonds.*q.bond, .pass = true });
        }
    }

    /// The nights by the story's own facts: its moments (NIGHT_MOMENTS).
    void nights(const story::Ledger& L) {
        for (const auto& [night, moment] : NIGHT_MOMENTS) {
            if (L.moments.has(moment)) out.nights.add(night);
        }
    }

    /// What the player was shown of each night: the first panel of its scene; Nika's night is her scene, it has no moment of
    /// its own.
    void nightScenes(const kn::Page& page) {
        static const std::array<std::pair<Night, AStringView>, 3> NIGHT_ART { {
            { Night::KUNI, story::img::crisis::night_door_close.id },     // she in the doorway of his bedroom, knees up
            { Night::YARA, story::img::friday::yn_door.id },               // his door, the phone face down: all her night shows (the owner, 2026-12-21)
            { Night::NIKA, story::img::jump_nika::e_nika_dark_loom.id },  // she is over him in the dark: the night has begun
        } };
        for (const auto& panel : page.panels) {
            for (const auto& [night, id] : NIGHT_ART) {
                if (!panel.bg.startsWith(id)) continue;
                out.nightScenes.add(night);
                if (night == Night::NIKA) out.nights.add(night);
            }
        }
    }

    /// The ledger where nightOpens decides: the hug's last page is right before it (04_crisis/01_crisis/Chapter6.cpp).
    void nightDoor(const kn::Page& page) {
        constexpr AStringView HUG = "01_crisis/Hug.cpp";
        if (std::ranges::any_of(page.panels, [&](const kn::Panel& p) { return p.origin.contains(HUG); })) out.atNightDoor = out.ledger;
    }

    void chapterCard(const kn::Page& page) {
        const auto& title = page.chapterTitle;
        if (!title) return;
        if (!out.chapters.empty() && out.chapters.back().title == *title) return;
        out.chapters.push_back({ .title = *title, .bonds = out.ledger.bonds });
    }

    /// Everything a step of the story shows.
    void step(const kn::StepResult& r, const kn::Page& page) {
        for (const auto& a : r.achievements) out.achievements.emplace_back(a.id);
        checks(page, last);
        quietChecks(page);
        nights(out.ledger);
        nightScenes(page);
        nightDoor(page);
        chapterCard(page);
    }
};

/// The recorder of the play on this thread: ledgerObserver is a plain function, it finds the play here.
thread_local Recorder* gRecording = nullptr;

void observe(const story::Ledger& L) {
    auto* r = gRecording;
    if (!r) return;
    if (kn::Director::running()) r->checks(kn::Director::current().page(), r->last);   // made before this event
    if (!r->main) r->main = &L;
    r->last = L;
    if (r->main == &L) r->out.ledger = L;
}

/// The observer is a plain global: set from the thread that starts the plays, before any worker runs.
void observeLedgers() { story::detail::ledgerObserver = &observe; }

struct RecordingGuard {
    Recorder* previous;
    explicit RecordingGuard(Recorder& r) : previous(std::exchange(gRecording, &r)) {}
    ~RecordingGuard() { gRecording = previous; }
};

// ---------------------------------------------------------------------------------------------------------------------
// A choice as the player sees it: the options and the index the director takes for each

struct Option {
    AString text;
    uint32_t index;   // for kn::Director::choose
};

/// The options a choice offers, and the fight they decide if it is a clicker.
struct Choice {
    AVector<Option> options;
    AOptional<Fight> fight;
};

/// A clicker's outcomes as buttons: knocked down if he can't beat the foe in time, else win (or the sequel's two) or give up.
AVector<Option> fightOptions(const kn::ClickerArgs& clicker, bool beatable) {
    const auto name = "⚔ " + clicker.name + ": ";
    if (!beatable) return { { name + "не успел, сбит с ног", uint32_t(Outcome::GAVE_UP) } };
    const Option giveUp { name + "«" + clicker.giveUp + "»", uint32_t(Outcome::GAVE_UP) };
    if (clicker.sequel) {
        // the sequel's buttons are in its coroutine, not in the args: named by what they choose
        return { { name + "победа → в бой", uint32_t(Outcome::FIGHT_ON) }, { name + "победа → отступил", uint32_t(Outcome::BACK_DOWN) }, giveUp };
    }
    return { { name + "победа", uint32_t(Outcome::WON) }, giveUp };
}

/// A race is a minigame, not buttons: she comes first, in the middle or last, a race of a minute and a half at 60 fps.
AVector<Option> raceOptions() {
    constexpr unsigned FRAMES = 5'400;
    return { { "🏁 гонка: первая", kn::kart::encode({ .first = true, .frames = FRAMES }) },
             { "🏁 гонка: в середине", kn::kart::encode({ .frames = FRAMES }) },
             { "🏁 гонка: последняя", kn::kart::encode({ .last = true, .frames = FRAMES }) } };
}

AVector<Option> buttonOptions(const kn::Director& d) {
    AVector<Option> out;
    for (size_t i = 0; i < d.options().size(); ++i) out.push_back({ d.options()[i], uint32_t(i) });
    return out;
}

Choice choiceAt(const kn::Director& d, double cps, int yaraBond) {
    const auto& style = d.choiceStyle();
    if (const auto& clicker = style.clicker) {
        Fight fight { .name = clicker->name,
                      .hp = clicker->totalStats().hp,
                      .damage = clicker->damage,
                      .timeLimit = clicker->timeLimit,
                      .yaraBond = yaraBond };
        fight.beatable = fight.beatableAt(cps);
        return { .options = fightOptions(*clicker, fight.beatable), .fight = std::move(fight) };
    }
    if (style.race) return { .options = raceOptions() };
    return { .options = buttonOptions(d) };
}

AOptional<story::EndingId> endingIdOf(AStringView key) {
    for (const auto id : magic_enum::enum_values<story::EndingId>()) {
        if (kn::endingKey(story::endingArgs(id)) == key) return id;
    }
    return std::nullopt;
}

/// The index for kn::Director::choose at a choice: the one option of a choice that is not one, else `choose`'s.
uint32_t decide(Playthrough& p, Choice choice, const Chooser& choose) {
    const auto& options = choice.options;
    if (options.size() < 2 && !choice.fight) return options.empty() ? 0 : options.front().index;
    AVector<AString> shown;
    for (const auto& o : options) shown.push_back(o.text);
    const size_t i = std::min(choose({ .options = shown, .at = p.choices.size(), .fight = bool(choice.fight) }), options.size() - 1);
    p.choices.push_back({ .text = texts().id(shown[i]), .index = uint16_t(i), .options = uint16_t(options.size()), .fight = bool(choice.fight) });
    if (auto& fight = choice.fight) {
        fight->outcome = Outcome(options[i].index);
        p.fights.push_back(*std::move(fight));
    }
    return options[i].index;
}

Playthrough playOn(double cps, const Chooser& choose, bool ledgerAtChoices, std::span<const uint32_t> draws) {
    Playthrough p { .clickerCps = cps };
    Recorder recorder { .out = p };
    RecordingGuard guard(recorder);
    kn::Director d;
    size_t draw = 0;
    if (!draws.empty()) d.setDrawSource([&](uint32_t) { return draw < draws.size() ? draws[draw++] : 0; });   // the dice a save kept
    try {
        for (auto r = d.start(story::start);;) {
            recorder.step(r, d.page());
            switch (r.wait) {
                case kn::Wait::CLICK: r = d.advance(); continue;
                case kn::Wait::CHOICE: {
                    auto choice = choiceAt(d, cps, recorder.last.bonds.papikBondToYara);
                    if (ledgerAtChoices && (choice.options.size() >= 2 || choice.fight)) p.ledgerAtChoice.push_back(p.ledger);   // as the choice meets it
                    r = d.choose(decide(p, std::move(choice), choose));
                    continue;
                }
                case kn::Wait::ENDING:
                    p.ending = kn::endingKey(d.ending());
                    p.endingId = endingIdOf(p.ending);
                    return p;
                case kn::Wait::MENU: p.ending = "(меню)"; return p;
                default: p.ending = "(конец без карточки)"; return p;
            }
        }
    } catch (const std::exception& e) {
        p.ending = "(сломано)";
        p.broken = AString(e.what());
    }
    return p;
}

Playthrough playOne(double cps, const Chooser& choose, bool ledgerAtChoices = false, std::span<const uint32_t> draws = {}) {
    auto p = playOn(cps, choose, ledgerAtChoices, draws);
    if (!p.ledgerAtChoice.empty()) p.ledgerAtChoice.push_back(p.ledger);   // as the story ended
    return p;
}

size_t threads() {
    if (const auto t = env("KN_TEST_THREADS")) return size_t(std::max(1, t->toInt().valueOr(0)));
    return std::max(1u, std::thread::hardware_concurrency() / 2);
}

/// f(i) for every i < n on threads(); results in order of i.
template <typename F>
auto parallel(size_t n, F&& f) {
    AVector<decltype(f(size_t(0)))> out(n);
    std::atomic<size_t> next = 0;
    {
        AVector<std::jthread> workers;
        for (size_t t = 0; t < std::min(threads(), n); ++t) {
            workers.emplace_back([&] {
                for (size_t i; (i = next++) < n;) out[i] = f(i);
            });
        }
    }   // joined
    return out;
}

Chooser uniform(uint64_t seed) {
    return [rng = _new<std::mt19937_64>(seed)](const Offer& offer) { return size_t((*rng)() % offer.options.size()); };
}

/// The 95% Wilson interval of `count` of `of`, in percent.
struct Interval {
    double low = 0;
    double high = 0;
};
Interval wilson(size_t count, size_t of) {
    if (of == 0) return {};
    constexpr double Z = 1.96;
    const double n = double(of);
    const double p = double(count) / n;
    const double centre = p + Z * Z / (2 * n);
    const double spread = Z * std::sqrt(p * (1 - p) / n + Z * Z / (4 * n * n));
    const auto bound = [&](double edge) { return std::clamp(100.0 * edge / (1 + Z * Z / n), 0.0, 100.0); };
    return { .low = bound(centre - spread), .high = bound(centre + spread) };
}

size_t sampleSize() {
    if (const auto n = env("KN_BALANCE_N")) return size_t(std::max(1, n->toInt().valueOr(0)));
    return DEFAULT_N;
}

/// The HUMAN_CPS sample: every player plays.
Sample playEveryone(double clickerCps) {
    const size_t n = sampleSize();
    return { .clickerCps = clickerCps, .playthroughs = parallel(n, [&](size_t i) { return playOne(clickerCps, uniform(i + 1)); }), .played = n };
}

/// Another pace: the same players, only those who met a fight beatable at one pace and not at the other play again.
Sample pairedWith(const Sample& human, double clickerCps) {
    const auto differs = [&](const Playthrough& p) {
        return std::ranges::any_of(p.fights, [&](const Fight& f) { return f.beatableAt(HUMAN_CPS) != f.beatableAt(clickerCps); });
    };
    AVector<size_t> again;
    for (size_t i = 0; i < human.playthroughs.size(); ++i) {
        if (differs(human.playthroughs[i])) again.push_back(i);
    }
    Sample s { .clickerCps = clickerCps, .playthroughs = human.playthroughs, .played = again.size() };
    for (auto& p : s.playthroughs) p.clickerCps = clickerCps;
    auto replayed = parallel(again.size(), [&](size_t k) { return playOne(clickerCps, uniform(again[k] + 1)); });
    for (size_t k = 0; k < again.size(); ++k) s.playthroughs[again[k]] = std::move(replayed[k]);
    return s;
}

// ---------------------------------------------------------------------------------------------------------------------
// The search (balance::search): a hill climb over single choices with kicks out of local tops

class Climb {
public:
    explicit Climb(const Search& args) : mArgs(args), mSeeds(args.seed * 1'000'003) {}

    Found run() {
        auto best = climb(start());
        for (size_t kick = 0; kick < mArgs.kicks && !reached(best.p); ++kick) {
            auto climbed = climb(kicked(best.p));
            if (climbed.score > best.score) best = std::move(climbed);
        }
        const bool goal = reached(best.p);
        return { .route = routeOf(best.p), .playthrough = std::move(best.p), .reached = goal };
    }

private:
    struct Scored {
        Playthrough p;
        double score = 0;
    };

    const Search& mArgs;
    uint64_t mSeeds;

    /// The next `n` seeds, the first of them returned.
    uint64_t seeds(size_t n) { return std::exchange(mSeeds, mSeeds + n); }

    Scored scored(Playthrough p) const {
        const double s = p.broken ? -1e18 : mArgs.score(p);
        return { std::move(p), s };
    }

    bool reached(const Playthrough& p) const { return !p.broken && mArgs.goal(p); }

    static Scored topOf(AVector<Scored> tried) { return std::move(*std::ranges::max_element(tried, {}, &Scored::score)); }

    /// The route to climb from: the given one, or the best random player.
    Scored start() {
        if (mArgs.from) return scored(replay(*mArgs.from, mArgs.clickerCps).playthrough);
        const uint64_t from = seeds(mArgs.randomPlayers);
        return topOf(parallel(mArgs.randomPlayers, [&](size_t i) { return scored(playOne(mArgs.clickerCps, uniform(from + i))); }));
    }

    /// `base` with some of its choices changed (at → option): before the first change it is replayed exactly; after it the
    /// positions drift, so a choice takes an option the base took somewhere, else a random one.
    Scored variant(const Playthrough& base, const std::map<size_t, uint16_t>& flips, uint64_t seed) const {
        std::set<uint32_t> taken;
        for (const auto& c : base.choices) taken.insert(c.text);
        std::mt19937_64 rng(seed);
        const size_t first = flips.empty() ? base.choices.size() : flips.begin()->first;
        return scored(playOne(mArgs.clickerCps, [&](const Offer& offer) -> size_t {
            if (offer.at < first) return base.choices[offer.at].index;
            if (const auto it = flips.find(offer.at); it != flips.end()) return it->second % offer.options.size();
            for (size_t o = 0; o < offer.options.size(); ++o) {
                if (taken.contains(texts().id(offer.options[o]))) return o;
            }
            return size_t(rng() % offer.options.size());
        }));
    }

    /// Every other option of every choice of the best route, the best of them taken while it raises the score.
    Scored climb(Scored best) {
        for (size_t round = 0; round < mArgs.maxRounds && !reached(best.p); ++round) {
            AVector<std::pair<size_t, uint16_t>> candidates;
            for (size_t k = 0; k < best.p.choices.size(); ++k) {
                for (uint16_t j = 0; j < best.p.choices[k].options; ++j) {
                    if (j != best.p.choices[k].index) candidates.emplace_back(k, j);
                }
            }
            const uint64_t from = seeds(candidates.size());
            auto tried = parallel(candidates.size(), [&](size_t i) { return variant(best.p, { candidates[i] }, from + i); });
            auto top = std::ranges::max_element(tried, {}, &Scored::score);
            if (top == tried.end() || top->score <= best.score) break;   // a local top
            best = std::move(*top);
        }
        return best;
    }

    /// Out of a local top: the best of a few kicks (a few choices changed at random).
    Scored kicked(const Playthrough& top) {
        constexpr size_t KICKS = 32, FLIPS = 3;
        const uint64_t from = seeds(KICKS);
        return topOf(parallel(KICKS, [&](size_t i) {
            std::mt19937_64 rng(from + i);
            std::map<size_t, uint16_t> flips;
            for (size_t f = 0; f < FLIPS && !top.choices.empty(); ++f) {
                const size_t at = rng() % top.choices.size();
                flips[at] = uint16_t(rng() % std::max<uint16_t>(1, top.choices[at].options));
            }
            return variant(top, flips, rng());
        }));
    }
};

}   // namespace

// ---------------------------------------------------------------------------------------------------------------------

AOptional<AString> env(AStringView name) {
    const char* value = std::getenv(AString(name).toStdString().c_str());
    if (!value) return std::nullopt;
    return AString(value);
}

bool Playthrough::gave(const kn::Achievement& a) const {
    return std::ranges::any_of(achievements, [&](const AString& id) { return id == a.id; });
}

AOptional<const Fight&> Playthrough::fight(AStringView name) const {
    const auto it = std::ranges::find_if(fights, [&](const Fight& f) { return f.name == name; });
    if (it == fights.end()) return std::nullopt;
    return *it;
}

AOptional<const Check&> Playthrough::check(AStringView threshold) const {
    const auto it = std::ranges::find_if(checks, [&](const Check& c) { return c.threshold == threshold; });
    if (it == checks.end()) return std::nullopt;
    return *it;
}

bool Playthrough::passed(Threshold threshold) const {
    const auto c = check(threshold.name);
    return c && c->pass;
}

AOptional<story::Bonds> Playthrough::bondsAt(AStringView title) const {
    const auto it = std::ranges::find_if(chapters, [&](const ChapterCard& c) { return c.title.contains(title); });
    if (it == chapters.end()) return std::nullopt;
    return it->bonds;
}

AVector<AString> Playthrough::choiceTexts() const {
    AVector<AString> out;
    for (const auto& c : choices) out.push_back(choiceText(c.text));
    return out;
}

const AString& choiceText(uint32_t id) { return texts().text(id); }

AVector<AString> ledgerChanges(const story::Ledger& before, const story::Ledger& after) {
    AVector<AString> out;
    for (size_t i = 0; i < BONDS.size(); ++i) {
        const int d = after.bonds.*(BONDS[i].second) - before.bonds.*(BONDS[i].second);
        if (d != 0) out.push_back("{} {:+}"_format(BOND_NAMES[i], d));
    }
    if (after.flirts != before.flirts) out.push_back("флирт {:+}"_format(after.flirts - before.flirts));
    if (after.strength != before.strength) out.push_back("силы {:+}"_format(after.strength - before.strength));
    return out;
}

Playthrough play(double clickerCps, const Chooser& choose) {
    observeLedgers();
    return playOne(clickerCps, choose);
}

Replay replay(const Route& route, double clickerCps, std::span<const uint32_t> draws) {
    observeLedgers();
    size_t next = 0;
    AOptional<AString> diverged;
    auto p = playOne(clickerCps, [&](const Offer& offer) -> size_t {
        if (next < route.size()) {
            if (const auto it = std::ranges::find(offer.options, route[next]); it != offer.options.end()) {
                ++next;
                return size_t(it - offer.options.begin());
            }
        }
        if (offer.fight && !diverged) {
            AString shown;
            for (const auto& o : offer.options) shown += (shown.empty() ? "«" : ", «") + o + "»";
            diverged = "at {} cps the fight offers {}, the route wants «{}»"_format(clickerCps, shown, next < route.size() ? route[next] : AString("(nothing)"));
        }
        return 0;
    }, true, draws);
    if (!diverged && next < route.size()) diverged = "the route's «{}» was never offered"_format(route[next]);
    return { .route = route, .playthrough = std::move(p), .diverged = std::move(diverged) };
}

size_t Sample::whole() const { return size_t(std::ranges::count_if(playthroughs, [](const Playthrough& p) { return !p.broken; })); }

const Sample& sample(double clickerCps) {
    static std::recursive_mutex mutex;   // a paired sample asks for the HUMAN_CPS one under the lock
    static std::map<double, Sample> samples;
    std::unique_lock lock(mutex);
    if (const auto it = samples.find(clickerCps); it != samples.end()) return it->second;
    observeLedgers();
    const auto start = Clock::now();
    auto s = clickerCps == HUMAN_CPS ? playEveryone(clickerCps) : pairedWith(sample(HUMAN_CPS), clickerCps);
    s.seconds = std::chrono::duration<double>(Clock::now() - start).count();
    return samples.emplace(clickerCps, std::move(s)).first->second;
}

double Share::lowPercent() const { return wilson(count, of).low; }
double Share::highPercent() const { return wilson(count, of).high; }

Share measure(const Measure& args) { return measure(sample(args.clickerCps).playthroughs, args); }

Share measure(std::span<const Playthrough> playthroughs, const Measure& args) {
    Share share { .clickerCps = args.clickerCps, .measured = args };
    for (const auto& p : playthroughs) {
        if (p.broken || (args.among && !args.among(p))) continue;
        ++share.of;
        if (!args.outcome(p)) continue;
        ++share.count;
        share.routes.emplace_back(p);
    }
    return share;
}

AVector<Playthrough> aimed(const Aimed& args) {
    observeLedgers();
    return parallel(args.players, [&](size_t i) {
        std::mt19937_64 rng(i + 1);
        size_t next = 0;
        return playOne(args.clickerCps, [&](const Offer& offer) -> size_t {
            const auto onRoute = [&]() -> size_t {
                if (next >= args.route.size()) return 0;
                const auto it = std::ranges::find(offer.options, args.route[next]);
                if (it == offer.options.end()) return 0;   // not a step of the route: its first option, as replay() takes
                ++next;
                return size_t(it - offer.options.begin());
            }();
            if (offer.options.size() < 2 || std::uniform_real_distribution<>()(rng) >= args.deviation) return onRoute;
            // a random option other than the route's
            const size_t other = std::uniform_int_distribution<size_t>(0, offer.options.size() - 2)(rng);
            return other < onRoute ? other : other + 1;
        });
    });
}

AVector<size_t> funnel(const AVector<Gate>& gates, double clickerCps) {
    AVector<size_t> passing(gates.size(), 0);
    for (const auto& p : sample(clickerCps).playthroughs) {
        if (p.broken) continue;
        for (size_t g = 0; g < gates.size() && gates[g].pass(p); ++g) ++passing[g];
    }
    return passing;
}

Route routeOf(const Playthrough& p) {
    Route out;
    for (const auto& c : p.choices) {
        if (c.index != 0 || c.fight) out.push_back(choiceText(c.text));
    }
    return out;
}

AString routeAsCode(const Route& route) {
    AString out;
    for (const auto& r : route) {
        AString escaped;
        for (const auto c : r) {
            if (c == '"' || c == '\\') escaped += '\\';
            escaped += c;
        }
        out += "    \"" + escaped + "\",\n";
    }
    return out;
}

Found search(const Search& args) {
    observeLedgers();
    return Climb(args).run();
}

}   // namespace balance
