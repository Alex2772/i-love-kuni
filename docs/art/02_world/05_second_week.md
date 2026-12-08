# Арт: 02_world/05_second_week

Картинки: `data/img/02_world/05_second_week/`, сцены: `story/src/story/02_world/05_second_week/`, список id: `story/src/story/02_world/05_second_week/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch4.md`, `ch5.md`, `edge.md`.

Из `ch4.md`:

Сон, XXI век в особняке в стиле XVIII века. Утро и вечер в доме — тёплый свет, дождь за окнами; мастерская — холодные
лампы; машина — серый пасмурный вечер. Формат — `docs/art/README.md`. Картинки: `data/img/02_world/05_second_week/`, `art/base/02_world/05_second_week/`.
Сцены — `story/src/story/02_world/05_second_week/`, сюжет — `docs/chapters/04-mei.md`.

Мэй рисуется как живой человек только на созвоне (`ch4_mei_call`); в остальное время это тёплое «живое» фото профиля на экране телефона, не каталог (`docs/characters/mei/README.md`). Экраны пустые, текст
(переписка, заметки) рисует движок через `screen()`.

Из `ch5.md`:

Сон, особняк. Дни в доме: тёплый свет, дождь за окнами; ночи: лампы и свечи. Мастерская: холодные лампы. POV Папика,
фансервис — целомудренная камера (ванная: пар, он на коленях спиной к зрителю, она одетая). Формат — `docs/art/README.md`.
Картинки: `data/img/02_world/05_second_week/`. Сцены — `story/src/story/02_world/05_second_week/`, сюжет — `docs/chapters/05-locked-room.md`.
Все экраны и записки пустые, текст рисует движок. Веры в кадре нет, только предметы (`docs/characters/vera/README.md`).

Из `edge.md`:

Смешанная глава (`docs/chapters/05n-edge.md`): VN-части Куни (лупхол) и манга-части папика (его хороший день)
нарезаны друг между другом. Сцены — `story/src/story/02_world/05_second_week/`. Формат — `docs/art/README.md`.

**Нового почти нет** (так задумано): фоны особняка, детская, пустые лица и Оракул берутся из готового арта
(`ch1`, `inv1`, `inv4`, `prologue`), глитчи делает движок (`Fx::SHAKE`, `Fx::GLITCH`) и img2img поверх тех же картинок.

кадры подключены (см. «Где что стоит» в конце).
Одежда Куни — короткие рукава-фонарики с белой оборкой, предплечья голые, без манжет.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK: the slim young man from the reference (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, brown eyes, tired calm face; black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, a thin plain gold chain necklace with NO pendant, a silver steel wristwatch on his LEFT wrist, a very thin delicate gold chain bracelet on his RIGHT wrist, black trousers
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; sleeveless black maid dress (bare arms, no sleeves, no cuffs) with a black bow, white frilled apron, white frilled headband, black stockings
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible
- define IRINA: Irina, a 31-year-old woman, exactly the woman of the Irina reference images (docs/characters/irina): dark chestnut-brown hair with the LEFT temple cleanly shaved (a very short buzzed undercut on her left side, the scalp visible, a crisp edge), the rest of the hair swept over to her right side and braided into one long loose braid hanging over her right shoulder down to her chest, no grey hair, no glasses, a small stud earring, brown eyes, straight nose and brows, light shadows under the eyes, a calm wry half-smile
- define IRINA_WORK: burnt-orange work coveralls with the sleeves rolled up over a light t-shirt, small paint specks, worn grey sneakers, no respirator anywhere on her

## 4.1 Мэй

### mei_profile
- gen: ref, 832x1216
- time: day
- refs: 01_meeting/05_chats/phone docs/characters/mei/mei-full.png
- prompt: {EDIT_STYLE} The first image is the base: keep the hand, the wristwatch, the phone, its position and the blurred room behind exactly as they are. Only the phone screen changes: it now shows a warm candid snapshot of exactly the woman from the second image (the same face, the same straight black hair, now worn loose over one shoulder), sitting by a bright window with a cup of tea and a few fashion sketches on the sill, looking at the camera with a small relaxed smile, soft natural daylight, a slightly crooked casual framing like a real photo taken by a friend. She wears a simple cream knit top. The photo fills the whole screen edge to edge. It must read as a normal friendly profile photo on a phone, not a catalogue or stock picture. No interface, no icons, no text on the screen. {NOTEXT} {IPHONE}
- avoid: 0.28 0.16 0.44 0.66
- screen: 0.36 0.37 0.285 0.265

## 5.3 Вера

### phone
- gen: ref, 832x1216
- time: night
- refs: docs/characters/owner/papik-dream-full.png docs/locations/mansion/guest_vera.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up of a man's LEFT hand (the silver steel wristwatch on his left wrist, the rolled black sleeve) holding a modern black smartphone upright, screen facing the viewer, in the dim dusty-rose guest room, candlelight. {HANDS} The phone screen is completely blank, plain flat dark grey, nothing on it. The phone takes the middle two thirds of the frame height and stands straight. {NOTEXT} {IPHONE}
- screen: 0.49 0.21 0.31 0.455
- avoid: 0.47 0.18 0.36 0.52

## 5.4 Выгорание

### laptop_night
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/study.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Night in the study from the first image: only the cold glow of a laptop on the desk lights the dark panelled room, the arched windows with rain behind. {PAPIK} sits hunched at the laptop in the second image's clothes, seen from the side and slightly behind, dark circles under his eyes, a cold cup beside the laptop. The laptop screen is completely blank, plain flat grey-blue, nothing on it. {HANDS} {NOTEXT}
- screen: 0.45 0.32 0.30 0.28
- avoid: 0.30 0.20 0.40 0.55; 0.56 0.37 0.09 0.12
- papik: 0.60 0.43

### laptop_night_shoulder
5.6б «Ника: смотрим вместе»: лента роликов на его ноутбуке из-за его плеча. `laptop_night` сбоку стоял тут на третьей
странице подряд (две страницы звонка Ники перед этим; story/tests/layout/RepeatedFrameTest.cpp).
- gen: edit laptop_night
- refs: docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} New camera: an over-the-shoulder shot from behind and slightly to the left of the same man of the first image, at the same desk in the same dark study at night. In the left foreground, a little out of focus, his shoulder in the black shirt, the back of his head with the dark chestnut-brown hair (undercut on his left side) and the edge of his cheek: he leans back in the chair, relaxed, and the corner of his mouth is lifted in a small easy smile. In the middle and right of the frame the same laptop stands on the desk facing us straight on, its screen a completely blank, plain flat evenly lit grey-blue rectangle, nothing on it, no interface; the same paper coffee cup beside it, the arched window with rain behind it. The cold glow of the screen is the only light. {NOTEXT}
- time: night
- purpose: он смотрит ролики с Никой и улыбается
- papik: 0.20 0.35
- screen: 0.561 0.531 0.293 0.261
- avoid: 0.561 0.531 0.293 0.261; 0.10 0.15 0.22 0.40

### laptop_feed
5.6б «Ника: смотрим вместе»: тот же кадр из-за плеча, камера ближе, ноутбук на две трети кадра: на экране три превью
каналов с названиями (`ScreenKind::VIDEOS`), их читают до выбора (автор: «чтобы это все видно было»).
- gen: edit laptop_night_shoulder
- refs: docs/characters/owner/papik-dream-full.png
- frozen: выбран автором из 4 вариантов (2026-11-30)
- prompt: {EDIT_STYLE} Change only the camera: it moves closer over his shoulder, so the laptop becomes much larger. In the left foreground, a little out of focus, his shoulder in the black shirt, the back of his head with the dark chestnut-brown hair (undercut on his left side) and the edge of his cheek with the corner of his mouth lifted in a small easy smile; he leans back, relaxed. The open laptop now fills most of the right two thirds of the frame, seen almost straight on, its screen a large completely blank, plain flat evenly lit grey-blue rectangle taking about half the width and more than half the height of the whole image, nothing on it, no interface. The edge of the paper coffee cup at the bottom right, a hint of the arched rainy window at the top. The cold glow of the screen is the only light. {NOTEXT}
- time: night
- purpose: он выбирает, что смотреть с Никой, и улыбается
- papik: 0.20 0.45
- screen: 0.341 0.148 0.613 0.723
- avoid: 0.341 0.148 0.613 0.723; 0.10 0.25 0.22 0.45

### yt_fails
Превью «+100400» / FailNavy на экране `laptop_feed` (канон: `docs/characters/youtubers`). Не панель.
- gen: text, 1376x768
- frozen: выбрано автором из 3 вариантов (2026-11-30)
- time: none
- prompt: Anime style YouTube video thumbnail, 16:9, loud oversaturated clickbait look, thick outlines, bold colors. NO readable text, no letters, no logos, no channel names anywhere. Dumb meme compilation thumbnail: a confused anime guy with a bucket stuck on his head, arms flailing, a goose chasing him, glowing red outline around him, a red arrow, cartoon sweat drops and speed lines, garish pink and yellow gradient background.

### yt_bunker
Превью «Ваня Бластер» / Steve1990MREInfo (канон: `docs/characters/youtubers`). Не панель.
- gen: text, 1376x768
- frozen: выбрано автором из 3 вариантов, иероглифы с ящиков убраны правкой (2026-11-30)
- time: none
- prompt: Anime style YouTube video thumbnail, 16:9, loud oversaturated clickbait look, thick outlines, bold colors. NO readable text, no letters, no logos, no channel names anywhere. Bunker food review: split image, left side a heavy steel bunker hatch and stacks of old green ration crates, right side a man mid-bite with eyes bulging and cheeks puffed, tiny green stink lines rising from the open can, red arrow pointing at the can.

### yt_horror
Превью «лучшийфнафер31» / Sparkiplier: летсплейщик и сова-аниматроник (канон: `docs/characters/youtubers`). Не панель.
- gen: text, 1376x768
- frozen: выбрано автором из 6 вариантов, медведи отброшены как слишком похожие на FNAF (2026-11-30)
- time: none
- prompt: Anime style YouTube video thumbnail, 16:9, loud oversaturated clickbait look, thick outlines, bold colors. Absolutely NO text, no letters, no sound-effect words, no logos anywhere. The monster is an ORIGINAL design: no bear, no rabbit, no fox, no chicken, no cat, no top hat, no bow tie, no microphone, not from Five Nights at Freddy's or any existing game. Horror game let's-play: a young gamer with headphones screaming in terror, hair standing up, while behind his monitor a broken theme-park mascot animatronic OWL looms out of the dark: cracked white plastic face, huge round camera-lens eyes glowing green, head twisted 180 degrees, beak open showing gears, torn felt feathers. Both screaming. Green and black palette.

### laptop_night_laugh
5.8б «+100400»: он ржёт над гусём с ножом (автор: «вперемешку кадры из видоса и реакции Папика и Ники»).
- gen: edit laptop_night
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base: keep the dark study at night, the arched rainy windows, the desk, the laptop with its blank glowing grey-blue screen, the cold cup, the light, the camera and the framing exactly as they are. Change only the man (the face and hair of the second image, black shirt with rolled sleeves): he laughs out loud at the screen, head tipped back, eyes squeezed shut, mouth wide open in a helpless honest laugh, one hand pressed to his forehead, shoulders shaking; the tired dark circles under his eyes stay. {HANDS} {NOTEXT}
- time: night
- purpose: он смеётся в голос
- avoid: 0.36 0.18 0.30 0.62; 0.40 0.20 0.18 0.22
- papik: 0.50 0.30

