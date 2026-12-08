# Арт: 03_memory/04_edge

Картинки: `data/img/03_memory/04_edge/`, сцены: `story/src/story/03_memory/04_edge/`, список id: `story/src/story/03_memory/04_edge/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `edge.md`, `inv1.md`, `inv4.md`, `prologue.md`.

Из `edge.md`:

Смешанная глава (`docs/chapters/05n-edge.md`): VN-части Куни (лупхол) и манга-части папика (его хороший день)
нарезаны друг между другом. Сцены — `story/src/story/03_memory/04_edge/`. Формат — `docs/art/README.md`.

**Нового почти нет** (так задумано): фоны особняка, детская, пустые лица и Оракул берутся из готового арта
(`ch1`, `inv1`, `inv4`, `prologue`), глитчи делает движок (`Fx::SHAKE`, `Fx::GLITCH`) и img2img поверх тех же картинок.

кадры подключены (см. «Где что стоит» в конце).
Одежда Куни — короткие рукава-фонарики с белой оборкой, предплечья голые, без манжет.

Из `inv1.md`:

Первая ночь после гл. 1. Дом спит: свечи погашены, **лунные полосы на паркете** из окон, свет её телефона и тёплые
лампочки Оракула. Можно холоднее, чем в главе, но не синий IRL (`docs/locations/mansion/README.md`, «Свет»). Её хвост в
кадре чаще лица. Она в форме горничной (`kuni-maid.png`) — с утра гл. 1 она в ней при любом выборе `Ch1Maid`.
Формат — `docs/art/README.md`. Картинки: `data/img/03_memory/04_edge/`, вспомогательные — `art/base/03_memory/04_edge/`.

Места — `docs/locations/mansion/`: столовая, кухня, коридор 2-го этажа (зеркало на южной стене), кабинет (Оракул у
южного окна, зеркало у двери), гостиная. Ассистент — `docs/characters/assistant/` (здесь только серое платье, лица нет).

Из `inv4.md`:

POV Куни, ночь после главы 5. Ужас одинаковости, без скримеров: симметрия, ровный белый свет без источника, тишина.
Коридор — ночной (свечи погашены, лунные полосы), детская — белая, без теней. Формат — `docs/art/README.md`.
Картинки: `data/img/03_memory/04_edge/`. Сцены интерлюдии удалены (архив v3); картинки живы, их берёт «На краю контекста» (`Edge*.cpp`), сюжет —
`docs/chapters/05n-second.md`. Вторая — `docs/characters/second/`, Ассистент — `docs/characters/assistant/`.
Фансервис не нужен. Текста и номеров на бирках на картинках нет.

Из `prologue.md`:

Квартира ночью, цветной аниме-арт в холодном свете монитора. Сон (глава 1+) будет в тёплом свете свечей, на контрасте.
Формат файла — в `docs/art/README.md`. Картинки этого файла: `data/img/03_memory/04_edge/`, `art/base/03_memory/04_edge/`.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with short puffed sleeves with a white frill at the shoulders, bare forearms (no cuffs, no long sleeves), a black bow, white frilled apron, white frilled headband, black stockings
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible
- define IRL: New panel for the same anime manga, in the same cold digital anime style as the prologue reference images (clean line art, cool desaturated real-world palette, ordinary modern Russian city, no candles, no mansion). No text, no letters, no interface anywhere.
- define PIRL: the same young man as in the reference sheet: 24, too thin, dark brown hair with an undercut and long bangs swept over his right side of the forehead, BROWN eyes, only faint light shadows under the eyes (a little tired, healthy: NO dark circles, NO heavy eye bags), an open black zip hoodie over a white fitted tank top, dark grey jeans, thin gold chain, silver wristwatch on his LEFT wrist, thin gold bracelet on his RIGHT wrist
- define YARA_DAY: the girl from the Yara references, looking exactly like the girl in docs/characters/yara/yara-edge.png (her face, body and outfit; the same flat matte cel shading): 21, black hair in a messy high bun with loose strands, dark brown calm eyes, faint freckles, no makeup, a small smudge of blue paint on her cheek, fingers stained with blue paint; a plain black sports crop top with thick straps, the light grey zip hoodie tied around her waist by its sleeves, high-waisted loose black cargo trousers, white sneakers, thin silver chain, small silver hoop earrings. She is slim and ordinary, NOT muscular: a soft flat belly with at most a faint hint of muscle, no six-pack, no defined abs; matte skin, no shine, no oil, no glossy highlights, no sweat sheen on her body
- define IRINA: Irina, a 31-year-old woman, exactly the woman of the Irina reference images (docs/characters/irina): dark chestnut-brown hair with the LEFT temple cleanly shaved (a very short buzzed undercut on her left side, the scalp visible, a crisp edge), the rest of the hair swept over to her right side and braided into one long loose braid hanging over her right shoulder down to her chest, no grey hair, no glasses, a small stud earring, brown eyes, straight nose and brows, light shadows under the eyes, a calm wry half-smile
- define NIKA_DAY: the girl from the Nika reference: 22, messy shoulder-length dark ash-brown choppy bob with blunt bangs, now pinned up at the back with a claw clip, loose strands falling; grey-green eyes, sharp straight eyebrows, slight shadows under the eyes, small silver ring in one ear; black over-ear headphones around her neck; in her small Moscow dorm room (a cluttered shelf with books and a mug with a chipped handle, warm string lights, a desk lamp)
- define NIKA_HOODIE: a black oversized hoodie with a small faded cat print on the chest
- define NIKA_TEE: a huge old plain white t-shirt, the wide collar slipping off one bare shoulder, no bra strap visible, her hair still pinned up and a little dishevelled
- define MEI_DAY: the woman from the Mei reference: 25, sleek straight black hair twisted up into a messy bun held with a pencil, a few strands loose, almond dark eyes, light natural makeup, a real warm slightly tired smile, thin gold necklace; an oversized white men's linen shirt with the sleeves rolled up, a yellow tailor's measuring tape around her neck; in her small bright atelier (a dress form, rolls of fabric, a sewing machine, a lamp, a window with the evening lights of Singapore)
- define MEI_JACKET: a dark charcoal-grey men's bomber jacket she sewed herself, too big for her
- define EDIT_STYLE_INV1: Keep the exact same anime art style, colours, lighting, camera angle and composition as the input image. Change only what is asked.
- define KUNI_INV4: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with short puffed sleeves with a white frill at the shoulders, bare forearms (no cuffs, no long sleeves) with a black bow, white frilled apron, white frilled headband, black stockings
- define NURSERY: an enormous white room, a long straight aisle with rows of identical small white cots on both sides vanishing into white fog, perfect symmetry, soft shadowless light from no source, pale grey-white floor
- define MAIDS: grown-up maids identical to the girl from the reference, all with long dark navy-blue hair with sky-blue ends, blue cat ears and a small fang, black maid uniforms with white frilled aprons, curled up asleep like small children in the cots, NO bell on any choker
- define EDIT_STYLE_PROLOGUE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the input image. Change only what is asked.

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
- gen: edit cat_wait
- prompt: {EDIT_STYLE} Keep the corridor, the camera and every door exactly where they are. Change only this: remove the cat completely, the carpet in front of the small door is empty. The small child-height door on the left wall with the chalk sun becomes clearly WHITE: fresh glossy white paint, the palest thing in the corridor, faintly glowing in the moonlight, a little brass knob, the chalk sun drawn on it; it looks newer than everything else, out of place. All the other doors stay the same dark grey-blue as now, in shadow. {NOTEXT}
- time: night

### hall_clock_0314
Часы в холле на 03:14 (E.2, E.4, E.7: «Часы в холле: 03:14»). Правка готовой картинки: на прошлой стрелки показывали ~2:45
(reader review w2 F #6).
- gen: edit 01_meeting/01_rain/hall_clock
- prompt: {EDIT_STYLE} Change only the two hands of the clock so that it shows 3:14 at night. Both hands point to the RIGHT side of the dial, towards the roman numeral III, almost overlapping: the LONG thin minute hand points straight right, very slightly above horizontal, its tip touching the numerals ring just above the III; the SHORT thick hour hand points right and a little DOWN, its tip just below the III, halfway to the IV. No hand points to the left half of the dial, no hand points up at the XII, no hand points down. Everything else stays. {NOTEXT}
- time: night

### hall_clock_0341
Часы в холле на 03:41. Прошлая версия читалась как ~IX и III, не 3:41 (reader review w10 d): стрелки описаны по
положению на циферблате, без «между», которое gemini понимает как «посередине».
- gen: edit hall_clock_0314
- prompt: {EDIT_STYLE} Change only the two hands of the clock so that it shows 3:41 at night; the hands are the same ornate dark hands as now. The LONG thin minute hand points DOWN-LEFT, at the roman numeral VIII (8 o'clock position, about 30 degrees below the horizontal on the left side), its tip reaching the numerals ring right at the VIII, a little past it towards the IX. The SHORT thick hour hand, clearly half as long, points DOWN-RIGHT, at the roman numeral IV (4 o'clock position, about 30 degrees below the horizontal on the right side), stopping just short of the IV, a little above it towards the III. The two hands form a wide shallow V opening downwards, like a frown. No hand points at the IX, at the III, up at the XII or straight down at the VI; no hand is horizontal. Everything else stays exactly the same. {NOTEXT}
- time: night

### paper_real
E.5 «Она пишет бумажку: «я настоящая». Кладёт в Оракул.» (03_memory/04_edge/EdgeLoop.cpp). На `01_meeting/02_interlude1/paper` бумажка пустая (она только
начинает писать), а здесь фраза уже написана (reader review w10 d). Строка — кириллицей «Я настоящая» (латинские каракули читались чужими, автор w24 d); свет — луна (03:14).
- gen: edit 01_meeting/02_interlude1/paper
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

### phone_bed_oldphone
Прежняя `phone_bed` (файл в `art/base/03_memory/04_edge/`): чёлка вместо Dynamic Island; база правки телефона (автор, 2026-12-03: рядом с `phone_bed_swipe` бросалось в глаза).
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/apartment/apartment_morning.webp docs/characters/owner/papik-irl-full.png 00_prologue/ceiling
- prompt: {IRL} Morning, soft grey daylight from the window on the left. First-person view from the bed in the small flat of the first image: his own LEFT hand (silver wristwatch on the wrist) holds a black smartphone upright in the centre of the frame, screen facing the viewer, straight-on, the screen is completely blank, evenly lit plain light grey, nothing on it. Behind the phone, out of focus: the rumpled dark blanket, the desk with two monitors and the PC tower across the room. {HANDS} {IPHONE}
- time: morning
- frozen: the old picture with the notch, kept as the base of the phone edit (author 2026-12-03)

### phone_bed
Утро, его кровать, телефон в руке (E.1). Экран пустой: текст рисует движок.
- gen: edit phone_bed_oldphone
- world: irl
- prompt: {EDIT_STYLE} Change ONLY the top of the phone screen: remove the notch (the black cut-out bar at the top edge) and draw instead a small black Dynamic Island pill a little below the top edge, centred, with thin even bezels all around like an iPhone 15 Pro ({IPHONE}). The screen stays completely blank, evenly lit plain light grey, nothing on it. The same phone size, place and angle, the same hand, watch, bed, desk, monitors, light and framing, everything else exactly as it is. {NOTEXT}
- screen: 0.315 0.215 0.157 0.49
- avoid: 0.30 0.18 0.19 0.56
- time: morning

### phone_bed_swipe
E.1, утро: он смахивает ночные сообщения Ирины вверх, не открывая (в «Кризисе»: «ты на сообщения не отвечаешь»). Экран
пустой, текст рисует движок; палец и линии движения внизу экрана, `screen` — верх, над пальцем.
- purpose: он видел сообщения сестры и смахнул их, не ответив
- gen: edit phone_bed
- world: irl
- time: morning
- prompt: {EDIT_STYLE} The same hand, the same phone, the same bed and room, the same framing and light. Change only the thumb: the thumb of the hand holding the phone now flicks upward across the lower third of the blank screen, mid-swipe. Thin black manga motion lines on top: three or four short upward strokes along the thumb's path and a small curved arc at its tip. The upper two thirds of the screen stay completely blank, evenly lit plain light grey, nothing on it. {HANDS} {NOTEXT} {IPHONE}
- screen: 0.312 0.215 0.163 0.27
- avoid: 0.30 0.17 0.42 0.75

### phone_street
День, улица, телефон в руке (E.3, E.6). Экран пустой.
- gen: ref, 1216x832
- world: irl
- refs: phone_bed 00_prologue/city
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
- refs: docs/characters/owner/papik-irl-out.png docs/characters/nika/nika-face.png 00_prologue/city
- prompt: {IRL} Bright autumn day, an ordinary street of grey panel apartment blocks with yellow birch trees. FRONT view: {PIRL} walks towards the viewer, white earbuds in his ears, laughing, relaxed, alive, holding ONE phone up in one hand at chest height with its screen turned towards the viewer, as if showing the screen to us. The phone screen shows a video call: the girl from the second image ({NIKA_DAY}, wearing {NIKA_HOODIE}) laughing in her dorm room. There is exactly ONE phone and exactly TWO hands in the whole picture, both his; nothing in the foreground, no hands of the viewer. {HANDS} {IPHONE}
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
- refs: 02_world/01_wedding/mei_call docs/characters/owner/papik-irl-full.png 00_prologue/room docs/characters/mei/mei-face.png
- prompt: {IRL} Daytime in the same small flat as in the third image, grey daylight. Third-person view from across the room, nothing in the foreground: no hands, no arms, no phone near the viewer. {PIRL} WITHOUT the hoodie, in a white tank top only, bare arms, sits on the edge of his unmade bed holding ONE phone in landscape in both hands at chest height with its screen turned towards the viewer; that screen shows the warm video-call image of {MEI_DAY} holding up {MEI_JACKET} on a hanger. He smiles shyly. Exactly ONE phone and exactly TWO hands in the whole picture, both his. {HANDS} {IPHONE}
- purpose: лучший день с Мэй: она показывает, чем живёт; ничего не просит
- shows: он на кровати; телефон с Мэй и жакетом
- avoid: 0.02 0.02 0.30 0.25
- he: 0.40 0.30
- time: day

### date_nika_street
- gen: ref, 1216x832
- world: irl
- refs: walk_call_nika docs/characters/owner/papik-irl-out.png
- prompt: {IRL} Late afternoon, low warm sun on grey panel apartment blocks. {PIRL} sits alone on the back of a bench in his courtyard, earbuds in, phone in his hand on his knee, the call just ended, smiling to himself at nothing, the happiest frame of his story. {HANDS} {IPHONE}
- he: 0.50 0.35
- time: day

### date_yara_cafe
- gen: ref, 1216x832
- world: irl
- refs: market_yara docs/characters/owner/papik-irl-out.png
- prompt: {IRL} Late afternoon. A cheap little shawarma cafe in a panel-block district, plastic chairs outside. {PIRL} walks towards it, smiling to himself, a stack of paint cans in a plastic bag in one hand; the girl with the black messy bun from the first image is already sitting at a plastic table, seen small, waving him over with a paint-stained hand. {HANDS}
- he: 0.40 0.35
- time: day

### date_mei_arrivals
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/owner/papik-irl-out.png 00_prologue/city
- prompt: {IRL} Late afternoon. {PIRL} walks down an ordinary street of panel blocks, smiling to himself, looking down at the ONE phone in his hand. Only ONE person in the picture and only his two hands: no hands, arms or second phone in the foreground. A plane crosses the pale sky high above the blocks, leaving a white trail. Light, cheerful. {HANDS} {IPHONE}
- he: 0.45 0.30
- time: day

## Яра: день на барахолке (автор 2026-12-01)

Маршрут YARA, её «физическая» ветка: она касается его, она спортивная (пресс, топ), у них общее — рисование.
Наряд на эту главу свой, личный (автор): чёрный спортивный топ, широкие чёрные карго, светло-серое худи на молнии.
До `yara_unzip` худи застёгнуто, после — завязано рукавами на поясе. Комбинезона в этой главе нет.
Страницы: барахолка и жара → раскрытие, его «…пресс.», коробки падают → Ирина: «ты не знаешь, где Яра?», видеозвонок, «щас
отмажу.» → селфи с ним в кадре: «привет, ир. брат занят.» (отмазывает его перед сестрой; «мной» и «квиты» сняты, автор 2026-12-02) → шаурмичная: рисуют друг друга на салфетках → бокс Валеры, который она ещё не сняла (язычок от объявления у
неё в кармане, `02_world/05_second_week/Workshop.cpp`; снимет в `Workshop.cpp`): «твоя полоска. / маркер по металлу. не сотрёшь.» → домой.
Стон и ладонь на животе убраны (автор 2026-12-02): из тела остаётся одно «пресс», день — про «без Ctrl+Z».

### yara_flea
E.3, первый кадр: барахолка, ряды шлемов и мотозапчастей. Яра ставит ему на стопку ещё одну коробку. Худи застёгнуто.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/yara/yara-face.png docs/characters/yara/yara-full.png docs/characters/owner/papik-irl-out.png docs/characters/yara/yara-edge.png
- prompt: {IRL} Bright warm autumn day, sunny. An open-air flea market: rows of folding tables with old motorcycle helmets, helmet boxes, spare parts, a crowd in the background. the girl from the Yara references (21, black hair in a messy high bun with loose strands, faint freckles, a smudge of blue paint on her cheek, paint-stained fingers, small silver hoop earrings) in a light grey zip hoodie that is FULLY ZIPPED UP to her chin, so nothing under it is visible (no top, no skin of the belly), sleeves pushed up, high-waisted loose black cargo trousers, white sneakers; she puts one more helmet box on top of a tall stack of boxes that {PIRL} carries in both arms; she is suppressing a short laugh, he pretends it is not heavy, the stack hides his chest. {HANDS}
- purpose: начало дня с Ярой: рядом, руками, жарко; худи ещё застёгнуто
- shows: барахолка шлемов; стопка коробок у него; худи застёгнуто
- yara: 0.35 0.25
- papik: 0.62 0.22
- time: day

### yara_hot
Жара: она оттягивает ворот застёгнутого худи и щурится на солнце, на виске пот.
- gen: ref, 1216x832
- world: irl
- refs: yara_flea docs/characters/yara/yara-face.png docs/characters/yara/yara-edge.png
- prompt: {IRL} Medium close-up of the girl from the first image in the same zipped-up light grey hoodie: she pulls the collar away from her neck with two paint-stained fingers and squints up at the bright sun, the small smudge of blue paint on her cheek (two short blue strokes, exactly as on the girl's cheek in the reference images), sweat on her temple and neck, a hot shimmering sunny day, the blurred flea market behind. Heat lines in the air. Only her. {HANDS}
- purpose: причина «всё, мне жарко» видна до реплики
- shows: она тянет ворот худи; солнце; пот
- yara: 0.50 0.35
- time: day

### yara_unzip
Крупно: её рука тянет молнию худи вниз, под ним чёрный топ. Жарко.
- gen: ref, 1216x832
- world: irl
- refs: yara_flea docs/characters/yara/yara-face.png docs/characters/yara/yara-edge.png
- prompt: {IRL} Close-up, the same girl and the same light grey zip hoodie as in the first image: from her chin to her waist. Her paint-stained hand pulls the zipper down in one move, the hoodie falls open and shows the fitted black sports crop top under it. A drop of sweat on her neck, sunlight, blurred flea market behind. Thin black manga motion lines along the zipper. Only her, nobody else. {HANDS}
- purpose: «всё, мне жарко» — движение молнии, раскрытие наряда
- shows: молния вниз; под худи чёрный топ
- time: day

### yara_reveal
Раскрытие после переворота страницы: она завязывает худи рукавами на поясе, топ, пресс, солнце. Снизу, с его роста.
- gen: ref, 832x1216
- world: irl
- refs: yara_flea docs/characters/yara/yara-face.png docs/characters/yara/yara-full.png docs/characters/yara/yara-edge.png
- prompt: {IRL} A tall vertical frame, slightly low camera angle. {YARA_DAY}. She stands in the sunny flea market alley and pulls the knot of the hoodie sleeves tight around her waist with both hands, head tilted, relaxed and confident, not posing for anyone; bright sunlight on her bare shoulders and her bare slim midriff, matte skin. Blurred stalls with helmets behind. Only her. {HANDS}
- purpose: раскрытие наряда: спортивная, пресс; читатель видит то же, что он
- shows: топ; пресс; худи на поясе
- yara: 0.50 0.20
- time: day

### papik_red
Крупно его лицо: красный, взгляд вниз (на её живот), стопка коробок у подбородка.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/owner/papik-irl-out.png yara_flea
- prompt: {IRL} Close-up of the young man from the first image behind the tall stack of helmet boxes he carries (the box edge under his chin), his face bright red, eyes wide and staring DOWN at something in front of him at waist height, mouth slightly open, a bead of sweat; sunny flea market blurred behind. {HANDS}
- purpose: «…пресс.» — его триггер
- shows: красное лицо; взгляд вниз; коробки у подбородка
- papik: 0.50 0.40
- time: day

### boxes_slip
Крупно: его пальцы разжимаются, верхние коробки съезжают со стопки.
- gen: ref, 1216x832
- world: irl
- refs: yara_flea docs/characters/owner/papik-irl-out.png
- prompt: {IRL} Close-up of the young man's hands (silver watch on the LEFT wrist, black hoodie sleeves) holding the bottom of the tall stack of helmet boxes from the first image; his fingers have gone slack, the stack leans and the top two boxes slide off sideways into the air. Thin black manga motion lines along the falling boxes. Sunny flea market blurred. {HANDS}
- purpose: коробки падают из-за того, что он завис
- shows: пальцы разжались; верхние коробки съезжают
- time: day

### boxes_fallen
Коробки лежат у его ног, шлем выкатился; она оглядывается через плечо с ухмылкой.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/yara/yara-edge.png yara_flea docs/characters/owner/papik-irl-out.png
- prompt: {IRL} The sunny flea market alley. {PIRL} stands frozen, red-faced, with empty hands raised awkwardly, the helmet boxes scattered on the ground around his feet, one helmet rolling out of a box, a small dust puff. In the foreground the girl from the first image ({YARA_DAY}) looks back at him over her bare shoulder with a sly smirk, one eyebrow up. {HANDS}
- purpose: «бам» читается: коробки на земле у его ног; «чё завис?»
- shows: коробки у его ног; шлем выкатился; она оглянулась
- yara: 0.25 0.20
- papik: 0.60 0.12
- time: day

### yara_snatch
Ему звонит Ирина (видеозвонок), Яра выхватывает телефон с хитрой ухмылкой.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/yara/yara-edge.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL} The same flea market and the same two people (the girl in the black sports top with the grey hoodie tied at her waist). She snatches the ringing phone out of his hand with a sly grin, holding it up away from him; he reaches after it, surprised. The phone screen faces away from the viewer. {HANDS} {IPHONE}
- purpose: «дай. щас отмажу.»
- shows: она выхватывает его телефон
- yara: 0.30 0.25
- papik: 0.75 0.20
- time: day

### yara_wink
Она держит его телефон как для селфи, на экране Ирина; через плечо подмигивает ему и прижимает палец к губам.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/yara/yara-edge.png docs/characters/irina/irina-face.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL} The sunny flea market. The girl from the first image ({YARA_DAY}) holds a phone at arm's length like for a selfie, the screen turned towards the viewer at an angle: a video call with the woman from the second image ({IRINA}, in burnt-orange work coveralls) who looks puzzled. The girl glances sideways at {PIRL} standing next to her, winks at him and presses a paint-stained finger to her lips, «shh», mischievous; the phone is held only by her own outstretched hand (no third hand, no foreground hand). He has an amused, embarrassed half-smile, one eyebrow raised, like «what are you up to?». {HANDS} {IPHONE}
- purpose: «щас отмажу.» — читатель знает, что дальше розыгрыш
- shows: Ирина на экране; она подмигивает ему, палец у губ
- yara: 0.45 0.20
- papik: 0.75 0.18
- time: day

### yara_cheek
Она за воротник притягивает его в кадр щека к щеке и с ухмылкой говорит в камеру Ирине (вместо стона, автор
2026-12-02: «стон убери»). Касание одно — щека; он красный и окаменел.
- gen: ref, 1216x832
- world: irl
- refs: yara_wink docs/characters/yara/yara-edge.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL} The same sunny flea market, the same two people as in the first image. She holds the phone up at arm's length like for a selfie, its camera on both of them; with her other paint-stained hand she has pulled {PIRL} down into the frame by the collar of his hoodie, so their cheeks touch. She grins straight into the phone camera, smug, one eyebrow up, a cheeky big-sister-friend grin, like announcing news. He is NOT blushing: he plays along, makes «bunny ears» (a V sign, his own plain nails) behind her head and sticks his tongue out at the camera (author 2026-12-02). The phone screen faces away from the viewer. The girl: {YARA_DAY}. Two old men at a helmet stall stare at them. {HANDS} {IPHONE}
- purpose: «привет, ир. брат занят.» — отмазка, кадр договаривает
- shows: щека к щеке; она в камеру; он красный
- yara: 0.59 0.30
- papik: 0.76 0.22
- time: day

### irina_shock
Экран телефона: Ирина застыла с открытым ртом.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/irina/irina-face.png yara_wink
- prompt: {IRL} Close-up of a phone held up in a girl's paint-stained hand, the screen facing the viewer straight-on: a video call with the woman from the first image ({IRINA}, in burnt-orange work coveralls) frozen in shock, mouth wide open, a bite of sandwich halfway to her mouth. Sunny sky behind the phone. {HANDS} {IPHONE}
- purpose: розыгрыш сработал: Ирина в шоке
- shows: Ирина на экране, рот открыт
- time: day

### yara_far
Они смеются вместе, как друзья: по-доброму, без смущения (автор 2026-12-02).
- gen: ref, 1216x832
- world: irl
- refs: yara_cheek docs/characters/owner/papik-irl-out.png
- prompt: {IRL} The same flea market, the same two people. He stands close beside her and laughs together with her like a good old friend, a warm open kind laugh, one hand on his stomach, NOT blushing; she is bent over laughing hard, holding the phone, its screen dark. Two friends simply enjoying the day, no romance, no tension (author 2026-12-02). She wears exactly the same clothes as in the first image: the black sports crop top, the light grey hoodie tied around her waist by its sleeves, loose black cargo trousers, white sneakers. {HANDS} {IPHONE}
- purpose: «теперь она думает, что мы встречаемся.»
- shows: оба смеются рядом
- yara: 0.40 0.22
- papik: 0.68 0.20
- time: day

### shawarma_napkins
Шаурмичная: она двигает ему салфетку и маркер, сама уже держит свой.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/yara/yara-edge.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL} Afternoon. A cheap shawarma kiosk by the market (its sign board is plain and blank, NO letters or words anywhere), a tiny plastic table outside with two shawarmas in paper. The girl ({YARA_DAY}; she wears ONLY the black sports crop top on top: bare shoulders, bare arms, bare midriff; the grey hoodie is NOT on her shoulders, it is knotted around her waist by its sleeves) and {PIRL} sit across the table from each other; she slides a paper napkin and a black marker across the table to him with one hand, holding her own marker and napkin in the other, a challenging grin; he looks at the marker, intrigued. {HANDS}
- purpose: «рисуешь меня. я — тебя.» — общее у них: рисование
- shows: салфетки и маркеры; она двигает ему
- yara: 0.40 0.30
- papik: 0.70 0.28
- time: day

### yara_draws
Она рисует его: сосредоточенная, маркер над салфеткой, взгляд на него поверх руки.
- gen: ref, 1216x832
- world: irl
- refs: shawarma_napkins docs/characters/yara/yara-face.png
- prompt: {IRL} Medium close-up of the girl from the first image at the shawarma table: she draws on a paper napkin with a black marker, fast confident strokes, her eyes up on the viewer (on him), focused, the tip of her tongue at the corner of her mouth, a loose strand over her face. Her bare shoulders, the black sports top. {HANDS}
- purpose: она — художница в деле
- shows: она рисует; смотрит на него
- yara: 0.50 0.30
- time: day

### papik_draws
Он рисует её: взгляд съехал вниз (на её живот), он старательно выводит линию.
- gen: ref, 1216x832
- world: irl
- refs: shawarma_napkins docs/characters/owner/papik-irl-out.png
- prompt: {IRL} Medium close-up of the young man from the first image at the shawarma table drawing on a paper napkin with a black marker, very careful slow strokes; his eyes glance up from the napkin and DOWN, towards the waist of the girl opposite him (out of frame), cheeks pink, utterly concentrated. {HANDS}
- purpose: он рисует её живот старательнее всего
- shows: он рисует; взгляд на её талию
- papik: 0.50 0.30
- time: day

### napkins_close
Крупно две салфетки рядом на столе: её быстрый шарж (он с башней коробок), его тщательный набросок её, где пресс прорисован подробнее всего.
- gen: ref, 1216x832
- world: irl
- refs: shawarma_napkins docs/characters/yara/yara-edge.png
- prompt: {IRL} Top-down close-up of the plastic table: two paper napkins side by side, each with a black marker drawing. LEFT napkin: a fast, loose, funny caricature of a skinny young guy with long bangs staggering under a huge tower of boxes, sweat drops. RIGHT napkin: a careful sketch of a girl with a messy bun in a sports crop top, her face only roughly outlined, but her belly drawn with much more care than the rest (a neat navel, careful soft shading), no abs. Two black markers, a shawarma wrapper. No letters, no signatures. {HANDS}
- purpose: «пузо-то чё так старательно?» — видно, что он рисовал старательнее всего
- shows: две салфетки; её шарж с коробками; его набросок с прорисованным прессом
- time: day

### napkin_pocket
Она смеётся и прячет его салфетку в карман карго.
- gen: ref, 1216x832
- world: irl
- refs: shawarma_napkins docs/characters/yara/yara-edge.png
- prompt: {IRL} The same shawarma table, the same two people. She wears ONLY the black sports crop top on top (bare shoulders, bare arms, bare midriff; the grey hoodie is knotted around her waist, NOT worn). She laughs, folding his napkin drawing and tucking it into the side pocket of her black cargo trousers; he, red-faced, holds her napkin (the caricature) and smiles at it. {HANDS}
- purpose: она оставляет его рисунок себе
- shows: она прячет салфетку в карман; он держит её шарж
- yara: 0.25 0.30
- papik: 0.65 0.28
- time: day

### garage_wide
Ряд гаражей; бокс Валеры: старая облезлая дверь, объявление «сдаётся» с язычками, одного нет. Она ведёт его к двери.
- gen: ref, 1216x832
- world: irl
- refs: garage_mark docs/characters/yara/yara-edge.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL} Afternoon, bright autumn sun. A long row of old metal garages; one of them is the door from the first image: an old weathered grey-green metal garage door with flaking paint and rust streaks, plain, with NO paint strokes, NO graffiti and NO drawings on it; a small white paper notice with a fringe of tear-off phone-number tabs is taped to it at eye level, one tab torn off, the notice is only grey scribbles, nothing readable. The girl ({YARA_DAY}) walks towards it pulling {PIRL} by his hoodie sleeve; he carries two helmet boxes. Seen from a distance, both small in the frame. {HANDS}
- purpose: новое место: бокс Валеры, ещё не её; объявление говорит само (автор: бабл не нужен)
- shows: ряд гаражей; облезлая дверь с объявлением; она тянет его за рукав
- yara: 0.48 0.48
- papik: 0.58 0.42
- time: day

### garage_push
Она ладонью прижимает его спиной к двери гаража.
- gen: ref, 1216x832
- world: irl
- refs: garage_mark docs/characters/yara/yara-edge.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL} Medium shot at the garage door from the first image (an old weathered grey-green metal garage door with flaking paint and rust streaks, plain, with NO paint strokes, NO graffiti and NO drawings on it; a small white paper notice with a fringe of tear-off phone-number tabs is taped to it at eye level, one tab torn off, the notice is only grey scribbles, nothing readable). The girl ({YARA_DAY}) presses her open paint-stained palm flat on the young man's chest and pushes him back against the door, firm, serious, a thick white paint marker in her other hand; {PIRL} is pressed against the door, plainly surprised, eyebrows up, NOT blushing. {HANDS}
- purpose: «стой ровно.» — она снова касается его
- shows: её ладонь на его груди; он у двери
- yara: 0.42 0.25
- papik: 0.63 0.15
- time: day

### garage_mark
Дверь бокса Валеры (старый облезлый металл, объявление с язычками). Он стоит спиной к двери, они обнимаются, она на носочках ведёт маркером черту роста над его головой (автор 2026-12-02: «она стоит слишком далеко»; «обнимаются», а не «вплотную телом» — так gemini рисует).
- gen: ref, 1216x832
- world: irl
- refs: garage_mark docs/characters/yara/yara-edge.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL} Afternoon, bright autumn sun, a row of old garages; the garage door is an old weathered grey-green metal garage door with flaking paint and rust streaks, plain, with NO paint strokes, NO graffiti and NO drawings on it; a small white paper notice with a fringe of tear-off phone-number tabs is taped to it at eye level, one tab torn off, the notice is only grey scribbles, nothing readable. SIDE VIEW, both in profile. {PIRL} stands with his back against the door, arms down, hands EMPTY, standing at attention like a soldier, chin up, a calm confident gaze straight ahead into the distance, no smile, NOT blushing. The girl ({YARA_DAY}) and he are hugging: she stands close in front of him, one arm around his back, her cheek almost at his chest, a warm friendly hug; she is much shorter and stands on her tiptoes, and with her other paint-stained hand, stretched up over his head, she draws a short horizontal white height line on the door with a thick white paint marker right above the top of his head, like marking a child's height. She looks up at the line, focused. Only she holds the marker. Helmet boxes on the ground nearby. {HANDS}
- purpose: «маркер по металлу. не сотрёшь.» — без Ctrl+Z, телом
- shows: облезлая дверь с объявлением; они обнимаются, она на носочках; маркер над его головой
- yara: 0.52 0.20
- papik: 0.64 0.14
- time: day

### garage_stripe
Он отошёл от двери; на двери белая полоска на высоте его макушки. Она закрывает маркер колпачком и улыбается.
- gen: ref, 1216x832
- world: irl
- refs: garage_mark docs/characters/yara/yara-edge.png
- prompt: {IRL} The same garage door (an old weathered grey-green metal garage door with flaking paint and rust streaks, plain, with NO paint strokes, NO graffiti and NO drawings on it; a small white paper notice with a fringe of tear-off phone-number tabs is taped to it at eye level, one tab torn off, the notice is only grey scribbles, nothing readable). On the bare old metal ONE short horizontal white marker line, the only fresh thing on the door, at the height of a man's head stands out. The young man ({PIRL}) has stepped away from the door and looks at the white line with a warm, touched smile; the girl ({YARA_DAY}) caps the white marker with a soft, warm, rare smile, looking at him, not at the line. {HANDS}
- purpose: «твоя полоска. / маркер по металлу. не сотрёшь.» — без Ctrl+Z, первое её на этой двери
- shows: белая полоска на двери; она закрывает маркер
- yara: 0.60 0.25
- papik: 0.38 0.15
- time: day

### walk_home_yara
Он идёт домой один, коробка со шлемом под мышкой, белая краска на пальцах, улыбается.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/owner/papik-irl-out.png 00_prologue/city
- prompt: {IRL} Afternoon. {PIRL} walks alone down an ordinary street of panel blocks with yellow birches, a helmet box under one arm, white marker paint on his fingers, smiling to himself and looking at the ONE phone in his other hand. Only ONE person in the picture. Light, warm. {HANDS} {IPHONE}
- purpose: самый счастливый кадр дня; дальше её сообщение
- shows: он один; коробка со шлемом; краска на пальцах; телефон
- papik: 0.45 0.30
- time: day

## Ника: прогулка по видеосвязи (автор 2026-12-01)

Маршрут NIKA. Она дома в общаге в Москве, он гуляет по своему городу с телефоном. Наряд на эту главу свой:
до «мне жарко» — чёрное худи оверсайз с выцветшим котом, после — огромная старая белая футболка, сползающая с плеча.
Страницы: двор → «мне жарко», камера в потолок, он отворачивается → (переворот) худи с лифчиком на лампе, она
вернулась, он врезается в столб → витрина с бельём, «зайдём?» → она тянется к камере, кадр зависает.

### nika_hot_screen
Его телефон: Ника в чёрном худи красная, обмахивается ладонью.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/nika/nika-face.png walk_call_nika
- prompt: {IRL} Close-up of ONE phone held upright in a young man's hand (silver watch on the LEFT wrist, black hoodie sleeve), the screen facing the viewer straight-on and filling most of the frame; behind it a blurred autumn street of grey panel blocks with yellow birches. The screen shows a full-screen video call: {NIKA_DAY}, wearing {NIKA_HOODIE}; her face flushed and sweaty, she fans herself with one hand, squinting, annoyed by the heat. No interface text. {HANDS} {IPHONE}
- purpose: «всё, мне жарко.» — причина видна
- shows: Ника на экране, красная, обмахивается
- time: day

### nika_ceiling
Его телефон: на экране потолок её комнаты с подвесной лампой (конус на проводе), по краю кадра смазанный рукав худи.
- gen: ref, 1216x832
- world: irl
- refs: nika_hot_screen
- prompt: {IRL} Close-up of ONE phone held upright in a young man's hand (silver watch on the LEFT wrist, black hoodie sleeve), the screen facing the viewer straight-on and filling most of the frame; behind it a blurred autumn street of grey panel blocks with yellow birches. The screen shows a full-screen video call: the phone on her side was put down face up: the screen shows only a plain white dorm room ceiling with a cheap pendant lamp hanging from it on a cord: a bare-bulb lamp under a wide cone-shaped metal shade, the shade hanging free a little below the ceiling, and at the very edge of the screen a motion-blurred black sleeve flying past. Thin black manga motion lines on the screen. We see only the SCREEN side of his phone: no camera lenses, no camera bump anywhere in the picture. No interface text. {HANDS} {IPHONE}
- purpose: она положила телефон, камера смотрит в потолок
- shows: потолок на экране; смазанный рукав
- time: day

### papik_look_away
Улица: он держит телефон на вытянутой руке вбок и отвернулся, зажмурился, красный; бабушка на лавке смотрит.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/owner/papik-irl-out.png 00_prologue/city
- prompt: {IRL} An ordinary autumn courtyard of grey panel blocks with yellow birches. {PIRL} stands holding his phone at arm's length off to the side, its screen turned away from him, while he has turned his head the other way with his eyes squeezed shut, bright red, stiff like a soldier. On a bench nearby an old woman in a headscarf stares at him suspiciously. Only these two people. {HANDS} {IPHONE}
- purpose: «я и не смотрю!» — смешно: на экране всё равно потолок
- shows: он отвернулся, зажмурился; бабушка смотрит
- papik: 0.45 0.25
- time: day

### nika_lamp
Его телефон: на экране подвесная лампа на проводе, на её абажуре-конусе висит чёрное худи с котом, из рукава свисает лямка лифчика.
- gen: ref, 1216x832
- world: irl
- refs: nika_hot_screen nika_ceiling
- prompt: {IRL} Close-up of ONE phone held upright in a young man's hand (silver watch on the LEFT wrist, black hoodie sleeve), the screen facing the viewer straight-on and filling most of the frame; behind it a blurred autumn street of grey panel blocks with yellow birches. The screen shows a full-screen video call: the same white dorm room ceiling and the same pendant lamp on its cord with the same cone-shaped shade as on the second image, but now the black oversized hoodie with the faded cat print was thrown up and hangs caught over the cone shade, draped down on both sides of it, the lamp swinging on its cord, and a thin white bra strap dangles out of one hoodie sleeve. Small swing motion lines. Funny, not explicit. No interface text. {HANDS} {IPHONE}
- purpose: переворот страницы: худи сняла вместе с лифчиком, это видно по лямке; ничего голого
- shows: худи на лампе; лямка лифчика
- time: day

### nika_back
Его телефон: Ника вернулась в кадр в огромной белой футболке, сползшей с плеча, довольная.
- gen: ref, 1216x832
- world: irl
- refs: nika_hot_screen docs/characters/nika/nika-face.png
- prompt: {IRL} Close-up of ONE phone held upright in a young man's hand (silver watch on the LEFT wrist, black hoodie sleeve), the screen facing the viewer straight-on and filling most of the frame; behind it a blurred autumn street of grey panel blocks with yellow birches. The screen shows a full-screen video call: {NIKA_DAY}, now wearing {NIKA_TEE}; she is back in the frame, cooled down, relaxed and pleased with herself, a lazy sardonic half-smile, the frame cut at her collarbones. No interface text. {HANDS} {IPHONE}
- purpose: «вот. лучше.» — тепло, по-домашнему
- shows: она в белой футболке, плечо открыто
- time: day

### pole_bonk
Улица: он идёт, уставившись в телефон, и врезается лбом в фонарный столб.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/owner/papik-irl-out.png 00_prologue/city
- prompt: {IRL} An ordinary autumn street of grey panel blocks with yellow birches. {PIRL} walks staring down into the phone in his hand with a dreamy red face and walks forehead-first into a metal lamp post: a small white impact burst at his forehead, his head snapping back, the phone still in his hand. Thin black manga motion lines. Only him. {HANDS} {IPHONE}
- purpose: он засмотрелся — бум
- shows: лоб в столб; вспышка удара
- papik: 0.45 0.30
- time: day

### pole_after
После столба: он держится за лоб, телефон у груди; из телефона смеётся Ника («смотри под ноги, гид»).
- gen: ref, 832x1216
- world: irl
- refs: docs/characters/owner/papik-irl-out.png pole_bonk
- prompt: {IRL} The same street and the same metal lamp post as in the second image, a moment after the bump. {PIRL} stands next to the lamp post holding his red forehead with one hand, wincing, embarrassed, a big sweat drop; his other hand holds ONE phone at chest height. Phone in his hand: the screen is turned TOWARDS HIM, we see only the back of the phone with its camera bump. Nobody else, no screen visible. {HANDS} {IPHONE}
- purpose: смех Ники звучит из телефона, ему стыдно
- shows: он держится за лоб, телефон спиной к нам
- papik: 0.45 0.25
- time: day

### vitrina_walk
Он идёт по улице и болтает с Никой по фронталке; витрина с бельём у него за спиной, он её не видит.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/owner/papik-irl-out.png 00_prologue/city
- prompt: {IRL} A street of a small Russian town in autumn, a row of shop windows on the ground floor of a panel block. Front three-quarter view: {PIRL} walks towards the viewer along the pavement, relaxed, smiling, talking into his phone held up in one hand at face height in front of him (a video call on the front camera, the screen turned towards his face, we see the back of the phone). Right BEHIND HIM, over his shoulder, a lingerie shop window: three headless white mannequins in lacy lingerie sets (black, red, white), no signs, no letters. He has his back to the window and does not see it at all. Only him. {HANDS} {IPHONE}
- purpose: витрина попала в кадр фронталки у него за спиной; он не при чём
- shows: он идёт и болтает, витрина за спиной
- papik: 0.55 0.30
- time: day

### vitrina_screen
Его телефон: большая Ника хитро придвинулась к экрану; в маленьком окошке его камеры — манекены в белье.
- gen: ref, 1216x832
- world: irl
- refs: nika_hot_screen nika_back vitrina_walk
- prompt: {IRL} Close-up of ONE phone held upright in a young man's hand (silver watch on the LEFT wrist, black hoodie sleeve), the screen facing the viewer straight-on and filling most of the frame; behind it a blurred autumn street of grey panel blocks with yellow birches. The screen shows a full-screen video call: {NIKA_DAY}, wearing {NIKA_TEE}, leans close to her camera with a sly, delighted grin, one eyebrow up; in the small picture-in-picture window in the corner of the screen (his own camera view) the lingerie shop window with the mannequins from the third image is visible. No interface text. {HANDS} {IPHONE}
- purpose: «о. зайдём?» — она видит, куда он навёл камеру
- shows: Ника хитро; в окошке витрина
- time: day

### papik_swing
Он резко отдёргивает телефон от витрины, красный.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/owner/papik-irl-out.png vitrina_walk
- prompt: {IRL} The same street and lingerie shop window as in the second image. {PIRL} jerks the phone away from the window towards the sky in panic, bright red, sweat drops, his other hand raised as if to say no. Thick black manga motion lines along the swinging phone. Only him. {HANDS} {IPHONE}
- purpose: «это не я выбирал!»
- shows: он отдёргивает телефон
- papik: 0.50 0.25
- time: day

### nika_chin
Его телефон: Ника подпёрла щёку рукой, мечтательно-нагло улыбается.
- gen: ref, 1216x832
- world: irl
- refs: nika_hot_screen nika_back
- prompt: {IRL} Close-up of ONE phone held upright in a young man's hand (silver watch on the LEFT wrist, black hoodie sleeve), the screen facing the viewer straight-on and filling most of the frame; behind it a blurred autumn street of grey panel blocks with yellow birches. The screen shows a full-screen video call: {NIKA_DAY}, wearing {NIKA_TEE}, rests her cheek on her hand with a dreamy, cheeky half-smile, looking slightly aside as if imagining something. No interface text. {HANDS} {IPHONE}
- purpose: «чёрное мне бы пошло.» — на грани
- shows: Ника подпёрла щёку
- time: day

### papik_walk_off
Он быстро уходит от витрины, красный, телефон в руке; витрина остаётся позади.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/owner/papik-irl-out.png vitrina_walk
- prompt: {IRL} The same street and the same lingerie shop window as in the second image, now small in the background behind him. {PIRL} strides away from it fast towards the viewer, stiff, bright red, eyes fixed ahead, holding the phone up in front of his face (the screen turned to him, we see the back of the phone). Thin black manga speed lines behind him. Only him. {HANDS} {IPHONE}
- purpose: «никуда мы не заходим»: он уводит её от витрины
- shows: он уходит от витрины
- papik: 0.50 0.25
- time: day

### nika_tease
Его телефон: Ника хитро щурится, палец у подбородка, дразнит.
- gen: ref, 1216x832
- world: irl
- refs: nika_chin docs/characters/nika/nika-face.png
- prompt: {IRL} Close-up of ONE phone held upright in a young man's hand (silver watch on the LEFT wrist, black hoodie sleeve), the screen facing the viewer straight-on and filling most of the frame; behind it a blurred autumn street of grey panel blocks with yellow birches. The screen shows a full-screen video call: {NIKA_DAY}, wearing {NIKA_TEE}, narrows her eyes with a sly, teasing grin, one finger tapping her chin, head tilted, enjoying his panic. No interface text. {HANDS} {IPHONE}
- purpose: «боишься, размер спросят?»
- shows: Ника дразнит
- time: day

### papik_size
Он на ходу, красный, потный, выпаливает лишнее.
- gen: ref, 1216x832
- world: irl
- refs: papik_walk_off docs/characters/owner/papik-irl-out.png
- prompt: {IRL} Medium close-up of the same man on the same street as in the first image: he has stopped, bright red, a big manga sweat drop, eyes wide, mouth open mid-word as if he just blurted out something stupid, the phone in his hand in front of him (the screen turned to him, we see the back of the phone). {HANDS} {IPHONE}
- purpose: «я и размера-то не знаю»
- shows: он ляпнул
- papik: 0.50 0.30
- time: day

### nika_secret
Его телефон: Ника прикрыла рот ладонью, как для секрета, и манит пальцем.
- gen: ref, 1216x832
- world: irl
- refs: nika_chin docs/characters/nika/nika-face.png
- prompt: {IRL} Close-up of ONE phone held upright in a young man's hand (silver watch on the LEFT wrist, black hoodie sleeve), the screen facing the viewer straight-on and filling most of the frame; behind it a blurred autumn street of grey panel blocks with yellow birches. The screen shows a full-screen video call: {NIKA_DAY}, wearing {NIKA_TEE}, leans a little towards her camera, cups one hand beside her mouth as if about to tell a secret, and beckons with a finger of the other hand, eyes glinting, a soft playful smile. No interface text. {HANDS} {IPHONE}
- purpose: «могу сказать. на ушко.» — мост к «ну-ка ближе»
- shows: Ника манит секретом
- time: day

### nika_lean
Его телефон: Ника тянется губами к камере, глаза закрыты.
- gen: ref, 1216x832
- world: irl
- refs: nika_hot_screen nika_back
- prompt: {IRL} Close-up of ONE phone held upright in a young man's hand (silver watch on the LEFT wrist, black hoodie sleeve), the screen facing the viewer straight-on and filling most of the frame; behind it a blurred autumn street of grey panel blocks with yellow birches. The screen shows a full-screen video call: {NIKA_DAY}, wearing {NIKA_TEE}, leans right up to her camera with her eyes closed and her lips pursed as if for a kiss, her face filling the screen, teasing. No interface text. {HANDS} {IPHONE}
- purpose: она дразнится, тянется к камере
- shows: Ника тянется губами
- time: day

### nika_frozen
Его телефон: тот же кадр завис, лицо в квадратиках пикселей, крутится кружок загрузки.
- gen: ref, 1216x832
- world: irl
- refs: nika_lean
- prompt: {IRL} The same close-up of the phone in his hand as in the first image, the same girl with pursed lips and closed eyes on the screen, but the video call has visibly FROZEN and broken: the picture on the screen is torn into big blocky square pixels of compression glitch (large mosaic blocks across her face), colour smears and a horizontal tear line, and a big white circular loading spinner (a ring of dots) sits in the centre of the screen over her face. No interface text, no letters. {HANDS} {IPHONE}
- purpose: связь зависла на поцелуе
- shows: застывший кадр; пиксели; кружок загрузки
- time: day

### papik_kiss
Пока кадр завис, он зажмурился и тянет губы к экрану; прохожая с коляской остолбенела.
- gen: ref, 832x1216
- world: irl
- refs: docs/characters/owner/papik-irl-out.png papik_frozen
- prompt: {IRL} The same street and the same woman with a pram as in the second image. SIDE VIEW, in profile: {PIRL} stands in the middle of the pavement, eyes squeezed shut, bright red, lips puckered in a clear kiss, pressing his lips to the glass screen of the phone he holds in both hands at face height (the screen turned to his face). A few metres behind him the woman with the pram has stopped dead and stares at him, horrified. Small manga sweat drops and a tiny pink heart near his lips. {HANDS} {IPHONE}
- purpose: он поверил, что она тянется поцеловать, и тянется в ответ
- shows: он целует телефон, прохожая в шоке
- papik: 0.50 0.25
- time: day

### papik_frozen
Он застыл посреди тротуара, уставившись в телефон; прохожие обходят его и косятся.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/owner/papik-irl-out.png 00_prologue/city
- prompt: {IRL} An ordinary autumn street of grey panel blocks. {PIRL} stands frozen in the middle of the pavement holding the phone close to his face with both hands, staring at the screen, bright red, mouth slightly open; passers-by walk around him and glance at him strangely, one woman with a pram, one man with a dog. {HANDS} {IPHONE}
- purpose: он завис вместе с кадром
- shows: он застыл; прохожие косятся
- papik: 0.50 0.25
- time: day

### nika_normal
Его телефон: связь вернулась, Ника обычная, недоумевает.
- gen: ref, 1216x832
- world: irl
- refs: nika_hot_screen nika_back
- prompt: {IRL} Close-up of ONE phone held upright in a young man's hand (silver watch on the LEFT wrist, black hoodie sleeve), the screen facing the viewer straight-on and filling most of the frame; behind it a blurred autumn street of grey panel blocks with yellow birches. The screen shows a full-screen video call: {NIKA_DAY}, wearing {NIKA_TEE}, sits back from her camera, normal again, sharp and clear, one eyebrow raised in confusion, a mug with a chipped handle in her hand. No interface text. {HANDS} {IPHONE}
- purpose: «что я пропустила?»
- shows: Ника обычная, с кружкой
- time: day

## Мэй: видеозвонок, подарок (автор 2026-12-01)

Маршрут MEI. Он дома, она в своём ателье в Сингапуре. Наряд на эту главу свой: мужская белая льняная рубашка
оверсайз как рабочая, рукава закатаны, жёлтый сантиметр на шее, пучок, заколотый карандашом. Жакет, который она
дошила, — ему (подарок первой, `mei-rework-direction`): тёмно-серый мужской бомбер. Страницы: «это тебе» → она
примеряет его сама, «пока пахнет мной» → гляделки «кто моргнёт — пишет первым», шёпот «ты красивый», «моргнул!».

### papik_bed_call
Звонок Мэй: он сидит на кровати с телефоном и ждёт сюрприз.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/owner/papik-irl-full.png papik_pillow
- prompt: {IRL} Daytime in the same small grey flat with the same unmade bed as in the second image. {PIRL} WITHOUT the hoodie, in a white tank top, sits cross-legged on the bed holding ONE phone in landscape in both hands, looking at it with a curious, expectant smile. Phone in his hand: the screen is turned TOWARDS HIM, we see only the back of the phone with its camera bump. Only ONE person. {HANDS} {IPHONE}
- purpose: где мы и с кем: он ждёт сюрприз Мэй
- shows: он на кровати с телефоном
- papik: 0.50 0.28
- time: day

### mei_jacket_show
Мэй во весь кадр у себя в ателье показывает бомбер, который сшила ему.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/mei/mei-face.png mei_rules
- prompt: {IRL} Full frame, no phone, no screen frame, no hands of the viewer: {MEI_DAY}, the same woman with the same messy bun with a pencil and the same atelier with the dress form, warm desk lamp and evening window as in the second image. She stands, seen down to her knees, holding up {MEI_JACKET} on a wooden hanger in front of her with both hands towards the viewer, proud and a little shy, a warm smile. Only ONE person.
- purpose: подарок: куртка видна целиком
- shows: Мэй с курткой на вешалке
- mei: 0.55 0.22
- phone: none
- time: day

### papik_me
Он тычет себе в грудь: «мне?..»
- gen: ref, 1216x832
- world: irl
- refs: papik_bed_call docs/characters/owner/papik-irl-full.png
- prompt: {IRL} Medium close-up of the same man in the same white tank top in the same flat as in the first image: he points at his own chest with one finger, eyebrows raised, surprised and touched, a faint blush; the phone in his other hand. Phone in his hand: the screen is turned TOWARDS HIM, we see only the back of the phone with its camera bump. Only ONE person. {HANDS} {IPHONE}
- purpose: подарок ему, он не верит
- shows: он показывает на себя
- papik: 0.50 0.30
- time: day

### mei_tryon
Его телефон: Мэй надевает бомбер на себя, он ей велик, рукава закрывают ладони.
- gen: ref, 1216x832
- world: irl
- refs: mei_rules docs/characters/mei/mei-face.png
- prompt: {IRL} Close-up of ONE phone held in landscape in a young man's two hands (silver watch on the LEFT wrist, bare forearms), the screen facing the viewer straight-on and filling most of the frame; behind it his small grey flat, blurred. The screen shows a full-screen warm video call: the same woman in the same atelier as in the first image puts {MEI_JACKET} on over her white shirt: it is far too big for her, the sleeves hide her hands completely, she holds the sleeve ends up and laughs at the camera. Her hair stays twisted up in the messy bun held with a pencil, exactly as in the first image, NOT loose. No interface text. {HANDS} {IPHONE}
- purpose: «примерю.» — она примеряет его вещь на себя
- shows: бомбер велик; рукава до пальцев
- time: day

### mei_shoulder
Его телефон: ворот бомбера сполз с её плеча, она уткнулась носом в воротник и смотрит в камеру из-под ресниц.
- gen: ref, 1216x832
- world: irl
- refs: mei_tryon docs/characters/mei/mei-face.png
- prompt: {IRL} Close-up of ONE phone held in landscape in a young man's two hands (silver watch on the LEFT wrist, bare forearms), the screen facing the viewer straight-on and filling most of the frame; behind it his small grey flat, blurred. The screen shows a full-screen warm video call: the same woman in the same too-big charcoal bomber jacket: the jacket and the wide white shirt collar have slid off one bare shoulder; she presses her nose into the jacket collar, breathing it in, and looks at the camera from under her lashes, a soft teasing smile. Warm, close, not explicit. We see only the SCREEN side of the phone: no camera lenses, no camera bump anywhere in the picture. Her hair stays twisted up in the messy bun held with a pencil, exactly as in the first image, NOT loose. No interface text. {HANDS} {IPHONE}
- purpose: «пока пахнет мной.» — на грани, на расстоянии
- shows: плечо открыто; нос в воротнике
- time: day

### mei_tease
На экране Мэй в его куртке: воротник до носа, смеётся глазами, тычет в него пальцем.
- gen: ref, 1216x832
- world: irl
- refs: mei_shoulder docs/characters/mei/mei-face.png
- prompt: {IRL} The same close-up of the same phone in the same two hands as in the first image. On the screen the same woman in the same too-big charcoal bomber jacket and the same atelier: she pulls the jacket collar up to her nose and peeks over it with laughing, teasing eyes, pointing one finger at the viewer. Her hair stays in the same messy bun with a pencil. We see only the SCREEN side of the phone. {HANDS} {IPHONE}
- purpose: она видит, что он покраснел
- shows: Мэй в куртке дразнится
- time: day

### papik_pillow
Он на кровати, красный, обнимает подушку, телефон перед собой.
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/owner/papik-irl-full.png 00_prologue/room mei_call_irl
- prompt: {IRL} Daytime in the same small grey flat as in the second image. {PIRL} without the hoodie (white tank top) sits on his unmade bed hugging a pillow to his chest with one arm, the ONE phone in his other hand in front of him, his face bright red, steam puffs from his ears (manga style), speechless. Only ONE person. {HANDS} {IPHONE}
- purpose: он не справился
- shows: он с подушкой, красный
- papik: 0.45 0.30
- time: day

### mei_rules
Его телефон: Мэй, сняв бомбер, подпёрла подбородок кулаками и смотрит в камеру с вызовом.
- gen: ref, 1216x832
- world: irl
- refs: mei_tryon docs/characters/mei/mei-face.png
- prompt: {IRL} Close-up of ONE phone held in landscape in a young man's two hands (silver watch on the LEFT wrist, bare forearms), the screen facing the viewer straight-on and filling most of the frame; behind it his small grey flat, blurred. The screen shows a full-screen warm video call: {MEI_DAY}, the bomber jacket now hanging on the dress form behind her; she rests her chin on both fists close to the camera and stares straight into it with a playful challenge, eyebrows slightly raised. No interface text. {HANDS} {IPHONE}
- purpose: «гляделки. кто моргнёт — пишет первым.»
- shows: Мэй вызывающе смотрит в камеру
- time: day

### papik_stare
Гляделки: он не моргает, глаза слезятся. Крупно; полоса с глазом — его кроп.
- gen: ref, 1216x832
- world: irl
- refs: papik_bed_call docs/characters/owner/papik-irl-full.png
- prompt: {IRL} Close-up of the same man in the same white tank top in the same small grey flat as in the first image, face and shoulders: he stares straight at the phone he holds in both hands low in front of his chest, his BROWN eyes WIDE open, straining not to blink, watering, a bead of sweat on his temple, jaw tense. The same dark brown hair with long bangs. Phone in his hand: the screen is turned TOWARDS HIM, we see only the back of the phone with its camera bump. Only ONE person. {HANDS} {IPHONE}
- purpose: гляделки: он держится
- shows: он смотрит не моргая
- papik: 0.50 0.35
- time: day

### mei_close
Мэй придвинулась к камере: лицо во весь экран. Полоса с глазом — её кроп.
- gen: ref, 1216x832
- world: irl
- refs: mei_rules docs/characters/mei/mei-face.png
- prompt: {IRL} The same close-up of the same phone in the same two hands, the same blurred flat behind, as in the first image. On the screen the same woman with the same messy bun with a pencil, in the same warm lamp light with the same atelier blurred behind her, leans in very close to her camera: her face fills the screen from forehead to chin, eyes half-lidded, a soft knowing smile, lips slightly parted. We see only the SCREEN side of the phone. {HANDS} {IPHONE}
- purpose: шёпот «ты красивый»
- shows: её лицо во весь экран
- time: day

### papik_blink
Он моргнул: зажмурился, вспыхнул.
- gen: ref, 1216x832
- world: irl
- refs: papik_stare
- prompt: {IRL} Exactly the same framing, the same man, the same room and the same phone as in the first image, but now he blinks hard: eyes squeezed shut, face flushing bright red, a manga impact burst of lines around his head. {HANDS} {IPHONE}
- purpose: он проиграл
- shows: он зажмурился
- papik: 0.50 0.35
- time: day

### mei_win
Его телефон: Мэй откинулась назад и смеётся, торжествует, показывает на камеру.
- gen: ref, 1216x832
- world: irl
- refs: mei_rules docs/characters/mei/mei-face.png
- prompt: {IRL} Close-up of ONE phone held in landscape in a young man's two hands (silver watch on the LEFT wrist, bare forearms), the screen facing the viewer straight-on and filling most of the frame; behind it his small grey flat, blurred. The screen shows a full-screen warm video call: {MEI_DAY} leans back from the camera laughing in triumph, pointing at the camera with one finger, the bomber jacket on the dress form behind her. No interface text. {HANDS} {IPHONE}
- purpose: «моргнул!» — значит, первым пишет он
- shows: Мэй смеётся, показывает пальцем
- time: day

### mei_wish
Желание: Мэй натягивает портновский сантиметр между руками.
- gen: ref, 1216x832
- world: irl
- refs: mei_rules docs/characters/mei/mei-face.png
- prompt: {IRL} The same close-up of the same phone in the same two hands as in the first image, and behind the phone the same blurred small grey flat as in the first image (indoors, NOT a street). On the screen the same woman in the same white shirt and the same atelier, the jacket on the dress form behind her: she leans back with a sly smile and holds her yellow tailor's measuring tape stretched tight between her two hands towards the camera. Same messy bun with a pencil. We see only the SCREEN side of the phone. {HANDS} {IPHONE}
- purpose: желание: «сниму с тебя мерки»
- shows: Мэй с сантиметром
- time: day

### papik_gulp
Он сглатывает: «к-какие мерки?»
- gen: ref, 1216x832
- world: irl
- refs: papik_stare
- prompt: {IRL} Exactly the same framing, the same man, the same room and the same phone as in the first image, but now he gulps nervously, bright red, eyes darting sideways, a big manga sweat drop on his temple. {HANDS} {IPHONE}
- purpose: он понял, о чём она
- shows: он красный, сглатывает
- papik: 0.50 0.35
- time: day

### mei_wink
Мэй подмигивает, сантиметр у губ: «все.»
- gen: ref, 1216x832
- world: irl
- refs: mei_wish docs/characters/mei/mei-face.png
- prompt: {IRL} The same close-up of the same phone in the same two hands as in the first image, and behind the phone the same blurred small grey flat as in the first image (indoors, NOT a street). On the screen the same woman, closer to her camera: she winks, holding the end of the yellow measuring tape to her smiling lips like a finger saying "shh". Same messy bun with a pencil. We see only the SCREEN side of the phone. {HANDS} {IPHONE}
- purpose: шёпот «все.»
- shows: Мэй подмигивает с сантиметром
- time: day

### papik_fall
Он падает спиной на кровать, телефон на груди, красный, счастливо смотрит в потолок.
- gen: ref, 1216x832
- world: irl
- refs: papik_bed_call docs/characters/owner/papik-irl-full.png
- prompt: {IRL} The same small grey flat and the same unmade bed as in the first image, seen from above: {PIRL} WITHOUT the hoodie, in the white tank top, lies flat on his back on the bed, arms spread, the ONE phone face down on his chest, his face bright red, a dazed happy smile, staring at the ceiling, small manga steam puffs. Only ONE person. {HANDS} {IPHONE}
- purpose: он не справился, но счастлив
- shows: он лежит на кровати
- papik: 0.50 0.40
- time: day

## Один: день в одиночку (автор 2026-12-06)

Маршрут ALONE: все три девушки холодные, никто не пишет первым, и он впервые выходит гулять один. Не жалкий день, а
тихий хороший: кофе навынос, двор, берёзы, фото неба. Город тот же, что у Ники и Яры (панельки, жёлтые берёзы,
`walk_call_nika`), Папик IRL в своём уличном (`owner/papik-irl-out.png`), белые беспроводные наушники. Кадры — цепочкой:
каждый следующий от предыдущего.

### alone_out
E.3, ALONE: он выходит из подъезда во двор, щурится на солнце. «когда я последний раз просто так выходил?»
- purpose: он вышел один, просто так, и ему нормально
- shows: он один; подъезд за спиной; солнце; наушники
- gen: ref, 1216x832
- world: irl
- refs: walk_call_nika docs/characters/owner/papik-irl-out.png
- prompt: {IRL} Bright autumn morning in the same district of grey panel apartment blocks with yellow birch trees as in the first image (only its style and buildings, NOT its street view). Three-quarter view from the side of the yard: on the LEFT half of the frame the wall of his panel block with its entrance (podyezd): a metal entrance door under a small concrete canopy, two concrete steps; the heavy door is swinging shut behind him. {PIRL} has just come down the steps, standing on the asphalt right of the door, alone, hands in the pockets of his open hoodie, white wireless earbuds in his ears, face tilted up to the sun, eyes squinting against the light, a small calm half-smile. On the right: the sunny yard, a birch, a bench, yellow leaves on the asphalt. Only ONE person in the picture, nothing in the foreground. {HANDS}
- he: 0.69 0.28
- avoid: 0.62 0.20 0.14 0.22
- time: morning

### alone_coffee
E.3, ALONE: кофе навынос в окошке ларька во дворе; первый глоток. «…а вкусный.»
- purpose: маленькая радость дня: кофе не из банки
- shows: стаканчик кофе у него в руке; окошко ларька
- needs: alone_out
- gen: ref, 1216x832
- world: irl
- refs: alone_out docs/characters/owner/papik-irl-out.png
- prompt: {IRL} The same autumn morning, the same yard and panel blocks with yellow birches as in the first image, the same young man in the same clothes and earbuds. Medium shot: he stands at the small open service window of a little white coffee kiosk at the edge of the yard, holding a paper takeaway cup with a plastic lid in his RIGHT hand, taking the first careful sip, eyes half-closed, pleasantly surprised. Inside the kiosk window only a dark counter and a coffee machine, no people visible. Thin wisps of steam from the cup. Only ONE person in the picture. {HANDS}
- he: 0.71 0.26
- avoid: 0.56 0.14 0.24 0.30
- time: morning

### alone_birches
E.6, ALONE: он идёт по аллее берёз со стаканчиком, листья падают, смотрит вверх. Немая панель.
- purpose: тихий хороший день: идёт без цели, и это хорошо
- shows: он один; аллея берёз; падающие листья; стаканчик
- needs: alone_coffee
- gen: ref, 1216x832
- world: irl
- refs: alone_coffee docs/characters/owner/papik-irl-out.png
- prompt: {IRL} Midday, bright sun. A long path between two rows of tall yellow birch trees between the same grey panel blocks as in the first image. Wide shot from behind and a little to the side: the same young man in the same clothes and earbuds walks slowly and alone along the path, the same paper coffee cup in his RIGHT hand, his head tilted back, looking up at the golden leaves; a few yellow leaves fall around him. Calm, airy, lots of sky. Only ONE person in the picture. {HANDS}
- he: 0.72 0.38
- avoid: 0.66 0.30 0.12 0.16
- time: day

### alone_bench
E.6, ALONE: он сидит на спинке лавочки во дворе и смотрит фото неба, которое снял; улыбается. Самый счастливый кадр
его дня, дальше черновик Куне.
- purpose: день удался; хочется кому-то показать
- shows: он один на лавочке; телефон в руке; пустой стаканчик рядом
- needs: alone_birches
- gen: ref, 1216x832
- world: irl
- refs: alone_birches docs/characters/owner/papik-irl-out.png
- prompt: {IRL} Afternoon, low warm sun, the same yard of grey panel blocks with yellow birches as in the first image. The same young man in the same clothes and white wireless earbuds sits alone on the backrest of a wooden bench, feet on the seat, looking down at the ONE phone in his LEFT hand with a quiet, content smile; the empty paper coffee cup stands on the bench beside him. The phone's back is towards the viewer. Only ONE person in the picture, nothing in the foreground. {HANDS} {IPHONE}
- he: 0.77 0.17
- avoid: 0.57 0.08 0.15 0.26
- time: day

## Манга: вечер и диспетчер задач

### pc_hot
Рука на корпусе, кот рядом на полу (E.8); пока вместо неё `prologue_fans`.
- gen: ref, 1216x832
- time: night
- refs: fans 00_prologue/cat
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
- refs: docs/locations/apartment/apartment.webp docs/characters/owner/papik-irl-out.png 00_prologue/cat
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
- refs: 00_prologue/face docs/characters/owner/papik.png
- prompt: {IRL} Night, close-up of the face of the same young man as in the references, lit only by the cold blue monitor from the front, still in the open black hoodie over the white tank top. He has stopped breathing: one hand pressed over his mouth, eyes wide and wet, the reflection of scrolling lines of text in his brown eyes. Not crying loudly, the quiet moment of understanding that it was his fault. {HANDS}
- purpose: раскаяние: он сверяет её лог со своим днём
- shows: рука у рта; мокрые глаза; строки в зрачках
- avoid: 0.02 0.02 0.28 0.30; 0.70 0.70 0.28 0.28
- time: night
- papik: 0.55 0.4

### remorse_floor_oldphone
Прежняя `remorse_floor` (файл в `art/base/03_memory/04_edge/`): телефон не по канону (квадратный блок с двумя камерами (11/12)); база правки телефона (автор, 2026-11-22).
- gen: ref, 1216x832
- refs: home_door docs/characters/owner/papik-irl-out.png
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
Прежняя `remorse_floor_laptop` (файл в `art/base/03_memory/04_edge/`): телефон не по канону (блок с двумя камерами (11/12)); база правки телефона (автор, 2026-11-22).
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
Прежняя `remorse_laptop_code` (файл в `art/base/03_memory/04_edge/`): телефон не по канону (блок с двумя камерами (11/12)); база правки телефона (автор, 2026-11-22).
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
- refs: 01_meeting/01_rain/kitchen_maid docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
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
E.7 «Одна из пустых садится и говорит это ей. Потом следующая… Потом все»: те же кроватки, что `03_memory/04_edge/sleeping_maids`, но
спящие сели (кадр с ними, `EdgeTest` требует спящих в каждом кадре детской).
- gen: edit sleeping_maids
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
- refs: kuni_sprite_scared nursery_sitting docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} A close-up of the face of the catgirl maid from the first image, centred in the frame, her head filling most of the image height from the white frilled headband to the chin: big wet bright blue eyes wide open, tears running down her flushed cheeks, eyebrows raised and pulled together, a frightened face, blue cat ears pressed back, long dark navy hair; the black choker with its small golden bell just visible at the bottom edge. Behind her, soft and out of focus, the pale white room with rows of white cots from the second image. {NOTEXT}
- avoid: 0.30 0.05 0.40 0.80
- kuni: 0.50 0.40

**Диспетчер задач и логи** (E.9) рисует движок: `screen()` на `prologue_monitor`, терминал. Картинок нет.

## Изуродованные двойники (`kuni_twin_1..8`, рука, без `###`)

