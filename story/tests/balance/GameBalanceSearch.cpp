// The search behind the routes of GameBalanceRoutes.h: KN_BALANCE_SEARCH=<goal> climbs to the goal (balance::search) and
// prints the route to paste there (always passes; KN_BALANCE_SEED=<n> another start, KN_BALANCE_CPS=<n> another pace,
// KN_BALANCE_FROM=<file> climbs from a route printed before; since the cross-costs of the girls and nikaMoveTalk 8 (the owner,
// 2026-12-21) the roads to the move are long enough that from scratch the climb finds none: start it from ROUTE_THREE_NIGHTS).
// Goals: GOALS below, and ending:<EndingId> (ending:JUMP_YARA). KN_BALANCE_REPLAY=<file> plays a route as it is and prints
// the ledger at every choice and every threshold asked (KN_BALANCE_DRAWS=22,2: the dice a save kept).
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

bool metAloneAfterAirbrush(const Playthrough& p) { return p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH) && p.fight(foe::ALONE); }

double towardsAloneAfterAirbrush(const Playthrough& p) {
    return 1'000.0 * metAloneAfterAirbrush(p) + 100.0 * p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH) + 100.0 * p.has(Moment::PAPIK_VISITED_NIKA) +
           20.0 * p.ledger.bonds.papikBondToNika;
}

/// The same fight with the coldest Yara a road can bring to it (the weakest the workshop's boss gets: a Yara skipped
/// wherever the road holds without her), so the tests have both ends of his bonus.
double towardsAloneAfterAirbrushColdYara(const Playthrough& p) {
    const auto fight = p.fight(foe::ALONE);
    return towardsAloneAfterAirbrush(p) - 40.0 * (fight ? fight->yaraBond : 10);
}

bool metAloneAfterAirbrushColdYara(const Playthrough& p) {
    const auto fight = p.fight(foe::ALONE);
    return fight && fight->yaraBond == 0 && metAloneAfterAirbrush(p);
}

/// «одиночество» on the home road: no airbrush (the workshop given up for it), the move reached all the same. Rare in a
/// random sample since nikaMoveTalk 8, so the tests keep a road: climb it from ROUTE_ALONE_AFTER_AIRBRUSH.
bool metAloneAtHome(const Playthrough& p) {
    return p.fight(foe::ALONE) && !p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);
}

double towardsAloneAtHome(const Playthrough& p) {
    return 1'000.0 * metAloneAtHome(p) + 500.0 * bool(p.fight(foe::ALONE)) + 100.0 * p.has(Moment::PAPIK_VISITED_NIKA) +
           20.0 * p.ledger.bonds.papikBondToNika - 100.0 * p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);
}

double towardsYaraNight(const Playthrough& p) {
    return 1'000.0 * p.saw(Night::YARA) + 100.0 * p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH) +
           100.0 * p.has(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA) + 20.0 * p.ledger.bonds.papikBondToYara;
}

/// Her self as she comes into the study (🌙 кабинет): the lowest any road brings.
double towardsLowSelfAtCabinet(const Playthrough& p) {
    const auto b = p.bondsAt(CABINET);
    return b ? 100.0 - 10.0 * b->kunisCharacterDevelopment : 0.0;
}

/// The price of the 3x is her own look (the marker of the road to 🐾, events/Ch7.h showsHerOwnLook): how high can her self
/// be on a road with all three nights (threeNightsHighSelf, never «reached»: it climbs to the top), and is there a 3x road
/// without the look (threeNightsWithoutOwnLook)? Each night is worth 1000, each point of her self 30.
double towardsThreeNightsHighSelf(const Playthrough& p) { return towardsThreeNights(p) + 30.0 * p.ledger.bonds.kunisCharacterDevelopment; }

struct Goal {
    AStringView name;
    Score score;
    Predicate reached;
};

