# Арт: 00_prologue

Картинки: `data/img/00_prologue/`, сцены: `story/src/story/00_prologue/`, список id: `story/src/story/00_prologue/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch1.md`, `prologue.md`.

Из `ch1.md`:

Первая глава сна. Задаёт тон особняка: **тёплые свечи и камин** против холодного синего монитора пролога. Холодного
синего в доме нет (`docs/locations/mansion/README.md`, «Свет»); снаружи — ливень, тёмная ночь и один тёплый фонарь на
воротах. Формат файла — `docs/art/README.md`. Картинки: `data/img/00_prologue/`, вспомогательные — `art/base/00_prologue/`.

Канон: Куни — `docs/characters/kuni/` (под дождём она без одежды: **целомудренная камера**, только силуэт, колени,
волосы, колокольчик; в рубашке — `kuni-shirt.png`; утром форма — `kuni-maid.png`), Папик грёзный —
`docs/characters/owner/papik-dream-*.png` (часы на ЛЕВОЙ, тонкий браслет на ПРАВОЙ, цепочка без кулона, чёрная
рубашка, рукава закатаны), кот — `docs/characters/cat/cat.png`. Места — `docs/locations/mansion/` (двор, холл,
столовая, гостиная, кухня). Глаза у Куни **голубые** (канон).

Папик после ограды без рубашки (отдал её) — до гостиной: на лестнице он голый по пояс и мокрый. Его рубашка осталась у Куни насовсем, поэтому он **без рубашки до самого утра** (лестница, камин, плед, диван); новую чёрную
рубашку он достаёт из шкафа утром, и только с неё он снова в `{SHIRT}`.

Из `prologue.md`:

Квартира ночью, цветной аниме-арт в холодном свете монитора. Сон (глава 1+) будет в тёплом свете свечей, на контрасте.
Формат файла — в `docs/art/README.md`. Картинки этого файла: `data/img/00_prologue/`, `art/base/00_prologue/`.

## Общее

- define HIM: 1boy solo, (age 24), slim wiry young man, (dark brown hair, undercut, shaved sides, long bangs swept to the right:1.2), brown eyes, (dark circles under eyes:1.3), tired, (white tank top:1.2), thin gold chain necklace, silver wristwatch on left wrist, gold bracelet on right wrist
- define STYLE: anime style, detailed background, dark room at night, (cold blue monitor light:1.2), cinematic lighting, soft shadows, masterpiece, best quality
- define BENGAL: (bengal cat:1.4), (leopard-like rosettes and marbled spots on golden fur:1.4), wild-looking short-haired cat, green eyes
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the input image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible
- define PRSTYLE: New panel for the same anime manga: same art style, colours and rendering as the reference images, clean anime art. No text, no letters, no interface anywhere.
- define PHIM: the same young man as in the reference images: 24 years old, slim, dark brown hair with an undercut and long bangs swept to the right, BROWN eyes, dark circles under the eyes, white tank top, thin gold chain, silver watch on the left wrist, thin gold bracelet on the right wrist
- define PNIKA: the same girl as in the first two images (22, messy shoulder-length dark ash-brown choppy bob with blunt bangs, grey-green eyes, sharp straight eyebrows, small silver ring in one ear, oversized faded dark-green hoodie, black over-ear headphones around her neck)
- define STYLE_CH1: New panel for the same anime manga. Use the attached images as references and keep exactly their soft painterly anime art style, line work and colour palette. This is a dream in an old 18th-century style manor: warm candlelight and firelight, deep warm brown shadows, no cold blue light indoors. No text, no letters, no logos, no speech bubbles, no frames.
- define HIM_CH1: a slim wiry man about 27, dark chestnut-brown hair with an undercut (shaved left side), longer top swept into a fringe over his right side of the forehead, brown eyes, calm thoughtful face, thin gold chain necklace without pendant, silver steel wristwatch on his LEFT wrist, very thin delicate gold chain bracelet on his RIGHT wrist
- define SHIRT: black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, black trousers

## 1.1 Столовая на 12 персон

### dining_clean
- gen: ref, 1216x832
- refs: docs/locations/mansion/dining.webp docs/characters/owner/papik-dream-full.png docs/characters/owner/papik-dream-face.png
- prompt: {STYLE_CH1} Exactly the same dining room as in the first image, from the same camera position at the south end of the table: the long white-grey marble table runs away from the camera, twelve mahogany chairs with dark green velvet, the three tall arched windows with rain on the glass on the LEFT wall with a candle on each sill, the crystal chandelier with candles above the table, the long mahogany sideboard with a gilded landscape painting on the far wall, the white double door on the right wall. Night, heavy rain outside, the room lit only by candles. At the FAR end of the table, in the end chair with his back to the sideboard, sits one man, small in the frame, alone: he is the man from the second and third images ({HIM_CH1}, {SHIRT}). He eats with a fork straight from a plastic food delivery container; a crumpled brown paper delivery bag lies on the marble next to it. Eleven empty chairs. He looks tiny and lonely in the big room.

### dining
Ноутбук на столе обязателен: в 1.6 «Ноутбук остался на столе в столовой» — читатель должен был его видеть. Лежит справа от него (со стороны зрителя), как на `eat`.
- gen: edit dining_clean
- prompt: {EDIT_STYLE} Add one thing only: on the marble table right next to the man at the far end, beside his food container, lies a closed thin dark-grey laptop, small in the frame because he is far away, clearly a laptop (a flat rectangular slab with a slightly lighter lid edge). Everything else stays exactly the same: the man, the room, the windows, the chairs, the chandelier, the paper bag, the container.
- avoid: 0.40 0.30 0.20 0.26
- papik: 0.50 0.37
- time: night

## Он и комната

### city
- gen: sdxl, 1216x832, seed 3471
- prompt: night city, view from a window of an apartment block, residential buildings, almost all windows dark, a few lit windows, empty street, street lamps, no people, deep blue night, anime style, detailed background, cinematic, masterpiece, best quality
- avoid: 0.40 0.22 0.22 0.50
- time: night

### window_lit_sdxl
Исходник `window_lit` (в `art/base/00_prologue/`): SDXL нарисовал его окно в синем свете монитора, а за ним в доме
напротив тёплое горящее окно. Под «Потом гаснет и оно. Остаётся одно. Его.» оба читателя w5a решили, что осталось окно
соседа (`prologue/Night`).
- gen: sdxl, 832x1216, seed 3472
- prompt: facade of a soviet apartment block at night, all windows dark except (one lit window with cold blue glow:1.3), view from outside, no people, deep night, anime style, detailed background, cinematic, masterpiece, best quality

