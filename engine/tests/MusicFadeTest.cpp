// No cross-fade (author, 2026-11-23): when the music changes, the old track fades out first and the new one fades in
// only after it is silent (kn::musicFadeStep); the arrangements of one melody (Audio::sameGroup) still cross.
#include <gtest/gtest.h>

#include "kn/Audio.h"

#include <vector>

using namespace kn;

namespace {

/// Runs the fade to its end; returns, tick by tick, the volumes of the tracks.
std::vector<std::vector<float>> fade(std::vector<TrackLevel> tracks) {
    std::vector<std::vector<float>> ticks;
    for (int guard = 0; guard < 200; ++guard) {
        const auto next = musicFadeStep(tracks, 0.06f);
        bool moved = false;
        for (size_t i = 0; i < tracks.size(); ++i) {
            moved = moved || next[i] != tracks[i].volume;
            tracks[i].volume = next[i];
        }
        if (!moved) break;
        ticks.push_back(next);
    }
    return ticks;
}

}   // namespace

TEST(MusicFade, TheNewTrackStartsOnlyWhenTheOldOneIsSilent) {
    const auto ticks = fade({
        { .id = "menu", .volume = 1, .target = 0 },
        { .id = "papik", .volume = 0, .target = 1 },
    });
    ASSERT_FALSE(ticks.empty());
    for (const auto& t : ticks) EXPECT_TRUE(t[0] == 0 || t[1] == 0) << "both heard: " << t[0] << " and " << t[1];
    EXPECT_EQ(ticks.back()[0], 0);
    EXPECT_EQ(ticks.back()[1], 1);
}

TEST(MusicFade, ANewTrackOverSilenceFadesInAtOnce) {
    const auto ticks = fade({ { .id = "papik", .volume = 0, .target = 1 } });
    ASSERT_FALSE(ticks.empty());
    EXPECT_GT(ticks.front()[0], 0);
}

TEST(MusicFade, ArrangementsOfOneMelodyStillCross) {
    // tender and tender_fire are one piece in step: switching between them is a cross-fade without a restart
    const auto ticks = fade({
        { .id = "tender", .volume = 1, .target = 0 },
        { .id = "tender_fire", .volume = 0, .target = 1 },
    });
    ASSERT_FALSE(ticks.empty());
    EXPECT_GT(ticks.front()[0], 0);
    EXPECT_GT(ticks.front()[1], 0);
}