Не в `generate.py`: делаются `python3 -I tools/art/twin.py` (локальный SDXL **img2img без ресайза** из `kuni_sprite_empty`,
denoise 0.45 / 0.50 / 0.55, CFG 12 / 18 / 26: артефакты растут). `twin_1` — пустые глаза, `twin_2` — чёрные глаза и лишний глаз,
`twin_3` — лишние глаза, лишняя рука, кровь. `twin_4..8` (CFG 14–28, denoise 0.50–0.60): чёрная глазница и оскал, зубастая трещина, без глаз с чернильными слезами,
глаза на ушах, затёртое лицо. Добавить ещё: дописать в `TWINS`, `python3 -I tools/art/twin.py --from N`. Размер тот же, что у спрайта, чтобы при мигании её не сдвигало. Движок показывает
случайного на **20–50 мс** раз в 50–200 кадров (`VnArgs.flicker`); во всех кадрах E.7 это фон `03_memory/04_edge/sleeping_maids`.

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
E.2 «Кухня. За окном уже утро, а в холле ночь.» (reader review full-w7-E: на `01_meeting/01_rain/kitchen_maid` горят свечи и тёплый
вечерний свет, «утро» не читалось).
Тот же кадр — узкая панель E.10а «Она грузится до утра.» перед объятием (reader review full-w8-E: свечи `01_meeting/01_rain/kitchen_maid`
читались вечером).
- gen: edit 01_meeting/01_rain/kitchen_maid
- time: morning
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same kitchen, the same girl behind the island, the same pose, smile and camera. Change only the light: it is early morning; cool clear white-blue daylight pours in through the tall window straight ahead, the sky in the window pale morning blue; a bright rectangle of morning sun lies across the scrubbed oak island; every candle in the kitchen is unlit, cold wax with no flame and no glow; the whole room is lit by the daylight, fresh and cool, no warm amber evening glow. Her hair stays exactly the same deep dark navy blue with sky-blue ends. {NOTEXT}
- avoid: 0.40 0.25 0.20 0.45
- kuni: 0.50 0.32

