# Арт: 03_memory/02_locked

Картинки: `data/img/03_memory/02_locked/`, сцены: `story/src/story/03_memory/02_locked/`, список id: `story/src/story/03_memory/02_locked/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch5.md`.

Из `ch5.md`:

Сон, особняк. Дни в доме: тёплый свет, дождь за окнами; ночи: лампы и свечи. Мастерская: холодные лампы. POV Папика,
фансервис — целомудренная камера (ванная: пар, он на коленях спиной к зрителю, она одетая). Формат — `docs/art/README.md`.
Картинки: `data/img/03_memory/02_locked/`. Сцены — `story/src/story/03_memory/02_locked/`, сюжет — `docs/chapters/05-locked-room.md`.
Все экраны и записки пустые, текст рисует движок. Веры в кадре нет, только предметы (`docs/characters/vera/README.md`).

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK: the slim young man from the reference (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, brown eyes, tired calm face; black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, a thin plain gold chain necklace with NO pendant, a silver steel wristwatch on his LEFT wrist, a very thin delicate gold chain bracelet on his RIGHT wrist, black trousers
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; sleeveless black maid dress (bare arms, no sleeves, no cuffs) with a black bow, white frilled apron, white frilled headband, black stockings
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define KUNI_PUFF: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with SHORT PUFF SLEEVES ending in a white frill (bare forearms, no cuffs) and a black bow, white frilled apron, white frilled headband, black stockings

## 5.2 Дверь

### key
- gen: ref, 1216x832
- time: none
- refs: docs/locations/mansion/corridor.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up of a man's open palm (the silver steel wristwatch on his LEFT wrist) holding an old metal key ring with one old copper key with a worn oval head and a small plain leather tag with no writing. Behind it, out of focus, the long corridor from the first image with the burgundy runner and brass wall sconces with candles. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40

### key_pocket
5.2, ветка «не твоё дело», утро: «Он ничего не говорит. Достаёт ключ.» Ключ в ладони (`key`) стоял на трёх страницах подряд
(утро на кухне, вопрос у двери, это утро; story/tests/layout/RepeatedFrameTest.cpp): здесь он достаёт его из кармана.
- gen: ref, 1216x832
- time: day
- refs: key docs/characters/owner/papik-dream-full.png docs/locations/mansion/corridor.webp
- prompt: New panel for the same anime manga. {STYLE} A close side view at hip height: a man's LEFT hand (the silver steel wristwatch on this left wrist, the rolled black shirt sleeve) is pulling the old metal key ring with the one old copper key from the second image (worn oval head, the small plain leather tag with no writing) out of the front pocket of his black trousers; the key is half out of the pocket, caught between thumb and two fingers. Only his hip, the hand and the forearm are in the frame, no face. Behind, out of focus, the long corridor from the third image in soft grey morning daylight: the burgundy runner, white paneled doors, brass wall sconces not lit. {HANDS} {NOTEXT}
- purpose: он молча достаёт ключ (вышло: кольцо с ключом уже в пальцах, у бедра)
- avoid: 0.33 0.18 0.34 0.60

### door_hall
- gen: ref, 1216x832
- time: day
- refs: docs/locations/mansion/corridor.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Exactly the second-floor corridor from the first image seen from its west end looking east: burgundy carpet runner with a gold border, olive-brown damask walls, white panels, landscape paintings in gilt frames. On the right (south) wall, nearest the camera, is the shut dark wooden door of the guest room. {KUNI} stands in front of that closed door, seen from behind and the side, one small hand flat against the door, head lowered, ears drooping. Dusk grey light from the window at the end. Still, heavy. {HANDS} {NOTEXT}
- avoid: 0.55 0.30 0.30 0.55
- kuni: 0.64 0.45

### door_hall_day
`door_hall` при дневном свете: вся «Запертая комната» идёт днём (автор 2026-12-01: «004 должен быть день»).
- gen: edit door_hall
- time: day
- prompt: {EDIT_STYLE} The first image is the base: keep the corridor, the doors, the paintings, the carpet, the catgirl, her pose, her hand on the door and the framing exactly as they are. Change only the light: bright midday daylight floods in from the window at the far end of the corridor and lights the walls and the carpet, the wall sconces are switched off, no dusk, no orange evening tint, no gloom. Her hair stays dark navy-blue with sky-blue ends. {NOTEXT}
- avoid: 0.55 0.30 0.30 0.55
- kuni: 0.64 0.45

### door_hall_night
5.4 «Вера» сквозь дверь: «Ночь. Она так и сидит там, внутри. Он — в коридоре, спиной к косяку». Ночной коридор `door_hall`, но у двери не она (она в комнате), а он: сидит на полу спиной к косяку (ArtContinuity: время суток; на `door_hall` у двери стояла она).
- gen: edit door_hall
- refs: docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} The first image is the base: keep the corridor, the doors, the carpet, the sconces and the framing exactly as they are. Change two things. 1) It is late at night now: no daylight anywhere, the window at the end is dark blue night, the corridor is lit only by the warm dim wall sconces, deep soft shadows; a thin line of warm candle light shows under the closed door on the right. 2) Remove the catgirl maid completely (she is inside the room now). Instead the young man from the second image (dark chestnut-brown undercut hair, black shirt with rolled sleeves, black trousers) sits on the corridor floor right next to that closed door on the right, his back leaning against the door frame, knees drawn up, forearms on his knees, head tilted back against the frame, talking quietly towards the door, tired calm face. {HANDS} {NOTEXT}
- shows: ночь; он сидит на полу в коридоре спиной к косяку закрытой двери; под дверью свет
- time: night
- avoid: 0.55 0.30 0.30 0.55; 0.74 0.50 0.06 0.12
- papik: 0.79 0.57
### kuni_at_door
- gen: ref, 1216x832
- time: morning
- refs: door_hall docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: the same corridor and the same shut door. Change only this: it is morning and soft grey daylight comes from the end window; {KUNI} is now sitting on the floor with her back against the closed door, knees up, fast asleep with her head tipped on her shoulder, a thin blanket over her legs, ears relaxed, tail curled around her feet. Her small hand lies open on the carpet. {NOTEXT}
- avoid: 0.55 0.35 0.30 0.45
- kuni: 0.64 0.55

