# Арт: глава 5 «Запертая комната»

Сон, особняк. Дни в доме: тёплый свет, дождь за окнами; ночи: лампы и свечи. Мастерская: холодные лампы. POV Папика,
фансервис — целомудренная камера (ванная: пар, он на коленях спиной к зрителю, она одетая). Формат — `docs/art/README.md`.
Картинки: `data/img/ch5/`. Сцены — `story/src/story/ch5/*.cpp`, сюжет — `docs/chapters/05-locked-room.md`.
Все экраны и записки пустые, текст рисует движок. Веры в кадре нет, только предметы (`docs/characters/vera/README.md`).

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK: the slim young man from the reference (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, brown eyes, tired calm face; black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, a thin plain gold chain necklace with NO pendant, a silver steel wristwatch on his LEFT wrist, a very thin delicate gold chain bracelet on his RIGHT wrist, black trousers
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; sleeveless black maid dress (bare arms, no sleeves, no cuffs) with a black bow, white frilled apron, white frilled headband, black stockings
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible
- define IRINA: Irina, a 31-year-old woman, exactly the woman of the Irina reference images (docs/characters/irina): dark chestnut-brown hair with the LEFT temple cleanly shaved (a very short buzzed undercut on her left side, the scalp visible, a crisp edge), the rest of the hair swept over to her right side and braided into one long loose braid hanging over her right shoulder down to her chest, no grey hair, no glasses, a small stud earring, brown eyes, straight nose and brows, light shadows under the eyes, a calm wry half-smile
- define IRINA_WORK: burnt-orange work coveralls with the sleeves rolled up over a light t-shirt, small paint specks, worn grey sneakers, no respirator anywhere on her

## 5.1 Утро после «Невидимки»

### study_choker
- gen: ref, 1216x832
- time: morning
- refs: docs/locations/mansion/study.webp docs/characters/kuni/kuni-maid.png docs/props/oracle/oracle.webp
- prompt: New panel for the same anime manga. {STYLE} Morning grey rain light. Exactly the study from the first image: dark wooden panelling, tall arched windows with rain, and by the nearer right window the dark wooden cabinet with the brass Oracle automaton, exactly the Oracle from the reference docs/props/oracle/oracle.webp: a brass automaton with NO glass dome (the brass gears on top are open), two round glass bulbs on curved brass arms at the front, ONE wide horizontal paper slot in the front, a lever on its right side. On the cabinet top next to the Oracle lies a neatly folded black maid uniform from the second image: the folded white frilled apron on top of the black dress, the white frilled headband, and on top of everything a black velvet choker with a small golden bell. Nobody in the frame. Quiet, a little sad. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40

### kitchen_shirt
- gen: ref, 1216x832
- time: morning
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-shirt.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} Rainy morning. Exactly the kitchen from the first image. At the kitchen island stands the petite catgirl from the second image, wearing only the same oversized black men's shirt as in the second image, reaching to her knees, sleeves rolled, bare feet, NO maid uniform, NO choker, NO bell; the same long dark navy-blue hair with lighter blue ends, blue cat ears, small fang, blue tail. She holds a steaming cup of tea in both hands and looks at the viewer sleepily with guilt, as if she has been caught. Chaste, cosy. {HANDS} {NOTEXT}
- avoid: 0.30 0.10 0.40 0.60; 0.36 0.39 0.05 0.09
- kuni: 0.39 0.44
- bell: none

### kitchen_shirt_tail
«Куня… жопу прикрой» (5.1, ночь «коснуться»): хвост встал трубой и задрал подол его рубашки сзади. В своей одежде у неё
вырез под хвост, в рубашке выреза нет, хвост выходит из-под подола. Ракурс `kitchen_shirt`. Манпу «!» и румянец
нарисованы, не Fx. Хвост — вопросиком, как у довольной кошки (автор: дуга «косая», линейка «слишком вертикальная»;
двухшаговая правка рисовала хвост через дырку — одна правка от `kitchen_shirt`).
- gen: edit kitchen_shirt
- time: morning
- prompt: {EDIT_STYLE} The first image is the base: keep the kitchen, the rainy window, the catgirl in the black shirt with her tea, her pose and the framing exactly as they are. Change only this: her blue cat tail suddenly shoots up behind her back, the same thin tail as in the first image, shaped like the raised tail of a happy cat: it rises almost vertically and its tip hooks over at the top like a shepherd's crook, high above her shoulder, clearly visible against the wall behind her. The tail comes out from UNDER the bottom hem of the shirt at the back (the shirt has no hole for the tail), so the whole back half of the shirt is lifted by the tail up to her waist and hangs draped over the base of the tail like a tent; the hem at her side runs steeply up from the front of her thigh to her waist at the back, so her thigh, hip and the curve of her bottom are bare at the side. The tail is clearly seen going under the lifted hem, not through any opening in the fabric. Her face: wide startled eyes, a strong blush across her cheeks, a small open mouth, her cat ears stand up. Add classic hand-drawn manga surprise marks: a few short sharp black emphasis strokes radiating from her head and one small hand-inked exclamation mark floating just above her head. Her hair keeps exactly its dark navy-blue colour with lighter blue ends. {HANDS} No text and no letters other than that one exclamation mark, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- avoid: 0.30 0.10 0.40 0.60
- kuni: 0.39 0.44
- bell: none

### kitchen_shirt_sweat
Манпу к «Ага. Вижу.» (5.1): её поймали на «постирала форму» (волна 7 D: лицо спокойное). Вариант `kitchen_shirt`.
- gen: edit kitchen_shirt
- time: morning
- prompt: {EDIT_STYLE} The first image is the base: keep the kitchen, the rainy window, the catgirl in the black shirt with her tea, her pose and the framing exactly as they are. Add only classic manga embarrassment marks: one big clear sweat drop on the side of her head next to her cat ear, a faint blush, and her eyes glance sideways away from the viewer, caught lying; her mouth a small wobbly line. Her hair keeps exactly its dark navy-blue colour with lighter blue ends. {HANDS} {NOTEXT}
- avoid: 0.30 0.10 0.40 0.60
- kuni: 0.37 0.42

### kitchen_shirt_cat
«Кот на подоконнике медленно поворачивает голову. К ней.» (5.1, ночь «дунуть в ухо»): кот — ритм шутки, его видно.
- gen: edit kitchen_shirt
- refs: docs/characters/cat/cat.png
- prompt: {EDIT_STYLE} The first image is the base: keep the kitchen, the catgirl in the black shirt with the cup, her pose, the table and the framing exactly as they are. Change only this: on the sill of the big sash window at the back sits the golden Bengal cat from the second image (golden coat with dark rosettes, green eyes), sitting upright, his head slowly turned towards the girl, looking at her with a flat knowing stare. The cat is clearly visible, about the size of a cat at that distance. {NOTEXT}
- has: cat
- time: morning
- avoid: 0.30 0.25 0.30 0.50
- kuni: 0.37 0.38

### kitchen_shirt_bell
`kitchen_shirt` после чокера (5.1): он застегнул его сам или она сама, дальше колокольчик у неё на шее (автор: Morning.cpp, «спасибо, ■■■■~»).
- gen: edit kitchen_shirt
- refs: docs/characters/kuni/kuni-maid.png
- time: morning
- has: bell
- prompt: {EDIT_STYLE} The first image is the base: keep the kitchen, the rainy window, the catgirl in the oversized black men's shirt with her tea, her pose, her face, her hair and the framing exactly as they are. Add only this: around her neck a thin black choker with a small round golden bell hanging at the front of her throat, exactly like the choker and bell of the girl in the second image. Nothing else from the second image: no maid dress, no apron, no headband. Her hair keeps exactly its dark navy-blue colour with lighter blue ends. {HANDS} {NOTEXT}
- avoid: 0.30 0.10 0.40 0.60; 0.36 0.39 0.05 0.09
- kuni: 0.39 0.44

### choker_neck
- gen: ref, 832x1216
- time: none
- refs: kitchen_shirt docs/characters/kuni/kuni-shirt.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga, the next shot of the first image: the same rainy-morning kitchen, the same catgirl in the same oversized black men's shirt (the first and second images), no maid uniform. Close-up, she is seen from behind and slightly from the side, her long dark navy-blue hair with lighter blue ends lifted and held up by one hand so her nape and neck show; a man's hands from behind fasten the clasp of a black choker at the back of her neck. The small golden bell hangs on the FRONT of the choker at her throat (chest side) and is NOT visible from behind: no bell, no charm and nothing dangling at the back of the neck, only the plain clasp. His hands: the silver steel wristwatch on his LEFT wrist, a very thin gold chain bracelet on his RIGHT wrist, black shirt cuffs rolled. Blue cat ear in the frame. The kitchen behind, out of focus. Intimate, careful. {HANDS} {NOTEXT}
- avoid: 0.25 0.10 0.50 0.50
- shows: колокольчик спереди, со спины не виден

### choker_self
5.1, ветка «Отдать в руки»: «сама», и застёгивает чокер сама, не глядя. Общий план кухни (`kitchen_shirt`) стоял тут
третью страницу подряд (story/tests/RepeatedFrameTest.cpp).
- gen: ref, 1216x832
- time: morning
- refs: kitchen_shirt_bell docs/characters/kuni/kuni-shirt.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga, the next shot of the first image: the same rainy-morning kitchen behind, out of focus. A close medium shot, chest up, of the same petite catgirl, in the same oversized black men's shirt with the sleeves rolled (no maid uniform): long dark navy-blue hair with lighter sky-blue ends (NOT teal, NOT light blue all over), blue cat ears, thin whiskers, a small fang, bright blue eyes. Both her hands are raised behind her neck under her hair, fastening the clasp of a plain black choker herself; the small golden bell already hangs on the FRONT of the choker at her throat. She does not look: her eyes are half-closed and turned aside, a small stubborn pout, as if to say «myself». A man's hand (the silver steel wristwatch on his LEFT wrist, rolled black sleeve) withdraws at the lower left edge of the frame, empty. {HANDS} {NOTEXT}
- purpose: она застёгивает чокер сама, не глядя
- has: bell
- kuni: 0.50 0.35
- avoid: 0.36 0.05 0.28 0.55

## 5.2 Дверь

### key
- gen: ref, 1216x832
- time: none
- refs: docs/locations/mansion/corridor.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up of a man's open palm (the silver steel wristwatch on his LEFT wrist) holding an old metal key ring with one old copper key with a worn oval head and a small plain leather tag with no writing. Behind it, out of focus, the long corridor from the first image with the burgundy runner and brass wall sconces with candles. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40

### key_pocket
5.2, ветка «не твоё дело», утро: «Он ничего не говорит. Достаёт ключ.» Ключ в ладони (`key`) стоял на трёх страницах подряд
(утро на кухне, вопрос у двери, это утро; story/tests/RepeatedFrameTest.cpp): здесь он достаёт его из кармана.
- gen: ref, 1216x832
- time: day
- refs: ch5/key docs/characters/owner/papik-dream-full.png docs/locations/mansion/corridor.webp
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
- refs: ch5/door_open ch5/key docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga, the same door as in the first image. {STYLE} Close-up of the old brass lock plate on the closed white paneled door with the carved moulding, the old copper key from the second image (worn oval head, the small plain leather tag on its ring hanging down) is in the keyhole, its head standing upright, vertical. A man's right hand (shirt sleeve, the silver steel wristwatch is on his LEFT wrist, so not seen here) holds the head of the key between thumb and bent index finger, about to turn it. The brass door knob above. Soft daylight from the corridor. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60

### key_lock_turned
Кадр ключа (`gesture::Stir.frames`, меньше оборота — по прогрессу): ключ провёрнут, головка легла набок. Остаётся.
- frozen: выровнен по `key_lock` и вклеен в него только по ключу и руке (`tools/art/merge_frame.py data/img/ch5/key_lock.webp data/img/ch5/key_lock_turned.webp 0.4 0.25 0.6 0.6`): иначе комната дрожит при смене кадров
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
- frozen: выровнен по `key_lock_dark` и вклеен в него только по ключу и руке (`tools/art/merge_frame.py data/img/ch5/key_lock_dark.webp data/img/ch5/key_lock_turned_dark.webp 0.4 0.25 0.6 0.6`)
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

### two_cups_night
Те же две чашки глубокой ночью (02:14, его рассказ и Вера пишет): никакого дневного луча, только свеча.
- gen: edit two_cups
- prompt: {EDIT_STYLE} The first image is the base: keep the nightstand, the two white cups on saucers, the lipstick mark, the bed behind and the framing exactly as they are. Change only the light: it is deep night. There is NO daylight and NO shaft of light from the window at all; the room is dark, lit only by the warm small glow of one candle standing off the left edge of the frame (warm orange light on the cups from the left), and a faint cold blue moonlight on the bedspread behind. Deep shadows, the dust still on the cups. {NOTEXT}
- time: night
- avoid: 0.25 0.25 0.50 0.50

### two_cups_low
5.3, последняя полоса «Чашки остаются на тумбочке. Пока.»: тумбочка снизу, с пола, где они сидят. `two_cups_night` стоял
на этой полосе третью страницу подряд (story/tests/RepeatedFrameTest.cpp).
- gen: edit two_cups_night
- time: night
- prompt: {EDIT_STYLE} New camera: the same nightstand, the same two dusty white cups on their saucers (one with the faint lipstick mark), the same burning candle, now seen from LOW down, from the floor beside the bed where two people sit: we look up at the edge of the nightstand top from below, the two cups stand on its edge against the dark ceiling and the dark curtained window, the candle flame warm behind them. The carved side of the nightstand fills the lower part of the frame. Deep night, warm candle light on the cups, cold blue darkness around. Nobody in the frame. {NOTEXT}
- avoid: 0.20 0.15 0.60 0.45

### two_cups_taken
5.3, «Ответить»: «Куня молча забирает обе чашки и уносит мыть.» Её руки берут обе чашки с тумбочки (`two_cups_night` стоял
тут третью страницу подряд, story/tests/RepeatedFrameTest.cpp).
- gen: edit two_cups_night
- time: night
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} Keep the nightstand, the candle light, the bed behind and the framing. Change only this: two small slender girl's hands come in from the top right of the frame and lift both white cups off the nightstand at once, each hand holding one cup together with its saucer by the rim; the cups are a little above the nightstand top now, the faint lipstick mark still on the front cup. There are exactly TWO cups in the whole picture and both are in her hands: nothing is left on the nightstand except the candle and the dust rings where the saucers stood. Only her hands and bare forearms are in the frame, no face, no sleeves visible. {NOTEXT}
- avoid: 0.10 0.20 0.55 0.55

### floor_talk_old
Прошлая версия `floor_talk` (в `art/base/ch5/`), исходник для правки волос.
- gen: ref, 1216x832
- refs: docs/locations/mansion/guest_vera.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Night in the same guest room from the first image, lit by one candle and the light of a phone: {PAPIK} (the man from the second image) and {KUNI} (the girl from the third image, uniform, bell) sit on the dusty floor side by side with their backs against the carved bed frame, a short gap between them, both looking ahead rather than at each other, quiet. {HANDS} {NOTEXT} {IPHONE}
- frozen: the previous floor_talk kept as the base of its hair edit; do not regenerate

### floor_talk_oldphone
Прежняя `floor_talk` (файл в `art/base/ch5/`): телефон не по канону (одна камера (XR/SE)); база правки телефона (автор, 2026-11-22).
- gen: edit floor_talk_old
- refs: docs/characters/owner/papik-dream-face.png docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} The first image is the base: keep the guest room at night, the candle, the bed, the catgirl, both poses, the phone light and the framing exactly as they are. Change only the young man: give him exactly the face and hair of the man in the second and third images — DARK CHESTNUT-BROWN hair (clearly brown, NOT black), the undercut with the shaved side on his left and the longer top swept into a fringe over the right side of his forehead, brown eyes, his tired calm face from the reference. Keep his black shirt with the rolled sleeves, the thin gold chain, the silver watch on his LEFT wrist and his pose. {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### floor_talk
Его волосы — тёмно-каштановые, как в `papik-dream` (волна 1 D: на старой версии он вышел черноволосым и с другим лицом).
- gen: edit floor_talk_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone in the man's hand: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: the man's face, brown eyes, dark chestnut-brown hair, clothes, watch, bracelet and pose stay the same; the catgirl's long dark navy-blue hair with lighter blue tips keeps exactly its colour and shape (not teal, not lighter), her face, blue eyes, ears, maid headband, choker with the bell, clothes and pose stay the same; the room, the candle, the bed, the glow of the screen, the light and the framing. Exactly one such phone. No text, no letters.
- time: night
- avoid: 0.30 0.10 0.45 0.85; 0.28 0.12 0.14 0.30; 0.59 0.18 0.15 0.27; 0.32 0.15 0.09 0.18; 0.69 0.26 0.08 0.13
- papik: 0.36 0.24
- kuni: 0.72 0.33

### floor_talk_sweat_oldphone
Прежняя `floor_talk_sweat` (файл в `art/base/ch5/`): телефон не по канону (одна камера (XR/SE), как floor_talk); база правки телефона (автор, 2026-11-22).
- gen: edit floor_talk_oldphone
- prompt: {EDIT_STYLE} The first image is the base: keep the guest room at night, the candle, the bed, the catgirl, both poses and the framing exactly as they are. Change only the young man's face: he stares straight ahead in shock, eyes wide with small pupils, a big manga sweat drop running down his temple and two smaller drops on his cheek, a few thin shock lines radiating beside his head. His hair stays dark chestnut-brown with the same undercut. {NOTEXT}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### floor_talk_sweat
Манпу к «…ну охуеть теперь.» (5.3, сообщение Веры): у него пот и шок (волна 7 D: лицо каменное). Вариант `floor_talk`.
- gen: edit floor_talk_sweat_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone in the man's hand: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: his shocked face with the sweat drops and the shock lines, the man's face, brown eyes, dark chestnut-brown hair, clothes, watch, bracelet and pose stay the same; the catgirl's long dark navy-blue hair with lighter blue tips keeps exactly its colour and shape (not teal, not lighter), her face, blue eyes, ears, maid headband, choker with the bell, clothes and pose stay the same; the room, the candle, the bed, the glow of the screen, the light and the framing. Exactly one such phone. No text, no letters.
- time: night
- avoid: 0.30 0.10 0.45 0.85
- papik: 0.36 0.20
- kuni: 0.63 0.28

### floor_talk_down
«…ну, я так решил / Она нормальная…» на своей странице (w24 d): `floor_talk` стоял бы третью страницу подряд
(story/tests/RepeatedFrameTest.cpp) — другой ракурс: ближе, он смотрит в пол.
- gen: edit floor_talk
- time: night
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} A new closer shot of the same man in the same candlelit room at night: only his head and shoulders now, seen from a little lower and from his left, his face in three-quarter view turned to the left of the picture, his eyes cast down at the floor, a tired crooked half-smile, the same dark brown hair and the same face as the second image, the same black shirt. He is in the right half of the picture; the left half is the dim warm blurred room with the candle glow, empty, room for words. {HANDS} {NOTEXT}
- avoid: 0.55 0.10 0.40 0.80
- papik: 0.70 0.40

### floor_talk_ask
«Показать Куне», «Чё отвечать?» (5.3): он поворачивается к ней и протягивает ей телефон. `floor_talk` с тем же кадром на
его лице стоял тут третью страницу подряд (story/tests/RepeatedFrameTest.cpp).
- gen: edit floor_talk
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base: keep the room, the candle, the bed, the girl on the right (her face, hair, ears, maid dress, choker with the bell, pose) and the framing exactly as they are. Change only the man on the left: he has turned his head and shoulders towards the girl, looking at her with a lost, helpless, asking face, eyebrows raised, his brown eyes on her; his right hand holds the glowing phone out towards her, screen turned to her, at the height of his chest. Same face, same dark chestnut-brown hair with the undercut, same black shirt, watch and bracelet. {NOTEXT} {IPHONE}
- time: night
- has: bell
- avoid: 0.30 0.10 0.45 0.85; 0.32 0.07 0.10 0.18; 0.66 0.17 0.08 0.15
- papik: 0.37 0.16
- kuni: 0.69 0.25

