# Арт: 02_world/01_wedding

Картинки: `data/img/02_world/01_wedding/`, сцены: `story/src/story/02_world/01_wedding/`, список id: `story/src/story/02_world/01_wedding/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch4.md`.

Из `ch4.md`:

Сон, XXI век в особняке в стиле XVIII века. Утро и вечер в доме — тёплый свет, дождь за окнами; мастерская — холодные
лампы; машина — серый пасмурный вечер. Формат — `docs/art/README.md`. Картинки: `data/img/02_world/01_wedding/`, `art/base/02_world/01_wedding/`.
Сцены — `story/src/story/02_world/01_wedding/`, сюжет — `docs/chapters/04-mei.md`.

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
- define NIKA_DESC: a 22-year-old woman with a messy shoulder-length dark ash-brown choppy bob with blunt bangs, grey-green eyes, sharp straight eyebrows, slight shadows under the eyes, a small silver ring in one ear, an oversized faded dark-green hoodie, black over-ear headphones around her neck.

## 4.1 Мэй

### phone_night
«Ночью он открывает заметки.» (4 Note), «23:40» (4 Sister): the same phone in his hand at night (the day phone under «Ночью» was a mismatch, author).
- gen: edit 01_meeting/05_chats/phone
- prompt: {EDIT_STYLE} Keep the hand, the wristwatch, the phone, its position, its size and the framing exactly as they are, and keep the phone screen plain flat dark grey and empty. Change only the light: it is deep night, the room behind is dark and barely visible, the warm daylight is gone; only a soft cold glow from the phone screen lights his fingers and the wristwatch from the front, deep blue-brown shadows everywhere else, a dark window with rain behind. {NOTEXT} {IPHONE}
- screen: 0.355 0.185 0.36 0.51
- avoid: 0.28 0.16 0.44 0.66
- time: night

### face_suspect
- gen: ref, 1216x832
- time: day
- refs: docs/characters/owner/papik-dream-face.png docs/characters/owner/papik-dream-full.png docs/locations/mansion/living.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up of {PAPIK}, head and shoulders, three-quarter view, looking down at a phone just below the frame, the phone's cold light on his chin. His eyes are narrowed with suspicion, one eyebrow slightly lowered, mouth flat: he does not believe what he reads. Behind him, softly out of focus, the warm living room from the third image in the morning: burgundy damask walls with white mouldings, a tall window with heavy red curtains and rain on the glass. The face is the same face as in the first image. {NOTEXT} {IPHONE}
- avoid: 0.30 0.05 0.42 0.85
- papik: 0.50 0.40

