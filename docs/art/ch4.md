# Арт: глава 4 «Мэй»

Сон, XXI век в особняке в стиле XVIII века. Утро и вечер в доме — тёплый свет, дождь за окнами; мастерская — холодные
лампы; машина — серый пасмурный вечер. Формат — `docs/art/README.md`. Картинки: `data/img/ch4/`, `art/base/ch4/`.
Сцены — `story/src/story/ch4/*.cpp`, сюжет — `docs/chapters/04-mei.md`.

Мэй рисуется как живой человек только на созвоне (`ch4_mei_call`); в остальное время это тёплое «живое» фото профиля на экране телефона, не каталог (`docs/characters/mei/README.md`). Экраны пустые, текст
(переписка, заметки) рисует движок через `screen()`.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK: the slim young man from the reference (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, brown eyes, calm thoughtful face; black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, thin forearms, a thin plain gold chain necklace with NO pendant, a silver steel wristwatch on his LEFT wrist, a very thin delicate gold chain bracelet on his RIGHT wrist, black trousers
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with short puffed sleeves with a white frill at the shoulders, bare forearms (no cuffs, no long sleeves) with a black bow, white frilled apron, white frilled headband, black stockings
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible
- define IRINA: Irina, a 31-year-old woman, exactly the woman of the Irina reference images (docs/characters/irina): dark chestnut-brown hair with the LEFT temple cleanly shaved (a very short buzzed undercut on her left side, the scalp visible, a crisp edge), the rest of the hair swept over to her right side and braided into one long loose braid hanging over her right shoulder down to her chest, no grey hair, no glasses, a small stud earring, brown eyes, straight nose and brows, light shadows under the eyes, a calm wry half-smile
- define IRINA_WORK: burnt-orange work coveralls with the sleeves rolled up over a light t-shirt, small paint specks, worn grey sneakers, no respirator anywhere on her

## 4.1 Мэй

### phone
The `screen` is the glass inside the bezel: 0.30 covered his thumb on the left (reader wave w3-C, п. 10).
- gen: ref, 832x1216
- time: day
- refs: docs/characters/owner/papik-dream-full.png docs/locations/mansion/living.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up of a man's LEFT hand holding a modern black smartphone upright, screen facing the viewer. The hand belongs to {PAPIK}: we see only his hand and forearm with the rolled black sleeve and the silver steel wristwatch on this left wrist. {HANDS} The phone screen is completely blank, plain flat dark grey, evenly lit, nothing on it, no interface. Behind the phone, out of focus, the warm living room from the second image in the morning: burgundy walls, the tall windows with heavy red curtains and rain on the glass, soft grey daylight. The phone takes the middle two thirds of the frame height and stands straight, not tilted. {NOTEXT} {IPHONE}
- screen: 0.355 0.185 0.36 0.51
- avoid: 0.28 0.16 0.44 0.66

### phone_night
«Ночью он открывает заметки.» (4 Note), «23:40» (4 Sister): the same phone in his hand at night (the day phone under «Ночью» was a mismatch, author).
- gen: edit phone
- prompt: {EDIT_STYLE} Keep the hand, the wristwatch, the phone, its position, its size and the framing exactly as they are, and keep the phone screen plain flat dark grey and empty. Change only the light: it is deep night, the room behind is dark and barely visible, the warm daylight is gone; only a soft cold glow from the phone screen lights his fingers and the wristwatch from the front, deep blue-brown shadows everywhere else, a dark window with rain behind. {NOTEXT} {IPHONE}
- screen: 0.355 0.185 0.36 0.51
- avoid: 0.28 0.16 0.44 0.66
- time: night

### mei_profile
- gen: ref, 832x1216
- time: day
- refs: phone docs/characters/mei/mei-full.png
- prompt: {EDIT_STYLE} The first image is the base: keep the hand, the wristwatch, the phone, its position and the blurred room behind exactly as they are. Only the phone screen changes: it now shows a warm candid snapshot of exactly the woman from the second image (the same face, the same straight black hair, now worn loose over one shoulder), sitting by a bright window with a cup of tea and a few fashion sketches on the sill, looking at the camera with a small relaxed smile, soft natural daylight, a slightly crooked casual framing like a real photo taken by a friend. She wears a simple cream knit top. The photo fills the whole screen edge to edge. It must read as a normal friendly profile photo on a phone, not a catalogue or stock picture. No interface, no icons, no text on the screen. {NOTEXT} {IPHONE}
- avoid: 0.28 0.16 0.44 0.66
- screen: 0.36 0.37 0.285 0.265

### face_suspect
- gen: ref, 1216x832
- time: day
- refs: docs/characters/owner/papik-dream-face.png docs/characters/owner/papik-dream-full.png docs/locations/mansion/living.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up of {PAPIK}, head and shoulders, three-quarter view, looking down at a phone just below the frame, the phone's cold light on his chin. His eyes are narrowed with suspicion, one eyebrow slightly lowered, mouth flat: he does not believe what he reads. Behind him, softly out of focus, the warm living room from the third image in the morning: burgundy damask walls with white mouldings, a tall window with heavy red curtains and rain on the glass. The face is the same face as in the first image. {NOTEXT} {IPHONE}
- avoid: 0.30 0.05 0.42 0.85
- papik: 0.50 0.40

### face_flattered_oldphone
Прежняя `face_flattered` (файл в `art/base/ch4/`): телефон не по канону (две камеры вертикально (X/XS)); база правки телефона (автор, 2026-11-22).
- gen: edit face_suspect
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} Change only his expression: now he is flattered and a little embarrassed despite himself, a small involuntary half-smile at the corner of the mouth, eyebrows relaxed and slightly raised, a faint blush on the cheekbones, eyes still on the phone. Keep his face shape, hair, fringe, shirt, gold chain, the pose, the light and the background exactly as they are. {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### face_flattered
- gen: edit face_flattered_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone at the bottom of the picture: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: his flattered face with the half-smile and blush, the man's face, brown eyes, dark chestnut-brown hair, clothes, watch, bracelet and pose stay the same; his crossed arms, the room, the light and the framing. Exactly one such phone. No text, no letters.
- time: day
- avoid: 0.30 0.05 0.42 0.85; 0.33 0.17 0.27 0.41
- papik: 0.46 0.42

### face_flattered_peek
«ой. ты настоящий» — Куня потом цитирует слова Мэй со звонка, на котором её не было (w20 c, автор): она подслушивает из-за двери в глубине его комнаты.
- gen: edit face_flattered
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Keep the young man in the foreground exactly as he is: his flattered face with the half-smile and blush, hair, brown eyes, black shirt, gold chain, watch, bracelet, crossed arms and the phone; keep the room, the fireplace, the mirror, the window with red curtains and the light. Change only the white panelled door in the background on the right: it now stands a hand's width ajar, and from behind it the catgirl maid from the reference image ({KUNI}) peeks into the room, small in the background: only her head and one shoulder show around the door edge, one blue cat ear pricked towards him, one bright blue eye wide open, listening in secret, her fingers on the door edge. He does not see her. {HANDS} {NOTEXT} {IPHONE}
- shows: Куня подглядывает из-за двери у правого края кадра
- time: day
- avoid: 0.30 0.05 0.42 0.85; 0.33 0.17 0.27 0.41; 0.84 0.28 0.13 0.34
- papik: 0.46 0.42
- kuni: 0.90 0.42

### mei_writes_first_oldphone
Прежняя `mei_writes_first` (файл в `art/base/ch4/`): телефон не по канону (две камеры вертикально (X/XS)); база правки телефона (автор, 2026-11-22).
- gen: ref, 1216x832
- refs: data/img/ch4/face_flattered.webp docs/characters/owner/papik-dream-full.png docs/locations/mansion/living.webp
- prompt: New panel for the same anime manga. {STYLE} A wide medium shot from the side, at the height of his shoulder: exactly the young man from the first image ({PAPIK}) sits sideways on a dark burgundy sofa in the living room from the third image, one knee pulled up, the phone in his LEFT hand at chest height, its screen turned away from the viewer, its cold light on his face. He has just read a message: his eyebrows slightly raised, a small surprised half-smile he does not quite allow himself, eyes on the phone. Behind him a tall window with heavy red curtains, rain on the glass and soft grey daylight; burgundy damask walls with white mouldings. Calm daytime light, no lamps lit. He is on the left third of the frame, the window and the room on the right. {HANDS} {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### mei_writes_first
<!-- «Мэй пишет первой. Опять.» under the chat: face_flattered here and twice on each page of the video call made his face
     the same frame three pages running (Story.NoFrameIsStuckForThreePages). The file is mirrored after generation
     (gemini drew the watch on his right wrist and the undercut on the right): a regeneration must be mirrored again -->
- gen: edit mei_writes_first_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone in the man's hand: redraw it as a modern iPhone 15 Pro ({IPHONE}). He reads it, so its SCREEN FACES HIM (to the right, toward his face) and we see the phone from behind and a little from the side: its dark titanium BACK with a square camera bump in the upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image; the screen is NOT visible to us, only its glow on his face. The same size, the same place, the same angle and the same dark colour as the old phone. Keep EVERYTHING else exactly as it is: the man's face, brown eyes, dark chestnut-brown hair, clothes, watch, bracelet and pose stay the same; the leather sofa, the window with rain, the curtains, the light and the framing. Exactly one such phone. No text, no letters.
- time: day
- avoid: 0.40 0.05 0.45 0.60
- papik: 0.72 0.30

### smile_phone_oldphone
Прежняя `smile_phone` (файл в `art/base/ch4/`): телефон не по канону (две камеры вертикально (X/XS)); база правки телефона (автор, 2026-11-22).
- gen: ref, 832x1216
- refs: data/img/ch4/face_flattered.webp docs/characters/owner/papik-dream-full.png docs/locations/mansion/living.webp
- prompt: New panel for the same anime manga. {STYLE} A tall vertical medium-long shot of exactly the young man from the first image (the same face, hair with undercut and fringe, black shirt with rolled sleeves, thin gold chain, silver wristwatch on his left wrist, thin gold bracelet on his right wrist): he sits deep in an old-gold velvet armchair in the living room from the third image, legs crossed, the phone in his left hand at chest height, its screen turned away from the viewer. He is still smiling at it, a small soft involuntary smile, a faint blush, eyes on the phone, unaware of anyone. Behind him burgundy damask walls with white mouldings and a tall window with red curtains and grey rainy daylight, the white marble fireplace at the edge. Calm daytime light. {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### mei_writes_first_gold
«Мэй пишет первой. Опять.» on the same old-gold velvet armchair as p5–6 of the scene (smile_phone, kuni_reads): the burgundy leather sofa of mei_writes_first made it two places in one scene (w19 c, author).
- gen: edit mei_writes_first
- refs: data/img/ch4/smile_phone.webp data/img/ch4/kuni_reads.webp
- prompt: {EDIT_STYLE} Change ONLY the dark burgundy leather sofa he sits on: replace it with the old-gold (mustard-yellow) velvet armchair from the second and third images, the same tufted old-gold velvet, carved dark wooden legs and the same rounded arm, so it is clearly the same piece of furniture. He sits in it exactly as he sits now: the same pose, one knee pulled up, the phone in his hand, its glow on his face. Keep EVERYTHING else exactly as it is: the man's face, brown eyes, dark chestnut-brown hair with the undercut, black shirt, watch, bracelet, the phone, the window with rain, the red curtains, the walls, the light and the framing. {NOTEXT}
- shows: он в золотистом бархатном кресле с телефоном
- time: day
- avoid: 0.40 0.05 0.45 0.60
- papik: 0.72 0.30

### smile_phone
<!-- the tall frame of p5 «Он всё ещё улыбается в телефон» beside kuni_tray: face_flattered there made it three pages
     running (Story.NoFrameIsStuckForThreePages), reader wave w7-C -->
- gen: edit smile_phone_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone in the man's hand: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: his smile, the man's face, brown eyes, dark chestnut-brown hair, clothes, watch, bracelet and pose stay the same; the armchair, the fireplace, the window, the light and the framing. Exactly one such phone. No text, no letters.
- time: day
- avoid: 0.20 0.10 0.60 0.35
- papik: 0.50 0.25

## 4.2а Подкол после звонка/переписки (все ветки, где есть «Свадьба»)

Мост между тёплым звонком (или перепиской) и «Свадьбой» (mangaka §7): она выходит к нему с пустыми руками, подкалывает («качок» / «30-летний мужик»), он рявкает «замолчи!», она уходит — и только потом чайник,
поднос и `kuni_tray`. Поднос больше не берётся из ниоткуда.

### kuni_jab_lean
- purpose: мэкури-гома после его звонка или переписки: она уже тут, за спинкой его кресла, и подкалывает
- gen: ref, 1216x832
- time: day
- refs: data/img/ch4/smile_phone.webp docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png docs/locations/mansion/living.webp
- prompt: New panel for the same anime manga. {STYLE} Medium shot in the living room from the fourth image in grey rainy daylight: exactly the young man from the first image ({PAPIK}) sits deep in the old-gold velvet armchair on the left half of the frame, the phone lowered onto his knee, its dark screen off; his soft smile is just fading, he glances up and back over his shoulder, caught. Behind the armchair on the right half of the frame {KUNI} leans her forearms on the top of the armchair back right behind his shoulder, her chin on her folded hands, both hands empty, a smug teasing grin with the small fang showing, half-lidded bright blue eyes, one eyebrow raised, ears pricked forward, the tail curling up playfully behind her. Both faces clearly visible, a hand's width of space between them. Behind them burgundy damask walls with white mouldings, a tall window with red curtains. {HANDS} {NOTEXT} {IPHONE}
- shows: Куня облокотилась на спинку его кресла и ухмыляется, он оглядывается
- avoid: 0.36 0.14 0.15 0.28; 0.60 0.10 0.16 0.26
- papik: 0.43 0.28
- kuni: 0.67 0.23

### kuni_looks_around
- purpose: пауза перед «что-то я её не видела~»: она демонстративно ищет «качалку» по гостиной
- gen: edit kuni_jab_lean
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The catgirl behind the armchair now stands up straight: one hand raised flat over her brows like a visor, she theatrically scans the room, her head turned away to the right towards the empty corner of the living room, mouth in a small exaggerated pout of searching, the other hand on her hip, tail swaying. The young man in the armchair keeps his pose and looks at her flatly, unimpressed. Keep both of them, their faces, hair colours (her hair dark navy-blue with lighter sky-blue ends, not teal), clothes, the armchair, the room and the light exactly. {HANDS} {NOTEXT}
- shows: Куня ладонью-козырьком оглядывает комнату
- time: day
- avoid: 0.36 0.16 0.15 0.28; 0.62 0.10 0.14 0.24
- papik: 0.43 0.30
- kuni: 0.69 0.22

### papik_shout_vein
- purpose: удар сцены: «замолчи!» и жилка злости
- gen: edit kuni_jab_lean
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The young man has turned sharply in the armchair towards the catgirl and shouts at her: mouth wide open, brows drawn hard together, a faint flush of embarrassed anger; on his temple the classic hand-inked manga anger mark (four curved thick red-pink ink strokes forming a pulsing cross-shaped vein) plus three short tension lines beside his head. The catgirl recoils back from the armchair: ears flattened back, eyes wide, the grin gone, hands lifted off the armchair back. Keep both faces' identity, his hair and black shirt, her hair dark navy-blue with lighter sky-blue ends (not teal), her uniform, the armchair, the room and the light. {HANDS} {NOTEXT}
- shows: Папик орёт на неё, жилка злости; Куня отшатнулась, уши прижаты
- time: day
- avoid: 0.33 0.14 0.17 0.30; 0.60 0.10 0.15 0.26
- papik: 0.42 0.30
- kuni: 0.68 0.22

### kuni_walks_off
- purpose: реакция после удара: она уходит молча, хвост не шевелится; он смотрит в телефон
- gen: edit kuni_jab_lean
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The catgirl is no longer behind the armchair: she walks away into the background towards the open white double door on the right, small, seen from behind, shoulders straight, ears flat, her long tail hanging completely motionless. The young man in the armchair looks down at his phone again, jaw tight, not looking after her. Keep him, the armchair, the room, the light and the framing; her hair dark navy-blue with lighter sky-blue ends, her uniform as in the reference. {NOTEXT} {IPHONE}
- shows: Куня молча уходит к двери, хвост висит
- time: day
- avoid: 0.34 0.14 0.14 0.28
- papik: 0.41 0.28
- kuni: 0.82 0.42

### tea_kettle_day
- purpose: шаг к подносу: она на кухне, чайник закипает (~2 мин)
- gen: ref, 832x1216
- time: day
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} A tall narrow shot in the mansion kitchen from the first image in grey rainy daylight: {KUNI} stands at the stove in profile, her hand on the handle of a copper kettle, steam rising from its spout, thin black manga motion lines of the steam; her face blank and unreadable, eyes on the kettle, ears still, the tail hanging motionless. A silver tray with a white porcelain teapot and one cup waits on the counter beside her. {HANDS} {NOTEXT}
- shows: Куня у плиты, чайник закипает, поднос рядом
- kuni: 0.50 0.25

### tea_pour_tray
- purpose: шаг к подносу: заварка в чайник на подносе
- gen: edit tea_kettle_day
- prompt: {EDIT_STYLE} Change the moment: close-up of her hands pouring hot water from the copper kettle into the white porcelain teapot on the silver tray on the counter, steam rising, one cup beside it; only her hands, forearms and the white apron are in the frame, no face. Keep the kitchen light and the art style. {HANDS} {NOTEXT}
- shows: её руки наливают кипяток в чайник на подносе
- time: day


### kuni_jab_lean_close
Крупный план `kuni_jab_lean` для 02_world/01_wedding/Wedding.cpp:80: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup kuni_jab_lean 0.5294 0.0454 0.2612 0.5090
- time: day
- avoid: 0.270 0.107 0.613 0.511
- kuni: 0.538 0.363
- prompt: the same as the first image.

### kuni_looks_around_close
Крупный план `kuni_looks_around` для 02_world/01_wedding/Wedding.cpp:82: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup kuni_looks_around 0.4002 0.1067 0.2395 0.4667
- time: day
- avoid: 0.000 0.114 0.458 0.600; 0.918 0.000 0.082 0.500
- papik: 0.124 0.414
- prompt: the same as the first image.

## 4.2 Свадьба

### kuni_tray
- gen: ref, 832x1216
- time: day
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png docs/locations/mansion/living_reverse.webp
- prompt: New panel for the same anime manga. {STYLE} {KUNI}. She stands in the open white double door of the living room from the third image (the door to the hall with the black-and-white chequered floor behind her), full body, holding a silver tray with a white porcelain teapot and one cup. Her face is calm and unreadable, she looks at someone off-frame to the left, her ears are still, her tail hangs completely motionless. Warm morning light of the living room on her, grey rainy daylight from the side. Exactly the same girl, face, hair and uniform as in the first two images. {NOTEXT}
- avoid: 0.30 0.06 0.40 0.30
- kuni: 0.50 0.20

### kuni_reads_oldphone
Прежняя `kuni_reads` (файл в `art/base/ch4/`): телефон не по канону (две камеры вертикально (X/XS)); база правки телефона (автор, 2026-11-22).
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-face.png docs/characters/owner/papik-dream-full.png docs/locations/mansion/living.webp
- prompt: New panel for the same anime manga. {STYLE} Medium shot in the living room from the third image in the morning: {PAPIK} sits on the old-gold velvet sofa on the right side of the frame, holding a smartphone in his left hand (silver watch on that wrist), the screen turned away from the viewer. {KUNI} leans in from behind the sofa back on the left, over his shoulder, reading his phone with a flat deadpan face, half-lidded eyes, one ear turned back. A teacup on the low dark coffee table in front of them. Behind them the white marble fireplace on the left and the tall windows with red curtains and rain. Both faces clearly visible. {HANDS} {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### kuni_reads
- gen: edit kuni_reads_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone in the man's hand: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: the man's face, brown eyes, dark chestnut-brown hair, clothes, watch, bracelet and pose stay the same; the catgirl's long dark navy-blue hair with lighter blue tips keeps exactly its colour and shape (not teal, not lighter), her face, blue eyes, ears, maid headband, choker with the bell, clothes and pose stay the same (she leans on the sofa back behind him); the teacup, the sofa, the fireplace, the window, the light and the framing. Exactly one such phone. No text, no letters.
- time: day
- avoid: 0.22 0.08 0.26 0.45; 0.55 0.10 0.26 0.45; 0.44 0.27 0.09 0.13; 0.60 0.25 0.10 0.18
- kuni: 0.48 0.35
- papik: 0.66 0.35

## 4.3 Ника

### nika_call
- gen: ref, 1216x832
- time: night
- refs: docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: New panel for the same anime manga. {STYLE} A video call frame seen straight on, like a laptop webcam view: {NIKA_DESC} She sits at a desk in a small university dormitory room in the evening, close to the camera, head and shoulders, talking animatedly with one hand raised mid-gesture, tired but lively, a sardonic half-smile. Behind her a cheap dorm shelf with textbooks, a small plant and tangled cables, a desk lamp with warm light. On the desk beside her a white mug with a chipped, broken-off handle. Slight webcam softness, but still clean anime art. The same girl as in the reference images. No interface, no buttons, no text. {NOTEXT}
- define NIKA_DESC: a 22-year-old woman with a messy shoulder-length dark ash-brown choppy bob with blunt bangs, grey-green eyes, sharp straight eyebrows, slight shadows under the eyes, a small silver ring in one ear, an oversized faded dark-green hoodie, black over-ear headphones around her neck.
- avoid: 0.30 0.05 0.40 0.62
- nika: 0.50 0.32

### mei_call
- gen: ref, 1216x832
- refs: docs/characters/mei/mei-face.png docs/characters/mei/mei-full.png
- prompt: New panel for the same anime manga. {STYLE} A video call frame seen straight on, like a laptop webcam view: a 25-year-old Singaporean woman, the same woman as in the reference images (almond dark eyes, sleek black hair, now tied back in a loose ponytail with a few strands falling, a thin gold necklace, a soft cream knit top), sits close to the camera, head and shoulders, tired after a long day but warm, a genuine gentle smile, one hand tucked under her chin. Behind her a small bright evening atelier: a dress form with a half-sewn jacket pinned together, rolls of fabric on a shelf, a sewing machine, a warm desk lamp, a tall window with city lights of Singapore at dusk. Slight webcam softness, but clean anime art. She looks natural and kind, not glossy and not like a catalogue model. No interface, no buttons, no text. {NOTEXT}
- avoid: 0.36 0.05 0.28 0.62
- mei: 0.50 0.32
- time: evening

### mei_call_laugh
- gen: edit mei_call
- time: evening
- prompt: {EDIT_STYLE} Keep the woman, her face, hair, necklace, cream knit top, the atelier behind her, the window with the city lights and the lamp exactly as they are. Change only her pose and expression: she laughs out loud, eyes squeezed shut into happy arcs, mouth open in a real laugh, her head tipped a little back and to the side, one hand raised to cover her mouth halfway, the other hand no longer under her chin. Natural, a bit goofy, not posed. {NOTEXT}
- purpose: «ахаха!» (w8-C: три кадра Мэй в одной позе с рукой у щеки)
- avoid: 0.36 0.05 0.28 0.62
- mei: 0.50 0.30

### mei_call_shy
- gen: edit mei_call
- time: evening
- prompt: {EDIT_STYLE} Keep the woman, her face, hair, necklace, cream knit top, the atelier behind her, the window with the city lights and the lamp exactly as they are. Change only her pose and expression: she looks down and a little away from the camera, shy, tucking a loose strand of hair behind her ear with one hand, a small embarrassed smile, a faint blush on her cheeks; her other hand rests on the desk, not under her chin. {NOTEXT}
- purpose: «можно я скажу глупость?» (w8-C: три кадра Мэй в одной позе)
- avoid: 0.36 0.05 0.28 0.62
- mei: 0.50 0.32

### mei_cat
«Он разворачивает камеру. Кот на подоконнике открывает один глаз» (4 Mei, video): she asks to see the cat, the frame shows him; on mei_call there was no cat (ArtContinuity.CaptionNamesWhatThePictureShows).
- gen: ref, 1216x832
- refs: docs/locations/mansion/study.webp docs/characters/cat/cat.png
- prompt: {STYLE} The same study as in the first image in the daytime, soft cool daylight from the window, no lamps lit; the tall window bright, a pale grey daytime sky behind the glass, no night, no city lights. Close view of the deep stone window SILL of that window: on the sill, against the bright glass, lies the golden Bengal cat from the second image (golden coat with dark leopard-like rosettes, green eyes), curled up, one eye open and lazily looking straight into the camera, the other eye closed, tired and unimpressed. The cat is large and clearly visible in the middle of the frame, the window frame around him. Slight webcam softness, clean anime art. No laptop, no screen frame, no interface, no buttons. {NOTEXT}
- has: cat
- time: day
- avoid: 0.30 0.30 0.40 0.45

### nika_asleep
- gen: edit nika_call
- time: night
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The girl has fallen asleep at her desk in front of the camera: her head rests on her folded arms on the desk, cheek on her forearm, eyes closed, face relaxed and peaceful, the headphones slipped askew around her neck, bangs falling over her face. The room is darker, only the desk lamp is on. Keep the dorm shelf, the chipped mug, the hoodie, the camera angle and the art style. {NOTEXT}
- avoid: 0.25 0.40 0.50 0.45
- nika: 0.45 0.60

### nika_call_annoyed
«научрук правит одно и то же третий раз. Савельев. ненавижу.» (4 NikaCall): her face follows what she says (author: one face for the whole call).
- gen: edit nika_call
- time: night
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} Change only her expression and her raised hand: now she is fed up and venting, eyes rolled half up, sharp brows drawn together, mouth open mid-rant with clenched teeth showing, the raised hand flat in an exasperated «I can't anymore» gesture. Keep her face shape, hair, bangs, the ear ring, the green hoodie, the headphones, the dorm shelf, the chipped mug, the lamp light, the camera angle and the framing exactly as they are. {NOTEXT}
- avoid: 0.30 0.05 0.40 0.62
- nika: 0.50 0.32

### nika_call_sheepish
«…извини. я чё-то вывалила.» / «да. да, я знаю.» (4 NikaCall): embarrassed, deflated, she looks past the camera.
- gen: edit nika_call
- time: night
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} Change only her expression, her gaze and her hand: now she is embarrassed and deflated, eyes looking down and aside past the camera, a small awkward crooked smile, brows slightly raised in the middle, the raised hand now rubbing the back of her neck. Keep her face shape, hair, bangs, the ear ring, the green hoodie, the headphones, the dorm shelf, the chipped mug, the lamp light, the camera angle and the framing exactly as they are. {NOTEXT}
- avoid: 0.30 0.05 0.40 0.62
- nika: 0.50 0.32

### nika_call_laugh
«вот да!» / «спасибо. мне никто так не говорит.» (4 NikaCall, «Это пиздец»): he agreed, she lights up.
- gen: edit nika_call
- time: night
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} Change only her expression and her hand: now she laughs openly in relief, eyes squeezed half shut with joy, a wide open-mouthed grin, the raised hand pointing at the camera as if saying «exactly!». Keep her face shape, hair, bangs, the ear ring, the green hoodie, the headphones, the dorm shelf, the chipped mug, the lamp light, the camera angle and the framing exactly as they are. {NOTEXT}
- avoid: 0.30 0.05 0.40 0.62
- nika: 0.50 0.32

