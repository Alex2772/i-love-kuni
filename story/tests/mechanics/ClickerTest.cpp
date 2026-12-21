// The pace of the clickers (kn::clicker, story::Strength): «лень» at the front door of ch6 is only just beaten under the
// minute by the author's calm 5 clicks a second (two thumbs on a phone win easily); every win adds to Papik's strength, the base of his click (12 → 14 → 16 → 17;
// author 2026-11-25), so the fights after it are made bigger for it; and
// «одиночество», the boss after «переезд», is the price of the move (author 2026-12-08): a trap no hand beats after the
// airbrush, an autoclicker does; beatable by hand without the airbrush (beforeparty::not_two_days::ALONE in events/Ch7.h). Played here
// click by click with seeded dice, as kn::ui::ClickerView plays it.
//
// Reference paces the clickers' difficulty is reckoned against (the author's own record, 2026-11-25): both mouse buttons
// hit, so a PC player clicking hard with LMB and RMB does ~13 clicks a second, and an iPhone tapped with four fingers
// does ~30. RMB evens out PC and phone a little.
#include <gtest/gtest.h>

#include "story/events/Ch4.h"
#include "story/events/Ch7.h"

#include <random>

using namespace kn;

namespace {

/// Seconds `cps` clicks a second take to beat `foe` with hits of `damage`, or nothing in `limit` seconds (the clock of the
/// fight: then he swings, as good as giving up).
AOptional<float> fight(clicks::Foe foe, float damage, float cps, float limit = clicks::TIME_LIMIT, unsigned seed = 7) {
    std::mt19937 rng(seed);
    std::uniform_real_distribution<float> dice(0.f, 1.f);
    clicks::Fight f(foe, damage);
    const float step = 1.f / cps;
    for (float t = 0; t < limit; t += step) {
        f.hit(dice(rng), dice(rng));
        if (f.down()) return t + step;
    }
    return std::nullopt;
}

/// The paces (clicks a second): the author's calm one-finger clicking only just beats «лень» before the clock; BRISK is
/// one finger, fast; an iPhone with two thumbs does it easily; «соц. неловкость» needs clicking hard. PC = both mouse
/// buttons hard, PHONE = four fingers.
constexpr float CALM = 5, BRISK = 7, TWO_FINGERS = 8, HARD = 10, PC = 13, PHONE = 30;

using story::Strength;

/// His strength at each fight on the way that has the most of it: every win before it.
constexpr int AT_LAZINESS = Strength::START;
constexpr int AT_AWKWARDNESS = AT_LAZINESS + Strength::LAZINESS;
constexpr int AT_MOVE_NO_WORKSHOP = Strength::START;
constexpr int AT_MOVE = AT_AWKWARDNESS + Strength::AWKWARDNESS;
constexpr int AT_ALONE = AT_MOVE + Strength::MOSCOW;

}   // namespace

/// Fresh, a calm hand (5 a second) beats «лень» only just, under a minute; slower loses to the clock; two thumbs win easily.
TEST(Clicker, LazinessIsOnlyJustBeatenByACalmHand) {
    const float damage = float(AT_LAZINESS);
    const auto mean = clicks::timeToWin(story::world::workshop::LAZINESS, damage, CALM);
    EXPECT_GE(mean, clicks::TIME_LIMIT * 0.75f) << "a calm hand should only just make it";
    EXPECT_LE(mean, clicks::TIME_LIMIT * 0.95f) << "a calm hand should still make it";
    const auto played = fight(story::world::workshop::LAZINESS, damage, CALM);   // the formula and the click-by-click fight agree
    ASSERT_TRUE(played) << CALM << " clicks a second should beat «лень» before the clock runs out";
    EXPECT_NEAR(*played, mean, 4.f);
    EXPECT_FALSE(fight(story::world::workshop::LAZINESS, damage, CALM - 1)) << "slower than calm should lose to the clock";
    const auto thumbs = fight(story::world::workshop::LAZINESS, damage, TWO_FINGERS);
    ASSERT_TRUE(thumbs);
    EXPECT_LE(*thumbs, clicks::TIME_LIMIT * 0.55f) << "two thumbs should beat him in about half the time";
}

