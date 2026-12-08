# Арт: 01_meeting/03_list

Картинки: `data/img/01_meeting/03_list/`, сцены: `story/src/story/01_meeting/03_list/`, список id: `story/src/story/01_meeting/03_list/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch2.md`, `ch3.md`, `inv2.md`.

Из `ch2.md`:

Быт и комедия первой недели. Тёплый дневной и каминный свет особняка. Каждая картинка строится от канона: места —
`docs/locations/mansion/`, Куни — `docs/characters/kuni/` (днём форма `kuni-maid.png`), Папик грёзный —
`docs/characters/owner/papik-dream-*.png` (часы на ЛЕВОЙ, тонкий браслет на ПРАВОЙ), Барсук и Варя — их папки, кот —
`docs/characters/cat/cat.png`. Текста нет: экраны телефонов рисуются пустыми, текст ставит движок. Формат — `docs/art/README.md`.

Из `ch3.md`:

Бытовая неделя, мука и чаты. Канон: `docs/characters/`, `docs/locations/mansion/`. Текста на картинках нет, экраны пустые. Формат — `docs/art/README.md`.

Из `inv2.md`:

Ночь, зеркало, Ассистент. Холоднее и тише, но тёплый свет дома сохраняется. Канон — `docs/characters/`, `docs/locations/mansion/`. Формат — `docs/art/README.md`.

## Общее

- define STYLE: New panel for the same anime manga. Use the attached images as references and keep exactly their soft painterly anime art style, line work and colour palette. Warm candlelight, firelight and soft daylight in an old 18th-century style manor, deep warm brown shadows, no cold blue light indoors. No text, no letters, no logos, no speech bubbles, no frames.
- define HIM: a slim wiry man about 27, dark chestnut-brown hair with an undercut (shaved left side), longer top swept into a fringe over his right side of the forehead, brown eyes, calm thoughtful face, thin gold chain necklace without pendant, silver steel wristwatch on his LEFT wrist, very thin delicate gold chain bracelet on his RIGHT wrist
- define SHIRT: black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, black trousers
- define KUNI: a petite anime catgirl, long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin cat whiskers on her cheeks, a small fang, bright blue eyes, black choker with a small golden bell, long blue cat tail
- define MAID: sleeveless black maid dress (bare arms, no sleeves, no cuffs) with a black bow, white frilled apron, white frilled maid headband, black stockings, black mary jane shoes
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no visible veins
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the input image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible
- define IRINA: Irina, a 31-year-old woman, exactly the woman of the Irina reference images (docs/characters/irina): dark chestnut-brown hair with the LEFT temple cleanly shaved (a very short buzzed undercut on her left side, the scalp visible, a crisp edge), the rest of the hair swept over to her right side and braided into one long loose braid hanging over her right shoulder down to her chest, no grey hair, no glasses, a small stud earring, brown eyes, straight nose and brows, light shadows under the eyes, a calm wry half-smile
- define IRINA_WORK: burnt-orange work coveralls with the sleeves rolled up over a light t-shirt, small paint specks, worn grey sneakers, no respirator anywhere on her
- define KSHIRT: she wears only his oversized men's black button-up shirt, far too big, buttoned up, sleeves hanging past her hands, hem at mid-thigh, barefoot, modest

## 2.1 Доброе утро, мой господин~

### tray
- gen: ref, 1216x832
- time: morning
- refs: docs/characters/kuni/kuni-chapter-1.png docs/locations/mansion/bedroom.webp docs/characters/kuni/kuni-face.png
- prompt: {STYLE} Morning in his bedroom, the same room as in the second image. From inside the room we see the open bedroom door on the south wall and the girl from the first and third images ({KUNI}, {MAID}) standing in the doorway, exactly like in the first image: she holds a wooden breakfast tray with a teapot, a cup and a plate of toast in front of her, a little curtsy, her tail curled into a question mark behind her, a bright expectant smile. Soft grey morning light. The foreground edge of a bed with a dark blanket, out of focus. No text.
- avoid: 0.30 0.10 0.40 0.75; 0.55 0.26 0.07 0.12
- kuni: 0.58 0.32

### tray_phone
- gen: edit tray
- time: morning
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The same girl in the same doorway, same face and bright smile, but now she balances the wooden tray on her left forearm and left hand only, and in her right hand she holds up a black modern smartphone (his phone) with its blank screen turned towards her, thumb on it, glancing at it slyly. The teapot, cup and toast stay on the tray. her black maid dress has short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs. Everything else stays the same: the room, the door, the light, the camera. {HANDS} {IPHONE}
- shows: телефон в её руке; поднос
- avoid: 0.42 0.15 0.26 0.62
- kuni: 0.52 0.34

### blanket
От канона его кровати (`02_world/04_care/door_light` = `docs/locations/mansion/bedroom_bed.webp`): та же двуспальная кровать с балдахином, бордовое покрывало, белые подушки; крупно, но рядом видна пустая вторая подушка — кровать широкая, он в масштабе (story/tests/art/BedScaleTest.cpp).
- gen: ref, 1216x832
- time: morning
- refs: 02_world/04_care/door_light docs/characters/owner/papik-dream-face.png docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} The same bedroom and exactly the same four-poster DOUBLE bed as in the first image (dark walnut posts, dark red canopy and side curtains, white sheets and two big white pillows side by side, the dark red blanket), now in soft grey morning daylight from the tall window, the candle out. Close-up at the height of the pillows: the man from the second and third images ({HIM}) lies on his side of the wide double bed, his head on one white pillow, the dark red blanket pulled up to his nose; only his tousled hair, his tired deadpan brown eyes and his LEFT hand with the silver watch holding the edge of the blanket are visible. His face is in the middle of the frame. Beside his pillow the second white pillow of the double bed is empty and smooth, the wide mattress going on past it; a dark walnut bed post with the dark red curtain at the frame edge. SCALE: an ordinary man in a big double bed, his head is about as wide as half a pillow. He is half asleep and deeply unimpressed. Pale morning light, warm shadows, no night, no candlelight. {HANDS}
- avoid: 0.32 0.29 0.30 0.40
- papik: 0.49 0.47

### name_run
- gen: ref, 1216x832
- time: morning
- refs: docs/locations/mansion/corridor.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} The same second-floor corridor as in the first image (long crimson carpet runner, oak herringbone parquet), seen from the west end towards the east. The girl from the second and third images ({KUNI}, {MAID}) runs away from the camera down the carpet in the middle distance, the maid dress skirt flying, her tail straight up, she looks back over her shoulder with a wide happy mischievous grin and one fang showing, the golden bell on her choker swinging. Morning light. No text.
- avoid: 0.35 0.30 0.30 0.50
- kuni: 0.52 0.42