### nika_call_frown
«…не знаю. думала, тебе можно.» (4 NikaCall, «А зачем ты мне это рассказываешь?»): «Она хмурится. Не обиженно, а как будто проверяет, всё ли с ним в порядке.»
- gen: edit nika_call
- time: night
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} Change only her expression and her hand: now she frowns, not offended but puzzled and a little worried, studying the camera closely, head slightly tilted, one brow raised, lips pressed together, the raised hand lowered onto the desk. Keep her face shape, hair, bangs, the ear ring, the green hoodie, the headphones, the dorm shelf, the chipped mug, the lamp light, the camera angle and the framing exactly as they are. {NOTEXT}
- avoid: 0.30 0.05 0.40 0.62
- nika: 0.50 0.32

### light_under_door
- gen: ref, 832x1216
- time: night
- refs: docs/locations/mansion/corridor.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Night in the second-floor corridor from the first image: herringbone parquet, the long burgundy runner with a gold border, olive-brown damask walls with white panels, the candles in the sconces are out, only dim moonlight. {KUNI} stands in the dark corridor in profile, small in the frame, facing a closed white panelled door on the left wall (his bedroom door). Under that door a thin bright strip of cold bluish screen light falls across the parquet and touches the toes of her shoes. She holds the hem of her apron. The same girl and uniform as in the second image. {NOTEXT}
- avoid: 0.40 0.30 0.35 0.40
- kuni: 0.60 0.42

## 6.0а Сомнения (`02_world/02_workshop/Morning.cpp`, `ch4Doubt`)

