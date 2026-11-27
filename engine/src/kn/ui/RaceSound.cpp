#include "RaceSound.h"

#include "kn/Audio.h"

#include <glm/gtc/constants.hpp>

#include <algorithm>
#include <cmath>
#include <span>

namespace kn::ui {
namespace {

constexpr float ENGINE_GAIN = 0.42f * 0.8f;   // the engine's voice, 20 % under what it was first made with
// the air at the full rush (RUSH_FULL), none under RUSH_FROM: 0.22 of the bright noise it was (author), x2.5 for the
// power the dark one lost to its low-passes
constexpr float WIND_GAIN = 0.52f * 2.5f;

constexpr uint32_t ENGINE_RATE = 44'100;
/// The engines are made at half of that and stretched: nothing in a two-stroke buzz lives above 11 kHz, and it is the
/// synth that costs the most per sample.
constexpr uint32_t SYNTH_RATE = ENGINE_RATE / 2;
/// Everything that moves slowly (where a kart is, the swell of the wind, the loudness) is worked out once per block
/// and glides linearly inside it: 64 samples are 1.5 ms, far under what an ear follows.
constexpr size_t BLOCK = 64;
/// The longest gap between the ears (a sound right at the side reaches the far ear this much later): about a head.
constexpr float EAR_DELAY = 0.00066f;
constexpr size_t EAR_LINE = 64;   // samples of the delay line: more than EAR_DELAY * ENGINE_RATE + 2
static_assert((EAR_LINE & (EAR_LINE - 1)) == 0, "the line is wrapped with a mask");
static_assert(EAR_DELAY * ENGINE_RATE + 2 < EAR_LINE);

/// A bot quieter than this (about -48 dB of its full voice, it is a hundred metres away) is not made at all.
constexpr float AUDIBLE = 0.004f;
/// The bots heard one by one: the nearest ones with the gap between the ears, the next ones only louder in the near
/// ear. The rest of the pack is one more engine, the swarm, as loud as all of them together.
constexpr size_t EAR_BOTS = 2, LOUDNESS_BOTS = 2;

/// 1 − (1 − rate)^n: what a one-pole glide of `rate` per sample comes to in `n` samples.
float over(float rate, size_t n) { return 1.f - std::pow(1.f - rate, float(n)); }

/// A value moving in a straight line over one block.
struct Glide {
    float value = 0, step = 0;