### yt_host
5.8б «+100400»: интро выпуска на весь экран созвона, ведущий на тигровом фоне (как у +100500, сам ведущий свой, не похож на реального). Канон канала: `docs/characters/youtubers`.
- gen: ref, 1216x832
- time: none
- refs: docs/characters/youtubers/thumb-fails.png
- prompt: New panel for the same anime manga. {STYLE} The whole frame is a frame of a comedy YouTube show intro, seen straight on as the video itself: an ORIGINAL anime host, a lanky man about thirty with a messy bleached-blond mullet, sunglasses pushed up on his head, a loud orange Hawaiian shirt open over a white tank top, stands in front of a backdrop wall hung with loud orange-and-black TIGER STRIPE fabric, flat bright studio light. He leans toward the camera with a wide showman grin, one hand pointing straight at the viewer, the other hand raised with one finger up as if announcing a number. Waist-up medium shot, he is on the right half of the frame, the left half is the empty tiger-stripe backdrop. The loud clickbait colours of the first image, but drawn as a manga panel. {HANDS} {NOTEXT}
- purpose: ведущий объявляет пятое место: гусь с ножом
- avoid: 0.46 0.02 0.54 0.98; 0.58 0.08 0.20 0.36
- host: 0.68 0.28

### yt_host_wince
5.8б «+100400»: ведущий между кадрами видео комментирует гуся (автор: «комментарии от ведущего на тигровом фоне»). Он СЛЕВА: как у +100500, в каждой вставке ведущий стоит в кадре по-другому (автор 2026-11-30).
- gen: edit yt_host
- time: none
- prompt: {EDIT_STYLE} The first image fixes the tiger-stripe backdrop, the flat studio light, the host (bleached-blond mullet, sunglasses pushed up on his head, the orange Hawaiian shirt with tigers over the white tank top) and the art style. New camera set-up: the host now stands in the LEFT half of the frame, his body turned slightly to the right, and the whole RIGHT half of the frame is the empty tiger-stripe backdrop. He grimaces in mock worry, eyebrows up, teeth clenched in a wide awkward grin, his RIGHT hand pressed flat to his cheek, his LEFT hand held up beside his shoulder with the palm out as if saying «wait, wait». He has exactly TWO arms and two hands, no third hand anywhere. Waist-up medium shot. {HANDS} {NOTEXT}
- purpose: ведущий: у гуся план, у мужика ведро
- avoid: 0.00 0.02 0.54 0.98; 0.20 0.08 0.22 0.36
- host: 0.32 0.28

### yt_host_laugh
5.8б «+100400»: ведущий после стоп-кадра, ржёт и уводит в рекламу.
- gen: edit yt_host
- time: none
- prompt: {EDIT_STYLE} The first image is the base: keep the tiger-stripe backdrop, the flat studio light, the same host (bleached-blond mullet, sunglasses pushed up on his head, the orange Hawaiian shirt with tigers over the white tank top), the camera and the framing exactly as they are. Change only his pose and face: he is doubled over with laughter, eyes squeezed shut, mouth wide open, tears of laughter at the corners of his eyes, one hand slapping his knee out of frame and the other wiping a tear. {HANDS} {NOTEXT}
- purpose: ведущий ржёт над заплывом
- avoid: 0.46 0.02 0.54 0.98; 0.58 0.10 0.22 0.38
- host: 0.68 0.30

### vid_bucket_walk
5.8б «+100400», пятое место: мужик с ведром на голове идёт вслепую, сзади стоит гусь с ножом в клюве (канон: `docs/characters/youtubers`, мужик с ведром). Кадр видео на экране созвона: свет мира не меняет (`time: none`).
- gen: ref, 1216x832
- time: none
- refs: docs/characters/youtubers/thumb-fails.png
- prompt: New panel for the same anime manga. {STYLE} A frame of a funny viral video, drawn as a manga panel: a sunny city park lawn by a small pond. The thin young man of the reference image (black hair, blue hoodie, orange shorts) walks blind with a dented metal bucket stuck over his head down to his chin, both arms stretched forward, feeling his way, one sneaker lifted. Behind him on the grass, to the right, unnoticed, stands a big white domestic goose holding a large kitchen knife crosswise in its orange beak, staring at him calmly. Wide shot: the man left of centre, the goose small on the right, the pond with reeds in the back. {NOTEXT}
- purpose: мужик с ведром не видит гуся с ножом
- has: ведро на голове; гусь с ножом
- avoid: 0.20 0.20 0.35 0.75; 0.68 0.45 0.20 0.40

### vid_goose_knife
5.8б «+100400»: гусь с ножом крупно.
- gen: edit vid_bucket_walk
- time: none
- prompt: {EDIT_STYLE} New camera: a dramatic low-angle close-up of the same big white goose of the first image, alone in the frame: the large kitchen knife held crosswise in its orange beak glints, its eyes narrowed to menacing slits, wings half spread, neck stretched forward as it starts to charge. Thick black manga focus lines radiate from the goose to the edges of the frame; the sunny park and the pond far behind, out of focus. Comic menace. {NOTEXT}
- purpose: у гуся нож, и он идёт резать
- avoid: 0.25 0.15 0.55 0.75

### vid_chase
5.8б «+100400»: погоня, гусь с ножом гонит мужика с ведром к пруду.
- gen: edit vid_bucket_walk
- time: none
- prompt: {EDIT_STYLE} The same park lawn, the same young man with the dented bucket over his head (black hair, blue hoodie, orange shorts) and the same big white goose with the large kitchen knife in its beak. Change only the action: the man runs blind in panic toward the pond on the left, arms flailing over his head, knees high; the goose chases right behind him, wings spread wide, neck stretched forward, knife in its beak. Thin black manga speed lines across the frame, puffs of dust and a few white feathers flying, the pond edge at the left of the frame. {NOTEXT}
- purpose: гусь гонит его, он бежит к пруду
- avoid: 0.15 0.15 0.70 0.75

### vid_pond_jump_raw
Основа `vid_pond_jump` (тут ведро съехало на лоб, лицо открыто, нож как палка). Другой ракурс (автор 2026-12-01: с прежнего кадра было непонятно, что он бежит к пруду, пруд лежал позади него): камера у самой воды, он летит с берега прямо в пруд, на нас.
- gen: ref, 1216x832
- time: none
- refs: vid_chase docs/characters/youtubers/thumb-fails.png
- prompt: New panel for the same anime manga. Keep exactly the bright cartoon art style, line work and sunny colours of the first image: the same park, the same young man (black hair, blue hoodie, orange shorts, black sneakers) with the same dented metal bucket stuck over his head down to his chin, the same big white goose with the large kitchen knife crosswise in its orange beak. A NEW CAMERA ANGLE: the camera is low, just above the surface of the pond, looking from the water back at the grassy bank. The calm blue water with lily pads and reeds fills the whole lower third of the frame, close to us. The man has just leapt off the edge of the bank and flies through the air straight TOWARD the camera and down into the water, body stretched forward, arms flung out in front of him, legs trailing behind, mouth open in a scream under the bucket rim; his shadow already falls on the water right under him. Behind him on the bank, smaller, the goose has stopped at the very edge with its wings raised and the knife in its beak, watching. Trees and the sunny park behind. The water is still smooth, no splash yet. Short manga motion lines behind him toward the bank. {NOTEXT}

### vid_pond_jump
5.8б «+100400»: прыжок в пруд, кадр перед стоп-кадром: `vid_pond_jump_raw` с ведром до подбородка (он слепой, канон `vid_bucket_walk`) и ножом в клюве.
- gen: edit vid_pond_jump_raw
- time: none
- refs: vid_chase
- prompt: {EDIT_STYLE} The first image is the base: keep the low camera above the pond, the water, the lily pads, the reeds, his shadow on the water, the man flying over the water toward us, his pose, hoodie, shorts and sneakers, the goose on the bank, the park and the framing exactly as they are. Change only two things, to match the second image: the dented metal bucket is pushed down over his head ALL the way to his chin, covering his eyes, nose and hair completely, only his open screaming mouth and chin show under the bucket rim, so he flies blind; and the goose holds a large shiny steel KITCHEN KNIFE with a black handle crosswise in its orange beak, the blade clearly visible. {NOTEXT}
- purpose: он летит с берега прямо в пруд
- avoid: 0.20 0.05 0.60 0.60

### vid_tbc
5.8б «+100400»: тот же кадр стоп-кадром, как в меме «To be continued» (JoJo): картинка желтеет, внизу слева стрелка с надписью. Надпись в арте нарочно: мем по-английски и в ru, и в en, не переводится; SFX движка не влезал в стрелку (рассыпался столбиком, 2026-11-30).
- gen: edit vid_pond_jump
- time: none
- prompt: {EDIT_STYLE} Make this exact frame a freeze frame of the «To Be Continued» meme: keep everything exactly as it is (the man in mid-air over the pond with the bucket on his head, the goose on the bank, the framing), but tint the whole image a warm faded yellow-sepia, slightly desaturated, like a paused old video. In the bottom left corner add the meme arrow: one big flat arrow pointing LEFT, about half the width of the image, a thick dark outline and a plain light cream fill, and inside it, written along the arrow in bold dark-brown slanted italic capital letters, exactly the words "TO BE CONTINUED" and nothing else. No other text anywhere in the image.
- purpose: стоп-кадр, стрелка «To be continued»
- avoid: 0.25 0.10 0.60 0.55; 0.00 0.65 0.45 0.32

### vid_bunker_intro
5.8б «Ваня Бластер»: интро выпуска на весь экран созвона. Ваня — самоделкин, бункер он сварил сам: стоит у своего люка, гордый (канон: `docs/characters/youtubers`, `bunker-guy.png`). Прототип — реальный блогер, автор с ним знаком: Ваня мастер, а не жертва, ничего гадкого он не ест. Кадр видео: `time: none`.
- gen: ref, 1216x832
- time: none
- refs: docs/characters/youtubers/bunker-guy.png docs/characters/youtubers/thumb-bunker.png
- prompt: New panel for the same anime manga. {STYLE} A frame of a YouTube DIY video, seen straight on as the video itself, drawn as a manga panel: a cosy hand-built concrete bunker, a heavy steel hatch with a round wheel on the back wall with fresh visible weld seams, neat shelves of jars and tools, olive-green crates WITHOUT any markings, one warm caged work lamp. Exactly the man of the first image (about 35, messy chestnut hair to his ears, stubble and a short beard, an olive t-shirt with lime-green trim, wiry arms) stands next to the hatch, one hand proudly resting on its wheel, the other giving the camera a friendly wave, a broad proud grin. On a small folding table in front: a homemade camping stove made of two cut tin cans, a small frying pan, an onion and a cutting board with a knife. Waist-up medium shot, he is on the right half of the frame, the left third is the bunker wall. {HANDS} {NOTEXT}
- purpose: Ваня показывает бункер, который сварил сам
- avoid: 0.50 0.05 0.45 0.90
- vanya: 0.68 0.30

