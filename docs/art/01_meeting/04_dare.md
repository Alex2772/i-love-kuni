# Арт: 01_meeting/04_dare

Картинки: `data/img/01_meeting/04_dare/`, сцены: `story/src/story/01_meeting/04_dare/`, список id: `story/src/story/01_meeting/04_dare/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch2.md`.

Из `ch2.md`:

Быт и комедия первой недели. Тёплый дневной и каминный свет особняка. Каждая картинка строится от канона: места —
`docs/locations/mansion/`, Куни — `docs/characters/kuni/` (днём форма `kuni-maid.png`), Папик грёзный —
`docs/characters/owner/papik-dream-*.png` (часы на ЛЕВОЙ, тонкий браслет на ПРАВОЙ), Барсук и Варя — их папки, кот —
`docs/characters/cat/cat.png`. Текста нет: экраны телефонов рисуются пустыми, текст ставит движок. Формат — `docs/art/README.md`.

## Общее

- define STYLE: New panel for the same anime manga. Use the attached images as references and keep exactly their soft painterly anime art style, line work and colour palette. Warm candlelight, firelight and soft daylight in an old 18th-century style manor, deep warm brown shadows, no cold blue light indoors. No text, no letters, no logos, no speech bubbles, no frames.
- define HIM: a slim wiry man about 27, dark chestnut-brown hair with an undercut (shaved left side), longer top swept into a fringe over his right side of the forehead, brown eyes, calm thoughtful face, thin gold chain necklace without pendant, silver steel wristwatch on his LEFT wrist, very thin delicate gold chain bracelet on his RIGHT wrist
- define SHIRT: black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, black trousers
- define KUNI: a petite anime catgirl, long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin cat whiskers on her cheeks, a small fang, bright blue eyes, black choker with a small golden bell, long blue cat tail
- define MAID: sleeveless black maid dress (bare arms, no sleeves, no cuffs) with a black bow, white frilled apron, white frilled maid headband, black stockings, black mary jane shoes
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no visible veins
- define CAT: a Bengal cat exactly like the cat in the reference: golden fur with dark leopard-like rosettes and marbled spots, short sleek coat, green eyes, an ordinary real cat (not a person, not anthropomorphic)
- define VARYA: a woman of about 25, long wavy honey-blonde hair worn loose, round thin gold-rimmed glasses, warm hazel eyes, freckled nose, friendly smile, cream knitted cardigan over a dusty-pink top, long soft brown skirt, small gold stud earrings, plain gold wedding ring on her right ring finger
- define BARSUK: a big broad slightly chubby kind man of about 25, short dark hair with a single grey-white streak at the front, short full dark beard, cheerful teasing grin, red and black flannel shirt open over a dark t-shirt, dark jeans, plain gold wedding ring on his right ring finger
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the input image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible

## 2.3 Тринадцать пунктов

### phone_his
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/bedroom.webp docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} Close-up of a man's left hand holding a modern black smartphone upright, the silver steel wristwatch on his LEFT wrist, a corner of a dark blanket and the dim warm lamplight of a bedroom behind, night. The big screen is completely blank, evenly lit dark grey, nothing on it. A very thin gold chain bracelet on the other wrist visible at the edge. {HANDS} No face. {IPHONE}
- screen: 0.41 0.15 0.15 0.50 -8

## 2.5 Пятница

### friday_door
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/hall_reverse.webp docs/characters/barsuk/barsuk-full.png docs/characters/varya/varya-full.png
- prompt: {STYLE} The same entrance hall as in the first image, seen towards the entrance: the dark green double front door stands open to the evening, checkerboard marble floor, the tall gilt mirror on the left. On the threshold stand a big man ({BARSUK}) holding a tall stack of three pizza boxes, and beside him a woman ({VARYA}) holding a bottle of wine, both smiling, lit by the hall candles and the lantern outside. They are exactly the man and woman of the second and third images. {HANDS}
- avoid: 0.30 0.20 0.40 0.70; 0.53 0.32 0.07 0.16; 0.41 0.36 0.065 0.14
- barsuk: 0.56 0.36
- varya: 0.445 0.41

### varya_asks
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/hall_reverse.webp docs/characters/varya/varya-face.png docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} Medium two-shot in the same entrance hall as in the first image. A woman ({VARYA}, exactly as in the second image) leans slightly toward a small catgirl ({KUNI}, {MAID}, exactly as in the third and fourth images) and asks her kindly, with a gentle open smile; Kuni looks up at her wide-eyed, surprised and a little shy, both blue cat ears pointing sharply forward. Warm hall candlelight. {HANDS}
- avoid: 0.20 0.15 0.60 0.55
- varya: 0.38 0.42
- kuni: 0.68 0.55

