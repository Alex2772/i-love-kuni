# Арт: 05_beforeparty/06_homebody

Картинки: `data/img/05_beforeparty/06_homebody/`, сцены: `story/src/story/05_beforeparty/06_homebody/`, список id: `story/src/story/05_beforeparty/06_homebody/Images.h`.
Формат — `docs/art/README.md`. Глава «Глава 12. Домосед», что в ней: комментарий в начале её `.cpp` и `TASK_side_cast_expansion.md` «Календарь».

Неделя 2, пн–чт. IRL: его однушка (`docs/locations/apartment`), безымянный город (`docs/locations/city`, цепочка от
`street.webp`), вебкамера Ники (её комната из «Одной рубашки»). Её мир: холл особняка (`docs/locations/mansion/hall.webp`).
Каждая следующая панель места рисуется от предыдущей (мангака §10).

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK_IRL: the young man from the reference (real-life version): slim, dark chestnut-brown hair with an undercut (shaved left side) and a fringe swept to the right, brown eyes, dark circles under the eyes, white tank top, grey home sweatpants, a thin gold chain necklace without pendant, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist
- define PAPIK_OUT: the young man from the reference (real-life version, going out; NO glasses): slim, younger and more tired than a model, pale skin, dark chestnut-brown hair with an undercut (shaved left side) and a messy fringe swept to the right, brown eyes, dark circles under the eyes, a black zip hoodie worn open over a white tank top, dark grey jeans, black sneakers, a thin gold chain necklace without pendant, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist
- define PAPIK_HOODIE: the young man from the reference (real-life version, at home, dressed to go out half way): slim, younger and more tired than a model, pale skin, dark chestnut-brown hair with an undercut (shaved left side) and a messy fringe swept to the right, brown eyes, dark circles under the eyes, a black zip hoodie worn open over a white tank top, grey home sweatpants, barefoot, a thin gold chain necklace without pendant, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist
- define IRLFACE: he must be recognisably the same man as the IRL references (full figure and face): a young, pale, slightly boyish face with a soft jaw, tired droopy half-lidded DARK BROWN eyes with dark circles under them, straight dark eyebrows, DARK chestnut-brown hair (dark, not reddish, not light brown, not ginger): his LEFT side of the head is shaved short in an undercut, the long top is swept across his forehead to his RIGHT in a messy fringe falling over his right eyebrow (he faces the viewer, so the SHAVED side is on the RIGHT side of the picture and the fringe hangs on the LEFT side of the picture, exactly as on the face reference; do not mirror it); a thin gold chain necklace on his neck over the white tank top, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist
- define DREAMFACE: he must be recognisably the same man as the dream references (full figure and face): a handsome, slightly older and sharper face than a boy, warm tanned skin, an angular jaw and high cheekbones, thick straight dark eyebrows, narrow confident DARK BROWN eyes with a faint knowing smirk in them; dark chestnut-brown hair: his LEFT side of the head shaved short in an undercut, the longer top swept to his RIGHT into a fringe over his right brow (he faces the viewer, so the SHAVED side is on the RIGHT side of the picture and the fringe hangs on the LEFT side of the picture, exactly as on the face reference; do not mirror it); a black shirt slightly unbuttoned with the sleeves rolled up to the elbows, a thin gold chain on his neck, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist, black trousers
- define BARSUK: Barsuk, exactly the man of the Barsuk reference images: a big broad slightly chubby kind man of about 25, short dark hair with a single grey-white streak at the front like a badger, short full dark beard, cheerful teasing grin with eyes crinkled from laughing; red and black flannel shirt open over a dark t-shirt, dark jeans, brown boots, plain gold wedding ring on his right ring finger
- define BARSUK_WALK: walking with his chest pushed out and shoulders back, both hands clasped behind his back at the small of his back, chin slightly up, like the master of the street
- define NIKA7: Nika, exactly the young woman of the Nika reference images: a messy shoulder-length dark ash-brown choppy bob with blunt ragged bangs, grey-green eyes, sharp straight eyebrows, slight shadows under the eyes, a small silver ring in one ear, an oversized faded dark-green hoodie, black over-ear headphones around her neck
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with short puffed sleeves ending at the upper arm with a small white frill, bare forearms and wrists, no cuffs, with a black bow, white frilled apron, white frilled headband, black stockings
- define IRL7: New panel for the same anime manga, in the same cold digital anime style as the prologue reference images (clean line art, cool desaturated real-world palette, ordinary modern Russian flat, no candles, no mansion).
- define STREET: the same street as in the first image: the old brick five-storey buildings with the shops on the ground floor on the left (a grocery, a pharmacy with a green cross, a cafe with a red awning; every sign blank), the cracked asphalt road with parked old cars, the lamp posts and the trees with the last yellow leaves on the right, the tall grey panel block at the far end
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define BLANKSCREEN: the screen is completely blank, plain flat dark grey-blue, with no text, no icons and no reflections of text
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible

## Работа (дни)

### desk_day
Он работает из дома: днём за столом, гарнитура, код на мониторе (опорный кадр его дня).
- purpose: он работает, а не бездельничает
- gen: ref, 1216x832
- world: irl
- time: day
- refs: docs/locations/apartment/apartment_morning.webp 00_prologue/room docs/characters/owner/papik-irl-full.png docs/characters/owner/papik.png
- prompt: {IRL7} {KAWAII7} The small flat of the first image in the DAYTIME: grey daylight from the window on the left wall, the room tidier than at night. {PAPIK_IRL} (third image, fourth for the face) sits in the blue gaming chair at the dark desk, seen from the side and a little behind on the left, a black headset with a microphone on his head, his hands on the black keyboard, focused, alive, a mug of coffee by the keyboard. On the big monitor in front of him: {BLANKSCREEN}. The second monitor and the black PC tower with blue fans stand as in the second image. No cat, no animals. {HANDS} {NOTEXT}
- shows: он за столом днём, гарнитура, кофе
- screen: 0.49 0.41 0.12 0.12
- avoid: 0.48 0.27 0.33 0.33
- papik: 0.38 0.40

### desk_day_talk
Созвон: он отвечает в микрофон гарнитуры, рука показывает на экран.
- purpose: стендап, он говорит по делу
- gen: edit desk_day
- world: irl
- time: day
- prompt: {EDIT_STYLE} {KAWAII7} The same moment a few seconds later: he has turned his head a little towards the viewer and is speaking into the headset microphone, explaining something calmly, his right hand off the mouse pointing two fingers at the monitor. {HANDS} {NOTEXT}
- shows: он говорит в гарнитуру, показывает на экран
- avoid: 0.33 0.33 0.09 0.13; 0.48 0.40 0.13 0.14
- papik: 0.37 0.38
- screen: 0.48 0.41 0.12 0.12

### desk_bug
Баг: он навис над монитором, кулак у рта.
- purpose: дедлайн, что-то сломалось
- gen: edit desk_day
- world: irl
- time: day
- prompt: {EDIT_STYLE} {KAWAII7} The same room and daylight. He leans in close to the big monitor with his elbows on the desk, his fist pressed to his mouth, eyes narrowed and fixed on the screen, a frown: something is broken. The headset is pushed down around his neck. {HANDS} {NOTEXT}
- shows: он навис над монитором, хмурится
- avoid: 0.40 0.30 0.09 0.13; 0.53 0.40 0.08 0.14
- papik: 0.44 0.36
- screen: 0.53 0.40 0.08 0.14

### desk_night
Ночь после прогулки: он догоняет работу, свет только от мониторов.
- purpose: он доделывает то, что бросил ради Барсука
- gen: edit desk_day
- world: irl
- time: night
- prompt: {EDIT_STYLE} {KAWAII7} The same room and camera, but late at night now: the window on the left is dark, the only light is the cold blue glow of the monitors on his face and the blue fans of the PC tower. He sits as before at the keyboard, typing fast, tired but steady, the black zip hoodie still on over the tank top, the headset around his neck. {HANDS} {NOTEXT}
- shows: ночь, он в худи печатает
- avoid: 0.33 0.34 0.09 0.13; 0.49 0.41 0.13 0.14
- papik: 0.37 0.40
- screen: 0.49 0.41 0.13 0.14

### desk_release
Четверг, релиз ушёл: он откинулся в кресле, руки за головой.
- purpose: сделал; тишина после
- gen: edit desk_day
- world: irl
- time: evening
- prompt: {EDIT_STYLE} {KAWAII7} The same room in the warm late-afternoon light now: low golden sun from the window on the left lies across the desk. He has leaned far back in the chair with both hands behind his head, the headset pushed down around his neck, eyes half closed, a small tired satisfied smile. {HANDS} {NOTEXT}
- shows: он откинулся, руки за головой, золотой свет
- avoid: 0.24 0.36 0.10 0.14
- papik: 0.33 0.43

### desk_release_doze
Тёплая Куня (`warm(L)`, `thursdayRelease`): после «иди спи» он задремал в кресле, довольный, глаза закрыты. Отдельная немая IRL-панель (автор: «с закрытыми глазами пускай будет IRL версия отдельной немой панелью»); крик «СОЗДАТЕЛЬ!» уже на `sozdatel_split`.
- purpose: тишина после релиза: он доволен и выключился; её крик дальше ломает эту тишину
- gen: edit desk_release
- refs: docs/characters/owner/papik-irl-full.png docs/characters/owner/papik.png
- world: irl
- time: evening
- prompt: {EDIT_STYLE} {KAWAII7} The same moment, the same room, camera, framing, golden evening light and the same pose: leaned far back in the blue chair, both hands behind his head, the headset around his neck. The man is the man of the second image (full figure) and the third image (face): {IRLFACE}. Redraw his head, hair and face to match them exactly. Hair sides as seen in the picture: on the LEFT side of the picture his hair is LONG, a thick fringe hangs down over that temple and eyebrow, and there is NO shaved patch on that side at all; the short shaved undercut is only on the RIGHT side of the picture, above his ear on that side. His eyes are now FULLY closed (two soft curved lines), a calm satisfied little smile, his head tilted slightly back against the headrest, completely relaxed, dozing off. The room, the chair and his pose do not change. {HANDS} {NOTEXT}
- shows: он откинулся, руки за головой, глаза закрыты, довольная улыбка
- avoid: 0.29 0.36 0.09 0.13
- papik: 0.335 0.42

### sozdatel_irl
Основа правой половины `sozdatel_split` (`sozdatel_irl_shock`, art/base): `desk_release_doze`, кадр с ним по центру, чтобы шов прошёл через него самого.
- gen: closeup desk_release_doze 0.02 0.12 0.62 0.88
- refs: docs/characters/owner/papik-irl-full.png docs/characters/owner/papik.png
- world: irl
- time: evening
- prompt: only what is in the first image, nothing new. {IRLFACE}. The young man in the white tank top leaned far back in the blue gaming chair, both hands behind his head, the headset around his neck, eyes FULLY closed, a calm satisfied smile; the window with the golden evening light behind him on the left, the edge of the desk with the keyboard and the mug on the right. {HANDS} {NOTEXT}

### sozdatel_dream_day
Левая половина `sozdatel_split` (art/base): та же композиция и поза, что `sozdatel_irl`, но мир Куни: кабинет особняка, грёзный Папик. Первый шаг: вечерний свет как у IRL-кадра; ночь — следующим edit (`sozdatel_dream`), чтобы поза не уехала.
- gen: edit sozdatel_irl
- refs: docs/locations/mansion/study.webp docs/characters/owner/papik-dream-full.png docs/characters/owner/papik-dream-face.png
- world: house
- time: evening
- prompt: {EDIT_STYLE} Keep EXACTLY the camera, the framing, the composition and the man's pose from the first image: he leans far back in a chair at the same place in the frame, both hands behind his head, eyes FULLY closed, a calm satisfied little smile, dozing. His head stays EXACTLY where it is in the first image, in the horizontal middle of the picture, at the same height and the same size; the chair stays in the middle, nothing moves to the left or right. Change the world around him into the mansion study of the second image: dark wood panelling, tall bookshelves with old books, a brass globe, a big dark wooden writing desk where the computer desk was, with a closed silver laptop and a green banker's lamp on it (no monitors, no computer case, no keyboard), a tall arched window with small panes on the left where the flat's window was, the warm golden evening light falling through it, dark parquet floor, a deep carved wooden armchair with dark green leather instead of the gaming chair, a burgundy rug instead of the bed. The man becomes the man of the third (full figure) and fourth (face) images, his dream look; redraw his head, face and hair to match them exactly: {DREAMFACE}; black sneakers; no headset, no tank top. {HANDS} {NOTEXT}

### sozdatel_dream
Основа левой половины `sozdatel_split` (`sozdatel_dream_shock`, art/base): `sozdatel_dream_day` ночью. В её мире уже ночь, как на `03_memory/05_cabinet/study_macbook`, где идёт диалог после шва: шов делит и свет (золотой вечер IRL / ночь кабинета).
- gen: edit sozdatel_dream_day
- refs: 03_memory/05_cabinet/study_macbook
- world: house
- time: night
- prompt: {EDIT_STYLE} Change ONLY the light and the time of day; the man, his pose, his place in the frame, the chair, the desk, the shelves, the window and the camera stay EXACTLY where they are, pixel for pixel. It is NIGHT now, like in the second image: the arched window shows a deep dark-blue night sky with a few stars, no sunbeam and no golden light anywhere; the study is lit only by the warm green banker's lamp on the desk and two small candles on the shelves, warm pools of light in a dark room. {NOTEXT}

### sozdatel_irl_shock
Правая половина `sozdatel_split` (art/base): `sozdatel_irl`, но её крик его подбросил: глаза распахнуты, шок (автор: «на панели с разрывом у Папика будет шок с открытыми глазами»).
- gen: edit sozdatel_irl
- refs: docs/characters/owner/papik.png docs/characters/owner/papik-irl-full.png
- world: irl
- time: evening
- prompt: {EDIT_STYLE} The same frame, the same camera, the same golden evening light, the same chair and the same pose: leaned back in the blue gaming chair, both hands behind his head, the headset around his neck. He stays the man of the second image (face) and the third image (full figure): {IRLFACE}. Change ONLY his expression: he has just been jolted awake by a sudden shout, his eyes are now WIDE OPEN in shock, round with small pupils, eyebrows shot up high, his mouth slightly open, his head jerked a little forward off the headrest; one small sweat drop by his temple and a few thin black manga shock lines radiating around his head. Nothing else changes. {HANDS} {NOTEXT}

### sozdatel_dream_shock
Левая половина `sozdatel_split` (art/base): `sozdatel_dream` с тем же шоком, что `sozdatel_irl_shock`. Часы на ЛЕВОЙ руке.
- gen: edit sozdatel_dream
- refs: docs/characters/owner/papik-dream-face.png docs/characters/owner/papik-dream-full.png
- world: house
- time: night
- prompt: {EDIT_STYLE} The same frame, the same camera, the same night light, the same armchair and the same pose: leaned back in the green leather armchair, both hands behind his head. Change ONLY his face and head: he has just been jolted awake by a sudden shout, his eyes are now WIDE OPEN in shock, round with small pupils, eyebrows shot up high, his mouth slightly open, his head jerked a little forward; one small sweat drop by his temple and a few thin black manga shock lines radiating around his head. He stays the man of the second (face) and third (full figure) images: {DREAMFACE}. The warm light of the green lamp falls on his face and hair, so his face is clearly lit and readable and his hair is visibly warm chestnut-brown, not black. His wrists: the wrist on the LEFT side of the picture is his RIGHT wrist: remove the silver watch from it, it wears only a very thin delicate gold chain bracelet; the silver watch is on his other wrist (the arm on the RIGHT side of the picture), even if only partly visible behind his head. Nothing else changes. {HANDS} {NOTEXT}