/// Too slow a click runs out the clock: only the button or the clock ends the fight then.
TEST(Clicker, ALazyClickLosesToTheClock) {
    EXPECT_GT(clicks::timeToWin(story::world::workshop::LAZINESS, float(AT_LAZINESS), 1), clicks::TIME_LIMIT);
    EXPECT_FALSE(fight(story::world::workshop::LAZINESS, float(AT_LAZINESS), 1));
}

/// A win adds to the strength, which is the base of a click (the corner of the fight, «+N силы»): 12 → 14 → 16 → 17.
TEST(Clicker, WinsGiveStrength) {
    story::Ledger L;
    EXPECT_EQ(L.strength, Strength::START);
    L.apply(story::world::workshop::LazinessBeaten {});
    EXPECT_EQ(L.strength, AT_AWKWARDNESS);
    EXPECT_TRUE(L.moments.has(story::Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH));
    L.apply(story::world::workshop::AwkwardnessBeaten {});
    EXPECT_EQ(L.strength, AT_MOVE);
    EXPECT_TRUE(L.moments.has(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA));
    L.apply(story::beforeparty::not_two_days::MoveBeaten {});
    EXPECT_EQ(L.strength, AT_ALONE);
    for (int k : { Strength::LAZINESS, Strength::AWKWARDNESS, Strength::MOSCOW }) {
        EXPECT_GE(k, 1) << "a win should be seen";
        EXPECT_LE(k, 2) << "and barely move the balance";
    }
}

/// «соц. неловкость» at the workshop is bigger than «лень»: a calm hand loses to the clock and only clicking hard (or two
/// thumbs) gets him to Yara's table, with the strength «лень» gave.
TEST(Clicker, AwkwardnessNeedsAHardHand) {
    const float damage = float(AT_AWKWARDNESS);
    EXPECT_FALSE(fight(story::world::workshop::AWKWARDNESS, damage, CALM)) << "calm clicking should not beat the clock";
    const auto thumbs = fight(story::world::workshop::AWKWARDNESS, damage, TWO_FINGERS);
    ASSERT_TRUE(thumbs) << TWO_FINGERS << " clicks a second should get him there";
    EXPECT_GE(*thumbs, clicks::TIME_LIMIT * 0.6f) << "two thumbs should only just make it";
    const auto hard = fight(story::world::workshop::AWKWARDNESS, damage, HARD);
    ASSERT_TRUE(hard);
    EXPECT_LE(*hard, clicks::TIME_LIMIT * 0.75f) << "hard clicking should win with a margin";
}

/// «переезд» is one boss for both ways, 5000 hp: more than «лень» (3500), which a calm hand only just beats. Without the
/// workshop (12 strength) a calm hand loses to the clock: the road to Nika asks for a brisk hand, 7 clicks a second only
/// just, two thumbs with a margin. The strength of the workshop makes it easier, as it should, and only Yara's 16 lets a
/// calm hand through, only just (the author, 2026-12-21: the test follows the 5000).
TEST(Clicker, TheMoveNeedsMoreThanLaziness) {
    using story::beforeparty::not_two_days::MOVE;
    constexpr int workshop = Strength::START + Strength::LAZINESS;   // the workshop, without Yara
    EXPECT_GT(MOVE.hp, story::world::workshop::LAZINESS.hp);
    EXPECT_FALSE(fight(MOVE, float(AT_MOVE_NO_WORKSHOP), CALM)) << "a calm hand should lose to «переезд» without the workshop";
    EXPECT_GT(clicks::timeToWin(MOVE, float(AT_MOVE_NO_WORKSHOP), CALM + 1), clicks::TIME_LIMIT) << "six clicks a second lose too";
    const auto brisk = fight(MOVE, float(AT_MOVE_NO_WORKSHOP), BRISK);
    ASSERT_TRUE(brisk) << BRISK << " clicks a second should beat «переезд» without the workshop";
    EXPECT_GE(*brisk, clicks::TIME_LIMIT * 0.75f) << "only just";
    const auto thumbs = fight(MOVE, float(AT_MOVE_NO_WORKSHOP), TWO_FINGERS);
    ASSERT_TRUE(thumbs);
    EXPECT_LT(*thumbs, *brisk) << "the pace should be felt";
    EXPECT_GT(clicks::timeToWin(MOVE, float(workshop), CALM), clicks::TIME_LIMIT) << "the workshop without Yara (14) is still short of a calm hand";
    for (int strength : { workshop, AT_MOVE }) {
        const auto stronger = fight(MOVE, float(strength), TWO_FINGERS);
        ASSERT_TRUE(stronger) << "two thumbs should beat «переезд» at " << strength;
        EXPECT_LT(*stronger, *thumbs) << "the strength should be felt";
        EXPECT_GE(*stronger, clicks::TIME_LIMIT * 0.45f) << "but not a walkover";
    }
    const auto calm = fight(MOVE, float(AT_MOVE), CALM);
    ASSERT_TRUE(calm) << "with Yara's strength (16) a calm hand should beat «переезд»";
    EXPECT_GE(*calm, clicks::TIME_LIMIT * 0.75f) << "only just";
}