### kuni_at_door_ear
«Одно ухо повёрнуто к двери» (волна 3 D #16: на kuni_at_door уши одинаковые).
- gen: edit kuni_at_door
- time: morning
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: keep the corridor, the door, the light, the catgirl sitting against the door with her eyes closed, her pose and the framing exactly as they are. Change only her two cat ears, and make the difference obvious: her RIGHT-hand ear in the image (the one nearer the door frame) is rotated flat sideways, pointing horizontally to the right towards the door like the ear of a cat listening to a sound behind it, its pink inner side turned to the door; her other ear stands straight up and faces forward. Like a cat, one ear back, one ear forward. Eyes stay closed, a faint listening stillness on her face. Her uniform exactly as in the reference: short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs. {NOTEXT}
- shows: одно ухо повёрнуто к двери
- avoid: 0.55 0.35 0.30 0.45
- kuni: 0.64 0.55

### door_open
- gen: ref, 1216x832
- time: day
- refs: docs/locations/mansion/guest_vera.webp docs/locations/mansion/corridor.webp
- prompt: New panel for the same anime manga. {STYLE} View from the corridor of the second image through the now open door into the guest room from the first image: dusty rose damask walls, heavy dusty-pink curtains, the carved light bed with a beige-pink bedspread, a shaft of light with floating dust in the air. The door swings inwards, its old brass lock with the key still in it in the foreground. Nobody in the frame. Time stopped. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60

### key_lock
5.2, ветка «открыть»: ключ в замке той двери, его рука на нём; игрок сам проворачивает (`gesture::Stir`, полоборота).
- gen: ref, 1216x832
- time: day
- refs: door_open key docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga, the same door as in the first image. {STYLE} Close-up of the old brass lock plate on the closed white paneled door with the carved moulding, the old copper key from the second image (worn oval head, the small plain leather tag on its ring hanging down) is in the keyhole, its head standing upright, vertical. A man's right hand (shirt sleeve, the silver steel wristwatch is on his LEFT wrist, so not seen here) holds the head of the key between thumb and bent index finger, about to turn it. The brass door knob above. Soft daylight from the corridor. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60

### key_lock_turned
Кадр ключа (`gesture::Stir.frames`, меньше оборота — по прогрессу): ключ провёрнут, головка легла набок. Остаётся.
- frozen: выровнен по `key_lock` и вклеен в него только по ключу и руке (`tools/art/merge_frame.py data/img/03_memory/02_locked/key_lock.webp data/img/03_memory/02_locked/key_lock_turned.webp 0.4 0.25 0.6 0.6`): иначе комната дрожит при смене кадров
- gen: edit key_lock
- time: day
- prompt: {EDIT_STYLE} One change only: the key in the lock is turned a quarter turn clockwise, its head now lies horizontal, sideways, the man's hand turned with it, the wrist rotated. The leather tag swings. Keep exactly the same: the door, the lock plate, the knob, the light, the camera and the framing. {HANDS}
- avoid: 0.30 0.20 0.40 0.60

### key_lock_dark
`key_lock` с белой манжетой, а он у двери в чёрной рубашке (`door_hall`, reader review w18 d + автор w24 d): рукав чёрный.
- gen: edit key_lock
- time: day
- refs: docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} Change only his sleeve: the white shirt cuff at the right edge becomes the sleeve of his black shirt from the second image, rolled up to the middle of the forearm, so the forearm below it is bare skin up to the wrist. No white cuff, no white fabric anywhere on his arm. Keep exactly the same: the hand, the fingers, the key, the leather tag, the lock plate, the knob, the door, the light, the camera and the framing. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60