### floor_kuni_check
«а ты проверь» (волна 3 D #6: четыре реплики над телефоном без лиц): её лицо, близко, в той же комнате.
- gen: edit floor_talk
- refs: docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: the same guest room at night, the same candlelight and the same catgirl from it. Change the shot into a close-up of only the catgirl: her head and shoulders fill the frame, she sits on the floor by the bed and has turned her face to the viewer (to him, off frame on the left), looking him straight in the eye, chin slightly up, a small fang showing in a barely-there challenging half-smile, ears up, a faint blush; candlelight on one side of her face. Her face exactly as in the second image, dark navy-blue hair with sky-blue ends, blue eyes, black choker with the small golden bell. Her uniform exactly as in the reference: short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs. {NOTEXT}
- shows: её лицо, взгляд на него
- time: night
- avoid: 0.25 0.10 0.50 0.70; 0.40 0.28 0.20 0.25
- kuni: 0.50 0.42

### phone
- gen: ref, 832x1216
- time: night
- refs: docs/characters/owner/papik-dream-full.png docs/locations/mansion/guest_vera.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up of a man's LEFT hand (the silver steel wristwatch on his left wrist, the rolled black sleeve) holding a modern black smartphone upright, screen facing the viewer, in the dim dusty-rose guest room, candlelight. {HANDS} The phone screen is completely blank, plain flat dark grey, nothing on it. The phone takes the middle two thirds of the frame height and stands straight. {NOTEXT} {IPHONE}
- screen: 0.49 0.21 0.31 0.455
- avoid: 0.47 0.18 0.36 0.52



### hand_on_phone
- gen: edit phone
- time: none
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: keep his LEFT hand with the silver steel wristwatch and his black sleeve, the phone, the room and the framing exactly as they are. Change only this: the smartphone is now lying screen down on his open palm, and the small right hand of the catgirl from the second image lies gently over his hand and the phone, covering it. Her hand and her whole arm coming in from the lower right edge are completely bare skin from the fingertips through the wrist and forearm up to the shoulder: no sleeve, no cuff, no frill, no fabric of any kind on her arm. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.25 0.25 0.50 0.50

## 5.2–5.3 Ключ и комната, раскадровка шире (автор 2026-12-01: события не влезали в страницы)

- define KUNI_PUFF: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with SHORT PUFF SLEEVES ending in a white frill (bare forearms, no cuffs) and a black bow, white frilled apron, white frilled headband, black stockings

### toast_slow
Хики-гома страницы завтрака: он доедает тост долго, глаза в тарелку, на неё не смотрит (было плашкой «Он доедает тост. Долго.»).
- purpose: он тянет время, не отвечает
- gen: edit ch3/papik_kitchen
- time: morning
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base: keep the man, his face, hair, black shirt, gold chain, the kitchen behind him, the morning light and the framing. Change only this: he holds a half-eaten slice of toast near his mouth in his right hand and slowly chews, his eyes cast down and to the side at the table, avoiding the eyes of someone in front of him; a heavy, closed, evasive face. A few crumbs on his fingers. {HANDS} {NOTEXT}
- shows: тост у рта; взгляд вниз
- avoid: 0.35 0.03 0.30 0.50
- papik: 0.50 0.22

### kuni_watch_wait
Она ждёт ответа: подбородок на кулаках, смотрит на него (пауза вместо «Долго.»).
- purpose: она ждёт, пока он жуёт
- gen: edit ch1/kitchen_maid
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
- refs: ch5/key docs/locations/mansion/kitchen.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up at table height on the long scrubbed oak kitchen island of the second image in grey rainy morning light: a white plate with toast crumbs and a cup of tea stand on the wood, and a man's LEFT hand (the silver steel wristwatch on this left wrist, the rolled black shirt sleeve) has just put down the old metal key ring with the one old copper key from the first image (worn oval head, small plain leather tag with no writing) beside the plate, his fingers still touching the ring. Thin black manga motion lines: a small impact burst where the key hits the wood. The kitchen behind out of focus. {HANDS} {NOTEXT}
- shows: ключ на столе; тарелка с крошками
- avoid: 0.30 0.35 0.40 0.40

### stairs_up
Дорога от кухни к двери (межпанелье: был скачок «завтрак → она уже у двери»). Они ПОДНИМАЮТСЯ: она взбегает вперёд, он идёт медленно, ключ в руке (автор 2026-12-01: на первой версии они спускались).
- purpose: они поднимаются: она торопится, он тянет
- gen: ref, 1216x832
- time: day
- refs: docs/locations/mansion/hall.webp docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png ch5/key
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
- gen: edit floor_kuni_check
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
- gen: edit floor_talk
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
- gen: edit floor_talk_sweat
- time: day
- prompt: {EDIT_STYLE} The first image is the base: keep everything exactly as it is — the room, the people, their faces, poses, clothes, the objects, the camera and the framing. Change only the light: it is a bright overcast afternoon now, soft neutral daylight from the curtained windows fills the room, the candle is gone together with its warm glow, no night darkness and no blue night tint anywhere. The colours of the people stay exactly the same: her hair dark navy-blue with sky-blue ends, his hair dark chestnut-brown. {NOTEXT}
- avoid: 0.30 0.10 0.45 0.85
- papik: 0.36 0.20
- kuni: 0.63 0.28

### floor_talk_ask_day
Дневной `floor_talk_ask`: вся «Запертая комната» идёт днём (автор 2026-12-01: «был день, а стал внезапно ночь»). «Чё отвечать?»
- gen: edit floor_talk_ask
- time: day
- prompt: {EDIT_STYLE} The first image is the base: keep everything exactly as it is — the room, the people, their faces, poses, clothes, the objects, the camera and the framing. Change only the light: it is a bright overcast afternoon now, soft neutral daylight from the curtained windows fills the room, the candle is gone together with its warm glow, no night darkness and no blue night tint anywhere. The colours of the people stay exactly the same: her hair dark navy-blue with sky-blue ends, his hair dark chestnut-brown. {NOTEXT}
- has: bell
- avoid: 0.30 0.10 0.45 0.85; 0.32 0.07 0.10 0.18; 0.66 0.17 0.08 0.15
- papik: 0.37 0.16
- kuni: 0.69 0.25

### floor_talk_close_day
Дневной `floor_talk_close`: вся «Запертая комната» идёт днём (автор 2026-12-01: «был день, а стал внезапно ночь»). Его лицо крупно.
- gen: edit floor_talk_close
- time: day
- prompt: {EDIT_STYLE} The first image is the base: keep everything exactly as it is — the room, the people, their faces, poses, clothes, the objects, the camera and the framing. Change only the light: it is a bright overcast afternoon now, soft neutral daylight from the curtained windows fills the room, the candle is gone together with its warm glow, no night darkness and no blue night tint anywhere. The colours of the people stay exactly the same: her hair dark navy-blue with sky-blue ends, his hair dark chestnut-brown. {NOTEXT}
- avoid: 0.166 0.100 0.834 0.900
- papik: 0.500 0.386

### floor_talk_down_day
Дневной `floor_talk_down`: вся «Запертая комната» идёт днём (автор 2026-12-01: «был день, а стал внезапно ночь»). «…ну, я так решил».
- gen: edit floor_talk_down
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
- gen: edit phone_close
- time: day
- prompt: {EDIT_STYLE} The first image is the base: keep everything exactly as it is — the room, the people, their faces, poses, clothes, the objects, the camera and the framing. Change only the light: it is a bright overcast afternoon now, soft neutral daylight from the curtained windows fills the room, the candle is gone together with its warm glow, no night darkness and no blue night tint anywhere. The colours of the people stay exactly the same: her hair dark navy-blue with sky-blue ends, his hair dark chestnut-brown. {NOTEXT}
- avoid: 0.300 0.000 0.475 1.000
- screen: 0.3267 -0.2651 0.4092 1.5607

### sleeve_tug_day
Она затаскивает его в комнату («скри-ип», «Открыть молча» днём). Автор 2026-12-01: первая версия — маленькая фигурка за дверью, не видно, что она тянет; нужен средний план, где тянет явно. Автор 2026-12-02: дверь Веры тёмно-коричневая, как в door_hall_sit, не белая; в проёме — стена коридора напротив, не глубина коридора; Папик сидит в самом проёме, не в комнате.
- purpose: она сама зовёт его внутрь: тянет за рукав из открытой двери
- gen: ref, 1216x832
- time: day
- refs: data/img/ch5/papik_threshold.webp docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png data/img/ch5/door_hall_sit.webp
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

## 5.4 Выгорание

### laptop_night
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/study.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Night in the study from the first image: only the cold glow of a laptop on the desk lights the dark panelled room, the arched windows with rain behind. {PAPIK} sits hunched at the laptop in the second image's clothes, seen from the side and slightly behind, dark circles under his eyes, a cold cup beside the laptop. The laptop screen is completely blank, plain flat grey-blue, nothing on it. {HANDS} {NOTEXT}
- screen: 0.45 0.32 0.30 0.28
- avoid: 0.30 0.20 0.40 0.55; 0.56 0.37 0.09 0.12
- papik: 0.60 0.43

### laptop_night_tee
5.9 «Не спится»: та же ночь, что в кровати (`night_eyes_open`): он встал к ноутбуку в той же серой футболке, а не переоделся в рубашку (автор 2026-11-30). Весь звонок Ники в `02_world/04_care/Nika.cpp`.
- gen: edit laptop_night
- refs: night_eyes_open
- prompt: {EDIT_STYLE} The first image is the base: keep the dark study, the arched rainy windows, the bookcase, the armchair, the globe, the laptop with its blank glowing screen, the cup, the light, the camera, the framing, his pose, his hands on the laptop and the mouse, his face and hair exactly as they are. Change only his clothes: instead of the black shirt he wears the plain grey crew-neck t-shirt of the man in the second image, short sleeves, bare forearms, slightly rumpled as if he just got out of bed; dark sweatpants. {HANDS} {NOTEXT}
- screen: 0.45 0.32 0.30 0.28
- avoid: 0.30 0.20 0.40 0.55; 0.56 0.37 0.09 0.12
- time: night
- papik: 0.60 0.43

### laptop_night_tee_lean
5.9 «го видосы как-нибудь посмотрим» — «Го. Какие?»: тот же звонок Ники, другой ракурс (`laptop_night_tee` стоял на трёх
страницах подряд, RepeatedFrameTest): общий план кабинета, он у ноутбука, лицом к экрану, чуть улыбается.
- gen: edit laptop_night_tee
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same dark study at night, the arched rainy windows, the bookcase, the laptop with its blank glowing screen, the same grey t-shirt and sweatpants, the same light. Change only his pose and face: he leans back in the chair, relaxed, one arm hanging over the armrest, the other hand still on the desk by the laptop, his face turned to the screen with a small tired half-smile, as if someone on a video call has just suggested something nice. His face is the man of the second image. {HANDS} {NOTEXT}
- avoid: 0.50 0.25 0.16 0.30
- time: night
- papik: 0.58 0.38

### laptop_night_shoulder
5.6б «Ника: смотрим вместе»: лента роликов на его ноутбуке из-за его плеча. `laptop_night` сбоку стоял тут на третьей
странице подряд (две страницы звонка Ники перед этим; story/tests/RepeatedFrameTest.cpp).
- gen: edit laptop_night
- refs: docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} New camera: an over-the-shoulder shot from behind and slightly to the left of the same man of the first image, at the same desk in the same dark study at night. In the left foreground, a little out of focus, his shoulder in the black shirt, the back of his head with the dark chestnut-brown hair (undercut on his left side) and the edge of his cheek: he leans back in the chair, relaxed, and the corner of his mouth is lifted in a small easy smile. In the middle and right of the frame the same laptop stands on the desk facing us straight on, its screen a completely blank, plain flat evenly lit grey-blue rectangle, nothing on it, no interface; the same paper coffee cup beside it, the arched window with rain behind it. The cold glow of the screen is the only light. {NOTEXT}
- time: night
- purpose: он смотрит ролики с Никой и улыбается
- papik: 0.20 0.35
- screen: 0.561 0.531 0.293 0.261
- avoid: 0.561 0.531 0.293 0.261; 0.10 0.15 0.22 0.40

### laptop_feed
5.6б «Ника: смотрим вместе»: тот же кадр из-за плеча, камера ближе, ноутбук на две трети кадра: на экране три превью
каналов с названиями (`ScreenKind::VIDEOS`), их читают до выбора (автор: «чтобы это все видно было»).
- gen: edit laptop_night_shoulder
- refs: docs/characters/owner/papik-dream-full.png
- frozen: выбран автором из 4 вариантов (2026-11-30)
- prompt: {EDIT_STYLE} Change only the camera: it moves closer over his shoulder, so the laptop becomes much larger. In the left foreground, a little out of focus, his shoulder in the black shirt, the back of his head with the dark chestnut-brown hair (undercut on his left side) and the edge of his cheek with the corner of his mouth lifted in a small easy smile; he leans back, relaxed. The open laptop now fills most of the right two thirds of the frame, seen almost straight on, its screen a large completely blank, plain flat evenly lit grey-blue rectangle taking about half the width and more than half the height of the whole image, nothing on it, no interface. The edge of the paper coffee cup at the bottom right, a hint of the arched rainy window at the top. The cold glow of the screen is the only light. {NOTEXT}
- time: night
- purpose: он выбирает, что смотреть с Никой, и улыбается
- papik: 0.20 0.45
- screen: 0.341 0.148 0.613 0.723
- avoid: 0.341 0.148 0.613 0.723; 0.10 0.25 0.22 0.45

### yt_fails
Превью «+100400» / FailNavy на экране `laptop_feed` (канон: `docs/characters/youtubers`). Не панель.
- gen: text, 1376x768
- frozen: выбрано автором из 3 вариантов (2026-11-30)
- time: none
- prompt: Anime style YouTube video thumbnail, 16:9, loud oversaturated clickbait look, thick outlines, bold colors. NO readable text, no letters, no logos, no channel names anywhere. Dumb meme compilation thumbnail: a confused anime guy with a bucket stuck on his head, arms flailing, a goose chasing him, glowing red outline around him, a red arrow, cartoon sweat drops and speed lines, garish pink and yellow gradient background.

### yt_bunker
Превью «Ваня Бластер» / Steve1990MREInfo (канон: `docs/characters/youtubers`). Не панель.
- gen: text, 1376x768
- frozen: выбрано автором из 3 вариантов, иероглифы с ящиков убраны правкой (2026-11-30)
- time: none
- prompt: Anime style YouTube video thumbnail, 16:9, loud oversaturated clickbait look, thick outlines, bold colors. NO readable text, no letters, no logos, no channel names anywhere. Bunker food review: split image, left side a heavy steel bunker hatch and stacks of old green ration crates, right side a man mid-bite with eyes bulging and cheeks puffed, tiny green stink lines rising from the open can, red arrow pointing at the can.

### yt_horror
Превью «лучшийфнафер31» / Sparkiplier: летсплейщик и сова-аниматроник (канон: `docs/characters/youtubers`). Не панель.
- gen: text, 1376x768
- frozen: выбрано автором из 6 вариантов, медведи отброшены как слишком похожие на FNAF (2026-11-30)
- time: none
- prompt: Anime style YouTube video thumbnail, 16:9, loud oversaturated clickbait look, thick outlines, bold colors. Absolutely NO text, no letters, no sound-effect words, no logos anywhere. The monster is an ORIGINAL design: no bear, no rabbit, no fox, no chicken, no cat, no top hat, no bow tie, no microphone, not from Five Nights at Freddy's or any existing game. Horror game let's-play: a young gamer with headphones screaming in terror, hair standing up, while behind his monitor a broken theme-park mascot animatronic OWL looms out of the dark: cracked white plastic face, huge round camera-lens eyes glowing green, head twisted 180 degrees, beak open showing gears, torn felt feathers. Both screaming. Green and black palette.

### laptop_night_laugh
5.8б «+100400»: он ржёт над гусём с ножом (автор: «вперемешку кадры из видоса и реакции Папика и Ники»).
- gen: edit laptop_night
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base: keep the dark study at night, the arched rainy windows, the desk, the laptop with its blank glowing grey-blue screen, the cold cup, the light, the camera and the framing exactly as they are. Change only the man (the face and hair of the second image, black shirt with rolled sleeves): he laughs out loud at the screen, head tipped back, eyes squeezed shut, mouth wide open in a helpless honest laugh, one hand pressed to his forehead, shoulders shaking; the tired dark circles under his eyes stay. {HANDS} {NOTEXT}
- time: night
- purpose: он смеётся в голос
- avoid: 0.36 0.18 0.30 0.62; 0.40 0.20 0.18 0.22
- papik: 0.50 0.30

### yt_host
5.8б «+100400»: интро выпуска на весь экран созвона, ведущий на тигровом фоне (как у +100500, сам ведущий свой, не похож на реального). Канон канала: `docs/characters/youtubers`.
- gen: ref, 1216x832
- time: none
- refs: docs/characters/youtubers/thumb-fails.png
- prompt: New panel for the same anime manga. {STYLE} The whole frame is a frame of a comedy YouTube show intro, seen straight on as the video itself: an ORIGINAL anime host, a lanky man about thirty with a messy bleached-blond mullet, sunglasses pushed up on his head, a loud orange Hawaiian shirt open over a white tank top, stands in front of a backdrop wall hung with loud orange-and-black TIGER STRIPE fabric, flat bright studio light. He leans toward the camera with a wide showman grin, one hand pointing straight at the viewer, the other hand raised with one finger up as if announcing a number. Waist-up medium shot, he is on the right half of the frame, the left half is the empty tiger-stripe backdrop. The loud clickbait colours of the first image, but drawn as a manga panel. {HANDS} {NOTEXT}
- purpose: ведущий объявляет пятое место: гусь с ножом
- avoid: 0.46 0.02 0.54 0.98; 0.58 0.08 0.20 0.36
- host: 0.68 0.28

### yt_host_wince
5.8б «+100400»: ведущий между кадрами видео комментирует гуся (автор: «комментарии от ведущего на тигровом фоне»). Он СЛЕВА: как у +100500, в каждой вставке ведущий стоит в кадре по-другому (автор 2026-11-30).
- gen: edit yt_host
- time: none
- prompt: {EDIT_STYLE} The first image fixes the tiger-stripe backdrop, the flat studio light, the host (bleached-blond mullet, sunglasses pushed up on his head, the orange Hawaiian shirt with tigers over the white tank top) and the art style. New camera set-up: the host now stands in the LEFT half of the frame, his body turned slightly to the right, and the whole RIGHT half of the frame is the empty tiger-stripe backdrop. He grimaces in mock worry, eyebrows up, teeth clenched in a wide awkward grin, his RIGHT hand pressed flat to his cheek, his LEFT hand held up beside his shoulder with the palm out as if saying «wait, wait». He has exactly TWO arms and two hands, no third hand anywhere. Waist-up medium shot. {HANDS} {NOTEXT}
- purpose: ведущий: у гуся план, у мужика ведро
- avoid: 0.00 0.02 0.54 0.98; 0.20 0.08 0.22 0.36
- host: 0.32 0.28

### yt_host_laugh
5.8б «+100400»: ведущий после стоп-кадра, ржёт и уводит в рекламу.
- gen: edit yt_host
- time: none
- prompt: {EDIT_STYLE} The first image is the base: keep the tiger-stripe backdrop, the flat studio light, the same host (bleached-blond mullet, sunglasses pushed up on his head, the orange Hawaiian shirt with tigers over the white tank top), the camera and the framing exactly as they are. Change only his pose and face: he is doubled over with laughter, eyes squeezed shut, mouth wide open, tears of laughter at the corners of his eyes, one hand slapping his knee out of frame and the other wiping a tear. {HANDS} {NOTEXT}
- purpose: ведущий ржёт над заплывом
- avoid: 0.46 0.02 0.54 0.98; 0.58 0.10 0.22 0.38
- host: 0.68 0.30

### vid_bucket_walk
5.8б «+100400», пятое место: мужик с ведром на голове идёт вслепую, сзади стоит гусь с ножом в клюве (канон: `docs/characters/youtubers`, мужик с ведром). Кадр видео на экране созвона: свет мира не меняет (`time: none`).
- gen: ref, 1216x832
- time: none
- refs: docs/characters/youtubers/thumb-fails.png
- prompt: New panel for the same anime manga. {STYLE} A frame of a funny viral video, drawn as a manga panel: a sunny city park lawn by a small pond. The thin young man of the reference image (black hair, blue hoodie, orange shorts) walks blind with a dented metal bucket stuck over his head down to his chin, both arms stretched forward, feeling his way, one sneaker lifted. Behind him on the grass, to the right, unnoticed, stands a big white domestic goose holding a large kitchen knife crosswise in its orange beak, staring at him calmly. Wide shot: the man left of centre, the goose small on the right, the pond with reeds in the back. {NOTEXT}
- purpose: мужик с ведром не видит гуся с ножом
- has: ведро на голове; гусь с ножом
- avoid: 0.20 0.20 0.35 0.75; 0.68 0.45 0.20 0.40

### vid_goose_knife
5.8б «+100400»: гусь с ножом крупно.
- gen: edit vid_bucket_walk
- time: none
- prompt: {EDIT_STYLE} New camera: a dramatic low-angle close-up of the same big white goose of the first image, alone in the frame: the large kitchen knife held crosswise in its orange beak glints, its eyes narrowed to menacing slits, wings half spread, neck stretched forward as it starts to charge. Thick black manga focus lines radiate from the goose to the edges of the frame; the sunny park and the pond far behind, out of focus. Comic menace. {NOTEXT}
- purpose: у гуся нож, и он идёт резать
- avoid: 0.25 0.15 0.55 0.75