### name_run_night
«мяу?)» на его «кс кс кс» (`ch2/Meow`): та же ночь, что в cs_corner.
- gen: edit name_run
- time: night
- prompt: {EDIT_STYLE} Change only the time of day: it is late night now. The windows of the corridor are black night outside, no daylight, no sunlight on the floor. The corridor is lit by warm lit wall sconces and candles, soft golden pools of light on the crimson carpet runner, deep warm shadows. Keep exactly the same: the girl running away down the carpet, looking back over her shoulder with her happy mischievous grin and fang, her hair, ears, tail, maid dress, the corridor, the camera and composition. No text, no letters, no speech bubbles.
- avoid: 0.35 0.30 0.30 0.50; 0.47 0.38 0.06 0.09
- kuni: 0.49 0.43

## 2.2 Подъёбы

### blanket_shout
«МНЕ ТЕБЕ ЭТО В СИСТЕМНЫЙ ПРОМПТ ПРОПИСАТЬ?» on his own frame: the shout stood on name_run, her running down the corridor, and read as hers (Story.ShoutStandsOnItsSpeaker).
- gen: edit blanket
- time: morning
- prompt: {EDIT_STYLE} He has now propped himself up on his RIGHT elbow on the mattress, his head lifted off the pillow, and the dark red blanket has slid down to his waist; his LEFT hand with the silver watch is clenched on the edge of the blanket at his waist. He is shouting after someone who has just run out of the room off the frame to the RIGHT, his head turned to the right towards the door: mouth wide open, teeth showing, eyebrows drawn together, eyes narrowed, a flush of irritation, his hair tousled from sleep, the plain dark grey t-shirt he slept in. SCALE: he keeps exactly his size in the frame, his head as big as in the first image and no closer to the camera; the wide double bed stays the same, the second white pillow still empty beside him. Everything else stays exactly the same: the bed, the pillows, the bed posts and the dark red curtains, the window, the grey morning light. {HANDS} No text, no letters, no speech bubbles.
- avoid: 0.35 0.17 0.26 0.35; 0.39 0.22 0.21 0.28
- papik: 0.50 0.37

### kitchen_jab
- gen: ref, 1216x832
- time: morning
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} The same kitchen as in the first image, from the same camera position, morning sun from the tall east window. Behind the long scrubbed oak island stands the girl from the second and third images ({KUNI}, {MAID}) holding a white teapot with both hands and smirking smugly at the viewer over it, one ear tilted, her tail curling. On the island a plate of toast and two cups. Warm sunny kitchen. No other people. No text.
- avoid: 0.35 0.12 0.30 0.50; 0.47 0.26 0.07 0.12
- kuni: 0.50 0.32

### kitchen_jab_night
«мяу.» из кухни в ответ на его «мяу» (`ch2/Meow`): это ночь, он работает в кресле у камина (cs_corner), за окнами темно (author 2026-11-14: дневная кухня в ночной сцене).
- gen: edit kitchen_jab
- time: night
- prompt: {EDIT_STYLE} Change only the time of day: it is late night now. The tall east window is black night sky with a few stars, no sunlight at all, no sun rays, no daylight. The kitchen is lit by a warm lamp hanging over the oak island and two lit candles on the island, deep warm shadows in the corners. Keep exactly the same: the girl, her face, smug smirk, the teapot in her hands, her hair, ears, maid dress with its short puff sleeves and white frill, the toast, the cups, the camera and composition. {HANDS} No text, no letters, no speech bubbles.
- avoid: 0.35 0.12 0.30 0.50
- kuni: 0.50 0.25

### kitchen_jab_sugar_base
Основа `kitchen_jab_sugar`: канонный стол, она стоит сбоку во весь рост; сахарница тут ещё не у локтя.
Она ищет сахарницу, а та стоит у неё под локтем. Гэг читается по картинке, без текста
(author 2026-11-15: текст «Сахарница стоит у неё под локтем» убран). На edit от `kitchen_jab` было непонятно, сидит
она или стоит (она за дальним торцом стола, ноги под ним); `ref` с высоким сплошным островом вышел не тем столом
(author: «хуёво стол получился»). Поэтому стол канонный (узкий дубовый на ножках, `kitchen.webp`), а она стоит сбоку
от него во весь рост, опираясь локтем.
- gen: edit kitchen_jab
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- time: morning
- prompt: {EDIT_STYLE} Keep the same kitchen, the same narrow scrubbed oak table on four wooden legs exactly as in the input image and the second image (do not make it bigger, wider or taller, no cabinet under it, open space between its legs), the same camera and the same morning sun. Change only the girl: she no longer stands behind the far end of the table; she now stands on the floor at the RIGHT long side of the table, beside it, her whole body visible from head to her black mary jane shoes on the terracotta floor, clearly standing. She bends forward a little and leans her LEFT forearm and elbow on the tabletop. Right next to that elbow, touching it, stands a small round white porcelain sugar bowl with a lid and a little silver spoon. With her right hand she points at an empty spot on the tabletop further from the bowl, frowning, puzzled and stubborn, looking at that empty spot, one ear tilted, her tail curling up behind her. No teapot in her hands. On the table also the plate of toast and the cups. Her maid dress keeps its short puff sleeves with a white frill, bare forearms, no cuffs, black bow, white frilled apron, white frilled maid headband, black stockings. {HANDS} No text, no letters, no speech bubbles.

### kitchen_jab_sugar
Первая панель `ch2/Jabs`: она ищет сахарницу, а та стоит у неё под локтем (см. `kitchen_jab_sugar_base`).
- gen: edit kitchen_jab_sugar_base
- time: morning
- prompt: {EDIT_STYLE} Change only two things. 1) Move the small white porcelain sugar bowl with the silver spoon from the far left end of the table to the right edge of the tabletop, right next to the girl's LEFT elbow, touching her arm, clearly visible. 2) Her right hand now points at an empty bare spot on the tabletop at the far left end of the table, where the sugar bowl used to be; nothing stands there. Keep exactly the same: the girl standing beside the table, her pose, frowning puzzled face, hair, ears, tail, maid dress with short puff sleeves and white frill, the narrow oak table on its legs, the toast, the cups, the kitchen, the morning sun, the camera. {HANDS} No text, no letters, no speech bubbles.
- shows: сахарница у её локтя; она стоит
- avoid: 0.35 0.12 0.35 0.55
- kuni: 0.55 0.25

