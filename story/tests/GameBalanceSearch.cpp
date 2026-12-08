// The search behind the routes of GameBalanceRoutes.h: KN_BALANCE_SEARCH=<goal> climbs to the goal (balance::search) and
// prints the route to paste there (always passes; KN_BALANCE_SEED=<n> another start, KN_BALANCE_CPS=<n> another pace,
// KN_BALANCE_FROM=<file> climbs from a route printed before).
// Goals: threeNights, threeNightsSkull, aloneAfterAirbrush, yaraNight, ending:<EndingId> (ending:JUMP_YARA).
#include <gtest/gtest.h>

#include "Balance.h"

#include <magic_enum.hpp>

#include <fstream>
#include <iostream>

using namespace balance;
using story::Moment;

namespace {

/// How close a playthrough came to the three intimate scenes: a scene seen is worth 1000, a scene missed is worth the
/// steps towards it (the deeds and bonds its road needs), so the climb has a slope to follow.
double towardsThreeNights(const Playthrough& p) {
    const auto& b = p.ledger.bonds;
    double score = 0;
    score += p.saw(Night::KUNI) ? 1'000 : 10.0 * std::min(b.papikBondToKuni, 7) + 10.0 * std::min(p.ledger.flirts, 4) + 30.0 * p.has(Moment::KUNI_KEPT_PINK_HAIR);
    score += p.saw(Night::YARA) ? 1'000 : 100.0 * p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH) + 100.0 * p.has(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA) + 20.0 * b.papikBondToYara;
    score += p.saw(Night::NIKA) ? 1'000 : 20.0 * b.papikBondToNika + 100.0 * p.has(Moment::PAPIK_VISITED_NIKA) + 200.0 * p.has(Moment::PAPIK_BOUGHT_ONE_WAY_TICKET);
    return score;
}

/// The 💀 exit to 🪂 Ника (Start.cpp skullBefore8 → EpilogueSkull.cpp → epilogueNikaCore): Kuni convenient by the Friday,
/// no grief over her and Nika close. How far the end ledger is from it.
double towardsSkullNika(const Playthrough& p) {
    using T = story::Thresholds;
    const auto& b = p.ledger.bonds;
    return -40.0 * std::max(0, b.kunisCharacterDevelopment - T::skullSelf) - 40.0 * std::max(0, b.papikBondToKuni - (T::skullGriefKuni - 1)) -
           40.0 * std::max(0, T::epilogueNika - b.papikBondToNika) - 40.0 * std::max(0, b.papikPerceivesKuniAsDaughter - (T::skullGriefDaughter - 1));
}

bool sawThreeNights(const Playthrough& p) { return p.saw(Night::KUNI) && p.saw(Night::YARA) && p.saw(Night::NIKA); }

double towardsAloneAfterAirbrush(const Playthrough& p) {
    const bool airbrush = p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);
    return 1'000.0 * (airbrush && p.fight("одиночество")) + 100.0 * airbrush + 100.0 * p.has(Moment::PAPIK_VISITED_NIKA) + 20.0 * p.ledger.bonds.papikBondToNika;
}

double towardsYaraNight(const Playthrough& p) {
    return 1'000.0 * p.saw(Night::YARA) + 100.0 * p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH) +
           100.0 * p.has(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA) + 20.0 * p.ledger.bonds.papikBondToYara;
}

}   // namespace

