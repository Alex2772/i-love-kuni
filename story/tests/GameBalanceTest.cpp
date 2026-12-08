// The game's balance in numbers: the share of each outcome a player meets, and proofs of what is possible and what is not.
// The game is too long to play every route by hand, so the mechanics are pinned here, the intimate scenes with the girls
// first of all.
//
// How it is measured (Balance.h): a Monte Carlo sample of uniform random players (every option shown equally likely, the
// same seeds on every run), at an honest pace of clicks (10 a second) and with the autoclicker (50); shares come with
// their 95% Wilson interval. «Impossible» is shown by calculation or by the structure of the story and checked as 0 in the
// sample; «possible» is a saved route (GameBalanceRoutes.h, found by GameBalanceSearch.cpp) replayed here.
//
// The run writes out/game_balance.html: each test's section with its shares, histograms and the choices that lead to its
// outcome, for the author to read the routes in reasonable time.
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "Balance.h"
#include "BalanceReport.h"
#include "GameBalanceRoutes.h"

#include <story/Achievements.h>

#include <AUI/Traits/strings.h>

#include <magic_enum.hpp>

#include <algorithm>
#include <cmath>

using namespace balance;
using story::EndingId;
using story::Moment;
using story::Thresholds;
using testing::AllOf;
using testing::Ge;
using testing::Le;

namespace {

bool sawThreeNights(const Playthrough& p) { return p.saw(Night::KUNI) && p.saw(Night::YARA) && p.saw(Night::NIKA); }

bool tookOption(const Playthrough& p, AStringView text) {
    return std::ranges::any_of(p.choices, [&](const Taken& c) { return choiceText(c.text) == text; });
}

bool passed(const Playthrough& p, AStringView threshold) {
    const auto* c = p.check(threshold);
    return c && c->pass;
}

/// «одиночество» (05_beforeparty/10_not_two_days/MoscowRelocation.cpp) as a ledger meets it: after the airbrush or at
/// home, at a Yara bond.
kn::clicks::Foe alone(bool airbrush, int yaraBond) {
    story::Ledger L;
    if (airbrush) L.moments.add(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);
    L.bonds.papikBondToYara = yaraBond;
    return story::ch7::aloneFoe(L);
}

}   // namespace