namespace {
using namespace story::beforeparty::not_two_days;

/// A ledger at «одиночество» on the workshop road, with or without Yara's table, at a given Yara bond.
story::Ledger atAloneAfterWorkshop(int bond, bool talkedToYara = true) {
    story::Ledger L;
    L.apply(story::world::workshop::LazinessBeaten {});
    if (talkedToYara) L.apply(story::world::workshop::AwkwardnessBeaten {});
    L.apply(MoveBeaten {});
    L.bonds.papikBondToYara = bond;
    return L;
}

/// The same on the home road (no airbrush, so no Yara's table either).
story::Ledger atAloneHome(int bond) {
    story::Ledger L;
    L.apply(MoveBeaten {});
    L.bonds.papikBondToYara = bond;
    return L;
}
}   // namespace

/// The strengths the design of «одиночество» is made for are the ones the ledger really has at the fight.
TEST(Clicker, AloneStrengthsAreTheRealOnes) {
    EXPECT_EQ(atAloneHome(0).strength, ALONE_STRENGTH_HOME);
    EXPECT_EQ(atAloneAfterWorkshop(0, false).strength, ALONE_STRENGTH_WORKSHOP);
    EXPECT_EQ(atAloneAfterWorkshop(0).strength, ALONE_STRENGTH_WORKSHOP_YARA);
    EXPECT_EQ(ALONE_STRENGTH_WORKSHOP_YARA, AT_ALONE);
}

/// Rule 1 (author 2026-12-08): the airbrush is a trap for the move to Nika. After it no honest hand beats «одиночество»,
/// at any Yara bond and at all his strength: not 10 clicks a second, not PC with both buttons, not even four fingers on a
/// phone. The one who wants Nika has to replay the game without the workshop (or cheat).
TEST(Clicker, AloneIsATrapAfterTheAirbrush) {
    for (bool talked : { false, true }) {
        for (int bond = 0; bond <= yaraBondMaxAtAlone; ++bond) {
            const auto L = atAloneAfterWorkshop(bond, talked);
            for (float cps : { ALONE_HONEST_CPS, PC, PHONE }) {
                EXPECT_FALSE(fight(aloneFoe(L), float(L.strength), cps))
                    << cps << " clicks a second should lose after the airbrush; bond " << bond << " strength " << L.strength;
            }
        }
    }
}

/// Rule 2 (author 2026-12-08): without the airbrush the move is honest. At his strength there (13) clicking hard wins
/// with time to spare, two thumbs are not quite enough; even at the full Yara bonus (a bond the home road hardly ever
/// brings) 10 a second still win, only just.
TEST(Clicker, AloneIsBeatableWithoutTheAirbrush) {
    const auto L = atAloneHome(0);
    ASSERT_FALSE(L.moments.has(story::Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH));
    EXPECT_EQ(aloneFoe(L).hp, ALONE_HOME.hp) << "no bond: the plain home foe";
    const auto hard = fight(aloneFoe(L), float(L.strength), ALONE_HONEST_CPS);
    ASSERT_TRUE(hard) << ALONE_HONEST_CPS << " clicks a second should beat «одиночество» at home";
    EXPECT_LE(*hard, clicks::TIME_LIMIT * 0.9f) << "with time to spare";
    EXPECT_TRUE(fight(aloneFoe(L), float(L.strength), 8.5f)) << "~8–9 a second are enough";
    EXPECT_FALSE(fight(aloneFoe(L), float(L.strength), 7)) << "but not a walkover";
    const auto full = atAloneHome(yaraBondMaxAtAlone);
    EXPECT_TRUE(fight(aloneFoe(full), float(full.strength), ALONE_HONEST_CPS)) << "the full Yara bonus at home: 10 a second only just";
}