### window_lit
Его окно — единственное светлое: в доме напротив всё погасло.
- gen: edit window_lit_sdxl
- prompt: {EDIT_STYLE} Turn off the one warm yellow lit window in the building across the street behind the glass: it becomes exactly as dark as all the other windows of that building, dark glass with only faint cold night reflections, no warm light anywhere in the building across. Keep exactly as they are: the big window frame in the foreground with its cold blue glow along the panes, the rain on the glass, the dark facade across, the composition and the colours.
- shows: в доме напротив все окна тёмные; светится только его окно (синий свет монитора на раме)
- avoid: 0.46 0.36 0.13 0.22
- time: night

### room_base
- gen: sdxl, 1216x832, seed 3473
- prompt: {HIM}, sitting at a computer desk, view from behind, shoulders, small messy room, big monitor glowing, cables, (golden bengal cat sleeping on top of the PC tower case on the desk:1.2), {STYLE}

### room_clean
- gen: edit room_base
- prompt: {EDIT_STYLE} Turn the sleeping orange cat into a Bengal cat: golden fur covered with dark leopard-like rosettes and marbled spots, short sleek coat. Keep its pose and place.

### room_clean2
- gen: edit room_clean
- prompt: {EDIT_STYLE} Remove the tall dark sci-fi panel with gold trim, gold rails and round speaker-like circles that stands on the left between the chair back and the young man. In its place there is just the dark wall of the room with a few cables, in the same cold blue night light. Keep the blue gaming chair, the young man, his pose, face, hair, gold chain, watch and bracelet, the cat, the monitors, the window with the city and the keyboard exactly as they are.

### room
- gen: edit room_clean2
- prompt: {EDIT_STYLE} 1) Remove the window with the night city and the TV tower between the two monitors: in its place there is just the dark wall of the room with a few cables, in the same cold blue night light. 2) The gold chain necklace has no pendant: remove the pendant, keep only a thin plain gold chain around his neck. 3) Swap the wristwatch and the bracelet between his wrists: the silver steel wristwatch goes onto the wrist where the gold bracelet is now, and the bracelet goes onto the wrist where the watch is now. 4) The bracelet is a very thin, delicate gold chain bracelet — a narrow fine chain, not a wide band or cuff. Keep the young man, his pose, face, hair, hands, tank top, the blue gaming chair, the cat, both monitors, the keyboard and the desk exactly as they are.
- avoid: 0.39 0.05 0.29 0.45; 0.54 0.62 0.28 0.19
- he: 0.52 0.40
- cat: 0.60 0.74
- time: night

### face_clean
- gen: sdxl, 1216x832, seed 3474
- prompt: {HIM}, close-up portrait, looking at a screen, face lit from below by a monitor, half-closed eyes, blank expression, {STYLE}

### face
- gen: edit face_clean
- refs: hands head_down
- prompt: Keep the exact same anime art style, colours, lighting on his face, camera angle and composition as the first image. Change only what is asked. 1) The watch on the wrist under his head: it is the same silver steel watch as on his left wrist in the second image, but his wrist is turned so the dial faces away from the viewer and is hidden; only the silver metal link bracelet of the watch is visible around the wrist. No dial, no gold on it. 2) Replace the bright blue screen behind him with a dark room at night, like in the third image: dark walls, cables, shadows, only a faint cold blue glow. The cold blue light now falls on him from the monitor in front of him, outside the frame. Keep his face, expression, eyes, hair, pose, white tank top and gold chain exactly as they are. No text.
- avoid: 0.50 0.15 0.35 0.45
- he: 0.67 0.40
- time: night

### hands
- gen: ref, 1216x832
- refs: room desk face
- prompt: New panel for the same anime manga. Use the attached images as references: same art style, colours, cold blue monitor lighting at night, the same dark desk and the same black keyboard, the same young man. Close-up of his two hands typing on the keyboard, seen from slightly above and behind, the keyboard lying flat on the desk parallel to the bottom edge of the frame, the monitor glowing out of focus in the background. Anatomically correct hands: exactly five fingers on each hand, relaxed natural typing pose, fingertips resting on the keys, slender smooth hands with no visible veins. Silver wristwatch on his left wrist, thin gold bracelet on his right wrist, white tank top straps not visible. A normal full-size keyboard with regular keys. No text, no logos, no letters on the keys or the screen.
- avoid: 0.10 0.40 0.40 0.60; 0.52 0.40 0.42 0.60
- time: night

### desk
- gen: sdxl, 1216x832, seed 5477
- prompt: still life, messy computer desk at night, (a white plate with cold untouched leftover food:1.3), a fork, next to a keyboard, (plain unbranded tin cans:1.2), cables, (no humans, no animals:1.3), {STYLE}
- avoid: 0.34 0.58 0.50 0.37
- time: night

### head_down_base
- gen: sdxl, 1216x832, seed 4482
- prompt: {HIM}, side view, (fell asleep at the computer desk:1.3), (head down, face down on the keyboard, forehead on the keyboard:1.4), eyes closed, arms limp on the desk, exhausted, monitor glowing, (golden bengal cat sitting on the desk next to his head looking at him:1.1), {STYLE}

### head_down_clean
- gen: edit head_down_base
- prompt: {EDIT_STYLE} Keep the sleeping young man exactly as he is. Add one Bengal cat on the desk at the top left, behind the keyboard, next to his head: golden fur covered with dark leopard-like rosettes and marbled spots, short sleek coat, awake, green eyes, sitting and looking down at him. The cat is drawn in the same anime style and lit by the same cold blue monitor light.

### head_down
- gen: edit head_down_clean
- refs: hands
- prompt: {EDIT_STYLE} In the first image: 1) Replace the keyboard with exactly the same keyboard as in the second image: the same model, colour, key shapes, key layout and number pad, a normal full-size keyboard lying flat on the desk in the same place, at the same angle and the same size as the keyboard it replaces, every key regular and evenly spaced. 2) Make his wristwatch exactly the same silver steel watch as on his left wrist in the second image: silver case and silver metal bracelet, white dial, no gold on the watch. Keep the sleeping young man, his pose, face, hair, gold chain, the cat, the mouse, the monitors and the room exactly as they are.
- avoid: 0.22 0.26 0.33 0.46; 0.26 0.04 0.13 0.20
- he: 0.48 0.60
- cat: 0.34 0.18

## Кот

### cat
- gen: edit 03_memory/04_edge/fans
- refs: cat_cut
- prompt: Keep the exact same anime art style, colours, lighting and the exact same computer as in the first image. Change only what is asked. The first image is the base: keep the black PC case, its glass side panel and every piece of hardware inside it exactly as they are — the motherboard, RAM, CPU cooler, graphics card, the fans and their positions, the cables, the power supply — do not redraw, move or resize anything inside the case. The dark area above the case is the same dark wall of the room: continue the wall naturally and seamlessly, extend the floor and wall to the sides so there are no visible borders or seams, add a few cables hanging on the wall. Add one cat sleeping curled up on the flat top of the PC case, eyes closed, warm from the computer, its tail hanging slightly over the front edge of the case. The cat is exactly the Bengal cat from the second image: golden fur with dark leopard-like rosettes and marbled spots, short sleek coat, the same face and ears. Light the cat with the same cold blue night light from the room, faint blue glow from the case on its fur. Only one cat. No people, no text, no logos, no frames or boxes around the cat.
- avoid: 0.25 0.15 0.52 0.20
- cat: 0.66 0.28
- time: night