TEST(GameBalance, ThreeNightsOnlyWithAutoclicker) {
    // «3x»: the intimate scenes with all three romanceable characters (Kuni, Yara, Nika) in one playthrough. The author's
    // design: impossible by an honest hand, possible by beating «одиночество» after the airbrush with the autoclicker.
    // 1. impossible without cheating. By structure: Yara's night needs her call, and she is met only at the airbrush
    //    workshop; after the airbrush «одиночество» wants ~31+ clicks a second (static_asserts in events/Ch7.h), so an honest
    //    hand never buys the ticket to Nika with Yara on the road. The other road to Nika's night is the 💀 exit (her self
    //    ≤ Thresholds::skullSelf at the Friday, no grief over her): see ROUTE_TWO_NIGHTS_HONEST in GameBalanceRoutes.h.
    const auto honest = measure({ .clickerCps = HUMAN_CPS, .outcome = sawThreeNights });
    EXPECT_EQ(honest.percent(), 0.0);
    {
        const auto yaraNights = measure({ .clickerCps = HUMAN_CPS, .outcome = [](const Playthrough& p) { return p.saw(Night::YARA); } });
        EXPECT_TRUE(std::ranges::all_of(yaraNights.routes, [](const Playthrough& p) { return p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH); }))
            << "an honest Yara night without the airbrush: the structural argument above no longer holds";
        const auto ticketAfterAirbrush = measure({ .clickerCps = HUMAN_CPS, .outcome = [](const Playthrough& p) {
                                                      return p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH) && p.has(Moment::PAPIK_BOUGHT_ONE_WAY_TICKET);
                                                  } });
        EXPECT_EQ(ticketAfterAirbrush.count, 0u) << "an honest hand bought the ticket after the airbrush";
        // the 💀 exit is closed by one point of her self: the lowest the search found on a road with her night is −4 at the
        // Friday, the exit needs −5. A change that lowers her self there opens an honest 3x: this check says so first
        const auto lowest = replay(ROUTE_KUNI_NIGHT_LOWEST_SELF, HUMAN_CPS);
        EXPECT_FALSE(lowest.diverged) << *lowest.diverged;
        EXPECT_TRUE(lowest.playthrough.saw(Night::KUNI));
        EXPECT_EQ(lowest.playthrough.ledger.bonds.kunisCharacterDevelopment, Thresholds::skullSelf + 1)
            << "her self on the lowest night road moved: rerun KN_BALANCE_SEARCH=kuniNightLowSelf and threeNightsSkull";
        // the honest search's best: Kuni and Yara, never Nika on top
        const auto best = replay(ROUTE_TWO_NIGHTS_HONEST, HUMAN_CPS);
        EXPECT_FALSE(best.diverged) << *best.diverged;
        EXPECT_FALSE(sawThreeNights(best.playthrough)) << "the honest route gives all three nights: a bug of the design";
    }
    // 2. possible by beating «одиночество» after the airbrush with the autoclicker
    const auto cheat = replay(ROUTE_THREE_NIGHTS, AUTOCLICKER_CPS);
    EXPECT_FALSE(cheat.diverged) << *cheat.diverged;
    EXPECT_TRUE(sawThreeNights(cheat.playthrough)) << "the autoclicker route no longer gives all three nights";
    EXPECT_TRUE(cheat.playthrough.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH));
    EXPECT_TRUE(cheat.playthrough.gave(story::achievements::CHEATIN));        // the autoclicker is what it took
    EXPECT_TRUE(cheat.playthrough.gave(story::achievements::THREE_NIGHTS));   // and the 3x reward is given
    // the same route by an honest hand stops at «одиночество»: given zero honest 3x, passing this proves that the 3x is
    // reached ONLY by beating «одиночество» with the autoclicker
    const auto byHand = replay(ROUTE_THREE_NIGHTS, HUMAN_CPS);
    EXPECT_TRUE(byHand.diverged) << "the 3x route was beaten by an honest hand";
    EXPECT_FALSE(sawThreeNights(byHand.playthrough));
    // a random player with the autoclicker almost never finds it: a reward for the one who looks for it
    const auto cheatShare = measure({ .clickerCps = AUTOCLICKER_CPS, .outcome = sawThreeNights });
    EXPECT_THAT(cheatShare.percent(), AllOf(Ge(0.0), Le(0.05)));
    EXPECT_TRUE(std::ranges::all_of(cheatShare.routes, [](const Playthrough& p) { return p.gave(story::achievements::CHEATIN); }));
    EXPECT_TRUE(std::ranges::all_of(cheatShare.routes, [](const Playthrough& p) { return p.gave(story::achievements::THREE_NIGHTS); }));

    report::section("ThreeNightsOnlyWithAutoclicker", "3x: три ночи за одно прохождение",
                    "Ночь с Куни (гл. 10), с Ярой (пятница) и с Никой (🪂 эпилог) в одном прохождении. Замысел: честно невозможно, "
                    "с автокликером (победа над «одиночеством» после аэрографа) — возможно, за это ачивка.",
                    { "<div class=shares>" + report::share("три ночи, честно", honest) + report::share("три ночи, автокликер", cheatShare) + "</div>",
                      report::route("Маршрут 3x (автокликер)", ROUTE_THREE_NIGHTS, cheat),
                      report::route("Тот же маршрут честной рукой", ROUTE_THREE_NIGHTS, byHand),
                      report::route("Лучшее, что нашёл честный поиск", ROUTE_TWO_NIGHTS_HONEST, replay(ROUTE_TWO_NIGHTS_HONEST, HUMAN_CPS)),
                      report::note("Честный путь к ночи с Никой без билета — 💀-выход (её «я» ≤ −5 к пятнице, без горя по ней). "
                                   "На дороге с её ночью после кабинета «я» растёт: розовые кончики +1, разговор после заметок +2. "
                                   "Поиск опустил её «я» в кабинете до −7 (без ночи до −9), значит, к пятнице −4: не хватает ОДНОГО очка. "
                                   "Любая правка, которая опустит её «я» на этой дороге, откроет честные 3x — этот тест скажет первым."),
                      report::route("Самое низкое «я» на дороге с ночью Куни", ROUTE_KUNI_NIGHT_LOWEST_SELF, replay(ROUTE_KUNI_NIGHT_LOWEST_SELF, HUMAN_CPS)) });
}