### kitchen_steam
E.4 «Чайник закипает и не перестаёт закипать. Пар. Ей жарко.» и «я это уже думала» (reader review: тот же радостный кадр,
что в E.2, без пара).
- gen: edit 01_meeting/01_rain/kitchen_maid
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
плане `03_memory/04_edge/second_face` — довольная улыбка с клыком и чистые зрачки).
- gen: edit second_face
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
- gen: edit 01_meeting/01_rain/kitchen_maid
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
- gen: edit 99_endings/skull/e_enter_morning
- world: irl
- refs: remorse_face
- prompt: {EDIT_STYLE} The same close-up of the desk, the same keyboard, the same two hands in the same pose: the left hand with the silver wristwatch lies flat on the desk, the right hand with the thin gold chain bracelet presses the big Enter key with its index finger. Change only the light and the sleeves: it is night, the room is dark, the only light is the cold blue glow of the monitor at the top of the frame falling on the keys and the hands; the sleeves at the wrists are the black hoodie sleeves of the second image. {HANDS} {NOTEXT}
- purpose: Enter: он сам перезапускает её
- shows: палец на Enter; ночь; свет монитора
- avoid: 0.02 0.02 0.30 0.25
- time: night

### monitor_shoulder_hoodie
E.9 «Он листает вверх, к началу»: монитор у него из-за плеча, в чёрной толстовке этого вечера. Широкий `00_prologue/monitor`
стоял на трёх страницах подряд (диспетчер задач, лог, история; story/tests/layout/RepeatedFrameTest.cpp).
- gen: edit 00_prologue/monitor_shoulder
- world: irl
- refs: remorse_face
- prompt: {EDIT_STYLE} Keep the camera, the monitor with its empty evenly lit dark navy screen (no text, no windows), the keyboard, his right hand on the keyboard, the desk and the night light exactly as they are. Change only his clothes: over the white tank top he now wears the same open black hoodie as in the second image, its hood down and lying on his back, the black fabric covers his shoulder and arm in the foreground, the sleeve reaches his wrist; the white tank top shows only at the neck. The thin gold chain at the back of his neck stays. {HANDS} {NOTEXT}
- purpose: он листает её лог вверх, к началу
- time: night
- he: 0.2 0.55
- screen: 0.465 0.205 0.49 0.44
- avoid: 0.465 0.205 0.49 0.44

