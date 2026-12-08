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
#include <ranges>

using namespace balance;
using story::EndingId;
using story::Moment;
using story::Thresholds;
using story::achievements::CHEATIN;
using story::achievements::THREE_NIGHTS;
using testing::AllOf;
using testing::Ge;
using testing::Le;

namespace {

/// Every bond to Yara «одиночество» may meet: its HP grows with it up to the clamp.
constexpr auto EVERY_YARA_BOND = std::views::iota(0, story::ch7::yaraBondMaxAtAlone + 1);

/// «одиночество» (05_beforeparty/10_not_two_days/MoscowRelocation.cpp) as a ledger meets it: after the airbrush or at
/// home, at a Yara bond.
struct AloneAt {
    bool afterAirbrush = false;
    int yaraBond = 0;
};
kn::clicks::Foe alone(AloneAt args) {
    story::Ledger L;
    if (args.afterAirbrush) L.moments.add(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);
    L.bonds.papikBondToYara = args.yaraBond;
    return story::ch7::aloneFoe(L);
}

bool afterAirbrush(const Playthrough& p) { return p.has(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH); }
bool boughtTicket(const Playthrough& p) { return p.has(Moment::PAPIK_BOUGHT_ONE_WAY_TICKET); }
bool ticketAfterAirbrush(const Playthrough& p) { return afterAirbrush(p) && boughtTicket(p); }

bool metAlone(const Playthrough& p) { return bool(p.fight(foe::ALONE)); }
bool metAloneAfterAirbrush(const Playthrough& p) { return afterAirbrush(p) && metAlone(p); }
bool metAloneAtHome(const Playthrough& p) { return metAlone(p) && !afterAirbrush(p); }
bool wonAloneAtHome(const Playthrough& p) { return metAloneAtHome(p) && p.fight(foe::ALONE)->won(); }
// among the playthroughs that met it:
bool wonAlone(const Playthrough& p) { return p.fight(foe::ALONE)->won(); }
bool aloneBeatable(const Playthrough& p) { return p.fight(foe::ALONE)->beatable; }

/// The clicks a second «одиночество» needed, rounded up, where the playthrough met it.
AOptional<int> cpsToBeatAlone(const Playthrough& p) {
    const auto f = p.fight(foe::ALONE);
    if (!f) return std::nullopt;
    return int(std::ceil(f->cpsNeeded()));
}

/// «Утро» (06_finale/03_morning/Quiet.cpp) showed her own look: the short skirt, the top that bares her belly, no bra.
bool showedHerOwnLook(const Playthrough& p) { return p.has(Moment::KUNI_SHOWED_HER_OWN_LOOK); }

bool askedYara(const Playthrough& p) {
    return std::ranges::any_of(p.choices, [](const Taken& c) { return choiceText(c.text) == "(позвать Яру)"; });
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
    const auto yaraNights = measure({ .clickerCps = HUMAN_CPS, .outcome = saw(Night::YARA) });
    EXPECT_TRUE(std::ranges::all_of(yaraNights.routes, afterAirbrush)) << "an honest Yara night without the airbrush: the structural argument above no longer holds";
    const auto ticketsAfterAirbrush = measure({ .clickerCps = HUMAN_CPS, .outcome = ticketAfterAirbrush });
    EXPECT_EQ(ticketsAfterAirbrush.count, 0u) << "an honest hand bought the ticket after the airbrush";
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

    // 2. possible by beating «одиночество» after the airbrush with the autoclicker
    const auto cheat = replay(ROUTE_THREE_NIGHTS, AUTOCLICKER_CPS);
    EXPECT_FALSE(cheat.diverged) << *cheat.diverged;
    EXPECT_TRUE(sawThreeNights(cheat.playthrough)) << "the autoclicker route no longer gives all three nights";
    EXPECT_TRUE(afterAirbrush(cheat.playthrough));
    EXPECT_TRUE(cheat.playthrough.gave(CHEATIN));        // the autoclicker is what it took
    EXPECT_TRUE(cheat.playthrough.gave(THREE_NIGHTS));   // and the 3x reward is given
    // the same route by an honest hand stops at «одиночество»: given zero honest 3x, passing this proves that the 3x is
    // reached ONLY by beating «одиночество» with the autoclicker
    const auto byHand = replay(ROUTE_THREE_NIGHTS, HUMAN_CPS);
    EXPECT_TRUE(byHand.diverged) << "the 3x route was beaten by an honest hand";
    EXPECT_FALSE(sawThreeNights(byHand.playthrough));
    // a random player with the autoclicker almost never finds it: a reward for the one who looks for it
    const auto cheatShare = measure({ .clickerCps = AUTOCLICKER_CPS, .outcome = sawThreeNights });
    EXPECT_THAT(cheatShare.percent(), AllOf(Ge(0.0), Le(0.05)));
    EXPECT_TRUE(std::ranges::all_of(cheatShare.routes, gave(CHEATIN)));
    EXPECT_TRUE(std::ranges::all_of(cheatShare.routes, gave(THREE_NIGHTS)));

    // 3. the price of the 3x (the owner): to sleep with three girls is immoral, and the player pays for it with her own
    //    look (the short skirt, the top that bares her belly, no bra). No playthrough with all three nights ever sees it at
    //    «Утро». Today nothing gates it: «Утро» shows the look at her self ≥ confidentLookSelf whatever the nights, and
    //    her self is set in her interludes, apart from the nights: ROUTE_THREE_NIGHTS comes to «Утро» at exactly 5, and the
    //    search finds 3x roads from 1 to 10 (KN_BALANCE_SEARCH=threeNightsHighSelf, threeNightsWithoutOwnLook)
    const auto ownLookWithThreeNights = measure({ .clickerCps = AUTOCLICKER_CPS, .outcome = showedHerOwnLook, .among = sawThreeNights });
    EXPECT_EQ(ownLookWithThreeNights.count, 0u) << "a 3x playthrough saw her own look at «Утро»";
    EXPECT_FALSE(showedHerOwnLook(cheat.playthrough))
        << "the 3x route saw her own look at «Утро» (her self " << cheat.playthrough.ledger.bonds.kunisCharacterDevelopment
        << "): RED ON PURPOSE until the owner picks the gate that takes the look from the 3x (at «Утро», at FinalWake or in the epilogue)";

    report::section({
        .title = "3x: три ночи за одно прохождение",
        .about = "Ночь с Куни (гл. 10), с Ярой (пятница) и с Никой (🪂 эпилог) в одном прохождении. Замысел: честно невозможно, "
                 "с автокликером (победа над «одиночеством» после аэрографа) — возможно, за это ачивка.",
        .blocks = {
            report::shares({ { "три ночи, честно", honest }, { "три ночи, автокликер", cheatShare } }),
            report::route("Маршрут 3x (автокликер)", cheat),
            report::route("Тот же маршрут честной рукой", byHand),
            report::route("Лучшее, что нашёл честный поиск", best),
            report::note("Честный путь к ночи с Никой без билета — 💀-выход (её «я» ≤ −5 к пятнице, без горя по ней). "
                         "На дороге с её ночью после кабинета «я» растёт: розовые кончики +1, разговор после заметок +2. "
                         "Поиск опустил её «я» в кабинете до −7 (без ночи до −9), значит, к пятнице −4: не хватает ОДНОГО очка. "
                         "Любая правка, которая опустит её «я» на этой дороге, откроет честные 3x — этот тест скажет первым."),
            report::route("Самое низкое «я» на дороге с ночью Куни", lowest),
            report::shares({ { "свой образ Куни при трёх ночах (автокликер)", ownLookWithThreeNights } }),
            report::note("Цена 3x: переспать с тремя девушками аморально, и игрок платит за это её собственным образом "
                         "(короткая юбка, топик с открытым животом, без лифчика). Ни одно прохождение с тремя ночами не видит его "
                         "на «Утре»: в выборке {} из {}, на маршруте 3x её «я» {} при пороге {}. "
                         "Её «я» ставят её интерлюдии, ночи его не трогают: поиск (KN_BALANCE_SEARCH=threeNightsHighSelf и "
                         "threeNightsWithoutOwnLook) нашёл дороги 3x с «я» от 1 до 10 (потолок). Пока сторож не выбран, тест красный."_format(
                             ownLookWithThreeNights.count, ownLookWithThreeNights.of, cheat.playthrough.ledger.bonds.kunisCharacterDevelopment,
                             Thresholds::confidentLookSelf)),
        },
    });
}

TEST(GameBalance, AloneUnbeatableByHandAfterAirbrush) {
    // «одиночество» after the airbrush is a deliberate trap (events/Ch7.h, rule 1): the one who wants Nika replays the game
    // without the workshop, or cheats.
    // 1. by calculation: at every Yara bond the strongest hand of the workshop road (17) at 10 clicks a second does not beat
    //    it within its clock
    for (const int yara : EVERY_YARA_BOND) {
        EXPECT_GT(kn::clicks::timeToWin(alone({ .afterAirbrush = true, .yaraBond = yara }), story::ch7::ALONE_STRENGTH_WORKSHOP_YARA, HUMAN_CPS),
                  kn::clicks::TIME_LIMIT)
            << "Yara bond " << yara;
    }
    // 2. on a whole route: the fight is offered after the airbrush, and the honest hand is knocked down
    const auto route = replay(ROUTE_ALONE_AFTER_AIRBRUSH, HUMAN_CPS);
    EXPECT_FALSE(route.diverged) << *route.diverged;
    const auto fight = route.playthrough.fight(foe::ALONE);
    ASSERT_TRUE(fight) << "ROUTE_ALONE_AFTER_AIRBRUSH no longer reaches «одиночество»: KN_BALANCE_SEARCH=aloneAfterAirbrush";
    EXPECT_TRUE(afterAirbrush(route.playthrough));
    EXPECT_FALSE(fight->beatable);
    EXPECT_FALSE(boughtTicket(route.playthrough));
    // 3. in the sample: nobody beat it by hand after the airbrush
    const auto beaten = measure({ .clickerCps = HUMAN_CPS, .outcome = wonAlone, .among = metAloneAfterAirbrush });
    EXPECT_EQ(beaten.count, 0u);

    report::section({
        .title = "«Одиночество» после аэрографа честной рукой не одолеть",
        .about = "Расчёт по правилу движка (средний удар): при любой привязанности к Яре и самой сильной руке мастерской (17) "
                 "десяти кликов в секунду не хватает. Ниже — целый маршрут до боя и выборка.",
        .blocks = {
            report::shares({ { "«одиночество» побеждено после аэрографа", beaten } }),
            report::route("Маршрут до «одиночества» после аэрографа", route),
            report::histogram({
                .title = "Сколько кликов в секунду нужно на «одиночестве»",
                .subtitle = "по всем встречам боя в выборке, с округлением вверх; синие — сверх честной руки",
                .value = cpsToBeatAlone,
                .marker = int(HUMAN_CPS) + 1,
                .markerLabel = "больше 10: честной руке не успеть",
            }),
        },
    });
}

TEST(GameBalance, AloneBeatableByHandAtHome) {
    // without the workshop «одиночество» is beaten by an honest hand at his real strength there (events/Ch7.h, rule 2)
    for (const int yara : EVERY_YARA_BOND) {
        EXPECT_LE(kn::clicks::timeToWin(alone({ .afterAirbrush = false, .yaraBond = yara }), story::ch7::ALONE_STRENGTH_HOME, HUMAN_CPS), kn::clicks::TIME_LIMIT)
            << "Yara bond " << yara;
    }
    // in the sample: every home «одиночество» was beatable at 10 clicks a second, and some players bought the ticket
    const auto beatable = measure({ .clickerCps = HUMAN_CPS, .outcome = aloneBeatable, .among = metAloneAtHome });
    EXPECT_GT(beatable.of, 0u);
    EXPECT_EQ(beatable.count, beatable.of);
    const auto ticket = measure({ .clickerCps = HUMAN_CPS, .outcome = boughtTicket, .among = metAloneAtHome });
    EXPECT_THAT(ticket.percent(), AllOf(Ge(40.0), Le(80.0)));   // measured 62% (29 of 47): he gives up a beatable fight now and then

    report::section({
        .title = "«Одиночество» дома по силам честной руке",
        .about = "Без мастерской босс слабее (ALONE_HOME): при любой привязанности к Яре 10 кликов/с хватает.",
        .blocks = {
            report::shares({ { "одолим дома", beatable }, { "билет куплен (дома, дошёл до боя)", ticket } }),
            report::routes(ticket, 2),
        },
    });
}

TEST(GameBalance, AloneBeatableByAutoclickerAtAnyYaraBond) {
    // the autoclicker beats the workshop's «одиночество» at every Yara bond, the weakest workshop hand included (rule 3)
    for (const int yara : EVERY_YARA_BOND) {
        EXPECT_LE(kn::clicks::timeToWin(alone({ .afterAirbrush = true, .yaraBond = yara }), story::ch7::ALONE_STRENGTH_WORKSHOP, AUTOCLICKER_CPS), kn::clicks::TIME_LIMIT)
            << "Yara bond " << yara;
    }
    // on whole routes: the same fight beatable at 50 a second, at a cold Yara and at the warmest one
    const auto coldYara = replay(ROUTE_ALONE_AFTER_AIRBRUSH, AUTOCLICKER_CPS);
    const auto warmYara = replay(ROUTE_THREE_NIGHTS, AUTOCLICKER_CPS);
    const auto cold = coldYara.playthrough.fight(foe::ALONE);
    const auto warm = warmYara.playthrough.fight(foe::ALONE);
    ASSERT_TRUE(cold && warm);
    EXPECT_TRUE(cold->beatable) << "Yara bond " << cold->yaraBond;
    EXPECT_TRUE(warm->beatable) << "Yara bond " << warm->yaraBond;
    EXPECT_LT(cold->yaraBond, warm->yaraBond);
    // in the sample: every «одиночество» is beatable with the autoclicker
    const auto beatable = measure({ .clickerCps = AUTOCLICKER_CPS, .outcome = aloneBeatable, .among = metAlone });
    EXPECT_EQ(beatable.count, beatable.of);

    report::section({
        .title = "Автокликер берёт «одиночество» при любой Яре",
        .about = "Расчёт: самая слабая рука мастерской (15) при 50 кликах/с успевает и при полном бонусе Яры. Маршруты: холодная и "
                 "самая тёплая Яра на бою.",
        .blocks = {
            report::shares({ { "одолим с автокликером", beatable } }),
            report::note("Привязанность к Яре на бою: {} (маршрут до боя после аэрографа) и {} (маршрут 3x)."_format(cold->yaraBond, warm->yaraBond)),
        },
    });
}

TEST(GameBalance, CheatinOnlyOnTheWorkshopRoute) {
    // «читериш?» (achievements::CHEATIN) is given for beating «одиночество» after the airbrush, which only the autoclicker does
    const auto honest = measure({ .clickerCps = HUMAN_CPS, .outcome = gave(CHEATIN) });
    EXPECT_EQ(honest.count, 0u);   // an honest hand never gets it: the home «одиночество» is beaten without it
    const auto cheat = measure({ .clickerCps = AUTOCLICKER_CPS, .outcome = gave(CHEATIN) });
    EXPECT_TRUE(std::ranges::all_of(cheat.routes, afterAirbrush));
    const auto homeWinners = measure({ .clickerCps = AUTOCLICKER_CPS, .outcome = gave(CHEATIN), .among = wonAloneAtHome });
    EXPECT_EQ(homeWinners.count, 0u);

    report::section({
        .title = "«читериш?» — только за «одиночество» после аэрографа",
        .about = "Честно ачивку не получить никогда; с автокликером — только тем, кто ходил на аэрограф.",
        .blocks = {
            report::shares({ { "«читериш?» честно", honest }, { "«читериш?» с автокликером", cheat }, { "«читериш?» у победивших дома", homeWinners } }),
            report::routes(cheat, 1),
        },
    });
}

TEST(GameBalance, KuniNight) {
    // her night (chapter 10): she comes to his door herself (nightOpens: she kept the pink hair, he is close and plays back,
    // no daughter in her eyes). A reward of a warm road, not a default
    const auto night = measure({ .outcome = saw(Night::KUNI) });
    EXPECT_THAT(night.percent(), AllOf(Ge(2.5), Le(4.0)));   // measured 3.2%
    const auto amongPink = measure({ .outcome = saw(Night::KUNI), .among = has(Moment::KUNI_KEPT_PINK_HAIR) });

    report::section({
        .title = "Ночь с Куни",
        .about = "Глава 10: она приходит сама. Нужны розовые кончики (её решение), близость, игра в ответ и не «дочка».",
        .blocks = {
            report::shares({ { "ночь с Куни", night }, { "ночь среди оставивших розовые кончики", amongPink } }),
            report::histogram({
                .title = "Флирт к концу прохождения",
                .subtitle = "сколько раз он играл в ответ (flirts), все целые прохождения",
                .value = [](const Playthrough& p) -> AOptional<int> { return p.ledger.flirts; },
                .marker = Thresholds::nightFlirts,
                .markerLabel = "nightFlirts",
            }),
            report::routes(night),
        },
    });
}

TEST(GameBalance, YaraCall) {
    // Yara calls after the workshop week only if he talked to her there and the bond reached yaraCall
    const auto talked = has(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    const auto met = measure({ .outcome = talked });
    EXPECT_THAT(met.percent(), AllOf(Ge(1.2), Le(2.0)));   // measured 1.6%: the workshop and the fight with «соц. неловкость», two steps
    const auto called = measure({ .outcome = passed(KN_THRESHOLD(yaraCall)), .among = talked });
    EXPECT_THAT(called.percent(), AllOf(Ge(5.0), Le(20.0)));   // measured 11% (35 of 320): a warm talk at the workshop is not enough

    report::section({
        .title = "Яра звонит",
        .about = "Звонок про гараж Валеры: только если он заговорил с ней в мастерской и привязанность ≥ yaraCall.",
        .blocks = {
            report::shares({ { "заговорил с Ярой", met }, { "Яра позвонила (среди заговоривших)", called } }),
            report::checkHistogram({ .threshold = KN_THRESHOLD(yaraCall), .title = "Привязанность к Яре у звонка" }),
            report::routes(called, 1),
        },
    });
}

TEST(GameBalance, YaraInvite) {
    // «позвать Яру» on the Friday: she says yes at yara ≥ yaraInvite
    const auto invited = measure({ .outcome = askedYara });
    EXPECT_THAT(invited.percent(), AllOf(Ge(0.0), Le(0.1)));   // measured 0.015% (3 of 20000)
    const auto came = measure({ .outcome = passed(KN_THRESHOLD(yaraInvite)), .among = askedYara });
    EXPECT_THAT(came.percent(), AllOf(Ge(50.0), Le(100.0)));   // measured 3 of 3: whoever she called is warm enough (yaraInvite 4 > yaraCall 3)

    report::section({
        .title = "Яра на пятнице",
        .about = "«(позвать Яру)» на пятничном выборе; её «давай» при привязанности ≥ yaraInvite.",
        .blocks = {
            report::shares({ { "позвал Яру", invited }, { "Яра пришла (среди позвавших)", came } }),
            report::checkHistogram({ .threshold = KN_THRESHOLD(yaraInvite), .title = "Привязанность к Яре у приглашения" }),
            report::routes(came, 1),
        },
    });
}

TEST(GameBalance, YaraNight) {
    // the night with Yara: «…поедешь ко мне?» — «поеду» at yara ≥ yaraGoesHome (8: a Yara fan gets there with a slip or two)
    const auto night = measure({ .outcome = saw(Night::YARA) });
    EXPECT_THAT(night.percent(), AllOf(Ge(0.0), Le(0.05)));   // measured 0.005% (1 of 20000): it takes a whole warm road
    const auto amongCame = measure({ .outcome = saw(Night::YARA), .among = passed(KN_THRESHOLD(yaraInvite)) });
    // possible by an honest hand: a saved route
    const auto route = replay(ROUTE_TWO_NIGHTS_HONEST, HUMAN_CPS);
    EXPECT_FALSE(route.diverged) << *route.diverged;
    EXPECT_TRUE(route.playthrough.saw(Night::YARA));
    EXPECT_TRUE(route.playthrough.endedIn(EndingId::JUMP_YARA));

    report::section({
        .title = "Ночь с Ярой",
        .about = "После пятницы с ней: «…поедешь ко мне?» — «поеду» при привязанности ≥ yaraGoesHome.",
        .blocks = {
            report::shares({ { "ночь с Ярой", night }, { "ночь с Ярой (среди тех, к кому она пришла)", amongCame } }),
            report::checkHistogram({ .threshold = KN_THRESHOLD(yaraGoesHome), .title = "Привязанность к Яре у «поедешь ко мне?»" }),
            report::route("Честный маршрут до ночи с Ярой", route),
        },
    });
}

TEST(GameBalance, NikaVisit) {
    // «приезжай»: Nika offers the guest trip at nika ≥ nikaVisit; «приеду» is the trip to Moscow
    const auto offered = measure({ .outcome = passed(KN_THRESHOLD(nikaVisit)) });
    EXPECT_THAT(offered.percent(), AllOf(Ge(10.0), Le(15.0)));   // measured 12.6%
    const auto went = measure({ .outcome = has(Moment::PAPIK_VISITED_NIKA), .among = passed(KN_THRESHOLD(nikaVisit)) });
    EXPECT_THAT(went.percent(), AllOf(Ge(14.0), Le(22.0)));   // measured 18%: «приеду» is one of four answers

    report::section({
        .title = "Ника зовёт в гости",
        .about = "«приезжай» при привязанности к Нике ≥ nikaVisit; «приеду» — поездка в Москву.",
        .blocks = {
            report::shares({ { "Ника позвала", offered }, { "поехал (среди позванных)", went } }),
            report::checkHistogram({ .threshold = KN_THRESHOLD(nikaVisit), .title = "Привязанность к Нике у «приезжай»" }),
            report::routes(went, 1),
        },
    });
}

TEST(GameBalance, NikaMove) {
    // back from Moscow at nika ≥ nikaMoveTalk: «переезд» and «одиночество», both beaten buy the one-way ticket (→ 🪂 Ника)
    const auto ticket = measure({ .outcome = boughtTicket });
    EXPECT_THAT(ticket.percent(), AllOf(Ge(0.05), Le(0.3)));   // measured 0.14% (29 of 20000), all of them without the workshop
    const auto amongVisits = measure({ .outcome = boughtTicket, .among = has(Moment::PAPIK_VISITED_NIKA) });
    const auto withCheat = measure({ .clickerCps = AUTOCLICKER_CPS, .outcome = boughtTicket });
    EXPECT_GE(withCheat.count, ticket.count);   // the autoclicker only adds tickets (the workshop ones)

    report::section({
        .title = "Переезд к Нике",
        .about = "После поездки: «переезд» и «одиночество», оба побеждены — билет в один конец.",
        .blocks = {
            report::shares({ { "билет", ticket }, { "билет (среди съездивших)", amongVisits }, { "билет", withCheat } }),
            report::checkHistogram({ .threshold = KN_THRESHOLD(nikaMoveTalk), .title = "Привязанность к Нике у «переезжай»" }),
            report::routes(ticket, 1),
        },
    });
}

TEST(GameBalance, EarlyBadEndings) {
    // the two 💀 endings: «Доброе утро, мой господин» (she made herself convenient) and «DELta» (she deleted herself). Most
    // random players end there: the warm road is a road, not a default
    const auto skull = measure({ .outcome = endedIn(EndingId::SKULL) });
    EXPECT_NEAR(skull.percent(), 47, 2);   // checks [45, 49] %, measured 46.8%
    const auto delta = measure({ .outcome = endedIn(EndingId::DELTA) });
    EXPECT_NEAR(delta.percent(), 33, 2);   // checks [31, 35] %, measured 33.2%

    report::section({
        .title = "Ранние плохие концовки",
        .about = "💀 «Доброе утро, мой господин» и 💀 «DELta»: где заканчивает случайный игрок.",
        .blocks = {
            report::shares({ { "«Доброе утро»", skull }, { "«DELta»", delta } }),
            report::histogram({
                .title = "Её «я» к концу прохождения",
                .subtitle = "kunisCharacterDevelopment, все целые прохождения",
                .value = [](const Playthrough& p) -> AOptional<int> { return p.ledger.bonds.kunisCharacterDevelopment; },
                .marker = Thresholds::confidentLookSelf,
                .markerLabel = "confidentLookSelf: свой образ",
            }),
            report::routes(delta, 1),
        },
    });
}

TEST(GameBalance, EveryEndingReachableByHand) {
    // every ending is reachable at an honest pace: none is cheat-only. 🪂 Яра is the rarest, its route proves it
    const auto yaraRoute = replay(ROUTE_TWO_NIGHTS_HONEST, HUMAN_CPS);
    AVector<report::Tile> tiles;
    for (const auto id : magic_enum::enum_values<EndingId>()) {
        const auto title = story::endingArgs(id).title;
        const auto share = measure({ .outcome = endedIn(id) });
        const bool byRoute = id == EndingId::JUMP_YARA && yaraRoute.playthrough.endedIn(id);
        EXPECT_TRUE(share.count > 0 || byRoute) << title << " is not reached by an honest hand";
        tiles.push_back({ title, share });
    }

    report::section({
        .title = "Каждая концовка достижима честно",
        .about = "Доля каждой концовки при 10 кликах/с; 🪂 Яра подтверждена ещё и маршрутом.",
        .blocks = { report::shares(std::move(tiles)) },
    });
}

TEST(GameBalance, KuniRomance) {
    // the true ending 🐾 «Не один» and her own look («Утро», self ≥ confidentLookSelf): the reward of the warm road with Kuni
    const auto paw = measure({ .outcome = endedIn(EndingId::PAW) });
    EXPECT_THAT(paw.percent(), AllOf(Ge(6.0), Le(8.5)));   // measured 7.2%
    const auto ownLook = measure({ .outcome = has(Moment::KUNI_SHOWED_HER_OWN_LOOK) });
    EXPECT_THAT(ownLook.percent(), AllOf(Ge(10.0), Le(13.0)));   // measured 11.6%
    const auto pawAfterNight = measure({ .outcome = endedIn(EndingId::PAW), .among = saw(Night::KUNI) });

    report::section({
        .title = "Роман с Куни",
        .about = "🐾 «Не один» и её собственный образ в «Утре».",
        .blocks = {
            report::shares({ { "🐾 «Не один»", paw }, { "её свой образ", ownLook }, { "🐾 после ночи с ней", pawAfterNight } }),
            report::checkHistogram({ .threshold = KN_THRESHOLD(confidentLookSelf), .title = "Её «я» в «Утре»" }),
            report::routes(paw, 1),
        },
    });
}

TEST(GameBalance, NoPlaythroughBreaksTheStory) {
    // a random playthrough that throws (a broken invariant, KN_RECALLS before a line that leans on an earlier event) is a
    // hole in the story: the report lists each kind with the choices to it
    const auto& s = sample();
    EXPECT_EQ(s.whole(), s.playthroughs.size()) << "see «Сломанные прохождения» in out/game_balance.html";

    report::section({ .title = "Сломанные прохождения", .about = "Прохождения, на которых история бросила исключение.", .blocks = { report::broken(s) } });
}
