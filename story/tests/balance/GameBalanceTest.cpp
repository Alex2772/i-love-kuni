// The game's balance in numbers: the share of each outcome a player meets, and proofs of what is possible and what is not.
// The game is too long to play every route by hand, so the mechanics are pinned here, the intimate scenes with the girls
// first of all.
//
// How it is measured (Balance.h): a Monte Carlo sample of uniform random players (every option shown equally likely, the
// same seeds on every run), at an honest pace of clicks (10 a second) and with the autoclicker (70); shares come with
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
using story::achievements::XXX;
using testing::AllOf;
using testing::Ge;
using testing::Le;

namespace {

/// How often a player aimed at the 3x road strays from it: at every choice, a random other option (TEST XXX).
constexpr double AIMED_DEVIATION = 0.05;
/// The same for a careful player with a walkthrough and a careless one: how fragile the road is.
constexpr double CAREFUL_SLIP = 0.01;
constexpr double CARELESS_SLIP = 0.10;

/// Every bond to Yara «одиночество» may meet: its HP grows with it up to the clamp.
constexpr auto EVERY_YARA_BOND = std::views::iota(0, story::beforeparty::not_two_days::yaraBondMaxAtAlone + 1);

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
    return story::beforeparty::not_two_days::aloneFoe(L);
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

/// «Утро» (06_finale/03_morning/Quiet.cpp) showed her own look: the short skirt, the top that bares her belly, no bra. The
/// marker of eligibility for 🐾 before the final answer (events/Ch7.h showsHerOwnLook).
bool showedHerOwnLook(const Playthrough& p) { return p.has(Moment::KUNI_SHOWED_HER_OWN_LOOK); }

/// The option with this text was taken somewhere in the playthrough.
Predicate took(AStringView text) {
    return [text = AString(text)](const Playthrough& p) {
        return std::ranges::any_of(p.choices, [&](const Taken& c) { return choiceText(c.text) == text; });
    };
}
const auto askedYara = took("(позвать Яру)");                                   // 06_finale/01_friday/Friday.cpp
const auto askedYaraHome = took("«…поедешь ко мне?»");                           // PartyYara.cpp leave()

/// Of a night's playthroughs, the share whose scene was on a page: what the player was shown of the night the story counts
/// (Balance.h Night). A cut scene shows here as «ни разу», the night's own tile stays.
report::Tile sceneTile(Night night, AStringView who) {
    const auto name = AString(who);
    return { .label = "сцена ночи показана (из {})"_format(name),
             .share = measure({ .outcome = sawScene(night), .among = saw(night) }),
             .who = name };
}

/// How wide a road is: its route played exactly, but at one choice of it another button, every other button of every choice
/// tried. A choice is load-bearing when no other button on it keeps the road, free when every one does.
struct Width {
    AVector<AString> loadBearing;   // the buttons that can't be replaced, in story order
    AVector<AString> replaceable;   // some other button keeps the road too
    size_t free = 0;                // every other button keeps it
    size_t choices = 0;             // the choices asked on the road; a fight is not one: to give up is to lose by definition
};

Width width(const Replay& along, const Predicate& goal) {
    const auto& road = along.playthrough;
    const auto route = routeOf(road);   // followed as replay() does: its next button where offered, else the first
    Width w;
    for (size_t k = 0; k < road.choices.size(); ++k) {
        const auto& c = road.choices[k];
        if (c.fight || c.options < 2) continue;
        ++w.choices;
        size_t kept = 0;
        for (uint16_t other = 0; other < c.options; ++other) {
            if (other == c.index) continue;
            size_t next = 0;
            const auto p = play(road.clickerCps, [&](const Offer& offer) -> size_t {
                const auto planned = [&]() -> size_t {
                    if (next >= route.size()) return 0;
                    const auto it = std::ranges::find(offer.options, route[next]);
                    if (it == offer.options.end()) return 0;
                    ++next;
                    return size_t(it - offer.options.begin());
                }();
                return offer.at == k ? other : planned;
            });
            if (goal(p)) ++kept;
        }
        const auto text = choiceText(c.text);
        if (kept == 0) w.loadBearing.push_back(text);
        else if (kept < c.options - 1) w.replaceable.push_back(text);
        else ++w.free;
    }
    return w;
}


// ---------------------------------------------------------------------------------------------------------------------
// The gates of the outcomes that need several conditions at once, as the story checks them: the funnels of the report

bool talkedToYara(const Playthrough& p) { return p.has(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA); }
bool wentToYarasGym(const Playthrough& p) { return p.has(Moment::PAPIK_SAID_YES_TO_YARAS_GYM); }   // her «поеду» needs it (PartyYara.cpp)
bool visitedNika(const Playthrough& p) { return p.has(Moment::PAPIK_VISITED_NIKA); }
bool keptPinkHair(const Playthrough& p) { return p.has(Moment::KUNI_KEPT_PINK_HAIR); }
bool cameToChapter11(const Playthrough& p) { return bool(p.bondsAt("Прыгнуть ещё раз")); }   // 05_beforeparty/01_invitation/Chapter7.cpp

// nightOpens (events/Ch6.h) piece by piece, on the ledger it decides on: the end of the hug
bool cameToNightDoor(const Playthrough& p) { return bool(p.atNightDoor); }
bool closeAtNightDoor(const Playthrough& p) { return p.atNightDoor->bonds.papikBondToKuni >= Thresholds::nightBond; }
bool noDaughterAtNightDoor(const Playthrough& p) { return p.atNightDoor->bonds.papikPerceivesKuniAsDaughter <= Thresholds::nightDaughterMax; }
bool flirtedEnough(const Playthrough& p) { return p.atNightDoor->flirts >= Thresholds::nightFlirts; }
AOptional<int> flirtsAtNightDoor(const Playthrough& p) {
    if (!p.atNightDoor) return std::nullopt;
    return p.atNightDoor->flirts;
}

// «переезд» and «одиночество» (06_finale/02_saturday/MoveFight.cpp, the Saturday after the party): the ticket is «в бой»
// after the first and a win of the second
bool beatMove(const Playthrough& p) { return p.fight(foe::MOVE) && p.fight(foe::MOVE)->won(); }
bool foughtOnAfterMove(const Playthrough& p) { return p.fight(foe::MOVE)->outcome == kn::clicks::Outcome::FIGHT_ON; }
bool beatAlone(const Playthrough& p) { return metAlone(p) && wonAlone(p); }

// finale_act::morning::resolveEnding (events/Ch7.h) for «я тебя вижу» → 🐾, on the ledger as the playthrough ended
/// Came to chapter 15 «Утро»: its card was met, and it was not the 💀 morning behind the same card (99_endings/skull/SkullMorning.cpp).
bool cameToMorning(const Playthrough& p) {
    const bool card = std::ranges::any_of(p.chapters, [](const ChapterCard& c) { return c.title.contains(MORNING); });
    return card && !p.endedIn(EndingId::SKULL);
}
bool noWayOut(const Playthrough& p) { return !boughtTicket(p) && !p.has(Moment::PAPIK_AND_YARA_WENT_HOME); }   // else «мне надо идти» only (Final.cpp)
bool closeAtTheEnd(const Playthrough& p) { return p.ledger.bonds.papikBondToKuni >= Thresholds::pawKuni; }
bool noDaughterAtTheEnd(const Playthrough& p) { return p.ledger.bonds.papikPerceivesKuniAsDaughter <= Thresholds::pawDaughterMax; }
bool herselfAtTheEnd(const Playthrough& p) { return p.ledger.bonds.kunisCharacterDevelopment >= Thresholds::pawSelf; }
/// The Friday he took her to, his deed of 🐾 (the author, 2026-12-12): beforeparty::invitation::Result::kuniAtParty(), which
/// the ledger does not carry, so the playthrough's own choice says it (Friday.cpp, the option text)
bool partyWithKuni(const Playthrough& p) {
    const auto texts = p.choiceTexts();
    return std::ranges::find(texts, "«пошли вместе»") != texts.end();
}

/// The Yara road up to her call, gate by gate.
AVector<Gate> yaraCallGates() {
    return {
        { "пошёл на аэрограф (PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH)", afterAirbrush },
        { "заговорил с Ярой: «соц. неловкость» побеждена (PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA)", talkedToYara },
        { "дошёл до гл. 11 «Прыгнуть ещё раз» (не DELta/💀 раньше)", cameToChapter11 },
        { "Яра позвонила: привязанность ≥ {} (yaraCalls, yaraCall)"_format(Thresholds::yaraCall), passed(KN_THRESHOLD(yaraCall)) },
    };
}
/// … and on to her «давай» on the Friday (YaraNight continues it).
AVector<Gate> yaraInviteGates() {
    auto gates = yaraCallGates();
    gates.push_back({ "«(позвать Яру)» на пятнице (только после звонка)", askedYara });
    gates.push_back({ "её «давай»: привязанность ≥ {} (yaraInvite)"_format(Thresholds::yaraInvite), passed(KN_THRESHOLD(yaraInvite)) });
    return gates;
}

}   // namespace