### vid_chase
5.8б «+100400»: погоня, гусь с ножом гонит мужика с ведром к пруду.
- gen: edit vid_bucket_walk
- time: none
- prompt: {EDIT_STYLE} The same park lawn, the same young man with the dented bucket over his head (black hair, blue hoodie, orange shorts) and the same big white goose with the large kitchen knife in its beak. Change only the action: the man runs blind in panic toward the pond on the left, arms flailing over his head, knees high; the goose chases right behind him, wings spread wide, neck stretched forward, knife in its beak. Thin black manga speed lines across the frame, puffs of dust and a few white feathers flying, the pond edge at the left of the frame. {NOTEXT}
- purpose: гусь гонит его, он бежит к пруду
- avoid: 0.15 0.15 0.70 0.75

### vid_pond_jump_raw
Основа `vid_pond_jump` (тут ведро съехало на лоб, лицо открыто, нож как палка). Другой ракурс (автор 2026-12-01: с прежнего кадра было непонятно, что он бежит к пруду, пруд лежал позади него): камера у самой воды, он летит с берега прямо в пруд, на нас.
- gen: ref, 1216x832
- time: none
- refs: vid_chase docs/characters/youtubers/thumb-fails.png
- prompt: New panel for the same anime manga. Keep exactly the bright cartoon art style, line work and sunny colours of the first image: the same park, the same young man (black hair, blue hoodie, orange shorts, black sneakers) with the same dented metal bucket stuck over his head down to his chin, the same big white goose with the large kitchen knife crosswise in its orange beak. A NEW CAMERA ANGLE: the camera is low, just above the surface of the pond, looking from the water back at the grassy bank. The calm blue water with lily pads and reeds fills the whole lower third of the frame, close to us. The man has just leapt off the edge of the bank and flies through the air straight TOWARD the camera and down into the water, body stretched forward, arms flung out in front of him, legs trailing behind, mouth open in a scream under the bucket rim; his shadow already falls on the water right under him. Behind him on the bank, smaller, the goose has stopped at the very edge with its wings raised and the knife in its beak, watching. Trees and the sunny park behind. The water is still smooth, no splash yet. Short manga motion lines behind him toward the bank. {NOTEXT}

### vid_pond_jump
5.8б «+100400»: прыжок в пруд, кадр перед стоп-кадром: `vid_pond_jump_raw` с ведром до подбородка (он слепой, канон `vid_bucket_walk`) и ножом в клюве.
- gen: edit vid_pond_jump_raw
- time: none
- refs: vid_chase
- prompt: {EDIT_STYLE} The first image is the base: keep the low camera above the pond, the water, the lily pads, the reeds, his shadow on the water, the man flying over the water toward us, his pose, hoodie, shorts and sneakers, the goose on the bank, the park and the framing exactly as they are. Change only two things, to match the second image: the dented metal bucket is pushed down over his head ALL the way to his chin, covering his eyes, nose and hair completely, only his open screaming mouth and chin show under the bucket rim, so he flies blind; and the goose holds a large shiny steel KITCHEN KNIFE with a black handle crosswise in its orange beak, the blade clearly visible. {NOTEXT}
- purpose: он летит с берега прямо в пруд
- avoid: 0.20 0.05 0.60 0.60

### vid_tbc
5.8б «+100400»: тот же кадр стоп-кадром, как в меме «To be continued» (JoJo): картинка желтеет, внизу слева стрелка с надписью. Надпись в арте нарочно: мем по-английски и в ru, и в en, не переводится; SFX движка не влезал в стрелку (рассыпался столбиком, 2026-11-30).
- gen: edit vid_pond_jump
- time: none
- prompt: {EDIT_STYLE} Make this exact frame a freeze frame of the «To Be Continued» meme: keep everything exactly as it is (the man in mid-air over the pond with the bucket on his head, the goose on the bank, the framing), but tint the whole image a warm faded yellow-sepia, slightly desaturated, like a paused old video. In the bottom left corner add the meme arrow: one big flat arrow pointing LEFT, about half the width of the image, a thick dark outline and a plain light cream fill, and inside it, written along the arrow in bold dark-brown slanted italic capital letters, exactly the words "TO BE CONTINUED" and nothing else. No other text anywhere in the image.
- purpose: стоп-кадр, стрелка «To be continued»
- avoid: 0.25 0.10 0.60 0.55; 0.00 0.65 0.45 0.32

### vid_bunker_intro
5.8б «Ваня Бластер»: интро выпуска на весь экран созвона. Ваня — самоделкин, бункер он сварил сам: стоит у своего люка, гордый (канон: `docs/characters/youtubers`, `bunker-guy.png`). Прототип — реальный блогер, автор с ним знаком: Ваня мастер, а не жертва, ничего гадкого он не ест. Кадр видео: `time: none`.
- gen: ref, 1216x832
- time: none
- refs: docs/characters/youtubers/bunker-guy.png docs/characters/youtubers/thumb-bunker.png
- prompt: New panel for the same anime manga. {STYLE} A frame of a YouTube DIY video, seen straight on as the video itself, drawn as a manga panel: a cosy hand-built concrete bunker, a heavy steel hatch with a round wheel on the back wall with fresh visible weld seams, neat shelves of jars and tools, olive-green crates WITHOUT any markings, one warm caged work lamp. Exactly the man of the first image (about 35, messy chestnut hair to his ears, stubble and a short beard, an olive t-shirt with lime-green trim, wiry arms) stands next to the hatch, one hand proudly resting on its wheel, the other giving the camera a friendly wave, a broad proud grin. On a small folding table in front: a homemade camping stove made of two cut tin cans, a small frying pan, an onion and a cutting board with a knife. Waist-up medium shot, he is on the right half of the frame, the left third is the bunker wall. {HANDS} {NOTEXT}
- purpose: Ваня показывает бункер, который сварил сам
- avoid: 0.50 0.05 0.45 0.90
- vanya: 0.68 0.30

### vid_burner_cans
5.8б «Ваня Бластер», горелка 1/5: две пустые чистые банки на доске, он снимает с них этикетки.
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker, the same man, the same table. Change only the camera and the action: a close shot over the table: two empty clean silver tin cans stand on the cutting board, he peels the paper label off one of them with his thumb, a small pair of metal snips and a nail with a hammer lie ready beside them. His face is at the top of the frame, focused, a small confident smile. The frying pan and the onion wait at the side. {HANDS} {NOTEXT}
- purpose: сначала горелка: две банки
- avoid: 0.25 0.15 0.55 0.75

### vid_burner_cut
5.8б «Ваня Бластер», горелка 2/5: металлическими ножницами срезает донышко банки.
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker light, the same man. Change only the camera and the action: a close-up of his hands: with small metal snips he cuts the bottom off one silver tin can, about three centimetres high, a thin curl of tin peels away along the cut; the other can stands next to it. Short manga motion lines along the snips. {HANDS} {NOTEXT}
- purpose: срезает донышко
- avoid: 0.25 0.15 0.55 0.75

### vid_burner_holes
5.8б «Ваня Бластер», горелка 3/5: гвоздём и молотком пробивает дырки по кругу у края.
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker light, the same man. Change only the camera and the action: a close-up of his hands: he holds a nail against the rim of the cut-off silver tin bottom and taps it with a small hammer, a neat ring of small holes already punched around the top edge. A small manga impact burst at the nail head. {HANDS} {NOTEXT}
- purpose: дырки по кругу
- avoid: 0.25 0.15 0.55 0.75

### vid_burner_assemble
5.8б «Ваня Бластер», горелка 4/5: вдавливает одну половинку в другую.
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker light, the same man. Change only the camera and the action: a close-up of his hands: he presses two cut-off silver tin can bottoms together, open sides facing, one sliding snugly into the other, so they make one short flat tin cylinder with a ring of small holes around its top edge. His thumbs press hard, a small manga burst where the halves meet. {HANDS} {NOTEXT}
- purpose: собирает горелку
- avoid: 0.25 0.15 0.55 0.75

### vid_burner_fuel
5.8б «Ваня Бластер», горелка 5/5: заливает спирт в центр горелки.
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker light, the same man. Change only the camera and the action: a close-up of the table: the finished short tin-can burner with a ring of small holes around its top edge stands on the board, he carefully pours clear liquid fuel from a small plain unlabelled plastic bottle into a hole in the middle of its top; a box of matches ready beside it. {HANDS} {NOTEXT}
- purpose: заливает спирт
- avoid: 0.25 0.15 0.55 0.75

### vid_bunker_onion
5.8б «Ваня Бластер»: быстро шинкует лук, от лука слезятся глаза (это лук, а не горе).
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker, the same man at the table, a medium-close shot. Change only the action: he chops an onion very fast and finely on the cutting board with a kitchen knife, a little heap of diced onion grows, onion pieces fly; tears stream from both his eyes because of the onion while he grins stubbornly. Thin black manga speed lines around the knife. {HANDS} {NOTEXT}
- purpose: лучок, мелко; слёзы от лука
- avoid: 0.20 0.10 0.60 0.80

### vid_bunker_stove
5.8б «Ваня Бластер»: он зажигает свою горелку из двух банок, кольцо синего огня.
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker, the same man, the same table. Change only the action and the camera: a close shot of the table and his hands: he lights the homemade tin-can camping stove with a match, and a neat ring of small blue flames bursts out of the holes around its rim with a puff; his face above is lit by it, focused and happy. The frying pan with chopped onion waits beside it. Thin black manga burst lines around the flame ring. {HANDS} {NOTEXT}
- purpose: горелка-самоделка работает
- avoid: 0.25 0.15 0.55 0.75

### vid_bunker_cook
5.8б «Ваня Бластер»: на сковородке шкварчит тушёнка с луком, он вдыхает запах с блаженным лицом.
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker light, the same man. Change only the camera and the moment: a close-up of his face over the small frying pan on the tin-can stove: golden fried onion and stew meat sizzle in it, appetising, little oil splashes, warm curls of white steam rise into his face; he breathes it in with his eyes closed and a blissful smile, like a chef. Warm, cosy, mouth-watering. {NOTEXT}
- purpose: пахнет вкусно
- avoid: 0.20 0.10 0.60 0.80

### vid_bunker_bite
5.8б «Ваня Бластер»: первая ложка со сковородки. Кадр перед переворотом страницы.
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker, the same man at the table, a medium shot. Change only the action: he sits at the folding table and blows on a spoonful of hot fried stew with onion from the small frying pan, about to eat, eyes wide with anticipation; steam rises from the spoon and the pan on the tin-can stove. Nothing rotten, the food looks good. {HANDS} {NOTEXT}
- purpose: сейчас попробует
- avoid: 0.40 0.10 0.50 0.80

### vid_bunker_thumbsup
5.8б «Ваня Бластер»: жуёт с набитыми щеками, глаза закрыты от удовольствия, большой палец в камеру: «хорошо».
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker, the same man, now a waist-up shot facing the camera. Change only the moment: he sits at the table chewing happily with his cheeks full, eyes closed in bliss, a little blush, and holds up a firm THUMBS UP to the camera; the spoon in his other hand, the small frying pan with fried stew steaming in front of him on the tin-can stove. Small manga sparkles of satisfaction around him. {HANDS} {NOTEXT}
- purpose: «хорошо»: вкусно, он доволен своим бункером
- avoid: 0.40 0.05 0.55 0.90

### vid_horror_intro
5.8б «лучшийфнафер31» / Sparkiplier, «ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: летсплей хоррора (автор 2026-11-30: «чел сидит в будке, смотрит камеры, внизу слева вебка ютубера»; офис с двумя дверями по бокам, у каждой кнопки, камеры — планшет во весь экран с картой). Закон жанра — скример из спокойствия: никакого нагнетания, рутина и скука, посев только тихо в арте (ремень чемодана) — `screamer-from-calm`. Игра своя, не FNAF: сова-аниматроник из превью (`owl.png`), прячется в чемоданах камеры 3. Окна в офисе НЕТ (автор: окно на одном кадре и телевизор на другом в том же месте — не годится). Все кадры офиса — правки этого кадра, камеры — полноэкранный CCTV. Кадр видео: `time: none`. Вебка (картинка-в-картинке) всегда в левом нижнем углу.
- gen: ref, 1216x832
- time: none
- refs: docs/characters/youtubers/letsplayer.png nika_call
- prompt: New panel for the same anime manga. The anime manga art style of the second image (clean confident line art, soft painterly colouring, cinematic lighting), NOT the cartoon style of the first image. The whole frame is a frame of a horror game let's-play video, seen straight on as the video itself: the game picture fills the frame, a first-person view from the chair of a cramped night-guard office: straight ahead a cluttered metal desk with a small rattling desk fan, a chunky old CRT monitor turned off, paper cups and crumpled papers, faded children's drawings and a torn poster of a smiling cartoon owl mascot taped on the back wall (the poster has no text); on the LEFT edge and on the RIGHT edge of the frame two open doorways lead into pitch-black corridors, beside each doorway on the wall a small panel with two big round buttons, one red and one white; sickly green fluorescent light, a hanging cable, grime. There is NO window anywhere in the room. At the bottom of the game picture, above the webcam, a small HUD icon of a battery with four green bars (no letters, no numbers). In the BOTTOM LEFT corner, about a quarter of the frame wide, a rectangular webcam overlay with a thin border (picture-in-picture): the young streamer of the first image redrawn in anime style (spiky messy light-brown hair, big grey-white gaming headphones with teal glowing earcups, dark hoodie) grins cockily at the camera and gives a confident thumbs up, his room lit acid green. {HANDS} {NOTEXT}
- purpose: летсплейщик обещает «не страшно»: офис охранника, две двери, его вебка
- avoid: 0.00 0.62 0.30 0.38
- fnafer: 0.13 0.75

