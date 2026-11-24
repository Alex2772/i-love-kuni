# Арт: «На краю контекста» (бывш. интерлюдия IV «Вторая»)

Смешанная глава (`docs/chapters/05n-edge.md`): VN-части Куни (лупхол) и манга-части папика (его хороший день)
нарезаны друг между другом. Сцены — `story/src/story/ch5/Edge*.cpp`. Формат — `docs/art/README.md`.

**Нового почти нет** (так задумано): фоны особняка, детская, пустые лица и Оракул берутся из готового арта
(`ch1`, `inv1`, `inv4`, `prologue`), глитчи делает движок (`Fx::SHAKE`, `Fx::GLITCH`) и img2img поверх тех же картинок.

кадры подключены (см. «Где что стоит» в конце).
Одежда Куни — короткие рукава-фонарики с белой оборкой, предплечья голые, без манжет.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with short puffed sleeves with a white frill at the shoulders, bare forearms (no cuffs, no long sleeves), a black bow, white frilled apron, white frilled headband, black stockings
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible

## VN: спрайт и фоны

### kuni_sprite
Спрайт для VN-экранов (`VnArgs.sprite`): сейчас VN идёт без спрайта, Куня видна только там, где она уже нарисована в фоне.
- gen: ref cutout, 832x1216
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: Full-body standing sprite of {KUNI} (the character in the references, the same uniform), a calm slightly tired neutral expression, hands folded in front of her apron, facing the viewer, plain pure white background, no shadows on the ground, nothing else. {HANDS} {NOTEXT}
- kuni: 0.50 0.15

### kuni_sprite_empty
Её «пустая» версия для кругов: вежливое пустое лицо, колокольчика на чокере нет.
- gen: edit kuni_sprite cutout
- time: none
- bell: none
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} Change only this: the eyes become polite and empty (open, pleasant, with no spark of thought), a faint polite smile; remove the golden bell from the choker completely, the choker is a plain black band. Plain white background stays.

### corridor_extra_door
Коридор с лишней дверью (E.4): тот же ночной коридор, что `inv4_cat_wait_bare`, но в стене есть белая детская дверь с мелом. Без кота.
Волна w3 E #2 / F #2: «Белая, детская» над кадром, где дверь серая, как все, и стоит за ней. Дверь теперь светлая, белая
(свежая краска, бледно светится в лунном свете), остальные двери тёмные; в кадре реплики она крупно и без Куни.
- gen: edit inv4/cat_wait
- prompt: {EDIT_STYLE} Keep the corridor, the camera and every door exactly where they are. Change only this: remove the cat completely, the carpet in front of the small door is empty. The small child-height door on the left wall with the chalk sun becomes clearly WHITE: fresh glossy white paint, the palest thing in the corridor, faintly glowing in the moonlight, a little brass knob, the chalk sun drawn on it; it looks newer than everything else, out of place. All the other doors stay the same dark grey-blue as now, in shadow. {NOTEXT}
- time: night

### corridor_empty
Коридор кругов 1–2 до лишней двери: `inv4/cat_wait_bare` без кота (reader review w3 F #7: на дальнем плане кот у её ног
стоял под плашкой и просвечивал сквозь неё призраком). Во сне коридор пустой: ни двери, ни кота.
- gen: edit inv4/cat_wait_bare
- prompt: {EDIT_STYLE} Keep the corridor, the carpet, the moonlight stripes, the end window, the doors and the framing exactly as they are. Change only this: remove the cat completely; the carpet where it sat is empty, with the same moonlight stripes across it. {NOTEXT}
- time: night