/// Rule 3 (author 2026-12-08): the autoclicker (70 a second, the owner 2026-12-21) beats «одиночество» on the workshop road at every Yara bond,
/// the warm ones of the «3x» reward route included, even with the weakest hand of that road (Yara's table skipped), and
/// with ~10% to spare. Beaten, it gives «читериш?». Not a one-second kill even for a program: half the clock on the weakest
/// foe (at 50 a second it was most of it), most of it on the warmest road.
TEST(Clicker, AutoclickerBeatsAloneAtAnyYaraBond) {
    for (bool talked : { false, true }) {
        for (int bond = 0; bond <= yaraBondMaxAtAlone; ++bond) {
            const auto L = atAloneAfterWorkshop(bond, talked);
            EXPECT_TRUE(fight(aloneFoe(L), float(L.strength), ALONE_CHEAT_CPS))
                << "the autoclicker should win; bond " << bond << " strength " << L.strength;
            EXPECT_TRUE(fight(aloneFoe(L), float(L.strength), ALONE_CHEAT_CPS * 0.9f))
                << "with a margin; bond " << bond << " strength " << L.strength;
        }
    }
    const auto weakest = atAloneAfterWorkshop(0, false);
    const auto program = fight(aloneFoe(weakest), float(weakest.strength), ALONE_CHEAT_CPS);
    ASSERT_TRUE(program);
    EXPECT_GE(*program, clicks::TIME_LIMIT * 0.5f) << "half the clock even on the weakest foe";
    // the warmest road of the 3x: her bond at the ceiling and her night
    auto warmest = atAloneAfterWorkshop(yaraBondMaxAtAlone);
    warmest.apply(story::finale_act::friday::YaraHome {});
    const auto warm = fight(aloneFoe(warmest), float(warmest.strength), ALONE_CHEAT_CPS);
    ASSERT_TRUE(warm);
    EXPECT_GE(*warm, clicks::TIME_LIMIT * 0.6f) << "most of the clock on the warmest road";
}

/// «читериш?» is for the boss only an autoclicker beats: the workshop's «одиночество»; the home one falls to an honest hand.
TEST(Clicker, CheatinIsGivenOnlyForTheWorkshopAlone) {
    EXPECT_FALSE(aloneNeedsCheating(atAloneHome(0)));
    EXPECT_FALSE(aloneNeedsCheating(atAloneHome(yaraBondMaxAtAlone)));
    EXPECT_TRUE(aloneNeedsCheating(atAloneAfterWorkshop(0, false)));
    EXPECT_TRUE(aloneNeedsCheating(atAloneAfterWorkshop(yaraBondMaxAtAlone)));
}

