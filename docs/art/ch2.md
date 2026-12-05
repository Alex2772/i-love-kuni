# Арт: глава 2 «Тринадцать пунктов» (сон)

Быт и комедия первой недели. Тёплый дневной и каминный свет особняка. Каждая картинка строится от канона: места —
`docs/locations/mansion/`, Куни — `docs/characters/kuni/` (днём форма `kuni-maid.png`), Папик грёзный —
`docs/characters/owner/papik-dream-*.png` (часы на ЛЕВОЙ, тонкий браслет на ПРАВОЙ), Барсук и Варя — их папки, кот —
`docs/characters/cat/cat.png`. Текста нет: экраны телефонов рисуются пустыми, текст ставит движок. Формат — `docs/art/README.md`.

## Общее
- define STYLE: New panel for the same anime manga. Use the attached images as references and keep exactly their soft painterly anime art style, line work and colour palette. Warm candlelight, firelight and soft daylight in an old 18th-century style manor, deep warm brown shadows, no cold blue light indoors. No text, no letters, no logos, no speech bubbles, no frames.
- define HIM: a slim wiry man about 27, dark chestnut-brown hair with an undercut (shaved left side), longer top swept into a fringe over his right side of the forehead, brown eyes, calm thoughtful face, thin gold chain necklace without pendant, silver steel wristwatch on his LEFT wrist, very thin delicate gold chain bracelet on his RIGHT wrist
- define SHIRT: black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, black trousers
- define KUNI: a petite anime catgirl, long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin cat whiskers on her cheeks, a small fang, bright blue eyes, black choker with a small golden bell, long blue cat tail
- define KSHIRT: she wears only his oversized men's black button-up shirt, far too big, buttoned up, sleeves hanging past her hands, hem at mid-thigh, barefoot, modest
- define MAID: sleeveless black maid dress (bare arms, no sleeves, no cuffs) with a black bow, white frilled apron, white frilled maid headband, black stockings, black mary jane shoes
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no visible veins
- define CAT: a Bengal cat exactly like the cat in the reference: golden fur with dark leopard-like rosettes and marbled spots, short sleek coat, green eyes, an ordinary real cat (not a person, not anthropomorphic)
- define VARYA: a woman of about 25, long wavy honey-blonde hair worn loose, round thin gold-rimmed glasses, warm hazel eyes, freckled nose, friendly smile, cream knitted cardigan over a dusty-pink top, long soft brown skirt, small gold stud earrings, plain gold wedding ring on her right ring finger
- define BARSUK: a big broad slightly chubby kind man of about 25, short dark hair with a single grey-white streak at the front, short full dark beard, cheerful teasing grin, red and black flannel shirt open over a dark t-shirt, dark jeans, plain gold wedding ring on his right ring finger
- define GOVERNESS: an ageless strict assistant, pale smooth ageless face, pale grey-blue eyes, polite thin closed-lip smile that does not reach the eyes, perfect posture, desaturated dark slate blue-grey hair in a tight low bun, normal human ears, no animal ears, no tail, plain dove-grey floor-length Victorian dress with a high buttoned collar, grey gloves, no colour at all
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the input image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible
- define IRINA: Irina, a 31-year-old woman, exactly the woman of the Irina reference images (docs/characters/irina): dark chestnut-brown hair with the LEFT temple cleanly shaved (a very short buzzed undercut on her left side, the scalp visible, a crisp edge), the rest of the hair swept over to her right side and braided into one long loose braid hanging over her right shoulder down to her chest, no grey hair, no glasses, a small stud earring, brown eyes, straight nose and brows, light shadows under the eyes, a calm wry half-smile
- define IRINA_WORK: burnt-orange work coveralls with the sleeves rolled up over a light t-shirt, small paint specks, worn grey sneakers, no respirator anywhere on her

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
От канона его кровати (`ch5/door_light` = `docs/locations/mansion/bedroom_bed.webp`): та же двуспальная кровать с балдахином, бордовое покрывало, белые подушки; крупно, но рядом видна пустая вторая подушка — кровать широкая, он в масштабе (story/tests/BedScaleTest.cpp).
- gen: ref, 1216x832
- time: morning
- refs: ch5/door_light docs/characters/owner/papik-dream-face.png docs/characters/owner/papik-dream-full.png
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

### phone_his
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/bedroom.webp docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} Close-up of a man's left hand holding a modern black smartphone upright, the silver steel wristwatch on his LEFT wrist, a corner of a dark blanket and the dim warm lamplight of a bedroom behind, night. The big screen is completely blank, evenly lit dark grey, nothing on it. A very thin gold chain bracelet on the other wrist visible at the edge. {HANDS} No face. {IPHONE}
- screen: 0.41 0.15 0.15 0.50 -8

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
- refs: ch1/armchair docs/characters/owner/papik-dream-full.png docs/locations/mansion/living.webp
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

## 2.5 Пятница

### friday_door
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/hall_reverse.webp docs/characters/barsuk/barsuk-full.png docs/characters/varya/varya-full.png
- prompt: {STYLE} The same entrance hall as in the first image, seen towards the entrance: the dark green double front door stands open to the evening, checkerboard marble floor, the tall gilt mirror on the left. On the threshold stand a big man ({BARSUK}) holding a tall stack of three pizza boxes, and beside him a woman ({VARYA}) holding a bottle of wine, both smiling, lit by the hall candles and the lantern outside. They are exactly the man and woman of the second and third images. {HANDS}
- avoid: 0.30 0.20 0.40 0.70; 0.53 0.32 0.07 0.16; 0.41 0.36 0.065 0.14
- barsuk: 0.56 0.36
- varya: 0.445 0.41