### vid_burner_cans
5.8б «Ваня Бластер», горелка 1/5: две пустые чистые банки на доске, он снимает с них этикетки.
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker, the same man, the same table. Change only the camera and the action: a close shot over the table: two empty clean silver tin cans stand on the cutting board, he peels the paper label off one of them with his thumb, a small pair of metal snips and a nail with a hammer lie ready beside them. His face is at the top of the frame, focused, a small confident smile. The frying pan and the onion wait at the side. {HANDS} {NOTEXT}
- purpose: сначала горелка: две банки
- avoid: 0.25 0.15 0.55 0.75

### vid_burner_cut
5.8б «Ваня Бластер», горелка 2/5: металлическими ножницами срезает донышко банки.
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker light, the same man. Change only the camera and the action: a close-up of his hands: with small metal snips he cuts the bottom off one silver tin can, about three centimetres high, a thin curl of tin peels away along the cut; the other can stands next to it. Short manga motion lines along the snips. {HANDS} {NOTEXT}
- purpose: срезает донышко
- avoid: 0.25 0.15 0.55 0.75

### vid_burner_holes
5.8б «Ваня Бластер», горелка 3/5: гвоздём и молотком пробивает дырки по кругу у края.
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker light, the same man. Change only the camera and the action: a close-up of his hands: he holds a nail against the rim of the cut-off silver tin bottom and taps it with a small hammer, a neat ring of small holes already punched around the top edge. A small manga impact burst at the nail head. {HANDS} {NOTEXT}
- purpose: дырки по кругу
- avoid: 0.25 0.15 0.55 0.75

### vid_burner_assemble
5.8б «Ваня Бластер», горелка 4/5: вдавливает одну половинку в другую.
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker light, the same man. Change only the camera and the action: a close-up of his hands: he presses two cut-off silver tin can bottoms together, open sides facing, one sliding snugly into the other, so they make one short flat tin cylinder with a ring of small holes around its top edge. His thumbs press hard, a small manga burst where the halves meet. {HANDS} {NOTEXT}
- purpose: собирает горелку
- avoid: 0.25 0.15 0.55 0.75

### vid_burner_fuel
5.8б «Ваня Бластер», горелка 5/5: заливает спирт в центр горелки.
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker light, the same man. Change only the camera and the action: a close-up of the table: the finished short tin-can burner with a ring of small holes around its top edge stands on the board, he carefully pours clear liquid fuel from a small plain unlabelled plastic bottle into a hole in the middle of its top; a box of matches ready beside it. {HANDS} {NOTEXT}
- purpose: заливает спирт
- avoid: 0.25 0.15 0.55 0.75

### vid_bunker_onion
5.8б «Ваня Бластер»: быстро шинкует лук, от лука слезятся глаза (это лук, а не горе).
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker, the same man at the table, a medium-close shot. Change only the action: he chops an onion very fast and finely on the cutting board with a kitchen knife, a little heap of diced onion grows, onion pieces fly; tears stream from both his eyes because of the onion while he grins stubbornly. Thin black manga speed lines around the knife. {HANDS} {NOTEXT}
- purpose: лучок, мелко; слёзы от лука
- avoid: 0.20 0.10 0.60 0.80

### vid_bunker_stove
5.8б «Ваня Бластер»: он зажигает свою горелку из двух банок, кольцо синего огня.
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker, the same man, the same table. Change only the action and the camera: a close shot of the table and his hands: he lights the homemade tin-can camping stove with a match, and a neat ring of small blue flames bursts out of the holes around its rim with a puff; his face above is lit by it, focused and happy. The frying pan with chopped onion waits beside it. Thin black manga burst lines around the flame ring. {HANDS} {NOTEXT}
- purpose: горелка-самоделка работает
- avoid: 0.25 0.15 0.55 0.75

### vid_bunker_cook
5.8б «Ваня Бластер»: на сковородке шкварчит тушёнка с луком, он вдыхает запах с блаженным лицом.
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker light, the same man. Change only the camera and the moment: a close-up of his face over the small frying pan on the tin-can stove: golden fried onion and stew meat sizzle in it, appetising, little oil splashes, warm curls of white steam rise into his face; he breathes it in with his eyes closed and a blissful smile, like a chef. Warm, cosy, mouth-watering. {NOTEXT}
- purpose: пахнет вкусно
- avoid: 0.20 0.10 0.60 0.80

### vid_bunker_bite
5.8б «Ваня Бластер»: первая ложка со сковородки. Кадр перед переворотом страницы.
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker, the same man at the table, a medium shot. Change only the action: he sits at the folding table and blows on a spoonful of hot fried stew with onion from the small frying pan, about to eat, eyes wide with anticipation; steam rises from the spoon and the pan on the tin-can stove. Nothing rotten, the food looks good. {HANDS} {NOTEXT}
- purpose: сейчас попробует
- avoid: 0.40 0.10 0.50 0.80

### vid_bunker_thumbsup
5.8б «Ваня Бластер»: жуёт с набитыми щеками, глаза закрыты от удовольствия, большой палец в камеру: «хорошо».
- gen: edit vid_bunker_intro
- time: none
- prompt: {EDIT_STYLE} The same bunker, the same man, now a waist-up shot facing the camera. Change only the moment: he sits at the table chewing happily with his cheeks full, eyes closed in bliss, a little blush, and holds up a firm THUMBS UP to the camera; the spoon in his other hand, the small frying pan with fried stew steaming in front of him on the tin-can stove. Small manga sparkles of satisfaction around him. {HANDS} {NOTEXT}
- purpose: «хорошо»: вкусно, он доволен своим бункером
- avoid: 0.40 0.05 0.55 0.90

### vid_horror_intro
5.8б «лучшийфнафер31» / Sparkiplier, «ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: летсплей хоррора (автор 2026-11-30: «чел сидит в будке, смотрит камеры, внизу слева вебка ютубера»; офис с двумя дверями по бокам, у каждой кнопки, камеры — планшет во весь экран с картой). Закон жанра — скример из спокойствия: никакого нагнетания, рутина и скука, посев только тихо в арте (ремень чемодана) — `screamer-from-calm`. Игра своя, не FNAF: сова-аниматроник из превью (`owl.png`), прячется в чемоданах камеры 3. Окна в офисе НЕТ (автор: окно на одном кадре и телевизор на другом в том же месте — не годится). Все кадры офиса — правки этого кадра, камеры — полноэкранный CCTV. Кадр видео: `time: none`. Вебка (картинка-в-картинке) всегда в левом нижнем углу.
- gen: ref, 1216x832
- time: none
- refs: docs/characters/youtubers/letsplayer.png 02_world/04_care/nika_call
- prompt: New panel for the same anime manga. The anime manga art style of the second image (clean confident line art, soft painterly colouring, cinematic lighting), NOT the cartoon style of the first image. The whole frame is a frame of a horror game let's-play video, seen straight on as the video itself: the game picture fills the frame, a first-person view from the chair of a cramped night-guard office: straight ahead a cluttered metal desk with a small rattling desk fan, a chunky old CRT monitor turned off, paper cups and crumpled papers, faded children's drawings and a torn poster of a smiling cartoon owl mascot taped on the back wall (the poster has no text); on the LEFT edge and on the RIGHT edge of the frame two open doorways lead into pitch-black corridors, beside each doorway on the wall a small panel with two big round buttons, one red and one white; sickly green fluorescent light, a hanging cable, grime. There is NO window anywhere in the room. At the bottom of the game picture, above the webcam, a small HUD icon of a battery with four green bars (no letters, no numbers). In the BOTTOM LEFT corner, about a quarter of the frame wide, a rectangular webcam overlay with a thin border (picture-in-picture): the young streamer of the first image redrawn in anime style (spiky messy light-brown hair, big grey-white gaming headphones with teal glowing earcups, dark hoodie) grins cockily at the camera and gives a confident thumbs up, his room lit acid green. {HANDS} {NOTEXT}
- purpose: летсплейщик обещает «не страшно»: офис охранника, две двери, его вебка
- avoid: 0.00 0.62 0.30 0.38
- fnafer: 0.13 0.75