### key_lock_turned_dark
- frozen: выровнен по `key_lock_dark` и вклеен в него только по ключу и руке (`tools/art/merge_frame.py data/img/03_memory/02_locked/key_lock_dark.webp data/img/03_memory/02_locked/key_lock_turned_dark.webp 0.4 0.25 0.6 0.6`)
- gen: edit key_lock_turned
- time: day
- refs: docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} Change only his sleeve: the white shirt cuff at the right edge becomes the sleeve of his black shirt from the second image, rolled up to the middle of the forearm, so the forearm below it is bare skin up to the wrist. No white cuff, no white fabric anywhere on his arm. Keep exactly the same: the hand, the fingers, the key, the leather tag, the lock plate, the knob, the door, the light, the camera and the framing. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60

### vera_room_kuni
5.3: «Пыль висит в луче из окна. Куня стоит посреди комнаты и не трогает ничего.» Утро, в которое открыли дверь.
- gen: edit door_open
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: keep the guest room, the open door with the brass lock and key in the foreground, the bed, the chair with the linen, the curtains, the shaft of morning light with floating dust and the framing exactly as they are. Change only this: {KUNI_PUFF} (the girl from the second image, her uniform exactly as on it: short puffed black sleeves with a white frill at the shoulder, white collar with the black bow) now stands in the middle of the room on the parquet, small in the frame, right inside the shaft of light with the dust floating around her, seen from behind three-quarters, her arms held close to her body, hands not touching anything, ears a little lowered, tail still. {HANDS} {NOTEXT}
- time: morning
- avoid: 0.50 0.15 0.20 0.75
- kuni: 0.58 0.22

## 5.3 Вера

### two_cups
- gen: ref, 1216x832
- time: day
- refs: docs/locations/mansion/guest_vera.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up of the nightstand of the same guest room: two white porcelain cups on saucers, long cold and dusty, one with a faint dusty-rose lipstick mark on its rim; a thin film of dust in the shaft of window light, the carved light bed and dusty-pink bedspread out of focus behind. Nobody in the frame. {NOTEXT}
- avoid: 0.25 0.25 0.50 0.50

### two_cups_low
5.3, последняя полоса «Чашки остаются на тумбочке. Пока.»: тумбочка снизу, с пола, где они сидят. `two_cups_night` стоял
на этой полосе третью страницу подряд (story/tests/layout/RepeatedFrameTest.cpp).
- gen: edit 03_memory/03_race/two_cups_night
- time: night
- prompt: {EDIT_STYLE} New camera: the same nightstand, the same two dusty white cups on their saucers (one with the faint lipstick mark), the same burning candle, now seen from LOW down, from the floor beside the bed where two people sit: we look up at the edge of the nightstand top from below, the two cups stand on its edge against the dark ceiling and the dark curtained window, the candle flame warm behind them. The carved side of the nightstand fills the lower part of the frame. Deep night, warm candle light on the cups, cold blue darkness around. Nobody in the frame. {NOTEXT}
- avoid: 0.20 0.15 0.60 0.45

### two_cups_taken
5.3, «Ответить»: «Куня молча забирает обе чашки и уносит мыть.» Её руки берут обе чашки с тумбочки (`two_cups_night` стоял
тут третью страницу подряд, story/tests/layout/RepeatedFrameTest.cpp).
- gen: edit 03_memory/03_race/two_cups_night
- time: night
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} Keep the nightstand, the candle light, the bed behind and the framing. Change only this: two small slender girl's hands come in from the top right of the frame and lift both white cups off the nightstand at once, each hand holding one cup together with its saucer by the rim; the cups are a little above the nightstand top now, the faint lipstick mark still on the front cup. There are exactly TWO cups in the whole picture and both are in her hands: nothing is left on the nightstand except the candle and the dust rings where the saucers stood. Only her hands and bare forearms are in the frame, no face, no sleeves visible. {NOTEXT}
- avoid: 0.10 0.20 0.55 0.55

## 5.2–5.3 Ключ и комната, раскадровка шире (автор 2026-12-01: события не влезали в страницы)

### toast_slow
Хики-гома страницы завтрака: он доедает тост долго, глаза в тарелку, на неё не смотрит (было плашкой «Он доедает тост. Долго.»).
- purpose: он тянет время, не отвечает
- gen: edit 01_meeting/03_list/papik_kitchen
- time: morning
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base: keep the man, his face, hair, black shirt, gold chain, the kitchen behind him, the morning light and the framing. Change only this: he holds a half-eaten slice of toast near his mouth in his right hand and slowly chews, his eyes cast down and to the side at the table, avoiding the eyes of someone in front of him; a heavy, closed, evasive face. A few crumbs on his fingers. {HANDS} {NOTEXT}
- shows: тост у рта; взгляд вниз
- avoid: 0.35 0.03 0.30 0.50
- papik: 0.50 0.22

