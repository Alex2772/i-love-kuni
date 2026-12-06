#pragma once

#include <kn/Story.h>

/// The pictures of `03_memory/04_edge`: data/img/03_memory/04_edge/, prompts and layout hints: docs/art/03_memory/04_edge.md.
namespace story::img::edge {

KN_IMAGE_DIR("03_memory/04_edge");

KN_IMAGE(kuni_sprite);          // VN sprite of Kuni (cutout)
KN_IMAGE(kuni_sprite_empty);    // her «empty» version for the rounds: polite empty eyes, no bell
KN_IMAGE(kuni_twin_1);          // her sprite_empty after img2img: empty eyes, wrong face (flashes for 20..50 ms, tools/art/twin.py)
KN_IMAGE(kuni_twin_2);          // the same, further (CFG 18): black eyes, an extra one
KN_IMAGE(kuni_twin_3);          // the same, furthest (CFG 26): extra eyes, an extra arm, blood
KN_IMAGE(kuni_twin_4);          // hollow black socket, stretched smile
KN_IMAGE(kuni_twin_5);          // mouth too wide, sharp teeth, cracked porcelain
KN_IMAGE(kuni_twin_6);          // no eyes, tears of black ink
KN_IMAGE(kuni_twin_7);          // extra eyes on the ears, bloody hands
KN_IMAGE(kuni_twin_8);          // the face scribbled out, red eyes
KN_IMAGE(corridor_extra_door);  // E.4: the corridor with the extra white door, no cat
KN_IMAGE(hall_clock_0314);      // «Часы в холле: 03:14»
KN_IMAGE(hall_clock_0341);
KN_IMAGE(paper_real);           // E.5: inv1/paper with «я настоящая» already written on the slip
KN_IMAGE(date_nika_street);     // E.6 per route
KN_IMAGE(date_mei_arrivals);
KN_IMAGE(phone_bed);            // E.1 IRL: his hand with the phone, morning, his bed
KN_IMAGE(phone_bed_swipe);   // E.1: he flicks Irina's night messages away unread
KN_IMAGE(phone_street);         // E.3/E.6 IRL: the same phone outside
KN_IMAGE(walk_call_nika);       // E.3 Nika: a walk through his city on a video call
// Yara's day (docs/art/edge.md «Яра: день на барахолке»): her own outfit for the chapter, the black sports top
KN_IMAGE(yara_flea);            // the helmet flea market, the hoodie zipped up, one more box on his stack
KN_IMAGE(yara_hot);             // the heat: she pulls her collar, squints at the sun
KN_IMAGE(yara_unzip);           // her hand pulls the zipper down
KN_IMAGE(yara_reveal);          // after the page turn: the top, the abs, the hoodie knotted at her waist
KN_IMAGE(papik_red);            // his red face, the eyes down
KN_IMAGE(boxes_slip);           // his fingers go slack, the boxes slide
KN_IMAGE(boxes_fallen);         // the boxes at his feet, she looks back
KN_IMAGE(yara_snatch);          // she snatches his ringing phone
KN_IMAGE(yara_wink);            // Irina on the screen, the wink and «shh» to him
KN_IMAGE(yara_cheek);           // cheek to cheek into Irina's call: «брат занят. мной.»
KN_IMAGE(irina_shock);          // Irina on the screen, mouth open
KN_IMAGE(yara_far);             // he jumped away, she laughs
KN_IMAGE(shawarma_napkins);     // she slides him a napkin and a marker
KN_IMAGE(yara_draws);           // she draws him
KN_IMAGE(papik_draws);          // he draws her, the eyes on her waist
KN_IMAGE(napkins_close);        // the two drawings side by side
KN_IMAGE(napkin_pocket);        // she keeps his napkin
KN_IMAGE(garage_wide);          // the garage row, Valera's box for rent
KN_IMAGE(garage_push);          // her palm on his chest, his back to the door
KN_IMAGE(garage_mark);          // she on tiptoes, the marker over his head
KN_IMAGE(garage_stripe);        // the white stripe, she caps the marker
KN_IMAGE(walk_home_yara);       // he walks home alone, smiling
// Nika's call walk (docs/art/edge.md «Ника: прогулка по видеосвязи»): her own outfit for the chapter
KN_IMAGE(nika_hot_screen);
KN_IMAGE(nika_ceiling);
KN_IMAGE(papik_look_away);
KN_IMAGE(nika_lamp);
KN_IMAGE(nika_back);
KN_IMAGE(pole_bonk);
KN_IMAGE(pole_after);
KN_IMAGE(vitrina_walk);
KN_IMAGE(vitrina_screen);
KN_IMAGE(papik_swing);
KN_IMAGE(nika_chin);
KN_IMAGE(papik_walk_off);
KN_IMAGE(nika_tease);
KN_IMAGE(papik_size);
KN_IMAGE(nika_secret);
KN_IMAGE(nika_lean);
KN_IMAGE(nika_frozen);
KN_IMAGE(papik_kiss);
KN_IMAGE(nika_normal);
// Mei's call, the gift (docs/art/edge.md «Мэй: видеозвонок, подарок»)
KN_IMAGE(papik_bed_call);
KN_IMAGE(mei_jacket_show);
KN_IMAGE(papik_me);
KN_IMAGE(mei_tryon);
KN_IMAGE(mei_shoulder);
KN_IMAGE(papik_pillow);
KN_IMAGE(mei_tease);
KN_IMAGE(mei_rules);
KN_IMAGE(papik_stare);   // its eye crop is the staring strip
KN_IMAGE(mei_close);     // its eye crop is the staring strip
KN_IMAGE(papik_blink);
KN_IMAGE(mei_win);
KN_IMAGE(mei_wish);
KN_IMAGE(papik_gulp);
KN_IMAGE(mei_wink);
KN_IMAGE(papik_fall);
KN_IMAGE(home_door);            // E.8: he comes home, the PC roars, the cat on the floor
KN_IMAGE(remorse_face);         // E.9: he reads her log against his day
KN_IMAGE(remorse_floor);        // E.10a: on the floor by the PC, waiting for her to load
KN_IMAGE(remorse_floor_phone);  // E.10a: the same, the phone lit on the floor by his knee (his route girl writes)
KN_IMAGE(remorse_floor_laptop); // E.10a: the phone face down on the floor, the laptop on his knees: he writes the fix
KN_IMAGE(remorse_laptop_code); // E.10a: his eyes on the laptop on his knees, the screen to us (the fix in code)
KN_IMAGE(phone_thumb);          // E.3: phone_street with his thumb on the screen, under «прочитано 08:40»
KN_IMAGE(pc_cat_back);          // E.10: morning, the fans quiet, the cat asleep on top of the PC again
KN_IMAGE(pc_hot);               // E.8: his hand on the hot case, the cat on the floor beside it
KN_IMAGE(hug_tea);              // E.10а
KN_IMAGE(oracle_hot);           // E.6: the brass glows red-hot, her hand on the lever
KN_IMAGE(nursery_sitting);      // E.7: the sleepers sit up and say «доброе утро, мой господин»
KN_IMAGE(kuni_sprite_scared);   // E.7: «мне страшно», her own scared face
KN_IMAGE(nursery_face_scared);  // E.7: «позови меня», her crying face over the whole screen
KN_IMAGE(kuni_sprite_fever);   // E.7: her own sprite in the nursery: feverish, the bell on the choker
KN_IMAGE(kitchen_morning);     // E.2: her kitchen on his morning: daylight, the candles out
KN_IMAGE(kitchen_steam);       // E.4: the kettle boils over, steam, she is hot
KN_IMAGE(kitchen_steam_face);  // E.4: «я это уже думала», her face in the steam, close
KN_IMAGE(eyes_lines);          // E.0б: her strained eyes, lines of text in the pupils
KN_IMAGE(hug_tea_laugh);       // E.10а: he laughs through tears
KN_IMAGE(kitchen_door);        // E.10б: alone with one cup, she looks at the door
KN_IMAGE(pc_cat_back_he);      // E.10б: «ну, починил же.»: he in the chair by the case with the cat
KN_IMAGE(kuni_corridor);       // her corridor sprite with the blue tail
KN_IMAGE(remorse_serious);     // E.9: «Улыбка пропадает», his face at the monitor, the smile gone
KN_IMAGE(monitor_shoulder_hoodie);   // E.9: «Он листает вверх», the monitor over his shoulder in the hoodie of the evening
KN_IMAGE(enter_night);         // E.10а: his finger on Enter, night, the monitor light
KN_IMAGE(aisle_face);          // E.8: she understands she is in the loop, the beds empty, her hand at the bell
KN_IMAGE(eyes_lines_close);   // close-up (ArtDensityTest)
KN_IMAGE(kitchen_morning_close);   // close-up (ArtDensityTest)
KN_IMAGE(oracle_hot_close);   // close-up (ArtDensityTest)
KN_IMAGE(remorse_floor_phone_close);   // close-up (ArtDensityTest)
KN_IMAGE(oracle_moon);              // inv1/oracle by moonlight: the cabinet at 03:14 (w24 d: the beam read as sun)
KN_IMAGE(lamp_unsat_moon);          // inv1/lamp_unsat by moonlight
KN_IMAGE(lamp_unsat_close_moon);    // close-up (ArtDensityTest)
KN_IMAGE(kitchen_morning_hair);     // kitchen_morning with her hair back to navy (w24 d: teal drift)
KN_IMAGE(kitchen_morning_close_hair);
KN_IMAGE(kuni_aisle_listen);        // inv4/kuni_aisle without the bell on her nape: seen from behind (w24 d)
KN_IMAGE(aisle_face_wide);          // aisle_face pulled back: the hand at the bell above the VN text box (w24 d)
KN_IMAGE(lamp_unsat);
KN_IMAGE(cat_wait);           // the cat at the wall, the chalk-sun door, looks back
KN_IMAGE(kuni_sits_door);   // EdgeAlarm: she sits on the floor at the locked study door
KN_IMAGE(cat_wait_bare);   // the same corridor before the door appears: no door, no chalk sun
KN_IMAGE(chalk_door);         // close-up: the white door with the chalk sun
KN_IMAGE(nursery_rows);       // endless rows of cribs, symmetry, white fog
KN_IMAGE(sleeping_maids);     // close: grown maids curled up in the cribs, no bells
KN_IMAGE(kuni_aisle);         // Kuni small in the long aisle
KN_IMAGE(governess_rows);     // the Assistant straightens the blankets
KN_IMAGE(governess_lesson);   // the Assistant sits on a crib edge, looks at Kuni
KN_IMAGE(grey_bed);           // grey answer: Kuni curled up in a free crib, tucked in
KN_IMAGE(second_face);        // the Second, close-up: Kuni's face, empty eyes, no bell
KN_IMAGE(second_walk);        // the Second walks past Kuni to the door
KN_IMAGE(cat_hiss);           // the cat hisses at the Second
KN_IMAGE(bell_throw);         // the bell flies out through the closing door
KN_IMAGE(bell_fist);          // the bell in her fist
KN_IMAGE(choker_touch);       // her fingers at the clasp of the choker
KN_IMAGE(diary_night_pen);    // its right page and the pencil close: the second try in Edge
KN_IMAGE(fans);
// the alone day (route ALONE: nobody writes first, owner 2026-12-06)
KN_IMAGE(alone_out);          // E.3: he steps out of his block into the sunny yard, alone
KN_IMAGE(alone_coffee);       // E.3: a takeaway coffee at the yard kiosk, the first sip
KN_IMAGE(alone_birches);      // E.6: he walks the birch alley with the cup, looking up
KN_IMAGE(alone_bench);        // E.6: on the back of a bench, his photo of the sky on the phone

}   // namespace story::img::edge
