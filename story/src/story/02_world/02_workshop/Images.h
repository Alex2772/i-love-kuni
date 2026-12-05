#pragma once

#include <kn/Story.h>

/// The pictures of `02_world/02_workshop`: data/img/02_world/02_workshop/, prompts and layout hints: docs/art/02_world/02_workshop.md.
namespace story::img::workshop {

KN_IMAGE_DIR("02_world/02_workshop");

KN_IMAGE(sofa_quiet);       // a quiet evening side by side, he speaks in passing (ch2/Ignore)
// 6.0б «Сборы»: the clicker at the front door (kn::clicker)
KN_IMAGE(lazy_wakes);   // a whole page drawn as it is, horror ink: «лень» wakes up and walks after him (ch4Doubt)
// ch4Doubt: one page drawn whole (art/base/ch4/doubt_page), cut into its four panels
KN_IMAGE(doubt_sock);   // sits on the bed with a sock
KN_IMAGE(doubt_face);   // his face, lazy
KN_IMAGE(doubt_fall);   // tips over backwards onto the bed
KN_IMAGE(doubt_flat);   // lies flat on his back
KN_IMAGE(clicker_hall);   // the hall towards the green front door, Papik small from behind on the left: the fight's background
KN_IMAGE(foe_laziness);   // «лень»: the white brute of the «bigger fish» meme, maniac mask, nailed bat on his shoulder (cutout)
KN_IMAGE(clicker_hall_empty);    // clicker_hall with nobody in it: the clicker's background
KN_IMAGE(clicker_papik);         // him from clicker_hall, cut out (green screen), the same light
KN_IMAGE(clicker_papik_punch_right);   // the same canvas: his right fist thrown forward
KN_IMAGE(clicker_papik_punch_left);   // the same canvas: his left fist (the watch) thrown across at him
KN_IMAGE(clicker_kuni);          // her by the door of clicker_hall, cut out
KN_IMAGE(foe_laziness_windup);   // the clock ran out: the bat straight up over his head in both hands
KN_IMAGE(foe_laziness_swing);    // it comes down at you
KN_IMAGE(foe_laziness_impact);   // the nails in your face
KN_IMAGE(shy_doubts);            // «Заговорить с ней»: a whole drawn page of his doubts about Yara, b/w ink (ch4Yara)
KN_IMAGE(clicker_workshop);      // the workshop with nobody in it: the clicker «соц. неловкость»
KN_IMAGE(foe_awkward);           // «соц. неловкость»: the white «bigger fish» brute, a frozen cringe grin, sweat, a bow tie (cutout)
KN_IMAGE(foe_awkward_windup);    // the clock ran out: the open palm up over his head
KN_IMAGE(foe_awkward_swing);     // it comes down at you
KN_IMAGE(foe_awkward_impact);    // the palm in your face
KN_IMAGE(hall_door_kuni);         // she waits by the green front door, arms crossed: «так, я знаю этот взгляд»
KN_IMAGE(hall_door_kuni_stone);   // the same with a stony face after «Не. Не сегодня.» / «Кунь. Я не еду.»: «пизда рулю.»
// 4.4–4.5 the workshop, Yara
KN_IMAGE(workshop);   // Irina in front, Yara tiny in the background (the test: the player may miss her)
KN_IMAGE(irina_who);
KN_IMAGE(irina_kick);   // Irina alone on the left, arms crossed, turned to him: «по субботам — сюда» (kick)
KN_IMAGE(workshop_kuni);   // workshop + Kuni by the hood: she came along to check the «sister»
KN_IMAGE(irina_paint_back);   // 4.4: Irina at the hood, her back to him, «к тридцати…»
KN_IMAGE(irina_paint_still);   // the same, the airbrush stopped: no spray («Аэрограф замолкает», w13 c)
KN_IMAGE(papik_hood);   // 4.4: he alone at the hood, his face: «Капот я крашу третий месяц…» is his
KN_IMAGE(papik_paints);   // 4.5: he paints badly, too far from the metal
KN_IMAGE(yara_steps_in);   // 4.5: Yara walks over from her table, her hand on his: the lesson is hers
KN_IMAGE(hand_over_hand);
KN_IMAGE(yara_helmet);
KN_IMAGE(yara_blow);   // she blows on the paint, turns the helmet under the lamp
KN_IMAGE(yara_asks);   // «можно я завтра бокс возьму? своё доделать»
KN_IMAGE(helmet_ears);
KN_IMAGE(kuni_apron_hands);
KN_IMAGE(kuni_shoulder);   // her face over his shoulder, staring at the cat ears on Yara's helmet
KN_IMAGE(hands_shake);   // the gym seed: his hands tremble after «соц. неловкость», her finger points at them
// 4.6 the bumps
KN_IMAGE(car_lap);
KN_IMAGE(car_back);   // «Отступить»: she sits up beside him and buckles in
KN_IMAGE(car_back_gloom);   // manpu: the same, her sulk with gloom lines (her face when she is seated back)
KN_IMAGE(mirror_brow);
KN_IMAGE(mirror_brow_down);   // «Отступить»: the brow comes down, disappointed
// 4.7 the evening
KN_IMAGE(fireplace);
KN_IMAGE(fireplace_lean);   // 4.7: the almost-kiss before «жаль не настоящая»
KN_IMAGE(fireplace_empty);
KN_IMAGE(fireplace_papik);
KN_IMAGE(towel_smile);   // «Она улыбается»: a closed-lips smile under the gloom, the eyes don't smile
KN_IMAGE(towel_freeze_gloom);   // manpu: gloom hatching over her face after «Жаль не настоящая»
KN_IMAGE(cat_mantel);
KN_IMAGE(door_knock);
KN_IMAGE(door_knock_sweat);   // manpu: cold sweat at the door
KN_IMAGE(portrait_study);   // EveningPortrait: Kamori on the easel
KN_IMAGE(portrait_study_sketch);   // portrait_study with the open sketchbook of ch5/sketch_kuni on the side table (seed)
KN_IMAGE(study_sketchbook);   // the sketchbook of portrait_study_sketch up close, by «ты опять не про меня»
KN_IMAGE(study_sketchbook_shut);   // he slaps the sketchbook shut before Kuni shows up at the door
KN_IMAGE(study_draw_kamori);   // he pencils Kuni in the sketchbook, Kamori's canvas looms behind
KN_IMAGE(study_startle);   // her bell from the corridor: he snaps to the door, sweat drop
KN_IMAGE(study_rest_glance);   // 4.6б: tired after the airbrush, reaching for the shut sketchbook
KN_IMAGE(kuni_wet_door);
KN_IMAGE(kuni_wet_room);   // NotReal: behind her closed door, in her own room
KN_IMAGE(kuni_wet_door_close);   // close-up (ArtDensityTest)

}   // namespace story::img::workshop
