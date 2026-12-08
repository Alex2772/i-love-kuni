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
#include <cstring>
#include <deque>
#include <map>
#include <mutex>
#include <random>
#include <regex>
#include <set>
#include <thread>
#include <unordered_map>

namespace balance {

namespace {

using Clock = std::chrono::steady_clock;
using kn::clicks::Outcome;

// ---------------------------------------------------------------------------------------------------------------------
// The texts of the options taken, interned: a playthrough keeps ids, the sample is tens of thousands of them

class Texts {
public:
    uint32_t id(const AString& text) {
        std::unique_lock lock(mMutex);
        const auto [it, fresh] = mIds.try_emplace(text.toStdString(), uint32_t(mTexts.size()));
        if (fresh) mTexts.push_back(text);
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
// What a play records while the story runs: the ledger (through story::detail::ledgerObserver) and the threshold checks

/// The thresholds an editor hint («L.bonds.papikBondToYara >= Thresholds::yaraInvite = true») is a check of.
std::vector<AString> thresholdsIn(const std::string& expression) {
    static const std::regex NAME(R"((?:Thresholds|T)::(\w+))");
    std::vector<AString> names;
    for (std::sregex_iterator it(expression.begin(), expression.end(), NAME), end; it != end; ++it) names.emplace_back((*it)[1].str());
    if (expression.find("yaraCalls(") != std::string::npos) names.emplace_back("yaraCall");   // ch7::yaraCalls
    return names;
}

int bondValue(const story::Bonds& b, const std::string& name) {
    const std::map<std::string, int> values {
        { "papikBondToKuni", b.papikBondToKuni }, { "papikPerceivesKuniAsDaughter", b.papikPerceivesKuniAsDaughter },
        { "kunisCharacterDevelopment", b.kunisCharacterDevelopment }, { "papikBondToNika", b.papikBondToNika },
        { "papikBondToYara", b.papikBondToYara }, { "papikBondToMei", b.papikBondToMei },
        { "papikSelfCare", b.papikSelfCare }, { "papikOpenToWorld", b.papikOpenToWorld },
    };
    const auto it = values.find(name);
    return it == values.end() ? 0 : it->second;
}

struct Recorder {
    Playthrough& out;
    const story::Ledger* main = nullptr;   // the first ledger an event is applied to: `Ledger L` of story::start()
    story::Ledger last;                    // as the last `apply` left it (any ledger: a scene may work on a copy)
    std::set<std::string> seenHints;

    /// The checks the page shows that were not recorded yet, with the bonds of `before` (the ledger they were made on).
    void checks(const kn::Page& page, const story::Ledger& before) {
        static const std::regex BOND(R"(bonds\.(\w+))");
        for (const auto& hint : page.hints) {
            auto text = hint.text.toStdString();
            const bool pass = text.ends_with(" = true");
            for (const char* verdict : { " = true", " = false" }) {
                if (text.ends_with(verdict)) text.resize(text.size() - std::strlen(verdict));
            }
            if (!seenHints.insert(text).second) continue;
            std::smatch match;
            // ch7::yaraCalls(L) names no bond: it is papikBondToYara ≥ yaraCall
            const std::string bond = std::regex_search(text, match, BOND) ? match[1].str() : text.find("yaraCalls(") != std::string::npos ? "papikBondToYara" : "";
            // KN_IF(!yaraCalls(L)) co_return …: a plain negation passes the threshold when it is false
            const bool negated = text.starts_with("!") && text.find("&&") == std::string::npos && text.find("||") == std::string::npos;
            for (auto& threshold : thresholdsIn(text)) {
                // a KN_IF on the quiet branch only, its scene's own first page is the pass (see scenes below)
                if (pass != negated && std::ranges::any_of(QUIET_CHECKS, [&](const QuietCheck& q) { return q.threshold == threshold; })) continue;
                out.checks.push_back({ .threshold = std::move(threshold),
                                       .bond = AString(bond),
                                       .value = bond.empty() ? 0 : bondValue(before.bonds, bond),
                                       .pass = pass != negated });
            }
        }
    }

    /// A check whose KN_IF shows only on the branch that fails it (it returns before any page): its pass is the first page of
    /// the scene behind it, with the bond as it was there.
    struct QuietCheck {
        AStringView threshold;
        AStringView origin;   // a panel made in this file
        int story::Bonds::*bond;
        AStringView bondName;
    };
    static constexpr std::array QUIET_CHECKS {
        QuietCheck { "nikaVisit", "05_one_shirt/Nika.cpp", &story::Bonds::papikBondToNika, "papikBondToNika" },      // c7NikaVisit
        QuietCheck { "yaraCall", "03_yara_garage/YaraGarage.cpp", &story::Bonds::papikBondToYara, "papikBondToYara" },   // c7YaraGarage
    };
    std::set<AStringView> scenesSeen;
    void scenes(const kn::Page& page) {
        for (const auto& sc : QUIET_CHECKS) {
            if (scenesSeen.contains(sc.threshold)) continue;
            if (!std::ranges::any_of(page.panels, [&](const kn::Panel& p) { return p.origin.contains(sc.origin); })) continue;
            scenesSeen.insert(sc.threshold);
            out.checks.push_back({ .threshold = AString(sc.threshold), .bond = AString(sc.bondName), .value = last.bonds.*sc.bond, .pass = true });
        }
    }

    void nights(const kn::Page& page) {
        static const std::array<std::pair<Night, AStringView>, 3> NIGHT_ART { {
            { Night::KUNI, story::img::crisis::night_hand.id },
            { Night::YARA, story::img::friday::yn_pov_kiss.id },
            { Night::NIKA, story::img::jump_nika::e_nika_pov_kiss.id },
        } };
        for (const auto& panel : page.panels) {
            for (const auto& [night, id] : NIGHT_ART) {
                if (panel.bg.startsWith(id)) out.nights.add(night);
            }
        }
    }
};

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

std::vector<Option> optionsOf(const kn::Director& d, double cps, AOptional<Fight>& fight) {
    const auto& style = d.choiceStyle();
    if (const auto& clicker = style.clicker) {
        const auto foe = clicker->totalStats();
        fight = Fight { .name = clicker->name, .hp = foe.hp, .damage = clicker->damage, .timeLimit = clicker->timeLimit,
                        .yaraBond = gRecording->last.bonds.papikBondToYara };
        fight->beatable = fight->beatableAt(cps);
        const auto name = "⚔ " + clicker->name + ": ";
        if (!fight->beatable) return { { name + "не успел, сбит с ног", uint32_t(Outcome::GAVE_UP) } };
        const Option giveUp { name + "«" + clicker->giveUp + "»", uint32_t(Outcome::GAVE_UP) };
        if (const auto& sequel = clicker->sequel) {
            return { { name + "победа → «" + sequel->fight + "»", uint32_t(Outcome::FIGHT_ON) },
                     { name + "победа → «" + sequel->backDown + "»", uint32_t(Outcome::BACK_DOWN) }, giveUp };
        }
        return { { name + "победа", uint32_t(Outcome::WON) }, giveUp };
    }
    if (style.race) {
        // a minigame, not buttons: she comes first, in the middle or last, a race of a minute and a half at 60 fps
        constexpr unsigned FRAMES = 5'400;
        return { { "🏁 гонка: первая", kn::kart::encode({ .first = true, .frames = FRAMES }) },
                 { "🏁 гонка: в середине", kn::kart::encode({ .frames = FRAMES }) },
                 { "🏁 гонка: последняя", kn::kart::encode({ .last = true, .frames = FRAMES }) } };
    }
    std::vector<Option> out;
    for (size_t i = 0; i < d.options().size(); ++i) out.push_back({ d.options()[i], uint32_t(i) });
    return out;
}

Playthrough playOne(double cps, const Chooser& choose) {
    Playthrough p { .clickerCps = cps };
    Recorder recorder { .out = p };
    RecordingGuard guard(recorder);
    kn::Director d;
    const auto take = [&](const kn::StepResult& r) {
        for (const auto& a : r.achievements) p.achievements.emplace_back(a.id);
        recorder.checks(d.page(), recorder.last);
        recorder.scenes(d.page());
        recorder.nights(d.page());
        if (const auto& title = d.page().chapterTitle; title && (p.chapters.empty() || p.chapters.back().first != *title)) {
            p.chapters.emplace_back(*title, p.ledger.bonds);
        }
    };
    try {
        auto r = d.start(story::start);
        for (;;) {
            take(r);
            switch (r.wait) {
                case kn::Wait::CLICK: r = d.advance(); continue;
                case kn::Wait::CHOICE: {
                    AOptional<Fight> fight;
                    const auto options = optionsOf(d, cps, fight);
                    if (options.size() < 2 && !fight) {
                        r = d.choose(options.empty() ? 0 : options.front().index);
                        continue;
                    }
                    std::vector<AString> shown;
                    for (const auto& o : options) shown.push_back(o.text);
                    const size_t i = std::min(choose({ .options = shown, .at = p.choices.size(), .fight = bool(fight) }), options.size() - 1);
                    p.choices.push_back({ .text = texts().id(shown[i]), .index = uint16_t(i), .options = uint16_t(options.size()), .fight = bool(fight) });
                    if (fight) {
                        fight->outcome = Outcome(options[i].index);
                        p.fights.push_back(*std::move(fight));
                    }
                    r = d.choose(options[i].index);
                    continue;
                }
                case kn::Wait::ENDING:
                    p.ending = kn::endingKey(d.ending());
                    for (const auto id : magic_enum::enum_values<story::EndingId>()) {
                        if (kn::endingKey(story::endingArgs(id)) == p.ending) p.endingId = id;
                    }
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

size_t threads() {
    if (const char* t = std::getenv("KN_TEST_THREADS")) return std::max(1, std::atoi(t));
    return std::max(1u, std::thread::hardware_concurrency() / 2);
}

/// f(i) for every i < n on threads(); results in order of i.
template <typename F>
auto parallel(size_t n, F&& f) {
    std::vector<decltype(f(size_t(0)))> out(n);
    std::atomic<size_t> next = 0;
    std::vector<std::jthread> workers;
    for (size_t t = 0; t < std::min(threads(), n); ++t) {
        workers.emplace_back([&] {
            for (size_t i; (i = next++) < n;) out[i] = f(i);
        });
    }
    workers.clear();   // joined
    return out;
}

Chooser uniform(uint64_t seed) {
    return [rng = std::make_shared<std::mt19937_64>(seed)](const Offer& offer) { return size_t((*rng)() % offer.options.size()); };
}

double wilson(size_t count, size_t of, double sign) {
    if (of == 0) return 0;
    constexpr double Z = 1.96;
    const double n = double(of);
    const double p = double(count) / n;
    const double centre = p + Z * Z / (2 * n);
    const double spread = Z * std::sqrt(p * (1 - p) / n + Z * Z / (4 * n * n));
    return std::clamp(100.0 * (centre + sign * spread) / (1 + Z * Z / n), 0.0, 100.0);
}

}   // namespace

// ---------------------------------------------------------------------------------------------------------------------

bool Playthrough::gave(const kn::Achievement& a) const { return std::ranges::count(achievements, AString(a.id)) > 0; }

const Fight* Playthrough::fight(AStringView name) const {
    const auto it = std::ranges::find_if(fights, [&](const Fight& f) { return f.name == name; });
    return it == fights.end() ? nullptr : &*it;
}

const Check* Playthrough::check(AStringView threshold) const {
    const auto it = std::ranges::find_if(checks, [&](const Check& c) { return c.threshold == threshold; });
    return it == checks.end() ? nullptr : &*it;
}

AOptional<story::Bonds> Playthrough::bondsAt(AStringView title) const {
    const auto it = std::ranges::find_if(chapters, [&](const auto& c) { return c.first.contains(title); });
    if (it == chapters.end()) return std::nullopt;
    return it->second;
}

std::vector<AString> Playthrough::choiceTexts() const {
    std::vector<AString> out;
    for (const auto& c : choices) out.push_back(choiceText(c.text));
    return out;
}

const AString& choiceText(uint32_t id) { return texts().text(id); }

Playthrough play(double clickerCps, const Chooser& choose) {
    observeLedgers();
    return playOne(clickerCps, choose);
}

Replay replay(const Route& route, double clickerCps) {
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
    });
    if (!diverged && next < route.size()) diverged = "the route's «{}» was never offered"_format(route[next]);
    return { .playthrough = std::move(p), .diverged = std::move(diverged) };
}

size_t Sample::whole() const { return size_t(std::ranges::count_if(playthroughs, [](const Playthrough& p) { return !p.broken; })); }

const Sample& sample(double clickerCps) {
    static std::recursive_mutex mutex;
    static std::map<double, Sample> samples;
    std::unique_lock lock(mutex);
    if (const auto it = samples.find(clickerCps); it != samples.end()) return it->second;
    observeLedgers();
    const auto start = Clock::now();
    Sample s { .clickerCps = clickerCps };
    if (clickerCps == HUMAN_CPS) {
        const char* env = std::getenv("KN_BALANCE_N");
        const size_t n = env ? size_t(std::max(1, std::atoi(env))) : DEFAULT_N;
        s.playthroughs = parallel(n, [&](size_t i) { return playOne(clickerCps, uniform(i + 1)); });
        s.played = n;
    } else {
        // the same players: only those who met a fight beatable at one pace and not at the other play again
        const auto& human = sample(HUMAN_CPS).playthroughs;
        const auto differs = [&](const Playthrough& p) {
            return std::ranges::any_of(p.fights, [&](const Fight& f) { return f.beatableAt(HUMAN_CPS) != f.beatableAt(clickerCps); });
        };
        std::vector<size_t> again;
        for (size_t i = 0; i < human.size(); ++i) {
            if (differs(human[i])) again.push_back(i);
        }
        s.playthroughs = human;
        for (auto& p : s.playthroughs) p.clickerCps = clickerCps;
        auto replayed = parallel(again.size(), [&](size_t k) { return playOne(clickerCps, uniform(again[k] + 1)); });
        for (size_t k = 0; k < again.size(); ++k) s.playthroughs[again[k]] = std::move(replayed[k]);
        s.played = again.size();
    }
    s.seconds = std::chrono::duration<double>(Clock::now() - start).count();
    return samples.emplace(clickerCps, std::move(s)).first->second;
}

double Share::lowPercent() const { return wilson(count, of, -1); }
double Share::highPercent() const { return wilson(count, of, +1); }

Share measure(const Measure& args) {
    const auto& s = sample(args.clickerCps);
    Share share { .clickerCps = args.clickerCps };
    for (const auto& p : s.playthroughs) {
        if (p.broken || (args.among && !args.among(p))) continue;
        ++share.of;
        if (!args.outcome(p)) continue;
        ++share.count;
        share.routes.emplace_back(p);
    }
    return share;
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
    struct Scored {
        Playthrough p;
        double score = 0;
    };
    const auto scored = [&](Playthrough p) {
        const double s = p.broken ? -1e18 : args.score(p);
        return Scored { std::move(p), s };
    };
    const auto reached = [&](const Scored& s) { return !s.p.broken && args.goal(s.p); };

    // `base` with some of its choices changed (at → option): before the first change it is replayed exactly; after it the
    // positions drift, so a choice takes an option the base took somewhere, else a random one
    const auto variant = [&](const Playthrough& base, const std::map<size_t, uint16_t>& flips, uint64_t seed) {
        std::set<uint32_t> taken;
        for (const auto& c : base.choices) taken.insert(c.text);
        std::mt19937_64 rng(seed);
        const size_t first = flips.empty() ? base.choices.size() : flips.begin()->first;
        return scored(playOne(args.clickerCps, [&](const Offer& offer) -> size_t {
            if (offer.at < first) return base.choices[offer.at].index;
            if (const auto it = flips.find(offer.at); it != flips.end()) return it->second % offer.options.size();
            for (size_t o = 0; o < offer.options.size(); ++o) {
                if (taken.contains(texts().id(offer.options[o]))) return o;
            }
            return size_t(rng() % offer.options.size());
        }));
    };

    uint64_t seeds = args.seed * 1'000'003;
    // every other option of every choice of the best route, the best of them taken while it raises the score
    const auto climb = [&](Scored best) {
        for (size_t round = 0; round < args.maxRounds && !reached(best); ++round) {
            std::vector<std::pair<size_t, uint16_t>> candidates;
            for (size_t k = 0; k < best.p.choices.size(); ++k) {
                for (uint16_t j = 0; j < best.p.choices[k].options; ++j) {
                    if (j != best.p.choices[k].index) candidates.emplace_back(k, j);
                }
            }
            const uint64_t from = std::exchange(seeds, seeds + candidates.size());
            auto tried = parallel(candidates.size(), [&](size_t i) { return variant(best.p, { candidates[i] }, from + i); });
            auto top = std::ranges::max_element(tried, {}, &Scored::score);
            if (top == tried.end() || top->score <= best.score) break;   // a local top
            best = std::move(*top);
        }
        return best;
    };

    auto best = climb([&] {
        if (args.from) return scored(replay(*args.from, args.clickerCps).playthrough);
        auto runs = parallel(args.randomPlayers, [&](size_t i) { return scored(playOne(args.clickerCps, uniform(seeds + i))); });
        seeds += args.randomPlayers;
        return std::move(*std::ranges::max_element(runs, {}, &Scored::score));
    }());
    // out of a local top: a kick (a few choices changed at random), a climb from there, kept if it ends higher
    for (size_t kick = 0; kick < args.kicks && !reached(best); ++kick) {
        constexpr size_t KICKS = 32, FLIPS = 3;
        const uint64_t from = std::exchange(seeds, seeds + KICKS);
        auto kicked = parallel(KICKS, [&](size_t i) {
            std::mt19937_64 rng(from + i);
            std::map<size_t, uint16_t> flips;
            for (size_t f = 0; f < FLIPS && !best.p.choices.empty(); ++f) {
                const size_t at = rng() % best.p.choices.size();
                flips[at] = uint16_t(rng() % std::max<uint16_t>(1, best.p.choices[at].options));
            }
            return variant(best.p, flips, rng());
        });
        auto climbed = climb(std::move(*std::ranges::max_element(kicked, {}, &Scored::score)));
        if (climbed.score > best.score) best = std::move(climbed);
    }
    Found found { .route = routeOf(best.p), .playthrough = std::move(best.p) };
    found.reached = reached({ found.playthrough, 0 });
    return found;
}

}   // namespace balance
