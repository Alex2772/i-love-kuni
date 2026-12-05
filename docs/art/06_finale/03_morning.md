# Арт: 06_finale/03_morning

Картинки: `data/img/06_finale/03_morning/`, сцены: `story/src/story/06_finale/03_morning/`, список id: `story/src/story/06_finale/03_morning/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch3.md`, `ch7.md`.

Из `ch3.md`:

Бытовая неделя, мука и чаты. Канон: `docs/characters/`, `docs/locations/mansion/`. Текста на картинках нет, экраны пустые. Формат — `docs/art/README.md`.

Из `ch7.md`:

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Картинки: `data/img/06_finale/03_morning/`. Сцены — `story/src/story/06_finale/03_morning/`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
`09-epilogues.md`. Фансервис — целомудренная камера (руки, пальцы, волосы). Текста на картинках нет: экраны, записки
и телефоны рисует движок (`screen()`), поэтому у них пустой экран и разметка `- screen:`.
Флешбэки главы 8 — выцветшие (`Tone::MONO`) версии кадров прошлых глав, новых картинок не требуют.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK: the slim young man from the reference (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, brown eyes, calm face; black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, a thin plain gold chain necklace with NO pendant, a silver steel wristwatch on his LEFT wrist, a very thin delicate gold chain bracelet on his RIGHT wrist, black trousers
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with short puffed sleeves ending at the upper arm with a small white frill, bare forearms and wrists, no cuffs, with a black bow, white frilled apron, white frilled headband, black stockings
- define KCONF: (her own look from Глава 9 «Утро» on, only at high kunisCharacterDevelopment: Moment::KUNI_SHOWED_HER_OWN_LOOK) the petite catgirl from the reference (NOT a maid here): long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small GOLDEN bell, a long blue cat tail; her own home clothes: a loose cropped black t-shirt with short sleeves (no bra; small chest), bare slim belly with the navel showing, a short black pleated skirt, black over-the-knee socks; a cheeky, self-assured, teasing look
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define CAT: the golden bengal cat from the reference, leopard-like rosettes on golden fur, green eyes
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define STYLE_CH3: New panel for the same anime manga. Use the attached images as references and keep exactly their soft painterly anime art style, line work and colour palette. Warm candlelight, firelight and soft daylight in an old 18th-century style manor, deep warm brown shadows, no cold blue light indoors. No text, no letters, no logos, no speech bubbles, no frames.
- define HIM: a slim wiry man about 27, dark chestnut-brown hair with an undercut (shaved left side), longer top swept into a fringe over his right side of the forehead, brown eyes, calm thoughtful face, thin gold chain necklace without pendant, silver steel wristwatch on his LEFT wrist, very thin delicate gold chain bracelet on his RIGHT wrist
- define SHIRT: black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, black trousers
- define KUNI_CH3: a petite anime catgirl, long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin cat whiskers on her cheeks, a small fang, bright blue eyes, black choker with a small golden bell, long blue cat tail
- define MAID: sleeveless black maid dress (bare arms, no sleeves, no cuffs) with a black bow, white frilled apron, white frilled maid headband, black stockings, black mary jane shoes
- define HANDS_CH3: anatomically correct hands, exactly five fingers on each hand, no visible veins

## 3.3 Галерея

### laugh_together
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE_CH3} The same living room, fireplace glow. The man ({HIM}, {SHIRT}) and the girl ({KUNI_CH3}, {MAID}) sit shoulder to shoulder on the sofa both laughing out loud, her eyes squeezed shut and her fang showing, him with his head thrown back and a real wide smile, her tail curling around his arm. Warm and happy. Exactly as in their references. {HANDS_CH3}
- avoid: 0.20 0.15 0.60 0.60
- papik: 0.71 0.25
- kuni: 0.55 0.35

## 🖼 «Камори»: та же ночь (IRL, псевдоконцовка)