### sozdatel_split
**Картинка автора** (2026-12-09, 323×534, вертикальная): лежит в data/img как есть, `--adopt`; не перегенерировать — затрёт его. В игре — колонка в полстраницы, чтобы не растягивать. Ниже — старая спека, по которой её делали раньше.
Немая панель её крика: одна композиция, порванная рукой посередине. Слева грёзный Папик в кабинете (`sozdatel_dream_shock`), справа IRL Папик в той же позе (`sozdatel_irl_shock`); оба в шоке, глаза открыты. Шов идёт через него самого, рваный и небрежный: так резко она выдернула его из его мира в свой (автор: «линия разрыва… стерильная, ожидал что-то более неаккуратное, небрежное»). Слева внизу её «СОЗДАТЕЛЬ!» из телефона, хвост в угол.
- purpose: два мира одного момента; её крик из телефона рвёт его IRL и тянет в кабинет особняка
- gen: split sozdatel_dream_shock sozdatel_irl_shock 0.545 0.36
- world: both
- time: night
- prompt: (no prompt: tools/art/zigzag_split.py rips the two pictures apart, the tear through 0.545 0.36, his face)
- shows: он откинулся, руки за головой, глаза распахнуты в шоке
- avoid: 0.36 0.16 0.28 0.26
- papik: 0.50 0.27