### kuni_watch_wait
Она ждёт ответа: подбородок на кулаках, смотрит на него (пауза вместо «Долго.»).
- purpose: она ждёт, пока он жуёт
- gen: edit 01_meeting/01_rain/kitchen_maid
- time: morning
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The first image is the base: keep the kitchen, the island, the grey rainy morning light, the catgirl's face, hair, ears, maid dress and the framing. Change only her pose: she now leans forward over the oak island on her elbows, her chin propped on both small fists, and stares patiently and pointedly to the right of the picture (at someone sitting there), ears pricked forward, tail raised behind her with its tip curled, lips pressed in a small knowing line. {HANDS} {NOTEXT}
- avoid: 0.38 0.12 0.26 0.45
- kuni: 0.50 0.40

### key_table
Мэкури-гома: он кладёт ключ на стол рядом с тарелкой, «бряк» (было «Потом достаёт из кармана ключ»).
- purpose: ответ без слов: ключ на столе
- gen: ref, 1216x832
- time: morning
- refs: key docs/locations/mansion/kitchen.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up at table height on the long scrubbed oak kitchen island of the second image in grey rainy morning light: a white plate with toast crumbs and a cup of tea stand on the wood, and a man's LEFT hand (the silver steel wristwatch on this left wrist, the rolled black shirt sleeve) has just put down the old metal key ring with the one old copper key from the first image (worn oval head, small plain leather tag with no writing) beside the plate, his fingers still touching the ring. Thin black manga motion lines: a small impact burst where the key hits the wood. The kitchen behind out of focus. {HANDS} {NOTEXT}
- shows: ключ на столе; тарелка с крошками
- avoid: 0.30 0.35 0.40 0.40

### stairs_up
Дорога от кухни к двери (межпанелье: был скачок «завтрак → она уже у двери»). Они ПОДНИМАЮТСЯ: она взбегает вперёд, он идёт медленно, ключ в руке (автор 2026-12-01: на первой версии они спускались).
- purpose: они поднимаются: она торопится, он тянет
- gen: ref, 1216x832
- time: day
- refs: docs/locations/mansion/hall.webp docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png key
- prompt: New panel for the same anime manga. {STYLE} The white marble staircase of the entrance hall of the first image that curves up along the right wall, seen from the BOTTOM of the stairs looking UP the flight, bright daylight from the hall windows. Both people are going UP the stairs, away from the camera. {KUNI_PUFF} (the girl of the second image) is high up near the top landing, running upwards two steps at a time, her back to us, glancing back down over her shoulder with an impatient bright look, tail swinging. In the near foreground, on the lowest steps, {PAPIK} (the man of the third image) is seen from behind and a little from the side, climbing up slowly, one hand on the banister, shoulders down, head lowered, the old key ring from the fourth image hanging from his LEFT hand. Clearly upward movement: the steps rise away from the viewer. {HANDS} {NOTEXT}
- avoid: 0.45 0.05 0.35 0.45; 0.10 0.40 0.40 0.60
- kuni: 0.65 0.20
- papik: 0.30 0.50

### kuni_hand_hover
«Только ничего не трогай»: её рука тянется к чашке со следом помады и замирает в сантиметре.
- purpose: она хочет тронуть и не трогает
- gen: edit two_cups
- time: day
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: keep the nightstand, the two dusty white cups on saucers, the faint lipstick mark, the shaft of window light and the framing. Change only this: a small slender girl's right hand comes in from the right edge of the frame (the black puff sleeve with its white frill just visible at the very edge, bare forearm) and reaches towards the cup with the lipstick mark, stopped a finger's width above its rim, the fingers slightly curled back, not touching. {HANDS} {NOTEXT}
- shows: рука над чашкой не касается
- avoid: 0.25 0.25 0.55 0.50

### papik_threshold
Он не входит: из комнаты на дверной проём, он на пороге, рука на косяке.
- purpose: он стоит на пороге и не заходит
- gen: edit papik_step_in
- prompt: {EDIT_STYLE} The first image is the base: keep the room, the door wall, the open door, the corridor behind it, the daylight patches, the bed, the cups, the camera and the man's face, hair and clothes exactly as they are; no window appears in the frame. Change only his pose: he stands in the doorway on the CORRIDOR side of the threshold, not stepping in, one hand on the door frame, eyes on the floor of the room, jaw tight. {HANDS} {NOTEXT}
- time: day
- avoid: 0.38 0.10 0.25 0.80
- papik: 0.50 0.30

### candle_doorway
Ночь, тот же проём: он сам принёс свечу (было плашкой «Свечу он принёс сам»).
- purpose: ночью он приходит со свечой
- gen: edit papik_threshold
- time: night
- prompt: {EDIT_STYLE} The first image is the base: keep the room, the door, the camera and the man exactly as they are. Change two things. 1) It is late night: no daylight, the window is dark, the room is almost black, the corridor behind him dim with one far sconce. 2) He now holds a single lit white candle in a small brass holder in his right hand at chest height, its warm orange glow lighting his face from below; his eyes look into the room at someone sitting on the floor, and he is stepping over the threshold now. {HANDS} {NOTEXT}
- avoid: 0.38 0.10 0.25 0.80
- papik: 0.50 0.30