### palm
- gen: ref, 1216x832
- time: evening
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png docs/locations/mansion/living.webp
- prompt: {STYLE} Close-up of the girl ({KUNI}, {MAID}, exactly as in the first and second images) holding up her left open palm in front of her face and counting its fingers with the index finger of her right hand, eyes wide and serious, then a relieved little smile. The same living room, blurred behind, a laptop glow at the edge. Her hand has exactly five fingers, the other hand also five. {HANDS}
- avoid: 0.25 0.10 0.50 0.70; 0.47 0.25 0.22 0.32
- kuni: 0.58 0.42

### palm_screen
Куня смотрит на экран ноута Барсука, где кошкодевочка с шестью пальцами: вместо «Куня смотрит на экран.» (автор 2026-12-02).
- purpose: она видит картинку и пугается за себя: сейчас будет считать пальцы
- gen: edit friday_laptop
- time: evening
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change the camera only: a close-up of the catgirl's face (exactly as in the second and third images) leaning in toward the laptop screen, which is out of the frame at the bottom right, the cool pale screen glow on her face from below. Her hair stays very dark navy blue, almost black, with lighter sky-blue ends, exactly as in the third image, not lighter and not teal. Her blue eyes wide and fixed on the screen, pupils small, a tiny worried frown, a single small sweat drop at her temple, both blue cat ears pointing sharply forward, her lips slightly parted. The warm fireplace glow behind her, blurred, the bearded man only as a blurred red plaid shoulder at the right edge. {HANDS}
- shows: она смотрит на экран
- avoid: 0.30 0.10 0.45 0.75
- kuni: 0.50 0.40

### palm_exhale
Куня выдыхает: пальцев пять. Вместо подписи «Выдыхает.» (автор 2026-12-02).
- purpose: облегчение после счёта, видно без подписи
- gen: edit palm
- time: evening
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change the pose and the face only: the catgirl has finished counting and exhales with relief: her eyes closed in a happy relieved curve, shoulders dropped, her open left hand (exactly five fingers) now pressed flat to her chest over the bow, the other hand lowered. A small white manga sigh puff of breath drifts out of her slightly open mouth, with two tiny curved relief lines beside her head; her cat ears relaxed and tilted a little to the sides. Keep exactly as they are: her face, hair, maid outfit, choker with the golden bell, the room, the fireplace, the laptop edge on the left, the light, the camera and the framing. {HANDS}
- shows: выдох облегчения
- avoid: 0.40 0.10 0.35 0.55
- kuni: 0.55 0.40

### friday_laptop
Пятница, ДО игры в карты: колоды ещё нет (её находят в 2.6), поэтому никаких карт в кадре. Барсук вбивает запрос в ноут.
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/living.webp docs/characters/barsuk/barsuk-full.png docs/characters/kuni/kuni-maid.png docs/characters/varya/varya-full.png
- prompt: {STYLE} The same living room as in the first image, evening, fireplace glow. The big bearded man ({BARSUK}, second image) sits on the old-gold sofa grinning, a silver laptop open on his knees, typing with two fingers, the screen turned away from us (back of the lid toward the viewer). Beside him the small catgirl ({KUNI}, {MAID}, third image) leans in curiously to look at the screen, ears forward, and the woman with glasses ({VARYA}, fourth image) sits on the sofa arm laughing. Pizza boxes on the coffee table. There are NO playing cards anywhere in the frame, nothing in anyone's hands except the laptop. Everyone exactly as in their reference images. {HANDS}
- shows: ноутбук
- avoid: 0.10 0.20 0.80 0.55
- barsuk: 0.60 0.35
- kuni: 0.44 0.42
- varya: 0.77 0.38

### six_fingers
Картинка, которую Барсук генерит на ноуте («кошкодевочка горничная»): типичная нейронка, похожа на Куню, и на поднятой
левой ладони шесть пальцев (большой, четыре и лишний под мизинцем). Показана сама, во весь кадр и крупно ладонью: подпись
«Шесть пальцев.» стояла без картинки (автор 2026-12-02).
- gen: sdxl, 832x1216, seed 2973701638
- frozen: шестой палец дорисован инпейнтом SDXL (img2img, маска эллипсом 0,625–125,705 px под мизинцем, seed 904, denoise 0.95, latent noise; вариант B выбран автором 2026-12-02): txt2img шести пальцев не даёт, перегенерация вернёт пять
- time: none
- purpose: читатель сам видит шесть пальцев на картинке Барсука, а потом Куня считает свои
- shows: шесть пальцев на поднятой левой ладони
- prompt: 1girl solo anime catgirl maid, (cat ears), (shoulder-length dark_blue hair), (blue eyes), (maid outfit, white apron, maid headband), (age 25), (waving at viewer, open palm raised toward viewer:1.3), (six fingers on hand:1.6), (extra finger:1.5), (polydactyly:1.4), (bad hands:1.3), cute smile, simple pastel background, upper body
- negative: (five fingers:1.4), nsfw
- avoid: 0.34 0.14 0.32 0.26; 0.00 0.42 0.38 0.27

## 2.6 Правда или действие

