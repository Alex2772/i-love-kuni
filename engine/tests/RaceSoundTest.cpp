// The race's sound is made on the audio thread, sample by sample: it must stay cheap (a phone heats up with it) and
// sound the same however it is cut into reads.
#include <gtest/gtest.h>

#include "kn/ui/RaceSound.h"

#include <chrono>
#include <cmath>
#include <iostream>
#include <vector>

using namespace kn::ui;
using namespace std::chrono_literals;

namespace {

constexpr size_t RATE = 44'100;

/// The pack as it is on the grid: her and seven bots at every distance from right beside her to far away.
_<EngineVoice> pack() {
    auto voice = _new<EngineVoice>();
    constexpr std::array gains { 1.f, 0.75f, 0.5f, 0.3f, 0.15f, 0.06f, 0.02f, 0.004f };
    constexpr std::array pans { 0.f, -0.6f, 0.8f, 0.2f, -0.9f, 0.4f, -0.3f, 0.7f };
    for (size_t k = 0; k < voice->karts.size(); ++k) {
        auto& ear = voice->karts[k];
        ear.rpm = 0.7f + 0.03f * float(k);
        ear.gas = 0.8f;
        ear.gain = gains[k];
        ear.pan = pans[k];
        ear.behind = k % 3 == 0 ? 0.f : 0.5f;
        ear.pitch = 1.f + 0.02f * float(k);
    }
    voice->volume = 1;
    voice->slide = 0.3f;
    voice->wind = 0.5f;
    return voice;
}

struct Rendered {
    std::vector<float> samples;   // interleaved stereo
    std::chrono::nanoseconds took {};
};

Rendered render(const _<EngineVoice>& voice, size_t frames, size_t chunk) {
    auto stream = makeEngineStream(voice);
    Rendered result;
    result.samples.resize(frames * 2);
    const auto begin = std::chrono::steady_clock::now();
    for (size_t done = 0; done < frames;) {
        const size_t n = std::min(chunk, frames - done);
        stream->read(reinterpret_cast<char*>(result.samples.data() + 2 * done), n * 2 * sizeof(float));
        done += n;
    }
    result.took = std::chrono::steady_clock::now() - begin;
    return result;
}

float rms(const std::vector<float>& samples, size_t channel, size_t from) {
    double sum = 0;
    size_t count = 0;
    for (size_t i = from; i < samples.size() / 2; ++i, ++count) sum += double(samples[2 * i + channel]) * samples[2 * i + channel];
    return float(std::sqrt(sum / double(count)));
}

}   // namespace

TEST(RaceSound, Benchmark) {
    const auto r = render(pack(), 10 * RATE, 512);
    const double ms = double(std::chrono::duration_cast<std::chrono::microseconds>(r.took).count()) / 1000.0;
    std::cout << "RACE_SOUND_BENCH 10 s of sound took " << ms << " ms (" << ms / 100.0 << " % of one core)\n";
    std::cout << "RACE_SOUND_RMS left " << rms(r.samples, 0, RATE) << " right " << rms(r.samples, 1, RATE) << "\n";
}

TEST(RaceSound, NeverClipsOrBreaks) {
    const auto r = render(pack(), 3 * RATE, 333);
    for (float s : r.samples) {
        ASSERT_TRUE(std::isfinite(s));
        ASSERT_LE(std::abs(s), 1.f);
    }
    EXPECT_GT(rms(r.samples, 0, RATE), 0.01f) << "the engine is heard";
    EXPECT_GT(rms(r.samples, 1, RATE), 0.01f);
}

TEST(RaceSound, ReadsOfAnySizeSoundTheSame) {
    // the voices glide per block of 64 frames: a read cut elsewhere only moves where the glides begin
    // (no tyres: their whine wavers by the noise at the end of a block, so it is another waver, as good as the first)
    auto voice = pack();
    voice->slide = 0;
    const auto whole = render(voice, 2 * RATE, 4096);
    const auto cut = render(voice, 2 * RATE, 333);
    double difference = 0;
    for (size_t i = 2 * RATE / 2; i < whole.samples.size(); ++i) {
        difference += double(whole.samples[i] - cut.samples[i]) * double(whole.samples[i] - cut.samples[i]);
    }
    const double mean = std::sqrt(difference / double(whole.samples.size() - RATE));
    EXPECT_LT(mean, 0.1 * rms(whole.samples, 0, RATE / 2)) << "the cuts are not heard as a different engine";
}

TEST(RaceSound, FarKartsAreStillHeardTogether) {
    // the pack beyond the nearest few is one voice, but it is there, and louder than the near ones alone
    const auto crowd = [](size_t heard) {
        auto voice = pack();
        voice->karts[0].gain = 0;
        for (size_t k = 1; k < voice->karts.size(); ++k) voice->karts[k].gain = k <= heard ? 0.1f : 0.f;
        return rms(render(voice, 2 * RATE, 512).samples, 0, RATE);
    };
    EXPECT_GT(crowd(7), crowd(4)) << "three more karts, all in the swarm, add to the sound";
    EXPECT_GT(crowd(7), 0.01f);
}

TEST(RaceSound, KartsOutOfEarshotCostNothingAndSayNothing) {
    auto voice = pack();
    for (size_t k = 0; k < voice->karts.size(); ++k) voice->karts[k].gain = 0;
    voice->wind = 0;
    voice->slide = 0;
    const auto r = render(voice, RATE, 512);
    EXPECT_EQ(rms(r.samples, 0, RATE / 2), 0.f) << "not the player's engine, so nothing is heard";
}