### sozdatel_split_v1
Вариант 1 разрыва (на выбор автору, в игру не подключён; игра держит `sozdatel_split`): **рядом**. Слева кабинет особняка (грёзный Папик), справа его комната (IRL Папик), каждая половина — целый средний план с целым лицом в шоке; рваный разрыв идёт вертикально МЕЖДУ ними, не через него.
- purpose: два мира одного момента; лицо целое, разрыв между мирами
- gen: ref, 1216x1184
- refs: sozdatel_dream_shock sozdatel_irl_shock docs/characters/owner/papik-dream-face.png docs/characters/owner/papik.png
- world: both
- time: night
- prompt: New panel for the same anime manga, the same art style as the first two images. One square picture torn in two by a vertical rip down the middle. LEFT half: the night mansion study of the first image (arched window with the night sky, bookshelves, the green banker's lamp), the man of the first image in his dream look, the same man as the third image: {DREAMFACE}; seated in the green leather armchair, a medium shot from the waist up, his whole head and face inside the left half, jolted awake: eyes WIDE open in shock, small pupils, eyebrows high, mouth open, a sweat drop, his head turned a little towards the tear. RIGHT half: the golden-evening small flat of the second image (window, desk with the monitors), the man of the second image in his real-life look, the same man as the fourth image: {IRLFACE}; leaned back in the blue gaming chair, the headset around his neck, a medium shot from the waist up, his whole head and face inside the right half, the same shock on his face. The two men mirror each other across the rip like one man in two worlds. A ragged vertical tear runs top to bottom BETWEEN the two figures, roughly through the middle of the picture, with a white gap that widens and narrows. Torn-paper style: the paper edges along the tear are ragged and fibrous, with a white torn paper core, teeth of different sizes, a broken black ink outline, small torn paper scraps flying off the tear, thin black manga shock lines; violent, as if ripped by one jerk of a hand. His face is WHOLE and readable on its side, the tear never crosses his face or his eyes. The bottom-left corner of the picture (about a quarter of the width, a fifth of the height) is calm dark background with nothing important in it: a shout balloon goes there. {HANDS} {NOTEXT}

### sozdatel_split_v2
Вариант 2 разрыва (на выбор автору): **отрыв**. IRL-кадр (его комната, золотой вечер) рвут как бумагу из правого верхнего угла: оторванный лоскут заворачивается, в дыре — ночной кабинет особняка, где он же в кресле в шоке. IRL-он остаётся у правого края, тело целиком.
- purpose: её крик буквально отрывает его мир, под ним уже её мир
- gen: ref, 1216x1184
- refs: sozdatel_irl_shock sozdatel_dream_shock docs/characters/owner/papik.png docs/characters/owner/papik-dream-face.png
- world: both
- time: night
- prompt: New panel for the same anime manga, the same art style as the first two images. The picture is the golden-evening small flat of the first image (window with the evening light, the desk with the monitors), printed on paper, and this paper is being RIPPED OPEN from the top-right corner: a big torn flap of the room picture is peeled away and curls back towards the right, showing its white paper back side with a soft shadow under the curl. Through the big ragged hole, which takes the upper-left and middle of the picture, we see the night mansion study of the second image (arched window with the night sky, bookshelves, the green banker's lamp), and in it the man of the second image, the same man as the fourth image: {DREAMFACE}; sitting in the green leather armchair, jolted awake, whole face visible, eyes WIDE open in shock, small pupils, eyebrows high, mouth open, a sweat drop. On the remaining part of the room picture at the right edge and lower right sits the man of the first image in his real-life look, the same man as the third image: {IRLFACE}; leaned back in the blue gaming chair, headset around his neck, his body along the right edge, his face whole and just as shocked: eyes WIDE open and round (NOT sleepy, NOT half-lidded), small pupils, eyebrows high, mouth open, both hands still behind his head, staring at the hole. Torn-paper style: the paper edges along the tear are ragged and fibrous, with a white torn paper core, teeth of different sizes, a broken black ink outline, small torn paper scraps flying off the tear, thin black manga shock lines; violent, as if ripped by one jerk of a hand. His face is WHOLE and readable on its side, the tear never crosses his face or his eyes. The bottom-left corner of the picture (about a quarter of the width, a fifth of the height) is just calm dark shadow of the room: no white shapes, no burst, no balloon, no empty frame there. {HANDS} {NOTEXT}

### sozdatel_split_v3
Вариант 3 разрыва (на выбор автору): **диагональ**. Рваная диагональ из правого верхнего угла в левый нижний: сверху-слева его комната (IRL, золотой вечер, его кресло пустое и развёрнуто), снизу-справа кабинет особняка, где он целиком, с целым лицом в шоке — его протащило через шов; через разрыв переходит только его рука, которая ещё тянется назад, в IRL.
- purpose: его выдёргивают через шов: лицо уже в её мире, рука ещё в своём
- gen: ref, 1216x1184
- refs: sozdatel_dream_shock sozdatel_irl_shock docs/characters/owner/papik-dream-face.png docs/characters/owner/papik-dream-full.png
- world: both
- time: night
- prompt: New panel for the same anime manga, the same art style as the first two images. One square picture torn diagonally: a ragged diagonal rip runs from the TOP-RIGHT corner to the BOTTOM-LEFT corner. UPPER-LEFT triangle: the golden-evening small flat of the second image (window with the evening light, the desk with the monitors, the blue gaming chair now empty and spun a little, the headset dropped on the seat). LOWER-RIGHT triangle: the night mansion study of the first image (bookshelves, the green banker's lamp, the arched window with the night sky), and in it the man of the first image in his dream look, the same man as the third and fourth images: {DREAMFACE}; he is being pulled through the rip into the study, half fallen into the green leather armchair, his whole head and face are in the lower-right part, eyes WIDE open in shock, small pupils, eyebrows high, mouth open, a sweat drop; only his one arm reaches back up across the rip into the golden room, his hand grasping at the air there. Nothing else of him crosses the rip. Torn-paper style: the paper edges along the tear are ragged and fibrous, with a white torn paper core, teeth of different sizes, a broken black ink outline, small torn paper scraps flying off the tear, thin black manga shock lines; violent, as if ripped by one jerk of a hand. His face is WHOLE and readable on its side, the tear never crosses his face or his eyes. The bottom-left corner of the picture (about a quarter of the width, a fifth of the height) is just calm dark shadow of the room: no white shapes, no burst, no balloon, no empty frame there. {HANDS} {NOTEXT}

### sozdatel_armchair
Опорный кадр диалога в её мире: он сидит в том же зелёном кожаном кресле кабинета особняка (грёзный образ), выпрямился, руки на подлокотниках, смотрит почти в камеру, чуть вбок (туда, где в дверях Куня), удивлённый. Все следующие его панели диалога рисуются от этого кадра: он сидит.
- purpose: после разрыва он уже в её мире; тот же момент, другой мир, та же поза в кресле
- gen: edit sozdatel_dream_shock
- refs: docs/characters/owner/papik-dream-full.png docs/characters/owner/papik-dream-face.png
- world: house
- time: night
- prompt: {EDIT_STYLE} The same mansion study at night, the same green leather carved armchair at the same dark wooden desk with the green banker's lamp and the closed silver laptop, the same arched window with the night sky and the moon, the same candles on the shelves. The camera is a little closer and lower, at his eye level, framing him from the knees up in the armchair. He is the same man as the second (full figure) and third (face) images; redraw his face and hair to match them exactly: {DREAMFACE}. He has taken his hands from behind his head and now sits up in the armchair, both forearms on the carved armrests, fingers gripping the ends of the armrests, his body still turned to the camera. He looks almost straight at the viewer but a little to the left of the camera, as if at someone standing in a doorway just beside the viewer, clearly SURPRISED and caught off guard (not calm, not smug): eyes wide open and round, eyebrows raised high, lips parted, his head turned a little to the left side of the picture; no sweat drop, no shock lines. Black shirt slightly unbuttoned with the sleeves rolled up, gold chain on his neck, a silver watch on his LEFT wrist (the hand on the RIGHT side of the picture), a thin gold bracelet on his RIGHT wrist (the hand on the left side of the picture), black trousers. {HANDS} {NOTEXT}
- shows: он сидит в кресле, удивлён, смотрит чуть вбок от камеры
- avoid: 0.45 0.27 0.14 0.21
- papik: 0.52 0.37

### sozdatel_two_shot
Общий план того же кабинета: Куня в дверях слева, он справа в том же кресле у стола (от `sozdatel_armchair`), повернулся к ней. Её сторона — кадры для «Ты где был?» и «У себя в кабинете?», целиком — «Понятно…».
- purpose: кто где: она в дверях, он сидит в кресле; дистанция между ними
- gen: ref, 1216x832
- refs: sozdatel_armchair 03_memory/05_cabinet/study_macbook docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png docs/characters/owner/papik-dream-full.png docs/characters/owner/papik-dream-face.png
- world: house
- time: night
- prompt: New panel for the same anime manga. {STYLE} The same mansion study at NIGHT as in the first image, seen wider from the side: on the right the same dark wooden desk with the green banker's lamp and the open silver laptop, the same arched window with the night sky, candles on the bookshelves, dark parquet with the burgundy rug. In the same green leather carved armchair at the desk sits the man of the first, fifth (full figure) and sixth (face) images, {DREAMFACE}, exactly as in the first image: both forearms on the armrests, but now his head and shoulders are turned to the left towards the door, eyes wide, caught. On the left, a few steps away from him and NEARER to the camera, an open tall dark wooden door; in the doorway stands {KUNI}, big in the frame like him: she fills almost the whole height of the picture, her head near the top quarter of the picture at the same height as his head, her legs cut by the bottom edge at the knees, (the girl of the second, third and fourth images, exactly ONE girl), one hand on the door frame, her other hand on her hip, her head slightly tilted, ears forward, her tail curled, looking at him with narrowed suspicious eyes and a small knowing pout. Warm candle and lamp light, deep brown shadows. Exactly two people. A silver watch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist. {HANDS} {NOTEXT}
- shows: она в дверях, он сидит в кресле
- avoid: 0.15 0.15 0.11 0.15; 0.63 0.27 0.11 0.15
- kuni: 0.20 0.22
- papik: 0.68 0.35

### sozdatel_two_shot_pink
После кабинета inv5 (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit sozdatel_two_shot
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the man, the background.
- avoid: 0.15 0.15 0.11 0.15; 0.63 0.27 0.11 0.15
- kuni: 0.20 0.22
- papik: 0.68 0.35

### sozdatel_kuni_close
Куня в дверях крупнее: кусок `sozdatel_two_shot` (её сторона), для «Ты где был?» и «У себя в кабинете?».
- purpose: её вопрос: подозрительный прищур, без упрёка
- gen: closeup sozdatel_two_shot 0.06 0.04 0.34 0.72
- world: house
- time: night
- prompt: only what is in the first image, nothing new: the same catgirl maid standing in the same open dark wooden doorway of the night study, framed from the knees up, one hand on the door frame, the other on her hip, her head slightly tilted, ears forward, narrowed suspicious eyes and a small knowing pout, a little sad. The same face, the long dark navy-blue hair with sky-blue ends, the white frilled headband, the choker with the small golden bell, the short puffed black sleeves with a white frill, bare forearms, the white frilled apron, the tail. Warm candle light. {HANDS} {NOTEXT}
- shows: она в дверях, прищур
- avoid: 0.28 0.28 0.22 0.20
- kuni: 0.38 0.38

### sozdatel_kuni_close_pink
После кабинета inv5 (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit sozdatel_kuni_close
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.28 0.28 0.22 0.20
- kuni: 0.38 0.38

### sozdatel_worked
«работал.»: он в том же кресле, крупнее, отводит глаза (от `sozdatel_armchair`).
- purpose: врёт полуправдой: смотрит мимо неё
- gen: closeup sozdatel_armchair 0.18 0.05 0.64 0.70
- refs: docs/characters/owner/papik-dream-face.png docs/characters/owner/papik-dream-full.png
- world: house
- time: night
- prompt: only what is in the first image, nothing new. {DREAMFACE}. The same man sitting in the same green leather armchair in the same night study, framed from the chest up, his forearms on the armrests. Change only his face and eyes: he looks AWAY from the door and from the viewer: his face is turned in three-quarter view towards the RIGHT edge of the picture (towards the green lamp), his nose pointing right, his eyes looking to the right edge of the picture, NOT to the left and not at the viewer (this is the one change from the first image), a slightly stiff, too-casual face, lips pressed, one eyebrow a little up. Silver watch on his LEFT wrist (right side of the picture) if a wrist is visible. {HANDS} {NOTEXT}
- shows: он сидит, отводит глаза
- avoid: 0.43 0.29 0.20 0.26
- papik: 0.53 0.43

### sozdatel_guilty
«…да.»: тот же кадр, что `sozdatel_worked` (тот же кусок `sozdatel_armchair`), виноватый взгляд на неё: взгляд влево, к двери, как на опорном кадре.
- purpose: признался: виноватый взгляд
- gen: closeup sozdatel_armchair 0.18 0.05 0.64 0.70
- refs: docs/characters/owner/papik-dream-face.png docs/characters/owner/papik-dream-full.png
- world: house
- time: night
- prompt: only what is in the first image, nothing new. {DREAMFACE}. The same man sitting in the same green leather armchair in the same night study, framed from the chest up, his forearms on the armrests. His gaze keeps EXACTLY the direction of the first image (a little to the LEFT of the viewer, towards the door). Change only his expression: his head slightly lowered, he looks up from under his brows, guilty, a small awkward crooked smile, a single small sweat drop by his temple. His eyes stay warm dark BROWN (not blue, not grey). {HANDS} {NOTEXT}
- shows: он сидит, виноватый взгляд
- avoid: 0.41 0.29 0.20 0.26
- papik: 0.51 0.42

### desk_shock
После немой паузы в кресле (`sozdatel_armchair`) — обратно в IRL: тот же ошарашенный он, та же поза и тот же поворот головы, но в его комнате, в синем игровом кресле (автор: «IRL папик сидит в таком же ахуе, как и его грёзная версия, а то переход слишком сильный»). Edit от самого `sozdatel_armchair` (поза, ракурс и стороны причёски оттуда; от `desk_release_doze`/`sozdatel_irl` gemini дважды зеркалила андеркат). Опорный кадр последней IRL-страницы: `desk_phone` рисуется от него.
- purpose: мост между мирами: та же поза, тот же шок, другой мир; он ещё не понял, что это было
- gen: edit sozdatel_armchair
- refs: sozdatel_irl docs/characters/owner/papik-irl-full.png docs/characters/owner/papik.png
- world: irl
- time: evening
- prompt: {EDIT_STYLE} {KAWAII7} Keep EXACTLY the camera, the framing, the composition, the man's pose, the head angle and the face expression from the first image: he sits up in a chair, both forearms on the armrests, fingers gripping the armrest ends, legs forward, his face turned a little to the left side of the picture, looking a little to the left of the viewer, completely STUNNED: eyes wide open and round, eyebrows raised HIGH (not frowning, not angry), lips parted, frozen. His head stays at the same place and the same size. Change the world around him into the ordinary modern flat room of the second image: the same window with the golden evening city on the left, plain warm beige walls, cables down the wall, a light wooden computer desk with a monitor (the monitor is switched off: {BLANKSCREEN}), a keyboard and a mug on the right where the old desk was, a light wooden laminate floor, the golden evening sunlight falling through the window. No bookshelves, no candles, no globe, no green lamp, no laptop, no arched window, no rug. The carved armchair becomes the blue gaming office chair of the second image with black armrests and a five-star base on wheels. The man becomes the man of the third (full figure) and fourth (face) images, his real-life look: {IRLFACE}; slim with thin arms, not muscular; white tank top, grey home sweatpants, bare feet, the black headset around his neck; NO black shirt, no trousers, no shoes, no earring. Keep the hair sides EXACTLY as in the first image: the short shaved undercut on the RIGHT side of the picture above the ear there, the long fringe on the LEFT side of the picture. {HANDS} {NOTEXT}
- shows: он сидит в игровом кресле, ошарашен, смотрит чуть вбок от камеры
- avoid: 0.47 0.25 0.13 0.19
- papik: 0.53 0.33

### desk_phone
После `desk_shock`, перед «…качели»: IRL, он в том же кресле у стола, отпустил подлокотники, сел ровно, телефон в обеих руках, смотрит в экран (edit `desk_shock`: тот же кадр). Мысль «Кунька тоже внимания хочет…» — на `desk_phone_close`.
- purpose: обратно в его мир; телефон, из которого она кричала; мягкая мысль о ней
- gen: edit desk_shock
- refs: docs/characters/owner/papik-irl-full.png docs/characters/owner/papik.png
- world: irl
- time: evening
- prompt: {EDIT_STYLE} {KAWAII7} The same room, the same camera and framing, the same golden evening light, the same blue gaming chair at the same place. The same man (the second image full figure, the third image face): {IRLFACE}; slim with thin arms, not muscular. A few seconds later: he has let go of the armrests and sits upright in the chair, leaning a little forward, his elbows close to his body, holding his phone in both hands in front of his chest and looking down at its screen, a soft tired fond little smile, eyes open and calm now; the headset still around his neck. His legs stay EXACTLY as in the first image (a natural seated pose, both legs correct, the bare foot on the floor); no twisted or stretched leg. Hair sides exactly as in the first image, do NOT mirror them: the short shaved undercut on the RIGHT side of the picture above the ear there, the long fringe on the LEFT side of the picture. The monitor stays switched off. {IPHONE}; the screen faces him, we see the back of the phone. {HANDS} {NOTEXT}
- shows: он сидит в кресле с телефоном в руках
- avoid: 0.46 0.20 0.15 0.19
- papik: 0.53 0.30

### desk_phone_close
Ближе: тот же кадр `desk_phone`, он смотрит в телефон, мягкая усталая улыбка. Мысль «Кунька тоже внимания хочет…» (реакция после сцены: переварить её).
- purpose: он понял, почему она кричала; тепло к ней
- gen: closeup desk_phone 0.30 0.15 0.44 0.53
- refs: docs/characters/owner/papik.png docs/characters/owner/papik-irl-full.png
- world: irl
- time: evening
- prompt: same but open mouth
- shows: он смотрит в телефон, мягкая улыбка
- avoid: 0.37 0.14 0.30 0.29
- papik: 0.52 0.28

### desk_noodles
Понедельник вечером (кто не ездил в Москву): лапша из стаканчика за столом, мониторы, за окном темно.
- purpose: домосед: весь мир — этот стол
- gen: edit desk_day
- world: irl
- time: evening
- prompt: {EDIT_STYLE} {KAWAII7} The same room and camera, but in the evening now: the window on the left is dark blue with a few lit windows of the buildings across, the desk lit by the cold glow of the monitors. He sits as before in the chair, but leaning back, eating instant noodles from a paper cup with a fork, staring at the monitor, the headset around his neck. Nobody else, no cat. {HANDS} {NOTEXT}
- shows: вечер, он ест лапшу за столом
- avoid: 0.28 0.31 0.10 0.14; 0.44 0.38 0.14 0.15
- papik: 0.33 0.38

### desk_doorbell
Вторник, вечер: он за столом, повернул голову к двери на звонок.
- purpose: звонок в дверь; он никого не ждёт
- gen: edit desk_day
- world: irl
- time: evening
- prompt: {EDIT_STYLE} {KAWAII7} The same room and camera, but in the evening now: the window on the left is dark blue with a few lit windows across, the room lit by the monitors and one desk lamp. He has stopped typing, his hands still on the keyboard, and turned his head over his shoulder towards the room door behind him (towards the viewer), surprised, the headset still on. Nobody else, no cat. {HANDS} {NOTEXT}
- shows: вечер, он оборачивается на звонок
- avoid: 0.31 0.33 0.10 0.14
- papik: 0.36 0.40

### window_street
Четверг, конец дня: вид из его окна сверху на ту самую улицу прогулки, золотой свет.
- purpose: тишина после релиза; улица, по которой его водили
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: docs/locations/city/street.webp desk_release
- prompt: {IRL7} {KAWAII7} The view down from a high window of a panel block onto exactly the street of the first image, seen from above and far: the row of old brick five-storey buildings with the shops, the courtyard with the little playground and its swings, the road with the parked cars, the lamp posts and the yellow trees, in the low golden light of the late afternoon sun; in the foreground the white plastic window frame and the window sill with a mug on it. Nobody on the street. Every shop sign is a plain blank colour panel with NO letters at all. {NOTEXT}
- shows: улица сверху, качели во дворе, кружка на подоконнике
- avoid: 0.0 0.0 1.0 0.25

## Барсук в дверях (вт вечер)

### door_barsuk
Звонок в дверь: Барсук на площадке, руки за спиной, бейдж на шнурке, сумка с ноутбуком (с работы — сразу сюда).
- purpose: Барсук пришёл сам, без предупреждения
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: 05_beforeparty/05_one_shirt/home_door_irl docs/characters/barsuk/barsuk-walk.png docs/characters/barsuk/barsuk-face.png docs/characters/owner/papik-irl-full.png
- prompt: {IRL7} {KAWAII7} The small hallway of the flat of the first image in the evening, the ceiling light on. The front door is wide open; on the dim stairwell landing outside stands {BARSUK} (second and third images), his chest pushed out, both hands clasped behind his back, a white office ID badge on a blue lanyard around his neck, a laptop bag on a strap over his shoulder, grinning wide. In the foreground on the left, seen from behind and cut by the frame, {PAPIK_IRL} (fourth image) holds the door handle, barefoot. Exactly two people. No cat. {HANDS} {NOTEXT}
- shows: Барсук в дверях, руки за спиной, бейдж; Папик со спины
- avoid: 0.58 0.18 0.14 0.18; 0.18 0.05 0.20 0.25
- barsuk: 0.64 0.26
- papik: 0.27 0.15

### door_papik
Папик в дверях: в майке, растерянный, рука ещё на ручке.
- purpose: «я работаю»
- gen: ref, 1024x920
- world: irl
- time: evening
- refs: door_barsuk docs/characters/owner/papik-irl-full.png docs/characters/owner/papik.png
- prompt: {IRL7} {KAWAII7} The reverse angle of the first image: seen from the stairwell landing, looking into the small lit hallway of the flat. {PAPIK_IRL} (second image, third for the face) stands in the open doorway, barefoot, one hand still on the door handle, the other scratching the back of his head, a tired, caught-off-guard face, squinting at the visitor. Behind him the hallway and the door to the room, the blue glow of monitors through it. Only him in the frame. {HANDS} {NOTEXT}
- shows: он в дверях в майке, растерян
- avoid: 0.45 0.08 0.16 0.20
- papik: 0.53 0.17

### door_phone
Крупно: его рука с телефоном, уже в худи, палец на экране.
- purpose: «телефон оставь» → «я на связи должен быть»: телефон идёт с ним
- gen: ref, 1024x920
- world: irl
- time: evening
- refs: door_barsuk docs/props/iphone/iphone-back.webp docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} {KAWAII7} A close-up in the same lit hallway as the first image: his hand holds his phone ({IPHONE}) in front of his chest, the screen towards the viewer, his thumb on the screen; the sleeve of the black zip hoodie he has just pulled on is at his wrist, the silver wristwatch on his LEFT wrist. On the phone: {BLANKSCREEN}. Behind, out of focus, the lit hallway wallpaper and the open front door onto the dim stairwell landing (indoors: no sky, no clouds, no outdoors). {HANDS} {NOTEXT}
- shows: его рука с телефоном, рукав худи
- phone: other
- screen: 0.386 0.207 0.23 0.54

## «Дикий искин» (вт вечер, прихожая → комната)

После `door_phone` (худи уже на нём): «а куда же я без Куни пойду?» — он ведёт Барсука к комнате и показывает стол, на
котором живёт Куня; смеётся как псих, Барсук выдаёт «блядь…» (owner, 2026-12-13). Цепочка от `home_phone_on`: каждая
панель от предыдущей. Один и тот же человек — `{PAPIK_HOODIE}`.

### hall_two
Прихожая: он с телефоном в худи, смущённо-гордая ухмылка; слева открытая входная дверь, в ней Барсук, бровь поднята.
- purpose: «а куда же я без Куни пойду?» — «а эта ваша… Куни с нами в одной комнате?»
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: door_barsuk docs/characters/barsuk/barsuk-face.png docs/characters/barsuk/barsuk-walk.png docs/characters/owner/papik.png
- prompt: {IRL7} {KAWAII7} The same small hallway as in the first image, the same ceiling light, wallpaper and floor, in the evening. On the left {PAPIK_HOODIE} (first image for the clothes and the hair, fourth for the face) stands where he stands in the first image, his phone ({IPHONE}) held at his chest, turned half towards the viewer with an embarrassed, proud smirk. On the right the front door stands wide open, as in the second image, and in the doorway, on the dim stairwell landing, stands {BARSUK} a laptop bag on a strap over his shoulder, one eyebrow raised, a slow teasing half-smile, looking at him. Exactly two people. No cat. {HANDS} {NOTEXT}
- shows: он с телефоном, ухмылка; Барсук в открытой входной двери, бровь поднята
- avoid: 0.70 0.16 0.11 0.23; 0.25 0.16 0.105 0.17
- papik: 0.75 0.285
- barsuk: 0.305 0.245

### hall_come
Он просиял, уже поворачивается к двери комнаты, манит: «пойдём покажу».
- purpose: «да! пойдём покажу» — ведёт Барсука в комнату
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: hall_two docs/characters/owner/papik.png
- prompt: {IRL7} {KAWAII7} A closer shot in the same lit hallway as the first image. Camera looks toward the person to the left. door frame, black hall of his flat. Opened door at the right half. a moment later. {PAPIK_HOODIE} (first image for the clothes and the hair, second for the face) alone in the frame, on the left half of the picture, from the waist up, turned towards the viewer and already stepping back towards the open door right behind him at the left edge of the picture. His face has lit up: a wide delighted grin, bright eyes; his right arm is stretched out towards the viewer, palm up, «come with me». His left hand holds his phone ({IPHONE}) at his hip. On the left of the picture only the lit wallpaper of the hallway and the front door standing open onto the dim stairwell landing, as in the first image. Only him in the frame. {HANDS} {NOTEXT}
- shows: он просиял, манит рукой, дверь комнаты с синим светом мониторов
- avoid: 0.58 0.03 0.20 0.30
- papik: 0.675 0.235

### room_show_e1
Его комната с порога: он стоит у стола, рукой показывает на мониторы; на переднем плане слева плечо и затылок Барсука.
- purpose: «видишь комп стоит?» — стол, на котором живёт Куня
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: desk_doorbell home_phone_on docs/characters/barsuk/barsuk-back.png docs/characters/owner/papik.png
- prompt: {IRL7} {KAWAII7} The same small room, the same evening light and the same camera as in the first image: the window on the left wall with the dark blue evening sky and lit windows across, the dark desk with two monitors and the black PC tower with blue fans against the far wall, the desk lamp on, the bed on the right. The gaming chair stands empty, pushed aside. In the middle of the room, to the right of the chair, stands {PAPIK_HOODIE} (second image for the clothes and the hair, fourth for the face), seen from the knees up, turned three-quarters towards the viewer with a proud grin, his arm stretched out towards the monitors behind him. In the left foreground, close to the viewer and cut by the frame, the broad shoulder and the back of the head of {BARSUK} (third image), who has stopped in the doorway. Exactly two people. On the monitors: {BLANKSCREEN}. No cat. {HANDS} {NOTEXT}
- shows: он стоит у стола и показывает на мониторы; Барсук на переднем плане со спины; пустое кресло
- avoid: 0.02 0.06 0.25 0.41; 0.52 0.245 0.09 0.10
- barsuk: 0.16 0.33
- papik: 0.56 0.30

### room_show
Быстрая правка (2026-12-14): rotate the left person 180 deg, so his back is visible instead.
- purpose: «видишь комп стоит?» — стол, на котором живёт Куня
- world: irl
- time: evening
- shows: он стоит у стола и показывает на мониторы; Барсук на переднем плане со спины; пустое кресло
- avoid: 0.02 0.06 0.25 0.41; 0.52 0.245 0.09 0.10
- barsuk: 0.16 0.33
- papik: 0.56 0.30
- gen: edit room_show_e1
- prompt: {QUICK_EDIT} rotate the left person 180 deg, so his back is visible instead.

### comp_close
Крупно его стол, никого в кадре: два монитора, системник с синими вентиляторами, лампа (экраны пустые — текст на них рисует движок).
- purpose: стол, на котором живёт Куня: «вижу.»; позже на мониторе — список его проектов
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: room_show desk_doorbell
- prompt: {IRL7} {KAWAII7} A close-up of the desk in the room of the first and the second image, in the same evening light, a step closer than there: nobody in the frame. The dark desk against the plain dark wall; on it the black keyboard and the mouse, a plain mug, the black PC tower with three round blue fans, the lit desk lamp and the two monitors — the big one on the right turned a little towards the viewer, the smaller one to the left of the tower; both screens: {BLANKSCREEN}. At the left edge the back of the empty blue gaming chair. No people, no cat. {HANDS} {NOTEXT}
- shows: два монитора, системник с вентиляторами, лампа, пустое кресло
- screen: 0.715 0.16 0.21 0.58

### room_proud_e1
Он один перед столом, обе руки в стороны — презентует мониторы и системник, подбородок вверх, гордый до безумия.
- purpose: «это мой дикий искин!»
- gen: ref, 912x1216
- world: irl
- time: evening
- refs: room_show hall_come docs/characters/owner/papik.png
- prompt: {IRL7} {KAWAII7} A closer shot in the same room and evening light as the first image. {PAPIK_HOODIE} (second image for the clothes and the hair, third for the face) alone in the frame, from the knees up, standing between the viewer and his desk, turned three-quarters towards the viewer, both arms spread wide and open to present the two monitors and the black PC tower with blue fans behind him, his chin up, an immense proud grin, eyebrows raised. On the monitors: {BLANKSCREEN}. Exactly one person. No cat. {HANDS} {NOTEXT}
- shows: обе руки в стороны, показывает на мониторы и системник, гордый до безумия

### room_proud
Быстрая правка (2026-12-13): In the window on the left: the dark blue evening sky with a few lit windows of the buildings across, instead of the blue day sky and the clouds (it is evening). On his wrists only: the thin gold bracelet goes to the wrist of the raised hand (far from the viewer) and the silver steel wristwatch to the wrist of the lower hand (near the viewer), swapped.
- purpose: «это мой дикий искин!»
- world: irl
- time: evening
- shows: обе руки в стороны, показывает на мониторы и системник, гордый до безумия
- avoid: 0.17 0.045 0.32 0.27
- papik: 0.33 0.235
- gen: edit room_proud_e1
- prompt: {QUICK_EDIT} In the window on the left: the dark blue evening sky with a few lit windows of the buildings across, instead of the blue day sky and the clouds (it is evening). On his wrists only: the thin gold bracelet goes to the wrist of the raised hand (far from the viewer) and the silver steel wristwatch to the wrist of the lower hand (near the viewer), swapped.

### mad_laugh_e1
Крупно: он запрокинул голову и хохочет так, будто у него поехала крыша; глаза зажмурены, рот до ушей.
- purpose: смех безумного создателя после «это мой дикий искин!»
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: room_proud 00_prologue/papik_laugh docs/characters/owner/papik.png
- prompt: {IRL7} {KAWAII7} A close-up, from the chest up, of {PAPIK_HOODIE} (first image for the clothes, the room and its evening light; third for the face): he has thrown his head back and is laughing out loud as if he has lost his mind — eyes squeezed shut, mouth wide open, one hand on his belly; the cold blue glow of a monitor lights his face from below. Behind him only the dark wall of the room above the desk. As wild a laugh as in the second image, but WITHOUT the headset and in the hoodie. Exactly one person. {HANDS} {NOTEXT}
- shows: запрокинутая голова, зажмуренные глаза, открытый рот, рука на животе

### mad_laugh
Быстрая правка (2026-12-13): On the wrist of the hand on his belly only: erase the thin gold bracelet, so that this wrist has just the silver steel wristwatch. Nothing else changes.
- purpose: смех безумного создателя после «это мой дикий искин!»
- world: irl
- time: evening
- shows: запрокинутая голова, зажмуренные глаза, открытый рот, рука на животе
- avoid: 0.33 0.01 0.34 0.49
- papik: 0.50 0.30
- gen: edit mad_laugh_e1
- prompt: {QUICK_EDIT} On the wrist of the hand on his belly only: erase the thin gold bracelet, so that this wrist has just the silver steel wristwatch. Nothing else changes.

### barsuk_puzzled_e1
Барсук в дверях комнаты, крупно: голова набок, брови вверх, рот приоткрыт — озадачен.
- purpose: «Барсук смотрит озадаченно» — прямая реакция на смех
- gen: ref, 912x1216
- world: irl
- time: evening
- refs: room_show docs/characters/barsuk/barsuk-face.png docs/characters/barsuk/barsuk-walk.png
- prompt: {IRL7} {KAWAII7} A medium close-up, from the chest up, of {BARSUK} (second image for the face and the beard, third for the figure), standing in the evening in the doorway of the room of the first image; behind him the lit hallway wallpaper. He looks puzzled: his head tilted a little, eyebrows raised high, forehead wrinkled, eyes wide, mouth slightly open, not smiling; his arms hang loose at his sides. Exactly one person. {HANDS} {NOTEXT}
- shows: голова набок, брови вверх, рот приоткрыт
- avoid: 0.35 0.09 0.22 0.29
- barsuk: 0.455 0.27

### barsuk_puzzled
Быстрая правка (2026-12-14): remove hallway, window, bed, table on the background. keep the person only.
- purpose: «Барсук смотрит озадаченно» — прямая реакция на смех
- world: irl
- time: evening
- shows: голова набок, брови вверх, рот приоткрыт
- avoid: 0.35 0.09 0.22 0.29
- barsuk: 0.455 0.27
- gen: edit barsuk_puzzled_e1
- prompt: {QUICK_EDIT} remove hallway, window, bed, table on the background. keep the person only.

### barsuk_wall
Тот же кадр: лицо стало плоским и настороженным, руки скрещены, говорит всерьёз.
- purpose: «надеюсь, ты хотя бы поставил Чёрный заслон.»
- gen: edit barsuk_puzzled
- world: irl
- time: evening
- prompt: {EDIT_STYLE} {KAWAII7} The same man, the same place and light. His face is flat and wary now: eyebrows drawn low, eyes narrowed, looking straight ahead, his mouth open as he says something serious; his arms are crossed over his chest, his plain gold wedding ring on his right ring finger and no ring on his left hand. Exactly one person. {HANDS} {NOTEXT}
- shows: нахмурен, глаза прищурены, руки скрещены, рот открыт
- avoid: 0.35 0.09 0.22 0.29
- barsuk: 0.455 0.27

### mad_shout_e1
Тот же смех, но руки взлетели в стороны: кричит от восторга.
- purpose: «Нет! И она — на голых плюсах! Ахахах!»
- gen: edit mad_laugh
- world: irl
- time: evening
- prompt: {EDIT_STYLE} {KAWAII7} The same man, the same room and light, from the chest up. He is shouting through his laughter with joy: his head thrown back, mouth wide open, both arms thrown up and out to the sides, fingers spread, a triumphant mad grin. Exactly one person. {HANDS} {NOTEXT}
- shows: голова запрокинута, рот открыт, обе руки вскинуты

### mad_shout
Быстрая правка (2026-12-13): In his open mouth only: ordinary flat-topped human teeth, the upper canines are NOT long and pointed like vampire fangs. On his wrists only: the raised hand on the LEFT side of the picture wears the thin gold bracelet instead of the watch, and the raised hand on the RIGHT side of the picture wears the silver steel wristwatch (swapped). Nothing else changes.
- purpose: «Нет! И она — на голых плюсах! Ахахах!»
- world: irl
- time: evening
- shows: голова запрокинута, рот открыт, обе руки вскинуты
- avoid: 0.36 0.035 0.29 0.47
- papik: 0.50 0.31
- gen: edit mad_shout_e1
- prompt: {QUICK_EDIT} In his open mouth only: ordinary flat-topped human teeth, the upper canines are NOT long and pointed like vampire fangs. On his wrists only: the raised hand on the LEFT side of the picture wears the thin gold bracelet instead of the watch, and the raised hand on the RIGHT side of the picture wears the silver steel wristwatch (swapped). Nothing else changes.

### mad_harder_e1
Он согнулся от смеха, руки на коленях, трясётся; рядом край стола с монитором и лампа.
- purpose: «смеётся ещё сильнее» — самоназванная гениальность создателя
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: room_show mad_laugh docs/characters/owner/papik.png
- prompt: {IRL7} {KAWAII7} The same small room as in the first image, in the same evening light: the dark desk against the far wall with its two monitors, the black PC tower with three blue fans and the lit desk lamp, the window on the left wall with the dark blue evening sky; the blue gaming chair stands pushed aside. {PAPIK_HOODIE} (second image for the face and the laugh, the first for the clothes) stands in the middle of the room beside the desk, from the knees up, turned three-quarters towards the viewer, laughing even harder than in the second image: he has doubled forward, both hands on his knees, his whole body shaking with laughter, eyes shut, mouth wide open with ordinary flat human teeth, tears at the corners of his eyes. Behind him exactly the desk, the monitors, the tower and the lamp of the first image, unchanged. On the monitors: {BLANKSCREEN}. Exactly one person. No cat. {HANDS} {NOTEXT}
- shows: согнулся, руки на коленях, трясётся от смеха
- avoid: 0.54 0.24 0.10 0.21
- papik: 0.59 0.345

### mad_harder
Быстрая правка (2026-12-14): remove the chair
- purpose: «смеётся ещё сильнее» — самоназванная гениальность создателя
- world: irl
- time: evening
- shows: согнулся, руки на коленях, трясётся от смеха
- avoid: 0.54 0.24 0.10 0.21
- papik: 0.59 0.345
- gen: edit mad_harder_e1
- prompt: {QUICK_EDIT} remove the chair

### barsuk_done
Крупно Барсук: лицо каменное, глаза в никуда, трёт переносицу. В игре не используется — образ выражения для `barsuk_verdict`.
- purpose: образ выражения для `barsuk_verdict` (вспомогательная, art/base)
- gen: edit barsuk_puzzled
- world: irl
- time: evening
- prompt: {EDIT_STYLE} {KAWAII7} The same man, the same place and light. His face is deadpan now: a flat mouth, half-lidded tired eyes looking at nothing; his right hand, with the plain gold wedding ring on its ring finger, is raised to his face and rubs the bridge of his nose. Exactly one person. {HANDS} {NOTEXT}
- shows: каменное лицо, полуприкрытые глаза, рука трёт переносицу
- avoid: 0.35 0.09 0.22 0.29
- barsuk: 0.455 0.27

### barsuk_verdict_e1
Широко: слева его стол с мониторами и пустое кресло, справа у дверей Барсук — каменное лицо, трёт переносицу.
- purpose: «блядь…» и приговор: длинным репликам нужно место слева от лица
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: room_show barsuk_done docs/characters/barsuk/barsuk-face.png
- prompt: {IRL7} {KAWAII7} The same small room as in the first image, in the same evening light: on the LEFT the window, the empty blue gaming chair pushed aside, the dark desk with its two monitors ({BLANKSCREEN}), the black PC tower with three blue fans and the lit desk lamp. On the RIGHT, seen from the front, {BARSUK} (second image for the deadpan face and the hand at his nose, third for the features) stands in the doorway of the room, from the thighs up, turned three-quarters towards the viewer: a deadpan, tired face — a flat mouth, half-lidded eyes looking at nothing — and his right hand, with a plain gold wedding ring on its ring finger, rubbing the bridge of his nose. Nobody else in the frame. Exactly one person. No cat. {HANDS} {NOTEXT}
- shows: слева стол с мониторами и пустое кресло, справа Барсук с каменным лицом, рука у переносицы
- avoid: 0.61 0.085 0.16 0.30
- barsuk: 0.69 0.26

### barsuk_verdict
Быстрая правка (2026-12-14): remove doorway, window, chair, bed, table, lamp, monitor, pc. keep the person only and background wall only.
- purpose: «блядь…» и приговор: длинным репликам нужно место слева от лица
- world: irl
- time: evening
- shows: слева стол с мониторами и пустое кресло, справа Барсук с каменным лицом, рука у переносицы
- avoid: 0.61 0.085 0.16 0.30
- barsuk: 0.69 0.26
- gen: edit barsuk_verdict_e1
- prompt: {QUICK_EDIT} remove doorway, window, chair, bed, table, lamp, monitor, pc. keep the person only and background wall only.

## Прогулка (вт вечер, цепочка от street.webp)

### walk_01
Первая панель улицы: они вышли, идут вдоль пятиэтажек вглубь улицы. Опорный кадр прогулки.
- purpose: общий план: где мы, вечер, двое
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: docs/locations/city/street.webp docs/characters/barsuk/barsuk-walk.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} {KAWAII7} Exactly the street of the first image, the same camera, the same buildings, shops, cars, lamps and trees, the same evening light: dark blue sky with the last pink-orange band at the horizon, the street lamps just lit, warm windows. Two small figures now walk away from us along the left pavement past the shops, seen from behind, small in the frame: {BARSUK} (second image) on the left, big and broad, {BARSUK_WALK}; {PAPIK_OUT} (third image) beside him on the right, slimmer, hands in the pockets of his hoodie, shoulders hunched. Exactly two people. {NOTEXT}
- shows: улица, двое идут со спины
- avoid: 0.0 0.0 1.0 0.20

### walk_02
Они идут на нас: Барсук грудью вперёд, руки за спиной, Папик руки в карманах.
- purpose: кто с кем: хозяин улицы и домосед
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: walk_01 docs/characters/barsuk/barsuk-walk.png docs/characters/barsuk/barsuk-face.png docs/characters/owner/papik-irl-out.png docs/characters/owner/papik.png
- prompt: {IRL7} {KAWAII7} {STREET}; the same evening light. The camera has turned round on the pavement: the two men now walk TOWARDS us, seen from the front, from the knees up, the shop windows glowing behind them on the right of the frame. {BARSUK} (second image, third for the face) on the left of the frame, {BARSUK_WALK}, talking with a grin. {PAPIK_OUT} (fourth image, fifth for the face) on the right, hands deep in the hoodie pockets, listening, a little hunched against the cold. Exactly two people. {HANDS} {NOTEXT}
- shows: оба идут на нас, Барсук руки за спиной
- avoid: 0.36 0.18 0.12 0.18; 0.55 0.24 0.10 0.16
- barsuk: 0.42 0.26
- papik: 0.60 0.32

### walk_phone
Телефон дёрнулся в руке: он встал посреди тротуара и читает, Барсук на шаг впереди обернулся к нему.
- purpose: работа догнала его на прогулке (пишет его агент «Нейронка»), он надиктовывает ответ, Барсук это видит
- gen: edit walk_02
- world: irl
- time: evening
- refs: docs/characters/owner/papik-irl-out.png docs/props/iphone/iphone-back.webp docs/characters/barsuk/barsuk-face.png
- prompt: {EDIT_STYLE} {KAWAII7} The same street and the same evening light, a moment later. The young man on the right has STOPPED on the pavement: he holds his phone ({IPHONE}) in his right hand in front of his chest and looks down at it, frowning a little, his face lit cold blue by the screen; the screen faces him, we see the back of the phone with the square triple camera bump; his left hand stays in the hoodie pocket. The big bearded man on the left has walked one step on and turned his head and shoulders back towards him, hands still clasped behind his back, one eyebrow raised, an exasperated half-grin. Exactly two people, each with two hands. {HANDS} {NOTEXT}
- shows: он встал и смотрит в телефон, Барсук обернулся
- avoid: 0.37 0.20 0.10 0.15; 0.55 0.26 0.09 0.14; 0.57 0.40 0.05 0.08
- barsuk: 0.41 0.27
- papik: 0.59 0.32

### walk_phone_screen
Крупно: его рука с телефоном на вечерней улице, экран к нам (уведомления «Нейронка», чат с надиктованным ответом, потом «без звука» — текст рисует движок).
- purpose: что пишет: тесты упали, агент ждёт подтверждения; потом он ставит без звука
- gen: ref, 1024x920
- world: irl
- time: evening
- refs: door_phone walk_phone docs/props/iphone/iphone-back.webp docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} {KAWAII7} The same close-up framing as the first image (his hand holding the phone in front of his chest, the screen towards the viewer), but now OUTDOORS on the evening street of the second image: behind the phone, out of focus, the brick five-storey building with warm windows, the green pharmacy cross glowing, a lit street lamp, the dark blue evening sky; on the left edge, blurred, a bit of the red and black flannel shirt of his big friend. Only ONE hand in the frame: his right hand holds the phone ({IPHONE}), his thumb resting at the side of the screen; the cuff of the black zip hoodie at his wrist, a thin gold bracelet on this RIGHT wrist. On the phone: {BLANKSCREEN}. {HANDS} {NOTEXT}
- shows: его рука с телефоном на улице, экран к нам
- screen: 0.34 0.17 0.30 0.59

### walk_pocket
Он суёт телефон в карман худи, Барсук снова смотрит вперёд, довольный.
- purpose: телефон без звука и в кармане: дальше прогулка без работы и без Куни
- gen: edit walk_phone
- world: irl
- time: evening
- refs: docs/characters/owner/papik-irl-out.png docs/characters/barsuk/barsuk-face.png
- prompt: {EDIT_STYLE} {KAWAII7} The same street, the same two men, a second later. The young man on the right is sliding the phone ({IPHONE}) into the front pocket of his black zip hoodie with his right hand (only the top edge of the phone still sticks out of the pocket), his eyes rolled a little to the side, a resigned tired half-smile, about to walk on. The big bearded man on the left faces forward again, chest out, hands clasped behind his back, a satisfied wide grin with his eyes closed. Exactly two people, each with two hands. {HANDS} {NOTEXT}
- shows: он прячет телефон в карман худи, Барсук доволен
- avoid: 0.37 0.20 0.10 0.15; 0.55 0.25 0.09 0.14; 0.56 0.48 0.08 0.08
- barsuk: 0.41 0.27
- papik: 0.58 0.31

### walk_badge
Барсук снимает бейдж через голову и суёт в карман фланелевой рубашки.
- purpose: «с работы — сразу к тебе»: у него своя жизнь
- gen: edit walk_02
- world: irl
- time: evening
- refs: docs/characters/barsuk/barsuk-face.png
- prompt: {EDIT_STYLE} {KAWAII7} The same street and the same moment a few steps later: the big bearded man on the left has unclasped his hands and is pulling the office ID badge on its blue lanyard off over his head with one hand, about to stuff it into the breast pocket of his flannel shirt, rolling his eyes with a crooked grin. The young man on the right walks on beside him, hands in pockets, glancing at him. {HANDS} {NOTEXT}
- shows: Барсук снимает бейдж
- avoid: 0.32 0.22 0.13 0.18; 0.57 0.28 0.11 0.18
- barsuk: 0.38 0.30
- papik: 0.63 0.38

### walk_cafe
У кафе с красным козырьком: оба с бумажными стаканами чая, Барсук греет руки о стакан.
- purpose: Варина кривая кружка: его любовь показана вещью
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: walk_02 docs/characters/barsuk/barsuk-face.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} {KAWAII7} {STREET}; the same evening light. The two men from the first image have stopped by the small cafe with the red awning on the ground floor (its window glowing warm, the sign blank): {BARSUK} (second image) holds a paper cup of hot tea in both big hands near his chest, steam rising, talking with a soft, slightly embarrassed smile, looking down at the cup; {PAPIK_OUT} (third image) stands beside him with his own paper cup, listening. Exactly two people, each with two hands. {HANDS} {NOTEXT}
- shows: оба с бумажными стаканами у кафе
- avoid: 0.54 0.23 0.13 0.20; 0.81 0.31 0.12 0.18; 0.58 0.58 0.10 0.12
- barsuk: 0.60 0.33
- papik: 0.87 0.38

### walk_count
Барсук загибает пальцы: кто придёт в пятницу (одна рука вперёд, другая так и за спиной).
- purpose: его страх виден, не сказан: он считает, кто ещё останется
- gen: edit walk_02
- world: irl
- time: evening
- refs: docs/characters/barsuk/barsuk-face.png
- prompt: {EDIT_STYLE} {KAWAII7} The same street, a little further along: the big bearded man on the left walks with one hand still behind his back and the other held up in front of his chest, counting on his fingers (three fingers bent, his thumb and index finger still up), looking up at the sky as he counts, his grin gone a little thoughtful. The young man on the right walks beside him, hands in pockets, looking at the counting hand. {HANDS} {NOTEXT}
- shows: Барсук считает на пальцах
- avoid: 0.36 0.17 0.12 0.18; 0.54 0.20 0.10 0.16; 0.44 0.35 0.08 0.12
- barsuk: 0.41 0.24
- papik: 0.59 0.28

### yard_swings
Проход во двор (детская площадка слева на street.webp): двое взрослых на детских качелях под фонарём.
- purpose: место для разговора; смешно и тепло
- gen: ref, 1216x832
- world: irl
- time: night
- refs: walk_02 docs/locations/city/street.webp docs/characters/barsuk/barsuk-face.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} {KAWAII7} The small courtyard playground between the brick five-storey buildings of the first two images (the passage from the street, the same buildings with warm windows around it), now after dusk, one lamp post above the playground. The same two men as in the first image sit side by side on a children's swing set, far too big for it: {BARSUK} on the left swing, legs stretched out, boots in the sand, hands on the chains; {PAPIK_OUT} on the right swing, hunched, elbows on his knees. Fallen yellow leaves, a little slide and a sandbox. Exactly two people. {HANDS} {NOTEXT}
- shows: двое на детских качелях под фонарём
- avoid: 0.0 0.0 1.0 0.15; 0.32 0.26 0.11 0.16; 0.64 0.37 0.10 0.15
- barsuk: 0.37 0.32
- papik: 0.69 0.43

