# Арт: 05_beforeparty/09_parents

Картинки: `data/img/05_beforeparty/09_parents/`, сцены: `story/src/story/05_beforeparty/09_parents/`, список id: `story/src/story/05_beforeparty/09_parents/Images.h`.
Формат — `docs/art/README.md`. Глава «Глава 13. Отцы и дети» — ветка без мастерской вместо «Капота» (`05_beforeparty/08_hood`).

**Реальный мир** (автор 2026-12-08): ужин у родителей (`docs/locations/parents`), Папик в IRL-образе `{PAPIK_OUT}`
(`docs/characters/owner/papik-irl-out.png`, лицо — `papik.png`): чёрное худи на молнии нараспашку поверх белой майки,
тёмно-серые джинсы; у родителей рукава худи поддёрнуты до локтя, на ногах после прихожей — клетчатые тапочки. Ирина —
`{IRINA}` в офисном (`{IRINA_OFFICE}`, за столом — кремовая блузка). Родители в кадре не появляются (голос мамы,
руки, тарелки, газета папы). Кадры с ним перерисованы правкой прежних (`<id>_e1` — прежний кадр с грёзным Папиком в
`art/base/`, основа правки): композиция, Ирина, свет и место те же. Дома ночью (`home_desk`) он снова в мире Куни: особняк, как прежний кадр `08_hood/home_desk_e1`.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK: the slim young man from the reference (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, brown eyes, calm thoughtful face; black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, thin forearms, a thin plain gold chain necklace with NO pendant, a silver steel wristwatch on his LEFT wrist, a very thin delicate gold chain bracelet on his RIGHT wrist, black trousers
- define PAPIK_OUT: the young man from the reference (real-life version, going out; NO glasses): slim, younger and more tired than a model, pale skin, dark chestnut-brown hair with an undercut (shaved left side) and a messy fringe swept to the right, brown eyes, dark circles under the eyes, a black zip hoodie over a white tank top, dark grey jeans, a thin gold chain necklace without pendant, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist
- define IRINA: Irina, a 31-year-old woman, exactly the woman of the Irina reference images (docs/characters/irina): dark chestnut-brown hair with the LEFT temple cleanly shaved (a very short buzzed undercut on her left side, the scalp visible, a crisp edge), the rest of the hair swept over to her right side and braided into one long loose braid hanging over her right shoulder down to her chest, no grey hair, no glasses, a small stud earring, brown eyes, straight nose and brows, light shadows under the eyes, a calm wry half-smile
- define IRINA_OFFICE: a light cream blouse, dark trousers, a dark grey wool coat open, a black office bag on her shoulder, tired after a work day
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible
- define BLANKSCREEN: the screen is completely blank, plain flat dark grey-blue, with no text, no icons and no reflections of text
- define KUNI: the petite catgirl from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with short puffed sleeves ending at the upper arm with a small white frill, bare forearms and wrists, no cuffs, with a black bow, white frilled apron, white frilled headband, black stockings
- define KSHIRT: she wears only his oversized men's black button-up shirt, far too big, buttoned up, sleeves hanging past her hands, hem at mid-thigh, bare legs, barefoot, modest; no maid dress, no apron, no headband

## Дома: собирается к родителям (мир Куни)

Перед ужином (`ParentMeet.cpp`, `parentsGetReady`): тот же холл особняка вечером, что и у «Капота»
(`08_hood/leave_*_evening`, грёзный Папик, Куня у лестницы), но другим порядком и кадрами. Её «опять уходишь?» — его
«к родителям, отчитываться про мои успехи с невестами.» — её реакция на «невестами» (`leave_kuni_brides`).

### leave_kuni_brides
Куня у лестницы после «невестами»: уши торчком, прищур, надутые щёки, ревнивая гримаса; манпу-жилка.
- purpose: реакция на «невестами» — без слов
- gen: edit 05_beforeparty/08_hood/leave_kuni_evening
- world: house
- time: evening
- prompt: {EDIT_STYLE} Change only her face, ears and tail: she has just heard him say «brides» — her cat ears shoot straight up, her eyes narrow into a suspicious jealous squint, her cheeks puff out in a pout, her tail fluffs up and lifts; a small red manga anger-vein mark (cross-shaped popping vein symbol) floats by her temple. Keep her pose, her hands, her clothes, the staircase, the hall and the warm evening candle light exactly as they are. Exactly one person. {HANDS} {NOTEXT}
- shows: Куня у лестницы ревниво щурится, уши торчком, жилка
- kuni: 0.32 0.20

### leave_kuni_brides_pink
After the cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit leave_kuni_brides
- world: house
- time: evening
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the hall, the light.
- kuni: 0.32 0.20

## Ужин у родителей (IRL: {PAPIK_OUT})

### podezd_e1
Вечер у подъезда родителей: Ирина ждёт с тортом. Их первая встреча вживую на этом маршруте.
- purpose: новое место (дом родителей) с первого кадра; Ирина вживую — в офисном, с коробкой торта
- gen: ref, 1216x832
- world: house
- refs: docs/locations/parents/kitchen.webp docs/characters/irina/irina-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} A late-autumn EVENING by the entrance of an ordinary nine-storey Russian panel apartment block: a concrete porch with a small canopy and a metal door with an intercom panel, a bench, yellow leaves on the asphalt, warm lit windows above, dark blue sky. {IRINA}, wearing {IRINA_OFFICE}, waits by the door holding a white cake box tied with string; she looks at {PAPIK}, who walks up from the left with his hands in his trouser pockets. Her eyebrow raised, sizing him up. {HANDS} {NOTEXT}
- avoid: 0.55 0.15 0.20 0.45; 0.15 0.20 0.18 0.45
- time: evening

### podezd_e2
Он в IRL-образе (правка `podezd_e1`): худи нараспашку, белая майка, джинсы.
- purpose: новое место (дом родителей) с первого кадра; Ирина вживую — в офисном, с коробкой торта
- gen: edit podezd_e1
- world: irl
- refs: docs/characters/owner/papik-irl-out.png docs/characters/owner/papik.png
- prompt: {EDIT_STYLE} Redraw only the young man on the left as the real-life version of the same man (the second image for his clothes and body, the third image for his face): {PAPIK_OUT}; the black zip hoodie worn open over the white tank top, black sneakers; his face younger, paler and more tired than in the first image, dark circles under the brown eyes, the same dark chestnut hair with the shaved left side. Keep his place, size, pose (walking up with his hands in his pockets) and direction exactly. Keep Irina, the cake box, the porch, the building, the leaves and the evening light exactly as they are. Exactly one young man. {HANDS} {NOTEXT}
- avoid: 0.55 0.15 0.20 0.45; 0.15 0.20 0.18 0.45
- time: evening

### podezd
Быстрая правка (2026-12-10): remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.
- purpose: новое место (дом родителей) с первого кадра; Ирина вживую — в офисном, с коробкой торта
- world: irl
- avoid: 0.55 0.15 0.20 0.45; 0.15 0.20 0.18 0.45
- time: evening
- gen: edit podezd_e2
- prompt: {QUICK_EDIT} remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.

### irina_look
- purpose: её лицо: «ну чё, живой? похудел, по роже видно»
- needs: podezd
- gen: closeup podezd 0.48 0.08 0.38 0.50
- world: irl
- prompt: Close-up of the woman of the first image, only what is in it, nothing new: her face and shoulders in the evening light, the cake box at her chest, one eyebrow raised, a crooked teasing half-smile, mouth open speaking. {IRINA} {NOTEXT}
- time: evening