### vid_horror_cam3
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: он поднял планшет, камера 3 во весь экран — склад багажа, посреди пола большой старый чемодан на ремнях.
- gen: edit vid_horror_intro
- time: none
- prompt: {EDIT_STYLE} Keep the art style and the webcam overlay in the bottom left corner with the same streamer exactly. The game screen now shows the security camera view filling the WHOLE frame edge to edge (the guard's tablet raised): a grainy greenish black-and-white night-vision CCTV image with scan lines, static noise and a slight fisheye; in the bottom right corner of the CCTV image a small simple floor-plan map made of white outlined rectangles with one highlighted square (no letters, no numbers); a small blinking red recording dot in the top left. Neither the office nor the desk is visible. The CCTV image shows a lost-luggage storage room: tall shelves of dusty old suitcases, and in the middle of the bare concrete floor one big battered vintage leather suitcase lying flat, closed with two leather straps and brass latches. In the webcam the streamer leans back relaxed, smirking, one hand behind his head. {HANDS} {NOTEXT}
- purpose: камера 3: чемодан, просто чемодан
- avoid: 0.00 0.62 0.30 0.38; 0.35 0.40 0.30 0.30
- fnafer: 0.13 0.75

### vid_horror_donate
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: та же камера 3, он отвлёкся читать донаты. Тихий посев: один ремень чемодана расстёгнут и свисает, крышка приподнята на волосок. Никто этого не замечает и не комментирует.
- gen: edit vid_horror_cam3
- time: none
- prompt: {EDIT_STYLE} The same full-frame grainy green CCTV view of the same lost-luggage storage room from the same camera angle, the same little floor-plan map and red dot, the same webcam overlay in the bottom left corner. Change only two things. In the CCTV image: the same big vintage suitcase lies in the same place, but ONE of its leather straps is now unbuckled and lies loose on the floor, and the lid is lifted by barely a millimetre, a hairline of black under it; everything else in the room is exactly the same, calm and still, a subtle detail that is easy to miss. In the webcam: the streamer is not looking at the game at all, he looks off to the side at his second screen, reading his chat, grinning and relaxed, chin on his hand. {HANDS} {NOTEXT}
- purpose: он читает донаты, игра стоит; ремень расстёгнут, но этого никто не видит
- avoid: 0.00 0.62 0.30 0.38
- fnafer: 0.13 0.75

### vid_horror_calm
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: самый спокойный кадр перед переворотом страницы: планшет опущен, офис светлый, батарейка почти полная, двери открыты и пусты; он потягивается в вебке. Хики-гома: на нём ничего не предвещает.
- gen: edit vid_horror_intro
- time: none
- prompt: {EDIT_STYLE} The same office, the same desk, fan, poster, the same two open doorways, the same green fluorescent light, the same camera and framing, the same webcam overlay in the bottom left corner. Everything in the office stays exactly as calm and ordinary as in the first image: both doorways empty and black, nothing in them, the HUD battery icon shows three green bars. Change only the streamer in the webcam: he leans back in his gaming chair, stretching with both arms up behind his head, a big lazy yawn turning into a smug grin, eyes half closed, totally relaxed and bored. {HANDS} {NOTEXT}
- purpose: всё спокойно, он расслабился
- avoid: 0.00 0.62 0.30 0.38
- fnafer: 0.13 0.75

### nika_call_hood_on
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: «он так в каждом выпуске говорит»: скептична, но натягивает капюшон обеими руками (автор 2026-11-30: «Ника надела капюшон, потому что страшно» — капюшон на стр. 1–3, слетает на скримере, на последней странице его нет).
- gen: edit 02_world/04_care/nika_call_skeptic
- refs: docs/characters/nika/nika-face.png art/base/02_world/04_care/nika_call_tense.webp
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same cramped dorm room, the same lamp, the shelf, the same green hoodie and headphones round her neck, the same framing. Change only her pose: Nika (the woman of the second image) pulls the hood of her green hoodie up over her head with both hands, halfway on, exactly the hood of the third image; her face stays skeptical and unimpressed, one eyebrow raised, lips pressed, eyes sliding sideways at the screen. {HANDS} {NOTEXT}
- time: night
- purpose: «не страшно», а капюшон всё равно натягивает
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45

### nika_call_hood_laugh
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: смеётся над донатами, капюшон на голове.
- gen: edit 02_world/04_care/nika_call_laugh
- refs: docs/characters/nika/nika-face.png art/base/02_world/04_care/nika_call_tense.webp
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same room, the same laugh, the same hand by her mouth, the same framing. Change only one thing: the hood of her green hoodie is now pulled up over her head, exactly as in the third image, her hair spilling out from under it. {HANDS} {NOTEXT}
- time: night
- purpose: ей смешно, капюшон не снимает
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45

### nika_call_yawn
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: Ника скучает: зевает в капюшоне, кружка в руке.
- gen: edit 02_world/04_care/nika_call_tense
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same cramped dorm room, the same lamp, the shelf, the same green hoodie with the hood up over her head, the same framing. Change only her face and pose: Nika (the woman of the second image) is bored: a big unguarded yawn, eyes squeezed shut, a tear of yawning at the corner of one eye, one hand half covering her mouth, the other hand loosely holding the mug low on the desk. The hood stays up. {HANDS} {NOTEXT}
- time: night
- purpose: ей скучно: ничего не происходит (капюшон всё ещё на голове)
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45

### vid_horror_facecam
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: его вебка на весь кадр, испуг — основа для `vid_horror_laugh`, в игре не стоит.
- gen: edit vid_horror_intro
- time: none
- prompt: {EDIT_STYLE} The same streamer of the webcam overlay (spiky messy light-brown hair, big grey-white headphones with teal glowing earcups, dark hoodie, acid-green room light), but now his webcam image fills the whole frame, a close-up: he sits frozen, hunched toward the screen, pupils shrunk to tiny dots, several manga sweat drops on his forehead and temple, lips pressed tight, one hand hovering over his mouse; the green light of his monitor on his face, a dark gaming chair behind him. {HANDS} {NOTEXT}
- purpose: он боится пошевелиться
- avoid: 0.30 0.05 0.40 0.70
- fnafer: 0.50 0.35

### vid_horror_screamer
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: скример на всю страницу (автор: «панель со скримером, игра — хоррор»). Сова в том же светлом офисе бросается прямо в камеру из левого проёма, посреди его зевка, с шеи свисают ремни чемодана; внизу слева вебка, летсплейщик орёт.
- gen: ref, 832x1216
- time: none
- refs: docs/characters/youtubers/owl.png vid_horror_calm docs/characters/youtubers/letsplayer.png
- prompt: New panel for the same anime manga, a full-page horror jump-scare, in the anime manga art style of the second image (clean confident line art, painterly colouring), drawn in a frightening way. The whole frame is a frame of the same horror game let's-play video: inside the green-lit night-guard office of the second image (no window, the desk edge at the bottom, the fluorescent light flickering), the animatronic OWL of the first image (cracked white plastic mask face, two huge round camera-lens eyes glowing bright green, yellow beak wide open with gears and red wires inside, torn olive-green felt feathers, head twisted to the side) LUNGES straight at the camera from the dark, its face filling most of the frame, mechanical claws reaching toward the viewer, two snapped leather suitcase straps with brass buckles hanging from its neck, feathers flying. Thick black manga focus lines and impact lines radiate from its open beak to the edges, harsh green light, deep black shadows behind it, a slight motion blur. The monster is an ORIGINAL design: no bear, no rabbit, no fox, no chicken, no cat, no top hat, no bow tie, no microphone, not from Five Nights at Freddy's or any existing game. No glass, no window. In the BOTTOM LEFT corner, small, the same rectangular webcam overlay: the young streamer of the third image redrawn in anime style screams in terror, hair standing up, hands on his face, headphones knocked askew. {HANDS} {NOTEXT}
- purpose: скример: сова из чемодана, ни с того ни с сего
- avoid: 0.00 0.78 0.38 0.22; 0.20 0.15 0.65 0.45
- fnafer: 0.18 0.88

### vid_horror_laugh
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: после скримера его вебка на весь кадр: нервно ржёт, наушники набок, «не страшно».
- gen: edit vid_horror_facecam
- time: none
- prompt: {EDIT_STYLE} The same streamer, the same webcam close-up, the same acid-green room light. Change only his pose and face: the jump scare is over, he slumps back in the gaming chair laughing shakily, hair standing on end, one headphone earcup knocked off his ear, a hand pressed to his chest over his pounding heart, the other hand giving a trembling thumbs up, tears of fright in the corners of his eyes, a crooked forced grin. {HANDS} {NOTEXT}
- purpose: «не страшно», говорит он, держась за сердце
- avoid: 0.30 0.05 0.40 0.70
- fnafer: 0.50 0.35

### nika_call_scream
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: скример: Ника визжит в микрофон, кружка летит.
- gen: edit 02_world/04_care/nika_call_tense
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same cramped dorm room, the same lamp, the shelf, the same hood up, the same framing. Change only the moment: Nika (the woman of the second image) SCREAMS, jerking back from the screen, mouth wide open, eyes squeezed shut, both hands thrown up, the mug flying out of her hands and splashing tea in an arc; the hood half slipping off her head. Thin black manga shock lines around her, slight motion blur. {HANDS} {NOTEXT}
- time: night
- purpose: она визжит от скримера
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45

### laptop_night_tense
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: он наклонился к ноутбуку, лицо в его свете, не дышит.
- gen: edit laptop_night
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base: keep the dark study at night, the arched rainy windows, the desk, the laptop with its blank glowing grey-blue screen, the cold cup, the light, the camera and the framing exactly as they are. Change only the man (the face and hair of the second image, black shirt with rolled sleeves): he has leaned in close to the laptop, elbows on the desk, chin on his knuckles, eyes narrowed and fixed on the screen, tense, his face lit cold by the screen; the tired dark circles under his eyes stay. {HANDS} {NOTEXT}
- time: night
- purpose: он тоже втянулся
- avoid: 0.30 0.20 0.40 0.55; 0.56 0.37 0.09 0.12
- papik: 0.58 0.42

### laptop_night_flinch
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: скример: он отшатнулся от ноутбука, стул назад, рука на груди.
- gen: edit laptop_night_tense
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base: keep the dark study at night, the arched rainy windows, the desk, the laptop with its blank glowing grey-blue screen, the cold cup, the light, the camera and the framing exactly as they are. Change only the man (the face and hair of the second image, black shirt with rolled sleeves): he has jerked back from the laptop so hard that his chair tips back on two legs, one hand clutching his chest, the other gripping the edge of the desk, eyes wide, mouth open in a short yelp; the cold cup rocks and spills a little on the desk. Thin black manga shock lines around him. {HANDS} {NOTEXT}
- time: night
- purpose: он вздрогнул и вскрикнул
- avoid: 0.30 0.20 0.40 0.55; 0.56 0.37 0.09 0.12
- papik: 0.55 0.40

### vid_bunker_still
5.8б «Ваня Бластер»: после «всем мира и добра» — тизер следующего выпуска: Ваня у самодельного самогонного аппарата («нас ещё самогонный аппарат ждёт»). Композиция по кадру из реального DIY-видео, который прислал автор (2026-11-30): самого человека с того кадра не рисуем и в refs не даём, в кадре только наш Ваня. Набивка колонны — мелко порубленные металлические мочалки, как на вырезке колонны из того кадра (`art/refs-local/still-column.png`, без человека, в git не идёт); база композиции — первый вариант кадра (`art/refs-local/still-base.webp`): в нём мочалки вышли тёмными комками, похожими на какашки, потом круглыми шарами (автор: «перерисуй»).
- gen: ref, 1024x1024
- time: none
- refs: art/refs-local/still-base.webp art/refs-local/still-column.png
- prompt: {EDIT_STYLE} The first image is the base: keep the man, his pose, his face and grin, the bunker, the lamps, the shelves, the milk-can boiler with the thermometer, the hoses, the copper coil in the top jar and the framing exactly as they are. Change only what fills the lower glass jars of the tall column: no round balls, no lumps, no separate pads. Every lower jar is densely and evenly packed from wall to wall with small chopped pieces of stainless-steel scouring wire, exactly like the jars of the column in the second image: a fine glittering silver-grey granular texture of thousands of tiny metal curls with tiny white glints, the same everywhere in the jar, light silver, not dark. Blue rubber rings where the jars join, a thin metal rod running along the column. {NOTEXT}
- purpose: тизер: «нас ещё самогонный аппарат ждёт»
- avoid: 0.62 0.00 0.38 1.00; 0.40 0.62 0.30 0.38
- vanya: 0.30 0.30

### overdo_study
5.7б «Перегиб»: днём в кабинете она стоит у его стола и шутит, он не смотрит на неё.
- gen: edit 02_world/04_care/laptop_day
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: keep the study in grey daylight, the desk, the laptop, the man hunched at it and the framing exactly as they are. Change only this: {KUNI} (the girl of the second image) now stands right behind his chair at his shoulder, leaning a little forward with one hand on her hip, a teasing smirk with her small fang, tail curled up playfully, looking at his screen. He keeps looking at the laptop, tired, not at her. {HANDS} {NOTEXT}
- time: day
- avoid: 0.25 0.08 0.45 0.75; 0.31 0.30 0.11 0.20; 0.52 0.16 0.11 0.20
- papik: 0.36 0.42
- kuni: 0.57 0.27

### dosto_papik_ask
5.9б «Раскольников»: он задаёт вопрос, не отрываясь от ноута. Крупно, правая панель первой страницы.
- gen: edit overdo_study
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: it fixes the study (grey daylight, bookshelves, arched windows, the desk, the grey laptop), the man (short brown hair, brown eyes, black shirt) and the catgirl (long dark-blue hair, blue eyes, white maid headband, black-and-white maid dress, blue cat ears and tail; the girl of the second image). Redraw it as a NEW camera shot: Medium close-up of HIM only, in profile from the left, hunched at the laptop, a deadpan tired face, eyes on the screen, one eyebrow slightly raised as if he asks something idle. Of her only a blurred white apron edge and a hand on a hip at the far right edge of the frame. {HANDS} {NOTEXT}
- time: day
- avoid: 0.2 0.15 0.45 0.65
- papik: 0.40 0.45

### dosto_kuni_smug
5.9б «Раскольников»: её ответ. Крупно, левая панель первой страницы.
- gen: edit overdo_study
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: it fixes the study (grey daylight, bookshelves, arched windows, the desk, the grey laptop), the man (short brown hair, brown eyes, black shirt) and the catgirl (long dark-blue hair, blue eyes, white maid headband, black-and-white maid dress, blue cat ears and tail; the girl of the second image). Redraw it as a NEW camera shot: Close-up of HER only, from the chest up, leaning toward the viewer with a smug know-it-all grin and a small fang, one eyebrow up, eyes narrowed, tail curling in the corner. The man is only a blurred dark shoulder at the far left. Plenty of plain study wall and window to the right of her head. {HANDS} {NOTEXT}
- time: day
- avoid: 0.15 0.12 0.4 0.5
- kuni: 0.35 0.35

### dosto_hih
5.9б «Раскольников»: «ХИХ». Она прыскает, прикрыв рот рукой, опираясь локтем на его плечо; он по-прежнему не отрывается от ноута.
- gen: edit overdo_study
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: it fixes the study (grey daylight, bookshelves, arched windows, the desk, the grey laptop), the man (short brown hair, brown eyes, black shirt) and the catgirl (long dark-blue hair, blue eyes, white maid headband, black-and-white maid dress, blue cat ears and tail; the girl of the second image). Redraw it as a NEW camera shot: Waist-up two-shot, a bit lower angle: she bends over his shoulder giggling, one hand covering her mouth, eyes closed in a happy squint, ears perked, a tiny manga sparkle by her cheek and a few small laughing lines; he stays hunched at the laptop with a flat unamused face. Empty wall space upper right for a sound word. {HANDS} {NOTEXT}
- time: day
- avoid: 0.15 0.15 0.35 0.7; 0.50 0.15 0.30 0.35
- papik: 0.57 0.32
- kuni: 0.34 0.36

### dosto_papik_turn
5.9б «Раскольников»: он поворачивает к ней голову: «ты же не читала Достоевского». Крупно, правая панель второй страницы.
- gen: edit overdo_study
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: it fixes the study (grey daylight, bookshelves, arched windows, the desk, the grey laptop), the man (short brown hair, brown eyes, black shirt) and the catgirl (long dark-blue hair, blue eyes, white maid headband, black-and-white maid dress, blue cat ears and tail; the girl of the second image). Redraw it as a NEW camera shot: Close-up of HIM only, head turned over his shoulder toward her, brows slightly knitted, a probing level look, no smile; her only a soft-focus white apron at the far right edge. Window light on his cheek. {HANDS} {NOTEXT}
- time: day
- avoid: 0.25 0.15 0.45 0.65
- papik: 0.45 0.40

### dosto_blank
5.9б «Раскольников»: «в дневнике у меня нет записи». Крупно, левая панель второй страницы: улыбка ушла.
- gen: edit overdo_study
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: it fixes the study (grey daylight, bookshelves, arched windows, the desk, the grey laptop), the man (short brown hair, brown eyes, black shirt) and the catgirl (long dark-blue hair, blue eyes, white maid headband, black-and-white maid dress, blue cat ears and tail; the girl of the second image). Redraw it as a NEW camera shot: Close-up of HER only, chest up, the smile is gone, lips slightly parted, blue eyes unfocused and looking down and aside, cat ears lowered, no sweat drop and no manpu; the man is only a dark blurred shoulder at the far left. Plain wall and window right of her head. {HANDS} {NOTEXT}
- time: day
- avoid: 0.10 0.12 0.40 0.55
- kuni: 0.30 0.35

### dosto_shelf
5.9б «Раскольников»: «не знаю. просто… откуда-то знаю этот факт». Широко, низ второй страницы: она стоит у стеллажа, он далеко за столом.
- gen: edit overdo_study
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: it fixes the study (grey daylight, bookshelves, arched windows, the desk, the grey laptop), the man (short brown hair, brown eyes, black shirt) and the catgirl (long dark-blue hair, blue eyes, white maid headband, black-and-white maid dress, blue cat ears and tail; the girl of the second image). Redraw it as a NEW camera shot: Wide shot: she stands in the foreground at the tall bookshelf, her back three-quarters to us, one hand lifted and stopped halfway toward the book spines (spines blank, no letters), her head tilted, ears low, looking at the books as if she half remembers them. He is small at the desk far in the background, hunched at the laptop. Calm grey daylight. {HANDS} {NOTEXT}
- time: day
- avoid: 0.15 0.10 0.40 0.60
- papik: 0.78 0.55
- kuni: 0.35 0.35

### overdo_study_frozen
«Он не огрызается. Это страшнее.» (волна 8 D: оба лица спокойные, она улыбается дальше): её ухмылка застывает. Вариант `overdo_study`.
- gen: edit overdo_study
- prompt: {EDIT_STYLE} The first image is the base: keep the study in grey daylight, the desk, the laptop, the man at it, the catgirl behind his chair, both poses and the framing exactly as they are. Change only her face: her teasing smirk freezes into a stiff, unsure half-smile, her blue eyes wide and uncertain, a single big manga sweat drop at her temple, her cat ears lowered to the sides. His face stays exactly as it is. Her hair keeps exactly its dark navy-blue colour with lighter sky-blue ends. {HANDS} {NOTEXT}
- time: day
- avoid: 0.25 0.08 0.45 0.75
- papik: 0.57 0.35
- kuni: 0.66 0.24

### overdo_laptop
5.7б «Перегиб»: его ноутбук из-за плеча днём, экран читается. Две вырезки одного кадра: чат с Никой («86 гигов» — «влезет»),
потом он переключается на торрент (`kinchik… 17%`). Немой посев «На краю контекста»: читатель видит «он не смотрит на
неё», а про диск поймёт только у `history | grep kinchik` (автор 2026-12-02).
- gen: edit laptop_feed
- refs: docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} The first image is the base: keep the over-the-shoulder camera, the laptop seen almost straight on filling the right two thirds, the desk, the paper coffee cup and the framing exactly as they are. Change only this: it is now an overcast grey DAY, soft flat daylight from the arched rainy window lights the desk and the room evenly; no night, no cold glow only from the screen. In the left foreground, a little out of focus, his shoulder in the black shirt and the back of his head with the dark chestnut-brown hair (undercut on his left side): he sits hunched forward, tired, the edge of his cheek shows NO smile, his mouth a flat tired line. The laptop screen stays a large completely blank, plain flat evenly lit grey-blue rectangle, nothing on it, no interface. {NOTEXT}
- time: day
- purpose: он переписывается с Никой и качает кинчик, пока Куня шутит; посев полного диска
- papik: 0.20 0.45
- screen: 0.341 0.148 0.613 0.723
- avoid: 0.341 0.148 0.613 0.723; 0.10 0.25 0.22 0.45
## 5.5 Ванная

