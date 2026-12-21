# Арт: 05_beforeparty/01_invitation

Картинки: `data/img/05_beforeparty/01_invitation/`, сцены: `story/src/story/05_beforeparty/01_invitation/`, список id: `story/src/story/05_beforeparty/01_invitation/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch7.md`.

Из `ch7.md`:

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Картинки: `data/img/05_beforeparty/01_invitation/`. Сцены — `story/src/story/05_beforeparty/01_invitation/`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
`09-epilogues.md`. Фансервис — целомудренная камера (руки, пальцы, волосы). Текста на картинках нет: экраны, записки
и телефоны рисует движок (`screen()`), поэтому у них пустой экран и разметка `- screen:`.
Флешбэки главы 8 — выцветшие (`Tone::MONO`) версии кадров прошлых глав, новых картинок не требуют.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK: the slim young man from the reference (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, brown eyes, calm face; black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, a thin plain gold chain necklace with NO pendant, a silver steel wristwatch on his LEFT wrist, a very thin delicate gold chain bracelet on his RIGHT wrist, black trousers
- define PAPIK_IRL: the young man from the reference (real-life version): slim, dark chestnut-brown hair with an undercut (shaved left side) and a fringe swept to the right, brown eyes, dark circles under the eyes, white tank top, a thin gold chain necklace without pendant, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with short puffed sleeves ending at the upper arm with a small white frill, bare forearms and wrists, no cuffs, with a black bow, white frilled apron, white frilled headband, black stockings
- define IRL7: New panel for the same anime manga, in the same cold digital anime style as the prologue reference images (clean line art, cool desaturated real-world palette, ordinary modern Russian flat, no candles, no mansion).
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define BLANKSCREEN: the screen is completely blank, plain flat dark grey-blue, with no text, no icons and no reflections of text
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible

## 7.1 Четыре пары и он

### phone_hand
IRL (гл. 7 после 7.1, гл. 8, эпилоги): его рука с телефоном. Фон — обычная квартира вечером, размыт (годится и для его
однушки, и для квартиры Барсука). Экран пустой: сообщения рисует движок. Был кадром особняка — перерисован (QA 2026-11-12).
2026-12-06: перерисован под iPhone 15 Pro (был вырез-«чёлка»): правка прежнего кадра, композиция та же, телефон теперь с Dynamic Island.
Рука живая, тёплой кожи: серую «руку манекена» читатели не узнавали как его (ревью 2026-11-13).
- gen: ref, 1216x832
- world: irl
- refs: 03_memory/04_edge/phone_bed docs/locations/apartment/apartment.webp docs/characters/owner/papik-irl-full.png
- prompt: {IRL7} The same black smartphone as in the first image, held upright in the centre of the frame in the same place and size by his LEFT hand, screen facing the viewer straight-on, {BLANKSCREEN}. The hand is a living human hand with natural warm light skin, the same skin tone as the young man in the third image, with soft warm shading and visible knuckles and nails, a silver wristwatch on the wrist: NOT grey, NOT white plastic, NOT a mannequin, NOT a glove. Behind it, out of focus: an ordinary small modern flat in the evening, cold bluish light from a monitor and a warm lamp somewhere behind, a sofa and a window with city lights. {HANDS} {NOTEXT} {IPHONE} (Dynamic Island pill, NOT a notch)
- avoid: 0.41 0.15 0.20 0.62
- screen: 0.42 0.17 0.172 0.568
- time: night

### phone_hand_close
Крупный план `phone_hand` для 06_finale/02_saturday/Saturday.cpp:175: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup phone_hand 0.2870 0.0571 0.4595 0.4478
- time: night
- world: irl
- avoid: 0.268 0.208 0.435 0.792
- screen: 0.2895 0.2522 0.3743 1.2686
- prompt: the same as the first image: a tight close-up of the TOP HALF of the black smartphone held upright, screen facing the viewer straight-on, the phone itself fills almost the whole frame top to bottom; his thumb on the lower left edge of the phone and two fingertips on the right edge, nothing else of the hand visible; behind the phone the same warm beige wall with the soft lamp glow in the top-left and the bright blue-white monitor screen in the bottom-right corner. The camera stays CLOSE: do not zoom out, no full hand, no sleeve, no furniture, no bookshelf, no bed. The screen is OFF: plain uniform dark grey-blue glass, no wallpaper, no icons, no picture, no clouds, no faces on the screen. {NOTEXT} {IPHONE} (Dynamic Island pill, NOT a notch)

### papik_face
IRL: его лицо (гл. 8, эпилоги). Был особняковым (чёрная рубашка, камин) — перерисован (QA 2026-11-12).
- gen: ref, 1216x832
- phone: none
- world: irl
- refs: 00_prologue/face docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} Close-up of the face and shoulders of the young man from the second reference ({PAPIK_IRL}, at home: ONLY the white tank top, NO hoodie, NO jacket, bare shoulders and arms; the SAME warm light-tan skin and dark chestnut-brown hair with the undercut as in the second reference, NOT pale grey skin, NOT black hair, no eyeliner), thinking, eyes slightly lowered, a faint tired half smile, evening, an ordinary small flat blurred behind him, a soft warm lamp light on his face with only a faint glow of a phone screen from below; his skin is warm, NOT blue, NOT grey (waves o, p: readers saw a blue face in a hoodie next to his tank-top self-view). {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: night

### papik_face2
papik_face had a pale smear on his chin and mouth, the phone glow from below (wave w1 H#8). The same frame with his whole face warm.
- gen: edit papik_face
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only the skin of his lower face: his chin, mouth, jaw and neck are now the same warm light-tan skin as his forehead and shoulders, evenly lit by the warm lamp, with NO pale whitish patch and NO bluish glow from below. Everything else stays exactly the same: his hair, eyes, the half smile, the tank top, the chain, his hands, the flat behind him. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: night

### papik_face2_day
The same frame in the early afternoon (06_finale/01_friday/Friday.cpp, 14:20, ««Давай». Вот так просто.»): the lamp and the dark window of the night frame read as evening right after the day desk (ArtContinuity.LightChangesOnlyAfterTextThatSaysSo).
- gen: edit papik_face2
- world: irl
- prompt: {EDIT_STYLE} Change ONLY the light and the time of day: it is early afternoon, bright cool daylight comes through the window (a pale daytime sky and sunlit houses outside), the lamp is off and dark, the room and his skin lit evenly by daylight, no warm lamp glow, no evening blue. Everything else stays exactly the same: his face, the half smile, his eyes, hair, the tank top, the chain, his hands, the window frame, the TV. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: day

### papik_face_shout
IRL: «НЕ НАЗЫВАЙ МЕНЯ ТАК» on his own face (ch7 nameBeat): the shout sat on her phone and read as hers (wave w1 G#5, H#3).
- gen: edit papik_face2
- world: irl
- prompt: {EDIT_STYLE} Change only his expression and his hands: he is now shouting in a flash of anger, mouth wide open, teeth showing, eyebrows drawn together, eyes narrowed and glaring straight ahead, a vein of irritation on his temple; his hands are lowered out of the frame, nothing touches his face. Everything else stays exactly the same: his hair, the tank top, the chain, the light, the flat behind him. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: night

### papik_face_home_shout
7.1 (в доме): «НЕ НАЗЫВАЙ МЕНЯ ТАК» on his own face: on her close-up the shout read as hers (wave w1 G#5, H#3).
- gen: edit papik_face_home
- world: house
- prompt: {EDIT_STYLE} Change only his expression: he is now shouting in a flash of anger, mouth wide open, teeth showing, eyebrows drawn together, eyes narrowed and glaring straight ahead. Everything else stays exactly the same: his hair, the black shirt, the chain, the warm daylight, the living room behind him. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: none

### papik_face_home_shout_vein
7.1 «НЕ НАЗЫВАЙ МЕНЯ ТАК»: the shout had no anger mark, the same shout on p8 has one (full-w8-I1 p3, both readers).
- gen: edit papik_face_home_shout
- world: house
- prompt: {EDIT_STYLE} Add one manga anger mark (the classic hand-inked "cross-shaped vein pop" symbol: four curved, slightly irregular thick ink strokes forming a pulsing cross-like vein) in red-pink ink on his temple at the upper left of his forehead, beside the hair, plus two or three short tension lines beside his head. Nothing else changes: keep his shouting face, open mouth, eyes, hair, the black shirt, the chain, the warm daylight and the living room exactly. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: none

### papik_face_home_what
7.1 «подержи это.» — «что?»: он поднимает глаза, не понимает. `papik_face_home` с тем же лицом стоял тут третью страницу
подряд (story/tests/layout/RepeatedFrameTest.cpp).
- gen: edit papik_face_home
- world: house
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The same man, the same living room in warm daylight, the same black shirt and gold chain. Change only his expression and the camera: a slightly lower angle, his head tilted a little to one side, he looks straight ahead and slightly down at something held out to him just below the frame, baffled and caught off guard: eyebrows raised and drawn together, his brown eyes wide, his lips parted on a short "what?". {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: none

### phone_hand_home
7.1 (в доме, ещё до IRL): старый кадр phone_hand.
- gen: ref, 1216x832
- world: house
- refs: docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up: his hand holds a smartphone in the living room of the first image (fireplace and armchairs blurred warmly behind). {PAPIK} (second image), only his forearm with the silver watch on the left wrist visible. The phone screen faces the viewer, blank. Warm afternoon light. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.05 0.05 0.25 0.40; 0.66 0.00 0.32 0.36
- papik: 0.80 0.13
- screen: 0.447 0.275 0.09 0.275
- time: evening

### papik_face_home
7.1 (в доме): старый кадр papik_face.
- gen: ref, 1216x832
- world: house
- refs: docs/characters/owner/papik-dream-face.png docs/locations/mansion/living.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up of the face of the man from the first image, thinking, eyes slightly lowered, a faint tired half smile, warm daylight, the living room blurred behind (second image). {PAPIK}. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60; 0.39 0.20 0.26 0.49
- papik: 0.50 0.48
- time: none

### switch_irl
Base of the left half of `switch_tear` (art/base): `phone_hand_home` with the same camera and pose, but his real life: the IRL Papik in his one-room flat with the same phone. The seam of the tear goes through one composition.
- gen: edit phone_hand_home
- refs: phone_hand docs/locations/apartment/apartment.webp docs/characters/owner/papik-irl-full.png docs/characters/owner/papik.png
- world: irl
- time: night
- prompt: {EDIT_STYLE} Keep EXACTLY the camera, the framing, the composition and the man's pose from the first image: the same man at the same place and size, holding the same phone with the same hand at the same place, his head and face exactly where they are. Change the world around him into his real life, like the second image: an ordinary small modern one-room flat in the evening, like the third image: plain pale walls, a dark window with the lights of the city, the cold bluish glow of a monitor behind, an unmade bed; no fireplace, no mansion, no armchairs, no rug, no candles, no warm firelight. The man becomes the real-life version of himself, the man of the fourth (full figure) and fifth (face) images: {PAPIK_IRL}; no black shirt. The phone screen is blank and glows softly on his face. {HANDS} {NOTEXT} {IPHONE}

### switch_tear
7.1, the world switch before «Пока экран горит» (FourCouples.cpp, a silent page, author 2026-12-09): the dream tears off. Right, read first: the mansion of the whole chapter so far (`phone_hand_home`); left: the same moment in his real flat (`switch_irl`). The tear goes through his face, like `06_homebody/sozdatel_split`.
- purpose: мир Куни отрывается: особняк справа, его настоящая однушка слева, тот же человек с тем же телефоном
- gen: split switch_irl phone_hand_home 0.72 0.3
- world: both
- time: evening
- prompt: (no prompt: tools/art/zigzag_split.py rips the two pictures apart through his face)
- avoid: 0.62 0.05 0.30 0.45

### flat_phone
7.1, the anchor after the switch (FourCouples.cpp): where we are now. His one-room flat, the IRL Papik on the edge of his bed, the phone in his hands: she lives there now. Her rule of the screen is the next page (`phone_irl_kuni`).
- purpose: якорь после смены мира: его однушка, IRL Папик на краю кровати, телефон в руках, где теперь живёт она
- needs: switch_tear
- gen: ref, 1216x832
- world: irl
- time: night
- refs: switch_irl docs/locations/apartment/apartment.webp docs/characters/owner/papik-irl-full.png
- prompt: {IRL7} Wide shot of the small one-room flat of the second image in the evening, the same flat as in the first image: the dark desk with two monitors (one glowing cold blue) and a black computer case on the desk against the wall with hanging cables; the single white plastic window on the left wall with night city lights; the unmade bed by the right wall with a dark blanket. The young man of the first and third images ({PAPIK_IRL}) sits alone on the edge of the bed, elbows on his knees, holding the same smartphone in both hands and looking down at it; its screen faces him, away from the viewer, and lights his face softly. Quiet, ordinary, a little lonely. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.55 0.25 0.25 0.45
- papik: 0.68 0.38

### papik_face_home_hickey
7.1 (в доме), only after ch9 «Ночь» (`Moment::KUNI_LEFT_A_HICKEY_ON_PAPIKS_NECK`, raised in 04_crisis/01_crisis/Night.cpp: the night itself is before this chapter, so no `- needs:` here). In her world the hickey she left is on dream Papik's neck; FourCouples.cpp picks every `papik_face_home*` of the chapter opening through `homeFace()`. Silent: nobody names it. IRL his neck is clean (`flat_neck`).
- purpose: в её мире засос после «Ночи» есть: тот же Папик в особняке, на шее след
- gen: edit papik_face_home
- world: house
- has: hickey
- prompt: {EDIT_STYLE} Add one small hickey (a love bite) on the side of his neck: a soft reddish-purple oval bruise, about the size of a thumbprint, with slightly blurred edges, on HIS LEFT side of the neck (the viewer's right), below the jaw and above the open collar of the black shirt, clearly visible on the skin. Nothing else changes: keep his face, expression, hair, the black shirt, the gold chain, the warm daylight and the living room exactly. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60; 0.39 0.20 0.26 0.49
- papik: 0.50 0.48
- time: none

### papik_face_home_what_hickey
`papik_face_home_what` with the hickey (after the night, as `papik_face_home_hickey`).
- purpose: «что?» в её мире после «Ночи»: на шее тот же след
- gen: edit papik_face_home_what
- world: house
- has: hickey
- refs: papik_face_home_hickey
- prompt: {EDIT_STYLE} Add one small hickey (a love bite) on the side of his neck exactly like on the second image: a soft reddish-purple oval bruise, about the size of a thumbprint, with slightly blurred edges, on HIS LEFT side of the neck (the viewer's right), below the jaw and above the open collar of the black shirt. Nothing else changes: keep his baffled face, hair, the black shirt, the gold chain, the light and the room of the first image exactly. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: none

### papik_face_home_shout_vein_hickey
`papik_face_home_shout_vein` with the hickey (after the night, as `papik_face_home_hickey`).
- purpose: «НЕ НАЗЫВАЙ МЕНЯ ТАК» в её мире после «Ночи»: на шее тот же след
- gen: edit papik_face_home_shout_vein
- world: house
- has: hickey
- refs: papik_face_home_hickey
- prompt: {EDIT_STYLE} Add one small hickey (a love bite) on the side of his neck exactly like on the second image: a soft reddish-purple oval bruise, about the size of a thumbprint, with slightly blurred edges, on HIS LEFT side of the neck (the viewer's right), below the jaw and above the open collar of the black shirt. Nothing else changes: keep his shouting face, the red anger mark, the tension lines, hair, the black shirt, the gold chain, the light and the room of the first image exactly. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: none

### phone_hand_home_hickey
Base of the right half of `switch_tear_hickey` (art/base): `phone_hand_home` with the hickey on his neck.
- gen: edit phone_hand_home
- world: house
- refs: papik_face_home_hickey
- prompt: {EDIT_STYLE} Add one small hickey (a love bite) on the side of his neck, like the one on the second image: a soft reddish-purple oval bruise, about the size of a thumbprint, with slightly blurred edges, on the side of his neck that faces the viewer, below the jaw and above the open collar of the black shirt, clearly visible. Nothing else changes: keep his pose, his face in profile, the hand with the phone, the watch, the black shirt, the chain, the firelight and the living room exactly. {NOTEXT}
- time: evening

### switch_tear_hickey
`switch_tear` after ch9 «Ночь» (`Moment::KUNI_LEFT_A_HICKEY_ON_PAPIKS_NECK`): the dream half on the right keeps her hickey on his neck; the real half (left) has no neck in frame, the next panels show it clean (`flat_phone`, `flat_neck`). Silent.
- purpose: мир Куни отрывается; в её половине на шее засос, в настоящей его нет
- gen: split switch_irl phone_hand_home_hickey 0.72 0.3
- world: both
- has: hickey
- time: evening
- prompt: (no prompt: tools/art/zigzag_split.py rips the two pictures apart through his face)
- avoid: 0.62 0.05 0.30 0.45

### flat_neck
7.1, after `switch_tear_hickey` and `flat_phone`, only after ch9 «Ночь»: a silent close-up of the IRL Papik's neck in his flat. Clean: nobody left anything there. The reader compares it with the dream half of the tear above.
- purpose: IRL шея чистая: в её мире засос есть, здесь нет; немой кадр для сравнения
- gen: closeup flat_phone 0.70 0.27 0.22 0.30
- world: irl
- time: night
- refs: docs/characters/owner/papik.png
- prompt: The young man ({PAPIK_IRL}) looks down at the phone; his neck and the side of his throat above the white tank top are in the middle of the frame, the skin smooth and clean, no marks, no bruise, no hickey, lit cold blue by the monitor. Only what is in the first image, nothing new. {NOTEXT}
- avoid: 0.15 0.30 0.45 0.45
- papik: 0.35 0.55

### phone_irl_kuni
IRL: «пока экран горит, она на нём, во весь рост» (FourCouples, Party). Куня нарисована на экране самим артом.
- gen: ref, 1216x832
- world: irl
- refs: phone_hand docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Exactly the same hand, smartphone, framing and blurred background as in the first image. The phone screen now shows, small and full-length inside the screen, {KUNI} (second and third images) standing on a plain soft-lit background, arms crossed, looking up out of the screen at the viewer, unimpressed, tail curled. Only the screen changes. {NOTEXT} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: night

### phone_irl_kuni_sit
IRL: «Куня на экране, сидит, поджав ноги» / «Ждёт» (Workshop, Evening).
- gen: edit phone_irl_kuni
- world: irl
- prompt: {EDIT_STYLE} Change only the girl on the phone screen: she now sits on the floor of the screen hugging her knees, legs tucked under, looking up quietly, waiting, a little sad. Same girl, same clothes, same hair colours. Everything outside the screen stays exactly the same. {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.45
- time: night

### phone_down
IRL: «Телефон экраном вниз. По краю — светящаяся щель» (Workshop, Party).
- gen: ref, 1216x832
- world: irl
- refs: phone_hand
- prompt: {IRL7} Close-up of the same black smartphone as in the first image lying FACE DOWN on a plain surface (a windowsill or a small hallway shelf) in a dark evening flat, a thin line of light glowing out from under its edges onto the surface. Nobody in the frame, no hands. {NOTEXT} {IPHONE}
- avoid: 0.02 0.02 0.30 0.25
- time: night

### phone_down_bed_oldphone
Прежняя `phone_down_bed` (файл в `art/base/05_beforeparty/01_invitation/`): телефон не по канону (экраном вниз, но на задней крышке нет блока камер); база правки телефона (автор, 2026-11-22).
- gen: edit phone_down
- refs: kamori_easel
- prompt: {EDIT_STYLE} Change only the surface and the glow: the same black smartphone now lies FACE DOWN on an unmade bed, on a rumpled dark grey-blue blanket with soft folds, like the bed in the second image, instead of the windowsill; the thin line of light glowing out from under its edges is warm orange, like the phone on the bed in the second image, softly lighting the blanket folds around it. The same dark evening flat behind, out of focus. Nobody in the frame, no hands. {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### phone_down_bed
🖼 Evening «сначала дорисую»: «Телефон ложится на кровать экраном вниз» — the same phone on the unmade bed where the portrait loop (`kamori_easel`) finds it, glowing warm along its edges like there (the windowsill `phone_down` made it wander, w5 I1).
- gen: edit phone_down_bed_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone on the bed: redraw it as a modern iPhone 15 Pro ({IPHONE}). It lies FACE DOWN, so its back faces up: a flat titanium back with a square camera bump in its corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: the warm orange glow leaking from under its edges, the rumpled blanket, the window, the light and the framing. Exactly one such phone. No text, no letters.
- world: irl
- avoid: 0.02 0.02 0.30 0.25
- time: evening

### kuni_door
- gen: ref, 832x1216
- world: house
- refs: docs/characters/kuni/kuni-maid.png docs/locations/mansion/hall.webp
- prompt: New panel for the same anime manga. {STYLE} {KUNI} (first image) leans her shoulder on the doorframe of the room in the hall of the second image, arms crossed, ears turned toward the room, listening, a knowing half smile. Warm light. {HANDS} {NOTEXT}
- avoid: 0.30 0.05 0.40 0.30
- kuni: 0.50 0.15
- time: none

### palms
- gen: ref, 1216x832
- world: house
- refs: docs/characters/kuni/kuni-maid.png docs/locations/mansion/living.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up from his point of view: the GIRL of the first image holds out her two small slender empty open palms flat toward the viewer, her bare pale forearms reaching in from the bottom edge of the frame up to the elbow, at the very bottom edge only a hint of a short white-frilled black puff sleeve; absolutely NO long sleeves, NO dark shirt sleeves, NO shirt cuffs, NO wristwatch (these are her hands, not a man's), nothing in the hands, the living room softly blurred behind. Warm light, a hint of tremble. {HANDS} {NOTEXT}
- hair: hidden
- time: evening

### fingers
- gen: ref, 1216x832
- world: house
- refs: docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Close-up of two hands with fingers interlaced: his larger hand (shirt sleeve rolled up, silver watch on the left wrist, thin gold bracelet) and her small hand coming from the other side: her pale BARE forearm and wrist up to the edge of the frame, NO fabric on her arm at all, no sleeve in the frame, bare forearms, no cuffs (her maid dress has short puffed sleeves high on the upper arm, outside the frame). Exactly five fingers on each hand, clearly separate fingers, soft warm light, shallow depth of field. {HANDS} {NOTEXT}
- hair: hidden
- time: none

### fingers_reach
7.1 «это.»: её рука тянется к его, ещё не взяла — игрок держит (`gesture::Hold`), и пальцы сплетаются (`fingers`).
- frozen: выровнен по `fingers` и вклеен в него только по рукам (`tools/art/merge_frame.py data/img/05_beforeparty/01_invitation/fingers.webp data/img/05_beforeparty/01_invitation/fingers_reach.webp 0.08 0 0.92 1`): иначе комната дрожит при смене кадров
- gen: edit fingers
- world: house
- prompt: {EDIT_STYLE} One change only: the two hands are not touching yet: her small pale hand reaches from the right with open fingers toward his hand, a small gap of air between their fingertips; his larger hand (silver watch, thin gold bracelet) hangs open, relaxed. Her forearm stays BARE, no sleeve, no fabric on her arm. Exactly five fingers on each hand. Keep the same light, background, camera and framing. {HANDS} {NOTEXT}
- hair: hidden
- time: none

### fingers_touch
Кадр `fingers` (`gesture::Hold.frames`): кончики пальцев коснулись.
- frozen: выровнен по `fingers` и вклеен в него только по рукам (`tools/art/merge_frame.py data/img/05_beforeparty/01_invitation/fingers.webp data/img/05_beforeparty/01_invitation/fingers_touch.webp 0.08 0 0.92 1`): иначе комната дрожит при смене кадров
- gen: edit fingers
- world: house
- prompt: {EDIT_STYLE} One change only: the hands only just touch: her fingertips rest lightly on his fingers, not interlaced yet; his larger hand (silver watch, thin gold bracelet) turns toward hers. Her forearm stays BARE, no sleeve, no fabric on her arm. Exactly five fingers on each hand. Keep the same light, background, camera and framing. {HANDS} {NOTEXT}
- hair: hidden
- time: none

### bell
- gen: ref, 1216x832
- world: house
- refs: docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} Extreme close-up of the small golden cat bell on the black choker at the throat of the girl from the reference, the bell slightly blurred by a tremble, fine motion lines, chin and a few strands of navy hair at the edge, warm light. Below the choker only the black maid dress with its small white collar of the reference: NO open white shirt, no buttoned shirt collar. {NOTEXT}
- hair: hidden
- time: none

## 🖼 «Камори»: та же ночь (IRL, псевдоконцовка)

Автор: «папик никуда не сдвинулся, просто теперь дрочит не код, а кисть. про людей забыл». Псевдоконцовка уходит из её
мира в IRL, в квартиру пролога (`docs/locations/apartment/`), и повторяет ночь пролога кадр в кадр: каждая картинка —
edit-вариант кадра пролога с той же камерой, только вместо клавиатуры и IDE — кисть и холст с Камори. Рифму делает
картинка, текст повторяет фразы пролога («Комната. Стол. Монитор.» → «…Мольберт.», «Так.», «Потом.», «Утром отвечу.»).

### kamori_room
Rhyme of 00_prologue/room (Night, Loop): the same chair, the same pose, but a full-size floor easel with Kamori stands where the big monitor was (author: airbrushing is done at an upright canvas on a floor easel, never on the desk).
- gen: edit 00_prologue/room
- refs: portrait 02_world/02_workshop/workshop
- prompt: {EDIT_STYLE} Change only this: the big glowing monitor on the right is gone; in its place, just right of the desk, stands a tall full-size wooden FLOOR easel (an artist's studio easel with three long legs standing on the floor, its top higher than his head), and on it a big canvas stands UPRIGHT, vertical, at his eye level, facing him and partly the viewer; on the canvas is the unfinished airbrush portrait from the second image: the same silver-haired woman's glowing finished face, the body only sketched in blue-grey pencil lines. He sits in the same chair turned towards the easel; his right hand no longer types: it holds a thin airbrush (a small silver pen-like spray tool with a thin hose going down to the floor) raised to the upright canvas, the way the car hood stands upright on its stand in the third image; his left hand rests on the desk. Nothing lies flat on the desk except a rag over the keyboard, paint jars and brushes in a jar of murky water. The left monitor behind still glows the same cold blue and is the only light. Keep the young man, his white tank top, his tired face, pose, hair, gold chain, silver watch on his left wrist and thin gold bracelet on his right wrist, the blue gaming chair, the sleeping Bengal cat, the cables and the dark room exactly as they are. Night. {NOTEXT}
- avoid: 0.33 0.10 0.27 0.40; 0.68 0.14 0.22 0.26; 0.55 0.64 0.12 0.16
- he: 0.48 0.30
- cat: 0.61 0.73
- time: night
- has: cat

### kamori_room_rest
kamori_room with his left hand off the keyboard: he held the airbrush and typed at once (full-w8-I1 p29, both readers).
- gen: edit kamori_room
- prompt: {EDIT_STYLE} Change only his left hand: it no longer touches the keyboard; it rests loosely on his knee below the desk edge, holding a crumpled paint rag. The keyboard on the desk is covered by a paint-stained rag. Keep exactly as they are: his right hand with the thin airbrush raised to the upright canvas, his face, hair, white tank top, gold chain, silver watch, the floor easel with the silver-haired portrait, the blue chair, the sleeping Bengal cat, the glowing left monitor, the dark room and the camera. Night. {HANDS} {NOTEXT}
- avoid: 0.33 0.10 0.27 0.40; 0.68 0.14 0.22 0.26; 0.55 0.64 0.12 0.16
- he: 0.48 0.30
- cat: 0.61 0.73
- time: night
- has: cat

### kamori_hands
Rhyme of 00_prologue/hands («тык. тык-тык.» / «Так.»): the same close, slightly-from-behind camera on his hands, now at the upright canvas on the floor easel.
- gen: ref, 1216x832
- refs: kamori_room 00_prologue/hands portrait
- prompt: New panel for the same anime manga: same art style, colours and cold blue night monitor light as the reference images. Close-up over his shoulder, from slightly behind, like the second image: the young man's two hands in front of a big canvas standing UPRIGHT on the tall wooden floor easel from the first image (the canvas is vertical, it fills most of the frame, its wooden easel bar visible along the bottom edge); on the canvas the lower part of the airbrush portrait from the third image: the silver-haired woman's neck, shoulders and dress only sketched in blue-grey pencil lines, a little colour started. His right hand holds a thin airbrush (a small silver pen-like spray tool with a thin hose hanging down) close to the canvas, a fine mist of pale paint coming out onto it; his left hand holds the hose. Specks of paint on his fingers. Exactly five fingers on each hand, slender smooth hands with no visible veins, the silver wristwatch on his LEFT wrist, the thin gold bracelet on his RIGHT wrist. The glowing monitor out of focus at the edge behind. Night. {NOTEXT}
- avoid: 0.15 0.20 0.75 0.80
- time: night

### kamori_desk
Rhyme of 00_prologue/desk («Потом.» / «Утром отвечу.»): the same cold plate and cans, now among brushes and paint.
- gen: edit 00_prologue/desk
- prompt: {EDIT_STYLE} Change only this: add painting things around the same cold untouched plate of food and the tin cans: a glass jar of murky grey-blue water with several brushes in it, a few squeezed paint tubes, a small airbrush colour cup, a rag with paint stains lying over the keyboard, a few drops of paint on the desk. The fork, the plate with the cold food, the cans and the cold blue night light stay exactly as they are. No people, no animals. {NOTEXT}
- avoid: 0.12 0.15 0.86 0.75
- time: night

### kamori_face
Rhyme of 00_prologue/face: the same tired face in the same monitor light, a smear of paint on his cheek. His «я теперь художник».
- gen: edit 00_prologue/face
- prompt: {EDIT_STYLE} Change only this: a small smear of pale grey-blue paint on his cheek and a few specks of paint on his fingers; he is looking at something just in front of him (a canvas outside the frame) with the same tired, half-closed eyes and a faint satisfied smile. Keep his face, dark circles under the eyes, hair, pose, white tank top, gold chain, the dark room and the cold blue light exactly as they are. {NOTEXT}
- avoid: 0.38 0.02 0.50 0.80; 0.48 0.19 0.27 0.51
- he: 0.64 0.44
- time: night

### kamori_stack
The portraits piling up: along the wall by his bed, a dozen canvases of the same Kamori face; the cat asleep on top of them.
- gen: ref, 1216x832
- refs: docs/locations/apartment/apartment.webp portrait 00_prologue/cat
- prompt: {IRL7} The same small dark one-room flat at night as in the first image, cold blue monitor light from the left outside the frame, the unmade bed with a dark blanket on the right. Along the wall and on the floor by the bed lean many canvases, a dozen or more, stacked in overlapping rows, some on the bed: every canvas is the same unfinished airbrush portrait from the second image, the same silver-haired woman with the same glowing face, slightly different stages (some only sketched, some almost finished), all looking at the viewer. On the top of the stack the golden Bengal cat from the third image sleeps curled up. Clutter: paint tubes and brushes on the floor. No people. {NOTEXT}
- avoid: 0.28 0.00 0.72 0.78
- cat: 0.48 0.12
- time: night
- has: cat

### kamori_easel
🖼 the portrait loop (Portrait.cpp) in his IRL flat: a wide shot, he stands at the full-size floor easel by the window, the phone face down on the bed behind him with a thin glowing line along its edges (Kuni waits in it).
- gen: ref, 1216x832
- refs: docs/locations/apartment/apartment.webp kamori_room docs/characters/owner/papik-irl-full.png 02_world/02_workshop/workshop
- prompt: {IRL7} The same small one-room flat as in the first image in the evening: the last dusky blue light in the white plastic three-pane window on the left wall, the dark desk with the two dark monitors and the PC case with the sleeping golden Bengal cat on it further right. By the window stands a tall full-size wooden FLOOR easel (three long legs on the floor, its top higher than his head) with a big canvas standing UPRIGHT on it: the unfinished airbrush portrait of the silver-haired woman from the second image. In front of it {PAPIK_IRL} (third image) stands, seen from behind and the side, his face in profile, airbrushing the canvas with a thin silver airbrush on a hose, the way the car hood stands upright on its stand in the fourth image. On the unmade bed behind him a black smartphone lies FACE DOWN, a thin line of light glowing out from under its edges. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.30 0.14 0.30 0.40; 0.62 0.08 0.26 0.62; 0.85 0.78 0.13 0.12
- papik: 0.75 0.22
- cat: 0.66 0.38
- time: evening
- has: cat

### kamori_easel_dark
The same frame later: the phone on the desk no longer glows (Portrait «…ладно.», nobody waits).
- gen: edit kamori_easel
- prompt: {EDIT_STYLE} Change only this: the black smartphone lying face down on the unmade bed no longer glows: no light comes out from under its edges, it is just a dark object. The window is a little darker, almost night. Everything else stays exactly the same: the man at the easel, the canvas, the airbrush, the cat, the desk, the monitors. {NOTEXT} {IPHONE}
- avoid: 0.30 0.14 0.30 0.40; 0.62 0.08 0.26 0.62; 0.85 0.78 0.13 0.12
- papik: 0.75 0.22
- cat: 0.66 0.38
- time: evening
- has: cat
### portrait
- gen: ref, 832x1216
- refs: docs/characters/kamori/kamori-full.png
- prompt: New panel for the same anime manga. {STYLE} An unfinished airbrush portrait on a canvas on an easel: the woman from the reference (Kamori), the face finished and glowing, the dress half sketched in blue-grey pencil lines, tubes and an airbrush in the corner. Studio light. No frame text. {NOTEXT}
- avoid: 0.30 0.10 0.40 0.40; 0.45 0.24 0.11 0.10
- kamori: 0.50 0.30
- time: none

### door_empty_umbrella
- gen: ref, 1216x832
- refs: docs/locations/mansion/study.webp
- prompt: New panel for the same anime manga. {STYLE} Exactly the study from the first image, from the same viewpoint as the panel with the easel, but the doorway is empty: nobody in it, a black umbrella leans on the wall by the door. Everything is a little too still, the light flat. Nobody in the frame. {NOTEXT}

### door_empty
- gen: edit door_empty_umbrella
- prompt: {EDIT_STYLE} Change only this: remove the black umbrella that leans by the armchair/door on the left completely, there is no umbrella, no stick and nothing leaning on the wall; the floor and the wall there are just empty. Nobody in the doorway. Everything else stays exactly the same. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40
- time: night

## 7.6 Мэй: 1% в день

### phone_crack
- gen: edit phone_hand
- world: irl
- prompt: Make the glass of the whole image look cracked like a shattered window: thin white fracture lines radiate over the whole picture from the centre, a few shards slightly displaced, colours slightly desaturated and a faint digital noise at the edges. Keep the content readable.
- avoid: 0.41 0.15 0.20 0.62
- screen: 0.42 0.17 0.172 0.568
- time: none

### kuni_cold
- gen: ref, 832x1216
- refs: docs/characters/kuni/kuni-maid.png docs/locations/mansion/study.webp
- prompt: New panel for the same anime manga. {STYLE} {KUNI} (first image) in the study doorway of the second image, a white teacup on a saucer in her hands, ears forward, the bell on her choker, her face cold and closed: mouth a flat straight line, NO smile, no fang, no blush, eyes level and unreadable, ears slightly turned back, the tail hanging straight down, motionless; cold flat grey-blue light from the screen in the room. {HANDS} {NOTEXT}
- avoid: 0.30 0.05 0.40 0.30; 0.41 0.20 0.17 0.12
- kuni: 0.50 0.28
- time: none

## v4: кадры, которые заменили v3

Код `story/src/story/05_beforeparty/01_invitation/` и `Edge*.cpp` стоит на новых кадрах ниже. Устаревшие v3-кадры (зонт, `party_enter`, `kuni_window`,
`movie_home`, `irina_*`, мастерская Яры, `ticket`, `bag_shirt`, `nika_call`, `e_kkkk`, `e_*dawn/door/friday`) удалены вместе с файлами.
`pinky` и `e_monitor` остались вспомогательными (`art/base/05_beforeparty/01_invitation/`): это исходники правок `pinky_glass` и `e_monitor_morning`.

### movie_flat
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/apartment/apartment.webp docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga. {STYLE} His apartment of the first image in the evening: a laptop with a film on the desk, the phone leaning on a mug beside it, the screen glowing softly, he sits at the desk relaxed; no fireplace, no second person. {HANDS} {NOTEXT} {IPHONE}
- papik: 0.75 0.22
- time: night

### phone_irl_kuni_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit phone_irl_kuni
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- world: irl
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: night

### phone_irl_kuni_sit_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit phone_irl_kuni_sit
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- world: irl
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.45
- time: night

### kuni_door_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit kuni_door
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- world: house
- avoid: 0.30 0.05 0.40 0.30
- kuni: 0.50 0.15
- time: none

### kuni_cold_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit kuni_cold
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.30 0.05 0.40 0.30
- kuni: 0.50 0.15
- time: none

### kuni_chats_flat
ch8 «Чаты» on 💀 SELF_LOW (w2 I#2): she reports the chats like a report, nothing for herself; the lit faces lied there.
- gen: edit 06_finale/02_her_chats/kuni_chats
- prompt: {EDIT_STYLE} Change only her facial expression: polite and flat, an empty dutiful look, mouth a small straight line with NO smile, no fang, no blush, eyes level and dull looking slightly past the viewer, ears slightly lowered, the tail hanging still. Everything else stays exactly the same: her hair (dark navy-blue with sky-blue ends, the same length), whiskers, choker with the bell, clothes, the phone in her hands, the pose, the living room, the light. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.15 0.22
- kuni: 0.49 0.33
- time: evening

### kuni_chats_flat_pink
- gen: edit 06_finale/02_her_chats/kuni_chats_pink
- prompt: {EDIT_STYLE} Change only her facial expression: polite and flat, an empty dutiful look, mouth a small straight line with NO smile, no fang, no blush, eyes level and dull looking slightly past the viewer, ears slightly lowered, the tail hanging still. Everything else stays exactly the same: her hair (dark navy-blue with pink ends, the same length), whiskers, choker with the bell, clothes, the phone in her hands, the pose, the living room, the light. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88
- kuni: 0.50 0.30
- time: evening

## Сёстры и ИТД: 7.10 «Чаты Куни», «что стало с ними», титры, стингер

Персонажи: `docs/characters/yuki/` (Юки — сестра: внешность Куни, но белые волосы, янтарные глаза, без усов; колокольчик
только у Куни), `docs/characters/itd-chan/` (лисодевочка: рыжие волосы и глаза, лисьи уши и хвост, свободная белая
футболка, чокер «ИТД» без колокольчика). Аватарки — вспомогательные (`art/base/05_beforeparty/01_invitation/`), идут в `refs` экранов. Экран
телефона нарисован артом (аватарка, пузырь голосового, цифры длительности — цифры не зависят от языка), текст поверх —
движок (`screen()` + `screenArea()` в сценарии).

### papik_face_home_night
7.6 Mei, «Поздно вечером»: papik_face_home has sunny windows behind him, the two panels above it are night with rain (full-w5-G p14, both readers).
- gen: edit papik_face_home
- world: house
- prompt: {EDIT_STYLE} Change ONLY the light and the time of day: it is now late evening, night outside. The tall windows behind him are dark night blue with raindrops and rain streaks on the glass, no daylight, no sun, no sunlit curtains; his face and the room are lit warmly and softly from the side by the fireplace and a table lamp, with deeper shadows. Everything else stays exactly the same: his face, his expression, his hair, the black shirt, the chain, the room, the composition. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60; 0.39 0.20 0.26 0.47
- papik: 0.50 0.49
- time: night

## full-w8-I2

### phone_irl_kuni_hurt
💀 «а можно я сама решу, когда мне—» cut off, and «Весь звонок молчит»: the same calm arms-crossed drawing for both read as nothing happening to her (reader review full-w8-I2 p5/p13).
- gen: edit phone_irl_kuni
- prompt: {EDIT_STYLE} Only the small catgirl on the phone screen changes: she now hugs her own elbows, her head turned down and away, eyes lowered and hurt, mouth a small closed line, cat ears flattened back, tail hanging down; a manga gloom effect on her ONLY: dark vertical hatching lines over her forehead and eyes, a small dark scribbled cloud above her ears. Keep exactly as they are: her face shape, hair and its colours, the maid dress with short puffed sleeves, the hand, the phone, the blurred room, the light, the composition. {NOTEXT} {IPHONE}
- world: irl
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: night

### phone_irl_kuni_hurt_pink
After the inv5 cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins). An edit of the blue hurt twin, hair only.
- gen: edit phone_irl_kuni_hurt
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, her lowered eyes and the gloom hatching, ears, clothes, pose, the hand, the phone, the background. {IPHONE}
- world: irl
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: night

### phone_hand_home_close
Крупный план `phone_hand_home` для 05_beforeparty/01_invitation/Chapter7.cpp:96: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup phone_hand_home 0.3386 0.2361 0.2312 0.1900
- time: evening
- world: house
- screen: 0.4689 0.2045 0.3893 1.4470
- prompt: the same as the first image. The phone is a modern iPhone 15 Pro: a small black pill-shaped Dynamic Island at the top centre of the screen (NOT a notch), very thin even black bezels, flat dark titanium frame, no logo. {IPHONE}
