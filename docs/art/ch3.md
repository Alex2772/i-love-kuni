# Арт: глава 3 «Чужие чаты» (сон)

Бытовая неделя, мука и чаты. Канон: `docs/characters/`, `docs/locations/mansion/`. Текста на картинках нет, экраны пустые. Формат — `docs/art/README.md`.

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

## 3.1 Завтрак

### phone_buzz
- gen: ref, 1216x832
- time: morning
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png
- prompt: {STYLE} Close-up on the long oak kitchen island, morning sun. A modern black smartphone lies screen up on the wood buzzing, the screen is a completely blank evenly lit pale-grey screen with nothing on it; a white teacup beside it has crept a few centimetres away and a tiny wave of tea shows in it. A bare small hand and bare forearm (no sleeve, no cuff) reach in from the edge. No face. {HANDS} {IPHONE}
- screen: 0.17 0.52 0.42 0.21 14

### breakfast
- gen: ref, 1216x832
- time: morning
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} The same kitchen as in the first image in pale grey MORNING daylight (bright overcast sky in the windows, no golden sunset glow, no orange light, candles not lit). The girl ({KUNI}, {MAID}, exactly as in the second and third images, with the short puffy black sleeves with a white frill at the shoulders and bare forearms) stands behind the oak island holding a smartphone in one hand in front of her chest as if TYPING a text message: the phone is NOT at her ear, the screen faces her, her thumb is on the screen, medium shot, she is seen in three-quarter side view standing at the side of the island, her face turned in profile toward the phone in her hand, head bowed, eyelids lowered, both eyes looking at the phone screen, absolutely not facing or looking at the camera, a small smile, while she butters a slice of toast with a knife in the other hand, her tail waving. {HANDS} {IPHONE}
- avoid: 0.55 0.08 0.35 0.55; 0.60 0.17 0.12 0.20
- kuni: 0.66 0.27

### sofa_glance
Романтическая лестница, ступень 3 (EDITS «Романтическая ветка»): первый раз он ревнует, молча. Вечер, диван; она листает телефон, он смотрит на её экран боком.
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/living.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} The same living room as in the first image in the evening: the white marble fireplace with a low fire, the old-gold velvet sofa, warm candlelight, dark rain on the tall windows. On the sofa side by side with a hand's width between them sit the petite catgirl ({KUNI}, {MAID}, exactly as in the second and third images, with the short puffy black sleeves with a white frill at the shoulders and bare forearms) on the left, curled sideways with her legs up, thumbs typing on a smartphone, a little smug smile, one ear turned towards him, and the man ({HIM}, {SHIRT}) on the right holding a book he is clearly not reading: his head is turned and his eyes slide sideways at her phone screen, jaw set, a stiff offended face, eyebrows drawn together. Both faces are clearly visible. {HANDS} {IPHONE}
- avoid: 0.43 0.27 0.20 0.25; 0.67 0.15 0.17 0.30
- kuni: 0.50 0.40
- papik: 0.75 0.30

### papik_kitchen
His face at the kitchen island in the morning: his own frame for the ■■■■ reaction at breakfast (nameBeat), where his line sat on her close-up.
- gen: ref, 1216x832
- time: morning
- refs: docs/locations/mansion/kitchen.webp docs/characters/owner/papik-dream-face.png docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} The same kitchen as in the first image in pale grey MORNING daylight (bright overcast sky in the windows, no golden glow, candles not lit), blurred behind him. Close-up, head and shoulders, of the man from the second and third images ({HIM}, {SHIRT}, thin gold chain) sitting at the oak island with a cup of tea, looking across the island at someone out of the frame on the right, a sleepy deadpan face, one eyebrow slightly raised. {HANDS} No text, no letters, no speech bubbles.
- avoid: 0.38 0.03 0.25 0.42
- papik: 0.50 0.22

### papik_kitchen_shout
«НЕ НАЗЫВАЙ МЕНЯ ТАК» on his own face at breakfast (ch3 Breakfast, ch5 Morning): on her frame the shout read as hers (Story.ShoutStandsOnItsSpeaker).
- gen: edit papik_kitchen
- time: morning
- prompt: {EDIT_STYLE} Change only his expression: he is now shouting in a flash of anger, mouth wide open, teeth showing, eyebrows drawn together, eyes narrowed and glaring to the right at someone out of the frame. Everything else stays exactly the same: his hair, the black shirt, the chain, the cup, the kitchen, the grey morning light. No text, no letters, no speech bubbles.
- avoid: 0.38 0.03 0.25 0.42
- papik: 0.50 0.22

### papik_kitchen_laugh
«Ржёт так, что давится чаем» at breakfast (`ch2/Pubert`, roasted): the scene is at breakfast, not on the evening sofa (reader review full-w2-B #2).
- gen: edit papik_kitchen
- time: morning
- prompt: {EDIT_STYLE} Change only his expression and pose: he bursts out laughing so hard that he chokes on his tea, eyes squeezed shut, mouth wide open, one hand at his mouth, a little tea splashing from the cup onto the saucer. Everything else stays exactly the same: his hair, the black shirt, the chain, the kitchen, the grey morning light. No text, no letters, no speech bubbles.
- avoid: 0.38 0.03 0.25 0.42
- papik: 0.50 0.22

### papik_kitchen_stir
His nervous stir under «Одиннадцать сообщений» at breakfast (ch3 Breakfast, «звяк-звяк-звяк»): he stirs his tea for the fidget, not the sugar (the author, 2026-11-25); in papik_kitchen the frame had no spoon at all.
- gen: edit papik_kitchen
- time: morning
- prompt: {EDIT_STYLE} Change only his hands and the cup. Exactly two hands, two arms, no third hand anywhere. His RIGHT hand with the very thin gold chain bracelet (on the LEFT of the picture, the hand that held the cup) now holds a small silver teaspoon in the tea by its handle and stirs it round and round absent-mindedly, the spoon clearly visible in the cup, the cup standing on its saucer on the island. His LEFT hand with the silver steel wristwatch (on the RIGHT of the picture) rests flat on the island beside the saucer exactly as before, it does not move, a small swirl on the surface of the tea, thin black manga motion lines circling around the spoon in the cup. He still looks across the island to the right with the same sleepy deadpan face, one eyebrow slightly raised. Everything else stays exactly the same: his hair, the black shirt, the chain, the watch, the cup and saucer, the kitchen, the grey morning light. No text, no letters, no speech bubbles.
- avoid: 0.38 0.03 0.25 0.42
- papik: 0.50 0.22

### spoon_base
Основа `spoon` (рука была его, с часами; отражение не перевёрнуто, reader review full-w1-B п.12).
- gen: ref, 1216x832
- time: morning
- refs: docs/locations/mansion/kitchen.webp docs/characters/owner/papik-dream-face.png
- prompt: {STYLE} Extreme close-up of a polished silver teaspoon held up: in its convex back the small distorted reflection of the face of the man from the second image ({HIM}), tired and unsure, warm kitchen blurred behind. Only the spoon, a bit of his hand with the silver watch on the LEFT wrist. {HANDS}

### spoon
- gen: edit spoon_base
- time: morning
- refs: breakfast docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} Change two things. 1) The hand holding the spoon is now the girl's: a small slender delicate feminine hand with a bare slim wrist and bare forearm (no watch, no bracelet, no sleeve, no cuff, no fabric on the arm), exactly like the bare hands of the girl in the second and third images; she holds the spoon upright by the end of the handle between thumb and two fingers. 2) The spoon shows its FRONT, the hollow concave bowl, and in it the man's face is reflected UPSIDE DOWN: his chin at the top of the bowl, his hair at the bottom, small and distorted by the curve, the same face as now (tired, unsure, caught peeking). Keep the bright morning kitchen of the second image softly blurred behind (pale grey daylight from the windows, no candles). {HANDS}
- shows: её рука держит ложку; его отражение вверх ногами
- avoid: 0.38 0.15 0.26 0.55