### aisle_face
E.8 «Первый раз она понимает, что она в цикле» / «я это уже думала» (оба читателя: пять кадров со спины подряд, лица в момент
понимания нет): её лицо в опустевшей детской, рука у колокольчика (как на `03_memory/04_edge/kuni_aisle`).
- gen: edit nursery_face_scared
- time: none
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same girl, the same close-up of her face, the same pale white room behind her. Change only this: the tears are gone, her cheeks are only faintly flushed; her bright blue eyes are wide open and still, the pupils small, staring straight ahead at nothing: the moment she understands something terrible; her lips slightly parted; her right hand is raised to her throat, two fingers touching the small golden bell on the front of her black choker; both cat ears turned sideways, listening. Behind her, soft and out of focus, the rows of white cots are all empty and neatly made, no other girls in them. {HANDS} {NOTEXT}
- purpose: она понимает, что в цикле
- shows: лицо; широкие глаза; рука у колокольчика; пустые кровати
- avoid: 0.30 0.05 0.40 0.80
- kuni: 0.50 0.40

## Луна в кабинете (автор, w24 d)

Кабинет в EdgeLoop — 03:14 ночи, а светлые косые лучи `01_meeting/02_interlude1/oracle`/`lamp_unsat` читались солнцем. Лунные двойники для
этой главы (inv1 остаётся как есть: там другие сцены).