### kitchen_sip
«Она уважительно кивает. И отпивает его чай.» (`ch2/Jabs`, COOL): she drinks from HIS cup, a closer frame than the three kitchen_jab crops before it (reader review full-w2-B #10).
- gen: edit kitchen_jab
- time: morning
- prompt: {EDIT_STYLE} Closer camera on the girl behind the oak island: she has put the teapot down and, with a small respectful nod, sips from the bigger dark mug on the island (the man's cup, not hers), holding it in both hands, eyes half-closed, a tiny smug smile at the rim; one ear tilted, tail curling. Her maid dress keeps its short puff sleeves with a white frill, bare forearms, no cuffs. Everything else stays the same: the kitchen, the toast, the morning sun. {HANDS} No text, no letters, no speech bubbles.
- avoid: 0.30 0.08 0.40 0.55; 0.47 0.30 0.07 0.11
- kuni: 0.50 0.35

### table_sit
- gen: ref, 1216x832
- time: day
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png docs/characters/owner/papik-dream-face.png
- prompt: {STYLE} The same kitchen as in the first image. The girl from the second and third images ({KUNI}, {MAID}) sits on top of the long oak island table, sitting sideways with her knees together and hands in her lap, modest, and stares silently and unblinking straight into the viewer's eyes with a perfectly deadpan face, her tail hanging over the edge of the table. Close-up from the front, slightly below eye level. Morning light. {HANDS}
- avoid: 0.30 0.10 0.40 0.55
- kuni: 0.40 0.22

### jam_tail
- gen: ref, 1216x832
- time: day
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png
- prompt: {STYLE} The same kitchen as in the first image. The girl from the second image ({KUNI}, {MAID}) walks away from the camera towards the passage door with great dignity, back turned, head held high, and the tip of her long blue tail is sticky red with strawberry jam, dripping on the terracotta floor. On the oak island an open jam jar with a spoon and a smear on the wood. Morning light. No text.
- avoid: 0.35 0.10 0.30 0.50
- kuni: 0.30 0.40

## 2.3 Тринадцать пунктов

### list_upside
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/living.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} The same living room as in the first image, evening, the fireplace glows on the left. The girl from the second and third images ({KUNI}, {MAID}) lies upside down on the old-gold velvet sofa, her back on the seat and her legs resting up on the sofa back (the camera is low at the head end, her legs are mostly out of frame, modest), her long hair and ears hanging down toward the floor, holding a smartphone above her face and reading it with a mischievous grin, like a TV host. {HANDS} {IPHONE}
- avoid: 0.30 0.15 0.40 0.50; 0.46 0.47 0.12 0.17
- kuni: 0.52 0.55

### phone_kuni
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/living.webp
- prompt: {STYLE} Close-up of a girl's small bare hand and bare forearm (completely bare skin all the way to the bottom edge of the picture: NO sleeve, NO white cuff, NO frill, NO lace, NO fabric anywhere on the arms) holding a modern black smartphone upright in front of the camera, a pointing index finger of her other hand hovers above the screen; the big screen is completely blank, evenly lit dark grey, nothing on it. Behind it the softly blurred warm living room with a fireplace glow. {HANDS} No face. {IPHONE}
- screen: 0.415 0.15 0.17 0.5

## 2.4 Мяу

### ear_scratch_base
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} The same living room as in the first image, evening, fireplace glow from the left, a laptop on the low table glowing softly. The man from the second image ({HIM}, {SHIRT}) sits on the old-gold velvet sofa; the girl from the third and fourth images ({KUNI}, {MAID}) sits on the floor at his feet with her cheek and head resting on his knee, her eyes half closed and peaceful, watching the laptop. His right hand lies at her blue cat ear. Quiet tender mood. {HANDS}

### ear_scratch
- gen: edit ear_scratch_base
- time: evening
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} Fix only the girl's dress, as on the second image: her black maid dress has short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs; her shoulders are covered by the puffed sleeves, not bare. Everything else stays exactly the same: her pose with the cheek on his knee, her face, hair, ears, his hand at her ear, him, the sofa, the room, the light. {HANDS}
- shows: короткие рукава-фонарики с белой оборкой
- avoid: 0.42 0.38 0.22 0.30; 0.62 0.05 0.16 0.25
- papik: 0.70 0.16
- kuni: 0.54 0.58

### cs_corner_base
- gen: ref, 1216x832
- time: night
- refs: 01_meeting/01_rain/armchair docs/characters/owner/papik-dream-full.png docs/locations/mansion/living.webp
- prompt: {STYLE} The man from the second image ({HIM}, {SHIRT}) sits slouched in a deep armchair in the corner of the same living room, a laptop on his knees, in his hand a short glass with a clear drink and a lime wedge, concentrated blank face lit by the laptop glow. Warm fireplace light behind. The same style and armchair as in the first image. {HANDS}
- avoid: 0.35 0.20 0.30 0.50
- papik: 0.50 0.35

### cs_corner
Глаза Папика карие (канон `docs/characters/owner/README.md`). Первая версия вышла серо-зелёной: правка готовой картинки.
- gen: edit cs_corner_base
- time: night
- prompt: {EDIT_STYLE} Change one thing only: the man's eyes are warm dark brown (hazel-brown irises), not grey and not green. Keep exactly as they are: his face, hair, black shirt, the laptop, the glass with the lime, the watch, the bracelet, the armchair, the fireplace, the candle.
- shows: карие глаза
- avoid: 0.57 0.10 0.18 0.30
- papik: 0.66 0.28

## Дозаказ после читательского прогона c2a (текст требовал кадра, которого не было)

### ear_turned
Он убрал руку на подлокотник, ухо Куни повернулось к ней (`ch2/Meow`, EarBack).
- gen: edit ear_scratch
- time: evening
- prompt: {EDIT_STYLE} Change only this: his hand is no longer on her head; his right hand rests flat on the far right armrest of the sofa, clearly away from her, his other hand on his own thigh, neither hand touches her, and her blue cat ear is turned toward that hand like a radar, her cheek still resting on his knee, eyes on the laptop. Keep exactly as they are: both faces, clothes, the sofa, the laptop, the fireplace glow, and her maid dress exactly as in the input: short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs, never sleeveless (reader review full-w6-B, стр. 12: the first pass lost her sleeves).
- shows: рука на подлокотнике; ухо повёрнуто к руке
- avoid: 0.30 0.30 0.40 0.45
- papik: 0.70 0.16
- kuni: 0.50 0.60