### group_red
Первая версия общего кадра: в руках обычные карты с красной рубашкой (оба читателя ch2_bubbles, стр. 18–21). Исходник для `group`.
- time: evening
- gen: ref, 1216x832
- refs: docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png docs/characters/barsuk/barsuk-full.png docs/characters/varya/varya-full.png docs/characters/cat/cat.png
- prompt: {STYLE} The same living room as in the first image, evening, the fireplace on the left. Four of them sit on the rug in front of the fireplace around open pizza boxes and a few playing cards: the man from the second image ({HIM}, {SHIRT}), the girl from the third image ({KUNI}, {MAID}), the big bearded man ({BARSUK}, fourth image) and the woman with glasses ({VARYA}, fifth image). A Bengal cat ({CAT}) sits on the mantelpiece above like a judge. Warm, laughing, cosy. Everyone exactly as in their reference images. {HANDS}
- avoid: 0.10 0.20 0.80 0.55
- papik: 0.30 0.50
- kuni: 0.46 0.50
- barsuk: 0.66 0.45
- varya: 0.84 0.50

### group
Те же четверо, но карты из старинной колоды (`deck`): кремовые с золотом, а не красные. У него и у Куни по одной карте, а не веер: это «Правда или действие», а не покер. Пиццу в коробках не трогать: первая правка залила её золотым орнаментом (оба читателя ch2_run2, стр. 18).
- time: evening
- has: cat
- needs: deck
- gen: edit group_red
- refs: deck
- prompt: {EDIT_STYLE} Change ONLY the playing cards. The man in the black shirt now holds exactly ONE single card in his raised hand, and the catgirl in the maid dress holds exactly ONE single card in both hands; no fans of cards. Every card, in hands and lying on the rug, is from the antique deck of the second image: a thick cream card whose back has an ornate gold filigree ornament and a thin gold border. The few cards on the rug lie face down showing that gold back. No red card backs, no suits, no numbers anywhere. DO NOT touch the pizza boxes: they stay plain brown cardboard boxes with the same leftover pizza slices inside, no gold and no ornament on or in the boxes. Keep exactly as they are: all four people, faces, laughing expressions, clothes, poses, the Bengal cat on the mantelpiece, the rug, the fireplace, the room. {HANDS}
- shows: кремово-золотые карты, по одной в руке; пицца в коробках
- avoid: 0.10 0.20 0.80 0.55; 0.27 0.33 0.08 0.12; 0.45 0.39 0.06 0.09; 0.63 0.33 0.07 0.12; 0.80 0.39 0.08 0.13
- papik: 0.31 0.39
- kuni: 0.47 0.43
- barsuk: 0.67 0.39
- varya: 0.83 0.45

### group_quiet
«Кунь, ты чего притихла?» (`ch2/Dare`, DareVarya): на `group` она хохотала (оба читателя ch2_bubbles, стр. 20).
- time: evening
- has: cat
- needs: deck
- gen: edit group
- prompt: {EDIT_STYLE} Change only the catgirl in the maid dress: she is no longer laughing. She has gone quiet and still: mouth closed, eyes open and lowered to the single card in her hands, a small flat hurt face, her blue cat ears slightly lowered. She does not look at the others. Also: one single cream-and-gold card lies clearly half over the near edge of the open pizza box in front of her, tilted, about to slide off onto the rug; make this card large enough to notice. Keep exactly as they are: the three other people still laughing, their faces, clothes and poses, the cream-and-gold antique cards, the Bengal cat on the mantelpiece, the brown cardboard pizza boxes with pizza slices, the rug, the fireplace and the room. {HANDS}
- shows: Куня не смеётся; карта съезжает с коробки
- avoid: 0.10 0.20 0.80 0.55
- papik: 0.30 0.50
- kuni: 0.46 0.50
- barsuk: 0.66 0.45
- varya: 0.84 0.50

### group_grenade
«Барсук смотрит на карту в руке как на гранату» (`ch2/Dare`, раунд «правда»): на `group` у него в руке нет карты, бокс говорил о том, чего нет в кадре (w27 b, стр. 35).
- time: evening
- has: cat
- needs: deck
- gen: edit group
- prompt: {EDIT_STYLE} Change only the big bearded man in the red flannel shirt: his open right hand, held out in front of him, now holds exactly ONE single cream-and-gold card from the same antique deck, held up at chest height, large enough to notice, its gold filigree back towards the viewer. He is still grinning, but his eyes are on that card, eyebrows raised, leaning slightly back from it, holding it at arm's length between two fingers as if it were a live grenade. Keep exactly as they are: the three other people still laughing, their faces, clothes, poses and cards, the cards on the rug, the Bengal cat on the mantelpiece, the brown cardboard pizza boxes with pizza slices, the rug, the fireplace, the room and the camera angle. {HANDS}
- shows: карта в руке Барсука
- avoid: 0.10 0.20 0.80 0.55; 0.27 0.33 0.08 0.12; 0.45 0.39 0.06 0.09; 0.63 0.30 0.07 0.13; 0.80 0.39 0.08 0.13
- papik: 0.31 0.39
- kuni: 0.47 0.43
- barsuk: 0.67 0.36
- varya: 0.83 0.45