### spoon_grey
- gen: ref, 1216x832
- time: morning
- refs: docs/locations/mansion/kitchen.webp docs/characters/governess/governess-full.png
- prompt: {STYLE} The same extreme close-up of a polished silver teaspoon in a hand with a silver watch on the LEFT wrist: in its convex back is no face, instead a small distorted pale grey dress with a high buttoned collar standing where his reflection should be, warm kitchen blurred behind. Quiet and eerie. {HANDS}

## 3.2 Пубертат

### scold
- gen: ref, 1216x832
- refs: docs/locations/mansion/kitchen.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- time: morning
- prompt: {STYLE} Same kitchen as in the first image but in pale MORNING daylight: the windows show bright overcast morning daylight, a white-grey sky, no sunset glow, no dusk, no orange evening light, the candles are not lit. Exactly TWO people in the picture, one man and ONE girl, no one else. The man ({HIM}, {SHIRT}, exactly as in the second image) has just set a teacup down on the oak island and sits stiffly; the girl ({KUNI}, {MAID}, third and fourth images) stands opposite him with her head lowered, ears flat and drooping, tail hanging, hands clasped before her, looking at the floor, wearing the short puffy black sleeves with a white frill at the shoulders exactly as in the third image (forearms bare). A tense silent mood. {HANDS}
- avoid: 0.20 0.10 0.60 0.60
- papik: 0.69 0.36
- kuni: 0.30 0.36

### note_no
- gen: ref, 1216x832
- time: morning
- refs: docs/locations/mansion/kitchen.webp
- prompt: {STYLE} Still life on the oak kitchen island, morning light: a white teacup on a saucer, and on the saucer a small paper note folded in half, blank, no writing visible at all. A few toast crumbs. No people, no hands. No text.
- screen: 0.565 0.595 0.123 0.108 -26

## 3.3 Галерея

### sofa_phones_oldphone
Прежняя `sofa_phones` (файл в `art/base/ch3/`): телефон не по канону (одна камера (XR/SE), серебристый); база правки телефона (автор, 2026-11-22).
- gen: ref, 1216x832
- refs: docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} The same living room as in the first image, evening, fireplace on the left. The man ({HIM}, {SHIRT}, second image) and the girl ({KUNI}, {MAID}, third image) sit shoulder to shoulder on the old-gold velvet sofa bending over her smartphone, whose screen is a completely blank evenly lit pale-grey screen with nothing on it, lit softly by it; her ear brushes his cheek. Curious, relaxed. {HANDS} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### sofa_phones
- gen: edit sofa_phones_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone the two of them hold: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: the man's face, brown eyes, dark chestnut-brown hair, clothes, watch, bracelet and pose stay the same; the catgirl's long dark navy-blue hair with lighter blue tips keeps exactly its colour and shape (not teal, not lighter), her face, blue eyes, ears, maid headband, choker with the bell, clothes and pose stay the same; their hands, the sofa, the fireplace, the room, the light and the framing. Exactly one such phone. No text, no letters.
- time: evening
- avoid: 0.20 0.20 0.60 0.55; 0.49 0.25 0.11 0.15; 0.62 0.41 0.09 0.14
- papik: 0.55 0.33
- kuni: 0.67 0.48
- screen: 0.55 0.61 0.10 0.13

### laugh_together
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} The same living room, fireplace glow. The man ({HIM}, {SHIRT}) and the girl ({KUNI}, {MAID}) sit shoulder to shoulder on the sofa both laughing out loud, her eyes squeezed shut and her fang showing, him with his head thrown back and a real wide smile, her tail curling around his arm. Warm and happy. Exactly as in their references. {HANDS}
- avoid: 0.20 0.15 0.60 0.60
- papik: 0.71 0.25
- kuni: 0.55 0.35

### laugh_together_night
«Он ржёт… Они смеются на одной ноте» в 19:31 (`ch2/Gallery`) и «Договор» вечером (`ch2/Records`). За окнами был день (reader review full-w5-B: «19:31, а за окнами светло»).
- gen: edit laugh_together
- time: evening
- prompt: {EDIT_STYLE} Change only the time of day: it is late evening, after dark. Every window behind the sofa shows a dark blue night sky, no daylight, no sunlight, no bright white glass. The room is lit only by the fireplace and the candles, warm orange light on their faces, deep warm shadows. Keep exactly the same: both people, their faces, expressions and poses, her tail around his arm, the clothes and hair (her maid dress has short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs), the sofa, the fireplace, the camera and composition. {HANDS} No text, no letters, no speech bubbles.
- avoid: 0.20 0.15 0.60 0.60
- papik: 0.71 0.25
- kuni: 0.55 0.35

### phone_kuni_eve
Тот же кадр, что `ch2/phone_kuni`, но вечером: стр.79 («Вечером она сама притаскивает ему телефон») на второй панели
показывала светлое окно. Утренняя `phone_kuni` остаётся в `Pubert`.
- gen: edit ch2/phone_kuni
- time: evening
- prompt: {EDIT_STYLE} Change only the time of day: it is now EVENING after sunset. The tall window in the background shows a dark navy-blue dusk sky, almost night, no daylight and no bright pale sky at all, and the window panes are dark. The room is lit only by the warm fireplace glow and the candles on the right, deeper warm shadows. Keep exactly as they are: the phone and its blank grey screen, both hands, the finger, the mirror, the fireplace, the rug, the camera angle. {IPHONE}
- avoid: 0.40 0.12 0.20 0.55
- screen: 0.415 0.145 0.163 0.49

## 3.4 Ночью

