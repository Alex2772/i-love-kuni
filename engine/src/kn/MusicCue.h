#pragma once

/// The words of scored music shared by the story and the audio (kn::ScoreStream, kn::Audio::cue): light, no audio
/// includes, Story.h has them.

#include <AUI/Common/AString.h>

namespace kn {

/// Where a switch of the music lands: at once, on the next beat or on the next bar of what plays now.
enum class Quantize { NOW, BEAT, BAR };

/// The level of one stem of a layered piece (data/music/<id>.<stem>.ogg), 0..1.
struct StemLevel {
    AString stem;
    float level = 1;
};

}   // namespace kn