### floor_kuni_listen
Она слушает его рассказ: крупно, уши опущены, взгляд в пол (реакция между репликами про Веру).
- purpose: её реакция на рассказ
- gen: edit 03_memory/03_race/floor_kuni_check
- time: night
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The first image is the base: keep the catgirl, her face, hair, ears, choker with the bell, the candlelit room and the framing. Change only her expression and gaze: she is quietly listening now, looking down and to the left at the floor, not at the viewer; her cat ears lowered sideways, her eyes soft and sad, her lips closed, no fang, no smile. {NOTEXT}
- avoid: 0.25 0.10 0.50 0.70
- kuni: 0.50 0.42

### kuni_walks_away
«Не твоё дело» — «ок.»: она уходит по коридору, спиной, хвост опущен.
- purpose: она уходит, обиделась
- gen: edit door_hall
- time: day
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: keep the corridor, the shut door, the light and the framing. Change only the catgirl: she has turned away from the door and walks away down the corridor towards its far end and the stairs, her back to the camera, smaller in the frame now, about a third of the way down the runner; her tail hangs low, her ears are flat back, her hands fisted at her sides. Nobody at the door. {NOTEXT}
- avoid: 0.40 0.30 0.20 0.45
- kuni: 0.50 0.45

### kuni_wash_cup
«Он слышит, как она моет одну и ту же чашку очень долго»: она у мойки, одна чашка под краном.
- purpose: она моет одну чашку, долго
- gen: ref, 1216x832
- time: day
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} The kitchen of the first image, the north side: the wide white ceramic sink with the brass tap under the window, grey daylight. {KUNI_PUFF} (the girl of the second image) stands at the sink, seen from behind and a little from the side, washing one single white cup under the thin running stream of the tap, slowly, both hands around it, her face in profile with an unfocused, hurt stare at nothing; ears down, tail hanging still. The rest of the dishes stand washed and dry in the rack beside her. {HANDS} {NOTEXT}
- avoid: 0.40 0.15 0.30 0.70
- kuni: 0.55 0.30

### plaid_cover
Утро: он укрывает её пледом (было плашкой). Плед тот же, бежевый, с ручки двери (ch5 kuni_plaid_door).
- purpose: он укрывает её пледом
- gen: edit kuni_at_door
- time: morning
- refs: docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} The first image is the base: keep the corridor, the door, the soft grey morning light, the sleeping catgirl, her pose, her closed eyes and the framing. Change only this: a man's two hands (the black shirt sleeves rolled to the elbows, the silver steel wristwatch on his LEFT wrist, as on the man of the second image) come in from the top left and gently lay a soft folded beige plaid blanket over her shoulders, tucking it around her. She keeps sleeping. {HANDS} {NOTEXT}
- has: plaid
- avoid: 0.55 0.35 0.30 0.45
- kuni: 0.64 0.55

### kuni_at_door_wake
Бряк ключей будит её: глаза приоткрыты, смотрит на него снизу, плед на плечах.
- purpose: она просыпается от звона ключей
- gen: edit plaid_cover
- time: morning
- prompt: {EDIT_STYLE} The first image is the base: keep the corridor, the door, the light, the plaid over her shoulders and the framing. Change only this: the man's hands are gone from the frame; the catgirl has just woken, her eyes half-open and blinking, looking up and to the left at someone standing over her (off frame), one ear twitching up, her head lifted from her shoulder. {NOTEXT}
- has: plaid
- avoid: 0.55 0.35 0.30 0.45
- kuni: 0.64 0.55

### floor_talk_day
«Не твоё дело»: днём они сидят на полу у кровати, не касаясь, телефона нет (floor_talk — ночь, свеча).
- purpose: они сидят рядом весь день
- gen: edit 03_memory/03_race/floor_talk
- time: day
- prompt: {EDIT_STYLE} The first image is the base: keep the guest room, the bed, both people, their poses, faces and clothes and the framing. Change two things. 1) It is daytime: soft neutral warm daylight from the curtained window fills the room, a shaft of light with floating dust, no candle anywhere, no phone glow; the colours of both people stay exactly as in the first image: her hair dark navy-blue with sky-blue ends, his hair dark chestnut-brown. 2) The man holds nothing: his phone is gone, his hands rest empty on his knees. {HANDS} {NOTEXT}
- avoid: 0.30 0.10 0.45 0.85
- papik: 0.36 0.24
- kuni: 0.72 0.33

### papik_wall
«Открыть молча»: дверь открыта, он отошёл и стоит спиной к стене коридора, отвернувшись; она в проёме (было плашкой).
- purpose: он открыл и отошёл к стене, внутрь не смотрит
- gen: edit door_hall
- time: day
- refs: docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} The first image is the base: keep the corridor, the carpet, the walls, the light and the camera. Change this: the door of the guest room on the right now stands open inwards, warm dusty-pink light with floating dust spills from the room onto the runner; the catgirl stands in the open doorway, half turned back towards the corridor. {PAPIK} (the man of the second image) stands a step away from the door with his back pressed flat against the corridor wall, arms crossed, his head turned away from the open door towards the camera side, eyes down. {HANDS} {NOTEXT}
- avoid: 0.55 0.30 0.30 0.55
- kuni: 0.64 0.45