### hall_slippers_e1
- purpose: прихожая родителей: мамины руки протягивают ему тапочки (мама без лица); Ирина уже снимает пальто
- needs: podezd
- gen: ref, 1216x832
- world: house
- refs: docs/locations/parents/kitchen.webp docs/characters/owner/papik-dream-full.png docs/characters/irina/irina-face.png
- prompt: New panel for the same anime manga. {STYLE} A narrow hallway of the same old couple's flat as in the first image (the same patterned wallpaper, linoleum, warm yellow light), EVENING: a coat rack with coats, a small mirror, a shoe shelf. From the right edge of the frame only an older woman's hands and forearms (a knitted cardigan sleeve, a wedding ring) hold out a pair of worn checkered house slippers to {PAPIK}, who stands just inside the door looking down at them, awkward; her face is NOT in the frame. Behind him {IRINA} hangs up her grey coat, smirking. {HANDS} {NOTEXT}
- avoid: 0.25 0.10 0.20 0.45; 0.55 0.05 0.18 0.40
- time: evening

### hall_slippers_e2
Он в IRL-образе (правка `hall_slippers_e1`).
- needs: podezd
- gen: edit hall_slippers_e1
- world: irl
- refs: docs/characters/owner/papik-irl-out.png docs/characters/owner/papik.png
- prompt: {EDIT_STYLE} Redraw only the young man standing in the middle as the real-life version of the same man (the second image for his clothes and body, the third image for his face): {PAPIK_OUT}; the black zip hoodie worn open over the white tank top, the hoodie sleeves pushed up to the forearms; his face younger, paler and more tired than in the first image, dark circles under the brown eyes, the same dark chestnut hair with the shaved left side; black sneakers. Keep his place, size and pose (just inside the door, looking down at the slippers, awkward) exactly. Keep Irina hanging up her grey coat, the older woman's hands and cardigan sleeve holding out the checkered slippers, the hallway and the warm light exactly as they are. Exactly one young man. {HANDS} {NOTEXT}
- purpose: прихожая родителей: мамины руки протягивают ему тапочки (мама без лица); Ирина уже снимает пальто
- avoid: 0.25 0.10 0.20 0.45; 0.55 0.05 0.18 0.40
- time: evening

### hall_slippers_e3
Быстрая правка (2026-12-09): the door at the center should be closed, and the sky should be not visible.
- needs: podezd
- world: irl
- purpose: прихожая родителей: мамины руки протягивают ему тапочки (мама без лица); Ирина уже снимает пальто
- avoid: 0.25 0.10 0.20 0.45; 0.55 0.05 0.18 0.40
- time: evening
- gen: edit hall_slippers_e2
- prompt: {QUICK_EDIT} the door at the center should be closed, and the sky should be not visible.

### hall_slippers
Быстрая правка (2026-12-10): remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.
- needs: podezd
- world: irl
- purpose: прихожая родителей: мамины руки протягивают ему тапочки (мама без лица); Ирина уже снимает пальто
- avoid: 0.25 0.10 0.20 0.45; 0.55 0.05 0.18 0.40
- time: evening
- gen: edit hall_slippers_e3
- prompt: {QUICK_EDIT} remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.

### hall_side_by_side_base
Основа кадра «одно лицо!»: gemini зеркалит ему причёску (бритый висок справа у него), чинит правка `hall_side_by_side`.
Сразу после «вот тапочки»: он и Ирина встали рядом в прихожей — мама: «одно лицо!». Брат и сестра похожи: лица,
бритый ЛЕВЫЙ висок у обоих; у него короткий мужской андеркат, у неё длинная коса через правое плечо.
- purpose: «ой, встали рядом — одно лицо!» / «висок бритый — как под копирку» / «одна с косой, другой без»: видно, что похожи
- needs: hall_slippers
- gen: edit hall_slippers
- world: irl
- refs: docs/characters/irina/irina-face.png docs/characters/owner/papik.png docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} The same hallway, the same evening light and the same camera. Change only the people: the young man and the young woman now stand SIDE BY SIDE in the middle of the hallway, shoulder to shoulder, both turned towards the camera and looking slightly to the right (towards their mother at the right edge), their faces next to each other at the same height, both clearly readable: a brother and an older sister who look strikingly alike — the same face shape, the same straight nose and brows, the same brown eyes. Both have their own LEFT temple shaved, so for both of them the shaved buzzed side is on the PICTURE'S RIGHT side of the head (his shaved side faces her, hers faces the mother): he (the third and fourth images) {PAPIK_OUT}, a short men's undercut, the buzzed side on the picture's right of his head, the longer messy fringe falling over the picture's left side of his forehead, the black zip hoodie open over the white tank top, the sleeves pushed up, the silver watch on his LEFT wrist, the thin gold bracelet on his RIGHT wrist, holding the checkered house slippers in one hand, an awkward half-smile; she (the second image) {IRINA}, her coat already hung on the rack, in a light cream blouse and dark trousers, her long hair in one braid over her RIGHT shoulder, a smug wry half-smile, her elbow nudging his arm. At the right edge only the older woman's hands and the knitted cardigan sleeve, clasped together in delight; her head, hair and face are NOT in the frame at all (remove the grey-haired head at the right edge, the dark doorway shows there instead). Exactly two people in the frame plus the mother's hands. {HANDS} {NOTEXT}
- avoid: 0.30 0.12 0.16 0.30; 0.50 0.10 0.16 0.30
- time: evening

### hall_side_by_side
Он и Ирина рядом в прихожей («одно лицо!»): правка `hall_side_by_side_base`, где ему зеркально нарисован андеркат.
Gemini андеркат не переворачивает (два прохода): правка сделана скиллом openrouter-image моделью `openai/gpt-5.4-image-2` с этим промптом и `papik.png`, ответ 1248x832 обрезан до 1216x832.
- frozen: hand-made (openrouter openai/gpt-5.4-image-2 edit of hall_side_by_side_base)
- purpose: «ой, встали рядом — одно лицо!» / «висок бритый — как под копирку» / «одна с косой, другой без»: видно, что похожи
- needs: hall_slippers
- gen: edit hall_side_by_side_base
- world: irl
- refs: docs/characters/owner/papik.png
- prompt: {EDIT_STYLE} Change only the young man's hairstyle, mirrored: his shaved buzzed undercut side must be on the PICTURE'S RIGHT side of his head (the side next to the woman, his own left temple), as in the second image; on the picture's LEFT side of his head his hair is long, the messy fringe falls over the picture's left side of his forehead and covers that temple. Keep his face, expression, eyes, clothes, hands, the woman, her braid and her shaved temple, the mother's hands, the hallway and the light exactly as they are. {HANDS} {NOTEXT}
- avoid: 0.33 0.12 0.16 0.28; 0.53 0.18 0.16 0.28
- time: evening

### hall_slizal
«это он у меня слизал!» / «я первый был»: сестра тычет пальцем ему в бритый висок, он ухмыляется. Свой кадр, чтобы
три панели подряд не были одним артом (автор, 2026-12-09).
- purpose: «это он у меня слизал!» / «я первый был»: спор, у кого причёска раньше
- needs: hall_side_by_side
- gen: edit hall_side_by_side
- world: irl
- refs: docs/characters/irina/irina-face.png
- prompt: {EDIT_STYLE} A closer shot of the same two people in the same hallway and light: their heads and shoulders fill the frame, the mother's hands are out of the frame. The young woman turned towards the young man, indignant and smug, her index finger pointing at his shaved temple, almost poking it; her braid over her shoulder. He looks down at her sideways with a cocky lopsided grin, chin up. Keep both faces, hairstyles (his shaved side next to her, her shaved temple and braid), clothes and the warm light exactly as in the first image. Exactly two people. {HANDS} {NOTEXT}
- avoid: 0.10 0.10 0.30 0.50; 0.55 0.10 0.30 0.50
- time: evening