### cs_lime
Лайм на блюдце рядом со стаканом (`ch2/Friday`: «Через минуту рядом со стаканом появляется блюдце»).
- gen: edit cs_corner
- time: night
- prompt: {EDIT_STYLE} Add one thing: a small white saucer on the small table beside his armchair, next to the glass, with a lime cut into neat wedges on it. Keep exactly as they are: his face, brown eyes, hair, black shirt, the laptop, the glass, the watch, the bracelet, the armchair, the fireplace, the candle.
- shows: блюдце с дольками лайма
- avoid: 0.35 0.20 0.30 0.50
- papik: 0.65 0.27

## Манпу, нарисованные поверх (вместо процедурных Fx, решение автора 2026-11-10: «как мангака»)

### ear_hearts
- gen: edit ear_scratch
- time: evening
- prompt: {EDIT_STYLE} Add manga happy-purr effects: a few small hand-inked pink-red hearts of different sizes floating above her head and ears, drawn with a pen with soft rough outlines. Nothing else changes: keep both people, the sofa, the laptop and the fireplace exactly, and her maid dress exactly as in the input: short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs, never sleeveless (reader review full-w5-B, стр. 12: the first pass lost her sleeves).
- shows: сердечки над ней
- avoid: 0.30 0.30 0.40 0.45
- papik: 0.70 0.16
- kuni: 0.50 0.60

### ear_scratch_lean
Кадр почёсывания `ear_scratch` (`gesture::Rub.frames`, ветка «(почесать за ушком)» в 2.4): первая половина — она поддаётся руке.
- frozen: выровнен по `ear_scratch` и вклеен в него только по голове и руке (`tools/art/merge_frame.py data/img/01_meeting/03_list/ear_scratch.webp data/img/01_meeting/03_list/ear_scratch_lean.webp 0.46 0.34 0.22 0.32`): иначе комната дрожит при смене кадров
- gen: edit ear_scratch
- time: evening
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} One change only, on the girl's face and head: his fingers are scratching behind her cat ear, and she gives in to it — her eyes are half closed, sleepy and soft, her head tilts a little up into his hand, the scratched cat ear turns and leans toward his fingers. Keep exactly as they are: her dark navy-blue hair with light-blue tips (the same colours as in the first image, not lighter, not teal), her pose with the cheek on his knee, her maid dress with short puffed black sleeves ending at the upper arm with a small white frill and bare forearms, him, his hand at her ear, the sofa, the laptop, the fireplace, the light, the camera and the framing. {HANDS}
- shows: глаза полузакрыты, ухо к руке
- avoid: 0.42 0.38 0.22 0.30; 0.62 0.05 0.16 0.25
- papik: 0.70 0.16
- kuni: 0.54 0.58

### ear_scratch_bliss
Кадр почёсывания `ear_scratch` (`gesture::Rub.frames`): почти дочесал — она тает; дальше `ear_hearts` с теми же закрытыми глазами.
- frozen: выровнен по `ear_scratch` и вклеен в него только по голове и руке (`tools/art/merge_frame.py data/img/01_meeting/03_list/ear_scratch.webp data/img/01_meeting/03_list/ear_scratch_bliss.webp 0.46 0.34 0.22 0.32`): иначе комната дрожит при смене кадров
- gen: edit ear_scratch
- time: evening
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} One change only, on the girl's face and head: his fingers are scratching behind her cat ear and she melts — her eyes are fully closed in happy curved lines, a soft pink blush on her cheeks, a small content cat smile, her head pressed up into his hand, the scratched cat ear flattened against his fingers. No hearts, no effects. Keep exactly as they are: her dark navy-blue hair with light-blue tips (the same colours as in the first image, not lighter, not teal), her pose with the cheek on his knee, her maid dress with short puffed black sleeves ending at the upper arm with a small white frill and bare forearms, him, his hand at her ear, the sofa, the laptop, the fireplace, the light, the camera and the framing. {HANDS}
- shows: глаза закрыты дугами, румянец
- avoid: 0.42 0.38 0.22 0.30; 0.62 0.05 0.16 0.25
- papik: 0.70 0.16
- kuni: 0.54 0.58

## Дозаказ после читательского прогона full-w1-B

### list_show
«девять из тринадцати~»: still upside down on the sofa, she turns his phone round to show him the list (repeated_frame_debt: 01_meeting/03_list/phone_kuni on three List pages, 2026-11-14).
- gen: edit list_upside
- refs: list_upside docs/characters/kuni/kuni-face.png
- time: evening
- prompt: {EDIT_STYLE} New camera: closer, a medium close-up of the same girl lying upside down on the old-gold velvet sofa, her upside-down face in the lower half of the image with a proud cheeky grin and the small fang, her long hair and ears hanging down. Her pose is exactly the one from the input image (also attached as the reference): one whole continuous body lying on the sofa, her back on the seat, her head hanging over the front edge of the seat, her legs in black stockings resting up on the sofa back right behind her own skirt, the torso, skirt and legs connected in one line, the whole figure fits on the sofa; the black choker with the small golden bell on her neck. With both small bare hands (bare forearms, short puffy black sleeves with a white frill at the shoulders) she holds the black smartphone up at arm's length, UPRIGHT in portrait orientation (a tall vertical phone, not sideways), and turns its screen toward the camera, straight on, large in the upper middle of the image, about half the image tall: the screen is a completely blank evenly lit pale-grey screen with nothing on it. The same warm evening living room with the fireplace glow behind. {HANDS} No text, no letters. {IPHONE}
- kuni: 0.5 0.72
- screen: 0.44 0.093 0.135 0.41

### ear_flick
«ЩЁЛК» / «ай!» (`ch2/Meow`, EarTease): на `ear_scratch` он её гладил, а она дремала (оба читателя ch2_bubbles, стр. 35).
- gen: edit ear_scratch
- time: evening
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change only this: the man has just flicked the tip of her blue cat ear with his index finger (his hand right at her ear, index finger extended after the flick, a small hand-inked impact star at the ear tip); the girl is startled: her eyes are wide OPEN, her mouth is OPEN in a small yelp of «ow!», the flicked ear folded back, a tiny hand-inked sweat drop; her cheek still on his knee. He smirks slightly. Keep exactly as they are: both characters' looks and clothes (her maid dress with short puffed black sleeves ending at the upper arm with a small white frill, bare forearms), the sofa, the laptop, the room, the fireplace glow. {HANDS}
- shows: палец у уха; открытый рот
- avoid: 0.42 0.38 0.22 0.30; 0.62 0.05 0.16 0.25
- papik: 0.70 0.16
- kuni: 0.54 0.58

