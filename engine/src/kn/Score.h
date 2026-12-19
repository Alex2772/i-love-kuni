#pragma once

/// Scored music (docs/AUDIO.md «Слои»): music the engine switches on a beat and mixes from stems itself, sample by
/// sample, in one stream. kn::Audio plays it as one of its music tracks (Audio::cue, Audio::layer).
///
/// A piece is data/music/<id>.ogg, or its stems data/music/<id>.<stem>.ogg (one length, played in step), with its beat
/// grid in data/music/<id>.json, written by tools/music/render.py: `{"bpm", "beat", "bar", "stems", "loop", "end"}`.
/// An empty stem name uses <id>.ogg. `muted` lists stems that start silent.
/// `end`: data/music/<id>.end.ogg is the hit that ends it on a beat (MusicCue::endHit).

#include <AUI/Audio/ISoundInputStream.h>
#include <AUI/Common/AOptional.h>
#include <AUI/Common/AString.h>
#include <AUI/Common/AVector.h>

#include "MusicCue.h"

#include <chrono>
#include <cmath>
#include <cstdint>
#include <functional>
#include <mutex>
#include <span>

namespace kn {

/// The beat grid of a piece and what it is made of (data/music/<id>.json).
struct MusicGrid {
    float bpm = 0;
    float beat = 0;      // the first beat, seconds into the piece
    unsigned bar = 4;    // beats in a bar
    AVector<AString> stems;   // empty: the piece is the one file <id>.ogg
    AVector<AString> muted;
    bool loop = false;
    bool end = false;    // there is <id>.end.ogg
    bool quantized = true;   // false: the loop uses the ordinary music fades and parking
};

/// The grid of data/music/<id>.json; nothing if there is no such file (the music has no grid: it switches at once).
[[nodiscard]] AOptional<MusicGrid> musicGrid(AStringView id);

/// The first frame of the piece at or after `frame` that is on its grid (`on`), at `rate` frames a second: `frame` itself
/// for NOW, the first beat while the piece has not reached it.
[[nodiscard]] constexpr uint64_t gridFrame(const MusicGrid& grid, uint64_t frame, uint32_t rate, Quantize on) {
    if (on == Quantize::NOW || grid.bpm <= 0) return frame;
    const double beat = double(rate) * 60.0 / double(grid.bpm);
    const double step = on == Quantize::BAR ? beat * double(grid.bar) : beat;
    const double first = double(grid.beat) * double(rate);
    if (double(frame) <= first) return uint64_t(first + 0.5);
    const double k = (double(frame) - first) / step;
    auto whole = uint64_t(k);
    if (double(whole) < k - 1e-9) ++whole;   // ceil, constexpr
    return uint64_t(first + double(whole) * step + 0.5);
}

/// How the piece cued now comes in.
struct MusicCue {
    Quantize on = Quantize::NOW;   // on the grid of the piece playing now
    bool endHit = false;           // the piece it cuts ends with its end hit (MusicGrid::end) instead of a short release
    AVector<StemLevel> layers;     // the stems that start at another level than full
};

/// The stream of scored music: the pieces playing (the one on, the one ending, an end hit) mixed into 16-bit stereo, and
/// the next switch waiting for its frame. Read on the audio thread; the rest is called on the main one. While it is the
/// music it never ends: after a piece that is not a loop it gives silence.
class ScoreStream : public ISoundInputStream {
public:
    static constexpr uint32_t RATE = 44100;   // tools/music renders everything at 44.1 kHz stereo
    static constexpr auto RELEASE = std::chrono::milliseconds(40);   // the cut piece fades this long from the switch

    ScoreStream();

    AAudioFormat info() override;
    size_t read(char* dst, size_t size) override;

    /// `id` comes in with `how` (opened now, on this thread); empty: silence. Returns the frames from what has been read
    /// so far to the switch (0: it starts with the next read).
    uint64_t cue(const AString& id, const MusicCue& how);
    /// A stem of the piece on goes to `level` over `fade`, from the stream's frame `at` (at once if it has been read).
    void layer(const AString& stem, float level, std::chrono::milliseconds fade, uint64_t at = 0);
    /// The stream's frame of the first grid point `on` of the piece on (or about to be) at least `lead` frames after what
    /// has been read so far; with no grid, that frame itself.
    [[nodiscard]] uint64_t gridAt(Quantize on, uint64_t lead = 0);
    /// The stream's frame of the switch waiting, if any.
    [[nodiscard]] AOptional<uint64_t> pending();
    /// Frames given out so far.
    [[nodiscard]] uint64_t frame();
    /// The piece on now (or about to be): empty for silence.
    [[nodiscard]] AString current();

private:
    struct Voice {
        AString stem;
        AString path;   // in data/
        _<ISoundInputStream> source;
        uint8_t channels = 2;
        float gain = 1;
        float target = 1;
        float step = 0;   // per frame, toward target
        bool done = false;
    };
    struct Piece {
        AString id;
        AOptional<MusicGrid> grid;
        AVector<Voice> voices;
        bool loop = false;
        uint64_t frame = 0;   // frames of it played
        float level = 1;
        float fall = 0;       // per frame: it is being cut
        bool ringsOut = false;   // an end hit: plays to its end whatever is cued after it
    };
    struct Pending {
        uint64_t at = 0;   // the stream's frame
        Piece next;
        AOptional<Piece> hit;
    };
    struct LayerChange {
        uint64_t at = 0;   // the stream's frame
        AString stem;
        float level = 1;
        float frames = 1;   // of the fade
    };

    std::mutex mMutex;
    uint64_t mFrame = 0;   // frames given out
    AVector<Piece> mPieces;   // the last one is on; the ones before it are ending
    AOptional<Pending> mPending;
    AVector<LayerChange> mLayers;   // waiting for their frame
    AVector<float> mMix;
    AVector<int16_t> mRead;

    [[nodiscard]] static Piece open(const AString& id, const AOptional<MusicGrid>& grid, bool loop, AStringView suffix = {});
    [[nodiscard]] static AString piecePath(AStringView id, AStringView stem);
    void mix(size_t frames);
    void mixPiece(Piece& piece, std::span<float> out);
    void readVoice(Voice& voice, bool loop, size_t frames);
    void apply(Pending pending);
    void apply(const LayerChange& change);
    /// The next frame something waits for (a switch, a layer), if any.
    [[nodiscard]] AOptional<uint64_t> nextEvent() const;
};

}   // namespace kn