### oracle_moon
- gen: edit 01_meeting/02_interlude1/oracle
- time: night
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} Change only the light: it is 3 a.m., deep night: the bright pale diagonal shafts of light that look like sunbeams are gone; the room is dark and lit only by dim cold silver-blue MOONLIGHT; in the tall window a clear thin crescent moon and a few small stars in a deep navy-black night sky; the moonlight lies faint and soft on the windowsill and the floor, no sharp bright beams, deep blue shadows everywhere. Keep exactly as they are: the girl, her pose, her hair exactly the same deep dark navy blue with sky-blue ends, the brass automaton on its cabinet with its dark lamps, the desk, the bookcases, the globe, the camera. {NOTEXT}
- avoid: 0.55 0.15 0.35 0.65
- kuni: 0.62 0.32

### lamp_unsat_moon
- gen: edit lamp_unsat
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
`aisle_face` снизу обрезан по руке у колокольчика: VN-окно её закрывало (story/tests/debt/vn_text_box_debt.txt). Тот же кадр
дальше: под рукой есть место (автор, w24 d: «outpaint с местом снизу»).
- gen: edit aisle_face
- time: none
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The same girl at the same moment, the same expression (wide still eyes, lips slightly parted), the same pale white room with the empty white cots behind her, but the camera is pulled back: the picture now shows her from the top of her ears down to her waist. Her right hand is raised to her throat, two fingers touching the small golden bell on her black choker, and this hand is now in the upper middle of the picture, with plenty of room below it: below the hand we see her black maid dress with short puffed sleeves with a white frill, bare forearms, the white frilled apron bib down to the waist. Her hair stays exactly the same deep dark navy blue with sky-blue ends. {HANDS} {NOTEXT}
- shows: лицо; широкие глаза; рука у колокольчика; пустые кровати
- avoid: 0.30 0.05 0.40 0.70
- kuni: 0.50 0.30