### lazy_wakes
Страница перед «Сомнениями» целиком одной картинкой, без фона, хоррор-тушь (автор 2026-11-25, выбран из 9 вариантов): сверху лень спит → справа открывает глаза → слева Папик идёт → внизу лень бредёт за ним, свесив дубину. Лень — тёмная масса, только глаза и блик на гвоздях. Вёрстку нарисовала картинка, движок кладёт только баблы.
- frozen: выбран автором из вариантов openrouter (refs: lazy2-вариант страницы как стиль, `foe_laziness`, Папик), не перегенерируется
- gen: ref, 1696x2528
- time: none
- refs: foe_laziness docs/characters/owner/papik-dream-full.png docs/characters/owner/papik-dream-face.png
- prompt: Black and white horror manga page, heavy solid black ink, no background: 1) top, laziness asleep as a dark mass, the nail bat beside him; 2) right, his two pale eye-hole glints open in the black; 3) left, the man walking with determination; 4) bottom, frameless, the man walks and the vague black giant walks right behind him, the nail bat hanging down and glinting. Laziness is never drawn clearly.
- purpose: лень просыпается и идёт за ним: «ты не хочешь», «тебе не надо никуда идти»
- papik: 0.24 0.37
- avoid: 0.68 0.28 0.18 0.07; 0.18 0.32 0.12 0.10; 0.40 0.61 0.10 0.09

### doubt_page
Вспомогательная: страница целиком одной картинкой (автор 2026-11-25: «Full page image gen»): после «да, собираемся» он в спальне одевается, и закадровый голос «лени» уговаривает его не ехать. Четыре кадра нарисованы самой картинкой; в игру идут их вырезки `doubt_sock`/`doubt_face`/`doubt_fall`/`doubt_flat` в четырёх панелях той же сетки, чтобы баблы и проверки вёрстки жили в своих кадрах. Читается справа-сверху → слева-вниз.
- gen: ref, 832x1216
- time: morning
- refs: docs/locations/mansion/bedroom_bed.webp docs/locations/mansion/bedroom.webp docs/characters/owner/papik-dream-full.png docs/characters/owner/papik-dream-face.png
- prompt: A complete full-colour anime MANGA PAGE in the art style of the references (clean confident line art, soft painterly colouring), portrait, made of exactly FOUR panels with thin black panel borders and narrow white gutters, on white paper. The bedroom is exactly the bedroom of the first two images (the big four-poster double bed of dark walnut with the burgundy canopy and the burgundy bedspread, white sheets, olive-brown damask walls with white mouldings, tall windows with heavy dark-red curtains), Saturday MORNING: soft pale daylight from the windows, candles not lit. The man in every panel is {PAPIK}, barefoot, his black socks NOT on yet; the bed is a full-size double, he takes far less than half of its width (scale exactly as in the first image). PANEL A, the top strip across the whole width, the top 30% of the page: a wide shot, he sits on the edge of the bed in the middle of the frame, slumped, elbows on his knees, holding one black sock in his hand and staring at it blankly; lots of empty wall above him. PANEL B, the right half of the middle row: a close-up of his face and shoulders, half-closed tired eyes, a heavy deadpan look, a faint grey gloom shading and a single sweat drop beside his head; empty wall on the left and at the top of the panel. PANEL C, the left half of the middle row: he slowly tips over backwards onto the bed, still sitting at its edge, the sock still in his raised hand, thin black manga motion lines arcing behind his back and shoulders to show the slow fall; empty space at the top of the panel. PANEL D, the bottom strip across the whole width, the bottom 37% of the page: seen from above, he lies flat on his back across the burgundy bedspread, arms spread out, the sock lying on his chest, staring at the canopy with a defeated, guilty face; the left and upper right parts of the panel are bedspread and pillows with no face there. Only him in the room, nobody else, no creature, no shadow figure. {HANDS} No text, no letters, no numbers, no sound effects, no speech bubbles, no logos, no watermark.
- purpose: лень уговаривает его не ехать: сидит с носком → лицо → валится назад → лежит; в конце выбор «всё-таки еду / остаюсь»
- shows: носок в руке; он один в спальне; валится на кровать; лежит на спине

### doubt_sock
Кадр A: сидит на краю кровати с носком в руке.
- frozen: вырезка из `doubt_page` (x y w h 0.0397 0.0189 0.9195 0.3207), режется рукой по нарисованной рамке, не перерисовывается
- gen: closeup doubt_page 0.0397 0.0189 0.9195 0.3207
- time: morning
- prompt: the same as the first image
- purpose: «бляя, а может не надо…» — он уже сомневается
- papik: 0.50 0.20
- avoid: 0.44 0.12 0.12 0.20

### doubt_face
Кадр B: его лицо крупно, тяжёлый взгляд, капля пота.
- frozen: вырезка из `doubt_page` (x y w h 0.5505 0.3594 0.4087 0.3043), режется рукой по нарисованной рамке, не перерисовывается
- gen: closeup doubt_page 0.5505 0.3594 0.4087 0.3043
- time: morning
- prompt: the same as the first image
- purpose: ему лень: лицо
- papik: 0.42 0.40
- avoid: 0.15 0.18 0.62 0.52

### doubt_fall
Кадр C: валится назад на кровать с носком в поднятой руке, линии движения.
- frozen: вырезка из `doubt_page` (x y w h 0.0397 0.3594 0.4892 0.3043), режется рукой по нарисованной рамке, не перерисовывается
- gen: closeup doubt_page 0.0397 0.3594 0.4892 0.3043
- time: morning
- prompt: the same as the first image
- purpose: сдаётся: падает на кровать
- papik: 0.30 0.48
- avoid: 0.18 0.30 0.17 0.20

### doubt_flat
Кадр D: лежит на спине поперёк покрывала, смотрит в балдахин.
- frozen: вырезка из `doubt_page` (x y w h 0.0397 0.6834 0.9195 0.2977), режется рукой по нарисованной рамке, не перерисовывается
- gen: closeup doubt_page 0.0397 0.6834 0.9195 0.2977
- time: morning
- prompt: the same as the first image
- purpose: лежит: последний шанс встать — выбор
- papik: 0.75 0.27
- avoid: 0.69 0.07 0.14 0.30

## 6.0б Сборы (кликер «лень», `02_world/02_workshop/Morning.cpp`)

«да, собираемся, выходим» — и у входной двери его накрывает. Мини-игра `kn::clicker`: между ним и дверью встаёт белый
громила из мема «bigger fish» (стиль-референс `docs/characters/foes/bigger-fish-ref.webp`), на нём движок пишет «лень».
Фон — холл к входу; громилу движок рисует поверх, по центру, у двери. Куня ждёт у двери справа.

### clicker_hall
Фон кликера и кадр его мыслей перед боем: холл к входу, Папик маленький, со спины, слева внизу (как Безос в меме), Куня у двери справа. Середина кадра пустая: там встаёт громила.
- gen: ref, 1216x832
- time: morning
- refs: docs/locations/mansion/hall_reverse.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} Exactly the entrance hall of the first image, the same camera angle towards the entrance: the dark green double front door with the arched fanlight in the middle, an arched window on each side, the checkerboard marble floor, the staircase on the left, the gilt mirror and the white double door on the right, the grandfather clock at the right edge. Saturday MORNING: soft pale daylight through the arched windows and the fanlight, candles not lit. In the lower LEFT corner, close to the camera and seen from BEHIND, from the waist up, small in the frame: {PAPIK}, dark sneakers on, his shoulders slumped, his head a little down, standing still and facing the front door far ahead, not moving. Beside the front door, on the RIGHT of it, small in the distance, full body: {KUNI}, waiting by the door with her arms crossed, her face towards him, a knowing look. The middle of the hall between him and the door is empty floor: nobody stands there. {HANDS} {NOTEXT}
- purpose: фон кликера (громила по центру) и его мысли у двери
- shows: он со спины слева внизу; Куня у двери справа; середина пустая
- papik: 0.16 0.62
- kuni: 0.62 0.47
- avoid: 0.40 0.30 0.20 0.45

### clicker_hall_empty
Фон самого кликера: `clicker_hall` без Папика и Куни. Их движок рисует вырезками поверх (`ClickerArgs::hero`/`witness`), иначе в вертикальном окне фон обрезается по бокам и их не видно (автор 2026-11-24).
Сделан вручную: openrouter (gemini) правкой `data/img/ch4/clicker_hall.webp`, сжат до 1216x832.
- frozen: hand-made (openrouter edit of clicker_hall: both people removed)
- gen: ref, 1216x832
- time: morning
- refs: data/img/ch4/clicker_hall.webp
- prompt: Edit: remove both people from this image: the man in the lower left corner seen from behind, and the catgirl maid standing by the front door on the right. Paint in what is behind them so the hall looks empty and untouched: the staircase with its railing and steps on the left, the checkerboard marble floor, the wall and the door frame on the right. Keep EVERYTHING else exactly the same: the same camera, the same composition, the same daylight lighting, the same drawing style, the same colours. Nobody in the image. No text.

### clicker_papik
Папик из `clicker_hall` на гринскрине, со спины, тот же свет. Кроп `(0,200,420,832)` арта (с запасом над головой: с `(0,300,…)` её срезало) → gemini → `art/base/ch4/clicker_papik_green.webp` → `python3 -I tools/art/chroma_key.py --keep-frame art/base/ch4/clicker_papik_green.webp data/img/ch4/clicker_papik.webp 1200` (холст не обрезается: на нём же кадры удара `clicker_papik_punch_right` и `clicker_papik_punch_left`).
- frozen: hand-made (crop of clicker_hall + openrouter green screen + tools/art/chroma_key.py --keep-frame)
- gen: ref, 832x1216
- time: none
- refs: data/img/ch4/clicker_hall.webp
- prompt: Edit: keep only the man seen from behind in this picture (brown hair, black shirt, black trousers), and replace the WHOLE background (staircase, railing, wall, floor, everything around him) with a completely flat pure green #00FF00 colour, edge to edge. The man stays exactly the same: same pose, same size and position in the frame, his whole head and hair with green space above it, cut at the bottom edge as now, same clothes, same soft daylight shading, same drawing style. No ground shadow. No text.

### clicker_papik_punch_right
Кадр удара: правый кулак вперёд, к громиле (левой он бьёт прочь от него, тот вариант отброшен). Правкой `art/base/ch4/clicker_papik_green.webp`, тот же холст; вторым проходом (с `docs/characters/owner/papik-dream-full.png`) толстый серебряный браслет на правой заменён тонкой золотой цепочкой по канону: `python3 -I tools/art/chroma_key.py --keep-frame art/base/ch4/clicker_papik_punch_right_green.webp data/img/ch4/clicker_papik_punch_right.webp 1200`.
- frozen: hand-made (openrouter edit of the green clicker_papik + tools/art/chroma_key.py --keep-frame)
- gen: ref, 832x1216
- time: none
- refs: art/base/ch4/clicker_papik_green.webp
- prompt: Edit: the same man, still seen from BEHIND, now throws a hard straight punch forward with his RIGHT fist, into the distance away from the viewer: his right arm fully extended forward and up at shoulder height, fist clenched, the shoulder pushed forward, his torso twisted into the blow, the other arm pulled back with the fist by his chest. Keep exactly the same man: the same brown hair, black shirt with rolled-up sleeves, black trousers, watch and bracelet, the same soft daylight shading, the same anime drawing style, the same size and the same place in the frame, his whole head with green space above it, cut at the bottom edge as now. Background stays completely flat pure green #00FF00, edge to edge. No motion lines, no text.

### clicker_papik_punch_left
Удар левой (ЛКМ или тап по левой половине окна, автор 2026-11-25): тот же удар, что `clicker_papik_punch_right`, в того же громилу (вправо вверх), только левым кулаком: кросс через корпус, левая рука с часами от левого плеча под головой, кулак справа от головы; правая в блоке у груди, на ней золотая цепочка (канон: часы на левой, цепочка на правой). Зеркало удара правой автор отверг: левый кулак бил влево, мимо громилы. Gemini (flash и pro) кросс со спины не держит: часы переезжают на руку из правого плеча, вырастает третья рука; вышло у `openai/gpt-5.4-image-2` с первого раза. Ответ 1664x2496 растянут до высоты 2528 (1685 px), он сразу совпал с `clicker_papik_punch_right` по макушке и брюкам; дополнен зелёным справа до 1696x2528: `python3 -I tools/art/chroma_key.py --keep-frame art/base/ch4/clicker_papik_punch_left_green.webp data/img/ch4/clicker_papik_punch_left.webp 1200`.
- frozen: hand-made (openrouter openai/gpt-5.4-image-2 edit of the green clicker_papik_punch_right + tools/art/chroma_key.py --keep-frame)
- gen: ref, 832x1216
- time: none
- refs: art/base/ch4/clicker_papik_punch_right_green.webp art/base/ch4/clicker_papik_green.webp
- prompt: Edit the FIRST image. It shows a man seen from behind throwing a straight punch with his RIGHT fist at a target that is ahead of him and to the right of the picture. Redraw the SAME moment of the fight but with the OTHER hand: he now throws the straight punch with his LEFT fist at the SAME target (ahead and to the upper right of the picture, exactly where the right fist is now), like a boxer's cross. Anatomy, seen from behind: his torso rotates to the right, so his LEFT shoulder blade moves toward the middle of his back and forward; the LEFT upper arm starts at his LEFT shoulder (left side of his back) and goes diagonally up and to the right, passing just under / behind his head; the forearm and the clenched LEFT fist stick out on the RIGHT side of his head at shoulder height, pointing to the upper right, and on that LEFT wrist there is a silver wristwatch on a silver metal link bracelet (see the second image). His RIGHT arm is now pulled back in a guard: bent at the elbow, the elbow down by his right side, the right fist up near his right cheek, and on the RIGHT wrist the thin gold chain bracelet. Exactly two arms and two hands, no extra arm. Keep the same man: brown hair and haircut, black shirt with rolled-up sleeves, gold chain at the neck, black trousers, the same soft daylight shading, the same anime drawing style, the same size and place in the frame, cut at the bottom edge as now. Background completely flat pure green #00FF00, edge to edge. No motion lines, no text.

### clicker_kuni
Куня у двери из `clicker_hall` на гринскрине (весь кадр целиком gemini не пропускает: IMAGE_SAFETY). Кроп `(700,180,960,640)` арта → gemini → `art/base/ch4/clicker_kuni_green.webp` → `python3 -I tools/art/chroma_key.py --largest art/base/ch4/clicker_kuni_green.webp data/img/ch4/clicker_kuni.webp 1000`.
- frozen: hand-made (crop of clicker_hall + openrouter green screen + tools/art/chroma_key.py)
- gen: ref, 832x1216
- time: none
- refs: data/img/ch4/clicker_hall.webp
- prompt: Edit: keep only the anime character in this picture, the one in the black-and-white housekeeper uniform with cat ears standing with crossed arms, and replace the whole background (door, wall, floor, windows) with a completely flat pure green #00FF00 colour. The character stays exactly the same: same pose, same proportions, same outfit, same face, same soft daylight shading, same drawing style, the whole figure from head to shoes, centred, filling the height of the image with a small margin. No ground shadow. No text.