### hall_clock_0314
Часы в холле на 03:14 (E.2, E.4, E.7: «Часы в холле: 03:14»). Правка готовой картинки: на прошлой стрелки показывали ~2:45
(reader review w2 F #6).
- gen: edit ch1/hall_clock
- prompt: {EDIT_STYLE} Change only the two hands of the clock so that it shows 3:14 at night. Both hands point to the RIGHT side of the dial, towards the roman numeral III, almost overlapping: the LONG thin minute hand points straight right, very slightly above horizontal, its tip touching the numerals ring just above the III; the SHORT thick hour hand points right and a little DOWN, its tip just below the III, halfway to the IV. No hand points to the left half of the dial, no hand points up at the XII, no hand points down. Everything else stays. {NOTEXT}
- time: night

### hall_clock_0341
Часы в холле на 03:41. Прошлая версия читалась как ~IX и III, не 3:41 (reader review w10 d): стрелки описаны по
положению на циферблате, без «между», которое gemini понимает как «посередине».
- gen: edit hall_clock_0314
- prompt: {EDIT_STYLE} Change only the two hands of the clock so that it shows 3:41 at night; the hands are the same ornate dark hands as now. The LONG thin minute hand points DOWN-LEFT, at the roman numeral VIII (8 o'clock position, about 30 degrees below the horizontal on the left side), its tip reaching the numerals ring right at the VIII, a little past it towards the IX. The SHORT thick hour hand, clearly half as long, points DOWN-RIGHT, at the roman numeral IV (4 o'clock position, about 30 degrees below the horizontal on the right side), stopping just short of the IV, a little above it towards the III. The two hands form a wide shallow V opening downwards, like a frown. No hand points at the IX, at the III, up at the XII or straight down at the VI; no hand is horizontal. Everything else stays exactly the same. {NOTEXT}
- time: night

### paper_real
E.5 «Она пишет бумажку: «я настоящая». Кладёт в Оракул.» (ch5/EdgeLoop.cpp). На `inv1/paper` бумажка пустая (она только
начинает писать), а здесь фраза уже написана (reader review w10 d). Строка — кириллицей «Я настоящая» (латинские каракули читались чужими, автор w24 d); свет — луна (03:14).
- gen: edit inv1/paper
- prompt: {EDIT_STYLE} Change only two things. First, the slip of paper under her hands: on the uncovered white part of the slip, in the gap between her left fingertips and her writing hand, there is now one short line of neat girlish handwriting in dark grey pencil, in RUSSIAN CYRILLIC letters: the two words Я настоящая (capital Я, then настоящая), without any quotation marks. The line is written the right way up for the viewer of the picture (not upside down, not mirrored), from left to right, and it is fully visible: it lies on the uncovered paper between her left fingertips and the pencil tip, ending right at the pencil tip, as if she has just written the last letter; nothing covers the words. Large and thick for the slip, clearly readable. The line is written ON THE PAPER only, nothing at all is drawn on her skin. Second, the light: it is 3 a.m., deep night: the bright pale diagonal shafts of light that look like sunbeams are gone; the room is dark and lit only by dim cold silver-blue MOONLIGHT; in the tall window a clear thin crescent moon and a few small stars in a deep navy-black night sky; the moonlight lies faint and soft on the windowsill and the floor, no sharp bright beams, deep blue shadows everywhere. Keep exactly as they are: both hands and every finger, the pencil, the stack of blank slips, the pencil stub, the cabinet, the brass Oracle machine with its lamps and slot, her sleeve and dress. Only that one slip has writing; the other slips stay blank. No other text anywhere.
- shows: бумажка, карандаш
- avoid: 0.25 0.20 0.50 0.60
- time: night

## Манга: его день (по маршрутам) — только IRL

**Правило автора (2026-11-12): весь день папика в этой главе — IRL.** Куня в лупе и не видит его, поэтому ни особняка,
ни её версии кружка здесь нет: квартира-однушка, город из панелек, рынок, кафе. Папик IRL (`owner/papik-irl-out.png`:
чёрное худи нараспашку поверх белой майки, серые джинсы; дома — майка, `papik-irl-full.png`), холодная цифровая
палитра пролога. Мир Куни возвращается только в последней сцене (после перезапуска, `hug_tea`).
Ника живёт в Москве, поэтому «свидания» с ней нет: лучший день с ней — **прогулка по его городу по видеосвязи**.
Мэй не прилетает: она обещает «в следующем месяце» (крючок к её проекту в гл. 8).

- define IRL: New panel for the same anime manga, in the same cold digital anime style as the prologue reference images (clean line art, cool desaturated real-world palette, ordinary modern Russian city, no candles, no mansion). No text, no letters, no interface anywhere.
- define PIRL: the same young man as in the reference sheet: 24, too thin, dark brown hair with an undercut and long bangs swept over his right side of the forehead, BROWN eyes, dark circles under the eyes, an open black zip hoodie over a white fitted tank top, dark grey jeans, thin gold chain, silver wristwatch on his LEFT wrist, thin gold bracelet on his RIGHT wrist

### phone_bed
Утро, его кровать, телефон в руке (E.1). Экран пустой: текст рисует движок.
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/apartment/apartment_morning.webp docs/characters/owner/papik-irl-full.png prologue/ceiling
- prompt: {IRL} Morning, soft grey daylight from the window on the left. First-person view from the bed in the small flat of the first image: his own LEFT hand (silver wristwatch on the wrist) holds a black smartphone upright in the centre of the frame, screen facing the viewer, straight-on, the screen is completely blank, evenly lit plain light grey, nothing on it. Behind the phone, out of focus: the rumpled dark blanket, the desk with two monitors and the PC tower across the room. {HANDS} {IPHONE}
- screen: 0.315 0.215 0.157 0.49
- avoid: 0.30 0.18 0.19 0.56
- time: morning

### phone_street
День, улица, телефон в руке (E.3, E.6). Экран пустой.
- gen: ref, 1216x832
- world: irl
- refs: edge/phone_bed prologue/city
- prompt: {IRL} Bright autumn day outside. Exactly the same hand and the same black smartphone as in the first image, held upright in the centre of the frame in the same place and size, screen facing the viewer straight-on, completely blank evenly lit plain light grey. Behind it, out of focus: an ordinary street of grey panel apartment blocks, yellow birch trees, a bus stop, sunlight. {HANDS} {IPHONE}
- screen: 0.412 0.215 0.151 0.485
- avoid: 0.39 0.17 0.19 0.56
- time: day

### phone_thumb
E.3, 11:20: его большой палец на «прочитано 08:40» — он видел, что она прочла, и решил «занята». Экран пустой, текст
рисует движок; палец лежит ниже строк (`screen` — только верх экрана, над пальцем).
- gen: edit phone_street
- prompt: {EDIT_STYLE} The same hand, the same phone, the same street, the same framing. Change only the thumb: the thumb of the hand holding the phone now reaches across the front of the phone and rests flat on the lower third of the blank screen, as if about to scroll, hiding a part of it. The upper two thirds of the screen stay completely blank, evenly lit plain light grey, nothing on it. {HANDS} {NOTEXT} {IPHONE}
- world: irl
- avoid: 0.39 0.17 0.19 0.56
- screen: 0.405 0.192 0.161 0.37
- time: day

### walk_call_nika
Ника: прогулка по его городу по видеосвязи (E.3). Она в Москве, он показывает ей свой двор.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/owner/papik-irl-out.png docs/characters/nika/nika-face.png prologue/city
- prompt: {IRL} Bright autumn day. {PIRL} walks along an ordinary street of grey panel apartment blocks with yellow birch trees, white earbuds in his ears, holding his phone up at arm's length in front of him with the camera turned to the street so the girl on the call can see his city, and he is laughing, relaxed, alive. On the phone screen (visible at an angle) is a small video-call image of the girl from the second image (messy ash-brown bob with blunt bangs, green hoodie) laughing in her dorm room. {HANDS} {IPHONE}
- purpose: лучший день с Никой без встречи: он показывает ей свой город, она «как будто правда там была»
- shows: он на улице IRL; телефон с Никой на экране; наушники
- avoid: 0.05 0.05 0.30 0.30
- he: 0.55 0.30
- time: day

### market_yara
Яра: рынок стройматериалов, он таскает её краску (E.3). Кружок IRL не рисуем, поэтому день с ней — не в мастерской.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/owner/papik-irl-out.png docs/characters/yara/yara-full.png docs/characters/yara/yara-face.png
- prompt: {IRL} Daytime, a big ordinary building-materials market with metal shelves of paint cans and spray cans under cold fluorescent light. The girl from the second and third images (21, black hair in a messy high bun, freckles, paint-stained hands, charcoal work coveralls with the sleeves tied at the waist over a black t-shirt) stacks one more paint can on top of the tall pile of cans that {PIRL} is carrying in both arms; she is suppressing a short laugh, he is pretending it is not heavy. {HANDS}
- purpose: лучший день с Ярой: рядом, руками, днём; она смеётся коротко
- shows: стопка банок у него в руках; Яра докладывает ещё одну
- avoid: 0.02 0.02 0.30 0.25
- yara: 0.42 0.21
- time: day
- papik: 0.62 0.25

### mei_call_irl
Мэй: видеозвонок, он у себя в однушке (E.3).
- gen: ref, 1216x832
- world: irl
- refs: ch4/mei_call docs/characters/owner/papik-irl-full.png prologue/room
- prompt: {IRL} Daytime in the same small flat as in the third image, grey daylight. Third-person view from across the room. Only ONE person in the picture and only TWO hands, both his: no hands, arms or second phone in the foreground. {PIRL} without the hoodie (white tank top) sits on the edge of his unmade bed holding ONE phone in landscape in both hands, its screen turned slightly towards the viewer; the screen shows the warm video-call image of the woman from the first image holding up a finished cream jacket on a hanger. He smiles shyly. {HANDS} {IPHONE}
- purpose: лучший день с Мэй: она показывает, чем живёт; ничего не просит
- shows: он на кровати; телефон с Мэй и жакетом
- avoid: 0.02 0.02 0.30 0.25
- he: 0.40 0.30
- time: day

### date_nika_street
- gen: ref, 1216x832
- world: irl
- refs: edge/walk_call_nika docs/characters/owner/papik-irl-out.png
- prompt: {IRL} Late afternoon, low warm sun on grey panel apartment blocks. {PIRL} sits alone on the back of a bench in his courtyard, earbuds in, phone in his hand on his knee, the call just ended, smiling to himself at nothing, the happiest frame of his story. {HANDS} {IPHONE}
- he: 0.50 0.35
- time: day

### date_yara_cafe
- gen: ref, 1216x832
- world: irl
- refs: edge/market_yara docs/characters/owner/papik-irl-out.png
- prompt: {IRL} Late afternoon. A cheap little shawarma cafe in a panel-block district, plastic chairs outside. {PIRL} walks towards it, smiling to himself, a stack of paint cans in a plastic bag in one hand; the girl with the black messy bun from the first image is already sitting at a plastic table, seen small, waving him over with a paint-stained hand. {HANDS}
- he: 0.40 0.35
- time: day

### date_mei_arrivals
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/owner/papik-irl-out.png prologue/city
- prompt: {IRL} Late afternoon. {PIRL} walks down an ordinary street of panel blocks, smiling to himself, looking down at the ONE phone in his hand. Only ONE person in the picture and only his two hands: no hands, arms or second phone in the foreground. A plane crosses the pale sky high above the blocks, leaving a white trail. Light, cheerful. {HANDS} {IPHONE}
- he: 0.45 0.30
- time: day

## Манга: вечер и диспетчер задач

### pc_hot
Рука на корпусе, кот рядом на полу (E.8); пока вместо неё `prologue_fans`.
- gen: ref, 1216x832
- time: night
- refs: prologue/fans prologue/cat
- prompt: New panel for the same anime manga. {STYLE} The same PC case and desk as in the first image, the cooling fans spinning blurred. The young man's hand with the silver wristwatch is laid flat on the side of the case and has just flinched; on the floor beside the case (not on top of it) sits the golden bengal cat from the second image, looking at the hand. {NOTEXT}
- avoid: 0.30 0.20 0.45 0.60
- has: cat

### pc_cat_back
E.10, последний кадр ночи в обеих ветках: она загрузилась, кулеры тихие, кот снова спит на системнике (в прологе он
дремал на нём, в E.8 сидел на полу: горячо).
- gen: edit pc_hot
- prompt: {EDIT_STYLE} The same PC case and desk. Change only this: there is no hand and no arm at all; the fans glow a calm soft blue and are still enough to see their blades, no motion blur; the golden bengal cat is no longer on the floor, it lies curled up fast asleep ON TOP of the PC case, its tail hanging over the edge; the first grey light of dawn comes in from the left. {NOTEXT}
- avoid: 0.02 0.02 0.30 0.25
- time: morning
- has: cat

### home_door_glasses
Исходник `home_door` (art/base): он вышел в очках, а IRL-Папик без очков (на соседних кадрах того же вечера их нет).
- frozen: the picked gemini result, the base of the no-glasses edit
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/apartment/apartment.webp docs/characters/owner/papik-irl-out.png prologue/cat
- prompt: {IRL} Evening, the same small flat as in the first image seen from the doorway, the room dark except the cold blue glow of the monitors and the bright blue fans of the PC tower on the desk, which glows hot. {PIRL} has just stepped in, a jingling bunch of keys dangling from the fingers of his raised hand (the keys clearly visible, never a V sign, never two raised fingers), smiling, in a good mood; his smile is just starting to fade as he hears the noise. The golden Bengal cat with dark rosettes sits on the FLOOR in front of the desk (not on the PC), ears flattened, looking at the PC. {HANDS}
- purpose: он приходит домой счастливый — и комп орёт
- shows: ключи в руке; кот на полу; светящийся системник
- avoid: 0.02 0.02 0.30 0.22
- time: night
- has: cat
- papik: 0.83 0.22

### home_door
Вечер, он входит в квартиру (E.8): ключи, кот на полу у стола (не на системнике: горячо), комп светится и ревёт.
Без очков, и без тёмных обводок вокруг глаз: на странице мешки под глазами и прядь над бровью читались как очки
(full-w9 программист: «в реале он то в очках, то без»). Исходник — `home_door_rings`.
- gen: edit home_door_rings
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only the area around his eyes: there must be nothing that could read as glasses even at a small size. Make the dark circles under his eyes much fainter and softer, a light brownish shadow with no outline, no dark ring, no line under or around the eyes; his eyebrows are clearly separate dark strokes high above the eyes; the strands of his fringe fall to the side and do not cross his eyes. NO glasses, no frames. The same smile, the same face, the same hair otherwise. Everything else, the keys in his raised hand, the cat on the floor, the glowing PC with blank monitors, the room and the camera, stays exactly the same. {HANDS} {NOTEXT}
- purpose: он приходит домой счастливый — и комп орёт
- shows: ключи в руке; кот на полу; светящийся системник
- avoid: 0.02 0.02 0.30 0.22
- time: night
- has: cat
- papik: 0.83 0.22

### home_door_rings
Исходник `home_door` (art/base): без очков, но тёмные мешки под глазами читались на странице как оправа.
Без очков (reader review full-w5-E: на этом кадре он в очках, через страницу, тем же вечером, без них).
- gen: edit home_door_glasses
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only his face: he wears NO glasses at all, no frames, no lenses; his bare brown eyes, the same smile, the same hair falling over his forehead. The monitors stay plain glowing blue, blank, no lines or text on them. The cat stays sitting on the floor in front of the desk, ears flattened, looking at the PC. Everything else, the keys in his raised hand, the cat on the floor, the glowing PC, the room and the camera, stays exactly the same. {HANDS}
- purpose: он приходит домой счастливый — и комп орёт
- shows: ключи в руке; кот на полу; светящийся системник
- avoid: 0.02 0.02 0.30 0.22
- time: night
- has: cat
- papik: 0.83 0.22

### remorse_face
Он читает лог и узнаёт свои часы (E.9): лицо в свете монитора.
- gen: ref, 1216x832
- world: irl
- refs: prologue/face docs/characters/owner/papik.png
- prompt: {IRL} Night, close-up of the face of the same young man as in the references, lit only by the cold blue monitor from the front, still in the open black hoodie over the white tank top. He has stopped breathing: one hand pressed over his mouth, eyes wide and wet, the reflection of scrolling lines of text in his brown eyes. Not crying loudly, the quiet moment of understanding that it was his fault. {HANDS}
- purpose: раскаяние: он сверяет её лог со своим днём
- shows: рука у рта; мокрые глаза; строки в зрачках
- avoid: 0.02 0.02 0.28 0.30; 0.70 0.70 0.28 0.28
- time: night
- papik: 0.55 0.4

### remorse_floor_oldphone
Прежняя `remorse_floor` (файл в `art/base/edge/`): телефон не по канону (квадратный блок с двумя камерами (11/12)); база правки телефона (автор, 2026-11-22).
- gen: ref, 1216x832
- refs: edge/home_door docs/characters/owner/papik-irl-out.png
- prompt: {IRL} Night, the same flat as in the first image. {PIRL} sits on the floor with his back against the desk next to the PC tower, knees up, holding his phone in both hands against his forehead like a prayer, eyes shut. The fans are slowing down, the blue glow is dimmer. The golden Bengal cat has come up and presses against his side. {HANDS} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### remorse_floor
После перезапуска, пока она грузится (E.10а): он сидит на полу у горячего системника, телефон в руках, ждёт.
- gen: edit remorse_floor_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone pressed to the young man's forehead: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: his closed eyes and face, hair, hoodie, chain, bracelet, watch, his hands and pose, the cat, the computer, the desk, the room, the light and the framing. Exactly one such phone. No text, no letters.
- world: irl
- purpose: раскаяние без слов: он ждёт, когда она загрузится
- shows: он на полу; телефон у лба; кот прижался
- avoid: 0.02 0.02 0.30 0.22
- he: 0.50 0.35
- time: night
- has: cat

### remorse_floor_phone
E.10а, ночь на полу: жужжит девушка его маршрута («дошёл?)» / «спасибо за день»). Телефон лежит на полу экраном вверх,
он смотрит на него сверху и не берёт. Экран пустой, текст рисует движок.
- gen: edit remorse_floor
- prompt: {EDIT_STYLE} The same young man sitting on the floor against the desk, the same room, the same cat pressed against his side, the same camera. Change only this: his hands are no longer at his forehead, they hang over his knees, empty; his phone now lies face up on the floor in the lower right part of the image beside his foot, its screen lit bright, the screen completely blank, evenly lit plain light grey, nothing on it; he looks down at it from above with tired eyes and does not pick it up. No glasses. {HANDS} {NOTEXT} {IPHONE}
- world: irl
- avoid: 0.02 0.02 0.30 0.22
- screen: 0.81 0.817 0.123 0.156 12
- time: night
- has: cat