### sleeve_tug
«Открыть молча», ночь: дверь скрипит, её рука из проёма тянет его за рукав (было плашкой «Куня молча тянет его за рукав»).
- purpose: она зовёт его внутрь без слов
- gen: edit door_hall_night
- time: night
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: keep the night corridor, the sconces, the man sitting on the floor with his back to the door frame and the framing. Change only this: the door beside him has opened a little inwards, warm candle light spills out of the gap onto the carpet, and a small slender girl's hand (black puff sleeve with a white frill, bare forearm) reaches out of the gap and holds the rolled black sleeve of his shirt at the elbow, tugging it; he turns his head up towards the gap, surprised. {HANDS} {NOTEXT}
- avoid: 0.55 0.30 0.30 0.55
- papik: 0.79 0.57

## 5.3 Вера днём (автор 2026-12-01)

### floor_talk_sweat_day
Дневной `floor_talk_sweat`: вся «Запертая комната» идёт днём (автор 2026-12-01: «был день, а стал внезапно ночь»). Его шок от сообщения.
- gen: edit 03_memory/03_race/floor_talk_sweat
- time: day
- prompt: {EDIT_STYLE} The first image is the base: keep everything exactly as it is — the room, the people, their faces, poses, clothes, the objects, the camera and the framing. Change only the light: it is a bright overcast afternoon now, soft neutral daylight from the curtained windows fills the room, the candle is gone together with its warm glow, no night darkness and no blue night tint anywhere. The colours of the people stay exactly the same: her hair dark navy-blue with sky-blue ends, his hair dark chestnut-brown. {NOTEXT}
- avoid: 0.30 0.10 0.45 0.85
- papik: 0.36 0.20
- kuni: 0.63 0.28

### floor_talk_ask_day
Дневной `floor_talk_ask`: вся «Запертая комната» идёт днём (автор 2026-12-01: «был день, а стал внезапно ночь»). «Чё отвечать?»
- gen: edit 03_memory/03_race/floor_talk_ask
- time: day
- prompt: {EDIT_STYLE} The first image is the base: keep everything exactly as it is — the room, the people, their faces, poses, clothes, the objects, the camera and the framing. Change only the light: it is a bright overcast afternoon now, soft neutral daylight from the curtained windows fills the room, the candle is gone together with its warm glow, no night darkness and no blue night tint anywhere. The colours of the people stay exactly the same: her hair dark navy-blue with sky-blue ends, his hair dark chestnut-brown. {NOTEXT}
- has: bell
- avoid: 0.30 0.10 0.45 0.85; 0.32 0.07 0.10 0.18; 0.66 0.17 0.08 0.15
- papik: 0.37 0.16
- kuni: 0.69 0.25

### floor_talk_close_day
Дневной `floor_talk_close`: вся «Запертая комната» идёт днём (автор 2026-12-01: «был день, а стал внезапно ночь»). Его лицо крупно.
- gen: edit 03_memory/03_race/floor_talk_close
- time: day
- prompt: {EDIT_STYLE} The first image is the base: keep everything exactly as it is — the room, the people, their faces, poses, clothes, the objects, the camera and the framing. Change only the light: it is a bright overcast afternoon now, soft neutral daylight from the curtained windows fills the room, the candle is gone together with its warm glow, no night darkness and no blue night tint anywhere. The colours of the people stay exactly the same: her hair dark navy-blue with sky-blue ends, his hair dark chestnut-brown. {NOTEXT}
- avoid: 0.166 0.100 0.834 0.900
- papik: 0.500 0.386

### floor_talk_down_day
Дневной `floor_talk_down`: вся «Запертая комната» идёт днём (автор 2026-12-01: «был день, а стал внезапно ночь»). «…ну, я так решил».
- gen: edit 03_memory/03_race/floor_talk_down
- time: day
- prompt: {EDIT_STYLE} The first image is the base: keep everything exactly as it is — the room, the people, their faces, poses, clothes, the objects, the camera and the framing. Change only the light: it is a bright overcast afternoon now, soft neutral daylight from the curtained windows fills the room, the candle is gone together with its warm glow, no night darkness and no blue night tint anywhere. The colours of the people stay exactly the same: her hair dark navy-blue with sky-blue ends, his hair dark chestnut-brown. {NOTEXT}
- avoid: 0.55 0.10 0.40 0.80
- papik: 0.70 0.40