### hall_braid
«одна с косой, другой без — вот и вся разница»: реакция на мамину реплику из-за кадра: Ирина закатывает глаза,
он прыскает; коса у неё через плечо видна. Правка `hall_slizal` (крупный план уже там); мамину руку с косой gemini
рисует то второй косой, то петлёй, то рукой у горла (три прохода), поэтому руки нет.
- purpose: «одна с косой, другой без»: мамина реплика из-за кадра, их реакция; коса видна
- needs: hall_slizal
- gen: edit hall_slizal
- world: irl
- refs: docs/characters/irina/irina-face.png
- prompt: {EDIT_STYLE} The same close-up, the same two people, hallway and light. Changes only: the young woman's pointing hand is lowered, out of the frame; she rolls her eyes up and to the side, embarrassed, cheeks pink, lips pressed; her one long braid hangs over her shoulder down her chest, clearly visible. The young man snorts with laughter, eyes squeezed shut, a wide grin. Keep both faces, hairstyles, clothes and light exactly as they are. Exactly two people, no other hands. {HANDS} {NOTEXT}
- avoid: 0.10 0.10 0.30 0.50; 0.55 0.10 0.30 0.50
- time: evening

### table_e1
Опорный кадр ужина: они друг напротив друга, руки родителей входят с краёв.
- purpose: кухня родителей: стол, он и Ирина; мама (руки с тарелкой) и папа (газета, руки) без лиц
- needs: hall_slippers
- gen: ref, 1216x832
- world: house
- refs: docs/locations/parents/kitchen.webp docs/characters/irina/irina-face.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same kitchen as in the first image, EVENING, the warm flowered lampshade over the table, the window with geraniums and the lit panel block opposite. At the table with the white cherry-pattern oilcloth: {PAPIK} sits on the left side facing right, {IRINA} in a cream blouse sits opposite him facing left, her braid over her shoulder. On the table cutlets, mashed potatoes, salad, bread, a flowered teapot, the cake box. From the top edge only an older woman's hands (knitted cardigan sleeve, wedding ring) set down a plate of cutlets; at the right edge only an older man's hands holding a folded newspaper and a pair of reading glasses lying on the oilcloth. No parent faces in the frame. {HANDS} {NOTEXT}
- avoid: 0.10 0.25 0.22 0.40; 0.62 0.25 0.22 0.40
- time: evening

### table_e2
Он в IRL-образе (правка `table_e1`).
- needs: hall_slippers
- gen: edit table_e1
- world: irl
- refs: docs/characters/owner/papik-irl-out.png docs/characters/owner/papik.png
- prompt: {EDIT_STYLE} Redraw only the young man sitting at the table on the left as the real-life version of the same man (the second image for his clothes and body, the third image for his face): {PAPIK_OUT}; the black zip hoodie worn open over the white tank top, the hoodie sleeves pushed up to the forearms; his face younger, paler and more tired than in the first image, dark circles under the brown eyes, the same dark chestnut hair with the shaved left side. Keep his place, size and pose exactly. Keep Irina in her cream blouse, the parents' hands, the newspaper and glasses, the food, the oilcloth, the kitchen and the warm lamp light exactly as they are. Exactly one young man. {HANDS} {NOTEXT}
- purpose: кухня родителей: стол, он и Ирина; мама (руки с тарелкой) и папа (газета, руки) без лиц
- avoid: 0.10 0.25 0.22 0.40; 0.62 0.25 0.22 0.40
- time: evening

### table_e3
Быстрая правка (2026-12-09): remove the arms out of nowhere on the TOP ONLY. keep other people as is.
- needs: hall_slippers
- world: irl
- purpose: кухня родителей: стол, он и Ирина; мама (руки с тарелкой) и папа (газета, руки) без лиц
- avoid: 0.10 0.25 0.22 0.40; 0.62 0.25 0.22 0.40
- time: evening
- gen: edit table_e2
- prompt: {QUICK_EDIT} remove the arms out of nowhere on the TOP ONLY. keep other people as is.

### table
Быстрая правка (2026-12-10): remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.
- needs: hall_slippers
- world: irl
- purpose: кухня родителей: стол, он и Ирина; мама (руки с тарелкой) и папа (газета, руки) без лиц
- avoid: 0.10 0.25 0.22 0.40; 0.62 0.25 0.22 0.40
- time: evening
- gen: edit table_e3
- prompt: {QUICK_EDIT} remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.

### papik_table_e1
- purpose: его лицо за столом: мамины вопросы бьют в него
- needs: table
- gen: closeup table 0.05 0.20 0.40 0.55
- world: irl
- prompt: Close-up of the young man of the first image, only what is in it, nothing new: his face and shoulders in the warm lamp light, a fork in his hand, a strained awkward smile, a small drop of sweat at his temple. The real-life version of him: {PAPIK_OUT}; the black zip hoodie worn open over the white tank top, the sleeves pushed up; pale tired face with dark circles under the eyes, exactly as in the first image. {NOTEXT}
- time: evening

### papik_table
Быстрая правка (2026-12-10): remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.
- purpose: его лицо за столом: мамины вопросы бьют в него
- needs: table
- world: irl
- time: evening
- gen: edit papik_table_e1
- prompt: {QUICK_EDIT} remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.

### irina_table
- purpose: её лицо за столом: смешок старшей сестры
- needs: table
- gen: closeup table 0.55 0.20 0.40 0.55
- world: irl
- prompt: Close-up of the woman of the first image, only what is in it, nothing new: her face and shoulders in the warm lamp light, a cup of tea at her lips hiding a smirk, eyes sliding sideways to her brother. {IRINA} {NOTEXT}
- shows: её ухмылка за столом; румянец — у него, он в соседней панели, не здесь
- time: evening

### kick_e1
- purpose: под столом: её нога в офисной туфле пинает его кроссовок — «скажи уже»
- needs: table
- gen: ref, 1216x832
- world: house
- refs: table
- prompt: New panel for the same anime manga. {STYLE} Under the same kitchen table, evening light: the cherry-pattern oilcloth hanging over the edge at the top, the table legs, linoleum floor; a woman's foot in a dark flat office shoe and dark trousers kicks the ankle of a man's black leather shoe under black trousers. A small wordless white impact star at the kick and short manga motion lines, absolutely no letters or sound-effect words anywhere. {NOTEXT}
- time: evening

### kick
Его нога в IRL-образе (правка `kick_e1`): джинсы и мамин тапок.
- needs: table
- gen: edit kick_e1
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only the man's leg and foot on the right: dark grey denim jeans instead of the black trousers, and a worn grey checkered house slipper instead of the black leather shoe. Keep the woman's foot in the dark office shoe, the kick, the impact star, the motion lines, the table legs, the oilcloth, the floor and the light exactly as they are. Absolutely no letters. {NOTEXT}
- purpose: под столом: её нога в офисной туфле пинает его ногу в мамином тапке — «скажи уже»
- time: evening

### phone_lap_e1
- purpose: под столом в его руке жужжит телефон: Kuni~
- needs: table
- gen: ref, 1216x832
- world: house
- refs: kick
- prompt: New panel for the same anime manga. {STYLE} Under the same kitchen table, the same evening light: his hand (black rolled shirt sleeve) holds his phone low on his lap over black trousers, the phone's FRONT with its lit blank screen facing up towards the viewer (the back and the cameras of the phone NOT visible), the Dynamic Island pill at the top of the screen,, half hidden under the cherry-pattern oilcloth edge, the screen lit and blank, buzzing (small vibration lines). The silver watch on his LEFT wrist. {IPHONE} {BLANKSCREEN} {HANDS} {NOTEXT}
- screen: 0.40 0.25 0.20 0.55
- screen: 0.408 0.175 0.176 0.494 -9.5
- time: evening

