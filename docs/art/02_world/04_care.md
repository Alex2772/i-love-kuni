# Арт: 02_world/04_care

Картинки: `data/img/02_world/04_care/`, сцены: `story/src/story/02_world/04_care/`, список id: `story/src/story/02_world/04_care/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch5.md`, `inv3.md`.

Из `ch5.md`:

Сон, особняк. Дни в доме: тёплый свет, дождь за окнами; ночи: лампы и свечи. Мастерская: холодные лампы. POV Папика,
фансервис — целомудренная камера (ванная: пар, он на коленях спиной к зрителю, она одетая). Формат — `docs/art/README.md`.
Картинки: `data/img/02_world/04_care/`. Сцены — `story/src/story/02_world/04_care/`, сюжет — `docs/chapters/05-locked-room.md`.
Все экраны и записки пустые, текст рисует движок. Веры в кадре нет, только предметы (`docs/characters/vera/README.md`).

Из `inv3.md`:

POV Куни, ночь после главы 4. Дом спит: свечи погашены, лунные полосы, дождь, свет экранов. Холоднее, чем дни в
доме, но не синий IRL. Формат — `docs/art/README.md`. Картинки: `data/img/02_world/04_care/`, `art/base/02_world/04_care/`. Сцены —
`story/src/story/02_world/04_care/`, сюжет — `docs/chapters/04n-invisible.md`.

**Фансервис — целомудренная камера.** С середины эпизода Куня невидима и без одежды, поэтому её тела нет ни в одном
кадре: видно только то, что видно ему — сложенная форма, пустой чокер, вмятины на ковре, провод в воздухе, капля
воды, его рука. Единственный кадр с ней самой до рубашки — `silhouette_back`: тёмный силуэт со спины, волосы
закрывают спину, кадр обрезан выше талии. Потом — его рубашка (`shirt`, по `kuni-shirt.png`, без чокера).
Тонкий «призрачный» контур из `04n-invisible.md` движок пока не рисует; вместо него — то, что проступает само (капля).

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

## 5.1 Утро после «Невидимки»

### study_choker
- gen: ref, 1216x832
- time: morning
- refs: docs/locations/mansion/study.webp docs/characters/kuni/kuni-maid.png docs/props/oracle/oracle.webp
- prompt: New panel for the same anime manga. {STYLE} Morning grey rain light. Exactly the study from the first image: dark wooden panelling, tall arched windows with rain, and by the nearer right window the dark wooden cabinet with the brass Oracle automaton, exactly the Oracle from the reference docs/props/oracle/oracle.webp: a brass automaton with NO glass dome (the brass gears on top are open), two round glass bulbs on curved brass arms at the front, ONE wide horizontal paper slot in the front, a lever on its right side. On the cabinet top next to the Oracle lies a neatly folded black maid uniform from the second image: the folded white frilled apron on top of the black dress, the white frilled headband, and on top of everything a black velvet choker with a small golden bell. Nobody in the frame. Quiet, a little sad. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40

### kitchen_shirt
- gen: ref, 1216x832
- time: morning
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-shirt.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} Rainy morning. Exactly the kitchen from the first image. At the kitchen island stands the petite catgirl from the second image, wearing only the same oversized black men's shirt as in the second image, reaching to her knees, sleeves rolled, bare feet, NO maid uniform, NO choker, NO bell; the same long dark navy-blue hair with lighter blue ends, blue cat ears, small fang, blue tail. She holds a steaming cup of tea in both hands and looks at the viewer sleepily with guilt, as if she has been caught. Chaste, cosy. {HANDS} {NOTEXT}
- avoid: 0.30 0.10 0.40 0.60; 0.36 0.39 0.05 0.09
- kuni: 0.39 0.44
- bell: none

### kitchen_shirt_tail
«Куня… жопу прикрой» (5.1, ночь «коснуться»): хвост встал трубой и задрал подол его рубашки сзади. В своей одежде у неё
вырез под хвост, в рубашке выреза нет, хвост выходит из-под подола. Ракурс `kitchen_shirt`. Манпу «!» и румянец
нарисованы, не Fx. Хвост — вопросиком, как у довольной кошки (автор: дуга «косая», линейка «слишком вертикальная»;
двухшаговая правка рисовала хвост через дырку — одна правка от `kitchen_shirt`).
- gen: edit kitchen_shirt
- time: morning
- prompt: {EDIT_STYLE} The first image is the base: keep the kitchen, the rainy window, the catgirl in the black shirt with her tea, her pose and the framing exactly as they are. Change only this: her blue cat tail suddenly shoots up behind her back, the same thin tail as in the first image, shaped like the raised tail of a happy cat: it rises almost vertically and its tip hooks over at the top like a shepherd's crook, high above her shoulder, clearly visible against the wall behind her. The tail comes out from UNDER the bottom hem of the shirt at the back (the shirt has no hole for the tail), so the whole back half of the shirt is lifted by the tail up to her waist and hangs draped over the base of the tail like a tent; the hem at her side runs steeply up from the front of her thigh to her waist at the back, so her thigh, hip and the curve of her bottom are bare at the side. The tail is clearly seen going under the lifted hem, not through any opening in the fabric. Her face: wide startled eyes, a strong blush across her cheeks, a small open mouth, her cat ears stand up. Add classic hand-drawn manga surprise marks: a few short sharp black emphasis strokes radiating from her head and one small hand-inked exclamation mark floating just above her head. Her hair keeps exactly its dark navy-blue colour with lighter blue ends. {HANDS} No text and no letters other than that one exclamation mark, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- avoid: 0.30 0.10 0.40 0.60
- kuni: 0.39 0.44
- bell: none

### kitchen_shirt_sweat
Манпу к «Ага. Вижу.» (5.1): её поймали на «постирала форму» (волна 7 D: лицо спокойное). Вариант `kitchen_shirt`.
- gen: edit kitchen_shirt
- time: morning
- prompt: {EDIT_STYLE} The first image is the base: keep the kitchen, the rainy window, the catgirl in the black shirt with her tea, her pose and the framing exactly as they are. Add only classic manga embarrassment marks: one big clear sweat drop on the side of her head next to her cat ear, a faint blush, and her eyes glance sideways away from the viewer, caught lying; her mouth a small wobbly line. Her hair keeps exactly its dark navy-blue colour with lighter blue ends. {HANDS} {NOTEXT}
- avoid: 0.30 0.10 0.40 0.60
- kuni: 0.37 0.42

### kitchen_shirt_cat
«Кот на подоконнике медленно поворачивает голову. К ней.» (5.1, ночь «дунуть в ухо»): кот — ритм шутки, его видно.
- gen: edit kitchen_shirt
- refs: docs/characters/cat/cat.png
- prompt: {EDIT_STYLE} The first image is the base: keep the kitchen, the catgirl in the black shirt with the cup, her pose, the table and the framing exactly as they are. Change only this: on the sill of the big sash window at the back sits the golden Bengal cat from the second image (golden coat with dark rosettes, green eyes), sitting upright, his head slowly turned towards the girl, looking at her with a flat knowing stare. The cat is clearly visible, about the size of a cat at that distance. {NOTEXT}
- has: cat
- time: morning
- avoid: 0.30 0.25 0.30 0.50
- kuni: 0.37 0.38

### kitchen_shirt_bell
`kitchen_shirt` после чокера (5.1): он застегнул его сам или она сама, дальше колокольчик у неё на шее (автор: Morning.cpp, «спасибо, ■■■■~»).
- gen: edit kitchen_shirt
- refs: docs/characters/kuni/kuni-maid.png
- time: morning
- has: bell
- prompt: {EDIT_STYLE} The first image is the base: keep the kitchen, the rainy window, the catgirl in the oversized black men's shirt with her tea, her pose, her face, her hair and the framing exactly as they are. Add only this: around her neck a thin black choker with a small round golden bell hanging at the front of her throat, exactly like the choker and bell of the girl in the second image. Nothing else from the second image: no maid dress, no apron, no headband. Her hair keeps exactly its dark navy-blue colour with lighter blue ends. {HANDS} {NOTEXT}
- avoid: 0.30 0.10 0.40 0.60; 0.36 0.39 0.05 0.09
- kuni: 0.39 0.44

### choker_neck
- gen: ref, 832x1216
- time: none
- refs: kitchen_shirt docs/characters/kuni/kuni-shirt.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga, the next shot of the first image: the same rainy-morning kitchen, the same catgirl in the same oversized black men's shirt (the first and second images), no maid uniform. Close-up, she is seen from behind and slightly from the side, her long dark navy-blue hair with lighter blue ends lifted and held up by one hand so her nape and neck show; a man's hands from behind fasten the clasp of a black choker at the back of her neck. The small golden bell hangs on the FRONT of the choker at her throat (chest side) and is NOT visible from behind: no bell, no charm and nothing dangling at the back of the neck, only the plain clasp. His hands: the silver steel wristwatch on his LEFT wrist, a very thin gold chain bracelet on his RIGHT wrist, black shirt cuffs rolled. Blue cat ear in the frame. The kitchen behind, out of focus. Intimate, careful. {HANDS} {NOTEXT}
- avoid: 0.25 0.10 0.50 0.50
- shows: колокольчик спереди, со спины не виден