### study_night
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/study.webp docs/characters/owner/papik-dream-full.png docs/props/oracle/oracle.webp
- prompt: {STYLE} The study at night, the same room as in the first image, seen from the door: only the green lamp, a few candles and the laptop screen light the room. The man ({HIM}, {SHIRT}, second image) sits from behind at the big desk facing the east window, the open laptop in front of him whose screen is a completely blank evenly lit pale-grey screen with nothing on it. In the far dark corner by the south window the brass Oracle machine, exactly the Oracle from the reference docs/props/oracle/oracle.webp: a brass automaton with NO glass dome (the brass gears on top are open), two round glass bulbs on curved brass arms at the front, ONE wide horizontal paper slot in the front, a lever on its right side. Quiet, night. {HANDS}
- avoid: 0.35 0.35 0.30 0.35
- papik: 0.60 0.53
- screen: 0.50 0.63 0.05 0.06

### study_laptop
Крупный план: экран ноутбука, на который движок выводит текст (комментарии Изи, личка Ники). В `study_night` экран был
5% кадра, текст на нём не читался (скрин 11-23-39). Правило: экран с текстом занимает не меньше ~⅓ ширины панели.
- gen: ref, 1216x832
- time: night
- refs: study_night docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} Close-up of the same study at night as in the first image, seen from just behind and above the man's right shoulder (only the back of his dark-chestnut head with the shaved left side and his shoulder in black shirt {SHIRT} are visible, his hands on the keyboard at the bottom edge): the open laptop on the green-topped desk fills the middle of the picture, its big screen faces the camera straight on and is a completely blank evenly lit pale-grey screen with nothing on it, no text, no video, no window frames. Next to it the green banker's lamp and a candle on the left, the dark east window with rain at the top right, the globe and the bookshelf softly blurred behind. Quiet night mood. {HANDS}
- shows: большой пустой экран ноутбука
- avoid: 0.25 0.28 0.47 0.46; 0.75 0.0 0.25 0.5
- papik: 0.88 0.15
- screen: 0.255 0.295 0.455 0.425

### study_night_call
`study_night` во время созвона с Никой (`ch2/Nika`: «Второй час в войсе с Никой»): на нём не было гарнитуры, войса не было видно (reader review full-w11 b).
- gen: edit study_night
- time: night
- prompt: {EDIT_STYLE} One change only: the man sitting at the desk now wears a dark over-ear gaming headset on his head, the black headband over the top of his dark chestnut hair and the big round black ear cups over his ears, a thin black cable running down to the laptop. Keep everything else exactly as it is: the room, the Oracle machine in the corner, the green lamp, the candles, the blank laptop screen, his black shirt, his pose, the night light, the camera and the framing. {HANDS} No text, no letters, no logos.
- shows: на нём гарнитура
- avoid: 0.35 0.35 0.30 0.35
- papik: 0.60 0.53
- screen: 0.50 0.63 0.05 0.06

### study_laptop_call
`study_laptop` с той же гарнитурой (созвон с Никой).
- gen: edit study_laptop
- time: night
- prompt: {EDIT_STYLE} One change only: the man whose head and shoulder we see from behind now wears a dark over-ear gaming headset: the black headband over the top of the back of his head and one big round black ear cup over his ear at the edge of the frame, a thin black cable running down toward the laptop. Keep everything else exactly as it is: the big blank pale-grey laptop screen (completely empty), his hair with the shaved left side, his black shirt, his hands on the keyboard, the green lamp, the candle, the rainy window, the globe, the books, the night light, the camera and the framing. {HANDS} No text, no letters, no logos.
- shows: большой пустой экран ноутбука; гарнитура на нём
- avoid: 0.25 0.28 0.47 0.46; 0.75 0.0 0.25 0.5
- papik: 0.88 0.15
- screen: 0.255 0.295 0.455 0.425

### study_laptop_half
Кадр крышки (`gesture::Drag.frames`, «Он закрывает ноутбук. Не пишет.»): игрок сам опускает крышку — на полпути.
- frozen: выровнен по `study_laptop` и вклеен в него только по ноутбуку и рукам (`tools/art/merge_frame.py data/img/ch3/study_laptop.webp data/img/ch3/study_laptop_half.webp 0.14 0.18 0.62 0.82`): иначе комната дрожит при смене кадров
- gen: edit study_laptop
- time: night
- prompt: {EDIT_STYLE} One change only: the laptop lid is half closed, tilted far forward toward the keyboard, the screen now seen at a steep angle from above, its glow dimmer; his hands have left the keyboard and rest on the desk at the bottom edge, on both sides of the laptop. Keep exactly the same: the man, the back of his head and his shoulder, the green lamp, the candle, the window with rain, the globe, the books, the desk, the light, the camera and the framing. {HANDS} No text anywhere, no letters.
- avoid: 0.25 0.28 0.47 0.46; 0.75 0.0 0.25 0.5

### study_laptop_shut
Кадр крышки (`gesture::Drag.frames`): ноутбук закрыт. Остаётся картинкой панели.
- frozen: выровнен по `study_laptop` и вклеен в него только по ноутбуку и рукам (`tools/art/merge_frame.py data/img/ch3/study_laptop.webp data/img/ch3/study_laptop_shut.webp 0.14 0.18 0.62 0.82`): иначе комната дрожит при смене кадров
- gen: edit study_laptop_half
- time: night
- prompt: {EDIT_STYLE} One change only: the half-closed lid in the input image is pushed the rest of the way down: it is folded all the way DOWN and lies flat on top of the keyboard, so the laptop is now only a thin flat closed grey slab lying low on the desk, seen from above at an angle; NOTHING stands upright where the screen was: in that place the dark wood wall, the window with rain and the globe behind are now visible. No screen, no glow, no logo. His hands rest on the desk in front of the closed laptop at the bottom edge. Keep exactly the same: the man, the back of his head and his shoulder, the green lamp, the candle, the window with rain, the globe, the books, the desk, the light of the lamp and the candle, the camera and the framing. {HANDS} No text anywhere, no letters.
- avoid: 0.25 0.28 0.47 0.46; 0.75 0.0 0.25 0.5

### plaid_door
Стр.84 (`0111_ch2-Nika`): мужик в кресле у камина не был похож на Папика, кресло не то. Теперь он сидит там же, где в
`study_night`: за столом у лампы, спиной к двери, тот же стул, та же рубашка, референс Папика.
- gen: ref, 1216x832
- time: night
- refs: study_night docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-shirt.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} The same study at night as in the first image, now seen at an angle from the west side of the room: on the right the big desk with the green banker's lamp, a candle and the open laptop, the man ({HIM}, {SHIRT}, exactly the man from the second image: dark chestnut hair with the shaved left side, black shirt) sits at it in the SAME dark wooden chair with the dark upholstered back as in the first image, seen from behind and slightly from the side, his back turned to the door, his face turned to the laptop, he does not turn around. On the left side of the picture the west door is open, warm light from the hall behind it, and the girl ({KUNI}, {KSHIRT}, exactly as in the third and fourth images) stands in the doorway holding a folded red-green plaid blanket against her chest, looking at his back with a soft worried face. No fireplace and no armchair in this picture. {HANDS}
- avoid: 0.12 0.15 0.22 0.55; 0.45 0.15 0.40 0.45
- papik: 0.62 0.32
- kuni: 0.25 0.30