    static Glide over(float from, float to, size_t n) { return { from, (to - from) / float(n) }; }
    float next() { return value += step; }
};

/// White noise −1..1 (a linear congruential generator: the best the audio thread can afford).
float whiteNoise(uint32_t& seed) {
    seed = seed * 1'664'525u + 1'013'904'223u;
    return float(int32_t(seed)) * (1.f / 2'147'483'648.f);
}

/// What a kart's engine is told to do.
struct Revs {
    float rpm = 0, gas = 0, pitch = 1;
};

/// A two-stroke kart engine made on the fly: a pulse train at the firing frequency (with its harmonics shaped like a
/// buzzy saw), a little noise for the intake, its pitch following the revs. Every kart has its own, a little detuned:
/// the pack is a swarm of engines, not one tone. Made at SYNTH_RATE, the frames between are the mean of the neighbours.
struct KartSynth {
    float tune = 1;   // the kart's own pitch
    float rpm = 0, phase = 0, noise = 0, low = 0;
    float held = 0;   // the last sample made: the frame after it is half way to the next one
    uint32_t seed = 1;

    float next(const Revs& to) {
        rpm += (to.rpm - rpm) * 0.0016f;   // the revs glide, not jump (the race updates them once a frame)
        const float f = (55.f + 210.f * rpm) * tune * to.pitch;
        phase += f / float(SYNTH_RATE);
        phase -= float(phase >= 1.f);
        const float saw = 2.f * phase - 1.f;
        const float pulse = phase < 0.18f ? 1.f : -0.22f;
        noise = noise * 0.9409f + whiteNoise(seed) * 0.0209f;
        const float own = (0.45f * saw + 0.4f * pulse) * (0.55f + 0.45f * to.gas) + noise * (1.5f + 3.f * to.gas);
        low += (own - low) * 0.5775f;   // a gentle low-pass: the harshness off the top
        return low;
    }

    /// The next `out.size()` frames; `odd` if the first of them is between two samples made. The intake noise too, if
    /// `hiss` is asked for (her tyres hiss with it).
    void fill(std::span<float> out, bool odd, const Revs& to, std::span<float> hiss = {}) {
        const size_t n = out.size();
        size_t i = 0;
        const auto between = [&] {
            const float following = next(to);
            out[i] = 0.5f * (held + following);
            held = following;
        };
        const auto note = [&](size_t frame) {
            if (!hiss.empty()) hiss[frame] = noise;
        };
        if (odd && n > 0) {
            between();
            note(i++);
        }
        for (; i + 1 < n; i += 2) {
            out[i] = held;
            note(i);
            ++i;
            between();
            note(i);
            --i;
        }
        if (i < n) {
            out[i] = held;
            note(i);
        }
    }
};

/// Where a voice is heard from, as the view asked for it.
struct Target {
    float gain = 0, pan = 0, behind = 0;
};

/// How much of the head a voice is put through.
enum class Detail {
    EARS,       // the near ear louder and bright, the far one later by up to EAR_DELAY and duller (the head is in the way)
    LOUDNESS,   // only louder in the near ear
};

/// A mono voice put in space for headphones (kn::ears), duller from behind. Everything glides: the view moves it once a
/// frame, the voice once a block.
struct Placement {
    float gain = 0, pan = 0, behind = 0;
    Detail detail = Detail::EARS;
    std::array<float, EAR_LINE> line {};
    size_t head = 0;
    float shadeLeft = 0, shadeRight = 0, backLeft = 0, backRight = 0, dull = 0;

    /// The voice, one block of it, added to `left` and `right`.
    void add(std::span<const float> mono, const Target& to, Detail wanted, std::span<float> left, std::span<float> right) {
        const size_t n = mono.size();
        const float gain0 = std::exchange(gain, 0.f), pan0 = pan;
        const float k = over(0.002f, n);
        gain = gain0 + (to.gain - gain0) * k;
        pan += (to.pan - pan) * k;
        behind += (to.behind - behind) * k;
        const auto from = ears(pan0), until = ears(pan);
        Glide l = Glide::over(from.left * gain0, until.left * gain, n);
        Glide r = Glide::over(from.right * gain0, until.right * gain, n);
        switchTo(wanted);
        const float back = 1.f - 0.75f * behind;
        if (detail == Detail::LOUDNESS) return loudness(mono, back, l, r, left, right);
        withEars(mono, back, l, r, left, right);
    }

    /// Nothing is heard: the voice is where it will start from.
    void mute(const Target& to) {
        gain = to.gain;
        pan = to.pan;
        behind = to.behind;
    }

private:
    void switchTo(Detail wanted) {
        if (std::exchange(detail, wanted) == wanted) return;
        if (wanted == Detail::EARS) {
            shadeLeft = shadeRight = backLeft = backRight = dull;
            return;
        }
        dull = 0.5f * (backLeft + backRight);
    }

    void loudness(std::span<const float> mono, float back, Glide l, Glide r, std::span<float> left, std::span<float> right) {
        for (size_t i = 0; i < mono.size(); ++i) {
            line[head] = mono[i];
            head = (head + 1) & (EAR_LINE - 1);
            dull += (mono[i] - dull) * back;
            left[i] += dull * l.next();
            right[i] += dull * r.next();
        }
    }

    void withEars(std::span<const float> mono, float back, Glide l, Glide r, std::span<float> left, std::span<float> right) {
        const float side = std::abs(pan);
        const float lag = side * EAR_DELAY * float(ENGINE_RATE);
        const auto whole = size_t(lag);
        const float between = lag - float(whole);
        const float shade = 1.f - 0.8f * side;
        const bool farLeft = pan > 0, farRight = pan < 0;
        const float shadeL = farLeft ? shade : 1.f, shadeR = farRight ? shade : 1.f;
        constexpr size_t MASK = EAR_LINE - 1;
        for (size_t i = 0; i < mono.size(); ++i) {
            const float in = mono[i];
            line[head] = in;
            const float far = glm::mix(line[(head - whole) & MASK], line[(head - whole - 1) & MASK], between);
            head = (head + 1) & MASK;
            // the near ear hears it now and bright, the far one late and through the head
            shadeLeft += ((farLeft ? far : in) - shadeLeft) * shadeL;
            shadeRight += ((farRight ? far : in) - shadeRight) * shadeR;
            backLeft += (shadeLeft - backLeft) * back;
            backRight += (shadeRight - backRight) * back;
            left[i] += backLeft * l.next();
            right[i] += backRight * r.next();
        }
    }
};

/// The race heard from the camera: every bot's engine from where it is, her own engine and tyres in the middle, and at a
/// high speed the air rushing past, steady and in the middle too.
class EngineStream : public ISoundInputStream {
public:
    explicit EngineStream(_<EngineVoice> voice) : mVoice(std::move(voice)) {
        for (size_t i = 0; i < mSynths.size(); ++i) {
            mSynths[i].tune = i == 0 ? 1.f : 0.9f + 0.045f * float(i);
            mSynths[i].seed = 7u + 977u * uint32_t(i);
        }
    }

    AAudioFormat info() override {
        return { .channelCount = AChannelFormat::STEREO, .sampleRate = ENGINE_RATE, .sampleFormat = ASampleFormat::F32 };
    }

    size_t read(char* dst, size_t size) override {
        const size_t frames = size / (2 * sizeof(float));
        auto* out = reinterpret_cast<float*>(dst);
        for (size_t at = 0; at < frames; at += BLOCK) {
            block(std::span(out + 2 * at, 2 * std::min(BLOCK, frames - at)));
        }
        return frames * 2 * sizeof(float);
    }

private:
    static constexpr size_t SWARM = EngineVoice::KARTS;   // the slot after the karts: the far ones together
    static constexpr size_t VOICES = EngineVoice::KARTS + 1;

    /// What one voice does in this block.
    struct Part {
        enum class Role { SILENT, EARS, LOUDNESS } role = Role::SILENT;
        Revs revs;
        Target target;
    };

    _<EngineVoice> mVoice;
    std::array<KartSynth, VOICES> mSynths;
    std::array<Placement, VOICES> mPlaces;
    bool mOdd = false;   // the first frame of the next block is between two samples of the synths
    float mVolume = 0, mSlide = 0, mSqueal = 0;
    float mWind = 0, mDark1 = 0, mDark2 = 0, mRumble = 0, mGust = 0;
    uint32_t mSeed = 7;
    std::array<float, BLOCK> mMono {}, mHiss {};

    /// Who is heard how in this block, by where the karts are now.
    std::array<Part, VOICES> assign() const {
        std::array<Part, VOICES> parts;
        std::array<size_t, EngineVoice::KARTS> bots;   // the audible ones, loudest first
        size_t audible = 0;
        for (size_t k = 0; k < EngineVoice::KARTS; ++k) {
            const auto& ear = mVoice->karts[k];
            parts[k].revs = { .rpm = ear.rpm.load(std::memory_order_relaxed), .gas = ear.gas.load(std::memory_order_relaxed),
                              .pitch = ear.pitch.load(std::memory_order_relaxed) };
            parts[k].target = { .gain = ear.gain.load(std::memory_order_relaxed), .pan = ear.pan.load(std::memory_order_relaxed),
                                .behind = ear.behind.load(std::memory_order_relaxed) };
            if (k == 0 || parts[k].target.gain < AUDIBLE) continue;
            // insertion into the loud-to-quiet order
            size_t at = audible++;
            for (; at > 0 && parts[bots[at - 1]].target.gain < parts[k].target.gain; --at) bots[at] = bots[at - 1];
            bots[at] = k;
        }
        parts[0].role = Part::Role::EARS;
        for (size_t i = 0; i < std::min(audible, EAR_BOTS); ++i) parts[bots[i]].role = Part::Role::EARS;
        for (size_t i = EAR_BOTS; i < std::min(audible, EAR_BOTS + LOUDNESS_BOTS); ++i) parts[bots[i]].role = Part::Role::LOUDNESS;
        swarm(parts, std::span(bots).first(audible).subspan(std::min(audible, EAR_BOTS + LOUDNESS_BOTS)));
        for (size_t k = 1; k < VOICES; ++k) {
            // a voice that is not heard on its own any more fades out where it is, the swarm swelling to take its place
            if (parts[k].role != Part::Role::SILENT || mPlaces[k].gain < AUDIBLE) continue;
            parts[k].role = Part::Role::LOUDNESS;
            parts[k].target.gain = 0;
        }
        return parts;
    }

    /// The far karts as one engine: as loud as their powers added, where and how fast the louder ones are.
    static void swarm(std::array<Part, VOICES>& parts, std::span<const size_t> far) {
        float power = 0, weight = 0;
        Part& swarm = parts[SWARM];
        swarm = {};
        for (size_t k : far) {
            const float g = parts[k].target.gain;
            power += g * g;
            weight += g;
            swarm.revs.rpm += g * parts[k].revs.rpm;
            swarm.revs.gas += g * parts[k].revs.gas;
            swarm.revs.pitch += g * parts[k].revs.pitch;
            swarm.target.pan += g * parts[k].target.pan;
            swarm.target.behind += g * parts[k].target.behind;
            parts[k].target.gain = 0;
        }
        if (weight <= 0) return;
        swarm.revs = { .rpm = swarm.revs.rpm / weight, .gas = swarm.revs.gas / weight, .pitch = swarm.revs.pitch / weight };
        swarm.target = { .gain = std::sqrt(power), .pan = swarm.target.pan / weight, .behind = swarm.target.behind / weight };
        swarm.role = Part::Role::LOUDNESS;
    }

    void block(std::span<float> out) {
        const size_t n = out.size() / 2;
        std::array<float, BLOCK> left {}, right {}, air {};
        const auto parts = assign();
        for (size_t k = 0; k < VOICES; ++k) {
            const auto& part = parts[k];
            if (part.role == Part::Role::SILENT) {
                mPlaces[k].mute(part.target);
                continue;
            }
            const auto mono = std::span(mMono).first(n);
            const bool tyres = k == 0 && mSlide + mVoice->slide.load(std::memory_order_relaxed) > 1e-3f;
            mSynths[k].fill(mono, mOdd, part.revs, tyres ? std::span(mHiss).first(n) : std::span<float>());
            if (tyres) this->tyres(mono);
            mPlaces[k].add(mono, part.target, part.role == Part::Role::EARS ? Detail::EARS : Detail::LOUDNESS,
                           std::span(left).first(n), std::span(right).first(n));
        }
        mOdd ^= (n & 1) != 0;
        this->air(std::span(air).first(n));
        const float volume0 = std::exchange(mVolume, 0.f);
        mVolume = volume0 + (mVoice->volume.load(std::memory_order_relaxed) - volume0) * over(0.001f, n);
        Glide volume = Glide::over(volume0, mVolume, n);
        for (size_t i = 0; i < n; ++i) {
            const float v = volume.next();
            out[2 * i] = std::clamp((left[i] * ENGINE_GAIN + air[i]) * v, -1.f, 1.f);
            out[2 * i + 1] = std::clamp((right[i] * ENGINE_GAIN + air[i]) * v, -1.f, 1.f);
        }
    }

    /// The air: dark noise, like the wind on a sea shore, not a white hiss: two low-passes at ~350 Hz take the top off,
    /// a high-pass at ~40 Hz the mud under it; slow gusts swell it, the same in both ears. It rises with the square of
    /// the rush, so it is there only near the top speed.
    void air(std::span<float> out) {
        const size_t n = out.size();
        const float wind0 = std::exchange(mWind, 0.f);
        mWind = wind0 + (mVoice->wind.load(std::memory_order_relaxed) - wind0) * over(0.0002f, n);
        if (std::max(wind0, mWind) < 1e-3f) return;
        mGust = std::fmod(mGust + float(n) / float(ENGINE_RATE), 1000.f);   // seconds, wrapped long after any gust repeats
        const float swell = 1.f + 0.3f * std::sin(mGust * 0.83f) + 0.15f * std::sin(mGust * 2.1f + 1.f);
        Glide level = Glide::over(wind0 * wind0 * swell * WIND_GAIN, mWind * mWind * swell * WIND_GAIN, n);
        for (float& sample : out) {
            mDark1 += (whiteNoise(mSeed) - mDark1) * 0.05f;
            mDark2 += (mDark1 - mDark2) * 0.05f;
            mRumble += (mDark2 - mRumble) * 0.006f;
            sample = (mDark2 - mRumble) * level.next();
        }
    }

    /// The tyres: a wavering whine over a hiss (the intake noise of her own engine, which the synth left in mHiss).
    void tyres(std::span<float> mono) {
        const size_t n = mono.size();
        const float slide0 = std::exchange(mSlide, 0.f);
        mSlide = slide0 + (mVoice->slide.load(std::memory_order_relaxed) - slide0) * over(0.0015f, n);
        Glide level = Glide::over(slide0, mSlide, n);
        const float whine = 880.f + 140.f * std::sin(mSynths[0].phase * 0.7f + mHiss[n - 1] * 40.f);
        for (size_t i = 0; i < n; ++i) {
            mSqueal = std::fmod(mSqueal + whine / float(ENGINE_RATE), 1.f);
            mono[i] += (std::sin(mSqueal * glm::two_pi<float>()) * 0.5f + mHiss[i] * 6.f) * level.next() * 0.35f;
        }
    }
};

}   // namespace

_<ISoundInputStream> makeEngineStream(_<EngineVoice> voice) { return _new<EngineStream>(std::move(voice)); }

}   // namespace kn::ui