TEST(GameBalance, XXX) {
    // «3x»: the intimate scenes with all three romanceable characters (Kuni, Yara, Nika) in one playthrough. The author's
    // design: impossible by an honest hand, possible by beating «одиночество» after the airbrush with the autoclicker.
    // 1. impossible without cheating. By structure: Yara's night needs her call, and she is met only at the airbrush
    //    workshop; after the airbrush «одиночество» wants ~49 clicks a second on the warmest road (static_asserts in events/Ch7.h),
    //    so an honest hand never buys the ticket to Nika with Yara on the road. The 💀 exit to Nika's night (her self at the floor
    //    after the Friday) is gone (owner, 2026-12-14: after the crisis she never dies), so this is the only road.
    // 4. and kindness alone does not assemble it (the owner, 2026-12-21): the girls cost each other (world::workshop::YaraHelmet:
    //    Yara +2, Nika −3; world::care::StrokeSteady: Yara +2, Kuni −1) and «переезжай» asks nikaMoveTalk 8 (was 5). The author's own
    //    road, ROUTE_AUTHOR, came to the three nights by doing right by each of them; it must keep stopping there, and so must the same road with his one kind button in
    //    Nika's favour changed (at the helmet's −2 that road was the 3x again: hence −3).
    const auto honest = measure({ .clickerCps = HUMAN_CPS, .outcome = sawThreeNights });
    EXPECT_EQ(honest.percent(), 0.0);
    const auto yaraNights = measure({ .clickerCps = HUMAN_CPS, .outcome = saw(Night::YARA) });
    EXPECT_TRUE(std::ranges::all_of(yaraNights.routes, afterAirbrush)) << "an honest Yara night without the airbrush: the structural argument above no longer holds";
    const auto ticketsAfterAirbrush = measure({ .clickerCps = HUMAN_CPS, .outcome = ticketAfterAirbrush });
    EXPECT_EQ(ticketsAfterAirbrush.count, 0u) << "an honest hand bought the ticket after the airbrush";
    // the honest search's best: Kuni and Yara, never Nika on top
    const auto best = replay(ROUTE_TWO_NIGHTS_HONEST, HUMAN_CPS);
    EXPECT_FALSE(best.diverged) << *best.diverged;
    EXPECT_FALSE(sawThreeNights(best.playthrough)) << "the honest route gives all three nights: a bug of the design";
    // the author's own road (GameBalanceRoutes.h ROUTE_AUTHOR: his save of 2026-12-21): what it gives on the story as it is
    const auto author = replay(ROUTE_AUTHOR, AUTOCLICKER_CPS, DRAWS_AUTHOR);
    EXPECT_FALSE(sawThreeNights(author.playthrough)) << "the author's kind road assembles the 3x again: a cross-cost of the girls is gone";
    // …and one kind button further in Nika's favour: the same road, but he writes to her in the first chapter
    // (meeting::chats::NikaStarted: Nika +2 instead of Barsuk's +1; his «(не писать Нике)» was Kuni +1). At the helmet's −2
    // this road was the 3x again: hence −3.
    Route authorWrote = ROUTE_AUTHOR;
    for (auto& option : authorWrote) {
        if (option == "(не писать Нике)") option = "(позвать Нику на созвон ещё раз)";
    }
    const auto wrote = replay(authorWrote, AUTOCLICKER_CPS, DRAWS_AUTHOR);
    EXPECT_FALSE(sawThreeNights(wrote.playthrough)) << "one kind button in Nika's favour assembles the 3x again: raise the helmet's price";

    // 2. possible by beating «одиночество» after the airbrush with the autoclicker
    const auto cheat = replay(ROUTE_THREE_NIGHTS, AUTOCLICKER_CPS);
    EXPECT_FALSE(cheat.diverged) << *cheat.diverged;
    EXPECT_TRUE(sawThreeNights(cheat.playthrough)) << "the autoclicker route no longer gives all three nights";
    EXPECT_TRUE(afterAirbrush(cheat.playthrough));
    EXPECT_TRUE(cheat.playthrough.gave(CHEATIN));        // the autoclicker is what it took
    EXPECT_TRUE(cheat.playthrough.gave(XXX));   // and the 3x reward is given
    // the same route by an honest hand stops at «одиночество»: given zero honest 3x, passing this proves that the 3x is
    // reached ONLY by beating «одиночество» with the autoclicker
    const auto byHand = replay(ROUTE_THREE_NIGHTS, HUMAN_CPS);
    EXPECT_TRUE(byHand.diverged) << "the 3x route was beaten by an honest hand";
    EXPECT_FALSE(sawThreeNights(byHand.playthrough));
    // a random player with the autoclicker almost never finds it: a reward for the one who looks for it
    const auto cheatShare = measure({ .clickerCps = AUTOCLICKER_CPS, .outcome = sawThreeNights });
    EXPECT_THAT(cheatShare.percent(), AllOf(Ge(0.0), Le(0.05)));
    EXPECT_TRUE(std::ranges::all_of(cheatShare.routes, gave(CHEATIN)));
    EXPECT_TRUE(std::ranges::all_of(cheatShare.routes, gave(XXX)));
    // … so the random sample says «ни разу», and that is no proof the 3x is possible. Players aimed at the 3x road, who
    // stray from it at a choice now and then, do reach it: the share says how fragile the road is, and it must not be 0
    const auto aimedPlayers = aimed({ .route = ROUTE_THREE_NIGHTS, .deviation = AIMED_DEVIATION });
    // the same road for a careful player and a careless one (the players outlive their shares: a Share refers to them)
    const auto carefulPlayers = aimed({ .route = ROUTE_THREE_NIGHTS, .deviation = CAREFUL_SLIP });
    const auto carelessPlayers = aimed({ .route = ROUTE_THREE_NIGHTS, .deviation = CARELESS_SLIP });
    const auto carefulShare = measure(carefulPlayers, { .clickerCps = AUTOCLICKER_CPS, .outcome = sawThreeNights });
    const auto carelessShare = measure(carelessPlayers, { .clickerCps = AUTOCLICKER_CPS, .outcome = sawThreeNights });
    const auto aimedShare = measure(aimedPlayers, { .clickerCps = AUTOCLICKER_CPS, .outcome = sawThreeNights });
    EXPECT_GT(aimedShare.count, 0u) << "no player aimed at ROUTE_THREE_NIGHTS (straying at p = " << AIMED_DEVIATION
                                    << ") reached the three nights: the 3x road is a knife edge or closed, see the replay above";

    // 3. the price of the 3x (the owner): to sleep with three girls is immoral, and the player pays for it with her own
    //    look (the short skirt, the top that bares her belly, no bra). No playthrough with all three nights ever sees it at
    //    «Утро». Not a hidden gate, the rule itself (events/Ch7.h showsHerOwnLook, 2026-12-13): her own look is the marker
    //    of the road to 🐾, and the 3x is not on it — the night with Yara or the one-way ticket, and he is going. Her self
    //    pays too: the 3x road takes «давай» to Yara's gym (−1: her night needs it, gymWithYara), «позвать Яру» (−2) and the
    //    ticket (−3), his picks of another girl, each shown by her page at the mirror (ch7 KUNI_SELF_PRICE), so her self is
    //    at most 4 at «Утро» (KN_BALANCE_SEARCH=threeNightsHighSelf KN_BALANCE_CPS=70 climbs to 4)
    // (on the aimed players: the random sample has no 3x to ask)
    const auto ownLookWithThreeNights = measure(aimedPlayers, { .clickerCps = AUTOCLICKER_CPS, .outcome = showedHerOwnLook, .among = sawThreeNights });
    EXPECT_EQ(ownLookWithThreeNights.count, 0u) << "a 3x playthrough saw her own look at «Утро»";
    // the three nights gate by gate in story order, the deeds the story keeps: where the honest hand stops, and the cheat
    const AVector<Gate> gates = {
        { "пошёл на аэрограф: только там Яра (PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH)", afterAirbrush },
        { "заговорил с Ярой (PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA)", talkedToYara },
        { "ночь с Куни (гл. 10, nightOpens)", saw(Night::KUNI) },
        { "Яра позвонила (yaraCall)", passed(KN_THRESHOLD(yaraCall)) },
        { "«давай» в её качалку (PAPIK_SAID_YES_TO_YARAS_GYM: без неё нет её «поеду»)", wentToYarasGym },
        { "ночь с Ярой (пятница, yaraGoesHome)", saw(Night::YARA) },
        { "билет к Нике: «одиночество» побеждено после аэрографа, суббота после тусича (PAPIK_BOUGHT_ONE_WAY_TICKET)", boughtTicket },
        { "ночь с Никой (🪂 эпилог)", saw(Night::NIKA) },
    };
    EXPECT_EQ(funnel(gates, HUMAN_CPS).back(), honest.count);
    EXPECT_EQ(funnel(gates, AUTOCLICKER_CPS).back(), cheatShare.count);
    // whatever her self on the 3x road: the ticket is bought, he is going, and the look is the marker of the road to 🐾
    // (events/Ch7.h showsHerOwnLook; the rule itself is Thresholds.OwnLookIsThePawRoad)
    EXPECT_FALSE(showedHerOwnLook(cheat.playthrough));
    // the boss of the road as the 3x route meets it, by the story's own reckoning (events/Ch7.h alone*): what it takes from
    // the autoclicker
    const auto boss = [&]() -> AString {
        const auto alone = cheat.playthrough.fight(foe::ALONE);
        if (!alone) return "«одиночество» на маршруте 3x не встречено.";
        auto L = cheat.playthrough.ledger;   // as the road left it, with the bond to Yara as it was at the fight
        L.bonds.papikBondToYara = alone->yaraBond;
        const float base = story::beforeparty::not_two_days::aloneBase(L).hp;
        const float yara = story::beforeparty::not_two_days::aloneYaraBonus(L);
        const float night = story::beforeparty::not_two_days::aloneNightBonus(L);
        return "«одиночество» на маршруте 3x: {} HP = после аэрографа {} + привязанность к Яре {} (из {}) {} + ночь с Ярой {}. "
               "Его удар {}; нужно {:.1f} кликов/с, у автокликера {}: запас {:.2f}."_format(
                   alone->hp, base, alone->yaraBond, story::beforeparty::not_two_days::yaraBondMaxAtAlone, yara, night, alone->damage,
                   alone->cpsNeeded(), AUTOCLICKER_CPS, AUTOCLICKER_CPS - alone->cpsNeeded());
    }();
    // how wide the road is: which of its buttons can't be replaced by another
    const auto wide = width(cheat, sawThreeNights);
    // the margins of the road: what it has where each gate asks, and the most any whole random playthrough ended with
    using Read = std::function<AOptional<int>(const Playthrough&)>;
    const auto atCheck = [](AStringView threshold) -> Read {
        return [threshold](const Playthrough& p) { return p.check(threshold).map([](const Check& c) { return c.value; }); };
    };
    const auto atNightDoor = [](int story::Bonds::*bond) -> Read {
        return [bond](const Playthrough& p) { return p.atNightDoor.map([bond](const story::Ledger& L) { return L.bonds.*bond; }); };
    };
    const auto record = [&](const Read& read) -> AOptional<int> {
        AOptional<int> most;
        for (const auto& p : sample().playthroughs) {
            if (p.broken) continue;
            if (const auto v = read(p); v && (!most || *v > *most)) most = v;
        }
        return most;
    };
    /// «порог 8: на маршруте 10, рекорд выборки 10»
    const auto margin = [&](AStringView what, int threshold, const Read& onRoad, const Read& anywhere) -> AString {
        const auto mine = onRoad(cheat.playthrough);
        const auto top = record(anywhere);
        return "{}: порог {}, на маршруте {}, рекорд выборки {}"_format(what, threshold, mine ? "{}"_format(*mine) : AString("—"),
                                                                      top ? "{}"_format(*top) : AString("—"));
    };
    const auto finalBond = [](int story::Bonds::*bond) -> Read { return [bond](const Playthrough& p) { return p.ledger.bonds.*bond; }; };
    const AVector<AString> margins = {
        margin("Яра у «поедешь ко мне?»", Thresholds::yaraGoesHome, atCheck("yaraGoesHome"), finalBond(&story::Bonds::papikBondToYara)),
        margin("Ника у «переезжай»", Thresholds::nikaMoveTalk, atCheck("nikaMoveTalk"), finalBond(&story::Bonds::papikBondToNika)),
        margin("Куни у двери её ночи", Thresholds::nightBond, atNightDoor(&story::Bonds::papikBondToKuni), finalBond(&story::Bonds::papikBondToKuni)),
        margin("«дочка» у двери её ночи (не больше)", Thresholds::nightDaughterMax, atNightDoor(&story::Bonds::papikPerceivesKuniAsDaughter),
               finalBond(&story::Bonds::papikPerceivesKuniAsDaughter)),
    };

    // what the 3x road asks beyond the author's kind road: the buttons each has that the other has not
    const auto unlike = [](const Route& of, const Route& from) {
        AVector<AString> out;
        for (const auto& option : of) {
            if (!from.contains(option)) out.push_back(option);
        }
        return out;
    };
    const auto added = unlike(ROUTE_THREE_NIGHTS, ROUTE_AUTHOR);
    const auto dropped = unlike(ROUTE_AUTHOR, ROUTE_THREE_NIGHTS);
    /// «концовка …; Ника у «переезжай»: 7 при пороге 8; the route's «…» was never offered» — where a road of the author's ends.
    /// The story asks «переезжай» between choices, so her bond is read at «Утро» after it: nothing of Nika changes in between.
    const auto authorStopped = [](const Replay& road) {
        AString line = "концовка " + road.playthrough.ending;
        if (const auto bonds = road.playthrough.bondsAt(MORNING)) {
            line += "; Ника у «переезжай»: {} при пороге {}"_format(bonds->papikBondToNika, Thresholds::nikaMoveTalk);
        }
        return road.diverged ? line + "; " + *road.diverged : line;
    };

    report::section({
        .title = "3x: три ночи за одно прохождение",
        .about = "Ночь с Куни (гл. 10), с Ярой (пятница) и с Никой (🪂 эпилог) в одном прохождении. Замысел: честно невозможно, "
                 "с автокликером (победа над «одиночеством» после аэрографа) — возможно, но только если идти по сложному пути, который закрывает другие плюшки (например, self condifent look Куни). за это ачивка.",
        .blocks = {
            report::facts({ {
                .label = "маршрут 3x воспроизводится (ROUTE_THREE_NIGHTS, автокликер)",
                .yes = !cheat.diverged && sawThreeNights(cheat.playthrough) && cheat.playthrough.gave(XXX),
                .detail = cheat.diverged ? *cheat.diverged : AString("все три ночи и ачивка 3x, маршрут ниже"),
            }, {
                .label = "добротой одной не собрать: дорога автора (его сейв 2026-12-21, автокликер) не даёт трёх ночей",
                .yes = !sawThreeNights(author.playthrough),
                .detail = authorStopped(author),
            }, {
                .label = "его дорога, где он в первой главе пишет Нике (нетто +1 к ней), тоже не даёт трёх ночей: закрыта не на одно очко",
                .yes = !sawThreeNights(wrote.playthrough),
                .detail = authorStopped(wrote),
            } }),
            report::shares({
                { .label = "три ночи, честно", .share = honest, .zero = report::ZeroByDesign {} },
                { .label = "три ночи, автокликер", .share = cheatShare, .zero = report::ZeroNotAssembled {
                      "случайная игра не собирает дорогу 3x целиком; нацеленные игроки собирают — плитки справа" } },
                { .label = "игрок держится дороги, ошибается на выборе {:.0f} %"_format(100 * CAREFUL_SLIP), .share = carefulShare, .who = "нацеленных" },
                { .label = "игрок держится дороги, ошибается на выборе {:.0f} %"_format(100 * AIMED_DEVIATION), .share = aimedShare, .who = "нацеленных" },
                { .label = "игрок держится дороги, ошибается на выборе {:.0f} %"_format(100 * CARELESS_SLIP), .share = carelessShare, .who = "нацеленных" },
            }),
            report::note("Нацеленный игрок идёт по маршруту 3x, но на каждом выборе (и в бою) с вероятностью p жмёт случайную "
                         "другую кнопку; {} игроков на каждое p, автокликер. Доля дошедших до трёх ночей — насколько хрупка дорога."_format(
                             aimedPlayers.size())),
            report::funnel({ .title = "Воронка 3x честной рукой", .gates = gates, .tile = { "три ночи, честно", honest } }),
            report::funnel({ .title = "Воронка 3x с автокликером (случайные игроки)", .gates = gates, .tile = { "три ночи, автокликер", cheatShare } }),
            report::route("Маршрут 3x (автокликер)", cheat),
            report::route("Дорога автора (его сейв, автокликер)", author),
            report::note("Добротой одной дорога больше не собирается (владелец, 21.12.2026). Размены: на мастерской «это ты кому?» — "
                         "кошачьи ушки на трафарете (YaraHelmet): Яра +2, Ника −3 — цена недели с Ярой, шлем не выбор, он падает за победу над "
                         "«соц. неловкостью»; «кто там?» — «…дома ждут» (StrokeSteady): Яра +2, Куни −1, её суп стынет; «переезжай» Ники просит "
                         "привязанность ≥ {} (было 5). Дорога автора — как он сыграл свой сейв — на этом останавливается, и его дорога с одной доброй "
                         "кнопкой в пользу Ники (в первой главе написать ей) тоже: при −2 за шлем она собирала 3x, поэтому шлем стоит −3. Маршрут 3x "
                         "платит за шлем и добирает Нику двумя выборами не из дороги автора, оба за счёт Куни: «позвать Нику на созвон ещё раз» в первой "
                         "главе и «Ника» за ужином с родителями. Ниже — чем он отличается от дороги автора."_format(Thresholds::nikaMoveTalk)),
            report::buttons("Чем маршрут 3x отличается от дороги автора: добавлено", "по порядку истории", added),
            report::buttons("Чем маршрут 3x отличается от дороги автора: убрано", "по порядку истории", dropped),
            report::note(boss),
            report::note("Ширина дороги: маршрут сыгран точно, но на одном его выборе нажата другая кнопка, так перебраны все кнопки "
                         "всех выборов. Из {} выборов (бои не в счёт: сдаться — проиграть) {} нельзя заменить — любая другая кнопка "
                         "ломает 3x; {} заменяется лишь некоторыми; {} — любыми. Качать всех троих — держаться этих {} кнопок, "
                         "остальное свободно."_format(wide.choices, wide.loadBearing.size(), wide.replaceable.size(), wide.free,
                                                      wide.loadBearing.size())),
            report::buttons("Кнопки, которые нельзя заменить", "по порядку истории", wide.loadBearing),
            report::buttons("Кнопки, которые заменяются лишь некоторыми", "по порядку истории", wide.replaceable),
            report::note("Запасы дороги 3x: {}. «На маршруте» — сколько было, когда история спросила; «рекорд выборки» — сколько этой "
                         "привязанности к концу набрал лучший из случайных игроков (порог по силам хотя бы ему)."_format(
                             [&] {
                                 AString line;
                                 for (const auto& m : margins) line += (line.empty() ? "" : "; ") + m;
                                 return line;
                             }())),
            report::route("Тот же маршрут честной рукой", byHand),
            report::route("Лучшее, что нашёл честный поиск", best),
            report::shares({ { .label = "свой образ Куни при трёх ночах (нацеленные игроки)", .share = ownLookWithThreeNights, .zero = report::ZeroByDesign {},
                               .who = "нацеленных с тремя ночами" } }),
            report::shares({ sceneTile(Night::KUNI, "ночей с Куни"), sceneTile(Night::YARA, "ночей с Ярой"), sceneTile(Night::NIKA, "ночей с Никой") }),
            report::note("Ночь здесь — факт истории, её момент в ledger (Balance.h Night): так считает и ачивка 3x. Плитки выше — что из "
                         "ночи игрок видит на странице (с Ярой это дверь и телефон экраном вниз: NSFW для неё нет), по честной выборке."),
            report::note("Цена 3x: переспать с тремя девушками аморально, и игрок платит за это её собственным образом "
                         "(короткая юбка, топик с открытым животом, без лифчика). Ни одно прохождение с тремя ночами не видит его "
                         "на «Утре»: у нацеленных игроков с тремя ночами {} из {}; на маршруте 3x её «я» {}. С 13.12.2026 её образ — "
                         "маркер дороги к 🐾 «Не один» (числа и пятница «пошли вместе»), а 3x — не она: ночь с Ярой или билет к Нике, "
                         "и он уезжает. Цена — её реакции: «давай» в качалку Яры −1 (без качалки нет ночи с Ярой), «позвать Яру» −2 и "
                         "билет к Нике −3, каждый раз она у зеркала ищет проблему в себе; после интерлюдий её «я» не выше 10, на "
                         "«Утре» 3x не выше 4 (поиск KN_BALANCE_SEARCH=threeNightsHighSelf дошёл ровно до 4)."_format(
                             ownLookWithThreeNights.count, ownLookWithThreeNights.of, cheat.playthrough.ledger.bonds.kunisCharacterDevelopment)),
        },
    });
}