### varya_asks
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/hall_reverse.webp docs/characters/varya/varya-face.png docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} Medium two-shot in the same entrance hall as in the first image. A woman ({VARYA}, exactly as in the second image) leans slightly toward a small catgirl ({KUNI}, {MAID}, exactly as in the third and fourth images) and asks her kindly, with a gentle open smile; Kuni looks up at her wide-eyed, surprised and a little shy, both blue cat ears pointing sharply forward. Warm hall candlelight. {HANDS}
- avoid: 0.20 0.15 0.60 0.55
- varya: 0.38 0.42
- kuni: 0.68 0.55

### palm
- gen: ref, 1216x832
- time: evening
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png docs/locations/mansion/living.webp
- prompt: {STYLE} Close-up of the girl ({KUNI}, {MAID}, exactly as in the first and second images) holding up her left open palm in front of her face and counting its fingers with the index finger of her right hand, eyes wide and serious, then a relieved little smile. The same living room, blurred behind, a laptop glow at the edge. Her hand has exactly five fingers, the other hand also five. {HANDS}
- avoid: 0.25 0.10 0.50 0.70; 0.47 0.25 0.22 0.32
- kuni: 0.58 0.42

### palm_screen
Куня смотрит на экран ноута Барсука, где кошкодевочка с шестью пальцами: вместо «Куня смотрит на экран.» (автор 2026-12-02).
- purpose: она видит картинку и пугается за себя: сейчас будет считать пальцы
- gen: edit friday_laptop
- time: evening
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change the camera only: a close-up of the catgirl's face (exactly as in the second and third images) leaning in toward the laptop screen, which is out of the frame at the bottom right, the cool pale screen glow on her face from below. Her hair stays very dark navy blue, almost black, with lighter sky-blue ends, exactly as in the third image, not lighter and not teal. Her blue eyes wide and fixed on the screen, pupils small, a tiny worried frown, a single small sweat drop at her temple, both blue cat ears pointing sharply forward, her lips slightly parted. The warm fireplace glow behind her, blurred, the bearded man only as a blurred red plaid shoulder at the right edge. {HANDS}
- shows: она смотрит на экран
- avoid: 0.30 0.10 0.45 0.75
- kuni: 0.50 0.40

### palm_exhale
Куня выдыхает: пальцев пять. Вместо подписи «Выдыхает.» (автор 2026-12-02).
- purpose: облегчение после счёта, видно без подписи
- gen: edit palm
- time: evening
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change the pose and the face only: the catgirl has finished counting and exhales with relief: her eyes closed in a happy relieved curve, shoulders dropped, her open left hand (exactly five fingers) now pressed flat to her chest over the bow, the other hand lowered. A small white manga sigh puff of breath drifts out of her slightly open mouth, with two tiny curved relief lines beside her head; her cat ears relaxed and tilted a little to the sides. Keep exactly as they are: her face, hair, maid outfit, choker with the golden bell, the room, the fireplace, the laptop edge on the left, the light, the camera and the framing. {HANDS}
- shows: выдох облегчения
- avoid: 0.40 0.10 0.35 0.55
- kuni: 0.55 0.40

### friday_laptop
Пятница, ДО игры в карты: колоды ещё нет (её находят в 2.6), поэтому никаких карт в кадре. Барсук вбивает запрос в ноут.
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/living.webp docs/characters/barsuk/barsuk-full.png docs/characters/kuni/kuni-maid.png docs/characters/varya/varya-full.png
- prompt: {STYLE} The same living room as in the first image, evening, fireplace glow. The big bearded man ({BARSUK}, second image) sits on the old-gold sofa grinning, a silver laptop open on his knees, typing with two fingers, the screen turned away from us (back of the lid toward the viewer). Beside him the small catgirl ({KUNI}, {MAID}, third image) leans in curiously to look at the screen, ears forward, and the woman with glasses ({VARYA}, fourth image) sits on the sofa arm laughing. Pizza boxes on the coffee table. There are NO playing cards anywhere in the frame, nothing in anyone's hands except the laptop. Everyone exactly as in their reference images. {HANDS}
- shows: ноутбук
- avoid: 0.10 0.20 0.80 0.55
- barsuk: 0.60 0.35
- kuni: 0.44 0.42
- varya: 0.77 0.38

### six_fingers
Картинка, которую Барсук генерит на ноуте («кошкодевочка горничная»): типичная нейронка, похожа на Куню, и на поднятой
левой ладони шесть пальцев (большой, четыре и лишний под мизинцем). Показана сама, во весь кадр и крупно ладонью: подпись
«Шесть пальцев.» стояла без картинки (автор 2026-12-02).
- gen: sdxl, 832x1216, seed 2973701638
- frozen: шестой палец дорисован инпейнтом SDXL (img2img, маска эллипсом 0,625–125,705 px под мизинцем, seed 904, denoise 0.95, latent noise; вариант B выбран автором 2026-12-02): txt2img шести пальцев не даёт, перегенерация вернёт пять
- time: none
- purpose: читатель сам видит шесть пальцев на картинке Барсука, а потом Куня считает свои
- shows: шесть пальцев на поднятой левой ладони
- prompt: 1girl solo anime catgirl maid, (cat ears), (shoulder-length dark_blue hair), (blue eyes), (maid outfit, white apron, maid headband), (age 25), (waving at viewer, open palm raised toward viewer:1.3), (six fingers on hand:1.6), (extra finger:1.5), (polydactyly:1.4), (bad hands:1.3), cute smile, simple pastel background, upper body
- negative: (five fingers:1.4), nsfw
- avoid: 0.34 0.14 0.32 0.26; 0.00 0.42 0.38 0.27