### vid_horror_cam3
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: он поднял планшет, камера 3 во весь экран — склад багажа, посреди пола большой старый чемодан на ремнях.
- gen: edit vid_horror_intro
- time: none
- prompt: {EDIT_STYLE} Keep the art style and the webcam overlay in the bottom left corner with the same streamer exactly. The game screen now shows the security camera view filling the WHOLE frame edge to edge (the guard's tablet raised): a grainy greenish black-and-white night-vision CCTV image with scan lines, static noise and a slight fisheye; in the bottom right corner of the CCTV image a small simple floor-plan map made of white outlined rectangles with one highlighted square (no letters, no numbers); a small blinking red recording dot in the top left. Neither the office nor the desk is visible. The CCTV image shows a lost-luggage storage room: tall shelves of dusty old suitcases, and in the middle of the bare concrete floor one big battered vintage leather suitcase lying flat, closed with two leather straps and brass latches. In the webcam the streamer leans back relaxed, smirking, one hand behind his head. {HANDS} {NOTEXT}
- purpose: камера 3: чемодан, просто чемодан
- avoid: 0.00 0.62 0.30 0.38; 0.35 0.40 0.30 0.30
- fnafer: 0.13 0.75

### vid_horror_donate
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: та же камера 3, он отвлёкся читать донаты. Тихий посев: один ремень чемодана расстёгнут и свисает, крышка приподнята на волосок. Никто этого не замечает и не комментирует.
- gen: edit vid_horror_cam3
- time: none
- prompt: {EDIT_STYLE} The same full-frame grainy green CCTV view of the same lost-luggage storage room from the same camera angle, the same little floor-plan map and red dot, the same webcam overlay in the bottom left corner. Change only two things. In the CCTV image: the same big vintage suitcase lies in the same place, but ONE of its leather straps is now unbuckled and lies loose on the floor, and the lid is lifted by barely a millimetre, a hairline of black under it; everything else in the room is exactly the same, calm and still, a subtle detail that is easy to miss. In the webcam: the streamer is not looking at the game at all, he looks off to the side at his second screen, reading his chat, grinning and relaxed, chin on his hand. {HANDS} {NOTEXT}
- purpose: он читает донаты, игра стоит; ремень расстёгнут, но этого никто не видит
- avoid: 0.00 0.62 0.30 0.38
- fnafer: 0.13 0.75

### vid_horror_calm
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: самый спокойный кадр перед переворотом страницы: планшет опущен, офис светлый, батарейка почти полная, двери открыты и пусты; он потягивается в вебке. Хики-гома: на нём ничего не предвещает.
- gen: edit vid_horror_intro
- time: none
- prompt: {EDIT_STYLE} The same office, the same desk, fan, poster, the same two open doorways, the same green fluorescent light, the same camera and framing, the same webcam overlay in the bottom left corner. Everything in the office stays exactly as calm and ordinary as in the first image: both doorways empty and black, nothing in them, the HUD battery icon shows three green bars. Change only the streamer in the webcam: he leans back in his gaming chair, stretching with both arms up behind his head, a big lazy yawn turning into a smug grin, eyes half closed, totally relaxed and bored. {HANDS} {NOTEXT}
- purpose: всё спокойно, он расслабился
- avoid: 0.00 0.62 0.30 0.38
- fnafer: 0.13 0.75

### nika_call_hood_on
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: «он так в каждом выпуске говорит»: скептична, но натягивает капюшон обеими руками (автор 2026-11-30: «Ника надела капюшон, потому что страшно» — капюшон на стр. 1–3, слетает на скримере, на последней странице его нет).
- gen: edit nika_call_skeptic
- refs: docs/characters/nika/nika-face.png art/base/ch5/nika_call_tense.webp
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same cramped dorm room, the same lamp, the shelf, the same green hoodie and headphones round her neck, the same framing. Change only her pose: Nika (the woman of the second image) pulls the hood of her green hoodie up over her head with both hands, halfway on, exactly the hood of the third image; her face stays skeptical and unimpressed, one eyebrow raised, lips pressed, eyes sliding sideways at the screen. {HANDS} {NOTEXT}
- time: night
- purpose: «не страшно», а капюшон всё равно натягивает
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45

### nika_call_hood_laugh
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: смеётся над донатами, капюшон на голове.
- gen: edit nika_call_laugh
- refs: docs/characters/nika/nika-face.png art/base/ch5/nika_call_tense.webp
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same room, the same laugh, the same hand by her mouth, the same framing. Change only one thing: the hood of her green hoodie is now pulled up over her head, exactly as in the third image, her hair spilling out from under it. {HANDS} {NOTEXT}
- time: night
- purpose: ей смешно, капюшон не снимает
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45

### nika_call_yawn
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: Ника скучает: зевает в капюшоне, кружка в руке.
- gen: edit nika_call_tense
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same cramped dorm room, the same lamp, the shelf, the same green hoodie with the hood up over her head, the same framing. Change only her face and pose: Nika (the woman of the second image) is bored: a big unguarded yawn, eyes squeezed shut, a tear of yawning at the corner of one eye, one hand half covering her mouth, the other hand loosely holding the mug low on the desk. The hood stays up. {HANDS} {NOTEXT}
- time: night
- purpose: ей скучно: ничего не происходит (капюшон всё ещё на голове)
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45

### vid_horror_facecam
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: его вебка на весь кадр, испуг — основа для `vid_horror_laugh`, в игре не стоит.
- gen: edit vid_horror_intro
- time: none
- prompt: {EDIT_STYLE} The same streamer of the webcam overlay (spiky messy light-brown hair, big grey-white headphones with teal glowing earcups, dark hoodie, acid-green room light), but now his webcam image fills the whole frame, a close-up: he sits frozen, hunched toward the screen, pupils shrunk to tiny dots, several manga sweat drops on his forehead and temple, lips pressed tight, one hand hovering over his mouse; the green light of his monitor on his face, a dark gaming chair behind him. {HANDS} {NOTEXT}
- purpose: он боится пошевелиться
- avoid: 0.30 0.05 0.40 0.70
- fnafer: 0.50 0.35

### vid_horror_screamer
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: скример на всю страницу (автор: «панель со скримером, игра — хоррор»). Сова в том же светлом офисе бросается прямо в камеру из левого проёма, посреди его зевка, с шеи свисают ремни чемодана; внизу слева вебка, летсплейщик орёт.
- gen: ref, 832x1216
- time: none
- refs: docs/characters/youtubers/owl.png vid_horror_calm docs/characters/youtubers/letsplayer.png
- prompt: New panel for the same anime manga, a full-page horror jump-scare, in the anime manga art style of the second image (clean confident line art, painterly colouring), drawn in a frightening way. The whole frame is a frame of the same horror game let's-play video: inside the green-lit night-guard office of the second image (no window, the desk edge at the bottom, the fluorescent light flickering), the animatronic OWL of the first image (cracked white plastic mask face, two huge round camera-lens eyes glowing bright green, yellow beak wide open with gears and red wires inside, torn olive-green felt feathers, head twisted to the side) LUNGES straight at the camera from the dark, its face filling most of the frame, mechanical claws reaching toward the viewer, two snapped leather suitcase straps with brass buckles hanging from its neck, feathers flying. Thick black manga focus lines and impact lines radiate from its open beak to the edges, harsh green light, deep black shadows behind it, a slight motion blur. The monster is an ORIGINAL design: no bear, no rabbit, no fox, no chicken, no cat, no top hat, no bow tie, no microphone, not from Five Nights at Freddy's or any existing game. No glass, no window. In the BOTTOM LEFT corner, small, the same rectangular webcam overlay: the young streamer of the third image redrawn in anime style screams in terror, hair standing up, hands on his face, headphones knocked askew. {HANDS} {NOTEXT}
- purpose: скример: сова из чемодана, ни с того ни с сего
- avoid: 0.00 0.78 0.38 0.22; 0.20 0.15 0.65 0.45
- fnafer: 0.18 0.88

### vid_horror_laugh
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: после скримера его вебка на весь кадр: нервно ржёт, наушники набок, «не страшно».
- gen: edit vid_horror_facecam
- time: none
- prompt: {EDIT_STYLE} The same streamer, the same webcam close-up, the same acid-green room light. Change only his pose and face: the jump scare is over, he slumps back in the gaming chair laughing shakily, hair standing on end, one headphone earcup knocked off his ear, a hand pressed to his chest over his pounding heart, the other hand giving a trembling thumbs up, tears of fright in the corners of his eyes, a crooked forced grin. {HANDS} {NOTEXT}
- purpose: «не страшно», говорит он, держась за сердце
- avoid: 0.30 0.05 0.40 0.70
- fnafer: 0.50 0.35

### nika_call_tense
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: Ника напряглась: капюшон, колени к груди, кружка в обеих руках.
- gen: edit nika_call
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same cramped dorm room, the same lamp, the shelf, the hoodie and the headphones, the same framing. Change only her pose and face: Nika (the woman of the second image) has pulled the hood of her faded dark-green hoodie up over her head, knees drawn up to her chest, she clutches the mug with the chipped handle in both hands in front of her chin, eyes wide and fixed on her screen, not blinking, lips pressed together. {HANDS} {NOTEXT}
- time: night
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45

### nika_call_scream
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: скример: Ника визжит в микрофон, кружка летит.
- gen: edit nika_call_tense
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same cramped dorm room, the same lamp, the shelf, the same hood up, the same framing. Change only the moment: Nika (the woman of the second image) SCREAMS, jerking back from the screen, mouth wide open, eyes squeezed shut, both hands thrown up, the mug flying out of her hands and splashing tea in an arc; the hood half slipping off her head. Thin black manga shock lines around her, slight motion blur. {HANDS} {NOTEXT}
- time: night
- purpose: она визжит от скримера
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45

### laptop_night_tense
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: он наклонился к ноутбуку, лицо в его свете, не дышит.
- gen: edit laptop_night
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base: keep the dark study at night, the arched rainy windows, the desk, the laptop with its blank glowing grey-blue screen, the cold cup, the light, the camera and the framing exactly as they are. Change only the man (the face and hair of the second image, black shirt with rolled sleeves): he has leaned in close to the laptop, elbows on the desk, chin on his knuckles, eyes narrowed and fixed on the screen, tense, his face lit cold by the screen; the tired dark circles under his eyes stay. {HANDS} {NOTEXT}
- time: night
- purpose: он тоже втянулся
- avoid: 0.30 0.20 0.40 0.55; 0.56 0.37 0.09 0.12
- papik: 0.58 0.42

### laptop_night_flinch
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: скример: он отшатнулся от ноутбука, стул назад, рука на груди.
- gen: edit laptop_night_tense
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base: keep the dark study at night, the arched rainy windows, the desk, the laptop with its blank glowing grey-blue screen, the cold cup, the light, the camera and the framing exactly as they are. Change only the man (the face and hair of the second image, black shirt with rolled sleeves): he has jerked back from the laptop so hard that his chair tips back on two legs, one hand clutching his chest, the other gripping the edge of the desk, eyes wide, mouth open in a short yelp; the cold cup rocks and spills a little on the desk. Thin black manga shock lines around him. {HANDS} {NOTEXT}
- time: night
- purpose: он вздрогнул и вскрикнул
- avoid: 0.30 0.20 0.40 0.55; 0.56 0.37 0.09 0.12
- papik: 0.55 0.40

### vid_bunker_still
5.8б «Ваня Бластер»: после «всем мира и добра» — тизер следующего выпуска: Ваня у самодельного самогонного аппарата («нас ещё самогонный аппарат ждёт»). Композиция по кадру из реального DIY-видео, который прислал автор (2026-11-30): самого человека с того кадра не рисуем и в refs не даём, в кадре только наш Ваня. Набивка колонны — мелко порубленные металлические мочалки, как на вырезке колонны из того кадра (`art/refs-local/still-column.png`, без человека, в git не идёт); база композиции — первый вариант кадра (`art/refs-local/still-base.webp`): в нём мочалки вышли тёмными комками, похожими на какашки, потом круглыми шарами (автор: «перерисуй»).
- gen: ref, 1024x1024
- time: none
- refs: art/refs-local/still-base.webp art/refs-local/still-column.png
- prompt: {EDIT_STYLE} The first image is the base: keep the man, his pose, his face and grin, the bunker, the lamps, the shelves, the milk-can boiler with the thermometer, the hoses, the copper coil in the top jar and the framing exactly as they are. Change only what fills the lower glass jars of the tall column: no round balls, no lumps, no separate pads. Every lower jar is densely and evenly packed from wall to wall with small chopped pieces of stainless-steel scouring wire, exactly like the jars of the column in the second image: a fine glittering silver-grey granular texture of thousands of tiny metal curls with tiny white glints, the same everywhere in the jar, light silver, not dark. Blue rubber rings where the jars join, a thin metal rod running along the column. {NOTEXT}
- purpose: тизер: «нас ещё самогонный аппарат ждёт»
- avoid: 0.62 0.00 0.38 1.00; 0.40 0.62 0.30 0.38
- vanya: 0.30 0.30

### laptop_day
- gen: edit laptop_night
- prompt: {EDIT_STYLE} The first image is the base: the same study, the same desk, laptop, cup, the man hunched at the laptop and the framing, exactly as they are. Change only the light: it is now an overcast grey DAY, soft flat daylight comes through the arched windows with rain streaks and lights the desk and the room; no night, no dark room, no cold glow only from the screen, the room is evenly lit. He still has dark circles under his eyes. The laptop screen stays completely blank, plain flat grey-blue. {NOTEXT}
- time: day
- screen: 0.45 0.32 0.30 0.28
- avoid: 0.30 0.20 0.40 0.55
- papik: 0.28 0.38

### overdo_study
5.7б «Перегиб»: днём в кабинете она стоит у его стола и шутит, он не смотрит на неё.
- gen: edit laptop_day
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: keep the study in grey daylight, the desk, the laptop, the man hunched at it and the framing exactly as they are. Change only this: {KUNI} (the girl of the second image) now stands right behind his chair at his shoulder, leaning a little forward with one hand on her hip, a teasing smirk with her small fang, tail curled up playfully, looking at his screen. He keeps looking at the laptop, tired, not at her. {HANDS} {NOTEXT}
- time: day
- avoid: 0.25 0.08 0.45 0.75; 0.31 0.30 0.11 0.20; 0.52 0.16 0.11 0.20
- papik: 0.36 0.42
- kuni: 0.57 0.27

### dosto_papik_ask
5.9б «Раскольников»: он задаёт вопрос, не отрываясь от ноута. Крупно, правая панель первой страницы.
- gen: edit overdo_study
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: it fixes the study (grey daylight, bookshelves, arched windows, the desk, the grey laptop), the man (short brown hair, brown eyes, black shirt) and the catgirl (long dark-blue hair, blue eyes, white maid headband, black-and-white maid dress, blue cat ears and tail; the girl of the second image). Redraw it as a NEW camera shot: Medium close-up of HIM only, in profile from the left, hunched at the laptop, a deadpan tired face, eyes on the screen, one eyebrow slightly raised as if he asks something idle. Of her only a blurred white apron edge and a hand on a hip at the far right edge of the frame. {HANDS} {NOTEXT}
- time: day
- avoid: 0.2 0.15 0.45 0.65
- papik: 0.40 0.45

### dosto_kuni_smug
5.9б «Раскольников»: её ответ. Крупно, левая панель первой страницы.
- gen: edit overdo_study
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: it fixes the study (grey daylight, bookshelves, arched windows, the desk, the grey laptop), the man (short brown hair, brown eyes, black shirt) and the catgirl (long dark-blue hair, blue eyes, white maid headband, black-and-white maid dress, blue cat ears and tail; the girl of the second image). Redraw it as a NEW camera shot: Close-up of HER only, from the chest up, leaning toward the viewer with a smug know-it-all grin and a small fang, one eyebrow up, eyes narrowed, tail curling in the corner. The man is only a blurred dark shoulder at the far left. Plenty of plain study wall and window to the right of her head. {HANDS} {NOTEXT}
- time: day
- avoid: 0.15 0.12 0.4 0.5
- kuni: 0.35 0.35

### dosto_hih
5.9б «Раскольников»: «ХИХ». Она прыскает, прикрыв рот рукой, опираясь локтем на его плечо; он по-прежнему не отрывается от ноута.
- gen: edit overdo_study
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: it fixes the study (grey daylight, bookshelves, arched windows, the desk, the grey laptop), the man (short brown hair, brown eyes, black shirt) and the catgirl (long dark-blue hair, blue eyes, white maid headband, black-and-white maid dress, blue cat ears and tail; the girl of the second image). Redraw it as a NEW camera shot: Waist-up two-shot, a bit lower angle: she bends over his shoulder giggling, one hand covering her mouth, eyes closed in a happy squint, ears perked, a tiny manga sparkle by her cheek and a few small laughing lines; he stays hunched at the laptop with a flat unamused face. Empty wall space upper right for a sound word. {HANDS} {NOTEXT}
- time: day
- avoid: 0.15 0.15 0.35 0.7; 0.50 0.15 0.30 0.35
- papik: 0.57 0.32
- kuni: 0.34 0.36

### dosto_papik_turn
5.9б «Раскольников»: он поворачивает к ней голову: «ты же не читала Достоевского». Крупно, правая панель второй страницы.
- gen: edit overdo_study
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: it fixes the study (grey daylight, bookshelves, arched windows, the desk, the grey laptop), the man (short brown hair, brown eyes, black shirt) and the catgirl (long dark-blue hair, blue eyes, white maid headband, black-and-white maid dress, blue cat ears and tail; the girl of the second image). Redraw it as a NEW camera shot: Close-up of HIM only, head turned over his shoulder toward her, brows slightly knitted, a probing level look, no smile; her only a soft-focus white apron at the far right edge. Window light on his cheek. {HANDS} {NOTEXT}
- time: day
- avoid: 0.25 0.15 0.45 0.65
- papik: 0.45 0.40

### dosto_blank
5.9б «Раскольников»: «в дневнике у меня нет записи». Крупно, левая панель второй страницы: улыбка ушла.
- gen: edit overdo_study
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: it fixes the study (grey daylight, bookshelves, arched windows, the desk, the grey laptop), the man (short brown hair, brown eyes, black shirt) and the catgirl (long dark-blue hair, blue eyes, white maid headband, black-and-white maid dress, blue cat ears and tail; the girl of the second image). Redraw it as a NEW camera shot: Close-up of HER only, chest up, the smile is gone, lips slightly parted, blue eyes unfocused and looking down and aside, cat ears lowered, no sweat drop and no manpu; the man is only a dark blurred shoulder at the far left. Plain wall and window right of her head. {HANDS} {NOTEXT}
- time: day
- avoid: 0.10 0.12 0.40 0.55
- kuni: 0.30 0.35

### dosto_shelf
5.9б «Раскольников»: «не знаю. просто… откуда-то знаю этот факт». Широко, низ второй страницы: она стоит у стеллажа, он далеко за столом.
- gen: edit overdo_study
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: it fixes the study (grey daylight, bookshelves, arched windows, the desk, the grey laptop), the man (short brown hair, brown eyes, black shirt) and the catgirl (long dark-blue hair, blue eyes, white maid headband, black-and-white maid dress, blue cat ears and tail; the girl of the second image). Redraw it as a NEW camera shot: Wide shot: she stands in the foreground at the tall bookshelf, her back three-quarters to us, one hand lifted and stopped halfway toward the book spines (spines blank, no letters), her head tilted, ears low, looking at the books as if she half remembers them. He is small at the desk far in the background, hunched at the laptop. Calm grey daylight. {HANDS} {NOTEXT}
- time: day
- avoid: 0.15 0.10 0.40 0.60
- papik: 0.78 0.55
- kuni: 0.35 0.35

### overdo_study_frozen
«Он не огрызается. Это страшнее.» (волна 8 D: оба лица спокойные, она улыбается дальше): её ухмылка застывает. Вариант `overdo_study`.
- gen: edit overdo_study
- prompt: {EDIT_STYLE} The first image is the base: keep the study in grey daylight, the desk, the laptop, the man at it, the catgirl behind his chair, both poses and the framing exactly as they are. Change only her face: her teasing smirk freezes into a stiff, unsure half-smile, her blue eyes wide and uncertain, a single big manga sweat drop at her temple, her cat ears lowered to the sides. His face stays exactly as it is. Her hair keeps exactly its dark navy-blue colour with lighter sky-blue ends. {HANDS} {NOTEXT}
- time: day
- avoid: 0.25 0.08 0.45 0.75
- papik: 0.57 0.35
- kuni: 0.66 0.24


### overdo_laptop
5.7б «Перегиб»: его ноутбук из-за плеча днём, экран читается. Две вырезки одного кадра: чат с Никой («86 гигов» — «влезет»),
потом он переключается на торрент (`kinchik… 17%`). Немой посев «На краю контекста»: читатель видит «он не смотрит на
неё», а про диск поймёт только у `history | grep kinchik` (автор 2026-12-02).
- gen: edit laptop_feed
- refs: docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} The first image is the base: keep the over-the-shoulder camera, the laptop seen almost straight on filling the right two thirds, the desk, the paper coffee cup and the framing exactly as they are. Change only this: it is now an overcast grey DAY, soft flat daylight from the arched rainy window lights the desk and the room evenly; no night, no cold glow only from the screen. In the left foreground, a little out of focus, his shoulder in the black shirt and the back of his head with the dark chestnut-brown hair (undercut on his left side): he sits hunched forward, tired, the edge of his cheek shows NO smile, his mouth a flat tired line. The laptop screen stays a large completely blank, plain flat evenly lit grey-blue rectangle, nothing on it, no interface. {NOTEXT}
- time: day
- purpose: он переписывается с Никой и качает кинчик, пока Куня шутит; посев полного диска
- papik: 0.20 0.45
- screen: 0.341 0.148 0.613 0.723
- avoid: 0.341 0.148 0.613 0.723; 0.10 0.25 0.22 0.45
### plates
- gen: ref, 1216x832
- refs: laptop_day docs/locations/mansion/kitchen.webp
- prompt: {EDIT_STYLE} The first image is the base: the same desk and laptop in the same study in soft grey daylight. Close view of the desk beside the laptop: a row of untouched plates and bowls with cold food, a skin on the soup, a cold sandwich, three cups; the man is not in the frame, flat overcast daylight from the window, no night. {NOTEXT}
- time: day
- avoid: 0.20 0.30 0.60 0.45

### tooth
Волна 7 D: прежняя версия вышла в другой, полуреалистичной манере, с другим лицом и стрижкой; теперь по `laptop_day` того же дня.
- gen: ref, 1216x832
- time: day
- refs: laptop_day docs/characters/owner/papik-dream-face.png
- prompt: New panel for the same anime manga. {STYLE} Drawn in exactly the same anime style, line art and muted grey colouring as the first image, and the same man as in the first image: the same face, the same dark chestnut-brown undercut hair with the fringe falling over his right brow, the same black shirt. Close-up of him at the desk in the same study on the same grey rainy day, three-quarter view, chewing with his jaw on one side and wincing, one eye squeezed shut, two fingers of his right hand pressed to his cheek over the sore tooth, mouth closed, nothing in his mouth. Only ONE person and only his ONE visible hand in the whole frame: no laptop and no other hands anywhere in the picture. The bookshelves and the rainy arched window behind him, out of focus. {HANDS} {NOTEXT}
- avoid: 0.25 0.05 0.50 0.85
- papik: 0.50 0.40

### wake_lap_base
- gen: ref, 1216x832
- refs: docs/locations/mansion/study.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Grey rainy morning in the study from the first image. {PAPIK} (the man from the second image) lies on the dark leather sofa asleep with his head on the lap of {KUNI} (the girl from the third image), who sits upright at the end of the sofa, asleep herself with her chin on her chest, one hand resting on his hair, ears relaxed, tail hanging. Her bell is still. Chaste, tender. {HANDS} {NOTEXT}
- avoid: 0.25 0.30 0.50 0.50
- papik: 0.40 0.55
- kuni: 0.60 0.40


### wake_lap
- gen: edit wake_lap_base
- refs: docs/props/oracle/oracle.webp
- prompt: {EDIT_STYLE} Keep the sofa, the two sleeping characters, their poses and clothes, the window and the whole framing exactly as they are. Change only this: the small brass automaton in the glass dome on the left shelf becomes exactly the Oracle machine from the second image: a brass automaton with NO glass dome, NO glass cover of any kind (the brass gears on top are open), two round glass bulbs on curved brass arms at the front, a wide horizontal paper slot, standing on its dark wooden cabinet; keep it small and in the same place, as part of the room. {NOTEXT}
- time: morning
- avoid: 0.40 0.05 0.45 0.85
- papik: 0.62 0.55
- kuni: 0.75 0.20