### choker_self
5.1, ветка «Отдать в руки»: «сама», и застёгивает чокер сама, не глядя. Общий план кухни (`kitchen_shirt`) стоял тут
третью страницу подряд (story/tests/layout/RepeatedFrameTest.cpp).
- gen: ref, 1216x832
- time: morning
- refs: kitchen_shirt_bell docs/characters/kuni/kuni-shirt.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga, the next shot of the first image: the same rainy-morning kitchen behind, out of focus. A close medium shot, chest up, of the same petite catgirl, in the same oversized black men's shirt with the sleeves rolled (no maid uniform): long dark navy-blue hair with lighter sky-blue ends (NOT teal, NOT light blue all over), blue cat ears, thin whiskers, a small fang, bright blue eyes. Both her hands are raised behind her neck under her hair, fastening the clasp of a plain black choker herself; the small golden bell already hangs on the FRONT of the choker at her throat. She does not look: her eyes are half-closed and turned aside, a small stubborn pout, as if to say «myself». A man's hand (the silver steel wristwatch on his LEFT wrist, rolled black sleeve) withdraws at the lower left edge of the frame, empty. {HANDS} {NOTEXT}
- purpose: она застёгивает чокер сама, не глядя
- has: bell
- kuni: 0.50 0.35
- avoid: 0.36 0.05 0.28 0.55

## 5.4 Выгорание

### laptop_night_tee
5.9 «Не спится»: та же ночь, что в кровати (`night_eyes_open`): он встал к ноутбуку в той же серой футболке, а не переоделся в рубашку (автор 2026-11-30). Весь звонок Ники в `02_world/04_care/Nika.cpp`.
- gen: edit 02_world/05_second_week/laptop_night
- refs: night_eyes_open
- prompt: {EDIT_STYLE} The first image is the base: keep the dark study, the arched rainy windows, the bookcase, the armchair, the globe, the laptop with its blank glowing screen, the cup, the light, the camera, the framing, his pose, his hands on the laptop and the mouse, his face and hair exactly as they are. Change only his clothes: instead of the black shirt he wears the plain grey crew-neck t-shirt of the man in the second image, short sleeves, bare forearms, slightly rumpled as if he just got out of bed; dark sweatpants. {HANDS} {NOTEXT}
- screen: 0.45 0.32 0.30 0.28
- avoid: 0.30 0.20 0.40 0.55; 0.56 0.37 0.09 0.12
- time: night
- papik: 0.60 0.43

### laptop_night_tee_lean
5.9 «го видосы как-нибудь посмотрим» — «Го. Какие?»: тот же звонок Ники, другой ракурс (`laptop_night_tee` стоял на трёх
страницах подряд, RepeatedFrameTest): общий план кабинета, он у ноутбука, лицом к экрану, чуть улыбается.
- gen: edit laptop_night_tee
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same dark study at night, the arched rainy windows, the bookcase, the laptop with its blank glowing screen, the same grey t-shirt and sweatpants, the same light. Change only his pose and face: he leans back in the chair, relaxed, one arm hanging over the armrest, the other hand still on the desk by the laptop, his face turned to the screen with a small tired half-smile, as if someone on a video call has just suggested something nice. His face is the man of the second image. {HANDS} {NOTEXT}
- avoid: 0.50 0.25 0.16 0.30
- time: night
- papik: 0.58 0.38

### nika_call_tense
«ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: Ника напряглась: капюшон, колени к груди, кружка в обеих руках.
- gen: edit nika_call
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same cramped dorm room, the same lamp, the shelf, the hoodie and the headphones, the same framing. Change only her pose and face: Nika (the woman of the second image) has pulled the hood of her faded dark-green hoodie up over her head, knees drawn up to her chest, she clutches the mug with the chipped handle in both hands in front of her chin, eyes wide and fixed on her screen, not blinking, lips pressed together. {HANDS} {NOTEXT}
- time: night
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45

### laptop_day
- gen: edit 02_world/05_second_week/laptop_night
- prompt: {EDIT_STYLE} The first image is the base: the same study, the same desk, laptop, cup, the man hunched at the laptop and the framing, exactly as they are. Change only the light: it is now an overcast grey DAY, soft flat daylight comes through the arched windows with rain streaks and lights the desk and the room; no night, no dark room, no cold glow only from the screen, the room is evenly lit. He still has dark circles under his eyes. The laptop screen stays completely blank, plain flat grey-blue. {NOTEXT}
- time: day
- screen: 0.45 0.32 0.30 0.28
- avoid: 0.30 0.20 0.40 0.55
- papik: 0.28 0.38

### plates
- gen: ref, 1216x832
- refs: laptop_day docs/locations/mansion/kitchen.webp
- prompt: {EDIT_STYLE} The first image is the base: the same desk and laptop in the same study in soft grey daylight. Close view of the desk beside the laptop: a row of untouched plates and bowls with cold food, a skin on the soup, a cold sandwich, three cups; the man is not in the frame, flat overcast daylight from the window, no night. {NOTEXT}
- time: day
- avoid: 0.20 0.30 0.60 0.45

### tooth
Волна 7 D: прежняя версия вышла в другой, полуреалистичной манере, с другим лицом и стрижкой; теперь по `laptop_day` того же дня.
- gen: ref, 1216x832
- time: day
- refs: laptop_day docs/characters/owner/papik-dream-face.png
- prompt: New panel for the same anime manga. {STYLE} Drawn in exactly the same anime style, line art and muted grey colouring as the first image, and the same man as in the first image: the same face, the same dark chestnut-brown undercut hair with the fringe falling over his right brow, the same black shirt. Close-up of him at the desk in the same study on the same grey rainy day, three-quarter view, chewing with his jaw on one side and wincing, one eye squeezed shut, two fingers of his right hand pressed to his cheek over the sore tooth, mouth closed, nothing in his mouth. Only ONE person and only his ONE visible hand in the whole frame: no laptop and no other hands anywhere in the picture. The bookshelves and the rainy arched window behind him, out of focus. {HANDS} {NOTEXT}
- avoid: 0.25 0.05 0.50 0.85
- papik: 0.50 0.40

### wake_lap_base
- gen: ref, 1216x832
- refs: docs/locations/mansion/study.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Grey rainy morning in the study from the first image. {PAPIK} (the man from the second image) lies on the dark leather sofa asleep with his head on the lap of {KUNI} (the girl from the third image), who sits upright at the end of the sofa, asleep herself with her chin on her chest, one hand resting on his hair, ears relaxed, tail hanging. Her bell is still. Chaste, tender. {HANDS} {NOTEXT}
- avoid: 0.25 0.30 0.50 0.50
- papik: 0.40 0.55
- kuni: 0.60 0.40

### wake_lap
- gen: edit wake_lap_base
- refs: docs/props/oracle/oracle.webp
- prompt: {EDIT_STYLE} Keep the sofa, the two sleeping characters, their poses and clothes, the window and the whole framing exactly as they are. Change only this: the small brass automaton in the glass dome on the left shelf becomes exactly the Oracle machine from the second image: a brass automaton with NO glass dome, NO glass cover of any kind (the brass gears on top are open), two round glass bulbs on curved brass arms at the front, a wide horizontal paper slot, standing on its dark wooden cabinet; keep it small and in the same place, as part of the room. {NOTEXT}
- time: morning
- avoid: 0.40 0.05 0.45 0.85
- papik: 0.62 0.55
- kuni: 0.75 0.20