Автор: «папик никуда не сдвинулся, просто теперь дрочит не код, а кисть. про людей забыл». Псевдоконцовка уходит из её
мира в IRL, в квартиру пролога (`docs/locations/apartment/`), и повторяет ночь пролога кадр в кадр: каждая картинка —
edit-вариант кадра пролога с той же камерой, только вместо клавиатуры и IDE — кисть и холст с Камори. Рифму делает
картинка, текст повторяет фразы пролога («Комната. Стол. Монитор.» → «…Мольберт.», «Так.», «Потом.», «Утром отвечу.»).

### study_nobody
🍼/🐾 porch: «в окне кабинета горит экран макбука»: the study empty (study_macbook had both of them in it; n_baby, both readers: «кто в кабинете?»).
- gen: edit 03_memory/05_cabinet/study_macbook
- prompt: {EDIT_STYLE} Change only this: the study is EMPTY: remove the cat-eared maid girl and the man in the black shirt completely, nobody is in the room. The open laptop on the desk at the right still glows, its screen is the only bright thing; the morning light becomes a dim evening light from the windows. Everything else stays exactly the same: the bookshelves, the globe, the desk, the windows, the mirror. {NOTEXT}
- avoid: 0.30 0.30 0.35 0.40
- time: night

### study_nobody_morning
8.3 porch (morning, ch8 «Утро»): the same empty study by morning light; the macbook screen still glows (ArtContinuity.LightChangesOnlyAfterTextThatSaysSo: the dusk study after the morning porch).
- gen: edit study_nobody
- prompt: {EDIT_STYLE} Change only the light: it is now a quiet early morning. Soft pale daylight comes through the arched windows, the sky in them is light grey-blue with a faint warm sunrise tint, the room is lit gently and evenly by it. The open laptop on the desk at the right still glows softly, its screen stays the brightest thing. The study stays EMPTY, nobody in it. Everything else stays exactly the same: the bookshelves, the globe, the desk, the windows, the mirror, the camera angle. {NOTEXT}
- avoid: 0.30 0.30 0.35 0.40
- time: morning

## 8 Утро

### m_dry_window
- gen: ref, 1216x832
- refs: docs/locations/mansion/bedroom.webp docs/locations/mansion/garden.webp
- prompt: New panel for the same anime manga. {STYLE} Morning in the bedroom of the first image: the window is open to a wet garden (the second image) with clean bright sun, NO rain, drops glinting on leaves, the room quiet, light pale and a little washed out at the edges of the frame. Nobody in the frame. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40
- time: morning

### m_tea_two_spoons
- gen: ref, 1216x832
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} The kitchen of the first image in pale sun. {KUNI} (second image) stands at the window seen from behind looking at the garden. On the table a cup of tea with two spoons lying beside it, not stirred, steam rising. Quiet, bittersweet. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.47 0.33 0.07 0.10
- kuni: 0.50 0.38
- time: morning

### m_clock_cat
The hands showed 3:50 under «03:47» (w1 I#2, three readers): redrawn by an openrouter edit of the old file, «the minute hand two ticks past the 9, the hour hand almost at the 4», adopted.
- gen: ref, 832x1216
- refs: docs/locations/mansion/hall.webp docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. {STYLE} The hall of the first image: the tall grandfather clock; on top of the clock sits {CAT} (second image), looking down at the viewer calmly. The clock face shows exactly 3:47: the SHORT hour hand points to the right and a little down, almost at the 4; the LONG minute hand points to the left and a little up, between the 9 and the 10 (at 47 minutes). Big clear Roman-free arabic numerals. The pendulum visible in the glass hangs perfectly still, straight down. Pale morning light, edges slightly washed out. {NOTEXT}
- avoid: 0.25 0.05 0.50 0.50
- time: none

### m_clock_0349
- gen: edit m_clock_cat
- prompt: Change only the clock: the LONG minute hand moves two minutes forward, now pointing between the 9 and the 10 but closer to the 10 (3:49); the SHORT hour hand still almost at the 4. The pendulum is now swinging, caught tilted to one side. The cat, the hall and everything else stay exactly the same. {EDIT_STYLE}
- avoid: 0.25 0.05 0.50 0.50
- time: none

### m_porch_fence
- gen: ref, 1216x832
- refs: docs/locations/mansion/yard.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} The porch steps of the mansion at the fence from the first image, dry bright morning, wet grass. {PAPIK} (second image) and {KUNI} (third image) sit side by side on the steps, not touching, seen from behind and slightly from the side, her ears up, tail on the step, looking at the road. Colours softly washed out toward the edges. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.36 0.38 0.05 0.12; 0.62 0.30 0.07 0.13
- papik: 0.66 0.36
- kuni: 0.39 0.44
- time: morning