Кот сидит на том же системнике, что и в `fans`. Перед правкой `fans` уменьшен до 72% и поставлен к нижнему краю
квадрата 1024×1024, сверху залит цветом стены (`#192131`): так над корпусом остаётся место для кота.
`generate.py` этот шаг не делает, поэтому картинку переделывай руками, а потом `--adopt 00_prologue/cat`.

### cat_tail
Пролог `Name`: «Кот залезает на монитор. Хвост свисает на экран» → «Хвост убери. Я не вижу.»
(рецензия w2a, п. 3: на `cat` кот лежит на системнике, хвоста на экране не было). Правка `room`: кот и монитор те же.
- gen: edit room
- refs: docs/characters/cat/cat.png
- prompt: {EDIT_STYLE} Move only the cat. The Bengal cat that slept curled on the desk is now lying stretched out along the flat top edge of the big right monitor, as cats do, its belly on the top of the monitor, front paws hanging over, looking down lazily with half-closed green eyes. Its long striped tail hangs straight down over the front of the glowing right monitor screen, right across the middle of the screen, covering part of it. The cat is exactly the cat from the second image: golden fur with dark leopard-like rosettes and marbled spots. The desk where the cat slept is now empty. Keep the young man, his pose, face, hair, hands, watch, bracelet, chain, tank top, the chair, both monitors, the keyboard and the desk exactly as they are. Only one cat.
- shows: кот на мониторе, хвост поперёк экрана
- has: cat
- time: night
- avoid: 0.39 0.05 0.29 0.45; 0.82 0.00 0.18 0.80
- he: 0.52 0.40
- cat: 0.90 0.08

### cat_cut_base
- gen: sdxl cutout, 832x1216, seed 4485
- prompt: (feral cat, real animal, quadruped:1.4), {BENGAL}, sitting on the floor, looking at viewer, full body, (no humans:1.3), (simple white background:1.4), no shadow, anime style, masterpiece

### cat_cut
- gen: edit cat_cut_base cutout
- time: none
- prompt: {EDIT_STYLE} Make the cat an unmistakable Bengal cat: golden fur covered with dark leopard-like rosettes and marbled spots, short sleek coat, green eyes. Remove the grey shadow on the floor under the cat completely: the background must be pure flat white (#FFFFFF) everywhere, including between the paws and around the tail, with no shadow, no floor, no gradient. Move the tail so it rises up behind the cat's body instead of wrapping around the front paws, so no white background is enclosed between the paws and the tail.
- avoid: 0.00 0.00 0.48 0.33
- cat: 0.20 0.26

## Экраны и телефон

Текста на картинках нет: экран рисуется пустым, текст поверх рисует движок (`screen()` в сценарии), чтобы игру
можно было перевести. `- screen: x y w h [угол]` — прямоугольник экрана в долях картинки; угол в градусах, по часовой.

### screen_code
- gen: sdxl, 1216x832, seed 3478
- prompt: close-up of a computer monitor, dark theme text editor, lines of code, blinking cursor, screen glow in a dark room, no humans, (blurry unreadable text:1.2), anime style, detailed, cinematic, masterpiece, best quality

### monitor_clean
- gen: edit screen_code
- prompt: {EDIT_STYLE} Clear the monitor completely: the screen is an empty, evenly lit dark navy surface with a soft glow, with no text, no characters, no windows, no icons, no cursor, no symbols at all. Keep the monitor frame, the keyboard, the mouse and the room exactly as they are.

### monitor
- gen: edit monitor_clean
- refs: hands
- prompt: {EDIT_STYLE} Replace the keyboard in the first image with exactly the same keyboard as in the second image: the same model, colour, key shapes, key layout, number pad and size, lying flat on the desk in the same place and at the same angle as the keyboard it replaces. Do not move, resize or change the monitor, its empty screen, the mouse or the room.
- screen: 0.166 0.134 0.707 0.569
- time: night
### phone
- gen: sdxl, 1024x1024, seed 4479
- prompt: close-up, (a single smartphone lying flat screen up on a dark desk:1.3), (only one phone:1.3), seen from above at an angle, the phone in the middle of the frame, big blank glowing screen, screen lit with notifications, vibrating, glow on the table, no humans, night, anime style, detailed, cinematic, masterpiece, best quality {IPHONE}

### phone_msgs
- gen: edit phone
- prompt: {EDIT_STYLE} The phone lies screen up. Its lock screen shows the time "03:12" and exactly three notification cards in Russian, readable: 1) "Мама" — "ну как, нашёл кого-нибудь?"; 2) "Барсук" — "в пятницу не смогу, мы с женой…"; 3) a dating app with a generic heart icon (no real brand) — "У вас новая симпатия! Посмотрите, кто это". No other text. {IPHONE}

### phone_lock_oldphone
Прежняя `phone_lock` (файл в `art/base/00_prologue/`): телефон не по канону (iPhone 7/8 Plus: толстые рамки, кнопка Home); база правки телефона (автор, 2026-11-22).
- gen: edit phone_msgs
- prompt: {EDIT_STYLE} Clear the phone's lock screen completely: remove the time, all notification cards, icons and any text. The screen shows only a plain, evenly lit dark blue wallpaper with a soft glow. Keep the phone, its angle, the cable, the desk and the monitor exactly as they are. {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### phone_lock
- gen: edit phone_lock_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone lying on the desk: redraw it as a modern iPhone 15 Pro ({IPHONE}). It shows its front: an all-screen front with thin even black bezels on all four sides, rounded corners, a small black Dynamic Island pill at the top centre of the screen; NO home button, NO speaker slot, NO thick bezels. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: the plain evenly lit dark blue screen with no text and no icons, the charging cable plugged into its bottom end, the desk, the monitor, the light and the framing. Exactly one such phone. No text, no letters.
- screen: 0.3495 0.293 0.165 0.35 -28
- time: night

### clock_base
- gen: sdxl, 1024x1024, seed 5102
- prompt: (small black digital alarm clock with glowing red digits:1.3) standing on a wooden computer desk, (edge of a mechanical keyboard and a monitor stand next to it:1.2), cold blue monitor light from the side, night, close-up, shallow depth of field, dark room, (no humans, no hands:1.3), anime style, detailed, cinematic, masterpiece, best quality
- negative: bed, bedsheets, blanket, pillow, (second clock, multiple clocks:1.4), bells