### group_silent_both_knees
Основа `group_silent`: Куня стояла на обоих коленях, а не на одном («выйдешь за меня?», reader review).
- gen: edit group
- refs: kneel_ring
- prompt: {EDIT_STYLE} Change the mood and the poses: nobody is laughing any more, all mouths closed or slightly open in shock, eyes wide, everyone frozen and staring at the girl. The girl (blue cat ears, maid dress) is now clearly KNEELING ON ONE KNEE on the rug, her body turned to the man in the black shirt sitting next to her, the other knee raised, holding a small gold ring up to him with both hands exactly like the girl in the second image (the pose reference); the man in the black shirt stays sitting cross-legged and stares at her stunned. The big bearded man has stopped mid-bite with his empty hand open in the air: exactly ONE single slice of pizza is falling from his hand, caught in mid-air a little below his hand, turned UPSIDE DOWN: the viewer sees only its plain bare pale bread underside, with NO pepperoni and NO toppings visible on the visible face, while strings of stretchy melted cheese hang down from it toward the floor. He holds no other pizza in his hands, no second slice anywhere near him; the only other pizza is inside the closed flat boxes on the rug. The woman with glasses covers her mouth with her hand. Keep exactly as they are: the faces, hair, clothes, the Bengal cat on the mantelpiece, the fireplace, the rug, the pizza boxes, the room and the camera angle. {HANDS}

### group_silent
Те же четверо на ковре, но все замерли (раунд 3, «Все замолкают», `ch2/Dare`): Куня встала на ОДНО колено, у Барсука падает кусок пиццы. Никто не смеётся. На `group_silent_both_knees` она стояла на обоих коленях (reader review).
- time: evening
- has: cat
- needs: kneel_on_knee
- gen: edit group_silent_both_knees
- refs: kneel_on_knee
- prompt: {EDIT_STYLE} Change only the legs of the catgirl maid: she no longer kneels on both knees, she is in the classic marriage-proposal pose, kneeling on ONE knee exactly like the girl in the second image: one knee down on the rug, the other leg bent at ninety degrees with that foot (black mary jane shoe) planted flat on the rug in front of her and that knee pointing up, thigh horizontal, hips raised off her heels, both legs in opaque black stockings, her skirt and apron falling over the raised knee. Keep everything else exactly as it is: her face, blue hair, cat ears, tail, her hands holding up the small gold ring, her torso and her maid dress with short puffed black sleeves ending at the upper arm with a small white frill and bare forearms; the man in the black shirt sitting cross-legged, the bearded man with the falling slice of pizza, the woman with glasses covering her mouth, the Bengal cat on the mantelpiece, the fireplace, the rug, the pizza boxes, the room, the evening light, the camera and the framing. Do NOT zoom in and do NOT move the camera: all four people stay at exactly the same places and sizes as in the input, the woman with glasses fully in the frame at the right with her hand over her mouth, the bearded man fully in the frame, nothing new on the rug. {HANDS} No text, no letters, no speech bubbles.
- shows: она на одном колене с кольцом
- avoid: 0.10 0.20 0.80 0.55
- papik: 0.30 0.50
- kuni: 0.46 0.50
- barsuk: 0.66 0.45
- varya: 0.84 0.50

### group_nocat
Те же четверо на ковре, но кот уже ушёл с полки («Кот уходит», `ch2/Dare`): на каминной полке пусто.
- gen: edit group
- time: evening
- prompt: {EDIT_STYLE} Remove the Bengal cat from the mantelpiece completely: the mantelpiece above the fireplace is now empty, just the candle and the wall behind it where the cat sat. Keep exactly as they are: the four people, their faces, clothes, poses, the cream-and-gold cards, the pizza boxes, the rug and the fireplace.
- needs: deck
- avoid: 0.10 0.20 0.80 0.55
- papik: 0.30 0.50
- kuni: 0.46 0.50
- barsuk: 0.66 0.45
- varya: 0.84 0.50

### deck
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/living.webp
- prompt: {STYLE} Still life: a pulled-out drawer of a dark mahogany chest of drawers in the living room (candle glow, the edge of the old-gold sofa behind), in it lies an antique deck of cards, thick cream card edges with gilded edges and a thin gold border on the back; a few cards fan out. The backs and faces carry no text and no letters at all, only ornament. No hands, no people.
- avoid: 0.20 0.20 0.60 0.60

### kiss_head
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: {STYLE} Medium shot in the same living room as in the first image, fireplace glow. The girl from the third image ({KUNI}, {MAID}) sits on the rug, seen from the front, frozen, eyes wide and unfocused, blue ears pushed forward; the man from the second image ({HIM}, {SHIRT}), sitting on the sofa behind her, leans down and presses his lips to the top of her head between her ears, his eyes closed. Chaste, tender. {HANDS}
- avoid: 0.25 0.15 0.50 0.65; 0.45 0.38 0.11 0.16; 0.47 0.11 0.11 0.16
- kuni: 0.51 0.46
- papik: 0.53 0.19

