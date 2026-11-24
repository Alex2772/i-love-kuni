# Арт: интерлюдия II «чем я могу вам помочь»

Ночь, зеркало, Ассистент. Холоднее и тише, но тёплый свет дома сохраняется. Канон — `docs/characters/`, `docs/locations/mansion/`. Формат — `docs/art/README.md`.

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

## II.1–II.6

### bathroom_mirror
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/bathroom.webp docs/characters/kuni/kuni-shirt.png docs/characters/kuni/kuni-face.png docs/characters/governess/governess-full.png
- prompt: {STYLE} The same bathroom as in the first image, night, candles. The girl ({KUNI}, {KSHIRT}, exactly as in the second and third images) stands at the sink brushing her teeth seen from the side-back, a toothbrush in her mouth. In the big mirror in front of her: her own reflection, and just behind her shoulder the tall figure of the assistant ({GOVERNESS}, as in the fourth image), standing straight, looking at the viewer through the mirror. Only the mirror reflection shows the assistant, nobody stands behind the girl in the room. Colder, eerie. {HANDS}
- avoid: 0.11 0.01 0.17 0.57; 0.32 0.27 0.16 0.68
- kuni: 0.42 0.30

### toothpaste
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/bathroom.webp
- prompt: {STYLE} Close-up of a white porcelain sink in the bathroom at night; a blob of white toothpaste slowly drips from the tap area of a tube edge into the basin, a toothbrush lying on the rim. Candle glow. No people, no text on the tube.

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

### notebook_bed
«Под утро она достаёт тетрадь» (`ch2/Diary2`): the paper notebook in bed, no phone (reader review full-w2-B #4).
- gen: edit phone_bed
- phone: none
- time: night
- refs: data/img/inv1/diary.webp docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same girl in the same bed under the same blanket, but she has sat up a little and instead of the phone she holds open on her knees the brown leather notebook of the second image, a pen in her hand, looking down at the page thoughtfully; a low candle stub burns on the night table beside, a thin line of grey dawn light comes from the window. No phone anywhere, no screen glow. Everything else stays the same: her face, hair, ears, the oversized black shirt, the room. {HANDS} No text, no letters, no speech bubbles.
- avoid: 0.30 0.20 0.40 0.40
- kuni: 0.73 0.37

### pillow_laugh
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/kuni_room.webp docs/characters/kuni/kuni-shirt.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} The same dim night bedroom. The girl ({KUNI}, {KSHIRT}) lies face-down hugging a pillow, her face pressed into it, shoulders shaking with laughter, her ears and tail twitching, the smartphone glow on the blanket. Funny and warm. {HANDS} {IPHONE}
- avoid: 0.25 0.25 0.50 0.50
- kuni: 0.45 0.50

### grey_glove
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/kuni_room.webp docs/characters/governess/governess-full.png
- prompt: {STYLE} Extreme close-up in the dark bedroom: a girl's small finger hovering over a smartphone screen which is a completely blank evenly lit pale-grey screen with nothing on it, and over her hand lies another hand in a grey Victorian glove pressing down gently on it. Cold desaturated grey light only on the glove. No faces. {HANDS} {IPHONE}
- screen: 0.30 0.35 0.40 0.45

### grey_glove_bed
- gen: ref, 1216x832
- time: night
- refs: phone_bed docs/characters/governess/governess-full.png
- prompt: {STYLE} Extreme close-up continuing the previous panel (the first image): her small hand in the sleeve of the oversized black shirt holds the same smartphone in the same dark bedroom over the same brown blanket; on the screen a wide flat grey rounded-rectangle button with no text at the bottom; over her hand a second hand in a plain pale grey Victorian glove (cuff of a dove-grey dress sleeve, no lace) reaches in and presses her finger down onto the button. Cool desaturated grey light only on the glove. No faces. {HANDS} {IPHONE}
- screen: 0.36 0.21 0.172 0.50 -18

### grey_hover_bed
Only her hand with the phone: her second hand over the button read as an artifact (author 2026-11-24, Template.cpp:21).
- gen: ref, 1216x832
- time: night
- refs: grey_glove_bed
- prompt: {EDIT_STYLE} Remove the grey-gloved hand and the grey sleeve completely, and no other hand comes in instead: only her one hand holding the smartphone stays, exactly as it is, with the oversized black shirt sleeve at its wrist in the bottom right. Where the glove and sleeve were, the brown blanket and the dark bedroom continue. No second hand, no extra fingers, no gloves anywhere. {HANDS} {IPHONE}
- screen: 0.36 0.21 0.172 0.50 -18

