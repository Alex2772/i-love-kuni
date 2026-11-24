#pragma once

#include <kn/Story.h>

/// Chapter 1 «Мокрая киска» (the dream). Files: data/img/ch1/, prompts and layout hints: docs/art/ch1.md.
namespace story::img::ch1 {

KN_IMAGE(ch1, dining);
KN_IMAGE(ch1, eat);
KN_IMAGE(ch1, phone_zero);   // empty screen, the engine draws it
KN_IMAGE(ch1, porch);
KN_IMAGE(ch1, porch_alert);
KN_IMAGE(ch1, fence);
KN_IMAGE(ch1, kuni_look);
KN_IMAGE(ch1, shirt_run);
KN_IMAGE(ch1, shirt_cover);
KN_IMAGE(ch1, shirt_on);
KN_IMAGE(ch1, hall_clock);
KN_IMAGE(ch1, stairs_slip);
KN_IMAGE(ch1, stairs_catch);
KN_IMAGE(ch1, stairs_catch_blush);
KN_IMAGE(ch1, stairs_catch_calm);   // 1.3: he does not blush, he is busy catching her
KN_IMAGE(ch1, tail);
KN_IMAGE(ch1, towel);
KN_IMAGE(ch1, lap);
KN_IMAGE(ch1, towel_lean);   // «Давай ты сядешь»: she leans on his knee, the towel on her shoulders
KN_IMAGE(ch1, purr);
KN_IMAGE(ch1, face_red);
KN_IMAGE(ch1, face_stoic);   // 1.4: he keeps a straight face (no blush)
KN_IMAGE(ch1, face_red_hearts);
KN_IMAGE(ch1, cat_paw);
KN_IMAGE(ch1, kuni_name);
KN_IMAGE(ch1, tea_choke);
KN_IMAGE(ch1, tea_stir);   // his tea before he asks her name: the player stirs it (kn::interact, gesture::Stir)
KN_IMAGE(ch1, tea_stir_n);   // the stir's frames: the spoon at 12, 3 and 9 o'clock (tea_stir is 6)
KN_IMAGE(ch1, tea_stir_e);
KN_IMAGE(ch1, tea_stir_w);
KN_IMAGE(ch1, tea_choke_sweat);
KN_IMAGE(ch1, armchair);
KN_IMAGE(ch1, hand_hover);
KN_IMAGE(ch1, sofa_sleep);
KN_IMAGE(ch1, morning_shirt);
KN_IMAGE(ch1, kitchen_maid);
KN_IMAGE(ch1, kitchen_maid_close);   // a close-up of it (ArtDensityTest)
KN_IMAGE(ch1, kitchen_maid_worry);
KN_IMAGE(ch1, kitchen_maid_plead);
KN_IMAGE(ch1, mirror_grey);
KN_IMAGE(ch1, hall_morning);
KN_IMAGE(ch1, clock_dial_papik);   // his face at the dial: «Утро. А на часах ночь» is his thought (w3a, item 4)
KN_IMAGE(ch1, clock_cat);
KN_IMAGE(ch1, clock_cat_swing_l);   // the pendulum pushed (gesture::Tap.frames)
KN_IMAGE(ch1, clock_cat_swing_r);
KN_IMAGE(ch1, eat_apathy);   // eat with an apathy scribble cloud over his head (full-w8 L1)
KN_IMAGE(ch1, lap_em);   // lap: an awkward smile and a big sweat drop, «Эм.»
KN_IMAGE(ch1, clock_dial_papik_gloom);   // clock_dial_papik with gloom lines: «на часах ночь. Как у меня»
KN_IMAGE(ch1, kuni_name_pout);   // kuni_name pouting: «обижается на полсекунды»
KN_IMAGE(ch1, kuni_name_sparkle);   // kuni_name + hand-inked sparkles and blush (openrouter manpu, not Fx::SPARKLE)

KN_IMAGE(ch1, kitchen_maid_worry_close1);   // close-up (ArtDensityTest)
KN_IMAGE(ch1, kitchen_maid_worry_close2);   // close-up (ArtDensityTest)
KN_IMAGE(ch1, shirt_on_close);   // close-up (ArtDensityTest)

}   // namespace story::img::ch1