### kneel_ring
Крупный план предложения. Основа — предыдущая панель `group`: та же комната, тот же ковёр, все сидят на полу на тех же местах; меняется только Куня (встала на колено).
- time: evening
- has: cat
- gen: ref, 1216x832
- refs: data/img/01_meeting/04_dare/group.webp docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} A closer medium shot of the SAME scene as the first image (same living room, same fireplace, same rug, same pizza boxes and cards on the rug, same lighting, evening, the door in the wall is the same solid white panelled door with no glass and no daylight behind it), camera lower and a bit closer, on the left half of the group, the whole mantelpiece still in the frame with the spotted Bengal cat sitting on it exactly as in the first image. The man ({HIM}, {SHIRT}, exactly as in the first and third images) sits cross-legged ON THE RUG in front of the fireplace, exactly as in the first image, NOT on the sofa, no sofa in the frame, his whole body rests on the floor. The girl ({KUNI}, in her maid uniform exactly as in the second image: black maid dress with SHORT PUFFED black sleeves ending at the upper arm with a small white frill, forearms, wrists and hands bare, black bow, white frilled apron, white frilled headband, black stockings, black mary jane shoes) kneels on one knee on the rug right in front of him, turned squarely to him, her whole body facing him, her sleeves exactly as in the second image, holding up a small plain gold ring between two fingers toward him with a solemn, proud and completely sincere face, her tail up; he stares at her stunned, frozen, mouth slightly open. Nobody else is closer than the edge of the frame: the big bearded man in the red flannel shirt and the woman with glasses sit where they were, only partly visible at the right edge. A pizza box and cards on the rug in the foreground. There is only ONE ring, in her hand; no other hands or rings anywhere, nothing in the foreground except the rug, the cards and the pizza box. {HANDS}
- avoid: 0.14 0.14 0.74 0.62
- kuni: 0.63 0.40
- papik: 0.35 0.43

## 2.7 После

### kneel_on_knee
«Потом встаёт на одно колено. Перед ним.» (`ch2/Dare`): на `kneel_ring` она сидела на пятках, а не на колене (reader review full-w5-B, стр. 21).
- gen: edit kneel_ring
- time: evening
- has: cat
- prompt: {EDIT_STYLE} Change only the girl's pose, she is no longer sitting on her heels: she rises into the classic marriage-proposal pose, kneeling on ONE knee: her left knee down on the rug, her right leg bent at ninety degrees with the right foot (black mary jane shoe) planted flat on the rug in front of her and the right knee pointing up, thigh horizontal, hips raised off her heels, both legs in opaque black stockings exactly as in the input (no bare legs), her back straight, torso upright and turned squarely to him, still holding up the small gold ring between two fingers toward him with the same solemn sincere face. Keep exactly the same: the man sitting cross-legged on the rug stunned, the cat on the mantelpiece, the other two at the right edge, the room, the evening light, her maid dress with short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, the camera and composition. {HANDS} No text, no letters, no speech bubbles.
- shows: она на одном колене с кольцом
- avoid: 0.14 0.14 0.74 0.62
- kuni: 0.64 0.30
- papik: 0.35 0.43

### dishes_tail_clean
Основа `dishes_tail` (кот там вышел не бенгалом, правится через `edit`).
- gen: ref, 1216x832
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} The same kitchen as in the first image, late evening, only warm lamp and candle light. At the white ceramic sink under the north window stands the girl ({KUNI}, {MAID}, exactly as in the second image) washing a plate; beside her the man ({HIM}, {SHIRT}, third image) dries a glass with a dish towel. Her long blue tail curls lazily and its tip touches his leg. Pizza boxes stacked on the oak island, a sleeping cat curled up in an open pizza box. Quiet, tired, cosy. {HANDS}
- avoid: 0.25 0.12 0.50 0.50
- kuni: 0.38 0.35
- papik: 0.62 0.32

### dishes_tail
- gen: edit dishes_tail_clean
- time: evening
- refs: docs/characters/cat/cat.png
- prompt: {EDIT_STYLE} Redraw ONLY the sleeping cat curled up in the open pizza box: it must be a Bengal cat exactly like the cat in the second image: golden fur with dark leopard-like rosettes and marbled spots, short sleek coat, an ordinary real cat, asleep with closed eyes. Keep exactly as they are: the girl, the man, their faces, clothes, poses, her tail, the kitchen, the pizza boxes, the lighting and the camera.
- avoid: 0.15 0.38 0.17 0.60; 0.28 0.32 0.15 0.62; 0.20 0.41 0.06 0.10; 0.31 0.33 0.06 0.10
- kuni: 0.23 0.46
- papik: 0.34 0.39
- has: cat

