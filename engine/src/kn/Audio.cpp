#include "Audio.h"
#include "Resources.h"

#include <AUI/Audio/ISoundInputStream.h>
#include <AUI/Logging/ALogger.h>

#include <AUI/Audio/AAudioFormat.h>

#include <algorithm>
#include <cmath>
#include <span>

using namespace std::chrono_literals;

namespace kn {

namespace {
constexpr float FADE_STEP = 0.06f;   // per 40 ms tick -> ~0.7 s fade
constexpr auto PARK_FOR = std::chrono::minutes(10);   // later the scene has changed: start the track anew
constexpr size_t MAX_PARKED = 6;

/// How much of the sound a lagging game replays: about the buffer the audio backend asks for (PulseAudio: 50 ms). When the
/// art decoding blocked the game, the music looped on a piece of this size.
constexpr auto STUTTER_WINDOW = 50ms;

/// A sound file as the player reads it, with the stutter of Audio::stutter(): it remembers the last STUTTER_WINDOW it gave
/// out, and while the flag is up gives that out again and again, without reading on. Read on the audio thread.
class StutterStream : public ISoundInputStream {
public:
    StutterStream(AUrl url, bool loop, _<std::atomic_bool> stutter)
      : StutterStream(ISoundInputStream::fromUrl(url), std::move(stutter)) {
        if (loop) mLoopUrl = std::move(url);
    }

    StutterStream(_<ISoundInputStream> source, _<std::atomic_bool> stutter)
      : mStutter(std::move(stutter)), mSource(std::move(source)), mFormat(mSource->info()) {
        const size_t frame = size_t(mFormat.channelCount) * aui::audio::bytesPerSample(mFormat.sampleFormat);
        const size_t frames = size_t(mFormat.sampleRate) * size_t(STUTTER_WINDOW.count()) / 1000;
        mHistory.resize(frame * frames);
    }

    AAudioFormat info() override { return mFormat; }

    size_t read(char* dst, size_t size) override {
        std::span out { dst, size };
        if (mStutter->load(std::memory_order_relaxed)) return replay(out);
        mReplay.clear();
        size_t r = mSource->read(dst, size);
        if (r == 0 && mLoopUrl) {
            // the next round of the track: the resampler never sees the end, the seam is as in the file
            mSource = ISoundInputStream::fromUrl(*mLoopUrl);
            r = mSource->read(dst, size);
        }
        remember(out.first(r));
        return r;
    }

private:
    AOptional<AUrl> mLoopUrl;
    _<std::atomic_bool> mStutter;
    _<ISoundInputStream> mSource;
    AAudioFormat mFormat;
    std::vector<char> mHistory;   // a ring: the last STUTTER_WINDOW given out
    size_t mHead = 0;             // where the next byte goes
    size_t mFilled = 0;
    std::vector<char> mReplay;   // the stuck piece in order, while the stutter lasts
    size_t mReplayAt = 0;

    void remember(std::span<const char> data) {
        if (mHistory.empty()) return;
        if (data.size() > mHistory.size()) data = data.last(mHistory.size());
        const size_t first = std::min(data.size(), mHistory.size() - mHead);
        std::copy_n(data.begin(), first, mHistory.begin() + mHead);
        std::copy(data.begin() + first, data.end(), mHistory.begin());
        mHead = (mHead + data.size()) % mHistory.size();
        mFilled = std::min(mHistory.size(), mFilled + data.size());
    }

    size_t replay(std::span<char> out) {
        if (mReplay.empty() && mFilled > 0) {
            // unroll the ring: oldest first
            const size_t start = mFilled < mHistory.size() ? 0 : mHead;
            for (size_t i = 0; i < mFilled; ++i) mReplay.push_back(mHistory[(start + i) % mHistory.size()]);
            mReplayAt = 0;
        }
        if (mReplay.empty()) {
            // nothing played yet: the stuck sound of it is silence (and the player must not end on a 0)
            std::fill(out.begin(), out.end(), char(0));
            return out.size();
        }
        for (auto& b : out) {
            b = mReplay[mReplayAt];
            mReplayAt = (mReplayAt + 1) % mReplay.size();
        }
        return out.size();
    }
};

/// A sound heard from one place (Audio::sound with Placed): the file mixed down to mono and laid over the two ears by
/// kn::ears, times the gain; stereo F32 out. The place is fixed for the whole sound: one-shots are short.
class PlacedStream : public ISoundInputStream {
public:
    PlacedStream(_<ISoundInputStream> source, Placed where)
      : mSource(std::move(source)), mFormat(mSource->info()), mEars(ears(where.pan)) {
        const float gain = std::isfinite(where.gain) ? std::clamp(where.gain, 0.f, 1.f) : 0.f;
        mEars.left *= gain;
        mEars.right *= gain;
    }

