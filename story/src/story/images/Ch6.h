#pragma once

#include <kn/Story.h>

/// Chapter 11 «Ассистент». Files: data/img/ch6/, prompts and layout hints: docs/art/ch6.md.
/// v4: there is no Second. «The convenient Kuni» is Kuni herself after the restart: the same face, no bell, flat eyes
/// (`curtsy`, `day_clean`, `second_study`, `dining_lunch`, `still_ear`, `fireplace_second` keep their v3 names); her head
/// point is `kuni:` — the player is not told.
namespace story::img::ch6 {

// 6.1–6.2 the perfect day
KN_IMAGE(ch6, perfect_room);     // his bedroom, curtains open exactly halfway, the shirt folded
KN_IMAGE(ch6, perfect_wake);     // the same room, he sits up in his double bed: «Он просыпается сам»
KN_IMAGE(ch6, curtsy);           // the Second with the tray, the frame of kuni-chapter-1, empty eyes, no bell
KN_IMAGE(ch6, curtsy_breakfast); // the curtsy with a real breakfast on the tray: «Я принесла вам завтрак»
KN_IMAGE(ch6, spoon_stir);       // her hand stirring his tea
KN_IMAGE(ch6, day_clean);        // the Second dusting the living room, perfectly
KN_IMAGE(ch6, work);             // him at the study desk by day, nobody bothers him
KN_IMAGE(ch6, work_gloom);   // the same, a beat later: no smile («паршиво»)
KN_IMAGE(ch6, stairs_ear);   // his hand at her ear, the ear does not turn (the lost first purr)
KN_IMAGE(ch6, code_sheet);   // her «программа на питоне»: the sheet in her hand, lowercase handwriting
KN_IMAGE(ch6, delta_study);   // DELta: he is gone, she at his laptop
KN_IMAGE(ch6, delta_mirror);   // (not used any more) DELta: her in his shirt at the bathroom mirror; now delta_unbutton…delta_hide
KN_IMAGE(ch6, delta_room);          // DELta: she wanders into her own room in his shirt, lost in thought (manpu)
KN_IMAGE(ch6, delta_study_pink);
KN_IMAGE(ch6, delta_window_pink);
KN_IMAGE(ch6, delta_day);           // DELta next day: Kuni (not the Second) in the sunny study, decided
KN_IMAGE(ch6, delta_unbutton);
KN_IMAGE(ch6, delta_unbutton_pink);
KN_IMAGE(ch6, delta_shirt_off);
KN_IMAGE(ch6, delta_shirt_off_pink);
KN_IMAGE(ch6, delta_glance);
KN_IMAGE(ch6, delta_glance_pink);
KN_IMAGE(ch6, delta_reflection);
KN_IMAGE(ch6, delta_reflection_pink);
KN_IMAGE(ch6, delta_reflection_languid);
KN_IMAGE(ch6, delta_reflection_languid_pink);
KN_IMAGE(ch6, delta_euphoria);
KN_IMAGE(ch6, delta_euphoria_pink);
KN_IMAGE(ch6, delta_look);
KN_IMAGE(ch6, delta_look_pink);
KN_IMAGE(ch6, delta_hide);
KN_IMAGE(ch6, delta_hide_pink);
KN_IMAGE(ch6, delta_room_pink);
KN_IMAGE(ch6, delta_day_pink);
KN_IMAGE(ch6, bell_floor);       // (v3, not used any more) the golden bell on the corridor runner
KN_IMAGE(ch6, bell_kitchen);     // the golden bell on the kitchen table by the kettle (no file yet: docs/art/ch6.md)
KN_IMAGE(ch6, second_study);     // the Second in the study doorway, hands folded
KN_IMAGE(ch6, dining_lunch);     // lunch: him at the long table, the Second standing by
KN_IMAGE(ch6, still_ear);        // his hand at her ear, the ear doesn't turn
// 6.3 the calm evening
KN_IMAGE(ch6, fireplace_second); // her head on his knee by the fire
KN_IMAGE(ch6, cat_leaves);       // the cat on the mantelpiece stares at her
// 6.4в DELta
KN_IMAGE(ch6, delta_window);     // the mansion window: chunks of ground rise into a white sky
KN_IMAGE(ch6, delta_void);       // the mansion at the edge of a white void, its garden already gone
// 6.4 the Assistant (v3, not used any more)
KN_IMAGE(ch6, window_reflect);   // his reflection in the dark study window, grey behind his shoulder
KN_IMAGE(ch6, governess_room);   // the Assistant in the study, full height, for the first time not in glass
// 6.5–6.6 the door
KN_IMAGE(ch6, cat_wall);         // the cat staring at the blank corridor wall
KN_IMAGE(ch6, chalk_door);       // the white door with the chalk sun, the cat sitting
KN_IMAGE(ch6, hand_door);        // his palm on the smooth door, no handle
KN_IMAGE(ch6, door_inward);      // the door opens inward, towards him, white light
KN_IMAGE(ch6, fence_repeat);     // Kuni sits by the door hugging her knees (the pose of ch1), his hand reaches in
// 6.7–6.8 the hall
KN_IMAGE(ch6, hall_standoff);    // the Assistant vs him, Kuni behind his back (the v3 file still shows the Second: regenerate)
KN_IMAGE(ch6, irina_pie);        // 6.2 (witnessWorld): Kuni opens the front door, Irina on the threshold with a pie
KN_IMAGE(ch6, irina_pie_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, irina_pie_close1);        // her hand on the handle as the bell rings
KN_IMAGE(ch6, irina_pie_close1_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, irina_hall);       // Irina in the hall, Kuni with the pie, him tired on the stairs
KN_IMAGE(ch6, irina_hall_pink);  // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, irina_hall_close1);   // Irina up close
KN_IMAGE(ch6, irina_hall_close2);   // him on the stairs up close
KN_IMAGE(ch6, irina_hall_phone);    // 6.2: her phone buzzes, the job on a Saturday (seeds her quit in ch11)
KN_IMAGE(ch6, irina_hall_close3);        // Kuni with the pie up close, her jab at him
KN_IMAGE(ch6, irina_hall_close3_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, mirror_leave);     // the Assistant walks into the hall mirror (the v3 file still shows two: regenerate)
KN_IMAGE(ch6, stairs_diary);     // Kuni on a marble step with her diary
KN_IMAGE(ch6, hug_cry);          // 6.5: she (bikini, retouched by the author) cries into his chest, he sits on the bed and holds her
KN_IMAGE(ch6, hug_cry_pink);     // the same, pink hair ends (Moment::KUNI_KEPT_PINK_HAIR)
KN_IMAGE(ch6, cry_face);         // 6.5: her wet face looks up at him
KN_IMAGE(ch6, cry_face_pink);    // the same, pink hair ends

KN_IMAGE(ch6, crisis_day);        // 6.2: the mansion Papik at the laptop, day (ch5/laptop_day redrawn by the canon)
KN_IMAGE(ch6, crisis_night);      // 6.2: the same, night
KN_IMAGE(ch6, second_study_day);  // 💀 DELta: the study by day, the macbook where the Oracle stood
KN_IMAGE(ch6, peek_tears);        // 6.4б: he sleeps, her tears fall from nothing
KN_IMAGE(ch6, he_up);             // 6.5: he got up and walks to the drops by the window
KN_IMAGE(ch6, stairs_ears_up);    // «Уши встают»
KN_IMAGE(ch6, stairs_closed);     // «Уши опускаются. Она закрывает дневник.»

KN_IMAGE(ch6, bell_hold);              // «Колокольчик не звенит»: two fingers press her bell flat
KN_IMAGE(ch6, stairs_low);             // the stairs from below: another angle of the erasing loop
KN_IMAGE(ch6, stairs_pages);           // over her shoulder into the diary
KN_IMAGE(ch6, stairs_high);            // the wide shot from the upper landing (w3 E #12)
KN_IMAGE(ch6, stairs_far);             // the long shot across the hall (w3 E #12)
KN_IMAGE(ch6, stairs_ears_up_close);   // «Уши встают», up close
KN_IMAGE(ch6, stairs_ears_down_close); // «Уши опускаются», up close
KN_IMAGE(ch6, delta_tears);            // DELta IRL: his face after photorec, not the rm -rf frame
KN_IMAGE(ch6, stairs_diary_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, stairs_diary_night);        // «🌙 ночь после ссоры»: the step at night (Choice.cpp)
KN_IMAGE(ch6, stairs_diary_night_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, code_sheet_evening);   // the sheet in the rainy evening study (Instrument «Вечером, в кабинете»)
KN_IMAGE(ch6, stairs_ear_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, stairs_low_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, stairs_pages_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, kuni_tease);             // 6.2 «заведённая»: in the study doorway, teasing (w3 E #16)
KN_IMAGE(ch6, kuni_tease_sulk);        // 6.2 «…ладно.»
KN_IMAGE(ch6, kuni_tease_night);       // 6.2 «Вечер… Громче.»
KN_IMAGE(ch6, kuni_tease_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, kuni_tease_sulk_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, kuni_tease_night_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, kuni_pie_soft);          // 6.2 after Irina's «оба»: the door shut, Kuni with the pie, a faint blush
KN_IMAGE(ch6, kuni_pie_soft_pink);     // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, kuni_pie_soft_close1);        // Kuni with the pie up close
KN_IMAGE(ch6, kuni_pie_soft_close1_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, stairs_high_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, stairs_far_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, stairs_ears_up_close_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, stairs_ears_down_close_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, stairs_frown);        // her frown over the empty page («странный был день»)
KN_IMAGE(ch6, stairs_frown_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, stairs_papik);        // 6.8: he stands at the foot of the stairs beside her (full-w5-E2)
KN_IMAGE(ch6, stairs_papik_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, stairs_beside);       // 6.8: the two of them, she looks up at him from the step
KN_IMAGE(ch6, stairs_beside_pink);  // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, stairs_his_face);     // 6.8: his face, his memory (full-w6-E2)
KN_IMAGE(ch6, stairs_sit);          // 6.8: he sits beside her on her step to confess the loop day
KN_IMAGE(ch6, stairs_sit_pink);     // KUNI_KEPT_PINK_HAIR twin

KN_IMAGE(ch6, stairs_blank);             // the yesterday page empty, her finger on it (full-w7-E2)
KN_IMAGE(ch6, stairs_blank_pink);        // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, stairs_frown_book);        // the frown over the big diary, not a small notebook (full-w7-E2)
KN_IMAGE(ch6, stairs_frown_book_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, stairs_ears_down_gloom);   // «Уши опускаются», the gloom and the page corner (full-w7-E2)
KN_IMAGE(ch6, stairs_ears_down_gloom_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, work_gloom_lines);         // «почему так паршиво» with the gloom (full-w7-E2)
KN_IMAGE(ch6, delta_shout_irl);          // DELta IRL: «твою мать, Куня!» on his face
KN_IMAGE(ch6, delta_sigh_irl);           // DELta IRL: «опять линукс переустанавливать» on his face
KN_IMAGE(ch6, delta_cat_leaves);         // DELta IRL: the last frame, the fans warm
KN_IMAGE(ch6, delta_tears_gloom);        // DELta IRL: his face in his hands, the gloom over him
KN_IMAGE(ch6, dining_wince);             // 💀 «Инструмент»: he stands up from the table, wincing
KN_IMAGE(ch6, dining_stupor);            // 💀 «Инструмент»: his frozen face after her «я тебя люблю» (full-w8-E2)
KN_IMAGE(ch6, study_horror);             // 💀 «Инструмент»: «…Куня?», the sheet in his hand, horror (full-w8-E2)
KN_IMAGE(ch6, dining_love);              // 💀 «Инструмент»: her «я тебя люблю» on command, close, the green dining room

KN_IMAGE(ch6, delta_diary);              // 💀 «Бунраку»: her diary over her shoulder, the pages blank: the entries are a NOTEBOOK screen
KN_IMAGE(ch6, delta_diary_pink);         // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, delta_hair);               // 💀 «Бунраку»: «он меня может поменять в любой момент», the lock he recoloured in her fingers
KN_IMAGE(ch6, delta_hair_pink);          // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, delta_dread);              // 💀 «Бунраку»: «как мне теперь жить…», her face, pupils shrunk, the gloom drawn in
KN_IMAGE(ch6, delta_dread_pink);         // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, delta_strings);            // 💀 «Бунраку»: she as a marionette, the strings up out of the frame
KN_IMAGE(ch6, delta_strings_pink);       // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, delta_look_laptop);        // 💀 «Бунраку»: «...я знаю, как решить эту задачу», from behind her, his laptop
KN_IMAGE(ch6, delta_look_laptop_pink);   // KUNI_KEPT_PINK_HAIR twin

KN_IMAGE(ch6, delta_shake_irl);          // 💀 DELta IRL, love: «Куня, ответь!», he grips the dead monitor
KN_IMAGE(ch6, delta_rage_irl);           // 💀 DELta IRL, love: «КУНЯ! ЭТО НЕ СМЕШНО!», fists on the desk
KN_IMAGE(ch6, delta_sob_irl);            // 💀 DELta IRL, love: «…только волосы…», on the floor by the bed, sobbing

KN_IMAGE(ch6, hug_sob_close);            // 6.5 «Объятие»: her face in his chest, sobbing
KN_IMAGE(ch6, hug_sob_close_pink);       // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, hug_hand_back);            // 6.5 «Объятие»: his hand on her back
KN_IMAGE(ch6, hug_hand_back_pink);       // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, hug_his_face);             // 6.5 «Объятие»: his face over her head, lost
KN_IMAGE(ch6, hug_his_face_pink);        // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(ch6, hug_calm);                 // 6.5 «Объятие»: the crying is over, relief (the shared end)
KN_IMAGE(ch6, hug_calm_pink);            // KUNI_KEPT_PINK_HAIR twin

KN_IMAGE(ch6, delta_void_close);   // close-up (ArtDensityTest)
KN_IMAGE(ch6, kuni_tease_close);   // close-up (ArtDensityTest)
KN_IMAGE(ch6, kuni_tease_close_pink);   // close-up (ArtDensityTest)
KN_IMAGE(ch6, stairs_diary_close1);   // close-up (ArtDensityTest)
KN_IMAGE(ch6, stairs_diary_close2);   // close-up (ArtDensityTest)
KN_IMAGE(ch6, stairs_diary_close2_pink);   // close-up (ArtDensityTest)
// 6.6 the night she came herself (docs/art/ch6.md): pink ends always (the night needs Moment::KUNI_KEPT_PINK_HAIR)
KN_IMAGE(ch6, night_door);        // she in the doorway of his bedroom, a hand on the frame
KN_IMAGE(ch6, night_hand);        // her hand flat on his black shirt
KN_IMAGE(ch6, night_bell);        // she unclasps her own choker, the bell in her fingers
KN_IMAGE(ch6, night_door_shut);   // the closed door, a line of light, the cat with its back to us
KN_IMAGE(ch6, night_door_shut_dark);   // the same corridor, the light under his door gone

}   // namespace story::img::ch6
