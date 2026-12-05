#pragma once

#include <kn/Story.h>

/// The pictures of `01_meeting/01_rain`: data/img/01_meeting/01_rain/, prompts and layout hints: docs/art/01_meeting/01_rain.md.
namespace story::img::rain {

KN_IMAGE_DIR("01_meeting/01_rain");

KN_IMAGE(eat);
KN_IMAGE(phone_zero);   // empty screen, the engine draws it
KN_IMAGE(porch);
KN_IMAGE(porch_alert);
KN_IMAGE(fence);
KN_IMAGE(kuni_look);
KN_IMAGE(shirt_run);
KN_IMAGE(shirt_cover);
KN_IMAGE(shirt_on);
KN_IMAGE(hall_clock);
KN_IMAGE(stairs_slip);
KN_IMAGE(stairs_catch);
KN_IMAGE(stairs_catch_blush);
KN_IMAGE(stairs_catch_calm);   // 1.3: he does not blush, he is busy catching her
KN_IMAGE(tail);
KN_IMAGE(towel);
KN_IMAGE(lap);
KN_IMAGE(towel_lean);   // «Давай ты сядешь»: she leans on his knee, the towel on her shoulders
KN_IMAGE(purr);
KN_IMAGE(face_red);
KN_IMAGE(face_stoic);   // 1.4: he keeps a straight face (no blush)
KN_IMAGE(face_red_hearts);
KN_IMAGE(cat_paw);
KN_IMAGE(kuni_name);
KN_IMAGE(tea_choke);
KN_IMAGE(tea_stir);   // his tea before he asks her name: the player stirs it (kn::interact, gesture::Stir)
KN_IMAGE(tea_stir_n);   // the stir's frames: the spoon at 12, 3 and 9 o'clock (tea_stir is 6)
KN_IMAGE(tea_stir_e);
KN_IMAGE(tea_stir_w);
KN_IMAGE(tea_choke_sweat);
KN_IMAGE(armchair);
KN_IMAGE(hand_hover);
KN_IMAGE(sofa_sleep);
KN_IMAGE(morning_shirt);
KN_IMAGE(kitchen_maid);
KN_IMAGE(kitchen_maid_close);   // a close-up of it (ArtDensityTest)
KN_IMAGE(kitchen_maid_worry);
KN_IMAGE(kitchen_maid_plead);
KN_IMAGE(mirror_grey);
KN_IMAGE(hall_morning);
KN_IMAGE(clock_dial_papik);   // his face at the dial: «Утро. А на часах ночь» is his thought (w3a, item 4)
KN_IMAGE(clock_cat);
KN_IMAGE(clock_cat_swing_l);   // the pendulum pushed (gesture::Tap.frames)
KN_IMAGE(clock_cat_swing_r);
KN_IMAGE(eat_apathy);   // eat with an apathy scribble cloud over his head (full-w8 L1)
KN_IMAGE(lap_em);   // lap: an awkward smile and a big sweat drop, «Эм.»
KN_IMAGE(clock_dial_papik_gloom);   // clock_dial_papik with gloom lines: «на часах ночь. Как у меня»
KN_IMAGE(kuni_name_pout);   // kuni_name pouting: «обижается на полсекунды»
KN_IMAGE(kuni_name_sparkle);   // kuni_name + hand-inked sparkles and blush (openrouter manpu, not Fx::SPARKLE)
KN_IMAGE(kitchen_maid_worry_close1);   // close-up (ArtDensityTest)
KN_IMAGE(kitchen_maid_worry_close2);   // close-up (ArtDensityTest)
KN_IMAGE(shirt_on_close);   // close-up (ArtDensityTest)
KN_IMAGE(rain_window);

}   // namespace story::img::rain