    AAudioFormat info() override {
        return { .channelCount = AChannelFormat::STEREO, .sampleRate = mFormat.sampleRate, .sampleFormat = ASampleFormat::F32 };
    }

    size_t read(char* dst, size_t size) override {
        if (mEnded) return 0;
        const size_t channels = std::max<size_t>(1, size_t(mFormat.channelCount));
        const size_t inFrame = aui::audio::bytesPerSample(mFormat.sampleFormat) * channels;
        const size_t frames = size / (2 * sizeof(float));
        mRaw.resize(frames * inFrame);
        size_t got = 0;
        while (got < mRaw.size()) {
            const size_t r = mSource->read(mRaw.data() + got, mRaw.size() - got);
            if (r == 0) break;
            got += r;
        }
        const size_t gotFrames = got / inFrame;
        mSamples.resize(gotFrames * channels);
        aui::audio::convertSampleFormat(mFormat.sampleFormat, ASampleFormat::F32, mRaw.data(), reinterpret_cast<char*>(mSamples.data()),
                                        mSamples.size());
        auto* out = reinterpret_cast<float*>(dst);
        for (size_t i = 0; i < gotFrames; ++i) {
            float mono = 0;
            for (size_t c = 0; c < channels; ++c) mono += mSamples[i * channels + c];
            mono /= float(channels);
            out[2 * i] = mono * mEars.left;
            out[2 * i + 1] = mono * mEars.right;
        }
        if (gotFrames == 0) return 0;
        if (gotFrames < frames) {
            // the end in the middle of a block: the rest is silence and the next read ends it (a short read the resampler
            // would pad with the old data of its buffer)
            std::fill(out + 2 * gotFrames, out + 2 * frames, 0.f);
            mEnded = true;
        }
        return frames * 2 * sizeof(float);
    }

private:
    _<ISoundInputStream> mSource;
    AAudioFormat mFormat;
    Ears mEars;
    bool mEnded = false;
    std::vector<char> mRaw;
    std::vector<float> mSamples;
};

/// Tracks that are one piece of music in different arrangements: same tempo, same length, rendered together by
/// tools/music. Keep in sync with docs/AUDIO.md.
const std::vector<std::vector<AString>> SYNC_GROUPS = {
    { "tender", "tender_fire" },
};

const std::vector<AString>* groupOf(const AString& id) {
    for (const auto& g : SYNC_GROUPS) {
        if (std::find(g.begin(), g.end(), id) != g.end()) return &g;
    }
    return nullptr;
}
}   // namespace

Ears ears(float pan) noexcept {
    // the far ear keeps a fifth of the power at the very side: hard-panned to silence sounds like a broken headphone
    constexpr float SPREAD = 0.8f;
    const float p = std::isfinite(pan) ? std::clamp(pan, -1.f, 1.f) * SPREAD : 0.f;
    return { .left = std::sqrt(1 - p), .right = std::sqrt(1 + p) };
}

_<IAudioPlayer> Audio::open(const char* dir, const AString& id, bool loop, AOptional<Placed> where) {
    const AString path = "{}/{}.ogg"_format(dir, id);
    if (!res::exists(path)) {
        ALogger::warn("Audio") << "missing " << path;
        return nullptr;
    }
    try {
        _<ISoundInputStream> stream = _new<StutterStream>(res::url(path), loop, mStutter);
        if (where) stream = _new<PlacedStream>(std::move(stream), *where);
        return IAudioPlayer::fromStream(std::move(stream));
    } catch (const AException& e) {
        ALogger::err("Audio") << "can't open " << path << ": " << e;
        return nullptr;
    }
}

namespace {
template <typename T>
T little(std::span<const std::byte> at) {
    T v = 0;
    for (size_t i = 0; i < sizeof(T); ++i) v |= T(std::to_integer<uint8_t>(at[i])) << (8 * i);
    return v;
}

bool startsWith(std::span<const std::byte> at, std::string_view magic) {
    return at.size() >= magic.size() &&
           std::equal(magic.begin(), magic.end(), at.begin(), [](char c, std::byte b) { return std::byte(c) == b; });
}
}   // namespace

AOptional<std::chrono::milliseconds> oggLength(std::span<const std::byte> file) {
    // the identification header is the first packet: "\x01vorbis", version (4), channels (1), sample rate (4)
    constexpr std::string_view VORBIS = "\x01vorbis";
    const auto header = std::ranges::search(file, std::span(reinterpret_cast<const std::byte*>(VORBIS.data()), VORBIS.size()));
    if (header.empty() || size_t(file.end() - header.begin()) < VORBIS.size() + 9) return std::nullopt;
    const auto rate = little<uint32_t>(file.subspan(size_t(header.begin() - file.begin()) + VORBIS.size() + 5));
    if (rate == 0) return std::nullopt;
    // the last page: "OggS", version (1), type (1), then the granule position (8), the sample its packets end on
    constexpr size_t PAGE_HEADER = 27;
    for (size_t at = file.size() < PAGE_HEADER ? 0 : file.size() - PAGE_HEADER + 1; at-- > 0;) {
        if (!startsWith(file.subspan(at), "OggS")) continue;
        const auto samples = little<uint64_t>(file.subspan(at + 6));
        return std::chrono::milliseconds(samples * 1000 / rate);
    }
    return std::nullopt;
}

AOptional<std::chrono::milliseconds> musicLength(AStringView id) {
    const AString path = "music/{}.ogg"_format(id);
    if (!res::exists(path)) return std::nullopt;
    try {
        const auto bytes = res::read(path);
        return oggLength(std::as_bytes(std::span(bytes.data(), bytes.size())));
    } catch (const AException& e) {
        ALogger::err("Audio") << "can't read " << path << ": " << e;
        return std::nullopt;
    }
}

std::vector<float> musicFadeStep(std::span<const TrackLevel> tracks, float step) {
    std::vector<float> out;
    out.reserve(tracks.size());
    for (const auto& t : tracks) {
        if (t.volume > t.target) {
            out.push_back(glm::max(t.target, t.volume - step));
            continue;
        }
        // still heard: another track on its way out, not the same melody
        const bool waits = std::any_of(tracks.begin(), tracks.end(), [&](const TrackLevel& o) {
            return &o != &t && o.target < o.volume && !Audio::sameGroup(o.id, t.id);
        });
        out.push_back(waits ? t.volume : glm::min(t.target, t.volume + step));
    }
    return out;
}

bool Audio::sameGroup(const AString& a, const AString& b) {
    if (a == b) return !a.empty();
    auto* g = groupOf(a);
    return g && g == groupOf(b);
}

Audio::Audio() {
    mFadeTimer = _new<ATimer>(40ms);
    connect(mFadeTimer->fired, this, [this] { tick(); });
}

void Audio::music(const AString& id, AVector<StemLevel> layers) {
    resume();   // the menu left for wherever plays this
    AString next = id == "stop" ? AString {} : id;
    const auto grid = musicGrid(next);
    auto restoreLayers = [&] {
        // A replay can land earlier in the very same loop. Restore the authored levels without seeking.
        if (grid) {
            for (const auto& stem : grid->muted) {
                if (std::ranges::find(layers, stem, &StemLevel::stem) == layers.end()) layer(stem, 0.f);
            }
        }
        for (const auto& level : layers) layer(level.stem, level.level);
    };
    if (next == mMusicId) {
        restoreLayers();
        return;
    }
    if (grid && grid->quantized && (!grid->stems.empty() || scoreOn())) {
        // layered: only the score mixes its stems (a save loaded in the middle of the talk, a dump); after scored music
        // a piece with a grid comes in on its beat, never cut in anywhere (the boss after the boss)
        cue(next, { .on = Quantize::BEAT, .layers = std::move(layers) });
        return;
    }
    mMusicId = next;
    if (mDisabled) return;
    bring(next);
    restoreLayers();
    // fade fraction; the volume is target * mMusicVolume
    for (auto& t : mTracks) t.target = t.id == next ? 1.f : 0.f;
    mFadeTimer->start();
}

void Audio::bring(const AString& id) {
    if (id.empty() || std::any_of(mTracks.begin(), mTracks.end(), [&](const Track& t) { return t.id == id; })) return;
    if (std::any_of(mParked.begin(), mParked.end(), [&](const Track& t) { return t.id == id; })) {
        // back to a track heard a moment ago: go on from where it was paused, not from the beginning
        for (auto it = mParked.begin(); it != mParked.end();) {
            if (!sameGroup(it->id, id)) {
                ++it;
                continue;
            }
            mTracks.push_back(std::move(*it));
            mTracks.back().player->play();
            it = mParked.erase(it);
        }
        return;
    }
    // a group starts all at once, so its members stay in step
    const std::vector<AString> ids = [&] {
        if (auto* g = groupOf(id)) return *g;
        return std::vector<AString> { id };
    }();
    for (const auto& member : ids) {
        if (const auto grid = musicGrid(member); grid && !grid->quantized && !grid->stems.empty()) {
            auto score = _new<ScoreStream>();
            score->cue(member, {});
            auto player = IAudioPlayer::fromStream(_new<StutterStream>(score, mStutter));
            player->setVolume(0);
            player->play();
            mTracks.push_back({ .id = member, .player = std::move(player), .score = std::move(score) });
            continue;
        }
        if (auto p = open("music", member, true)) {
            p->setVolume(0);
            p->play();
            mTracks.push_back({ .id = member, .player = std::move(p) });
        }
    }
}

void Audio::pause(MenuSound how) {
    if (mPaused) return;
    mPaused = true;
    if (const auto* duck = std::get_if<PauseDuck>(&how)) {
        mDuckTarget = glm::clamp(duck->level, 0.f, 1.f);
        ALogger::info("Audio") << "pause: " << mMusicId << " quieter";
        mFadeTimer->start();
        return;
    }
    mBed = std::get<PauseBed>(how).id;
    ALogger::info("Audio") << "pause: " << mMusicId << " waits, " << mBed << " plays";
    if (mDisabled) return;
    for (auto& t : mTracks) {
        t.held = true;
        t.target = 0;
    }
    bring(mBed);   // a bed heard in the last pause goes on from there: a long loop, not its head every time
    for (auto& t : mTracks) {
        if (t.id == mBed) t.target = 1;
    }
    mFadeTimer->start();
}

void Audio::resume() {
    if (!std::exchange(mPaused, false)) return;
    ALogger::info("Audio") << "resume: " << mMusicId;
    mDuckTarget = 1;
    for (auto& t : mTracks) {
        if (t.id == mBed && !t.held) t.target = 0;   // parked when silent, like any music that faded out
        if (!std::exchange(t.held, false)) continue;
        t.target = t.id == mMusicId ? 1.f : 0.f;
        t.player->play();
    }
    mBed.clear();
    mFadeTimer->start();
}

namespace {
/// `frames` of the score as time.
Audio::Clock::duration seconds(uint64_t frames) {
    return std::chrono::duration_cast<Audio::Clock::duration>(std::chrono::duration<double>(double(frames) / ScoreStream::RATE));
}
}   // namespace

bool Audio::scoreOn() const {
    return mScorePlayer && std::any_of(mTracks.begin(), mTracks.end(), [&](const Track& t) { return t.player == mScorePlayer && t.target > 0; });
}

Audio::Clock::time_point Audio::cue(const AString& id, MusicCue how) {
    resume();
    if (mDisabled) {
        mMusicId = id;
        return Clock::now();
    }
    if (scoreOn() && id == mMusicId && mScore->current() == id && !id.empty()) {
        // already cued by the story's music() (the clicker cues it again with its card): the same switch
        const auto beat = nextBeat(Quantize::NOW);
        if (mScore->pending()) return Clock::now() + seconds(*mScore->pending() - mScore->frame()) + HEARD_AFTER;
        return beat.heard;
    }
    mMusicId = id;
    if (scoreOn()) {
        // on the beat of what plays: the stream switches on that very frame
        const auto frames = mScore->cue(id, how);
        for (auto& t : mTracks) {
            if (t.player == mScorePlayer) t.id = id;
        }
        return Clock::now() + seconds(frames) + HEARD_AFTER;
    }
    // not scored: off at once, the piece from its beginning at once
    for (const auto& t : mTracks) t.player->stop();
    mTracks.clear();
    std::erase_if(mParked, [&](const Track& t) {
        if (t.id != id) return false;
        t.player->stop();   // it starts over, not from where it was
        return true;
    });
    mScore = _new<ScoreStream>();
    mScore->cue(id, how);
    mScorePlayer = IAudioPlayer::fromStream(mScore);
    mScorePlayer->play();
    mTracks.push_back({ .id = id, .player = mScorePlayer, .volume = 1, .target = 1 });
    tick();   // its volume now, not on the next fade tick
    return Clock::now() + HEARD_AFTER;
}

void Audio::layer(const AString& stem, float level, std::chrono::milliseconds fade, AOptional<Beat> at) {
    if (const auto track = std::ranges::find(mTracks, mMusicId, &Track::id); track != mTracks.end() && track->score) {
        track->score->layer(stem, level, fade, at ? at->frame : 0);
        return;
    }
    if (mScore) mScore->layer(stem, level, fade, at ? at->frame : 0);
}

Audio::Beat Audio::nextBeat(Quantize on, Clock::duration lead) {
    if (mDisabled || !scoreOn()) return { .heard = Clock::now() + lead };
    const auto leadFrames = uint64_t(std::chrono::duration<double>(lead).count() * ScoreStream::RATE);
    const auto now = mScore->frame();
    const auto at = mScore->gridAt(on, leadFrames);
    return { .frame = at, .heard = Clock::now() + seconds(at - now) + HEARD_AFTER };
}

void Audio::forgetParked() {
    for (const auto& t : mParked) t.player->stop();
    mParked.clear();
}

void Audio::sound(const AString& id) { play(id, std::nullopt); }

void Audio::sound(const AString& id, Placed where) { play(id, where); }

void Audio::play(const AString& id, AOptional<Placed> where) {
    if (mMuted || mDisabled) return;
    std::erase_if(mSounds, [](const auto& s) { return s->playbackStatus() != IAudioPlayer::PlaybackStatus::PLAYING; });
    if (auto p = open("sound", id, false, where)) {
        p->setVolume(aui::audio::VolumeLevel(unsigned(mSoundVolume * mVeil * 256.f)));
        p->play();
        mSounds.push_back(std::move(p));
    }
}

void Audio::soundLoop(const AString& intro, const AString& loop) {
    if (mLoopIntro) mLoopIntro->stop();
    if (mLoop) mLoop->stop();
    mLoopIntro = nullptr;
    mLoop = nullptr;
    mLoopStarted = false;
    if (loop.empty() || mDisabled) return;
    const auto volume = aui::audio::VolumeLevel(unsigned((mMuted ? 0.f : mSoundVolume * mVeil) * 256.f));
    mLoop = open("sound", loop, true);
    if (mLoop) mLoop->setVolume(volume);
    if (!intro.empty()) mLoopIntro = open("sound", intro);
    if (mLoopIntro) {
        mLoopIntro->setVolume(volume);
        mLoopIntro->play();
    } else if (mLoop) {
        mLoop->play();
        mLoopStarted = true;
    }
    mFadeTimer->start();
}

void Audio::stream(_<ISoundInputStream> source) {
    if (auto old = std::exchange(mStream, nullptr)) old->stop();
    if (!source || mDisabled) return;
    mStream = IAudioPlayer::fromStream(std::move(source));
    mStream->setVolume(aui::audio::VolumeLevel(unsigned((mMuted ? 0.f : mSoundVolume * mVeil) * 256.f)));
    mStream->play();
}

void Audio::veil(float level, std::chrono::milliseconds length) {
    mVeilTarget = glm::clamp(level, 0.f, 1.f);
    const float ticks = std::max(1.f, float(length.count()) / 40.f);   // the fade timer ticks every 40 ms
    mVeilStep = std::max(1e-3f, std::abs(mVeilTarget - mVeil) / ticks);
    mFadeTimer->start();
}

void Audio::hush() {
    resume();
    // the playing id is forgotten too: the next scene asking for the same music starts it from silence, fading in
    for (auto& t : mTracks) t.volume = t.target = 0;
    mMusicId = {};
    for (const auto& s : mSounds) s->stop();
    mSounds.clear();
    tick();
}

void Audio::setMuted(bool muted) {
    mMuted = muted;
    tick();
}

void Audio::setVolumes(float music, float sound) {
    mMusicVolume = glm::clamp(music, 0.f, 1.f);
    mSoundVolume = glm::clamp(sound, 0.f, 1.f);
    tick();
}

void Audio::tick() {
    if (mVeil < mVeilTarget) mVeil = glm::min(mVeilTarget, mVeil + mVeilStep);
    else if (mVeil > mVeilTarget) mVeil = glm::max(mVeilTarget, mVeil - mVeilStep);
    const bool veiling = mVeil != mVeilTarget;
    if (mDuck < mDuckTarget) mDuck = glm::min(mDuckTarget, mDuck + FADE_STEP);
    else if (mDuck > mDuckTarget) mDuck = glm::max(mDuckTarget, mDuck - FADE_STEP);
    const auto soundVolume = aui::audio::VolumeLevel(unsigned((mMuted ? 0.f : mSoundVolume * mVeil) * 256.f));
    for (const auto& s : mSounds) s->setVolume(soundVolume);
    if (mLoopIntro) mLoopIntro->setVolume(soundVolume);
    if (mLoop) mLoop->setVolume(soundVolume);
    if (mStream) mStream->setVolume(soundVolume);
    bool introPlaying = mLoopIntro && mLoopIntro->playbackStatus() == IAudioPlayer::PlaybackStatus::PLAYING;
    if (mLoop && !mLoopStarted && !introPlaying) {
        mLoop->play();
        mLoopStarted = true;
    }
    bool moving = veiling || mDuck != mDuckTarget;
    {
        std::vector<TrackLevel> levels;
        levels.reserve(mTracks.size());
        for (const auto& t : mTracks) levels.push_back({ .id = t.id, .volume = t.volume, .target = t.target });
        const auto next = musicFadeStep(levels, FADE_STEP);
        for (size_t i = 0; i < mTracks.size(); ++i) {
            auto& t = mTracks[i];
            t.volume = next[i];
            if (t.volume != t.target) moving = true;
            t.player->setVolume(aui::audio::VolumeLevel(unsigned((mMuted ? 0.f : t.volume * mMusicVolume * mVeil * mDuck) * 256.f)));
            // under the game menu: silent now, so it stops right here and goes on from here (resume)
            if (t.held && t.volume == 0 && t.player->playbackStatus() == IAudioPlayer::PlaybackStatus::PLAYING) t.player->pause();
        }
    }
    // Faded out: park on pause, so that going back to it continues the melody. Silent members of the playing group
    // keep running (they must stay in step with it), and a group is parked only as a whole, in one tick, so that its
    // members stay in step when they resume.
    auto silent = [this](const Track& t) { return !t.held && t.target == 0 && t.volume == 0 && !sameGroup(t.id, mMusicId); };
    auto done = [&](const Track& t) {
        return silent(t) && std::all_of(mTracks.begin(), mTracks.end(),
                                        [&](const Track& o) { return !sameGroup(o.id, t.id) || silent(o); });
    };
    const auto now = std::chrono::steady_clock::now();
    for (auto it = mTracks.begin(); it != mTracks.end();) {
        if (done(*it)) {
            it->player->pause();
            it->parkedAt = now;
            mParked.push_back(std::move(*it));
            it = mTracks.erase(it);
        } else {
            ++it;
        }
    }
    // forget the oldest ones, a whole group at once (a half of a group would resume out of step)
    while (!mParked.empty() && (mParked.size() > MAX_PARKED || now - mParked.front().parkedAt >= PARK_FOR)) {
        const AString oldest = mParked.front().id;
        std::erase_if(mParked, [&](const Track& t) {
            if (!sameGroup(t.id, oldest)) return false;
            t.player->stop();
            return true;
        });
    }
    if (!moving && (!mLoop || mLoopStarted)) mFadeTimer->stop();
}

}   // namespace kn
// Kuni was here 😸