### soup_stare_base
- gen: ref, 1216x832
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-face.png
- prompt: New panel for the same anime manga. {STYLE} Morning in the kitchen from the first image. {KUNI} (the second image) stands beside a table and has just put down a steaming bowl of soup and a spoon in front of the seated, tired {PAPIK} (the third image's face, black shirt); she looks straight at him, arms crossed over her white apron, firm and worried. {HANDS} {NOTEXT}
- avoid: 0.25 0.10 0.50 0.60
- kuni: 0.40 0.30
- papik: 0.65 0.35

### soup_stare
Reader wave w5 D: the warm sunny kitchen jumped out of the grey rainy stretch («серый день, как все»): the same overcast light.
- gen: edit soup_stare_base
- time: day
- prompt: {EDIT_STYLE} Keep {KUNI} and {PAPIK}, their poses, clothes and faces, the table in front of them and the framing exactly as they are. Change only this: there is exactly ONE wooden table in the whole frame; remove the second long island table with cups in the background, behind him there is only the plain kitchen wall, the window and shelves. On the table in front of him lies only a single plain white bowl of steaming soup; remove the saucer, the spoon, the cup and anything else from the table. And change the light: it is the grey rainy day of the whole chapter, an overcast sky and rain streaks on the window glass, soft cool diffuse grey daylight in the kitchen, no warm golden sunlight, no sunbeams, no orange glow. {NOTEXT}
- avoid: 0.12 0.15 0.70 0.80
- kuni: 0.70 0.22
- papik: 0.30 0.35

### soup_eat
Reader wave w6 D: «Он ест. Медленно.» stood over soup_stare, where his hands lie on the table and the soup is untouched.
- gen: edit soup_stare
- time: day
- prompt: {EDIT_STYLE} Keep the grey rainy overcast light, the kitchen, the catgirl maid standing beside the table with her arms crossed looking down at him, her face, hair, ears and maid dress, his face, hair, black shirt and the framing exactly as they are. Change only him: he is now eating the soup, slowly: his right hand holds a metal spoon lifted from the bowl towards his mouth, his head slightly lowered over the white bowl of steaming soup, his left forearm resting on the table with the silver wristwatch on his LEFT wrist. {HANDS} {NOTEXT}
- shows: он ест суп ложкой, она стоит рядом со скрещёнными руками
- avoid: 0.12 0.15 0.70 0.80
- kuni: 0.70 0.22
- papik: 0.30 0.35

### one_bowl_clean
- gen: ref, 1216x832
- refs: soup_stare docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Close view at the kitchen table of the first image: exactly ONE wooden table in the whole frame (no second table, no long island table in the background; behind it is only the softly blurred kitchen wall with the sunny window). One white bowl of steaming soup stands in the middle of the table with two spoons in it, one held by his hand (silver steel wristwatch on his LEFT wrist, rolled black sleeve) coming from the left, and one held by her small hand coming from the right, the spoons about to touch. Her hand and her whole arm are completely bare skin from fingertips to shoulder, bare arms, no sleeves, no cuffs, no white band, no fabric on the arm (the sleeveless maid dress of the second image, the white apron strap at the edge). {HANDS} {NOTEXT}
- avoid: 0.25 0.25 0.50 0.50

### one_bowl
- gen: edit one_bowl_clean
- time: day
- prompt: {EDIT_STYLE} Change only the man's left-hand accessory: replace the silver steel wristwatch on his wrist with a very thin, narrow, delicate gold chain bracelet (a simple fine gold chain, NO watch, no dial, no metal strap). Keep everything else exactly the same: the same hand, the same pose, spoons, bowl, table, her bare arm and the whole composition.
- shows: тонкая золотая цепочка вместо часов
- avoid: 0.25 0.25 0.50 0.50

## 5.6б Краска

### oka_behind
Автор: в `oka_inside` он сидит спиной к ходу машины. Здесь оба сзади, с заднего сиденья: Яра за рулём слева, он справа, оба лицом вперёд, дорога в лобовом.
- gen: edit oka_inside
- phone: other
- refs: docs/characters/yara/yara-face.png docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} The first image is the base: keep the cramped old car interior, the dashboard, the phone in its holder lighting up with an incoming call, the fish air-freshener on the mirror, the city traffic through the windscreen and the camera on the back seat exactly as they are. Change only the two people: both sit facing FORWARD in the direction of travel, seen from behind. Yara (second image: black hair in a messy bun, grey coveralls with paint stains) drives on the LEFT, we see the back of her head and her shoulder, her paint-stained hand on the wheel, her face only as a small sliver of profile. The man (third image: dark chestnut-brown undercut hair, black shirt) sits in the passenger seat on the RIGHT, squeezed in, knees up near the dashboard, facing the road; we see the back of his head and his shoulder, his face turned a little to the side in a three-quarter rear view so a bit of his cheek, nose and one eye show; his left hand holds the passenger door shut, gripping the inner handle of the door on his own RIGHT side. Exactly four hands in the whole frame (her two, his two); nobody sits in the back seat, no hand comes in from the edge or from behind the seats. His face and cheek are clean: no bruises, scratches, cuts or red marks anywhere on his skin (reader g6c: a bruise on his cheek). {HANDS} {NOTEXT}
- shows: оба лицом вперёд, со спины; она за рулём слева, он справа держит дверь; телефон на торпеде
- time: day
- avoid: 0.30 0.02 0.40 0.22
- papik: 0.76 0.30
- yara: 0.17 0.32

### oka_behind_map
`oka_behind` до звонка: на телефоне в держателе карта, не входящий вызов (волна 7 D: экран вызова был раньше «вжжж»).
- gen: edit oka_behind
- phone: other
- prompt: {EDIT_STYLE} The first image is the base: keep the car interior, both people, their poses, the traffic and the framing exactly as they are. Change only the screen of the phone in the holder on the dashboard: it shows a simple navigation map with a blue route line on a light street grid, NO incoming call, NO green or red buttons, no caller picture. {HANDS} {NOTEXT}
- shows: оба лицом вперёд, со спины; она за рулём слева, он справа держит дверь; телефон на торпеде
- time: day
- avoid: 0.30 0.02 0.40 0.22
- papik: 0.76 0.30
- yara: 0.17 0.32

### oka_aquarium
«Ока» Яры, расписанная под аквариум (YaraShop.cpp): то, о чём раньше только говорил текст.
- gen: ref, 1216x832
- time: day
- refs: docs/locations/workshop/workshop.webp docs/characters/yara/yara-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Daytime, outside the garage workshop of the first image, grey overcast sky, wet asphalt. A tiny old boxy Soviet microcar (a 1990s VAZ Oka, two doors, very small and square) parked by the open garage door, completely hand-airbrushed as an aquarium: deep blue-green water gradient, bright tropical fish on the bonnet, green seaweed rising from the sills, a big orange octopus spread over the driver's door, little bubbles up the roof. Yara (the girl of the second image, paint on her hands) leans on the open driver's door with a grin, car keys on one finger. {PAPIK} (the man of the third image) stands in front of the car staring at it in disbelief, a hand at the back of his neck. {HANDS} {NOTEXT}
- avoid: 0.30 0.02 0.40 0.25
- papik: 0.81 0.20
- yara: 0.63 0.27

### oka_inside
- gen: ref, 1216x832
- phone: other
- time: day
- refs: oka_aquarium docs/characters/yara/yara-face.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Inside the tiny cramped car of the first image, seen from the back seat between the two front seats, daytime city traffic through the windscreen. Yara (the girl of the second image) drives on the LEFT, relaxed, one paint-stained hand on the wheel. {PAPIK} (the man of the third image) is squeezed into the passenger seat on the RIGHT, knees up near the dashboard, holding the passenger door shut with one hand. Between them on the dashboard a phone in a cheap holder lights up with an incoming call (a plain glowing screen with a round avatar, no readable text). Old worn interior, an air-freshener fish hanging from the mirror. {HANDS} {NOTEXT}
- avoid: 0.30 0.02 0.40 0.22
- papik: 0.75 0.22
- yara: 0.20 0.33

### paint_shop
Магазин красок дяди Валеры. На пробковой доске у двери объявление «сдаётся бокс» с язычками: оттуда «всё-таки» Яры в гл. 8 (ch7/Workshop.cpp).
- gen: ref, 1216x832
- phone: none
- time: none
- refs: docs/characters/yara/yara-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} A small cluttered paint and spray-can shop, warm yellow light, floor-to-ceiling shelves of aerosol cans in every colour, tins of primer, rolls of masking tape. Behind a scratched wooden counter on the RIGHT stands the owner, a heavy-set man in his sixties with a big grey moustache and a stained canvas apron, reading glasses on his forehead. In front of the counter Yara (the girl of the first image) leans on it, and {PAPIK} (the man of the second image) stands beside her with a canvas bag over his shoulder, the corner of a sketchbook sticking out of it. On the LEFT wall by the door a cork board with paper ads; one ad with a row of tear-off phone tabs at the bottom, two tabs already torn off. {HANDS} {NOTEXT}
- avoid: 0.25 0.02 0.50 0.20; 0.27 0.18 0.10 0.17; 0.29 0.24 0.09 0.14; 0.46 0.35 0.09 0.16; 0.48 0.42 0.07 0.10; 0.74 0.28 0.11 0.17
- papik: 0.34 0.31
- yara: 0.53 0.47

