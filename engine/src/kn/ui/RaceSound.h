#pragma once

/// The sound of the race, made on the fly: every kart's engine where the camera hears it, her tyres, the air at a high
/// speed. The view writes the numbers once a frame (EngineVoice), the audio thread reads them (makeEngineStream).

#include <AUI/Audio/ISoundInputStream.h>
#include <AUI/Common/SharedPtrTypes.h>

#include <array>
#include <atomic>

namespace kn::ui {

/// One kart as the listener (the camera) hears it, written by the view every frame and read on the audio thread.
struct KartEar {
    std::atomic<float> rpm { 0 }, gas { 0 };
    std::atomic<float> gain { 0 };     // 0..1 by the distance
    std::atomic<float> pan { 0 };      // −1 left … 1 right of the camera
    std::atomic<float> behind { 0 };   // 0 in front … 1 right behind the camera: duller
    std::atomic<float> pitch { 1 };    // the Doppler shift: over 1 coming closer, under 1 going away
};

/// What the engine sound reads on the audio thread: every kart where it is heard ([0] the player's), how hard the
/// player's tyres slide.
struct EngineVoice {
    static constexpr size_t KARTS = 8;
    std::array<KartEar, KARTS> karts;
    std::atomic<float> volume { 0 }, slide { 0 };
    std::atomic<float> wind { 0 };   // RaceView::rush(): 0 under 140 km/h, 1 at the top speed in an air pocket
};


/// The stream of the race's sound for Audio::stream.
[[nodiscard]] _<ISoundInputStream> makeEngineStream(_<EngineVoice> voice);

}   // namespace kn::ui