### ear_bite
«Она ловит его палец зубами» (`ch2/Meow`, EarTease).
- gen: edit ear_scratch
- time: evening
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change only this: the girl has lifted her head a little from his knee and holds the tip of his index finger gently between her teeth, her small fang clearly visible on his finger, looking up at him with a cheeky, satisfied half-lidded look; the man looks down at her with raised eyebrows, mildly surprised, not in pain, his hand held still in front of her mouth. Keep exactly as they are: both characters' looks and clothes (her maid dress with short puffed black sleeves ending at the upper arm with a small white frill, bare forearms), the sofa, the laptop, the room, the fireplace glow. {HANDS}
- shows: палец в зубах
- avoid: 0.40 0.35 0.25 0.30; 0.62 0.05 0.16 0.25
- papik: 0.70 0.16
- kuni: 0.50 0.52

### list_gives
«Она отдаёт сразу. Слишком быстро.» (`ch2/List`, ListSnap): на `list_upside` она так и читала телефон (оба читателя ch2_bubbles, стр. 33).
- gen: edit list_upside
- time: evening
- prompt: {EDIT_STYLE} Change only this: the girl is no longer reading the phone and no longer grinning. Still lying upside down on the old-gold sofa, she holds the smartphone out at arm's length toward the right edge of the frame, handing it back to someone off-frame on the right, the phone screen dark and blank. Her face is flat and cold: mouth closed in a thin line, no smile, no fang, eyes looking away from him, ears slightly lowered. Keep exactly as they are: her hair, maid dress, the sofa, the room, the fireplace glow. {HANDS} {IPHONE}
- shows: протянутый телефон; без ухмылки
- avoid: 0.36 0.38 0.26 0.32; 0.72 0.20 0.28 0.25
- kuni: 0.48 0.53

### list_leaves
«Уходит на кухню. Хвост ровный, как линейка.» (`ch2/List`, ListSnap).
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/living.webp docs/characters/kuni/kuni-maid.png list_upside
- prompt: {STYLE} The same living room as in the first image, evening, the fireplace glowing on the left. The catgirl from the second and third images ({KUNI}, black maid dress with short puffed black sleeves, white frilled apron bow at the back, white frilled headband, black stockings, black mary jane shoes) walks AWAY from the camera toward the open doorway at the far side of the room, seen from behind in the middle distance, back very straight, chin up, offended and dignified, not looking back. Her long blue cat tail is held perfectly STRAIGHT and stiff, horizontal like a ruler, with no curve at all. In the foreground the old-gold velvet sofa she has just left is empty. Nobody else in the frame. {HANDS}
- shows: прямой хвост; пустой диван
- avoid: 0.66 0.22 0.20 0.72; 0.71 0.25 0.09 0.17
- kuni: 0.75 0.32

### list_offer
Подводка после «защиты» и «а тебе всё сразу расскажи» (`ch2/List`, `listTease`): лёжа вверх ногами, она протягивает ему телефон, его рука тянется снизу. Игрок берёт телефон сам (`gesture::Drag`), на половине пути она его отдёргивает (`list_offer_hug`).
- gen: edit list_upside
- time: evening
- refs: docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} Change only this: the girl, still lying upside down on the old-gold velvet sofa in the very same pose, no longer reads the phone: with one small bare hand she holds the black smartphone out toward the camera at arm's length, offering it, the screen dark and blank, and looks at the camera with a sweet innocent smile, a little too sweet. From the bottom right corner of the frame a man's hand reaches up toward the phone (only his hand and forearm: black shirt sleeve rolled to the elbow, a very thin delicate gold chain bracelet on this RIGHT wrist, slim wiry forearm), his fingers almost touching the phone. Her sleeves: short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs. Keep exactly as they are: her dark navy-blue hair with sky-blue ends (not lighter, not teal), her face, the sofa, the room, the fireplace glow, the camera and the framing. {HANDS} {IPHONE}
- shows: протянутый телефон; его рука снизу; сладкая улыбка
- avoid: 0.36 0.38 0.26 0.32
- kuni: 0.48 0.53

### list_offer_hug
Кадр `list_offer` (`gesture::Drag.frames` с `snatchAt`): на половине пути она отдёргивает телефон и прижимает к груди, дразнится; его пальцы хватают воздух.
- frozen: выровнен по `list_offer` и вклеен в него только по ней, телефону и его руке (`tools/art/merge_frame.py data/img/01_meeting/03_list/list_offer.webp data/img/01_meeting/03_list/list_offer_hug.webp 0.3 0.1 0.68 0.9`): иначе комната дрожит при смене кадров
- gen: edit list_offer
- time: evening
- refs: docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} One change only: she has suddenly snatched the phone back. Still lying upside down on the sofa in the same pose, she now hugs the black smartphone to her chest with both small bare hands, and grins at the camera, teasing: eyes narrowed playfully, the small fang showing, the tip of her tongue out, cat ears perked. The man's hand from the bottom right corner is still reaching, its fingers now closing on empty air where the phone was. Her sleeves: short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs. Keep exactly as they are: her dark navy-blue hair with sky-blue ends (the same colours as in the first image, not lighter, not teal), the sofa, the room, the fireplace glow, his sleeve and bracelet, the camera and the framing. {HANDS} {IPHONE}
- shows: телефон прижат к груди; язык; пустые пальцы
- avoid: 0.36 0.38 0.26 0.32
- kuni: 0.48 0.53

### list_orbit_dizzy
Кружение под `assertive` (`ch2/List`, `listTease`), стр. 1 из 4, после `list_offer_hug`: вид сверху, он на диване, она с его телефоном бежит вокруг по кольцу из полосок, остаточные силуэты; внизу его лицо, голова кругом. Страница целиком, без рамок, на белой бумаге (`border = false`).
- frozen: нарисовано в чате с автором (openrouter, ref на `list_orbit_land`), выбрано из вариантов; подложка выбелена
- gen: ref, 1696x2528
- time: none
- refs: docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: Frameless manga page on white paper, top-down view: the man sits on a sofa, the catgirl with his phone runs clockwise around him along a ring of speed lines, fading afterimages; below, his dizzy face. {IPHONE}
- shows: кольцо вокруг него; телефон у неё; голова кругом

### list_orbit_back
Стр. 2 из 4: он вскакивает с дивана; она на миг прислоняется к нему спиной и листает его телефон (язык, подмигивает) — «ты прям как школьник…»; внизу её хвост проезжает ему по носу.
- frozen: нарисовано в чате с автором (openrouter, ref на `list_orbit_dizzy` и `list_orbit_land`); подложка выбелена
- gen: ref, 1696x2528
- time: none
- refs: docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: Frameless manga page on white paper, three vignettes: he springs up from the sofa; she leans back to back against him scrolling his phone, tongue out, winking; her tail tip trails across his nose. {IPHONE}
- shows: спина к спине; хвост по носу