### floor_kuni_check_day
Дневной `floor_kuni_check`: вся «Запертая комната» идёт днём (автор 2026-12-01: «был день, а стал внезапно ночь»). Её лицо крупно, взгляд на него.
- gen: edit floor_talk_day
- refs: docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png
- time: day
- prompt: {EDIT_STYLE} The first image is the base: the same guest room in the same soft daylight, the same man and the same catgirl sitting side by side on the floor against the bed. Change the shot into a closer shot of the catgirl: her head and shoulders take the right two thirds of the frame. She is NOT alone (author 2026-12-01: he vanished from the close-ups): the man sits right next to her on the left, his shoulder, upper arm and the side of his black shirt fill the LEFT edge of the frame, cut by the frame edge, his face out of the frame. she sits UPRIGHT and straight, kneeling on the floor in seiza, her back straight against the bed, shoulders level and square to the camera, her body and head NOT tilted or leaning (author 2026-12-01: she sat crooked); only her head is turned a little to the left towards him, and she looks him straight in the eye, chin slightly up, a small fang showing in a barely-there challenging half-smile, ears up, a faint blush. Her face exactly as in the second image, dark navy-blue hair with sky-blue ends, blue eyes, black choker with the small golden bell. Her uniform exactly as in the third image: short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs. {NOTEXT}
- avoid: 0.40 0.10 0.45 0.70
- kuni: 0.62 0.40

### floor_kuni_listen_day
Дневной `floor_kuni_listen`: вся «Запертая комната» идёт днём (автор 2026-12-01: «был день, а стал внезапно ночь»). Она слушает.
- gen: edit floor_talk_day
- refs: docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png
- time: day
- prompt: {EDIT_STYLE} The first image is the base: the same guest room in the same soft daylight, the same man and the same catgirl sitting side by side on the floor against the bed. Change the shot into a closer shot of the catgirl: her head and shoulders take the right two thirds of the frame. She is NOT alone (author 2026-12-01: he vanished from the close-ups): the man sits right next to her on the left, his shoulder, upper arm and the side of his black shirt fill the LEFT edge of the frame, cut by the frame edge, his face out of the frame. she listens to him with a quiet sad face, eyes lowered a little, ears slightly down. Her face exactly as in the second image, dark navy-blue hair with sky-blue ends, blue eyes, black choker with the small golden bell. Her uniform exactly as in the third image: short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs. {NOTEXT}
- avoid: 0.40 0.10 0.45 0.70
- kuni: 0.62 0.40

### two_cups_low_day
Дневной `two_cups_low`: вся «Запертая комната» идёт днём (автор 2026-12-01: «был день, а стал внезапно ночь»). Чашки с пола.
- gen: edit two_cups_low
- time: day
- prompt: {EDIT_STYLE} The first image is the base: keep everything exactly as it is — the room, the people, their faces, poses, clothes, the objects, the camera and the framing. Change only the light: it is a bright overcast afternoon now, soft neutral daylight from the curtained windows fills the room, the candle is gone together with its warm glow, no night darkness and no blue night tint anywhere. The colours of the people stay exactly the same: her hair dark navy-blue with sky-blue ends, his hair dark chestnut-brown. {NOTEXT}
- avoid: 0.20 0.15 0.60 0.45