## 2.6 Правда или действие

### group_red
Первая версия общего кадра: в руках обычные карты с красной рубашкой (оба читателя ch2_bubbles, стр. 18–21). Исходник для `group`.
- time: evening
- gen: ref, 1216x832
- refs: docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png docs/characters/barsuk/barsuk-full.png docs/characters/varya/varya-full.png docs/characters/cat/cat.png
- prompt: {STYLE} The same living room as in the first image, evening, the fireplace on the left. Four of them sit on the rug in front of the fireplace around open pizza boxes and a few playing cards: the man from the second image ({HIM}, {SHIRT}), the girl from the third image ({KUNI}, {MAID}), the big bearded man ({BARSUK}, fourth image) and the woman with glasses ({VARYA}, fifth image). A Bengal cat ({CAT}) sits on the mantelpiece above like a judge. Warm, laughing, cosy. Everyone exactly as in their reference images. {HANDS}
- avoid: 0.10 0.20 0.80 0.55
- papik: 0.30 0.50
- kuni: 0.46 0.50
- barsuk: 0.66 0.45
- varya: 0.84 0.50


### group
Те же четверо, но карты из старинной колоды (`deck`): кремовые с золотом, а не красные. У него и у Куни по одной карте, а не веер: это «Правда или действие», а не покер. Пиццу в коробках не трогать: первая правка залила её золотым орнаментом (оба читателя ch2_run2, стр. 18).
- time: evening
- has: cat
- needs: deck
- gen: edit group_red
- refs: deck
- prompt: {EDIT_STYLE} Change ONLY the playing cards. The man in the black shirt now holds exactly ONE single card in his raised hand, and the catgirl in the maid dress holds exactly ONE single card in both hands; no fans of cards. Every card, in hands and lying on the rug, is from the antique deck of the second image: a thick cream card whose back has an ornate gold filigree ornament and a thin gold border. The few cards on the rug lie face down showing that gold back. No red card backs, no suits, no numbers anywhere. DO NOT touch the pizza boxes: they stay plain brown cardboard boxes with the same leftover pizza slices inside, no gold and no ornament on or in the boxes. Keep exactly as they are: all four people, faces, laughing expressions, clothes, poses, the Bengal cat on the mantelpiece, the rug, the fireplace, the room. {HANDS}
- shows: кремово-золотые карты, по одной в руке; пицца в коробках
- avoid: 0.10 0.20 0.80 0.55; 0.27 0.33 0.08 0.12; 0.45 0.39 0.06 0.09; 0.63 0.33 0.07 0.12; 0.80 0.39 0.08 0.13
- papik: 0.31 0.39
- kuni: 0.47 0.43
- barsuk: 0.67 0.39
- varya: 0.83 0.45

### group_quiet
«Кунь, ты чего притихла?» (`ch2/Dare`, DareVarya): на `group` она хохотала (оба читателя ch2_bubbles, стр. 20).
- time: evening
- has: cat
- needs: deck
- gen: edit group
- prompt: {EDIT_STYLE} Change only the catgirl in the maid dress: she is no longer laughing. She has gone quiet and still: mouth closed, eyes open and lowered to the single card in her hands, a small flat hurt face, her blue cat ears slightly lowered. She does not look at the others. Also: one single cream-and-gold card lies clearly half over the near edge of the open pizza box in front of her, tilted, about to slide off onto the rug; make this card large enough to notice. Keep exactly as they are: the three other people still laughing, their faces, clothes and poses, the cream-and-gold antique cards, the Bengal cat on the mantelpiece, the brown cardboard pizza boxes with pizza slices, the rug, the fireplace and the room. {HANDS}
- shows: Куня не смеётся; карта съезжает с коробки
- avoid: 0.10 0.20 0.80 0.55
- papik: 0.30 0.50
- kuni: 0.46 0.50
- barsuk: 0.66 0.45
- varya: 0.84 0.50

### group_grenade
«Барсук смотрит на карту в руке как на гранату» (`ch2/Dare`, раунд «правда»): на `group` у него в руке нет карты, бокс говорил о том, чего нет в кадре (w27 b, стр. 35).
- time: evening
- has: cat
- needs: deck
- gen: edit group
- prompt: {EDIT_STYLE} Change only the big bearded man in the red flannel shirt: his open right hand, held out in front of him, now holds exactly ONE single cream-and-gold card from the same antique deck, held up at chest height, large enough to notice, its gold filigree back towards the viewer. He is still grinning, but his eyes are on that card, eyebrows raised, leaning slightly back from it, holding it at arm's length between two fingers as if it were a live grenade. Keep exactly as they are: the three other people still laughing, their faces, clothes, poses and cards, the cards on the rug, the Bengal cat on the mantelpiece, the brown cardboard pizza boxes with pizza slices, the rug, the fireplace, the room and the camera angle. {HANDS}
- shows: карта в руке Барсука
- avoid: 0.10 0.20 0.80 0.55; 0.27 0.33 0.08 0.12; 0.45 0.39 0.06 0.09; 0.63 0.30 0.07 0.13; 0.80 0.39 0.08 0.13
- papik: 0.31 0.39
- kuni: 0.47 0.43
- barsuk: 0.67 0.36
- varya: 0.83 0.45