### hall_door_kuni
Она у входной двери, руки скрещены: «так, я знаю этот взгляд…» перед боем и «молодец. я в тебя верила.» после.
- gen: ref, 1216x832
- time: morning
- refs: docs/locations/mansion/hall_reverse.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} Medium shot, waist up, of {KUNI} standing right beside the dark green double front door of the entrance hall from the first image (the green door and an arched window behind her on the left, soft pale MORNING daylight, candles not lit). Her arms crossed over her white apron, her head tilted, one eyebrow raised, a small knowing smirk with the little fang showing, ears pricked forward, tail curled behind her: she knows exactly what he is about to say. She looks at the viewer (at him). Her face large and clearly visible in the right half of the frame, the left half the green door. {HANDS} {NOTEXT}
- purpose: её подъёб у двери, её лицо крупно
- shows: Куня у зелёной двери, руки скрещены, ухмылка
- kuni: 0.62 0.3
- avoid: 0.48 0.12 0.28 0.4

### hall_door_kuni_stone
«Не. Не сегодня.» — она секунду смотрит на него с каменным лицом и уходит: «пизда рулю.»
- gen: edit hall_door_kuni
- time: morning
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Keep the door, the light, her uniform, hair colour and her crossed arms exactly as they are. Change only her face and ears: a flat stony expressionless face, eyes half-lidded and cold, mouth a straight thin line, no smile, no fang, ears turned back and flat, a faint dark gloom shading over the top of her face. Her hair stays exactly the same dark navy-blue with sky-blue ends. {NOTEXT}
- purpose: её каменное лицо после слива
- shows: Куня у зелёной двери с каменным лицом, уши прижаты
- kuni: 0.62 0.3
- avoid: 0.48 0.12 0.28 0.4

### foe_laziness
«лень»: белый громила из мема «bigger fish» в маске маньяка, с битой с гвоздями на плече. Вырезка поверх `clicker_hall`, надпись «лень» рисует движок (переводится).
Сделан вручную: openrouter (gemini) по `docs/characters/foes/bigger-fish-ref.webp` на зелёном фоне (`art/base/ch4/foe_laziness_green.webp`), вырезан `python3 -I tools/art/chroma_key.py <green> data/img/ch4/foe_laziness.webp 1200`.
- frozen: hand-made (green background + tools/art/chroma_key.py cutout: the white brute would be eaten by the white floodfill of `cutout`)
- gen: ref, 832x1216
- time: none
- refs: docs/characters/foes/bigger-fish-ref.webp
- prompt: Draw one new character in exactly the crude simple web-comic meme style of the reference image: thick wobbly black outlines, flat pure white body with light grey shading, no colour on the body. A huge hulking menacing muscular brute, full body, standing facing the viewer slightly turned, legs apart, absurdly big shoulders and arms, tiny waist, the same white featureless skin as the brutes in the reference. On his face he wears a creepy cracked white maniac hockey-style mask with dark eye holes and black streaks running down from the eyes, held by two dark straps around his head. With his right hand he rests a big wooden baseball bat studded with nails on his shoulder, the bat lying across his shoulder behind his head, threatening, as if to say you are going to get beaten. His left fist clenched at his side. The whole figure fits inside the image with margin on all sides, nothing cut off. Background: completely flat pure green #00FF00, no shadow on the ground, no floor, nothing else. No text, no letters, no labels, no speech bubbles, no panel borders.

### foe_laziness_windup
Время вышло: бита прямо вверх над головой, обеими руками — первый кадр замаха (ClickerArgs::swing).
Сделан вручную, как `foe_laziness`: openrouter (gemini) правкой `art/base/ch4/foe_laziness_green.webp` (второй проход убирал «призраки» биты по бокам — не убрал), вырезан `python3 -I tools/art/chroma_key.py --largest art/base/ch4/foe_laziness_windup_green.webp data/img/ch4/foe_laziness_windup.webp 1200` (`--largest` срезает призраков).
- frozen: hand-made (green background + tools/art/chroma_key.py --largest cutout)
- gen: ref, 832x1216
- refs: art/base/ch4/foe_laziness_green.webp
- time: none
- prompt: Edit: the brute raises the nailed bat STRAIGHT UP HIGH ABOVE HIS HEAD with BOTH hands gripping the handle together, both arms fully stretched upwards, the bat pointing to the sky vertically above him, like a lumberjack about to chop down with all his force onto the viewer. Chest puffed out, leaning back slightly, legs planted wide, facing the viewer. Keep exactly the same character: crude web-comic meme style, thick wobbly black outlines, flat white body with light grey shading, the same cracked white maniac hockey mask with black streaks and straps, the same wooden bat studded with nails. Background completely flat pure green #00FF00, no shadow, no floor. The whole figure and the whole bat fit inside the image with margin above the bat, nothing cut off. No text, no motion lines.

### foe_laziness_swing
Второй кадр: бита идёт вниз, на тебя.
Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/ch4/foe_laziness_swing_green.webp data/img/ch4/foe_laziness_swing.webp 1200`.
- frozen: hand-made (green background + tools/art/chroma_key.py --largest cutout)
- gen: ref, 832x1216
- refs: art/base/ch4/foe_laziness_green.webp
- time: none
- prompt: Edit: the brute is mid-SWING: the nailed bat swings down and forward towards the viewer in a big arc, held in both hands, the bat now in front of his body at chest height, the end of the bat big and close to the viewer from foreshortening, his body twisted into the blow, leaning forward towards the viewer, mask glaring at the viewer. Keep exactly the same character as in the input image: the same crude web-comic meme style, thick wobbly black outlines, flat white body with light grey shading, the same cracked white maniac hockey mask with black streaks and straps, the same wooden bat studded with nails. Background stays completely flat pure green #00FF00, no shadow, no floor. The whole figure and the whole bat fit inside the image, nothing cut off. No text, no letters, no speech bubbles, no motion lines, no panel borders.

### foe_laziness_impact
Удар: гвозди биты тебе в лицо, сразу за этим — белая вспышка, тряска и чёрный экран (движок).
Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/ch4/foe_laziness_impact_green.webp data/img/ch4/foe_laziness_impact.webp 1200`.
- frozen: hand-made (green background + tools/art/chroma_key.py --largest cutout)
- gen: ref, 832x1216
- refs: art/base/ch4/foe_laziness_green.webp
- time: none
- prompt: Edit: the moment of IMPACT, seen from the victim's point of view: the end of the nailed bat is huge in the foreground, filling the lower and middle part of the image, the nails pointing straight at the viewer, extreme foreshortening; behind it the brute leans in fully towards the viewer, both hands on the bat, his masked face close behind the bat. Keep exactly the same character as in the input image: the same crude web-comic meme style, thick wobbly black outlines, flat white body with light grey shading, the same cracked white maniac hockey mask with black streaks and straps, the same wooden bat studded with nails. Background stays completely flat pure green #00FF00, no shadow, no floor. The whole figure and the whole bat fit inside the image, nothing cut off. No text, no letters, no speech bubbles, no motion lines, no panel borders.

## 4.4 Кружок

### sister_door
«Завтра меня до вечера не будет. К сестре, в мастерскую.» — «ага, «к сестре». конечно.» (4 Sister, after the Nika call): he opens the door she stood at, she hears «сестра» after the Mei day and decides «я с тобой». Shown, not told after the fact (author).
- gen: edit light_under_door
- refs: docs/characters/kuni/kuni-face.png docs/characters/owner/papik-dream-full.png docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} Keep the dark corridor, the runner, the walls, the moonlight and the girl's uniform as they are. Change only this: the white panelled bedroom door on the left is now wide open, warm lamp light spills from the room onto the parquet, and {PAPIK} stands just outside the open doorway, in the right half of the frame, holding his phone loosely in his LEFT hand at his side, tired, looking at her. He is a grown man of about thirty, NOT a teenager: his face exactly like the face reference (the third reference image): a defined angular jaw, high cheekbones, straight nose, adult masculine features, slightly sunken tired eyes, a hint of stubble; broad adult shoulders, taller than her by more than a head. The catgirl maid ({KUNI}) now stands closer to him in the left half of the frame, turned towards him, her face clearly visible: arms crossed over her apron, chin up, eyes narrowed in jealous suspicion, a small tight smile, ears pricked forward, the tail stiff and twitching. Both figures larger in the frame, medium shot, faces clearly visible. {HANDS} {NOTEXT} {IPHONE}
- shows: дверь его спальни открыта, он в проёме с телефоном, Куня в коридоре со скрещёнными руками, ревниво щурится
- time: night
- avoid: 0.26 0.33 0.18 0.13; 0.58 0.22 0.18 0.16
- papik: 0.67 0.3
- kuni: 0.35 0.38

### workshop
- gen: ref, 1216x832
- time: day
- refs: docs/locations/workshop/workshop.webp docs/characters/irina/irina-full.png docs/characters/irina/irina-face.png docs/characters/yara/yara-full.png
- prompt: New panel for the same anime manga. {STYLE} Saturday in exactly the airbrush workshop from the first image, the same camera angle from the entrance: Irina's long workbench with spray guns and respirators on hooks on the left, the grey-primered car hood on the paint stand in the centre, the compressor with the red hose, the small table with the blue metallic helmet, the lamp on an arm and the stencil board on the right, cold fluorescent light, paint-splattered concrete floor. In the left foreground, big and close to the camera, waist up, stands the woman from the second and third images ({IRINA}; {IRINA_WORK}), looking towards the camera with a tired wry half-smile. Far in the background on the right, very small and easy to miss, at the helmet table, sits a young woman with a messy black bun in charcoal coveralls with the sleeves tied at the waist, bent over the helmet with an airbrush, exactly the girl from the fourth image. She must stay small and unimportant in the frame. {NOTEXT}
- avoid: 0.02 0.05 0.36 0.60; 0.74 0.34 0.12 0.24
- irina: 0.27 0.30
- yara: 0.80 0.44

### irina_who_bow
Base of `irina_who`: the frame with a black bow cuff on Kuni's wrist (canon: bare forearms, no cuffs, docs/characters/kuni).
- gen: ref, 1216x832
- time: day
- refs: docs/locations/workshop/workshop.webp docs/characters/irina/irina-full.png docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} Inside the airbrush workshop from the first image (the workbench with tools behind, cold fluorescent light, paint-splattered concrete floor). On the left, the woman from the second image ({IRINA}; {IRINA_WORK}; exactly her hairstyle from the second image: hair not tied back, the shaved left temple and the braid over her right shoulder; the coveralls bright burnt orange, NOT dark, NOT navy; nothing hanging around her neck) stands with her arms crossed, frowning and looking down at the girl in front of her with open disbelief. She is turned towards the catgirl on the right, so we see the RIGHT side of her head: the long hair swept over it into the braid that hangs over her right shoulder in front; her shaved LEFT temple is on the far side of her head, away from us, and shows only as a sliver at the back. On the right, {KUNI} stands straight with her hands folded on her apron, chin up, calm and a little proud, looking up at the woman. The catgirl is noticeably shorter. Both shown from the knees up, faces clearly visible. The same girl as in the third and fourth images. {NOTEXT}
- avoid: 0.10 0.04 0.32 0.42; 0.58 0.18 0.28 0.38
- irina: 0.37 0.20
- kuni: 0.68 0.33

### irina_who
- gen: edit irina_who_bow
- time: day
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} Keep both women exactly as they are: the woman on the left (her face, frown, braid, orange coveralls, crossed arms), the catgirl maid on the right (her face, her dark navy-blue hair with sky-blue ends, ears, choker with the bell, the black bow on her chest, apron, dress, tail, pose), the workshop and the framing exactly as they are. Change only the catgirl's wrists: remove the black ribbon bow cuff from her wrist, so both her forearms and wrists are bare skin down to the hands, exactly like the bare forearms of the girl in the second image (short puffed sleeves with a white frill at the shoulders, NO wrist cuffs, NO bows or ribbons on the wrists). {NOTEXT}
- purpose: у Куни голые предплечья без манжет (канон docs/characters/kuni); база с бантиком на запястье — art/base/ch4/irina_who_bow.webp
- shows: Ирина и Куня в мастерской, у Куни голые запястья
- avoid: 0.10 0.04 0.32 0.42; 0.58 0.18 0.28 0.38
- irina: 0.37 0.20
- kuni: 0.68 0.33

### workshop_kuni
- gen: edit workshop
- time: day
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Keep the workshop, the woman in the left foreground (her face, pose and coveralls), the grey car hood on its stand, the tiny girl at the helmet table far in the background on the right and the framing exactly as they are. Add only this: the petite catgirl maid from the second and third images ({KUNI}) stands in the middle ground just to the right of the grey car hood, full body, smaller than the woman because she is further away, her hands folded on her white apron, bare forearms and bare wrists (NO wrist cuffs, no bows on the wrists), chin up, looking sideways at the woman with narrowed suspicious eyes, ears pricked forward, her tail held stiff behind her. Her face clearly visible. She is the visitor here: she has never been in this workshop. The girl at the helmet table stays small and unimportant. {NOTEXT}
- shows: Куня в мастерской, подозрительно смотрит на Ирину
- avoid: 0.16 0.18 0.20 0.30; 0.62 0.28 0.11 0.18; 0.76 0.38 0.08 0.14
- irina: 0.27 0.30
- yara: 0.80 0.45
- kuni: 0.67 0.36