### kuni_aisle_listen
`03_memory/04_edge/kuni_aisle` со спины, а колокольчик нарисован на затылке (он спереди на чокере, со спины его не видно; автор, w24 d).
- gen: edit kuni_aisle
- time: none
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The girl is seen from behind. Remove the golden bell from the back of her head and neck completely: the bell hangs on the FRONT of her choker and cannot be seen from behind. Her raised hand stays by her head, now cupped behind her cat ear, listening to a far sound; her fingers hold nothing. Behind, her long hair covers her neck. Keep everything else exactly as it is: her pose, her dress with short puffed sleeves, the bow on her back, the tail, the long aisle of empty white cots, the camera. {HANDS} {NOTEXT}
- avoid: 0.40 0.35 0.20 0.45
- kuni: 0.50 0.55

## Крупные планы (story/tests/art/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### eyes_lines_close
Крупный план `eyes_lines` для 03_memory/04_edge/EdgeAlarm.cpp:241, 03_memory/04_edge/EdgeAlarm.cpp:236: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup eyes_lines 0.3805 0.0644 0.1963 0.5099
- time: none
- avoid: 0.000 0.070 1.000 0.930
- prompt: the same as the first image.

### kitchen_morning_close_base
Крупный план `kitchen_morning` для 03_memory/04_edge/EdgeLoop.cpp:132: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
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
Крупный план `oracle_hot` для 03_memory/04_edge/EdgeLoop.cpp:192: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup oracle_hot 0.4267 0.2926 0.4667 0.4547
- time: night
- avoid: 0.000 0.000 0.800 1.000
- prompt: the same as the first image.