### group_silent_both_knees
Основа `group_silent`: Куня стояла на обоих коленях, а не на одном («выйдешь за меня?», reader review).
- gen: edit group
- refs: kneel_ring
- prompt: {EDIT_STYLE} Change the mood and the poses: nobody is laughing any more, all mouths closed or slightly open in shock, eyes wide, everyone frozen and staring at the girl. The girl (blue cat ears, maid dress) is now clearly KNEELING ON ONE KNEE on the rug, her body turned to the man in the black shirt sitting next to her, the other knee raised, holding a small gold ring up to him with both hands exactly like the girl in the second image (the pose reference); the man in the black shirt stays sitting cross-legged and stares at her stunned. The big bearded man has stopped mid-bite with his empty hand open in the air: exactly ONE single slice of pizza is falling from his hand, caught in mid-air a little below his hand, turned UPSIDE DOWN: the viewer sees only its plain bare pale bread underside, with NO pepperoni and NO toppings visible on the visible face, while strings of stretchy melted cheese hang down from it toward the floor. He holds no other pizza in his hands, no second slice anywhere near him; the only other pizza is inside the closed flat boxes on the rug. The woman with glasses covers her mouth with her hand. Keep exactly as they are: the faces, hair, clothes, the Bengal cat on the mantelpiece, the fireplace, the rug, the pizza boxes, the room and the camera angle. {HANDS}

### group_silent
Те же четверо на ковре, но все замерли (раунд 3, «Все замолкают», `ch2/Dare`): Куня встала на ОДНО колено, у Барсука падает кусок пиццы. Никто не смеётся. На `group_silent_both_knees` она стояла на обоих коленях (reader review).
- time: evening
- has: cat
- needs: kneel_on_knee
- gen: edit group_silent_both_knees
- refs: kneel_on_knee
- prompt: {EDIT_STYLE} Change only the legs of the catgirl maid: she no longer kneels on both knees, she is in the classic marriage-proposal pose, kneeling on ONE knee exactly like the girl in the second image: one knee down on the rug, the other leg bent at ninety degrees with that foot (black mary jane shoe) planted flat on the rug in front of her and that knee pointing up, thigh horizontal, hips raised off her heels, both legs in opaque black stockings, her skirt and apron falling over the raised knee. Keep everything else exactly as it is: her face, blue hair, cat ears, tail, her hands holding up the small gold ring, her torso and her maid dress with short puffed black sleeves ending at the upper arm with a small white frill and bare forearms; the man in the black shirt sitting cross-legged, the bearded man with the falling slice of pizza, the woman with glasses covering her mouth, the Bengal cat on the mantelpiece, the fireplace, the rug, the pizza boxes, the room, the evening light, the camera and the framing. Do NOT zoom in and do NOT move the camera: all four people stay at exactly the same places and sizes as in the input, the woman with glasses fully in the frame at the right with her hand over her mouth, the bearded man fully in the frame, nothing new on the rug. {HANDS} No text, no letters, no speech bubbles.
- shows: она на одном колене с кольцом
- avoid: 0.10 0.20 0.80 0.55
- papik: 0.30 0.50
- kuni: 0.46 0.50
- barsuk: 0.66 0.45
- varya: 0.84 0.50

### group_nocat
Те же четверо на ковре, но кот уже ушёл с полки («Кот уходит», `ch2/Dare`): на каминной полке пусто.
- gen: edit group
- time: evening
- prompt: {EDIT_STYLE} Remove the Bengal cat from the mantelpiece completely: the mantelpiece above the fireplace is now empty, just the candle and the wall behind it where the cat sat. Keep exactly as they are: the four people, their faces, clothes, poses, the cream-and-gold cards, the pizza boxes, the rug and the fireplace.
- needs: deck
- avoid: 0.10 0.20 0.80 0.55
- papik: 0.30 0.50
- kuni: 0.46 0.50
- barsuk: 0.66 0.45
- varya: 0.84 0.50

### deck
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/living.webp
- prompt: {STYLE} Still life: a pulled-out drawer of a dark mahogany chest of drawers in the living room (candle glow, the edge of the old-gold sofa behind), in it lies an antique deck of cards, thick cream card edges with gilded edges and a thin gold border on the back; a few cards fan out. The backs and faces carry no text and no letters at all, only ornament. No hands, no people.
- avoid: 0.20 0.20 0.60 0.60

### kiss_head
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: {STYLE} Medium shot in the same living room as in the first image, fireplace glow. The girl from the third image ({KUNI}, {MAID}) sits on the rug, seen from the front, frozen, eyes wide and unfocused, blue ears pushed forward; the man from the second image ({HIM}, {SHIRT}), sitting on the sofa behind her, leans down and presses his lips to the top of her head between her ears, his eyes closed. Chaste, tender. {HANDS}
- avoid: 0.25 0.15 0.50 0.65; 0.45 0.38 0.11 0.16; 0.47 0.11 0.11 0.16
- kuni: 0.51 0.46
- papik: 0.53 0.19

