// The pace of the clickers (kn::clicker, story::Strength): «лень» at the front door of ch6 is only just beaten under the
// minute by the author's calm 5 clicks a second (two thumbs on a phone win easily); every win adds to Papik's strength, the base of his click (12 → 14 → 16 → 17;
// author 2026-11-25), so the fights after it are made bigger for it; and
// «одиночество», the boss after «переезд», takes ~50 a second at all his strength: a program, not a hand. Played here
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

/// The paces (clicks a second): the author's calm one-finger clicking only just beats «лень» before the clock; an iPhone
/// with two thumbs does it easily; «соц. неловкость» needs clicking hard. PC = both mouse buttons hard, PHONE = four fingers.
constexpr float CALM = 5, TWO_FINGERS = 8, HARD = 10, PC = 13, PHONE = 30, PROGRAM = 50;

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
    const auto mean = clicks::timeToWin(story::ch4::LAZINESS, damage, CALM);
    EXPECT_GE(mean, clicks::TIME_LIMIT * 0.75f) << "a calm hand should only just make it";
    EXPECT_LE(mean, clicks::TIME_LIMIT * 0.95f) << "a calm hand should still make it";
    const auto played = fight(story::ch4::LAZINESS, damage, CALM);   // the formula and the click-by-click fight agree
    ASSERT_TRUE(played) << CALM << " clicks a second should beat «лень» before the clock runs out";
    EXPECT_NEAR(*played, mean, 4.f);
    EXPECT_FALSE(fight(story::ch4::LAZINESS, damage, CALM - 1)) << "slower than calm should lose to the clock";
    const auto thumbs = fight(story::ch4::LAZINESS, damage, TWO_FINGERS);
    ASSERT_TRUE(thumbs);
    EXPECT_LE(*thumbs, clicks::TIME_LIMIT * 0.55f) << "two thumbs should beat him in about half the time";
}

/// Too slow a click runs out the clock: only the button or the clock ends the fight then.
TEST(Clicker, ALazyClickLosesToTheClock) {
    EXPECT_GT(clicks::timeToWin(story::ch4::LAZINESS, float(AT_LAZINESS), 1), clicks::TIME_LIMIT);
    EXPECT_FALSE(fight(story::ch4::LAZINESS, float(AT_LAZINESS), 1));
}

/// A win adds to the strength, which is the base of a click (the corner of the fight, «+N силы»): 12 → 14 → 16 → 17.
TEST(Clicker, WinsGiveStrength) {
    story::Ledger L;
    EXPECT_EQ(L.strength, Strength::START);
    L.apply(story::ch4::LazinessBeaten {});
    EXPECT_EQ(L.strength, AT_AWKWARDNESS);
    EXPECT_TRUE(L.moments.has(story::Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH));
    L.apply(story::ch4::AwkwardnessBeaten {});
    EXPECT_EQ(L.strength, AT_MOVE);
    EXPECT_TRUE(L.moments.has(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA));
    L.apply(story::ch7::MoveBeaten {});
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
    EXPECT_FALSE(fight(story::ch4::AWKWARDNESS, damage, CALM)) << "calm clicking should not beat the clock";
    const auto thumbs = fight(story::ch4::AWKWARDNESS, damage, TWO_FINGERS);
    ASSERT_TRUE(thumbs) << TWO_FINGERS << " clicks a second should get him there";
    EXPECT_GE(*thumbs, clicks::TIME_LIMIT * 0.6f) << "two thumbs should only just make it";
    const auto hard = fight(story::ch4::AWKWARDNESS, damage, HARD);
    ASSERT_TRUE(hard);
    EXPECT_LE(*hard, clicks::TIME_LIMIT * 0.75f) << "hard clicking should win with a margin";
}

/// «переезд» is one boss for both ways, a little more hp than «лень»: a calm hand only just without the workshop, and the
/// strength of the workshop (14, with Yara 16) makes it easier, but not a walkover.
TEST(Clicker, TheMoveIsLikeLaziness) {
    const auto calm = fight(story::ch7::MOVE, float(AT_MOVE_NO_WORKSHOP), CALM);
    ASSERT_TRUE(calm) << "a calm hand should beat «переезд»";
    EXPECT_GE(*calm, clicks::TIME_LIMIT * 0.75f) << "only just";
    EXPECT_FALSE(fight(story::ch7::MOVE, float(AT_MOVE_NO_WORKSHOP), CALM - 1));
    constexpr int least = Strength::START + Strength::LAZINESS;   // the workshop, without Yara
    for (int strength : { least, AT_MOVE }) {
        const auto stronger = fight(story::ch7::MOVE, float(strength), CALM);
        ASSERT_TRUE(stronger) << "a calm hand should beat «переезд» at " << strength;
        EXPECT_LT(*stronger, *calm) << "the strength should be felt";
        EXPECT_GE(*stronger, clicks::TIME_LIMIT * 0.55f) << "but not a walkover";
    }
    EXPECT_GT(story::ch7::MOVE.hp, story::ch4::LAZINESS.hp);
}

