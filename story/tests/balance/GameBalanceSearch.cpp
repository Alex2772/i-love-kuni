// The search behind the routes of GameBalanceRoutes.h: KN_BALANCE_SEARCH=<goal> climbs to the goal (balance::search) and
// prints the route to paste there (always passes; KN_BALANCE_SEED=<n> another start, KN_BALANCE_CPS=<n> another pace,
// KN_BALANCE_FROM=<file> climbs from a route printed before).
// Goals: GOALS below, and ending:<EndingId> (ending:JUMP_YARA).
#include <gtest/gtest.h>

#include "Balance.h"

#include <AUI/Common/AByteBuffer.h>
#include <AUI/IO/AFileInputStream.h>
#include <AUI/IO/APath.h>
#include <AUI/Traits/strings.h>

#include <magic_enum.hpp>

#include <iostream>

using namespace balance;
using story::Moment;
using story::Thresholds;

namespace {

using Score = std::function<double(const Playthrough&)>;

/// How close a playthrough came to Kuni's night: seen is worth 1000, missed the steps towards it.
double towardsKuniNight(const Playthrough& p) {
    if (p.saw(Night::KUNI)) return 1'000;
    return 10.0 * std::min(p.ledger.bonds.papikBondToKuni, 7) + 10.0 * std::min(p.ledger.flirts, 4) + 30.0 * p.has(Moment::KUNI_KEPT_PINK_HAIR);
}

/// How close a playthrough came to the three intimate scenes: a scene seen is worth 1000, a scene missed is worth the
/// steps towards it (the deeds and bonds its road needs), so the climb has a slope to follow.
double towardsThreeNights(const Playthrough& p) {
    const auto& b = p.ledger.bonds;
    const double yara = p.saw(Night::YARA) ? 1'000
                                           : 100.0 * p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH) +
                                                 100.0 * p.has(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA) + 20.0 * b.papikBondToYara;
    const double nika = p.saw(Night::NIKA) ? 1'000
                                           : 20.0 * b.papikBondToNika + 100.0 * p.has(Moment::PAPIK_VISITED_NIKA) +
                                                 200.0 * p.has(Moment::PAPIK_BOUGHT_ONE_WAY_TICKET);
    return towardsKuniNight(p) + yara + nika;
}

/// The 💀 exit to 🪂 Ника (Start.cpp skullBefore8 → EpilogueSkull.cpp → epilogueNikaCore): Kuni convenient by the Friday,
/// no grief over her and Nika close. How far the end ledger is from it.
double towardsSkullNika(const Playthrough& p) {
    using T = Thresholds;
    const auto& b = p.ledger.bonds;
    return -40.0 * std::max(0, b.kunisCharacterDevelopment - T::skullSelf) - 40.0 * std::max(0, b.papikBondToKuni - (T::skullGriefKuni - 1)) -
           40.0 * std::max(0, T::epilogueNika - b.papikBondToNika) - 40.0 * std::max(0, b.papikPerceivesKuniAsDaughter - (T::skullGriefDaughter - 1));
}

bool metAloneAfterAirbrush(const Playthrough& p) { return p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH) && p.fight(foe::ALONE); }

double towardsAloneAfterAirbrush(const Playthrough& p) {
    return 1'000.0 * metAloneAfterAirbrush(p) + 100.0 * p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH) + 100.0 * p.has(Moment::PAPIK_VISITED_NIKA) +
           20.0 * p.ledger.bonds.papikBondToNika;
}

double towardsYaraNight(const Playthrough& p) {
    return 1'000.0 * p.saw(Night::YARA) + 100.0 * p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH) +
           100.0 * p.has(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA) + 20.0 * p.ledger.bonds.papikBondToYara;
}

/// The 💀 exit needs her self ≤ skullSelf at the Friday: how low can it be at the study on a road with her night? (after
/// the study only the pink hair (+1/+2) and the talk after his notes (+2) move it, both on that road)
double towardsKuniNightLowSelf(const Playthrough& p) {
    const auto cabinet = p.bondsAt(CABINET);
    return towardsKuniNight(p) - 30.0 * (cabinet ? cabinet->kunisCharacterDevelopment : 10);
}

/// Her self as she comes into the study (🌙 кабинет): the lowest any road brings.
double towardsLowSelfAtCabinet(const Playthrough& p) {
    const auto b = p.bondsAt(CABINET);
    return b ? 100.0 - 10.0 * b->kunisCharacterDevelopment : 0.0;
}

/// The price of the 3x is her own look (Thresholds::confidentLookSelf at «Утро»): how high can her self be on a road
/// with all three nights (threeNightsHighSelf, never «reached»: it climbs to the top), and is there a 3x road without the
/// look (threeNightsWithoutOwnLook)? Each night is worth 1000, each point of her self 30.
double towardsThreeNightsHighSelf(const Playthrough& p) { return towardsThreeNights(p) + 30.0 * p.ledger.bonds.kunisCharacterDevelopment; }

struct Goal {
    AStringView name;
    Score score;
    Predicate reached;
};

