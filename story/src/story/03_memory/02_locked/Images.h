#pragma once

#include <kn/Story.h>

/// The pictures of `03_memory/02_locked`: data/img/03_memory/02_locked/, prompts and layout hints: docs/art/03_memory/02_locked.md.
namespace story::img::locked {

KN_IMAGE_DIR("03_memory/02_locked");

// 5.2 the key
KN_IMAGE(key);             // his key ring, one old copper key
KN_IMAGE(key_pocket);   // 5.2 «не твоё дело»: the ring with the key just out of his pocket
KN_IMAGE(door_hall);       // the corridor, Kuni in front of the locked door
KN_IMAGE(door_hall_day);   // door_hall by day («Запертая комната» is all day)
KN_IMAGE(door_hall_night);   // door_hall at night (5.4 Вера through the door)
KN_IMAGE(kuni_at_door);    // morning: she fell asleep on the floor against the door
KN_IMAGE(kuni_at_door_ear);   // the same, one ear turned to the door: she listens to his laugh
KN_IMAGE(door_open);       // the key turns, the door opens inwards, dust
KN_IMAGE(key_lock);          // the key in that lock, his hand on it: the player turns it (kn::interact, gesture::Stir)
KN_IMAGE(key_lock_turned);   // … turned
KN_IMAGE(key_lock_dark);          // key_lock with his black sleeve: the white cuff was not his shirt (w24 d)
KN_IMAGE(key_lock_turned_dark);   // … turned
KN_IMAGE(vera_room_kuni);  // the open room in the morning light, Kuni in the middle of it, touching nothing
// 5.2–5.3 the key and the room, wider (author 2026-12-01)
KN_IMAGE(toast_slow);         // he chews the toast, eyes down, avoiding her
KN_IMAGE(kuni_watch_wait);    // she leans on the island, chin on fists, waiting for his answer
KN_IMAGE(key_table);          // his hand puts the key ring down by the plate: «бряк»
KN_IMAGE(stairs_up);          // up the hall stairs: she runs ahead, he climbs slowly with the key
KN_IMAGE(kuni_hand_hover);    // her hand stops above the lipstick cup, not touching
KN_IMAGE(papik_threshold);    // he stands in the doorway of the room and does not come in
KN_IMAGE(candle_doorway);     // night: he steps in with a candle
KN_IMAGE(floor_kuni_listen);  // her face while he tells about Vera, ears down
KN_IMAGE(kuni_walks_away);    // «ок.»: she walks off down the corridor
KN_IMAGE(kuni_wash_cup);      // she washes one cup at the sink for a long time
KN_IMAGE(plaid_cover);        // morning: his hands lay the plaid over her shoulders
KN_IMAGE(kuni_at_door_wake);  // the keys wake her, the plaid on her shoulders
KN_IMAGE(floor_talk_day);     // «не твоё дело»: on the floor by the bed in daylight, no phone
KN_IMAGE(papik_wall);         // «открыть молча»: the door open, he with his back to the wall, she in the doorway
KN_IMAGE(sleeve_tug);         // night: her hand out of the door tugs his sleeve
// «Запертая комната» by day (author 2026-12-01)
KN_IMAGE(floor_talk_sweat_day);
KN_IMAGE(floor_talk_ask_day);
KN_IMAGE(floor_talk_close_day);
KN_IMAGE(floor_talk_down_day);
KN_IMAGE(floor_kuni_check_day);
KN_IMAGE(floor_kuni_listen_day);
KN_IMAGE(two_cups_low_day);
KN_IMAGE(two_cups_low_empty);   // two_cups_low_day with nobody at the edges: he is still in the corridor
KN_IMAGE(two_cups_taken_day);
KN_IMAGE(phone_close_day);
KN_IMAGE(sleeve_tug_day);
KN_IMAGE(door_hall_sit);
KN_IMAGE(papik_step_in);
// 5.3 Vera
KN_IMAGE(two_cups);        // two cups on the nightstand, one with lipstick
KN_IMAGE(two_cups_low);     // 5.3: the cups from the floor, «Чашки остаются на тумбочке. Пока.»
KN_IMAGE(two_cups_taken);   // 5.3: her hands take both cups away («Ответить»)
KN_IMAGE(hand_on_phone_close);   // close-up (ArtDensityTest)

}   // namespace story::img::locked