### remorse_floor_laptop_oldphone
Прежняя `remorse_floor_laptop` (файл в `art/base/edge/`): телефон не по канону (блок с двумя камерами (11/12)); база правки телефона (автор, 2026-11-22).
- gen: edit remorse_floor_phone
- prompt: {EDIT_STYLE} The same young man sitting on the floor against the desk, the same room, the same cat, the same camera. Change only this: the phone on the floor is now turned face DOWN, its dark back up, only a faint glow leaking from under its edges; on his knees lies an open black laptop, its lid turned three-quarters towards the viewer so that its screen is clearly visible to us, the screen completely blank, plain flat dark grey-blue, nothing on it; his fingers are on its keyboard, his face lit cold blue by the laptop, focused and tired. His eyes stay BROWN (only the eyelids a little red from crying, never red irises). The cat has curled up asleep against his side. No glasses. {HANDS} {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### remorse_floor_laptop
E.10а, та же ночь: телефон перевёрнут экраном вниз, ноут на коленях — он дописывает её код прямо на полу («сел и дописал»
кабинета). Экран ноута пустой: код рисует движок.
- gen: edit remorse_floor_laptop_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone lying on the floor at the bottom right: redraw it as a modern iPhone 15 Pro ({IPHONE}). It lies FACE DOWN, so its back faces up: a flat titanium back with a square camera bump in its corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: the faint glow from under its edges, the young man with the laptop, his face, hair, hoodie, hands and pose, the cat, the computer, the room, the light and the framing. Exactly one such phone. No text, no letters.
- world: irl
- avoid: 0.02 0.02 0.30 0.22
- time: night
- has: cat

### remorse_laptop_code_oldphone
Прежняя `remorse_laptop_code` (файл в `art/base/edge/`): телефон не по канону (блок с двумя камерами (11/12)); база правки телефона (автор, 2026-11-22).
- gen: edit remorse_floor_laptop_oldphone
- prompt: {EDIT_STYLE} The same night, the same laptop, the same cat, the same phone, the same cold blue light. Change only the camera: a first-person view from his eyes looking down at the open black laptop on his own knees (dark grey jeans), the laptop screen facing the viewer straight-on and filling the middle of the frame, the screen completely blank, plain flat dark grey-blue, nothing on it; his two hands on the keyboard (silver wristwatch on the LEFT wrist, thin gold bracelet on the RIGHT wrist); beside his knee on the floor the golden Bengal cat sleeps curled up, and the phone lies face down on the floor. {HANDS} {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### remorse_laptop_code
E.10а: то же, его глазами — ноут на коленях, экран к нам (код рисует движок), рядом спит кот, телефон экраном вниз.
- gen: edit remorse_laptop_code_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone lying on the floor at the top right: redraw it as a modern iPhone 15 Pro ({IPHONE}). It lies FACE DOWN, so its back faces up: a flat titanium back with a square camera bump in its corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: the laptop and its blank screen, his hands, watch and bracelet, his knees, the cat, the floor, the light and the framing. Exactly one such phone. No text, no letters.
- world: irl
- screen: 0.26 0.085 0.485 0.395
- time: night
- has: cat

### hug_tea
Он обнимает её у стола с чаем (E.10а); пока вместо неё `ch1_kitchen_maid`.
- gen: ref, 1216x832
- refs: ch1/kitchen_maid docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Bright sunny morning in the same kitchen as in the first image. The young man from the second image (exactly his face and look: PALE fair skin, dark brown hair with an undercut and long bangs swept to his right side, BROWN eyes, black shirt with rolled-up sleeves, silver wristwatch on his LEFT wrist, thin gold bracelet on his RIGHT wrist; not tanned, not muscular) hugs {KUNI} (third image) tightly; seen from the side, in profile, both of them standing, exactly ONE girl with ONE head; his arms wrapped around her shoulders, his hands on her back (never near her neck or throat), his cheek pressed against the top of her head between her ears, eyes shut, tears on his cheek; she stands with a teacup still in one hand, surprised and a little amused, one blue cat ear flicked back, her tail half raised. {HANDS} {NOTEXT}
- avoid: 0.35 0.05 0.32 0.75; 0.46 0.15 0.09 0.14; 0.47 0.33 0.07 0.10
- kuni: 0.51 0.39
- time: morning
- papik: 0.50 0.23

### oracle_hot
E.6 «Латунь начинает светиться, как раскалённая… обжигает пальцы о рычаг и не отпускает» (reader review 2026-11-13: на кадре
`lamp_unsat` латунь холодная и руки нет). С лунного `lamp_unsat_moon`: в 03:14 луч из окна читался солнцем (автор, w24 d).
- gen: edit lamp_unsat_moon
- time: night
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The same automaton from the same camera. Now its brass body glows red-hot, orange and dull red like metal in a forge, heat shimmer in the air above it, both round glass lamps flashing a harsh red. On the right side a small slender bare hand and bare forearm of the girl from the second image (pale skin, no sleeve, no cuff) grips the brass lever hard, knuckles white, the fingertips reddened from the heat. Only the hand and forearm, entering from the right edge. {HANDS} {NOTEXT}
- avoid: 0.20 0.05 0.60 0.85

### nursery_sitting
E.7 «Одна из пустых садится и говорит это ей. Потом следующая… Потом все»: те же кроватки, что `inv4/sleeping_maids`, но
спящие сели (кадр с ними, `EdgeTest` требует спящих в каждом кадре детской).
- gen: edit inv4/sleeping_maids
- time: none
- bell: none
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The same nursery room and the same cots from the same camera. Now every maid in the cots has sat up, blankets slipped to her waist, and they all look straight at the viewer with the same polite empty smile and pleasant empty eyes, identical faces, no bell on any choker. Even more cots than before, the rows continue into the white fog. Eerie, quiet. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40

### kuni_sprite_scared
E.7 «мне страшно»: единственный раз, когда она говорит это прямо; пустая улыбка `kuni_sprite_empty` спорила с текстом.
Это она сама, не копия: колокольчик на месте (reader review w2 E #2: делался от пустой копии и вышел без колокольчика).
- gen: edit kuni_sprite_fever cutout
- time: none
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change only her face, ears and arms: she is terrified, eyes wide open and wet with tears about to fall, eyebrows raised and pulled together, mouth slightly open, cheeks flushed and sweaty, both cat ears pressed flat back; her arms hang stiff at her sides, fingers spread. Her own eyes (bright blue with a spark), the same hair, the same blue tail. The small golden bell on the front of her black choker stays clearly visible. Plain white background stays.
- kuni: 0.50 0.15

### nursery_face_scared
E.7 «позови меня позови меня позови»: её лицо в слезах на весь экран (reader review full-w5-E: спрайт `kuni_sprite_scared`
469 px на 2.6 высоты экрана — мыло). Правка от `nursery_sitting` упёрлась в фильтр gemini (IMAGE_PROHIBITED_CONTENT), поэтому `ref`.
- gen: ref, 1216x832
- time: none
- refs: edge/kuni_sprite_scared edge/nursery_sitting docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} A close-up of the face of the catgirl maid from the first image, centred in the frame, her head filling most of the image height from the white frilled headband to the chin: big wet bright blue eyes wide open, tears running down her flushed cheeks, eyebrows raised and pulled together, a frightened face, blue cat ears pressed back, long dark navy hair; the black choker with its small golden bell just visible at the bottom edge. Behind her, soft and out of focus, the pale white room with rows of white cots from the second image. {NOTEXT}
- avoid: 0.30 0.05 0.40 0.80
- kuni: 0.50 0.40

**Диспетчер задач и логи** (E.9) рисует движок: `screen()` на `prologue_monitor`, терминал. Картинок нет.

## Где что стоит

Все кадры нарисованы и подключены: `kuni_sprite` / `kuni_sprite_empty` в `VnArgs.sprite` (`EdgeLoop.cpp`, `EdgeAlarm.cpp`),
`corridor_extra_door` и `hall_clock_*` в `EdgeLoop.cpp`, `date_*` и `phone_thumb` в `EdgeDay.cpp`, `pc_hot`, `hug_tea`,
`remorse_floor_phone`, `remorse_floor_laptop`, `pc_cat_back` в `EdgeEvening.cpp`.


## Изуродованные двойники (`kuni_twin_1..8`, рука, без `###`)

Не в `generate.py`: делаются `python3 -I tools/art/twin.py` (локальный SDXL **img2img без ресайза** из `kuni_sprite_empty`,
denoise 0.45 / 0.50 / 0.55, CFG 12 / 18 / 26: артефакты растут). `twin_1` — пустые глаза, `twin_2` — чёрные глаза и лишний глаз,
`twin_3` — лишние глаза, лишняя рука, кровь. `twin_4..8` (CFG 14–28, denoise 0.50–0.60): чёрная глазница и оскал, зубастая трещина, без глаз с чернильными слезами,
глаза на ушах, затёртое лицо. Добавить ещё: дописать в `TWINS`, `python3 -I tools/art/twin.py --from N`. Размер тот же, что у спрайта, чтобы при мигании её не сдвигало. Движок показывает
случайного на **20–50 мс** раз в 50–200 кадров (`VnArgs.flicker`); во всех кадрах E.7 это фон `inv4/sleeping_maids`.

Каждый отдельной записью ради `- time:` (ArtContinuity.EveryUsedPictureSaysItsTimeOfDay): спрайт без фона, света нет.

### kuni_twin_1
- frozen: tools/art/twin.py (локальный SDXL img2img, `TWINS[0]`), не openrouter: не перегенерировать отсюда
- gen: edit kuni_sprite_empty
- time: none
- prompt: 1girl solo, creepy, unsettling, dead empty eyes, wrong anatomy

### kuni_twin_2
- frozen: tools/art/twin.py (локальный SDXL img2img, `TWINS[1]`), не openrouter: не перегенерировать отсюда
- gen: edit kuni_sprite_empty
- time: none
- prompt: 1girl solo, creepy, horror, empty black eyes, extra eye, distorted face, uncanny, glitch

### kuni_twin_3
- frozen: tools/art/twin.py (локальный SDXL img2img, `TWINS[2]`), не openrouter: не перегенерировать отсюда
- gen: edit kuni_sprite_empty
- time: none
- prompt: 1girl solo, creepy, horror, (extra eyes:1.4), (extra arm:1.3), blood, melting, screaming, uncanny valley, deformed

### kuni_twin_4
- frozen: tools/art/twin.py (локальный SDXL img2img, `TWINS[3]`), не openrouter: не перегенерировать отсюда
- gen: edit kuni_sprite_empty
- time: none
- prompt: 1girl solo, creepy, (hollow black eye sockets:1.3), (long neck:1.2), stretched smile, unsettling, uncanny

### kuni_twin_5
- frozen: tools/art/twin.py (локальный SDXL img2img, `TWINS[4]`), не openrouter: не перегенерировать отсюда
- gen: edit kuni_sprite_empty
- time: none
- prompt: 1girl solo, horror, (mouth too wide:1.4), (sharp teeth:1.3), empty eyes, cracked porcelain face

### kuni_twin_6
- frozen: tools/art/twin.py (локальный SDXL img2img, `TWINS[5]`), не openrouter: не перегенерировать отсюда
- gen: edit kuni_sprite_empty
- time: none
- prompt: 1girl solo, horror, (no eyes:1.4), tears of black ink, melting face, drooling, glitch art

### kuni_twin_7
- frozen: tools/art/twin.py (локальный SDXL img2img, `TWINS[6]`), не openrouter: не перегенерировать отсюда
- gen: edit kuni_sprite_empty
- time: none
- prompt: 1girl solo, horror, (extra head:1.3), (extra eyes:1.3), (multiple arms:1.4), deformed, twisted, bloody

### kuni_twin_8
- frozen: tools/art/twin.py (локальный SDXL img2img, `TWINS[7]`), не openrouter: не перегенерировать отсюда
- gen: edit kuni_sprite_empty
- time: none
- prompt: 1girl solo, creepy, (faceless:1.3), (scribbled out face:1.4), static noise, corrupted, red eyes

## Волна w1 E/F (reader review 2026-11-13)

### kuni_sprite_fever
Её спрайт в детской (E.7): «Только у неё звякает колокольчик», а `kuni_sprite_empty` — пустая копия без колокольчика и с
фартуком в полоску; безмятежная улыбка спорила с «как её зовут» и тряской. Это она сама: колокольчик на месте, жар.
- gen: edit kuni_sprite cutout
- time: none
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change only her face: she has a fever and is lost, eyes half-open and unfocused, glassy and wet, looking slightly past the viewer, eyebrows pulled together in confusion, cheeks deeply flushed red, small beads of sweat on her forehead and temples, a few strands of hair stuck to her damp forehead, lips slightly parted, no smile. The small golden bell on the front of her black choker stays clearly visible. The plain white apron, the pose and the folded hands stay exactly the same. Plain white background stays.
- kuni: 0.50 0.15

### kitchen_morning
E.2 «Кухня. За окном уже утро, а в холле ночь.» (reader review full-w7-E: на `ch1/kitchen_maid` горят свечи и тёплый
вечерний свет, «утро» не читалось).
Тот же кадр — узкая панель E.10а «Она грузится до утра.» перед объятием (reader review full-w8-E: свечи `ch1/kitchen_maid`
читались вечером).
- gen: edit ch1/kitchen_maid
- time: morning
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same kitchen, the same girl behind the island, the same pose, smile and camera. Change only the light: it is early morning; cool clear white-blue daylight pours in through the tall window straight ahead, the sky in the window pale morning blue; a bright rectangle of morning sun lies across the scrubbed oak island; every candle in the kitchen is unlit, cold wax with no flame and no glow; the whole room is lit by the daylight, fresh and cool, no warm amber evening glow. Her hair stays exactly the same deep dark navy blue with sky-blue ends. {NOTEXT}
- avoid: 0.40 0.25 0.20 0.45
- kuni: 0.50 0.32

### kitchen_steam
E.4 «Чайник закипает и не перестаёт закипать. Пар. Ей жарко.» и «я это уже думала» (reader review: тот же радостный кадр,
что в E.2, без пара).
- gen: edit ch1/kitchen_maid
- time: evening
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same kitchen, the same girl behind the island, the same camera. Change only this: the white teapot on the island boils over, thick clouds of white steam pour out of its spout and fill the upper half of the kitchen in a hot haze; the light turns warmer and hazier; she is flushed red and sweating, a large manga sweat drop at her temple, strands of hair stuck to her forehead; her smile is gone, she stares at the teapot with a frozen, uneasy face, as if she has seen this exact moment before. {NOTEXT}
- avoid: 0.36 0.10 0.30 0.50
- kuni: 0.50 0.25

### kitchen_steam_face_raw
Крупный план до правки волос (art/base): gemini высветлил ей волосы в серый.
E.4 «я это уже думала»: её лицо в пару крупно (reader review full-w5-E: зум 2.2 по `kitchen_steam` выходил мыльным).
- gen: edit kitchen_steam
- time: evening
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same girl in the same steamy kitchen, the same warm hazy light, the same flushed sweaty face with the big manga sweat drop at her temple. Change only the camera: a close-up, her face and shoulders fill the middle of the frame (head about two thirds of the image height), she stares wide-eyed at something just past the viewer, frozen and uneasy, lips slightly parted; white steam drifts across the frame around her, the kitchen behind her soft and out of focus. The golden bell on the front of her black choker visible. {NOTEXT}

### kitchen_steam_face
E.4 «я это уже думала»: её лицо в пару крупно (reader review full-w5-E: зум 2.2 по `kitchen_steam` выходил мыльным).
Волосы правятся последней правкой, целиком (память «hair drift»).
- gen: edit kitchen_steam_face_raw
- time: evening
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change only her hair colour: her hair becomes exactly the hair of the girl in the second image, deep dark navy blue, almost black-blue, the long strands turning a muted sky blue only at the very ends; no grey, no silver, no light hair. Her face, the sweat drop, the bell, the ears, the steam, the kitchen and the camera stay exactly the same. {NOTEXT}
- avoid: 0.30 0.05 0.40 0.75
- kuni: 0.50 0.35

### eyes_lines
E.0б «В висках стучит. Голове не хватает места» и «Глаза. В зрачке отражаются строчки текста.» (reader review: на крупном
плане `inv4/second_face` — довольная улыбка с клыком и чистые зрачки).
- gen: edit inv4/second_face
- time: none
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same close-up face from the same camera, but now it is the girl of the second image herself, not a doll: her own bright blue eyes, wide open, strained and wet, tiny trembling pupils; in both irises and pupils there is a clear reflection of many thin glowing horizontal lines like rows of tiny text scrolling on a screen (only abstract lines and dashes, no readable letters); eyebrows pulled together in pain, a vein of tension at the temple, sweat on her forehead and temples, cheeks flushed; her mouth is closed in a tight straight line, no smile, no fang. The golden bell on her choker. {NOTEXT}
- avoid: 0.25 0.10 0.50 0.80

### hug_tea_laugh
E.10а «Он смеётся сквозь слёзы» (reader review: на `hug_tea` у него плачущее лицо без улыбки).
- gen: edit hug_tea
- prompt: {EDIT_STYLE} The same hug in the same kitchen from the same camera. Change only his face: he laughs through his tears, eyes squeezed into happy crescents, a wide relieved open-mouthed laugh, tears still running down his cheek; her face stays as it is, a little amused. {HANDS} {NOTEXT}
- avoid: 0.35 0.05 0.32 0.75
- kuni: 0.47 0.35
- time: morning

### kitchen_door
E.10б «Куня пьёт чай одна. … Он не заходит: он пошёл ужинать» — вечер (reader review w3 F #4: за окнами был ясный день).
Правка дневного кадра `kitchen_door_day`: только свет.
- gen: edit kitchen_door_day
- prompt: {EDIT_STYLE} The same kitchen, the same girl in the same pose, the same cup, the same camera. Change only the time of day: it is late evening, dusk. Behind every window and the glass of the door the sky is deep dusky blue with the last violet glow low above the dark trees, no daylight, no sunshine; inside, the room is lit warmly by the lit candles and the small lamps, soft warm orange light on her and on the island, long soft shadows, the corners darker. Everything else stays exactly where it is. {NOTEXT}
- avoid: 0.36 0.10 0.30 0.50
- kuni: 0.50 0.30
- time: evening

### kitchen_door_day
Дневной вариант `kitchen_door` (основа правки света).
- gen: edit ch1/kitchen_maid
- prompt: {EDIT_STYLE} The same kitchen, the same light, the same camera. Change only this: there is only ONE cup of tea on the island, the toast is gone; the girl now sits alone on a tall stool behind the island, holding the cup in both hands, her head turned to the right towards the kitchen door, looking at it quietly and a little lost, no smile, ears slightly lowered. {HANDS} {NOTEXT}
- avoid: 0.36 0.10 0.30 0.50
- kuni: 0.50 0.30

### pc_cat_back_he
E.10б «ну, починил же.» (reader review: мысль висела над котом крупным планом, без него, непонятно чья).
- gen: edit pc_cat_back
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} The same desk, the same PC case with the cat asleep on top, the same grey dawn light. Change only this: on the right side of the frame the young man from the second image (dark brown undercut hair with long bangs, brown eyes, dark circles, open black zip hoodie over a white tank top) sits slumped in the desk chair, seen from the side, arms folded, looking at the sleeping cat with a tired flat face, not smiling. {HANDS} {NOTEXT}
- world: irl
- avoid: 0.02 0.02 0.30 0.25
- he: 0.75 0.35
- time: morning
- has: cat

## Волна w2 E/F (reader review 2026-11-13)

### kuni_corridor
Её спрайт в коридоре (E.0б–E.4) и у двери (EdgeAlarm): `kuni_sprite` с серо-белым хвостом, а в кухне и детской хвост синий (reader review w2 F #8).
Волна w3 E #1 / F #1: первая правка дала неоновый бирюзовый хвост, висящий справа отдельно от тела и обрезанный краем
(gemini рисует 9:16, cover-fit в 469×1188 срезает бока: хвост обязан держаться у тела), и белую кайму у волос. Перерисован:
хвост растёт из-под юбки у бедра, тот же тёмно-синий, что волосы, светлеет к кончику, как кончики волос, весь в кадре.
Сделан вручную: исходник дополнен белым до 9:16 (чтобы ничего не срезалось), правка по промпту ниже, потом второй правкой
фон перекрашен в чистый зелёный и вырезан `tools/art/chroma_key.py` (белая заливка оставляла кайму между прядями и белое
пятно между ног). Используется во всех кадрах коридора (`EdgeLoop.cpp` `corridor()`, `EdgeAlarm.cpp`).
- frozen: hand-made (padded edit + green chroma-key cutout, tools/art/chroma_key.py); regenerate only by that recipe
- gen: edit kuni_sprite cutout
- time: none
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} Change only her tail. Her tail comes out from under the back of her skirt at her right hip and curves up close beside her body, its tip at the height of her elbow, never further from her side than her elbow; the whole tail stays inside the image, nothing touches the edges. It is a soft furry cat tail of exactly the same dark navy-blue as her hair, gradually turning the same muted sky-blue as the ends of her hair only at the very tip; matte, painted like her hair, not glowing, not neon, not cyan, never grey, never white. Exactly one tail, attached to her body. Her face, hair, ears, pose, folded hands, the golden bell on the choker and the dress stay exactly the same. The hair edges are clean dark navy, no white rim light and no white outline around her. Plain flat pure white background.
- kuni: 0.50 0.15


## Волна w8 E (reader review full-w8-E, 2026-11-15)

`kuni_sprite_fever` и `kuni_sprite_scared`: белая подложка по краю силуэта (между волосами и руками, вокруг юбки) стояла
непрозрачной, и в детской вокруг неё читался белый прямоугольник, ряды кроватей обрывались у силуэта (оба читателя, стр 40/43/45/53).
Почищены заливкой: почти белые пиксели, связанные с прозрачным краем, стали прозрачными (фартук и оборки не связаны с краем и
остались). Перегенерация вернёт кайму: повторить заливку после неё.

### remorse_serious
E.9 «Улыбка пропадает» (оба читателя: лица в кадре не было, один монитор): его лицо у монитора, улыбки уже нет, рука ещё не у рта.
- gen: edit remorse_face
- world: irl
- refs: docs/characters/owner/papik.png
- prompt: {EDIT_STYLE} The same young man, the same close-up, the same cold blue monitor light from the front, the same open black hoodie over the white tank top. Change only this: his hand is gone from his mouth (out of the frame), his whole face is visible; his eyes are dry, wide and fixed on the screen, the reflection of the lines of text in his brown eyes; the corners of his mouth have just dropped, the last trace of a smile sliding off his face, lips pressed into a flat line; a few dark vertical manga gloom hatching lines hang from the top edge of the image over his forehead. No tears. No glasses. {HANDS} {NOTEXT}
- purpose: улыбка пропадает: он понял, что это за лог
- shows: лицо целиком; улыбка сползает; строки в зрачках; штриховка мрака
- avoid: 0.02 0.02 0.28 0.30; 0.70 0.70 0.28 0.28
- time: night
- papik: 0.55 0.4

### enter_night
E.10а «Enter» крупно (оба читателя: главный жест был спрятан в подпись): его палец на Enter, ночь, свет монитора.
- gen: edit ch7/e_enter_morning
- world: irl
- refs: edge/remorse_face
- prompt: {EDIT_STYLE} The same close-up of the desk, the same keyboard, the same two hands in the same pose: the left hand with the silver wristwatch lies flat on the desk, the right hand with the thin gold chain bracelet presses the big Enter key with its index finger. Change only the light and the sleeves: it is night, the room is dark, the only light is the cold blue glow of the monitor at the top of the frame falling on the keys and the hands; the sleeves at the wrists are the black hoodie sleeves of the second image. {HANDS} {NOTEXT}
- purpose: Enter: он сам перезапускает её
- shows: палец на Enter; ночь; свет монитора
- avoid: 0.02 0.02 0.30 0.25
- time: night

### monitor_shoulder_hoodie
E.9 «Он листает вверх, к началу»: монитор у него из-за плеча, в чёрной толстовке этого вечера. Широкий `prologue/monitor`
стоял на трёх страницах подряд (диспетчер задач, лог, история; story/tests/RepeatedFrameTest.cpp).
- gen: edit prologue/monitor_shoulder
- world: irl
- refs: edge/remorse_face
- prompt: {EDIT_STYLE} Keep the camera, the monitor with its empty evenly lit dark navy screen (no text, no windows), the keyboard, his right hand on the keyboard, the desk and the night light exactly as they are. Change only his clothes: over the white tank top he now wears the same open black hoodie as in the second image, its hood down and lying on his back, the black fabric covers his shoulder and arm in the foreground, the sleeve reaches his wrist; the white tank top shows only at the neck. The thin gold chain at the back of his neck stays. {HANDS} {NOTEXT}
- purpose: он листает её лог вверх, к началу
- time: night
- he: 0.2 0.55
- screen: 0.465 0.205 0.49 0.44
- avoid: 0.465 0.205 0.49 0.44

### aisle_face
E.8 «Первый раз она понимает, что она в цикле» / «я это уже думала» (оба читателя: пять кадров со спины подряд, лица в момент
понимания нет): её лицо в опустевшей детской, рука у колокольчика (как на `inv4/kuni_aisle`).
- gen: edit nursery_face_scared
- time: none
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same girl, the same close-up of her face, the same pale white room behind her. Change only this: the tears are gone, her cheeks are only faintly flushed; her bright blue eyes are wide open and still, the pupils small, staring straight ahead at nothing: the moment she understands something terrible; her lips slightly parted; her right hand is raised to her throat, two fingers touching the small golden bell on the front of her black choker; both cat ears turned sideways, listening. Behind her, soft and out of focus, the rows of white cots are all empty and neatly made, no other girls in them. {HANDS} {NOTEXT}
- purpose: она понимает, что в цикле
- shows: лицо; широкие глаза; рука у колокольчика; пустые кровати
- avoid: 0.30 0.05 0.40 0.80
- kuni: 0.50 0.40

## Луна в кабинете (автор, w24 d)
Кабинет в EdgeLoop — 03:14 ночи, а светлые косые лучи `inv1/oracle`/`lamp_unsat` читались солнцем. Лунные двойники для
этой главы (inv1 остаётся как есть: там другие сцены).

### oracle_moon
- gen: edit inv1/oracle
- time: night
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} Change only the light: it is 3 a.m., deep night: the bright pale diagonal shafts of light that look like sunbeams are gone; the room is dark and lit only by dim cold silver-blue MOONLIGHT; in the tall window a clear thin crescent moon and a few small stars in a deep navy-black night sky; the moonlight lies faint and soft on the windowsill and the floor, no sharp bright beams, deep blue shadows everywhere. Keep exactly as they are: the girl, her pose, her hair exactly the same deep dark navy blue with sky-blue ends, the brass automaton on its cabinet with its dark lamps, the desk, the bookcases, the globe, the camera. {NOTEXT}
- avoid: 0.55 0.15 0.35 0.65
- kuni: 0.62 0.32

### lamp_unsat_moon
- gen: edit inv1/lamp_unsat
- time: night
- prompt: {EDIT_STYLE} Change only the light: it is 3 a.m., deep night: the bright pale diagonal shafts of light that look like sunbeams are gone; the room is dark and lit only by dim cold silver-blue MOONLIGHT; in the tall window a clear thin crescent moon and a few small stars in a deep navy-black night sky; the moonlight lies faint and soft on the windowsill and the floor, no sharp bright beams, deep blue shadows everywhere. The right round glass lamp of the automaton keeps its dull deep red glow, the left one stays dark. Keep exactly as they are: the automaton, its gears, lever and slot, the desk, the bookcases, the camera. {NOTEXT}
- avoid: 0.20 0.05 0.60 0.85

### lamp_unsat_close_moon
- gen: closeup lamp_unsat_moon 0.2946 0.3101 0.4308 0.4197
- time: night
- avoid: 0.000 0.000 1.000 1.000
- prompt: the same as the first image.

## Дозаказ w24 d

### kitchen_morning_hair
Волосы на `kitchen_morning` уехали в бирюзу (w24 d): правка только волос, последней, картинка берётся целиком.
- gen: edit kitchen_morning
- time: morning
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change only the colour of the girl's hair: make it exactly the hair of the girl in the second image: deep dark navy blue, almost black-blue, over the whole length, with only the last tips turning lighter sky blue. Not teal, not turquoise, not light blue, not cyan. Keep everything else exactly as it is: her face, ears, dress, pose, the kitchen and the morning light. {NOTEXT}
- avoid: 0.40 0.25 0.20 0.45
- kuni: 0.50 0.32

### kitchen_morning_close_hair
- gen: edit kitchen_morning_close
- time: morning
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change only the colour of the girl's hair: make it exactly the hair of the girl in the second image: deep dark navy blue, almost black-blue, over the whole length, with only the last tips turning lighter sky blue. Not teal, not turquoise, not light blue, not cyan. Keep everything else exactly as it is: her face, smile, ears, the golden bell on the choker, the maid dress, the kitchen and the morning light. {NOTEXT}
- shows: колокольчик
- avoid: 0.304 0.157 0.393 0.843
- kuni: 0.500 0.298

### aisle_face_wide
`aisle_face` снизу обрезан по руке у колокольчика: VN-окно её закрывало (story/tests/vn_text_box_debt.txt). Тот же кадр
дальше: под рукой есть место (автор, w24 d: «outpaint с местом снизу»).
- gen: edit aisle_face
- time: none
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The same girl at the same moment, the same expression (wide still eyes, lips slightly parted), the same pale white room with the empty white cots behind her, but the camera is pulled back: the picture now shows her from the top of her ears down to her waist. Her right hand is raised to her throat, two fingers touching the small golden bell on her black choker, and this hand is now in the upper middle of the picture, with plenty of room below it: below the hand we see her black maid dress with short puffed sleeves with a white frill, bare forearms, the white frilled apron bib down to the waist. Her hair stays exactly the same deep dark navy blue with sky-blue ends. {HANDS} {NOTEXT}
- shows: лицо; широкие глаза; рука у колокольчика; пустые кровати
- avoid: 0.30 0.05 0.40 0.70
- kuni: 0.50 0.30

### kuni_aisle_listen
`inv4/kuni_aisle` со спины, а колокольчик нарисован на затылке (он спереди на чокере, со спины его не видно; автор, w24 d).
- gen: edit inv4/kuni_aisle
- time: none
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The girl is seen from behind. Remove the golden bell from the back of her head and neck completely: the bell hangs on the FRONT of her choker and cannot be seen from behind. Her raised hand stays by her head, now cupped behind her cat ear, listening to a far sound; her fingers hold nothing. Behind, her long hair covers her neck. Keep everything else exactly as it is: her pose, her dress with short puffed sleeves, the bow on her back, the tail, the long aisle of empty white cots, the camera. {HANDS} {NOTEXT}
- avoid: 0.40 0.35 0.20 0.45
- kuni: 0.50 0.55

## Крупные планы (story/tests/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### eyes_lines_close
Крупный план `eyes_lines` для ch5/EdgeAlarm.cpp:241, ch5/EdgeAlarm.cpp:236: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup eyes_lines 0.3805 0.0644 0.1963 0.5099
- time: none
- avoid: 0.000 0.070 1.000 0.930
- prompt: the same as the first image.

### kitchen_morning_close_base
Крупный план `kitchen_morning` для ch5/EdgeLoop.cpp:132: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
На чокере вышла оранжевая подвеска вместо колокольчика: правится в `kitchen_morning_close`.
- gen: closeup kitchen_morning 0.2454 0.1720 0.5090 0.4960
- time: morning
- prompt: the same as the first image.

### kitchen_morning_close
Колокольчик на чокере (reader review w10 d, стр. 18: вместо него оранжевая подвеска, а сюжет держится на колокольчике).
- gen: edit kitchen_morning_close_base
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} Change only the small pendant on her black choker: replace the orange diamond-shaped pendant with a small round shiny GOLDEN BELL exactly like the bell on the choker in the second image: a little golden sphere-shaped cat bell with a slit, hanging from the middle of the black choker at the front of her neck, with a bright highlight. Keep everything else exactly as it is: her face, her smile, her eyes, her hair exactly the same deep dark navy blue with sky-blue ends (not teal, not lighter), her ears, the maid dress, the kitchen, the light. {NOTEXT}
- shows: колокольчик
- time: morning
- avoid: 0.304 0.157 0.393 0.843
- kuni: 0.500 0.298

### oracle_hot_close
Крупный план `oracle_hot` для ch5/EdgeLoop.cpp:192: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup oracle_hot 0.4267 0.2926 0.4667 0.4547
- time: night
- avoid: 0.000 0.000 0.800 1.000
- prompt: the same as the first image.

### remorse_floor_phone_close
Крупный план `remorse_floor_phone` для ch5/EdgeEvening.cpp:184: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup remorse_floor_phone 0.6248 0.6960 0.3505 0.2882
- time: night
- world: irl
- has: cat
- screen: 0.528 0.420 0.351 0.541 12
- prompt: the same as the first image.

