#pragma once

#include <kn/Story.h>

/// Interlude III «жаль» + «Невидимка». Files: data/img/inv3/, prompts and layout hints: docs/art/inv3.md.
/// Chaste camera: from the potion on, Kuni's body is never in the frame, only what can be seen (clothes, dents, the
/// cable, a drop of water); then the dark silhouette from behind and his shirt.
namespace story::img::inv3 {

// А. the alarm (v3: no Oracle here any more, the study is locked)
KN_IMAGE(inv3, oracle);         // v2, not used since v3 (the Oracle scene moved into the loop, 03_memory/04_edge/EdgeLoop.cpp)
KN_IMAGE(inv3, oracle_close);   // v2, not used since v3
KN_IMAGE(inv3, kuni_phone);   // empty screen: her chat and diary are drawn by the engine
KN_IMAGE(inv3, kuni_phone_glass);   // its glass close: «отвечает только nowarm» between two pages of the wide shot
// Б.1–Б.2 the potion
KN_IMAGE(inv3, drawer);         // v2 (the vial in the Oracle's drawer), not used since v3: the vial is in her apron pocket
KN_IMAGE(inv3, empty_uniform);   // the corridor mirror by the study door: the uniform floats with nobody in it
KN_IMAGE(inv3, empty_uniform_tremble);   // manpu: the same, the empty uniform trembles («бля.»)
KN_IMAGE(inv3, mirror_empty);   // the mirror with nothing in it: she is fully invisible
KN_IMAGE(inv3, floor_stack);    // the folded uniform at the study door (study_door without her), no choker yet
KN_IMAGE(inv3, choker_air);
KN_IMAGE(inv3, choker);
// Б.3–Б.4 his notes
KN_IMAGE(inv3, carpet_steps);
KN_IMAGE(inv3, bedroom_dark);
KN_IMAGE(inv3, bedroom_dark_cat);   // the same, the cat curled at the foot of the bed («Кот на кровати»)
KN_IMAGE(inv3, phone_air);   // empty screen: his notes are drawn by the engine
// Б.5 the centimetre
KN_IMAGE(inv3, he_wakes);
KN_IMAGE(inv3, cable_air);
KN_IMAGE(inv3, cable_hand);
KN_IMAGE(inv3, cable_caught);   // the cable fallen into his fist («Он падает ему в руку»)
KN_IMAGE(inv3, cat_sees);
KN_IMAGE(inv3, drop);
KN_IMAGE(inv3, two_hands);
// v3, NOT DRAWN YET (prompts: docs/art/inv3.md «Нужно нарисовать»); the scenes use stand-ins until the files exist
KN_IMAGE(inv3, vial);          // the vial in her palm at the apron pocket
KN_IMAGE(inv3, vial_empty);    // the same palm, the vial drunk and tipped, a drop at the rim («глоть», w13 c)
KN_IMAGE(inv3, study_door);    // the locked study, light under the door, her ear against it
KN_IMAGE(inv3, door_stack);    // the folded uniform on the floor by the study door, the choker on top
KN_IMAGE(inv3, door_stack_morning);   // door_stack in the grey morning: ch5 Morning finds the pile where she left it (author 2026-11-15)
KN_IMAGE(inv3, door_stack_morning_taken);   // the same pile after he took the choker
KN_IMAGE(inv3, burn);          // his palm on emptiness, fingers along an invisible form
KN_IMAGE(inv3, palm);          // he looks at the reddened palm in the dark
// 🌙 «тепло» (03_memory/01_warmth/Warmth.cpp): edits of bedroom_dark
KN_IMAGE(inv3, warmth_haze);      // heat shimmer in the empty middle of the room, cold mist from the window
KN_IMAGE(inv3, warmth_shame);     // blush lines and a sweat drop floating in the empty air: her shame, no body
KN_IMAGE(inv3, warmth_slipped);  // he pushed the blanket down in his sleep
KN_IMAGE(inv3, warmth_sweat);    // the same manga sweat drop as hers in warmth_shame, on his temple: symmetry
KN_IMAGE(inv3, warmth_blanket);   // the blanket edge lifted by invisible fingers over his shoulder
// Б.6
KN_IMAGE(inv3, silhouette_back);
KN_IMAGE(inv3, shirt);

KN_IMAGE(inv3, bedroom_dark_cat_close);   // close-up (ArtDensityTest)
KN_IMAGE(inv3, cable_hand_close);   // close-up (ArtDensityTest)
KN_IMAGE(inv3, cat_sees_close);   // close-up (ArtDensityTest)
KN_IMAGE(inv3, phone_air_close);   // close-up (ArtDensityTest)

}   // namespace story::img::inv3
