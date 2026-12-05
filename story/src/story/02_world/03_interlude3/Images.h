#pragma once

#include <kn/Story.h>

/// The pictures of `02_world/03_interlude3`: data/img/02_world/03_interlude3/, prompts and layout hints: docs/art/02_world/03_interlude3.md.
namespace story::img::interlude3 {

KN_IMAGE_DIR("02_world/03_interlude3");

// А. the alarm (v3: no Oracle here any more, the study is locked)
KN_IMAGE(oracle);         // v2, not used since v3 (the Oracle scene moved into the loop, 03_memory/04_edge/EdgeLoop.cpp)
KN_IMAGE(oracle_close);   // v2, not used since v3
KN_IMAGE(kuni_phone);   // empty screen: her chat and diary are drawn by the engine
KN_IMAGE(kuni_phone_glass);   // its glass close: «отвечает только nowarm» between two pages of the wide shot
// Б.1–Б.2 the potion
KN_IMAGE(drawer);         // v2 (the vial in the Oracle's drawer), not used since v3: the vial is in her apron pocket
KN_IMAGE(empty_uniform_tremble);   // manpu: the same, the empty uniform trembles («бля.»)
KN_IMAGE(mirror_empty);   // the mirror with nothing in it: she is fully invisible
KN_IMAGE(floor_stack);    // the folded uniform at the study door (study_door without her), no choker yet
KN_IMAGE(choker_air);
KN_IMAGE(choker);
// Б.3–Б.4 his notes
KN_IMAGE(carpet_steps);
KN_IMAGE(bedroom_dark_cat);   // the same, the cat curled at the foot of the bed («Кот на кровати»)
KN_IMAGE(phone_air);   // empty screen: his notes are drawn by the engine
// Б.5 the centimetre
KN_IMAGE(he_wakes);
KN_IMAGE(cable_air);
KN_IMAGE(cable_hand);
KN_IMAGE(cable_caught);   // the cable fallen into his fist («Он падает ему в руку»)
KN_IMAGE(cat_sees);
KN_IMAGE(drop);
KN_IMAGE(two_hands);
// v3, NOT DRAWN YET (prompts: docs/art/inv3.md «Нужно нарисовать»); the scenes use stand-ins until the files exist
KN_IMAGE(vial);          // the vial in her palm at the apron pocket
KN_IMAGE(vial_empty);    // the same palm, the vial drunk and tipped, a drop at the rim («глоть», w13 c)
KN_IMAGE(study_door);    // the locked study, light under the door, her ear against it
KN_IMAGE(door_stack);    // the folded uniform on the floor by the study door, the choker on top
KN_IMAGE(burn);          // his palm on emptiness, fingers along an invisible form
KN_IMAGE(palm);          // he looks at the reddened palm in the dark
// Б.6
KN_IMAGE(silhouette_back);
KN_IMAGE(shirt);
KN_IMAGE(bedroom_dark_cat_close);   // close-up (ArtDensityTest)
KN_IMAGE(cable_hand_close);   // close-up (ArtDensityTest)
KN_IMAGE(phone_air_close);   // close-up (ArtDensityTest)

}   // namespace story::img::interlude3
