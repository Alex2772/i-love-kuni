#pragma once

#include <kn/Story.h>

/// The pictures of `03_memory/03_race`: data/img/03_memory/03_race/, prompts and layout hints: docs/art/03_memory/03_race.md.
namespace story::img::race {

KN_IMAGE_DIR("03_memory/03_race");

KN_IMAGE(two_cups_night);  // the same cups at deep night, one candle, no daylight
KN_IMAGE(floor_talk);      // night, the two of them on the floor of the room
KN_IMAGE(floor_talk_ask);   // 5.3: «Чё отвечать?», he holds the phone out to her
KN_IMAGE(floor_talk_down);   // closer, eyes on the floor: «…ну, я так решил» on its own page (w24 d)
KN_IMAGE(floor_talk_sweat);   // floor_talk, his shock at Vera's message
KN_IMAGE(floor_kuni_check);   // her face close, «а ты проверь»
KN_IMAGE(hand_on_phone);   // her hand on his hand on the phone, screen down
KN_IMAGE(floor_talk_close);   // close-up (ArtDensityTest)
KN_IMAGE(phone_bed_top);     // from above: on her back, the phone held up in both hands, eyes on its screen
KN_IMAGE(road);   // the road surface, tiled along the track
KN_IMAGE(sky);    // the space around, an equirectangular panorama
KN_IMAGE(kart);   // the paint of the karts, seen from above
KN_IMAGE(air);    // the alpha map of the rings of the air pocket (white = seen), tiled around them

}   // namespace story::img::race
