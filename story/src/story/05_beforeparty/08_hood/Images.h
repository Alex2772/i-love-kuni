#pragma once

#include <kn/Story.h>

/// The pictures of `05_beforeparty/08_hood`: data/img/05_beforeparty/08_hood/, prompts and layout hints: docs/art/05_beforeparty/08_hood.md.
namespace story::img::hood {

KN_IMAGE_DIR("05_beforeparty/08_hood");

// the workshop route, before it: he gets ready in the mansion hall (Kuni's world); `_day` she quit, `_evening` she stayed
KN_IMAGE(leave_zip_day);         // he zips a dark jacket up in the middle of the hall
KN_IMAGE(leave_zip_evening);
KN_IMAGE(leave_keys_day);        // his hand snatches the keys off the shoe bench
KN_IMAGE(leave_keys_evening);
KN_IMAGE(leave_kuni_day);        // Kuni at the foot of the stairs, ears down: «опять уходишь?»
KN_IMAGE(leave_kuni_day_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(leave_kuni_evening);
KN_IMAGE(leave_kuni_evening_pink);   // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(leave_door_day);        // he at the green front door, looking back across the hall, silent
KN_IMAGE(leave_door_evening);

// the workshop route: Irina's workshop in Kuni's world (docs/locations/workshop)
KN_IMAGE(coop_day);           // she quit: the garage workshop from outside by day, the shutter up, she waves
KN_IMAGE(tank_day);            // her first order: a motorcycle tank on the bench
KN_IMAGE(tank_intro);          // her hands, the flames on the tank, close up
KN_IMAGE(tank_close);          // her hands, the flames on the tank
KN_IMAGE(talk_day);            // on the buckets by day: her life after the jump
KN_IMAGE(talk_day_peek_at_hood); // she looks at the hood after «страшно до усрачки.»
KN_IMAGE(irina_day_close);     // her face, the fear and the lightness
KN_IMAGE(coop_evening);        // she stayed: the same in the evening, she comes from work
KN_IMAGE(arrive_evening);      // the padlock, the office bag
KN_IMAGE(coveralls_evening);   // the coveralls over the blouse, «Работа» buzzing on the bench
KN_IMAGE(phone_off);           // her thumb switches the work phone off
KN_IMAGE(hood_evening);        // the hood in primer, both at it (the painting, shared)
KN_IMAGE(hood_sanding);        // his hands scuff the primer
KN_IMAGE(hood_irina_point);    // she at the hood, pointing: her lines of the sanding and the tape
KN_IMAGE(hood_masking);        // the tape along the edge
KN_IMAGE(paint_pour);          // the cherry paint into the gun
KN_IMAGE(spraying);            // he sprays, she commands
KN_IMAGE(run_close);           // a run of cherry paint on the edge
KN_IMAGE(run_fix);             // he lifts it with a brush tip while it is wet
KN_IMAGE(buckets_break);       // the break between coats
KN_IMAGE(irina_break_close);   // «а ты?»
KN_IMAGE(papik_break_close);   // he thinks
KN_IMAGE(phone_bench);         // Kuni~ buzzes on the bench
KN_IMAGE(hands_type);          // he answers with paint on his fingers, Irina over his shoulder
KN_IMAGE(guide_hands);         // the second coat: her hand over his on the gun
KN_IMAGE(clear_coat);          // the last coat
KN_IMAGE(reveal);              // the glossy hood, both silent
KN_IMAGE(handprint);           // her painted palm on his shoulder
KN_IMAGE(handprint_close);     // her grin up close: «не отстирается. носи.»
KN_IMAGE(gun_wash);            // she rinses the gun, he wipes his hands: «сутки не трогать»
KN_IMAGE(lock_up);             // the shutter's padlock at night: «в субботу?»
KN_IMAGE(sink_hands);          // at home, the water runs pink
KN_IMAGE(sink_kuni_door);      // Kuni in his shirt peeks into the bathroom: «ну чё, смывается?»
KN_IMAGE(sink_kuni_door_pink); // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(sink_shirt);          // he shows her Irina's handprint on his shirt
KN_IMAGE(sink_kuni_smile);     // her warm smile against the door frame
KN_IMAGE(sink_kuni_smile_pink); // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(sink_kuni_flat);      // 💀 fading: in the uniform, hands folded, an empty polite face
KN_IMAGE(sink_kuni_flat_pink); // KUNI_KEPT_PINK_HAIR twin
KN_IMAGE(phone_night);         // the hood's photo to mum, cherry on his fingers

// his photos in the chats (kn::minePhoto)
KN_IMAGE(photo_bar);          // to Barsuk: the bare barbell in Yara's gym (Week.cpp)
KN_IMAGE(photo_hood_half);    // to Kuni~: the hood half cherry (hoodKuni)
KN_IMAGE(photo_hood);         // to mum: the finished hood (hoodDone)

}   // namespace story::img::hood