### study_night_laugh
`ch2/Nika`, низ 2-й страницы: «Он смеётся. Негромко.» было плашкой над тем же общим планом, что открывал сцену. Смех
нарисован, плашка убрана; следующая страница — Куня в дверях, которого он не видит.
- purpose: он смеётся над шуткой Ники, тихо, один в ночном кабинете
- needs: study_night_call
- gen: edit study_night_call
- time: night
- prompt: {EDIT_STYLE} One change only: the man at the desk is now laughing quietly: he leans back a little in the chair, his head tilted down and turned slightly to the left so a sliver of his face in profile shows (closed eyes, a wide grin), one hand raised to his mouth, his shoulders shaking, with a few short thin black manga shake lines beside his shoulders and head. He still wears the dark over-ear headset. Keep everything else exactly as it is: the room, the Oracle machine in the corner, the green lamp, the candles, the blank laptop screen, his black shirt, the night light, the camera and the framing. {HANDS} No text, no letters, no logos.
- avoid: 0.35 0.35 0.30 0.35
- papik: 0.60 0.53

### plaid_door_hanging
`ch2/Nika`: «Плед на ручку. Колокольчик она держит пальцем, чтоб не звякнул.» было плашкой над повешенным пледом без неё.
Теперь это видно: она вешает плед и зажимает колокольчик в горсти (несколькими пальцами), чтобы не звенел: с одним указательным казалось, что она нарочно брынькает.
- purpose: она оставляет ему плед и уходит тихо, чтобы он не услышал
- needs: plaid_door
- gen: edit plaid_door
- time: night
- prompt: {EDIT_STYLE} One change only: the girl in the doorway now hangs the folded red-green plaid blanket over the handle of the open door with one hand, and with her other hand she cups the small golden bell on her black choker: three fingers wrapped gently around it and pressing it flat against her throat, the bell almost hidden inside her loosely closed hand, clearly holding it still so it cannot ring (not touching or flicking it with a single fingertip, no pointing finger), her ears lowered, her eyes still on the man's back, a quiet sad little face. Keep exactly as they are: her long dark navy-blue hair with lighter sky-blue ends, her blue eyes, her oversized black shirt, the man at the desk seen from behind, the chair, the open laptop, the green banker's lamp, the candle, the study, the door, the warm hall light, the camera angle. {HANDS} No text, no letters.
- avoid: 0.12 0.15 0.22 0.55; 0.45 0.15 0.40 0.45
- papik: 0.62 0.32
- kuni: 0.25 0.30

### plaid_door_hung
Та же панель, но Куни в дверях уже нет («Плед на двери. Тёплый ещё», `ch2/Nika`): она ушла, плед висит на ручке.
- gen: edit plaid_door
- time: night
- prompt: {EDIT_STYLE} Remove the girl completely: nobody stands in the open doorway any more, only the empty doorway with the warm light of the hall behind it. The folded red-green plaid blanket now hangs over the door handle of the open west door, in plain view, nobody holds it. Keep exactly as they are: the man at the desk seen from behind, the chair, the laptop, the green banker's lamp, the candle, the study, the door, the lighting and the camera angle. No other person anywhere.
- avoid: 0.12 0.15 0.22 0.55; 0.45 0.15 0.40 0.45
- papik: 0.62 0.32

### plaid_door_take
`ch2/Nika`, ветка «не писать Нике»: «Он берёт с ручки плед» было плашкой над пледом на ручке и им за столом.
- purpose: он закрыл ноутбук, встал и берёт её плед: выбрал дом
- needs: plaid_door_hanging
- gen: edit plaid_door_hung
- time: night
- prompt: {EDIT_STYLE} The man has got up from the desk: the dark wooden chair now stands empty and pushed back, the laptop on the desk is CLOSED (a thin flat grey slab, no screen, no glow). He ({HIM}, {SHIRT}) now stands at the open west door on the left, in three-quarter view from behind, lifting the folded red-green plaid blanket off the door handle with both hands, his head bowed, looking down at the plaid, a soft tired face. Keep exactly as they are: the study, the green banker's lamp, the candle, the door, the empty doorway with the warm light of the hall behind it, the lighting and the camera angle. No other person anywhere. {HANDS} No text, no letters.
- avoid: 0.40 0.05 0.55 0.40

## 3.5 Мука

### flour_kitchen_base
Основа `flour_kitchen` (мука на ней и на коте почти не видна, reader review full-w1-B п.15).
- gen: ref, 1216x832
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png docs/characters/cat/cat.png
- prompt: {STYLE} The same kitchen as in the first image, afternoon sun, everything dusted with white flour. The girl ({KUNI}, {MAID}, exactly as in the second and third images) kneads dough on the oak island, a white flour smudge on her nose and cheek, concentrating, tail waving; the Bengal cat ({CAT}) sits on the island edge covered in flour like a ghost. Cosy chaos. {HANDS}
- avoid: 0.30 0.12 0.40 0.50
- kuni: 0.45 0.25

### flour_kitchen
- gen: edit flour_kitchen_base
- time: day
- refs: docs/characters/cat/cat.png
- prompt: {EDIT_STYLE} Make the flour clearly visible, everything else stays exactly as it is. The girl's bare forearms are thickly white with flour right up to the elbows, like long white gloves of powder, her hands caked in dough; big white flour smudges on her nose, on one cheek and in her fringe, white powder on the apron. The Bengal cat on the island is dusted white with flour from head to tail like a little ghost, its golden spotted fur showing through only in patches, ears back, very displeased. A light haze of flour in the air over the island. Keep her face, pose, the dough, the kitchen, the light and the camera; her maid dress has short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs. {HANDS}
- shows: руки в муке по локоть; кот в муке
- avoid: 0.30 0.12 0.40 0.50; 0.53 0.31 0.06 0.10
- kuni: 0.56 0.35

### flour_hug
- gen: ref, 1216x832
- time: day
- refs: docs/locations/mansion/kitchen.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: {STYLE} Three-quarter front view from slightly above, cropped from head to hips. The same kitchen as in the first image (window on the far wall, sink and tall window on the left, copper hood and black range on the right, oak island, stove closed, no fire, no candles, daytime light from the windows). The man ({HIM}, {SHIRT}, black trousers) stands facing the camera, face clearly visible, brown eyes, looking down in mild surprise, a little stiff. The girl ({KUNI}, {MAID}) is much SHORTER than him: the top of her head reaches the middle of his chest. She stands directly BEHIND him and hugs him from behind: blue hair, cat ears and half of her face with closed eyes and a soft blush peek out from behind his right side. Her bare forearms and hands wrap around his waist and are visible at the front of his body, low around his hips, flat on his belt area. Maid dress exactly as in the third image: short black puffy sleeves with white frill hem, white apron, forearms bare, no cuffs. Exactly five fingers on each hand. Fully clothed, innocent, comedic and sweet, not erotic. Her hands are bare and clean: NO handprints, NO flour marks, NO stains, NO smudges anywhere on his clothes or on her dress. Warm light. {HANDS}
- avoid: 0.35 0.05 0.22 0.25
- avoid: 0.55 0.20 0.20 0.25
- avoid: 0.33 0.65 0.30 0.15
- papik: 0.46 0.15
- kuni: 0.65 0.30