### clock
- gen: ref, 1216x832
- refs: desk room
- prompt: Same anime art style, colours and cold blue night lighting as the reference images, same desk, keyboard and monitor. Close-up of the desk at night: a plain, ordinary, cheap black digital alarm clock — a simple flat rectangular box, slightly wider than tall, standing upright on the desk on the right. No ears, no bells, no round body, no face, no eyes, not a robot, not cute, nothing character-like: just a boring rectangular plastic box with a display. The display shows "03:47" on ONE single horizontal line: four large glowing red seven-segment digits with a colon in the middle, read left to right as 0, 3, colon, 4, 7. No other text or icons anywhere. The edge of the mechanical keyboard on the left and the monitor stand behind, out of focus. A faint red reflection of the digits on the desk. No people, no hands, no cat.
- avoid: 0.44 0.34 0.44 0.40
- time: night

## Манпу, нарисованные поверх (вместо процедурных Fx, решение автора 2026-11-10: «как мангака»)

### face_vein
- gen: edit face
- prompt: {EDIT_STYLE} Add one manga anger mark (the classic hand-inked "cross-shaped vein pop" symbol: four curved, slightly irregular thick ink strokes forming a pulsing cross-like vein) in red-pink ink on his temple area at the upper right of his face, drawn organically like a mangaka's pen, slightly overlapping the hair and skin, with soft rough edges. Nothing else changes: keep his face, expression, hair, neck, chain and the background exactly.
- shows: жилка злости на виске
- avoid: 0.50 0.15 0.35 0.45
- he: 0.67 0.40
- time: night

### face_gloom
- gen: edit face
- prompt: {EDIT_STYLE} Add a manga "gloom" effect: hand-inked dark vertical hatching lines and dripping dark streaks hanging down from the top of the frame over his forehead and upper face, thick black-blue ink strokes of different lengths with rough hand-drawn edges, the classic depressed-aura lines of manga, partly translucent. Nothing else changes: keep his face, expression, hair, neck, chain and the background exactly.
- shows: тёмные штрихи уныния над лицом
- avoid: 0.50 0.15 0.35 0.45
- he: 0.67 0.40
- time: night

### face_smirk
- gen: edit face
- prompt: {EDIT_STYLE} Change only his facial expression: a wry half-smirk, one corner of the mouth raised, one eyebrow slightly lifted, eyes looking sideways at the screen with tired sarcasm. Same character, brown eyes. No text, no manga effects.
- shows: кривая усмешка
- avoid: 0.50 0.15 0.35 0.45
- he: 0.67 0.40
- time: night

### face_stare
- gen: edit face
- prompt: {EDIT_STYLE} Change only his facial expression: tense, wide-awake stare straight at the screen, eyes open wider, brows drawn together, lips slightly parted, held breath. Same character, brown eyes. No text, no manga effects.
- shows: напряжённый взгляд
- avoid: 0.50 0.15 0.35 0.45
- he: 0.67 0.40

### face_wistful
- gen: edit face
- prompt: {EDIT_STYLE} Change only his facial expression: quiet wistful sadness, eyes cast down and a little glassy, brows slightly raised in the middle, mouth soft and closed, lonely. Same character, brown eyes. No text, no manga effects.
- shows: тихая грусть
- avoid: 0.50 0.15 0.35 0.45
- he: 0.67 0.40
- time: night

### face_startle
- gen: edit face
- prompt: {EDIT_STYLE} Change only his facial expression: startled and a little scared, eyes wide with small pupils, brows raised, mouth slightly open, as if he just said something too honest. Same character, brown eyes. No text, no manga effects.
- shows: испуг
- avoid: 0.50 0.15 0.35 0.45
- he: 0.67 0.40

### face_sweat
- gen: edit face_startle
- prompt: {EDIT_STYLE} Add manga sweat drops: two or three hand-inked teardrop-shaped sweat drops (light blue-white with a dark ink outline, a small highlight) on his temple and forehead near the hair at the upper right of his face, and one on the jaw. Nothing else changes: keep his face, expression, hair, neck, chain and the background exactly. No text.
- shows: холодный пот
- avoid: 0.50 0.15 0.35 0.45
- he: 0.67 0.40
- time: night

### papik_laugh_sparkle
- gen: edit papik_laugh
- prompt: {EDIT_STYLE} Add manga laughter manpu: a few hand-inked small four-point sparkles and short radiating "shine" lines around his head and face, plus a light blush of two or three diagonal hatch lines on his cheeks, drawn like a mangaka's pen with slightly rough edges. Nothing else changes: keep his face, headphones, expression, hair, tank top, chain and the background exactly. No text.
- shows: искры смеха
- avoid: 0.38 0.05 0.44 0.65
- he: 0.60 0.32
- time: night

## Манпу и смаз движения (v5, второй раунд правок)

Варианты кадров с рукотворными манпу и смазом движения (по правилу «манпу рисует openrouter, не процедурный Fx»).

### hands_blur
- gen: edit hands
- prompt: {EDIT_STYLE} Fast typing motion: show the fingers as multiple translucent ghost exposures with strong horizontal motion blur on the fingertips and knuckles, a few thin hand-inked speed streak lines around the hands and over the keys, key caps slightly blurred where the fingers hit. The hands, watch, bracelet and keyboard stay recognisable. No text.
- shows: быстрый набор: смаз пальцев
- time: night

### face_sour
- gen: edit face
- prompt: {EDIT_STYLE} Change only his facial expression and add manga disgust marks: a sour grimace like biting a lemon, eyes squeezed half shut, nose wrinkled, mouth pulled down to one side, and three short vertical hand-inked disgust lines on his cheek. Same character, brown eyes. No text.
- shows: кислая гримаса
- avoid: 0.50 0.15 0.35 0.45
- he: 0.67 0.40
- time: night

### face_rage
- gen: edit face_stare
- prompt: {EDIT_STYLE} Change only the expression and add manga anger marks: teeth gritted, brows sharply lowered, a dark hatched shadow band across his eyes, and one hand-inked red-pink cross-shaped anger vein on his temple at the upper right. Same character, brown eyes. No text.
- shows: злость, жилка, тень на глазах
- avoid: 0.50 0.15 0.35 0.45
- he: 0.67 0.40
- time: night

### face_wistful_gloom
- gen: edit face_wistful
- prompt: {EDIT_STYLE} Add a manga gloom effect: thin hand-inked dark vertical hatching lines and a few short dripping dark strokes hanging from the top of the frame over his forehead and upper face. Keep his face, expression and the rest exactly. No text.
- shows: уныние штриховкой
- avoid: 0.50 0.15 0.35 0.45
- he: 0.67 0.40
- time: night

### wr_slam
- gen: edit wr_door
- time: none
- prompt: {EDIT_STYLE} Black and white manga ink. Hinged door slamming shut: the leaf was rotated around its hinge edge by us (perspective, three phases 20/45/70 degrees, ghosts at 42% and 30% opacity), the model only adds speed lines, dust and impact marks. No text, no letters. Do not regenerate: composed by hand from wr_door.
- frozen: собрано вручную (поворот створки вокруг петель в перспективе, выбран автором wrc_3)
- shows: хлопок двери: смаз и линии скорости
- purpose: «Да блядь!» и «БАМ»: дверь захлопнута так, что видно движение (смаз, линии скорости); читатель слышит удар