### kamori_phone
5.6б: он показывает Яре портрет Камори — фото холста у себя на телефоне. Магазин, а не кабинет особняка (волна 1 D).
- gen: ref, 1216x832
- time: none
- refs: paint_shop 02_world/02_workshop/portrait_study docs/characters/kamori/kamori-face.png docs/characters/yara/yara-face.png
- prompt: New panel for the same anime manga. {STYLE} Inside exactly the paint shop of the first image (warm yellow light, the shelves of spray cans out of focus behind). Over the scratched wooden counter a man's hand (black rolled sleeve, silver steel wristwatch on his LEFT wrist) holds a modern black smartphone towards the viewer; on its screen, filling the screen, a photo of the unfinished airbrush portrait on the easel from the second image: the woman of the third image (short asymmetrical ash-white hair with one long side lock, amber eyes, thin scar across the bridge of the nose, dark grey headset), half of the canvas still bare. On the right Yara (the girl of the fourth image: black hair in a messy bun, grey work overall) leans in over the counter and looks at the phone with a critical squint, one finger pointing at the portrait's collar. The photo on the phone is the only picture of the portrait in the frame. {HANDS} {NOTEXT} {IPHONE}
- shows: телефон с фото портрета; Яра тычет в воротник
- avoid: 0.25 0.10 0.70 0.70; 0.64 0.15 0.13 0.22
- yara: 0.71 0.30
- kamori: 0.42 0.25

### tab_tear
«Яра отрывает язычок от объявления «Сдаётся бокс, 20 м²». Прячет в карман.»
- gen: ref, 1216x832
- phone: none
- time: none
- refs: paint_shop docs/characters/yara/yara-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up at the cork board by the door of exactly the paint shop of the first image: a paper ad covered only with wavy pen squiggles, NO letters, NO words, nothing readable anywhere, not even a title and a row of tear-off phone tabs at the bottom, two tabs already missing. Yara's hand (the girl of the second image, paint-stained fingers, grey work overall sleeve) is tearing off one more tab with her thumb and finger, quickly, glancing over her shoulder; her face in profile at the right edge, a little guilty. Warm yellow shop light. {HANDS} {NOTEXT}
- shows: язычок отрывается
- avoid: 0.20 0.10 0.45 0.70
- yara: 0.90 0.30

### sketch_doodle
5.5, у кассы, пока дядя Валера ищет грунт: от скуки он водит карандашом в карманном скетчбуке из сумки. Посев блокнота
перед «а ты чё рисуешь вообще?» (автор 2026-11-29: блокнот и набросок Куни появлялись из ниоткуда). На свежей странице
только первые линии: уши и изгиб хвоста; готовый набросок (`sketch_kuni`) открывается лишь в ветке «Показать набросок».
- gen: edit sketch_kuni
- time: none
- purpose: показать, что у него есть скетчбук и он рисует по привычке, не раскрыв рисунок
- has: тот же прилавок и руки, что в `sketch_kuni`; сумка с краешком скетчбука была на `paint_shop`
- prompt: {EDIT_STYLE} The same wooden shop counter and the same man's hands of the first image, the same shelves of spray cans blurred behind. Now the small sketchbook lies open flat on the counter on a FRESH, almost blank page; his left hand holds the page down, his right hand holds a short pencil mid-stroke. On the blank page only a few first loose pencil lines: two small triangular cat ears and one long curving S-stroke of a tail, nothing else, no face, no figure, no maid dress. Graphite smudges on his fingertips and the side of his palm. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.40 0.25
- hair: hidden

### sketch_kuni_pencil
Исходный рисунок Куни в лавке (до 2026-11-30), который автор любит: база для `sketch_kuni`, где поправлен хват левой руки.
- frozen: the drawing the author loves, kept as the base of the grip edit (author 2026-11-30)
- gen: ref, 1216x832
- time: none
- refs: docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Close-up over a wooden shop counter: a man's two hands (and NO other hands) hold open a small sketchbook, thumbs on the page edges. On the page a loose quick pencil sketch of the catgirl maid of the first image, drawn mid-turn, the long tail swinging in a strong S-curve with motion lines; graphite smudges on the paper and on his fingertips. Shelves of spray cans blurred behind. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.40 0.25
- hair: hidden
- outfit: hidden

### sketch_kuni
Рисунок Куни в лавке, готовый. Хват (автор 2026-11-30): левая рука держит блокнот снизу, ладонь за задней обложкой, виден только большой палец вдоль переплёта; плашмя на левой странице так скетчбук не держат.
- gen: edit sketch_kuni_pencil
- prompt: {EDIT_STYLE} The first image is the base: keep the sketchbook, its open pages, the pencil drawing of the catgirl maid on the right page EXACTLY as it is (her pose, the grey pencil tail with its motion lines, the smudges; the drawing is not coloured), the man's right hand, the counter, the shelves and the light exactly as they are. Change only his LEFT hand: it no longer lies flat on the left page. It holds the sketchbook from BELOW: the palm and the four fingers are behind the back cover, out of sight; only the left THUMB shows, lying along the spine down the middle gutter, from the bottom edge up, pressing the pages open. The left page is now free, only its graphite smudges. Exactly two hands. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.40 0.25
- time: none
- hair: hidden
- outfit: hidden

### kuni_sniff
Дома после магазина: она нюхает его рукав. Ревность, которую он не видит.
- gen: ref, 832x1216
- world: house
- refs: docs/locations/mansion/hall.webp docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The mansion hall of the first image in the evening, warm candle light. {KUNI} (the girl of the second image) stands very close to {PAPIK} (the man of the third image, in his BLACK shirt, only his arm and side in the frame on the right, the black sleeve rolled up, a faint blue paint smudge on the cuff). Her maid dress has SHORT PUFFED SLEEVES with a white frill at the hem (not sleeveless), bare forearms. She lifts his forearm with both hands to her face and sniffs his sleeve like a cat, her nose touching the fabric, eyes narrowed and suspicious, ears flattened back, her blue tail puffed up and stiff behind her. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.96 0.20; 0.40 0.30 0.20 0.17; 0.84 0.00 0.16 0.12
- kuni: 0.50 0.36
- time: evening
- papik: 0.93 0.06

### kuni_sniff_twitch
Тот же кадр, «суп остыл, между прочим»: она злится, хвост дёргается (линии движения вместо подписи).
- gen: edit kuni_sniff
- world: house
- time: evening
- refs: docs/characters/kuni/kuni-maid.png
- prompt: Edit this anime manga panel. Keep EVERYTHING exactly as it is: the same framing, the same characters, poses, faces, hair colours, clothes, the hall, the light and the art style. Change only her long blue cat tail on the left: it is lashing angrily, the tip flicked sharply sideways with a fainter ghost afterimage of the tip where it was a moment ago, and thin black manga motion lines on top: two or three short curved arcs beside the tip tracing the whip of the swing and a few short twitch strokes around it, like an angry cat. The tail fur slightly bristled. {NOTEXT}
- shows: хвост дёргается с линиями движения
- avoid: 0.02 0.02 0.96 0.20; 0.40 0.30 0.20 0.17; 0.84 0.00 0.16 0.12
- kuni: 0.50 0.36
- papik: 0.93 0.06

### workshop_yara
- gen: ref, 1216x832
- time: day
- refs: docs/locations/workshop/workshop.webp docs/characters/yara/yara-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same garage workshop from the first image, cold fluorescent light: the car hood on its paint stand in the middle, Irina's long workbench on the left, and on the right Yara's table with a helmet on a stand, the lamp on its bracket and the stencil board. Yara (the girl of the second image) sits at her table with the helmet in front of her, an airbrush in hand. {PAPIK} (the man from the third image) stands next to her leaning on the table, looking at the helmet. The helmet is blue metallic. {HANDS} {NOTEXT}
- avoid: 0.50 0.20 0.45 0.60
- papik: 0.62 0.30
- yara: 0.76 0.42

### irina_look_old
Прошлая версия `irina_look` (в `art/base/02_world/04_care/`), с рамкой по краю: исходник правки.
- gen: ref, 1216x832
- refs: docs/characters/irina/irina-face.png docs/characters/irina/irina-full.png docs/locations/workshop/workshop.webp
- prompt: New panel for the same anime manga. {STYLE} Irina — exactly the woman from the first two images, same face: {IRINA}; {IRINA_WORK}. She stands in the same workshop from the third image, arms crossed, looking at the viewer with a sharp, sceptical, slightly amused wry half-smile. The long workbench with airbrushes behind her. {NOTEXT}

### irina_look
Без белой рамки по краю (волна 1 D: «белая полоса над артом Ирины»).
- gen: edit irina_look_old
- time: day
- prompt: {EDIT_STYLE} The first image is the base: keep Irina, her face, hair, pose, coveralls and the whole workshop exactly as they are. Change only this: remove the thin light grey and white border frame that runs around all four edges of the picture; the workshop scene continues right up to every edge of the image (the ceiling beams and lamps at the top, the floor at the bottom, the walls at the sides), full bleed, no frame, no margin. {NOTEXT}
- avoid: 0.58 0.05 0.30 0.70; 0.64 0.12 0.15 0.24
- irina: 0.71 0.25