### m_oracle_both
- gen: edit 02_world/03_interlude3/oracle
- prompt: Change only the lamps: both lamps of the oracle machine in the window, the left and the right one, are lit at the same time, glowing warm yellow-green. The machine has no glass dome (docs/props/oracle). Everything else stays exactly the same. {EDIT_STYLE}
- avoid: 0.30 0.30 0.40 0.40

### m_serious_name
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-face.png docs/locations/mansion/yard.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up of the face of the girl from the first image, turned toward the viewer, calm and completely serious, no smile, no teasing, eyes soft and attentive, ears forward, the small fang not visible, pale morning light from the second image's porch. {NOTEXT}
- avoid: 0.30 0.10 0.40 0.60
- kuni: 0.50 0.40
- time: morning

### m_his_face
- gen: ref, 1216x832
- refs: docs/characters/owner/papik-dream-face.png docs/locations/mansion/yard.webp
- prompt: New panel for the same anime manga. {STYLE} Long quiet close-up of the face of the man from the first image, not angry, lips slightly parted, eyes wide and a little wet, pale morning light. {PAPIK} The same warm tanned skin as in the first image (NOT pale, NOT grey), soft warm morning light on his face. Only his face, neck and the collar of his black shirt: his arms hang down at his sides, far outside the frame; NO hands anywhere in the picture, no fingers, nothing touches his face, ears or shoulders. {NOTEXT}
- avoid: 0.30 0.10 0.40 0.60
- papik: 0.50 0.40
- time: morning

### m_palms
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png docs/locations/mansion/hall.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up seen from above, in the hall of the third image, pale light, the edges of the frame washed out into white: his two larger hands lie open, palms up, at the bottom of the frame; her two small slender hands lie IN his palms, on top of them, fully visible, her fingers curling around the edges of his palms and gently squeezing them. Her arms come from the top of the frame: only her BARE forearms and wrists, pale bare skin up to the top edge of the frame, NO sleeves in the frame at all, NO black fabric on her arms, bare forearms, no cuffs (her maid dress of the first image has short puffed sleeves high on the upper arm, outside the frame). His hands come from the bottom in black shirt sleeves (second image). Exactly five fingers on each hand. {HANDS} {NOTEXT}
- hair: hidden
- time: none

### m_hand_pendulum
- gen: ref, 832x1216
- refs: docs/locations/mansion/hall.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} The hall of the first image, the grandfather clock with its glass door open; {KUNI} (second image), seen from the side, lays her small palm flat on the brass pendulum, stopping it; the golden bengal cat sits on the floor beside the clock looking up. Pale light, edges washed out. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.50
- kuni: 0.45 0.40

### conf_kitchen
8.1, только при высоком self (Moment::KUNI_SHOWED_HER_OWN_LOOK): она впервые в своём образе, «ну? как тебе?». Эталон образа: остальные `_conf` правятся по нему.
**Канон утверждён автором (2026-11-13), не перегенерировать:** копия лежит в `docs/characters/kuni/kuni-own-look.webp`. Кроп-футболка (не топик на бретельках), тело как на этом кадре.
- gen: ref, 832x1216
- frozen: approved by the author as the canon of her own look (docs/characters/kuni/kuni-own-look.webp)
- world: house
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-self-confident.jpg docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} The mansion kitchen of the first image in pale morning sun, the window to the wet garden behind. Full-length, slightly from below: {KCONF} (second image for the clothes, the pose energy and the teasing look; third image for her face and her LONG hair, which reaches her waist). She has just turned from the window toward the viewer, one hand on her hip, the other fingering the golden bell at her choker, head tilted, a cheeky self-assured smile with the small fang, tail curled up in a question mark. The loose cropped t-shirt hangs softly with no bra under it; her bare slim belly shows. Same art style as the mansion pictures, not photorealistic. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.96 0.22
- kuni: 0.45 0.22
- time: morning