### ai2_door_slam
- gen: edit ai2_door
- time: none
- prompt: {EDIT_STYLE} Black and white manga ink. Hinged door slamming shut behind the girl: the leaf was rotated around its hinge edge by us (tools/art/hinged_door.py, comp_ai: three phases, ghosts 42%/30%, girl cut out and put in front), the model only adds speed lines, blown hair tips and hem, dust, impact marks. No text, no letters. Do not regenerate.
- frozen: собрано скриптом hinged_door.py + украшения модели (выбран автором aic_4)
- shows: она тянет руку, дверь захлопывается
- purpose: «Он вышел. Резко»: она тянет руку, дверь уже захлопывается; смаз и воздушная волна показывают скорость
- avoid: 0.30 0.10 0.40 0.80

### ai4_close_gloom
- gen: edit ai4_close
- time: none
- prompt: {EDIT_STYLE} Black and white manga ink only, keep her blue eyes and navy hair colour accents exactly. Add a manga gloom effect: thin hand-inked dark vertical hatching and a few dripping dark strokes hanging from the top of the frame over her forehead, and one ink-drawn sweat drop at her temple. Keep her face, pose, notebook and table exactly. No text.
- shows: уныние, капля
- avoid: 0.30 0.10 0.40 0.80

### face_smirk_sly
- gen: edit face_smirk
- prompt: {EDIT_STYLE} Add a manga "scheming" manpu: a hand-inked dark diagonal shadow band across his eyes and upper face (the classic ominous-grin shading) and a single small sweat-free glint on the smirk. Keep his face, smirk, hair, neck, chain and the background exactly. No text.
- shows: хитрая тень на глазах
- avoid: 0.50 0.15 0.35 0.45
- he: 0.67 0.40
- time: night

### face_stare_gloom
- gen: edit face_stare
- prompt: {EDIT_STYLE} Add a manga gloom effect: thin hand-inked dark vertical hatching lines and a few short dripping dark strokes hanging from the top of the frame over his forehead and upper face, with a pale hollow look around the eyes. Keep his face, expression and the rest exactly. No text.
- shows: пустой взгляд, штриховка
- avoid: 0.50 0.15 0.35 0.45
- he: 0.67 0.40
- time: night

### face_stare_gloom_day_sit
- gen: edit face_stare
- refs: tea_cold
- prompt: {EDIT_STYLE} Two changes. 1) The light: it is a dull grey overcast DAY now, not night. Flat cold-grey daylight falls on his face and shoulder from a window on the left, like the daylight in the second image; no blue monitor glow, no deep night shadows, the dark background becomes a dim grey room wall in daylight. 2) Add a manga gloom effect: thin hand-inked dark vertical hatching lines and a few short dripping dark strokes hanging from the top of the frame over his forehead and upper face. His eyes stay exactly as they are: brown irises, the same tired empty stare, his mouth closed and still, no fear, no gritted teeth. Keep his face, the pose, the hand under his cheek, the watch, the chain and the white tank top exactly. No text.
- time: day

### face_stare_gloom_day
Он лежит (соседний кадр `ceiling`: «Прилягу на минуту»), а не сидит, подперев голову (автор w22 a).
- gen: edit face_stare_gloom_day_sit
- refs: ceiling
- prompt: {EDIT_STYLE} Change his pose: he LIES in his bed on his side, not sitting. The side of his head and his cheek rest on a white rumpled pillow, his bent arm under the pillow; the dark rumpled blanket of the bed in the second image covers his shoulder. Keep EXACTLY his face, his brown eyes, the empty stare, his hair, the grey overcast daylight and the gloom hatching with the dripping strokes from the top of the frame. No text.
- purpose: «день между»: днём он лежит щекой на руке и думает, что она делает без него
- shows: пустой взгляд днём, штриховка
- avoid: 0.50 0.15 0.35 0.45
- he: 0.67 0.40
- time: day

### face_startle_flash
- gen: edit face_startle
- prompt: {EDIT_STYLE} Add a manga surprise effect: a burst of thin hand-inked radial speed lines behind his head and two short "shock" tick marks at the upper corners of his head. Keep his face, expression, hair, neck, chain and the background exactly. No text.
- shows: вспышка удивления
- avoid: 0.50 0.15 0.35 0.45
- he: 0.67 0.40
- time: night

### face_wistful_dots
- gen: edit face_wistful
- prompt: {EDIT_STYLE} Add a quiet manga "lost in thought" effect: three or four small hand-inked round dots drifting in a loose arc well above his head, in the empty dark background, and nothing else. His eyes stay completely dry: no tears, no wet shine, no highlights or drops on the cheeks or under the eyes, no glow or halo. Keep his face, expression, hair, neck, chain and the background exactly. No text.
- shows: задумчивость: точки над головой, глаза сухие
- avoid: 0.50 0.15 0.35 0.45
- he: 0.67 0.40
- time: night

### face_wistful_dry
Стр 31 (`prologue/Name`): нарисованные «o o o» у `face_wistful_dots` три прогона подряд читались как кружки мысли без
облака рядом с настоящими облаками (rr1–rr3). Те же точки убраны.
- gen: edit face_wistful_dots
- prompt: {EDIT_STYLE} Remove the three small round dots in the dark background above his head, painting over them with the same dark background so no trace is left. Nothing else changes: keep his face, dry eyes, expression, hair, hand, watch, neck, chain and the background exactly. No text.
- shows: задумчивость, глаза сухие
- avoid: 0.50 0.15 0.35 0.45
- he: 0.67 0.40
- time: night

### ai3_glitch
- gen: edit ai3_close
- time: none
- prompt: {EDIT_STYLE} Black and white manga ink only, keep her navy hair and blue eyes as the only colour. Show a reboot: her figure is cut into thin horizontal strips shifted sideways by different amounts, the lower half dissolving into white pixel static and scanlines, a faint ghost double exposure of her face, a few thin hand-inked shock lines. Her face stays recognisable and calm, eyes open. No text.
- shows: перезапуск: фигуру режет на полосы и растворяет в шуме
- ai: 0.50 0.34
- avoid: 0.30 0.10 0.40 0.80

### ai3_gloom
- gen: edit ai3
- time: none
- prompt: {EDIT_STYLE} Black and white manga ink only, keep her navy hair and blue eyes exactly as the only colour. Add a manga gloom effect: thin hand-inked dark vertical hatching and a few dripping dark strokes hanging from the top of the frame over her forehead and the wall behind her, and a small ink sweat drop at her temple. Keep her face, pose, table and chair exactly. No text.
- shows: одиночество, штриховка уныния
- ai: 0.50 0.34
- avoid: 0.36 0.25 0.30 0.50