### phone_lap
Его рука в IRL-образе (правка `phone_lap_e1`).
- needs: table
- gen: edit phone_lap_e1
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only his clothes: the sleeve on his arm is now a black zip-hoodie sleeve pushed up to the forearm (not a shirt sleeve), and his lap and legs are in dark grey denim jeans instead of black trousers. This hand holding the phone is his RIGHT hand: replace the silver watch on its wrist with a very thin delicate gold chain bracelet (no watch on this wrist). Keep the hand, the phone with its lit blank screen, the vibration lines, the oilcloth edge and the light exactly as they are. {IPHONE} {BLANKSCREEN} {HANDS} {NOTEXT}
- purpose: под столом в его руке жужжит телефон: Kuni~; в чате над её сообщением видна его «🎙 запись голосового…» — посев ночного раскрытия (`parentsNightReveal`)
- screen: 0.40 0.25 0.20 0.55
- screen: 0.408 0.175 0.176 0.494 -9.5
- time: evening

### phone_lap_notify
Крупно телефон у него на коленях (кусок `phone_lap`): после маминого «а Куни/Ника твоя как?» он снова жужжит, на
экране блокировки уведомление «Kuni~ · Новое сообщение» (его пишет движок).
- purpose: второе сообщение Куни под столом посреди маминого вопроса: манпу вибрации, экран загорелся — «Только не сейчас.»
- needs: phone_lap
- gen: closeup phone_lap 0.30 0.10 0.40 0.70
- world: irl
- prompt: Close-up of the phone in his RIGHT hand of the first image, only what is in it, nothing new: the phone held low on his lap over dark grey jeans, his fingers around its frame, the thin gold chain bracelet on the wrist, the edge of the cherry-pattern oilcloth at the top. The phone is buzzing hard: bold black manga vibration lines (short double arcs) on both sides of the phone, a few small shake strokes at its corners, the phone drawn very slightly blurred as if trembling. The screen is lit, completely blank, flat dark grey-blue. {IPHONE} {BLANKSCREEN} {HANDS} {NOTEXT}
- screen: 0.265 0.087 0.452 0.78 -7.5
- time: evening

### dad_hands
- purpose: папа: газета опускается, руки снимают очки — он впервые что-то спрашивает (лица нет)
- needs: table
- gen: ref, 1216x832
- world: irl
- refs: table
- prompt: New panel for the same anime manga. {STYLE} The same kitchen table and evening light, close on the right side of the table: an older man's big hands (a worn checkered flannel shirt cuff, a wedding ring, an old steel wristwatch) lower a folded newspaper onto the oilcloth and take off a pair of reading glasses; his face is out of the frame above. A cup of tea and a plate with a cutlet in front of him. {HANDS} {NOTEXT}
- time: evening

### irina_surprised
- purpose: «…серьёзно?» — она ставит чашку, впервые без усмешки
- needs: irina_table
- gen: edit irina_table
- world: irl
- prompt: {EDIT_STYLE} Change only this: she has put the cup down, her eyes are wide open, her eyebrows up, lips parted, surprised, no smirk at all. Everything else stays the same. {NOTEXT}
- time: evening

### album_hands
- purpose: мамины руки листают альбом: мальчик с моделькой; мама без лица
- needs: table
- gen: ref, 1216x832
- world: irl
- refs: table
- prompt: New panel for the same anime manga. {STYLE} The same kitchen table with the white cherry-pattern oilcloth and the same warm evening lamp light as the first image, close from above: an older woman's hands (a knitted beige cardigan sleeve, a wedding ring) hold open an old family photo album on the table, her finger pointing at one faded photo glued in it: a small boy of about ten at a desk proudly holding a turquoise plastic model car with a bare grey hood. Teacups and a plate with a cutlet at the edges. Her face is NOT in the frame. {HANDS} {NOTEXT}
- avoid: 0.65 0.05 0.30 0.30
- time: evening

### old_room_e1
- purpose: его старая комната у родителей: всё как было, на полке модель американца 60-х с некрашеным капотом
- needs: table
- gen: ref, 1216x832
- world: house
- refs: docs/locations/parents/kitchen.webp docs/characters/owner/papik-dream-full.png docs/characters/irina/irina-face.png
- prompt: New panel for the same anime manga. {STYLE} A small teenage boy's room in the same old couple's flat (the same wallpaper style and warm light), EVENING, a desk lamp on: a narrow bed with a plaid blanket, space posters with planets and a rocket on the wall (no text), an old CRT monitor and a console on the desk, a bookshelf. On the shelf a plastic scale model of a 1960s American sedan: its body painted turquoise, but its hood still bare unpainted grey plastic. {PAPIK} stands at the shelf holding the model car in his hands, looking at it; {IRINA} in a cream blouse leans on the doorframe behind him, arms crossed, smiling softly. {HANDS} {NOTEXT}
- avoid: 0.55 0.15 0.20 0.45; 0.10 0.10 0.20 0.45
- time: evening

### old_room_e2
Он в IRL-образе (правка `old_room_e1`).
- needs: table
- gen: edit old_room_e1
- world: irl
- refs: docs/characters/owner/papik-irl-out.png docs/characters/owner/papik.png
- prompt: {EDIT_STYLE} Redraw only the young man standing at the shelf as the real-life version of the same man (the second image for his clothes and body, the third image for his face): {PAPIK_OUT}; the black zip hoodie worn open over the white tank top, the hoodie sleeves pushed up to the forearms; his face younger, paler and more tired than in the first image, dark circles under the brown eyes, the same dark chestnut hair with the shaved left side; grey checkered house slippers. Keep his place, size and pose (holding the turquoise model car in his hands, looking at it) exactly. Keep Irina leaning on the doorframe, the room, the posters, the model car and the warm light exactly as they are. Exactly one young man. {HANDS} {NOTEXT}
- purpose: его старая комната у родителей: всё как было, на полке модель американца 60-х с некрашеным капотом
- avoid: 0.55 0.15 0.20 0.45; 0.10 0.10 0.20 0.45
- time: evening

### old_room
Быстрая правка (2026-12-10): remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.
- needs: table
- world: irl
- purpose: его старая комната у родителей: всё как было, на полке модель американца 60-х с некрашеным капотом
- avoid: 0.55 0.15 0.20 0.45; 0.10 0.10 0.20 0.45
- time: evening
- gen: edit old_room_e2
- prompt: {QUICK_EDIT} remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.

### model_close_e1
- purpose: крупно модель в его руках: кузов покрашен, капот — голый серый пластик, «потом» с детства
- needs: old_room
- gen: ref, 1216x832
- world: house
- refs: old_room
- prompt: New panel for the same anime manga. {STYLE} Close-up in the same room and warm evening light: his two hands hold a small plastic scale model of a 1960s American sedan, the body painted turquoise with a little dust, the hood bare unpainted grey plastic, a tiny tube of model paint with a dried cap lying in his palm. The silver watch on his LEFT wrist. {HANDS} {NOTEXT}
- time: evening

### model_close
Его руки в IRL-образе (правка `model_close_e1`).
- needs: old_room
- gen: edit model_close_e1
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only his arms: add the black zip-hoodie sleeves pushed up to the mid-forearm at the edges of the frame on both arms (his real-life hoodie), keep the silver watch on his LEFT wrist, and add a very thin delicate gold chain bracelet on his RIGHT wrist. Keep the hands, the model car, the paint tube, the room and the light exactly as they are. {HANDS} {NOTEXT}
- purpose: крупно модель в его руках: кузов покрашен, капот — голый серый пластик, «потом» с детства
- time: evening

### sink_dishes_e1
- purpose: после ужина они моют посуду вдвоём: она моет, он вытирает — разговор сестры
- needs: table
- gen: ref, 1216x832
- world: house
- refs: table docs/characters/irina/irina-face.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same parents' kitchen in the same evening light, the camera by the window looking towards the sink on the left wall: {IRINA} in a cream blouse with the sleeves rolled up washes a plate at the sink, soap foam on her hands, talking without looking at him; beside her {PAPIK} dries a plate with a checkered towel, listening. Steam, a stack of washed plates, the gas stove beside them. {HANDS} {NOTEXT}
- avoid: 0.20 0.10 0.20 0.40; 0.50 0.10 0.20 0.40
- time: evening