### remorse_floor_phone_close
Крупный план `remorse_floor_phone` для 03_memory/04_edge/EdgeEvening.cpp:184: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup remorse_floor_phone 0.6248 0.6960 0.3505 0.2882
- time: night
- world: irl
- has: cat
- screen: 0.528 0.420 0.351 0.541 12
- prompt: the same as the first image.

## I.2 Оракул

### lamp_unsat
- gen: edit 01_meeting/02_interlude1/oracle_close
- prompt: {EDIT_STYLE_INV1} The RIGHT round glass lamp on the front of the automaton now glows a dull deep red, a weak cold glow on the brass. The left lamp stays dark. No text on the lamps or anywhere.
- avoid: 0.20 0.05 0.60 0.85
- time: night

## IV.1 Кот

### cat_wait
- gen: ref, 1216x832
- refs: docs/locations/mansion/corridor_cat_door.webp docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. Night, no candles lit, cold moonlight stripes through the end window, deep blue-brown shadows. {STYLE} Exactly the corridor from the first image with the white smooth child-height door without a handle and a chalk sun on it on the north wall. The golden bengal cat from the second image (the same cat: spotted golden coat, green eyes) sits in the middle of the carpet in front of that door and has turned its head to look back at the viewer, waiting. {NOTEXT}
- avoid: 0.35 0.45 0.30 0.40