### fans_blur
- gen: edit 03_memory/04_edge/fans
- time: night
- prompt: {EDIT_STYLE} Keep the composition (a PC case interior with case fans, heatsink and cables). Make the picture brighter and clearer: lift the exposure so details are readable, cold blue LED glow on the fan frames and PCB. Show the case fans spinning fast: strong radial rotational motion blur on the blades with translucent ghost blade copies and a few thin speed arcs. No text, no people.
- shows: вентиляторы раскручиваются, смаз, светлее

## IRL: день между итераций и Ника (v5)

Новые панели пролога v5 (сценарий — `docs/characters/kuni/README.md`, «Пролог: сценарий v5»). Сделаны `gen: ref` через gemini
по принятому арту (`desk`, `hands`, `room`, `face`), каноническому Папику (`owner/papik.png`) и Нике (`nika-face/full`,
`02_world/01_wedding/nika_call` как образец её комнаты). Разметка `avoid`/`he`/`nika` оценена на глаз, перемерь при сборке.

- time: night

### tea_cold
- gen: ref, 1216x832
- refs: desk hands
- prompt: {PRSTYLE} Close-up of the same messy computer desk as in the first image, but in flat grey overcast DAYLIGHT from a window on the left (not night, no blue monitor glow): a mug of tea that has gone completely cold, a dried tea bag string hanging over the rim, a pale skin on the surface, untouched, standing beside the keyboard (exactly the same keyboard as in the second image), at the edge of the frame the tip of a golden Bengal cat tail with dark rosettes. No people. Dull, quiet, lifeless afternoon.
- purpose: «день между»: показать время без разговоров, чай остыл, он ничего не делает
- shows: остывший чай; хвост кота
- avoid: 0.24 0.28 0.23 0.55; 0.85 0.45 0.15 0.45
- time: day
- has: cat

### ceiling
- gen: ref, 1216x832
- refs: docs/characters/owner/papik.png face docs/locations/apartment/apartment.webp
- prompt: {PRSTYLE} Day, flat grey overcast light. {PHIM} lies on his back on his unmade bed with dark rumpled blanket in the small flat, seen from a high angle from the side of the bed, looking up at a plain white ceiling with a blank empty stare, one hand on his chest, one hand hanging off the bed, a Bengal cat (golden fur with dark leopard rosettes) curled asleep by his feet. Same character design as the reference.
- purpose: «день между»: он лежит и смотрит в потолок
- shows: он на кровати лицом вверх; кот у ног
- avoid: 0.15 0.14 0.17 0.25; 0.72 0.68 0.22 0.25
- he: 0.23 0.28
- time: day
- has: cat

### call_him
- gen: ref, 1216x832
- refs: room docs/characters/owner/papik.png face
- prompt: {PRSTYLE} Night, cold blue light, the same small room and desk as in the first image. {PHIM} sits at the desk wearing black over-ear headphones, laughing out loud with his mouth open, eyes squeezed shut, head slightly tilted back, genuinely happy, his face lit from the front by the cold glow of an open laptop that stands on the desk with its screen turned away from the viewer (we see only the back of the laptop lid and the glow on his face). The Bengal cat sleeps on top of the PC tower in the background. Same design of the man and the room as the references.
- purpose: созвон с Никой: он впервые смеётся вслух
- shows: смех; наушники; ноутбук экраном от зрителя; кот на системнике
- avoid: 0.38 0.05 0.40 0.58; 0.72 0.15 0.28 0.28
- he: 0.49 0.35
- time: night
- has: cat

### nika_laugh
- gen: ref, 1216x832
- refs: docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png 02_world/01_wedding/nika_call
- prompt: {PRSTYLE} A video call frame seen straight on like a laptop webcam view: {PNIKA} bursts out laughing, head tilted back a little, one hand covering her mouth, eyes squeezed shut, in the same dorm room as the third image (cheap shelf with textbooks, small plant, cables, warm desk lamp, white mug with a chipped broken-off handle on the desk). No interface, no buttons.
- purpose: первое появление Ники в кадре: смеётся над его шуткой, ей легко
- shows: Ника смеётся; кружка с отбитой ручкой; полка с книгами
- avoid: 0.30 0.02 0.28 0.52; 0.35 0.18 0.21 0.36
- nika: 0.46 0.37
- time: night

### nika_yawn
- gen: ref, 1216x832
- refs: docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png 02_world/01_wedding/nika_call
- prompt: {PRSTYLE} A video call frame seen straight on like a laptop webcam view: {PNIKA} yawns widely with her mouth open, one fist rubbing her tired eye, late at night, only the warm desk lamp on, in the same dorm room as the third image (shelf with textbooks, small plant, chipped mug). Sleepy but content. No interface, no buttons.
- purpose: конец созвона: Ника зевает, поздно, ему не хочется заканчивать
- shows: Ника зевает; кулак у глаза
- avoid: 0.28 0.05 0.35 0.50
- nika: 0.44 0.30
- time: night

### nika_smug
- gen: edit nika_laugh
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} Change only her expression and her hand: she is no longer laughing, her eyes are open (grey-green, the same girl as in the second image), one sharp eyebrow raised, a cocky lopsided grin with one corner of the mouth up, chin a little forward, and the hand that covered her mouth now points one finger straight at the camera, daring: "bet?". Everything else stays exactly the same: her hair, the green hoodie, the headphones around her neck, the shelf, the desk lamp, the plant, the chipped mug, the night lamp light. No text, no letters.
- purpose: «СКАЖЕТ. На спор.»: Ника спорит с ним, дерзко, не льстит
- shows: Ника ухмыляется, бровь вверх, палец в камеру
- avoid: 0.30 0.02 0.28 0.52
- nika: 0.43 0.30
- time: night

### nika_wry
- gen: edit nika_laugh
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} Change only her expression and her hand: she is no longer laughing, her eyes are open and half-lidded (grey-green, the same girl as in the second image), a dry sceptical look, one eyebrow raised, lips pressed into a crooked unimpressed half-smile, and her hand now rests under her chin, her cheek propped on her fist. Everything else stays exactly the same: her hair, the green hoodie, the headphones around her neck, the shelf, the desk lamp, the plant, the chipped mug, the night lamp light. No text, no letters.
- purpose: «Научрук сказал, что диплом „любопытный“»: скепсис, ирония над собой
- shows: Ника скептически, щека на кулаке, бровь вверх
- avoid: 0.30 0.02 0.28 0.52
- nika: 0.43 0.30
- time: night