### papik_hood
4.4 «Капот я крашу третий месяц…»: his thought on his own face. On the hood alone (and next to Irina's frame) it was read as hers three waves running (w1-C, w2-C, w3-C).
- gen: ref, 1216x832
- refs: docs/locations/workshop/workshop.webp docs/characters/owner/papik-dream-face.png docs/characters/owner/papik-dream-full.png workshop
- prompt: New panel for the same anime manga. {STYLE} Saturday in exactly the airbrush workshop from the first image (cold fluorescent light, paint-splattered concrete floor, the compressor with the red hose, the workbench with respirators on hooks behind). Medium close shot, waist up: {PAPIK_SHIRT} He stands alone in front of the grey-primered car hood standing upright on its paint stand (the hood fills the right part of the frame), his face in three-quarter view on the left of the frame, clearly visible and large, looking at the hood with a quiet tired half-smile, as if he does not want to finish it. Both his hands are pushed into the front pockets of his trousers. Nobody else in the frame. {NOTEXT}
- define PAPIK_SHIRT: the slim young man from the second and third images (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, warm dark brown eyes, calm thoughtful face; black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, thin forearms, a thin plain gold chain necklace with NO pendant, a silver steel wristwatch on his LEFT wrist.
- purpose: его мысль про капот на его лице, а не на пустом капоте рядом с Ириной
- shows: он один у капота
- avoid: 0.26 0.06 0.20 0.36; 0.60 0.25 0.38 0.65
- papik: 0.36 0.27
- time: day

## 4.5 Яра

### papik_paints
- gen: edit papik_hood
- refs: irina_paint_back
- prompt: {EDIT_STYLE} Keep the workshop, the grey car hood on its stand, the man's face, hair, black shirt and gold chain exactly as they are. Change only his pose: he is painting the hood, badly. In his RIGHT hand (the near arm, frame left, a very thin gold chain bracelet on that wrist) he holds a slim pen-sized metal AIRBRUSH exactly like the one in the second image, with a tiny paint cup on top and a thin black air hose hanging from its back end; his arm is stretched out, the airbrush held far too far from the metal, about half a metre away, and a wide cloudy puff of thin grey mist drifts and misses the hood. His face is still clearly visible in three-quarter view, a little tense and unsure, concentrating, brows slightly drawn. His left hand hangs at his side. {HANDS} {NOTEXT}
- purpose: «Красит. Плохо: далеко от металла» — его кадр перед уроком Яры
- shows: аэрограф в его правой руке далеко от капота; облако мимо
- avoid: 0.26 0.06 0.20 0.30; 0.62 0.25 0.36 0.60
- papik: 0.36 0.24
- time: day

### yara_steps_in
4.5: the lesson is hers from the first frame: she walks over from her table and her hand lands on his (w3-C, п. 1: «Чужая рука» next to Irina's frame read as Irina's).
- gen: edit papik_paints
- refs: docs/characters/yara/yara-face.png docs/characters/yara/yara-full.png
- prompt: {EDIT_STYLE} Keep the workshop, the grey car hood on its stand, the man (his face, hair, black shirt, his outstretched right arm with the airbrush and the gold bracelet) exactly as they are. Add only this: the young woman from the second and third images has just walked over from her helmet table and stepped in close beside him, between his outstretched arm and the hood, slightly behind his hand: {YARA_DESC} She is seen from the waist up, her face clearly visible in three-quarter view, calm and matter-of-fact, eyes on the hood, not on him; she reaches out her paint-stained right hand towards the back of his hand on the airbrush, about to lay it on top. He has not noticed her yet. The same girl as in the second and third images. {HANDS} {NOTEXT}
- purpose: Яра подходит от своего стола и кладёт руку поверх его: урок читается как её, до крупного плана рук
- shows: Яра рядом с ним у капота; её рука в краске на его руке
- avoid: 0.26 0.06 0.18 0.30; 0.48 0.10 0.16 0.24; 0.46 0.36 0.14 0.16
- papik: 0.36 0.24
- yara: 0.56 0.25
- time: day

### hand_over_hand
«Её рука ложится поверх его. Пальцы в краске, тёплые.» (4 Yara): the hood from papik_paints, the panel before it, standing upright on its easel (author: the old one showed a whole car from nowhere).
- gen: edit papik_paints
- refs: docs/characters/yara/yara-full.png
- prompt: {EDIT_STYLE} Make a close-up of the same moment from the first image: the camera moves in on his RIGHT hand with the airbrush and the same matte grey car hood that stands UPRIGHT, vertical, on its metal easel stand (only the loose hood on the stand, as in the first image: no car, no car body, no wheels). His hand with the thin gold chain bracelet and the rolled black sleeve holds the airbrush now close to the vertical hood surface. A young woman's hand (the girl from the second image) comes in from the top right and rests over the back of his hand, her fingers gently pressing his fingers and moving the airbrush closer to the metal; her fingers are stained with blue and red paint, short nails, a smear of blue paint on her knuckles, the end of a charcoal coverall sleeve. A fine mist of paint between the nozzle and the metal. The same workshop behind, the same cold light. {HANDS} Two hands only, ten fingers total, clearly separate and readable. {NOTEXT}
- shows: капот вертикально на стойке, его рука с аэрографом, её рука в краске поверх; без машины
- avoid: 0.42 0.14 0.48 0.58
- time: day

### yara_helmet
- gen: ref, 1216x832
- time: day
- refs: docs/characters/yara/yara-face.png docs/characters/yara/yara-full.png docs/locations/workshop/workshop.webp
- prompt: New panel for the same anime manga. {STYLE} Medium close shot at the small helmet table on the right side of the workshop from the third image: the lamp on its arm lights the table, the stencil board on the wall. {YARA_DESC} She sits bent over a blue metallic motorcycle helmet on a stand, airbrush in her right hand, eyes down on her work, focused, calm, a little dust in her hair. Her face is clearly visible in three-quarter view. The same girl as in the first two images. {HANDS} {NOTEXT}
- define YARA_DESC: a 21-year-old woman, black hair in a messy high bun with loose strands and pale sanding dust, dark brown calm attentive eyes, faint freckles, no makeup, serious straight mouth, a smudge of blue paint on her cheek, charcoal-grey work coveralls with the top half down and the sleeves tied around the waist over a black t-shirt, hands stained with blue and red paint.
- avoid: 0.30 0.05 0.34 0.50; 0.50 0.22 0.12 0.21
- yara: 0.55 0.35

### yara_blow
- gen: edit yara_helmet
- prompt: {EDIT_STYLE} Keep the workshop table, the lamp, the stencil board, the blue metallic helmet and the woman (her face, bun, coveralls, paint-stained hands) as they are. Change only her action: she has put the airbrush down on the table; she holds the helmet on its stand with both paint-stained hands and turns it under the lamp, leaning in close, lips pursed, gently blowing on the fresh paint (a few small wisps of breath lines), eyes narrowed on the shine of the metal. Her face clearly visible in three-quarter view. {HANDS} {NOTEXT}
- purpose: «дует на краску, крутит его под лампой»: другой кадр, не тот же `yara_helmet` три страницы подряд (w3-C, п. 7)
- shows: она дует на краску; крутит шлем
- avoid: 0.46 0.10 0.22 0.36; 0.22 0.42 0.26 0.46
- yara: 0.55 0.34
- time: day

### yara_asks
- gen: edit yara_helmet
- prompt: {EDIT_STYLE} Keep the workshop table, the lamp, the stencil board, the blue metallic helmet and the woman (her face, bun, coveralls, paint-stained hands, the airbrush in her right hand) as they are. Change only her head and eyes: she has lifted her head from the helmet and looks to the left, out of the frame, towards someone standing there, her mouth slightly open, speaking a short question, her face clearly visible, calm, serious, a small hopeful tension in her brows, as if asking for something she really wants. {HANDS} {NOTEXT}
- purpose: «ирин. можно я завтра бокс возьму? своё доделать.» — Яра хочет своё (w3-C, приоритет 2); не поднимая головы от шлема
- shows: Яра у шлема, говорит
- avoid: 0.46 0.10 0.22 0.36; 0.22 0.42 0.26 0.46
- yara: 0.55 0.34
- time: day

### shy_doubts
Страница «Заговорить с ней» целиком одной картинкой (автор 2026-11-25: «фулл пейдж с его сомнениями», шаблон — `lazy_wakes`): ч/б тушь, он в мастерской косится на Яру → воображаемое: она морщится («крип») → он спотыкается о шланг, краска летит в неё («что-то пойдёт не так») → заикается, глаза-спирали → реальный он хлопает себя по щекам («я же взрослый») → внизу мечта-чиби: он и Яра легко бьются кулачками, а реальный он маленький вздыхает под тучкой («если бы она была парнем…»; автор 2026-11-26: бородатый мужик убран). Вёрстку нарисовала картинка, движок кладёт только мысли.
- frozen: основа — вариант v3 openrouter, мечта внизу и пятна на колене Яры правлены edit-ом (бородатый вариант: art/base/ch4/shy_doubts_bearded_guy.webp), не перегенерируется
- gen: ref, 1696x2528
- time: day
- refs: lazy_wakes docs/characters/owner/papik-dream-full.png docs/characters/owner/papik-dream-face.png docs/locations/workshop/workshop.webp docs/characters/yara/yara-face.png docs/characters/yara/yara-full.png
- prompt: A complete black and white MANGA PAGE in exactly the ink style of the first image (heavy solid black ink, clean line art, grey screentone, only his hair keeps its dark chestnut-brown tint), portrait, read from the top right to the bottom left. It shows the anxious inner monologue of the man from the second and third images (short dark chestnut-brown hair, brown eyes, black shirt with rolled-up sleeves, thin gold chain, silver wristwatch), standing in an airbrush workshop (the workshop of the fourth image), trying to find the courage to go and talk to a young woman: the woman of the fifth and sixth images (black hair in a messy high bun, charcoal-grey coveralls with the top half down and the sleeves tied at the waist over a black t-shirt), who sits at her small table with a helmet and does not notice him. SIX panels: 1) top strip across the whole width: the real scene, he stands frozen by the car hood holding an airbrush, glancing sideways at her far away at her helmet table, a single sweat drop on his temple. 2) middle row, right: an IMAGINED panel with a wavy cloud-like border and a grey screentone: she looks up at him and leans away in disgust, eyes narrowed, vertical gloom lines on her face, holding her helmet like a shield. 3) middle row, left: IMAGINED, wavy border: disaster, he trips over the red compressor hose, a jar of paint flies through the air towards her, motion lines, splashes. 4) third row, right: IMAGINED, wavy border: he stands in front of her stuttering, comically sweating buckets, spiral eyes, shaking motion lines around his head, she stares at him blankly. 5) third row, left: the real scene again, normal straight border: he slaps his own cheeks with both hands and straightens up, eyes closed, a calm grown-up determined face. 6) bottom strip across the whole width, frameless, IMAGINED with a soft cloud edge: a simple happy chibi daydream, him fist-bumping a burly bearded GUY in the same charcoal coveralls with the same messy bun, both grinning, easy and relaxed; in the lower left corner, the real him small, deflated, sighing, a gloom cloud over his head. Leave some empty white or flat grey space in every panel for speech balloons, away from the faces. No text, no letters, no numbers, no sound effects, no speech bubbles, no logos, no watermark.
- purpose: «Заговорить с ней» — он не идёт сразу: целая страница сомнений, потом выбор «всё-таки»
- shows: он в мастерской косится на Яру; воображаемые провалы; хлопает себя по щекам; мечта, где Яра — парень

### clicker_workshop
Фон кликера «соц. неловкость»: мастерская без людей (копия `docs/locations/workshop/workshop.webp`).
- frozen: copy of docs/locations/workshop/workshop.webp
- gen: ref, 1216x832
- time: day
- refs: docs/locations/workshop/workshop.webp
- prompt: the same as the first image