### hall_tail
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/hall.webp docs/characters/kuni/kuni-shirt.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} The dark entrance hall at night. The study door at the right edge is OPEN ajar by a hand's width, the leaf swung inward, and a bright warm golden strip of lamp light pours out of the gap and falls in a long glowing wedge across the dark checkered floor onto her bare feet; the rest of the hall stays dark. The girl ({KUNI}, {KSHIRT}, exactly as in the second and third images) stands small near the stairs seen from the side, listening, her tail hanging low and her ears down. Quiet, lonely. {HANDS}
- avoid: 0.62 0.33 0.18 0.62
- kuni: 0.71 0.40

### over_shoulder
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/study.webp docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} Over his shoulder in the dim study at night: the back of the man's head and shoulder in the foreground ({HIM}, {SHIRT}), his hand with the silver watch on the LEFT wrist holding a smartphone whose screen is a completely blank evenly lit pale-grey screen with nothing on it and glows in the dark. Only lamp light. {HANDS} {IPHONE}
- screen: 0.30 0.35 0.40 0.45

### tea_left
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/study.webp
- prompt: {STYLE} Still life: a white teacup on a saucer left on the green leather desk at the elbow of a sitting man, a thin line of steam rising; the edge of his black sleeve, his silver watch on the LEFT wrist, the lamp glow. Quiet. {HANDS}


## Дозаказ после читательского прогона c4a (стр. 104–105: арт не совпадал с текстом)

### tray_formula_base
Без рукавов (MAID этого файла — «sleeveless»): база для `tray_formula`.
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/study.webp docs/characters/kuni/kuni-face.png docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} The dim study at night, warm lamp glow. In the foreground right the man ({HIM}, {SHIRT}) sits at the green leather desk half turned, looking at a white teacup on a saucer placed at his elbow, politely neutral face. Left, standing a little too straight and stiff, the maid girl ({KUNI}, {MAID}) holds an EMPTY silver tray flat against her apron with both hands, her ears pressed flat, tail still, a polite empty smile that does not reach her eyes (the same blank smile as a servant reciting a formula). Exactly two people, nobody else. {HANDS}

### tray_formula
Канонические рукава-фонарики (reader review w10 b, стр. 13: на базе плечи голые, как у сарафана).
- gen: edit tray_formula_base
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} Change only the maid girl's dress at the shoulders: give her the short puffed black sleeves of the maid uniform in the second image: round puffy black puff sleeves covering her shoulders and ending at the upper arm with a small white frill; her forearms, wrists and hands stay bare (no cuffs, no long sleeves). Keep exactly as they are: her face, her blank polite smile, her hair exactly the same deep dark navy blue with sky-blue ends, her ears, the white frilled apron, the empty silver tray in her hands, the man, the desk, the teacup, the lamps and the whole study. {HANDS}
- shows: форма горничной с рукавами-фонариками, пустой поднос
- time: night

### notebook_dawn
- gen: ref, 1216x832
- time: morning
- refs: phone_bed
- prompt: {STYLE} Close-up from above-side: the girl's small hand in the sleeve of the oversized black shirt holds a pen over an open old paper notebook with cream pages on the brown blanket, she has just written one short line of handwriting-like scribble (no readable text, only a wavy ink line); a thin line of grey dawn light comes in from the dark window, a candle stub burning low beside. No face, only the hand, the pen, the notebook and the blanket. {HANDS}
- screen: 0.25 0.72 0.50 0.17 -12

### notebook_page
The entry on the page, close: on `notebook_dawn` the handwriting was readable but small (QA w3/w4 №3).
- gen: edit notebook_dawn
- time: none
- prompt: Keep the exact same anime art style, colours and lighting as the first image (the grey dawn light from the window, the low candle). New camera: an extreme close-up looking straight down at the open old paper notebook on the brown blanket. The LEFT cream paper page fills almost the whole frame, flat and evenly lit, with a narrow strip of the brown blanket at the frame edges and the spine at the right. The girl's small hand in the sleeve of the oversized black shirt ({HANDS}) holds the pen at the right edge of the frame, the nib resting near the right margin of the page. The page is completely blank: no writing, no scribble, no ink lines, no text, no letters, no numbers. No speech bubbles, no watermark, no panel borders.
- shows: страница тетради крупно, её рука с пером справа (запись пишет движок)
- avoid: 0.70 0.42 0.30 0.58
- screen: 0.11 0.14 0.56 0.52

### phone_bed_close
Her face close up over the phone in bed (repeated_frame_debt: inv2/phone_bed on every Interlude II page, 2026-11-14).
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