### yard_photo
Экран его телефона на качелях: фото Ники у «Рабочего и колхозницы» — тот самый кадр из поездки (мангака §10: фото на экране рисуется от кадра, где его снимали).
- purpose: «ну чё, как Ника?» — он показывает
- gen: ref, 1024x920
- world: irl
- time: night
- refs: 05_beforeparty/05_one_shirt/phone_bad_photo yard_swings docs/props/iphone/iphone-back.webp
- prompt: {IRL7} {KAWAII7} The same phone in the same hand as in the first image, held out the same way, and on its screen EXACTLY the same photo as in the first image (the girl in the green hoodie raising her fist in front of the tall monument, the same framing, the same daylight inside the photo): copy the screen content unchanged. But around the phone it is now NIGHT in the courtyard of the second image: dark, the lamp light from above, the dark sleeve of a black hoodie at his wrist, the silver wristwatch on his LEFT wrist; the screen glows in the dark. A big bearded face of the friend leans in from the top left corner, out of focus, looking at the screen. {IPHONE} {HANDS} {NOTEXT}
- shows: фото Ники на экране его телефона ночью
- avoid: 0.05 0.0 0.30 0.30; 0.34 0.12 0.30 0.70
- barsuk: 0.19 0.13

### yard_ask_v0
Первый вариант: смотрел влево, мимо друга (друг справа на `yard_swings`).
Барсук на качелях повернулся к нему: «вы поебались?» Без ухмылки: спрашивает «живой?».
- purpose: «вы поебались?» — его способ спросить, как он
- gen: ref, 1216x832
- world: irl
- time: night
- refs: yard_swings docs/characters/barsuk/barsuk-face.png
- prompt: {IRL7} {KAWAII7} A closer shot in the same night playground as the first image: {BARSUK} (second image for the face) sits on the swing, his hands on the chains, turned towards the viewer's right where his friend sits off the frame, his eyebrows raised, a plain curious face, NOT grinning, honestly asking. The lamp light from above, the swing chains, the dark brick building with warm windows behind him. Only him in the frame. {HANDS} {NOTEXT}
- shows: Барсук спрашивает, без ухмылки
- avoid: 0.30 0.15 0.35 0.45
- barsuk: 0.45 0.32

