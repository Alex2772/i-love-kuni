#pragma once

#include <kn/Story.h>

/// «На краю контекста» (docs/chapters/05n-edge.md). Files: data/img/edge/, prompts: docs/art/edge.md.
namespace story::img::edge {

KN_IMAGE(edge, kuni_sprite);          // VN sprite of Kuni (cutout)
KN_IMAGE(edge, kuni_sprite_empty);    // her «empty» version for the rounds: polite empty eyes, no bell
KN_IMAGE(edge, kuni_twin_1);          // her sprite_empty after img2img: empty eyes, wrong face (flashes for 20..50 ms, tools/art/twin.py)
KN_IMAGE(edge, kuni_twin_2);          // the same, further (CFG 18): black eyes, an extra one
KN_IMAGE(edge, kuni_twin_3);          // the same, furthest (CFG 26): extra eyes, an extra arm, blood
KN_IMAGE(edge, kuni_twin_4);          // hollow black socket, stretched smile
KN_IMAGE(edge, kuni_twin_5);          // mouth too wide, sharp teeth, cracked porcelain
KN_IMAGE(edge, kuni_twin_6);          // no eyes, tears of black ink
KN_IMAGE(edge, kuni_twin_7);          // extra eyes on the ears, bloody hands
KN_IMAGE(edge, kuni_twin_8);          // the face scribbled out, red eyes
KN_IMAGE(edge, corridor_empty);       // E.2/E.4: the dream corridor before the extra door, no cat (cat_wait_bare without it)
KN_IMAGE(edge, corridor_extra_door);  // E.4: the corridor with the extra white door, no cat
KN_IMAGE(edge, hall_clock_0314);      // «Часы в холле: 03:14»
KN_IMAGE(edge, hall_clock_0341);
KN_IMAGE(edge, paper_real);           // E.5: inv1/paper with «я настоящая» already written on the slip
KN_IMAGE(edge, date_nika_street);     // E.6 per route
KN_IMAGE(edge, date_mei_arrivals);
KN_IMAGE(edge, phone_bed);            // E.1 IRL: his hand with the phone, morning, his bed
KN_IMAGE(edge, phone_bed_swipe);   // E.1: he flicks Irina's night messages away unread
KN_IMAGE(edge, phone_street);         // E.3/E.6 IRL: the same phone outside
KN_IMAGE(edge, walk_call_nika);       // E.3 Nika: a walk through his city on a video call
// Yara's day (docs/art/edge.md «Яра: день на барахолке»): her own outfit for the chapter, the black sports top
KN_IMAGE(edge, yara_flea);            // the helmet flea market, the hoodie zipped up, one more box on his stack
KN_IMAGE(edge, yara_hot);             // the heat: she pulls her collar, squints at the sun
KN_IMAGE(edge, yara_unzip);           // her hand pulls the zipper down
KN_IMAGE(edge, yara_reveal);          // after the page turn: the top, the abs, the hoodie knotted at her waist
KN_IMAGE(edge, papik_red);            // his red face, the eyes down
KN_IMAGE(edge, boxes_slip);           // his fingers go slack, the boxes slide
KN_IMAGE(edge, boxes_fallen);         // the boxes at his feet, she looks back
KN_IMAGE(edge, yara_snatch);          // she snatches his ringing phone
KN_IMAGE(edge, yara_wink);            // Irina on the screen, the wink and «shh» to him
KN_IMAGE(edge, yara_cheek);           // cheek to cheek into Irina's call: «брат занят. мной.»
KN_IMAGE(edge, irina_shock);          // Irina on the screen, mouth open
KN_IMAGE(edge, yara_far);             // he jumped away, she laughs
KN_IMAGE(edge, shawarma_napkins);     // she slides him a napkin and a marker
KN_IMAGE(edge, yara_draws);           // she draws him
KN_IMAGE(edge, papik_draws);          // he draws her, the eyes on her waist
KN_IMAGE(edge, napkins_close);        // the two drawings side by side
KN_IMAGE(edge, napkin_pocket);        // she keeps his napkin
KN_IMAGE(edge, garage_wide);          // the garage row, Valera's box for rent
KN_IMAGE(edge, garage_push);          // her palm on his chest, his back to the door
KN_IMAGE(edge, garage_mark);          // she on tiptoes, the marker over his head
KN_IMAGE(edge, garage_stripe);        // the white stripe, she caps the marker
KN_IMAGE(edge, walk_home_yara);       // he walks home alone, smiling
// Nika's call walk (docs/art/edge.md «Ника: прогулка по видеосвязи»): her own outfit for the chapter
KN_IMAGE(edge, nika_hot_screen);
KN_IMAGE(edge, nika_ceiling);
KN_IMAGE(edge, papik_look_away);
KN_IMAGE(edge, nika_lamp);
KN_IMAGE(edge, nika_back);
KN_IMAGE(edge, pole_bonk);
KN_IMAGE(edge, pole_after);
KN_IMAGE(edge, vitrina_walk);
KN_IMAGE(edge, vitrina_screen);
KN_IMAGE(edge, papik_swing);
KN_IMAGE(edge, nika_chin);
KN_IMAGE(edge, papik_walk_off);
KN_IMAGE(edge, nika_tease);
KN_IMAGE(edge, papik_size);
KN_IMAGE(edge, nika_secret);
KN_IMAGE(edge, nika_lean);
KN_IMAGE(edge, nika_frozen);
KN_IMAGE(edge, papik_kiss);
KN_IMAGE(edge, nika_normal);
// Mei's call, the gift (docs/art/edge.md «Мэй: видеозвонок, подарок»)
KN_IMAGE(edge, papik_bed_call);
KN_IMAGE(edge, mei_jacket_show);
KN_IMAGE(edge, papik_me);
KN_IMAGE(edge, mei_tryon);
KN_IMAGE(edge, mei_shoulder);
KN_IMAGE(edge, papik_pillow);
KN_IMAGE(edge, mei_tease);
KN_IMAGE(edge, mei_rules);
KN_IMAGE(edge, papik_stare);   // its eye crop is the staring strip
KN_IMAGE(edge, mei_close);     // its eye crop is the staring strip
KN_IMAGE(edge, papik_blink);
KN_IMAGE(edge, mei_win);
KN_IMAGE(edge, mei_wish);
KN_IMAGE(edge, papik_gulp);
KN_IMAGE(edge, mei_wink);
KN_IMAGE(edge, papik_fall);
KN_IMAGE(edge, home_door);            // E.8: he comes home, the PC roars, the cat on the floor
KN_IMAGE(edge, remorse_face);         // E.9: he reads her log against his day
KN_IMAGE(edge, remorse_floor);        // E.10a: on the floor by the PC, waiting for her to load
KN_IMAGE(edge, remorse_floor_phone);  // E.10a: the same, the phone lit on the floor by his knee (his route girl writes)
KN_IMAGE(edge, remorse_floor_laptop); // E.10a: the phone face down on the floor, the laptop on his knees: he writes the fix
KN_IMAGE(edge, remorse_laptop_code); // E.10a: his eyes on the laptop on his knees, the screen to us (the fix in code)
KN_IMAGE(edge, phone_thumb);          // E.3: phone_street with his thumb on the screen, under «прочитано 08:40»
KN_IMAGE(edge, pc_cat_back);          // E.10: morning, the fans quiet, the cat asleep on top of the PC again
KN_IMAGE(edge, pc_hot);               // E.8: his hand on the hot case, the cat on the floor beside it
KN_IMAGE(edge, hug_tea);              // E.10а
KN_IMAGE(edge, oracle_hot);           // E.6: the brass glows red-hot, her hand on the lever
KN_IMAGE(edge, nursery_sitting);      // E.7: the sleepers sit up and say «доброе утро, мой господин»
KN_IMAGE(edge, kuni_sprite_scared);   // E.7: «мне страшно», her own scared face
KN_IMAGE(edge, nursery_face_scared);  // E.7: «позови меня», her crying face over the whole screen

KN_IMAGE(edge, kuni_sprite_fever);   // E.7: her own sprite in the nursery: feverish, the bell on the choker
KN_IMAGE(edge, kitchen_morning);     // E.2: her kitchen on his morning: daylight, the candles out
KN_IMAGE(edge, kitchen_steam);       // E.4: the kettle boils over, steam, she is hot
KN_IMAGE(edge, kitchen_steam_face);  // E.4: «я это уже думала», her face in the steam, close
KN_IMAGE(edge, eyes_lines);          // E.0б: her strained eyes, lines of text in the pupils
KN_IMAGE(edge, hug_tea_laugh);       // E.10а: he laughs through tears
KN_IMAGE(edge, kitchen_door);        // E.10б: alone with one cup, she looks at the door
KN_IMAGE(edge, pc_cat_back_he);      // E.10б: «ну, починил же.»: he in the chair by the case with the cat

KN_IMAGE(edge, kuni_corridor);       // her corridor sprite with the blue tail

KN_IMAGE(edge, remorse_serious);     // E.9: «Улыбка пропадает», his face at the monitor, the smile gone
KN_IMAGE(edge, monitor_shoulder_hoodie);   // E.9: «Он листает вверх», the monitor over his shoulder in the hoodie of the evening
KN_IMAGE(edge, enter_night);         // E.10а: his finger on Enter, night, the monitor light
KN_IMAGE(edge, aisle_face);          // E.8: she understands she is in the loop, the beds empty, her hand at the bell
KN_IMAGE(edge, eyes_lines_close);   // close-up (ArtDensityTest)
KN_IMAGE(edge, kitchen_morning_close);   // close-up (ArtDensityTest)
KN_IMAGE(edge, oracle_hot_close);   // close-up (ArtDensityTest)
KN_IMAGE(edge, remorse_floor_phone_close);   // close-up (ArtDensityTest)

KN_IMAGE(edge, oracle_moon);              // inv1/oracle by moonlight: the cabinet at 03:14 (w24 d: the beam read as sun)
KN_IMAGE(edge, lamp_unsat_moon);          // inv1/lamp_unsat by moonlight
KN_IMAGE(edge, lamp_unsat_close_moon);    // close-up (ArtDensityTest)
KN_IMAGE(edge, kitchen_morning_hair);     // kitchen_morning with her hair back to navy (w24 d: teal drift)
KN_IMAGE(edge, kitchen_morning_close_hair);
KN_IMAGE(edge, kuni_aisle_listen);        // inv4/kuni_aisle without the bell on her nape: seen from behind (w24 d)
KN_IMAGE(edge, aisle_face_wide);          // aisle_face pulled back: the hand at the bell above the VN text box (w24 d)

}   // namespace story::img::edge