/// Yara's bond adds to «одиночество» (author 2026-12-08), linear: nothing at 0, a quarter more (ALONE_YARA_SHARE) at the
/// highest bond any route brings to the fight (yaraBondMaxAtAlone, AloneYaraBondTest), the same step per bond point, no
/// more past it; shown in the fight as it is fought (kn::ClickerHpBonus, the bar grows by it).
TEST(Clicker, YaraBondMakesAloneStronger) {
    EXPECT_EQ(aloneFoe(atAloneAfterWorkshop(0)).hp, ALONE.hp) << "no bond: the plain workshop foe";
    EXPECT_TRUE(aloneBonuses(atAloneHome(0)).empty()) << "the home foe has no bonuses";
    const auto workshop = aloneBonuses(atAloneAfterWorkshop(0));
    ASSERT_EQ(workshop.size(), 1u);
    EXPECT_EQ(workshop[0].max, 0) << "the workshop is a deed, with no scale";
    EXPECT_FLOAT_EQ(workshop[0].hp, ALONE.hp - ALONE_HOME.hp);
    const auto full = atAloneAfterWorkshop(yaraBondMaxAtAlone);
    EXPECT_FLOAT_EQ(aloneFoe(full).hp, aloneWithFullBonus(ALONE).hp) << "ALONE + ALONE_YARA_SHARE at the ceiling";
    EXPECT_GE(aloneYaraBonus(full), ALONE.hp * 0.2f) << "the bonus should be felt on the bar";
    EXPECT_EQ(aloneFoe(atAloneAfterWorkshop(yaraBondMaxAtAlone + 3)).hp, aloneFoe(full).hp) << "no more past the ceiling";
    const float step = aloneYaraBonus(atAloneAfterWorkshop(1));
    for (int bond = 1; bond <= yaraBondMaxAtAlone; ++bond) {
        EXPECT_NEAR(aloneYaraBonus(atAloneAfterWorkshop(bond)), step * float(bond), 1.f) << "linear in the bond, at " << bond;
        const auto bonuses = aloneBonuses(atAloneAfterWorkshop(bond));
        ASSERT_EQ(bonuses.size(), 2u);
        EXPECT_FLOAT_EQ(bonuses[0].hp, workshop[0].hp);
        EXPECT_EQ(bonuses[1].current, bond);
        EXPECT_EQ(bonuses[1].max, yaraBondMaxAtAlone);
        EXPECT_EQ(ALONE_HOME.hp + bonuses[0].hp + bonuses[1].hp, aloneFoe(atAloneAfterWorkshop(bond)).hp) << "what is shown is what is fought";
        const auto homeBonuses = aloneBonuses(atAloneHome(bond));
        ASSERT_EQ(homeBonuses.size(), 1u);
        EXPECT_FLOAT_EQ(ALONE_HOME.hp + homeBonuses[0].hp, aloneFoe(atAloneHome(bond)).hp);
    }
    // the home route (no workshop) scales the same share of its own base
    EXPECT_FLOAT_EQ(aloneFoe(atAloneHome(yaraBondMaxAtAlone)).hp, aloneWithFullBonus(ALONE_HOME).hp);
}

/// The night with Yara (author 2026-12-18): about ALONE_NIGHT_CPS more clicks a second for the whole minute, shown as a
/// bonus of its own («ночь с Ярой», a deed: no scale); there the warmest workshop road still falls to the autoclicker,
/// only just (the 10% margin of rule 3 is spent on the night).
TEST(Clicker, YaraNightMakesAloneStronger) {
    for (int bond : { story::Thresholds::yaraGoesHome, yaraBondMaxAtAlone }) {
        auto L = atAloneAfterWorkshop(bond);
        const float before = aloneCpsNeeded(L);
        L.apply(story::finale_act::friday::YaraHome {});
        EXPECT_NEAR(aloneCpsNeeded(L) - before, ALONE_NIGHT_CPS, 0.01f) << "the night adds its clicks a second, bond " << bond;
        const auto bonuses = aloneBonuses(L);
        ASSERT_EQ(bonuses.size(), 3u);
        EXPECT_EQ(bonuses[2].max, 0) << "a deed: no «(current/max)»";
        EXPECT_FLOAT_EQ(bonuses[2].hp, aloneNightBonus(L));
        EXPECT_FLOAT_EQ(ALONE_HOME.hp + bonuses[0].hp + bonuses[1].hp + bonuses[2].hp, aloneFoe(L).hp);
        EXPECT_TRUE(fight(aloneFoe(L), float(L.strength), ALONE_CHEAT_CPS)) << "the autoclicker should still win, bond " << bond;
        EXPECT_TRUE(aloneOverpowered(L)) << "and he taunts";
    }
    EXPECT_EQ(aloneNightBonus(atAloneAfterWorkshop(yaraBondMaxAtAlone)), 0.f) << "no night, no bonus";
}

/// He taunts only where he is made too strong on purpose: the workshop's trap, never the honest home road.
TEST(Clicker, AloneTauntsOnlyWhenOverpowered) {
    for (int bond = 0; bond <= yaraBondMaxAtAlone; ++bond) {
        EXPECT_FALSE(aloneOverpowered(atAloneHome(bond))) << "home, bond " << bond;
        EXPECT_TRUE(aloneOverpowered(atAloneAfterWorkshop(bond))) << "workshop, bond " << bond;
    }
}