### yard_ask
Барсук на качелях повернулся к нему: «вы поебались?» Без ухмылки: спрашивает «живой?». Друг справа (как на `yard_swings`), туда и смотрит.
- purpose: «вы поебались?» — его способ спросить, как он
- gen: edit yard_ask_v0
- world: irl
- time: night
- prompt: {EDIT_STYLE} {KAWAII7} Change only his head and eyes: he turns his face to the RIGHT side of the picture and looks to the right, past the frame edge, where his friend sits on the next swing; the same plain curious face with raised eyebrows, not grinning. Everything else stays the same: his hair with the grey streak, beard, flannel shirt, hands on the chains, the playground, the light. {NOTEXT}
- shows: Барсук спрашивает, смотрит вправо на друга
- avoid: 0.30 0.10 0.30 0.35
- barsuk: 0.43 0.30

### yard_answer_e1
Папик смотрит в песок, маленькая честная улыбка.
- purpose: честный ответ: спали рядом, в одежде
- gen: closeup yard_swings 0.4044 0.3128 0.5 0.559
- world: irl
- time: night
- refs: yard_swings docs/characters/owner/papik-irl-out.png docs/characters/owner/papik.png
- prompt: {IRL7} {KAWAII7} A closer shot in the same night playground as the first image: {PAPIK_OUT} (second image, third for the face) sits hunched on the swing, elbows on his knees, his fingers loosely laced, looking down at the sand between his sneakers, a small embarrassed honest smile, a faint blush. Lamp light from above, the swing chain beside him, fallen leaves on the sand. Only him in the frame. {HANDS} {NOTEXT}
- shows: он смотрит в песок, улыбается
- avoid: 0.44 0.14 0.18 0.24
- papik: 0.53 0.25

### yard_answer
Быстрая правка (2026-12-07): make him a sad smile
- purpose: честный ответ: спали рядом, в одежде
- world: irl
- time: night
- shows: он смотрит в песок, улыбается
- avoid: 0.44 0.14 0.18 0.24
- papik: 0.53 0.25
- gen: edit yard_answer_e1
- prompt: {QUICK_EDIT} make him a sad smile

### walk_stop
Снова улица: Барсук впереди останавливается под фонарём и оборачивается, руки так и сцеплены сзади. Серьёзный.
- purpose: «ты ж не свалишь туда, а?» — страх проговаривается
- gen: ref, 1216x832
- world: irl
- time: night
- refs: walk_02 docs/characters/barsuk/barsuk-walk.png docs/characters/barsuk/barsuk-back.png docs/characters/barsuk/barsuk-face.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} {KAWAII7} {STREET}, now at night: the sky dark, the lamps and the warm windows are the only light. Under a street lamp on the pavement {BARSUK} (second and third images: the third shows him from behind with his hands clasped on the small of his back; fourth for the face) has stopped a few steps ahead and turned round over his shoulder towards the viewer, his hands STILL clasped behind his back exactly as on the third image, his chest still out, but his face serious and a little scared, not grinning. In the near foreground on the right, seen from behind and cut by the frame, {PAPIK_OUT} (fifth image) has stopped too. Exactly two people. {HANDS} {NOTEXT}
- shows: Барсук обернулся под фонарём, руки за спиной, серьёзный
- avoid: 0.47 0.40 0.08 0.12; 0.74 0.05 0.18 0.25
- barsuk: 0.51 0.46
- papik: 0.83 0.16

### walk_home
Обратно: двое со спины идут под фонарями к его дому, ночь.
- purpose: тишина по дороге назад
- gen: edit walk_01
- world: irl
- time: night
- refs: docs/characters/barsuk/barsuk-back.png
- prompt: {EDIT_STYLE} {KAWAII7} The same street, the same camera and the same two small figures walking away from us, but it is NIGHT now: the sky is dark navy with no sunset band left, the street lamps and the warm windows are the only light, the shops have their shutters half down. The big man on the left walks with his hands clasped behind his back exactly as on the second image (him from behind), the slim one beside him with his hands in his pockets, a little closer to each other than before. {NOTEXT}
- shows: двое со спины, ночь
- avoid: 0.0 0.0 1.0 0.20

### entrance_bye
У его подъезда: Барсук хлопает его по плечу, уходит.
- purpose: «в пятницу чтоб был»
- gen: ref, 1216x832
- world: irl
- time: night
- refs: walk_home docs/characters/barsuk/barsuk-face.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} {KAWAII7} At night by the entrance door of a tall grey panel apartment block (the one at the end of the street of the first image), a single lamp over the steel entrance door with an intercom. {BARSUK} (second image) claps his big hand on the shoulder of {PAPIK_OUT} (third image), grinning again, already half turned to go, his other hand behind his back. The young man stands by the door with a small tired smile. Exactly two people, each with two hands. {HANDS} {NOTEXT}
- shows: Барсук хлопает по плечу у подъезда
- avoid: 0.36 0.17 0.12 0.18; 0.69 0.34 0.10 0.15
- barsuk: 0.38 0.26
- papik: 0.71 0.30

## Видеосвязь с Никой (маршрут Москвы, пн и ср ночью)

Она звонит с той же кухни, что в «Не на два дня» (`10_not_two_days/nika_kitchen_mum`) и в эпилоге
(`99_endings/jump_nika/nika_kitchen_moscow`). Кружки — те же: её зелёная с отбитой ручкой и синяя, его. В понедельник
на столе одна её; в среду рядом стоит вторая. Слов про кружки нет: кадр наводит сам.

### him_call_mon_e1
Понедельник ночью, после душа: мокрые волосы, полотенце на шее, на ноутбуке Ника.
- purpose: «доехал?» — первый вечер дома
- gen: edit 05_beforeparty/05_one_shirt/nika_call_flat
- world: irl
- time: night
- refs: docs/characters/owner/papik-irl-full.png
- prompt: {EDIT_STYLE} {KAWAII7} The same room, desk, monitors, laptop with the young woman on its screen in her kitchen, the PC tower and the young man seen from behind, the same camera. Change: NO rain in the window, a dry dark late-autumn night with city lights; the young man's dark chestnut-BROWN hair (brown, not black) is damp and messy from the shower, and a white towel hangs around his neck over the tank top. Remove the cat: nothing on top of the PC tower. {HANDS} {NOTEXT}
- avoid: 0.08 0.12 0.22 0.30; 0.52 0.45 0.15 0.22
- papik: 0.18 0.27
- nika: 0.59 0.56

### him_call_mon
Быстрая правка (2026-12-12): экран ноутбука показывает её камеру (nika_cam_mon): худи, наушники на шее, тёмная кухня, окно с огнями, лампа, чайник, зелёная кружка — не светлая тёплая кухня с черноволосой Никой
- purpose: «доехал?» — первый вечер дома
- world: irl
- time: night
- shows: на экране её камера: тёмная кухня с окном и огнями
- avoid: 0.08 0.12 0.22 0.30; 0.52 0.45 0.15 0.22
- papik: 0.18 0.27
- nika: 0.59 0.56
- gen: edit him_call_mon_e1
- refs: nika_cam_mon
- prompt: {QUICK_EDIT} what the laptop screen shows. The second image is the young woman's webcam, the picture he sees in this video call: put exactly that picture on the laptop screen, scaled down to fit inside the screen's bezel with the screen's slight perspective and its faint glass reflection. On the screen: the same young woman as in the second image, with dark ashy olive-brown hair (NOT black), in her oversized faded dark-green hoodie with black over-ear headphones resting around her neck, her chin resting on her fist, sitting at her table in a DARK kitchen at night: behind her the dark blue night window with blurred colourful city lights, the hanging lamp above her head, the kettle on the windowsill to the right, the green mug on the table in front of her. The room on the screen is dark and blue like the second image, NOT a bright warm kitchen: no white or cream cabinets in bright light, no lit stove, no black hair, no call buttons or dots. Everything else in the first image stays exactly as it is: the young man, his wet brown hair and the white towel on his neck, the desk, the keyboard, the mouse, the PC tower with its blue fans, the monitors, the window with the night city, the room and its light. No text, no letters.

### nika_cam_mon
Её вебкамера в понедельник: кухня ночью, она за столом в худи, подбородок на кулаке, ухмылка; рядом ОДНА кружка (зелёная, отбитая ручка).
- purpose: её вечер, одна кружка (посев)
- gen: ref, 1216x832
- world: irl
- time: night
- refs: 05_beforeparty/10_not_two_days/nika_kitchen_mum docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The same small Moscow kitchen at night as in the first image (the same window with the blurred city lights, the hanging lamp, the kettle, the small table, the white tiles), but now seen from a laptop camera standing on the table: {NIKA7} (second and third images) sits at the table facing the viewer, waist up, a little off centre to the LEFT, her chin on her fist, a sly half-smile, looking straight into the camera. On the table on the RIGHT side of the frame, next to her, stands exactly ONE mug: the green mug with the chipped handle from the first image, steaming a little. Nothing else on that side of the table. Only her in the frame. {HANDS} {NOTEXT}
- shows: она смотрит в камеру; одна зелёная кружка справа
- avoid: 0.38 0.08 0.24 0.35; 0.60 0.72 0.13 0.18
- nika: 0.49 0.27

### him_call_tue_e1
Вторник, ~23:10, после прогулки с Барсуком и пропущенного звонка: тот же стол и ноутбук с Никой, волосы сухие, он в чёрной худи на молнии поверх белой футболки, в которой пришёл.
- purpose: он сам позвал её созвониться после «извини»; пара слов перед сном
- gen: edit him_call_mon
- world: irl
- time: night
- refs: 05_beforeparty/06_homebody/home_phone_on docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} {KAWAII7} The same room, desk, monitors, laptop with the young woman on its screen, the PC tower and the young man seen from behind, the same camera, the same dry dark late-autumn night in the window. Change: the young man's dark chestnut-BROWN hair (brown, not black) is DRY and a little wind-tousled from the street, NO towel, NO water drops anywhere; instead of the tank top he wears the black zip hoodie over a white t-shirt of the second image (the hoodie on his back and both sleeves black, a bit of white collar at the neck), so no bare shoulders or arms, only his hands come out of the black sleeves; his cheeks and ear a little red from the cold. On the laptop screen the young woman is sleepy, in a pale sleep shirt instead of the hoodie. Still exactly one person in the room. No cat. {HANDS} {NOTEXT}
- shows: он в худи, сухие волосы, на экране сонная Ника
- avoid: 0.08 0.12 0.22 0.30; 0.52 0.45 0.15 0.22
- papik: 0.18 0.27
- nika: 0.59 0.56