### sink_dishes_e2
Он в IRL-образе (правка `sink_dishes_e1`).
- needs: table
- gen: edit sink_dishes_e1
- world: irl
- refs: docs/characters/owner/papik-irl-out.png docs/characters/owner/papik.png
- prompt: {EDIT_STYLE} Redraw only the young man on the right drying a plate as the real-life version of the same man (the second image for his clothes and body, the third image for his face): {PAPIK_OUT}; the black zip hoodie worn open over the white tank top, the hoodie sleeves pushed up to the forearms; his face younger, paler and more tired than in the first image, dark circles under the brown eyes, the same dark chestnut hair with the shaved left side. Keep his place, size and pose (drying a plate with the checkered towel, listening) exactly. Keep Irina washing a plate at the sink, the steam, the plates, the stove, the kitchen and the warm light exactly as they are. Exactly one young man. {HANDS} {NOTEXT}
- purpose: после ужина они моют посуду вдвоём: она моет, он вытирает — разговор сестры
- avoid: 0.20 0.10 0.20 0.40; 0.50 0.10 0.20 0.40
- time: evening

### sink_dishes
Быстрая правка (2026-12-10): remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.
- needs: table
- world: irl
- purpose: после ужина они моют посуду вдвоём: она моет, он вытирает — разговор сестры
- avoid: 0.20 0.10 0.20 0.40; 0.50 0.10 0.20 0.40
- time: evening
- gen: edit sink_dishes_e2
- prompt: {QUICK_EDIT} remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.