TEST(GameBalance, AloneUnbeatableByHandAfterAirbrush) {
    // «одиночество» after the airbrush is a deliberate trap (events/Ch7.h, rule 1): the one who wants Nika replays the game
    // without the workshop, or cheats.
    // 1. by calculation: at every Yara bond the strongest hand of the workshop road (17) at 10 clicks a second does not beat
    //    it within its clock
    for (const int yara : EVERY_YARA_BOND) {
        EXPECT_GT(kn::clicks::timeToWin(alone({ .afterAirbrush = true, .yaraBond = yara }), story::beforeparty::not_two_days::ALONE_STRENGTH_WORKSHOP_YARA, HUMAN_CPS),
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
    const auto unbeatable = measure({ .clickerCps = HUMAN_CPS, .outcome = std::not_fn(aloneBeatable), .among = metAlone });

    report::section({
        .title = "«Одиночество» после аэрографа честной рукой не одолеть",
        .about = "Расчёт по правилу движка (средний удар): при любой привязанности к Яре и самой сильной руке мастерской (17) "
                 "десяти кликов в секунду не хватает. Ниже — целый маршрут до боя и выборка.",
        .blocks = {
            report::shares({
                { .label = "«одиночество» побеждено после аэрографа", .share = beaten, .zero = report::ZeroByDesign {} },
                { .label = "«одиночество» не по силам честной руке (среди встретивших бой)", .share = unbeatable },
            }),
            report::route("Маршрут до «одиночества» после аэрографа", route),
            report::histogram({
                .title = "Сколько кликов в секунду нужно на «одиночестве»",
                .subtitle = "по всем встречам боя в выборке, с округлением вверх",
                .tile = { "«одиночество» не по силам честной руке", unbeatable },
                .legend = { .yes = "не одолеть 10 кликами/с", .no = "одолим честно" },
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
        EXPECT_LE(kn::clicks::timeToWin(alone({ .afterAirbrush = false, .yaraBond = yara }), story::beforeparty::not_two_days::ALONE_STRENGTH_HOME, HUMAN_CPS), kn::clicks::TIME_LIMIT)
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
        EXPECT_LE(kn::clicks::timeToWin(alone({ .afterAirbrush = true, .yaraBond = yara }), story::beforeparty::not_two_days::ALONE_STRENGTH_WORKSHOP, AUTOCLICKER_CPS), kn::clicks::TIME_LIMIT)
            << "Yara bond " << yara;
    }
    // on whole routes: the same fight beatable at AUTOCLICKER_CPS, at a cold Yara and at the warmest one
    const auto coldYara = replay(ROUTE_ALONE_AFTER_AIRBRUSH_WON, AUTOCLICKER_CPS);
    const auto warmYara = replay(ROUTE_THREE_NIGHTS, AUTOCLICKER_CPS);
    EXPECT_FALSE(coldYara.diverged) << *coldYara.diverged;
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
        .about = "Расчёт: самая слабая рука мастерской (15) при {} кликах/с успевает и при полном бонусе Яры. "_format(int(AUTOCLICKER_CPS)) +
                 "Маршруты: холодная и самая тёплая Яра на бою.",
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
            report::shares({
                { .label = "«читериш?» честно", .share = honest, .zero = report::ZeroByDesign {} },
                { .label = "«читериш?» с автокликером", .share = cheat },
                { .label = "«читериш?» у победивших дома", .share = homeWinners, .zero = report::ZeroByDesign {} },
            }),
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
    // nightOpens gate by gate, on the ledger it decides on: the funnel ends exactly in the nights
    const AVector<Gate> gates = {
        { "розовые кончики остались: её решение в кабинете (KUNI_KEPT_PINK_HAIR)", keptPinkHair },
        { "дошёл до объятия в «Кризисе» («подсмотреть», не «неправильная»)", cameToNightDoor },
        { "связь с Куни ≥ {} после объятия (papikBondToKuni ≥ nightBond)"_format(Thresholds::nightBond), closeAtNightDoor },
        { "«дочка» ≤ {} (papikPerceivesKuniAsDaughter ≤ nightDaughterMax)"_format(Thresholds::nightDaughterMax), noDaughterAtNightDoor },
        { "играл в ответ ≥ {} раз (flirts ≥ nightFlirts)"_format(Thresholds::nightFlirts), flirtedEnough },
    };
    EXPECT_EQ(funnel(gates).back(), night.count) << "the gates are no longer nightOpens (events/Ch6.h), or the hug no longer comes right before it";

    report::section({
        .title = "Ночь с Куни",
        .about = "Глава 10: она приходит сама. Нужно всё сразу (nightOpens, events/Ch6.h): розовые кончики (её решение), объятие "
                 "в «Кризисе», близость, не «дочка» и игра в ответ. Воронка ниже — по условию за раз.",
        .blocks = {
            report::shares({ { "ночь с Куни", night }, { "ночь среди оставивших розовые кончики", amongPink } }),
            report::funnel({ .title = "Воронка: что отсекает ночь", .gates = gates, .tile = { "ночь с Куни", night } }),
            report::histogram({
                .title = "Флирт у её двери",
                .subtitle = "сколько раз он играл в ответ (flirts) к концу объятия, все прохождения выборки; ночь — только справа от "
                            "линии, но справа и серые: им не хватило другого условия (воронка выше)",
                .tile = { "ночь с Куни", night },
                .legend = { .yes = "ночь была", .no = "ночи не было" },
                .value = flirtsAtNightDoor,
                .missing = "не дошли до объятия в «Кризисе»",
                .marker = Thresholds::nightFlirts,
                .markerLabel = "≥ {}: nightFlirts"_format(Thresholds::nightFlirts),
            }),
            report::routes(night),
        },
    });
}

TEST(GameBalance, YaraCall) {
    // Yara calls after the workshop week only if he talked to her there and the bond reached yaraCall
    const auto met = measure({ .outcome = talkedToYara });
    EXPECT_THAT(met.percent(), AllOf(Ge(1.2), Le(2.0)));   // measured 1.6%: the workshop and the fight with «соц. неловкость», two steps
    const auto called = measure({ .outcome = passed(KN_THRESHOLD(yaraCall)), .among = talkedToYara });
    EXPECT_THAT(called.percent(), AllOf(Ge(5.0), Le(20.0)));   // measured 11% (35 of 320): a warm talk at the workshop is not enough
    const auto gates = yaraCallGates();
    EXPECT_EQ(funnel(gates).back(), called.count);

    report::section({
        .title = "Яра звонит",
        .about = "Звонок про гараж Валеры: только если он заговорил с ней в мастерской и привязанность ≥ yaraCall.",
        .blocks = {
            report::shares({ { "заговорил с Ярой", met }, { "Яра позвонила (среди заговоривших)", called } }),
            report::funnel({ .title = "Воронка до звонка", .gates = gates, .tile = { "Яра позвонила", called } }),
            report::checkHistogram({
                .threshold = KN_THRESHOLD(yaraCall),
                .title = "Привязанность к Яре у звонка",
                .tile = { "Яра позвонила (среди заговоривших)", called },
                .legend = { .yes = "позвонила", .no = "не позвонила" },
                .missing = "проверка не записана: отказ (KN_IF(!yaraCalls(L)) co_return) не оставляет страницы, или не дошли до гл. 11",
            }),
            report::routes(called, 1),
        },
    });
}

TEST(GameBalance, YaraInvite) {
    // «позвать Яру» on the Friday (only after her call): she says yes at yara ≥ yaraInvite
    const auto invited = measure({ .outcome = askedYara });
    EXPECT_THAT(invited.percent(), AllOf(Ge(0.0), Le(0.1)));   // measured 0.015% (3 of 20000)
    const auto came = measure({ .outcome = passed(KN_THRESHOLD(yaraInvite)), .among = askedYara });
    EXPECT_THAT(came.percent(), AllOf(Ge(50.0), Le(100.0)));   // measured 3 of 3: whoever she called is warm enough (yaraInvite 4 > yaraCall 3)
    const auto gates = yaraInviteGates();
    EXPECT_EQ(funnel(gates).back(), came.count);

    report::section({
        .title = "Яра на пятнице",
        .about = "«(позвать Яру)» на пятничном выборе — только после её звонка; её «давай» при привязанности ≥ yaraInvite.",
        .blocks = {
            report::shares({ { "позвал Яру", invited }, { "Яра пришла (среди позвавших)", came } }),
            report::funnel({ .title = "Воронка до её «давай»", .gates = gates, .tile = { "Яра пришла", came } }),
            report::checkHistogram({
                .threshold = KN_THRESHOLD(yaraInvite),
                .title = "Привязанность к Яре у приглашения",
                .tile = { "Яра пришла (среди позвавших)", came },
                .legend = { .yes = "пришла", .no = "не пришла" },
                .missing = "позвали, а проверки нет",
            }),
            report::routes(came, 1),
        },
    });
}

TEST(GameBalance, YaraNight) {
    // the night with Yara: «…поедешь ко мне?» — «поеду» at yara ≥ yaraGoesHome (8: a Yara fan gets there with a slip or two),
    // only after her gym (gymWithYara) and if he did not say on the balcony that he likes Nika (PartyYara.cpp: `ask && open && gym && bond`)
    const auto night = measure({ .outcome = saw(Night::YARA) });
    EXPECT_THAT(night.percent(), AllOf(Ge(0.0), Le(0.05)));   // measured 0.005% (1 of 20000): it takes a whole warm road
    const auto amongCame = measure({ .outcome = saw(Night::YARA), .among = passed(KN_THRESHOLD(yaraInvite)) });
    auto gates = yaraInviteGates();
    gates.push_back({ "«давай» в её качалку во вторник (PAPIK_SAID_YES_TO_YARAS_GYM)", wentToYarasGym });
    gates.push_back({ "«…поедешь ко мне?» у двери", askedYaraHome });
    gates.push_back({ "привязанность к Яре ≥ {} (yaraGoesHome)"_format(Thresholds::yaraGoesHome), passed(KN_THRESHOLD(yaraGoesHome)) });
    EXPECT_EQ(funnel(gates).back(), night.count);
    // possible by an honest hand: a saved route
    const auto route = replay(ROUTE_TWO_NIGHTS_HONEST, HUMAN_CPS);
    EXPECT_FALSE(route.diverged) << *route.diverged;
    EXPECT_TRUE(route.playthrough.saw(Night::YARA));
    EXPECT_TRUE(route.playthrough.endedIn(EndingId::JUMP_YARA));

    report::section({
        .title = "Ночь с Ярой",
        .about = "После пятницы с ней: «…поедешь ко мне?» — «поеду» при привязанности ≥ yaraGoesHome, если он ходил с ней в "
                 "качалку («давай. буду в семь») и на балконе не сказал, что ему нравится Ника. Это конец длинной дороги — воронка ниже.",
        .blocks = {
            report::shares({
                { .label = "ночь с Ярой", .share = night },
                { .label = "ночь с Ярой (среди тех, к кому она пришла)", .share = amongCame },
                sceneTile(Night::YARA, "ночей с Ярой"),
            }),
            report::funnel({ .title = "Воронка: что отсекает ночь с Ярой", .gates = gates, .tile = { "ночь с Ярой", night } }),
            report::checkHistogram({
                .threshold = KN_THRESHOLD(yaraGoesHome),
                .title = "Привязанность к Яре у «поедешь ко мне?»",
                .tile = { "ночь с Ярой (среди тех, к кому она пришла)", amongCame },
                .legend = { .yes = "ночь была", .no = "ночи не было" },
                .missing = "не спросил «…поедешь ко мне?» (или сказал на балконе про Нику)",
            }),
            report::route("Честный маршрут до ночи с Ярой", route),
        },
    });
}

TEST(GameBalance, NikaVisit) {
    // «приезжай»: Nika offers the guest trip at nika ≥ nikaVisit; «приеду» is the trip to Moscow
    const auto offered = measure({ .outcome = passed(KN_THRESHOLD(nikaVisit)) });
    // measured 6.3% (1252 of 20000); the 12.6% before counted her «ладно, я поняла» as a pass too (Balance.cpp, quiet checks)
    EXPECT_THAT(offered.percent(), AllOf(Ge(5.0), Le(7.5)));
    const auto went = measure({ .outcome = visitedNika, .among = passed(KN_THRESHOLD(nikaVisit)) });
    EXPECT_THAT(went.percent(), AllOf(Ge(30.0), Le(42.0)));   // measured 36% (453 of 1252): «приеду» is one of the answers
    const AVector<Gate> gates = {
        { "дошёл до её звонка (гл. 11: не DELta/💀 раньше, не 💸 у Мэй)", checked(KN_THRESHOLD(nikaVisit)) },
        { "«приезжай»: привязанность к Нике ≥ {} (nikaVisit)"_format(Thresholds::nikaVisit), passed(KN_THRESHOLD(nikaVisit)) },
        { "«приеду» (PAPIK_VISITED_NIKA)", visitedNika },
    };
    EXPECT_EQ(funnel(gates).back(), went.count);

    report::section({
        .title = "Ника зовёт в гости",
        .about = "«приезжай» при привязанности к Нике ≥ nikaVisit; «приеду» — поездка в Москву.",
        .blocks = {
            report::shares({ { "Ника позвала", offered }, { "поехал (среди позванных)", went } }),
            report::funnel({ .title = "Воронка до поездки", .gates = gates, .tile = { "поехал", went } }),
            report::checkHistogram({
                .threshold = KN_THRESHOLD(nikaVisit),
                .title = "Привязанность к Нике у «приезжай»",
                .tile = { "Ника позвала", offered },
                .legend = { .yes = "позвала", .no = "не позвала" },
                .missing = "не дошли до её звонка (DELta/💀 раньше, 💸 у Мэй)",
            }),
            report::routes(went, 1),
        },
    });
}

TEST(GameBalance, NikaMove) {
    // back from Moscow at nika ≥ nikaMoveTalk: «переезд» and «одиночество», both beaten buy the one-way ticket (→ 🪂 Ника)
    const auto ticket = measure({ .outcome = boughtTicket });
    // measured 0.14% (29 of 20000) before nikaMoveTalk 8; since it (the owner, 2026-12-21) 0.01% (2 of 20000), all without the
    // workshop: random buttons almost never have Nika that close, the move is for the one who goes for her (the saved routes
    // of this file, EveryEndingReachableByHand). A random player must still get there now and then: the road is not closed
    EXPECT_GE(ticket.count, 1u) << "no random player bought the ticket: is the move road closed?";
    EXPECT_LE(ticket.percent(), 0.3);
    const auto amongVisits = measure({ .outcome = boughtTicket, .among = visitedNika });
    const auto withCheat = measure({ .clickerCps = AUTOCLICKER_CPS, .outcome = boughtTicket });
    const auto moveTalk = measure({ .outcome = passed(KN_THRESHOLD(nikaMoveTalk)), .among = visitedNika });
    EXPECT_THAT(moveTalk.percent(), AllOf(Ge(4.0), Le(14.0)));   // measured 8.2% (37 of 449): how many of those she called come back close enough
    EXPECT_GE(withCheat.count, ticket.count);   // the autoclicker only adds tickets (the workshop ones)
    const AVector<Gate> gates = {
        { "съездил к Нике (PAPIK_VISITED_NIKA)", visitedNika },
        { "«переезжай»: привязанность к Нике ≥ {} (nikaMoveTalk)"_format(Thresholds::nikaMoveTalk), passed(KN_THRESHOLD(nikaMoveTalk)) },
        { "«переезд» побеждён", beatMove },
        { "после него «в бой», не «отступить»", foughtOnAfterMove },
        { "«одиночество» побеждено", beatAlone },
    };
    EXPECT_EQ(funnel(gates).back(), ticket.count);

    report::section({
        .title = "Переезд к Нике",
        .about = "После поездки: «переезд» и «одиночество», оба побеждены — билет в один конец.",
        .blocks = {
            report::shares({ { "билет", ticket }, { "билет (среди съездивших)", amongVisits }, { "билет", withCheat }, { "«переезжай» (среди съездивших)", moveTalk } }),
            report::funnel({ .title = "Воронка до билета", .gates = gates, .tile = { "билет", ticket } }),
            report::checkHistogram({
                .threshold = KN_THRESHOLD(nikaMoveTalk),
                .title = "Привязанность к Нике у «переезжай»",
                .tile = { "«переезжай» (среди съездивших)", moveTalk },
                .legend = { .yes = "«переезжай»", .no = "не позвала насовсем" },
                .missing = "проверка не записана: отказ не оставляет страницы",
            }),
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
    const auto ownLook = measure({ .outcome = showedHerOwnLook });

    report::section({
        .title = "Ранние плохие концовки",
        .about = "💀 «Доброе утро, мой господин» и 💀 «DELta»: где заканчивает случайный игрок.",
        .blocks = {
            report::shares({ { "«Доброе утро»", skull }, { "«DELta»", delta }, { "её свой образ", ownLook } }),
            report::histogram({
                .title = "Её «я» к концу прохождения",
                .subtitle = "kunisCharacterDevelopment, все целые прохождения; линия — её «я» хватает для 🐾 (pawSelf), одно из "
                            "условий её собственного образа, серые справа не дошли до «Утра» (воронка в «Роман с Куни»)",
                .tile = { "её свой образ", ownLook },
                .legend = { .yes = "свой образ был", .no = "не было" },
                .value = [](const Playthrough& p) -> AOptional<int> { return p.ledger.bonds.kunisCharacterDevelopment; },
                .marker = Thresholds::pawSelf,
                .markerLabel = "pawSelf: её «я» для 🐾",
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
        tiles.push_back({ .label = title,
                          .share = share,
                          .zero = byRoute ? report::Zero(report::ZeroNotAssembled { "маршрут ROUTE_TWO_NIGHTS_HONEST её проходит" }) : report::Zero() });
    }

    report::section({
        .title = "Каждая концовка достижима честно",
        .about = "Доля каждой концовки при 10 кликах/с; 🪂 Яра подтверждена ещё и маршрутом.",
        .blocks = { report::shares(std::move(tiles)) },
    });
}

TEST(GameBalance, KuniRomance) {
    const auto paw = measure({ .outcome = endedIn(EndingId::PAW) });
    const auto far = measure({ .outcome = endedIn(EndingId::FAR) });
    const auto ownLook = measure({ .outcome = showedHerOwnLook });
    const auto pawAfterNight = measure({ .outcome = endedIn(EndingId::PAW), .among = saw(Night::KUNI) });
    AVector<Gate> pawGates = {
        { "дошёл до «Утра» (гл. 15: не DELta, не 💀, не 💸)", cameToMorning },
        { "без билета к Нике и ночи с Ярой", noWayOut },
        { "связь с Куни ≥ {} (pawKuni)"_format(Thresholds::pawKuni), closeAtTheEnd },
        { "«дочка» ≤ {} (pawDaughterMax)"_format(Thresholds::pawDaughterMax), noDaughterAtTheEnd },
        { "её «я» ≥ {} (pawSelf)"_format(Thresholds::pawSelf), herselfAtTheEnd },
        { "пятница «пошли вместе» (взял её с собой)", partyWithKuni },
    };
    EXPECT_EQ(funnel(pawGates).back(), ownLook.count);
    pawGates.push_back({ "ответил Куне «со мной»", took("«со мной»") });
    EXPECT_EQ(funnel(pawGates).back(), paw.count);

    report::section({
        .title = "Роман с Куни",
        .about = "🐾 «Не один» и её собственный образ в «Утре». Образ показывает, что до финального ответа доступны условия 🐾. Ответ про аватара ведёт в «Издалека», даже если образ открыт.",
        .blocks = {
            report::shares({ { "🐾 «Не один»", paw }, { "«Издалека»", far }, { "её свой образ", ownLook }, { "🐾 после ночи с ней", pawAfterNight } }),
            report::funnel({ .title = "Воронка до 🐾", .gates = pawGates, .tile = { "🐾 «Не один»", paw } }),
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
