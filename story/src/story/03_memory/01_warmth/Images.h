#pragma once

#include <kn/Story.h>

/// The pictures of `03_memory/01_warmth`: data/img/03_memory/01_warmth/, prompts and layout hints: docs/art/03_memory/01_warmth.md.
namespace story::img::warmth {

KN_IMAGE_DIR("03_memory/01_warmth");

KN_IMAGE(empty_uniform);   // the corridor mirror by the study door: the uniform floats with nobody in it
// 🌙 «тепло» (03_memory/01_warmth/Warmth.cpp): edits of bedroom_dark
KN_IMAGE(warmth_haze);      // heat shimmer in the empty middle of the room, cold mist from the window
KN_IMAGE(warmth_shame);     // blush lines and a sweat drop floating in the empty air: her shame, no body
KN_IMAGE(warmth_slipped);  // he pushed the blanket down in his sleep
KN_IMAGE(warmth_sweat);    // the same manga sweat drop as hers in warmth_shame, on his temple: symmetry
KN_IMAGE(warmth_blanket);   // the blanket edge lifted by invisible fingers over his shoulder
KN_IMAGE(cat_sees_close);   // close-up (ArtDensityTest)
KN_IMAGE(white_wall);         // inside: smooth white wall with the chalk sun, no handle
KN_IMAGE(fence_repeat);       // she sits at the wall hugging her knees (ch1 fence pose, white)
KN_IMAGE(diary);              // her diary open on her knees (text drawn by the engine)
KN_IMAGE(diary_night);        // the same at night (Edge, «Тепло»)
KN_IMAGE(door_stack_rain);    // inv3/door_stack without the moonlit square: the rainy night of «Тепло»
KN_IMAGE(door_stack_rain_close);   // close-up (ArtDensityTest)

}   // namespace story::img::warmth