### bench_tape
- gen: ref, 1216x832
- time: none
- refs: docs/locations/workshop/workshop.webp docs/characters/yara/yara-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up on the car hood on its paint stand in the same workshop from the first image: two pairs of hands lay a strip of yellow masking tape along the hood's edge — a man's hands (bare forearms, black shirt sleeves rolled up, graphite on the fingertips) press the tape down, a girl's hands (Yara from the second image: paint on her fingers, a few silver rings) hold the roll and guide the line. Faces out of frame. A small airbrush lies on the hood. {HANDS} {NOTEXT}
- hair: hidden
- outfit: hidden

### bench_line
- gen: ref, 1216x832
- time: day
- refs: docs/locations/workshop/workshop.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Extreme close-up in the same workshop from the first image: a single man's hand (black shirt sleeve rolled up, bare forearm, graphite on the fingertips — the man from the second image) holds a small airbrush and draws one thin straight blue line along the masked car hood; the hand is slightly tense, a faint mist of paint. No bracelet, no watch, no rings, no jewelry on the wrist. No other hands in the frame, no faces. {HANDS} {NOTEXT}
- hair: hidden
- outfit: hidden

### bench_thermos
- gen: ref, 1216x832
- time: none
- refs: docs/locations/workshop/workshop.webp docs/characters/yara/yara-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same garage workshop from the first image, evening fluorescent light. Yara (the girl of the second image) and {PAPIK} (the man from the third image) sit side by side on two low stools in front of the half-masked car hood, looking at the hood, not at each other. Yara holds a steel thermos; he holds its cap, steam rising from the tea in it. Masking tape on the hood edge. Calm, quiet. {HANDS} {NOTEXT}
- papik: 0.70 0.38
- yara: 0.42 0.38

### bench_line_wave
5.6б «Нет цены»: он глянул на телефон, линия ушла волной. Серый грунт из магазина «всё показывает»; Ctrl+Z нет.
- gen: edit bench_line
- time: day
- prompt: {EDIT_STYLE} Change only the painted blue line on the hood: it starts thin and straight at the lower left, and then in the middle, right where the airbrush is now, it jerks into a clear wobbly wave — two uneven bumps, as if the hand flinched — and continues uneven. The bumps are obvious at a glance. The bare hood surface around the masking tape is now flat matte medium-grey primer (not silver), so the blue line stands out on the grey. Keep the hand, the airbrush, the masking tape and the background exactly. {HANDS} {NOTEXT}
- shows: волна на линии; серый грунт
- hair: hidden
- outfit: hidden

## 5.8 Дочь

### blanket
- gen: ref, 1216x832
- refs: docs/locations/mansion/bedroom_bed.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} LATE EVENING: behind the windows it is already dark, deep blue dusk with rain streaks and not a trace of daylight, the room is lit only by warm candles and a small bedside lamp. The camera, the framing and the layout are exactly those of the bedroom in the first image (same camera position from the door looking north-west): the four-poster bed with the burgundy canopy on the left with its head to the west wall, the two tall windows with dark red curtains at the back, the leather armchair, the framed landscape on the right wall; do not move or mirror anything. {PAPIK} (second image) lies in the bed under the burgundy cover in a plain dark grey t-shirt, drowsy, one eye half open, his head on the pillow. {KUNI} (third image) stands at the side of the bed in the foreground leaning over him, tucking the blanket under his shoulder with both hands and straightening the pillow, a glass of water on the nightstand, motherly and careful. Chaste. {HANDS} {NOTEXT}
- time: evening
- avoid: 0.05 0.35 0.55 0.60
- papik: 0.16 0.68
- kuni: 0.47 0.30

### bedroom_door
- gen: ref, 1216x832
- refs: docs/locations/mansion/bedroom_bed_reverse.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Night in the bedroom, use the reverse camera and doorway layout of the first image: from inside the room toward the open door, with the catgirl maid from the second image just leaving, seen small from behind, the tip of her blue tail disappearing behind the door; the bed is empty. Keep the four-poster bed, dark walnut posts, burgundy canopy, olive-green damask wallpaper and white paneled wainscoting as in the reference. The east wall has the gilded landscape; no window behind it. North-wall windows may show dark rainy night if visible from this angle. A small bedside candle and quiet corridor spill. Do not mirror the room or add openings. {NOTEXT}
- avoid: 0.00 0.30 0.20 0.60
- time: night