### balcony_dad_e1
Застеклённый балкон ночью, оба на внутренней стороне: камера сзади в глубине балкона, они рядом у подоконника остекления,
смотрят на дом напротив. Он слева (IRL-образ), папа справа строго со спины. Перерисован с нуля (автор 2026-12-09: в
прежней правке Папик стоял в открытой створке окна, за перилами).
- purpose: застеклённый балкон ночью: папа и он у перил, папа без лица (со спины/руки), стакан чая в подстаканнике
- needs: sink_dishes
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/owner/papik-irl-out.png docs/characters/owner/papik.png docs/locations/parents/kitchen.webp
- prompt: New panel for the same anime manga. {STYLE} NIGHT on a narrow old enclosed Soviet balcony of the same panel-block flat (the third image is the same flat's kitchen). Geometry, strictly: the camera stands INSIDE the balcony, at chest height, a step behind the two men, looking straight out through the balcony glazing. In front of the men, across the whole picture, ONE continuous row of old wooden-framed glazed windows, all CLOSED, standing on a waist-high wall with a wide flat painted wooden sill on top. Both men stand on the balcony floor on the SAME (near) side of the sill, side by side, BOTH WITH THEIR BACKS TO THE CAMERA, and look out through the closed glass: below and far away, across a wide dark yard with bare trees and parked cars, a panel block with rows of warm lit windows under a dark blue night sky. A warm yellow light from the open kitchen door behind the camera falls on their backs; the rest is cool blue night. On the narrow side wall on the left: a few glass jars on a shelf and a folded drying rack leaning on the wall. On the LEFT: {PAPIK_OUT}; the black zip hoodie worn open over the white tank top, the hoodie sleeves pushed up to the forearms; he is seen from BEHIND, his back to the camera, leaning forward with BOTH forearms flat on the sill, his head turned to the right towards the older man so his tired pale profile shows (dark circles under the brown eyes, the shaved left side of his head towards the camera is NOT visible, we see the right side of his face). On the RIGHT, close beside him, shoulder to shoulder: an older heavy-set man in a worn checkered flannel shirt, seen strictly from BEHIND (his broad back, grey short hair at the nape, his face NOT visible, not even in profile), standing upright; his left forearm rests on the sill, his right hand on the sill in front of him wraps around a glass of tea in an old ornate metal glass holder (podstakannik), steam rising from the glass; an old steel wristwatch on his right wrist, a wedding ring. Exactly two people. Each man has exactly two hands: the young man's two hands on the sill, the older man's two hands as described. No open window sash, nobody outside the glazing, nobody faces the camera. Quiet, tired, close. {HANDS} {NOTEXT}
- avoid: 0.32 0.20 0.13 0.18; 0.85 0.60 0.13 0.17
- shows: ночь на балконе (время суток); телефона мамы в кадре нет — папа рассказывает о нём
- time: night
- phone: none

Разговор на балконе (`parentsBalcony`): все кадры — цепочка от `balcony_dad` (тот же балкон, ночь, тот же свет); папа
лица не показывает никогда. Его спина — место для баблов.

### balcony_dad
Быстрая правка (2026-12-10): remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.
- purpose: застеклённый балкон ночью: папа и он у перил, папа без лица (со спины/руки), стакан чая в подстаканнике
- needs: sink_dishes
- world: irl
- avoid: 0.32 0.20 0.13 0.18; 0.85 0.60 0.13 0.17
- shows: ночь на балконе (время суток); телефона мамы в кадре нет — папа рассказывает о нём
- time: night
- phone: none
- gen: edit balcony_dad_e1
- prompt: {QUICK_EDIT} remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.

### balcony_papik_e1
Он крупно, кусок `balcony_dad`: усталый профиль, смотрит вправо, на отца за кадром.
- purpose: его лицо на балконе: отцовские слова бьют в него; основа «?» и немого пика
- needs: balcony_dad
- gen: closeup balcony_dad 0.14 0.12 0.44 0.62
- world: irl
- refs: docs/characters/owner/papik.png docs/characters/owner/papik-irl-out.png
- prompt: the young man in the open black zip hoodie over a white tank top leans with his forearms on the wide window sill of the night balcony, his head turned to the right, a tired pale profile, brown eyes, dark circles under them, the shaved undercut on the left side of his head, a messy fringe; a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist; the glass jars on the shelf of the left wall, the dark closed glazing behind him. Only what is in the first image, nothing new.
- time: night

### balcony_papik
Быстрая правка (2026-12-10): remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.
- purpose: его лицо на балконе: отцовские слова бьют в него; основа «?» и немого пика
- needs: balcony_dad
- world: irl
- time: night
- gen: edit balcony_papik_e1
- prompt: {QUICK_EDIT} remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.

### balcony_dad_back0
Папина спина крупно, кусок `balcony_dad` (до того, как он отвернулся): место для его баблов, чередуется с кропами `balcony_dad`.
- purpose: папины длинные реплики лежат на его спине; лица нет
- needs: balcony_dad
- gen: closeup balcony_dad 0.42 0.18 0.58 0.82
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: the broad back of the older man in the worn checkered flannel shirt, seen strictly from behind, his grey short hair at the nape, his face NOT visible; his right hand on the wide window sill wraps around the glass of tea in the old ornate metal glass holder, steam rising, an old steel wristwatch on that wrist; the closed balcony glazing and the night yard with the lit panel block behind it; at the left edge a part of the young man's dark hoodie sleeve and hand on the sill. Only what is in the first image, nothing new.
- time: night
- phone: none

### balcony_dad_back
Папина спина крупно после поворота к окну, кусок `balcony_dad_turn`.
- purpose: папины реплики после поворота лежат на его спине; лица нет
- needs: balcony_dad_turn
- gen: closeup balcony_dad_turn 0.42 0.15 0.58 0.85
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: the broad back of the older man in the worn checkered flannel shirt, turned to the balcony glazing, seen from behind, his face NOT visible, his head lowered a little; he holds the glass of tea in the ornate metal glass holder up near his mouth with his right hand, steam rising, the steel wristwatch on that wrist, his left hand on the wide window sill; the night yard with parked cars and the lit panel block behind the glass. Only what is in the first image, nothing new.
- time: night
- phone: none

### balcony_papik_glass_e1
Он у остекления после папиного поворота, кусок `balcony_dad_turn`: профиль, справа тёмное стекло и край папиного плеча.
- purpose: его длинные ответы: справа от лица место для баблов (тёмное стекло)
- needs: balcony_dad_turn
- gen: closeup balcony_dad_turn 0.10 0.10 0.56 0.80
- world: irl
- refs: docs/characters/owner/papik.png docs/characters/owner/papik-irl-out.png
- prompt: the young man in the open black zip hoodie over a white tank top leans with both hands on the wide window sill of the night balcony, his head turned to the right towards the older man, a tired pale profile, brown eyes, dark circles, the shaved undercut on the left side of his head; a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist; the jars on the shelf of the left wall, the dark closed glazing to his right, at the right edge a part of the older man's checkered shoulder. Only what is in the first image, nothing new.
- time: night

### balcony_papik_glass
Быстрая правка (2026-12-10): remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.
- purpose: его длинные ответы: справа от лица место для баблов (тёмное стекло)
- needs: balcony_dad_turn
- world: irl
- time: night
- gen: edit balcony_papik_glass_e1
- prompt: {QUICK_EDIT} remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.

### balcony_papik_q_e1
Манпу «?» над ним (так. остановись.): не понял, куда отец клонит.
- purpose: «так. остановись.» — он не понимает, к чему отец; манпу нарисован, не fx
- needs: balcony_papik
- gen: edit balcony_papik
- world: irl
- refs: docs/characters/owner/papik.png
- prompt: {EDIT_STYLE} Change only this: a big black hand-inked manga question mark symbol floats in the air right above his head, drawn like a mangaka's manpu (thick brush ink, slightly tilted), and his brows lift a little, puzzled, his lips slightly parted: he does not understand what the older man means. His pose, hands, clothes, the sill, the jars, the glazing and the night light stay exactly the same. Exactly one person. No other text, no letters, no speech bubbles, no watermark.
- time: night

### balcony_papik_q
Быстрая правка (2026-12-10): remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.
- purpose: «так. остановись.» — он не понимает, к чему отец; манпу нарисован, не fx
- needs: balcony_papik
- world: irl
- time: night
- gen: edit balcony_papik_q_e1
- prompt: {QUICK_EDIT} remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.

### balcony_papik_lost_e1
Немой пик после «кому ещё не хватит, сын?»: ответа нет.
- purpose: пик сцены, крупная немая панель: отец попал, он потерян
- needs: balcony_papik
- gen: edit balcony_papik
- world: irl
- refs: docs/characters/owner/papik.png
- prompt: {EDIT_STYLE} Change only his face and the mood around him: he has just been hit by the words and is lost — his eyes wide open and unfocused, staring at nothing past the window, small pupils, his lips slightly parted with no words, his shoulders sunk a little lower on the sill; thin vertical manga gloom hatching lines hang in the dark air behind his head. His pose, hands, watch and bracelet, clothes, the sill, the jars, the glazing and the night light stay exactly the same. Exactly one person. {HANDS} {NOTEXT}
- time: night

### balcony_papik_lost
Быстрая правка (2026-12-10): remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.
- purpose: пик сцены, крупная немая панель: отец попал, он потерян
- needs: balcony_papik
- world: irl
- time: night
- gen: edit balcony_papik_lost_e1
- prompt: {QUICK_EDIT} remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.

### balcony_dad_turn_e1
Папа отворачивается к окну со стаканом чая («ты чё, не мужик, что ли?» → «…мы не вечные, сын.»).
- purpose: немая панель: отец отвернулся к стеклу, поднял стакан чая; лица нет
- needs: balcony_dad
- gen: edit balcony_dad
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only the older man on the right: he has turned away from the young man, his whole body now turned further to the right towards the glazing, his left shoulder and broad back towards the young man and the camera, his head lowered a little; he lifts the glass of tea in the metal glass holder in his right hand up to his mouth, the elbow raised, steam rising; his face stays hidden, seen strictly from behind, not even a profile. The young man on the left stays in the same pose and keeps looking at him. Exactly two people, each with exactly two hands: the young man's two hands on the sill, the older man's left hand on the sill and his right hand with the glass. {HANDS} {NOTEXT}
- avoid: 0.32 0.20 0.13 0.18
- time: night
- phone: none

### balcony_dad_turn
Быстрая правка (2026-12-10): remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.
- purpose: немая панель: отец отвернулся к стеклу, поднял стакан чая; лица нет
- needs: balcony_dad
- world: irl
- avoid: 0.32 0.20 0.13 0.18
- time: night
- phone: none
- gen: edit balcony_dad_turn_e1
- prompt: {QUICK_EDIT} remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.

### balcony_thought_kuni
Его мысль на «по-отцовски отношусь к своим проектам.»: облако мысли с хохочущей Куней, вырезка (альфа) — слой в его
панели, кружки облака тянутся вправо вниз, к его голове. Движок не умеет картинку внутри THOUGHT-бабла: облако нарисовано.
- purpose: о каком «проекте» он говорит: смеющаяся Куня в облаке его мысли
- gen: ref cutout, 1024x832
- world: irl
- refs: docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png
- prompt: A single manga THOUGHT BUBBLE drawn in ink, alone on a plain pure white background: one big fluffy cloud-shaped balloon with a bumpy scalloped edge and a clean bold black outline, filling most of the picture, and from its lower-right edge a trail of three small round bubbles with black outlines, each smaller than the last, leading down to the lower-right corner. Inside the cloud, filling it: the catgirl from the references, head and shoulders: long navy-blue hair lighter sky-blue towards the tips, blue cat ears, thin cat whiskers on her cheeks, blue eyes, a black choker with a small gold bell, the black maid dress with short puffy black sleeves with a white frill, a white frilled headband; she is LAUGHING out loud, eyes squeezed shut with joy, mouth wide open with one small fang showing, her ears up; a few small sparkles around her; soft warm colours inside the cloud. Outside the cloud and its three little bubbles everything is pure flat white. Exactly one person. No text, no letters, no logos, no watermark.
- kuni: 0.45 0.40
- time: none

### balcony_thought_kuni_pink
After the cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit balcony_thought_kuni cutout
- world: irl
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her ears keep their blue colour. Everything else stays exactly the same: the cloud, its black outline, the three little bubbles, the pure white background, her laughing face, eyes, clothes.
- kuni: 0.45 0.40
- time: none

### door_container_e1
- purpose: у двери мамины руки суют ему контейнер с котлетами (лица нет): «звони. и фотку пришли!»
- needs: hall_slippers
- gen: edit hall_slippers
- world: irl
- prompt: {EDIT_STYLE} Change only this: the older woman's hands at the right edge now hold out a plastic food container with cutlets inside instead of the slippers, and he has his shoes on, taking it with both hands, a small embarrassed smile; Irina behind him is putting her grey coat on. The mother's face stays out of the frame. Everything else stays the same. {HANDS} {NOTEXT}
- time: evening

### door_container
Быстрая правка (2026-12-10): remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.
- purpose: у двери мамины руки суют ему контейнер с котлетами (лица нет): «звони. и фотку пришли!»
- needs: hall_slippers
- world: irl
- time: evening
- gen: edit door_container_e1
- prompt: {QUICK_EDIT} remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.

### street_night_e1
- purpose: у подъезда ночью: Ирина уходит к остановке, «в субботу в гараже. и не «потом»»
- needs: podezd
- gen: edit podezd
- world: irl
- prompt: {EDIT_STYLE} Change only this: it is later, NIGHT, the sky black-blue, fewer lit windows, the porch lamp on. Irina, now without the cake box, a grey coat buttoned, walks away to the right looking back over her shoulder with a crooked smile and a two-finger salute; he (the only man in the picture, exactly ONE of him, standing where he stood before) holds a plastic food container with cutlets, watching her go; nobody at the door. {HANDS} {NOTEXT}
- time: night

### street_night
Быстрая правка (2026-12-10): remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.
- purpose: у подъезда ночью: Ирина уходит к остановке, «в субботу в гараже. и не «потом»»
- needs: podezd
- world: irl
- time: night
- gen: edit street_night_e1
- prompt: {QUICK_EDIT} remove the dark circles and eye bags under the young man's eyes: clean, even skin under his eyes, the same face otherwise. Keep everything else exactly as it is.

### home_desk
Дома ночью он снова в мире Куни (автор 2026-12-08: после встречи с роднёй он возвращается к Куне): гостиная особняка, тот же кадр,
что прежний `08_hood/home_desk_e1` (основа и для `08_hood/phone_night`).
- purpose: дома ночью, в особняке Куни: контейнер маминых котлет у монитора, он пишет маме сам
- gen: ref, 1216x832
- world: house
- refs: 05_beforeparty/01_invitation/phone_hand_home docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same close-up as the first image, but at NIGHT: his hand holds the smartphone in the living room of the mansion, the fireplace embers glowing low and warm behind, dark windows; on the small table beside him in the frame stands a plastic food container with cutlets. The screen faces the viewer, lit and blank, his thumb typing. Only his forearm with the rolled black sleeve and the silver watch on the LEFT wrist. {IPHONE} {BLANKSCREEN} {HANDS} {NOTEXT}
- screen: 0.40 0.30 0.20 0.55
- screen: 0.280 0.147 0.300 0.536
- time: night

## Дома ночью: он рассказывает Куне (мир Куни)

Та же ночь, после маминых «Ок. Звони.» (`ParentMeet.cpp`, `parentsNight`): он дома, в её мире, — значит, она здесь, в кадре,
а не чат на экране (`docs/STORY.md` «Особняк»: папик пишет — в особняке он рядом; экран телефона с «Kuni~» — там, где его
нет дома: стол у родителей, гараж, Москва). Он — камера, как на `home_desk`: его реплика хвостом за нижний край панели.
Ночь, она для себя — в его рубашке (`docs/characters/kuni/README.md`, «Одежда по сценам»); 💀 угасает — в форме, как
`08_hood/sink_kuni_flat`. Основа всех кадров — `night_kuni`: та же гостиная и тот же свет, что на `home_desk`.

Следующая страница (`parentsNightReveal`, автор 2026-12-11): «откуда ты знаешь?» — её ответы рассказывают ужин так,
будто она слышала его, а он сказал одну строчку. Она отвечает (слова настоящей Куни): он весь ужин наговаривал ей
голосовое под столом (`phone_lap`, чат на коленях показывает запись вживую — посев), и она прослушала его целиком;
доказательство — отправленное «🎙 голосовое, 30:12» в чате на `01_meeting/05_chats/phone` (вставка без слов). Лица
`night_*` здесь второй раз, крупным кадром (`zoom` 1.4, её голова в центре кадра) — тот же розовый близнец у движка.

### night_kuni_e1
Куня в гостиной ночью, в его рубашке: стоит на ковре в нескольких шагах от него и ждёт рассказа об ужине — уши к нему,
лёгкая улыбка, руки спрятаны в длинных рукавах.
- purpose: он дома, в её мире: она пришла и ждёт, что он расскажет (его реплика — с нижнего края, он камера)
- needs: home_desk
- gen: ref, 1216x832
- world: house
- time: night
- refs: home_desk docs/locations/mansion/living.webp docs/characters/kuni/kuni-shirt.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} NIGHT in the living room of the mansion, the same room as in the second image (the white marble fireplace with the tall mirror in a gilded frame above it on the LEFT wall, the old golden velvet sofa on the Persian rug facing it, three tall windows with heavy dark red curtains on the far wall, a dark-wood chest of drawers with a lit candelabra on the RIGHT), and the same warm light as in the first image: a low fire in the fireplace and candles, the windows dark blue with the night. The catgirl of the third and fourth reference images (long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail), dressed for the night exactly as in the third reference image: an oversized black men button-up shirt, buttoned up, the sleeves too long for her arms, the hem at mid-thigh. A medium shot from the waist up: she stands in the centre of the room, turned to the viewer with a small friendly closed-mouth smile, her head tilted a little to one side, her cat ears up, her hands tucked into the long sleeves in front of her, the fireplace glowing on the left behind her, the dark windows behind her shoulders. Exactly one person in the picture. {HANDS} {NOTEXT}
- shows: Куня в его рубашке стоит в гостиной и ждёт, ночь