### nika_soft
- gen: edit nika_laugh
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} Change only her expression and her hands: she is no longer laughing, her eyes are open and look a little down and aside (grey-green, the same girl as in the second image), a soft tired smile with a hint of worry, eyebrows slightly raised in the middle, and both hands now hold the white mug with the chipped broken-off handle in front of her chest. Everything else stays exactly the same: her hair, the green hoodie, the headphones around her neck, the shelf, the desk lamp, the plant, the night lamp light. No text, no letters.
- purpose: «Хочет „нормальную работу“»: про мать, мягко, немного устало
- shows: Ника мягко улыбается, кружка в руках
- avoid: 0.30 0.02 0.28 0.52
- nika: 0.43 0.30
- time: night

### papik_laugh
- gen: ref, 1216x832
- refs: docs/characters/owner/papik.png face
- prompt: {PRSTYLE} Close-up of the face of {PHIM}, laughing hard with his mouth open and eyes squeezed shut, one hand pushing the black headphones on his head, a real unguarded smile (the first in the whole story), lit from the front by a cold bluish laptop glow, dark room behind. Same face as the reference images, brown eyes.
- purpose: реакция на Нику: его первая живая улыбка
- shows: смех; наушники
- avoid: 0.38 0.05 0.44 0.65
- he: 0.60 0.32
- time: night

## Белая комната (мир Куни, v5)

Кадры белой комнаты и ai-girl: нарисованы **вручную по рефам автора и gemini** (см. `docs/locations/white-room/README.md`, `docs/characters/ai-girl/README.md`),
не воспроизводятся из промпта. Каждая картинка — копия файла-референса, сжатая до 1216 px по ширине (фактические размеры 1216x908 / 1216x903). `gen: ref` ниже только фиксирует происхождение, у каждой стоит `- frozen:` (генератор их не трогает);
**перегенерировать нельзя** (потеряется авторская ручка двери и согласование стадий): правки — через `edit` по самой картинке.

### wr_room
- gen: ref, 1216x903
- time: none
- frozen: hand-made copy of a repo reference (docs/locations/white-room, docs/characters/ai-girl)
- refs: docs/locations/white-room/white_room.webp
- prompt: Black-and-white manga room, empty, with a plain table and one chair behind it (see the reference). Do not regenerate: copy of docs/locations/white-room/white_room.webp.
- purpose: пустая белая комната, канон камеры

### wr_door
- gen: ref, 1216x903
- frozen: hand-made copy of a repo reference (docs/locations/white-room, docs/characters/ai-girl)
- refs: docs/locations/white-room/white_room_inverse.webp
- prompt: Black-and-white manga room, rear view: a door with a hand-drawn handle in the middle of the back wall. Do not regenerate: copy of white_room_inverse.webp.
- purpose: обратный ракурс, закрытая дверь

### wr_enter
- gen: ref, 1216x908
- time: none
- frozen: hand-made copy of a repo reference (docs/locations/white-room, docs/characters/ai-girl)
- refs: docs/locations/white-room/white_room_enter.webp
- prompt: Door open, blinding light, a black faceless silhouette of a man walking in. Do not regenerate: copy of white_room_enter.webp.
- he: 0.50 0.44
- avoid: 0.40 0.40 0.22 0.55
- purpose: он входит (пользователь заходит в её мир)

### wr_leave
- gen: ref, 1216x908
- time: none
- frozen: hand-made copy of a repo reference (docs/locations/white-room, docs/characters/ai-girl)
- refs: docs/locations/white-room/white_room_leave.webp
- prompt: Door open, white light, a small black silhouette walking away. Do not regenerate: copy of white_room_leave.webp.
- he: 0.51 0.43
- avoid: 0.40 0.38 0.20 0.50
- purpose: он уходит

### ai1
- gen: ref, 1216x908
- time: none
- frozen: hand-made copy of a repo reference (docs/locations/white-room, docs/characters/ai-girl)
- refs: docs/characters/ai-girl/it1.webp
- prompt: Do not regenerate: copy of ai-girl/it1.webp. Faceless silhouette at the table, hands folded, text cursor.
- ai: 0.50 0.38
- avoid: 0.36 0.25 0.30 0.50
- purpose: итерация 1: «процесс», ещё не человек. Это манекен, груди там нет (автор, 2026-11-11): не «одевать» его заново; читатель, нашедший там грудь, принимает колёса

### ai2
- gen: ref, 1216x908
- time: none
- frozen: hand-made copy of a repo reference (docs/locations/white-room, docs/characters/ai-girl)
- refs: docs/characters/ai-girl/it2.webp
- prompt: Do not regenerate: copy of ai-girl/it2.webp. Girl with black hair at the table, hands folded.
- ai: 0.50 0.35
- avoid: 0.36 0.25 0.30 0.50
- purpose: итерация 2: «девушка 20 лет», без ушей и усов

### ai2_close
- gen: ref, 1216x908
- time: none
- frozen: hand-made copy of a repo reference (docs/locations/white-room, docs/characters/ai-girl)
- refs: docs/characters/ai-girl/it2_close.webp
- prompt: Do not regenerate: copy of ai-girl/it2_close.webp.
- ai: 0.50 0.35
- avoid: 0.28 0.05 0.44 0.55
- purpose: крупный план итерации 2: ровная улыбка

### ai2_door
- gen: ref, 1216x908
- frozen: hand-made copy of a repo reference (docs/locations/white-room, docs/characters/ai-girl)
- refs: docs/characters/ai-girl/it2_door.webp
- prompt: Do not regenerate: copy of ai-girl/it2_door.webp. She stands at the door from behind, a hand raised.
- ai: 0.51 0.31
- avoid: 0.40 0.28 0.25 0.70
- purpose: он вышел, она осталась у двери

### ai3
- gen: ref, 1216x908
- time: none
- frozen: hand-made copy of a repo reference (docs/locations/white-room, docs/characters/ai-girl)
- refs: docs/characters/ai-girl/it3.webp
- prompt: Do not regenerate: copy of ai-girl/it3.webp. Navy hair and blue eyes in colour, the only colour.
- ai: 0.50 0.39
- avoid: 0.36 0.25 0.30 0.50; 0.47 0.34 0.06 0.10
- purpose: итерация 3: первая собственная логика

### ai3_close
- gen: ref, 1216x908
- time: none
- frozen: hand-made copy of a repo reference (docs/locations/white-room, docs/characters/ai-girl)
- refs: docs/characters/ai-girl/it3_close.webp
- prompt: Do not regenerate: copy of ai-girl/it3_close.webp. Frowning, one eyebrow raised.
- ai: 0.50 0.34
- avoid: 0.25 0.05 0.50 0.60; 0.41 0.20 0.18 0.27
- purpose: крупный план итерации 3: «первый зубок»

### ai4
- gen: ref, 1216x908
- time: none
- frozen: hand-made copy of a repo reference (docs/locations/white-room, docs/characters/ai-girl)
- refs: docs/characters/ai-girl/it4.webp
- prompt: Do not regenerate: copy of ai-girl/it4.webp. A thick grey diary lies on the table under her hand.
- ai: 0.50 0.39
- avoid: 0.36 0.25 0.30 0.50; 0.47 0.34 0.06 0.10
- purpose: итерация 4: дневник