### bath_kneel
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/bathroom.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Exactly the bathroom from the first image: pale grey-green marble, the white enamel bathtub on brass lion's feet on the right, the frosted window with a candle at the back, candlelit warm light and soft steam. {PAPIK} (second image) kneels on the marble floor beside the tub, seen from the side, bent forward with his head over the tub, his black shirt with the sleeves rolled, eyes closed. {KUNI} (third image, uniform, sleeves pushed up) stands behind him with a small jug. Chaste, warm, steam. {HANDS} {NOTEXT}
- avoid: 0.20 0.25 0.60 0.60
- kuni: 0.37 0.13
- papik: 0.70 0.38

### towel_head
«Полотенце прилетает ему на голову. Молча.»: полотенце видно, оно на нём.
- gen: edit bath_kneel
- time: night
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the bathtub, the window with the candle, the catgirl standing with the small jug, the man kneeling at the tub and the framing exactly as they are. Change only this: a big fluffy white towel has been thrown over the man's head; it covers his wet hair and hangs down over his ears, the back of his neck and his shoulders, his face half hidden under its edge. He is still kneeling at the tub. {NOTEXT}
- shows: полотенце у него на голове
- has: towel
- avoid: 0.05 0.05 0.55 0.90
- kuni: 0.37 0.12
- papik: 0.70 0.35