### dishes_tail_close
Крупный план к реплике «Её хвост касается его ноги»: та же кухня и те же герои, что в `dishes_tail`, камера низко у пола.
- gen: ref, 1216x832
- time: evening
- refs: data/img/01_meeting/04_dare/dishes_tail.webp docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} Close low-angle shot in the SAME kitchen as the first image, same warm lamp light, the oak island and the white sink in the soft blurred background. Only the lower legs are in frame: his legs from the knee down (the man {HIM}, black trousers, dark socks, exactly as in the first image) and next to him her legs in black stockings and black mary jane shoes (the girl {KUNI}, maid dress hem and white apron hem visible at the top edge, short puffed sleeves are not in frame). Her long blue cat tail curls across the floor and its fluffy tip gently wraps around and touches his calf, the main subject of the picture, in the centre of the frame. Quiet, tender, cosy. No faces. {HANDS}
- avoid: 0.30 0.20 0.45 0.55

## Дозаказ после читательского прогона c2a (текст требовал кадра, которого не было)

### group_hug
Раунд «правда»: Барсук сгребает в охапку Папика и Варю (`ch2/Dare`). Ровно трое в кадре (в первой версии, правке `group`, вышел лишний тёмноволосый мужчина).
- time: evening
- has: cat
- needs: deck
- gen: ref, 1216x832
- refs: docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png docs/characters/varya/varya-full.png docs/characters/barsuk/barsuk-full.png
- prompt: {STYLE} The same living room as in the first image, evening, the fireplace glowing on the left. EXACTLY THREE people sit close together on the rug: the big bearded man from the fourth image ({BARSUK}) in the middle grabs both of the others into one big bear hug with his arms around their shoulders, laughing warmly; on his left the man from the second image ({HIM}, {SHIRT}) with a small embarrassed smile and rolling eyes; on his right the woman with glasses from the third image ({VARYA}) laughing, squeezed in. A few playing cards and a pizza box lie on the rug. Nobody else is in the picture, no fourth or fifth person. Everyone exactly as in their reference images. {HANDS}
- shows: Барсук обнимает двоих
- avoid: 0.15 0.15 0.70 0.60
- papik: 0.35 0.38
- barsuk: 0.52 0.33
- varya: 0.66 0.40

### kiss_close
Папик чмокает Варю в щёку, крупно, без Куни (`ch2/Dare`, DareVarya); раньше это был кроп `group` с пятым лишним человеком.
- time: evening
- has: cat
- needs: deck
- gen: ref, 1216x832
- refs: docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png docs/characters/varya/varya-full.png docs/characters/barsuk/barsuk-full.png
- prompt: {STYLE} The same living room as in the first image, evening, the fireplace glowing on the left. Three people sit on the rug close together, exactly three: the man from the second image ({HIM}, {SHIRT}) leans in with closed eyes and gives the woman with glasses from the third image ({VARYA}) a quick innocent peck on her cheek, his lips clearly touching her cheek; she laughs with her eyes closed, her cheeks pink. Behind them the big bearded man from the fourth image ({BARSUK}) grins and raises both hands in mock outrage. Nobody else is in the picture. Everyone exactly as in their reference images. {HANDS}
- shows: поцелуй в щёку
- avoid: 0.15 0.15 0.70 0.60
- papik: 0.52 0.38
- varya: 0.62 0.43
- barsuk: 0.69 0.18

### friday_door_in_far
Основа `friday_door_in`: Барсук стоял в дверях с пиццей, далеко от него, хлопка по плечу не было (reader review).
- gen: edit friday_door
- time: evening
- refs: docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Add two people in the foreground on the left, seen from inside the hall with their backs mostly to us: the man from the first reference ({HIM}, {SHIRT}) stands in the doorway facing the guests, seen from behind and slightly from the side, and half hidden behind his shoulder the catgirl from the other references ({KUNI}, short puffed black sleeves with a small white frill, bare forearms, white apron, maid headband) peeks out with her blue cat ears up and one big blue eye, shy and curious. The big bearded man with the pizza boxes and the woman with glasses stay exactly as in the input, looking at them. Exactly four people in the picture.