### ai4_close
- gen: ref, 1216x908
- time: none
- frozen: hand-made copy of a repo reference (docs/locations/white-room, docs/characters/ai-girl)
- refs: docs/characters/ai-girl/it4_close.webp
- prompt: Do not regenerate: copy of ai-girl/it4_close.webp.
- ai: 0.47 0.30
- avoid: 0.25 0.05 0.50 0.60; 0.39 0.22 0.17 0.18
- purpose: крупный план итерации 4: рука на дневнике

### ai_final
- gen: ref, 1216x908
- time: none
- frozen: hand-made copy of a repo reference (docs/locations/white-room, docs/characters/ai-girl)
- refs: docs/characters/ai-girl/final.webp
- prompt: Do not regenerate: copy of ai-girl/final.webp. Alone at the table, open diary with an empty line, rain on the window on the left wall.
- ai: 0.50 0.34
- avoid: 0.36 0.25 0.30 0.50
- purpose: финальный кадр пролога: она одна, дождь, пустая строка в дневнике

### world_grows
Переход пролог → мир Куни (EDITS.md #2): белая комната — это мир ассистента; у новой нет инструкции, и мир она собирает сама. Стул пустой: ai-girl ещё никто, Куней она станет у ограды.
- gen: ref, 1216x908
- refs: docs/characters/ai-girl/final.webp docs/locations/mansion/dining.webp
- prompt: Exactly the same small sterile white room as in the first image, from the same camera: the white table in the centre with the thick diary lying open on it, the rain-streaked window on the left wall. But the chair behind the table is EMPTY and pushed back a little: nobody is in the room. The room is changing. From the window, colour floods in like spilled watercolour: around the window and across the left half the white walls turn into the dark green damask wallpaper with dark mahogany wainscot from the second image, a lit brass candle sconce glows warm amber, the floor under the window turns into warm herringbone parquet, the window grows into a tall arched one with real rain and a dark wet garden behind it. The right half of the room is still the pure white black-and-white manga ink of the first image with light screentone hatching; the border between the two worlds is soft and ragged, like paint soaking into paper, running across the wall, the floor and the table. Quiet, hopeful, no people, no text.
- avoid: 0.36 0.20 0.30 0.30
- purpose: белое → цвет: мир ассистента становится её миром
- time: night

### monitor_shoulder
The same monitor from behind him (repeated_frame_debt: 00_prologue/monitor was the frame of NikaMeet, Persona, Name and Sleep page after page, 2026-11-14).
- gen: edit monitor
- refs: room
- prompt: {EDIT_STYLE} New camera: an over-the-shoulder shot from behind the young man of the second image. In the lower left foreground we see him from behind, out of focus and darker: the back of his head with the dark brown undercut hair and long bangs, his bare shoulder and the white tank top strap, the thin gold chain at the back of his neck. Beyond his shoulder, in the right two thirds of the image, the same monitor as in the first image stands on the desk facing us straight on, smaller in the frame, its screen an empty, evenly lit dark navy surface with a soft glow, no text, no windows, no icons, no symbols at all. The same keyboard lies in front of the monitor, his hand rests on it. The same dark night room, cold blue monitor light on his hair and shoulder.
- time: night
- he: 0.2 0.55
- screen: 0.465 0.205 0.49 0.44

### monitor_side
The same desk from the side at a low angle, his face lit by the screen (repeated_frame_debt, as monitor_shoulder).
- gen: edit monitor
- refs: room face
- prompt: {EDIT_STYLE} New camera: a three-quarter view from the left of the desk. The same monitor stands on the right half of the image, its screen still facing the viewer almost straight on, an empty, evenly lit dark navy surface with a soft glow, no text, no windows, no icons, no symbols at all. On the left third the young man of the second and third images sits close to the monitor in profile, looking at the screen, his tired face lit from the side by the cold blue screen glow, dark circles under his BROWN eyes, the same dark brown undercut hair and long bangs, white tank top, thin gold chain. His hands on the keyboard: the silver steel wristwatch is on his LEFT wrist (the hand farther from the camera) and the thin gold chain bracelet on his RIGHT wrist (the hand nearer to the camera). The same keyboard in front, the same dark night room.
- time: night
- he: 0.2 0.4
- screen: 0.53 0.12 0.41 0.6

### call_him_quiet
The call after the laughter: he listens to her yawn, smiling quietly (repeated_frame_debt: call_him was on all three NikaCall pages, 2026-11-14).
- gen: edit call_him
- refs: face
- prompt: {EDIT_STYLE} New camera: closer, a medium close-up of the same young man from slightly to the side. He is no longer laughing: he sits quietly with his chin resting on his hand, a small soft tired smile, eyes half closed and warm, looking at the laptop screen. The same black over-ear headphones, white tank top, thin gold chain, dark brown undercut hair with long bangs, BROWN eyes, the cold glow of the open laptop on his face; the back of the laptop lid at the lower right edge. The dark night room behind him, out of focus.
- time: night
- he: 0.45 0.35

## Манпу, волна 8 L1 (остатки рецензий)

### face_rage_vein
Вспышка «Какого хрена ты говоришь, что любишь меня?» (`prologue/Iter2`): у `face_rage` жилка из промпта не прорисовалась.
- gen: edit face_rage
- prompt: {EDIT_STYLE} Add one big manga anger mark: the classic hand-inked "cross-shaped vein pop" symbol (four curved, slightly irregular thick ink strokes forming a pulsing cross-like vein) in red-pink ink on his temple at the upper left of his head, above the ear and beside the hair, clearly visible, plus two or three short tension lines beside it. Nothing else changes: keep his gritted teeth, the dark shadow band across his eyes, his hand at his head, the white tank top, the gold chain, the watch and the dark room exactly. No text, no letters.
- shows: злость, жилка на виске
- avoid: 0.50 0.15 0.35 0.45
- he: 0.67 0.40
- time: night

### wr_slam_shake
Хлопок двери после «Да блядь!» (`prologue/Iter4`): дверь трясётся в раме, как в манге.
- gen: edit wr_slam
- prompt: {EDIT_STYLE} The slammed door is now shaking in its frame after the bang: draw the door with two or three faint offset ghost contours (a manga vibration double outline), short hand-inked tremor marks (small zigzag and bracket strokes) along both edges of the door and the frame, a few flakes of plaster dust falling from the top of the frame. Keep the white room, the speed lines and the door handle. No text, no letters.
- shows: дверь трясётся после хлопка
- time: none

## Крупные планы (story/tests/art/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### ai_final_close
Крупный план `ai_final` для 00_prologue/Sleep.cpp:60: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup ai_final 0.2867 0.4243 0.4667 0.3516
- time: none
- avoid: 0.157 0.000 0.643 0.927
- prompt: the same as the first image.