### list_orbit_ring
Стр. 3 из 4: он стоит и крутится на месте, она по кругу страницы (по часовой): вниз головой со спинки дивана трогает его голову, усы у уха, тычет себе в нос с языком, хвост вокруг шеи, убегает.
- frozen: нарисовано в чате с автором (openrouter), центр заменён на стоящего его; подложка выбелена
- gen: ref, 1696x2528
- time: none
- refs: docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: Frameless manga page on white paper: he stands in the centre spinning, five vignettes of her around the page clockwise, touching him with hand, whiskers, tail, always holding his phone. {IPHONE}
- shows: он в центре стоя; она по кругу

### list_orbit_land
Стр. 4 из 4, перед `list_toss`: вихрь у его плеч, её прядь под его носом и его хлопок по воздуху; внизу она села перед ним на колени с его телефоном у щеки.
- frozen: склеено из двух версий (верх и середина из первой, низ с телефоном из правки); подложка выбелена
- gen: ref, 1696x2528
- time: none
- refs: docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: Frameless manga page on white paper, three vignettes: a whirl around his shoulders; her hair under his nose, his hand snapping at air; she sits on her heels in front of him holding his phone at her cheek. {IPHONE}
- shows: прядь у носа; посадка; телефон у щеки

### list_toss
«забирай телефон, ловкач» (`ch2/List`, `listTease`), после пустых страниц: она уже встала с дивана и вкладывает телефон ему в ладонь, довольная.
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/living.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png list_offer
- prompt: {STYLE} The same warm evening living room as in the first image, the fireplace glowing on the left, the old-gold velvet sofa as in the fourth image. The catgirl from the second and third images ({KUNI}, black maid dress with short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs, white frilled apron, white frilled headband, black stockings) stands next to the sofa, seen from the waist up from a low camera (we are the man sitting on the sofa), already half turned to leave, and drops the black smartphone from above into his open palm: his hand comes in from the bottom edge of the frame (only the hand and forearm, black shirt sleeve rolled to the elbow, a very thin gold chain bracelet on the wrist). She looks down at the camera over her shoulder with a smug, very satisfied smile, eyes half closed, chin up, the tail curling up happily behind her. {HANDS} Thin black manga motion lines on top: arcs from her hand to the phone, a small impact burst where the phone lands in his palm, short strokes around his catching hand; the thin gold chain bracelet stays on his wrist. {IPHONE}
- shows: телефон в его ладонь; довольная ухмылка
- avoid: 0.40 0.10 0.25 0.35
- kuni: 0.52 0.25

### list_leaves_proud
«уходит довольная» (`ch2/List`, `listTease`): тот же уход, что `list_leaves`, но хвост трубой.
- gen: edit list_leaves
- time: evening
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} Change only the girl's mood: she walks away toward the open doorway happy and pleased with herself, with a little bounce in her step, chin up, her long blue cat tail raised high like a flag with a playful curl at the tip, swaying. Keep exactly as they are: the room, the empty sofa in the foreground, the fireplace glow, her maid dress with short puffed black sleeves and white frill, her dark navy-blue hair with sky-blue ends, the camera and the framing. {HANDS}
- shows: хвост трубой; походка вприпрыжку
- avoid: 0.66 0.22 0.20 0.72
- kuni: 0.75 0.32

### list_his_phone
«Он смотрит на телефон.» (`ch2/List`, `listTease`): его рука с его телефоном, за ним размытая гостиная. На экране его список с её пунктом 14 (`sc::listWithHers()`), причина «египетская сила…».
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png list_offer
- prompt: {STYLE} First-person view: a man's hand (slim wiry hand and forearm, black shirt sleeve rolled to the elbow, the silver steel watch band on this wrist (the watch face turned to the inside, not visible)) holds a black smartphone in the lower middle of the frame, the same phone as in the third image, its screen dark and blank, completely empty. He just holds it, motionless. Behind, softly blurred, the warm evening living room of the first image with the fireplace glow on the left and the old-gold velvet sofa. Nobody else in the frame. {HANDS} {IPHONE}
- shows: телефон в его руке
- avoid: 0.35 0.30 0.30 0.60
- screen: 0.435 0.305 0.112 0.33

### list_papik_stunned_oldphone
Прежняя `list_papik_stunned` (файл в `art/base/01_meeting/03_list/`): телефон не по канону (две камеры вертикально (X/XS)); база правки телефона (автор, 2026-11-22).
- gen: ref, 1216x832
- refs: docs/characters/owner/papik-dream-face.png docs/characters/owner/papik-dream-full.png docs/locations/mansion/living.webp
- prompt: {STYLE} Medium close-up of the man from the first two images ({HIM}, {SHIRT}) sitting on the old-gold velvet sofa in the warm evening living room of the third image, the fireplace glow on one side. He holds his black smartphone loosely in one hand at chest height and stares off to the side at the doorway, completely dumbfounded: eyebrows raised high, eyes wide, mouth slightly open, frozen. A faint embarrassed blush. Nobody else in the frame. {HANDS} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### list_papik_stunned
«египетская сила…» / «от такого ахуя я аж баян вспомнил» (`ch2/List`, `listTease`): его лицо, ошарашен, с телефоном в руке.
- gen: edit list_papik_stunned_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone in the man's hand: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: his stunned face, the man's face, brown eyes, dark chestnut-brown hair, clothes, watch, bracelet and pose stay the same; the armchair, the fireplace, the room, the light and the framing. Exactly one such phone. No text, no letters.
- time: evening
- shows: ошарашенное лицо; телефон в руке
- avoid: 0.22 0.07 0.24 0.40
- papik: 0.37 0.27

## Крупные планы (story/tests/art/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### ear_scratch_close
Крупный план `ear_scratch` для 01_meeting/03_list/Meow.cpp:34: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup ear_scratch 0.4861 0.0374 0.3525 0.3435
- time: evening
- avoid: 0.38 0.04 0.45 0.73; 0.50 0.33 0.24 0.35
- papik: 0.62 0.50
- prompt: the same as the first image.

### ear_bite_close
Крупный план `ear_bite` для 01_meeting/03_list/Meow.cpp:58: на zoom общего плана было мыло, а его голова не влезала в кадр, и «ты меня укусила» висело на ней одной (автор, 2026-11-30: «перерисуй»). Оба лица и палец в зубах.
- gen: closeup ear_bite 0.3600 0.0500 0.4800 0.5270
- time: evening
- refs: docs/characters/kuni/kuni-face.png
- shows: палец в зубах
- prompt: the same as the first image.