### soup_stare_base
- gen: ref, 1216x832
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-face.png
- prompt: New panel for the same anime manga. {STYLE} Morning in the kitchen from the first image. {KUNI} (the second image) stands beside a table and has just put down a steaming bowl of soup and a spoon in front of the seated, tired {PAPIK} (the third image's face, black shirt); she looks straight at him, arms crossed over her white apron, firm and worried. {HANDS} {NOTEXT}
- avoid: 0.25 0.10 0.50 0.60
- kuni: 0.40 0.30
- papik: 0.65 0.35

### soup_stare
Reader wave w5 D: the warm sunny kitchen jumped out of the grey rainy stretch («серый день, как все»): the same overcast light.
- gen: edit soup_stare_base
- time: day
- prompt: {EDIT_STYLE} Keep {KUNI} and {PAPIK}, their poses, clothes and faces, the table in front of them and the framing exactly as they are. Change only this: there is exactly ONE wooden table in the whole frame; remove the second long island table with cups in the background, behind him there is only the plain kitchen wall, the window and shelves. On the table in front of him lies only a single plain white bowl of steaming soup; remove the saucer, the spoon, the cup and anything else from the table. And change the light: it is the grey rainy day of the whole chapter, an overcast sky and rain streaks on the window glass, soft cool diffuse grey daylight in the kitchen, no warm golden sunlight, no sunbeams, no orange glow. {NOTEXT}
- avoid: 0.12 0.15 0.70 0.80
- kuni: 0.70 0.22
- papik: 0.30 0.35

### soup_eat
Reader wave w6 D: «Он ест. Медленно.» stood over soup_stare, where his hands lie on the table and the soup is untouched.
- gen: edit soup_stare
- time: day
- prompt: {EDIT_STYLE} Keep the grey rainy overcast light, the kitchen, the catgirl maid standing beside the table with her arms crossed looking down at him, her face, hair, ears and maid dress, his face, hair, black shirt and the framing exactly as they are. Change only him: he is now eating the soup, slowly: his right hand holds a metal spoon lifted from the bowl towards his mouth, his head slightly lowered over the white bowl of steaming soup, his left forearm resting on the table with the silver wristwatch on his LEFT wrist. {HANDS} {NOTEXT}
- shows: он ест суп ложкой, она стоит рядом со скрещёнными руками
- avoid: 0.12 0.15 0.70 0.80
- kuni: 0.70 0.22
- papik: 0.30 0.35

### one_bowl_clean
- gen: ref, 1216x832
- refs: soup_stare docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Close view at the kitchen table of the first image: exactly ONE wooden table in the whole frame (no second table, no long island table in the background; behind it is only the softly blurred kitchen wall with the sunny window). One white bowl of steaming soup stands in the middle of the table with two spoons in it, one held by his hand (silver steel wristwatch on his LEFT wrist, rolled black sleeve) coming from the left, and one held by her small hand coming from the right, the spoons about to touch. Her hand and her whole arm are completely bare skin from fingertips to shoulder, bare arms, no sleeves, no cuffs, no white band, no fabric on the arm (the sleeveless maid dress of the second image, the white apron strap at the edge). {HANDS} {NOTEXT}
- avoid: 0.25 0.25 0.50 0.50

### one_bowl
- gen: edit one_bowl_clean
- time: day
- prompt: {EDIT_STYLE} Change only the man's left-hand accessory: replace the silver steel wristwatch on his wrist with a very thin, narrow, delicate gold chain bracelet (a simple fine gold chain, NO watch, no dial, no metal strap). Keep everything else exactly the same: the same hand, the same pose, spoons, bowl, table, her bare arm and the whole composition.
- shows: тонкая золотая цепочка вместо часов
- avoid: 0.25 0.25 0.50 0.50

## 5.5 Ванная

### bath_kneel
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/bathroom.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Exactly the bathroom from the first image: pale grey-green marble, the white enamel bathtub on brass lion's feet on the right, the frosted window with a candle at the back, candlelit warm light and soft steam. {PAPIK} (second image) kneels on the marble floor beside the tub, seen from the side, bent forward with his head over the tub, his black shirt with the sleeves rolled, eyes closed. {KUNI} (third image, uniform, sleeves pushed up) stands behind him with a small jug. Chaste, warm, steam. {HANDS} {NOTEXT}
- avoid: 0.20 0.25 0.60 0.60
- kuni: 0.37 0.13
- papik: 0.70 0.38

### towel_head
«Полотенце прилетает ему на голову. Молча.»: полотенце видно, оно на нём.
- gen: edit bath_kneel
- time: night
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the bathtub, the window with the candle, the catgirl standing with the small jug, the man kneeling at the tub and the framing exactly as they are. Change only this: a big fluffy white towel has been thrown over the man's head; it covers his wet hair and hangs down over his ears, the back of his neck and his shoulders, his face half hidden under its edge. He is still kneeling at the tub. {NOTEXT}
- shows: полотенце у него на голове
- has: towel
- avoid: 0.05 0.05 0.55 0.90
- kuni: 0.37 0.12
- papik: 0.70 0.35


### towel_throw
«Полотенце прилетает ему на голову. Молча.» (волна 3 D #9: на towel_head оно уже лежит, броска не было): кадр самого броска.
- gen: edit bath_kneel
- time: night
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the bathtub, the window with the candle, the man kneeling at the tub with his head bowed and the framing exactly as they are. Change only this: the catgirl maid has just thrown a big fluffy white towel at him. Her right arm is still stretched out towards him after the throw, the small jug held against her chest in her left arm; her face calm and unimpressed, lips pressed, saying nothing. The white towel flies through the air between them, unfolding, a moment before it lands on his wet bowed head, a few drops of water flying. Her uniform exactly as in the reference: short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs. {HANDS} {NOTEXT}
- shows: полотенце в воздухе; её вытянутая рука
- has: towel
- avoid: 0.20 0.05 0.55 0.70
- kuni: 0.37 0.12
- papik: 0.72 0.33

### fingers_hair_clean
- gen: ref, 1216x832
- refs: bath_kneel docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base. Extreme close-up: the small bare hands and bare arms of the catgirl from the second image, completely bare skin from fingertips to shoulder, no sleeves, no cuffs, no white bands, no fabric on the arms at all, work soap foam into his wet dark chestnut hair with the undercut, his shaved left side, the nape of his neck, thin plain gold chain, a bit of foam running down. Steam. {HANDS} {NOTEXT}
- avoid: 0.25 0.25 0.50 0.50

### fingers_hair
- gen: edit fingers_hair_clean
- time: none
- prompt: {EDIT_STYLE} The picture currently shows THREE hands on his head. Remove the leftmost hand and its arm entirely (the hand at the far left whose arm comes from the bottom-left corner), so that exactly TWO hands remain: the two small bare hands coming from the right (hers). Fill the removed area naturally with his hair and soap foam and the blurred bathroom. Keep everything else exactly the same.
- shows: ровно две руки Куни на его голове
- avoid: 0.25 0.25 0.50 0.50; 0.23 0.48 0.16 0.40
- papik: 0.30 0.65

### bath_wash
«Держи лицо» / «чё напрягся-то?» (wave 2 D): на `bath_kneel` она стоит поодаль с кувшином, а текст говорит «она массирует». Здесь она вплотную за ним, руки у него в пене.
- gen: edit bath_kneel
- refs: fingers_hair docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the bathtub on lion's feet, the frosted window with the candle, the washbasin, the camera and the framing exactly as they are. Change only this: the young man kneels at the tub with his head bowed low over it, his dark chestnut-brown hair wet and full of white soap foam as in the second image, eyes closed, shoulders tense. The catgirl maid no longer stands apart by the washbasin: she stands right behind him, close, leaning over his back, both her small bare hands buried in the foam of his hair, massaging his scalp, looking down at the top of his head with a small sly smile; her long blue tail curls lazily behind her. Her uniform exactly as in the third image: short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs. The small jug now stands on the rim of the tub. {HANDS} {NOTEXT}
- shows: её руки в пене у него в волосах; она вплотную за ним; кувшин на бортике
- time: night
- avoid: 0.20 0.25 0.60 0.60
- kuni: 0.55 0.13
- papik: 0.74 0.36

### tail_sway
- gen: ref, 1216x832
- refs: bath_kneel docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base, same bathroom. Low view of the girl's lower half from behind: the hem of the black dress and white apron, black stockings, and the long blue cat tail swaying slowly in a lazy curve, the man kneeling in front of her partly seen at the edge. Steam. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50

### towel_reverse
- has: towel
- gen: ref, 1216x832
- time: night
- refs: bath_kneel docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same bathroom. Now {PAPIK} sits on the closed edge of the bathtub with a big white towel over his head and wet hair, and {KUNI} stands in front of him drying his hair with the towel, rubbing gently with both hands; she is the one in charge and he is awkward, eyes closed, a faint blush. Her ears twitch. A mirror of the scene where he dried her hair. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.50 0.60
- papik: 0.60 0.45
- kuni: 0.40 0.40

### bath_kneel_bare
Автор: голову в рубашке не моют. `bath_kneel` без рубашки, на нём только брюки (торс по `ch1/stairs_catch`).
- gen: edit bath_kneel
- refs: ch1/stairs_catch
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the bathtub, the window with the candle, the catgirl maid standing apart with the small jug, the man kneeling at the tub and the framing exactly as they are. Change only his clothes: he is shirtless now, no shirt at all, his bare back, shoulders, arms and slim wiry torso uncovered as in the second image, only his black trousers stay on; his wristwatch and thin gold chain stay; his face, hair and pose exactly the same. {HANDS} {NOTEXT}
- shows: он без рубашки на коленях у ванной; она поодаль с кувшином
- time: night
- avoid: 0.20 0.25 0.60 0.60; 0.34 0.17 0.05 0.08; 0.68 0.36 0.06 0.09
- kuni: 0.36 0.21
- papik: 0.71 0.41

### bath_wash_bare
«Что-то мягкое касается его спины»: она наклоняется над ним сзади, грудью к его голой спине, руки в пене (бытовая поза, не эротика: так моют голову со спины).
- gen: edit bath_wash
- refs: bath_kneel_bare docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the bathtub, the window with the candle, the camera and the framing. Change only this. The young man is shirtless like in the second image: bare back and shoulders, only his black trousers, foam in his hair, head bowed over the tub, eyes closed. The catgirl maid, fully dressed in her usual maid uniform from the third image (black dress, white apron covering her front, short puffed sleeves with a white frill, bare forearms), washes his hair from behind in an ordinary everyday way: she leans forward over him so far that the front of her apron rests flat against his upper back between his shoulder blades, her body in full contact with his back, no gap between them, her chin just above his head, both her hands reaching over his head into the soap foam. A plain domestic hair-washing pose, like a sister or a hairdresser leaning over, nothing suggestive. The small jug stands on the rim of the tub. {HANDS} {NOTEXT}
- shows: она прижалась к его голой спине, руки в пене у него в волосах; он без рубашки; кувшин на бортике
- time: night
- avoid: 0.20 0.25 0.60 0.60
- kuni: 0.55 0.13
- papik: 0.74 0.36

### bath_wash_lean
`bath_wash_bare`, но контакт виден: она подалась вперёд, её грудь (в фартуке) лежит на его верхней спине (бытовая поза мытья головы со спины).
- gen: edit bath_wash_bare
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, both people, their clothes, the foam, the jug and the framing exactly as they are. Change only her position by a few centimetres: the maid steps one small step closer and leans her upper body further forward over the kneeling man, so that the front of her body in the white apron now visibly rests against his bare upper back and shoulder, touching it, with no gap and no air between her apron and his back, the way anyone leaning over a person to wash their hair from behind ends up touching their back. Her arms keep reaching over his head into the foam, her face keeps the same small smile. An ordinary everyday hair-washing pose, fully clothed on her side, not suggestive. {HANDS} {NOTEXT}
- shows: она прижалась к его голой спине, руки в пене у него в волосах; он без рубашки; кувшин на бортике
- time: night
- avoid: 0.20 0.25 0.60 0.60
- kuni: 0.56 0.27
- papik: 0.72 0.37

### bath_wash_long
`bath_wash_lean` много позже: «она моет дольше, чем нужно» без подписи (ветка «Остаться», full-w1). Свеча на подоконнике догорела до огарка.
- gen: edit bath_wash_lean
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, both people, their clothes, their poses, the foam and the framing exactly as they are, it is the same moment much later. Change only these things: the tall candle on the windowsill has burnt down to a short stub with a thick puddle of melted wax and long wax drips down the candlestick; the steam over the bathtub is thicker; the man's face is fully relaxed and blissful, eyes peacefully closed, his shoulders sunk; the maid's eyes are half-closed and soft, a faint warm blush on her cheeks, her fingers still deep in his foamy hair, slow. Her hair stays exactly the same dark navy blue with the light blue tips as in the base. {HANDS} {NOTEXT}
- shows: свеча догорела до огарка, пар гуще; он расслаблен, глаза закрыты; она с полуприкрытыми глазами, пальцы у него в волосах
- time: night
- avoid: 0.30 0.08 0.48 0.55
- kuni: 0.53 0.17
- papik: 0.73 0.41

### towel_head_bare
`towel_head` без рубашки (полотенце на голове, голые плечи).
- gen: edit towel_head
- refs: bath_kneel_bare
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the catgirl with the jug, the towel over the man's head and the framing exactly as they are. Change only his clothes: he is shirtless now, no shirt at all, his bare back, shoulders, arms and slim wiry torso uncovered as in the second image, only his black trousers stay on; his wristwatch and thin gold chain stay; his face, hair and pose exactly the same. {HANDS} {NOTEXT}
- shows: полотенце у него на голове; он без рубашки
- has: towel
- time: night
- avoid: 0.05 0.05 0.55 0.90; 0.34 0.17 0.05 0.08; 0.67 0.37 0.09 0.10
- kuni: 0.36 0.21
- papik: 0.71 0.42

### towel_throw_bare
`towel_throw` без рубашки.
- gen: edit towel_throw
- refs: bath_kneel_bare
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the catgirl with her arm stretched out after the throw, the towel in the air and the framing exactly as they are. Change only his clothes: he is shirtless now, no shirt at all, his bare back, shoulders, arms and slim wiry torso uncovered as in the second image, only his black trousers stay on; his wristwatch and thin gold chain stay; his face, hair and pose exactly the same. {HANDS} {NOTEXT}
- shows: полотенце в воздухе; её вытянутая рука; он без рубашки
- has: towel
- time: night
- avoid: 0.20 0.05 0.55 0.70
- kuni: 0.37 0.12
- papik: 0.72 0.33

### jug_handoff_bare
«Тормоз» (brake): она молча суёт ему кувшин и уходит. Было плашкой «Она молча отдаёт ему кувшин. Выходит.» (reader-review full-w1, mangaka §1).
- purpose: она обиделась на «давай я сам» и уходит, не сказав ни слова; кувшин теперь у него
- gen: edit bath_kneel_bare
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the bathtub on lion's feet, the window with the candle, the washbasin, the sconces, the camera and the framing exactly as they are, and the man's bare torso, black trousers, wristwatch and thin gold chain. Change only this. The young man still kneels at the tub, his wet chestnut-brown hair full of white soap foam, foam dripping on his bare shoulders; he holds the small white jug awkwardly in both hands against his chest, as if it was just pushed into them, and looks after her over his shoulder, lost, mouth slightly open. The catgirl maid (her uniform exactly as in the second image: short puffed black sleeves with a small white frill, bare forearms, no cuffs; long dark-blue hair with lighter blue ends) has turned her back on him and walks briskly out of the frame on the LEFT, past the washbasin, already half cut by the left edge: chin up, eyes closed, a sulky offended pout in profile, her tail stiff and straight down behind her, her empty hands balled into small fists at her sides. Thin black manga motion lines behind her stride, from him to the left edge. {HANDS} {NOTEXT}
- shows: он на коленях с кувшином в руках и пеной в волосах смотрит ей вслед; она обиженно уходит влево за край кадра
- time: night
- avoid: 0.10 0.05 0.22 0.30; 0.55 0.20 0.22 0.42
- papik: 0.68 0.33
- kuni: 0.21 0.15

### towel_reverse_bare
`towel_reverse` без рубашки: она сушит ему голову, он сидит на бортике голый по пояс.
- gen: edit towel_reverse
- refs: ch1/stairs_catch
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the catgirl drying his hair with the towel, the towel, his blush and the framing exactly as they are. Change only his clothes: he is shirtless now, no shirt at all, his bare back, shoulders, arms and slim wiry torso uncovered as in the second image, only his black trousers stay on; his wristwatch and thin gold chain stay; his face, hair and pose exactly the same. {HANDS} {NOTEXT}
- shows: она сушит ему голову полотенцем; он без рубашки
- has: towel
- time: night
- avoid: 0.30 0.20 0.50 0.60; 0.37 0.19 0.07 0.10; 0.53 0.32 0.13 0.17
- papik: 0.60 0.41
- kuni: 0.41 0.24

### towel_reverse_bare_gloom
Манпу к «"Настоящую".» (5.4): её руки с полотенцем замирают, над ней мрак (волна 7 D: лицо спокойное). Вариант `towel_reverse_bare`.
- gen: edit towel_reverse_bare
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the catgirl with the towel on his head, the shirtless young man, both poses and the framing exactly as they are. Add only a classic manga gloom effect on the catgirl: a few dark vertical hatching lines hanging down over her forehead and the top of her head only, a soft shadow over her forehead and brow; her face stays fully drawn and clearly visible: both wide blank blue eyes with pupils and highlights, her nose and her small mouth, her skin tone, all clearly drawn with their outlines, never covered by a black band or blob; her cat ears drooping flat; her hands frozen on the towel. His face stays as it is. Her hair keeps exactly its dark navy-blue colour with lighter blue ends. {HANDS} {NOTEXT}
- shows: она сушит ему голову полотенцем; он без рубашки
- has: towel
- time: night
- avoid: 0.30 0.20 0.50 0.60

### tail_sway_bare
«Хвост медленно ходит туда-сюда»: движение хвоста нарисовано (манга-штрихи движения), его рука у края голая.
- gen: edit tail_sway
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the girl's legs, dress and apron and the framing exactly as they are. Change only two things. 1) Her long blue cat tail is in motion, swaying from side to side: draw it with manga motion effects, a soft motion blur smear along the tail, two or three curved white speed lines following its arc, and one faint translucent afterimage of the tail a little to the side. 2) The man kneeling at the right edge is shirtless: his arm is bare skin, no black sleeve; his black trousers stay. {NOTEXT}
- shows: хвост в движении (штрихи, смаз); его голая рука у края
- time: night
- avoid: 0.30 0.30 0.40 0.50

## 5.6 Родители

### phone_speaker
- gen: ref, 1216x832
- time: none
- refs: docs/locations/mansion/bathroom.webp
- prompt: New panel for the same anime manga. {STYLE} Close view in the same bathroom: a smartphone lies on the edge of the marble sink, screen up and glowing, a gilded mirror above and a candle behind it out of focus, a damp towel next to it. The screen is blank, plain flat dark grey. Nobody in the frame. {NOTEXT} {IPHONE}
- screen: 0.35 0.40 0.30 0.30
- avoid: 0.30 0.35 0.40 0.40

### ears_up
- gen: ref, 1216x832
- time: none
- refs: docs/characters/kuni/kuni-face.png docs/locations/mansion/bathroom.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up of the catgirl from the first image, head and shoulders, in the steamy candlelit bathroom: both blue cat ears shot straight up, eyes wide and shining, her lips parted, a blush across her cheeks, a small fang; she has just heard something that made her heart jump. {NOTEXT}
- avoid: 0.20 0.05 0.60 0.85
- kuni: 0.50 0.45

### towel_alone
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/bathroom.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} The same bathroom, empty now, steam thinning. {KUNI} (second image) stands alone, holding the damp white towel against her chest in both hands, head tilted down, a small private smile, ears half up. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.70
- kuni: 0.50 0.40

## 5.7 Юрфак

## 5.6б Краска

### towel_alone_hurt
«Полотенце в её руках так и висит. Мокрое.» после «настоящую» и его ухода (волна 8 D: на `towel_alone` она улыбалась и краснела, оба читателя). Вариант `towel_alone`.
- gen: edit towel_alone
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the catgirl, her place, the towel in her hands and the framing exactly as they are. Change only her face and posture: no smile and no blush at all; her eyes look down at the floor, empty and dull; her lips pressed together; her cat ears drooping flat; the damp towel hangs limp from her hands at her chest; a light classic manga gloom effect: a few faint dark vertical hatching lines over her forehead. Her hair keeps exactly its dark navy-blue colour with lighter sky-blue ends. {HANDS} {NOTEXT}
- has: towel
- time: night
- avoid: 0.30 0.20 0.40 0.70
- kuni: 0.50 0.40

### oka_behind
Автор: в `oka_inside` он сидит спиной к ходу машины. Здесь оба сзади, с заднего сиденья: Яра за рулём слева, он справа, оба лицом вперёд, дорога в лобовом.
- gen: edit oka_inside
- phone: other
- refs: docs/characters/yara/yara-face.png docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} The first image is the base: keep the cramped old car interior, the dashboard, the phone in its holder lighting up with an incoming call, the fish air-freshener on the mirror, the city traffic through the windscreen and the camera on the back seat exactly as they are. Change only the two people: both sit facing FORWARD in the direction of travel, seen from behind. Yara (second image: black hair in a messy bun, grey coveralls with paint stains) drives on the LEFT, we see the back of her head and her shoulder, her paint-stained hand on the wheel, her face only as a small sliver of profile. The man (third image: dark chestnut-brown undercut hair, black shirt) sits in the passenger seat on the RIGHT, squeezed in, knees up near the dashboard, facing the road; we see the back of his head and his shoulder, his face turned a little to the side in a three-quarter rear view so a bit of his cheek, nose and one eye show; his left hand holds the passenger door shut, gripping the inner handle of the door on his own RIGHT side. Exactly four hands in the whole frame (her two, his two); nobody sits in the back seat, no hand comes in from the edge or from behind the seats. His face and cheek are clean: no bruises, scratches, cuts or red marks anywhere on his skin (reader g6c: a bruise on his cheek). {HANDS} {NOTEXT}
- shows: оба лицом вперёд, со спины; она за рулём слева, он справа держит дверь; телефон на торпеде
- time: day
- avoid: 0.30 0.02 0.40 0.22
- papik: 0.76 0.30
- yara: 0.17 0.32

### oka_behind_map
`oka_behind` до звонка: на телефоне в держателе карта, не входящий вызов (волна 7 D: экран вызова был раньше «вжжж»).
- gen: edit oka_behind
- phone: other
- prompt: {EDIT_STYLE} The first image is the base: keep the car interior, both people, their poses, the traffic and the framing exactly as they are. Change only the screen of the phone in the holder on the dashboard: it shows a simple navigation map with a blue route line on a light street grid, NO incoming call, NO green or red buttons, no caller picture. {HANDS} {NOTEXT}
- shows: оба лицом вперёд, со спины; она за рулём слева, он справа держит дверь; телефон на торпеде
- time: day
- avoid: 0.30 0.02 0.40 0.22
- papik: 0.76 0.30
- yara: 0.17 0.32

### oka_aquarium
«Ока» Яры, расписанная под аквариум (YaraShop.cpp): то, о чём раньше только говорил текст.
- gen: ref, 1216x832
- time: day
- refs: docs/locations/workshop/workshop.webp docs/characters/yara/yara-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Daytime, outside the garage workshop of the first image, grey overcast sky, wet asphalt. A tiny old boxy Soviet microcar (a 1990s VAZ Oka, two doors, very small and square) parked by the open garage door, completely hand-airbrushed as an aquarium: deep blue-green water gradient, bright tropical fish on the bonnet, green seaweed rising from the sills, a big orange octopus spread over the driver's door, little bubbles up the roof. Yara (the girl of the second image, paint on her hands) leans on the open driver's door with a grin, car keys on one finger. {PAPIK} (the man of the third image) stands in front of the car staring at it in disbelief, a hand at the back of his neck. {HANDS} {NOTEXT}
- avoid: 0.30 0.02 0.40 0.25
- papik: 0.81 0.20
- yara: 0.63 0.27