TEST(GameBalance, AloneUnbeatableByHandAfterAirbrush) {
    // «одиночество» after the airbrush is a deliberate trap (events/Ch7.h, rule 1): the one who wants Nika replays the game
    // without the workshop, or cheats.
    // 1. by calculation: at every Yara bond the strongest hand of the workshop road (17) at 10 clicks a second does not beat
    //    it within its clock
    for (int yara = 0; yara <= story::ch7::yaraBondMaxAtAlone; ++yara) {
        EXPECT_GT(kn::clicks::timeToWin(alone(true, yara), story::ch7::ALONE_STRENGTH_WORKSHOP_YARA, HUMAN_CPS), kn::clicks::TIME_LIMIT) << "Yara bond " << yara;
    }
    // 2. on a whole route: the fight is offered after the airbrush, and the honest hand is knocked down
    const auto route = replay(ROUTE_ALONE_AFTER_AIRBRUSH, HUMAN_CPS);
    EXPECT_FALSE(route.diverged) << *route.diverged;
    const auto* fight = route.playthrough.fight("одиночество");
    ASSERT_TRUE(fight) << "ROUTE_ALONE_AFTER_AIRBRUSH no longer reaches «одиночество»: KN_BALANCE_SEARCH=aloneAfterAirbrush";
    EXPECT_TRUE(route.playthrough.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH));
    EXPECT_FALSE(fight->beatable);
    EXPECT_FALSE(route.playthrough.has(Moment::PAPIK_BOUGHT_ONE_WAY_TICKET));
    // 3. in the sample: nobody beat it by hand after the airbrush
    const auto beaten = measure({ .clickerCps = HUMAN_CPS,
                                  .outcome = [](const Playthrough& p) { return p.fight("одиночество")->outcome != kn::clicks::Outcome::GAVE_UP; },
                                  .among = [](const Playthrough& p) { return p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH) && p.fight("одиночество"); } });
    EXPECT_EQ(beaten.count, 0u);

    report::section("AloneUnbeatableByHandAfterAirbrush", "«Одиночество» после аэрографа честной рукой не одолеть",
                    "Расчёт по правилу движка (средний удар): при любой привязанности к Яре и самой сильной руке мастерской (17) "
                    "десяти кликов в секунду не хватает. Ниже — целый маршрут до боя и выборка.",
                    { "<div class=shares>" + report::share("«одиночество» побеждено после аэрографа", beaten) + "</div>",
                      report::route("Маршрут до «одиночества» после аэрографа", ROUTE_ALONE_AFTER_AIRBRUSH, route),
                      report::histogram(sample(), { .title = "Сколько кликов в секунду нужно на «одиночестве»",
                                                    .subtitle = "по всем встречам боя в выборке, с округлением вверх; синие — сверх честной руки",
                                                    .value = [](const Playthrough& p) -> AOptional<int> {
                                                        const auto* f = p.fight("одиночество");
                                                        if (!f) return std::nullopt;
                                                        return int(std::ceil(f->cpsNeeded()));
                                                    },
                                                    .marker = int(HUMAN_CPS) + 1,
                                                    .markerLabel = "больше 10: честной руке не успеть" }) });
}

TEST(GameBalance, AloneBeatableByHandAtHome) {
    // without the workshop «одиночество» is beaten by an honest hand at his real strength there (events/Ch7.h, rule 2)
    for (int yara = 0; yara <= story::ch7::yaraBondMaxAtAlone; ++yara) {
        EXPECT_LE(kn::clicks::timeToWin(alone(false, yara), story::ch7::ALONE_STRENGTH_HOME, HUMAN_CPS), kn::clicks::TIME_LIMIT) << "Yara bond " << yara;
    }
    // in the sample: every home «одиночество» was beatable at 10 clicks a second, and some players bought the ticket
    const auto atHome = [](const Playthrough& p) { return p.fight("одиночество") && !p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH); };
    const auto beatable = measure({ .clickerCps = HUMAN_CPS, .outcome = [](const Playthrough& p) { return p.fight("одиночество")->beatable; }, .among = atHome });
    EXPECT_GT(beatable.of, 0u);
    EXPECT_EQ(beatable.count, beatable.of);
    const auto ticket = measure({ .clickerCps = HUMAN_CPS, .outcome = [](const Playthrough& p) { return p.has(Moment::PAPIK_BOUGHT_ONE_WAY_TICKET); }, .among = atHome });
    EXPECT_THAT(ticket.percent(), AllOf(Ge(40.0), Le(80.0)));   // measured 62% (29 of 47): he gives up a beatable fight now and then

    report::section("AloneBeatableByHandAtHome", "«Одиночество» дома по силам честной руке",
                    "Без мастерской босс слабее (ALONE_HOME): при любой привязанности к Яре 10 кликов/с хватает.",
                    { "<div class=shares>" + report::share("одолим дома", beatable) + report::share("билет куплен (дома, дошёл до боя)", ticket) + "</div>",
                      report::routes(ticket, 2) });
}