const std::array GOALS {
    Goal { .name = "threeNights", .score = towardsThreeNights, .reached = sawThreeNights },
    Goal { .name = "threeNightsSkull",
           .score = [](const Playthrough& p) { return towardsThreeNights(p) + (p.saw(Night::NIKA) ? 0 : towardsSkullNika(p)); },
           .reached = sawThreeNights },
    Goal { .name = "kuniNightLowSelf",
           .score = towardsKuniNightLowSelf,
           .reached = [](const Playthrough& p) { return p.saw(Night::KUNI) && p.ledger.bonds.kunisCharacterDevelopment <= Thresholds::skullSelf; } },
    Goal { .name = "threeNightsHighSelf",
           .score = towardsThreeNightsHighSelf,
           .reached = [](const Playthrough&) { return false; } },
    Goal { .name = "threeNightsWithoutOwnLook",
           .score = [](const Playthrough& p) { return towardsThreeNights(p) - 30.0 * p.ledger.bonds.kunisCharacterDevelopment; },
           .reached = [](const Playthrough& p) { return sawThreeNights(p) && !p.has(Moment::KUNI_SHOWED_HER_OWN_LOOK); } },
    Goal { .name = "lowSelfAtCabinet", .score = towardsLowSelfAtCabinet, .reached = [](const Playthrough&) { return false; } },
    Goal { .name = "aloneAfterAirbrush", .score = towardsAloneAfterAirbrush, .reached = metAloneAfterAirbrush },
    Goal { .name = "yaraNight", .score = towardsYaraNight, .reached = saw(Night::YARA) },
};

/// A goal of GOALS, or ending:<EndingId>.
AOptional<Goal> goalNamed(const AString& name) {
    if (const auto it = std::ranges::find(GOALS, AStringView(name), &Goal::name); it != GOALS.end()) return *it;
    constexpr AStringView ENDING = "ending:";
    if (!name.startsWith(ENDING)) return std::nullopt;
    const auto id = magic_enum::enum_cast<story::EndingId>(name.substr(ENDING.length()).toStdString());
    if (!id) return std::nullopt;
    return Goal { .score = [id = *id](const Playthrough& p) { return 1'000.0 * p.endedIn(id) + towardsThreeNights(p) / 10; }, .reached = endedIn(*id) };
}

/// A route file: one option a line in quotes, as the search prints it (the quotes, escapes and commas are dropped).
Route readRoute(const APath& path) {
    Route route;
    for (const auto& line : AString::fromUtf8(AByteBuffer::fromStream(AFileInputStream(path))).split('\n')) {
        const auto l = line.toStdString();
        const auto open = l.find('"');
        const auto close = l.rfind('"');
        if (open == std::string::npos || close <= open) continue;
        std::string text;
        for (size_t i = open + 1; i < close; ++i) {
            if (l[i] == '\\') ++i;
            text += l[i];
        }
        route.emplace_back(text);
    }
    return route;
}

void print(const Found& found, double cps, AStringView goal) {
    const auto& p = found.playthrough;
    const auto& b = p.ledger.bonds;
    std::cout << "goal {} at {} cps: {}, ending {}, nights K/Y/N {}{}{}\n"_format(goal, cps, found.reached ? "REACHED" : "not reached", p.ending, int(p.saw(Night::KUNI)),
                                                                                 int(p.saw(Night::YARA)), int(p.saw(Night::NIKA)));
    if (const auto cabinet = p.bondsAt(CABINET)) std::cout << "self at the cabinet {}\n"_format(cabinet->kunisCharacterDevelopment);
    std::cout << "end ledger: self {}, kuni {}, daughter {}, yara {}, nika {}, flirts {}\n"_format(b.kunisCharacterDevelopment, b.papikBondToKuni,
                                                                                                 b.papikPerceivesKuniAsDaughter, b.papikBondToYara,
                                                                                                 b.papikBondToNika, p.ledger.flirts);
    for (const auto& f : p.fights) std::cout << "fight {} needs {} cps, outcome {}\n"_format(f.name, f.cpsNeeded(), magic_enum::enum_name(f.outcome));
}

}   // namespace

TEST(GameBalance, Search) {
    const auto name = env("KN_BALANCE_SEARCH");
    if (!name) GTEST_SKIP() << "KN_BALANCE_SEARCH=<goal> searches for a route (GameBalanceSearch.cpp)";
    const auto goal = goalNamed(*name);
    ASSERT_TRUE(goal) << "unknown goal " << *name;
    const double cps = env("KN_BALANCE_CPS").map([](const AString& s) { return s.toDouble().valueOr(0); }).valueOr(HUMAN_CPS);
    const Search args {
        .clickerCps = cps,
        .score = goal->score,
        .goal = goal->reached,
        .from = env("KN_BALANCE_FROM").map([](const AString& path) { return readRoute(path); }),
        .maxRounds = 300,
        .kicks = 40,
        .seed = env("KN_BALANCE_SEED").map([](const AString& s) { return s.toULong().valueOr(0); }).valueOr(1),
    };
    const auto found = search(args);
    print(found, cps, *name);
    const auto check = replay(found.route, cps);
    std::cout << "replay: {}, ending {}\nROUTE:\n{}"_format(check.diverged.valueOr("same"), check.playthrough.ending, routeAsCode(found.route));
}