## v4: кадры, которые заменили v3

Код `story/src/story/06_finale/03_morning/` и `Edge*.cpp` стоит на новых кадрах ниже. Устаревшие v3-кадры (зонт, `party_enter`, `kuni_window`,
`movie_home`, `irina_*`, мастерская Яры, `ticket`, `bag_shirt`, `nika_call`, `e_kkkk`, `e_*dawn/door/friday`) удалены вместе с файлами.
`pinky` и `e_monitor` остались вспомогательными (`art/base/06_finale/03_morning/`): это исходники правок `pinky_glass` и `e_monitor_morning`.

### m_tea_two_spoons_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit m_tea_two_spoons
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.30 0.30 0.40 0.50; 0.47 0.33 0.07 0.10
- kuni: 0.50 0.38
- time: morning

### m_porch_fence_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit m_porch_fence
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background. Her TAIL and ears keep their blue colour; only the hair ends turn pink.
- avoid: 0.30 0.30 0.40 0.50; 0.36 0.38 0.05 0.12; 0.62 0.30 0.07 0.13
- papik: 0.66 0.36
- kuni: 0.39 0.44
- time: morning

### m_serious_name_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit m_serious_name
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.30 0.10 0.40 0.60
- kuni: 0.50 0.40
- time: morning

### m_hand_pendulum_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit m_hand_pendulum
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.30 0.20 0.40 0.50
- kuni: 0.45 0.40

### conf_kitchen_pink
- gen: edit conf_kitchen
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- world: house
- avoid: 0.02 0.02 0.96 0.22
- kuni: 0.45 0.22
- time: morning

### m_tea_two_spoons_conf
Glава 9 on, high self (Moment::KUNI_SHOWED_HER_OWN_LOOK): her own look (06_finale/03_morning/conf_kitchen is the reference).
- gen: edit m_tea_two_spoons
- refs: conf_kitchen
- prompt: {EDIT_STYLE} Change ONLY the girl's clothes to her own look exactly as in the second image: a loose cropped black t-shirt with short sleeves (no bra), her bare slim belly, a short black pleated skirt, black over-the-knee socks. No maid dress, no apron, no white headband, no frills, no white cuffs. Keep the small golden bell on her black choker. Her face, expression, hair, ears, tail, pose and the whole background stay exactly the same: her hair stays LONG, straight, down to her waist, dark navy-blue with sky-blue ends, exactly as in the first image, NOT shorter; nothing is printed or drawn on the back of her t-shirt. On the wooden table in the middle stays the small white cup of tea on its saucer with the two spoons lying beside it, exactly as in the first image (w3 H#11: «Чай уже стоит. Две ложки» over an empty table). {HANDS}
- avoid: 0.30 0.30 0.40 0.50; 0.47 0.33 0.07 0.10
- kuni: 0.50 0.38
- time: morning

### m_tea_two_spoons_conf_pink
- gen: edit m_tea_two_spoons_conf
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.30 0.30 0.40 0.50; 0.47 0.33 0.07 0.10
- kuni: 0.50 0.38
- time: morning

### m_serious_name_conf
Glава 9 on, high self (Moment::KUNI_SHOWED_HER_OWN_LOOK): her own look (06_finale/03_morning/conf_kitchen is the reference).
- gen: edit m_serious_name
- refs: conf_kitchen
- prompt: {EDIT_STYLE} Keep EXACTLY the same close-up framing as the first image: her face and shoulders fill the frame, the camera does not move or zoom out. Change ONLY what is visible of her clothes: instead of the white frilled headband, the maid collar, bow and puffed sleeves, she wears the loose black t-shirt from the second image (a plain round neckline, short sleeves at the edges of the frame); no headband. Keep the small golden bell on her black choker, her face, expression, hair and the background exactly the same.
- avoid: 0.30 0.10 0.40 0.60
- kuni: 0.50 0.40
- time: morning

### m_serious_name_conf_pink
- gen: edit m_serious_name_conf
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.30 0.10 0.40 0.60
- kuni: 0.50 0.40
- time: morning