### oka_inside
- gen: ref, 1216x832
- phone: other
- time: day
- refs: oka_aquarium docs/characters/yara/yara-face.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Inside the tiny cramped car of the first image, seen from the back seat between the two front seats, daytime city traffic through the windscreen. Yara (the girl of the second image) drives on the LEFT, relaxed, one paint-stained hand on the wheel. {PAPIK} (the man of the third image) is squeezed into the passenger seat on the RIGHT, knees up near the dashboard, holding the passenger door shut with one hand. Between them on the dashboard a phone in a cheap holder lights up with an incoming call (a plain glowing screen with a round avatar, no readable text). Old worn interior, an air-freshener fish hanging from the mirror. {HANDS} {NOTEXT}
- avoid: 0.30 0.02 0.40 0.22
- papik: 0.75 0.22
- yara: 0.20 0.33

### paint_shop
Магазин красок дяди Валеры. На пробковой доске у двери объявление «сдаётся бокс» с язычками: оттуда «всё-таки» Яры в гл. 8 (ch7/Workshop.cpp).
- gen: ref, 1216x832
- phone: none
- time: none
- refs: docs/characters/yara/yara-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} A small cluttered paint and spray-can shop, warm yellow light, floor-to-ceiling shelves of aerosol cans in every colour, tins of primer, rolls of masking tape. Behind a scratched wooden counter on the RIGHT stands the owner, a heavy-set man in his sixties with a big grey moustache and a stained canvas apron, reading glasses on his forehead. In front of the counter Yara (the girl of the first image) leans on it, and {PAPIK} (the man of the second image) stands beside her with a canvas bag over his shoulder, the corner of a sketchbook sticking out of it. On the LEFT wall by the door a cork board with paper ads; one ad with a row of tear-off phone tabs at the bottom, two tabs already torn off. {HANDS} {NOTEXT}
- avoid: 0.25 0.02 0.50 0.20; 0.27 0.18 0.10 0.17; 0.29 0.24 0.09 0.14; 0.46 0.35 0.09 0.16; 0.48 0.42 0.07 0.10; 0.74 0.28 0.11 0.17
- papik: 0.34 0.31
- yara: 0.53 0.47

### kamori_phone
5.6б: он показывает Яре портрет Камори — фото холста у себя на телефоне. Магазин, а не кабинет особняка (волна 1 D).
- gen: ref, 1216x832
- time: none
- refs: paint_shop ch4/portrait_study docs/characters/kamori/kamori-face.png docs/characters/yara/yara-face.png
- prompt: New panel for the same anime manga. {STYLE} Inside exactly the paint shop of the first image (warm yellow light, the shelves of spray cans out of focus behind). Over the scratched wooden counter a man's hand (black rolled sleeve, silver steel wristwatch on his LEFT wrist) holds a modern black smartphone towards the viewer; on its screen, filling the screen, a photo of the unfinished airbrush portrait on the easel from the second image: the woman of the third image (short asymmetrical ash-white hair with one long side lock, amber eyes, thin scar across the bridge of the nose, dark grey headset), half of the canvas still bare. On the right Yara (the girl of the fourth image: black hair in a messy bun, grey work overall) leans in over the counter and looks at the phone with a critical squint, one finger pointing at the portrait's collar. The photo on the phone is the only picture of the portrait in the frame. {HANDS} {NOTEXT} {IPHONE}
- shows: телефон с фото портрета; Яра тычет в воротник
- avoid: 0.25 0.10 0.70 0.70; 0.64 0.15 0.13 0.22
- yara: 0.71 0.30
- kamori: 0.42 0.25

### tab_tear
«Яра отрывает язычок от объявления «Сдаётся бокс, 20 м²». Прячет в карман.»
- gen: ref, 1216x832
- phone: none
- time: none
- refs: paint_shop docs/characters/yara/yara-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up at the cork board by the door of exactly the paint shop of the first image: a paper ad covered only with wavy pen squiggles, NO letters, NO words, nothing readable anywhere, not even a title and a row of tear-off phone tabs at the bottom, two tabs already missing. Yara's hand (the girl of the second image, paint-stained fingers, grey work overall sleeve) is tearing off one more tab with her thumb and finger, quickly, glancing over her shoulder; her face in profile at the right edge, a little guilty. Warm yellow shop light. {HANDS} {NOTEXT}
- shows: язычок отрывается
- avoid: 0.20 0.10 0.45 0.70
- yara: 0.90 0.30

### sketch_doodle
5.5, у кассы, пока дядя Валера ищет грунт: от скуки он водит карандашом в карманном скетчбуке из сумки. Посев блокнота
перед «а ты чё рисуешь вообще?» (автор 2026-11-29: блокнот и набросок Куни появлялись из ниоткуда). На свежей странице
только первые линии: уши и изгиб хвоста; готовый набросок (`sketch_kuni`) открывается лишь в ветке «Показать набросок».
- gen: edit sketch_kuni
- time: none
- purpose: показать, что у него есть скетчбук и он рисует по привычке, не раскрыв рисунок
- has: тот же прилавок и руки, что в `sketch_kuni`; сумка с краешком скетчбука была на `paint_shop`
- prompt: {EDIT_STYLE} The same wooden shop counter and the same man's hands of the first image, the same shelves of spray cans blurred behind. Now the small sketchbook lies open flat on the counter on a FRESH, almost blank page; his left hand holds the page down, his right hand holds a short pencil mid-stroke. On the blank page only a few first loose pencil lines: two small triangular cat ears and one long curving S-stroke of a tail, nothing else, no face, no figure, no maid dress. Graphite smudges on his fingertips and the side of his palm. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.40 0.25
- hair: hidden

### sketch_kuni_pencil
Исходный рисунок Куни в лавке (до 2026-11-30), который автор любит: база для `sketch_kuni`, где поправлен хват левой руки.
- frozen: the drawing the author loves, kept as the base of the grip edit (author 2026-11-30)
- gen: ref, 1216x832
- time: none
- refs: docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Close-up over a wooden shop counter: a man's two hands (and NO other hands) hold open a small sketchbook, thumbs on the page edges. On the page a loose quick pencil sketch of the catgirl maid of the first image, drawn mid-turn, the long tail swinging in a strong S-curve with motion lines; graphite smudges on the paper and on his fingertips. Shelves of spray cans blurred behind. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.40 0.25
- hair: hidden
- outfit: hidden

### sketch_kuni
Рисунок Куни в лавке, готовый. Хват (автор 2026-11-30): левая рука держит блокнот снизу, ладонь за задней обложкой, виден только большой палец вдоль переплёта; плашмя на левой странице так скетчбук не держат.
- gen: edit sketch_kuni_pencil
- prompt: {EDIT_STYLE} The first image is the base: keep the sketchbook, its open pages, the pencil drawing of the catgirl maid on the right page EXACTLY as it is (her pose, the grey pencil tail with its motion lines, the smudges; the drawing is not coloured), the man's right hand, the counter, the shelves and the light exactly as they are. Change only his LEFT hand: it no longer lies flat on the left page. It holds the sketchbook from BELOW: the palm and the four fingers are behind the back cover, out of sight; only the left THUMB shows, lying along the spine down the middle gutter, from the bottom edge up, pressing the pages open. The left page is now free, only its graphite smudges. Exactly two hands. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.40 0.25
- time: none
- hair: hidden
- outfit: hidden

### kuni_sniff
Дома после магазина: она нюхает его рукав. Ревность, которую он не видит.
- gen: ref, 832x1216
- world: house
- refs: docs/locations/mansion/hall.webp docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The mansion hall of the first image in the evening, warm candle light. {KUNI} (the girl of the second image) stands very close to {PAPIK} (the man of the third image, in his BLACK shirt, only his arm and side in the frame on the right, the black sleeve rolled up, a faint blue paint smudge on the cuff). Her maid dress has SHORT PUFFED SLEEVES with a white frill at the hem (not sleeveless), bare forearms. She lifts his forearm with both hands to her face and sniffs his sleeve like a cat, her nose touching the fabric, eyes narrowed and suspicious, ears flattened back, her blue tail puffed up and stiff behind her. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.96 0.20; 0.40 0.30 0.20 0.17; 0.84 0.00 0.16 0.12
- kuni: 0.50 0.36
- time: evening
- papik: 0.93 0.06

### kuni_sniff_twitch
Тот же кадр, «суп остыл, между прочим»: она злится, хвост дёргается (линии движения вместо подписи).
- gen: edit kuni_sniff
- world: house
- time: evening
- refs: docs/characters/kuni/kuni-maid.png
- prompt: Edit this anime manga panel. Keep EVERYTHING exactly as it is: the same framing, the same characters, poses, faces, hair colours, clothes, the hall, the light and the art style. Change only her long blue cat tail on the left: it is lashing angrily, the tip flicked sharply sideways with a fainter ghost afterimage of the tip where it was a moment ago, and thin black manga motion lines on top: two or three short curved arcs beside the tip tracing the whip of the swing and a few short twitch strokes around it, like an angry cat. The tail fur slightly bristled. {NOTEXT}
- shows: хвост дёргается с линиями движения
- avoid: 0.02 0.02 0.96 0.20; 0.40 0.30 0.20 0.17; 0.84 0.00 0.16 0.12
- kuni: 0.50 0.36
- papik: 0.93 0.06

### yara_phone
7, `parentsCall`: «да, мам.» / «нормально. нет. ем.» — Яра всё-таки взяла трубку и односложно отвечает маме (раньше стоял `ch4/yara_asks`, где она просит бокс у Ирины).
- gen: edit ch4/yara_asks
- phone: other
- time: day
- prompt: {EDIT_STYLE} Keep the workshop table, the lamp, the stencil board, the blue metallic helmet, the framing and the woman (her face, bun, coveralls, paint-stained hands) as they are. Change only her pose: she has put the airbrush down on the table and holds exactly ONE plain dark smartphone to her left ear with her left hand; her right hand lies empty and flat on the table next to the airbrush, nothing in it, nowhere near her face; only one phone in the whole picture; she looks down and to the side at the helmet, not at anyone, her face clearly visible, flat and tired, lips barely parted in a short reluctant answer, brows slightly drawn together, shoulders a little hunched, as if talking to her mother out of duty. {HANDS} {NOTEXT}
- purpose: Яра отвечает родителям по телефону — впервые взяла трубку (толчок Ирины), односложно
- shows: Яра у шлема с телефоном у уха, смотрит вниз
- avoid: 0.46 0.10 0.22 0.36; 0.22 0.42 0.26 0.46
- yara: 0.55 0.34

### yara_smile
7, `parentsCall`: после «ты же не обязана меня слушать» Яра улыбается шлему — без плашки, улыбка нарисована (была narrate «Яра улыбается. Шлему.» над `ch4/yara_helmet`).
- gen: edit ch4/yara_helmet
- time: day
- prompt: {EDIT_STYLE} Keep the workshop table, the lamp, the stencil board, the blue metallic helmet, the framing and the woman (her face, bun, coveralls, paint-stained hands, the airbrush in her right hand, the blue smudge on her cheek) exactly as they are. Change only her expression: she is still bent over the helmet, eyes down on it, and a small quiet warm smile has appeared on her lips, her brows relaxed, a soft relieved look, as if smiling to the helmet rather than to anyone. Her face clearly visible in three-quarter view. {HANDS} {NOTEXT}
- purpose: Яра улыбается — шлему, а не Ирине; облегчение после звонка родителям
- shows: Яра над шлемом, тихая улыбка
- avoid: 0.30 0.05 0.34 0.50; 0.50 0.22 0.12 0.21
- yara: 0.55 0.35

### irina_breaks
7, `irinaBreaks`: «Работа» звонит ей в субботу, «отъебись.» / «я тоже человек, блядь.» и «Тишина. Только компрессор за стеной.» (раньше стояли `ch4/irina_paint_still` / `irina_paint_back`, там она спокойна).
- gen: ref, 1216x832
- phone: other
- time: day
- refs: docs/locations/workshop/workshop.webp docs/characters/irina/irina-face.png docs/characters/irina/irina-full.png
- prompt: New panel for the same anime manga. {STYLE} Inside exactly the airbrush workshop from the first image, cold fluorescent light, the grey-primered car hood on its paint stand. Irina — exactly the woman of the second and third images: {IRINA}; {IRINA_WORK} — has stopped painting: the airbrush lowered in her right hand by her hip, a smartphone buzzing in the chest pocket of her coveralls (its edge sticking out, lit). Her shoulders tense, jaw clenched, eyes wet and tired, no smile at all; she stands half turned towards her brother off the frame on the right, not looking at him. Waist up, her face clearly visible. Only her in the frame. {HANDS} {NOTEXT}
- shows: аэрограф опущен; телефон в нагрудном кармане комбинезона; она не улыбается
- avoid: 0.58 0.05 0.22 0.36
- irina: 0.67 0.22

### irina_snort
7, `irinaBreaks`: «…ужасно.» — после анекдота Яры она хмыкает в нос.
- gen: ref, 1216x832
- time: day
- refs: docs/locations/workshop/workshop.webp docs/characters/irina/irina-face.png docs/characters/irina/irina-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up, head and shoulders: Irina — exactly the woman of the second and third images: {IRINA}; {IRINA_WORK} — lets out a reluctant snort of a laugh through her nose, her eyes still red-rimmed and wet, a crooked half-smile she is trying to hold back, her head slightly lowered. Behind her, out of focus, the airbrush workshop of the first image with cold fluorescent light. {NOTEXT}
- shows: она хмыкает, глаза красные, кривая полуулыбка
- avoid: 0.36 0.08 0.36 0.56
- irina: 0.54 0.36

### workshop_yara
- gen: ref, 1216x832
- time: day
- refs: docs/locations/workshop/workshop.webp docs/characters/yara/yara-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same garage workshop from the first image, cold fluorescent light: the car hood on its paint stand in the middle, Irina's long workbench on the left, and on the right Yara's table with a helmet on a stand, the lamp on its bracket and the stencil board. Yara (the girl of the second image) sits at her table with the helmet in front of her, an airbrush in hand. {PAPIK} (the man from the third image) stands next to her leaning on the table, looking at the helmet. The helmet is blue metallic. {HANDS} {NOTEXT}
- avoid: 0.50 0.20 0.45 0.60
- papik: 0.62 0.30
- yara: 0.76 0.42

### yara_eyes
- gen: ref, 1216x832
- time: none
- refs: docs/characters/yara/yara-face.png workshop_yara
- prompt: New panel for the same anime manga. {STYLE} Close-up of Yara (the face from the first image), looking up at someone off-frame with an unguarded, slightly wet-eyed gaze, a short surprised laugh at the corner of her mouth. Behind her, out of focus, the blue metallic helmet and the cold garage light from the second image. {NOTEXT}
- avoid: 0.20 0.05 0.60 0.85; 0.56 0.19 0.29 0.58
- yara: 0.66 0.48

### irina_look_old
Прошлая версия `irina_look` (в `art/base/ch5/`), с рамкой по краю: исходник правки.
- gen: ref, 1216x832
- refs: docs/characters/irina/irina-face.png docs/characters/irina/irina-full.png docs/locations/workshop/workshop.webp
- prompt: New panel for the same anime manga. {STYLE} Irina — exactly the woman from the first two images, same face: {IRINA}; {IRINA_WORK}. She stands in the same workshop from the third image, arms crossed, looking at the viewer with a sharp, sceptical, slightly amused wry half-smile. The long workbench with airbrushes behind her. {NOTEXT}

### irina_look
Без белой рамки по краю (волна 1 D: «белая полоса над артом Ирины»).
- gen: edit irina_look_old
- time: day
- prompt: {EDIT_STYLE} The first image is the base: keep Irina, her face, hair, pose, coveralls and the whole workshop exactly as they are. Change only this: remove the thin light grey and white border frame that runs around all four edges of the picture; the workshop scene continues right up to every edge of the image (the ceiling beams and lamps at the top, the floor at the bottom, the walls at the sides), full bleed, no frame, no margin. {NOTEXT}
- avoid: 0.58 0.05 0.30 0.70; 0.64 0.12 0.15 0.24
- irina: 0.71 0.25

### bench_tape
- gen: ref, 1216x832
- time: none
- refs: docs/locations/workshop/workshop.webp docs/characters/yara/yara-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up on the car hood on its paint stand in the same workshop from the first image: two pairs of hands lay a strip of yellow masking tape along the hood's edge — a man's hands (bare forearms, black shirt sleeves rolled up, graphite on the fingertips) press the tape down, a girl's hands (Yara from the second image: paint on her fingers, a few silver rings) hold the roll and guide the line. Faces out of frame. A small airbrush lies on the hood. {HANDS} {NOTEXT}
- hair: hidden
- outfit: hidden

### bench_line
- gen: ref, 1216x832
- time: day
- refs: docs/locations/workshop/workshop.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Extreme close-up in the same workshop from the first image: a single man's hand (black shirt sleeve rolled up, bare forearm, graphite on the fingertips — the man from the second image) holds a small airbrush and draws one thin straight blue line along the masked car hood; the hand is slightly tense, a faint mist of paint. No bracelet, no watch, no rings, no jewelry on the wrist. No other hands in the frame, no faces. {HANDS} {NOTEXT}
- hair: hidden
- outfit: hidden

### bench_thermos
- gen: ref, 1216x832
- time: none
- refs: docs/locations/workshop/workshop.webp docs/characters/yara/yara-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same garage workshop from the first image, evening fluorescent light. Yara (the girl of the second image) and {PAPIK} (the man from the third image) sit side by side on two low stools in front of the half-masked car hood, looking at the hood, not at each other. Yara holds a steel thermos; he holds its cap, steam rising from the tea in it. Masking tape on the hood edge. Calm, quiet. {HANDS} {NOTEXT}
- papik: 0.70 0.38
- yara: 0.42 0.38


### bench_line_wave
5.6б «Нет цены»: он глянул на телефон, линия ушла волной. Серый грунт из магазина «всё показывает»; Ctrl+Z нет.
- gen: edit bench_line
- time: day
- prompt: {EDIT_STYLE} Change only the painted blue line on the hood: it starts thin and straight at the lower left, and then in the middle, right where the airbrush is now, it jerks into a clear wobbly wave — two uneven bumps, as if the hand flinched — and continues uneven. The bumps are obvious at a glance. The bare hood surface around the masking tape is now flat matte medium-grey primer (not silver), so the blue line stands out on the grey. Keep the hand, the airbrush, the masking tape and the background exactly. {HANDS} {NOTEXT}
- shows: волна на линии; серый грунт
- hair: hidden
- outfit: hidden

## 5.7б Пять минут

### irina_car_wait
После кружка Ирина за рулём, ключ в замке не повёрнут: «эти пять минут — мои». Та же машина, что в гл. 4 (`ch4/car_lap`), но с переднего пассажирского.
- gen: ref, 1216x832
- refs: ch4/car_lap docs/characters/irina/irina-face.png docs/characters/irina/irina-full.png ch4/mirror_brow
- prompt: New panel for the same anime manga. {STYLE} Inside exactly the car of the first image (grey fabric upholstery, the same rear-view mirror with the plain pine-tree air freshener as in the fourth image), but now the camera is in the front passenger seat looking left at the driver. Evening, the car is parked and the engine is off: through the windscreen an empty wet lot by a garage under one yellow streetlight, dusk. Use the first image ONLY for the car interior; whoever sits in it there is not Irina, ignore her look. Irina — exactly the woman of the second and third images: {IRINA}; {IRINA_WORK}; hair not tied back: the shaved left temple and the long braid over her right shoulder; the coveralls bright burnt orange, NOT dark, NOT navy; nothing around her neck — sits behind the steering wheel on the LEFT side of the car (left-hand drive, the wheel in front of her), both hands resting loosely on the bottom of the wheel, the car key in the ignition, NOT turned. She leans her head back on the headrest, eyes half closed, a tiny tired private half-smile: she is resting, not driving. Only the edge of the passenger: his knee in black trousers at the lower right corner. Quiet, warm-grey light. {HANDS} {NOTEXT}
- shows: ключ в замке; руки на руле
- avoid: 0.50 0.05 0.30 0.45; 0.65 0.21 0.12 0.19
- irina: 0.70 0.30
- time: evening


### irina_keys_star
Её деталь не про отчёт (волна 3 D: «об Ирине кроме отчёта ничего»): на ключе брелок, её первая работа на кружке.
- gen: edit irina_car_wait
- refs: docs/characters/irina/irina-full.png
- prompt: {EDIT_STYLE} Change the shot into a close-up of the car ignition from the first image: the car key in the ignition, NOT turned, and hanging from the key ring a small flat metal keychain tag airbrushed by hand: a lopsided yellow five-pointed star on a dark blue background, clumsy beginner work, the paint a little uneven, one ray of the star noticeably crooked, a chip on the edge. Irina's paint-spotted fingers in the burnt-orange coverall sleeve rest at the bottom of the steering wheel at the edge of the frame. Evening light from the streetlight. {HANDS} {NOTEXT}
- shows: ключ в замке; брелок с кривой жёлтой звездой
- time: evening
- avoid: 0.30 0.30 0.40 0.45

