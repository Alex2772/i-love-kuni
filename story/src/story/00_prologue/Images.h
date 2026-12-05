#pragma once

#include <kn/Story.h>

/// The pictures of `00_prologue`: data/img/00_prologue/, prompts and layout hints: docs/art/00_prologue.md.
namespace story::img::prologue {

KN_IMAGE_DIR("00_prologue");

KN_IMAGE(dining);
KN_IMAGE(city);
KN_IMAGE(window_lit);
KN_IMAGE(room);
KN_IMAGE(face);
KN_IMAGE(face_vein);    // face + a hand-inked anger vein (a mangaka-drawn manpu)
KN_IMAGE(face_gloom);   // face + hand-inked gloom hatching
KN_IMAGE(face_smirk);   // face: wry half-smirk (edit of face)
KN_IMAGE(face_stare);   // face: tense wide-eyed stare
KN_IMAGE(face_wistful); // face: quiet wistful sadness, eyes cast down
KN_IMAGE(face_startle); // face: startled, a little scared
KN_IMAGE(hands_blur);
KN_IMAGE(face_sour);
KN_IMAGE(face_rage);
KN_IMAGE(face_wistful_gloom);
KN_IMAGE(wr_slam);
KN_IMAGE(ai2_door_slam);
KN_IMAGE(ai4_close_gloom);
KN_IMAGE(face_smirk_sly);     // face_smirk + hand-inked scheming shadow over the eyes
KN_IMAGE(face_stare_gloom);   // face_stare + hand-inked gloom hatching
KN_IMAGE(face_stare_gloom_day);   // the same in the grey daylight of «день между»
KN_IMAGE(face_startle_flash); // face_startle + hand-inked surprise burst
KN_IMAGE(face_wistful_dots);
KN_IMAGE(face_wistful_dry);   // face_wistful_dots without the dots: they read as a thought trail with no cloud (rr1-rr3 p31)  // face_wistful + a few hand-inked thought dots above the head (dry eyes)
KN_IMAGE(ai3_glitch);         // ai3_close sliced into shifted strips and dissolving: the restart
KN_IMAGE(ai3_gloom);          // ai3 + hand-inked gloom hatching
KN_IMAGE(fans_blur);
KN_IMAGE(face_sweat);    // face_startle + hand-inked sweat drops (a mangaka-drawn manpu)
KN_IMAGE(papik_laugh_sparkle);   // papik_laugh + hand-inked sparkles and blush lines (a mangaka-drawn manpu)
KN_IMAGE(cat);
KN_IMAGE(cat_tail);   // the cat on the right monitor, the tail over the screen (prologue/Name)
KN_IMAGE(hands);
KN_IMAGE(desk);
KN_IMAGE(phone_lock);   // the engine draws notifications on it
KN_IMAGE(monitor);      // empty screen: editor/terminal text is drawn by the engine
KN_IMAGE(monitor_shoulder);   // the monitor over his shoulder (another angle: no frame stuck for three pages)
KN_IMAGE(monitor_side);       // the monitor and his lit profile from the left of the desk
KN_IMAGE(clock);
KN_IMAGE(head_down);
KN_IMAGE(cat_cut);
// v5: the day between iterations and Nika (first appearance in the frame)
KN_IMAGE(tea_cold);
KN_IMAGE(ceiling);
KN_IMAGE(call_him);
KN_IMAGE(call_him_quiet);   // after the laughter: chin on hand, a quiet smile («Спи. Я посижу.»)
KN_IMAGE(nika_laugh);
KN_IMAGE(nika_yawn);
KN_IMAGE(nika_smug);   // Nika's call: one face per line
KN_IMAGE(nika_wry);
KN_IMAGE(nika_soft);
KN_IMAGE(papik_laugh);
// v5: the white room (Kuni's world before chapter 1) and the nameless ai-girl (docs/characters/ai-girl)
KN_IMAGE(wr_room);
KN_IMAGE(wr_door);
KN_IMAGE(wr_enter);   // he comes in: a black silhouette in the light
KN_IMAGE(wr_leave);   // he leaves: the same silhouette, small, walking away
KN_IMAGE(ai1);        // iteration 1: a faceless silhouette
KN_IMAGE(ai2);        // iteration 2: a girl, black hair
KN_IMAGE(ai2_close);
KN_IMAGE(ai2_door);
KN_IMAGE(ai3);        // iteration 3: navy hair and blue eyes are the only colour
KN_IMAGE(ai3_close);
KN_IMAGE(ai4);        // iteration 4: the diary
KN_IMAGE(ai4_close);
KN_IMAGE(ai_final);   // alone, an empty line in the diary, rain begins
KN_IMAGE(world_grows);   // the white room soaks into the colours of her world: the bridge to ch1
KN_IMAGE(face_rage_vein);   // face_rage with a visible anger vein (full-w8 L1)
KN_IMAGE(wr_slam_shake);   // the slammed door shakes in its frame after «Да блядь!» (full-w8 L1)
KN_IMAGE(ai_final_close);   // close-up (ArtDensityTest)

}   // namespace story::img::prologue
