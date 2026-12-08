# Арт: 05_beforeparty/09_parents

Картинки: `data/img/05_beforeparty/09_parents/`, сцены: `story/src/story/05_beforeparty/09_parents/`, список id: `story/src/story/05_beforeparty/09_parents/Images.h`.
Формат — `docs/art/README.md`. Глава «Глава 13. Родители» — ветка без мастерской вместо «Капота» (`05_beforeparty/08_hood`).

**Реальный мир** (автор 2026-12-08): ужин у родителей (`docs/locations/parents`), Папик в IRL-образе `{PAPIK_OUT}`
(`docs/characters/owner/papik-irl-out.png`, лицо — `papik.png`): чёрное худи на молнии нараспашку поверх белой майки,
тёмно-серые джинсы; у родителей рукава худи поддёрнуты до локтя, на ногах после прихожей — клетчатые тапочки. Ирина —
`{IRINA}` в офисном (`{IRINA_OFFICE}`, за столом — кремовая блузка). Родители в кадре не появляются (голос мамы,
руки, тарелки, газета папы). Кадры с ним перерисованы правкой прежних (`<id>_e1` — прежний кадр с грёзным Папиком в
`art/base/`, основа правки): композиция, Ирина, свет и место те же. Дома ночью (`home_desk`) — его реальная квартира,
как `06_homebody/desk_night` (правка `08_hood/home_desk_e1`, кадра в гостиной особняка, от которого и `08_hood/phone_night`).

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

### podezd
Он в IRL-образе (правка `podezd_e1`): худи нараспашку, белая майка, джинсы.
- purpose: новое место (дом родителей) с первого кадра; Ирина вживую — в офисном, с коробкой торта
- gen: edit podezd_e1
- world: irl
- refs: docs/characters/owner/papik-irl-out.png docs/characters/owner/papik.png
- prompt: {EDIT_STYLE} Redraw only the young man on the left as the real-life version of the same man (the second image for his clothes and body, the third image for his face): {PAPIK_OUT}; the black zip hoodie worn open over the white tank top, black sneakers; his face younger, paler and more tired than in the first image, dark circles under the brown eyes, the same dark chestnut hair with the shaved left side. Keep his place, size, pose (walking up with his hands in his pockets) and direction exactly. Keep Irina, the cake box, the porch, the building, the leaves and the evening light exactly as they are. Exactly one young man. {HANDS} {NOTEXT}
- avoid: 0.55 0.15 0.20 0.45; 0.15 0.20 0.18 0.45
- time: evening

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

### hall_slippers
Он в IRL-образе (правка `hall_slippers_e1`).
- needs: podezd
- gen: edit hall_slippers_e1
- world: irl
- refs: docs/characters/owner/papik-irl-out.png docs/characters/owner/papik.png
- prompt: {EDIT_STYLE} Redraw only the young man standing in the middle as the real-life version of the same man (the second image for his clothes and body, the third image for his face): {PAPIK_OUT}; the black zip hoodie worn open over the white tank top, the hoodie sleeves pushed up to the forearms; his face younger, paler and more tired than in the first image, dark circles under the brown eyes, the same dark chestnut hair with the shaved left side; black sneakers. Keep his place, size and pose (just inside the door, looking down at the slippers, awkward) exactly. Keep Irina hanging up her grey coat, the older woman's hands and cardigan sleeve holding out the checkered slippers, the hallway and the warm light exactly as they are. Exactly one young man. {HANDS} {NOTEXT}
- purpose: прихожая родителей: мамины руки протягивают ему тапочки (мама без лица); Ирина уже снимает пальто
- avoid: 0.25 0.10 0.20 0.45; 0.55 0.05 0.18 0.40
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