TEST(GameBalance, AloneBeatableByAutoclickerAtAnyYaraBond) {
    // the autoclicker beats the workshop's «одиночество» at every Yara bond, the weakest workshop hand included (rule 3)
    for (int yara = 0; yara <= story::ch7::yaraBondMaxAtAlone; ++yara) {
        EXPECT_LE(kn::clicks::timeToWin(alone(true, yara), story::ch7::ALONE_STRENGTH_WORKSHOP, AUTOCLICKER_CPS), kn::clicks::TIME_LIMIT) << "Yara bond " << yara;
    }
    // on whole routes: the same fight beatable at 50 a second, at a cold Yara and at the warmest one
    const auto cold = replay(ROUTE_ALONE_AFTER_AIRBRUSH, AUTOCLICKER_CPS);
    const auto warm = replay(ROUTE_THREE_NIGHTS, AUTOCLICKER_CPS);
    for (const auto* r : { &cold, &warm }) {
        const auto* fight = r->playthrough.fight("одиночество");
        ASSERT_TRUE(fight);
        EXPECT_TRUE(fight->beatable) << "Yara bond " << fight->yaraBond;
    }
    EXPECT_LT(cold.playthrough.fight("одиночество")->yaraBond, warm.playthrough.fight("одиночество")->yaraBond);
    // in the sample: every «одиночество» is beatable with the autoclicker
    const auto beatable = measure({ .clickerCps = AUTOCLICKER_CPS, .outcome = [](const Playthrough& p) { return p.fight("одиночество")->beatable; },
                                    .among = [](const Playthrough& p) { return p.fight("одиночество") != nullptr; } });
    EXPECT_EQ(beatable.count, beatable.of);

    report::section("AloneBeatableByAutoclickerAtAnyYaraBond", "Автокликер берёт «одиночество» при любой Яре",
                    "Расчёт: самая слабая рука мастерской (15) при 50 кликах/с успевает и при полном бонусе Яры. Маршруты: холодная и "
                    "самая тёплая Яра на бою.",
                    { "<div class=shares>" + report::share("одолим с автокликером", beatable) + "</div>",
                      report::note("Привязанность к Яре на бою: {} (маршрут до боя после аэрографа) и {} (маршрут 3x)."_format(
                          cold.playthrough.fight("одиночество")->yaraBond, warm.playthrough.fight("одиночество")->yaraBond)) });
}

TEST(GameBalance, CheatinOnlyOnTheWorkshopRoute) {
    // «читериш?» (achievements::CHEATIN) is given for beating «одиночество» after the airbrush, which only the autoclicker does
    const auto gaveCheatin = [](const Playthrough& p) { return p.gave(story::achievements::CHEATIN); };
    const auto honest = measure({ .clickerCps = HUMAN_CPS, .outcome = gaveCheatin });
    EXPECT_EQ(honest.count, 0u);   // an honest hand never gets it: the home «одиночество» is beaten without it
    const auto cheat = measure({ .clickerCps = AUTOCLICKER_CPS, .outcome = gaveCheatin });
    EXPECT_TRUE(std::ranges::all_of(cheat.routes, [](const Playthrough& p) { return p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH); }));
    const auto homeWinners = measure({ .clickerCps = AUTOCLICKER_CPS, .outcome = gaveCheatin, .among = [](const Playthrough& p) {
                                          const auto* f = p.fight("одиночество");
                                          return f && f->outcome != kn::clicks::Outcome::GAVE_UP && !p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);
                                      } });
    EXPECT_EQ(homeWinners.count, 0u);

    report::section("CheatinOnlyOnTheWorkshopRoute", "«читериш?» — только за «одиночество» после аэрографа",
                    "Честно ачивку не получить никогда; с автокликером — только тем, кто ходил на аэрограф.",
                    { "<div class=shares>" + report::share("«читериш?» честно", honest) + report::share("«читериш?» с автокликером", cheat) +
                          report::share("«читериш?» у победивших дома", homeWinners) + "</div>",
                      report::routes(cheat, 1) });
}

