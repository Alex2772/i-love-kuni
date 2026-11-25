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
    EXPECT_EQ(talk->stems, (AVector<AString> { "pulse", "drums", "riff", "theme" }));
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