const std::array GOALS {
    Goal { .name = "threeNights", .score = towardsThreeNights, .reached = sawThreeNights },
    Goal { .name = "threeNightsHighSelf",
           .score = towardsThreeNightsHighSelf,
           .reached = [](const Playthrough&) { return false; } },
    Goal { .name = "threeNightsWithoutOwnLook",
           .score = [](const Playthrough& p) { return towardsThreeNights(p) - 30.0 * p.ledger.bonds.kunisCharacterDevelopment; },
           .reached = [](const Playthrough& p) { return sawThreeNights(p) && !p.has(Moment::KUNI_SHOWED_HER_OWN_LOOK); } },
    Goal { .name = "lowSelfAtCabinet", .score = towardsLowSelfAtCabinet, .reached = [](const Playthrough&) { return false; } },
    Goal { .name = "aloneAfterAirbrush", .score = towardsAloneAfterAirbrush, .reached = metAloneAfterAirbrush },
    Goal { .name = "aloneAfterAirbrushColdYara", .score = towardsAloneAfterAirbrushColdYara, .reached = metAloneAfterAirbrushColdYara },
    Goal { .name = "aloneAtHome", .score = towardsAloneAtHome, .reached = metAloneAtHome },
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

/// A route as it was written, choice by choice with the ledger each button was pressed on, then every threshold the story
/// asked: why somebody's save stops where it does (the owner sends his saves as routes).
void printReplay(const Replay& r, double cps) {
    const auto& p = r.playthrough;
    const auto& b = p.ledger.bonds;
    std::cout << "replay at {} cps: {}, ending {}, nights K/Y/N {}{}{}\n"_format(cps, r.diverged ? "diverged: " + *r.diverged : AString("as written"), p.ending,
                                                                           int(p.saw(Night::KUNI)), int(p.saw(Night::YARA)), int(p.saw(Night::NIKA)));
    std::cout << "end ledger: self {}, kuni {}, daughter {}, yara {}, nika {}, flirts {}\n"_format(b.kunisCharacterDevelopment, b.papikBondToKuni,
                                                                                                 b.papikPerceivesKuniAsDaughter, b.papikBondToYara,
                                                                                                 b.papikBondToNika, p.ledger.flirts);
    if (p.broken) std::cout << "BROKEN: {}\n"_format(*p.broken);
    const auto texts = p.choiceTexts();
    for (size_t k = 0; k < texts.size() && k < p.ledgerAtChoice.size(); ++k) {
        const auto& l = p.ledgerAtChoice[k].bonds;
        std::cout << "{:3} kuni {:2} daughter {:2} yara {:2} nika {:2} flirts {:2} self {:2} | {}\n"_format(k + 1, l.papikBondToKuni, l.papikPerceivesKuniAsDaughter,
                                                                                                             l.papikBondToYara, l.papikBondToNika, p.ledgerAtChoice[k].flirts,
                                                                                                             l.kunisCharacterDevelopment, texts[k]);
    }
    for (const auto& c : p.checks) std::cout << "check {} ({}): {} {}\n"_format(c.threshold, c.bond, c.value, c.pass ? "passed" : "FAILED");
}

}   // namespace

TEST(GameBalance, Search) {
    const double cps = env("KN_BALANCE_CPS").map([](const AString& s) { return s.toDouble().valueOr(0); }).valueOr(HUMAN_CPS);
    // KN_BALANCE_REPLAY=<file> plays a route as it is and prints it (KN_BALANCE_DRAWS=22,2: the dice of a save); nothing is searched
    if (const auto file = env("KN_BALANCE_REPLAY")) {
        const AVector<uint32_t> draws = env("KN_BALANCE_DRAWS").map([](const AString& s) {
            AVector<uint32_t> out;
            for (const auto& n : s.split(',')) out << n.toUInt().valueOr(0);
            return out;
        }).valueOr(AVector<uint32_t> {});
        printReplay(replay(readRoute(*file), cps, draws), cps);
        return;
    }
    const auto name = env("KN_BALANCE_SEARCH");
    if (!name) GTEST_SKIP() << "KN_BALANCE_SEARCH=<goal> searches for a route (GameBalanceSearch.cpp), KN_BALANCE_REPLAY=<file> plays one as it is";
    const auto goal = goalNamed(*name);
    ASSERT_TRUE(goal) << "unknown goal " << *name;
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
