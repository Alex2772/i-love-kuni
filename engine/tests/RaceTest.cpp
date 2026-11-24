// The racing minigame (kn::race) driven headless: the track is one smooth closed ribbon, a race lasts about a minute and a
// half (game.ogg is two minutes and must not loop), the bots are on hard (holding the gas on their line is only just second,
// a clean inside line wins, no turn asks for the brake a phone does not have) and an idle player cannot win, the kart
// never drives backwards along the track and is put back when it is stuck.
#include <gtest/gtest.h>

#include "kn/Race.h"

#include <glm/gtc/constants.hpp>

using namespace kn::kart;

namespace {

/// Runs the race to its end with `player` steering the player's kart; returns the race.
template <typename F>
Race run(F&& player, Setup setup = {}) {
    Race race(spaceTrack(), setup);
    for (int i = 0; i < 200 * 120 && !race.over(); ++i) race.step(Race::STEP, player(race));
    return race;
}

}   // namespace

TEST(Race, TrackIsAClosedSmoothRibbon) {
    const auto& t = spaceTrack();
    EXPECT_GT(t.length(), 1300.f);
    EXPECT_LT(t.length(), 1600.f);
    const auto& s = t.samples();
    for (size_t i = 0; i < s.size(); ++i) {
        const auto& a = s[i];
        const auto& b = s[(i + 1) % s.size()];
        // an orthonormal frame
        EXPECT_NEAR(glm::length(a.forward), 1.f, 1e-3f);
        EXPECT_NEAR(glm::dot(a.forward, a.up), 0.f, 1e-3f) << i;
        EXPECT_NEAR(glm::dot(a.right, a.up), 0.f, 1e-3f) << i;
        // no jumps, the wrap included: the next sample is a step ahead and the road barely rolls between them
        EXPECT_LT(glm::distance(a.pos, b.pos), t.step() * 1.5f) << i;
        EXPECT_GT(glm::dot(a.up, b.up), 0.99f) << "the road rolls too fast at sample " << i;
        EXPECT_LT(std::abs(a.curvature), 1.f / 12.f) << "a too tight turn at sample " << i;
    }
}

TEST(Race, BotsFinishBeforeTheMusicLoops) {
    // the player drives like a bot: the race is over by the finish, well inside the time limit
    const auto race = run([](const Race& r) { return r.autopilot(Race::PLAYER); });
    ASSERT_TRUE(race.player().finishedAt.hasValue());
    EXPECT_GT(*race.player().finishedAt, 70.f);
    EXPECT_LT(*race.player().finishedAt, 105.f);
}

TEST(Race, HoldingTheGasOnTheBotLineLosesOnlyNarrowly) {
    // the player drives exactly like a bot, never a wall: the best bot, nearly as fast and on the pole, keeps the first
    // place, but only just; the first place takes a better line (TheInsideLineWins) or the air pockets
    const auto race = run([](const Race& r) { return r.autopilot(Race::PLAYER); });
    ASSERT_EQ(race.place(Race::PLAYER), 2u);
    ASSERT_TRUE(race.player().finishedAt.hasValue());
    float first = 1e9f;
    for (size_t i = 1; i < race.cars().size(); ++i) {
        if (race.cars()[i].finishedAt.hasValue()) first = std::min(first, *race.cars()[i].finishedAt);
    }
    EXPECT_LT(*race.player().finishedAt - first, 1.f) << "the best bot is only just ahead at the finish";
}

TEST(Race, TheInsideLineWins) {
    // the skill a phone has: the wheel only. Hugging the inside of each turn is shorter, and that is enough, narrowly
    const auto race = run([](const Race& r) {
        return r.autopilot(Race::PLAYER, std::clamp(r.track().lineCurvature(r.player().s + 20) * 1000.f, -5.f, 5.f));
    });
    EXPECT_EQ(race.place(Race::PLAYER), 1u);
}

TEST(Race, NoTurnNeedsTheBrake) {
    // a phone has no brake: on a good line every turn is taken at full speed
    const auto& t = spaceTrack();
    float kappa = 0;
    for (float s = 0; s < t.length(); s += 0.5f) kappa = std::max(kappa, std::abs(t.lineCurvature(s)));
    EXPECT_GE(GRIP, TOP_SPEED * TOP_SPEED * kappa);
}

TEST(Race, AnIdlePlayerDoesNotWin) {
    // never touches the gas: the time runs out, the bots are far ahead
    const auto race = run([](const Race&) { return Controls {}; });
    EXPECT_TRUE(race.over());
    EXPECT_EQ(race.place(Race::PLAYER), race.cars().size());
}

TEST(Race, NoGoingBackwards) {
    // stopped and turned round on full lock: «wrong way», never a metre lost along the track, then put back
    Race race(spaceTrack(), { .bots = 0, .playerGrid = 0 });
    for (int i = 0; i < 2 * 120; ++i) race.step(Race::STEP, { .throttle = 1 });
    for (int i = 0; i < 4 * 120 && race.player().speed > 2; ++i) race.step(Race::STEP, { .brake = 1 });
    float before = race.player().s;
    bool wrong = false, teleported = false;
    for (int i = 0; i < 10 * 120 && !teleported; ++i) {
        race.step(Race::STEP, { .steer = 1, .throttle = 0.25f });
        EXPECT_GE(race.player().s, before) << "drove backwards at step " << i;
        before = race.player().s;
        wrong = wrong || race.wrongWay();
        teleported = race.takeTeleport();
    }
    EXPECT_TRUE(wrong);
    EXPECT_TRUE(teleported);
    EXPECT_EQ(race.player().yaw, 0.f);
}