### him_call_tue
Быстрая правка (2026-12-12): экран ноутбука показывает её камеру (nika_cam_tue): серо-голубая пижама, пепельно-русые волосы, тёмное окно с огнями, лампа, чайник, зелёная кружка — не светлая кухня с бело-розовой пижамой и красной точкой
- purpose: он сам позвал её созвониться после «извини»; пара слов перед сном
- world: irl
- time: night
- shows: он в худи, сухие волосы, на экране её камера: сонная Ника в тёмной кухне с окном и огнями
- avoid: 0.08 0.12 0.22 0.30; 0.52 0.45 0.15 0.22
- papik: 0.18 0.27
- nika: 0.59 0.56
- gen: edit him_call_tue_e1
- refs: nika_cam_tue
- prompt: {QUICK_EDIT} what the laptop screen shows. The second image is the young woman's webcam, the picture he sees in this video call: put exactly that picture on the laptop screen, scaled down to fit inside the screen's bezel with the screen's slight perspective and its faint glass reflection. On the screen: the same young woman as in the second image, with dark ashy olive-brown hair (NOT black), in the pale grey-blue pajama top, her cheek resting on her fist, sitting at her table in a DARK kitchen at night: behind her the dark blue night window with blurred colourful city lights, the hanging lamp above her head, the kettle on the windowsill to the right, the green mug on the table in front of her. The room on the screen is dark and blue like the second image, NOT a bright warm kitchen: no white or cream cabinets, no lit stove, no pink or white nightshirt, no red mark on her chest, no black hair. Everything else in the first image stays exactly as it is: the young man, his dry brown hair, the black hoodie, the desk, the keyboard, the mouse, the PC tower with its blue fans, the monitors, the window with the night city, the room and its light. No text, no letters.

### nika_cam_tue
Её вебкамера во вторник ночью, после его «давай созвонимся»: та же кухня, та же лампа, она сонная, в пижаме, на столе всё ещё ОДНА зелёная кружка.
- purpose: «передай ему спасибо.» — короткий созвон перед сном, она рада и сонная; единственный общий план её кухни в звонке (одна кружка). Остальные её реплики — крупно, на nika_cam_tue_close и его edit-вариантах
- gen: edit nika_cam_mon
- world: irl
- time: night
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} {KAWAII7} The same small kitchen at night, the same laptop camera, the same window with the blurred city lights, the hanging lamp, the kettle, the table. Change: it is late and she is ready for bed: instead of the green hoodie she wears soft loose pajamas, a pale grey-blue long-sleeved pajama top with a few buttons, NO headphones; her hair EXACTLY the same dark ashy olive-brown colour as in the first image and the second (dark, cool, greyish, NOT lighter, NOT golden or warm brown), the same length, only a bit messier, one strand tucked behind the ear; sleepy half-closed eyes, a small surprised-glad smile, eyebrows slightly raised, her cheek resting on her palm. On the table on the right exactly ONE mug, the same green mug with the chipped handle, no steam now. Nothing else new. Only her in the frame. {HANDS} {NOTEXT}
- shows: сонная Ника в пижаме, одна кружка
- avoid: 0.38 0.08 0.24 0.35; 0.60 0.72 0.13 0.18
- nika: 0.49 0.27

### nika_cam_tue_close
Крупно она же во вторник ночью: щека на ладони, сонная улыбка, пижама.
- purpose: «ценный кадр.» — конец созвона ближе к её лицу (третья страница созвона, другой кадр); источник edit-вариантов nika_cam_tue_laugh/open/aside/thanks
- gen: closeup nika_cam_tue 0.22 0.0 0.56 0.62
- world: irl
- time: night
- refs: docs/characters/nika/nika-face.png
- prompt: The same young woman in the same pale grey-blue pajama top with buttons, cheek resting on her palm, sleepy half-closed eyes, a small warm smile; her hair EXACTLY the same dark ashy olive-brown colour (dark, cool, greyish, NOT lighter, NOT golden or warm brown); behind her the same night window with blurred city lights. {NOTEXT}
- shows: сонная Ника крупно, пижама
- avoid: 0.30 0.10 0.40 0.55
- nika: 0.50 0.35

### nika_cam_tue_laugh
Она же крупно, смеётся: глаза закрыты дугой, открытая улыбка, румянец. Пижама, та же рука у щеки.
- purpose: «ты? гулял?» — она не верит, что он вышел из дома, и смеётся (каждой её реплике звонка — своё выражение, автор 2026-12-12: «раскидай их по игре»)
- gen: edit nika_cam_tue_close
- world: irl
- time: night
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} {KAWAII7} The same young woman in the same frame: the pale grey-blue pajama top with buttons, her cheek still resting on her palm, the hanging lamp, the night window with blurred city lights, the kettle on the right. Change ONLY her face, the expression: the irony and the sly look are gone. Her eyes are CLOSED in a soft happy curve (a shy, pleased smile with closed eyes), a warm open smile with a hint of teeth; a clear warm blush over her cheeks and the bridge of her nose, as if she is a little embarrassed by her own words; her head resting a bit more into her palm. Her hair EXACTLY the same dark ashy olive-brown colour as in the first image (dark, cool, greyish, NOT lighter, NOT golden or warm brown), the same messy shoulder-length bob with the same blunt ragged bangs falling over her forehead. Same pose, same hand and fingers, same clothes, same background, same night light. Nothing new in the frame. Only her in the frame. {HANDS} {NOTEXT}
- shows: Ника смеётся, глаза закрыты, пижама
- avoid: 0.24 0.12 0.52 0.74
- nika: 0.50 0.62

### nika_cam_tue_open
Она же крупно, глаза открыты, тёплая улыбка в камеру; чёлка разошлась, лоб открылся, прядь убрана за ухо.
- purpose: «а барсук это вообще кто?» — ей любопытно, она смотрит прямо на него
- gen: edit nika_cam_tue_close
- world: irl
- time: night
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} {KAWAII7} The same young woman in the same frame: the pale grey-blue pajama top with buttons, her cheek still resting on her palm, the hanging lamp, the night window with blurred city lights, the kettle on the right. Change ONLY her face, the expression: the irony and the sly look are gone. Her grey-green eyes are OPEN, soft and warm, looking straight into the camera; a sincere, gentle, a little shy smile, her lips slightly parted (she is quietly saying thank you); a faint warm blush on her cheeks; her eyebrows soft and relaxed, no tension. Her hair EXACTLY the same dark ashy olive-brown colour as in the first image (dark, cool, greyish, NOT lighter, NOT golden or warm brown), the same messy shoulder-length bob with blunt ragged bangs. Same pose, same hand and fingers, same clothes, same background, same night light. Nothing new in the frame. Only her in the frame. {HANDS} {NOTEXT}
- shows: Ника смотрит в камеру, глаза открыты, улыбается, пижама
- avoid: 0.24 0.12 0.52 0.74
- nika: 0.50 0.62

### nika_cam_tue_aside
Она же крупно, смущённо смотрит вбок и вниз, тихая улыбка.
- purpose: «так сегодня ж вторник.» — она соображает, что он пошёл гулять сам, и прячет взгляд
- gen: edit nika_cam_tue_close
- world: irl
- time: night
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} {KAWAII7} The same young woman in the same frame: the pale grey-blue pajama top with buttons, her cheek still resting on her palm, the hanging lamp, the night window with blurred city lights, the kettle on the right. Change ONLY her face, the expression: the irony and the sly look are gone. Her grey-green eyes are half-open but soft and kind, glancing a little aside and down toward her left (the viewer's right), as if embarrassed by her own words; her lips slightly parted in a small sincere smile (she is quietly saying thank you); a faint warm blush on her cheeks; her eyebrows soft, a little raised. Her hair EXACTLY the same dark ashy olive-brown colour as in the first image (dark, cool, greyish, NOT lighter, NOT golden or warm brown), the same messy shoulder-length bob with the same blunt ragged bangs falling over her forehead. Same pose, same hand and fingers, same clothes, same background, same night light. Nothing new in the frame. Only her in the frame. {HANDS} {NOTEXT}
- shows: Ника смотрит вбок, улыбается, пижама
- avoid: 0.24 0.12 0.52 0.74
- nika: 0.50 0.62

### nika_cam_tue_thanks
Она же крупно, глаза открыты, искренняя улыбка в камеру; чёлка и цвет волос как на nika_cam_tue_close.
- purpose: «спасибо, что набрал.» — на одну реплику без ухмылки, прямо ему в глаза
- gen: edit nika_cam_tue_close
- world: irl
- time: night
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} {KAWAII7} The same young woman in the same frame: the pale grey-blue pajama top with buttons, her cheek still resting on her palm, the hanging lamp, the night window with blurred city lights, the kettle on the right. Change ONLY her eyes, eyebrows and mouth, the expression: the irony and the sly look are gone. Her grey-green eyes are OPEN, soft and warm, looking straight into the camera; a sincere, gentle, a little shy closed-mouth smile; a faint warm blush on her cheeks; her eyebrows soft and relaxed, no tension. Keep her hair EXACTLY as in the first image, unchanged: the same dark ashy olive-brown colour (dark, cool, greyish, NOT lighter, NOT golden or warm brown), the same blunt ragged bangs that fall straight down over her forehead to her eyebrows and between her eyes exactly as in the first image, NO parted fringe, NO forehead showing, no strand tucked or moved; the same messy shoulder-length bob. Same pose, same hand and fingers, same clothes, same background, same night light. Nothing new in the frame. Only her in the frame. {HANDS} {NOTEXT}
- shows: Ника смотрит в камеру, улыбается, пижама
- avoid: 0.24 0.12 0.52 0.74
- nika: 0.50 0.62

### him_call_tue_screen_e1
Крупно его ноутбук во вторник ночью: на экране сонная Ника в пижаме машет рукой «пока».
- purpose: «всё, мне пора, уже рубит. сладких снов.» — она прощается с экрана
- gen: closeup him_call_tue 0.44 0.36 0.36 0.42
- world: irl
- time: night
- refs: 05_beforeparty/06_homebody/nika_cam_tue docs/characters/nika/nika-face.png
- prompt: The laptop screen shows the young woman of the second image in her pale grey-blue long-sleeved pajama top with buttons (NOT a white shirt), her dark ashy olive-brown hair, sleepy, giving a small lazy wave goodbye with one hand; the dark desk at night, the laptop keyboard edge; the big monitor behind the laptop is a plain glowing blue screen (NO sky, NO clouds, NO picture on it), the room dark around. Nobody else. {NOTEXT}
- shows: Ника на экране ноутбука машет «пока», пижама
- avoid: 0.30 0.10 0.40 0.60
- nika: 0.50 0.35

### him_call_tue_screen
Быстрая правка (2026-12-12): за ней на экране её ночная кухня с тёмно-синим окном и огнями (nika_cam_tue), не светлая тёплая кухня; пижама серо-голубая
- purpose: «всё, мне пора, уже рубит. сладких снов.» — она прощается с экрана
- world: irl
- time: night
- shows: Ника на экране ноутбука машет «пока», пижама; за ней тёмная кухня с окном и огнями
- avoid: 0.30 0.10 0.40 0.60
- nika: 0.50 0.35
- gen: edit him_call_tue_screen_e1
- refs: nika_cam_tue
- prompt: {QUICK_EDIT} the video call picture on the laptop screen, so that it is the same webcam as the second image. Keep the young woman on the screen in exactly the same pose, waving goodbye with the same hand, the same face and sleepy kind look; but she and everything behind her on the screen are as in the second image: the same pale grey-blue pajama top with buttons, the same dark ashy olive-brown hair; behind her the same DARK kitchen at night as in the second image: the dark blue night window with blurred colourful city lights behind her head, the hanging lamp above her, the kettle on the windowsill to the right, the rest of the kitchen dark and blue. NOT a bright warm kitchen: no cream or white cabinets in bright light, no lit stove, no daylight. The laptop, the desk, the PC tower with its fan, the big pale monitor behind and his hand on the keyboard stay exactly as they are. No text, no letters.

### nika_cam_wed
Среда: тот же кадр её камеры, но на столе ДВЕ кружки — зелёная и синяя (как на кухне «Не на два дня»); она улыбается и смотрит в сторону.
- purpose: вторая кружка; никто про неё не говорит
- gen: edit nika_cam_mon
- world: irl
- time: night
- refs: 05_beforeparty/10_not_two_days/nika_kitchen_mum
- prompt: {EDIT_STYLE} {KAWAII7} The same kitchen, the same camera, the same night light, two days later. Change: on the table on the right, next to her green mug with the chipped handle, now stands a SECOND mug, the blue mug of the second image, close beside the green one, as if poured for someone. The girl no longer looks into the camera: her face is turned a little aside, to the left, looking away, a soft private smile, a faint blush, her fingers playing with a strand of her hair. Same hair, hoodie, headphones. {HANDS} {NOTEXT}
- shows: две кружки; она смотрит в сторону и улыбается
- avoid: 0.38 0.08 0.24 0.35; 0.60 0.70 0.25 0.20
- nika: 0.49 0.27

### nika_cam_mugs
Крупно: две кружки на её столе. Немой кадр.
- purpose: читатель замечает вторую кружку сам
- gen: closeup nika_cam_wed 0.60 0.55 0.40 0.45
- world: irl
- time: night
- prompt: only what is in the first image, nothing new: the green mug with the chipped handle and the blue mug standing side by side on the small kitchen table at night, the blurred city lights of the window behind, the edge of her green hoodie sleeve at the left. BOTH mugs whole in the frame, bottoms on the table visible. add manga manpu stripes to accent both cups.

### him_call_wed_e1
Среда: он у ноутбука, волосы сухие, улыбается в экран.
- purpose: он её слушает
- gen: edit him_call_mon
- world: irl
- time: night
- prompt: {EDIT_STYLE} {KAWAII7} The same room, desk, laptop with the woman on the screen and the young man seen from behind, two days later: his dark chestnut-BROWN hair (brown, not black) is dry and messy as usual, NO towel any more, he rests his chin on his hand, his head tilted towards the laptop, relaxed. {HANDS} {NOTEXT}
- avoid: 0.08 0.12 0.22 0.30; 0.52 0.45 0.15 0.22
- papik: 0.18 0.27
- nika: 0.59 0.56

### him_call_wed
Быстрая правка (2026-12-12): экран ноутбука показывает её камеру (nika_cam_mon): худи, наушники, тёмная кухня, окно с огнями, лампа, чайник, кружка
- purpose: он её слушает
- world: irl
- time: night
- avoid: 0.08 0.12 0.22 0.30; 0.52 0.45 0.15 0.22
- papik: 0.18 0.27
- nika: 0.59 0.56
- gen: edit him_call_wed_e1
- refs: nika_cam_mon
- prompt: {QUICK_EDIT} what the laptop screen shows. The second image is the young woman's webcam, the picture he sees in this video call: put exactly that picture on the laptop screen, scaled down to fit inside the screen's bezel with the screen's slight perspective and its faint glass reflection. On the screen: the same young woman as in the second image, with dark ashy olive-brown hair (NOT black), in her oversized faded dark-green hoodie with black over-ear headphones resting around her neck, her chin resting on her fist, sitting at her table in a DARK kitchen at night: behind her the dark blue night window with blurred colourful city lights, the hanging lamp above her head, the kettle on the windowsill to the right, the green mug on the table in front of her. The room on the screen is dark and blue like the second image, NOT a bright warm kitchen: no white or cream cabinets in bright light, no lit stove, no black hair, no call buttons or dots. Everything else in the first image stays exactly as it is: the young man, his dry brown hair, the dark t-shirt, the mousepad and the mouse, the desk, the keyboard, the PC tower with its blue fans, the monitors, the window with the night city, the room and its light. No text, no letters.

## Её мир, пока он гуляет (вт вечер)