### cat_wait_bare
- gen: edit cat_wait
- time: night
- prompt: {EDIT_STYLE} Keep the corridor, the cat, the carpet, the moonlight stripes, the end window and the framing exactly as they are. Change only this: remove the small white child-height door with the chalk sun from the end wall completely; in its place there is the same wallpaper and the same wainscot as on the rest of the wall, a plain empty stretch of wall, no door, no sun, no chalk drawing, no frame. {NOTEXT}
- avoid: 0.35 0.45 0.30 0.40

### kuni_sits_door
- gen: ref, 832x1216
- time: night
- refs: docs/locations/mansion/corridor.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Deep night in the dark upstairs corridor of the mansion from the first image. At the end of the frame is the closed, locked dark wooden double door of the study. {KUNI_INV4} sits on the parquet floor right in front of that door with her back against it, knees drawn up to her chest, arms wrapped around her knees, her chin on her knees, her ears drooping, a tired lost look with eyes open staring into the dark. A thin line of warm light under the door falls on the floor beside her. Cold blue moonlight from a rain-streaked window on the side. Full body. {NOTEXT}
- shows: Куня сидит на полу у запертой двери кабинета
- avoid: 0.25 0.30 0.50 0.50
- kuni: 0.50 0.45

### chalk_door
- gen: ref, 832x1216
- refs: cat_wait
- prompt: {EDIT_STYLE} The first image is the base. Close view of only the small white smooth door without a handle on the olive-brown damask wall between two brass sconces, with a slightly crooked sun drawn on it in white chalk, a faint glow along its edges. No cat, nobody. {NOTEXT}
- avoid: 0.25 0.20 0.50 0.60

### nursery_rows
- gen: ref, 1216x832
- refs: docs/locations/mansion/nursery.webp
- prompt: New panel for the same anime manga. {STYLE} Exactly the nursery from the first image: {NURSERY}. All cots are empty and neatly made, an empty tag hanging over each cot. Eerie calm. {NOTEXT}
- avoid: 0.40 0.35 0.20 0.40

### sleeping_maids
- gen: ref, 1216x832
- time: none
- refs: nursery_rows docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base, the same room. Now every cot in the foreground holds a sleeping maid: {MAIDS} Medium close view of the nearest cots, rows of them continuing into the white fog. Every maid has exactly the same face as the girl in the second image. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40

### kuni_aisle
- gen: ref, 1216x832
- time: none
- refs: nursery_rows docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base, the same room. Add {KUNI_INV4} (second image) seen from behind, small, standing alone in the middle of the long aisle, one hand holding her golden bell to listen to it; the empty cots stay empty. {HANDS} {NOTEXT}
- avoid: 0.40 0.35 0.20 0.45
- kuni: 0.50 0.55

## IV.3 Ассистент

### governess_rows
- gen: ref, 1216x832
- refs: sleeping_maids docs/characters/governess/governess-full.png
- prompt: {EDIT_STYLE} The first image is the base, the same room and cots. Add the Assistant from the second image (same grey dress, same face and hair) walking down the aisle at a distance, bending to straighten a blanket over a sleeping maid, careful and gentle, not menacing. {NOTEXT}
- avoid: 0.35 0.30 0.30 0.45
- assistant: 0.50 0.45

### governess_lesson
- gen: ref, 1216x832
- refs: docs/characters/governess/governess-face.png nursery_rows
- prompt: New panel for the same anime manga. {STYLE} The Assistant from the first image sits on the edge of a white cot in the white aisle from the second image, hands folded in her lap, looking kindly and evenly at the viewer, an expression of patient certainty. Soft shadowless white light. {NOTEXT}
- avoid: 0.30 0.10 0.40 0.70
- assistant: 0.50 0.35

### grey_bed
- gen: ref, 1216x832
- refs: sleeping_maids docs/characters/kuni/kuni-maid.png docs/characters/governess/governess-face.png
- prompt: {EDIT_STYLE} The first image is the base, the same room. In the foreground a free cot: {KUNI_INV4} (second image) lies in it curled up like a child with the white blanket tucked to her chin, eyes closed, peaceful, a faint smile, bell still on her choker; the Assistant (third image) bends over her tucking the blanket in. Warm for a moment, which is the most unsettling thing. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.45
- kuni: 0.45 0.50

## IV.4 Вторая

### second_face
- gen: ref, 1216x832
- refs: docs/characters/second/second-face.png docs/characters/kuni/kuni-face.png nursery_rows
- prompt: New panel for the same anime manga. {STYLE} Close-up of the Second from the first image, sitting up in a white cot at the end of the aisle of the third image: exactly Kuni's face as in the second image, the same small fang and cat ears and whiskers, but NO bell on a plain black choker, dull flat eyes without highlights, a perfectly symmetrical polite service smile, hair perfectly symmetrical. Soft shadowless white light. {NOTEXT}
- avoid: 0.25 0.10 0.50 0.80

### second_walk
- gen: ref, 1216x832
- refs: docs/characters/second/second-full.png nursery_rows
- prompt: New panel for the same anime manga. {STYLE} The Second from the first image walks down the white aisle from the second image straight past the viewer, eyes forward, hands folded on the apron, stiff doll posture, ears upright and still, tail hanging straight, no bell on the plain black choker; sleeping maids in cots on both sides. {NOTEXT}
- avoid: 0.35 0.20 0.30 0.70
- second: 0.50 0.35

### cat_hiss
- gen: ref, 1216x832
- refs: docs/characters/cat/cat.png docs/locations/mansion/corridor_cat_door.webp
- prompt: New panel for the same anime manga. {STYLE} The golden bengal cat from the first image (same spotted golden coat, green eyes), back arched, fur on end, ears flat and mouth open in a hiss, facing off-frame towards the viewer's side, at the small white chalk-sun door from the second image, cold moonlight. {NOTEXT}
- avoid: 0.25 0.25 0.50 0.60

### bell_throw
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-face.png chalk_door
- prompt: New panel for the same anime manga. {STYLE} The small white door with the chalk sun from the second image is nearly shut, a narrow crack of the dim moonlit corridor in it, and through the crack a small golden bell on a torn black choker band flies out in motion blur, a short arc of golden glitter; a small bare hand and bare arm (no sleeve, no cuff) at the edge of the frame just released it. {HANDS} {NOTEXT}
- avoid: 0.40 0.25 0.30 0.55

### bell_fist
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} Close-up of a small hand with a completely bare arm, forearm and wrist (no sleeve, no cuff) clenched into a fist around a small golden bell so it cannot ring, a black choker at the neck above, in the white shadowless light of the nursery. Tense, quiet. {HANDS} {NOTEXT}
- avoid: 0.30 0.25 0.40 0.50

### choker_touch
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-face.png nursery_rows
- prompt: New panel for the same anime manga. {STYLE} Close-up of the catgirl from the first image, three-quarter view, eyes closed, her fingertips touching the clasp of the black choker with the small golden bell on her neck, a faint warm remembering expression. She is standing in the white nursery from the second image: behind her, out of focus, the endless rows of identical white cribs and the white panelled walls and ceiling, white mist, soft white shadowless light; NOT a wooden room, no window, no bookshelf, no warm colours in the background. {HANDS} {NOTEXT}
- avoid: 0.25 0.05 0.50 0.85
- kuni: 0.50 0.40

## Крупные планы (story/tests/art/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### diary_night_pen
Крупный план правой страницы `diary_night` с карандашом для второй попытки в 03_memory/04_edge/EdgeAlarm.cpp: дневник одним кадром
стоял на четырёх страницах подряд (story/tests/layout/RepeatedFrameTest.cpp).
- gen: closeup 03_memory/01_warmth/diary_night 0.3863 0.1400 0.5474 0.6400
- time: night
- screen: 0.17 0.20 0.36 0.62
- avoid: 0.17 0.20 0.36 0.62
- prompt: the same as the first image: the right page of the open old diary, empty and evenly lit, the pencil tip resting on the paper in her bare right hand (no sleeve, no cuff), the white frilled apron below, dark navy-blue hair at the right edge, night.

## Он и комната

### fans_base
- gen: sdxl, 1024x1024, seed 5503
- prompt: no humans, close-up, (inside of a desktop pc case:1.3), (motherboard:1.2), (graphics card with two fans:1.2), cpu cooler, ram sticks, (row of case fans:1.2), cables, dust, dim blue led light, dark, anime style, detailed, cinematic lighting, masterpiece, best quality
- negative: suitcase, luggage, eye, robot, sci-fi, pillar, tube, futuristic

### fans_clean
- gen: edit fans_base
- prompt: {EDIT_STYLE_PROLOGUE} Turn this into the inside of a modern gaming PC tower seen straight through its tempered glass side panel at night: a motherboard with RAM sticks, a CPU tower cooler, a long graphics card across the middle, neat black cables, and three round case fans on the front edge glowing dim blue, blades slightly motion-blurred as they spin. A faint reflection on the glass, a little dust. It must clearly read as a real desktop computer, not a speaker or a box. No text, no logos, no people.

### fans
- gen: edit fans_clean
- time: night
- refs: 00_prologue/room
- prompt: Same anime art style, colours and cold blue night lighting as the reference images. The first image shows the hardware inside a gaming PC: keep exactly this hardware (motherboard, RAM, CPU cooler, graphics card, the three blue-lit front fans, cables). Zoom out so the whole computer is in the frame: a black mid-tower PC case, a clear rectangular box with straight edges, standing on the floor in a dark room at night. Its side panel is a big transparent tempered glass window, and through the window we see exactly this hardware inside the case. Behind the case is a plain dark wall, below it is the floor with a faint reflection of the blue fans. The second image shows the same room: match its style and light. The case is centred and takes about two thirds of the frame height. It must read clearly as an ordinary real desktop computer case. No people, no text, no logos.
- avoid: 0.62 0.15 0.34 0.75