### courier
- gen: ref, 1216x832
- time: day
- refs: docs/locations/mansion/hall.webp docs/characters/kuni/kuni-maid.png
- prompt: {STYLE} The entrance hall as in the first image, the green double door open on the day: a delivery courier in a plain dark jacket and cap (young man, no logos, no text) stands on the threshold holding a small parcel, looking down at the floor at the girl beside him ({KUNI}, {MAID}, second image) with a startled raised eyebrow. She is covered in white flour. {HANDS}
- avoid: 0.25 0.20 0.50 0.60
- kuni: 0.62 0.45

### courier_flour
«…на Куню у него за спиной. Вся в муке. Невинное лицо.» (`ch2/Flour`): на `courier` она была чистой (reader review full-w5-B, стр. 46).
- gen: edit courier
- time: day
- prompt: {EDIT_STYLE} Make the girl in the foreground covered in flour, everything else stays exactly as it is: big white flour smudges on her nose, one cheek and in her fringe, white powder dusted all over her apron and the front of her black dress, her bare forearms white with flour up to the elbows; she keeps a perfectly innocent face. Keep exactly the same: the courier in the doorway with the parcel and his startled raised eyebrow, the hall, the chandelier, the staircase, the daylight, her maid dress with short puffed black sleeves ending at the upper arm with a small white frill, the camera and composition. {HANDS} No text, no letters, no speech bubbles.
- shows: она вся в муке
- avoid: 0.25 0.20 0.50 0.60
- kuni: 0.39 0.53
- courier: 0.49 0.47

### parcel_turn
«Он берёт посылку, разворачивается поставить её на тумбу.» (`ch3/Flour`): his own frame, the courier stays out of it (author 2026-11-14: on the old courier_handoff the courier ran off onto the stairs instead of standing in the doorway).
- gen: ref, 1216x832
- time: day
- refs: courier docs/characters/owner/papik-dream-full.png docs/characters/owner/papik-dream-face.png
- prompt: {STYLE} The same entrance hall as in the first image, the same daylight through the open green double door, but a closer camera from the left side of the hall, near the small console table with books and a candlestick against the left wall. Big in the frame, from head to knees, the man from the second and third images ({HIM}, {SHIRT}), seen in three-quarter view: he has just taken a small cardboard parcel from the door and turns away from the open doorway towards the console table in the foreground left, holding the parcel in both hands in front of his chest, a calm neutral face, eyes on the table. Behind him only the bright open doorway and the green doors, out of focus; NOBODY else in the frame, no courier, no girl. {HANDS}
- shows: он с посылкой поворачивается к тумбе; курьера в кадре нет
- avoid: 0.50 0.05 0.18 0.25; 0.40 0.55 0.18 0.18
- papik: 0.58 0.15

### courier_empty
The courier after the handoff (`ch3/Flour`, the panel after parcel_turn): Papik took the parcel, the courier's hands are empty.
- gen: edit courier_flour
- time: day
- prompt: {EDIT_STYLE} Change one thing only: the young courier in the doorway no longer holds the parcel, there is no box anywhere near him; his empty hands hang at his sides. Keep exactly the same: his startled face and raised eyebrow, his cap and dark jacket, the girl in the foreground covered in flour with her maid dress with short puff sleeves and white frill, the hall, the chandelier, the staircase, the daylight, the camera and composition. {HANDS} No text, no letters, no speech bubbles.
- avoid: 0.25 0.20 0.50 0.60
- kuni: 0.39 0.53
- courier: 0.49 0.47

### mirror_butt
- gen: ref, 1216x832
- time: none
- refs: docs/locations/mansion/hall.webp docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} In the hall of the first image, the tall gilt mirror by the door: in the mirror the man's back from below the shoulders to the thighs, the black trousers with a clear white flour handprint on the seat of them, one sharp small hand, floury. The reflection only, framed in gold, the candle sconce glow. No face visible. {HANDS}

### flour_war
- gen: ref, 1216x832
- time: day
- refs: docs/locations/mansion/kitchen.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png docs/characters/cat/cat.png
- prompt: {STYLE} The same kitchen. Flour war: the man ({HIM}, {SHIRT}) and the girl ({KUNI}, {MAID}) throw handfuls of flour at each other across the island, a big cloud of white powder, both laughing; the Bengal cat ({CAT}) flees across the floor in the corner, trailing flour. Dynamic, funny. {HANDS}
- avoid: 0.15 0.12 0.70 0.60
- papik: 0.28 0.35
- kuni: 0.72 0.35