TEST(Race, StuckIsPutBack) {
    // holding the gas and going nowhere (here: the brake held too): put back on the road
    Race race(spaceTrack(), { .bots = 0, .playerGrid = 0 });
    bool teleported = false;
    int steps = 0;
    for (; steps < 10 * 120 && !teleported; ++steps) {
        race.step(Race::STEP, { .throttle = 1, .brake = 1 });
        teleported = race.takeTeleport();
    }
    EXPECT_TRUE(teleported);
    EXPECT_NEAR(float(steps) * Race::STEP, 2.5f, 0.1f);
}

TEST(Race, HitsAreReported) {
    Race race(spaceTrack(), {});
    bool hit = false;
    for (int i = 0; i < 20 * 120 && !hit; ++i) {
        race.step(Race::STEP, { .steer = std::sin(float(i) * 0.01f), .throttle = 1 });
        hit = !race.takeHits().empty();
    }
    EXPECT_TRUE(hit);
}

TEST(Race, ResultGoesThroughTheChoiceIndex) {
    for (const Result r : { Result {}, Result { .first = true, .frames = 7342 }, Result { .frames = 1, .laggy = true },
                            Result { .first = true, .frames = 123456, .laggy = true }, Result { .last = true, .frames = 20001 },
                            Result { .last = true, .frames = 20001, .fast = true } }) {
        EXPECT_EQ(decode(encode(r)), r);
    }
    EXPECT_FALSE(decode((7342u << 2) | 1u).last);   // a save made before `last`
    EXPECT_FALSE(decode((7342u << 2) | 1u).fast);   // and before `fast`
    EXPECT_TRUE(result(2, 6, 3000, 100.f, 199.5f / KMH).fast);   // the speedometer shows 200
    EXPECT_FALSE(result(2, 6, 3000, 100.f, TOP_SPEED).fast);     // 187 km/h: not without an air pocket
    EXPECT_TRUE(result(2, 6, 3000, 100.f, TOP_SPEED * (1 + SLIP_BOOST)).fast);   // a full draft gets there
    EXPECT_TRUE(result(1, 6, 3000, 100.f).first);
    EXPECT_TRUE(result(6, 6, 3000, 100.f).last);
    EXPECT_FALSE(result(5, 6, 3000, 100.f).last);
    EXPECT_TRUE(result(2, 6, 3000, 100.f).laggy);    // 30 fps
    EXPECT_FALSE(result(2, 6, 6000, 100.f).laggy);   // 60 fps
}

TEST(Race, TheAirPocketIsRightBehindACar) {
    const float L = spaceTrack().length();
    const Car ahead { .s = 100, .x = 1, .speed = 40 };
    const auto at = [&](float s, float x) { return slipstream(Car { .s = s, .x = x, .speed = 40 }, ahead, L); };
    EXPECT_GT(at(100 - 2 * CAR_HALF_LENGTH - 1, 1), 0.9f) << "nose to its tail";
    EXPECT_GT(at(90, 1.3f), 0.f) << "a little off its line, further back";
    EXPECT_EQ(at(90, 1 + SLIP_HALF_WIDTH + 0.1f), 0.f) << "beside its line";
    EXPECT_EQ(at(100 - 2 * CAR_HALF_LENGTH - SLIP_LENGTH - 1, 1), 0.f) << "too far back";
    EXPECT_EQ(at(110, 1), 0.f) << "ahead of it";
    EXPECT_GT(slipstream(Car { .s = L - 5, .x = 1, .speed = 40 }, Car { .s = L + 2 * CAR_HALF_LENGTH + 2, .x = 1, .speed = 40 }, L), 0.5f)
        << "over the start line";
    EXPECT_EQ(slipstream(Car { .s = 90, .x = 1 }, Car { .s = 100, .x = 1, .speed = 5 }, L), 0.f) << "a car crawling leaves none";
}

TEST(Race, SomeoneDraftsInARace) {
    // the pack is close at the start: the pocket is reached in a real race, not only in theory
    Race race(spaceTrack(), {});
    float most = 0;
    for (int i = 0; i < 200 * 120 && !race.over(); ++i) {
        race.step(Race::STEP, race.autopilot(Race::PLAYER));
        for (const auto& c : race.cars()) most = std::max(most, c.draft);
    }
    EXPECT_GT(most, 0.3f);
}

/// The top of the road is its front face: every triangle's normal is the road's up (counter-clockwise seen from
/// above). Wound the other way, the road shader dimmed the top as the underside and lit the underside in the loop.
TEST(Race, RoadTopIsTheFrontFace) {
    const auto& track = kn::kart::spaceTrack();
    const auto m = kn::kart::roadMesh(track);
    ASSERT_EQ(m.index.size() % 3, 0u);
    for (size_t i = 0; i < m.index.size(); i += 3) {
        const glm::vec3 a = m.pos[m.index[i]], b = m.pos[m.index[i + 1]], c = m.pos[m.index[i + 2]];
        const glm::vec3 normal = glm::cross(b - a, c - a);
        const auto up = track.at(track.step() * float(m.index[i] / 2)).up;
        ASSERT_GT(glm::dot(normal, up), 0.f) << "triangle " << i / 3 << " faces down";
    }
}

/// Line-curvature extremes, temporary.