### m_serious_hall
Her serious face at the clock in the hall (8.2 c8Clock, 8.7 «ты моё чудо»): m_serious_name has the porch gate and the street behind her, read as outdoors in «Холл» (wave w1 G#3, both readers). Each twin is an edit of its own m_serious_name twin, so the hair and the look stay.
- gen: edit m_serious_name
- world: house
- refs: docs/locations/mansion/hall.webp m_clock_cat
- prompt: {EDIT_STYLE} Change only the BACKGROUND behind her: it is now the indoor mansion hall of the second image (the warm cream walls, the staircase, the honey-brown grandfather clock of the third image blurred behind her shoulder), soft pale morning light from the hall windows; NO gate, NO fence, NO street, NO garden, nothing outdoors. Everything else stays exactly the same: her face, eyes, hair colours and length, ears, whiskers, clothes, the expression, the framing. {NOTEXT}
- avoid: 0.30 0.10 0.40 0.60; 0.39 0.33 0.21 0.32
- kuni: 0.50 0.51
- time: none

### m_serious_hall_pink
After the inv5 cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR), the hall twin of m_serious_name_pink.
- gen: edit m_serious_name_pink
- world: house
- refs: docs/locations/mansion/hall.webp m_clock_cat
- prompt: {EDIT_STYLE} Change only the BACKGROUND behind her: it is now the indoor mansion hall of the second image (the warm cream walls, the staircase, the honey-brown grandfather clock of the third image blurred behind her shoulder), soft pale morning light from the hall windows; NO gate, NO fence, NO street, NO garden, nothing outdoors. Everything else stays exactly the same: her face, eyes, hair colours and length, ears, whiskers, clothes, the expression, the framing. {NOTEXT}
- avoid: 0.30 0.10 0.40 0.60
- kuni: 0.50 0.40
- time: none

### m_serious_hall_conf
High self (Moment::KUNI_SHOWED_HER_OWN_LOOK): the hall twin of m_serious_name_conf.
- gen: edit m_serious_name_conf
- world: house
- refs: docs/locations/mansion/hall.webp m_clock_cat
- prompt: {EDIT_STYLE} Change only the BACKGROUND behind her: it is now the indoor mansion hall of the second image (the warm cream walls, the staircase, the honey-brown grandfather clock of the third image blurred behind her shoulder), soft pale morning light from the hall windows; NO gate, NO fence, NO street, NO garden, nothing outdoors. Everything else stays exactly the same: her face, eyes, hair colours and length, ears, whiskers, clothes, the expression, the framing. {NOTEXT}
- avoid: 0.30 0.10 0.40 0.60; 0.39 0.33 0.21 0.33
- kuni: 0.49 0.52
- time: none

### m_serious_hall_conf_pink
High self + pink ends: the hall twin of m_serious_name_conf_pink.
- gen: edit m_serious_name_conf_pink
- world: house
- refs: docs/locations/mansion/hall.webp m_clock_cat
- prompt: {EDIT_STYLE} Change only the BACKGROUND behind her: it is now the indoor mansion hall of the second image (the warm cream walls, the staircase, the honey-brown grandfather clock of the third image blurred behind her shoulder), soft pale morning light from the hall windows; NO gate, NO fence, NO street, NO garden, nothing outdoors. Everything else stays exactly the same: her face, eyes, hair colours and length, ears, whiskers, clothes, the expression, the framing. {NOTEXT}
- avoid: 0.30 0.10 0.40 0.60
- kuni: 0.50 0.40
- time: none

### m_porch_fence_conf
Glава 9 on, high self (Moment::KUNI_SHOWED_HER_OWN_LOOK): her own look (06_finale/03_morning/conf_kitchen is the reference).
- gen: edit m_porch_fence
- refs: conf_kitchen
- prompt: {EDIT_STYLE} Change ONLY the girl's clothes to her own look exactly as in the second image: a loose cropped black t-shirt with short sleeves (no bra), her bare slim belly, a short black pleated skirt, black over-the-knee socks. No maid dress, no apron, no white headband, no frills, no white cuffs. Keep the small golden bell on her black choker. Her face, expression, hair (colours and length), ears, tail, pose and the whole background stay exactly the same. {HANDS}
- avoid: 0.30 0.30 0.40 0.50; 0.35 0.39 0.05 0.11; 0.60 0.33 0.06 0.10
- papik: 0.62 0.38
- kuni: 0.39 0.46
- time: morning