### car_phone
Его телефон в той же машине (экран рисует движок): «ты скоро?» — «пять минут. сестра.» — «сестра — это важно. сиди.»
- gen: edit irina_car_wait
- refs: ch4/phone
- prompt: New panel for the same anime manga. {STYLE} Close-up inside exactly the parked car of the first image, evening, from the passenger seat: a man's LEFT hand holds a modern black smartphone upright in the middle of the frame, screen facing the viewer; we see only his hand and forearm with the rolled-up black shirt sleeve and the silver steel wristwatch on this LEFT wrist (exactly as in the second image). The phone screen is completely blank, plain flat dark grey, evenly lit, nothing on it, no interface. Behind the phone, out of focus, the woman at the steering wheel from the first image with her head back on the headrest, the grey upholstery, the wet lot with the streetlight through the windscreen. The phone takes the middle two thirds of the frame height and stands straight, not tilted. {HANDS} {NOTEXT} {IPHONE}
- screen: 0.42 0.185 0.17 0.53
- avoid: 0.40 0.15 0.22 0.60; 0.62 0.08 0.26 0.40
- time: evening

## 5.8 Дочь

### blanket
- gen: ref, 1216x832
- refs: docs/locations/mansion/bedroom.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} LATE EVENING: behind the windows it is already dark, deep blue dusk with rain streaks and not a trace of daylight, the room is lit only by warm candles and a small bedside lamp. The camera, the framing and the layout are exactly those of the bedroom in the first image (same camera position from the door looking north-west): the four-poster bed with the burgundy canopy on the left with its head to the west wall, the two tall windows with dark red curtains at the back, the leather armchair, the framed landscape on the right wall; do not move or mirror anything. {PAPIK} (second image) lies in the bed under the burgundy cover in a plain dark grey t-shirt, drowsy, one eye half open, his head on the pillow. {KUNI} (third image) stands at the side of the bed in the foreground leaning over him, tucking the blanket under his shoulder with both hands and straightening the pillow, a glass of water on the nightstand, motherly and careful. Chaste. {HANDS} {NOTEXT}
- time: evening
- avoid: 0.05 0.35 0.55 0.60
- papik: 0.16 0.68
- kuni: 0.47 0.30

### bedroom_door
- gen: ref, 1216x832
- refs: docs/locations/mansion/bedroom.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Night in the bedroom, exactly the camera and layout of the first image (from the door looking north-west, the four-poster bed on the left, two windows with dark red curtains at the back, the framed landscape on the right), the windows dark blue night with rain, only a bedside candle: the door on the south wall (at the left foreground edge, the one the camera stands at) is left ajar, a strip of warm corridor light falling across the floor, the small silhouette of the catgirl maid from the second image just leaving, the tip of her blue tail disappearing behind the door. Quiet. {NOTEXT}
- avoid: 0.00 0.30 0.20 0.60
- time: night


### blanket_bed
Автор: на `blanket` кровать кончается на середине кадра, а матрас с ним тянется дальше под Куню. Здесь кадр с нуля по комнате `bedroom_door_bed`: та же кровать с балдахином на том же месте, он целиком внутри её рамы (голова на подушке у изголовья, ноги до столбиков изножья), она стоит рядом с кроватью, на полу у её длинного бока, и подтыкает одеяло.
- gen: edit door_light
- refs: docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base (the canon of his bed): keep the bedroom, the four-poster DOUBLE bed, the man lying in it, the camera and the framing exactly as they are. Change only this: it is evening, the white door at the left edge is closed and the wedge of corridor light is gone; the candle on the nightstand by the headboard is lit and gives warm light, the rainy windows are dark blue. The man (face of the third image, plain dark grey t-shirt) lies a little lower on his pillow, drowsy, one eye half open. The catgirl maid of the second image (black maid dress with white apron, short puffed sleeves with a white frill, bare forearms, black thigh-high stockings, long blue tail, petite) stands on the floor beside the bed at its near long side, just in front of the mattress (not on it), between the man and the near foot post; she leans over him and tucks the blanket in at his shoulder with both hands. A glass of water on the nightstand. Motherly and careful, chaste. Exactly two people. SCALE: the bed stays the wide DOUBLE bed of the first image, exactly its size and place; the man keeps exactly his size and place in it (he takes less than half of the bed's width, his head on the pillow at the headboard, his feet well before the foot posts). She is a petite girl to scale with him and the bed: standing, her head is below the top of the bed posts. {HANDS} {NOTEXT}
- shows: он целиком на кровати под одеялом, внутри рамы с балдахином; она стоит рядом с кроватью и подтыкает одеяло
- time: evening
- avoid: 0.08 0.55 0.15 0.20; 0.38 0.38 0.14 0.55
- papik: 0.16 0.68
- kuni: 0.45 0.46

### blanket_kuni_face
«…ты мне как дочь.» — её лицо крупно над кроватью (волна 8 D: оба читателя не видели её реакции, она в тени к нам боком).
- gen: ref, 1216x832
- refs: blanket_bed docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. Keep exactly the soft painterly anime art style, line work, warm candlelight and colour palette of the first image. The same evening bedroom of the first image: a close-up of the catgirl maid (the face of the second image, the outfit of the third: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, bright blue eyes, a black choker with a small golden bell, white frilled maid headband, short puffed black sleeves with a small white frill) leaning over the bed, her face and shoulders filling the right half of the frame, lit warm from below by the candle on the nightstand, a dark red canopy curtain and a dark blue rainy window behind her. Her hands still hold the edge of the blanket at the bottom of the frame. She has just heard a sleepy word that stung: she freezes, her eyes wide and glistening, looking down at him (off frame, lower left), a faint blush, her lips slightly parted, her cat ears turned back. Only her in the frame. {HANDS} {NOTEXT}
- time: evening
- avoid: 0.50 0.10 0.35 0.50
- papik: 0.12 0.86
- kuni: 0.68 0.32

### kuni_answer_open
«А кто тогда?» (02_world/04_care/Daughter.cpp whoThen): она открывает рот, чтобы ответить. Вместо плашки «Она открывает рот.» (автор 2026-12-01: показывай, а не narrate). Немая узкая панель.
- gen: edit blanket_kuni_face
- refs: docs/characters/kuni/kuni-face.png
- time: evening
- prompt: {EDIT_STYLE} The first image is the base: keep the evening bedroom, the candle, the curtains, the rainy window, the sleeping man at the lower left, the framing, the catgirl's hair (dark navy-blue with lighter sky-blue ends, exactly this colour), ears, headband, choker with the bell, maid dress, hands on the blanket and her pose exactly as they are. Change ONLY her face: she has just been asked a question and is about to answer. Her lips are parted a little more, as if drawing a short breath to say one word, the first sound almost there. Her eyes, still wet with drying tears on the lashes, are wide and looking down at him, hopeful and scared at once; her cat ears turn forward, listening. No sweat drop. {NOTEXT}
- shows: она приоткрыла рот, чтобы ответить
- kuni: 0.68 0.32

### kuni_answer_shut
Следующий миг после `kuni_answer_open`: передумала, рот закрыт. Вместо плашки «Закрывает.». Немая узкая панель.
- gen: edit blanket_kuni_face
- refs: docs/characters/kuni/kuni-face.png
- time: evening
- prompt: {EDIT_STYLE} The first image is the base: keep the evening bedroom, the candle, the curtains, the rainy window, the sleeping man at the lower left, the framing, the catgirl's hair (dark navy-blue with lighter sky-blue ends, exactly this colour), ears, headband, choker with the bell, maid dress, hands on the blanket and her pose exactly as they are. Change ONLY her face: she has decided not to say it. Her lips are pressed firmly shut in a small straight line, the corners slightly down; her eyes, drying tears on the lashes, are lowered and looking a little aside, away from him; her cat ears fold back and down; a faint blush. Holding the word back. No sweat drop. {NOTEXT}
- shows: она закрыла рот, не ответила
- kuni: 0.68 0.32

### choker_hand
«А кто тогда?» при близости (02_world/04_care/Daughter.cpp whoThen): она молча берёт его руку и кладёт себе на шею, на чокер, под колокольчик. Вместо `choker_neck` (утренняя кухня, застёгивает со спины — не тот кадр). Выбран автором из трёх вариантов.
- gen: ref, 1216x832
- time: evening
- refs: blanket_kuni_face docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-face.png
- prompt: New panel for the same anime manga. Keep exactly the soft painterly anime art style, line work, warm candlelight and colour palette of the first image: the same evening bedroom, the candle on the nightstand, a dark red canopy curtain and a dark blue rainy window behind. The catgirl maid is exactly the girl of the first and second images (long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, bright blue eyes with drying tears on her lashes, a black choker with a small golden bell at the FRONT of her throat, white frilled maid headband, black maid dress with short puffed black sleeves with a small white frill, bare forearms, white frilled apron). The man in bed is the man of the fourth image (dark chestnut-brown hair, brown eyes, plain dark grey t-shirt), lying under the dark red blanket. Close-up of her, face, neck and shoulders in the middle of the frame, leaning over the bed: she has taken his hand (it comes in from the lower left edge, his bare forearm in the grey t-shirt sleeve) and with both her hands she presses his open palm flat to the side of her throat, his fingers lying on the black choker right UNDER the small golden bell, the bell just above his index finger, clearly visible. She looks straight down at him (off frame, lower left), eyes wide and wet, a faint blush, lips closed, cat ears up, calm and determined. The upper right and the lower left corners are quiet dark background. Silent, tender, serious, not a joke. Exactly two people. {HANDS} {NOTEXT}
- avoid: 0.46 0.12 0.24 0.36; 0.42 0.52 0.32 0.34
- kuni: 0.58 0.30
- shows: рука на чокере под колокольчиком

### bedroom_door_bed
Автор: на `bedroom_door` кровать пустая, а она уходит от него. Здесь он спит в кровати под одеялом, как на `blanket_bed`.
- gen: edit door_light
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base (the canon of his bed): keep the bedroom, the four-poster DOUBLE bed, the man in it, the half-open white door at the left edge with the wedge of warm corridor light, the camera and the framing exactly as they are. Change only this: the man now lies asleep, his head sunk on the pillow, eyes closed, one arm on top of the blanket. In the gap of the half-open door, small and backlit by the warm corridor light, the catgirl maid of the second image (black maid dress, white apron, cat ears, long blue hair and tail) is leaving the room, seen from behind, one hand on the door edge. SCALE: the bed stays the wide DOUBLE bed of the first image, exactly its size and place; the man keeps exactly his size and place in it (he takes less than half of the bed's width, his head on the pillow at the headboard, his feet well before the foot posts). {NOTEXT}
- shows: он спит в кровати; она уходит в дверь
- avoid: 0.00 0.40 0.12 0.55; 0.13 0.55 0.14 0.18
- time: night
- papik: 0.19 0.65
- kuni: 0.05 0.50

### door_light
«Она уходит. Но дверь оставляет открытой.» / «Из коридора полоса тёплого света. Он долго на неё смотрит.»
- gen: edit bedroom_door
- refs: blanket docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base: keep the dark bedroom, the four-poster bed, the windows with the dark red curtains, the camera and the framing exactly as they are. Change only this: the catgirl at the door on the left is gone. The white door at the left edge stands clearly half open, and through the gap a bright, clearly visible, sharp-edged wedge of warm yellow corridor light falls into the dark room: across the dark floor and the rug, reaching the foot of the bed and climbing onto the dark red blanket. The light is the brightest thing in the picture: a long golden trapezoid on the floor starting at the door gap, like a spotlight beam, unmistakable at a glance. The rest of the room stays dark blue night, the candle by the bed is out. In the bed, under the dark red blanket, lies the young man of the second image (grey t-shirt, dark chestnut-brown hair, the face of the third image), propped on his pillow, awake, looking at the strip of light and the empty doorway. {NOTEXT}
- shows: полоса света из двери; он смотрит на неё; её нет
- frozen: the canon of his bed (author 2026-11-14: a double bed, Papik to scale), copied to docs/locations/mansion/bedroom_bed.webp; every «he lies in bed» picture is an edit of it
- time: night
- avoid: 0.00 0.30 0.20 0.60
- papik: 0.22 0.60

## 5.9 Ника

### awake_night
5.9: «Не спится» без плашки (автор 2026-11-27: «нарратив на отъебись, покажи а не пиши»): он в кровати той же ночью, после «дочь», глаза открыты, потолок.
- gen: edit bedroom_door_bed
- refs: sketch_kuni
- prompt: {EDIT_STYLE} The first image is the base (the canon of his bed): keep the bedroom, the four-poster DOUBLE bed, the camera and the framing exactly as they are. Change only this: the white door at the left edge is now closed, no warm light wedge, the room is dark and lit only by the cold blue moonlight from the windows, the catgirl is gone. The man lies on his back in the bed with his eyes wide open, staring at the canopy above him, one hand under his head, the blanket pulled to his chest; a thin cold glow of a phone on the nightstand lights the side of his face. Small manga sweat-free tired look, no text. SCALE: the bed stays the wide DOUBLE bed of the first image, exactly its size and place; the man keeps exactly his size and place in it (he takes less than half of the bed's width, his head on the pillow at the headboard, his feet well before the foot posts). On the blanket right by his hand on his chest lies the small black pocket sketchbook of the second image, open, its pages tilted up toward the camera, the same cold phone glow on them: on the right page exactly the loose pencil sketch of the catgirl maid from the second image (mid-turn, the long tail in a strong S-curve), clearly recognisable even this small. No hands on it, exactly one sketchbook. {NOTEXT} {IPHONE}
- shows: он лежит с открытыми глазами, дверь закрыта, ночь; на одеяле у руки раскрытый скетчбук с наброском Куни (второй показ после ch4/study_sketchbook, автор 2026-11-30)
- time: night
- avoid: 0.13 0.55 0.14 0.18
- papik: 0.19 0.65

### awake_sketch
Ночь перед кружком (`02_world/04_care/YaraShop.cpp` nightBefore): он дорисовывает Куню, рисунок НАПОЛОВИНУ готов, между наброском гл. 4 (`ch4/study_draw_kamori`) и готовым `sketch_kuni` в лавке (автор 2026-11-30). Его глазами, как `sketch_kuni` в магазине: он лежит в кровати и держит раскрытый скетчбук над лицом, в руке карандаш. На груди блокнот у моделей выходил ненатурально (плакат, висит в воздухе), а так рисунок смотрит прямо в камеру.
- gen: edit sketch_kuni
- refs: awake_night
- prompt: {EDIT_STYLE} The first image is the base: keep the man's two hands (the left one holds the book from behind, palm hidden behind the back cover, only the thumb over the page edge; nothing lies flat on the left page), the small black pocket sketchbook, its open pages and the catgirl maid drawing on the right page where they are, the same pose mid-turn and the long tail in a strong S-curve; the drawing stays large and fully visible. Change the drawing: it is HALF-FINISHED, between a rough draft and the finished sketch: her face, eyes and hair outline already drawn in clean confident lines, the hair only half hatched, the apron and the skirt frill drawn on one side while the other side is still loose construction strokes, faint guide lines and an oval of the first draft still showing through around the body, the tail outlined but without its motion lines yet, shading only begun on one side. Change this too: the camera is now his eyes as he lies on his back in bed at night and holds the open sketchbook up above his face with both hands; his right hand also holds a short pencil between its fingers, its tip near the edge of the drawing. The shop counter, the shelves and the lamp are gone: behind the sketchbook is the dark wooden canopy of the four-poster bed of the second image seen from below, with its dark red drapes, and at the bottom edge the dark red blanket over his chest; the short grey t-shirt sleeves show at his wrists' end of the frame. Night: the only light is the cold bluish glow of a phone lying on the blanket off the bottom edge (not visible; {IPHONE}) and faint blue moonlight; the pages glow pale in it. Exactly two hands, exactly one sketchbook. {HANDS} {NOTEXT}
- shows: его глазами: ночью в кровати держит над собой раскрытый скетчбук с наброском Куни, карандаш в руке
- time: night
- hair: hidden
- outfit: hidden

### night_eyes_closed
5.9, страница «не спится» перед звонком Ники (автор 2026-11-30): после наброска он кладёт блокнот и пытается уснуть. База ночных кадров страницы: кровать, тумбочка, свет.
- gen: ref, 1344x756
- refs: awake_night docs/characters/owner/papik-dream-face.png sketch_kuni
- prompt: New panel for the same anime manga. {STYLE} A wide horizontal close shot at night from the side of the bed, in exactly the dark bedroom of the first image (the dark red blanket, the white pillow, the dark wooden four-poster headboard, cold blue moonlight from the rainy window behind). The young man of the second image (dark chestnut-brown hair with an undercut, a plain grey t-shirt) lies on his back, his head on the pillow in the left half of the picture, eyes CLOSED, trying to sleep, the blanket pulled to his chest, both arms under the blanket. At the left edge a small dark wooden nightstand: on it lies the SHUT small black pocket sketchbook of the third image with a pencil on top, and next to it a phone lying face down ({IPHONE}). Quiet, dim, blue. {NOTEXT}
- shows: он лежит с закрытыми глазами, скетчбук закрыт на тумбочке, ночь
- time: night
- papik: 0.32 0.42

### night_sketch_aside
5.9: он откладывает блокнот на тумбочку, прежде чем закрыть глаза.
- gen: edit night_eyes_closed
- prompt: {EDIT_STYLE} The first image is the base: keep the bedroom, the bed, the nightstand, the light, the camera and the framing exactly as they are. Change only this: his eyes are half-closed and tired, his right arm comes out from under the blanket and stretches to the nightstand at the left edge, his hand laying the shut small black sketchbook down on it, the pencil still on top; the phone lies face down next to it. {HANDS} {NOTEXT} {IPHONE}
- shows: он кладёт закрытый скетчбук на тумбочку
- time: night
- papik: 0.32 0.42

### night_toss
5.9: вторая попытка уснуть: он ворочается.
- gen: edit night_eyes_closed
- prompt: {EDIT_STYLE} The first image is the base: keep the bedroom, the bed, the nightstand with the shut sketchbook and the phone, the light, the camera and the framing exactly as they are. Change only this: he has turned onto his side facing the camera, eyes squeezed shut, brows knitted in frustration, one arm hugging the pillow pulled half over his head, the blanket twisted and kicked half off; a few short thin black manga motion lines around him from the tossing and turning. {HANDS} {NOTEXT} {IPHONE}
- shows: ворочается на боку, глаза зажмурены, одеяло скомкано
- time: night
- papik: 0.32 0.45

### night_eyes_open
5.9: сдался: снова на спине, глаза открыты, в потолок. «Не спится» показано, а не сказано.
- gen: edit night_eyes_closed
- prompt: {EDIT_STYLE} The first image is the base: keep the bedroom, the bed, the nightstand with the shut sketchbook and the phone, the light, the camera, the framing and the man's position on his back exactly as they are. Change only this: his eyes are now wide OPEN, staring up at the canopy, tired and resigned, faint dark circles under them, the blanket a little rumpled. {NOTEXT} {IPHONE}
- shows: на спине, глаза открыты, смотрит в полог
- time: night
- papik: 0.32 0.42

### nika_call
- gen: ref, 1216x832
- time: night
- refs: docs/characters/nika/nika-face.png docs/locations/mansion/study.webp
- prompt: New panel for the same anime manga. {STYLE} A video call as it looks on a laptop screen: the whole frame is the call window showing Nika (the woman from the first image: messy dark ash-brown bob with blunt bangs, grey-green eyes, silver ear ring, faded dark-green hoodie, black headphones on her neck) in her cramped dorm room, a shelf behind her and a mug with a chipped handle on the desk, a cool evening lamp. She is smirking, one eyebrow raised, sharply testing him. No interface frame, no buttons, no text. {NOTEXT}
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45

### nika_call_laugh
Её лицо следует за репликой (автор: «на созвонах у Ники одна картинка, одно выражение»): смех — «ну ты и чёрт», ведро, скример.
- gen: edit nika_call
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same cramped dorm room, the same lamp, the shelf, the hoodie and the headphones, the same framing. Change only her face and head: Nika (the woman of the second image) is laughing out loud, eyes squeezed half shut with laughter, mouth open in a wide honest grin, head tipped slightly back and to the side, one hand half covering her mouth, shoulders shaking. {HANDS} {NOTEXT}
- time: night
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45

### nika_call_soft
Тёплое, тихое лицо: «…ты запомнил», «…ты заметил», «приезжай как-нибудь».
- gen: edit nika_call
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same cramped dorm room, the same lamp, the shelf, the hoodie and the headphones, the same framing. Change only her face: Nika (the woman of the second image) no longer smirks; she looks into the camera softly and a little shyly, eyebrows relaxed and slightly raised, a small quiet genuine smile, a faint blush, eyes warm and a bit surprised, as if someone has noticed something she did on purpose. {NOTEXT}
- time: night
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45

### nika_call_twirl
«слушай, а я пикми?» — «а почему ты спрашиваешь?» — «да просто… не знаю»: в конце «ютуба на двоих», после диплома,
её неуверенность жестом, а не подписью (автор 2026-11-30: «*крутит волосы*»).
- gen: edit nika_call
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same cramped dorm room, the same lamp, the shelf, the hoodie and the headphones, the same framing. Change only her pose and face: Nika (the woman of the second image) twirls a strand of her short bob around her index finger by her cheek, her eyes slide away from the camera down to the side, a shy uncertain half-smile, a faint blush, shoulders slightly raised, as if she has just asked something awkward and regrets it. Her hair stays the same short messy dark ash-brown bob with blunt bangs, the strand stays short. {HANDS} {NOTEXT}
- time: night
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45

### nika_call_skeptic
Скепсис без улыбки: «…Савельев», «ну хоть честно», «а кто, кот?».
- gen: edit nika_call
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same cramped dorm room, the same lamp, the shelf, the hoodie and the headphones, the same framing. Change only her face and head: Nika (the woman of the second image) gives the camera a flat unimpressed look: half-lidded eyes, one eyebrow lowered, mouth a straight line pulled to one side, no smile at all, chin resting on her fist, head tilted. {HANDS} {NOTEXT}
- time: night
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45


### nika_dorm
Ника не одной головой (волна 3 D: «4 страницы одной головой на экране»): вся она в общаге, видно её саму.
- gen: edit nika_call
- refs: docs/characters/nika/nika-full.png docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same cramped dorm room, the same lamp, the shelf and the mug with the chipped handle. Change only this: the camera is further back, so we see all of Nika (the woman of the second and third images: messy dark ash-brown bob with blunt bangs, grey-green eyes, silver ear ring, faded dark-green oversized hoodie, black headphones on her neck, baggy grey jeans): she sits cross-legged on her narrow dorm bed with the laptop on a pillow in front of her, eating dry instant noodles straight from the torn packet, a few crumbs on her hoodie, mismatched socks (one striped, one plain red), laughing at the screen with her mouth half full. A desk lamp, a drawing tablet with a stylus on the blanket. {HANDS} {NOTEXT}
- shows: сухая лапша из пачки; носки разные
- time: night
- avoid: 0.45 0.10 0.30 0.55
- nika: 0.57 0.25

### kuni_plaid_door
5.9: «Куня в дверях с пледом в руках. Замерла.» Ночь, кабинет, он на созвоне с Никой.
- gen: ref, 1216x832
- refs: laptop_night docs/characters/kuni/kuni-maid.png docs/locations/mansion/study.webp
- prompt: New panel for the same anime manga. {STYLE} Night in exactly the study of the first image, lit only by the cold glow of the laptop: the camera looks from the desk towards the open study door. In the doorway stands {KUNI} (the girl of the second image) holding a folded soft beige plaid blanket against her chest in both arms, she has stopped dead on the threshold, ears up, eyes wide, the bell on her choker held still. Warm dim corridor light behind her. {HANDS} {NOTEXT}
- has: plaid
- time: night
- avoid: 0.28 0.20 0.20 0.70; 0.44 0.20 0.13 0.25; 0.48 0.30 0.05 0.08
- kuni: 0.51 0.35

### kuni_at_door_night
Ночная пара `kuni_at_door` для 5.8б (Ника): смех из кабинета ночью, а коридор был утренний (ArtContinuity: время суток).
- gen: edit kuni_at_door
- prompt: {EDIT_STYLE} The first image is the base: the same corridor, the same girl asleep on the floor against the door, the same pose and framing. Change only the time of day: it is late at night now. The windows show a dark blue night sky, no daylight anywhere; the room is lit only by a dim cold blue moonlight from the window and warm low lamp or sconce light, deep soft shadows, the colours darker and cooler. A thin line of warm light under the study door at the end. And her dress is her usual short black maid dress: the skirt ends at mid-thigh with a white frilled hem, a short white frilled apron, black thigh-high stockings and black shoes visible on her drawn-up legs; NO long skirt, NO floor-length white apron (reader wave w6 D: the next page shows the short dress). She has exactly ONE blue cat tail, a single continuous tail curled on the floor beside her. The end window shows a dark rainy night with rain streaks on the glass, no moon. {NOTEXT}
- time: night
- avoid: 0.55 0.35 0.30 0.45

### kuni_at_door_ear_night
Ночная пара `kuni_at_door_ear`: одно ухо к двери, ночь. Портретный крупный план на всю страницу 5.8б (волна 7 D: зум
альбомного кадра был мыльным, длинная юбка и луна против короткого платья и дождя на соседней странице, и оба читателя
видели спящую, а не слушающую).
- gen: ref, 832x1216
- refs: kuni_at_door_night docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} The first image is the scene: the same night corridor, the same dark study door and green wallpaper, the same rainy night, only now a closer vertical shot. The petite catgirl maid from the references (long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers, bright blue eyes, a black choker with a small golden bell, her short black maid dress with short puffed sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs, white frilled apron and headband, black thigh-high stockings) sits on the floor with her back against the wall right beside the closed study door, knees drawn up, arms around her knees. She is AWAKE and listening: her eyes are half-open, looking down and sideways towards the door, a quiet sad little smile. Her head is tilted towards the door. Her ear nearer the door is clearly rotated sideways and flattened towards the door like a cat listening to a sound behind it, the other ear upright. A thin line of warm light under the door falls across the floor near her feet. Dim cold blue night light, warm sconce glow, deep soft shadows. Upper two thirds of the frame: the door and the wall with space above her head. {HANDS} {NOTEXT}
- shows: одно ухо повёрнуто к двери
- time: night
- kuni: 0.5 0.62

### mei_profile_night
Ночная пара `ch4/mei_profile`: фото Мэй на его телефоне, вокруг ночь (на фото её день).
- gen: edit ch4/mei_profile
- prompt: {EDIT_STYLE} The first image is the base: the same hand holding the same phone, the same photo of the woman on its screen unchanged and bright, the same living room, the same framing. Change only the time of day: it is late at night now. The windows show a dark blue night sky, no daylight anywhere; the room is lit only by a dim cold blue moonlight from the window and warm low lamp or sconce light, deep soft shadows, the colours darker and cooler. Only the room around the phone changes, not the photo on the screen. {HANDS} {NOTEXT} {IPHONE}
- time: night
- screen: 0.36 0.37 0.285 0.265
- avoid: 0.28 0.16 0.44 0.66

### nika_diploma
5.8б: её диплом на общем экране: пустая общага, коридор с облупленной краской и одно горящее окно на третьем этаже.
- gen: ref, 1216x832
- time: none
- refs: nika_call
- prompt: New panel for the same anime manga. {STYLE} The whole frame is a screen-shared 3D architectural visualisation (a careful, slightly unfinished render): a cut-away model of an old Soviet five-storey student dormitory at dusk. In front, the ground-floor corridor through the cut-away wall: peeling green paint, a tiled floor, long fluorescent lamps on the ceiling, empty. Higher up, the facade with rows of dark windows; on the third floor exactly ONE window is lit warm yellow, the only light in the whole building. Cool blue render light, faint grey grid on the ground. {NOTEXT}
- shows: одно горящее окно на третьем этаже
- avoid: 0.30 0.05 0.40 0.40

### study_empty_morning
The study the morning after the potion night: the pile is NOT here, it lies at the study door, where she undressed (inv3 Potion; author 2026-11-15: «форма была сложенной у двери кабинета»).
- gen: edit study_choker
- time: morning
- prompt: {EDIT_STYLE} Change only one thing: remove the folded maid uniform, the white frilled headband and the black choker with the golden bell from the top of the dark wooden cabinet on the right; the cabinet top is bare except for the brass Oracle automaton standing on it, unchanged. Everything else stays exactly the same: the study, the bookcase, the empty armchair, the globe, the desk with the laptop and the green lamp, the chair, the arched windows with rain, the grey morning light, the composition. {NOTEXT}
- shows: пустой кабинет утром, рубашки на кресле нет, на комоде только Оракул
- avoid: 0.30 0.30 0.40 0.40

## Крупные планы (story/tests/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### blanket_bed_close
Крупный план `blanket_bed` для 02_world/04_care/Daughter.cpp:17, 02_world/04_care/Daughter.cpp:21: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup blanket_bed 0.0207 0.2158 0.5886 0.6882
- time: evening
- avoid: 0.101 0.486 0.255 0.291; 0.610 0.239 0.238 0.761
- papik: 0.237 0.674
- kuni: 0.729 0.355
- prompt: the same as the first image.

### door_hall_close
Крупный план `door_hall` для 03_memory/02_locked/Key.cpp:77: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup door_hall 0.5182 0.3519 0.4818 0.3961
- time: day
- avoid: 0.066 0.000 0.623 1.000
- kuni: 0.253 0.248
- prompt: the same as the first image.

### floor_talk_close
Крупный план `floor_talk` для 03_memory/02_locked/Vera.cpp:169: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup floor_talk 0.2702 0.0649 0.1796 0.3500
- time: night
- avoid: 0.166 0.100 0.834 0.900
- papik: 0.500 0.386
- prompt: the same as the first image.

### kuni_plaid_door_close_raw
Крупный план `kuni_plaid_door` (zoom общего плана был мозаикой, story/tests/ArtDensityTest.cpp); основа для `kuni_plaid_door_close`: тут платье без рукавов, не канон.
- gen: closeup kuni_plaid_door 0.2554 0.1508 0.5090 0.4185
- time: night
- prompt: the same as the first image.

### kuni_plaid_door_close
02_world/04_care/Nika.cpp:136: Куня замерла в дверях с пледом. Рукава по канону (автор 2026-11-30: «Куня не по канону»): `kuni_plaid_door_close_raw` в платье без рукавов.
- gen: edit kuni_plaid_door_close_raw
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- time: night
- has: plaid
- avoid: 0.048 0.118 0.393 0.882
- kuni: 0.225 0.428
- prompt: {EDIT_STYLE} The first image is the base: keep the study at night, the bookshelves, the open door with the warm corridor light, the window, the framing, the catgirl's face, frozen wide-eyed expression, hair (dark navy-blue with lighter sky-blue ends, exactly this colour), ears, headband, choker with the bell, tail, the plaid blanket and her pose exactly as they are. Change ONLY her dress to match the maid uniform of the second image: short puffy BLACK sleeves reaching the middle of the upper arm, each with a white frill at the edge, the black dress bodice under the white frilled apron; her forearms, wrists and hands stay bare, no cuffs. {NOTEXT}
- shows: Куня в дверях, замерла, плед в руках, короткие пышные рукава

### kuni_plaid_look_down
5.9, ветка «Это не я»: он соврал Нике, и Куня в дверях опускает глаза на плед. Плашку «Куня опускает глаза на плед.» заменяет картинка (автор 2026-11-30).
- gen: edit kuni_plaid_door_close
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- time: night
- has: plaid
- prompt: {EDIT_STYLE} The first image is the base: keep the study at night, the bookshelves, the open door with the warm corridor light, the window, the framing, the catgirl's hair (dark navy-blue with lighter sky-blue ends, exactly this colour), ears, headband, maid dress with the short puffy black sleeves and white frills, choker with the bell, tail and the plaid blanket in her arms exactly as they are. Change only her head and face: she has lowered her head and her eyes look down at the plaid blanket in her arms, eyelids half lowered, her ears drooping slightly back, her mouth a small closed line, a quiet hurt look; her face still visible. {NOTEXT}
- shows: Куня в дверях опустила глаза на плед, уши чуть прижаты
- avoid: 0.30 0.20 0.36 0.80
- kuni: 0.51 0.40

### kuni_plaid_exhale
5.9, ветка «Да, извини. Уснул»: он её прикрыл, она выдыхает. Плашку «Куня выдыхает. Беззвучно. Колокольчик — тоже.» заменяет картинка (автор 2026-11-30): плед в одной руке, двумя пальцами другой она держит колокольчик, чтобы не звякнул, глаза прикрыты, облачко выдоха.
- gen: edit kuni_plaid_door_close
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The first image is the base: keep the dark study doorway at night, the warm dim corridor light behind her, the camera, the framing, the catgirl's face, her dark navy-blue hair (not teal, not lighter), her ears and her maid uniform exactly as they are. Change only this: the folded soft beige plaid blanket is now held against her chest by ONE arm; with the thumb and index finger of her other hand she pinches the small golden bell on her black choker, holding it still so it does not ring. Her eyes are softly closed, her shoulders dropped, relief: a quiet silent exhale, a small white manga breath puff at her parted lips. Her uniform exactly as in the second image: short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs. Exactly two hands. {HANDS} {NOTEXT}
- shows: выдыхает с облегчением, двумя пальцами держит колокольчик, плед в одной руке
- has: plaid
- time: night
- kuni: 0.53 0.35

### oka_behind_close
Крупный план `oka_behind` для 02_world/04_care/YaraShop.cpp:187: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup oka_behind 0.3936 0.2667 0.2129 0.4667
- time: day
- prompt: the same as the first image.

### paint_shop_fingers
5.5 «Ерунда», «но рисуешь. пальцы в графите.»: другой ракурс у прилавка, Яра повернулась к нему и смотрит на его пальцы.
`paint_shop` с тем же кадром стоял тут третью страницу подряд (story/tests/RepeatedFrameTest.cpp).
- gen: edit paint_shop
- refs: docs/characters/yara/yara-face.png docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} New camera on the same paint shop of the first image, the same two people in the same clothes: a closer side shot along the wooden counter, shelves of spray cans behind them, warm yellow light; the old owner is out of the frame. On the LEFT the man (dark chestnut-brown hair with the undercut, brown eyes, black shirt, canvas bag on his shoulder) looks down and a little away, embarrassed, his right hand half raised in front of his chest: his fingertips and the side of his palm are smudged dark grey with pencil graphite. On the RIGHT Yara (black hair in a messy bun, the grey work jacket) has turned from the counter to him, her elbow still on it, and looks at his graphite-smudged fingers with a sly, curious half smile. Both faces are clearly visible. {NOTEXT}
- time: none
- papik: 0.30 0.28
- yara: 0.68 0.32

### paint_shop_close
Крупный план `paint_shop` для 02_world/04_care/YaraShop.cpp:49: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup paint_shop 0.2840 0.1954 0.2322 0.5090
- time: none
- avoid: 0.000 0.000 1.000 0.048
- papik: 0.198 0.107
- yara: 0.844 0.402
- prompt: the same as the first image.

### plates_close
Крупный план `plates` для 02_world/04_care/Burnout.cpp:52: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup plates 0.4894 0.7291 0.1841 0.2018
- time: day
- avoid: 0.000 0.000 1.000 0.104
- prompt: the same as the first image.


### phone_close
Крупный план `phone` для 03_memory/02_locked/Vera.cpp:199, 03_memory/02_locked/Vera.cpp:225: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp). Тот же кусок, что у `hand_on_phone_close`: панель на Vera.cpp:225 меняет одну на другую.
- gen: closeup phone 0.2425 0.2873 0.7575 0.2915
- time: night
- avoid: 0.300 0.000 0.475 1.000
- screen: 0.3267 -0.2651 0.4092 1.5607
- prompt: the same as the first image.