### friday_door_in
Пятница, вид изнутри: Папик у двери спиной к нам, за ним выглядывает Куни (`ch2/Friday`: «Барсук видит Куню за его спиной»),
и Барсук шагнул к нему и хлопает по плечу («ХЛОП!», «Хлоп по плечу. Больно, по-дружески.»): на `friday_door_in_far` он
стоял в дверях с пиццей, далеко от него, хлопка не было (reader review).
- gen: edit friday_door_in_far
- time: evening
- prompt: {EDIT_STYLE} Change only the big bearded man in the red-and-black plaid flannel shirt: he has stepped forward from the doorway into the hall and now stands close in front of the man in the black shirt, about one arm's length from him, a little to the right of him, facing him and the viewer, with the same cheerful teasing grin. With his left arm he holds the same stack of flat cardboard pizza boxes against his side; his right arm is stretched out and his big open right hand lands with a hearty friendly slap on the right shoulder of the man in the black shirt, the palm flat on the top of that shoulder. Keep everything else exactly as it is: the man in the black shirt seen from behind, his hair, his clothes, his watch and bracelet; the catgirl half hidden behind him with her face, blue hair, ears, maid outfit and tail; the woman with glasses who stays in the open doorway; the open green double door, the hall, the mirror, the grandfather clock, the candles, the evening light, the camera and the framing. Exactly four people in the picture. {HANDS} No text, no letters, no sound effects, no speech bubbles.
- shows: Куни выглядывает из-за спины Папика; Барсук рядом хлопает его по плечу, пицца в другой руке
- avoid: 0.30 0.20 0.40 0.70
- papik: 0.21 0.20
- kuni: 0.36 0.45
- varya: 0.44 0.40
- barsuk: 0.56 0.36

## Дозаказ после читательского прогона full-w1-B

### proposal_face
Немой кадр его лица после «выйдешь за меня?» (`ch2/Dare`, proposal): оба читателя не увидели его реакцию и не поняли, кто она ему. Без слов: ошарашен и тронут, она ему дорога.
- gen: ref, 1216x832
- time: evening
- refs: kneel_ring docs/characters/owner/papik-dream-face.png
- prompt: {STYLE} Close-up of the face of the man from the first image ({HIM}, black shirt, thin gold chain), the same evening living room with the fireplace glowing behind him on the left, the same warm firelight on his face. He looks slightly down and to the right at someone kneeling before him (out of frame). He has just been asked «will you marry me?» and cannot say a word: eyes wide, brows lifted, lips parted, a faint flush on his cheeks and ears, NO tears, dry eyes; under the shock there is a helpless, tender softness in his eyes, as if someone very dear just said something that hit him right in the heart, the beginning of a small disbelieving smile at one corner of the mouth. Silent, still. Head and shoulders only, his hands out of the frame. Exactly the face of the second image.
- shows: он ошарашен и тронут, молчит
- avoid: 0.33 0.10 0.36 0.45
- papik: 0.55 0.38

### proposal_face_shock
«выйдешь за меня?» → his silent «…» (`ch2/Dare`): both readers of full-w8-B (pp. 22–23) saw no reaction from him at all; the beat is drawn, not said.
- gen: edit proposal_face
- time: evening
- prompt: {EDIT_STYLE} Add manga shock effects around his head: a burst of thin hand-inked radial focus lines converging on his face from the edges of the image (over the background only, never over his face), one large hand-inked teardrop sweat drop with a white highlight on his temple, and short hand-inked blush hatching strokes on both cheeks. Keep his face, wide eyes, parted lips, hair, the black shirt, the gold chain, the fireplace and the warm firelight exactly. No text, no letters.
- purpose: немой удар после предложения: он не может ответить
- shows: линии концентрации, капля пота, румянец
- avoid: 0.33 0.10 0.36 0.45
- papik: 0.55 0.38

### card_kuni
«Куня тянет «Действие»»: her hand draws a card from the old deck (repeated_frame_debt: 01_meeting/04_dare/deck on three Dare pages, 2026-11-14).
- gen: edit deck
- refs: docs/characters/kuni/kuni-maid.png
- has: deck
- time: evening
- prompt: {EDIT_STYLE} New camera: a close-up insert. A small bare girl's hand with a bare forearm (the white frill of a short puffy black sleeve just visible at the top edge) pulls one card out of the same antique deck lying on the rug by the fireplace, holding it up between two fingers, the card back toward us: thick cream card with gilded edges and a thin gold border, only ornament. The other cards fanned out below on the rug, pizza boxes blurred at the edge, warm fireplace and candle glow. {HANDS} No text, no letters, no writing on the cards.

### card_his_base
«пас… Он тянет. Держит карту в руке»: his hand with the card (repeated_frame_debt: 01_meeting/04_dare/deck, 2026-11-14).
- gen: edit deck
- refs: docs/characters/owner/papik-dream-full.png
- has: deck
- time: evening
- prompt: {EDIT_STYLE} New camera: a close-up insert. A man's hand ({HIM}: only his forearm and hand are seen, the black shirt sleeve rolled to the elbow, the silver steel wristwatch on that LEFT wrist) holds ONE single thin playing card (not the deck, not a stack: one thin card) from the same antique deck face down, a cream card with gilded edges and a thin gold border, only ornament, his thumb hesitating on its edge as if he does not want to turn it. The rest of the deck lies fanned on the rug below, warm fireplace and candle glow, blurred pizza boxes. {HANDS} No text, no letters, no writing on the cards.