### k_hall_stairs
Холл особняка вечером: она сидит на нижней ступеньке лестницы лицом к входной двери, телефон в руках.
- purpose: она ждёт; пустой дом
- gen: ref, 1216x728
- world: house
- time: evening
- refs: docs/locations/mansion/hall.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png docs/props/iphone/iphone-back.webp
- prompt: New panel for the same anime manga. {STYLE} The mansion hall of the first image in the evening, a few candles, long shadows, the big front door closed. {KUNI} (second image, third for the face) sits alone on the bottom step of the staircase, small in the big empty hall, her knees together, her phone ({IPHONE}) in both hands in her lap, looking at the closed front door; her tail lies limp on the step. Nobody else, no cat. {HANDS} {NOTEXT}
- shows: она на ступеньке, лицом к двери, телефон
- avoid: 0.66 0.50 0.16 0.20
- kuni: 0.74 0.60

### k_hall_stairs_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit k_hall_stairs
- world: house
- time: evening
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the phone, the background.
- avoid: 0.66 0.50 0.16 0.20
- kuni: 0.74 0.60

### k_hall_phone
Крупно: её телефон в ладонях, на экране чат (текст рисует движок), подол фартука.
- purpose: доставлено, не прочитано: у него телефон без звука в кармане
- gen: ref, 1024x920
- world: house
- time: evening
- refs: k_hall_stairs docs/characters/kuni/kuni-maid.png docs/props/iphone/iphone-back.webp
- prompt: New panel for the same anime manga. {STYLE} A close-up from above of her lap on the stair of the first image: her two small hands hold the phone ({IPHONE}) on her white frilled apron, the screen facing up towards the viewer; {BLANKSCREEN}. Warm candle light from the side, the end of her long hair over her shoulder (dark navy-blue with sky-blue ends). {HANDS} {NOTEXT}
- shows: телефон в её ладонях
- screen: 0.33 0.12 0.34 0.74
- avoid: 0.33 0.12 0.34 0.74

### k_hall_phone_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- frozen: hand-recoloured hair tips of the author's redrawn k_hall_phone (2026-12-06); gemini edits moved the phone off its screen quad
- gen: edit k_hall_phone
- world: house
- time: evening
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the phone, the background.
- avoid: 0.33 0.12 0.34 0.74

### k_hall_door
Её взгляд: закрытая входная дверь, свеча, никого.
- purpose: «он вернётся. пока возвращается.»
- gen: ref, 1024x920
- world: house
- time: evening
- refs: k_hall_stairs docs/locations/mansion/hall.webp
- prompt: New panel for the same anime manga. {STYLE} Her point of view from the bottom step: the big closed front door of the mansion hall of the first image, a single candle on a small table beside it, the door handle in the light, long shadows, empty and very quiet. Nobody in the frame. {NOTEXT}
- shows: закрытая дверь, свеча

## Дома после прогулки

### home_phone_on
Прихожая ночью, он в худи: телефон в руке, сообщения сыплются (текст рисует движок).
- purpose: он достал телефон из кармана: всё, что пришло беззвучно, разом
- gen: edit 05_beforeparty/05_one_shirt/home_door_irl
- world: irl
- time: night
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} {KAWAII7} The same hallway, the same camera, the same single young man in the same place and pose. Change only: there is NO sports bag any more; he wears the black zip hoodie over a white t-shirt, dark jeans and sneakers of the second image (NOT a black shirt any more); his cheeks are red from the cold, a guilty little smile; he holds his phone ({IPHONE}) up looking at its screen (the screen faces him, we see the back of the phone). Still exactly one person in the picture. No cat. {HANDS} {NOTEXT}
- shows: он у двери с телефоном
- avoid: 0.57 0.08 0.17 0.30; 0.48 0.45 0.22 0.25
- papik: 0.65 0.24

## Добавлено: утро, курьер, ларёк, качели одному

### bed_morning_e1
Вторник утром: он спит лицом в подушку, рука свесилась, телефон на полу светится (стендап через три минуты).
- purpose: утро домоседа: до стендапа три минуты, а он в кровати
- has: телефон экраном вверх на полу у кровати (текст рисует движок)
- gen: ref, 1216x832
- world: irl
- time: day
- refs: docs/locations/apartment/bed.webp docs/characters/owner/papik-irl-full.png docs/characters/owner/papik.png
- prompt: In the bed in the foreground lies {PAPIK_IRL} (second image, third for the face), face down in the pillow, the blanket half off, one arm hanging off the bed towards the floor, asleep, his hair a mess. On the floor under his hand lies his phone ({IPHONE}) lying flat, screen up, buzzing: the screen is brightly lit and lights the floor boards and his hanging fingers around it with a cold glow, the screen itself plain bright white-blue with no text. The phone is clearly visible and the brightest spot of the picture. No cat, no window. Morning. nobody else. {HANDS} {NOTEXT}. Background: plain wall, first picture. No clouds.
- shows: он спит, телефон светится на полу
- papik: 0.43 0.44
- avoid: 0.52 0.24 0.16 0.18; 0.58 0.84 0.14 0.12

### bed_morning
Быстрая правка (2026-12-11): 1. fix the pillow. 2. remove the camera block (phone is facing upwards). add iPhone 15 dynamic island instead.
- purpose: утро домоседа: до стендапа три минуты, а он в кровати
- has: телефон экраном вверх на полу у кровати (текст рисует движок)
- world: irl
- time: day
- shows: он спит, телефон светится на полу
- papik: 0.43 0.44
- avoid: 0.52 0.24 0.16 0.18; 0.58 0.84 0.14 0.12
- gen: edit bed_morning_e1
- prompt: {QUICK_EDIT} 1. fix the pillow. 2. remove the camera block (phone is facing upwards). add iPhone 15 dynamic island instead.

### door_courier
Понедельник вечером (без Москвы): курьер в дверях с пакетом, он в домашнем; единственный человек за день.
- purpose: «спасибо» — первое слово за день
- gen: edit 05_beforeparty/05_one_shirt/home_door_irl
- world: irl
- time: night
- refs: docs/characters/owner/papik-irl-full.png
- prompt: {EDIT_STYLE} {KAWAII7} The same hallway and the same camera, the ceiling light on. Change: NO sports bag; there is exactly ONE paper bag in the whole picture and only the courier holds it, stretched out to the young man, whose hands are EMPTY, one hand reaching forward to take it, the other hanging by his side (no second bag anywhere); the young man now wears the white tank top and grey home sweatpants of the second image, barefoot, and stands at the OPEN front door, taking a paper delivery bag from a courier on the dim stairwell landing outside: a tired young delivery man in a plain bright yellow jacket and a cap (no logo, no letters), handing that one bag over to the young man, already half turned to leave. The young man looks at the bag, not at the courier. Composition: the two stand close, an arm's length apart, both inside the central half of the picture (the young man just left of the centre in the doorway, the courier just right of the centre on the landing), the bag between them at the centre. Exactly two people. No phone in his hands. {HANDS} {NOTEXT}
- shows: курьер отдаёт пакет, он в дверях
- phone: none
- papik: 0.36 0.36
- courier: 0.71 0.35
- avoid: 0.30 0.28 0.12 0.18; 0.66 0.28 0.12 0.18; 0.45 0.50 0.15 0.25

### walk_kiosk
Ночной ларёк у остановки: Барсук нагнулся к окошку, берёт семечки; руки впервые не за спиной (платит).
- purpose: «Варя дома не даёт»: его дом показан запретом
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: walk_cafe docs/characters/barsuk/barsuk-face.png docs/characters/barsuk/barsuk-full.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} {KAWAII7} The same street and evening light as in the first image, a little further on: a small lit street kiosk (a white booth with a tiny window, shelves of snacks and drinks glowing behind the glass, every label blank) by a bus stop shelter. {BARSUK} (second and third images) bends down to the tiny kiosk window, paying with one hand, the other taking a small paper bag of sunflower seeds, grinning; {PAPIK_OUT} (fourth image) stands a step behind him with his hands in the hoodie pockets, waiting. The seller is not visible, only a hand in the window. Exactly two people in full. {HANDS} {NOTEXT}
- shows: Барсук у окошка ларька, Папик сзади
- phone: none
- barsuk: 0.54 0.38
- papik: 0.83 0.30
- avoid: 0.49 0.30 0.11 0.16; 0.79 0.24 0.09 0.13; 0.38 0.50 0.20 0.10

### walk_seeds
Нижняя правая панель второй страницы ларька: он грызёт семечки на ходу.
- purpose: «дома не грызу. Варя не даёт.»: он грызёт на улице то, что дома нельзя — маленькая свобода
- gen: edit walk_kiosk
- world: irl
- time: evening
- refs: docs/characters/barsuk/barsuk-walk.png docs/characters/barsuk/barsuk-face.png docs/characters/owner/papik-irl-out.png
- prompt: Keep the exact same anime art style, street, kiosk, bus stop and evening light as the first image. A step after: the two men have stepped away from the kiosk and walk on side by side towards the viewer. {BARSUK} (second and third images) cracks a sunflower seed between his teeth and pours more seeds from the small paper bag into his palm, grinning, a few husks falling to the pavement; {PAPIK_OUT} (fourth image) walks on his right with his hands in the hoodie pockets, looking at the husks. Exactly two people. {HANDS} {NOTEXT}
- shows: Барсук грызёт семечки на ходу, шелуха на асфальте, Папик рядом
- phone: none
- barsuk: 0.61 0.23
- papik: 0.83 0.30

### walk_kiosk_vot
Нижняя левая панель второй страницы ларька: Барсук доволен, его пятница при нём.
- purpose: «вот. и чтоб так и было.»: он охраняет свою пятницу; свой кадр вместо четвёртой нарезки walk_kiosk
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: walk_seeds walk_kiosk docs/characters/barsuk/barsuk-face.png docs/characters/barsuk/barsuk-walk.png docs/characters/barsuk/barsuk-back.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} {KAWAII7} Continue the first image (the two men walking on from the kiosk) with the same street, the lit kiosk and bus stop shelter softly behind, the same evening light as in the first and second images. A medium close-up, a little from below: {BARSUK} (third, fourth and fifth images) stands on the left half of the frame with his chest out and a content, smug grin, a sunflower seed between his teeth, his left hand holds the small paper bag of seeds against his plaid shirt and his right hand is cupped under it catching a few seeds, so both his hands are busy and no third hand or arm hangs at his side. {PAPIK_OUT} (sixth image) is only partly in frame at the far right edge, out of focus, hands in the hoodie pockets. The top-right corner and the bottom of the frame are calm empty street and dusk sky, with no detail. Exactly two people. {HANDS} {NOTEXT}
- shows: Барсук с довольной ухмылкой и пакетиком семечек, Папик на краю кадра
- phone: none
- barsuk: 0.35 0.35
- papik: 0.92 0.35
- avoid: 0.30 0.25 0.12 0.16

### desk_deploy
Четверг, 17:58: он за столом в золотом вечернем свете, релиз уходит.
- purpose: кадр света-вечера для первой панели релиза (серый день `desk_day_talk` не подходил по времени)
- gen: edit desk_day_talk
- world: irl
- time: evening
- prompt: {EDIT_STYLE} {KAWAII7} The same moment and pose, but it is now the golden hour in the evening: warm low orange-golden sunset light pours through the window on the left wall, long soft shadows across the desk and the floor, the room glowing amber, the monitors slightly dimmer against it. He is tired but relieved, a faint smile. Nothing else changes. {HANDS} {NOTEXT}
- shows: он за столом в золотом вечернем свете
- avoid: 0.33 0.33 0.09 0.13; 0.48 0.40 0.13 0.14
- papik: 0.37 0.38
- screen: 0.48 0.41 0.12 0.12

### phone_room_night
Ночь, его комната: его рука с iPhone 15 Pro, размыто за ней кровать и стол с двумя мониторами (чаты Барсука/Ники и «пропущенные» после прогулки).
- purpose: прежний `invitation/phone_hand` показывал диван и лампу, а не его комнату (ревью читателя «Домоседа»)
- gen: ref, 1216x832
- world: irl
- time: night
- refs: 05_beforeparty/01_invitation/phone_hand docs/locations/apartment/apartment.webp docs/characters/owner/papik-irl-full.png
- prompt: {IRL7} {KAWAII7} The same black smartphone as in the first image, held upright in the centre of the frame in the same place and size by his LEFT hand, screen facing the viewer straight-on, {BLANKSCREEN}. The hand is a living human hand with natural warm light skin, the same skin tone as the young man in the third image (only his hand and wrist show, dark chestnut hair is not in the frame), visible knuckles and nails, a silver wristwatch on the wrist. Behind it, strongly out of focus, is HIS ROOM from the second image at night, taken from the same side: on the left the unmade bed with a dark blanket, on the right the dark desk with two monitors glowing cold blue and the black PC tower with blue fans. NO sofa, NO floor lamp, NO cat, NO window in the middle. The room's only light is the cold blue glow of the monitors. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- screen: 0.42 0.17 0.172 0.568

### phone_wed
Среда вечером: его рука с телефоном (чат с Барсуком), вечерний свет, его комната размыта.
- purpose: не ночной кадр для вечернего чата
- gen: edit phone_room_night
- world: irl
- time: evening
- prompt: {EDIT_STYLE} {KAWAII7} Change only the light of the out-of-focus room: it is a calm early evening, soft warm golden-grey light from the window on the left, the monitors on the desk are off and dark, the bed and the desk stay exactly where they are. The walls stay plain solid-coloured walls, NO window, NO sky, NO clouds anywhere, the light is just a warm tint on the plain walls and the bed. The same hand, the same wristwatch, the same phone in the same place and size with the same blank screen, {BLANKSCREEN}. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- screen: 0.428 0.195 0.167 0.53

### yard_back_e1
Те же качели со спины: два силуэта под фонарём, окна пятиэтажек.
- purpose: разговор на качелях продолжается, пауза
- gen: ref, 1216x832
- world: irl
- time: night
- refs: yard_swings docs/characters/barsuk/barsuk-back.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} {KAWAII7} The same yard, swings and night light as in the first image, but seen from BEHIND the swings: the two men sit on the two swings with their backs to the viewer, the lit windows of the five-storey building in front of them, the lamp post on the right. On the left {BARSUK} (second image, from behind: short dark hair, red and black flannel shirt), big and broad, his feet on the sand; on the right {PAPIK_OUT} (third image), slim, in the black hoodie, slouching. Exactly two people, seen from behind. {NOTEXT}
- shows: оба на качелях со спины
- phone: none
- barsuk: 0.34 0.33
- papik: 0.66 0.45
- avoid: 0.27 0.25 0.14 0.18; 0.61 0.38 0.10 0.14

### yard_back_e2
Быстрая правка (2026-12-11): remove sandbox, children's slide, and the building at the center. keep buildings to the left and right.
- purpose: разговор на качелях продолжается, пауза
- world: irl
- time: night
- shows: оба на качелях со спины
- phone: none
- barsuk: 0.34 0.33
- papik: 0.66 0.45
- avoid: 0.27 0.25 0.14 0.18; 0.61 0.38 0.10 0.14
- gen: edit yard_back_e1
- prompt: {QUICK_EDIT} remove sandbox, children's slide, and the building at the center. keep buildings to the left and right.

### yard_back
Быстрая правка (2026-12-11): swap persons.
- purpose: разговор на качелях продолжается, пауза
- world: irl
- time: night
- shows: оба на качелях со спины
- phone: none
- barsuk: 0.34 0.33
- papik: 0.66 0.45
- avoid: 0.27 0.25 0.14 0.18; 0.61 0.38 0.10 0.14
- gen: edit yard_back_e2
- prompt: {QUICK_EDIT} swap persons.

### yard_alone
Четверг, после релиза: он один на тех же качелях на закате, соседние качели пустые.
- purpose: вышел сам, без Барсука
- gen: edit yard_swings
- world: irl
- time: evening
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} {KAWAII7} The same yard, the same swings, the same camera, but at sunset now: a warm orange sky, long shadows, the lamp not lit yet. Remove the big bearded man completely: the LEFT swing is EMPTY, hanging still. On the right swing sits the slim young man alone, in the black hoodie of the second image, his phone ({IPHONE}) in one hand on his knee, looking at the empty swing next to him with a small quiet smile. Exactly one person. {HANDS} {NOTEXT}
- shows: он один на качелях, левые пустые
- papik: 0.67 0.44
- avoid: 0.61 0.35 0.12 0.18