### m_porch_fence_conf_pink
- gen: edit m_porch_fence_conf
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.30 0.30 0.40 0.50; 0.36 0.38 0.05 0.12; 0.62 0.30 0.07 0.13
- papik: 0.66 0.36
- kuni: 0.39 0.44
- time: morning

### m_hand_pendulum_conf
Glава 9 on, high self (Moment::KUNI_SHOWED_HER_OWN_LOOK): her own look (06_finale/03_morning/conf_kitchen is the reference).
- gen: edit m_hand_pendulum
- refs: conf_kitchen
- prompt: {EDIT_STYLE} Change ONLY the girl's clothes to her own look exactly as in the second image: a loose cropped black t-shirt with short sleeves (no bra), her bare slim belly, a short black pleated skirt, black over-the-knee socks. No maid dress, no apron, no white headband, no frills, no white cuffs. Keep the small golden bell on her black choker. Her face, expression, hair (colours and length), ears, tail, pose and the whole background stay exactly the same. {HANDS}
- avoid: 0.30 0.20 0.40 0.50
- kuni: 0.45 0.40

### m_hand_pendulum_conf_pink
- gen: edit m_hand_pendulum_conf
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.30 0.20 0.40 0.50
- kuni: 0.45 0.40

### m_hand_pendulum2
The clock of the hall on ch9 pages 35–36 looked like another clock, dark and narrow (wave s, both 🪂 Nika readers): the clock of m_clock_cat. Each twin is an edit of its old twin, so the hair and the look stay.
- gen: edit m_hand_pendulum
- refs: m_clock_cat
- prompt: {EDIT_STYLE} Change only the grandfather clock: it is now exactly the clock of the second image: light honey-brown wood, the same carved top, a big white dial with clear black arabic numerals behind a glass, the hands at 3:47, the tall glass door below with the brass pendulum. Keep its glass door open and the girl's palm on the pendulum exactly as now. Everything else stays exactly the same: the girl (face, eyes, hair colours and length, ears, tail, clothes, pose), the cat on the floor, the hall, the light. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.50
- kuni: 0.45 0.40
- time: none

### m_hand_pendulum2_pink
- gen: edit m_hand_pendulum_pink
- refs: m_clock_cat
- prompt: {EDIT_STYLE} Change only the grandfather clock: it is now exactly the clock of the second image: light honey-brown wood, the same carved top, a big white dial with clear black arabic numerals behind a glass, the hands at 3:47, the tall glass door below with the brass pendulum. Keep its glass door open and the girl's palm on the pendulum exactly as now. Everything else stays exactly the same: the girl (face, eyes, hair colours and length, ears, tail, clothes, pose), the cat on the floor, the hall, the light. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.50
- kuni: 0.45 0.40
- time: none

### m_hand_pendulum2_conf
- gen: edit m_hand_pendulum_conf
- refs: m_clock_cat
- prompt: {EDIT_STYLE} Change only the grandfather clock: it is now exactly the clock of the second image: light honey-brown wood, the same carved top, a big white dial with clear black arabic numerals behind a glass, the hands at 3:47, the tall glass door below with the brass pendulum. Keep its glass door open and the girl's palm on the pendulum exactly as now. Everything else stays exactly the same: the girl (face, eyes, hair colours and length, ears, tail, clothes, pose), the cat on the floor, the hall, the light. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.50
- kuni: 0.45 0.40
- time: none

### m_hand_pendulum2_conf_pink
- gen: edit m_hand_pendulum_conf_pink
- refs: m_clock_cat
- prompt: {EDIT_STYLE} Change only the grandfather clock: it is now exactly the clock of the second image: light honey-brown wood, the same carved top, a big white dial with clear black arabic numerals behind a glass, the hands at 3:47, the tall glass door below with the brass pendulum. Keep its glass door open and the girl's palm on the pendulum exactly as now. Everything else stays exactly the same: the girl (face, eyes, hair colours and length, ears, tail, clothes, pose), the cat on the floor, the hall, the light. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.50
- kuni: 0.45 0.40
- time: none