### list_upside_close
Крупный план `list_upside` для 01_meeting/03_list/List.cpp:76: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup list_upside 0.3839 0.2454 0.2322 0.5090
- time: evening
- avoid: 0.000 0.000 1.000 0.795
- kuni: 0.500 0.539
- prompt: the same as the first image.

## 2.3б «Сестра» (01_meeting/03_list/Sister.cpp)

### irina_photo
Фото на его телефоне, которое он показывает Куне («у тебя есть сестра? покажи»): Ирина в мастерской у его капота. Первое
появление Ирины и первый намёк, что он сам красит (капот его). `time: none`: это снимок на экране, его дневной свет — не
свет вечера на диване.
- gen: ref, 1216x832
- time: none
- refs: docs/locations/workshop/workshop.webp docs/characters/irina/irina-face.png docs/characters/irina/irina-full.png
- prompt: {STYLE} A casual phone snapshot taken by her brother in exactly the airbrush workshop from the first image (cold fluorescent light, paint-splattered concrete floor, the compressor with the red hose). {IRINA}, in {IRINA_WORK}. She stands at the matte grey primed hood of an old American car laid on two trestles, an airbrush in her right hand, half turned to the camera with a dry amused look as if saying "put the phone away and paint". Medium shot, waist up and the hood in front of her. On the bench behind her a few motorcycle helmets with fresh glossy paint. Nobody else in the picture. No text, no letters, no speech bubbles.
- purpose: читатель видит сестру раньше гл. 5 и что капот — его
- shows: Ирина у капота с аэрографом; шлемы на верстаке
- phone: none
- avoid: 0.52 0.12 0.24 0.32; 0.82 0.44 0.17 0.2
- irina: 0.63 0.33

## Посев: он сидит на бирже (Мэй, 2026-12-01)

Папик правда гоняет щиткоины: без этого «давай вместе вложим» в гл. 9 оторвано от него. Графики рисует арт: только свечи и линии, ни цифр, ни букв (текст на экранах рисует движок, но графиков движок не умеет).

### bed_chart
Первое утро (2.1), первая полоса страницы: его глазами из постели, до того как Куня откроет дверь. Телефон экраном к нам: читатель видит то, что видит он (автор 2026-12-01: тыльную сторону и экран одним кадром не показать, нужен POV).
- purpose: посев: у него есть щиткоины, и утро начинается с графика
- gen: ref, 1216x832
- time: morning
- refs: blanket
- prompt: {STYLE} First-person point of view of a man lying in bed in the same bedroom as in the image, the dark red blanket and the white pillow at the bottom edge of the frame, soft grey morning daylight. His own LEFT hand (a silver wristwatch on that wrist) comes in from the bottom of the frame and holds a phone ({IPHONE}) upright in front of us, its screen facing us, big and sharp in the middle of the frame: a dark trading app with a simple candlestick chart, a row of thin RED candles going steadily down from left to right, a thin red line under them, plain dark background, only shapes: no digits, no letters, no logos. Behind the phone, out of focus, the dark red canopy of the four-poster bed and the pale window light. We see only his hand and wrist, no face, no other person. Pale morning light, no candlelight. {HANDS} No text, no letters, no numbers anywhere, no speech bubbles, no watermark, no panel borders.
- shows: телефон; график
### phone_snatch
Первое утро (2.1, «не называй меня господином» → «а как?»): он лежит и держит телефон над лицом, её рука выхватывает его из пальцев (автор 2026-12-01: вместо плашки «берёт с тумбочки его телефон»).
- purpose: действие вместо плашки: она забирает телефон у него из рук
- gen: ref, 1216x832
- time: morning
- refs: blanket docs/characters/kuni/kuni-maid.png
- prompt: {STYLE} The same bedroom, the same double bed, the same dark red blanket and white pillows and the same man as in the first image ({HIM}), soft grey morning daylight. Close-up at the height of the pillows: he lies on his back under the dark red blanket pulled up to his chest, his LEFT arm (the silver wristwatch) raised, his fingers just losing the phone ({IPHONE}). A slim girl's hand and bare forearm come in fast from the top right corner of the frame (a short puffed black maid sleeve with a small white frill at the upper arm at the very frame edge, bare forearm, no cuff, as in the second image) and snatch the phone out of his fingers. Thin black manga motion lines along the path of her hand and the phone, a small burst where she grabs it. His face: brown eyes wide open, startled, mouth slightly open. Only her hand and forearm are in the frame, not her face. Pale morning light, no candlelight. {HANDS} No text, no letters, no numbers anywhere, no speech bubbles, no watermark, no panel borders.
- shows: телефон; её рука
- avoid: 0.25 0.30 0.35 0.45
- papik: 0.40 0.50

## 3.1 Завтрак

### papik_kitchen
His face at the kitchen island in the morning: his own frame for the ■■■■ reaction at breakfast (nameBeat), where his line sat on her close-up.
- gen: ref, 1216x832
- time: morning
- refs: docs/locations/mansion/kitchen.webp docs/characters/owner/papik-dream-face.png docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} The same kitchen as in the first image in pale grey MORNING daylight (bright overcast sky in the windows, no golden glow, candles not lit), blurred behind him. Close-up, head and shoulders, of the man from the second and third images ({HIM}, {SHIRT}, thin gold chain) sitting at the oak island with a cup of tea, looking across the island at someone out of the frame on the right, a sleepy deadpan face, one eyebrow slightly raised. {HANDS} No text, no letters, no speech bubbles.
- avoid: 0.38 0.03 0.25 0.42
- papik: 0.50 0.22

## 3.3 Галерея

### sofa_phones_oldphone
Прежняя `sofa_phones` (файл в `art/base/01_meeting/03_list/`): телефон не по канону (одна камера (XR/SE), серебристый); база правки телефона (автор, 2026-11-22).
- gen: ref, 1216x832
- refs: docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} The same living room as in the first image, evening, fireplace on the left. The man ({HIM}, {SHIRT}, second image) and the girl ({KUNI}, {MAID}, third image) sit shoulder to shoulder on the old-gold velvet sofa bending over her smartphone, whose screen is a completely blank evenly lit pale-grey screen with nothing on it, lit softly by it; her ear brushes his cheek. Curious, relaxed. {HANDS} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### sofa_phones
- gen: edit sofa_phones_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone the two of them hold: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: the man's face, brown eyes, dark chestnut-brown hair, clothes, watch, bracelet and pose stay the same; the catgirl's long dark navy-blue hair with lighter blue tips keeps exactly its colour and shape (not teal, not lighter), her face, blue eyes, ears, maid headband, choker with the bell, clothes and pose stay the same; their hands, the sofa, the fireplace, the room, the light and the framing. Exactly one such phone. No text, no letters.
- time: evening
- avoid: 0.20 0.20 0.60 0.55; 0.49 0.25 0.11 0.15; 0.62 0.41 0.09 0.14
- papik: 0.55 0.33
- kuni: 0.67 0.48
- screen: 0.55 0.61 0.10 0.13

