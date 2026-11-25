// The pace of the clickers (kn::clicker, story::Energy; author 2026-11-24): «лень» at the front door of ch6 is only just
// beaten under the minute by the author's calm 5 clicks a second at full strength (two thumbs on a phone win easily); the workshop spends so much of it that a fight of Moscow's size after it can be done,
// but only clicking hard. Played here click by click with seeded dice, as kn::ui::ClickerView plays it.
//
// Reference paces the clickers' difficulty is reckoned against (the author's own record, 2026-11-25): both mouse buttons
// hit, so a PC player clicking hard with LMB and RMB does ~13 clicks a second, and an iPhone tapped with four fingers
// does ~30. RMB evens out PC and phone a little.
#include <gtest/gtest.h>

#include "story/events/Ch4.h"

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

/// A fight of Moscow's size: bigger than «лень», heals faster (its foe is not in the story yet).
constexpr clicks::Foe MOSCOW { .hp = 2400, .regen = 25 };

/// The paces (clicks a second): the author's calm one-finger clicking only just beats «лень» before the clock; an iPhone
/// with two thumbs does it easily; clicking hard is what a tired Papik needs (author 2026-11-24).
constexpr float CALM = 5, TWO_FINGERS = 8, HARD = 10;

}   // namespace

/// Fresh, a calm hand (5 a second) beats «лень» only just, under a minute; slower loses to the clock; two thumbs win easily.
TEST(Clicker, LazinessIsOnlyJustBeatenByACalmHand) {
    const float damage = story::Energy::hit(story::Energy::FULL);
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
    EXPECT_FALSE(clicks::timeToWin(story::ch4::LAZINESS, story::Energy::hit(story::Energy::FULL), 1));
    EXPECT_FALSE(fight(story::ch4::LAZINESS, story::Energy::hit(story::Energy::FULL), 1));
}

/// After the workshop (Energy::AIRBRUSH spent) a Moscow-sized fight cannot be clicked down calmly, but can be hard.
TEST(Clicker, MoscowAfterTheWorkshopIsHardButPossible) {
    const int left = story::Energy::FULL - story::Energy::AIRBRUSH;
    const float tired = story::Energy::hit(left);
    EXPECT_FALSE(fight(MOSCOW, tired, CALM)) << "calm clicking should not beat the clock after the workshop";
    const auto hard = fight(MOSCOW, tired, HARD);
    ASSERT_TRUE(hard) << HARD << " clicks a second should still win after the workshop";
    EXPECT_LE(*hard, clicks::TIME_LIMIT * 0.75f) << "hard clicking should beat the clock with a margin";
    // fresh, the same fight is what «лень» is: a calm hand only just makes it
    EXPECT_TRUE(fight(MOSCOW, story::Energy::hit(story::Energy::FULL), CALM));
}

/// The ledger keeps the strength between 0 and full, and a won fight spends it.
TEST(Clicker, TheWorkshopSpendsHisStrength) {
    story::Ledger L;
    EXPECT_EQ(L.energy, story::Energy::FULL);
    L.apply(story::ch4::LazinessBeaten {});
    EXPECT_EQ(L.energy, story::Energy::FULL - story::Energy::AIRBRUSH);
    L.apply(story::ch4::LazinessBeaten {});
    EXPECT_EQ(L.energy, 0);
}