### two_cups_low_empty
`two_cups_low_day` без людей по краям: «Открыть молча», он ещё в коридоре, она одна в комнате (автор 2026-12-01: «откуда колено? папика ещё нет в комнате»).
- purpose: чашки, пока он рассказывает из-за двери; в комнате никого рядом с тумбочкой
- gen: edit two_cups_low_day
- time: day
- prompt: {EDIT_STYLE} The first image is the base: keep the low camera, the nightstand, the two cups (one with lipstick), the curtains, the light and the framing exactly as they are. Change only this: remove the dark shapes at the left and right edges of the frame (a person's knee and shoulder): there is NOBODY next to the nightstand, only the empty room continues there — the wall wainscoting on the left behind the curtain, the carved bed foot on the right. {NOTEXT}

### two_cups_taken_day
Дневной `two_cups_taken`: вся «Запертая комната» идёт днём (автор 2026-12-01: «был день, а стал внезапно ночь»). Её руки забирают чашки.
- gen: edit two_cups_taken
- time: day
- prompt: {EDIT_STYLE} The first image is the base: keep everything exactly as it is — the room, the people, their faces, poses, clothes, the objects, the camera and the framing. Change only the light: it is a bright overcast afternoon now, soft neutral daylight from the curtained windows fills the room, the candle is gone together with its warm glow, no night darkness and no blue night tint anywhere. The colours of the people stay exactly the same: her hair dark navy-blue with sky-blue ends, his hair dark chestnut-brown. {NOTEXT}
- avoid: 0.10 0.20 0.55 0.55

### phone_close_day
Дневной `phone_close`: вся «Запертая комната» идёт днём (автор 2026-12-01: «был день, а стал внезапно ночь»). Телефон крупно.
- gen: edit 02_world/05_second_week/phone_close
- time: day
- prompt: {EDIT_STYLE} The first image is the base: keep everything exactly as it is — the room, the people, their faces, poses, clothes, the objects, the camera and the framing. Change only the light: it is a bright overcast afternoon now, soft neutral daylight from the curtained windows fills the room, the candle is gone together with its warm glow, no night darkness and no blue night tint anywhere. The colours of the people stay exactly the same: her hair dark navy-blue with sky-blue ends, his hair dark chestnut-brown. {NOTEXT}
- avoid: 0.300 0.000 0.475 1.000
- screen: 0.3267 -0.2651 0.4092 1.5607

### sleeve_tug_day
Она затаскивает его в комнату («скри-ип», «Открыть молча» днём). Автор 2026-12-01: первая версия — маленькая фигурка за дверью, не видно, что она тянет; нужен средний план, где тянет явно. Автор 2026-12-02: дверь Веры тёмно-коричневая, как в door_hall_sit, не белая; в проёме — стена коридора напротив, не глубина коридора; Папик сидит в самом проёме, не в комнате.
- purpose: она сама зовёт его внутрь: тянет за рукав из открытой двери
- gen: ref, 1216x832
- time: day
- refs: data/img/03_memory/02_locked/papik_threshold.webp docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png data/img/03_memory/02_locked/door_hall_sit.webp
- prompt: New panel for the same anime manga. {STYLE} The camera is INSIDE the dusty-rose guest room of the first image (its pink walls, white wainscot, parquet; take only the room from it, NOT its view through the door), low, a few steps from the door, facing the doorway STRAIGHT ON. SPATIAL LAYOUT, important: the door is in the side wall of a narrow corridor, so through the open doorway we see only the OPPOSITE WALL of the corridor, about two metres away, flat and parallel to the picture plane, filling the whole doorway: olive-green damask wallpaper above a white wainscot, one unlit brass sconce on it, a strip of the burgundy runner on the corridor floor at the bottom of the doorway. NO depth through the doorway: no long corridor running away, no vanishing point, no far window, no other doors. The door is the DARK BROWN varnished wooden paneled door of the fourth image, dark brown wood on both faces, NOT white; it has swung INTO the room and stands open against the pink wall at the left of the doorway. {PAPIK} (the man of the third image) sits ON THE THRESHOLD, IN the doorway itself, framed by the door frame: he was sitting there on the floor against the jamb, knees up; now he is being pulled, his body twisting towards the room, one hand on the floor of the threshold, his other arm stretched out towards her, surprised wide eyes looking up at her. Inside the room, a step from the doorway, {KUNI_PUFF} (the girl of the second image), in profile, leans back with her whole weight, heels braced on the parquet, both small hands gripping the rolled black sleeve of his shirt at the forearm, pulling him in; tail up, a determined pouting profile. Thin black manga motion lines along the pull, from the doorway into the room. {HANDS} {NOTEXT}
- avoid: 0.36 0.38 0.56 0.52
- kuni: 0.77 0.43
- papik: 0.46 0.52

### door_hall_sit
«Открыть молча», днём: он сидит на полу в коридоре спиной к косяку закрытой двери, она внутри (дневной `door_hall_night`).
- gen: edit door_hall_night
- time: day
- prompt: {EDIT_STYLE} The first image is the base: keep the corridor, the doors, the carpet, the man sitting on the floor with his back against the door frame, his pose and the framing exactly as they are. Change only the light: it is daytime, bright soft daylight from the window at the end of the corridor, the sconces unlit, no night darkness, no line of light under the door. His hair stays dark chestnut-brown. {NOTEXT}
- avoid: 0.55 0.30 0.30 0.55; 0.74 0.50 0.06 0.12
- papik: 0.79 0.57

### papik_step_in
Днём он всё-таки заходит: переступает порог, смотрит на неё на полу (вместо ночного `candle_doorway`).
- purpose: он входит в комнату
- gen: ref, 1216x832
- refs: docs/locations/mansion/guest_vera.webp docs/locations/mansion/corridor.webp docs/characters/owner/papik-dream-full.png
- time: day
- prompt: New panel for the same anime manga. {STYLE} The dusty-rose guest room of the first image, seen from the window wall: the windows are behind the camera, no window in the frame. Keep the room, the door wall, the open door, the corridor behind it, the daylight from behind the camera, the camera and the man's face, hair and clothes exactly as they are; no window appears in the frame. Change only his pose: he has stepped over the threshold into the room now, one foot on the parquet inside, his hand letting go of the door frame, his eyes lowered to someone sitting on the floor by the bed (off frame, lower left), a tired resigned face. {HANDS} {NOTEXT}
- avoid: 0.38 0.10 0.25 0.80
- papik: 0.50 0.30

## Крупные планы (story/tests/art/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### hand_on_phone_close
Крупный план `hand_on_phone` для 03_memory/02_locked/Vera.cpp:225: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp). Кусок тот же, что у `phone_close`.
- gen: closeup 03_memory/03_race/hand_on_phone 0.2425 0.2873 0.7575 0.2915
- time: none
- avoid: 0.010 0.000 0.660 1.000
- prompt: the same as the first image.