### table
Он в IRL-образе (правка `table_e1`).
- needs: hall_slippers
- gen: edit table_e1
- world: irl
- refs: docs/characters/owner/papik-irl-out.png docs/characters/owner/papik.png
- prompt: {EDIT_STYLE} Redraw only the young man sitting at the table on the left as the real-life version of the same man (the second image for his clothes and body, the third image for his face): {PAPIK_OUT}; the black zip hoodie worn open over the white tank top, the hoodie sleeves pushed up to the forearms; his face younger, paler and more tired than in the first image, dark circles under the brown eyes, the same dark chestnut hair with the shaved left side. Keep his place, size and pose exactly. Keep Irina in her cream blouse, the parents' hands, the newspaper and glasses, the food, the oilcloth, the kitchen and the warm lamp light exactly as they are. Exactly one young man. {HANDS} {NOTEXT}
- purpose: кухня родителей: стол, он и Ирина; мама (руки с тарелкой) и папа (газета, руки) без лиц
- avoid: 0.10 0.25 0.22 0.40; 0.62 0.25 0.22 0.40
- time: evening

### papik_table
- purpose: его лицо за столом: мамины вопросы бьют в него
- needs: table
- gen: closeup table 0.05 0.20 0.40 0.55
- world: irl
- prompt: Close-up of the young man of the first image, only what is in it, nothing new: his face and shoulders in the warm lamp light, a fork in his hand, a strained awkward smile, a small drop of sweat at his temple. The real-life version of him: {PAPIK_OUT}; the black zip hoodie worn open over the white tank top, the sleeves pushed up; pale tired face with dark circles under the eyes, exactly as in the first image. {NOTEXT}
- time: evening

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
- purpose: под столом в его руке жужжит телефон: Kuni~
- screen: 0.40 0.25 0.20 0.55
- screen: 0.408 0.175 0.176 0.494 -9.5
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

### old_room
Он в IRL-образе (правка `old_room_e1`).
- needs: table
- gen: edit old_room_e1
- world: irl
- refs: docs/characters/owner/papik-irl-out.png docs/characters/owner/papik.png
- prompt: {EDIT_STYLE} Redraw only the young man standing at the shelf as the real-life version of the same man (the second image for his clothes and body, the third image for his face): {PAPIK_OUT}; the black zip hoodie worn open over the white tank top, the hoodie sleeves pushed up to the forearms; his face younger, paler and more tired than in the first image, dark circles under the brown eyes, the same dark chestnut hair with the shaved left side; grey checkered house slippers. Keep his place, size and pose (holding the turquoise model car in his hands, looking at it) exactly. Keep Irina leaning on the doorframe, the room, the posters, the model car and the warm light exactly as they are. Exactly one young man. {HANDS} {NOTEXT}
- purpose: его старая комната у родителей: всё как было, на полке модель американца 60-х с некрашеным капотом
- avoid: 0.55 0.15 0.20 0.45; 0.10 0.10 0.20 0.45
- time: evening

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

### sink_dishes
Он в IRL-образе (правка `sink_dishes_e1`).
- needs: table
- gen: edit sink_dishes_e1
- world: irl
- refs: docs/characters/owner/papik-irl-out.png docs/characters/owner/papik.png
- prompt: {EDIT_STYLE} Redraw only the young man on the right drying a plate as the real-life version of the same man (the second image for his clothes and body, the third image for his face): {PAPIK_OUT}; the black zip hoodie worn open over the white tank top, the hoodie sleeves pushed up to the forearms; his face younger, paler and more tired than in the first image, dark circles under the brown eyes, the same dark chestnut hair with the shaved left side. Keep his place, size and pose (drying a plate with the checkered towel, listening) exactly. Keep Irina washing a plate at the sink, the steam, the plates, the stove, the kitchen and the warm light exactly as they are. Exactly one young man. {HANDS} {NOTEXT}
- purpose: после ужина они моют посуду вдвоём: она моет, он вытирает — разговор сестры
- avoid: 0.20 0.10 0.20 0.40; 0.50 0.10 0.20 0.40
- time: evening