### flour_dot
«Он берёт щепоть муки и ставит ей точку на нос» / «Она, не моргнув, прикладывает ему всю ладонь к щеке» (`ch2/Flour`, FlourTease): the beat before the war (reader review full-w2-B #3: the first panel was already the war).
- gen: ref, 1216x832
- time: day
- refs: flour_kitchen docs/characters/owner/papik-dream-face.png docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png
- prompt: {STYLE} The same flour-dusted kitchen as in the first image, daylight. Close two-shot at the oak island, nobody throws anything yet, the air is clear, no flour cloud. The man ({HIM}, {SHIRT}) leans down and with one fingertip has just put a small white dot of flour on the tip of the girl's nose, a sly smile. The girl ({KUNI}; her black maid dress has short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs; white frilled apron, maid headband), her forearms white with flour to the elbows, with a perfectly deadpan face and without blinking presses her whole flat floury palm against his cheek, a white handprint appearing there. Funny, calm before the storm. {HANDS}
- avoid: 0.25 0.10 0.55 0.55
- papik: 0.35 0.30
- kuni: 0.65 0.38
- shows: точка муки на носу; её ладонь у него на щеке; мучной войны ещё нет

## 3.6 Записка

### blush
- gen: ref, 1216x832
- time: evening
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png docs/locations/mansion/living.webp
- prompt: {STYLE} Close-up of the girl ({KUNI}, {MAID}, exactly as in the first and second images) looking down at her own open palms covered in white flour, a deep blush across her cheeks, ears pressed flat, her eyes wide and shy. A blurred warm room behind. Exactly five fingers on each hand. {HANDS}
- avoid: 0.20 0.10 0.60 0.70
- kuni: 0.50 0.30

### blush_day
«Мука на ладонях» (`ch3/Flour`) is a daytime scene in the kitchen: the old blush had the evening fireplace room behind her (ArtContinuity.LightChangesOnlyAfterTextThatSaysSo).
- gen: edit blush
- time: day
- prompt: {EDIT_STYLE} Change only the background behind the girl: it is now the same bright daytime kitchen, blurred: a tall window with soft white daylight, cream tiles, copper pans hanging on the wall, no fire, no candles. Daylight falls on her face and hands. Keep exactly as they are: the girl, her face, her dark navy-blue hair with the blue tips (the same color, not lighter, not teal), the ears, the blush, the maid dress, the flour on her palms, the pose, exactly five fingers on each hand.
- avoid: 0.20 0.10 0.60 0.70; 0.37 0.26 0.25 0.31
- kuni: 0.50 0.42

### phone_evening
«Вечер. Инстаграм.» (`ch3/Mei`, 19:12–19:22): his phone in the living room in the evening; ch4/phone has grey daylight in the windows.
- gen: edit ch4/phone
- time: evening
- prompt: {EDIT_STYLE} Change only the time of day behind the phone: it is late evening, the tall windows are dark deep blue night outside with rain on the glass, the curtains are drawn half, the room is lit only warmly by the fireplace and a few candles. Keep exactly as they are: the hand, the black sleeve, the wristwatch, the phone, its position, the blank flat dark grey screen with nothing on it. No text, no letters, no numbers, no logos, no watermark. {IPHONE}
- screen: 0.355 0.185 0.36 0.51
- avoid: 0.28 0.16 0.44 0.66

### mei_profile_evening
Her request comes in the evening (`ch3/Mei`): ch4/mei_profile behind the phone has daylight windows. The photo on the screen stays a daylight photo, it is her picture.
- gen: edit ch4/mei_profile
- time: evening
- prompt: {EDIT_STYLE} Change only the room behind the phone: it is late evening, the tall windows are dark deep blue night outside, the room is lit warmly by the fireplace and candles only. Keep exactly as they are: the hand, the sleeve, the wristwatch, the phone and the photo on its screen (the woman by a bright window, unchanged). No text, no letters, no numbers, no logos, no watermark. {IPHONE}
- avoid: 0.28 0.16 0.44 0.66
- screen: 0.36 0.37 0.285 0.265

### papik_phone_eve
«херасе.» (`ch2/Mei`, after the 19:20 chat): his own face over the phone, he cannot believe a girl wrote first.
- purpose: his reaction to Mei writing first, shown on his face, not in a caption
- gen: ref, 832x1216
- time: evening
- refs: phone_evening docs/characters/owner/papik-dream-face.png docs/characters/owner/papik-dream-full.png docs/locations/mansion/living.webp
- prompt: {STYLE} The same evening living room as in the first and fourth images: dark deep blue night with rain in the tall windows, the room lit warmly only by the fireplace and a few candles. Medium close-up, head and shoulders, of the man from the second and third images ({HIM}, {SHIRT}) sitting alone on the old-gold velvet sofa, holding the smartphone low in his LEFT hand (silver wristwatch), the phone seen from the back, its screen light faintly on his face. He stares at the phone with his eyes wide, eyebrows raised high, mouth slightly open: a stunned, disbelieving face. His face in the upper middle of the frame, empty dark wall and window space above and to the sides of his head. No other people, no cat. {HANDS} {IPHONE}
- papik: 0.50 0.35
- shows: он один на диване вечером; телефон в руке; ошарашенное лицо

### papik_phone_eve_squint
«с каких пор тянки первыми пишут?»: the same frame, the shock gone into suspicion.
- gen: edit papik_phone_eve
- time: evening
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} Change only his face: his eyes narrowed into a suspicious squint, one eyebrow raised high, the other drawn down, lips pressed into a skeptical crooked line, his head tilted slightly. Keep exactly as they are: his hair, the shirt, the hand with the phone, the wristwatch, the room, the light, the camera.
- papik: 0.50 0.35
- needs: papik_phone_eve


## Дозаказ после читательского прогона full-w1-B (текст требовал кадра, которого не было)

### sofa_shout_oldphone
Прежняя `sofa_shout` (файл в `art/base/ch3/`): телефон не по канону (одна камера (XR/SE)); база правки телефона (автор, 2026-11-22).
- gen: edit sofa_phones_oldphone
- refs: docs/characters/owner/papik-dream-face.png docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change only their faces and his head: the man has turned his head sharply to the girl and SHOUTS at her in anger, mouth wide OPEN showing his teeth, brows drawn hard together, eyes narrowed, the face tense and red with irritation, exactly the same man as in the second image; the girl recoils from him with a start, leaning away a little, her blue eyes wide, mouth a small open «o», her blue cat ears pinned flat back. Keep exactly as they are: the sofa, the room, the window, the light, the phone in their hands with its blank pale-grey screen, their clothes and hair (her maid dress has short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs) and the camera. {HANDS} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### sofa_shout
«Посмотри в записях, блять» (`ch2/Records`): он орёт, она отшатывается. Правка `sofa_phones`.
- gen: edit sofa_shout_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone the two of them hold: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: his angry shouting face, her startled face, the man's face, brown eyes, dark chestnut-brown hair, clothes, watch, bracelet and pose stay the same; the catgirl's long dark navy-blue hair with lighter blue tips keeps exactly its colour and shape (not teal, not lighter), her face, blue eyes, ears, maid headband, choker with the bell, clothes and pose stay the same; their hands, the sofa, the fireplace, the room, the light and the framing. Exactly one such phone. No text, no letters.
- time: evening
- shows: он кричит, рот открыт; она отшатнулась, уши прижаты
- avoid: 0.40 0.15 0.40 0.45
- papik: 0.55 0.30
- kuni: 0.69 0.38

### sofa_sulk_oldphone
Прежняя `sofa_sulk` (файл в `art/base/ch3/`): телефон не по канону (одна камера (XR/SE)); база правки телефона (автор, 2026-11-22).
- gen: edit sofa_phones_oldphone
- refs: inv1/diary docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The girl no longer sits next to him: she has moved away to the far right end of the same sofa, a clear empty stretch of sofa cushion between them. She sits curled up sideways in the corner against the armrest, knees drawn up, sulking: cheeks puffed out, lips pouting, ears drooping, eyes down, and she reads the old notebook with the worn brown leather cover from the second image, open on her knees, a finger turning a page. Her phone is gone. The man stays where he is on the left of the sofa, alone, holding his own phone, glancing at her sideways. Keep the room, the sofa, the window, the light, the clothes and hair (her maid dress has short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs) and the art style exactly. {HANDS} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### sofa_sulk
«Она уходит с дневником в угол дивана. Дуется» (`ch2/Records`). Правка `sofa_phones`, дневник как `inv1/diary`.
- gen: edit sofa_sulk_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone in the man's hands: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: the man's face, brown eyes, dark chestnut-brown hair, clothes, watch, bracelet and pose stay the same; the catgirl's long dark navy-blue hair with lighter blue tips keeps exactly its colour and shape (not teal, not lighter), her face, blue eyes, ears, maid headband, choker with the bell, clothes and pose stay the same (she sulks with her book at the other end of the sofa); the sofa, the fireplace, the room, the light and the framing. Exactly one such phone. No text, no letters.
- time: evening
- shows: она в углу дивана, дуется, дневник на коленях; между ними пусто
- avoid: 0.25 0.20 0.20 0.45; 0.62 0.30 0.30 0.55; 0.35 0.25 0.08 0.17; 0.77 0.39 0.07 0.12
- avoid: 0.62 0.30 0.30 0.55
- papik: 0.40 0.34
- kuni: 0.81 0.45