### m_palms_conf
Glава 9 on, high self (Moment::KUNI_SHOWED_HER_OWN_LOOK): her own look (06_finale/03_morning/conf_kitchen is the reference).
- frozen: a copy of m_palms: only her bare forearms are in the frame, the same in either look (the edit showed her belly, and the full-page zoom put the hands at her crotch: reader review h3)
- gen: edit m_palms
- refs: conf_kitchen
- prompt: {EDIT_STYLE} Change ONLY the girl's clothing at the top of the picture to her own look exactly as in the second image: instead of the black puffed maid sleeves, white cuffs and white apron, she wears a loose cropped black t-shirt with short sleeves, her forearms and wrists bare. The hands, their pose and the whole background stay exactly the same. {HANDS}
- hair: hidden
- time: none

## Сёстры и ИТД: 7.10 «Чаты Куни», «что стало с ними», титры, стингер

Персонажи: `docs/characters/yuki/` (Юки — сестра: внешность Куни, но белые волосы, янтарные глаза, без усов; колокольчик
только у Куни), `docs/characters/itd-chan/` (лисодевочка: рыжие волосы и глаза, лисьи уши и хвост, свободная белая
футболка, чокер «ИТД» без колокольчика). Аватарки — вспомогательные (`art/base/06_finale/03_morning/`), идут в `refs` экранов. Экран
телефона нарисован артом (аватарка, пузырь голосового, цифры длительности — цифры не зависят от языка), текст поверх —
движок (`screen()` + `screenArea()` в сценарии).

### papik_face_hall
8.7 «я тебя вижу» at the clock in the hall: papik_face_home had the fireplace of the living room behind him (full-w5-G p33, both readers).
- gen: edit 05_beforeparty/01_invitation/papik_face_home
- refs: m_serious_hall
- world: house
- prompt: {EDIT_STYLE} Change ONLY the background behind the man: it is now the bright hall of the second image, softly out of focus: the staircase with its carved wooden banister, pale walls with white moulding, a tall honey-brown grandfather clock behind his shoulder; NO fireplace, NO armchairs, NO living room. Soft even morning light. Everything else stays exactly the same: his face, his calm expression, his hair, the black shirt, the chain, the framing. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60; 0.38 0.20 0.27 0.49
- papik: 0.48 0.49
- time: morning

## full-w7-G

### m_palms_white
«Края панелей белеют до конца» — and on the page they didn't (reader review full-w7-G p33). The frame itself dissolves: the art fades into the white of the paper; the panel goes without a border (Final.cpp).
- gen: edit m_palms
- prompt: {EDIT_STYLE} The world is dissolving into white: the whole background is bleached almost away: the checkered floor and the wall panels are only faint pale grey ghost lines that fade into pure blank white paper, and a wide band along all four edges of the picture is completely empty white with no lines at all. Only the two pairs of hands in the centre stay fully drawn, sharp, in full colour and unchanged: her slender pale forearms and hands from the top, his hands with the dark sleeves from the bottom, holding each other exactly as they are; even his sleeves fade into white at the bottom edge. {HANDS} {NOTEXT}
- hair: hidden
- time: none

## full-w7-H / I1

### m_clock_swing
«Маятник качнулся» over a pendulum that hung exactly as in the «ещё висит» frame beside it, and «тик идёт» over the still clock (reader review full-w7-H p30/p36, both readers): the swing drawn.
- gen: edit m_clock_cat
- prompt: {EDIT_STYLE} Change only the pendulum: it is now swinging, caught far out to the RIGHT side at the end of its swing, tilted on its rod, with a bold curved manga motion arc of three thin speed lines following its path from the left, and a faint ghost echo of the pendulum disc at the left end of the arc. Two tiny vibration marks beside the tip of the long minute hand. The clock face, the hands (still at 3:47), the cat on top, the hall and everything else stay exactly the same. {NOTEXT}
- avoid: 0.25 0.05 0.50 0.50
- time: none