### balcony_dad_e1
- purpose: застеклённый балкон ночью: папа и он у перил, папа без лица (со спины/руки), стакан чая в подстаканнике
- needs: sink_dishes
- gen: ref, 1216x832
- world: house
- refs: docs/locations/parents/kitchen.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} A narrow old glazed balcony of the same panel-block flat at NIGHT: wooden-framed windows, jars and a folded drying rack, a dim warm light from the kitchen door behind, the lit windows of the panel block opposite and dark blue sky. Seen from behind at a slight angle: on the LEFT {PAPIK} leans his forearms on the rail, looking out; on the RIGHT an older heavy-set man in a worn checkered flannel shirt, seen strictly from BEHIND (only his back, grey short hair at the nape and shoulders, his face NOT visible), holds a glass of tea in an old metal glass holder on the rail with his big hand, an old steel wristwatch and a wedding ring. Quiet. {HANDS} {NOTEXT}
- avoid: 0.10 0.10 0.30 0.45
- shows: ночь на балконе (время суток); телефона мамы в кадре нет — папа рассказывает о нём
- time: night
- phone: none

### balcony_dad
Он в IRL-образе (правка `balcony_dad_e1`).
- needs: sink_dishes
- gen: edit balcony_dad_e1
- world: irl
- refs: docs/characters/owner/papik-irl-out.png docs/characters/owner/papik.png
- prompt: {EDIT_STYLE} Redraw only the young man on the left as the real-life version of the same man (the second image for his clothes and body, the third image for his face): {PAPIK_OUT}; the black zip hoodie worn open over the white tank top, the hoodie sleeves pushed up to the forearms; his face younger, paler and more tired than in the first image, dark circles under the brown eyes, the same dark chestnut hair with the shaved left side. Keep his place, size and pose (leaning his forearms on the rail, looking out) exactly. Keep the older man seen from behind with the glass of tea, the balcony, the windows and the night light exactly as they are. Exactly one young man. {HANDS} {NOTEXT}
- purpose: застеклённый балкон ночью: папа и он у перил, папа без лица (со спины/руки), стакан чая в подстаканнике
- avoid: 0.10 0.10 0.30 0.45
- shows: ночь на балконе (время суток); телефона мамы в кадре нет — папа рассказывает о нём
- time: night
- phone: none

### door_container
- purpose: у двери мамины руки суют ему контейнер с котлетами (лица нет): «звони. и фотку пришли!»
- needs: hall_slippers
- gen: edit hall_slippers
- world: irl
- prompt: {EDIT_STYLE} Change only this: the older woman's hands at the right edge now hold out a plastic food container with cutlets inside instead of the slippers, and he has his shoes on, taking it with both hands, a small embarrassed smile; Irina behind him is putting her grey coat on. The mother's face stays out of the frame. Everything else stays the same. {HANDS} {NOTEXT}
- time: evening

### street_night
- purpose: у подъезда ночью: Ирина уходит к остановке, «в субботу в гараже. и не «потом»»
- needs: podezd
- gen: edit podezd
- world: irl
- prompt: {EDIT_STYLE} Change only this: it is later, NIGHT, the sky black-blue, fewer lit windows, the porch lamp on. Irina, now without the cake box, a grey coat buttoned, walks away to the right looking back over her shoulder with a crooked smile and a two-finger salute; he (the only man in the picture, exactly ONE of him, standing where he stood before) holds a plastic food container with cutlets, watching her go; nobody at the door. {HANDS} {NOTEXT}
- time: night

### home_desk
Его реальная квартира ночью (правка `home_desk_e1`, прежнего кадра в гостиной особняка): телефон и руки те же.
- gen: edit 05_beforeparty/08_hood/home_desk_e1
- world: irl
- refs: 05_beforeparty/06_homebody/desk_night docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Keep the phone, its lit blank screen, both hands, the fingers, the silver watch on his LEFT wrist and the camera exactly as they are. Change only this: it is his small modern real-life flat at night (the room of the second image), not a mansion: no fireplace, no candles, no old windows; behind the phone his dark desk with the black keyboard and the blue glow of the monitor and the PC fans, a dark window. The plastic food container with cutlets now stands on the desk next to the keyboard. His sleeves are the black zip-hoodie sleeves pushed up to the forearms (no shirt sleeves); add a very thin delicate gold chain bracelet on the RIGHT wrist of the typing hand. {IPHONE} {BLANKSCREEN} {HANDS} {NOTEXT}
- purpose: дома ночью, в его реальной квартире: контейнер маминых котлет у клавиатуры, он пишет маме сам
- screen: 0.40 0.30 0.20 0.55
- screen: 0.280 0.147 0.300 0.536
- time: night