/// «одиночество» on the home route (no workshop, author 2026-12-03: both bosses on both routes): the same wall made for his
/// 13 (START + MOSCOW), a program only just, no hand ever; and the workshop's foe would be out of reach there.
TEST(Clicker, AloneAtHomeTakesAProgramToo) {
    constexpr int home = Strength::START + Strength::MOSCOW;   // 13
    EXPECT_EQ(story::ch7::aloneFoe(story::Ledger {}).hp, story::ch7::ALONE_HOME.hp);
    const auto program = fight(story::ch7::ALONE_HOME, float(home), PROGRAM);
    ASSERT_TRUE(program) << PROGRAM << " clicks a second should beat «одиночество» at home";
    EXPECT_GE(*program, clicks::TIME_LIMIT * 0.6f) << "and only just";
    for (float cps : { PC, PHONE }) {
        EXPECT_FALSE(fight(story::ch7::ALONE_HOME, float(home), cps)) << cps << " clicks a second should lose to «одиночество»";
    }
    EXPECT_FALSE(fight(story::ch7::ALONE_HOME, float(home), PROGRAM * 0.9f));
}

/// «одиночество» after «переезд» on the workshop route: ~50 clicks a second win, which nobody does by hand
/// (the «читериш?» achievement): PC and phone hands lose, and so does a hand just short of it. With the least strength of
/// that way (no Yara) it is only just; with all of it a little easier, never by hand.
TEST(Clicker, AloneTakesAProgram) {
    constexpr int least = Strength::START + Strength::LAZINESS + Strength::MOSCOW;   // 15
    const auto program = fight(story::ch7::ALONE, float(least), PROGRAM);
    ASSERT_TRUE(program) << PROGRAM << " clicks a second should beat «одиночество»";
    EXPECT_GE(*program, clicks::TIME_LIMIT * 0.6f) << "and only just";
    for (int strength : { least, AT_ALONE }) {
        for (float cps : { PC, PHONE }) {
            EXPECT_FALSE(fight(story::ch7::ALONE, float(strength), cps)) << cps << " clicks a second should lose to «одиночество»";
        }
    }
    EXPECT_FALSE(fight(story::ch7::ALONE, float(least), PROGRAM * 0.9f));
    EXPECT_TRUE(fight(story::ch7::ALONE, float(AT_ALONE), PROGRAM));
}

/// Yara's bond adds to «одиночество» (author 2026-12-08), linear: nothing at 0, a third more (+35%) at the highest bond any
/// route brings to the fight (ch7::yaraBondMaxAtAlone, AloneYaraBondTest), the same step per bond point, no more past it.
/// At the full bonus even the 50-a-second program loses at his full strength, ~58 a second still wins (the «читериш?»
/// achievement stays reachable). The gym's «полгода» is no flag here any more: only its +1 to the bond.
TEST(Clicker, YaraBondMakesAloneStronger) {
    using namespace story::ch7;
    const auto withYara = [](int bond) {
        story::Ledger L;
        L.apply(story::ch4::LazinessBeaten {});
        L.apply(story::ch4::AwkwardnessBeaten {});
        L.apply(MoveBeaten {});
        L.bonds.papikBondToYara = bond;
        return L;
    };
    EXPECT_EQ(aloneFoe(withYara(0)).hp, ALONE.hp) << "no bond: the plain workshop foe";
    EXPECT_TRUE(aloneBonuses(withYara(0)).empty()) << "and nothing to show";
    const auto full = withYara(yaraBondMaxAtAlone);
    EXPECT_FLOAT_EQ(aloneFoe(full).hp, 67'500) << "ALONE +35% at the ceiling";
    EXPECT_EQ(aloneFoe(withYara(yaraBondMaxAtAlone + 3)).hp, aloneFoe(full).hp) << "no more past the ceiling";
    const float step = aloneYaraBonus(withYara(1));
    for (int bond = 1; bond <= yaraBondMaxAtAlone; ++bond) {
        EXPECT_NEAR(aloneYaraBonus(withYara(bond)), step * float(bond), 1.f) << "linear in the bond, at " << bond;
        const auto bonuses = aloneBonuses(withYara(bond));
        ASSERT_EQ(bonuses.size(), 1u);
        EXPECT_EQ(bonuses[0].current, bond);
        EXPECT_EQ(bonuses[0].max, yaraBondMaxAtAlone);
        EXPECT_EQ(ALONE.hp + bonuses[0].hp, aloneFoe(withYara(bond)).hp) << "what is shown is what is fought";
    }
    ASSERT_EQ(full.strength, AT_ALONE) << "Yara's bond needs the workshop and her table: all his strength";
    EXPECT_FALSE(fight(aloneFoe(full), float(AT_ALONE), PROGRAM));
    EXPECT_TRUE(fight(aloneFoe(full), float(AT_ALONE), 58)) << "a faster program still wins";
    // the home route (no workshop) scales the same share of its own base
    story::Ledger home;
    home.bonds.papikBondToYara = yaraBondMaxAtAlone;
    EXPECT_FLOAT_EQ(aloneFoe(home).hp, std::round(ALONE_HOME.hp * (1 + ALONE_YARA_SHARE)));
}