TEST(GameBalance, KuniNight) {
    // her night (chapter 10): she comes to his door herself (nightOpens: she kept the pink hair, he is close and plays back,
    // no daughter in her eyes). A reward of a warm road, not a default
    const auto night = measure({ .outcome = [](const Playthrough& p) { return p.saw(Night::KUNI); } });
    EXPECT_THAT(night.percent(), AllOf(Ge(2.5), Le(4.0)));   // measured 3.2%
    const auto amongPink = measure({ .outcome = [](const Playthrough& p) { return p.saw(Night::KUNI); },
                                     .among = [](const Playthrough& p) { return p.has(Moment::KUNI_KEPT_PINK_HAIR); } });

    report::section("KuniNight", "Ночь с Куни", "Глава 10: она приходит сама. Нужны розовые кончики (её решение), близость, игра в ответ и не «дочка».",
                    { "<div class=shares>" + report::share("ночь с Куни", night) + report::share("ночь среди оставивших розовые кончики", amongPink) + "</div>",
                      report::histogram(sample(), { .title = "Флирт к концу прохождения", .subtitle = "сколько раз он играл в ответ (flirts), все целые прохождения",
                                                    .value = [](const Playthrough& p) -> AOptional<int> { return p.ledger.flirts; },
                                                    .marker = Thresholds::nightFlirts,
                                                    .markerLabel = "nightFlirts" }),
                      report::routes(night) });
}

TEST(GameBalance, YaraCall) {
    // Yara calls after the workshop week only if he talked to her there and the bond reached yaraCall
    const auto talked = [](const Playthrough& p) { return p.has(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA); };
    const auto met = measure({ .outcome = talked });
    EXPECT_THAT(met.percent(), AllOf(Ge(1.2), Le(2.0)));   // measured 1.6%: the workshop and the fight with «соц. неловкость», two steps
    const auto called = measure({ .outcome = [](const Playthrough& p) { return passed(p, "yaraCall"); }, .among = talked });
    EXPECT_THAT(called.percent(), AllOf(Ge(5.0), Le(20.0)));   // measured 11% (35 of 320): a warm talk at the workshop is not enough

    report::section("YaraCall", "Яра звонит", "Звонок про гараж Валеры: только если он заговорил с ней в мастерской и привязанность ≥ yaraCall.",
                    { "<div class=shares>" + report::share("заговорил с Ярой", met) + report::share("Яра позвонила (среди заговоривших)", called) + "</div>",
                      report::checkHistogram(sample(), "yaraCall", "Привязанность к Яре у звонка"), report::routes(called, 1) });
}

TEST(GameBalance, YaraInvite) {
    // «позвать Яру» on the Friday: she says yes at yara ≥ yaraInvite
    const auto asked = [](const Playthrough& p) { return tookOption(p, "(позвать Яру)"); };
    const auto invited = measure({ .outcome = asked });
    EXPECT_THAT(invited.percent(), AllOf(Ge(0.0), Le(0.1)));   // measured 0.015% (3 of 20000)
    const auto came = measure({ .outcome = [](const Playthrough& p) { return passed(p, "yaraInvite"); }, .among = asked });
    EXPECT_THAT(came.percent(), AllOf(Ge(50.0), Le(100.0)));   // measured 3 of 3: whoever she called is warm enough (yaraInvite 4 > yaraCall 3)

    report::section("YaraInvite", "Яра на пятнице", "«(позвать Яру)» на пятничном выборе; её «давай» при привязанности ≥ yaraInvite.",
                    { "<div class=shares>" + report::share("позвал Яру", invited) + report::share("Яра пришла (среди позвавших)", came) + "</div>",
                      report::checkHistogram(sample(), "yaraInvite", "Привязанность к Яре у приглашения"), report::routes(came, 1) });
}