### foe_awkward
«соц. неловкость»: белый громила из мема «bigger fish» (родня `foe_laziness`) с застывшей натужной улыбкой, вытаращенными глазами, каплями пота и крошечной бабочкой, машет ладошкой. Вырезка поверх `clicker_workshop`, надпись рисует движок.
Сделан вручную: openrouter (gemini) по `docs/characters/foes/bigger-fish-ref.webp` на зелёном (`art/base/ch4/foe_awkward_green.webp`), вырезан `python3 -I tools/art/chroma_key.py --largest art/base/ch4/foe_awkward_green.webp data/img/ch4/foe_awkward.webp 1200`.
- frozen: hand-made (green background + tools/art/chroma_key.py --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: docs/characters/foes/bigger-fish-ref.webp
- prompt: Draw one new character in exactly the crude simple web-comic meme style of the reference image: thick wobbly black outlines, flat pure white body with light grey shading, no colour on the body. A huge hulking muscular brute, full body, standing facing the viewer slightly turned, legs apart, absurdly big shoulders and arms, tiny waist, the same white featureless skin as the brutes in the reference. He embodies SOCIAL AWKWARDNESS: instead of a normal face he has a huge frozen forced cringe grin with too many clenched teeth, wide staring unblinking eyes with tiny pupils, big comic sweat drops flying off his head, one giant hand raised in a stiff awkward little wave, the other huge open hand at his side, palm forward, ready to slap. He wears a tiny too-small bow tie on his thick neck. The whole figure fits inside the image with margin on all sides, nothing cut off. Background: completely flat pure green #00FF00, no shadow on the ground, no floor, nothing else. No text, no letters, no labels, no speech bubbles, no panel borders.

### foe_awkward_windup
Время вышло: огромная ладонь вверх над головой — замах пощёчины.
Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/ch4/foe_awkward_windup_green.webp data/img/ch4/foe_awkward_windup.webp 1200`.
- frozen: hand-made (green background + tools/art/chroma_key.py --largest cutout)
- gen: ref, 832x1216
- refs: art/base/ch4/foe_awkward_green.webp
- time: none
- prompt: Edit: the brute raises his huge open RIGHT hand STRAIGHT UP HIGH above his head, palm open, fingers spread, arm fully stretched, about to deliver a giant slap down onto the viewer; chest puffed out, leaning back slightly, legs planted wide, facing the viewer, the grin even wider and more manic. Keep exactly the same character as in the input image: the same crude web-comic meme style, thick wobbly black outlines, flat white body with light grey shading, the same frozen forced cringe grin with clenched teeth, wide staring eyes, flying sweat drops and the tiny black bow tie. Background stays completely flat pure green #00FF00, no shadow, no floor. The whole figure fits inside the image, nothing cut off. No text, no letters, no speech bubbles, no motion lines, no panel borders.

### foe_awkward_swing
Второй кадр: ладонь идёт вниз, на тебя.
Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/ch4/foe_awkward_swing_green.webp data/img/ch4/foe_awkward_swing.webp 1200`.
- frozen: hand-made (green background + tools/art/chroma_key.py --largest cutout)
- gen: ref, 832x1216
- refs: art/base/ch4/foe_awkward_green.webp
- time: none
- prompt: Edit: the brute is mid-SLAP: his huge open palm swings down and forward towards the viewer in a big arc, the hand now in front of his body at chest height, big and close to the viewer from foreshortening, his body twisted into the blow, leaning forward, the cringe grin glaring at the viewer. Keep exactly the same character as in the input image: the same crude web-comic meme style, thick wobbly black outlines, flat white body with light grey shading, the same frozen forced cringe grin with clenched teeth, wide staring eyes, flying sweat drops and the tiny black bow tie. Background stays completely flat pure green #00FF00, no shadow, no floor. The whole figure fits inside the image, nothing cut off. No text, no letters, no speech bubbles, no motion lines, no panel borders.

### foe_awkward_impact
Удар: ладонь тебе в лицо, дальше белая вспышка и чёрный экран (движок).
Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/ch4/foe_awkward_impact_green.webp data/img/ch4/foe_awkward_impact.webp 1200`.
- frozen: hand-made (green background + tools/art/chroma_key.py --largest cutout)
- gen: ref, 832x1216
- refs: art/base/ch4/foe_awkward_green.webp
- time: none
- prompt: Edit: the moment of IMPACT, seen from the victim's point of view: his giant open palm is huge in the foreground, filling the lower and middle part of the image, fingers spread, coming straight at the viewer, extreme foreshortening; behind it the brute leans in fully towards the viewer, his manic sweaty grin close behind the hand. Keep exactly the same character as in the input image: the same crude web-comic meme style, thick wobbly black outlines, flat white body with light grey shading, the same frozen forced cringe grin with clenched teeth, wide staring eyes, flying sweat drops and the tiny black bow tie. Background stays completely flat pure green #00FF00, no shadow, no floor. The whole figure fits inside the image, nothing cut off. No text, no letters, no speech bubbles, no motion lines, no panel borders.

### helmet_ears_base
- gen: ref, 1216x832
- time: day
- refs: yara_helmet docs/characters/yara/yara-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up of the same blue metallic motorcycle helmet as in the first image, on its stand under the work lamp. A young woman's paint-stained hand (blue and red paint on the fingers, short nails) holds a thin paper stencil against the side of the helmet: the stencil has two cut-out pointed cat ears, and through them we see two small dark cat-ear shapes freshly sprayed on the blue metal. {HANDS} {NOTEXT}
- avoid: 0.25 0.20 0.50 0.60

### helmet_ears
- gen: edit helmet_ears_base
- time: day
- refs: yara_helmet docs/characters/yara/yara-full.png
- prompt: {EDIT_STYLE} Keep the helmet, its stand, the lamp light, the paper stencil and the woman's hand exactly where they are. Change only this: on the blue metallic helmet, right beside the stencil, there is already a finished pair of two clear pointed cat ears sprayed in pale sky-blue (an earlier pass through the same stencil), so the helmet clearly has cat ears; from the tip of one of these ears a single thin run of paint has dripped down the metal and dried there, a small, clearly visible mistake that nobody wiped off. Her fingers and knuckles are heavily stained with blue and red airbrush paint. {HANDS} {NOTEXT}
- purpose: ответ Яры «теперь он такой»: шлем с ушами, потёк, который она не стирает (подводка к 5.6 «перекрасить можно, сделать, что не было — нет»)
- shows: шлем с кошачьими ушами; потёк краски с уха; руки в краске
- avoid: 0.25 0.20 0.50 0.60

### kuni_shoulder
- gen: ref, 1216x832
- time: day
- refs: docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png helmet_ears docs/locations/workshop/workshop.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up in the airbrush workshop from the fourth image (cold fluorescent light, the workbench and the compressor out of focus behind). In the left foreground, very close to the camera and blurred, the shoulder and the back of the head of a man in a black shirt (his back to the camera, dark chestnut-brown hair). {KUNI} peeks out from behind his shoulder, her chin almost on it, staring past him to the right at the blue metallic helmet with the pale-blue cat ears from the third image (the helmet small and out of focus at the right edge). Her face is clearly visible in three-quarter view, sharp and in focus: deadpan and silent, eyes narrowed and fixed on the helmet, lips pressed together, her blue cat ears pricked forward and very still. Exactly the same girl, face, hair and maid uniform as in the first two images (short puffed black sleeves with a white frill at the shoulders, bare forearms, no cuffs). {NOTEXT}
- purpose: Куня молча смотрит на уши на чужом шлеме: ревность без слов (её же она назовёт ночью в интерлюдии III)
- shows: лицо Куни за его плечом; смотрит на шлем
- avoid: 0.45 0.12 0.25 0.40
- kuni: 0.58 0.32

### kuni_apron_hands
- gen: ref, 1024x1024
- time: none
- refs: docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Close-up of the white frilled apron of the maid girl from the reference, at waist height: her two small hands clench the apron fabric hard, crumpling it, knuckles tense. The black dress at the edges, the tip of her blue tail curled tight behind. Cold fluorescent workshop light, concrete wall out of focus. Only hands and apron, no face. {HANDS} {NOTEXT}
- avoid: 0.20 0.25 0.60 0.50

## 4.6 Ухабы

### car_lap_base
- gen: ref, 1216x832
- time: day
- refs: docs/locations/car/car.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} On the back seat of exactly the car from the first image (grey fabric upholstery, wet country road and overcast evening through the windows, grey soft light). {PAPIK} sits on the back seat, seen from the front-side, a little surprised, his hands lifted awkwardly. {KUNI} lies on her side across the seat with her head in his lap, cheek on his thigh, eyes closed, a tiny content smile, knees drawn up, her tail draped over the seat. Rain on the side window. The same girl as in the second and third images. {HANDS} {NOTEXT}
- avoid: 0.30 0.10 0.30 0.40; 0.30 0.45 0.40 0.30
- papik: 0.46 0.24
- kuni: 0.50 0.60

### car_lap
- gen: edit car_lap_base
- time: evening
- refs: docs/characters/kuni/kuni-face.png docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} Keep the car, the back seat, the rain on the windows, the man (his face, hair, clothes, gold chain, watch and bracelet), the sleeping catgirl and the framing exactly as they are. Change only two things. First, the light: it is a grey overcast EVENING now, dusk outside, the sky through the windows dark slate-blue and the fields dim, the interior of the car darker and bluish, soft low light, no daylight. Second, his hands: he no longer holds them up in the air; his left hand (with the silver watch) rests gently and openly on the top of her head, palm on her dark navy-blue hair between her cat ears, fingers relaxed in her hair, and his other hand lies loosely on his thigh; he looks down at her, a little surprised and soft. She keeps sleeping on his lap exactly as before, eyes closed, tiny content smile. {HANDS} {NOTEXT}
- shows: его рука лежит у неё на волосах; серый вечер
- avoid: 0.30 0.10 0.30 0.40; 0.30 0.45 0.40 0.30; 0.42 0.18 0.12 0.15; 0.44 0.60 0.12 0.14
- papik: 0.47 0.27
- kuni: 0.50 0.67

### car_back
- gen: edit car_lap
- time: evening
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Keep the car, the back seat, the rain on the window, the man (his face, clothes, watch and bracelet) and the framing exactly as they are; his hands rest on his knees now. Change only the catgirl: she no longer lies on his lap; she sits upright on the back seat beside him on the right side of the frame, her back against the seat, pulling the grey seat belt across her chest with one hand and clicking it into the buckle with the other, looking out of the side window away from him, silent and a little sulky, ears slightly lowered, her tail curled on the seat. Exactly the same girl and maid uniform as in the second and third images (short puffed black sleeves with a white frill at the shoulders, bare forearms, no cuffs). Her face clearly visible. {HANDS} {NOTEXT}
- shows: Куня сидит рядом, пристёгивается ремнём
- avoid: 0.38 0.08 0.18 0.30; 0.70 0.15 0.22 0.30
- papik: 0.47 0.20
- kuni: 0.81 0.27


### car_back_gloom
4.6 «Он сажает её обратно»: her face when she is seated back (w8 leftovers, ~p21 of ch4), the close-up under the seat-belt frame.
- gen: edit car_back
- time: evening
- prompt: {EDIT_STYLE} Keep the car, the back seat, the rain, the man and the catgirl in exactly the same places and poses, the seat belt in her hands. Change only her face and add a classic manga gloom effect on her: dark vertical hatching lines hanging down over the top of her head and her forehead, the upper half of her face in soft shadow; her lips pressed together in a small sulky pout, her eyes half-lidded and dull, looking out of the side window away from him; her cat ears drooping flat. His face stays as it is. Her hair keeps exactly its dark navy-blue colour with lighter sky-blue ends. {HANDS} {NOTEXT}
- shows: Куня надулась, мрачные штрихи над головой
- avoid: 0.38 0.08 0.18 0.30; 0.70 0.15 0.22 0.30
- papik: 0.47 0.20
- kuni: 0.81 0.27
### mirror_brow
4.6 «Ухабы»: Irina sees everything in the rear-view mirror (the brow beside «я сплю»); redrawn with her new look (2026-11-25).
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/car/car.webp docs/characters/irina/irina-face.png docs/characters/irina/irina-full.png
- prompt: New panel for the same anime manga. {STYLE} Bright anime style exactly like the Irina reference images: big glossy anime eyes, clean cel shading, NOT semi-realistic. Extreme close-up of the rear-view mirror in the middle of the windscreen of the car from the first image, a small plain round cardboard air freshener without any print hanging under it. A grey overcast EVENING, dusk: the wet road and the trees behind the windscreen dark slate-blue and dim, the sky dark bluish grey, the car interior dark and bluish, no daylight. In the wide mirror we see the upper half of the face of the driver, {IRINA}: her eyes, brows, the bridge of her nose and her hairline, looking back at the rear seat. Because it is a mirror, her shaved LEFT temple (short buzzed scalp, crisp edge, the small stud earring under it) is on the LEFT side of the mirror image, and the long chestnut hair swept over to the other side falls on the right of the mirror image towards where the braid starts. One eyebrow is raised high, sceptical and amused. Nothing below her nose is visible. {NOTEXT}
- avoid: 0.20 0.25 0.60 0.40
- irina: 0.50 0.40

### mirror_brow_down
4.6 «Отступить»: «он сажает её обратно» — the brow comes down, disappointed (replaces the narration «В зеркале бровь Ирины опускается. Разочарованно.»).
- gen: edit mirror_brow
- time: evening
- refs: docs/characters/irina/irina-face.png
- prompt: {EDIT_STYLE} Keep the rear-view mirror, the air freshener, the evening light, the framing and Irina's hair, shaved temple and earring in the mirror exactly as they are. Change only her expression: the raised eyebrow has come down, both brows now low and flat, slightly drawn together; her eyelids half-lowered, heavy and unimpressed, eyes looking away to the side of the road; a flat, bored, disappointed look of a big sister whose show just got cancelled. A small classic manga gloom effect: a few thin dark vertical lines hanging at the top of the mirror over her forehead. {NOTEXT}
- shows: Ирина в зеркале разочарованно опускает бровь
- avoid: 0.20 0.25 0.60 0.40
- irina: 0.50 0.40

## 4.7 Вечер

### fireplace
- gen: ref, 1216x832
- refs: docs/locations/mansion/living.webp docs/characters/kuni/kuni-shirt.png docs/characters/owner/papik-dream-full.png docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. {STYLE} Evening in exactly the living room from the first image: the white marble fireplace with a burning fire on the left, the old-gold velvet sofa facing the fire, the faded red-and-gold Persian rug, warm orange firelight and candles, dark rain on the tall windows. {PAPIK} sits relaxed on the sofa with a cup of tea, warm and content. On the rug in front of the fire sits {KUNI_HOME}, drying her damp hair with a white towel, her back half turned to him, firelight on her. On the middle of the marble mantelpiece lies the Bengal cat from the fourth image, eyes closed. {NOTEXT}
- define KUNI_HOME: the catgirl from the second image after a shower, in Papik's oversized plain black men's button-up shirt exactly as in the second image (buttoned up, far too big, long sleeves hanging past her hands, hem at mid-thigh, bare legs, bare feet; NOT the maid uniform): long damp dark navy-blue hair with lighter blue ends, blue cat ears, whiskers, the black choker with the small golden bell, blue tail
- time: evening
- has: cat kuni papik
- needs: fireplace_papik
- avoid: 0.68 0.15 0.22 0.40; 0.28 0.38 0.25 0.55; 0.05 0.12 0.22 0.15
- papik: 0.78 0.26
- kuni: 0.41 0.46
- cat: 0.17 0.22

### fireplace_lean
Романтическая лестница, ступень 4: почти-поцелуй у камина перед «Жаль не настоящая». Они не касаются друг друга.
- gen: edit fireplace
- refs: docs/characters/kuni/kuni-shirt.png docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} Change ONLY the poses of the two people. {PAPIK} has leaned forward off the sofa towards the girl, his elbows on his knees, the teacup set down, his face now close to hers (about one hand's width apart) and slightly above her; he looks at her face with a soft, held, very serious look. The girl on the rug has turned her WHOLE BODY towards him: she sits sideways in clear right-facing profile, her shoulders, chest and knees all pointing at him, her legs folded under her, her head natural on her neck in the same direction as her body (her head is NOT twisted back over her shoulder, her back is NOT towards the camera). She has stopped drying her hair: the white towel rests on her damp hair, she has turned her face up to him, her eyes wide and bright, lips slightly parted, still, waiting. Her blue cat tail comes out from UNDER the hem of the oversized shirt at the base of her spine and lies curled on the rug behind her; there is no hole in the shirt, the tail never passes through the fabric. They do not touch each other: no kiss, hands stay where they are, nothing suggestive. Both faces are clearly visible in profile or three-quarter view. Keep exactly as they are: the room, the fireplace and its fire, the sofa, the rug, the cat on the mantelpiece, her black shirt, choker with the golden bell, the light. {HANDS}
- time: evening
- has: cat kuni papik
- shows: он наклонился к ней, лица близко, не касаются
- avoid: 0.42 0.37 0.10 0.20; 0.50 0.27 0.14 0.20; 0.12 0.16 0.17 0.13
- papik: 0.57 0.37
- kuni: 0.45 0.48
- cat: 0.20 0.23

### fireplace_empty
- gen: edit fireplace
- prompt: {EDIT_STYLE} Remove the girl sitting on the rug completely (the rug in front of the fire is empty) and remove the man on the sofa completely (the sofa is empty). Keep the room, fireplace, fire, cat on the mantelpiece, sofa, rug, curtains and windows exactly as they are. {NOTEXT}
- time: evening
- has: cat
- avoid: 0.05 0.12 0.22 0.15
- cat: 0.17 0.22
- shows: пустая гостиная у камина: никого, только кот на полке (до того, как Куня «выходит из душа»)

### fireplace_papik
- gen: edit fireplace
- prompt: {EDIT_STYLE} Remove the girl sitting on the rug completely: the rug in front of the fire is empty. The man stays exactly as he is on the sofa with his cup of tea. Keep the room, fireplace, fire, cat on the mantelpiece, sofa, rug, curtains and windows exactly as they are. {NOTEXT}
- time: evening
- has: cat papik
- avoid: 0.68 0.15 0.22 0.40; 0.05 0.12 0.22 0.15
- papik: 0.78 0.26
- cat: 0.17 0.22
- shows: Папик один на диване у камина, Куни в кадре нет

### towel_freeze
- gen: ref, 1216x832
- refs: fireplace docs/characters/kuni/kuni-shirt.png
- prompt: New panel for the same anime manga. {STYLE} Close-up of the same catgirl as in the first image, sitting on the rug by the fire, the white towel on her damp hair: her hands have stopped mid-motion, holding the towel still. Her face in three-quarter view, eyes wide and fixed on nothing, lips slightly parted, ears flattened back, warm orange firelight on one side of her face and cold shadow on the other. She wears Papik's oversized black button-up shirt as in the second image (long sleeves past her hands, NOT the maid uniform), the black choker with the golden bell. {HANDS} {NOTEXT}
- time: evening
- avoid: 0.20 0.10 0.55 0.88
- kuni: 0.45 0.55

### cat_mantel
- gen: ref, 1216x832
- time: evening
- refs: fireplace docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. {STYLE} Close-up of the Bengal cat from the second image (golden fur with dark leopard rosettes, green eyes) lying on the white marble mantelpiece of the fireplace from the first image, between brass candlesticks, firelight from below. The cat has just opened its eyes and looks down into the room, bright green eyes, calm and serious. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.55
- cat: 0.50 0.42

### door_knock
- gen: ref, 832x1216
- time: evening
- refs: docs/locations/mansion/corridor.webp docs/characters/owner/papik-dream-full.png docs/characters/owner/papik-dream-face.png
- prompt: New panel for the same anime manga. {STYLE} Night in the second-floor corridor from the first image (olive-brown damask walls, white panels, a single candle sconce burning, burgundy runner). {PAPIK} stands close to a closed white panelled door, seen from the side, his head lowered, the knuckles of his right hand resting on the door as if he has just knocked, his left hand hanging (silver watch on the left wrist). Tired, guilty face. Dim warm candlelight, deep shadows. {HANDS} {NOTEXT}
- avoid: 0.20 0.10 0.50 0.35
- papik: 0.40 0.24

### portrait_study
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/study.webp docs/characters/kamori/kamori-face.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Night in exactly the study from the first image: dark wooden panelling, the tall arched window with rain straight ahead, the bookcases on the left, the green banker's lamp on the mahogany desk is on. In front of the arched window stands a wooden easel with a large canvas: an unfinished airbrush portrait of exactly the woman from the second image (short asymmetrical ash-white hair with one long side lock, sharp amber eyes, a thin scar across the bridge of the nose, a dark grey headset), half of the canvas still bare. {PAPIK} stands at the easel with his back three-quarters to the viewer, an airbrush in his right hand, looking at the portrait. Lamp light and candlelight. {NOTEXT}
- avoid: 0.68 0.25 0.24 0.42; 0.27 0.15 0.17 0.25
- papik: 0.35 0.27
- kamori: 0.79 0.45

### portrait_study_sketch
Посев блокнота с наброском Куни (`ch5/sketch_kuni`) задолго до магазина красок (автор 2026-11-30: «рисунок пиздатый, показать пораньше, может, два раза»). Тот же кадр, что `portrait_study`, только на столике с красками у мольберта раскрыт его карманный скетчбук. Без подписи: его замечают и узнают в 5.5.
- gen: edit portrait_study
- refs: ch5/sketch_kuni
- prompt: {EDIT_STYLE} The first image is the base: keep the study, the man, his pose and the airbrush in his hand, the easel with the unfinished portrait, the window with rain, the desk, the lamps, the light and the framing exactly as they are. Change only this: on the small side table with the paint bottles in front of the easel lies the small black pocket sketchbook of the second image, open flat, its pages facing the camera and tilted up a little toward us, a pencil across it. On its right page is exactly the loose pencil sketch of the second image: the catgirl maid drawn mid-turn, her long tail swinging in a strong S-curve with motion lines, graphite smudges around. It is a small object, but the drawn catgirl stays clearly recognisable. Exactly one sketchbook, no hands on it. {NOTEXT}
- shows: раскрытый скетчбук с наброском кошкодевочки на столике у мольберта
- time: evening
- avoid: 0.68 0.25 0.24 0.42; 0.27 0.15 0.17 0.25
- papik: 0.35 0.27
- kamori: 0.79 0.45

### study_sketchbook
Крупно скетчбук с `portrait_study_sketch`: рядом с «ты опять не про меня» Камори читатель видит, кого он на самом деле рисует (автор 2026-11-30: показать набросок Куни пораньше). Тот же рисунок, что `ch5/sketch_kuni`, в 5.5 его узнают.
- gen: edit ch5/sketch_kuni
- refs: portrait_study_sketch
- prompt: {EDIT_STYLE} The first image is the base: keep the small black pocket sketchbook, its open pages, the camera angle and the pencil sketch of the catgirl maid on the right page EXACTLY as they are (her pose mid-turn, the long tail in a strong S-curve with motion lines, the graphite smudges). Change only this: there are NO hands any more, the sketchbook lies open by itself on the small wooden side table of the second image, a short pencil across the left page; around it a few small airbrush paint bottles; the background is now the dark wood-panelled study of the second image at night (bookcases and a rainy arched window, blurred), lit warm by a green banker's lamp and a candle, the base of the wooden easel at the edge. No people. {NOTEXT}
- shows: раскрытый скетчбук с наброском кошкодевочки на столике в кабинете, ночь
- time: evening
- hair: hidden
- outfit: hidden

### study_sketchbook_shut
Он захлопывает скетчбук перед тем, как в дверях появится Куня: она набросок не видела, он его прячет (автор 2026-11-30: после крупного плана рисунка сразу шла Куня, и было непонятно, видела ли она).
- gen: edit study_sketchbook
- prompt: {EDIT_STYLE} The first image is the base: keep the small side table, the paint bottles, the pencil, the dark study at night, the lamp, the light and the camera exactly as they are. Change only this: the small black pocket sketchbook is now SHUT, its plain black cover up, and a man's right hand presses flat on the cover, fingers spread, as if he just slapped it closed; a few short thin black manga motion lines around the cover edges and a small puff of graphite dust. The drawing is not visible any more. {HANDS} {NOTEXT}
- shows: его ладонь прижимает захлопнутый скетчбук
- time: evening
- hair: hidden
- outfit: hidden

### study_draw_kamori
4.6б, страница «Дописывать портрет» с нуля (автор 2026-11-30): пока сохнет слой на холсте, он отложил аэрограф и карандашом в карманном скетчбуке рисует Куню, а за блокнотом нависает недописанная Камори. Один кадр говорит, «про кого» он на самом деле: её «ты опять не про меня» отвечает на то, что видит читатель. Здесь это ещё НАБРОСОК (автор 2026-11-30): в гл. 7 он его дорисовывает в кровати, в лавке Яры (`ch5/sketch_kuni`) рисунок готовый.
- gen: edit ch5/sketch_kuni
- refs: portrait_study_sketch
- prompt: {EDIT_STYLE} The first image is the base: keep the man's two hands (the left one holds the book from behind, palm hidden behind the back cover, only the thumb over the page edge; nothing lies flat on the left page), the small black pocket sketchbook and its open pages where they are, the drawing stays large and fully visible on the right page. Change the drawing: it is now only an EARLY ROUGH DRAFT of the same catgirl maid in the same mid-turn pose: light loose graphite construction lines, an oval guide for the head with a cross for the face and no features yet, the two cat ears as quick triangles, a gesture line down the body, the skirt and the apron only as a few searching strokes, several overlapping attempts at the arms, the long tail one single loose S-curve stroke, light smudges of erased lines; no shading, no finished details. His right hand holds a short pencil in a normal writing grip, its tip on the page, drawing: the pencil pinched between the thumb and the index finger, resting on the middle finger, the ring and little fingers curled under; exactly FIVE fingers on that hand, ONE thumb. The shop counter, the shelves and the lamp are gone: the sketchbook is held over the small side table of the second image (a few airbrush paint bottles, the airbrush laid down on it), and right behind the sketchbook, large and a little out of focus, stands the easel with the unfinished airbrush portrait of the ash-white-haired woman of the second image, her painted amber eyes seeming to look down at the sketch. The dark wood-panelled study at night, warm light of the green banker's lamp. Exactly two hands, exactly one sketchbook. {HANDS} {NOTEXT}
- shows: его глазами: карандашом начинает набросок Куни в скетчбуке, за ним холст с Камори
- time: evening
- hair: hidden
- outfit: hidden

### study_rest_glance
4.6б: два часа аэрографа позади, он устал, аэрограф опущен, взгляд и рука тянутся к закрытому карманному скетчбуку на столике. Мостик от «рисует Камори» к «рисует Куню» (автор 2026-11-30): хочет открыть.
- gen: edit study_startle
- prompt: {EDIT_STYLE} The first image is the base: keep the dark study at night, the green banker's lamp, the small side table with the paint bottles and the airbrush compressor, the stool, the unfinished portrait of the ash-white-haired woman on the easel at the right, the camera and the framing exactly as they are. Change only the man: he is tired and calm now, no sweat drop, no shock lines; he sits back on the stool, shoulders loose, the airbrush lowered in his right hand resting on his knee, his left hand reaching toward the small closed black pocket sketchbook that lies on the side table, fingertips almost touching its cover. His eyes are on the sketchbook, a quiet, hesitant, a little guilty look, the hint of a small smile. Exactly two hands, exactly one sketchbook, closed. {HANDS} {NOTEXT}
- shows: устал, аэрограф опущен, тянется к закрытому скетчбуку на столике
- time: evening
- papik: 0.45 0.32

### study_startle
4.6б: звон её колокольчика из коридора, он застигнут: голова к двери, глаза круглые, манпу пота. Раскрытый скетчбук в руках. Причина того, что он его захлопывает.
- gen: ref, 1216x832
- refs: portrait_study_sketch docs/characters/owner/papik-dream-face.png
- prompt: New panel for the same anime manga. {STYLE} A close shot in exactly the dark study of the first image at night, warm light of the green banker's lamp: {PAPIK} sits on a stool by the small side table with the paint bottles, the unfinished portrait on the easel behind him at the right. He holds the small black pocket sketchbook open against his chest with both hands, its pages facing him (we see only its black back), a pencil in his fingers. Caught: his head has snapped to the LEFT toward the doorway off the frame, eyes wide and round, mouth a tight line, a big classic manga sweat drop on his temple and a few short black shock lines around his head. Comic panic, not horror. {HANDS} {NOTEXT}
- shows: он вздрагивает и смотрит на дверь, капля пота, скетчбук прижат к груди
- time: evening
- avoid: 0.30 0.10 0.30 0.45
- papik: 0.45 0.32

### kuni_wet_door
- gen: ref, 832x1216
- time: evening
- refs: docs/locations/mansion/study.webp docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-shirt.png
- prompt: New panel for the same anime manga. {STYLE} {KUNI_HOME}. She stands in the open door of the dark-panelled study from the first image, leaning on the door frame, a white towel over her damp hair and shoulders, looking into the room at someone off-frame to the right with a small sly smile. Behind her the dim hall. Warm lamp light falls on her from the room. Full body to the knees. The same girl and face as in the second and third images. {NOTEXT}
- avoid: 0.28 0.06 0.44 0.32
- kuni: 0.50 0.27

### kuni_wet_room
- gen: ref, 832x1216
- time: evening
- refs: docs/locations/mansion/kuni_room.webp docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-shirt.png
- prompt: New panel for the same anime manga. {STYLE} {KUNI_HOME}. She is alone in her own small bedroom from the first image (blue-grey striped wallpaper, rainy window, the iron bed, the lit candle on the bedside table), standing with her back against the inside of the closed door, a white towel over her damp hair and shoulders, her head lowered, her eyes downcast and sad, a faint bitter half-smile, her hands holding the towel against her chest. Dim cool light from the rainy window and the candle. Full body to the knees. The same girl and face as in the second and third images. {NOTEXT}
- avoid: 0.28 0.06 0.44 0.32
- kuni: 0.50 0.27

## Манпу, нарисованные поверх (читательский прогон c4b: эмоции передавались только словами)

### kuni_reads_vein_oldphone
Прежняя `kuni_reads_vein` (файл в `art/base/ch4/`): телефон не по канону (две камеры вертикально, как kuni_reads); база правки телефона (автор, 2026-11-22).
- gen: edit kuni_reads_oldphone
- prompt: {EDIT_STYLE} Add a manga anger mark: a small hand-inked red cross-shaped vein symbol (a pulsing anger vein) on the temple area of the catgirl's head, drawn with a pen with rough outlines like a manga artist, plus two tiny short tension lines beside it. Nothing else changes: keep both people, the sofa and the room exactly.
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### kuni_reads_vein
- gen: edit kuni_reads_vein_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone in the man's hand: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: her red anger mark, the man's face, brown eyes, dark chestnut-brown hair, clothes, watch, bracelet and pose stay the same; the catgirl's long dark navy-blue hair with lighter blue tips keeps exactly its colour and shape (not teal, not lighter), her face, blue eyes, ears, maid headband, choker with the bell, clothes and pose stay the same; the teacup, the sofa, the fireplace, the window, the light and the framing. Exactly one such phone. No text, no letters.
- time: day
- shows: жилка злости у Куни
- avoid: 0.22 0.08 0.26 0.45; 0.55 0.10 0.26 0.45; 0.44 0.27 0.09 0.13; 0.60 0.25 0.10 0.18
- kuni: 0.48 0.35
- papik: 0.66 0.35

### kuni_reads_veins_oldphone
Прежняя `kuni_reads_veins` (файл в `art/base/ch4/`): телефон не по канону (две камеры вертикально, как kuni_reads); база правки телефона (автор, 2026-11-22).
- gen: edit kuni_reads_vein_oldphone
- prompt: {EDIT_STYLE} Add one more manga anger mark, now on the young man on the right: the classic hand-inked "cross-shaped vein pop" symbol (four curved, slightly irregular thick ink strokes forming a pulsing cross-like vein) in red-pink ink on his temple at the upper side of his forehead beside the hair, plus two or three short tension lines beside his head; his brows drawn together, his jaw tight. Nothing else changes: keep the catgirl with her own vein, her face, both poses, the phone, the sofa and the room exactly. Her hair keeps exactly its dark navy-blue colour with lighter sky-blue ends. {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### kuni_reads_veins
4.2 «НЕ НАЗЫВАЙ МЕНЯ ТАК»: his shout had no anger mark (w8 leftovers, ~p6 of ch4); her vein stays.
- gen: edit kuni_reads_veins_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone in the man's hand: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: both red anger marks and his annoyed face, the man's face, brown eyes, dark chestnut-brown hair, clothes, watch, bracelet and pose stay the same; the catgirl's long dark navy-blue hair with lighter blue tips keeps exactly its colour and shape (not teal, not lighter), her face, blue eyes, ears, maid headband, choker with the bell, clothes and pose stay the same; the teacup, the sofa, the fireplace, the window, the light and the framing. Exactly one such phone. No text, no letters.
- time: day
- shows: жилка злости у него и у Куни
- avoid: 0.22 0.08 0.26 0.45; 0.55 0.10 0.26 0.45; 0.44 0.27 0.09 0.13; 0.60 0.25 0.10 0.18
- kuni: 0.48 0.35
- papik: 0.66 0.35

### kuni_reads_laugh_oldphone
Прежняя `kuni_reads_laugh` (файл в `art/base/ch4/`): телефон не по канону (две камеры вертикально, как kuni_reads); база правки телефона (автор, 2026-11-22).
- gen: edit kuni_reads_oldphone
- prompt: {EDIT_STYLE} Keep the man, the sofa, the room, her pose over his shoulder and the framing exactly as they are. Change only the catgirl's face and ears: she laughs a short dry laugh, her mouth OPEN in a laugh showing her small fang, eyes squeezed shut into laughing arcs, BUT her blue cat ears are pressed flat back against her head and droop sadly: the ears are the only part of her that is not laughing. {NOTEXT}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### kuni_reads_laugh
- gen: edit kuni_reads_laugh_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone in the man's hand: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: her laughing face, the man's face, brown eyes, dark chestnut-brown hair, clothes, watch, bracelet and pose stay the same; the catgirl's long dark navy-blue hair with lighter blue tips keeps exactly its colour and shape (not teal, not lighter), her face, blue eyes, ears, maid headband, choker with the bell, clothes and pose stay the same; the teacup, the sofa, the fireplace, the window, the light and the framing. Exactly one such phone. No text, no letters.
- time: day
- shows: Куня смеётся (рот открыт); уши прижаты
- avoid: 0.38 0.10 0.22 0.35; 0.57 0.10 0.17 0.30
- kuni: 0.48 0.26
- papik: 0.66 0.26

### kuni_reads_flustered_oldphone
Прежняя `kuni_reads_flustered` (файл в `art/base/ch4/`): телефон не по канону (две камеры вертикально, как kuni_reads); база правки телефона (автор, 2026-11-22).
- gen: edit kuni_reads_oldphone
- prompt: {EDIT_STYLE} Keep the man, the sofa, the room, her pose over his shoulder and the framing exactly as they are. Change only the catgirl: she is caught off guard and flustered, a soft pink blush across her cheeks, her eyes looking DOWN at the floor away from him, mouth a small unsure line; her blue cat ears droop down to the sides; her fingers grip the sofa back tighter; her blue tail curls around her own leg. Keep her hair dark blue with lighter blue ends as it is. {NOTEXT}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### kuni_reads_flustered_sad
Прежняя `kuni_reads_flustered` с правильным телефоном (файл в `art/base/ch4/`): взгляд в пол, уши вниз, капля пота: читалось как «обиделась», цундере не видно (автор, 2026-11-24). База правки лица.
- gen: edit kuni_reads_flustered_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone in the man's hand: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: her flustered face, the man's face, brown eyes, dark chestnut-brown hair, clothes, watch, bracelet and pose stay the same; the catgirl's long dark navy-blue hair with lighter blue tips keeps exactly its colour and shape (not teal, not lighter), her face, blue eyes, ears, maid headband, choker with the bell, clothes and pose stay the same; the teacup, the sofa, the fireplace, the window, the light and the framing. Exactly one such phone. No text, no letters.
- frozen: the sad-looking flustered face, kept as the base of the tsundere edit (author 2026-11-24)

### kuni_reads_flustered
Цундере-смущение на «Да»: «…бля. ну и что мне с этим делать-то теперь?» / «…ты не должен был говорить это так, идиот >.<». Прежнее лицо (взгляд в пол, уши вниз) читалось как обида (автор, 2026-11-24).
- gen: edit kuni_reads_flustered_sad
- prompt: {EDIT_STYLE} Change ONLY the catgirl's face, ears and the manga effects around her head: a classic tsundere embarrassed reaction. Her face turns bright red: a strong deep crimson blush across both cheeks, the nose and up to the ears, with short diagonal manga blush hatching lines on the cheeks. Her eyes are wide open and look sharply SIDEWAYS away from the man, eyebrows knitted in an annoyed frown; her cheeks puffed in an indignant pout, lips pressed, the small fang showing at one corner. Her blue cat ears stand straight up and stiff, the fur bristling. Above her head two small hand-inked white manga steam puffs of embarrassment. No sweat drop, no tears, no sadness. Keep EVERYTHING else exactly as it is: the man, his face, the phone, the sofa, the room, her pose, her hands on the sofa back, her tail, clothes, maid headband, choker with the bell; the catgirl's long dark navy-blue hair with lighter blue tips keeps exactly its colour and shape (not teal, not lighter), bright blue eyes. {NOTEXT}
- time: day
- shows: Куня по-цундерски смущена: красная до ушей, надулась, глаза вбок, уши торчком, пар над головой
- avoid: 0.38 0.10 0.22 0.35; 0.57 0.10 0.17 0.30
- kuni: 0.48 0.26
- papik: 0.66 0.26

### towel_freeze_gloom
- gen: edit towel_freeze
- time: evening
- prompt: {EDIT_STYLE} Add manga gloom effects: dark vertical hatching lines hanging down over the top of the girl's face and forehead like a shadow of shock, and one small hand-drawn sweat drop at her temple, drawn with a pen. Nothing else changes: keep her pose, the towel, the fire light and the background exactly.
- shows: тень уныния на лице Куни
- avoid: 0.20 0.10 0.55 0.88
- kuni: 0.45 0.55

### towel_smile
- gen: edit towel_freeze_gloom
- refs: docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-shirt.png
- prompt: {EDIT_STYLE} The girl is exactly the catgirl of the second and third images (Kuni): the same face, the same big bright blue eyes, the same eye shape, nose, small mouth and face proportions, thin whiskers on her cheeks, long dark navy-blue hair with lighter sky-blue ends, blue cat ears; make her face match the second image exactly. Keep the gloom hatching over her forehead, the sweat drop at her temple, the towel, her hands, the oversized black shirt, the choker with the golden bell, the fire light, the room and the framing exactly as they are in the first image. Change only her mouth: a small, polite smile with closed lips, the corners of her mouth lifted, while her eyes stay wide, glassy and hurt: a thin film of tears on them, dull pupils with only a tiny highlight, her brows slightly raised and drawn together in hurt, looking at nothing past the viewer; no blush on her cheeks, her face a little pale. A smile that does not reach the eyes; not happy, not smug, not playful. {HANDS} {NOTEXT}
- time: evening
- shows: Куня улыбается через силу, глаза не улыбаются
- avoid: 0.40 0.15 0.35 0.45
- kuni: 0.57 0.40

### door_knock_sweat
- gen: edit door_knock
- time: evening
- prompt: {EDIT_STYLE} Add manga embarrassment effects: two or three hand-drawn sweat drops beside the man's head and a few tiny tension lines near his lowered head, drawn with a pen. Nothing else changes: keep the man, the door, the corridor and the candle exactly.
- shows: холодный пот у Папика у двери
- avoid: 0.20 0.10 0.50 0.35; 0.37 0.10 0.17 0.17
- papik: 0.45 0.20

### irina_kick
6 «Мастерская», `02_world/02_workshop/Workshop.cpp` `kick`: «так. хватит про меня…» / «ладно. живи как знаешь. но по субботам — сюда.» Свой кадр: `irina_who` под zoom 2 был мозаикой (story/tests/ArtDensityTest.cpp), а справа от неё стоит Куня, на которую ложились её реплики.
- gen: ref, 1216x832
- time: day
- refs: docs/locations/workshop/workshop.webp docs/characters/irina/irina-face.png docs/characters/irina/irina-full.png
- prompt: New panel for the same anime manga. {STYLE} Inside exactly the airbrush workshop from the first image, cold fluorescent light, the long workbench with tools behind. Irina — exactly the woman of the second and third images: {IRINA}; {IRINA_WORK} — stands in the LEFT third of the frame, waist up, close to the camera, arms crossed, her head turned towards her brother off the frame on the right, a stern big-sister look softened by a wry half-smile, one eyebrow raised. The right two thirds of the frame are the quiet workshop behind her: the grey car hood on its stand, the compressor, the wall; nobody else in the frame. {NOTEXT}
- avoid: 0.12 0.05 0.24 0.38
- irina: 0.25 0.27

### irina_paint_back_gun
Base of `irina_paint_back`: the old frame with a gravity spray gun in her hand, while the text says «аэрограф» (reader wave w2-C, п. 10).
- gen: ref, 1216x832
- phone: other
- time: day
- refs: docs/locations/workshop/workshop.webp docs/characters/irina/irina-full.png
- prompt: New panel for the same anime manga. {STYLE} Exactly the airbrush workshop from the first image, cold fluorescent light. The woman from the second image ({IRINA}; {IRINA_WORK}) stands with her back three-quarters to us, the shaved left side of her head and her long braid visible at the grey-primered car hood on the paint stand, spray gun raised, a thin mist of grey paint; her shoulders slumped, head slightly lowered, we see only the edge of her cheek, no smile. A smartphone lies face up on the workbench beside her, its screen lit. Only her in the frame. {HANDS} {NOTEXT}

### irina_paint_back
4.4: «я думала, к тридцати буду знать, чего хочу» — сказано спиной, не глядя на брата. Раньше играл общий план `workshop` с её ухмылкой (QA 2026-11-12).
- gen: edit irina_paint_back_gun
- phone: other
- world: house
- refs: hand_over_hand
- prompt: {EDIT_STYLE} Keep the workshop, the woman (her pose from behind, her hair with the shaved left temple and the long braid, her orange coveralls), the grey car hood on its stand, the smartphone on the workbench and the framing exactly as they are. Change only the tool in her raised right hand: replace the big spray gun with a small AIRBRUSH, exactly like the one in the second image: a slim metal airbrush the size of a fat pen, held like a pen between her thumb and fingers, her index finger on the small trigger button on top, a tiny paint cup on top near the front, a thin black air hose running from its back end down to the floor. She holds it very close to the hood, a few centimetres from the metal, and sprays a thin fine line of grey mist. No big spray gun anywhere in her hands. Also move the smartphone: it no longer lies on the floor, it lies face up on the wooden workbench on the left of the picture among the paint jars, its screen lit; nothing on the floor there but paint stains. Her hair: the shaved left temple and ONE long thick braid of her dark chestnut hair hanging down her back over the orange coveralls to the middle of her back, clearly visible. {HANDS} {NOTEXT}
- purpose: «Аэрограф шипит / замолкает» — в руке у неё аэрограф (карандаш с чашечкой и шлангом), не краскопульт (reader wave w2-C, п. 10); база с краскопультом — art/base/ch4/irina_paint_back_gun.webp
- shows: аэрограф-«ручка» с тонким шлангом у неё в руке; телефон на верстаке
- avoid: 0.55 0.02 0.43 0.40; 0.74 0.20 0.14 0.22
- irina: 0.80 0.30
- time: day

### irina_paint_still
4.4, ветка «я тоже не знаю»: «Аэрограф замолкает. Она не оборачивается.» стояло над струёй краски из аэрографа (reader review w13 c, стр. 16).
- gen: edit irina_paint_back
- phone: other
- world: house
- prompt: {EDIT_STYLE} The airbrush has just stopped: remove the whole cone of paint spray and mist between the airbrush tip and the grey car hood, so the air there is clear and the hood shows no fresh wet spray. Her index finger is lifted OFF the small trigger button on top of the airbrush and rests straight beside it; the airbrush stays in her raised right hand at exactly the same place and angle. Keep the workshop, the woman (her pose from behind, her hair with the shaved left temple and the long braid, her orange coveralls), the grey car hood on its stand, the smartphone on the workbench and the framing exactly as they are. {NOTEXT}
- purpose: «Аэрограф замолкает» — струи нет, палец снят с курка (w13 c)
- shows: аэрограф в поднятой руке без струи; телефон на верстаке
- avoid: 0.55 0.02 0.43 0.40; 0.74 0.20 0.14 0.22
- irina: 0.80 0.30
- time: day

## Крупные планы (story/tests/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### kuni_wet_door_close
Крупный план `kuni_wet_door` для 02_world/02_workshop/Evening.cpp:31: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup kuni_wet_door 0.1500 0.1653 0.7000 0.2694
- time: evening
- avoid: 0.186 0.000 0.629 0.797
- kuni: 0.500 0.389
- prompt: the same as the first image.

### phone_close
Крупный план `phone` для 02_world/01_wedding/Mei.cpp:34, 02_world/01_wedding/Mei.cpp:22: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup phone 0.1828 0.3373 0.6345 0.3256
- time: day
- avoid: 0.153 0.000 0.693 1.000
- screen: 0.2714 -0.4678 0.5674 1.5663
- prompt: the same as the first image.

### phone_night_close
Крупный план `phone_night` для 02_world/01_wedding/NikaCall.cpp:24: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup phone_night 0.1828 0.3373 0.6345 0.3256
- time: night
- avoid: 0.153 0.000 0.693 1.000
- screen: 0.2714 -0.4678 0.5674 1.5663
- prompt: the same as the first image.


## 4.1б Мэй первой кладёт трубку (2026-12-01: «ей ничего не нужно» показано, а не сказано)

### mei_call_busy
Конец созвона: в ателье пришла клиентка на примерку, она извиняется и уходит первой. У неё своя жизнь.
- purpose: она первой кладёт трубку: занята, ей от него ничего не нужно
- gen: edit mei_call
- time: evening
- prompt: {EDIT_STYLE} The same woman in the same atelier and the same webcam framing, but now she is half rising from her seat and turning her head to her left (to the right of the image), toward someone at the atelier door just out of frame: an apologetic laughing smile, eyebrows up, one hand raised toward the camera with the index finger up in a «one minute» gesture. Her ponytail swings with the turn; thin black manga motion lines along the turn of her head and shoulders. The dress form, fabrics, sewing machine, lamp and the dusk window behind her stay the same. {NOTEXT}
- shows: она отворачивается
- avoid: 0.30 0.05 0.40 0.60
- mei: 0.55 0.30