## Спокойной ночи (вт ночь, особняк)

Её мир (автор, 2026-12-06): поздний вечер вторника, свет гасят. Его спальня в особняке — канон кровати
`docs/locations/mansion/bedroom_bed.webp` (= `02_world/04_care/door_light`, двуспальная, он в масштабе), дверь слева.
Он в кровати в домашней серой футболке, как на каноне. Цепочка от предыдущей панели (мангака §10): `gn_door` — кадр, выбранный автором (стена с обоями, картина, без
окна; frozen), все её кадры у двери — edit от `gn_door`, он — edit от `door_light`.

- define PAPIK_BED: the slim young man from the reference (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, brown eyes, tired calm face with faint dark circles, a plain grey t-shirt, a silver steel wristwatch on his LEFT wrist
- define NIGHT_ROOM: late night in the mansion bedroom, the candle by the bed is out, the rainy windows dark blue, the only warm light is the golden corridor light from the door gap
- define PINK_EDIT: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, expression, ears, clothes, pose, hands, the door, the room, the light, any man in the picture.

### gn_door
Она приоткрыла дверь его спальни: голова и плечо в щели слева от полотна, тёплый свет коридора, сонная улыбка — «доброй ночи». Кадр выбрал автор (2026-12-06): стена с обоями и картиной, без окна.
- purpose: она пришла пожелать спокойной ночи (ещё не видит, что он делает)
- gen: ref, 1216x832
- frozen: the owner's pick from three variants (2026-12-06), the anchor frame of every Kuni door panel; edit it, never redraw
- world: house
- time: night
- refs: 02_world/04_care/bedroom_door docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} A straight-on view from inside the dark mansion bedroom at its wall: a white moulded door casing with a cornice on top, centred in the frame, set in a wall of dark olive damask wallpaper above white panelled wainscoting, a gold-framed landscape painting on the right, a moulded wall panel on the left; the white panelled door with the brass knob is hinged on its RIGHT side and swings into the room. No window anywhere. The door is opened inward a little; through the gap on its LEFT side the warm golden corridor light glows. {KUNI} (second image, third for the face) peeks in through the gap: her head tilted, one shoulder, her small hand on the edge of the door, her cat ears up, a soft friendly smile, light blush, her long hair and her blue tail visible behind her in the corridor light; the rest of her body behind the door. Nobody else in the frame, no cat. {HANDS} {NOTEXT}
- shows: она в щели двери; тёплый свет коридора
- kuni: 0.44 0.44

### gn_door_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit gn_door
- world: house
- time: night
- refs: docs/characters/kuni/kuni-face.png
- prompt: {PINK_EDIT} Her hair on top stays dark navy-blue exactly as in the first image (the second image is her face for reference only).
- kuni: 0.44 0.44

### gn_door_surprised
Та же щель двери: она застыла, глаза круглые, уши торчком, хвост распушился (немая панель).
- purpose: она увидела, как он лежит (что именно — на следующей панели)
- gen: edit gn_door
- world: house
- time: night
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same wall, the same white moulded door casing with the cornice, the same white panelled door hinged on its right side, the same olive damask wallpaper and white wainscoting, the same gold-framed painting on the right, the same warm corridor light, the same camera. No window anywhere, do not add anything to the wall. The same girl in the same place in the door gap, the same pose. Change only her expression and reaction: she freezes in surprise, her bright blue eyes wide open and round with small pupils, eyebrows up, mouth a tiny surprised "o", her cat ears shot straight up, her hand gripping the door edge, her tail behind her puffed up; hand-drawn manga surprise marks around her head: a few short sharp black radiating strokes by her ears like an exclamation burst, and a single small sweat drop on her temple. short puffed black sleeves with a white frill, bare forearms, no cuffs, bright blue eyes, exactly one blue cat tail. {HANDS} {NOTEXT}
- shows: она застыла от удивления
- kuni: 0.44 0.44

### gn_door_surprised_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit gn_door_surprised
- world: house
- time: night
- refs: docs/characters/kuni/kuni-face.png
- prompt: {PINK_EDIT} Her hair on top stays dark navy-blue exactly as in the first image (the second image is her face for reference only).
- kuni: 0.44 0.44

### gn_bed_laptop
Он лежит на боку в двуспальной кровати, свернувшись вокруг открытого ноутбука, почти обнимает его; к двери только чуть повернул лицо: «ок».
- purpose: он спит с ноутом, а не с кем-то; его «ок» вполоборота
- gen: edit 02_world/04_care/door_light
- world: house
- time: night
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The same dark bedroom, the same four-poster double bed, the same windows, the same camera and framing, the same wedge of warm corridor light from the half-open door at the left edge, the doorway itself empty. Change only the man in the bed: {PAPIK_BED} (second image for the face) now lies on his side under the dark red blanket in the middle of the big double bed, curled around an OPEN LAPTOP lying on the bed in front of his chest, hugging it like a pillow: his left arm wrapped around the base of the laptop, his right hand on its keyboard, the cold blue-white glow of the laptop screen lights his face; the screen faces him, we see the back of the lid. His body is turned to the laptop, only his head is turned a little over his shoulder towards the door on the left, a flat bored half-lidded glance. The big empty other half of the double bed is clearly visible. {HANDS} {NOTEXT}
- shows: он в кровати обнимает ноутбук; лицо чуть к двери
- papik: 0.30 0.62

### gn_bed_close
Ближе: он в обнимку с ноутом, синий свет экрана на лице, голову чуть повернул к двери (налево), взгляд вполглаза — «ок».
- purpose: его «ок» вполоборота, не отрываясь от ноута
- gen: closeup gn_bed_laptop 0.04 0.42 0.52 0.40
- world: house
- time: night
- refs: docs/characters/owner/papik-dream-face.png
- prompt: The same as the first image, only sharper and closer: the young man (the face of the second image: brown eyes, dark chestnut-brown undercut hair with the fringe to his right) lying on his side in the bed under the dark red blanket, curled around the open laptop, his left arm hugging its base, his right hand on the keyboard, the blue-white glow of the screen on his face; we see the back of the laptop lid. His head is turned a little to the LEFT, towards the door and the warm corridor light, a flat bored half-lidded glance over the laptop, mouth barely open as if saying one short word. Only what is in the first image, nothing new, nobody else. {HANDS} {NOTEXT}
- shows: он обнимает ноут; лицо вполоборота к двери
- papik: 0.40 0.45

### gn_bed_back
То же, но он уже отвернулся обратно к ноуту и даже не смотрит на неё — «ага. пиздуй в свою комнату…».
- purpose: он отмахивается, не поднимая глаз от экрана
- gen: edit gn_bed_close
- world: house
- time: night
- prompt: {EDIT_STYLE} The same man, bed, laptop, blanket and light. Change only his head and eyes: he has turned his face back to the laptop screen and looks only at it, not towards the door at all, a deadpan unimpressed face, one eyebrow slightly raised, lips moving lazily as if muttering. {HANDS} {NOTEXT}
- shows: он смотрит в ноут, не на неё
- papik: 0.40 0.45

### gn_door_laugh
Та же щель двери: она прыскает со смеху, ладонь у рта, глаза зажмурены, плечи трясутся (немая панель).
- purpose: «ок» в обнимку с ноутом — ей смешно
- gen: edit gn_door
- world: house
- time: night
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same wall, the same white moulded door casing with the cornice, the same white panelled door hinged on its right side, the same olive damask wallpaper and white wainscoting, the same gold-framed painting on the right, the same warm corridor light, the same camera. No window anywhere, do not add anything to the wall. The same girl in the same place in the door gap. Change only her expression and her free hand: she bursts out laughing, her eyes squeezed shut into happy upward arcs, a wide open laughing mouth with her small fang showing, the fingers of her other hand half covering her mouth, a light blush; one hand still holds the door edge; hand-drawn manga laughter marks: short curved black shaking strokes around her shoulders and head, a tiny tear of laughter at the corner of one eye. short puffed black sleeves with a white frill, bare forearms, no cuffs, bright blue eyes, exactly one blue cat tail. {HANDS} {NOTEXT}
- shows: она смеётся, рука у рта
- kuni: 0.44 0.44

### gn_door_laugh_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit gn_door_laugh
- world: house
- time: night
- refs: docs/characters/kuni/kuni-face.png
- prompt: {PINK_EDIT} Her hair on top stays dark navy-blue exactly as in the first image (the second image is her face for reference only).
- kuni: 0.44 0.44

### gn_door_pose
Она распахнула дверь и стоит в проёме во весь рост: демонстративный пин-ап наклон вперёд, бёдра назад, грудь вперёд, рука на косяке, подмигивает — «ты бы лучше с девушкой так лежал…». Edit от `gn_door` (та же стена), в панели кадрируется по проёму.
- purpose: она дразнит его своей фигурой
- gen: edit gn_door
- world: house
- time: night
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same wall, the same white moulded door casing with the cornice, the same white panelled door hinged on its right side, the same olive damask wallpaper and white wainscoting, the same gold-framed painting on the right, the same warm corridor light, the same camera. No window anywhere, do not add anything to the wall. Change only the door and the girl: the door is now swung open wide into the room (pushed to the right against the wall, we see its edge), the whole doorway is open and bright with the warm golden corridor light. {KUNI} (second image for the dress, third for the face) stands full-length in the middle of the doorway, backlit, in a playful exaggerated pin-up pose: bending forward from the waist towards the viewer, her hips pushed back, her back arched, her LEFT hand resting high on the left side of the door casing, her RIGHT hand on her hip, a smug flirty grin with her fang, one eye winking, a light blush, her cat ears up. Exactly two legs in black stockings and exactly two black shoes on the floor of the doorway, one knee slightly bent; exactly one blue cat tail curled up into a teasing S behind her. Cheeky, not lewd, fully dressed. short puffed black sleeves with a white frill, bare forearms, no cuffs, bright blue eyes, exactly one blue cat tail. Nobody else in the frame. {HANDS} {NOTEXT}
- shows: она в дверях в пин-ап позе, подмигивает
- kuni: 0.41 0.36

### gn_door_pose_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit gn_door_pose
- world: house
- time: night
- refs: docs/characters/kuni/kuni-face.png
- prompt: {PINK_EDIT} Her hair on top stays dark navy-blue exactly as in the first image (the second image is her face for reference only).
- kuni: 0.41 0.36

### gn_door_half
Основа (не в игре): та же стена и дверь `gn_door`, дверь прикрыта до щели в плечо шириной, никого. Gemini не двигает дверь, пока в кадре девушка: сначала дверь, потом она.
- gen: edit gn_door
- world: house
- time: night
- prompt: Keep the exact same anime art style, colours, camera, wall, white moulded door casing with cornice, olive damask wallpaper, white wainscoting and the gold-framed painting on the right. Redraw the door more closed: the white panelled door, hinged on the right side of the casing, has swung further shut into the doorway, so only a gap of warm golden corridor light about as wide as a girl's head and shoulder remains between the left edge of the door and the left jamb, and a thin line of light under the door. Nobody in the picture: the girl is gone. No window anywhere. {NOTEXT}

### gn_door_smirk
Она выпрямилась, усмехается и качает головой, рука на ручке — прикрывает дверь (немая панель; Куня: «я не обижена, наоборот»).
- purpose: его «пиздуй» её не задело; она уходит
- gen: edit gn_door_half
- world: house
- time: night
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same wall, the same white moulded door casing with the cornice, the same white panelled door hinged on its right side, the same olive damask wallpaper and white wainscoting, the same gold-framed painting on the right, the same warm corridor light, the same camera. No window anywhere, do not add anything to the wall. The door stays exactly where it is in the first image, do not open it wider. Keep the dark night lighting of the first image: the wall, wallpaper, wainscoting and door stay dark and dim, the only warm light comes from the gap. Add only the catgirl maid of the second image (third image for the face), her long dark navy-blue hair with sky-blue ends, the white frilled headband: she stands upright in the narrow lit gap on the LEFT side of the door, pulling the door closed by its edge with one hand; only her head, one shoulder, a bit of her dress and that hand are visible, her body behind the door. Her head is tilted and shaking a little (two small curved motion strokes beside her head), eyes closed, an amused lopsided smirk with her fang, not offended at all, as if thinking «well, well». short puffed black sleeves with a white frill, bare forearms, no cuffs, bright blue eyes, exactly one blue cat tail. {HANDS} {NOTEXT}
- shows: она усмехается и прикрывает дверь
- kuni: 0.44 0.40

### gn_door_smirk_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit gn_door_smirk
- world: house
- time: night
- refs: docs/characters/kuni/kuni-face.png
- prompt: {PINK_EDIT} Her hair on top stays dark navy-blue exactly as in the first image (the second image is her face for reference only).
- kuni: 0.44 0.40

### gn_door_shut
Основа (не в игре): та же стена и дверь `gn_door`, дверь почти закрыта, щель в голову шириной, никого. Gemini не двигает дверь, пока в кадре девушка: сначала дверь, потом она.
- gen: edit gn_door
- world: house
- time: night
- prompt: Keep the exact same anime art style, colours, camera, wall, white moulded door casing with cornice, olive damask wallpaper, white wainscoting and the gold-framed painting on the right. Redraw the door more closed: the white panelled door, hinged on the right side of the casing, has swung further shut into the doorway, so only a narrow vertical gap of warm golden corridor light, about as wide as a girl's head, remains between the left edge of the door and the left jamb, and a thin line of light under the door. Nobody in the picture: the girl is gone. No window anywhere. {NOTEXT}

### gn_door_peek
Дверь почти закрыта; в узкую щель слева от полотна снова просунута только её голова (и ушки), хитрая улыбка до ушей, подмигивает — «И да — хуйня усатая тебя любит~».
- purpose: последнее слово за ней
- gen: edit gn_door_shut
- world: house
- time: night
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same wall, the same white moulded door casing with the cornice, the same white panelled door hinged on its right side, the same olive damask wallpaper and white wainscoting, the same gold-framed painting on the right, the same warm corridor light, the same camera. No window anywhere, do not add anything to the wall. The door stays exactly where it is in the first image, almost shut, do not open it wider. Add only the catgirl maid of the second image (third image for the face), her long dark navy-blue hair with sky-blue ends, the white frilled headband: through the narrow lit gap between the LEFT edge of the door and the left jamb only her HEAD pokes back into the room, tilted sideways, her blue cat ears up, one small hand holding the door edge just under her chin; her shoulders, body and tail stay hidden behind the door. A wide cheeky sly grin with her fang, one eye winking, a light blush, bright blue eyes, a small hand-drawn heart in black ink floating beside her head. {HANDS} {NOTEXT}
- shows: из почти закрытой двери торчит только её голова
- kuni: 0.35 0.48

### gn_door_peek_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit gn_door_peek
- world: house
- time: night
- refs: docs/characters/kuni/kuni-face.png
- prompt: {PINK_EDIT} Her hair on top stays dark navy-blue exactly as in the first image (the second image is her face for reference only).
- kuni: 0.35 0.48

### gn_bed_dark
Дверь закрылась: тёплого света коридора больше нет, только синий свет ноутбука; он смотрит в экран, уголок рта чуть дрогнул в улыбке (немая последняя панель).
- purpose: её «тебя любит~» до него дошло, хоть он и не поднял глаз
- gen: edit gn_bed_back
- world: house
- time: night
- prompt: {EDIT_STYLE} The same man, bed, laptop, blanket, windows and camera. Change only the light and his mouth: the door has been closed, so the warm golden corridor light is completely gone from the left part of the picture, the curtains and the headboard on the left are now dark night blue like the rest of the room; the only light is the cold blue-white glow of the laptop screen on his face and hands. He still looks only at the screen, and the corner of his mouth lifts into a tiny, barely visible reluctant smile. His irises stay clearly warm dark BROWN, not grey, not green. {HANDS} {NOTEXT}
- shows: темно, только ноут; он чуть улыбается
- papik: 0.40 0.45