### sofa_quiet
«Тихий вечер. Они сидят рядом. Он вдруг, как между делом» (`ch2/Ignore`). Правка `laugh_together`: никто не смеётся.
- gen: edit laugh_together
- time: evening
- refs: docs/characters/owner/papik-dream-face.png docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Nobody is laughing now: a quiet evening. The girl sits calmly beside him, relaxed, eyes open, a soft neutral face, looking at nothing in particular; the man sits upright, not looking at her, his eyes forward, saying something casually in passing, mouth slightly open as if speaking, an even, offhand face. Keep exactly as they are: their places on the sofa, her tail around his arm, the clothes and hair (her maid dress has short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs), the fireplace, the room, the light and the camera. {HANDS}
- shows: оба спокойны, никто не смеётся; он говорит между делом
- avoid: 0.45 0.15 0.40 0.45
- papik: 0.72 0.24
- kuni: 0.54 0.32

### sofa_exam
«чё? ебанулся там совсем со своими кодами?» — «Да нет. Просто.» Он смеётся, глядя в никуда (`ch2/Ignore`). Правка `laugh_together`.
- gen: edit laugh_together
- time: evening
- refs: docs/characters/owner/papik-dream-face.png docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change only their faces: the girl turns to him with an incredulous, half-annoyed scowl, one eyebrow raised, mouth open mid-word, her ears tilted sideways; the man does NOT look at her: he gazes away into the distance at nothing, smiling softly and kindly to himself, a quiet warm laugh with closed lips and slightly narrowed eyes, the way you smile at someone who has passed an exam. Keep exactly as they are: their poses on the sofa, her tail around his arm, the clothes and hair (her maid dress has short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs), the room, the light and the camera. {HANDS}
- shows: она недоверчиво хмурится; он тихо улыбается в никуда
- avoid: 0.45 0.15 0.40 0.45
- papik: 0.72 0.24
- kuni: 0.54 0.32

### sofa_quiet_night
«Тихий вечер. Они сидят рядом» (`ch2/Ignore`). За окнами был день (reader review full-w5-B: «19:31, а за окнами светло»).
- gen: edit sofa_quiet
- time: evening
- prompt: {EDIT_STYLE} Change only the time of day: it is late evening, after dark. Every window behind the sofa shows a dark blue night sky, no daylight, no sunlight, no bright white glass. The room is lit only by the fireplace and the candles, warm orange light on their faces, deep warm shadows. Keep exactly the same: both people, their faces, expressions and poses, her tail around his arm, the clothes and hair (her maid dress has short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs), the sofa, the fireplace, the camera and composition. {HANDS} No text, no letters, no speech bubbles.
- avoid: 0.45 0.15 0.40 0.45
- papik: 0.72 0.24
- kuni: 0.54 0.32

### sofa_exam_night
«чё? ебанулся там совсем со своими кодами?» тем же вечером (`ch2/Ignore`). За окнами был день (reader review full-w5-B: «19:31, а за окнами светло»).
- gen: edit sofa_exam
- time: evening
- prompt: {EDIT_STYLE} Change only the time of day: it is late evening, after dark. Every window behind the sofa shows a dark blue night sky, no daylight, no sunlight, no bright white glass. The room is lit only by the fireplace and the candles, warm orange light on their faces, deep warm shadows. Keep exactly the same: both people, their faces, expressions and poses, her tail around his arm, the clothes and hair (her maid dress has short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs), the sofa, the fireplace, the camera and composition. {HANDS} No text, no letters, no speech bubbles.
- avoid: 0.45 0.15 0.40 0.45; 0.53 0.31 0.07 0.12; 0.65 0.18 0.09 0.19
- papik: 0.69 0.28
- kuni: 0.56 0.37

### breakfast_wince
«Телефон дзынькает снова. Она морщится. Бросает на экран взгляд и сразу отворачивается» (`ch2/Breakfast`). Правка `breakfast`.
- gen: edit breakfast
- time: morning
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change only her face and head: she winces in displeasure, nose wrinkled, brows knitted, lips pressed in a tight line, and turns her face away from the phone in her hand toward the window, eyes squinting, as if the screen stings; her ears flattened sideways. No smile, no blush. Keep the phone in her hand, the toast and knife, her pose, clothes (her maid dress has short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs), the morning kitchen and the camera exactly. {HANDS} {IPHONE}
- shows: морщится, отворачивается от телефона
- avoid: 0.58 0.10 0.30 0.40
- kuni: 0.80 0.27

### flour_hug_back
«Вторая уходит за бок. Ниже. Ещё ниже. И ложится целиком» (`ch2/Flour`): по замыслу ладонь у него на заду, сзади. Сцена `flour_hug` со спины.
- gen: ref, 1216x832
- time: day
- refs: flour_hug docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} The same moment as in the first image, the same kitchen in daylight, but seen from BEHIND them, medium close shot from his shoulders down to his knees. The man ({HIM}, {SHIRT}, black trousers) stands with his back to the camera. The petite girl ({KUNI}, maid dress exactly as in the third image: her maid dress has short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs) hugs him from behind, her cheek and blue hair pressed against the middle of his back, eyes closed, a soft content blush, her cat ears and tail visible. Her bare forearms are white with flour up to the elbows. One of her floury hands rests on his belt at his side; her other small floury hand lies flat, all five fingers spread, on the seat of his black trousers, on his buttock, leaving a white flour print. Cheeky, funny, not explicit: both fully clothed. {HANDS}
- shows: её ладонь целиком на его заду сзади; руки в муке
- avoid: 0.40 0.05 0.35 0.30
- avoid: 0.40 0.55 0.30 0.30
- kuni: 0.68 0.33
- papik: 0.50 0.15