### blanket_bed
Автор: на `blanket` кровать кончается на середине кадра, а матрас с ним тянется дальше под Куню. Здесь кадр с нуля по комнате `bedroom_door_bed`: та же кровать с балдахином на том же месте, он целиком внутри её рамы (голова на подушке у изголовья, ноги до столбиков изножья), она стоит рядом с кроватью, на полу у её длинного бока, и подтыкает одеяло.
- gen: edit door_light
- refs: docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base (the canon of his bed): keep the bedroom, the four-poster DOUBLE bed, the man lying in it, the camera and the framing exactly as they are. Change only this: it is evening, the white door at the left edge is closed and the wedge of corridor light is gone; the candle on the nightstand by the headboard is lit and gives warm light, the rainy windows are dark blue. The man (face of the third image, plain dark grey t-shirt) lies a little lower on his pillow, drowsy, one eye half open. The catgirl maid of the second image (black maid dress with white apron, short puffed sleeves with a white frill, bare forearms, black thigh-high stockings, long blue tail, petite) stands on the floor beside the bed at its near long side, just in front of the mattress (not on it), between the man and the near foot post; she leans over him and tucks the blanket in at his shoulder with both hands. A glass of water on the nightstand. Motherly and careful, chaste. Exactly two people. SCALE: the bed stays the wide DOUBLE bed of the first image, exactly its size and place; the man keeps exactly his size and place in it (he takes less than half of the bed's width, his head on the pillow at the headboard, his feet well before the foot posts). She is a petite girl to scale with him and the bed: standing, her head is below the top of the bed posts. {HANDS} {NOTEXT}
- shows: он целиком на кровати под одеялом, внутри рамы с балдахином; она стоит рядом с кроватью и подтыкает одеяло
- time: evening
- avoid: 0.08 0.55 0.15 0.20; 0.38 0.38 0.14 0.55
- papik: 0.16 0.68
- kuni: 0.45 0.46

### blanket_kuni_face
«…ты мне как дочь.» — её лицо крупно над кроватью (волна 8 D: оба читателя не видели её реакции, она в тени к нам боком).
- gen: ref, 1216x832
- refs: blanket_bed docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. Keep exactly the soft painterly anime art style, line work, warm candlelight and colour palette of the first image. The same evening bedroom of the first image: a close-up of the catgirl maid (the face of the second image, the outfit of the third: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, bright blue eyes, a black choker with a small golden bell, white frilled maid headband, short puffed black sleeves with a small white frill) leaning over the bed, her face and shoulders filling the right half of the frame, lit warm from below by the candle on the nightstand, a dark red canopy curtain and a dark blue rainy window behind her. Her hands still hold the edge of the blanket at the bottom of the frame. She has just heard a sleepy word that stung: she freezes, her eyes wide and glistening, looking down at him (off frame, lower left), a faint blush, her lips slightly parted, her cat ears turned back. Only her in the frame. {HANDS} {NOTEXT}
- time: evening
- avoid: 0.50 0.10 0.35 0.50
- papik: 0.12 0.86
- kuni: 0.68 0.32

### kuni_answer_open
«А кто тогда?» (02_world/04_care/Daughter.cpp whoThen): она открывает рот, чтобы ответить. Вместо плашки «Она открывает рот.» (автор 2026-12-01: показывай, а не narrate). Немая узкая панель.
- gen: edit blanket_kuni_face
- refs: docs/characters/kuni/kuni-face.png
- time: evening
- prompt: {EDIT_STYLE} The first image is the base: keep the evening bedroom, the candle, the curtains, the rainy window, the sleeping man at the lower left, the framing, the catgirl's hair (dark navy-blue with lighter sky-blue ends, exactly this colour), ears, headband, choker with the bell, maid dress, hands on the blanket and her pose exactly as they are. Change ONLY her face: she has just been asked a question and is about to answer. Her lips are parted a little more, as if drawing a short breath to say one word, the first sound almost there. Her eyes, still wet with drying tears on the lashes, are wide and looking down at him, hopeful and scared at once; her cat ears turn forward, listening. No sweat drop. {NOTEXT}
- shows: она приоткрыла рот, чтобы ответить
- kuni: 0.68 0.32

### kuni_answer_shut
Следующий миг после `kuni_answer_open`: передумала, рот закрыт. Вместо плашки «Закрывает.». Немая узкая панель.
- gen: edit blanket_kuni_face
- refs: docs/characters/kuni/kuni-face.png
- time: evening
- prompt: {EDIT_STYLE} The first image is the base: keep the evening bedroom, the candle, the curtains, the rainy window, the sleeping man at the lower left, the framing, the catgirl's hair (dark navy-blue with lighter sky-blue ends, exactly this colour), ears, headband, choker with the bell, maid dress, hands on the blanket and her pose exactly as they are. Change ONLY her face: she has decided not to say it. Her lips are pressed firmly shut in a small straight line, the corners slightly down; her eyes, drying tears on the lashes, are lowered and looking a little aside, away from him; her cat ears fold back and down; a faint blush. Holding the word back. No sweat drop. {NOTEXT}
- shows: она закрыла рот, не ответила
- kuni: 0.68 0.32

### choker_hand
«А кто тогда?» при близости (02_world/04_care/Daughter.cpp whoThen): она молча берёт его руку и кладёт себе на шею, на чокер, под колокольчик. Вместо `choker_neck` (утренняя кухня, застёгивает со спины — не тот кадр). Выбран автором из трёх вариантов.
- gen: ref, 1216x832
- time: evening
- refs: blanket_kuni_face docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-face.png
- prompt: New panel for the same anime manga. Keep exactly the soft painterly anime art style, line work, warm candlelight and colour palette of the first image: the same evening bedroom, the candle on the nightstand, a dark red canopy curtain and a dark blue rainy window behind. The catgirl maid is exactly the girl of the first and second images (long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, bright blue eyes with drying tears on her lashes, a black choker with a small golden bell at the FRONT of her throat, white frilled maid headband, black maid dress with short puffed black sleeves with a small white frill, bare forearms, white frilled apron). The man in bed is the man of the fourth image (dark chestnut-brown hair, brown eyes, plain dark grey t-shirt), lying under the dark red blanket. Close-up of her, face, neck and shoulders in the middle of the frame, leaning over the bed: she has taken his hand (it comes in from the lower left edge, his bare forearm in the grey t-shirt sleeve) and with both her hands she presses his open palm flat to the side of her throat, his fingers lying on the black choker right UNDER the small golden bell, the bell just above his index finger, clearly visible. She looks straight down at him (off frame, lower left), eyes wide and wet, a faint blush, lips closed, cat ears up, calm and determined. The upper right and the lower left corners are quiet dark background. Silent, tender, serious, not a joke. Exactly two people. {HANDS} {NOTEXT}
- avoid: 0.46 0.12 0.24 0.36; 0.42 0.52 0.32 0.34
- kuni: 0.58 0.30
- shows: рука на чокере под колокольчиком

### bedroom_door_bed
Автор: на `bedroom_door` кровать пустая, а она уходит от него. Здесь он спит в кровати под одеялом, как на `blanket_bed`.
- gen: edit door_light
- refs: docs/locations/mansion/bedroom_bed_reverse.webp docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base (the canon of his bed): keep the bedroom, the four-poster DOUBLE bed, the man in it, the half-open white door at the left edge with the wedge of warm corridor light, the camera and the framing exactly as they are. Change only this: the man now lies asleep, his head sunk on the pillow, eyes closed, one arm on top of the blanket. In the gap of the half-open door, small and backlit by the warm corridor light, the catgirl maid of the second image (black maid dress, white apron, cat ears, long blue hair and tail) is leaving the room, seen from behind, one hand on the door edge. SCALE: the bed stays the wide DOUBLE bed of the first image, exactly its size and place; the man keeps exactly his size and place in it (he takes less than half of the bed's width, his head on the pillow at the headboard, his feet well before the foot posts). {NOTEXT}
- shows: он спит в кровати; она уходит в дверь
- avoid: 0.00 0.40 0.12 0.55; 0.13 0.55 0.14 0.18
- time: night
- papik: 0.19 0.65
- kuni: 0.05 0.50

### door_light
«Она уходит. Но дверь оставляет открытой.» / «Из коридора полоса тёплого света. Он долго на неё смотрит.»
- gen: edit bedroom_door
- refs: blanket docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base: keep the dark bedroom, the four-poster bed, the windows with the dark red curtains, the camera and the framing exactly as they are. Change only this: the catgirl at the door on the left is gone. The white door at the left edge stands clearly half open, and through the gap a bright, clearly visible, sharp-edged wedge of warm yellow corridor light falls into the dark room: across the dark floor and the rug, reaching the foot of the bed and climbing onto the dark red blanket. The light is the brightest thing in the picture: a long golden trapezoid on the floor starting at the door gap, like a spotlight beam, unmistakable at a glance. The rest of the room stays dark blue night, the candle by the bed is out. In the bed, under the dark red blanket, lies the young man of the second image (grey t-shirt, dark chestnut-brown hair, the face of the third image), propped on his pillow, awake, looking at the strip of light and the empty doorway. {NOTEXT}
- shows: полоса света из двери; он смотрит на неё; её нет
- frozen: the double-bed canon in docs/locations/mansion/bedroom_bed.webp (Papik to scale); use it for the bed and the reverse reference for the doorway camera
- time: night
- avoid: 0.00 0.30 0.20 0.60
- papik: 0.22 0.60

## 5.9 Ника

### awake_night
5.9: «Не спится» без плашки (автор 2026-11-27: «нарратив на отъебись, покажи а не пиши»): он в кровати той же ночью, после «дочь», глаза открыты, потолок.
- gen: edit bedroom_door_bed
- refs: sketch_kuni
- prompt: {EDIT_STYLE} The first image is the base (the canon of his bed): keep the bedroom, the four-poster DOUBLE bed, the camera and the framing exactly as they are. Change only this: the white door at the left edge is now closed, no warm light wedge, the room is dark and lit only by the cold blue moonlight from the windows, the catgirl is gone. The man lies on his back in the bed with his eyes wide open, staring at the canopy above him, one hand under his head, the blanket pulled to his chest; a thin cold glow of a phone on the nightstand lights the side of his face. Small manga sweat-free tired look, no text. SCALE: the bed stays the wide DOUBLE bed of the first image, exactly its size and place; the man keeps exactly his size and place in it (he takes less than half of the bed's width, his head on the pillow at the headboard, his feet well before the foot posts). On the blanket right by his hand on his chest lies the small black pocket sketchbook of the second image, open, its pages tilted up toward the camera, the same cold phone glow on them: on the right page exactly the loose pencil sketch of the catgirl maid from the second image (mid-turn, the long tail in a strong S-curve), clearly recognisable even this small. No hands on it, exactly one sketchbook. {NOTEXT} {IPHONE}
- shows: он лежит с открытыми глазами, дверь закрыта, ночь; на одеяле у руки раскрытый скетчбук с наброском Куни (второй показ после 02_world/02_workshop/study_sketchbook, автор 2026-11-30)
- time: night
- avoid: 0.13 0.55 0.14 0.18
- papik: 0.19 0.65

### awake_sketch
Ночь перед кружком (`02_world/04_care/YaraShop.cpp` nightBefore): он дорисовывает Куню, рисунок НАПОЛОВИНУ готов, между наброском гл. 4 (`02_world/02_workshop/study_draw_kamori`) и готовым `sketch_kuni` в лавке (автор 2026-11-30). Его глазами, как `sketch_kuni` в магазине: он лежит в кровати и держит раскрытый скетчбук над лицом, в руке карандаш. На груди блокнот у моделей выходил ненатурально (плакат, висит в воздухе), а так рисунок смотрит прямо в камеру.
- gen: edit sketch_kuni
- refs: awake_night
- prompt: {EDIT_STYLE} The first image is the base: keep the man's two hands (the left one holds the book from behind, palm hidden behind the back cover, only the thumb over the page edge; nothing lies flat on the left page), the small black pocket sketchbook, its open pages and the catgirl maid drawing on the right page where they are, the same pose mid-turn and the long tail in a strong S-curve; the drawing stays large and fully visible. Change the drawing: it is HALF-FINISHED, between a rough draft and the finished sketch: her face, eyes and hair outline already drawn in clean confident lines, the hair only half hatched, the apron and the skirt frill drawn on one side while the other side is still loose construction strokes, faint guide lines and an oval of the first draft still showing through around the body, the tail outlined but without its motion lines yet, shading only begun on one side. Change this too: the camera is now his eyes as he lies on his back in bed at night and holds the open sketchbook up above his face with both hands; his right hand also holds a short pencil between its fingers, its tip near the edge of the drawing. The shop counter, the shelves and the lamp are gone: behind the sketchbook is the dark wooden canopy of the four-poster bed of the second image seen from below, with its dark red drapes, and at the bottom edge the dark red blanket over his chest; the short grey t-shirt sleeves show at his wrists' end of the frame. Night: the only light is the cold bluish glow of a phone lying on the blanket off the bottom edge (not visible; {IPHONE}) and faint blue moonlight; the pages glow pale in it. Exactly two hands, exactly one sketchbook. {HANDS} {NOTEXT}
- shows: его глазами: ночью в кровати держит над собой раскрытый скетчбук с наброском Куни, карандаш в руке
- time: night
- hair: hidden
- outfit: hidden

### night_eyes_closed
5.9, страница «не спится» перед звонком Ники (автор 2026-11-30): после наброска он кладёт блокнот и пытается уснуть. База ночных кадров страницы: кровать, тумбочка, свет.
- gen: ref, 1344x756
- refs: awake_night docs/characters/owner/papik-dream-face.png sketch_kuni
- prompt: New panel for the same anime manga. {STYLE} A wide horizontal close shot at night from the side of the bed, in exactly the dark bedroom of the first image (the dark red blanket, the white pillow, the dark wooden four-poster headboard, cold blue moonlight from the rainy window behind). The young man of the second image (dark chestnut-brown hair with an undercut, a plain grey t-shirt) lies on his back, his head on the pillow in the left half of the picture, eyes CLOSED, trying to sleep, the blanket pulled to his chest, both arms under the blanket. At the left edge a small dark wooden nightstand: on it lies the SHUT small black pocket sketchbook of the third image with a pencil on top, and next to it a phone lying face down ({IPHONE}). Quiet, dim, blue. {NOTEXT}
- shows: он лежит с закрытыми глазами, скетчбук закрыт на тумбочке, ночь
- time: night
- papik: 0.32 0.42

### night_sketch_aside
5.9: он откладывает блокнот на тумбочку, прежде чем закрыть глаза.
- gen: edit night_eyes_closed
- prompt: {EDIT_STYLE} The first image is the base: keep the bedroom, the bed, the nightstand, the light, the camera and the framing exactly as they are. Change only this: his eyes are half-closed and tired, his right arm comes out from under the blanket and stretches to the nightstand at the left edge, his hand laying the shut small black sketchbook down on it, the pencil still on top; the phone lies face down next to it. {HANDS} {NOTEXT} {IPHONE}
- shows: он кладёт закрытый скетчбук на тумбочку
- time: night
- papik: 0.32 0.42

### night_toss
5.9: вторая попытка уснуть: он ворочается.
- gen: edit night_eyes_closed
- prompt: {EDIT_STYLE} The first image is the base: keep the bedroom, the bed, the nightstand with the shut sketchbook and the phone, the light, the camera and the framing exactly as they are. Change only this: he has turned onto his side facing the camera, eyes squeezed shut, brows knitted in frustration, one arm hugging the pillow pulled half over his head, the blanket twisted and kicked half off; a few short thin black manga motion lines around him from the tossing and turning. {HANDS} {NOTEXT} {IPHONE}
- shows: ворочается на боку, глаза зажмурены, одеяло скомкано
- time: night
- papik: 0.32 0.45

### night_eyes_open
5.9: сдался: снова на спине, глаза открыты, в потолок. «Не спится» показано, а не сказано.
- gen: edit night_eyes_closed
- prompt: {EDIT_STYLE} The first image is the base: keep the bedroom, the bed, the nightstand with the shut sketchbook and the phone, the light, the camera, the framing and the man's position on his back exactly as they are. Change only this: his eyes are now wide OPEN, staring up at the canopy, tired and resigned, faint dark circles under them, the blanket a little rumpled. {NOTEXT} {IPHONE}
- shows: на спине, глаза открыты, смотрит в полог
- time: night
- papik: 0.32 0.42

### nika_call
- gen: ref, 1216x832
- time: night
- refs: docs/characters/nika/nika-face.png docs/locations/mansion/study.webp
- prompt: New panel for the same anime manga. {STYLE} A video call as it looks on a laptop screen: the whole frame is the call window showing Nika (the woman from the first image: messy dark ash-brown bob with blunt bangs, grey-green eyes, silver ear ring, faded dark-green hoodie, black headphones on her neck) in her cramped dorm room, a shelf behind her and a mug with a chipped handle on the desk, a cool evening lamp. She is smirking, one eyebrow raised, sharply testing him. No interface frame, no buttons, no text. {NOTEXT}
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45

### nika_call_laugh
Её лицо следует за репликой (автор: «на созвонах у Ники одна картинка, одно выражение»): смех — «ну ты и чёрт», ведро, скример.
- gen: edit nika_call
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same cramped dorm room, the same lamp, the shelf, the hoodie and the headphones, the same framing. Change only her face and head: Nika (the woman of the second image) is laughing out loud, eyes squeezed half shut with laughter, mouth open in a wide honest grin, head tipped slightly back and to the side, one hand half covering her mouth, shoulders shaking. {HANDS} {NOTEXT}
- time: night
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45

### nika_call_soft
Тёплое, тихое лицо: «…ты запомнил», «…ты заметил», «приезжай как-нибудь».
- gen: edit nika_call
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same cramped dorm room, the same lamp, the shelf, the hoodie and the headphones, the same framing. Change only her face: Nika (the woman of the second image) no longer smirks; she looks into the camera softly and a little shyly, eyebrows relaxed and slightly raised, a small quiet genuine smile, a faint blush, eyes warm and a bit surprised, as if someone has noticed something she did on purpose. {NOTEXT}
- time: night
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45

### nika_call_skeptic
Скепсис без улыбки: «…Савельев», «ну хоть честно», «а кто, кот?».
- gen: edit nika_call
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same cramped dorm room, the same lamp, the shelf, the hoodie and the headphones, the same framing. Change only her face and head: Nika (the woman of the second image) gives the camera a flat unimpressed look: half-lidded eyes, one eyebrow lowered, mouth a straight line pulled to one side, no smile at all, chin resting on her fist, head tilted. {HANDS} {NOTEXT}
- time: night
- avoid: 0.25 0.10 0.50 0.70; 0.38 0.18 0.24 0.44
- nika: 0.50 0.45

### nika_dorm
Ника не одной головой (волна 3 D: «4 страницы одной головой на экране»): вся она в общаге, видно её саму.
- gen: edit nika_call
- refs: docs/characters/nika/nika-full.png docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The first image is the base: the same video call window, the same cramped dorm room, the same lamp, the shelf and the mug with the chipped handle. Change only this: the camera is further back, so we see all of Nika (the woman of the second and third images: messy dark ash-brown bob with blunt bangs, grey-green eyes, silver ear ring, faded dark-green oversized hoodie, black headphones on her neck, baggy grey jeans): she sits cross-legged on her narrow dorm bed with the laptop on a pillow in front of her, eating dry instant noodles straight from the torn packet, a few crumbs on her hoodie, mismatched socks (one striped, one plain red), laughing at the screen with her mouth half full. A desk lamp, a drawing tablet with a stylus on the blanket. {HANDS} {NOTEXT}
- shows: сухая лапша из пачки; носки разные
- time: night
- avoid: 0.45 0.10 0.30 0.55
- nika: 0.57 0.25

### kuni_plaid_door
5.9: «Куня в дверях с пледом в руках. Замерла.» Ночь, кабинет, он на созвоне с Никой.
- gen: ref, 1216x832
- refs: 02_world/05_second_week/laptop_night docs/characters/kuni/kuni-maid.png docs/locations/mansion/study.webp
- prompt: New panel for the same anime manga. {STYLE} Night in exactly the study of the first image, lit only by the cold glow of the laptop: the camera looks from the desk towards the open study door. In the doorway stands {KUNI} (the girl of the second image) holding a folded soft beige plaid blanket against her chest in both arms, she has stopped dead on the threshold, ears up, eyes wide, the bell on her choker held still. Warm dim corridor light behind her. {HANDS} {NOTEXT}
- has: plaid
- time: night
- avoid: 0.28 0.20 0.20 0.70; 0.44 0.20 0.13 0.25; 0.48 0.30 0.05 0.08
- kuni: 0.51 0.35

### mei_profile_night
Ночная пара `02_world/05_second_week/mei_profile`: фото Мэй на его телефоне, вокруг ночь (на фото её день).
- gen: edit 02_world/05_second_week/mei_profile
- prompt: {EDIT_STYLE} The first image is the base: the same hand holding the same phone, the same photo of the woman on its screen unchanged and bright, the same living room, the same framing. Change only the time of day: it is late at night now. The windows show a dark blue night sky, no daylight anywhere; the room is lit only by a dim cold blue moonlight from the window and warm low lamp or sconce light, deep soft shadows, the colours darker and cooler. Only the room around the phone changes, not the photo on the screen. {HANDS} {NOTEXT} {IPHONE}
- time: night
- screen: 0.36 0.37 0.285 0.265
- avoid: 0.28 0.16 0.44 0.66

### study_empty_morning
The study the morning after the potion night: the pile is NOT here, it lies at the study door, where she undressed (inv3 Potion; author 2026-11-15: «форма была сложенной у двери кабинета»).
- gen: edit study_choker
- time: morning
- prompt: {EDIT_STYLE} Change only one thing: remove the folded maid uniform, the white frilled headband and the black choker with the golden bell from the top of the dark wooden cabinet on the right; the cabinet top is bare except for the brass Oracle automaton standing on it, unchanged. Everything else stays exactly the same: the study, the bookcase, the empty armchair, the globe, the desk with the laptop and the green lamp, the chair, the arched windows with rain, the grey morning light, the composition. {NOTEXT}
- shows: пустой кабинет утром, рубашки на кресле нет, на комоде только Оракул
- avoid: 0.30 0.30 0.40 0.40

## Крупные планы (story/tests/art/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### blanket_bed_close
Крупный план `blanket_bed` для 02_world/04_care/Daughter.cpp:17, 02_world/04_care/Daughter.cpp:21: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup blanket_bed 0.0207 0.2158 0.5886 0.6882
- time: evening
- avoid: 0.101 0.486 0.255 0.291; 0.610 0.239 0.238 0.761
- papik: 0.237 0.674
- kuni: 0.729 0.355
- prompt: the same as the first image.

### door_hall_close
Крупный план `door_hall` для 03_memory/02_locked/Key.cpp:77: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup 03_memory/02_locked/door_hall 0.5182 0.3519 0.4818 0.3961
- time: day
- avoid: 0.066 0.000 0.623 1.000
- kuni: 0.253 0.248
- prompt: the same as the first image.

### kuni_plaid_door_close_raw
Крупный план `kuni_plaid_door` (zoom общего плана был мозаикой, story/tests/art/ArtDensityTest.cpp); основа для `kuni_plaid_door_close`: тут платье без рукавов, не канон.
- gen: closeup kuni_plaid_door 0.2554 0.1508 0.5090 0.4185
- time: night
- prompt: the same as the first image.

### kuni_plaid_door_close
02_world/04_care/Nika.cpp:136: Куня замерла в дверях с пледом. Рукава по канону (автор 2026-11-30: «Куня не по канону»): `kuni_plaid_door_close_raw` в платье без рукавов.
- gen: edit kuni_plaid_door_close_raw
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- time: night
- has: plaid
- avoid: 0.048 0.118 0.393 0.882
- kuni: 0.225 0.428
- prompt: {EDIT_STYLE} The first image is the base: keep the study at night, the bookshelves, the open door with the warm corridor light, the window, the framing, the catgirl's face, frozen wide-eyed expression, hair (dark navy-blue with lighter sky-blue ends, exactly this colour), ears, headband, choker with the bell, tail, the plaid blanket and her pose exactly as they are. Change ONLY her dress to match the maid uniform of the second image: short puffy BLACK sleeves reaching the middle of the upper arm, each with a white frill at the edge, the black dress bodice under the white frilled apron; her forearms, wrists and hands stay bare, no cuffs. {NOTEXT}
- shows: Куня в дверях, замерла, плед в руках, короткие пышные рукава

### kuni_plaid_look_down
5.9, ветка «Это не я»: он соврал Нике, и Куня в дверях опускает глаза на плед. Плашку «Куня опускает глаза на плед.» заменяет картинка (автор 2026-11-30).
- gen: edit kuni_plaid_door_close
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- time: night
- has: plaid
- prompt: {EDIT_STYLE} The first image is the base: keep the study at night, the bookshelves, the open door with the warm corridor light, the window, the framing, the catgirl's hair (dark navy-blue with lighter sky-blue ends, exactly this colour), ears, headband, maid dress with the short puffy black sleeves and white frills, choker with the bell, tail and the plaid blanket in her arms exactly as they are. Change only her head and face: she has lowered her head and her eyes look down at the plaid blanket in her arms, eyelids half lowered, her ears drooping slightly back, her mouth a small closed line, a quiet hurt look; her face still visible. {NOTEXT}
- shows: Куня в дверях опустила глаза на плед, уши чуть прижаты
- avoid: 0.30 0.20 0.36 0.80
- kuni: 0.51 0.40

### kuni_plaid_exhale
5.9, ветка «Да, извини. Уснул»: он её прикрыл, она выдыхает. Плашку «Куня выдыхает. Беззвучно. Колокольчик — тоже.» заменяет картинка (автор 2026-11-30): плед в одной руке, двумя пальцами другой она держит колокольчик, чтобы не звякнул, глаза прикрыты, облачко выдоха.
- gen: edit kuni_plaid_door_close
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The first image is the base: keep the dark study doorway at night, the warm dim corridor light behind her, the camera, the framing, the catgirl's face, her dark navy-blue hair (not teal, not lighter), her ears and her maid uniform exactly as they are. Change only this: the folded soft beige plaid blanket is now held against her chest by ONE arm; with the thumb and index finger of her other hand she pinches the small golden bell on her black choker, holding it still so it does not ring. Her eyes are softly closed, her shoulders dropped, relief: a quiet silent exhale, a small white manga breath puff at her parted lips. Her uniform exactly as in the second image: short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs. Exactly two hands. {HANDS} {NOTEXT}
- shows: выдыхает с облегчением, двумя пальцами держит колокольчик, плед в одной руке
- has: plaid
- time: night
- kuni: 0.53 0.35

### oka_behind_close
Крупный план `oka_behind` для 02_world/04_care/YaraShop.cpp:187: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup oka_behind 0.3936 0.2667 0.2129 0.4667
- time: day
- prompt: the same as the first image.

### paint_shop_fingers
5.5 «Ерунда», «но рисуешь. пальцы в графите.»: другой ракурс у прилавка, Яра повернулась к нему и смотрит на его пальцы.
`paint_shop` с тем же кадром стоял тут третью страницу подряд (story/tests/layout/RepeatedFrameTest.cpp).
- gen: edit paint_shop
- refs: docs/characters/yara/yara-face.png docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} New camera on the same paint shop of the first image, the same two people in the same clothes: a closer side shot along the wooden counter, shelves of spray cans behind them, warm yellow light; the old owner is out of the frame. On the LEFT the man (dark chestnut-brown hair with the undercut, brown eyes, black shirt, canvas bag on his shoulder) looks down and a little away, embarrassed, his right hand half raised in front of his chest: his fingertips and the side of his palm are smudged dark grey with pencil graphite. On the RIGHT Yara (black hair in a messy bun, the grey work jacket) has turned from the counter to him, her elbow still on it, and looks at his graphite-smudged fingers with a sly, curious half smile. Both faces are clearly visible. {NOTEXT}
- time: none
- papik: 0.30 0.28
- yara: 0.68 0.32

### paint_shop_close
Крупный план `paint_shop` для 02_world/04_care/YaraShop.cpp:49: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup paint_shop 0.2840 0.1954 0.2322 0.5090
- time: none
- avoid: 0.000 0.000 1.000 0.048
- papik: 0.198 0.107
- yara: 0.844 0.402
- prompt: the same as the first image.

### plates_close
Крупный план `plates` для 02_world/04_care/Burnout.cpp:52: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup plates 0.4894 0.7291 0.1841 0.2018
- time: day
- avoid: 0.000 0.000 1.000 0.104
- prompt: the same as the first image.

## Нужно нарисовать (v3, 2026-11-09)

Сцена переписана под v3 (`04n-invisible.md`): зелье её собственное, из кармана фартука, Оракула в кабинете нет (он заперт).
Старые `oracle`, `oracle_close`, `drawer` остались в репо, но код их больше не показывает. Новых картинок пока нет
(баланс OpenRouter кончился): в коде они объявлены в `images/Inv3.h`, а на их местах стоят заглушки (панель-«тон» без
картинки или ближайший готовый кадр). Рисовать так же, через `gen: ref` с референсами персонажей и мест.

### door_stack_morning
ch5 Morning: the same pile at the same study door, found in the morning (author 2026-11-15: «форма была сложенной у двери кабинета»).
- gen: edit 02_world/03_interlude3/door_stack
- time: morning
- prompt: {EDIT_STYLE} The same corridor, the same study door, the same folded pile of clothes with the black velvet choker and the small golden bell on top, the same pair of shoes next to it, the same framing. Change only the light: it is now a grey rainy morning; soft cold grey daylight from the window fills the corridor; there is NO strip of warm light under the study door any more, the lamps are off. {NOTEXT}
- shows: утро, сложенная форма и чокер у двери кабинета
- avoid: 0.33 0.72 0.42 0.20

### door_stack_morning_taken
ch5 Morning, later: he has taken the choker, the folded uniform stays at the door.
- gen: edit door_stack_morning
- time: morning
- prompt: {EDIT_STYLE} Keep everything exactly as it is: the corridor, the study door, the grey morning light, the folded pile of clothes, the shoes, the framing. Change only this: the black velvet choker with the golden bell is gone from the top of the pile; the folded white apron lies on top, nothing on it. {NOTEXT}
- shows: утро, сложенная форма у двери кабинета, чокера уже нет (он его забрал)
- avoid: 0.33 0.72 0.42 0.20