TEST(GameBalance, Search) {
    const char* goal = std::getenv("KN_BALANCE_SEARCH");
    if (!goal) GTEST_SKIP() << "KN_BALANCE_SEARCH=<goal> searches for a route (GameBalanceSearch.cpp)";
    const AString name = goal;
    const double cps = std::getenv("KN_BALANCE_CPS") ? std::atof(std::getenv("KN_BALANCE_CPS")) : HUMAN_CPS;
    const uint64_t seed = std::getenv("KN_BALANCE_SEED") ? std::strtoull(std::getenv("KN_BALANCE_SEED"), nullptr, 10) : 1;
    Search args { .clickerCps = cps, .maxRounds = 300, .kicks = 40, .seed = seed };
    if (name == "threeNights") {
        args.score = towardsThreeNights;
        args.goal = sawThreeNights;
    } else if (name == "threeNightsSkull") {
        args.score = [](const Playthrough& p) { return towardsThreeNights(p) + (p.saw(Night::NIKA) ? 0 : towardsSkullNika(p)); };
        args.goal = sawThreeNights;
    } else if (name == "kuniNightLowSelf") {
        // the 💀 exit needs her self ≤ skullSelf at the Friday: how low can it be at the study on a road with her night?
        // (after the study only the pink hair (+1/+2) and the talk after his notes (+2) move it, both on that road)
        args.score = [](const Playthrough& p) {
            const auto& b = p.ledger.bonds;
            const double kuni = p.saw(Night::KUNI) ? 1'000 : 10.0 * std::min(b.papikBondToKuni, 7) + 10.0 * std::min(p.ledger.flirts, 4) + 30.0 * p.has(Moment::KUNI_KEPT_PINK_HAIR);
            const auto cabinet = p.bondsAt("кабинет");
            return kuni - 30.0 * (cabinet ? cabinet->kunisCharacterDevelopment : 10);
        };
        args.goal = [](const Playthrough& p) { return p.saw(Night::KUNI) && p.ledger.bonds.kunisCharacterDevelopment <= story::Thresholds::skullSelf; };
    } else if (name == "lowSelfAtCabinet") {
        // her self as she comes into the study (🌙 кабинет): the lowest any road brings
        args.score = [](const Playthrough& p) {
            const auto b = p.bondsAt("кабинет");
            return b ? 100.0 - 10.0 * b->kunisCharacterDevelopment : 0.0;
        };
        args.goal = [](const Playthrough&) { return false; };
    } else if (name == "aloneAfterAirbrush") {
        args.score = towardsAloneAfterAirbrush;
        args.goal = [](const Playthrough& p) { return p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH) && p.fight("одиночество"); };
    } else if (name == "yaraNight") {
        args.score = towardsYaraNight;
        args.goal = [](const Playthrough& p) { return p.saw(Night::YARA); };
    } else if (name.startsWith("ending:")) {
        const auto id = magic_enum::enum_cast<story::EndingId>(name.substr(7).toStdString());
        ASSERT_TRUE(id) << "no EndingId " << name;
        args.goal = [id = *id](const Playthrough& p) { return p.endedIn(id); };
        args.score = [id = *id](const Playthrough& p) { return 1'000.0 * p.endedIn(id) + towardsThreeNights(p) / 10; };
    } else {
        FAIL() << "unknown goal " << name;
    }
    if (const char* from = std::getenv("KN_BALANCE_FROM")) {
        // a route file: one option a line, as the search prints it (quotes and commas are dropped)
        Route route;
        std::ifstream file(from);
        for (std::string line; std::getline(file, line);) {
            const auto open = line.find('"');
            const auto close = line.rfind('"');
            if (open == std::string::npos || close <= open) continue;
            std::string text;
            for (size_t i = open + 1; i < close; ++i) {
                if (line[i] == '\\') ++i;
                text += line[i];
            }
            route.emplace_back(text);
        }
        args.from = std::move(route);
    }
    const auto found = search(args);
    std::cout << "goal " << name << " at " << cps << " cps: " << (found.reached ? "REACHED" : "not reached") << ", ending " << found.playthrough.ending
              << ", nights K/Y/N " << found.playthrough.saw(Night::KUNI) << found.playthrough.saw(Night::YARA) << found.playthrough.saw(Night::NIKA) << "\n";
    if (const auto cabinet = found.playthrough.bondsAt("кабинет")) std::cout << "self at the cabinet " << cabinet->kunisCharacterDevelopment << "\n";
    const auto& b = found.playthrough.ledger.bonds;
    std::cout << "end ledger: self " << b.kunisCharacterDevelopment << ", kuni " << b.papikBondToKuni << ", daughter " << b.papikPerceivesKuniAsDaughter
              << ", yara " << b.papikBondToYara << ", nika " << b.papikBondToNika << ", flirts " << found.playthrough.ledger.flirts << "\n";
    for (const auto& f : found.playthrough.fights) {
        std::cout << "fight " << f.name << " needs " << f.cpsNeeded() << " cps, outcome " << magic_enum::enum_name(f.outcome) << "\n";
    }
    const auto check = replay(found.route, cps);
    std::cout << "replay: " << (check.diverged ? *check.diverged : AString("same")) << ", ending " << check.playthrough.ending << "\nROUTE:\n"
              << routeAsCode(found.route);
}