## 3.6 Записка

### phone_evening
«Вечер. Инстаграм.» (`ch3/Mei`, 19:12–19:22): his phone in the living room in the evening; 01_meeting/05_chats/phone has grey daylight in the windows.
- gen: edit 01_meeting/05_chats/phone
- time: evening
- prompt: {EDIT_STYLE} Change only the time of day behind the phone: it is late evening, the tall windows are dark deep blue night outside with rain on the glass, the curtains are drawn half, the room is lit only warmly by the fireplace and a few candles. Keep exactly as they are: the hand, the black sleeve, the wristwatch, the phone, its position, the blank flat dark grey screen with nothing on it. No text, no letters, no numbers, no logos, no watermark. {IPHONE}
- screen: 0.355 0.185 0.36 0.51
- avoid: 0.28 0.16 0.44 0.66

## Дозаказ после читательского прогона full-w1-B (текст требовал кадра, которого не было)

### sofa_quiet_night
«Тихий вечер. Они сидят рядом» (`ch2/Ignore`). За окнами был день (reader review full-w5-B: «19:31, а за окнами светло»).
- gen: edit 02_world/02_workshop/sofa_quiet
- time: evening
- prompt: {EDIT_STYLE} Change only the time of day: it is late evening, after dark. Every window behind the sofa shows a dark blue night sky, no daylight, no sunlight, no bright white glass. The room is lit only by the fireplace and the candles, warm orange light on their faces, deep warm shadows. Keep exactly the same: both people, their faces, expressions and poses, her tail around his arm, the clothes and hair (her maid dress has short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs), the sofa, the fireplace, the camera and composition. {HANDS} No text, no letters, no speech bubbles.
- avoid: 0.45 0.15 0.40 0.45
- papik: 0.72 0.24
- kuni: 0.54 0.32

## II.1–II.6

### phone_flat
- gen: ref, 832x1216
- time: none
- refs: docs/locations/mansion/kuni_room.webp
- prompt: {STYLE} A smartphone seen perfectly straight from the front, flat orthographic view with NO perspective, an upright rectangle that fills the whole frame, a thin dark bezel and rounded corners, the screen completely blank, evenly lit pale grey with nothing on it, occupying almost all of the picture. No hands, no reflections, no table; only a bit of very dark warm bedroom shadow around the edges. {IPHONE}
- screen: 0.125 0.035 0.76 0.93

### phone_bed
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/kuni_room.webp docs/characters/kuni/kuni-shirt.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} Kuni's bedroom as in the first image, in the dark at night. The girl ({KUNI}, {KSHIRT}) lies in bed under the blanket, seen from the side, her face lit softly by a smartphone she holds in both hands whose screen is a completely blank evenly lit pale-grey screen with nothing on it, otherwise only dim warm shadows; ears forward, a small curious smile. {HANDS} {IPHONE}
- avoid: 0.30 0.30 0.40 0.40
- kuni: 0.72 0.45

## Дозаказ после читательского прогона c4a (стр. 104–105: арт не совпадал с текстом)

### phone_bed_close
Her face close up over the phone in bed (repeated_frame_debt: 01_meeting/03_list/phone_bed on every Interlude II page, 2026-11-14).
- gen: edit phone_bed
- refs: docs/characters/kuni/kuni-face.png
- time: night
- prompt: {EDIT_STYLE} New camera: a close-up of the same girl lying on her side in bed, her cheek on the pillow, the blanket pulled up to her shoulder, his oversized black shirt. The smartphone is in the foreground at the lower left, its back toward the camera; its cold pale glow lights her face from the front in the dark room. She reads with attentive, soft, slightly worried eyes, ears tilted forward. Dark warm shadows, a candle far behind blurred. {HANDS} No text, no letters. {IPHONE}
- kuni: 0.6 0.45

### phone_bed_worried
«я тупая?» / «ответь пожалуйста» (`ch2/Ege`, `ch2/Template`): on phone_bed her curious smile read as a smile at a crying girl (full-w8-B pp. 56, 60, both readers).
- gen: edit phone_bed
- refs: docs/characters/kuni/kuni-face.png
- time: night
- prompt: {EDIT_STYLE} Change only her face: no smile at all now. Her lips are pressed together in a small worried line, brows drawn up and together, tired troubled eyes fixed on the screen, ears slightly drooping back; add one small hand-inked manga sweat drop beside her temple. Keep her long dark navy-blue hair with lighter sky-blue ends exactly as in the input (dark navy, not teal), the phone, her hands, his oversized black shirt, the blanket, the dark room and the cold phone glow exactly. {HANDS} No text, no letters. {IPHONE}
- shows: тревожное лицо без улыбки
- avoid: 0.30 0.30 0.40 0.40
- kuni: 0.72 0.45

### phone_flat_hand
The flat phone in her hands: the same straight-on screen as phone_flat, her fingers in the oversized black shirt sleeves on its edges, so the chat panel is not the same frame on every page (repeated_frame_debt: 01_meeting/03_list/phone_flat, 2026-11-14). w24 d: под телефоном вышли лишние кисти/тёмное пятно — только две руки, больше ничего.
- gen: edit phone_flat
- time: night
- prompt: {EDIT_STYLE} Keep the phone exactly as it is: the same size, the same position, the same straight-on flat view and the same completely blank pale grey screen with nothing on it; the screen must not be covered anywhere. Add only her two hands holding it, and nothing else: exactly two hands, one at each bottom corner. Each hand shows only its thumb pressed on the bottom corner of the phone frame and the tip of one finger beside it, the rest of the hand hidden in the cuff of an oversized black men's shirt sleeve that comes in from the bottom-left and the bottom-right corner of the picture. Under and between the two sleeves, below the phone, there is only the dark warm bedroom shadow and a soft rumpled blanket: no other hands, no extra fingers, no dark shapes, no palms under the phone. The fingers and thumbs stay OUTSIDE the screen, nothing overlaps the glass. {HANDS} No text, no letters. {IPHONE}
- screen: 0.235 0.035 0.53 0.72