### kneel_ring
Крупный план предложения. Основа — предыдущая панель `group`: та же комната, тот же ковёр, все сидят на полу на тех же местах; меняется только Куня (встала на колено).
- time: evening
- has: cat
- gen: ref, 1216x832
- refs: data/img/ch2/group.webp docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} A closer medium shot of the SAME scene as the first image (same living room, same fireplace, same rug, same pizza boxes and cards on the rug, same lighting, evening, the door in the wall is the same solid white panelled door with no glass and no daylight behind it), camera lower and a bit closer, on the left half of the group, the whole mantelpiece still in the frame with the spotted Bengal cat sitting on it exactly as in the first image. The man ({HIM}, {SHIRT}, exactly as in the first and third images) sits cross-legged ON THE RUG in front of the fireplace, exactly as in the first image, NOT on the sofa, no sofa in the frame, his whole body rests on the floor. The girl ({KUNI}, in her maid uniform exactly as in the second image: black maid dress with SHORT PUFFED black sleeves ending at the upper arm with a small white frill, forearms, wrists and hands bare, black bow, white frilled apron, white frilled headband, black stockings, black mary jane shoes) kneels on one knee on the rug right in front of him, turned squarely to him, her whole body facing him, her sleeves exactly as in the second image, holding up a small plain gold ring between two fingers toward him with a solemn, proud and completely sincere face, her tail up; he stares at her stunned, frozen, mouth slightly open. Nobody else is closer than the edge of the frame: the big bearded man in the red flannel shirt and the woman with glasses sit where they were, only partly visible at the right edge. A pizza box and cards on the rug in the foreground. There is only ONE ring, in her hand; no other hands or rings anywhere, nothing in the foreground except the rug, the cards and the pizza box. {HANDS}
- avoid: 0.14 0.14 0.74 0.62
- kuni: 0.63 0.40
- papik: 0.35 0.43

## 2.7 После

### kneel_on_knee
«Потом встаёт на одно колено. Перед ним.» (`ch2/Dare`): на `kneel_ring` она сидела на пятках, а не на колене (reader review full-w5-B, стр. 21).
- gen: edit kneel_ring
- time: evening
- has: cat
- prompt: {EDIT_STYLE} Change only the girl's pose, she is no longer sitting on her heels: she rises into the classic marriage-proposal pose, kneeling on ONE knee: her left knee down on the rug, her right leg bent at ninety degrees with the right foot (black mary jane shoe) planted flat on the rug in front of her and the right knee pointing up, thigh horizontal, hips raised off her heels, both legs in opaque black stockings exactly as in the input (no bare legs), her back straight, torso upright and turned squarely to him, still holding up the small gold ring between two fingers toward him with the same solemn sincere face. Keep exactly the same: the man sitting cross-legged on the rug stunned, the cat on the mantelpiece, the other two at the right edge, the room, the evening light, her maid dress with short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, the camera and composition. {HANDS} No text, no letters, no speech bubbles.
- shows: она на одном колене с кольцом
- avoid: 0.14 0.14 0.74 0.62
- kuni: 0.64 0.30
- papik: 0.35 0.43

### dishes_tail_clean
Основа `dishes_tail` (кот там вышел не бенгалом, правится через `edit`).
- gen: ref, 1216x832
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} The same kitchen as in the first image, late evening, only warm lamp and candle light. At the white ceramic sink under the north window stands the girl ({KUNI}, {MAID}, exactly as in the second image) washing a plate; beside her the man ({HIM}, {SHIRT}, third image) dries a glass with a dish towel. Her long blue tail curls lazily and its tip touches his leg. Pizza boxes stacked on the oak island, a sleeping cat curled up in an open pizza box. Quiet, tired, cosy. {HANDS}
- avoid: 0.25 0.12 0.50 0.50
- kuni: 0.38 0.35
- papik: 0.62 0.32

### dishes_tail
- gen: edit dishes_tail_clean
- time: evening
- refs: docs/characters/cat/cat.png
- prompt: {EDIT_STYLE} Redraw ONLY the sleeping cat curled up in the open pizza box: it must be a Bengal cat exactly like the cat in the second image: golden fur with dark leopard-like rosettes and marbled spots, short sleek coat, an ordinary real cat, asleep with closed eyes. Keep exactly as they are: the girl, the man, their faces, clothes, poses, her tail, the kitchen, the pizza boxes, the lighting and the camera.
- avoid: 0.15 0.38 0.17 0.60; 0.28 0.32 0.15 0.62; 0.20 0.41 0.06 0.10; 0.31 0.33 0.06 0.10
- kuni: 0.23 0.46
- papik: 0.34 0.39
- has: cat

### dishes_tail_close
Крупный план к реплике «Её хвост касается его ноги»: та же кухня и те же герои, что в `dishes_tail`, камера низко у пола.
- gen: ref, 1216x832
- time: evening
- refs: data/img/ch2/dishes_tail.webp docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} Close low-angle shot in the SAME kitchen as the first image, same warm lamp light, the oak island and the white sink in the soft blurred background. Only the lower legs are in frame: his legs from the knee down (the man {HIM}, black trousers, dark socks, exactly as in the first image) and next to him her legs in black stockings and black mary jane shoes (the girl {KUNI}, maid dress hem and white apron hem visible at the top edge, short puffed sleeves are not in frame). Her long blue cat tail curls across the floor and its fluffy tip gently wraps around and touches his calf, the main subject of the picture, in the centre of the frame. Quiet, tender, cosy. No faces. {HANDS}
- avoid: 0.30 0.20 0.45 0.55


## Дозаказ после читательского прогона c2a (текст требовал кадра, которого не было)

