#pragma once

#include <kn/Story.h>

/// The pictures of `01_meeting/02_interlude1`: data/img/01_meeting/02_interlude1/, prompts and layout hints: docs/art/01_meeting/02_interlude1.md.
namespace story::img::interlude1 {

KN_IMAGE_DIR("01_meeting/02_interlude1");

KN_IMAGE(chairs);
KN_IMAGE(chairs_gloom);
KN_IMAGE(trash);
KN_IMAGE(mirror_late);
KN_IMAGE(mirror_turn);   // she turns from the mirror and looks back down the corridor
KN_IMAGE(mirror_door);   // his door at the end of the corridor with focus lines: what Kuni sees before «Хм»
KN_IMAGE(oracle);
KN_IMAGE(oracle_close);
KN_IMAGE(ask);   // Kuni with a pencil and a blank slip: sets up the paper choice
KN_IMAGE(oracle_unfair);   // `ask` after «Я тут случайно»: the lamps are out, she pouts («…так нечестно»)
KN_IMAGE(oracle_unsure);   // `ask` with the red lamp: she rereads the fourth slip, not sure it is good news
KN_IMAGE(lamp_sat);
KN_IMAGE(oracle_lever_mid);     // she pulls the lever herself (kn::interact, gesture::Drag): halfway
KN_IMAGE(oracle_lever_unsat);   // … all the way down: unsat
KN_IMAGE(oracle_lever_sat);     // … all the way down: sat (the three game rounds)
KN_IMAGE(oracle_lever_dark);    // … all the way down, both lamps out («Я тут случайно»)
KN_IMAGE(paper);
KN_IMAGE(moon);
KN_IMAGE(purr);
KN_IMAGE(diary);
KN_IMAGE(diary_line);   // the other hand's line, nothing crossed out yet («Хозяину?»)
KN_IMAGE(diary_page);   // close straight down on the left page: her entry in big handwriting (QA w3/w4 №3)
KN_IMAGE(diary_written);   // the same notebook with the other hand's line and the crossed-out word (ch1/Diary)
KN_IMAGE(phone_glow);   // empty screen: her chats are drawn by the engine
KN_IMAGE(phone_hold);   // phone_glow held by the edges: no finger over the chat (w7a pp. 67–68)
KN_IMAGE(phone_ew);   // `purr` lit by the phone: ears flat, «и не только ушек»
KN_IMAGE(phone_no);   // `purr` lit by the phone: calm and firm, «Я сказала нет.»
KN_IMAGE(photo_ear);   // her photo to pubert: one ear close up, sent in the chat (kn::Notification::image)
KN_IMAGE(grey_mirror);
KN_IMAGE(grey_mirror_startle);
KN_IMAGE(floor_sleep);
KN_IMAGE(floor_sleep_empty);   // he sleeps alone: she has not sat down yet (ch1/Dawn)
KN_IMAGE(phone_huh);   // phone_ew puzzled: «Откуда у меня телефон?» (full-w8 L1)
KN_IMAGE(formula_sheet);   // the long formula about the cat: a huge scribbled sheet off the cabinet (full-w8 L1)
KN_IMAGE(chairs_gloom_close);   // close-up (ArtDensityTest)
KN_IMAGE(diary_written_close);   // close-up (ArtDensityTest)
KN_IMAGE(lamp_unsat_close);   // close-up (ArtDensityTest)
KN_IMAGE(oracle_close_close);   // close-up (ArtDensityTest)

}   // namespace story::img::interlude1
