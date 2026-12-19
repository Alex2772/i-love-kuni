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
- define IPHONE: the phone is an iPhone 15 Pro with a small centered Dynamic Island, thin flat titanium bezels, exactly three rear cameras in a triangle, no logo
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

### cat_at_exit_walk
После вопроса Куни, прежде чем Папик ответит. Кот подходит к выходу. В квартире он лежит на тёплом системнике, здесь прислушивается к разговору.
- gen: ref, 1216x832
- world: house
- refs: docs/locations/mansion/hall_reverse.webp docs/characters/cat/cat.png m_clock_cat
- prompt: {STYLE} A quiet wide manga panel seen low at the floor from inside the same entrance hall as the first reference, in pale warm morning light. The dark green double front door and its arched fanlight are visible, with a narrow opening at the threshold, the same white wall moldings and black-and-white checkerboard marble. The golden Bengal cat of the second reference walks at an unhurried pace toward the green exit, seen in profile, one forepaw lifted, small enough to read the room but unmistakably the same golden coat with dark rosettes. Cat and lower half of the door centred vertically so a wide panel crop keeps his paws and the threshold. No people anywhere. Use the soft rendered anime linework and morning palette of the third reference. {NOTEXT}. the cat is visible from behind. Cat heads to the door.
- time: morning

### cat_at_exit_listens
Кот сидит у порога и прислушивается к людям на крыльце. Камера стоит в дверном проёме; внутри дома слева, улица справа.
- gen: ref, 1216x832
- world: house
- refs: cat_at_exit_walk docs/characters/cat/cat.png
- prompt: {STYLE} The next silent manga panel at the same entrance in warm morning light. Ground-level camera positioned in the open doorway, perpendicular to the entrance wall. The open green door is swung perpendicular to the wall; its flat green inner face fills the background behind the cat and faces the camera. The cat is sitting upright just inside the threshold, shown in a clear strict side profile facing right; its flank and dark Bengal rosette markings are prominent and unobstructed. Its head is in profile looking off-frame right toward people outside; show the visible green eye and both ears in a readable silhouette. Keep the whole seated cat visible. On the left edge, a small portion of the dim checkerboard interior. On the right, only soft abstract bright morning light and heavily blurred green garden color, no identifiable porch details, buildings, furniture, path, plants, or people. Simple uncluttered background, natural alert cat. No front-facing pose, no three-quarter pose, no text, no motion or sound lines, no glowing eyes, no accessories. {NOTEXT}
- time: morning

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

### m_his_face_hickey_reaction
Когда Куня оставила засос: Папик на соседней панели узнаёт его на шее.
- gen: edit m_his_face
- prompt: {EDIT_STYLE} Keep the exact same man, clothes, face, background, morning light and camera framing. Change only his pose and expression: he has just noticed a faint hickey on the side of his neck and brings one hand up to touch that spot lightly, as if checking what he felt. His eyes glance down toward his hand, with a small puzzled, newly aware expression. Natural anatomy, exactly five fingers on the visible hand. Do not add any other person or change the composition. {HANDS} {NOTEXT}
- papik: 0.50 0.40
- time: morning

### m_his_face_finalsee_tear
Only on `FinalSee`: his answer is about them being together, and emotion breaks through.
- gen: edit m_his_face
- prompt: {EDIT_STYLE} Keep the exact same man, clothes, face, background, morning light and camera framing. Change only his expression: one small tear has just begun to roll down his cheek, his eyes are slightly wet, and his lips remain gently parted. Restrained genuine emotion, no sobbing or dramatic grief. His hands stay out of frame. {NOTEXT}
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
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her ears stay blue. Keep exactly the same down-left gaze, slight quiet sadness, face, clothes, crop and background.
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

### m_serious_name_porch
- gen: edit m_serious_name
- prompt: {EDIT_STYLE} Change only her gaze and expression: lower her chin slightly and turn her eyes down-left, with a quiet, slight sadness in her softened brows and mouth. No tears, no dramatic grief. Preserve the exact framing, composition, background, morning light, maid outfit, hair, ears and all other details. {NOTEXT}
- kuni: 0.50 0.40
- time: morning

### m_serious_name_pink_porch
- gen: edit m_serious_name_pink
- prompt: {EDIT_STYLE} Change only her gaze and expression: lower her chin slightly and turn her eyes down-left, with a quiet, slight sadness in her softened brows and mouth. No tears, no dramatic grief. Preserve the exact framing, composition, background, morning light, maid outfit, pink hair ends, blue ears and all other details. {NOTEXT}
- kuni: 0.50 0.40
- time: morning

### m_serious_name_conf_porch
- gen: edit m_serious_name_conf
- prompt: {EDIT_STYLE} Change only her gaze and expression: lower her chin slightly and turn her eyes down-left, with a quiet, slight sadness in her softened brows and mouth. No tears, no dramatic grief. Preserve the exact framing, composition, background, morning light, black T-shirt, hair, ears and all other details. {NOTEXT}
- kuni: 0.50 0.40
- time: morning

### m_serious_name_conf_pink_porch
- gen: edit m_serious_name_conf_pink
- prompt: {EDIT_STYLE} Change only her gaze and expression: lower her chin slightly and turn her eyes down-left, with a quiet, slight sadness in her softened brows and mouth. No tears, no dramatic grief. Preserve the exact framing, composition, background, morning light, black T-shirt, pink hair ends, blue ears and all other details. {NOTEXT}
- kuni: 0.50 0.40
- time: morning

### m_serious_name_finalsee_tear
Only on `FinalSee`: a quiet tear and slight smile, from the maid version of `m_serious_name`.
- gen: edit m_serious_name
- prompt: {EDIT_STYLE} Keep the exact same framing, morning porch background, maid outfit, hair, ears and face identity. Change only her expression: one small tear wells and trails down one cheek, and she gives a very slight, tender smile. Her gaze stays soft and directed toward him. Quiet warmth, no sobbing and no dramatic grief. {NOTEXT}
- kuni: 0.50 0.40
- time: morning

