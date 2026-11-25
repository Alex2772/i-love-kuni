// The pace of the clickers (kn::clicker, story::Energy): «лень» at the front door of ch6 is only just beaten under the
// minute by the author's calm 5 clicks a second (two thumbs on a phone win easily); every win gives Papik a few points of
// strength (author 2026-11-25: they grow, never spent), so the fights after it are made a little bigger instead; and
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
        f.tick(step);
        f.hit(dice(rng), dice(rng));
        if (f.down()) return t + step;
    }
    return std::nullopt;
}

/// The paces (clicks a second): the author's calm one-finger clicking only just beats «лень» before the clock; an iPhone
/// with two thumbs does it easily; «соц. неловкость» needs clicking hard. PC = both mouse buttons hard, PHONE = four fingers.
constexpr float CALM = 5, TWO_FINGERS = 8, HARD = 10, PC = 13, PHONE = 30, PROGRAM = 50;

using story::Energy;

/// His strength at each fight on the way that has the most of it: every win before it.
constexpr int AT_LAZINESS = Energy::START;
constexpr int AT_AWKWARDNESS = AT_LAZINESS + Energy::LAZINESS;
constexpr int AT_MOVE_NO_WORKSHOP = Energy::START;
constexpr int AT_MOVE = AT_AWKWARDNESS + Energy::AWKWARDNESS;
constexpr int AT_ALONE = AT_MOVE + Energy::MOSCOW;

}   // namespace

/// Fresh, a calm hand (5 a second) beats «лень» only just, under a minute; slower loses to the clock; two thumbs win easily.
TEST(Clicker, LazinessIsOnlyJustBeatenByACalmHand) {
    const float damage = Energy::hit(AT_LAZINESS);
    const auto mean = clicks::timeToWin(story::ch4::LAZINESS, damage, CALM);
    ASSERT_TRUE(mean);
    EXPECT_GE(*mean, clicks::TIME_LIMIT * 0.75f) << "a calm hand should only just make it";
    EXPECT_LE(*mean, clicks::TIME_LIMIT * 0.95f) << "a calm hand should still make it";
    const auto played = fight(story::ch4::LAZINESS, damage, CALM);   // the formula and the click-by-click fight agree
    ASSERT_TRUE(played) << CALM << " clicks a second should beat «лень» before the clock runs out";
    EXPECT_NEAR(*played, *mean, 4.f);
    EXPECT_FALSE(fight(story::ch4::LAZINESS, damage, CALM - 1)) << "slower than calm should lose to the clock";
    const auto thumbs = fight(story::ch4::LAZINESS, damage, TWO_FINGERS);
    ASSERT_TRUE(thumbs);
    EXPECT_LE(*thumbs, clicks::TIME_LIMIT * 0.5f) << "two thumbs should beat him in half the time";
}

/// Too slow a click does nothing against him: only the button or the clock ends the fight then.
TEST(Clicker, ALazyClickLosesToHisHealing) {
    EXPECT_FALSE(clicks::timeToWin(story::ch4::LAZINESS, Energy::hit(AT_LAZINESS), 1));
    EXPECT_FALSE(fight(story::ch4::LAZINESS, Energy::hit(AT_LAZINESS), 1));
}

/// A win gives strength, a few points: the player sees it grow (the corner of the fight, «+N силы»), and the ledger keeps
/// it between 0 and Energy::MAX.
TEST(Clicker, WinsGiveStrength) {
    story::Ledger L;
    EXPECT_EQ(L.energy, Energy::START);
    L.apply(story::ch4::LazinessBeaten {});
    EXPECT_EQ(L.energy, AT_AWKWARDNESS);
    EXPECT_TRUE(L.moments.has(story::Moment::LAZINESS_BEATEN));
    L.apply(story::ch4::AwkwardnessBeaten {});
    EXPECT_EQ(L.energy, AT_MOVE);
    EXPECT_TRUE(L.moments.has(story::Moment::AWKWARDNESS_BEATEN));
    L.apply(story::ch7::MoveBeaten {});
    EXPECT_EQ(L.energy, Energy::most());
    for (int i = 0; i < 100; ++i) L.apply(story::ch7::MoveBeaten {});
    EXPECT_EQ(L.energy, Energy::MAX);
    for (int k : { Energy::LAZINESS, Energy::AWKWARDNESS, Energy::MOSCOW }) {
        EXPECT_GE(k, 3) << "a win should be seen";
        EXPECT_LE(k, 5) << "a win should barely move the balance";
    }
    // and a click is a little harder for it, not much
    EXPECT_GT(Energy::hit(Energy::most()), Energy::hit(Energy::START));
    EXPECT_LT(Energy::hit(Energy::most()), Energy::hit(Energy::START) * 1.1f);
}

/// «соц. неловкость» at the workshop is bigger than «лень»: a calm hand loses to the clock and only clicking hard (or two
/// thumbs) gets him to Yara's table, with the strength «лень» gave.
TEST(Clicker, AwkwardnessNeedsAHardHand) {
    const float damage = Energy::hit(AT_AWKWARDNESS);
    EXPECT_FALSE(fight(story::ch4::AWKWARDNESS, damage, CALM)) << "calm clicking should not beat the clock";
    const auto thumbs = fight(story::ch4::AWKWARDNESS, damage, TWO_FINGERS);
    ASSERT_TRUE(thumbs) << TWO_FINGERS << " clicks a second should get him there";
    EXPECT_GE(*thumbs, clicks::TIME_LIMIT * 0.6f) << "two thumbs should only just make it";
    const auto hard = fight(story::ch4::AWKWARDNESS, damage, HARD);
    ASSERT_TRUE(hard);
    EXPECT_LE(*hard, clicks::TIME_LIMIT * 0.75f) << "hard clicking should win with a margin";
}

/// «переезд» is a boss as «лень» is, a little more hp: a calm hand only just, with whatever strength he comes with.
TEST(Clicker, TheMoveIsLikeLaziness) {
    for (int energy : { AT_MOVE_NO_WORKSHOP, AT_MOVE }) {
        const auto calm = fight(story::ch7::MOVE, Energy::hit(energy), CALM);
        ASSERT_TRUE(calm) << "a calm hand should beat «переезд» at " << energy;
        EXPECT_GE(*calm, clicks::TIME_LIMIT * 0.75f) << "only just";
        EXPECT_FALSE(fight(story::ch7::MOVE, Energy::hit(energy), CALM - 1));
    }
    EXPECT_GT(story::ch7::MOVE.hp, story::ch4::LAZINESS.hp);
}

/// «одиночество» after «переезд»: even with all his strength only ~50 clicks a second win, which nobody does by hand
/// (the «читериш?» achievement): PC and phone hands lose, and so does a hand just short of it.
TEST(Clicker, AloneTakesAProgram) {
    const float most = Energy::hit(AT_ALONE);
    const auto program = fight(story::ch7::ALONE, most, PROGRAM);
    ASSERT_TRUE(program) << PROGRAM << " clicks a second should beat «одиночество» at full strength";
    EXPECT_GE(*program, clicks::TIME_LIMIT * 0.6f) << "and only just";
    for (float cps : { PC, PHONE, PROGRAM * 0.9f }) {
        EXPECT_FALSE(fight(story::ch7::ALONE, most, cps)) << cps << " clicks a second should lose to «одиночество»";
    }
}