### group_hug
Раунд «правда»: Барсук сгребает в охапку Папика и Варю (`ch2/Dare`). Ровно трое в кадре (в первой версии, правке `group`, вышел лишний тёмноволосый мужчина).
- time: evening
- has: cat
- needs: deck
- gen: ref, 1216x832
- refs: docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png docs/characters/varya/varya-full.png docs/characters/barsuk/barsuk-full.png
- prompt: {STYLE} The same living room as in the first image, evening, the fireplace glowing on the left. EXACTLY THREE people sit close together on the rug: the big bearded man from the fourth image ({BARSUK}) in the middle grabs both of the others into one big bear hug with his arms around their shoulders, laughing warmly; on his left the man from the second image ({HIM}, {SHIRT}) with a small embarrassed smile and rolling eyes; on his right the woman with glasses from the third image ({VARYA}) laughing, squeezed in. A few playing cards and a pizza box lie on the rug. Nobody else is in the picture, no fourth or fifth person. Everyone exactly as in their reference images. {HANDS}
- shows: Барсук обнимает двоих
- avoid: 0.15 0.15 0.70 0.60
- papik: 0.35 0.38
- barsuk: 0.52 0.33
- varya: 0.66 0.40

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

### kiss_close
Папик чмокает Варю в щёку, крупно, без Куни (`ch2/Dare`, DareVarya); раньше это был кроп `group` с пятым лишним человеком.
- time: evening
- has: cat
- needs: deck
- gen: ref, 1216x832
- refs: docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png docs/characters/varya/varya-full.png docs/characters/barsuk/barsuk-full.png
- prompt: {STYLE} The same living room as in the first image, evening, the fireplace glowing on the left. Three people sit on the rug close together, exactly three: the man from the second image ({HIM}, {SHIRT}) leans in with closed eyes and gives the woman with glasses from the third image ({VARYA}) a quick innocent peck on her cheek, his lips clearly touching her cheek; she laughs with her eyes closed, her cheeks pink. Behind them the big bearded man from the fourth image ({BARSUK}) grins and raises both hands in mock outrage. Nobody else is in the picture. Everyone exactly as in their reference images. {HANDS}
- shows: поцелуй в щёку
- avoid: 0.15 0.15 0.70 0.60
- papik: 0.52 0.38
- varya: 0.62 0.43
- barsuk: 0.69 0.18

### friday_door_in_far
Основа `friday_door_in`: Барсук стоял в дверях с пиццей, далеко от него, хлопка по плечу не было (reader review).
- gen: edit friday_door
- time: evening
- refs: docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Add two people in the foreground on the left, seen from inside the hall with their backs mostly to us: the man from the first reference ({HIM}, {SHIRT}) stands in the doorway facing the guests, seen from behind and slightly from the side, and half hidden behind his shoulder the catgirl from the other references ({KUNI}, short puffed black sleeves with a small white frill, bare forearms, white apron, maid headband) peeks out with her blue cat ears up and one big blue eye, shy and curious. The big bearded man with the pizza boxes and the woman with glasses stay exactly as in the input, looking at them. Exactly four people in the picture.

### friday_door_in
Пятница, вид изнутри: Папик у двери спиной к нам, за ним выглядывает Куни (`ch2/Friday`: «Барсук видит Куню за его спиной»),
и Барсук шагнул к нему и хлопает по плечу («ХЛОП!», «Хлоп по плечу. Больно, по-дружески.»): на `friday_door_in_far` он
стоял в дверях с пиццей, далеко от него, хлопка не было (reader review).
- gen: edit friday_door_in_far
- time: evening
- prompt: {EDIT_STYLE} Change only the big bearded man in the red-and-black plaid flannel shirt: he has stepped forward from the doorway into the hall and now stands close in front of the man in the black shirt, about one arm's length from him, a little to the right of him, facing him and the viewer, with the same cheerful teasing grin. With his left arm he holds the same stack of flat cardboard pizza boxes against his side; his right arm is stretched out and his big open right hand lands with a hearty friendly slap on the right shoulder of the man in the black shirt, the palm flat on the top of that shoulder. Keep everything else exactly as it is: the man in the black shirt seen from behind, his hair, his clothes, his watch and bracelet; the catgirl half hidden behind him with her face, blue hair, ears, maid outfit and tail; the woman with glasses who stays in the open doorway; the open green double door, the hall, the mirror, the grandfather clock, the candles, the evening light, the camera and the framing. Exactly four people in the picture. {HANDS} No text, no letters, no sound effects, no speech bubbles.
- shows: Куни выглядывает из-за спины Папика; Барсук рядом хлопает его по плечу, пицца в другой руке
- avoid: 0.30 0.20 0.40 0.70
- papik: 0.21 0.20
- kuni: 0.36 0.45
- varya: 0.44 0.40
- barsuk: 0.56 0.36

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
- frozen: выровнен по `ear_scratch` и вклеен в него только по голове и руке (`tools/art/merge_frame.py data/img/ch2/ear_scratch.webp data/img/ch2/ear_scratch_lean.webp 0.46 0.34 0.22 0.32`): иначе комната дрожит при смене кадров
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
- frozen: выровнен по `ear_scratch` и вклеен в него только по голове и руке (`tools/art/merge_frame.py data/img/ch2/ear_scratch.webp data/img/ch2/ear_scratch_bliss.webp 0.46 0.34 0.22 0.32`): иначе комната дрожит при смене кадров
- gen: edit ear_scratch
- time: evening
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} One change only, on the girl's face and head: his fingers are scratching behind her cat ear and she melts — her eyes are fully closed in happy curved lines, a soft pink blush on her cheeks, a small content cat smile, her head pressed up into his hand, the scratched cat ear flattened against his fingers. No hearts, no effects. Keep exactly as they are: her dark navy-blue hair with light-blue tips (the same colours as in the first image, not lighter, not teal), her pose with the cheek on his knee, her maid dress with short puffed black sleeves ending at the upper arm with a small white frill and bare forearms, him, his hand at her ear, the sofa, the laptop, the fireplace, the light, the camera and the framing. {HANDS}
- shows: глаза закрыты дугами, румянец
- avoid: 0.42 0.38 0.22 0.30; 0.62 0.05 0.16 0.25
- papik: 0.70 0.16
- kuni: 0.54 0.58