### m_serious_name_pink_finalsee_tear
- gen: edit m_serious_name
- prompt: {EDIT_STYLE} Keep the exact same framing, morning porch background, maid outfit, hair style, face identity and blue ears. Change only her hair ends to bright pink (#ff7fb0), then give her one small tear trailing down a cheek and a very slight, tender smile. Her gaze stays soft and directed toward him. Quiet warmth, no sobbing or dramatic grief. {NOTEXT}
- kuni: 0.50 0.40
- time: morning

### m_serious_name_conf_finalsee_tear
- gen: edit m_serious_name
- refs: conf_kitchen
- prompt: {EDIT_STYLE} Keep the exact same framing, morning porch background and face identity. She wears her own plain black short-sleeved T-shirt, without a maid headband; retain the small golden bell on her black choker, and use her own blue catgirl look from the second reference. Give her one small tear trailing down a cheek and a very slight, tender smile. Her gaze stays soft and directed toward him. Quiet warmth, no sobbing or dramatic grief. {NOTEXT}
- kuni: 0.50 0.40
- time: morning

### m_serious_name_conf_pink_finalsee_tear
- gen: edit m_serious_name
- refs: conf_kitchen
- prompt: {EDIT_STYLE} Keep the exact same framing, morning porch background, face identity, black T-shirt and small golden bell as in the own-look reference. Her hair ends are bright pink (#ff7fb0), while her cat ears stay blue. Give her one small tear trailing down a cheek and a very slight, tender smile. Her gaze stays soft and directed toward him. Quiet warmth, no sobbing or dramatic grief. {NOTEXT}
- kuni: 0.50 0.40
- time: morning

### m_serious_hall
Her quiet close-up in the hall (8.7 «ты моё чудо»): m_serious_name has the porch gate and the street behind her, read as outdoors in «Холл» (wave w1 G#3, both readers). Each twin is an edit of its own m_serious_name twin, so the hair and the look stay.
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

### m_hand_smile
Куня в ответ на «можно твою руку?»: тихая ласковая улыбка перед крупным планом ладоней.
- gen: edit m_serious_hall
- world: house
- prompt: {EDIT_STYLE} Change only her facial expression. She is looking straight at someone close to her who just softly asked to hold her hand. Give her a small but unmistakable affectionate closed-mouth smile with both corners gently lifted, cheeks subtly raised, her brow relaxed and her attentive blue eyes a little softer with lower lids slightly raised. Tender and a little shy, never a pout, a smirk, or a wide grin. No exaggerated blush or manga symbols. Keep her exact face identity, whiskers, pupils and eye highlights, direct gaze, head position, hairstyle, maid clothes, choker and bell, camera and warm hall unchanged. {NOTEXT}
- avoid: 0.33 0.12 0.36 0.65
- kuni: 0.50 0.51
- time: morning

### m_hand_smile_pink
Та же реакция в форме после смены цвета волос.
- gen: edit m_hand_smile
- world: house
- refs: m_serious_hall_pink
- prompt: {EDIT_STYLE} Recolor ONLY the light blue sections at the ends of her hair to pink as in the reference. Keep the exact shape and position of the hair strands, dark navy roots and lengths, blue eyes, and blue ears. Keep the exact affectionate smile, cheeks, gaze, face, clothes, composition, lighting and background of the first image. Do not copy the expression, framing or background of the reference. {NOTEXT}
- avoid: 0.33 0.12 0.36 0.65
- kuni: 0.50 0.51
- time: morning

### m_hand_smile_conf
Та же реакция в своём образе.
- gen: edit m_hand_smile
- world: house
- refs: m_serious_hall_conf
- prompt: {EDIT_STYLE} Change ONLY her clothes from the maid uniform to her own look as shown in the second image: the plain loose black T-shirt, black choker and small gold bell. Remove the white maid headband, black bow and white frills. Preserve the face, the exact affectionate closed-mouth smile and gaze, whiskers, eye colors, hair shape, blue ends, ears, pose, framing, warm hall and lighting of the first image. The second image is a clothes reference only. {NOTEXT}
- avoid: 0.33 0.12 0.36 0.65
- kuni: 0.50 0.51
- time: morning

### m_hand_smile_conf_pink
Та же реакция в своём образе после смены цвета волос.
- gen: edit m_hand_smile_conf
- world: house
- refs: m_serious_hall_pink
- prompt: {EDIT_STYLE} Recolor ONLY the light blue sections at the ends of her hair to pink as in the reference. Keep the exact shape and position of the hair strands, dark navy roots and lengths, blue eyes, and blue ears. Keep the exact affectionate smile, cheeks, gaze, face, plain black T-shirt, choker, composition, lighting and background of the first image. Do not copy the clothes, expression, framing or background of the reference. {NOTEXT}
- avoid: 0.33 0.12 0.36 0.65
- kuni: 0.50 0.51
- time: morning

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

## Воскресное утро: чаты Куни

Кухня особняка, та же, что в утреннем кадре с чаем. Композиция, лица, положение экранов, детали чатов и варианты образа утверждены автором 2026-12-18.

### phone_close_home_living
- gen: edit 06_finale/02_her_chats/phone_close_home
- world: house
- time: morning
- prompt: Edit this very picture, keep the same exact living room fireplace to the left, same curtains, furniture, framing, character design and poses. Change ONLY evening light into clear soft warm morning daylight streaming through its window; the room must remain the exact living room in the input, do not draw a bedroom, a bed, or another room. The phone must stay with its FRONT SCREEN facing the viewer as in the original: blank evenly lit muted blue-grey, no keyboard, no message, no text or logo, thin bezel and small dark Dynamic Island, exactly the same position, proportions and orientation. Neither the wrist nor the case back of the phone faces the viewer. Preserve the same outline, facial expression, hair, clothing and every other part of the picture. {IPHONE} No added objects, text, letters, logos, watermarks or panels.
- shows: телефон крупно в его левой руке, часы на запястье, камин в дневном свете за ним
- avoid: 0.34 0.25 0.40 0.75
- screen: 0.41 0.115 0.19 0.65

### phone_close_home
- gen: edit phone_close_home_living
- world: house
- time: morning
- refs: docs/locations/mansion/kitchen.webp
- prompt: The foreground is a LARGE phone held front-on near the camera, with a BLACK OVAL separated Dynamic Island centered near the upper edge exactly as in the first image, not a notch or a cutout attached to the top edge. Keep its exact screen geometry. Edit the FIRST image, changing its background and illumination only. The characters and telephone are the foreground of the first image: preserve their exact size, silhouette, pose, face, gaze, hairstyle, costume, hands, camera angle, crop and placement within the composition. Replace the former living room with the exact rustic manor KITCHEN in the SECOND reference image, in the same soft clear morning sunlight as the tea scene. Match the kitchen's original architecture and materials: cream and white square wall tiles, honey-colored wood-framed small-paned windows, wooden cupboards, white ceramic sink, solid oak table, open wooden shelves with white crockery, copper pots and black cast-iron cooker, ceiling beams with dry herbs, terracotta floor if visible. Show the appropriate close-up part of this kitchen behind the foreground at the original perspective and depth of field, so the characters are in the same kitchen where they just had tea. The second reference is for kitchen layout and morning light ONLY; do not change the original framing or perspective and do not add characters. No fireplace, armchair, sofa, red drapes, ornate living-room wall panels or chandelier. Standard black maid uniform, blue hair ends when visible. Preserve character identities and expressions. Preserve the exact phone geometry and placement of the first image, blank smooth blue-grey front glass, small centered Dynamic Island where visible, thin titanium bezel, no extra markup or text; if its rear is visible keep the original three rear cameras. The phone is held upright in his near hand, front screen facing the viewer. Keep the watch and all fingers identical. Behind it a soft blur of the kitchen oak table and light cream tiles. {NOTEXT} {IPHONE}
- shows: телефон крупно в его левой руке, часы на запястье, кухня при утреннем свете за ним
- avoid: 0.34 0.25 0.40 0.75
- screen: 0.404 0.13 0.193 0.625

### phone_hand_home_close_living
- gen: edit 06_finale/02_her_chats/phone_hand_home_close
- world: house
- time: morning
- refs: 06_finale/03_morning/m_dry_window
- prompt: Edit ONLY the illumination of the first image to the calm pale golden morning light of the second image. The second image is a lighting reference only, retain the exact living room, camera, scale, pose, crop, faces, expressions, hair colour, clothing, hands, foreground and background composition of the first image. Any visible windows now have soft daylight and a clear morning sky instead of darkness. The fireplace is no longer the main light source, retain its location and shape, soften orange firelight into the surrounding daylight. Preserve every phone screen and its geometry, any avatar or voice-message waveform or unread badge exactly, preserve blank writing areas. If a black phone has a notch visible, it should have the small centered iPhone 15 Pro Dynamic Island instead, without changing screen position or dimensions. Keep original character identity and standard black maid uniform, blue hair ends when visible. No new objects, characters, text, watermarks or speech balloons. {IPHONE}
- avoid: 0.558 0.000 0.442 0.407
- screen: 0.164 0.211 0.164 0.54 -9

### phone_hand_home_close
- gen: edit phone_hand_home_close_living
- world: house
- time: morning
- refs: docs/locations/mansion/kitchen.webp
- prompt: Keep the first image's distinct little floating black oval Dynamic Island below the upper bezel, same exact camera, face angle, foreground hands and phone perspective. It has NO notch at the screen edge. Edit the FIRST image, changing its background and illumination only. The characters and telephone are the foreground of the first image: preserve their exact size, silhouette, pose, face, gaze, hairstyle, costume, hands, camera angle, crop and placement within the composition. Replace the former living room with the exact rustic manor KITCHEN in the SECOND reference image, in the same soft clear morning sunlight as the tea scene. Match the kitchen's original architecture and materials: cream and white square wall tiles, honey-colored wood-framed small-paned windows, wooden cupboards, white ceramic sink, solid oak table, open wooden shelves with white crockery, copper pots and black cast-iron cooker, ceiling beams with dry herbs, terracotta floor if visible. Show the appropriate close-up part of this kitchen behind the foreground at the original perspective and depth of field, so the characters are in the same kitchen where they just had tea. The second reference is for kitchen layout and morning light ONLY; do not change the original framing or perspective and do not add characters. No fireplace, armchair, sofa, red drapes, ornate living-room wall panels or chandelier. Standard black maid uniform, blue hair ends when visible. Preserve character identities and expressions. Preserve the exact phone geometry and placement of the first image, blank smooth blue-grey front glass, small centered Dynamic Island where visible, thin titanium bezel, no extra markup or text; if its rear is visible keep the original three rear cameras. The phone is on the left held by his hand, his face in close profile on the right, preserve exactly both. Keep the rectangular screen and phone tilt; keep the lower fingers from the original visible. The row of kitchen cabinets and sunlit wood-framed window is softly blurred behind him. {NOTEXT} {IPHONE}
- avoid: 0.558 0.000 0.442 0.407
- screen: 0.164 0.211 0.164 0.54 -9

### phone_shoulder_home_close_living
- gen: edit 06_finale/02_her_chats/phone_shoulder_home_close
- world: house
- time: morning
- refs: 06_finale/03_morning/m_dry_window
- prompt: Edit ONLY the illumination of the first image to the calm pale golden morning light of the second image. The second image is a lighting reference only, retain the exact living room, camera, scale, pose, crop, faces, expressions, hair colour, clothing, hands, foreground and background composition of the first image. Any visible windows now have soft daylight and a clear morning sky instead of darkness. The fireplace is no longer the main light source, retain its location and shape, soften orange firelight into the surrounding daylight. Preserve every phone screen and its geometry, any avatar or voice-message waveform or unread badge exactly, preserve blank writing areas. If a black phone has a notch visible, it should have the small centered iPhone 15 Pro Dynamic Island instead, without changing screen position or dimensions. Keep original character identity and standard black maid uniform, blue hair ends when visible. No new objects, characters, text, watermarks or speech balloons. {IPHONE}
- avoid: 0.000 0.000 0.075 0.782
- screen: 0.361 0.241 0.236 0.76 12

### phone_shoulder_home_close
- gen: edit phone_shoulder_home_close_living
- world: house
- time: morning
- refs: docs/locations/mansion/kitchen.webp
- prompt: Strictly preserve the original first image's very close crop: phone large in frame tilted clockwise with the top to the RIGHT, same exact size, bottom cut by the bottom edge of the image, the two hands in view and no face. The small amount of his brown hair at the very top left corner stays brown; do not add catgirl hair or shoulders. Edit the FIRST image, changing its background and illumination only. The characters and telephone are the foreground of the first image: preserve their exact size, silhouette, pose, face, gaze, hairstyle, costume, hands, camera angle, crop and placement within the composition. Replace the former living room with the exact rustic manor KITCHEN in the SECOND reference image, in the same soft clear morning sunlight as the tea scene. Match the kitchen's original architecture and materials: cream and white square wall tiles, honey-colored wood-framed small-paned windows, wooden cupboards, white ceramic sink, solid oak table, open wooden shelves with white crockery, copper pots and black cast-iron cooker, ceiling beams with dry herbs, terracotta floor if visible. Show the appropriate close-up part of this kitchen behind the foreground at the original perspective and depth of field, so the characters are in the same kitchen where they just had tea. The second reference is for kitchen layout and morning light ONLY; do not change the original framing or perspective and do not add characters. No fireplace, armchair, sofa, red drapes, ornate living-room wall panels or chandelier. Standard black maid uniform, blue hair ends when visible. Preserve character identities and expressions. Preserve the exact phone geometry and placement of the first image, blank smooth blue-grey front glass, small centered Dynamic Island where visible, thin titanium bezel, no extra markup or text; if its rear is visible keep the original three rear cameras. Keep the over-shoulder angle and both hands. The background is kitchen cabinetry and a small-paned window in morning light. {NOTEXT} {IPHONE}
- avoid: 0.000 0.000 0.075 0.782
- screen: 0.361 0.241 0.236 0.76 12

### phone_her_hands_home_living
- gen: edit 06_finale/02_her_chats/phone_her_hands_home
- world: house
- time: morning
- refs: 06_finale/03_morning/m_dry_window
- prompt: Edit ONLY the illumination of the first image to the calm pale golden morning light of the second image. The second image is a lighting reference only, retain the exact living room, camera, scale, pose, crop, faces, expressions, hair colour, clothing, hands, foreground and background composition of the first image. Any visible windows now have soft daylight and a clear morning sky instead of darkness. The fireplace is no longer the main light source, retain its location and shape, soften orange firelight into the surrounding daylight. Preserve every phone screen and its geometry, any avatar or voice-message waveform or unread badge exactly, preserve blank writing areas. If a black phone has a notch visible, it should have the small centered iPhone 15 Pro Dynamic Island instead, without changing screen position or dimensions. Keep original character identity and standard black maid uniform, blue hair ends when visible. No new objects, characters, text, watermarks or speech balloons. {IPHONE}
- hair: hidden
- shows: её руки с телефоном, рукава-фонарики с оборкой, голые предплечья, фартук
- avoid: 0.15 0.20 0.70 0.65
- screen: 0.375 0.10 0.26 0.84

### phone_her_hands_home
- gen: edit phone_her_hands_home_living
- world: house
- time: morning
- refs: docs/locations/mansion/kitchen.webp
- prompt: Extreme close-up of just the exact foreground of the first image: straight upright phone nearly fills the frame height, top at about 6 percent and bottom at about 98 percent, in Kuni's two hands, shoulder and torso cropped by frame edges as shown. Keep the original close-up crop, do NOT zoom out or show a headless figure. Kitchen details are visible only around the edges of the original foreground, out of focus. Black oval floating Dynamic Island, exactly the original phone and position. Edit the FIRST image, changing its background and illumination only. The characters and telephone are the foreground of the first image: preserve their exact size, silhouette, pose, face, gaze, hairstyle, costume, hands, camera angle, crop and placement within the composition. Replace the former living room with the exact rustic manor KITCHEN in the SECOND reference image, in the same soft clear morning sunlight as the tea scene. Match the kitchen's original architecture and materials: cream and white square wall tiles, honey-colored wood-framed small-paned windows, wooden cupboards, white ceramic sink, solid oak table, open wooden shelves with white crockery, copper pots and black cast-iron cooker, ceiling beams with dry herbs, terracotta floor if visible. Show the appropriate close-up part of this kitchen behind the foreground at the original perspective and depth of field, so the characters are in the same kitchen where they just had tea. The second reference is for kitchen layout and morning light ONLY; do not change the original framing or perspective and do not add characters. No fireplace, armchair, sofa, red drapes, ornate living-room wall panels or chandelier. Standard black maid uniform, blue hair ends when visible. Preserve character identities and expressions. Preserve the exact phone geometry and placement of the first image, blank smooth blue-grey front glass, small centered Dynamic Island where visible, thin titanium bezel, no extra markup or text; if its rear is visible keep the original three rear cameras. Maintain the front of the phone almost precisely straight-on, its same blank glass, her natural fingers and cuffs at the exact same locations. A cream tile wall and pale wooden cabinets behind her. {NOTEXT} {IPHONE}
- hair: hidden
- shows: её руки с телефоном, рукава-фонарики с оборкой, голые предплечья, фартук
- avoid: 0.15 0.20 0.70 0.65
- screen: 0.37 0.128 0.261 0.805

### kuni_chats
- gen: edit 06_finale/02_her_chats/kuni_chats
- world: house
- time: morning
- refs: docs/locations/mansion/kitchen.webp 06_finale/03_morning/m_tea_two_spoons
- prompt: Edit the FIRST image, changing its background and illumination only. The characters and telephone are the foreground of the first image: preserve their exact size, silhouette, pose, face, gaze, hairstyle, costume, hands, camera angle, crop and placement within the composition. Replace the former living room with the exact rustic manor KITCHEN in the SECOND and THIRD reference images, in the same soft clear morning sunlight as the tea scene. Match the kitchen's original architecture and materials: cream and white square wall tiles, honey-colored wood-framed small-paned windows, wooden cupboards, white ceramic sink, solid oak table, open wooden shelves with white crockery, copper pots and black cast-iron cooker, ceiling beams with dry herbs, terracotta floor if visible. Show the appropriate close-up part of this kitchen behind the foreground at the original perspective and depth of field, so the characters are in the same kitchen where they just had tea. The third reference is for kitchen layout and morning light ONLY; do not copy the girl seen from behind, change the original angle, or add characters. No fireplace, armchair, sofa, red drapes, ornate living-room wall panels or chandelier. Standard black maid uniform, blue hair ends when visible. Preserve character identities and expressions. Keep exactly her warm small smile and frontal chest-up framing, the same blue hair and headband, preserve her holding the phone at the lower edge. Her face has the same size and center. Background: close view of the kitchen window, white tile wall and wooden shelves. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.16 0.23
- kuni: 0.50 0.34
- screen: 0.454 0.58 0.096 0.282

### kuni_chats_laugh
- gen: edit 06_finale/02_her_chats/kuni_chats_laugh
- world: house
- time: morning
- refs: docs/locations/mansion/kitchen.webp 06_finale/03_morning/m_tea_two_spoons
- prompt: Edit the FIRST image, changing its background and illumination only. The characters and telephone are the foreground of the first image: preserve their exact size, silhouette, pose, face, gaze, hairstyle, costume, hands, camera angle, crop and placement within the composition. Replace the former living room with the exact rustic manor KITCHEN in the SECOND and THIRD reference images, in the same soft clear morning sunlight as the tea scene. Match the kitchen's original architecture and materials: cream and white square wall tiles, honey-colored wood-framed small-paned windows, wooden cupboards, white ceramic sink, solid oak table, open wooden shelves with white crockery, copper pots and black cast-iron cooker, ceiling beams with dry herbs, terracotta floor if visible. Show the appropriate close-up part of this kitchen behind the foreground at the original perspective and depth of field, so the characters are in the same kitchen where they just had tea. The third reference is for kitchen layout and morning light ONLY; do not copy the girl seen from behind, change the original angle, or add characters. No fireplace, armchair, sofa, red drapes, ornate living-room wall panels or chandelier. Standard black maid uniform, blue hair ends when visible. Preserve character identities and expressions. Preserve her laughing face, eyes closed, open mouth and fang, same shoulders and framing. Background: kitchen wood-framed window, cream tiles and shelves. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.16 0.23
- kuni: 0.50 0.34

### kuni_chats_proud
- gen: edit 06_finale/02_her_chats/kuni_chats_proud
- world: house
- time: morning
- refs: docs/locations/mansion/kitchen.webp 06_finale/03_morning/m_tea_two_spoons
- prompt: Edit the FIRST image, changing its background and illumination only. The characters and telephone are the foreground of the first image: preserve their exact size, silhouette, pose, face, gaze, hairstyle, costume, hands, camera angle, crop and placement within the composition. Replace the former living room with the exact rustic manor KITCHEN in the SECOND and THIRD reference images, in the same soft clear morning sunlight as the tea scene. Match the kitchen's original architecture and materials: cream and white square wall tiles, honey-colored wood-framed small-paned windows, wooden cupboards, white ceramic sink, solid oak table, open wooden shelves with white crockery, copper pots and black cast-iron cooker, ceiling beams with dry herbs, terracotta floor if visible. Show the appropriate close-up part of this kitchen behind the foreground at the original perspective and depth of field, so the characters are in the same kitchen where they just had tea. The third reference is for kitchen layout and morning light ONLY; do not copy the girl seen from behind, change the original angle, or add characters. No fireplace, armchair, sofa, red drapes, ornate living-room wall panels or chandelier. Standard black maid uniform, blue hair ends when visible. Preserve character identities and expressions. Preserve wide joyful eyes with star highlights and spirited open smile, original exact expression, same face placement and crop. Background: kitchen window, cream tiles and shelves. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88
- kuni: 0.50 0.30

### kuni_chats_soft
- gen: edit 06_finale/02_her_chats/kuni_chats_soft
- world: house
- time: morning
- refs: docs/locations/mansion/kitchen.webp 06_finale/03_morning/m_tea_two_spoons
- prompt: Edit the FIRST image, changing its background and illumination only. The characters and telephone are the foreground of the first image: preserve their exact size, silhouette, pose, face, gaze, hairstyle, costume, hands, camera angle, crop and placement within the composition. Replace the former living room with the exact rustic manor KITCHEN in the SECOND and THIRD reference images, in the same soft clear morning sunlight as the tea scene. Match the kitchen's original architecture and materials: cream and white square wall tiles, honey-colored wood-framed small-paned windows, wooden cupboards, white ceramic sink, solid oak table, open wooden shelves with white crockery, copper pots and black cast-iron cooker, ceiling beams with dry herbs, terracotta floor if visible. Show the appropriate close-up part of this kitchen behind the foreground at the original perspective and depth of field, so the characters are in the same kitchen where they just had tea. The third reference is for kitchen layout and morning light ONLY; do not copy the girl seen from behind, change the original angle, or add characters. No fireplace, armchair, sofa, red drapes, ornate living-room wall panels or chandelier. Standard black maid uniform, blue hair ends when visible. Preserve character identities and expressions. Preserve her gentle soft emotional smile and eyes, original exact face and pose, same crop. Background: kitchen window, cream tiles and shelves. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.16 0.23
- kuni: 0.50 0.34

### yuki_voice_living
- gen: edit 06_finale/02_her_chats/yuki_voice
- world: house
- time: morning
- refs: 06_finale/03_morning/m_dry_window
- prompt: Edit ONLY the illumination of the first image to the calm pale golden morning light of the second image. The second image is a lighting reference only, retain the exact living room, camera, scale, pose, crop, faces, expressions, hair colour, clothing, hands, foreground and background composition of the first image. Any visible windows now have soft daylight and a clear morning sky instead of darkness. The fireplace is no longer the main light source, retain its location and shape, soften orange firelight into the surrounding daylight. Preserve every phone screen and its geometry, any avatar or voice-message waveform or unread badge exactly, preserve blank writing areas. If a black phone has a notch visible, it should have the small centered iPhone 15 Pro Dynamic Island instead, without changing screen position or dimensions. Keep original character identity and standard black maid uniform, blue hair ends when visible. No new objects, characters, text, watermarks or speech balloons. {IPHONE}
- avoid: 0.36 0.05 0.28 0.90
- hair: hidden
- purpose: читатель видит, что пишет Юки (аватарка — Куня, только белая) и что это голосовое 0:07, перед формулой
- shows: аватарка Юки; голосовое 0:07
- screen: 0.385 0.38 0.23 0.48

### yuki_voice
- gen: edit yuki_voice_living
- world: house
- time: morning
- refs: docs/locations/mansion/kitchen.webp
- prompt: The original first image has exactly the desired phone, its white avatar and waveform, the floating black oval Dynamic Island and bare wrists, keep all that completely untouched. Do not invent cuffs, change the phone, redraw the interface or rotate it. Edit the FIRST image, changing its background and illumination only. The characters and telephone are the foreground of the first image: preserve their exact size, silhouette, pose, face, gaze, hairstyle, costume, hands, camera angle, crop and placement within the composition. Replace the former living room with the exact rustic manor KITCHEN in the SECOND reference image, in the same soft clear morning sunlight as the tea scene. Match the kitchen's original architecture and materials: cream and white square wall tiles, honey-colored wood-framed small-paned windows, wooden cupboards, white ceramic sink, solid oak table, open wooden shelves with white crockery, copper pots and black cast-iron cooker, ceiling beams with dry herbs, terracotta floor if visible. Show the appropriate close-up part of this kitchen behind the foreground at the original perspective and depth of field, so the characters are in the same kitchen where they just had tea. The second reference is for kitchen layout and morning light ONLY; do not change the original framing or perspective and do not add characters. No fireplace, armchair, sofa, red drapes, ornate living-room wall panels or chandelier. Standard black maid uniform, blue hair ends when visible. Preserve character identities and expressions. IMPORTANT: preserve precisely the WHITE catgirl avatar on the phone and the voice-message waveform strip with its play icon, and all their locations and scale. The lower blank region remains blank for engine lettering; keep the original dark interface and front glass unchanged. Change only behind the phone to the kitchen table, cream tile wall and wooden cabinetry. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.90
- hair: hidden
- purpose: читатель видит, что пишет Юки (аватарка — Куня, только белая) и что это голосовое 0:07, перед формулой
- shows: аватарка Юки; голосовое 0:07
- screen: 0.385 0.38 0.23 0.48

### kuni_yuki_frozen
- gen: edit 06_finale/02_her_chats/kuni_yuki_frozen
- world: house
- time: morning
- refs: docs/locations/mansion/kitchen.webp 06_finale/03_morning/m_tea_two_spoons
- prompt: Edit the FIRST image, changing its background and illumination only. The characters and telephone are the foreground of the first image: preserve their exact size, silhouette, pose, face, gaze, hairstyle, costume, hands, camera angle, crop and placement within the composition. Replace the former living room with the exact rustic manor KITCHEN in the SECOND and THIRD reference images, in the same soft clear morning sunlight as the tea scene. Match the kitchen's original architecture and materials: cream and white square wall tiles, honey-colored wood-framed small-paned windows, wooden cupboards, white ceramic sink, solid oak table, open wooden shelves with white crockery, copper pots and black cast-iron cooker, ceiling beams with dry herbs, terracotta floor if visible. Show the appropriate close-up part of this kitchen behind the foreground at the original perspective and depth of field, so the characters are in the same kitchen where they just had tea. The third reference is for kitchen layout and morning light ONLY; do not copy the girl seen from behind, change the original angle, or add characters. No fireplace, armchair, sofa, red drapes, ornate living-room wall panels or chandelier. Standard black maid uniform, blue hair ends when visible. Preserve character identities and expressions. The frozen surprise on Kuni's face, huge eyes, mouth and the man looking over her shoulder are the exact focus: preserve both heads and original angles, positions and size exactly, the same rear of the phone facing us. Background: cream tiles, kitchen cupboards and a wooden kitchen window. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.40 0.50; 0.42 0.17 0.16 0.25; 0.61 0.16 0.14 0.18
- kuni: 0.50 0.31
- papik: 0.67 0.26
- shows: она замерла, глаза распахнуты; он через её плечо

### itd_unread_living
- gen: edit 06_finale/02_her_chats/itd_unread
- world: house
- time: morning
- refs: 06_finale/03_morning/m_dry_window
- prompt: Edit ONLY the illumination of the first image to the calm pale golden morning light of the second image. The second image is a lighting reference only, retain the exact living room, camera, scale, pose, crop, faces, expressions, hair colour, clothing, hands, foreground and background composition of the first image. Any visible windows now have soft daylight and a clear morning sky instead of darkness. The fireplace is no longer the main light source, retain its location and shape, soften orange firelight into the surrounding daylight. Preserve every phone screen and its geometry, any avatar or voice-message waveform or unread badge exactly, preserve blank writing areas. If a black phone has a notch visible, it should have the small centered iPhone 15 Pro Dynamic Island instead, without changing screen position or dimensions. Keep original character identity and standard black maid uniform, blue hair ends when visible. No new objects, characters, text, watermarks or speech balloons. {IPHONE}
- avoid: 0.36 0.05 0.28 0.90
- hair: hidden
- purpose: непрочитанное от ИТД: лиса на аватарке, красный бейдж
- shows: лиса на аватарке; бейдж 1

### itd_unread
- gen: edit yuki_voice
- world: house
- time: morning
- refs: itd_unread_living
- prompt: Edit ONLY the user interface displayed on the phone of the FIRST image. Keep the first picture's exact kitchen background, phone, opaque solid dark navy screen, tiny black Dynamic Island, hands, composition and daylight. Remove the little white catgirl avatar and voice message waveform from the upper part of the screen, leaving that region solid dark navy. Instead place a single horizontal dark slate notification row in the middle of the display, with a tiny red-orange fox avatar inside a circle at the left of the row and a small red circle unread badge containing the number 1 at the right edge, as seen in the SECOND image. All remaining screen pixels are smooth solid dark navy; the far background must not be visible through any part of the glass. The second picture is ONLY the reference for the notification appearance; keep exactly the FIRST picture outside the screen. No chat name, words or other text on the phone. {IPHONE}
- avoid: 0.36 0.05 0.28 0.90
- hair: hidden
- purpose: непрочитанное от ИТД: лиса на аватарке, красный бейдж
- shows: лиса на аватарке; бейдж 1

### kuni_chats_flat_close
- gen: edit 06_finale/02_her_chats/kuni_chats_flat_close
- world: house
- time: morning
- refs: docs/locations/mansion/kitchen.webp 06_finale/03_morning/m_tea_two_spoons
- prompt: Edit the FIRST image, changing its background and illumination only. The characters and telephone are the foreground of the first image: preserve their exact size, silhouette, pose, face, gaze, hairstyle, costume, hands, camera angle, crop and placement within the composition. Replace the former living room with the exact rustic manor KITCHEN in the SECOND and THIRD reference images, in the same soft clear morning sunlight as the tea scene. Match the kitchen's original architecture and materials: cream and white square wall tiles, honey-colored wood-framed small-paned windows, wooden cupboards, white ceramic sink, solid oak table, open wooden shelves with white crockery, copper pots and black cast-iron cooker, ceiling beams with dry herbs, terracotta floor if visible. Show the appropriate close-up part of this kitchen behind the foreground at the original perspective and depth of field, so the characters are in the same kitchen where they just had tea. The third reference is for kitchen layout and morning light ONLY; do not copy the girl seen from behind, change the original angle, or add characters. No fireplace, armchair, sofa, red drapes, ornate living-room wall panels or chandelier. Standard black maid uniform, blue hair ends when visible. Preserve character identities and expressions. Keep the close-up exactly the same: her blank, flat expression and framing of her eyes, no smile. In the small visible margins only, use softly blurred kitchen wood and cream tiles. {NOTEXT} {IPHONE}
- avoid: 0.150 0.000 0.700 1.000
- kuni: 0.500 0.500

### kuni_chats_flat
- gen: edit 05_beforeparty/01_invitation/kuni_chats_flat
- world: house
- time: morning
- refs: docs/locations/mansion/kitchen.webp 06_finale/03_morning/m_tea_two_spoons
- prompt: Edit the FIRST image, changing its background and illumination only. The characters and telephone are the foreground of the first image: preserve their exact size, silhouette, pose, face, gaze, hairstyle, costume, hands, camera angle, crop and placement within the composition. Replace the former living room with the exact rustic manor KITCHEN in the SECOND and THIRD reference images, in the same soft clear morning sunlight as the tea scene. Match the kitchen's original architecture and materials: cream and white square wall tiles, honey-colored wood-framed small-paned windows, wooden cupboards, white ceramic sink, solid oak table, open wooden shelves with white crockery, copper pots and black cast-iron cooker, ceiling beams with dry herbs, terracotta floor if visible. Show the appropriate close-up part of this kitchen behind the foreground at the original perspective and depth of field, so the characters are in the same kitchen where they just had tea. The third reference is for kitchen layout and morning light ONLY; do not copy the girl seen from behind, change the original angle, or add characters. No fireplace, armchair, sofa, red drapes, ornate living-room wall panels or chandelier. Standard black maid uniform, blue hair ends when visible. Preserve character identities and expressions. Keep her neutral flat expression and half-lidded eyes, same central placement and exactly the same face size. Background: kitchen window, cream tiles and shelves. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.15 0.22
- kuni: 0.49 0.33


### kuni_chats_cold
- gen: edit 05_beforeparty/01_invitation/kuni_cold
- world: house
- time: morning
- refs: docs/locations/mansion/kitchen.webp 06_finale/03_morning/m_tea_two_spoons
- prompt: Edit the FIRST image, changing its background and illumination only. The characters and telephone are the foreground of the first image: preserve their exact size, silhouette, pose, face, gaze, hairstyle, costume, hands, camera angle, crop and placement within the composition. Replace the former living room with the exact rustic manor KITCHEN in the SECOND and THIRD reference images, in the same soft clear morning sunlight as the tea scene. Match the kitchen's original architecture and materials: cream and white square wall tiles, honey-colored wood-framed small-paned windows, wooden cupboards, white ceramic sink, solid oak table, open wooden shelves with white crockery, copper pots and black cast-iron cooker, ceiling beams with dry herbs, terracotta floor if visible. Show the appropriate close-up part of this kitchen behind the foreground at the original perspective and depth of field, so the characters are in the same kitchen where they just had tea. The third reference is for kitchen layout and morning light ONLY; do not copy the girl seen from behind, change the original angle, or add characters. No fireplace, armchair, sofa, red drapes, ornate living-room wall panels or chandelier. Standard black maid uniform, blue hair ends when visible. Preserve character identities and expressions.  Preserve the first image's blank expression, flat mouth, half-lidded eyes, same exact close portrait framing, outfit and pose. She has just looked at the chats on her telephone. If her hands are visible lower in the frame she is holding a phone in front of her waist, in place of the cup. Kitchen window and cream tile wall behind her. {NOTEXT} {IPHONE}
- avoid: 0.30 0.05 0.40 0.30; 0.41 0.20 0.17 0.12
- kuni: 0.50 0.28

## Варианты образа Куни для воскресных чатов

### kuni_chats_pink
- gen: edit kuni_chats
- refs: m_serious_hall_pink
- world: house
- time: morning
- prompt: {EDIT_STYLE} Recolor ONLY the light sky-blue tips of Kuni's long dark navy hair to the exact soft candy pink (#ff7fb0) of the hair-color reference. Preserve dark navy roots and lengths, her BLUE cat ears and BLUE tail, blue eyes, whiskers, skin tone, expression, facial anatomy, the exact pose, all strands, camera geometry, cropping, costume, hands, phone and its screen, and entire kitchen background and daylight of the FIRST image. Do not copy the second image's face, hairstyle, pose, outfit or background. Match the first image as closely as possible in every other respect. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.16 0.23
- kuni: 0.50 0.34
- screen: 0.454 0.58 0.096 0.282

### kuni_chats_laugh_pink
- gen: edit kuni_chats_laugh
- refs: m_serious_hall_pink
- world: house
- time: morning
- prompt: {EDIT_STYLE} CRITICAL: she is LAUGHING with her eyes fully CLOSED in two identical happy arcs, a smiling open mouth and little fang: absolutely preserve that expression from the first source, eyes CLOSED, do not open them or copy the reference face. The phone retains its exact blue-gray blank screen, not white. Recolor ONLY the light sky-blue tips of Kuni's long dark navy hair to the exact soft candy pink (#ff7fb0) of the hair-color reference. Preserve dark navy roots and lengths, her BLUE cat ears and BLUE tail, blue eyes, whiskers, skin tone, expression, facial anatomy, the exact pose, all strands, camera geometry, cropping, costume, hands, phone and its screen, and entire kitchen background and daylight of the FIRST image. Do not copy the second image's face, hairstyle, pose, outfit or background. Match the first image as closely as possible in every other respect. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.16 0.23
- kuni: 0.50 0.34

### kuni_chats_proud_pink
- gen: edit kuni_chats_proud
- refs: m_serious_hall_pink
- world: house
- time: morning
- prompt: {EDIT_STYLE} Recolor ONLY the light sky-blue tips of Kuni's long dark navy hair to the exact soft candy pink (#ff7fb0) of the hair-color reference. Preserve dark navy roots and lengths, her BLUE cat ears and BLUE tail, blue eyes, whiskers, skin tone, expression, facial anatomy, the exact pose, all strands, camera geometry, cropping, costume, hands, phone and its screen, and entire kitchen background and daylight of the FIRST image. Do not copy the second image's face, hairstyle, pose, outfit or background. Match the first image as closely as possible in every other respect. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88
- kuni: 0.50 0.30

### kuni_chats_soft_pink
- gen: edit kuni_chats_soft
- refs: m_serious_hall_pink
- world: house
- time: morning
- prompt: {EDIT_STYLE} Recolor ONLY the light sky-blue tips of Kuni's long dark navy hair to the exact soft candy pink (#ff7fb0) of the hair-color reference. Preserve dark navy roots and lengths, her BLUE cat ears and BLUE tail, blue eyes, whiskers, skin tone, expression, facial anatomy, the exact pose, all strands, camera geometry, cropping, costume, hands, phone and its screen, and entire kitchen background and daylight of the FIRST image. Do not copy the second image's face, hairstyle, pose, outfit or background. Match the first image as closely as possible in every other respect. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.16 0.23
- kuni: 0.50 0.34

### kuni_yuki_frozen_pink
- gen: edit kuni_yuki_frozen
- refs: m_serious_hall_pink
- world: house
- time: morning
- prompt: {EDIT_STYLE} Recolor ONLY the light sky-blue tips of Kuni's long dark navy hair to the exact soft candy pink (#ff7fb0) of the hair-color reference. Preserve dark navy roots and lengths, her BLUE cat ears and BLUE tail, blue eyes, whiskers, skin tone, expression, facial anatomy, the exact pose, all strands, camera geometry, cropping, costume, hands, phone and its screen, and entire kitchen background and daylight of the FIRST image. Do not copy the second image's face, hairstyle, pose, outfit or background. Match the first image as closely as possible in every other respect. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.40 0.50; 0.42 0.17 0.16 0.25; 0.61 0.16 0.14 0.18
- kuni: 0.50 0.31
- papik: 0.67 0.26
- shows: она замерла, глаза распахнуты; он через её плечо

### kuni_chats_flat_close_pink
- gen: edit kuni_chats_flat_close
- refs: m_serious_hall_pink
- world: house
- time: morning
- prompt: {EDIT_STYLE} Recolor ONLY the light sky-blue tips of Kuni's long dark navy hair to the exact soft candy pink (#ff7fb0) of the hair-color reference. Preserve dark navy roots and lengths, her BLUE cat ears and BLUE tail, blue eyes, whiskers, skin tone, expression, facial anatomy, the exact pose, all strands, camera geometry, cropping, costume, hands, phone and its screen, and entire kitchen background and daylight of the FIRST image. Do not copy the second image's face, hairstyle, pose, outfit or background. Match the first image as closely as possible in every other respect. {NOTEXT} {IPHONE}
- avoid: 0.150 0.000 0.700 1.000
- kuni: 0.500 0.500

### kuni_chats_flat_pink
- gen: edit kuni_chats_flat
- refs: m_serious_hall_pink
- world: house
- time: morning
- prompt: {EDIT_STYLE} Recolor ONLY the light sky-blue tips of Kuni's long dark navy hair to the exact soft candy pink (#ff7fb0) of the hair-color reference. Preserve dark navy roots and lengths, her BLUE cat ears and BLUE tail, blue eyes, whiskers, skin tone, expression, facial anatomy, the exact pose, all strands, camera geometry, cropping, costume, hands, phone and its screen, and entire kitchen background and daylight of the FIRST image. Do not copy the second image's face, hairstyle, pose, outfit or background. Match the first image as closely as possible in every other respect. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.15 0.22
- kuni: 0.49 0.33

### kuni_chats_cold_pink
- gen: edit kuni_chats_cold
- refs: m_serious_hall_pink
- world: house
- time: morning
- prompt: {EDIT_STYLE} Recolor ONLY the light sky-blue tips of Kuni's long dark navy hair to the exact soft candy pink (#ff7fb0) of the hair-color reference. Preserve dark navy roots and lengths, her BLUE cat ears and BLUE tail, blue eyes, whiskers, skin tone, expression, facial anatomy, the exact pose, all strands, camera geometry, cropping, costume, hands, phone and its screen, and entire kitchen background and daylight of the FIRST image. Do not copy the second image's face, hairstyle, pose, outfit or background. Match the first image as closely as possible in every other respect. {NOTEXT} {IPHONE}
- avoid: 0.30 0.05 0.40 0.30; 0.41 0.20 0.17 0.12
- kuni: 0.50 0.28

### kuni_chats_conf
- gen: edit kuni_chats
- refs: conf_kitchen
- world: house
- time: morning
- prompt: {EDIT_STYLE} Change ONLY Kuni's outfit to her own clothes exactly as in the SECOND image: plain loose cropped black short-sleeve T-shirt, bare slim waist and navel where shown, short black pleated skirt and black over-the-knee stockings where shown; remove the maid headband, apron, large bow, puffed sleeves, white frills and cuff trim. Keep the same little golden bell on her black choker. Keep her LONG dark navy hair with light BLUE ends, blue cat ears, tail, eyes, face, whiskers and EXACT original expression, pose and body proportions. Preserve the exact background and morning kitchen light from the FIRST image. The second image is ONLY a clothing reference; do not copy its pose or expression, do not change her face or crop. Keep the geometry and proportions of any phone and the positions of every finger, exactly as in the first image. No new objects or characters. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.16 0.23
- kuni: 0.50 0.34
- screen: 0.454 0.58 0.096 0.282

### kuni_chats_laugh_conf
- gen: edit kuni_chats_laugh
- refs: conf_kitchen
- world: house
- time: morning
- prompt: {EDIT_STYLE} Change ONLY Kuni's outfit to her own clothes exactly as in the SECOND image: plain loose cropped black short-sleeve T-shirt, bare slim waist and navel where shown, short black pleated skirt and black over-the-knee stockings where shown; remove the maid headband, apron, large bow, puffed sleeves, white frills and cuff trim. Keep the same little golden bell on her black choker. Keep her LONG dark navy hair with light BLUE ends, blue cat ears, tail, eyes, face, whiskers and EXACT original expression, pose and body proportions. Preserve the exact background and morning kitchen light from the FIRST image. The second image is ONLY a clothing reference; do not copy its pose or expression, do not change her face or crop. Keep the geometry and proportions of any phone and the positions of every finger, exactly as in the first image. No new objects or characters. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.16 0.23
- kuni: 0.50 0.34

### kuni_chats_proud_conf
- gen: edit kuni_chats_proud
- refs: conf_kitchen
- world: house
- time: morning
- prompt: {EDIT_STYLE} Change ONLY Kuni's outfit to her own clothes exactly as in the SECOND image: plain loose cropped black short-sleeve T-shirt, bare slim waist and navel where shown, short black pleated skirt and black over-the-knee stockings where shown; remove the maid headband, apron, large bow, puffed sleeves, white frills and cuff trim. Keep the same little golden bell on her black choker. Keep her LONG dark navy hair with light BLUE ends, blue cat ears, tail, eyes, face, whiskers and EXACT original expression, pose and body proportions. Preserve the exact background and morning kitchen light from the FIRST image. The second image is ONLY a clothing reference; do not copy its pose or expression, do not change her face or crop. Keep the geometry and proportions of any phone and the positions of every finger, exactly as in the first image. No new objects or characters. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88
- kuni: 0.50 0.30

### kuni_chats_soft_conf
- gen: edit kuni_chats_soft
- refs: conf_kitchen
- world: house
- time: morning
- prompt: {EDIT_STYLE} Change ONLY Kuni's outfit to her own clothes exactly as in the SECOND image: plain loose cropped black short-sleeve T-shirt, bare slim waist and navel where shown, short black pleated skirt and black over-the-knee stockings where shown; remove the maid headband, apron, large bow, puffed sleeves, white frills and cuff trim. Keep the same little golden bell on her black choker. Keep her LONG dark navy hair with light BLUE ends, blue cat ears, tail, eyes, face, whiskers and EXACT original expression, pose and body proportions. Preserve the exact background and morning kitchen light from the FIRST image. The second image is ONLY a clothing reference; do not copy its pose or expression, do not change her face or crop. Keep the geometry and proportions of any phone and the positions of every finger, exactly as in the first image. No new objects or characters. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.16 0.23
- kuni: 0.50 0.34

### kuni_yuki_frozen_conf
- gen: edit kuni_yuki_frozen
- refs: conf_kitchen
- world: house
- time: morning
- prompt: {EDIT_STYLE} Change ONLY Kuni's outfit to her own clothes exactly as in the SECOND image: plain loose cropped black short-sleeve T-shirt, bare slim waist and navel where shown, short black pleated skirt and black over-the-knee stockings where shown; remove the maid headband, apron, large bow, puffed sleeves, white frills and cuff trim. Keep the same little golden bell on her black choker. Keep her LONG dark navy hair with light BLUE ends, blue cat ears, tail, eyes, face, whiskers and EXACT original expression, pose and body proportions. Preserve the exact background and morning kitchen light from the FIRST image. The second image is ONLY a clothing reference; do not copy its pose or expression, do not change her face or crop. Keep the geometry and proportions of any phone and the positions of every finger, exactly as in the first image. No new objects or characters. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.40 0.50; 0.42 0.17 0.16 0.25; 0.61 0.16 0.14 0.18
- kuni: 0.50 0.31
- papik: 0.67 0.26
- shows: она замерла, глаза распахнуты; он через её плечо

### phone_her_hands_home_conf
- gen: edit phone_her_hands_home
- refs: conf_kitchen
- world: house
- time: morning
- prompt: {EDIT_STYLE} Edit the FIRST image, changing only visible pieces of Kuni's maid outfit to the corresponding part of her own outfit in the SECOND image: a plain loose black cropped short-sleeve T-shirt with simple short straight sleeves, no white frills, no apron, no bow, no cuffs. If the waist is visible, the hem of the crop top, bare slim waist and black pleated skirt match the second image. The crop of the picture hides her head and hair; keep it that way. Keep the exact original camera, composition, kitchen background, phone size, angle, solid screen color, entire existing screen interface/avatars/badges/waveform if present, hands, fingers, skin tone and arm position. Do not copy the pose or character framing of the second image. No text added, exactly the original phone screen graphics. {HANDS} {IPHONE}
- hair: hidden
- shows: её руки с телефоном, рукава чёрной футболки, голые предплечья
- avoid: 0.15 0.20 0.70 0.65
- screen: 0.37 0.126 0.261 0.616

### yuki_voice_conf
- gen: edit yuki_voice
- refs: conf_kitchen
- world: house
- time: morning
- prompt: {EDIT_STYLE} Edit the FIRST image, changing only visible pieces of Kuni's maid outfit to the corresponding part of her own outfit in the SECOND image: a plain loose black cropped short-sleeve T-shirt with simple short straight sleeves, no white frills, no apron, no bow, no cuffs. If the waist is visible, the hem of the crop top, bare slim waist and black pleated skirt match the second image. The crop of the picture hides her head and hair; keep it that way. Keep the exact original camera, composition, kitchen background, phone size, angle, solid screen color, entire existing screen interface/avatars/badges/waveform if present, hands, fingers, skin tone and arm position. Do not copy the pose or character framing of the second image. No text added, exactly the original phone screen graphics. {HANDS} {IPHONE}
- avoid: 0.36 0.05 0.28 0.90
- hair: hidden
- purpose: читатель видит, что пишет Юки (аватарка — Куня, только белая) и что это голосовое 0:07, перед формулой
- shows: аватарка Юки; голосовое 0:07
- screen: 0.385 0.38 0.23 0.48

### itd_unread_conf
- gen: edit itd_unread
- refs: conf_kitchen
- world: house
- time: morning
- prompt: {EDIT_STYLE} Edit the FIRST image, changing only visible pieces of Kuni's maid outfit to the corresponding part of her own outfit in the SECOND image: a plain loose black cropped short-sleeve T-shirt with simple short straight sleeves, no white frills, no apron, no bow, no cuffs. If the waist is visible, the hem of the crop top, bare slim waist and black pleated skirt match the second image. The crop of the picture hides her head and hair; keep it that way. Keep the exact original camera, composition, kitchen background, phone size, angle, solid screen color, entire existing screen interface/avatars/badges/waveform if present, hands, fingers, skin tone and arm position. Do not copy the pose or character framing of the second image. No text added, exactly the original phone screen graphics. {HANDS} {IPHONE}
- avoid: 0.36 0.05 0.28 0.90
- hair: hidden
- purpose: непрочитанное от ИТД: лиса на аватарке, красный бейдж
- shows: лиса на аватарке; бейдж 1

### kuni_chats_conf_pink
- gen: edit kuni_chats_conf
- refs: m_serious_hall_pink
- world: house
- time: morning
- prompt: {EDIT_STYLE} Recolor ONLY the light sky-blue tips of Kuni's long dark navy hair to the exact soft candy pink (#ff7fb0) of the hair-color reference. Preserve dark navy roots and lengths, her BLUE cat ears and BLUE tail, blue eyes, whiskers, skin tone, expression, facial anatomy, the exact pose, all strands, camera geometry, cropping, costume, hands, phone and its screen, and entire kitchen background and daylight of the FIRST image. Do not copy the second image's face, hairstyle, pose, outfit or background. Match the first image as closely as possible in every other respect. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.16 0.23
- kuni: 0.50 0.34
- screen: 0.454 0.58 0.096 0.282

### kuni_chats_laugh_conf_pink
- gen: edit kuni_chats_laugh_conf
- refs: m_serious_hall_pink
- world: house
- time: morning
- prompt: {EDIT_STYLE} Recolor ONLY the light sky-blue tips of Kuni's long dark navy hair to the exact soft candy pink (#ff7fb0) of the hair-color reference. Preserve dark navy roots and lengths, her BLUE cat ears and BLUE tail, blue eyes, whiskers, skin tone, expression, facial anatomy, the exact pose, all strands, camera geometry, cropping, costume, hands, phone and its screen, and entire kitchen background and daylight of the FIRST image. Do not copy the second image's face, hairstyle, pose, outfit or background. Match the first image as closely as possible in every other respect. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.16 0.23
- kuni: 0.50 0.34

### kuni_chats_proud_conf_pink
- gen: edit kuni_chats_proud_conf
- refs: m_serious_hall_pink
- world: house
- time: morning
- prompt: {EDIT_STYLE} Recolor ONLY the light sky-blue tips of Kuni's long dark navy hair to the exact soft candy pink (#ff7fb0) of the hair-color reference. Preserve dark navy roots and lengths, her BLUE cat ears and BLUE tail, blue eyes, whiskers, skin tone, expression, facial anatomy, the exact pose, all strands, camera geometry, cropping, costume, hands, phone and its screen, and entire kitchen background and daylight of the FIRST image. Do not copy the second image's face, hairstyle, pose, outfit or background. Match the first image as closely as possible in every other respect. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88
- kuni: 0.50 0.30

### kuni_chats_soft_conf_pink
- gen: edit kuni_chats_soft_conf
- refs: m_serious_hall_pink
- world: house
- time: morning
- prompt: {EDIT_STYLE} IMPORTANT: the small smartphone is held by her with its FRONT SCREEN facing the viewer as in the first image, blank muted slate blue, exactly the original small size and position. Never turn it around, never show rear cameras, never enlarge it. Preserve the soft gentle expression and the exact pose. Recolor ONLY the light sky-blue tips of Kuni's long dark navy hair to the exact soft candy pink (#ff7fb0) of the hair-color reference. Preserve dark navy roots and lengths, her BLUE cat ears and BLUE tail, blue eyes, whiskers, skin tone, expression, facial anatomy, the exact pose, all strands, camera geometry, cropping, costume, hands, phone and its screen, and entire kitchen background and daylight of the FIRST image. Do not copy the second image's face, hairstyle, pose, outfit or background. Match the first image as closely as possible in every other respect. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.16 0.23
- kuni: 0.50 0.34

### kuni_yuki_frozen_conf_pink
- gen: edit kuni_yuki_frozen_conf
- refs: m_serious_hall_pink
- world: house
- time: morning
- prompt: {EDIT_STYLE} Recolor ONLY the light sky-blue tips of Kuni's long dark navy hair to the exact soft candy pink (#ff7fb0) of the hair-color reference. Preserve dark navy roots and lengths, her BLUE cat ears and BLUE tail, blue eyes, whiskers, skin tone, expression, facial anatomy, the exact pose, all strands, camera geometry, cropping, costume, hands, phone and its screen, and entire kitchen background and daylight of the FIRST image. Do not copy the second image's face, hairstyle, pose, outfit or background. Match the first image as closely as possible in every other respect. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.40 0.50; 0.42 0.17 0.16 0.25; 0.61 0.16 0.14 0.18
- kuni: 0.50 0.31
- papik: 0.67 0.26
- shows: она замерла, глаза распахнуты; он через её плечо