### towel_throw
«Полотенце прилетает ему на голову. Молча.» (волна 3 D #9: на towel_head оно уже лежит, броска не было): кадр самого броска.
- gen: edit bath_kneel
- time: night
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the bathtub, the window with the candle, the man kneeling at the tub with his head bowed and the framing exactly as they are. Change only this: the catgirl maid has just thrown a big fluffy white towel at him. Her right arm is still stretched out towards him after the throw, the small jug held against her chest in her left arm; her face calm and unimpressed, lips pressed, saying nothing. The white towel flies through the air between them, unfolding, a moment before it lands on his wet bowed head, a few drops of water flying. Her uniform exactly as in the reference: short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs. {HANDS} {NOTEXT}
- shows: полотенце в воздухе; её вытянутая рука
- has: towel
- avoid: 0.20 0.05 0.55 0.70
- kuni: 0.37 0.12
- papik: 0.72 0.33

### fingers_hair_clean
- gen: ref, 1216x832
- refs: bath_kneel docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base. Extreme close-up: the small bare hands and bare arms of the catgirl from the second image, completely bare skin from fingertips to shoulder, no sleeves, no cuffs, no white bands, no fabric on the arms at all, work soap foam into his wet dark chestnut hair with the undercut, his shaved left side, the nape of his neck, thin plain gold chain, a bit of foam running down. Steam. {HANDS} {NOTEXT}
- avoid: 0.25 0.25 0.50 0.50

### fingers_hair
- gen: edit fingers_hair_clean
- time: none
- prompt: {EDIT_STYLE} The picture currently shows THREE hands on his head. Remove the leftmost hand and its arm entirely (the hand at the far left whose arm comes from the bottom-left corner), so that exactly TWO hands remain: the two small bare hands coming from the right (hers). Fill the removed area naturally with his hair and soap foam and the blurred bathroom. Keep everything else exactly the same.
- shows: ровно две руки Куни на его голове
- avoid: 0.25 0.25 0.50 0.50; 0.23 0.48 0.16 0.40
- papik: 0.30 0.65

### bath_wash
«Держи лицо» / «чё напрягся-то?» (wave 2 D): на `bath_kneel` она стоит поодаль с кувшином, а текст говорит «она массирует». Здесь она вплотную за ним, руки у него в пене.
- gen: edit bath_kneel
- refs: fingers_hair docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the bathtub on lion's feet, the frosted window with the candle, the washbasin, the camera and the framing exactly as they are. Change only this: the young man kneels at the tub with his head bowed low over it, his dark chestnut-brown hair wet and full of white soap foam as in the second image, eyes closed, shoulders tense. The catgirl maid no longer stands apart by the washbasin: she stands right behind him, close, leaning over his back, both her small bare hands buried in the foam of his hair, massaging his scalp, looking down at the top of his head with a small sly smile; her long blue tail curls lazily behind her. Her uniform exactly as in the third image: short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs. The small jug now stands on the rim of the tub. {HANDS} {NOTEXT}
- shows: её руки в пене у него в волосах; она вплотную за ним; кувшин на бортике
- time: night
- avoid: 0.20 0.25 0.60 0.60
- kuni: 0.55 0.13
- papik: 0.74 0.36

### tail_sway
- gen: ref, 1216x832
- refs: bath_kneel docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base, same bathroom. Low view of the girl's lower half from behind: the hem of the black dress and white apron, black stockings, and the long blue cat tail swaying slowly in a lazy curve, the man kneeling in front of her partly seen at the edge. Steam. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50

### towel_reverse
- has: towel
- gen: ref, 1216x832
- time: night
- refs: bath_kneel docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same bathroom. Now {PAPIK} sits on the closed edge of the bathtub with a big white towel over his head and wet hair, and {KUNI} stands in front of him drying his hair with the towel, rubbing gently with both hands; she is the one in charge and he is awkward, eyes closed, a faint blush. Her ears twitch. A mirror of the scene where he dried her hair. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.50 0.60
- papik: 0.60 0.45
- kuni: 0.40 0.40

### bath_kneel_bare
Автор: голову в рубашке не моют. `bath_kneel` без рубашки, на нём только брюки (торс по `01_meeting/01_rain/stairs_catch`).
- gen: edit bath_kneel
- refs: 01_meeting/01_rain/stairs_catch
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the bathtub, the window with the candle, the catgirl maid standing apart with the small jug, the man kneeling at the tub and the framing exactly as they are. Change only his clothes: he is shirtless now, no shirt at all, his bare back, shoulders, arms and slim wiry torso uncovered as in the second image, only his black trousers stay on; his wristwatch and thin gold chain stay; his face, hair and pose exactly the same. {HANDS} {NOTEXT}
- shows: он без рубашки на коленях у ванной; она поодаль с кувшином
- time: night
- avoid: 0.20 0.25 0.60 0.60; 0.34 0.17 0.05 0.08; 0.68 0.36 0.06 0.09
- kuni: 0.36 0.21
- papik: 0.71 0.41

### bath_wash_bare
«Что-то мягкое касается его спины»: она наклоняется над ним сзади, грудью к его голой спине, руки в пене (бытовая поза, не эротика: так моют голову со спины).
- gen: edit bath_wash
- refs: bath_kneel_bare docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the bathtub, the window with the candle, the camera and the framing. Change only this. The young man is shirtless like in the second image: bare back and shoulders, only his black trousers, foam in his hair, head bowed over the tub, eyes closed. The catgirl maid, fully dressed in her usual maid uniform from the third image (black dress, white apron covering her front, short puffed sleeves with a white frill, bare forearms), washes his hair from behind in an ordinary everyday way: she leans forward over him so far that the front of her apron rests flat against his upper back between his shoulder blades, her body in full contact with his back, no gap between them, her chin just above his head, both her hands reaching over his head into the soap foam. A plain domestic hair-washing pose, like a sister or a hairdresser leaning over, nothing suggestive. The small jug stands on the rim of the tub. {HANDS} {NOTEXT}
- shows: она прижалась к его голой спине, руки в пене у него в волосах; он без рубашки; кувшин на бортике
- time: night
- avoid: 0.20 0.25 0.60 0.60
- kuni: 0.55 0.13
- papik: 0.74 0.36

### bath_wash_lean
`bath_wash_bare`, но контакт виден: она подалась вперёд, её грудь (в фартуке) лежит на его верхней спине (бытовая поза мытья головы со спины).
- gen: edit bath_wash_bare
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, both people, their clothes, the foam, the jug and the framing exactly as they are. Change only her position by a few centimetres: the maid steps one small step closer and leans her upper body further forward over the kneeling man, so that the front of her body in the white apron now visibly rests against his bare upper back and shoulder, touching it, with no gap and no air between her apron and his back, the way anyone leaning over a person to wash their hair from behind ends up touching their back. Her arms keep reaching over his head into the foam, her face keeps the same small smile. An ordinary everyday hair-washing pose, fully clothed on her side, not suggestive. {HANDS} {NOTEXT}
- shows: она прижалась к его голой спине, руки в пене у него в волосах; он без рубашки; кувшин на бортике
- time: night
- avoid: 0.20 0.25 0.60 0.60
- kuni: 0.56 0.27
- papik: 0.72 0.37

### bath_wash_long
`bath_wash_lean` много позже: «она моет дольше, чем нужно» без подписи (ветка «Остаться», full-w1). Свеча на подоконнике догорела до огарка.
- gen: edit bath_wash_lean
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, both people, their clothes, their poses, the foam and the framing exactly as they are, it is the same moment much later. Change only these things: the tall candle on the windowsill has burnt down to a short stub with a thick puddle of melted wax and long wax drips down the candlestick; the steam over the bathtub is thicker; the man's face is fully relaxed and blissful, eyes peacefully closed, his shoulders sunk; the maid's eyes are half-closed and soft, a faint warm blush on her cheeks, her fingers still deep in his foamy hair, slow. Her hair stays exactly the same dark navy blue with the light blue tips as in the base. {HANDS} {NOTEXT}
- shows: свеча догорела до огарка, пар гуще; он расслаблен, глаза закрыты; она с полуприкрытыми глазами, пальцы у него в волосах
- time: night
- avoid: 0.30 0.08 0.48 0.55
- kuni: 0.53 0.17
- papik: 0.73 0.41

### towel_head_bare
`towel_head` без рубашки (полотенце на голове, голые плечи).
- gen: edit towel_head
- refs: bath_kneel_bare
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the catgirl with the jug, the towel over the man's head and the framing exactly as they are. Change only his clothes: he is shirtless now, no shirt at all, his bare back, shoulders, arms and slim wiry torso uncovered as in the second image, only his black trousers stay on; his wristwatch and thin gold chain stay; his face, hair and pose exactly the same. {HANDS} {NOTEXT}
- shows: полотенце у него на голове; он без рубашки
- has: towel
- time: night
- avoid: 0.05 0.05 0.55 0.90; 0.34 0.17 0.05 0.08; 0.67 0.37 0.09 0.10
- kuni: 0.36 0.21
- papik: 0.71 0.42

### towel_throw_bare
`towel_throw` без рубашки.
- gen: edit towel_throw
- refs: bath_kneel_bare
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the catgirl with her arm stretched out after the throw, the towel in the air and the framing exactly as they are. Change only his clothes: he is shirtless now, no shirt at all, his bare back, shoulders, arms and slim wiry torso uncovered as in the second image, only his black trousers stay on; his wristwatch and thin gold chain stay; his face, hair and pose exactly the same. {HANDS} {NOTEXT}
- shows: полотенце в воздухе; её вытянутая рука; он без рубашки
- has: towel
- time: night
- avoid: 0.20 0.05 0.55 0.70
- kuni: 0.37 0.12
- papik: 0.72 0.33

### jug_handoff_bare
«Тормоз» (brake): она молча суёт ему кувшин и уходит. Было плашкой «Она молча отдаёт ему кувшин. Выходит.» (reader-review full-w1, mangaka §1).
- purpose: она обиделась на «давай я сам» и уходит, не сказав ни слова; кувшин теперь у него
- gen: edit bath_kneel_bare
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the bathtub on lion's feet, the window with the candle, the washbasin, the sconces, the camera and the framing exactly as they are, and the man's bare torso, black trousers, wristwatch and thin gold chain. Change only this. The young man still kneels at the tub, his wet chestnut-brown hair full of white soap foam, foam dripping on his bare shoulders; he holds the small white jug awkwardly in both hands against his chest, as if it was just pushed into them, and looks after her over his shoulder, lost, mouth slightly open. The catgirl maid (her uniform exactly as in the second image: short puffed black sleeves with a small white frill, bare forearms, no cuffs; long dark-blue hair with lighter blue ends) has turned her back on him and walks briskly out of the frame on the LEFT, past the washbasin, already half cut by the left edge: chin up, eyes closed, a sulky offended pout in profile, her tail stiff and straight down behind her, her empty hands balled into small fists at her sides. Thin black manga motion lines behind her stride, from him to the left edge. {HANDS} {NOTEXT}
- shows: он на коленях с кувшином в руках и пеной в волосах смотрит ей вслед; она обиженно уходит влево за край кадра
- time: night
- avoid: 0.10 0.05 0.22 0.30; 0.55 0.20 0.22 0.42
- papik: 0.68 0.33
- kuni: 0.21 0.15

### towel_reverse_bare
`towel_reverse` без рубашки: она сушит ему голову, он сидит на бортике голый по пояс.
- gen: edit towel_reverse
- refs: 01_meeting/01_rain/stairs_catch
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the catgirl drying his hair with the towel, the towel, his blush and the framing exactly as they are. Change only his clothes: he is shirtless now, no shirt at all, his bare back, shoulders, arms and slim wiry torso uncovered as in the second image, only his black trousers stay on; his wristwatch and thin gold chain stay; his face, hair and pose exactly the same. {HANDS} {NOTEXT}
- shows: она сушит ему голову полотенцем; он без рубашки
- has: towel
- time: night
- avoid: 0.30 0.20 0.50 0.60; 0.37 0.19 0.07 0.10; 0.53 0.32 0.13 0.17
- papik: 0.60 0.41
- kuni: 0.41 0.24

### towel_reverse_bare_gloom
Манпу к «"Настоящую".» (5.4): её руки с полотенцем замирают, над ней мрак (волна 7 D: лицо спокойное). Вариант `towel_reverse_bare`.
- gen: edit towel_reverse_bare
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the catgirl with the towel on his head, the shirtless young man, both poses and the framing exactly as they are. Add only a classic manga gloom effect on the catgirl: a few dark vertical hatching lines hanging down over her forehead and the top of her head only, a soft shadow over her forehead and brow; her face stays fully drawn and clearly visible: both wide blank blue eyes with pupils and highlights, her nose and her small mouth, her skin tone, all clearly drawn with their outlines, never covered by a black band or blob; her cat ears drooping flat; her hands frozen on the towel. His face stays as it is. Her hair keeps exactly its dark navy-blue colour with lighter blue ends. {HANDS} {NOTEXT}
- shows: она сушит ему голову полотенцем; он без рубашки
- has: towel
- time: night
- avoid: 0.30 0.20 0.50 0.60

### tail_sway_bare
«Хвост медленно ходит туда-сюда»: движение хвоста нарисовано (манга-штрихи движения), его рука у края голая.
- gen: edit tail_sway
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the girl's legs, dress and apron and the framing exactly as they are. Change only two things. 1) Her long blue cat tail is in motion, swaying from side to side: draw it with manga motion effects, a soft motion blur smear along the tail, two or three curved white speed lines following its arc, and one faint translucent afterimage of the tail a little to the side. 2) The man kneeling at the right edge is shirtless: his arm is bare skin, no black sleeve; his black trousers stay. {NOTEXT}
- shows: хвост в движении (штрихи, смаз); его голая рука у края
- time: night
- avoid: 0.30 0.30 0.40 0.50

## 5.6 Родители

### phone_speaker
- gen: ref, 1216x832
- time: none
- refs: docs/locations/mansion/bathroom.webp
- prompt: New panel for the same anime manga. {STYLE} Close view in the same bathroom: a smartphone lies on the edge of the marble sink, screen up and glowing, a gilded mirror above and a candle behind it out of focus, a damp towel next to it. The screen is blank, plain flat dark grey. Nobody in the frame. {NOTEXT} {IPHONE}
- screen: 0.35 0.40 0.30 0.30
- avoid: 0.30 0.35 0.40 0.40

### ears_up
- gen: ref, 1216x832
- time: none
- refs: docs/characters/kuni/kuni-face.png docs/locations/mansion/bathroom.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up of the catgirl from the first image, head and shoulders, in the steamy candlelit bathroom: both blue cat ears shot straight up, eyes wide and shining, her lips parted, a blush across her cheeks, a small fang; she has just heard something that made her heart jump. {NOTEXT}
- avoid: 0.20 0.05 0.60 0.85
- kuni: 0.50 0.45

### towel_alone
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/bathroom.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} The same bathroom, empty now, steam thinning. {KUNI} (second image) stands alone, holding the damp white towel against her chest in both hands, head tilted down, a small private smile, ears half up. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.70
- kuni: 0.50 0.40