## Дозаказ после читательского прогона full-w1-B

### proposal_face
Немой кадр его лица после «выйдешь за меня?» (`ch2/Dare`, proposal): оба читателя не увидели его реакцию и не поняли, кто она ему. Без слов: ошарашен и тронут, она ему дорога.
- gen: ref, 1216x832
- time: evening
- refs: kneel_ring docs/characters/owner/papik-dream-face.png
- prompt: {STYLE} Close-up of the face of the man from the first image ({HIM}, black shirt, thin gold chain), the same evening living room with the fireplace glowing behind him on the left, the same warm firelight on his face. He looks slightly down and to the right at someone kneeling before him (out of frame). He has just been asked «will you marry me?» and cannot say a word: eyes wide, brows lifted, lips parted, a faint flush on his cheeks and ears, NO tears, dry eyes; under the shock there is a helpless, tender softness in his eyes, as if someone very dear just said something that hit him right in the heart, the beginning of a small disbelieving smile at one corner of the mouth. Silent, still. Head and shoulders only, his hands out of the frame. Exactly the face of the second image.
- shows: он ошарашен и тронут, молчит
- avoid: 0.33 0.10 0.36 0.45
- papik: 0.55 0.38

### proposal_face_shock
«выйдешь за меня?» → his silent «…» (`ch2/Dare`): both readers of full-w8-B (pp. 22–23) saw no reaction from him at all; the beat is drawn, not said.
- gen: edit proposal_face
- time: evening
- prompt: {EDIT_STYLE} Add manga shock effects around his head: a burst of thin hand-inked radial focus lines converging on his face from the edges of the image (over the background only, never over his face), one large hand-inked teardrop sweat drop with a white highlight on his temple, and short hand-inked blush hatching strokes on both cheeks. Keep his face, wide eyes, parted lips, hair, the black shirt, the gold chain, the fireplace and the warm firelight exactly. No text, no letters.
- purpose: немой удар после предложения: он не может ответить
- shows: линии концентрации, капля пота, румянец
- avoid: 0.33 0.10 0.36 0.45
- papik: 0.55 0.38

### list_show
«девять из тринадцати~»: still upside down on the sofa, she turns his phone round to show him the list (repeated_frame_debt: ch2/phone_kuni on three List pages, 2026-11-14).
- gen: edit list_upside
- refs: list_upside docs/characters/kuni/kuni-face.png
- time: evening
- prompt: {EDIT_STYLE} New camera: closer, a medium close-up of the same girl lying upside down on the old-gold velvet sofa, her upside-down face in the lower half of the image with a proud cheeky grin and the small fang, her long hair and ears hanging down. Her pose is exactly the one from the input image (also attached as the reference): one whole continuous body lying on the sofa, her back on the seat, her head hanging over the front edge of the seat, her legs in black stockings resting up on the sofa back right behind her own skirt, the torso, skirt and legs connected in one line, the whole figure fits on the sofa; the black choker with the small golden bell on her neck. With both small bare hands (bare forearms, short puffy black sleeves with a white frill at the shoulders) she holds the black smartphone up at arm's length, UPRIGHT in portrait orientation (a tall vertical phone, not sideways), and turns its screen toward the camera, straight on, large in the upper middle of the image, about half the image tall: the screen is a completely blank evenly lit pale-grey screen with nothing on it. The same warm evening living room with the fireplace glow behind. {HANDS} No text, no letters. {IPHONE}
- kuni: 0.5 0.72
- screen: 0.44 0.093 0.135 0.41

### card_kuni
«Куня тянет «Действие»»: her hand draws a card from the old deck (repeated_frame_debt: ch2/deck on three Dare pages, 2026-11-14).
- gen: edit deck
- refs: docs/characters/kuni/kuni-maid.png
- has: deck
- time: evening
- prompt: {EDIT_STYLE} New camera: a close-up insert. A small bare girl's hand with a bare forearm (the white frill of a short puffy black sleeve just visible at the top edge) pulls one card out of the same antique deck lying on the rug by the fireplace, holding it up between two fingers, the card back toward us: thick cream card with gilded edges and a thin gold border, only ornament. The other cards fanned out below on the rug, pizza boxes blurred at the edge, warm fireplace and candle glow. {HANDS} No text, no letters, no writing on the cards.

### card_his_base
«пас… Он тянет. Держит карту в руке»: his hand with the card (repeated_frame_debt: ch2/deck, 2026-11-14).
- gen: edit deck
- refs: docs/characters/owner/papik-dream-full.png
- has: deck
- time: evening
- prompt: {EDIT_STYLE} New camera: a close-up insert. A man's hand ({HIM}: only his forearm and hand are seen, the black shirt sleeve rolled to the elbow, the silver steel wristwatch on that LEFT wrist) holds ONE single thin playing card (not the deck, not a stack: one thin card) from the same antique deck face down, a cream card with gilded edges and a thin gold border, only ornament, his thumb hesitating on its edge as if he does not want to turn it. The rest of the deck lies fanned on the rug below, warm fireplace and candle glow, blurred pizza boxes. {HANDS} No text, no letters, no writing on the cards.

