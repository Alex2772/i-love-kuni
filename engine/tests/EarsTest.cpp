// The race is heard in stereo (RaceView: every kart's engine where it is, the knocks from where they were): kn::ears lays
// a sound between the two ears.
#include <gtest/gtest.h>

#include "kn/Audio.h"

#include <cmath>
#include <limits>

using namespace kn;

TEST(Ears, MiddleIsBothEarsAsTheMonoWas) {
    const auto e = ears(0);
    EXPECT_FLOAT_EQ(e.left, 1);
    EXPECT_FLOAT_EQ(e.right, 1);
}

TEST(Ears, TheNearEarIsLouderTheFarOneNeverSilent) {
    const auto right = ears(1);
    EXPECT_GT(right.right, right.left);
    EXPECT_GT(right.left, 0.3f);
    const auto left = ears(-1);
    EXPECT_FLOAT_EQ(left.left, right.right);
    EXPECT_FLOAT_EQ(left.right, right.left);
}

TEST(Ears, ThePowerStaysTheSameAcross) {
    for (float pan = -1; pan <= 1; pan += 0.125f) {
        const auto e = ears(pan);
        EXPECT_NEAR(e.left * e.left + e.right * e.right, 2.f, 1e-5f) << pan;
    }
}

TEST(Ears, OutOfRangeIsTheEdgeNanIsTheMiddle) {
    EXPECT_FLOAT_EQ(ears(5).right, ears(1).right);
    EXPECT_FLOAT_EQ(ears(std::numeric_limits<float>::quiet_NaN()).left, 1);
}