### face_flattered_oldphone
Прежняя `face_flattered` (файл в `art/base/02_world/01_wedding/`): телефон не по канону (две камеры вертикально (X/XS)); база правки телефона (автор, 2026-11-22).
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
Прежняя `mei_writes_first` (файл в `art/base/02_world/01_wedding/`): телефон не по канону (две камеры вертикально (X/XS)); база правки телефона (автор, 2026-11-22).
- gen: ref, 1216x832
- refs: data/img/02_world/01_wedding/face_flattered.webp docs/characters/owner/papik-dream-full.png docs/locations/mansion/living.webp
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
Прежняя `smile_phone` (файл в `art/base/02_world/01_wedding/`): телефон не по канону (две камеры вертикально (X/XS)); база правки телефона (автор, 2026-11-22).
- gen: ref, 832x1216
- refs: data/img/02_world/01_wedding/face_flattered.webp docs/characters/owner/papik-dream-full.png docs/locations/mansion/living.webp
- prompt: New panel for the same anime manga. {STYLE} A tall vertical medium-long shot of exactly the young man from the first image (the same face, hair with undercut and fringe, black shirt with rolled sleeves, thin gold chain, silver wristwatch on his left wrist, thin gold bracelet on his right wrist): he sits deep in an old-gold velvet armchair in the living room from the third image, legs crossed, the phone in his left hand at chest height, its screen turned away from the viewer. He is still smiling at it, a small soft involuntary smile, a faint blush, eyes on the phone, unaware of anyone. Behind him burgundy damask walls with white mouldings and a tall window with red curtains and grey rainy daylight, the white marble fireplace at the edge. Calm daytime light. {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### mei_writes_first_gold
«Мэй пишет первой. Опять.» on the same old-gold velvet armchair as p5–6 of the scene (smile_phone, kuni_reads): the burgundy leather sofa of mei_writes_first made it two places in one scene (w19 c, author).
- gen: edit mei_writes_first
- refs: data/img/02_world/01_wedding/smile_phone.webp data/img/02_world/01_wedding/kuni_reads.webp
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
- refs: data/img/02_world/01_wedding/smile_phone.webp docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png docs/locations/mansion/living.webp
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
Крупный план `kuni_jab_lean` для 02_world/01_wedding/Wedding.cpp:80: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup kuni_jab_lean 0.5294 0.0454 0.2612 0.5090
- time: day
- avoid: 0.270 0.107 0.613 0.511
- kuni: 0.538 0.363
- prompt: the same as the first image.

### kuni_looks_around_close
Крупный план `kuni_looks_around` для 02_world/01_wedding/Wedding.cpp:82: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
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
Прежняя `kuni_reads` (файл в `art/base/02_world/01_wedding/`): телефон не по канону (две камеры вертикально (X/XS)); база правки телефона (автор, 2026-11-22).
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

## Манпу, нарисованные поверх (читательский прогон c4b: эмоции передавались только словами)

### kuni_reads_vein_oldphone
Прежняя `kuni_reads_vein` (файл в `art/base/02_world/01_wedding/`): телефон не по канону (две камеры вертикально, как kuni_reads); база правки телефона (автор, 2026-11-22).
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
Прежняя `kuni_reads_veins` (файл в `art/base/02_world/01_wedding/`): телефон не по канону (две камеры вертикально, как kuni_reads); база правки телефона (автор, 2026-11-22).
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
Прежняя `kuni_reads_laugh` (файл в `art/base/02_world/01_wedding/`): телефон не по канону (две камеры вертикально, как kuni_reads); база правки телефона (автор, 2026-11-22).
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
Прежняя `kuni_reads_flustered` (файл в `art/base/02_world/01_wedding/`): телефон не по канону (две камеры вертикально, как kuni_reads); база правки телефона (автор, 2026-11-22).
- gen: edit kuni_reads_oldphone
- prompt: {EDIT_STYLE} Keep the man, the sofa, the room, her pose over his shoulder and the framing exactly as they are. Change only the catgirl: she is caught off guard and flustered, a soft pink blush across her cheeks, her eyes looking DOWN at the floor away from him, mouth a small unsure line; her blue cat ears droop down to the sides; her fingers grip the sofa back tighter; her blue tail curls around her own leg. Keep her hair dark blue with lighter blue ends as it is. {NOTEXT}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### kuni_reads_flustered_sad
Прежняя `kuni_reads_flustered` с правильным телефоном (файл в `art/base/02_world/01_wedding/`): взгляд в пол, уши вниз, капля пота: читалось как «обиделась», цундере не видно (автор, 2026-11-24). База правки лица.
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

## Крупные планы (story/tests/art/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### phone_close
Крупный план `phone` для 02_world/01_wedding/Mei.cpp:35, 02_world/01_wedding/Mei.cpp:23: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup 01_meeting/05_chats/phone 0.1828 0.3373 0.6345 0.3256
- time: day
- avoid: 0.153 0.000 0.693 1.000
- screen: 0.2714 -0.4678 0.5674 1.5663
- prompt: the same as the first image.

### phone_night_close
Крупный план `phone_night` для 02_world/01_wedding/NikaCall.cpp:24: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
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