### card_his
The same, his legs back: on the base he stood cut off at the belt, nothing below it (author 2026-11-24, Dare.cpp «Его очередь»).
- gen: edit card_his_base
- refs: docs/characters/owner/papik-dream-full.png
- has: deck
- time: evening
- prompt: {EDIT_STYLE} Fix the man's body: below his belt his legs are missing. Draw his legs in the same black trousers continuing down from his waist, standing on the patterned rug in front of the chest of drawers, his knees and shins visible down to the bottom edge of the image, slightly apart, a natural standing pose matching his torso. Keep exactly the same: his torso, arms, hands, the card in his hand, the wristwatch, the bracelet, the chest of drawers, the candle, the sofa, the fireplace, the fanned deck on the rug and the camera. {HANDS} No text, no letters, no writing on the cards.

## Крупные планы (story/tests/art/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### cs_lime_close
Крупный план `cs_lime` для 01_meeting/04_dare/Friday.cpp:77: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup 01_meeting/03_list/cs_lime 0.5675 0.4660 0.4325 0.5057
- time: night
- avoid: 0.000 0.000 0.191 0.463
- prompt: the same as the first image.

### group_close
Крупный план `group` для 01_meeting/04_dare/Dare.cpp:64: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup group 0.7412 0.1933 0.1976 0.5133
- time: evening
- has: cat
- avoid: 0.00 0.01 0.80 0.99; 0.24 0.32 0.30 0.25
- varya: 0.38 0.45
- prompt: the same as the first image.

## Посев: он сидит на бирже (Мэй, 2026-12-01)

Папик правда гоняет щиткоины: без этого «давай вместе вложим» в гл. 9 оторвано от него. Графики рисует арт: только свечи и линии, ни цифр, ни букв (текст на экранах рисует движок, но графиков движок не умеет).

### friday_chart
Пятница (2.5), после «Папик в углу»: крупно его ноут в кресле у камина. Не CS, а биржа: красные свечи. Отсюда подкол Барсука через комнату. Одна рука в кадре, правая с браслетом; стакан на подлокотнике: две правые руки (автор 2026-12-02).
- purpose: посев: Барсук знает про его щиткоины и подкалывает
- gen: edit 01_meeting/03_list/cs_corner
- time: evening
- prompt: Change the camera only: a close-up of the silver laptop on the man's knees from over his right shoulder, the laptop screen turned toward us and filling most of the frame: a dark trading app with a simple candlestick chart, mostly thin RED candles going down with two small green ones, a thin line under them, only shapes on a dark background: no digits, no letters, no logos. Only ONE of his hands is in the frame: his RIGHT hand with the thin bracelet on the wrist (no watch on this hand) and the index finger on the touchpad. His left hand is out of the frame. The short glass of clear drink with the lime wedge stands by itself on the wide leather armrest at the right edge of the frame, nobody holds it. Warm orange fireplace glow on his black shirt sleeve, the cold blue light of the screen. Keep the same man, clothes, glass and style. {HANDS} No text, no letters, no numbers anywhere, no speech bubbles, no watermark, no panel borders.
- shows: ноутбук; график; стакан

### barsuk_jab
Пятница (2.5), после ноута с котировками: Барсук на диване с Варей через комнату, видит его экран и подкалывает (автор 2026-12-01: было непонятно, кто говорит).
- purpose: кто говорит «опять свои щиткоины гоняешь?»
- gen: ref, 1216x832
- time: evening
- refs: friday_laptop docs/characters/barsuk/barsuk-full.png docs/characters/varya/varya-full.png
- prompt: {STYLE} The same living room and the same old-gold sofa as in the first image, evening fireplace glow, pizza boxes on the coffee table. The big bearded man ({BARSUK}, second image) sits on the sofa with his arm around the woman with glasses ({VARYA}, third image) who leans on his shoulder with a slice of pizza in her hand. He has turned his head toward the right edge of the frame, toward someone across the room, and calls over with a wide mocking grin, eyebrows raised, one hand raised pointing lazily toward the right edge. Medium shot, both on the left half of the frame, the room and the fireplace on the right. Nobody else in the frame, no catgirl. {HANDS} No text, no letters, no numbers anywhere, no speech bubbles, no watermark, no panel borders.
- avoid: 0.10 0.15 0.45 0.70
- barsuk: 0.35 0.35

### cs_deadpan
Пятница (2.5): его ответ Барсуку, не отрываясь от графика.
- purpose: «не гоняю. держу.» на его лице
- gen: edit 01_meeting/03_list/cs_corner
- time: night
- prompt: {EDIT_STYLE} Change the camera only: a close-up of the same man's face and shoulders in the same armchair, from the front a little from the left, his face in the left half of the frame: half-lidded deadpan eyes still on the laptop screen below the frame, the cold blue light of the screen on his face from below, one eyebrow slightly raised, a tiny unimpressed smirk. The warm fireplace glow behind him on the right, the dark curtains. Keep the same man ({HIM}, {SHIRT}), the same style. {HANDS} No text, no letters, no speech bubbles.
- avoid: 0.15 0.15 0.40 0.60
- papik: 0.33 0.35