### phone_bed_top_oldphone
Прежняя `phone_bed_top` (файл в `art/base/inv2/`): телефон не по канону (квадратный блок с двумя камерами + вспышка (11/12)); база правки телефона (автор, 2026-11-22).
- gen: edit phone_bed
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} New camera: straight from above. The same girl lies on her back in the bed in the dark, her long navy-blue hair with sky-blue ends spread over the pillow, ears flat on the pillow, his oversized black shirt, the blanket up to her chest. She holds the smartphone up above her face with both hands, its back toward the camera, its glow on her face; she does not look at it, her eyes have drifted off it to the ceiling, thoughtful, a little sad. The phone is at the lower left, her face in the middle right. {HANDS} No text, no letters. {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### phone_bed_top
She lies on her back holding the phone above her face, seen from above (repeated_frame_debt: inv2/phone_bed, 2026-11-14). Redrawn whole (author 2026-11-23: the old iPhone looked pasted on at the last moment): an edit of phone_bed_ceiling, her eyes on the screen instead of the ceiling.
- gen: edit phone_bed_ceiling
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change ONLY her eyes: she now looks up at the phone screen she holds above her (her eyes turned up toward the phone, its glow in her eyes), calm, a little sleepy. Keep the phone, her hands, her hair colour (dark navy-blue with lighter sky-blue tips, exactly as in the input, not teal), the face, the bed and the light exactly as they are. {HANDS}
- time: night
- kuni: 0.72 0.5
### phone_flat_hand
The flat phone in her hands: the same straight-on screen as phone_flat, her fingers in the oversized black shirt sleeves on its edges, so the chat panel is not the same frame on every page (repeated_frame_debt: inv2/phone_flat, 2026-11-14). w24 d: под телефоном вышли лишние кисти/тёмное пятно — только две руки, больше ничего.
- gen: edit phone_flat
- time: night
- prompt: {EDIT_STYLE} Keep the phone exactly as it is: the same size, the same position, the same straight-on flat view and the same completely blank pale grey screen with nothing on it; the screen must not be covered anywhere. Add only her two hands holding it, and nothing else: exactly two hands, one at each bottom corner. Each hand shows only its thumb pressed on the bottom corner of the phone frame and the tip of one finger beside it, the rest of the hand hidden in the cuff of an oversized black men's shirt sleeve that comes in from the bottom-left and the bottom-right corner of the picture. Under and between the two sleeves, below the phone, there is only the dark warm bedroom shadow and a soft rumpled blanket: no other hands, no extra fingers, no dark shapes, no palms under the phone. The fingers and thumbs stay OUTSIDE the screen, nothing overlaps the glass. {HANDS} No text, no letters. {IPHONE}
- screen: 0.235 0.035 0.53 0.72

## Дозаказ после читательского прогона full-w6-B

### phone_bed_ceiling_oldphone
Прежняя `phone_bed_ceiling` (файл в `art/base/inv2/`): телефон не по канону (две камеры, как phone_bed_top); база правки телефона (автор, 2026-11-22).
- gen: edit phone_bed_top_oldphone
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change ONLY her hair colour, nothing else: make her long hair dark navy-blue (deep dark blue, almost black-blue in the shadows) exactly like the hair of the girl in the second image, with only the last tips turning lighter sky-blue. No light teal, no cyan, no pale blue hair. Keep the same hair shape and spread over the pillow, the same face, eyes, ears, shirt, blanket, phone, pose, light and composition. {HANDS} No text, no letters. {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### phone_bed_ceiling
She lies on her back in bed seen from straight above, the phone held up over her chest, her eyes drifted off it to the ceiling. Redrawn whole from references (author 2026-11-23: the old iPhone looked pasted flat onto her chest at the last moment, fingers around it not holding it); the old frames stay as `*_oldphone` bases.
- gen: ref, 1216x832
- refs: docs/locations/mansion/kuni_room.webp docs/characters/kuni/kuni-shirt.png docs/characters/kuni/kuni-face.png docs/props/iphone/iphone-back.webp
- prompt: {STYLE} Kuni's bedroom as in the first image, at night in the dark, seen with the camera straight from above the bed: the bed with its dark iron head along the top edge, a brown pillow and a brown blanket, a night table with one low candle at the upper right, dark wooden floor around; her head on the pillow at the middle right of the frame, her body along the bed toward the left, the blanket covers her from the waist down to beyond her feet (no legs, no feet, no knees visible, only the smooth blanket). The girl ({KUNI}, {KSHIRT}) lies on her back under the blanket up to her waist, her long hair spread over the pillow. She holds the smartphone up in the air up in the air with BOTH small hands, about a forearm's length above her chest, elbows resting on the mattress at her sides, the phone tilted toward her face, so it is clearly in the air and not lying on her chest; the phone and her hands are drawn at their real small size, about as long as her face, no wide-angle distortion, no giant foreground hand; and casts a small soft shadow on the shirt. The phone's back faces the camera, held naturally: the fingers of both hands wrap around its back and sides, the thumbs out of sight on the screen side, the hands in correct perspective with the phone, part of one drawing, the same line work and the same shading. Its screen glow (we do not see the screen) lights her face, chin and fingers from below with a cold pale light. Her eyes have drifted off the phone up to the ceiling, thoughtful, a little sad, ears relaxed on the pillow. {IPHONE}: the back exactly like the phone in the fourth image, dark graphite titanium, a square camera bump with exactly three round lenses in a triangle and a small flash, no logo. Exactly one phone. {HANDS}
- time: night
- kuni: 0.72 0.5
### grey_glove_pale_oldphone
Прежняя `grey_glove_pale` (файл в `art/base/inv2/`): телефон не по канону (толстые рамки с прорезью динамика, коричнево-золотой корпус); база правки телефона (автор, 2026-11-22).
- gen: edit grey_glove
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change only the bare hand under the grey glove: make it a small slender girl's hand with fair pale porcelain skin (as pale as the face of the girl in the second image), delicate thin fingers, short neat nails; no tan, no orange or brown skin, not a man's hand. Keep the grey glove, the phone, the blank pale-grey screen, the dark room and the composition exactly. {HANDS} No text, no letters. {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### grey_glove_pale
grey_glove with her own small fair hand under the glove: the hand under it looked tanned and male (full-w6-B, стр. 56, 58).
- gen: edit grey_glove_pale_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone lying on the table: redraw it as a modern iPhone 15 Pro ({IPHONE}). It shows its front: an all-screen front with thin even black bezels on all four sides, rounded corners, a small black Dynamic Island pill at the top centre of the screen; NO home button, NO speaker slot, NO thick bezels, a dark titanium frame. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: the plain white-lit screen with nothing on it, the girl's pale finger touching it, the grey glove over her hand, the dark room, the light and the framing. Exactly one such phone. No text, no letters.
- time: night
- screen: 0.30 0.35 0.40 0.45

## Манпу, волна 8 L1 (остатки рецензий)

### hall_tail_gloom
«Куня стоит в темноте коридора. Хвост вниз.» (`ch2/Spy`).
- gen: edit hall_tail
- prompt: {EDIT_STYLE} Add a manga gloom effect around the girl only: hand-inked dark vertical hatching lines hanging down over her head and shoulders and a dark wavy aura line along her drooping tail. Keep the dark hall, the light from the study door on the floor, her pose, her hair and the camera exactly. No text, no letters.
- shows: хвост вниз, уныние
- avoid: 0.62 0.33 0.18 0.62
- kuni: 0.71 0.40
- time: night

## Миниигра «Крестики-нолики» (`ch2/Chess`)

### ttt_table
Стол для крестиков-ноликов с e2e4 (`kn::ticTacToe`): сетку, ✕/○, ники игроков и счёт рисует движок на листе
(`screen`). Её стол в комнате, ночь; без людей и без игры на бумаге.
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/kuni_room.webp
- prompt: {STYLE} A top-down view straight from above onto the small old wooden writing desk of the bedroom in the first image, at night: warm dark-brown wood with visible grain and small scratches, lit by a single candle in a brass holder in the top left corner. In the middle of the desk lies one clean sheet of light squared school notebook paper (faint grey-blue grid of small squares), flat, square, slightly rotated, about two thirds of the frame height, completely empty: nothing written or drawn on it. Beside the sheet on the right: a short wooden pencil with a worn eraser, a smartphone lying face down, a small cup of tea. Around the edges a few cards of a tarot deck face down and a curled blue ribbon. No people, no hands, no grid of tic-tac-toe, no marks, no text, no letters, no numbers. {IPHONE}
- shows: пустой лист в клетку на её столе, карандаш, свеча
- screen: 0.31 0.22 0.38 0.64

### ttt_kuni_avatar
Аватарка Куни в полоске игрока под доской (`TicTacToeArgs::playerAvatar`, как на chess.com): квадрат, крупно лицо.
- gen: ref, 832x832
- time: none
- refs: docs/characters/kuni/kuni-face.png
- prompt: {STYLE} A square game profile picture: a head-and-shoulders portrait of the catgirl of the first image (exactly her face, her hair colour and length, her eyes, cat ears and whiskers), a small confident smile with the small fang, the black maid dress collar with the white frill and the black choker with the small golden bell, centred, on a plain soft night-blue background. No text, no letters, no frame.
- shows: Куни, лицо, для аватарки