## 5.6б Краска

### towel_alone_hurt
«Полотенце в её руках так и висит. Мокрое.» после «настоящую» и его ухода (волна 8 D: на `towel_alone` она улыбалась и краснела, оба читателя). Вариант `towel_alone`.
- gen: edit towel_alone
- prompt: {EDIT_STYLE} The first image is the base: keep the bathroom, the catgirl, her place, the towel in her hands and the framing exactly as they are. Change only her face and posture: no smile and no blush at all; her eyes look down at the floor, empty and dull; her lips pressed together; her cat ears drooping flat; the damp towel hangs limp from her hands at her chest; a light classic manga gloom effect: a few faint dark vertical hatching lines over her forehead. Her hair keeps exactly its dark navy-blue colour with lighter sky-blue ends. {HANDS} {NOTEXT}
- has: towel
- time: night
- avoid: 0.30 0.20 0.40 0.70
- kuni: 0.50 0.40

### yara_phone
7, `parentsCall`: «да, мам.» / «нормально. нет. ем.» — Яра всё-таки взяла трубку и односложно отвечает маме (раньше стоял `02_world/02_workshop/yara_asks`, где она просит бокс у Ирины).
- gen: edit 02_world/02_workshop/yara_asks
- phone: other
- time: day
- prompt: {EDIT_STYLE} Keep the workshop table, the lamp, the stencil board, the blue metallic helmet, the framing and the woman (her face, bun, coveralls, paint-stained hands) as they are. Change only her pose: she has put the airbrush down on the table and holds exactly ONE plain dark smartphone to her left ear with her left hand; her right hand lies empty and flat on the table next to the airbrush, nothing in it, nowhere near her face; only one phone in the whole picture; she looks down and to the side at the helmet, not at anyone, her face clearly visible, flat and tired, lips barely parted in a short reluctant answer, brows slightly drawn together, shoulders a little hunched, as if talking to her mother out of duty. {HANDS} {NOTEXT}
- purpose: Яра отвечает родителям по телефону — впервые взяла трубку (толчок Ирины), односложно
- shows: Яра у шлема с телефоном у уха, смотрит вниз
- avoid: 0.46 0.10 0.22 0.36; 0.22 0.42 0.26 0.46
- yara: 0.55 0.34

### yara_smile
7, `parentsCall`: после «ты же не обязана меня слушать» Яра улыбается шлему — без плашки, улыбка нарисована (была narrate «Яра улыбается. Шлему.» над `02_world/02_workshop/yara_helmet`).
- gen: edit 02_world/02_workshop/yara_helmet
- time: day
- prompt: {EDIT_STYLE} Keep the workshop table, the lamp, the stencil board, the blue metallic helmet, the framing and the woman (her face, bun, coveralls, paint-stained hands, the airbrush in her right hand, the blue smudge on her cheek) exactly as they are. Change only her expression: she is still bent over the helmet, eyes down on it, and a small quiet warm smile has appeared on her lips, her brows relaxed, a soft relieved look, as if smiling to the helmet rather than to anyone. Her face clearly visible in three-quarter view. {HANDS} {NOTEXT}
- purpose: Яра улыбается — шлему, а не Ирине; облегчение после звонка родителям
- shows: Яра над шлемом, тихая улыбка
- avoid: 0.30 0.05 0.34 0.50; 0.50 0.22 0.12 0.21
- yara: 0.55 0.35

### irina_breaks
7, `irinaBreaks`: «Работа» звонит ей в субботу, «отъебись.» / «я тоже человек, блядь.» и «Тишина. Только компрессор за стеной.» (раньше стояли `02_world/02_workshop/irina_paint_still` / `irina_paint_back`, там она спокойна).
- gen: ref, 1216x832
- phone: other
- time: day
- refs: docs/locations/workshop/workshop.webp docs/characters/irina/irina-face.png docs/characters/irina/irina-full.png
- prompt: New panel for the same anime manga. {STYLE} Inside exactly the airbrush workshop from the first image, cold fluorescent light, the grey-primered car hood on its paint stand. Irina — exactly the woman of the second and third images: {IRINA}; {IRINA_WORK} — has stopped painting: the airbrush lowered in her right hand by her hip, a smartphone buzzing in the chest pocket of her coveralls (its edge sticking out, lit). Her shoulders tense, jaw clenched, eyes wet and tired, no smile at all; she stands half turned towards her brother off the frame on the right, not looking at him. Waist up, her face clearly visible. Only her in the frame. {HANDS} {NOTEXT}
- shows: аэрограф опущен; телефон в нагрудном кармане комбинезона; она не улыбается
- avoid: 0.58 0.05 0.22 0.36
- irina: 0.67 0.22

### irina_snort
7, `irinaBreaks`: «…ужасно.» — после анекдота Яры она хмыкает в нос.
- gen: ref, 1216x832
- time: day
- refs: docs/locations/workshop/workshop.webp docs/characters/irina/irina-face.png docs/characters/irina/irina-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up, head and shoulders: Irina — exactly the woman of the second and third images: {IRINA}; {IRINA_WORK} — lets out a reluctant snort of a laugh through her nose, her eyes still red-rimmed and wet, a crooked half-smile she is trying to hold back, her head slightly lowered. Behind her, out of focus, the airbrush workshop of the first image with cold fluorescent light. {NOTEXT}
- shows: она хмыкает, глаза красные, кривая полуулыбка
- avoid: 0.36 0.08 0.36 0.56
- irina: 0.54 0.36

### yara_eyes
- gen: ref, 1216x832
- time: none
- refs: docs/characters/yara/yara-face.png 02_world/04_care/workshop_yara
- prompt: New panel for the same anime manga. {STYLE} Close-up of Yara (the face from the first image), looking up at someone off-frame with an unguarded, slightly wet-eyed gaze, a short surprised laugh at the corner of her mouth. Behind her, out of focus, the blue metallic helmet and the cold garage light from the second image. {NOTEXT}
- avoid: 0.20 0.05 0.60 0.85; 0.56 0.19 0.29 0.58
- yara: 0.66 0.48

### papik_looks_away
5.7, «Ты правильно сделала»: Яра впервые спрашивает о нём самом («а ты чем живёшь?» … «тебе одиноко?» — «…ну да. а что?» — «ничего. видно, что ты закрытый в себе.»). Немая панель после её последней реплики: он отводит взгляд, смотрит вдаль.
- gen: edit 02_world/04_care/workshop_yara
- refs: docs/characters/owner/papik-dream-face.png
- time: day
- prompt: {EDIT_STYLE} Keep the same garage workshop, the cold fluorescent light, the same man (the face and hair of the second image) and his clothes exactly as they are. New camera: a medium close-up of only him, from the chest up, as he still leans with one forearm on Yara's grey table; she is out of the frame, only the edge of the blue metallic helmet on its stand at the far right edge, out of focus. He has turned his head away from the helmet and from her, to the left of the frame, and looks past everything into the distance, toward the high garage window with the grey daylight, brown eyes unfocused, lips closed, the face quiet and withdrawn, a little tired, not sad-dramatic: the look of a man who has just been seen through and does not want to answer. Behind him, out of focus, the workbench wall with the respirators and the paint stand. Plenty of empty wall above and left of his head. {HANDS} {NOTEXT}
- purpose: немая пауза: Яра попала в точку («закрытый в себе»), он не отвечает и смотрит в сторону
- shows: он у стола Яры, голова отвёрнута, взгляд вдаль
- papik: 0.55 0.35

## 5.7б Пять минут

### irina_car_wait
После кружка Ирина за рулём, ключ в замке не повёрнут: «эти пять минут — мои». Та же машина, что в гл. 4 (`02_world/02_workshop/car_lap`), но с переднего пассажирского.
- gen: ref, 1216x832
- refs: 02_world/02_workshop/car_lap docs/characters/irina/irina-face.png docs/characters/irina/irina-full.png 02_world/02_workshop/mirror_brow
- prompt: New panel for the same anime manga. {STYLE} Inside exactly the car of the first image (grey fabric upholstery, the same rear-view mirror with the plain pine-tree air freshener as in the fourth image), but now the camera is in the front passenger seat looking left at the driver. Evening, the car is parked and the engine is off: through the windscreen an empty wet lot by a garage under one yellow streetlight, dusk. Use the first image ONLY for the car interior; whoever sits in it there is not Irina, ignore her look. Irina — exactly the woman of the second and third images: {IRINA}; {IRINA_WORK}; hair not tied back: the shaved left temple and the long braid over her right shoulder; the coveralls bright burnt orange, NOT dark, NOT navy; nothing around her neck — sits behind the steering wheel on the LEFT side of the car (left-hand drive, the wheel in front of her), both hands resting loosely on the bottom of the wheel, the car key in the ignition, NOT turned. She leans her head back on the headrest, eyes half closed, a tiny tired private half-smile: she is resting, not driving. Only the edge of the passenger: his knee in black trousers at the lower right corner. Quiet, warm-grey light. {HANDS} {NOTEXT}
- shows: ключ в замке; руки на руле
- avoid: 0.50 0.05 0.30 0.45; 0.65 0.21 0.12 0.19
- irina: 0.70 0.30
- time: evening

### irina_keys_star
Её деталь не про отчёт (волна 3 D: «об Ирине кроме отчёта ничего»): на ключе брелок, её первая работа на кружке.
- gen: edit irina_car_wait
- refs: docs/characters/irina/irina-full.png
- prompt: {EDIT_STYLE} Change the shot into a close-up of the car ignition from the first image: the car key in the ignition, NOT turned, and hanging from the key ring a small flat metal keychain tag airbrushed by hand: a lopsided yellow five-pointed star on a dark blue background, clumsy beginner work, the paint a little uneven, one ray of the star noticeably crooked, a chip on the edge. Irina's paint-spotted fingers in the burnt-orange coverall sleeve rest at the bottom of the steering wheel at the edge of the frame. Evening light from the streetlight. {HANDS} {NOTEXT}
- shows: ключ в замке; брелок с кривой жёлтой звездой
- time: evening
- avoid: 0.30 0.30 0.40 0.45

### car_phone
Его телефон в той же машине (экран рисует движок): «ты скоро?» — «пять минут. сестра.» — «сестра — это важно. сиди.»
- gen: edit irina_car_wait
- refs: 01_meeting/05_chats/phone
- prompt: New panel for the same anime manga. {STYLE} Close-up inside exactly the parked car of the first image, evening, from the passenger seat: a man's LEFT hand holds a modern black smartphone upright in the middle of the frame, screen facing the viewer; we see only his hand and forearm with the rolled-up black shirt sleeve and the silver steel wristwatch on this LEFT wrist (exactly as in the second image). The phone screen is completely blank, plain flat dark grey, evenly lit, nothing on it, no interface. Behind the phone, out of focus, the woman at the steering wheel from the first image with her head back on the headrest, the grey upholstery, the wet lot with the streetlight through the windscreen. The phone takes the middle two thirds of the frame height and stands straight, not tilted. {HANDS} {NOTEXT} {IPHONE}
- screen: 0.42 0.185 0.17 0.53
- avoid: 0.40 0.15 0.22 0.60; 0.62 0.08 0.26 0.40
- time: evening