TEST(GameBalance, YaraNight) {
    // the night with Yara: «…поедешь ко мне?» — «поеду» at yara ≥ yaraGoesHome (8: a Yara fan gets there with a slip or two)
    const auto night = measure({ .outcome = [](const Playthrough& p) { return p.saw(Night::YARA); } });
    EXPECT_THAT(night.percent(), AllOf(Ge(0.0), Le(0.05)));   // measured 0.005% (1 of 20000): it takes a whole warm road
    const auto amongCame = measure({ .outcome = [](const Playthrough& p) { return p.saw(Night::YARA); },
                                     .among = [](const Playthrough& p) { return passed(p, "yaraInvite"); } });
    // possible by an honest hand: a saved route
    const auto route = replay(ROUTE_TWO_NIGHTS_HONEST, HUMAN_CPS);
    EXPECT_FALSE(route.diverged) << *route.diverged;
    EXPECT_TRUE(route.playthrough.saw(Night::YARA));
    EXPECT_TRUE(route.playthrough.endedIn(EndingId::JUMP_YARA));

    report::section("YaraNight", "Ночь с Ярой", "После пятницы с ней: «…поедешь ко мне?» — «поеду» при привязанности ≥ yaraGoesHome.",
                    { "<div class=shares>" + report::share("ночь с Ярой", night) + report::share("ночь с Ярой (среди тех, к кому она пришла)", amongCame) + "</div>",
                      report::checkHistogram(sample(), "yaraGoesHome", "Привязанность к Яре у «поедешь ко мне?»"),
                      report::route("Честный маршрут до ночи с Ярой", ROUTE_TWO_NIGHTS_HONEST, route) });
}

TEST(GameBalance, NikaVisit) {
    // «приезжай»: Nika offers the guest trip at nika ≥ nikaVisit; «приеду» is the trip to Moscow
    const auto offered = measure({ .outcome = [](const Playthrough& p) { return passed(p, "nikaVisit"); } });
    EXPECT_THAT(offered.percent(), AllOf(Ge(10.0), Le(15.0)));   // measured 12.6%
    const auto went = measure({ .outcome = [](const Playthrough& p) { return p.has(Moment::PAPIK_VISITED_NIKA); },
                                .among = [](const Playthrough& p) { return passed(p, "nikaVisit"); } });
    EXPECT_THAT(went.percent(), AllOf(Ge(14.0), Le(22.0)));   // measured 18%: «приеду» is one of four answers

    report::section("NikaVisit", "Ника зовёт в гости", "«приезжай» при привязанности к Нике ≥ nikaVisit; «приеду» — поездка в Москву.",
                    { "<div class=shares>" + report::share("Ника позвала", offered) + report::share("поехал (среди позванных)", went) + "</div>",
                      report::checkHistogram(sample(), "nikaVisit", "Привязанность к Нике у «приезжай»"), report::routes(went, 1) });
}

TEST(GameBalance, NikaMove) {
    // back from Moscow at nika ≥ nikaMoveTalk: «переезд» and «одиночество», both beaten buy the one-way ticket (→ 🪂 Ника)
    const auto boughtTicket = [](const Playthrough& p) { return p.has(Moment::PAPIK_BOUGHT_ONE_WAY_TICKET); };
    const auto ticket = measure({ .outcome = boughtTicket });
    EXPECT_THAT(ticket.percent(), AllOf(Ge(0.05), Le(0.3)));   // measured 0.14% (29 of 20000), all of them without the workshop
    const auto amongVisits = measure({ .outcome = boughtTicket, .among = [](const Playthrough& p) { return p.has(Moment::PAPIK_VISITED_NIKA); } });
    const auto withCheat = measure({ .clickerCps = AUTOCLICKER_CPS, .outcome = boughtTicket });
    EXPECT_GE(withCheat.count, ticket.count);   // the autoclicker only adds tickets (the workshop ones)

    report::section("NikaMove", "Переезд к Нике", "После поездки: «переезд» и «одиночество», оба побеждены — билет в один конец.",
                    { "<div class=shares>" + report::share("билет", ticket) + report::share("билет (среди съездивших)", amongVisits) + report::share("билет", withCheat) +
                          "</div>",
                      report::checkHistogram(sample(), "nikaMoveTalk", "Привязанность к Нике у «переезжай»"), report::routes(ticket, 1) });
}