### night_kuni
Быстрая правка (2026-12-11): her black shirt is buttoned up to the collar, exactly as in the shirt reference of the project: the collar is closed at the throat right under the black choker, no open neckline and no bare chest, the same buttons; her face, hair, ears, hands, pose, the living room and the light stay exactly as they are.
- purpose: он дома, в её мире: она пришла и ждёт, что он расскажет (его реплика — с нижнего края, он камера)
- needs: home_desk
- world: house
- time: night
- shows: Куня в его рубашке стоит в гостиной и ждёт, ночь
- avoid: 0.435 0.18 0.11 0.21
- kuni: 0.485 0.295
- gen: edit night_kuni_e1
- prompt: {QUICK_EDIT} her black shirt is buttoned up to the collar, exactly as in the shirt reference of the project: the collar is closed at the throat right under the black choker, no open neckline and no bare chest, the same buttons; her face, hair, ears, hands, pose, the living room and the light stay exactly as they are.

### night_kuni_pink
After the cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit night_kuni
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of her long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the living room, the light.

### night_kuni_grin
Куня хохочет над его рассказом: глаза сощурены от смеха, широкая улыбка с клыком, рукав у рта.
- purpose: её первый ответ на маршрутах без названной девушки и с «Куни»: «лол, ты тогда слился…», «а я говорила — отец твой зассал»
- needs: home_desk
- gen: edit night_kuni
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only her face, ears and tail: she bursts out laughing at what he said — her eyes squeezed shut with mirth, a wide open grin showing the small fang, a light blush, one sleeve-covered hand raised to her mouth, her cat ears up and happy, her tail lifted in a curl. The same shirt, the same room, the same light and camera. Exactly one person. {HANDS} {NOTEXT}
- shows: Куня смеётся, рот открыт
- avoid: 0.42 0.18 0.11 0.24
- kuni: 0.473 0.294
### night_kuni_grin_pink
After the cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit night_kuni_grin
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of her long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the living room, the light.
### night_kuni_yell
Куня кричит на него, обиженная: подалась вперёд, рот открыт, уши прижаты, палец из рукава указывает на него; манпу-жилка.
- purpose: её первый ответ, когда маме названа другая: «ну ниче себе ты на меня москвичку променял…» (Ника), «МЭЙ??? БЛЯТЬ…» (Мэй)
- needs: home_desk
- gen: edit night_kuni
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only her: she yells at him, hurt and jealous — leaning forward towards the viewer, her mouth wide OPEN in a shout, her brows knotted, her eyes glaring, her cat ears flattened back, her tail lashed to the side; one arm thrust out towards the viewer with a finger poking out of the long sleeve and pointing at him; a small red manga anger-vein mark (cross-shaped popping vein symbol) floats by her temple. The same shirt, the same room, the same light and camera. Exactly one person. {HANDS} {NOTEXT}
- shows: Куня кричит, рот открыт, уши прижаты, жилка
- avoid: 0.41 0.19 0.11 0.21; 0.52 0.18 0.04 0.06; 0.60 0.41 0.10 0.16
- kuni: 0.470 0.307
### night_kuni_yell_pink
After the cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit night_kuni_yell
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of her long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the living room, the light.
### night_kuni_smirk
Куня отвечает сладким ядом: руки скрещены под рукавами, прищур, натянутая улыбка.
- purpose: её второй ответ, когда маме названа другая: «…будете расписываться или сразу детей?» (Ника), «а если серьёзно — она хоть существует?…» (Мэй); «скинуть ей мои сиськи?» (Куни)
- needs: home_desk
- gen: edit night_kuni
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only her face, ears and pose: her arms crossed under the long sleeves, her weight on one leg, she gives him a slow sweet-poison smile with narrowed half-closed eyes, one brow arched, one ear twitching sideways, her tail raised in a hook. The same shirt, the same room, the same light and camera. Exactly one person. {HANDS} {NOTEXT}
- shows: Куня ухмыляется, прищур
- avoid: 0.415 0.19 0.11 0.20; 0.45 0.41 0.09 0.10
- kuni: 0.469 0.288
### night_kuni_smirk_pink
After the cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit night_kuni_smirk
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of her long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the living room, the light.
### night_kuni_flat
💀 угасает (`fading(L)`): на смене и ночью — в форме, стоит прямо, руки сложены, вежливое пустое лицо.
- purpose: «поняла. ну, вы сами решили, что им говорить…» / «надеюсь, вечер прошёл нормально. отдыхайте.» — сервис вместо тепла
- needs: home_desk
- gen: ref, 1216x832
- world: house
- time: night
- refs: night_kuni docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} The same living room at NIGHT, the same camera, framing and the same warm fire and candle light as in the first image. {KUNI} (second image for the uniform, third for the face) stands upright in the middle of the room facing the viewer, NOT leaning, a medium shot from the waist up, her hands folded in front of the white apron, like a servant waiting for an order; a polite, empty, flat face, no smile, her cat ears lowered to the sides, her tail hanging straight down. She looks at the viewer. Exactly one person, no man in the frame. {HANDS} {NOTEXT}
- shows: Куня в форме, руки сложены, пустое лицо
- avoid: 0.445 0.18 0.11 0.20; 0.39 0.42 0.08 0.10
- kuni: 0.502 0.288
### night_kuni_flat_pink
After the cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit night_kuni_flat
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of her long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the living room, the light.
### night_kuni_flat_close
💀 угасает: её пустое лицо крупно — второй ответ, «отдыхайте.»
- purpose: её второй ответ на службе: вежливое пустое лицо крупно, «надеюсь, вечер прошёл нормально. отдыхайте.»
- needs: night_kuni_flat
- gen: closeup night_kuni_flat 0.33 0.04 0.40 0.46
- world: house
- time: night
- prompt: Close-up of the same moment as the first image, only what is in it, nothing new: the catgirl maid's face and shoulders, her hands folded in front of the white apron at the bottom of the frame, a polite empty face, no smile, her cat ears lowered to the sides, the same warm fire and candle light. {HANDS} {NOTEXT}
- shows: её пустое лицо крупно
- avoid: 0.32 0.28 0.33 0.42
- kuni: 0.485 0.52