## 5.9 Ника

### nika_call_twirl
«слушай, а я пикми?» — «а почему ты спрашиваешь?» — «да просто… не знаю»: в конце «ютуба на двоих», после диплома,
её неуверенность жестом, а не подписью (автор 2026-11-30: «*крутит волосы*»).
- gen: edit 02_world/04_care/nika_call
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same cramped dorm room, the same lamp, the shelf, the hoodie and the headphones, the same framing. Change only her pose and face: Nika (the woman of the second image) twirls a strand of her short bob around her index finger by her cheek, her eyes slide away from the camera down to the side, a shy uncertain half-smile, a faint blush, shoulders slightly raised, as if she has just asked something awkward and regrets it. Her hair stays the same short messy dark ash-brown bob with blunt bangs, the strand stays short. {HANDS} {NOTEXT}
- time: night
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45

### kuni_at_door_night
Ночная пара `kuni_at_door` для 5.8б (Ника): смех из кабинета ночью, а коридор был утренний (ArtContinuity: время суток).
- gen: edit 03_memory/02_locked/kuni_at_door
- prompt: {EDIT_STYLE} The first image is the base: the same corridor, the same girl asleep on the floor against the door, the same pose and framing. Change only the time of day: it is late at night now. The windows show a dark blue night sky, no daylight anywhere; the room is lit only by a dim cold blue moonlight from the window and warm low lamp or sconce light, deep soft shadows, the colours darker and cooler. A thin line of warm light under the study door at the end. And her dress is her usual short black maid dress: the skirt ends at mid-thigh with a white frilled hem, a short white frilled apron, black thigh-high stockings and black shoes visible on her drawn-up legs; NO long skirt, NO floor-length white apron (reader wave w6 D: the next page shows the short dress). She has exactly ONE blue cat tail, a single continuous tail curled on the floor beside her. The end window shows a dark rainy night with rain streaks on the glass, no moon. {NOTEXT}
- time: night
- avoid: 0.55 0.35 0.30 0.45

### kuni_at_door_ear_night
Ночная пара `kuni_at_door_ear`: одно ухо к двери, ночь. Портретный крупный план на всю страницу 5.8б (волна 7 D: зум
альбомного кадра был мыльным, длинная юбка и луна против короткого платья и дождя на соседней странице, и оба читателя
видели спящую, а не слушающую).
- gen: ref, 832x1216
- refs: kuni_at_door_night docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} The first image is the scene: the same night corridor, the same dark study door and green wallpaper, the same rainy night, only now a closer vertical shot. The petite catgirl maid from the references (long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers, bright blue eyes, a black choker with a small golden bell, her short black maid dress with short puffed sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs, white frilled apron and headband, black thigh-high stockings) sits on the floor with her back against the wall right beside the closed study door, knees drawn up, arms around her knees. She is AWAKE and listening: her eyes are half-open, looking down and sideways towards the door, a quiet sad little smile. Her head is tilted towards the door. Her ear nearer the door is clearly rotated sideways and flattened towards the door like a cat listening to a sound behind it, the other ear upright. A thin line of warm light under the door falls across the floor near her feet. Dim cold blue night light, warm sconce glow, deep soft shadows. Upper two thirds of the frame: the door and the wall with space above her head. {HANDS} {NOTEXT}
- shows: одно ухо повёрнуто к двери
- time: night
- kuni: 0.5 0.62

### nika_diploma
5.8б: её диплом на общем экране: пустая общага, коридор с облупленной краской и одно горящее окно на третьем этаже.
- gen: ref, 1216x832
- time: none
- refs: 02_world/04_care/nika_call
- prompt: New panel for the same anime manga. {STYLE} The whole frame is a screen-shared 3D architectural visualisation (a careful, slightly unfinished render): a cut-away model of an old Soviet five-storey student dormitory at dusk. In front, the ground-floor corridor through the cut-away wall: peeling green paint, a tiled floor, long fluorescent lamps on the ceiling, empty. Higher up, the facade with rows of dark windows; on the third floor exactly ONE window is lit warm yellow, the only light in the whole building. Cool blue render light, faint grey grid on the ground. {NOTEXT}
- shows: одно горящее окно на третьем этаже
- avoid: 0.30 0.05 0.40 0.40

## Крупные планы (story/tests/art/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### phone_close
Крупный план `phone` для 03_memory/02_locked/Vera.cpp:199, 03_memory/02_locked/Vera.cpp:225: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp). Тот же кусок, что у `hand_on_phone_close`: панель на Vera.cpp:225 меняет одну на другую.
- gen: closeup phone 0.2425 0.2873 0.7575 0.2915
- time: night
- avoid: 0.300 0.000 0.475 1.000
- screen: 0.3267 -0.2651 0.4092 1.5607
- prompt: the same as the first image.

### bath_wash_lean_close_base
Крупный план `bath_wash_lean` для 02_world/05_second_week/HairWash.cpp:78: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp). Кусок шире панели: кусок только с его голым торсом gemini не рисует (IMAGE_PROHIBITED_CONTENT), с её лицом и его головой рисует.
- gen: closeup bath_wash_lean 0.3235 0.1000 0.4450 0.5200
- time: night
- prompt: the same as the first image.

### bath_wash_lean_close
`bath_wash_lean_close_base` с её приметами, которых не было и на общем плане: колокольчик на чокере, усы.
- gen: edit bath_wash_lean_close_base
- time: night
- refs: docs/characters/kuni/kuni-face.png
- avoid: 0.000 0.288 1.000 0.712
- kuni: 0.534 0.327
- papik: 0.889 0.519
- prompt: {EDIT_STYLE} Change only two small details on the catgirl maid: on the front of her black choker hangs a small round golden bell, and thin cat whiskers are drawn on her cheeks, exactly as on the girl in the second image. Everything else stays exactly the same: her face, expression, hair colour and length, the dress, the apron, the man, the foam, the pose, the framing, the candlelight. {NOTEXT}

## 8.1б Посылка от Мэй (2026-12-01: она вкладывается первой)

Флакон один и тот же во всех кадрах и в гл. 9 на полке: a squat square perfume bottle of smoky dark-amber glass with a heavy matte black cap, no label, nothing written on it.

### gift_parcel
День, гостиная особняка. Курьерская обёртка порвана, внутри чёрная коробка, на ней пустая бирка (надпись «от Мэй» рисует движок).
- purpose: подарок от Мэй: вещь в доме, а не уведомление
- gen: ref, 1216x832
- time: day
- refs: docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Grey rainy daylight in the living room of the first image. Close-up at chest height: the man ({PAPIK}, second image) sits on the old-gold sofa holding an opened small matte black gift box in both hands on his knees. Torn brown courier wrapping paper on the sofa beside him. On the box's open lid lies a small blank cream paper tag tied with thin twine (plain, nothing written on it). Inside the box, on black satin, a squat square perfume bottle of smoky dark-amber glass with a heavy matte black cap, no label, nothing written on it. His face at the top of the frame, puzzled and secretly pleased, a slight disbelieving smile. {HANDS} {NOTEXT}
- shows: коробка; флакон; бирка
- avoid: 0.38 0.02 0.24 0.30; 0.46 0.58 0.14 0.26
- papik: 0.52 0.22

### gift_tag
Крупно: открытая коробка у него на коленях, бирка на крышке, флакон внутри. На бирке движок пишет «от Мэй»: на общем плане `gift_parcel` она в несколько пикселей.
- purpose: прочитать, от кого посылка
- gen: edit gift_parcel
- time: day
- prompt: {EDIT_STYLE} The first image is the base. Make a close-up of the gift box only: the camera moves down and in to the box in his hands, so the open matte black box fills most of the frame; his hands hold it at the sides, his face and the sofa are out of the frame at the top. On the open lid lies the same small cream paper tag tied with thin twine, big, flat and facing the camera, its blank surface large and clearly visible (nothing written on it). Inside the box, on black satin, the same squat square perfume bottle of smoky dark-amber glass with a heavy matte black cap, no label. Same grey rainy daylight. {HANDS} {NOTEXT}
- shows: бирка; флакон
- screen: 0.49 0.16 0.22 0.16 8
- avoid: 0.40 0.40 0.30 0.50

### gift_spray
Он пшикает на запястье. Звук рисует движок (sfx «пшш»).
- purpose: он примеряет её запах
- gen: ref, 1216x832
- time: day
- needs: gift_parcel
- refs: gift_parcel docs/characters/owner/papik-dream-face.png
- prompt: New panel for the same anime manga. {STYLE} The same living room, the same grey rainy daylight and the same man on the old-gold sofa as in the first image. Medium close-up: he holds the same smoky dark-amber square perfume bottle with the heavy black cap in his LEFT hand (the silver wristwatch on that wrist) and sprays it onto the inside of his RIGHT wrist (the thin gold chain bracelet on that wrist); a small soft cloud of mist between the bottle and the wrist, thin black manga motion lines around the spray. His face is in the frame above his hands, eyes half closed, a small surprised smile. The opened black box on his knees. ONE single picture of one moment: not two panels, not a split image, no diptych. {HANDS} {NOTEXT}
- shows: флакон; брызги
- needs: gift_parcel
- avoid: 0.40 0.05 0.30 0.40
- papik: 0.55 0.25

### kuni_sniff_perfume
Куня в дверях гостиной: чужой запах. Уши назад, нос морщится, хвост распушён. Ревность без слов (её реплика — от настоящей Куни).
- purpose: она чует чужой запах в доме
- gen: ref, 832x1216
- time: day
- refs: docs/locations/mansion/living.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} Grey rainy daylight. The tall doorway of the living room of the first image. In it stands the petite catgirl maid from the second and third images: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with SHORT PUFF SLEEVES ending in a white frill (bare forearms, no cuffs) and a black bow, white frilled apron, white frilled headband, black stockings. She has stopped mid-step with one hand on the door frame, sniffing the air: her nose wrinkled, her eyes narrowed and sideways, her cat ears flattened back, her tail puffed up big behind her. A few short wavy manga scent lines drift in the air in front of her nose. Small dark gloom lines over her head. Her face clearly visible, her hair exactly the colours of the reference. {HANDS} {NOTEXT}
- shows: она нюхает
- avoid: 0.25 0.10 0.50 0.35
- kuni: 0.50 0.25

## VN: спрайт и фоны

### corridor_empty
Коридор кругов 1–2 до лишней двери: `03_memory/04_edge/cat_wait_bare` без кота (reader review w3 F #7: на дальнем плане кот у её ног
стоял под плашкой и просвечивал сквозь неё призраком). Во сне коридор пустой: ни двери, ни кота.
- gen: edit 03_memory/04_edge/cat_wait_bare
- prompt: {EDIT_STYLE} Keep the corridor, the carpet, the moonlight stripes, the end window, the doors and the framing exactly as they are. Change only this: remove the cat completely; the carpet where it sat is empty, with the same moonlight stripes across it. {NOTEXT}
- time: night