TEST(GameBalance, EarlyBadEndings) {
    // the two 💀 endings: «Доброе утро, мой господин» (she made herself convenient) and «DELta» (she deleted herself). Most
    // random players end there: the warm road is a road, not a default
    const auto skull = measure({ .outcome = [](const Playthrough& p) { return p.endedIn(EndingId::SKULL); } });
    EXPECT_NEAR(skull.percent(), 47, 2);   // checks [45, 49] %, measured 46.8%
    const auto delta = measure({ .outcome = [](const Playthrough& p) { return p.endedIn(EndingId::DELTA); } });
    EXPECT_NEAR(delta.percent(), 33, 2);   // checks [31, 35] %, measured 33.2%

    report::section("EarlyBadEndings", "Ранние плохие концовки", "💀 «Доброе утро, мой господин» и 💀 «DELta»: где заканчивает случайный игрок.",
                    { "<div class=shares>" + report::share("«Доброе утро»", skull) + report::share("«DELta»", delta) + "</div>",
                      report::histogram(sample(), { .title = "Её «я» к концу прохождения", .subtitle = "kunisCharacterDevelopment, все целые прохождения",
                                                    .value = [](const Playthrough& p) -> AOptional<int> { return p.ledger.bonds.kunisCharacterDevelopment; },
                                                    .marker = Thresholds::confidentLookSelf,
                                                    .markerLabel = "confidentLookSelf: свой образ" }),
                      report::routes(delta, 1) });
}

TEST(GameBalance, EveryEndingReachableByHand) {
    // every ending is reachable at an honest pace: none is cheat-only. 🪂 Яра is the rarest, its route proves it
    report::Html tiles;
    for (const auto id : magic_enum::enum_values<EndingId>()) {
        const auto share = measure({ .outcome = [id](const Playthrough& p) { return p.endedIn(id); } });
        const bool byRoute = id == EndingId::JUMP_YARA && replay(ROUTE_TWO_NIGHTS_HONEST, HUMAN_CPS).playthrough.endedIn(id);
        EXPECT_TRUE(share.count > 0 || byRoute) << story::endingArgs(id).title << " is not reached by an honest hand";
        tiles += report::share(story::endingArgs(id).title, share);
    }
    report::section("EveryEndingReachableByHand", "Каждая концовка достижима честно", "Доля каждой концовки при 10 кликах/с; 🪂 Яра подтверждена ещё и маршрутом.",
                    { "<div class=shares>" + tiles + "</div>" });
}

TEST(GameBalance, KuniRomance) {
    // the true ending 🐾 «Не один» and her own look («Утро», self ≥ confidentLookSelf): the reward of the warm road with Kuni
    const auto paw = measure({ .outcome = [](const Playthrough& p) { return p.endedIn(EndingId::PAW); } });
    EXPECT_THAT(paw.percent(), AllOf(Ge(6.0), Le(8.5)));   // measured 7.2%
    const auto ownLook = measure({ .outcome = [](const Playthrough& p) { return p.has(Moment::KUNI_SHOWED_HER_OWN_LOOK); } });
    EXPECT_THAT(ownLook.percent(), AllOf(Ge(10.0), Le(13.0)));   // measured 11.6%
    const auto pawAfterNight = measure({ .outcome = [](const Playthrough& p) { return p.endedIn(EndingId::PAW); },
                                         .among = [](const Playthrough& p) { return p.saw(Night::KUNI); } });

    report::section("KuniRomance", "Роман с Куни", "🐾 «Не один» и её собственный образ в «Утре».",
                    { "<div class=shares>" + report::share("🐾 «Не один»", paw) + report::share("её свой образ", ownLook) + report::share("🐾 после ночи с ней", pawAfterNight) +
                          "</div>",
                      report::checkHistogram(sample(), "confidentLookSelf", "Её «я» в «Утре»"), report::routes(paw, 1) });
}

TEST(GameBalance, NoPlaythroughBreaksTheStory) {
    // a random playthrough that throws (a broken invariant, KN_RECALLS before a line that leans on an earlier event) is a
    // hole in the story: the report lists each kind with the choices to it
    const auto& s = sample();
    EXPECT_EQ(s.whole(), s.playthroughs.size()) << "see «Сломанные прохождения» in out/game_balance.html";
    report::section("NoPlaythroughBreaksTheStory", "Сломанные прохождения", "Прохождения, на которых история бросила исключение.", { report::broken(s) });
}