### night_kuni_flat_close_pink
After the cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit night_kuni_flat_close
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of her long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the living room, the light.

### balcony_papik_talk
Он говорит, умоляюще: рот открыт («пап…», «послушай…»).
- purpose: его реплики-просьбы: видно, что он говорит
- needs: balcony_dad
- gen: edit balcony_papik
- world: irl
- refs: docs/characters/owner/papik.png
- shows: открытый рот
- prompt: {EDIT_STYLE} Change only his face: he is speaking to the older man: his mouth is OPEN mid-word, lips parted so the teeth show a little, his brows pulled up and together in the middle, pleading and uneasy, his eyes on the older man. His pose, hands, watch and bracelet, clothes, the sill, the jars, the glazing and the night light stay exactly the same. No dark circles under his eyes. Exactly one person. No text, no letters, no speech bubbles, no watermark.
- time: night

### balcony_papik_edge
Он говорит, обороняясь: рот открыт («я никого не жду», «деньги бережём»).
- purpose: его оборонительные реплики: рот открыт, челюсть напряжена
- needs: balcony_dad
- gen: edit balcony_papik
- world: irl
- refs: docs/characters/owner/papik.png
- shows: открытый рот
- prompt: {EDIT_STYLE} Change only his face: he is speaking back, defensive: his mouth is OPEN mid-sentence, the lower teeth showing, the jaw tense, one brow lowered, a tired stubborn look at the older man. His pose, hands, watch and bracelet, clothes, the sill, the jars, the glazing and the night light stay exactly the same. No dark circles under his eyes. Exactly one person. No text, no letters, no speech bubbles, no watermark.
- time: night

### balcony_glass_talk
После поворота отца: он объясняет, рот открыт («дело в том, что…»).
- purpose: его длинная речь: рот открыт, серьёзный взгляд
- needs: balcony_dad_turn
- gen: edit balcony_papik_glass
- world: irl
- refs: docs/characters/owner/papik.png
- shows: открытый рот
- prompt: {EDIT_STYLE} Change only his face: he is explaining something to the older man: his mouth is OPEN mid-sentence, lips parted, the teeth showing a little, his brows raised earnestly, his eyes on the older man. His pose, hands, watch and bracelet, clothes, the sill, the jars, the glazing and the night light stay exactly the same. No dark circles under his eyes. Exactly one person. No text, no letters, no speech bubbles, no watermark.
- time: night

### balcony_glass_firm
После поворота отца: спокойно и твёрдо, рот открыт («я знаю. и я тебе верю»).
- purpose: его твёрдые реплики: рот открыт, взгляд прямой
- needs: balcony_dad_turn
- gen: edit balcony_papik_glass
- world: irl
- refs: docs/characters/owner/papik.png
- shows: открытый рот
- prompt: {EDIT_STYLE} Change only his face: he is speaking calmly and firmly: his mouth is OPEN, lips parted around a word, his brows level, his eyes steady on the older man, a quiet serious look. His pose, hands, watch and bracelet, clothes, the sill, the jars, the glazing and the night light stay exactly the same. No dark circles under his eyes. Exactly one person. No text, no letters, no speech bubbles, no watermark.
- time: night

### balcony_dad_turn_son
Папа оборачивается к сыну после «…у тебя просто не было выбора.» — окрик «ты что? мы с твоей мамой…»: та же камера, что
`balcony_dad_back` (спина крупно), корпус и голова рывком влево, к Папику за кадром: затылок и правое ухо, лицо
по-прежнему не видно. Левая рука сорвалась с подоконника в кулак, стакан опущен, пар тянется дугой, за головой и плечом —
линии поворота (выбор автора из трёх проб, 2026-12-11). Модель рвётся либо не поворачивать голову (смотрит на стекло),
либо показывать её в три четверти — годный кадр выбран из проб.
- purpose: окрик отца: он рывком повернулся к сыну — корпус и затылок развёрнуты влево, кулак; лица нет
- needs: balcony_dad_turn
- gen: edit balcony_dad_back
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only the older man, nothing else. He has just whipped round towards the young man, who stands off the frame to the LEFT: his broad shoulders are twisted to the left, his right shoulder swung towards the camera and his left shoulder turned away; his head is snapped hard to the left, the chin towards his left shoulder, so that the back of his head and his right ear face the camera: the short grey hair, the nape, the neck tendons taut. He is still seen strictly from BEHIND: his face stays hidden, turned away from the camera — no eye, no nose, no mouth, not even in profile. His right hand has come down from his mouth and holds the glass of tea in the ornate metal glass holder low out to his right side, the steam trailing behind it in a long curved arc; his left hand has lifted off the sill, half clenched into a fist. Two or three thin black manga motion arcs behind his head and right shoulder: the trail of the sharp turn. Keep the balcony glazing, the night yard with the lit panel block, the wide sill, the light and the young man's hand at the left edge exactly as they are. Exactly one older man, with exactly two hands: the right one with the glass, the left one in a fist. {HANDS} {NOTEXT}
- time: night
- phone: none