### hand_on_phone_close
Крупный план `hand_on_phone` для 03_memory/02_locked/Vera.cpp:225: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp). Кусок тот же, что у `phone_close`.
- gen: closeup hand_on_phone 0.2425 0.2873 0.7575 0.2915
- time: none
- avoid: 0.010 0.000 0.660 1.000
- prompt: the same as the first image.

### bath_wash_lean_close_base
Крупный план `bath_wash_lean` для 02_world/05_second_week/HairWash.cpp:79: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp). Кусок шире панели: кусок только с его голым торсом gemini не рисует (IMAGE_PROHIBITED_CONTENT), с её лицом и его головой рисует.
- gen: closeup bath_wash_lean 0.3235 0.1000 0.4450 0.5200
- time: night
- prompt: the same as the first image.

### bath_wash_lean_close
`bath_wash_lean_close_base` с её приметами, которых не было и на общем плане: колокольчик на чокере, усы.
- gen: edit bath_wash_lean_close_base
- time: night
- refs: docs/characters/kuni/kuni-face.png
- avoid: 0.000 0.288 1.000 0.712
- kuni: 0.534 0.327
- papik: 0.889 0.519
- prompt: {EDIT_STYLE} Change only two small details on the catgirl maid: on the front of her black choker hangs a small round golden bell, and thin cat whiskers are drawn on her cheeks, exactly as on the girl in the second image. Everything else stays exactly the same: her face, expression, hair colour and length, the dress, the apron, the man, the foam, the pose, the framing, the candlelight. {NOTEXT}

## 8.1б Посылка от Мэй (2026-12-01: она вкладывается первой)

Флакон один и тот же во всех кадрах и в гл. 9 на полке: a squat square perfume bottle of smoky dark-amber glass with a heavy matte black cap, no label, nothing written on it.

### gift_parcel
День, гостиная особняка. Курьерская обёртка порвана, внутри чёрная коробка, на ней пустая бирка (надпись «от Мэй» рисует движок).
- purpose: подарок от Мэй: вещь в доме, а не уведомление
- gen: ref, 1216x832
- time: day
- refs: docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Grey rainy daylight in the living room of the first image. Close-up at chest height: the man ({PAPIK}, second image) sits on the old-gold sofa holding an opened small matte black gift box in both hands on his knees. Torn brown courier wrapping paper on the sofa beside him. On the box's open lid lies a small blank cream paper tag tied with thin twine (plain, nothing written on it). Inside the box, on black satin, a squat square perfume bottle of smoky dark-amber glass with a heavy matte black cap, no label, nothing written on it. His face at the top of the frame, puzzled and secretly pleased, a slight disbelieving smile. {HANDS} {NOTEXT}
- shows: коробка; флакон; бирка
- avoid: 0.38 0.02 0.24 0.30; 0.46 0.58 0.14 0.26
- papik: 0.52 0.22

### gift_tag
Крупно: открытая коробка у него на коленях, бирка на крышке, флакон внутри. На бирке движок пишет «от Мэй»: на общем плане `gift_parcel` она в несколько пикселей.
- purpose: прочитать, от кого посылка
- gen: edit gift_parcel
- time: day
- prompt: {EDIT_STYLE} The first image is the base. Make a close-up of the gift box only: the camera moves down and in to the box in his hands, so the open matte black box fills most of the frame; his hands hold it at the sides, his face and the sofa are out of the frame at the top. On the open lid lies the same small cream paper tag tied with thin twine, big, flat and facing the camera, its blank surface large and clearly visible (nothing written on it). Inside the box, on black satin, the same squat square perfume bottle of smoky dark-amber glass with a heavy matte black cap, no label. Same grey rainy daylight. {HANDS} {NOTEXT}
- shows: бирка; флакон
- screen: 0.49 0.16 0.22 0.16 8
- avoid: 0.40 0.40 0.30 0.50

### gift_spray
Он пшикает на запястье. Звук рисует движок (sfx «пшш»).
- purpose: он примеряет её запах
- gen: ref, 1216x832
- time: day
- needs: gift_parcel
- refs: gift_parcel docs/characters/owner/papik-dream-face.png
- prompt: New panel for the same anime manga. {STYLE} The same living room, the same grey rainy daylight and the same man on the old-gold sofa as in the first image. Medium close-up: he holds the same smoky dark-amber square perfume bottle with the heavy black cap in his LEFT hand (the silver wristwatch on that wrist) and sprays it onto the inside of his RIGHT wrist (the thin gold chain bracelet on that wrist); a small soft cloud of mist between the bottle and the wrist, thin black manga motion lines around the spray. His face is in the frame above his hands, eyes half closed, a small surprised smile. The opened black box on his knees. ONE single picture of one moment: not two panels, not a split image, no diptych. {HANDS} {NOTEXT}
- shows: флакон; брызги
- needs: gift_parcel
- avoid: 0.40 0.05 0.30 0.40
- papik: 0.55 0.25

### kuni_sniff_perfume
Куня в дверях гостиной: чужой запах. Уши назад, нос морщится, хвост распушён. Ревность без слов (её реплика — от настоящей Куни).
- purpose: она чует чужой запах в доме
- gen: ref, 832x1216
- time: day
- refs: docs/locations/mansion/living.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} Grey rainy daylight. The tall doorway of the living room of the first image. In it stands the petite catgirl maid from the second and third images: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with SHORT PUFF SLEEVES ending in a white frill (bare forearms, no cuffs) and a black bow, white frilled apron, white frilled headband, black stockings. She has stopped mid-step with one hand on the door frame, sniffing the air: her nose wrinkled, her eyes narrowed and sideways, her cat ears flattened back, her tail puffed up big behind her. A few short wavy manga scent lines drift in the air in front of her nose. Small dark gloom lines over her head. Her face clearly visible, her hair exactly the colours of the reference. {HANDS} {NOTEXT}
- shows: она нюхает
- avoid: 0.25 0.10 0.50 0.35
- kuni: 0.50 0.25
