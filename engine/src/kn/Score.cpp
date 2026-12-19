#include "Score.h"

#include "Resources.h"

#include <AUI/Json/AJson.h>
#include <AUI/Logging/ALogger.h>

#include <algorithm>

namespace kn {

namespace {
constexpr auto LOG_TAG = "Score";
constexpr size_t BLOCK = 1024;   // frames mixed at once, at most
}   // namespace

AOptional<MusicGrid> musicGrid(AStringView id) {
    if (id.empty()) return std::nullopt;
    const AString path = "music/{}.json"_format(id);
    if (!res::exists(path)) return std::nullopt;
    try {
        const auto json = AJson::fromBuffer(res::read(path));
        MusicGrid grid {
            .bpm = float(json["bpm"].asNumber()),
            .beat = json.contains("beat") ? float(json["beat"].asNumber()) : 0.f,
            .bar = json.contains("bar") ? unsigned(json["bar"].asNumber()) : 4u,
            .loop = json.contains("loop") && json["loop"].asBool(),
            .end = json.contains("end") && json["end"].asBool(),
            .quantized = !json.contains("quantized") || json["quantized"].asBool(),
        };
        if (json.contains("stems")) {
            for (const auto& s : json["stems"].asArray()) grid.stems << s.asString();
        }
        if (json.contains("muted")) {
            for (const auto& s : json["muted"].asArray()) grid.muted << s.asString();
        }
        return grid;
    } catch (const AException& e) {
        ALogger::err(LOG_TAG) << "can't read " << path << ": " << e;
        return std::nullopt;
    }
}

ScoreStream::ScoreStream() = default;

AAudioFormat ScoreStream::info() {
    return { .channelCount = AChannelFormat::STEREO, .sampleRate = RATE, .sampleFormat = ASampleFormat::I16 };
}

AString ScoreStream::piecePath(AStringView id, AStringView stem) {
    if (stem.empty()) return "music/{}.ogg"_format(id);
    return "music/{}.{}.ogg"_format(id, stem);
}

ScoreStream::Piece ScoreStream::open(const AString& id, const AOptional<MusicGrid>& grid, bool loop, AStringView suffix) {
    Piece piece { .id = id, .grid = grid, .loop = loop };
    AVector<AString> stems;
    if (!suffix.empty()) stems << AString(suffix);
    else if (grid && !grid->stems.empty()) stems = grid->stems;
    else stems << AString {};
    for (const auto& stem : stems) {
        const AString path = piecePath(id, stem);
        if (!res::exists(path)) {
            ALogger::warn(LOG_TAG) << "missing " << path;
            continue;
        }
        try {
            auto source = ISoundInputStream::fromUrl(res::url(path));
            const auto format = source->info();
            if (format.sampleRate != RATE || format.sampleFormat != ASampleFormat::I16) {
                ALogger::err(LOG_TAG) << path << ": not 44.1 kHz 16-bit, skipped";
                continue;
            }
            const float gain = grid && suffix.empty() && grid->muted.contains(stem) ? 0.f : 1.f;
            piece.voices << Voice { .stem = stem, .path = path, .source = std::move(source),
                                    .channels = uint8_t(format.channelCount), .gain = gain, .target = gain };
        } catch (const AException& e) {
            ALogger::err(LOG_TAG) << "can't open " << path << ": " << e;
        }
    }
    return piece;
}

uint64_t ScoreStream::cue(const AString& id, const MusicCue& how) {
    const auto grid = musicGrid(id);
    // opened here, on the main thread: the audio thread only reads
    Piece next = id.empty() ? Piece {} : open(id, grid, grid && grid->loop);
    for (const auto& l : how.layers) {
        for (auto& v : next.voices) {
            if (v.stem == l.stem) v.gain = v.target = std::clamp(l.level, 0.f, 1.f);
        }
    }
    std::unique_lock lock(mMutex);
    AOptional<Piece> hit;
    uint64_t at = mFrame;
    if (!mPieces.empty()) {
        const auto& on = mPieces.back();
        if (on.grid) at = mFrame + (gridFrame(*on.grid, on.frame, RATE, how.on) - on.frame);
        if (how.endHit && on.grid && on.grid->end) {
            const AString onId = on.id;
            const auto onGrid = on.grid;
            lock.unlock();
            hit = open(onId, onGrid, false, "end");
            lock.lock();
        }
    }
    mPending = Pending { .at = at, .next = std::move(next), .hit = std::move(hit) };
    return at - mFrame;
}

void ScoreStream::layer(const AString& stem, float level, std::chrono::milliseconds fade, uint64_t at) {
    std::unique_lock lock(mMutex);
    LayerChange change { .at = at, .stem = stem, .level = std::clamp(level, 0.f, 1.f),
                         .frames = std::max(1.f, float(RATE) * float(fade.count()) / 1000.f) };
    if (at > mFrame) {
        mLayers << std::move(change);
        return;
    }
    apply(change);
}

void ScoreStream::apply(const LayerChange& change) {
    // the piece about to come in counts as the one on: its layers can be set before its first frame
    if (!mPending && mPieces.empty()) return;
    auto& piece = mPending ? mPending->next : mPieces.back();
    for (auto& v : piece.voices) {
        if (v.stem != change.stem) continue;
        v.target = change.level;
        v.step = std::abs(v.target - v.gain) / change.frames;
    }
}

uint64_t ScoreStream::gridAt(Quantize on, uint64_t lead) {
    std::unique_lock lock(mMutex);
    const uint64_t from = mFrame + lead;
    if (mPending) {
        // what is coming: its grid starts at its switch
        const auto& p = mPending->next;
        if (from <= mPending->at || !p.grid) return std::max(from, mPending->at);
        return mPending->at + gridFrame(*p.grid, from - mPending->at, RATE, on);
    }
    if (mPieces.empty() || !mPieces.back().grid) return from;
    const auto& p = mPieces.back();
    const uint64_t start = mFrame - p.frame;   // the stream's frame of its first one
    return start + gridFrame(*p.grid, from - start, RATE, on);
}

AOptional<uint64_t> ScoreStream::pending() {
    std::unique_lock lock(mMutex);
    if (!mPending) return std::nullopt;
    return mPending->at;
}

uint64_t ScoreStream::frame() {
    std::unique_lock lock(mMutex);
    return mFrame;
}

AString ScoreStream::current() {
    std::unique_lock lock(mMutex);
    if (mPending) return mPending->next.id;
    return mPieces.empty() ? AString {} : mPieces.back().id;
}

void ScoreStream::apply(Pending pending) {
    const float fall = 1.f / (float(RATE) * float(RELEASE.count()) / 1000.f);
    for (auto& p : mPieces) {
        if (p.fall == 0 && !p.ringsOut) p.fall = fall;   // cut on the beat, a short release so it does not click
    }
    if (pending.hit) {
        pending.hit->ringsOut = true;   // an end hit is never cut: it rings out under whatever comes next
        mPieces << std::move(*pending.hit);
    }
    if (!pending.next.id.empty()) mPieces << std::move(pending.next);
    else mPieces << Piece {};   // silence on: nothing to cue on top of, no grid
}

void ScoreStream::readVoice(Voice& voice, bool loop, size_t frames) {
    const size_t want = frames * voice.channels;
    mRead.resize(want);
    size_t got = 0;   // samples
    while (got < want && !voice.done) {
        const size_t r = voice.source->read(reinterpret_cast<char*>(mRead.data() + got), (want - got) * sizeof(int16_t));
        got += r / sizeof(int16_t);
        if (r > 0) continue;
        if (!loop) {
            voice.done = true;
            break;
        }
        // the next round: the stems are one length, so all of them start over on the same frame
        voice.source = ISoundInputStream::fromUrl(res::url(voice.path));
    }
    std::fill(mRead.begin() + long(got), mRead.end(), int16_t(0));
}

void ScoreStream::mixPiece(Piece& piece, std::span<float> out) {
    const size_t frames = out.size() / 2;
    for (auto& v : piece.voices) {
        if (v.done) continue;
        readVoice(v, piece.loop, frames);
        float level = piece.level;
        float gain = v.gain;
        for (size_t f = 0; f < frames; ++f) {
            const float k = gain * level / 32768.f;
            const int16_t l = mRead[f * v.channels];
            const int16_t r = v.channels > 1 ? mRead[f * v.channels + 1] : l;
            out[f * 2] += float(l) * k;
            out[f * 2 + 1] += float(r) * k;
            if (gain < v.target) gain = std::min(v.target, gain + v.step);
            else if (gain > v.target) gain = std::max(v.target, gain - v.step);
            if (piece.fall > 0) level = std::max(0.f, level - piece.fall);
        }
        v.gain = gain;
    }
    if (piece.fall > 0) piece.level = std::max(0.f, piece.level - piece.fall * float(frames));
    piece.frame += frames;
}

void ScoreStream::mix(size_t frames) {
    mMix.assign(frames * 2, 0.f);
    for (auto& p : mPieces) mixPiece(p, mMix);
    // a cut one is gone at silence, a one-shot at its end; the one on stays (silence after it, the grid goes on)
    const auto gone = [](const Piece& p) {
        return p.level <= 0 || std::all_of(p.voices.begin(), p.voices.end(), [](const Voice& v) { return v.done; });
    };
    for (size_t i = 0; i + 1 < mPieces.size();) {
        if (gone(mPieces[i])) mPieces.erase(mPieces.begin() + long(i));
        else ++i;
    }
    mFrame += frames;
}

AOptional<uint64_t> ScoreStream::nextEvent() const {
    AOptional<uint64_t> next;
    if (mPending) next = mPending->at;
    for (const auto& l : mLayers) next = next ? std::min(*next, l.at) : l.at;
    return next;
}

size_t ScoreStream::read(char* dst, size_t size) {
    const size_t frames = size / (2 * sizeof(int16_t));
    std::unique_lock lock(mMutex);
    std::span<int16_t> out(reinterpret_cast<int16_t*>(dst), frames * 2);
    size_t done = 0;
    while (done < frames) {
        if (mPending && mPending->at <= mFrame) apply(*std::exchange(mPending, {}));
        for (size_t i = 0; i < mLayers.size();) {
            if (mLayers[i].at > mFrame) {
                ++i;
                continue;
            }
            apply(mLayers[i]);
            mLayers.erase(mLayers.begin() + long(i));
        }
        size_t n = std::min(frames - done, BLOCK);
        if (const auto next = nextEvent()) n = std::min<size_t>(n, *next - mFrame);   // up to it, to the frame
        mix(n);
        for (size_t i = 0; i < n * 2; ++i) out[done * 2 + i] = int16_t(std::clamp(mMix[i], -1.f, 1.f) * 32767.f);
        done += n;
    }
    return frames * 2 * sizeof(int16_t);
}

}   // namespace kn
