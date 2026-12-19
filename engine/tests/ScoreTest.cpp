// Scored music (kn::ScoreStream, docs/AUDIO.md «Слои»): a switch lands on the frame of the beat, never in between
// (author 2026-11-25: «попасть в четвертинки, прерывать предыдущие композиции абы как нельзя»).
#include <gtest/gtest.h>

#include "kn/Score.h"

#include <array>

using namespace kn;

namespace {
constexpr MusicGrid GRID_100 { .bpm = 100, .beat = 1.0f, .bar = 4 };
constexpr uint32_t RATE = ScoreStream::RATE;
constexpr uint64_t BEAT = RATE * 60 / 100;   // 26460 frames
}   // namespace

static_assert(gridFrame(GRID_100, 0, RATE, Quantize::BEAT) == RATE, "before the first beat: the first beat");
static_assert(gridFrame(GRID_100, RATE, RATE, Quantize::BEAT) == RATE, "on a beat: that beat");
static_assert(gridFrame(GRID_100, RATE + 1, RATE, Quantize::BEAT) == RATE + BEAT, "past it: the next one");
static_assert(gridFrame(GRID_100, RATE + 1, RATE, Quantize::BAR) == RATE + BEAT * 4, "the next bar");
static_assert(gridFrame(GRID_100, 12345, RATE, Quantize::NOW) == 12345);

/// The grids render.py writes for the music the engine switches on a beat.
TEST(Score, GridsOfTheMoveAreRead) {
    const auto fight = musicGrid("fear_moscow");
    ASSERT_TRUE(fight);
    EXPECT_EQ(fight->bpm, 100);
    EXPECT_FLOAT_EQ(fight->beat, 1.0f);
    EXPECT_TRUE(fight->end) << "fear_moscow ends on a beat with its end hit (fear_moscow.end.ogg)";
    const auto talk = musicGrid("fear_moscow_talk");
    ASSERT_TRUE(talk);
    EXPECT_TRUE(talk->loop);
    EXPECT_EQ(talk->stems, (AVector<AString> { "pulse", "pad", "theme" }));
    // the last fight: the base (fear_alone.ogg itself) and the epic over it, muted until the player is on pace
    const auto alone = musicGrid("fear_alone");
    ASSERT_TRUE(alone);
    EXPECT_FALSE(alone->loop);
    EXPECT_EQ(alone->stems, (AVector<AString> { "", "epic" }));
    EXPECT_EQ(alone->muted, (AVector<AString> { "epic" }));
    EXPECT_FALSE(musicGrid("daily")) << "music with no grid switches as it always did";
}

/// A cue on the beat waits for its frame: the piece before it plays up to it, the next one starts on it.
TEST(Score, ACueLandsOnTheBeat) {
    ScoreStream score;
    EXPECT_EQ(score.cue("fear_moscow_talk", {}), 0u) << "nothing on: at once";
    std::array<int16_t, 2 * 1000> buffer {};
    score.read(reinterpret_cast<char*>(buffer.data()), sizeof(buffer));
    EXPECT_EQ(score.frame(), 1000u);
    // the talk's beat 0 is at 0 s: its next beat is at BEAT
    EXPECT_EQ(score.gridAt(Quantize::BEAT), BEAT);
    EXPECT_EQ(score.gridAt(Quantize::BAR), BEAT * 4);
    EXPECT_EQ(score.gridAt(Quantize::BEAT, BEAT), BEAT * 2) << "a fall of a beat lands on the beat after";
    const auto wait = score.cue("fear_alone", { .on = Quantize::BEAT });
    EXPECT_EQ(wait, BEAT - 1000);
    EXPECT_EQ(score.current(), "fear_alone");
    ASSERT_TRUE(score.pending());
    EXPECT_EQ(*score.pending(), BEAT);
    // read across the switch in uneven blocks: it is applied on that very frame
    std::array<int16_t, 2 * 777> chunk {};
    while (score.frame() < BEAT + 5000) score.read(reinterpret_cast<char*>(chunk.data()), sizeof(chunk));
    EXPECT_FALSE(score.pending());
    // fear_alone's grid starts at its own switch: its first beat is 1 s after it
    EXPECT_EQ(score.gridAt(Quantize::BEAT), BEAT + RATE);
}

/// «одиночество»: the epic is silent under the base until the engine brings it up (ClickerArgs::paceStems), and then it is
/// heard, in step: a stream with it up is louder than the base alone in the middle of the fight.
TEST(Score, AloneEpicIsMutedUntilThePace) {
    ScoreStream base;
    ScoreStream epic;
    base.cue("fear_alone", {});
    epic.cue("fear_alone", { .layers = { { .stem = "epic", .level = 1.f } } });
    std::array<int16_t, 2 * 4410> a {}, b {};
    double baseEnergy = 0, epicEnergy = 0;
    for (int block = 0; block < 200; ++block) {   // 20 s: the card, then the fight
        base.read(reinterpret_cast<char*>(a.data()), sizeof(a));
        epic.read(reinterpret_cast<char*>(b.data()), sizeof(b));
        if (block < 20) continue;   // the card's drop is the base's own
        for (size_t i = 0; i < a.size(); ++i) {
            baseEnergy += double(a[i]) * a[i];
            epicEnergy += double(b[i]) * b[i];
        }
    }
    EXPECT_GT(baseEnergy, 0) << "the base plays";
    EXPECT_GT(epicEnergy, baseEnergy * 2) << "the epic, up, is the bigger part of the fight";
}

TEST(Score, FinaleChoiceLayerRunsSilentlyInSync) {
    const auto grid = musicGrid("finale");
    ASSERT_TRUE(grid);
    EXPECT_FALSE(grid->quantized);
    EXPECT_EQ(grid->muted, (AVector<AString> { "choice" }));
    ScoreStream quiet;
    ScoreStream loud;
    quiet.cue("finale", {});
    loud.cue("finale", { .layers = { { .stem = "choice", .level = 1.f } } });

    std::array<int16_t, 2 * 4096> quietSamples {}, loudSamples {};
    for (int i = 0; i < 12; ++i) {
        quiet.read(reinterpret_cast<char*>(quietSamples.data()), sizeof(quietSamples));
        loud.read(reinterpret_cast<char*>(loudSamples.data()), sizeof(loudSamples));
    }
    EXPECT_NE(quietSamples, loudSamples);
    quiet.layer("choice", 1.f, std::chrono::milliseconds(0));
    quiet.read(reinterpret_cast<char*>(quietSamples.data()), sizeof(quietSamples));
    loud.read(reinterpret_cast<char*>(loudSamples.data()), sizeof(loudSamples));
    // The first frame still has the old gain; all following frames must be the same.
    EXPECT_TRUE(std::equal(quietSamples.begin() + 2, quietSamples.end(), loudSamples.begin() + 2));
}