### card_his
The same, his legs back: on the base he stood cut off at the belt, nothing below it (author 2026-11-24, Dare.cpp «Его очередь»).
- gen: edit card_his_base
- refs: docs/characters/owner/papik-dream-full.png
- has: deck
- time: evening
- prompt: {EDIT_STYLE} Fix the man's body: below his belt his legs are missing. Draw his legs in the same black trousers continuing down from his waist, standing on the patterned rug in front of the chest of drawers, his knees and shins visible down to the bottom edge of the image, slightly apart, a natural standing pose matching his torso. Keep exactly the same: his torso, arms, hands, the card in his hand, the wristwatch, the bracelet, the chest of drawers, the candle, the sofa, the fireplace, the fanned deck on the rug and the camera. {HANDS} No text, no letters, no writing on the cards.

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
- frozen: выровнен по `list_offer` и вклеен в него только по ней, телефону и его руке (`tools/art/merge_frame.py data/img/ch2/list_offer.webp data/img/ch2/list_offer_hug.webp 0.3 0.1 0.68 0.9`): иначе комната дрожит при смене кадров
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
Прежняя `list_papik_stunned` (файл в `art/base/ch2/`): телефон не по канону (две камеры вертикально (X/XS)); база правки телефона (автор, 2026-11-22).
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

## Крупные планы (story/tests/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### cs_lime_close
Крупный план `cs_lime` для 01_meeting/04_dare/Friday.cpp:76: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup cs_lime 0.5675 0.4660 0.4325 0.5057
- time: night
- avoid: 0.000 0.000 0.191 0.463
- prompt: the same as the first image.

### ear_scratch_close
Крупный план `ear_scratch` для 01_meeting/03_list/Meow.cpp:34: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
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

### group_close
Крупный план `group` для 01_meeting/04_dare/Dare.cpp:64: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup group 0.7412 0.1933 0.1976 0.5133
- time: evening
- has: cat
- avoid: 0.00 0.01 0.80 0.99; 0.24 0.32 0.30 0.25
- varya: 0.38 0.45
- prompt: the same as the first image.

### list_upside_close
Крупный план `list_upside` для 01_meeting/03_list/List.cpp:76: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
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
### friday_chart
Пятница (2.5), после «Папик в углу»: крупно его ноут в кресле у камина. Не CS, а биржа: красные свечи. Отсюда подкол Барсука через комнату. Одна рука в кадре, правая с браслетом; стакан на подлокотнике: две правые руки (автор 2026-12-02).
- purpose: посев: Барсук знает про его щиткоины и подкалывает
- gen: edit cs_corner
- time: evening
- prompt: Change the camera only: a close-up of the silver laptop on the man's knees from over his right shoulder, the laptop screen turned toward us and filling most of the frame: a dark trading app with a simple candlestick chart, mostly thin RED candles going down with two small green ones, a thin line under them, only shapes on a dark background: no digits, no letters, no logos. Only ONE of his hands is in the frame: his RIGHT hand with the thin bracelet on the wrist (no watch on this hand) and the index finger on the touchpad. His left hand is out of the frame. The short glass of clear drink with the lime wedge stands by itself on the wide leather armrest at the right edge of the frame, nobody holds it. Warm orange fireplace glow on his black shirt sleeve, the cold blue light of the screen. Keep the same man, clothes, glass and style. {HANDS} No text, no letters, no numbers anywhere, no speech bubbles, no watermark, no panel borders.
- shows: ноутбук; график; стакан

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

### barsuk_jab
Пятница (2.5), после ноута с котировками: Барсук на диване с Варей через комнату, видит его экран и подкалывает (автор 2026-12-01: было непонятно, кто говорит).
- purpose: кто говорит «опять свои щиткоины гоняешь?»
- gen: ref, 1216x832
- time: evening
- refs: friday_laptop docs/characters/barsuk/barsuk-full.png docs/characters/varya/varya-full.png
- prompt: {STYLE} The same living room and the same old-gold sofa as in the first image, evening fireplace glow, pizza boxes on the coffee table. The big bearded man ({BARSUK}, second image) sits on the sofa with his arm around the woman with glasses ({VARYA}, third image) who leans on his shoulder with a slice of pizza in her hand. He has turned his head toward the right edge of the frame, toward someone across the room, and calls over with a wide mocking grin, eyebrows raised, one hand raised pointing lazily toward the right edge. Medium shot, both on the left half of the frame, the room and the fireplace on the right. Nobody else in the frame, no catgirl. {HANDS} No text, no letters, no numbers anywhere, no speech bubbles, no watermark, no panel borders.
- avoid: 0.10 0.15 0.45 0.70
- barsuk: 0.35 0.35

### cs_deadpan
Пятница (2.5): его ответ Барсуку, не отрываясь от графика.
- purpose: «не гоняю. держу.» на его лице
- gen: edit cs_corner
- time: night
- prompt: {EDIT_STYLE} Change the camera only: a close-up of the same man's face and shoulders in the same armchair, from the front a little from the left, his face in the left half of the frame: half-lidded deadpan eyes still on the laptop screen below the frame, the cold blue light of the screen on his face from below, one eyebrow slightly raised, a tiny unimpressed smirk. The warm fireplace glow behind him on the right, the dark curtains. Keep the same man ({HIM}, {SHIRT}), the same style. {HANDS} No text, no letters, no speech bubbles.
- avoid: 0.15 0.15 0.40 0.60
- papik: 0.33 0.35