### breakfast_reverse
The reverse shot of breakfast: over her shoulder at him across the island, so «кто все эти люди» and his answer share a frame (repeated_frame_debt: ch3/breakfast on three pages in a row, 2026-11-14).
- gen: edit breakfast
- refs: docs/characters/owner/papik-dream-face.png docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-face.png
- time: morning
- prompt: {EDIT_STYLE} New camera: the reverse shot from behind the girl. In the right foreground, close to the camera and slightly out of focus, we see her from behind over her right shoulder: the back of her head with long dark navy-blue hair with sky-blue ends, a blue cat ear, the white frilled maid headband, the short puffy black sleeve with a white frill at the shoulder, the smartphone in her hand (its back to us). Across the oak kitchen island, in the left half of the image, sits the man from the second and third images ({HIM}, {SHIRT}) with a cup of tea and a plate of toast, looking at her with a sleepy, slightly guilty half-smile, one hand rubbing the back of his neck. The same kitchen in pale grey morning daylight behind him: the window, the hanging herbs. {HANDS} No text, no letters. {IPHONE}
- papik: 0.32 0.35
- kuni: 0.8 0.3

### breakfast_glow
«Она светится. Не сильно. Чуть-чуть. Ухо дёргается.» on her own close-up (repeated_frame_debt: ch3/breakfast, 2026-11-14).
- gen: edit breakfast
- refs: docs/characters/kuni/kuni-face.png
- time: morning
- prompt: {EDIT_STYLE} New camera: a close-up of the same girl, head and shoulders, at the kitchen island in the same pale grey morning daylight. She looks across the island toward the left of the frame with a small, shy, quietly happy smile and a faint blush, eyes soft; ONE of her blue cat ears twitches (a couple of tiny motion lines beside that ear). The same face, hair, headband, choker with the golden bell, her black maid dress with SHORT PUFFY black sleeves with a white frill at the shoulders and completely bare forearms (no cuffs), white frilled apron, white frilled maid headband. The kitchen behind her blurred. {HANDS} No text, no letters.
- kuni: 0.55 0.4

### phone_push
«Она сама подвигает ему свой телефон»: her hand slides the phone across the island to him (repeated_frame_debt: ch3/phone_buzz on three pages, 2026-11-14).
- gen: edit phone_buzz
- refs: docs/characters/kuni/kuni-maid.png
- time: morning
- prompt: {EDIT_STYLE} New camera: from his side of the oak kitchen island, low, at the level of the wood. A small bare girl's hand with a completely bare forearm (no cuff, no frill, no sleeve on the forearm) slides the same black smartphone across the wood toward the camera with two fingers, a few soft motion lines behind the phone. The phone screen faces up and glows, seen at a slant, with nothing readable on it. Behind, out of focus, the white teacup, a plate with toast, the kitchen in pale grey morning daylight with the window, the copper pans. No face. {HANDS} No text, no letters. {IPHONE}

### sofa_faces
Their two faces from the phone's point of view, lit by its screen (repeated_frame_debt: ch3/sofa_phones in Gallery and Records page after page, 2026-11-14).
- gen: edit sofa_phones
- refs: docs/characters/owner/papik-dream-face.png docs/characters/kuni/kuni-face.png
- time: evening
- prompt: {EDIT_STYLE} New camera: from the point of view of the phone in their hands, looking up at their faces, a close-up of both heads side by side, cheek to cheek, his on the left and hers on the right, her cat ear brushing his temple. Both look down into the camera (the phone), their faces lit softly from below by the cold pale screen light mixed with the warm fireplace glow. He looks puzzled and thoughtful, one eyebrow raised; she looks curious and a little worried, ears half down. The living room ceiling and the warm candle light blurred behind them. The same faces, hair, his black shirt, her white frilled maid headband and choker with the golden bell. {HANDS} No text, no letters. {IPHONE}
- papik: 0.33 0.45
- kuni: 0.68 0.5

### phone_sofa_shoulder
Over his shoulder into her phone on the sofa (repeated_frame_debt: ch3/phone_kuni_eve on three Gallery pages, 2026-11-14).
- gen: edit phone_kuni_eve
- refs: sofa_phones
- time: evening
- prompt: {EDIT_STYLE} New camera: an over-the-shoulder shot from behind the man of the second image sitting on the old-gold velvet sofa. In the left foreground his black-shirted shoulder and the back of his dark chestnut-brown hair, out of focus. In the middle the girl's two small bare hands with bare forearms hold the same black smartphone; its screen is a completely blank evenly lit grey screen seen almost straight on. At the right edge her blue cat ear and long dark navy-blue hair with sky-blue ends, and the white frill of her puffy black sleeve at the shoulder. Behind, blurred, the evening living room with the fireplace glow and candles, dark window. {HANDS} No text, no letters. {IPHONE}

### phone_buzz_grey
The buzzing phone of the breakfast in the same pale grey morning daylight as `breakfast`: phone_buzz had golden sunset light and lit candles, the panels next to it are a grey morning (full-w6-B, стр. 27–30, both readers).
- gen: edit phone_buzz
- time: morning
- prompt: {EDIT_STYLE} Change only the light: pale grey overcast MORNING daylight from the window, cool and soft, like a grey morning kitchen; no golden glow, no sunset, no orange light; every candle in the background is unlit (no flame, no glow). Her reaching arm: a bare slender forearm and hand with fair skin, the arm bare up to the elbow (no long sleeve, no white cuff, no frill on the wrist or forearm). Keep exactly as they are: the phone, its completely blank pale-grey screen and its position, the teacup, the wooden island, the apron at the right edge, the composition. {HANDS} No text, no letters. {IPHONE}
- screen: 0.17 0.52 0.42 0.21 14

## Манпу, волна 8 L1 (остатки рецензий)

### mirror_butt_vein
«Куня.» у зеркала с мучной пятернёй (`ch2/Flour`): злость со спины.
- gen: edit mirror_butt
- prompt: {EDIT_STYLE} Add one big manga anger mark: the classic hand-inked red-pink "cross-shaped vein pop" symbol floating at the back of his head on the right side, beside his hair, plus a few short tension lines around his head and shoulders. Nothing else changes: keep his back, the black shirt and trousers, the white floury handprint, the mirror frame, the sconce and the hall exactly. No text, no letters.
- shows: белая пятерня на брюках, жилка злости
- time: none

### sofa_exam_night_vein
«чё? ебанулся там совсем со своими кодами?» (`ch2/Ignore`): её злость.
- gen: edit sofa_exam_night
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Add one manga anger mark to the girl only: a hand-inked red-pink "cross-shaped vein pop" symbol on the top of her head at her temple near her cat ear, plus two short tension lines. Keep her scowl, her hair exactly dark navy-blue with lighter sky-blue ends, the maid dress, him smiling into nowhere, the sofa, the fire and the night windows exactly. No text, no letters.
- shows: она хмурится, жилка злости, он улыбается
- avoid: 0.45 0.15 0.40 0.45; 0.53 0.31 0.07 0.12; 0.65 0.18 0.09 0.19
- papik: 0.69 0.28
- kuni: 0.56 0.37
- time: evening

## Крупные планы (story/tests/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### mirror_butt_close
Крупный план `mirror_butt` для 01_meeting/05_chats/Flour.cpp:51: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup mirror_butt 0.4152 0.3997 0.1696 0.4406
- time: none
- prompt: the same as the first image.

