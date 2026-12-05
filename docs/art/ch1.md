# Арт: глава 1 «Мокрая киска» (сон)

Первая глава сна. Задаёт тон особняка: **тёплые свечи и камин** против холодного синего монитора пролога. Холодного
синего в доме нет (`docs/locations/mansion/README.md`, «Свет»); снаружи — ливень, тёмная ночь и один тёплый фонарь на
воротах. Формат файла — `docs/art/README.md`. Картинки: `data/img/ch1/`, вспомогательные — `art/base/ch1/`.

Канон: Куни — `docs/characters/kuni/` (под дождём она без одежды: **целомудренная камера**, только силуэт, колени,
волосы, колокольчик; в рубашке — `kuni-shirt.png`; утром форма — `kuni-maid.png`), Папик грёзный —
`docs/characters/owner/papik-dream-*.png` (часы на ЛЕВОЙ, тонкий браслет на ПРАВОЙ, цепочка без кулона, чёрная
рубашка, рукава закатаны), кот — `docs/characters/cat/cat.png`. Места — `docs/locations/mansion/` (двор, холл,
столовая, гостиная, кухня). Глаза у Куни **голубые** (канон).

Папик после ограды без рубашки (отдал её) — до гостиной: на лестнице он голый по пояс и мокрый. Его рубашка осталась у Куни насовсем, поэтому он **без рубашки до самого утра** (лестница, камин, плед, диван); новую чёрную
рубашку он достаёт из шкафа утром, и только с неё он снова в `{SHIRT}`.

## Общее

- define STYLE: New panel for the same anime manga. Use the attached images as references and keep exactly their soft painterly anime art style, line work and colour palette. This is a dream in an old 18th-century style manor: warm candlelight and firelight, deep warm brown shadows, no cold blue light indoors. No text, no letters, no logos, no speech bubbles, no frames.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the input image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible
- define HIM: a slim wiry man about 27, dark chestnut-brown hair with an undercut (shaved left side), longer top swept into a fringe over his right side of the forehead, brown eyes, calm thoughtful face, thin gold chain necklace without pendant, silver steel wristwatch on his LEFT wrist, very thin delicate gold chain bracelet on his RIGHT wrist
- define SHIRT: black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, black trousers
- define TOPLESS: shirtless and bare-chested, his slim wiry wet-haired torso and arms bare, no shirt, no sweater, no vest, only black trousers
- define KUNI: a petite anime catgirl, long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin cat whiskers on her cheeks, a small fang, bright blue eyes, black choker with a small golden bell, long blue cat tail
- define KSHIRT: she wears only his oversized men's black button-up shirt, far too big, buttoned up, sleeves hanging past her hands, hem at mid-thigh, damp hair, barefoot, modest
- define MAID: sleeveless black maid dress (bare arms, no sleeves, no cuffs) with a black bow, white frilled apron, white frilled maid headband, black stockings, black mary jane shoes
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no visible veins
- define CAT: a Bengal cat exactly like the cat in the reference: golden fur with dark leopard-like rosettes and marbled spots, short sleek coat, green eyes, an ordinary real cat (not a person, not anthropomorphic)

## 1.1 Столовая на 12 персон

### dining_clean
- gen: ref, 1216x832
- refs: docs/locations/mansion/dining.webp docs/characters/owner/papik-dream-full.png docs/characters/owner/papik-dream-face.png
- prompt: {STYLE} Exactly the same dining room as in the first image, from the same camera position at the south end of the table: the long white-grey marble table runs away from the camera, twelve mahogany chairs with dark green velvet, the three tall arched windows with rain on the glass on the LEFT wall with a candle on each sill, the crystal chandelier with candles above the table, the long mahogany sideboard with a gilded landscape painting on the far wall, the white double door on the right wall. Night, heavy rain outside, the room lit only by candles. At the FAR end of the table, in the end chair with his back to the sideboard, sits one man, small in the frame, alone: he is the man from the second and third images ({HIM}, {SHIRT}). He eats with a fork straight from a plastic food delivery container; a crumpled brown paper delivery bag lies on the marble next to it. Eleven empty chairs. He looks tiny and lonely in the big room.

### dining
Ноутбук на столе обязателен: в 1.6 «Ноутбук остался на столе в столовой» — читатель должен был его видеть. Лежит справа от него (со стороны зрителя), как на `eat`.
- gen: edit dining_clean
- prompt: {EDIT_STYLE} Add one thing only: on the marble table right next to the man at the far end, beside his food container, lies a closed thin dark-grey laptop, small in the frame because he is far away, clearly a laptop (a flat rectangular slab with a slightly lighter lid edge). Everything else stays exactly the same: the man, the room, the windows, the chairs, the chandelier, the paper bag, the container.
- avoid: 0.40 0.30 0.20 0.26
- papik: 0.50 0.37
- time: night

### eat_clean
- gen: ref, 1216x832
- refs: dining_clean docs/characters/owner/papik-dream-face.png docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} The same dining room and the same man as in the first image, now a medium close-up of him at the far end of the marble table: the mahogany sideboard and the gilded landscape painting behind him, a silver candelabrum with candles beside him. He is exactly the man from the second and third images ({HIM}, {SHIRT}). His right hand holds a plastic fork stuck in an open plastic food delivery container of cold noodles; his left forearm lies on the marble, the silver watch on his left wrist clearly visible. Tired, bored, absent eyes looking past the food. A crumpled brown paper delivery bag next to the container. {HANDS}.

### eat
Закрытый тёмно-серый ноутбук справа (со стороны зрителя), перед пакетом — тот же, что на `dining`.
Еда из доставки → **вилка одноразовая, белая пластиковая** (в первой версии gemini нарисовал серебряную металлическую,
хотя `eat_clean` просил plastic fork). Та же вилка, чёрный контейнер и бумажный пакет с ручками лежат потом в мусорке
(`inv1/trash`).
- gen: edit eat_clean
- prompt: {EDIT_STYLE} Two changes only. 1) On the marble table at his left elbow, between his left forearm and the paper bag edge or just in front of it, lies a closed thin dark-grey aluminium laptop, flat on the table, its lid shut, pushed a little aside. It must clearly read as a laptop. 2) The fork in his right hand is a cheap disposable takeaway fork made of plain white plastic: thick matte white plastic, short stubby tines, no shine, clearly not metal, not silver, not steel cutlery. Keep exactly as they are: the man, his face, both hands, the silver watch on his left wrist, the gold bracelet, the black plastic noodle container, the candelabra, the paper bag, the painting.
- shows: ноутбук, пластиковая вилка, контейнер, пакет
- avoid: 0.33 0.05 0.36 0.52
- papik: 0.50 0.30
- time: night

### phone_zero
- gen: ref, 1216x832
- refs: dining eat
- prompt: {STYLE} Close-up still life on the same white-grey marble dining table: a black smartphone lies flat, screen up, in the middle of the frame, its big screen completely blank, evenly lit dark grey with a soft glow, nothing on it. Next to it the open plastic delivery container with a fork and the edge of the brown paper bag; the warm glow of a candle reflects on the marble. No hands, no people. {IPHONE}
- avoid: 0.30 0.20 0.40 0.60
- screen: 0.437 0.313 0.14 0.43 -47
- time: night

## 1.2 Динь

### porch
- gen: ref, 1216x832
- refs: docs/locations/mansion/yard.webp docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} Exactly the view of the first image: from the open front door over the porch towards the gate — the bases of the two white columns on the left and right, the top of the stone steps, the straight wet gravel path, round trimmed bushes, the wrought-iron fence and the open gate with an iron arch and an old black lantern glowing warm yellow far ahead. Night, pouring rain, puddles. On the top step stands the man from the second image, seen from behind, a little to the left of centre: {SHIRT}, dark chestnut-brown undercut hair, no umbrella, rain already darkening his shirt, the silver watch on his left wrist, the thin gold bracelet on his right wrist. He looks towards the gate. Warm light from the door behind the camera falls on his back.
- avoid: 0.36 0.25 0.28 0.75; 0.44 0.05 0.14 0.20
- time: night

### fence
- gen: ref, 1216x832
- refs: docs/locations/mansion/yard.webp docs/locations/mansion/facade_night.webp docs/characters/kuni/kuni-shirt.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} A wide cinematic shot at night in pouring rain by the same black wrought-iron fence with spear tips and square stone pillars as in the first two images; the old black lantern on the iron arch of the gate glows warm yellow at the top right, the only light. Under the fence, just left of a stone pillar, a girl sits on the wet ground with her back against the iron bars, seen from the side and slightly from behind at some distance. She is the girl from the third and fourth images ({KUNI}). She sits curled up tight like a cat in the rain: knees pulled up to her chest, arms wrapped around her legs, her blue tail wrapped around her ankles, her ears flattened. Her very long wet hair is plastered to her back and falls over her shoulders and arms like a dark cloak, so her body is completely hidden by her knees, arms and hair. Only the choker with the golden bell catches the lantern light. A modest, lonely silhouette — the camera shows only her silhouette, wet hair, knees, ears and the bell, nothing else. Rain streaks, puddles reflecting the lantern.
- avoid: 0.44 0.30 0.34 0.62
- kuni: 0.56 0.40
- time: night

### kuni_look_teal
Исходник `kuni_look` (в `art/base/ch1/`): модель нарисовала ей бирюзово-зелёные глаза, а через страницу и дальше они
голубые (w6a: «на стр 40 бирюзовые, на 42 голубые»).
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-face.png fence
- prompt: {STYLE} Close-up of the girl from the first image ({KUNI}) sitting in the pouring rain at night, framed from the top of her ears to her collarbones only: she raises her head and looks up straight at the viewer, calm, curious, appraising, like a stray cat deciding whether you are dangerous; not afraid. Wet navy-blue hair stuck to her cheeks and forehead, wet blue cat ears pressed flat, raindrops on her eyelashes and whiskers, a tiny fang. The black choker with the small golden bell on her neck. Warm yellow lantern light from above, dark rainy night and blurred black iron bars behind her. Her shoulders are bare at the bottom edge of the frame, covered by strands of wet hair.

### kuni_look
Глаза голубые, как во всех её кадрах (канон `docs/characters/kuni`).
- gen: edit kuni_look_teal
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change only the colour of her irises: they become bright sky-blue, exactly the blue eyes of the girl in the second image, no teal, no green, no turquoise anywhere in the eyes. Keep exactly as they are: her face, the expression, the wet navy-blue hair, the ears, the raindrops, the choker with the golden bell, the lantern light, the background, the composition.
- shows: голубые глаза
- avoid: 0.26 0.02 0.48 0.86; 0.33 0.28 0.36 0.44
- kuni: 0.50 0.48
- time: night

### shirt_run
- gen: ref, 832x1216
- refs: docs/characters/owner/papik-dream-full.png docs/characters/owner/papik-dream-face.png porch
- prompt: {STYLE} Night, pouring rain on the wet gravel path of the yard of the same manor as in the third image, the warm lantern of the gate far behind. The man from the first two images ({HIM}) hurries forward through the rain towards the viewer's left, in the middle of a stride, and deftly unbuttons his wet black shirt on the run: his right hand has just flicked the last button open, the shirt hangs open on his chest and flares behind him, his slim wet torso is visible in the gap. He is not taking it off, only unbuttoning it. Focused, calm, determined face looking ahead and down. Medium shot from the thighs up, seen from the front and slightly from the side. The silver steel watch on his LEFT wrist, the very thin gold bracelet on his RIGHT wrist, the thin gold chain on his neck. {HANDS}. Slim, wiry, not muscular.
- avoid: 0.38 0.06 0.30 0.22
- time: night

### shirt_cover_raw
Помощник: первая версия, в руках у него ещё лишняя рубашка; `shirt_cover` убирает её правкой.
- gen: ref, 1216x832
- refs: fence shirt_run docs/characters/kuni/kuni-face.png
- prompt: {STYLE} Night, pouring rain by the same iron fence and stone pillar as in the first image, the warm lantern of the gate above. The girl from the second image ({KUNI}) sits curled up on the wet ground against the fence, hugging her knees. The man ({HIM}) stands at the right edge of the frame, seen from behind and from the side, bare-backed, wet, wearing only black trousers: he has taken his black men's button-up shirt OFF and has just put it on the girl's shoulders; now he is still holding its collar with both hands. It must clearly read as a SHIRT, not a blanket, cloak or plaid: a stiff pointed collar lying around her neck, the yoke on her shoulders, both long sleeves hanging at her sides with buttoned cuffs, the unbuttoned front placket with a row of buttons visible, the two open front panels falling over her chest, stomach, hips and knees and covering them completely. Only her face, wet hair, blue cat ears, bare feet and the tip of her tail stick out. She looks up at him in surprise. Modest, nothing of her body is visible, she is completely covered. {HANDS}.

### shirt_cover
Правка `shirt_cover_raw`: у него в руках оставалась вторая рубашка, читалось как две.
- gen: edit shirt_cover_raw
- prompt: {EDIT_STYLE} Change only the man's hands: the dark garment he holds in front of him is removed completely, his hands are empty and relaxed, his right hand lowered a little towards the girl as if he has just let go of the shirt on her shoulders. The black shirt that lies on the girl (collar, sleeves, buttons) stays exactly as it is. Keep exactly as they are: the girl, her pose, the fence, the pillar, the gate, the lantern, the rain, the house, the man's bare back, trousers, watch and bracelet.
- avoid: 0.30 0.42 0.17 0.25; 0.72 0.05 0.13 0.20
- kuni: 0.38 0.52
- time: night

### shirt_on_collar
Помощник: первая, принятая версия `shirt_on` (она нюхает воротник). Служит исходником для правки.
- gen: ref, 1216x832
- refs: fence docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-shirt.png
- prompt: {STYLE} Night, pouring rain by the same iron fence and gate pillar as in the first image. Close-up of the girl from the second image ({KUNI}) wrapped in a big black men's shirt, sniffing its collar. Framed from the top of her ears to her chest. Modest.

### shirt_on
Правка принятой картинки: рукав вместо воротника (воротник нейронке не нарисовать).
- gen: edit shirt_on_collar
- prompt: {EDIT_STYLE} Change only one thing: she no longer lifts the collar to her face. Instead she raises one of the long sleeves of the black shirt to her nose, holding the end of the sleeve in both hands, and sniffs the sleeve cuff, eyes half-closed, cautious and curious. The collar lies flat. Keep exactly as they are: her face, hair, ears, the golden bell, the black shirt wrapped around her whole body with no bare skin below the collarbones, the iron fence, the gate, the lantern, the rain, the tail and the framing.
- avoid: 0.34 0.10 0.32 0.45
- kuni: 0.46 0.42
- time: night

## 1.3 Мрамор

### hall_clock_v1
Исходник `hall_clock` (в `art/base/ch1/`): стрелки на нём читались как ~10:08 (рецензия w2a, п. 9), правка ниже.
- gen: ref, 832x1216
- refs: docs/locations/mansion/hall.webp
- prompt: {STYLE} The same entrance hall as in the first image at night, lit by candles in the wall sconces and the crystal chandelier. Close-up of the tall grandfather clock that stands in the far left corner of that hall: dark walnut case with a small carved pediment on top, a brass dial with Roman numerals, the hands show exactly 3:47 — the short hour hand just before the IV, the long minute hand pointing between the IX and the X. Behind the glass door of the case the brass pendulum hangs perfectly still. The cream walls with white panels and the black-and-white chessboard marble floor around it. Only one clock. No people.

### hall_clock_blank
Исходник `hall_clock` (в `art/base/ch1/`): тот же циферблат без стрелок. Правка стрелок поверх старых дважды дала одну
прямую линию «X—IIII» (читалось как ~3:50, интеграция w2); на пустой циферблат стрелки встают с углом.
- gen: edit hall_clock_v1
- prompt: {EDIT_STYLE} Remove both hands of the clock completely: the brass dial with its Roman numerals and engraved centre is empty, with no hands at all, only a small dark brass pin at the very centre. Everything else stays exactly the same.

### hall_clock
- gen: edit hall_clock_blank
- time: none
- prompt: {EDIT_STYLE} Add only two clock hands to the empty dial, both fixed at the central pin, everything else stays exactly the same. HAND 1, the minute hand: a long, thin, dark blued-steel spade hand, its tip reaching the inner edge of the Roman numeral ring, pointing LEFT and slightly UP — just above the numeral IX, at the 47-minute tick (a little above the horizontal line through the centre). HAND 2, the hour hand: a SHORT, wider dark spade hand, only half the length of the minute hand, its tip far from the numerals, pointing RIGHT and DOWN toward the numeral IIII (almost at IIII, slightly before it). The two hands do NOT form a straight line: the minute hand points almost horizontally left, the short hour hand points down-right at about 30 degrees below horizontal, so there is a clear angle between them at the pin. An ordinary analog clock face showing the time 3:47.
- shows: циферблат 03:47
- avoid: 0.25 0.10 0.50 0.32

### stairs_slip_clean
Исходник без эффекта (в `art/base/ch1/`): от него делается `stairs_slip`.
- gen: ref, 832x1216
- refs: docs/locations/mansion/hall.webp docs/characters/kuni/kuni-shirt.png docs/characters/owner/papik-dream-face.png
- prompt: {STYLE} The white marble staircase with the black wrought-iron balustrade and mahogany handrail from the hall in the first image, at night by candlelight. Dynamic slow-motion manga moment: the girl from the second image ({KUNI}, {KSHIRT}) slips on a wet marble step with her bare wet feet: she falls backwards down the stairs, arms flung up, the too-long black sleeves flapping, wet hair flying, eyes wide. Below her on the stairs the man from the third image ({HIM}), bare-chested and wet from the rain, lunges up towards her with both arms out, catching. The black shirt still covers her to mid-thigh. Speed lines. {HANDS}.
- avoid: 0.30 0.05 0.50 0.40
- kuni: 0.50 0.22
- papik: 0.50 0.62

### stairs_slip
Эффект движения рисуем в арте, не движком (полосы `Fx::SPEED` убраны). Выбран вариант 3 из коллажа: смазанные «призраки» рук, волос и хвоста по ходу падения.
- gen: edit stairs_slip_clean
- frozen: approved by the author; gemini refuses to remake it (fanservice filter): do not regenerate
- prompt: {EDIT_STYLE} Do not redraw faces. Change only one thing: add a manga-style motion effect to show the girl slipping and falling down the marble stairs in a split second. No text, no letters, no frames. The effect: directional motion blur and ghosted afterimages of her arms, hair and tail trailing in the direction of the fall, like a motion-streak in anime, the face and the man's hands stay sharp.
- avoid: 0.30 0.05 0.50 0.40; 0.54 0.12 0.10 0.13
- kuni: 0.59 0.19
- papik: 0.22 0.72
- time: night

### stairs_catch
- gen: ref, 1216x832
- frozen: approved by the author; gemini refuses to remake it (fanservice filter): do not regenerate
- refs: stairs_slip_clean docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-shirt.png
- prompt: {STYLE} The same marble staircase, the same two people and the same moment as in the first image, a second later: he has caught her. He stands on the step below, bare-chested and wet (no shirt, no sweater, no clothes on his torso at all, only black trousers) ({HIM}); his strong arm is wrapped firmly around her waist from the front over the black shirt, holding her up so she does not fall; his other hand is braced on her back. She stands upright on the step in front of him, pressed lightly against his arm, her small hands gripping his bare shoulders, her legs together and straight, bare feet on the wet marble step, not lifted, not spread, no leg raised. She wears the long black shirt, closed and buttoned, hem at mid-thigh, hanging straight down, sleeves hanging past her hands. Both freeze, faces close: she looks at him calmly and curiously, he looks stiff and awkward, eyes locked on her face. Her long wet hair, the blue tail behind her. The silver watch on his LEFT wrist, the thin gold bracelet on his RIGHT wrist. {HANDS}.
- avoid: 0.35 0.05 0.35 0.40
- kuni: 0.60 0.20
- papik: 0.40 0.15
- time: night

### stairs_catch_blush
Первый кадр «Поймал. За талию.» (`ch1/Marble`): его рука обвивает её талию (рецензия w3a, п. 1: на кадре руки были у
неё на плече и груди, талия была только на среднем кадре).
- gen: edit stairs_catch
- refs: docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} Two changes only. 1) HIS ARMS: his right arm is wrapped firmly around the girl's WAIST — his bare forearm runs horizontally across the small of her back and his open hand lies flat on her side at the waist, on the black fabric of her shirt, just above her hip, clearly holding her by the waist; his other hand is not on her chest or shoulder at all: it rests on her back between her shoulder blades. Nothing of his hands touches her chest. Her small hands stay on his bare shoulders. 2) Manga embarrassment effects on HIM only: a strong red blush across his cheeks and nose, two or three large hand-inked teardrop sweat drops with a white highlight flying off beside his temple, his eyes strictly looking away from her, jaw tense. Keep exactly as they are: both faces, her black shirt and its hem, her legs and bare feet on the wet step, the tail, his black trousers, the silver watch on his LEFT wrist, the thin gold bracelet on his RIGHT wrist, the stairs and the background. {HANDS}.
- shows: его рука на её талии; румянец и пот у него на лице
- he: 0.50 0.30
- avoid: 0.30 0.10 0.40 0.50
- time: night

### stairs_catch_calm
Романтическая лестница, ступень 1 (EDITS «Романтическая ветка»): гл. 1 остывает, он не краснеет: ему не до того, он ловит падающую девчонку. `stairs_catch_blush` без его румянца и пота.
- gen: edit stairs_catch_blush
- refs: docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} Change ONLY his face: remove the red blush from his cheeks and nose completely and remove all the sweat drops around his temple; his skin is its normal colour. His expression is serious and focused, jaw set, eyes on her face, the look of a man who has just caught someone falling and is concentrating on not dropping her. Keep exactly as they are: his arm around her waist, his other hand on her back, her face, her black shirt and its hem, her legs and bare feet on the wet step, the tail, his black trousers, the silver watch on his LEFT wrist, the thin gold bracelet on his RIGHT wrist, the stairs and the background. {HANDS}.
- shows: он собран и серьёзен, без румянца и пота; его рука на её талии
- he: 0.50 0.30
- avoid: 0.30 0.10 0.40 0.50
- time: night

### tail
- gen: ref, 1216x832
- refs: stairs_catch docs/characters/kuni/kuni-shirt.png docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} One single illustration, one frame, not a sequence and not split into several panels. The exact same moment, the same people and the same marble staircase as in the first image, as a tight close-up on the lower torso: the shirtless man's bare arm is wrapped around the girl's waist from the side, his hand lies on her back/waist on the black fabric of HER oversized shirt (her shirt, not his), holding her. From under the hem of her black shirt her long blue cat tail pops out and wraps in a tight coil around his bare wrist right over his silver steel wristwatch, the tip still curling. His forearm is completely bare, no sleeve. We see only his bare forearm and hand, the black shirt of the girl from her ribs to her hips, and the tail; no faces, no legs, no floor. The hand rests on her, it does not hang in the air, and the background is the staircase balustrade and wooden wall blurred, exactly as in the first image. Warm candlelight. {HANDS}.
- avoid: 0.30 0.20 0.45 0.60
- time: night
- censor: 0.55 0.80 0.07 0.20

## 1.4 Камин

### towel
- gen: ref, 1216x832
- refs: docs/locations/mansion/living.webp docs/characters/kuni/kuni-shirt.png docs/characters/owner/papik-dream-full.png docs/characters/owner/papik-dream-face.png
- prompt: {STYLE} The same living room as in the first image, at night, lit by the big fire in the white marble fireplace on the left: the old-gold velvet sofa faces the fireplace, the low dark coffee table, the faded red-gold Persian rug, the tall windows with heavy burgundy curtains at the back, the burgundy leather wingback armchair by the fireplace. He ({HIM}, {TOPLESS}: the man of the third and fourth images, his black shirt is on the girl) sits on the sofa and dries the hair of the girl from the second image ({KUNI}, {KSHIRT}) with a big white towel; she sits on the rug in front of him between his knees, facing the fire, hugging her knees. Her blue cat ears poke out and twitch under the towel. Warm orange firelight on both of them. Cosy, a little awkward. {HANDS}.
- avoid: 0.40 0.15 0.40 0.50; 0.52 0.44 0.07 0.12; 0.61 0.22 0.07 0.14
- kuni: 0.55 0.50
- papik: 0.65 0.29
- time: night

### lap
- gen: ref, 1216x832
- refs: towel docs/characters/kuni/kuni-shirt.png docs/characters/owner/papik-dream-face.png
- prompt: {STYLE} The same living room, the same two people and the same firelight as in the first image, a little later: he sits on the old-gold velvet sofa, {TOPLESS} (his black shirt is on her), the white towel forgotten in his hands; she has slid down and lies on the sofa on her side, curled up, with her head on his lap, facing the fire, eyes half closed, warm and content, the oversized black shirt covering her to the knees, her bare feet tucked up, her blue tail hanging off the sofa. He sits frozen, back straight, hands lifted in the air, not knowing where to put them. The camera looks from the fireplace side. {HANDS}.
- avoid: 0.25 0.10 0.50 0.60
- kuni: 0.66 0.57
- papik: 0.68 0.29
- time: night

### towel_lean
Ветка «Давай ты сядешь» (`ch1/Fireplace`): «садится на пол у его ног, спиной к колену» и «Как скажешь~». Свой кадр,
а не четвёртый `towel` (рецензия w2a, п. 10: читатель видел повтор сушки после того, как она кончилась).
- gen: edit towel
- refs: docs/characters/kuni/kuni-shirt.png
- prompt: {EDIT_STYLE} Change only the two people's pose, a calmer moment after the towel drying: the girl still sits on the rug at his feet, but now she leans sideways with her back and shoulder against his knee and shin, her cheek resting on his knee, eyes half closed, a small content smile, her blue tail curled around her bare feet. The white towel no longer covers her head: it hangs around her shoulders, her damp hair is loose and her blue cat ears are relaxed and visible. He sits on the sofa above her, both his hands resting still on his own knees, not touching her hair, looking down at her a bit awkwardly. Keep the room, the fire, the sofa, the armchair, the light, his look (watch on the LEFT wrist, thin bracelet on the RIGHT, no shirt) and her oversized black shirt exactly. {HANDS}.
- shows: она прислонилась к его колену, полотенце на плечах, он не сушит
- avoid: 0.40 0.15 0.40 0.50
- kuni: 0.52 0.52
- papik: 0.62 0.25
- time: night

### purr_shirt
Помощник: прежняя версия `purr`, на фоне у него видна рубашка на плече. Исходник для правки.
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-face.png lap
- prompt: {STYLE} Close-up of the girl from the first image ({KUNI}) lying with her head on his lap as in the second image, her cheek on his black trouser leg, facing the fire: eyes closed, a small blissful smile with a tiny fang, her blue cat ear relaxed, a strand of damp hair on her cheek, the golden bell on her choker. Warm orange firelight on her face. His hand with the white towel rests near her hair at the edge of the frame. Soft, tender.
- avoid: 0.20 0.15 0.60 0.70
- kuni: 0.48 0.45

### purr_mirror
Помощник: `purr` с рубашкой убранной с плеча, отражённая по горизонтали (персонажи смотрят в ту же сторону, что в `lap`). Фон при этом перевёрнут неправильно: камин должен быть слева. Исходник для правки.
- gen: ref, 1216x832
- refs: purr_shirt
- prompt: {STYLE} The girl from the first image mirrored left-right.

### purr_relight
Помощник: отражённая `purr` (принятая версия), у которой тёплый свет падает с правой стороны. Исходник для правки света.
- gen: ref, 1216x832
- refs: purr_mirror
- prompt: {STYLE} The girl from the first image, warm light.

### purr
Правка `purr_relight` (принята версия, сделанная вручную: gemini при `edit` с одной картинкой разворачивает её обратно и возвращает камин, а прямой вызов с той же картинкой не разворачивает): свет только меняет сторону, рисунок тот же. В `lap` источник тёплого света (огонь) слева, поэтому здесь свет идёт слева, а справа тени.
- gen: edit purr_relight
- prompt: {EDIT_STYLE} Change only the lighting: the warm orange glow now comes from the LEFT, outside the frame: the left side of her face, her hair, her cheek, her hand and the left sides of the towel and the trouser leg are lit warm orange, while the right side (her right ear, the hair behind it, the right side of her face) is in soft dim shade and the right background is dark and out of focus. No fire, no fireplace, no candle and no light source is visible in the frame. Keep exactly as they are: the composition, the girl's face, closed eyes, smile with the tiny fang, ears, hair, choker with the golden bell, her black shirt, her hand, her tail, the white towel, his bare shoulder, his hand, his trousers, the framing.
- avoid: 0.20 0.15 0.60 0.70; 0.32 0.22 0.36 0.40
- kuni: 0.48 0.42

Правка `purr_mirror` (gemini при одной картинке разворачивает её обратно, поэтому принята версия, сделанная вручную с двумя изображениями: `purr_mirror` как композиция и прежний `purr` как референс фона; камин остаётся слева за кадром, справа штора). В `lap` она лежит головой справа, ногами налево; здесь лицо было развёрнуто в другую сторону. Персонажи отражены, фон возвращён: камин слева.
- gen: edit purr_mirror
- prompt: {EDIT_STYLE} IMPORTANT: do NOT flip or mirror this picture. The girl's head stays on the RIGHT half of the frame with her body and tail on the LEFT, the man's hand with the towel stays at the top LEFT, his trouser leg at the bottom right: all the characters stay exactly where and how they are in this image. Only the BACKGROUND must be corrected: the white marble fireplace with the warm orange glow and the candle must be on the LEFT side of the frame, behind her cat ear (it is currently on the right; move it to the left), and the dark burgundy curtains and wall behind her ear on the right, the left background behind her tail is dim and out of focus. Keep exactly as they are: the girl's face, closed eyes, smile with the tiny fang, ears, hair, choker with the golden bell, her black shirt, her hand, her tail, the white towel, his hand, his trousers, the framing.
- avoid: 0.20 0.15 0.60 0.70
- kuni: 0.48 0.45

Правка `purr_shirt`: на фоне вместо его рубашки голое плечо; её мордочка и всё остальное как было.
- gen: edit purr_shirt
- prompt: {EDIT_STYLE} Change ONLY the small dark patch at the very top edge of the frame, above her head and left of the white towel, which is the man's shirt on his shoulder: repaint just that patch as his bare skin (a bare shoulder in the same warm firelight). The girl is NOT touched: she keeps wearing her big black shirt exactly as it is, covering her shoulder, back and arm completely, no bare skin on her at all below her neck. His black trousers at the bottom left stay. Plain, natural, nothing suggestive. Keep exactly as they are: the girl's face, closed eyes, smile with the tiny fang, ears, hair, choker with the golden bell, her black shirt, her hand, her tail, the white towel, his hand, the fireplace and the framing.
- avoid: 0.20 0.15 0.60 0.70
- kuni: 0.48 0.45
- time: night

### face_red
- gen: ref, 1216x832
- refs: docs/characters/owner/papik-dream-face.png towel
- prompt: {STYLE} Close-up of the man from the first image ({HIM}, {TOPLESS}) by the fireplace at night, firelight from the left: his whole face is deep crimson red, a comic manga blush up to the ears, eyes wide and fixed on nothing, lips pressed together, a drop of sweat on his temple, trying very hard to keep a straight face. Manga reaction shot.
- avoid: 0.25 0.05 0.50 0.90
- papik: 0.50 0.45
- time: night

### face_stoic
Ступень 1: у камина он не краснеет, держит лицо (`face_red` без румянца и сердечек): «Это просто колени. Это просто кошка.»
- gen: edit face_red
- prompt: {EDIT_STYLE} Change ONLY his face: remove the red blush from his face completely, his skin is its normal warm colour in the firelight, no sweat drop, no hearts. His expression is a stiff deadpan poker face: lips pressed together, eyebrows level, eyes fixed straight ahead on nothing, a man very deliberately keeping a straight face. Nothing else changes: keep his hair, shoulders, watch, bracelet, the fireplace and the background exactly.
- shows: каменное лицо без румянца
- avoid: 0.35 0.10 0.38 0.52
- papik: 0.52 0.35
- time: night

### cat_paw
- gen: ref, 1216x832
- refs: docs/characters/cat/cat.png docs/locations/mansion/living.webp
- prompt: {STYLE} On the wide white marble mantelpiece of the fireplace from the second image, in the middle between the two brass candlesticks, sits {CAT}, the cat from the first image. It covers its eyes with one front paw, like facepalming. The tall gilded mirror above the fireplace behind it, warm firelight from below. Comic manga shot. Only one cat, no people.
- avoid: 0.30 0.10 0.40 0.75
- cat: 0.50 0.35
- time: night

## 1.5 Имя

### kuni_name
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-shirt.png docs/locations/mansion/living.webp
- prompt: {STYLE} Medium close-up of the girl from the first two images ({KUNI}, {KSHIRT}) in the living room of the third image, sitting on the rug in front of the fire, holding a white porcelain teacup with both hands, the too-long black sleeves covering her fingers. She looks into the fire, thinking hard, then smiles a little with a tiny fang; her blue tail is raised straight up behind her. Her hair is dry now and slightly fluffy. Warm orange firelight on her face. {HANDS}.
- avoid: 0.30 0.05 0.40 0.70; 0.53 0.24 0.08 0.15
- kuni: 0.56 0.32
- time: night

### tea_stir
Его чай перед вопросом об имени: игрок размешивает его круговыми движениями (`kn::interact(gesture::Stir)`, зона —
чашка). Куня положила две ложки сахара и не размешала; он крутит ложку просто так, как фиджет.
- gen: ref, 832x1216
- refs: docs/characters/owner/papik-dream-full.png docs/locations/mansion/living.webp
- prompt: {STYLE} Close-up seen from above at a steep angle of a white porcelain teacup full of dark amber tea on a white saucer, held on the man's bare knee in black trousers, by warm firelight in the living room of the second image (the old-gold velvet sofa and the fire blurred behind). His bare LEFT hand with the silver steel wristwatch holds the saucer; his bare RIGHT hand with a very thin delicate gold chain bracelet holds a small silver teaspoon dipped in the tea. The round cup is in the middle of the picture and fills a third of its width, the surface of the tea calm with the fire reflected in it. Only hands and forearms, bare (he is shirtless), no face. {HANDS}
- avoid: 0.25 0.30 0.50 0.40
- time: night

### tea_choke_shirt
Помощник: прежняя, принятая версия `tea_choke` (он в рубашке). Исходник для правки: композиция понравилась больше.
- gen: ref, 1216x832
- refs: docs/characters/owner/papik-dream-face.png docs/characters/owner/papik-dream-full.png docs/locations/mansion/living.webp
- prompt: {STYLE} The man from the first two images ({HIM}, {TOPLESS}) on the old-gold velvet sofa in the living room of the third image by firelight: he chokes on his tea, coughing, eyes watering, a white porcelain teacup in his right hand, tea splashing, his left hand with the silver watch at his mouth. Comic manga reaction, sweat drops. {HANDS}.
- avoid: 0.30 0.05 0.45 0.70
- papik: 0.50 0.35

### tea_choke
Правка прежней версии: рубашка снята (она осталась у Куни), остальное как было.
- gen: edit tea_choke_shirt
- prompt: {EDIT_STYLE} Change only the man's clothing: he has no shirt, he is bare-chested, his slim wiry bare torso and shoulders and arms are visible with the thin gold chain on his neck, only his black trousers remain. Plain, natural, modest anime drawing, nothing suggestive. Keep exactly as they are: his face, hair, the coughing, the teacup with the splashing tea, the hand with the silver watch at his mouth, the sofa, the fireplace, the room and the framing.
- avoid: 0.30 0.05 0.45 0.70
- papik: 0.50 0.35
- time: night

## 1.6 Рубашка на ночь

### armchair
- gen: ref, 1216x832
- refs: docs/locations/mansion/living.webp docs/characters/kuni/kuni-shirt.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} The burgundy leather wingback armchair by the white marble fireplace in the living room of the first image, late at night, the fire burning low, embers glowing. In the armchair the girl from the second and third images ({KUNI}, {KSHIRT}) sleeps curled up in a ball like a cat, knees tucked under the big black shirt, her blue tail wrapped around her, cheek on the armrest, her ears twitching in her sleep. A soft beige plaid blanket covers her up to the shoulders. Calm, cosy, quiet.
- avoid: 0.30 0.15 0.45 0.60
- kuni: 0.50 0.40
- time: night

### hand_hover_clean
- gen: ref, 1216x832
- refs: armchair docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} Close-up from the same scene as in the first image: the sleeping girl's head on the armrest of the burgundy armchair, her blue cat ears and dark navy hair, eyes closed. Above her head hangs a man's left hand ({HANDS}), the silver steel watch on its wrist, his bare forearm (no sleeve), the fingers relaxed, stopped a few centimetres above her ears, not touching. Hesitation. Low warm firelight.

### hand_hover
Текст панели: «Он укрывает её пледом». Плед должен быть на ней, а не на подлокотнике (в первой версии его не было видно).
- gen: edit hand_hover_clean
- refs: sofa_sleep
- prompt: {EDIT_STYLE} The sleeping catgirl must now be clearly covered with the soft beige-and-brown checked plaid blanket (the same plaid as in the second image): it is pulled up over her body and over her shoulders up to her chin, tucked around her, so her black shirt and her body are hidden under the plaid and only her head, cat ears and hair stick out of it. The plaid must be big and clearly visible in the lower right part of the image, with clear soft folds and the checked pattern. Keep exactly as they are: the man's hand hovering above her head, the silver watch, the bare forearm; there is no sleeve and no dark fabric anywhere at the top edge of the frame: his whole arm is bare skin up to the edge; the fireplace, the burgundy armchair, her face, closed eyes, ears and hair.
- avoid: 0.25 0.45 0.50 0.50
- kuni: 0.50 0.70
- time: night

### sofa_sleep_clean
- gen: ref, 1216x832
- refs: docs/locations/mansion/living.webp armchair docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} The same living room as in the first image, from the same camera position, late at night, the fire almost out, only red embers and one candle. In the burgundy wingback armchair by the fireplace the girl from the second image sleeps curled up under the beige plaid. On the old-gold velvet sofa opposite her the man from the third image ({HIM}, {TOPLESS}) has fallen asleep sitting, head tilted back on the sofa, one arm hanging down, no laptop anywhere. Quiet, warm, dark. A wholesome, innocent scene: she is fully covered by the plaid and her big black shirt, he sleeps alone on the other piece of furniture, far from her.

### sofa_sleep
Текст панели: «На диване напротив. **Сидя. С открытым ртом.**» На `sofa_sleep_clean` рот был закрыт (gemini рисует
спящих с сомкнутыми губами, «asleep» рот не открывает) — правка открывает рот, остальное как было.
- gen: edit sofa_sleep_clean
- prompt: {EDIT_STYLE} Change only the sleeping man's face: his mouth hangs clearly OPEN in deep sleep — the jaw dropped, lips parted wide enough that the dark inside of the mouth is plainly visible, the way a tired man sleeps sitting with his head tilted back on the sofa back. Eyes stay closed, face relaxed. Keep exactly as they are: his pose, head tilted back, the arm hanging down, the silver watch, his bare torso, the old-gold sofa, the sleeping catgirl under the plaid in the armchair, the fireplace with embers, the candles, the curtains, the whole room and the light.
- shows: спит сидя, открытый рот, диван, плед, без ноутбука
- avoid: 0.40 0.20 0.40 0.50
- papik: 0.68 0.45
- kuni: 0.30 0.48
- time: night

## 1.7 Утро. Форма

### morning_shirt
- gen: ref, 1216x832
- refs: docs/locations/mansion/living.webp
- prompt: {STYLE} The same living room as in the first image, from the same camera position, but early morning: soft grey light from the tall windows, light drizzle on the glass, the fire out, ashes. On the old-gold velvet sofa a beige-and-brown checked plaid blanket lies neatly folded. The wingback armchair by the fireplace is empty. No people, no animals.
- avoid: 0.45 0.45 0.30 0.30
- time: morning

### kitchen_maid
- gen: ref, 1216x832
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} The same kitchen as in the first image, from the same camera position, morning: grey rainy light from the tall east window straight ahead, drizzle on the glass. Behind the long scrubbed oak island stands the girl from the second and third images ({KUNI}, black maid dress with SHORT PUFFED BLACK SLEEVES (puff sleeves) trimmed with a white frill at the shoulder, bare forearms, no cuffs, black bow, white frilled apron, white frilled maid headband, black stockings, black mary jane shoes) — the maid uniform exactly as in the second image, including the short puff sleeves. She stands a little awkwardly, shy proud smile with a small fang, her bare forearms and hands dusted with flour. On the island in front of her: a plate of slightly burnt toast, a white porcelain teapot and two cups of perfectly brewed tea, a bag of flour. Her blue tail sways behind her.
- avoid: 0.36 0.10 0.30 0.50; 0.47 0.32 0.07 0.11
- kuni: 0.50 0.38
- time: morning

### kitchen_maid_close
Крупный план `kitchen_maid` для «Она стоит на своём» (ветка «не горничной»): zoom 3.57 общего плана был мозаикой
(story/tests/ArtDensityTest.cpp).
- gen: closeup kitchen_maid 0.4564 0.3856 0.2865 0.3140
- time: morning
- prompt: the lower part of the maid girl's face and her torso (black maid dress with short puffed sleeves and white frill, white frilled apron, choker, long dark navy-blue hair with sky-blue ends), her blue cat tail raised behind her; the kitchen shelves with plates, two candles and a kettle on the counter at the right; a white teapot and a flour bag on the oak island in front of her.

## 1.8 03:47

### kitchen_maid_worry
- gen: edit kitchen_maid
- prompt: {EDIT_STYLE} Change only her expression and add manga effects: she keeps a stiff, forced little smile but her eyes are wide and anxious with small trembling pupils, eyebrows pulled up and together; one large hand-inked sweat drop with a white highlight at her temple; her cat ears are folded slightly back; thin dark vertical gloom hatching above her head. Keep her hair, outfit, pose, hands on the table and the kitchen exactly.
- shows: натянутая улыбка, пот и тревога
- kuni: 0.50 0.25
- avoid: 0.30 0.10 0.40 0.40
- time: morning

### mirror_grey
- gen: ref, 832x1216
- time: none
- refs: docs/locations/mansion/hall.webp docs/characters/governess/governess-full.png
- prompt: {STYLE} Morning, soft grey light. Close-up of the tall gilded carved mirror on the left wall of the entrance hall from the first image. In the mirror we see the reflection of the hall, and for a moment, inside the reflection only, a figure in a plain dove-grey floor-length Victorian dress with long sleeves and grey gloves, hands folded at the waist, like the dress in the second image; the figure is cut off by the top of the mirror frame at the collar, so there is no face and no head. In the real hall in front of the mirror there is nobody. Slightly colder and paler inside the mirror. Eerie and quiet.
- avoid: 0.25 0.25 0.50 0.55

### hall_morning_clean
- gen: ref, 1216x832
- refs: docs/locations/mansion/hall.webp
- prompt: {EDIT_STYLE} Redraw exactly this picture with every object in exactly the same place and size — the mirror, the dining-room door and the small grandfather clock in the far left corner on the left wall, the far double door with no windows, the staircase on the right, the chandelier, the floor — and change only the light: a grey rainy morning, soft cold-grey daylight from behind the camera and from the landing window, all candles in the sconces and the chandelier are out (unlit white candles). No people, no animals.

### hall_morning_grey
Первая панель 1.8. Раньше здесь и на второй панели стоял ночной `hall_clock` (свечи горят) — а на дворе утро, и рядом
утренний `clock_cat`: три кадра одних и тех же часов одним планом, два из них при разном свете в один и тот же
момент. Теперь: общий план холла утром с того же ракурса, что `hall.webp` (часы маленькие в дальнем левом углу, на северной стене окон нет). `gen: ref` с героями дважды перенёс часы на передний план; помогло в два шага: `hall_morning_clean` — тот же `hall.webp` с утренним светом, потом `edit` добавляет людей, оба героя в кадре. Кота на часах ещё нет — он появляется только на
последней панели.
- gen: edit hall_morning_clean
- refs: clock_cat docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} Add two people and change nothing else: the room, the camera, the light and every object stay exactly where they are, the grandfather clock stays small in the far left corner and has nothing on top of it (no cat). In the middle of the hall on the chessboard floor walks the man from the third image ({HIM}, {SHIRT}) from right to left, he slows down and glances at the far clock; a step behind him walks the girl from the fourth image ({KUNI}, {MAID}), the maid uniform exactly as in the fourth image, looking straight ahead, calm. Both full figures, medium-small in the frame. {HANDS}
- time: morning

### hall_morning
Холл в одном стиле с особняком столовой (`dining`, автор w22 a: серо-белый холл выглядел другим домом). Стены по канону
(docs/locations/mansion: кремовая штукатурка, белые филёнки), как вокруг часов на `clock_cat`, а не зелёные обои столовой.
- gen: edit hall_morning_grey
- refs: dining clock_cat
- prompt: {EDIT_STYLE} Make this hall look like the same rich old mansion as the dining room in the second image: the same warm, detailed painterly rendering, warm ivory tones instead of the cold grey-white. The walls are warm cream plaster with white panels and pilasters and a subtle damask pattern exactly like the wall around the grandfather clock in the third image; dark polished mahogany wainscot along the bottom of the walls like in the second image; the doors white with gilded trim, the mirror in a gilded carved frame, the grandfather clock in dark walnut. Keep EXACTLY: the camera, the room shape, the staircase with white marble steps, the black wrought-iron railing with a mahogany handrail, the black-and-white chessboard marble floor, the crystal chandelier, the small grandfather clock in the far left corner with nothing on top of it, the two people, their poses, faces, hair and clothes. A soft grey rainy morning light, all candles unlit.
- shows: утро, часы в углу, оба героя, кота нет
- avoid: 0.33 0.38 0.07 0.34; 0.46 0.44 0.07 0.10; 0.57 0.52 0.07 0.09
- papik: 0.495 0.49
- kuni: 0.605 0.56
- time: morning

### clock_dial_base
Исходник `clock_dial` (в `art/base/ch1/`): стрелки на нём слились в одну линию X—IIII (~3:50), правка ниже (интеграция w2).
Вторая панель 1.8 («Утро. А на часах ночь»). Крупный план циферблата — другой план, чем полные часы с котом рядом
(`clock_cat`), и тот же утренний свет.
- gen: ref, 832x1216
- refs: clock_cat
- prompt: {STYLE} Extreme close-up of the brass dial of exactly the same grandfather clock as in the first image, in the same grey rainy morning daylight from the left, no candlelight: the dial and the arched top with the moon-phase disc fill most of the frame, the dark walnut frame around it, below it the top of the glass door with the still brass pendulum rod. Roman numerals, the hands show exactly 3:47 — the short hour hand just before the IV, the long minute hand between the IX and the X. A thin film of dust on the glass. The twelve Roman numerals I to XII, each exactly once, in the correct order; the moon-phase arch shows only a painted moon and stars, no numbers or letters on it. Only the clock, no people, no animals.


### clock_dial_blank
Исходник `clock_dial` (в `art/base/ch1/`): циферблат без стрелок.
- gen: edit clock_dial_base
- prompt: {EDIT_STYLE} Remove both hands of the clock completely: the brass dial with its Roman numerals and engraved centre is empty, with no hands at all, only a small dark brass pin at the very centre. Everything else stays exactly the same, including the moon-phase arch and the pendulum.

### clock_dial
Вторая панель 1.8 («Утро. А на часах ночь»). Крупный план циферблата — другой план, чем полные часы с котом рядом
(`clock_cat`), и тот же утренний свет.
- gen: edit clock_dial_blank
- prompt: {EDIT_STYLE} Add only two clock hands to the empty dial, both fixed at the central pin, everything else stays exactly the same. HAND 1, the minute hand: a long, thin, dark blued-steel spade hand, its tip reaching the inner edge of the Roman numeral ring, pointing LEFT and slightly UP — just above the numeral IX, at the 47-minute tick (a little above the horizontal line through the centre). HAND 2, the hour hand: a SHORT, wider dark spade hand, only half the length of the minute hand, its tip far from the numerals, pointing RIGHT and DOWN toward the numeral IIII (almost at IIII, slightly before it). The two hands do NOT form a straight line: the minute hand points almost horizontally left, the short hour hand points down-right at about 30 degrees below horizontal, so there is a clear angle between them at the pin. An ordinary analog clock face showing the time 3:47.
- shows: циферблат 03:47, часы, утро
- avoid: 0.12 0.24 0.78 0.52

### clock_dial_papik
Вторая панель 1.8, его мысль «Утро. А на часах ночь. Как у меня.» (`ch1/Clock`): его лицо в кадре у циферблата, чтобы
мысль была его (рецензии w1–w3: «чья мысль?», хвост за край кадра не помогал).
- gen: edit clock_dial
- time: none
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} Add one thing only: in the lower-left foreground, close to the viewer, the head and shoulders of the man from the second image ({HIM}, black shirt), seen in three-quarter profile from behind his left shoulder, his face turned up and to the right towards the clock dial, looking at it, tired and thoughtful, brown eyes, mouth closed. His head and shoulder cover only the lower-left quarter of the frame, roughly the area left of and below the numerals VII and VIII; his face must be clearly visible and recognisable. No hands and no arms in the frame at all, no wristwatch, only his head, neck and the shoulder of the black shirt. Do not touch the dial and its two hands at all, copy them exactly (the long minute hand pointing left just above IX, the short hour hand pointing down-right toward IIII: 3:47), the moon-phase arch and the pendulum stay the same; every Roman numeral of the dial stays exactly as in the input image, unchanged. Same grey rainy morning daylight on his face. Exactly one man.
- shows: его лицо у циферблата 03:47, он смотрит на часы
- avoid: 0.15 0.20 0.75 0.55; 0.05 0.62 0.38 0.30
- papik: 0.22 0.78

### clock_cat_corner
Base of `clock_cat`: the cat sits stiffly on the very corner of the cornice, like a sticker, its ears cut by the frame (author, 2026-11-18).
- gen: edit hall_clock
- time: none
- refs: docs/characters/cat/cat.png
- prompt: {EDIT_STYLE} Change the light to a grey rainy morning: soft daylight, the candles in the sconces are out. On the flat top of the grandfather clock, on its small carved pediment, sits {CAT} — exactly the cat from the second image, sitting upright and looking straight into the viewer with green eyes. The clock is exactly the same and in the same place: do not touch the dial and its two hands at all, copy them exactly from the input image (the long minute hand pointing left just above IX, the short hour hand pointing down-right toward IIII: 3:47), the pendulum still. Only one cat, only one clock.
- frozen: the old picture, kept as the base of the edit

### clock_cat_lying
Base of `clock_cat`: the cat lies on top but its body and tail pass through the carved pediment (author, 2026-11-18).
- gen: edit clock_cat_corner
- time: none
- refs: docs/characters/cat/cat.png
- prompt: {EDIT_STYLE} Keep the clock, its dial and both hands, the pendulum, the walls, the doors, the floor, the grey rainy morning light and the framing exactly as they are. Change only the cat: there is very little room above the clock, so the cat now LIES on the flat top of the grandfather clock in a relaxed loaf, behind the carved pediment and to the right of the small finial, its body resting on the wood with its full weight, front paws tucked under its chest, the whole cat inside the frame with a little space above its ears. It raised its head and looks straight into the viewer with green eyes. Its long tail hangs down over the front edge of the cornice, the tip curling. A soft contact shadow under it on the wood, lit by the same grey daylight as the room (not pasted on, same rendering as the clock). The cat is exactly the cat from the second image ({CAT}), a natural real-cat pose with correct anatomy, a normal house-cat size for this clock. Only one cat, only one clock.
- frozen: the old picture, kept as the base of the edit

### clock_cat
- gen: edit clock_cat_lying
- time: none
- refs: docs/characters/cat/cat.png
- prompt: {EDIT_STYLE} Keep the clock, its dial and both hands, the pendulum, the walls, the doors, the floor, the grey rainy morning light and the framing exactly as they are. The top of this grandfather clock is a carved swan-neck pediment with two scrolls and a small finial between them: it must stay whole and solid, exactly as drawn, nothing passes through it. Fix only the cat: it lies on the flat top board of the case BEHIND the pediment, so the solid carved pediment is in FRONT of the cat and hides its belly and paws. Only the cat's head, ears and the top of its back show above the right scroll of the pediment, its chin almost resting on the scroll, peeking over it and looking straight into the viewer with green eyes. Its tail hangs down behind the right side of the case, clearly in front of the wall and behind the case's side edge, a natural real-cat pose. The cat is exactly the cat from the second image ({CAT}). Clear depth: wall at the back, cat in the middle, pediment in front. Only one cat, only one clock.
- shows: кот лежит на часах за навершием, выглядывает в камеру, утро
- avoid: 0.25 0.00 0.50 0.32
- cat: 0.50 0.10

### tea_stir_n
Кадр размешивания `tea_stir` (`gesture::Stir.frames`): ложка обходит чашку по часовой, `tea_stir` — она внизу (6 часов).
- frozen: выровнен по `tea_stir` и вклеен в него только по зоне движения (`tools/art/merge_frame.py data/img/ch1/tea_stir.webp data/img/ch1/tea_stir_n.webp 0.25 0.36 0.75 0.36`): иначе комната дрожит при смене кадров
- gen: edit tea_stir
- prompt: {EDIT_STYLE} One change only: he is stirring the tea, and the bowl of the teaspoon is now at the FAR side of the cup (the top of the cup in the picture, 12 o'clock), the right hand reaching a little further over the cup to hold it there. The tea surface swirls gently round the spoon in a soft spiral. Keep exactly as they are: the cup, the saucer, the tea's colour, his left hand with the silver watch holding the saucer, his knee in black trousers, the living room, the firelight, the camera and the framing. Only the right hand with the thin gold bracelet and the teaspoon move, the spoon stays IN the tea, its bowl under the surface.
- avoid: 0.25 0.30 0.50 0.40
- time: night

### tea_stir_e
Кадр размешивания `tea_stir` (`gesture::Stir.frames`): ложка обходит чашку по часовой, `tea_stir` — она внизу (6 часов).
- frozen: выровнен по `tea_stir` и вклеен в него только по зоне движения (`tools/art/merge_frame.py data/img/ch1/tea_stir.webp data/img/ch1/tea_stir_e.webp 0.25 0.36 0.75 0.36`): иначе комната дрожит при смене кадров
- gen: edit tea_stir
- prompt: {EDIT_STYLE} One change only: he is stirring the tea, and the bowl of the teaspoon is now at the RIGHT side of the cup (3 o'clock in the picture), close to the rim, the right hand closer to the cup. The tea surface swirls gently round the spoon in a soft spiral. Keep exactly as they are: the cup, the saucer, the tea's colour, his left hand with the silver watch holding the saucer, his knee in black trousers, the living room, the firelight, the camera and the framing. Only the right hand with the thin gold bracelet and the teaspoon move, the spoon stays IN the tea, its bowl under the surface.
- avoid: 0.25 0.30 0.50 0.40
- time: night

### tea_stir_w
Кадр размешивания `tea_stir` (`gesture::Stir.frames`): ложка обходит чашку по часовой, `tea_stir` — она внизу (6 часов).
- frozen: выровнен по `tea_stir` и вклеен в него только по зоне движения (`tools/art/merge_frame.py data/img/ch1/tea_stir.webp data/img/ch1/tea_stir_w.webp 0.25 0.36 0.75 0.36`): иначе комната дрожит при смене кадров
- gen: edit tea_stir
- prompt: {EDIT_STYLE} One change only: he is stirring the tea, and the bowl of the teaspoon is now at the LEFT side of the cup (9 o'clock in the picture), the spoon's handle lying across the middle of the cup, the right hand right over the cup. The tea surface swirls gently round the spoon in a soft spiral. Keep exactly as they are: the cup, the saucer, the tea's colour, his left hand with the silver watch holding the saucer, his knee in black trousers, the living room, the firelight, the camera and the framing. Only the right hand with the thin gold bracelet and the teaspoon move, the spoon stays IN the tea, its bowl under the surface.
- avoid: 0.25 0.30 0.50 0.40
- time: night

### clock_cat_swing_l
Кадр толчка `clock_cat` (`gesture::Tap.frames`): маятник качнулся.
- frozen: выровнен по `clock_cat` и вклеен в него только по зоне движения (`tools/art/merge_frame.py data/img/ch1/clock_cat.webp data/img/ch1/clock_cat_swing_l.webp 0.42 0.36 0.22 0.33`): иначе комната дрожит при смене кадров
- gen: edit clock_cat
- prompt: {EDIT_STYLE} One change only: the pendulum swings, at the top of its swing to the LEFT: the rod tilted about 12 degrees from vertical, the brass disc moved to the left inside the case's glass window. Keep exactly as they are: the clock case, the dial and both hands, the cat on top, the walls, the doors, the floor, the grey rainy morning light and the framing. Only the pendulum rod and its brass disc move, inside the glass of the case, and nothing else changes.
- avoid: 0.25 0.00 0.50 0.32
- time: none
- cat: 0.50 0.10

### clock_cat_swing_r
Кадр толчка `clock_cat` (`gesture::Tap.frames`): маятник качнулся.
- frozen: выровнен по `clock_cat` и вклеен в него только по зоне движения (`tools/art/merge_frame.py data/img/ch1/clock_cat.webp data/img/ch1/clock_cat_swing_r.webp 0.42 0.36 0.22 0.33`): иначе комната дрожит при смене кадров
- gen: edit clock_cat
- prompt: {EDIT_STYLE} One change only: the pendulum swings, at the top of its swing to the RIGHT: the rod tilted about 12 degrees from vertical, the brass disc moved to the right inside the case's glass window. Keep exactly as they are: the clock case, the dial and both hands, the cat on top, the walls, the doors, the floor, the grey rainy morning light and the framing. Only the pendulum rod and its brass disc move, inside the glass of the case, and nothing else changes.
- avoid: 0.25 0.00 0.50 0.32
- time: none
- cat: 0.50 0.10

## Манпу, нарисованные поверх (вместо процедурных Fx, решение автора 2026-11-10: «как мангака»)

### tea_choke_sweat
- gen: edit tea_choke
- prompt: {EDIT_STYLE} Add manga sweat drops: two or three large hand-inked teardrop-shaped sweat drops with a white highlight and a thin dark outline flying off beside her head, as a mangaka draws a nervous shock. Nothing else changes: keep her face, hair, ears, the tea and the background exactly.
- shows: капли пота у головы
- avoid: 0.20 0.20 0.60 0.60
- kuni: 0.50 0.45
- time: night

### kitchen_maid_plead
- gen: ref, 1216x832
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} Close-up of the girl from the second and third images ({KUNI}, black maid dress with SHORT PUFFED BLACK SLEEVES (puff sleeves) trimmed with a white frill at the shoulder, bare forearms, no cuffs, black bow, white frilled apron, white frilled maid headband) in the kitchen from the first image, soft grey rainy window light, the kitchen blurred and warm behind her. Her face fills the frame. Her whole body and shoulders are clearly turned about 45 degrees (a true half-turn) with one shoulder toward the viewer, only her face and eyes turned back toward the viewer, head slightly lowered and tilted, looking up at the viewer from under her lashes with big glossy pleading eyes, a deep blush, a small worried shy smile, blue cat ears drooped. Both hands are raised in front of her chest, forearms bare, the two index fingertips pressed together and poking at each other, the shy pleading finger-poke gesture, the other fingers curled loosely, exactly five fingers on each hand. She is asking for something she is afraid to ask. No sweat drops, no text.
- shows: просьба в пол-оборота, смущённый румянец, кончики указательных пальцев сведены
- avoid: 0.30 0.02 0.65 0.98
- kuni: 0.62 0.40
- time: morning

### face_red_hearts
- gen: edit face_red
- prompt: {EDIT_STYLE} Add manga flustered-heart effects: three small hand-inked pink-red hearts of different sizes floating around his head near the top corners, drawn with a pen, with soft rough outlines, plus a few small blush hatching lines on his cheeks. Nothing else changes: keep his face, expression, hair and the background exactly.
- shows: сердечки вокруг головы
- avoid: 0.20 0.20 0.60 0.60
- time: night

### porch_gloom
- gen: edit porch
- prompt: {EDIT_STYLE} Add a manga "gloom/shock" effect: hand-inked dark vertical hatching lines and dripping dark streaks hanging down from the top of the frame, thick black ink strokes of different lengths with rough hand-drawn edges, partly translucent. Nothing else changes: keep the porch, the legs, the rain and the background exactly.
- shows: тёмные штрихи шока
- avoid: 0.20 0.30 0.60 0.60
- papik: 0.354 0.205
- time: night

### porch_alert
«Так. Так. Так. Работает… Проверим.» (`01_meeting/01_rain/Bell.cpp`): не уныние, а настороженный интерес — он её увидел (w8a p40:
штриховка уныния `porch_gloom` спорила с «Проверим»).
- gen: edit porch
- prompt: {EDIT_STYLE} Add a manga "sudden attention" effect around the man's head: five or six short sharp hand-inked black emphasis strokes radiating outward from his head like a burst (the classic manga "!" alert lines), and one small hand-drawn exclamation mark floating just above his right shoulder. No dark hatching, no drips, no gloom anywhere. Nothing else changes: keep the porch, the man, the rain, the lantern and the background exactly.
- shows: линии внимания у головы, восклицательный знак
- avoid: 0.20 0.30 0.60 0.60
- papik: 0.354 0.205
- time: night

## Манпу, волна 8 L1 (остатки рецензий)

### eat_apathy
«Греть — это вставать. Вставать — это... зачем?» (`ch1/Dining`): апатия.
- gen: edit eat
- prompt: {EDIT_STYLE} Add a manga apathy mark only: a small dark grey hand-inked scribble cloud (a tangled loose ball of pen lines like a little rain cloud) hanging just above his head, with three short wavy vertical lines drooping down from it toward his hair. Nothing else changes: keep his face, the plastic fork, the container, the laptop, the paper bag, the candles and the room exactly. No text, no letters.
- shows: тучка апатии над головой, ноутбук, пластиковая вилка
- avoid: 0.33 0.05 0.36 0.52
- papik: 0.50 0.30
- time: night

### lap_em
«Эм. Давай ты сядешь.» (`ch1/Fireplace`, LapBack): неловкость.
- gen: edit lap
- prompt: {EDIT_STYLE} This is a tiny local edit of the same picture: keep the exact same camera, framing, the sofa, both people's poses and positions pixel for pixel (she lies ON the sofa on her side with her head on his lap, he sits upright with BOTH hands raised in the air, the towel in his raised right hand). Change only his face and add a manga awkward mark: he looks down at her with an awkward strained half-smile, eyebrows raised, a faint pink blush hatching on his cheeks, and one big single hand-inked sweat drop on the side of his head at his temple. Nothing else changes: keep his raised hands, the towel, her head on his lap, the sofa, the fire and the room exactly. No text, no letters.
- shows: неловкая улыбка, большая капля пота
- avoid: 0.25 0.10 0.50 0.60
- kuni: 0.66 0.57
- papik: 0.68 0.29
- time: night

### clock_dial_papik_gloom
«Утро. А на часах ночь. Как у меня.» (`ch1/Clock`): его реакция на часы.
- gen: edit clock_dial_papik
- prompt: {EDIT_STYLE} Change his expression and add a manga gloom mark over HIM, not over the clock: his eyes half-closed and dull, a tired sag of the mouth, one small hand-inked sigh puff leaving his lips; dark vertical hatching lines hang from the top of HIS head down over his hair and forehead, in the lower-left of the frame only, a few thin wavy gloom lines rising off his shoulder. Do not touch the clock dial, its two hands and the numerals at all. No text, no letters.
- shows: его лицо у циферблата, уныние
- avoid: 0.15 0.20 0.75 0.55; 0.05 0.62 0.38 0.30
- papik: 0.22 0.78
- time: none

### kuni_name_pout
«Она обижается на полсекунды» (`ch1/Name`, NameLaugh): её надутые щёки на своей маленькой панели.
- gen: edit kuni_name
- prompt: {EDIT_STYLE} Change only her face: a cute offended pout, both cheeks puffed out, lips pressed into a small pout, eyebrows drawn together, eyes half-lidded glancing sideways, a small hand-inked puff of air beside her cheek and faint pink blush lines; her ears slightly turned back. Keep her hair dark navy-blue with lighter sky-blue ends, the black shirt, the cup in her hands, the fireplace and the room exactly. No text, no letters.
- shows: надулась
- avoid: 0.30 0.05 0.40 0.70
- kuni: 0.48 0.30
- time: night

### kuni_name_sparkle
«Куни.» и «Красивое имя.» (`ch1/Name`): она светится. Манпу нарисованы в арте (openrouter), не движковый Fx::SPARKLE.
- gen: edit kuni_name
- prompt: {EDIT_STYLE} Add manga happiness manpu: a few hand-inked small four-point sparkles and tiny star glints floating around her head and cat ears, a soft warm glow around her, and faint pink blush hatch lines on her cheeks, drawn like a mangaka's pen with slightly rough edges. Nothing else changes: keep her face, smile, hair dark navy-blue with lighter sky-blue ends, the ears, the raised tail, the black shirt, the cup in her hands, the fireplace and the room exactly. No text, no letters.
- shows: светится, искры
- avoid: 0.30 0.05 0.40 0.70
- kuni: 0.48 0.30
- time: night

## Крупные планы (story/tests/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### kitchen_maid_worry_close1
Крупный план `kitchen_maid_worry` для 01_meeting/01_rain/Morning.cpp:52: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup kitchen_maid_worry 0.2912 0.5423 0.4175 0.4577
- time: morning
- prompt: the same as the first image.

### kitchen_maid_worry_close2
Крупный план `kitchen_maid_worry` для 01_meeting/01_rain/Morning.cpp:48: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup kitchen_maid_worry 0.2912 0.0000 0.4175 0.4577
- time: morning
- avoid: 0.021 0.218 0.958 0.782
- kuni: 0.500 0.546
- prompt: the same as the first image.

### shirt_on_close
Крупный план `shirt_on` для 01_meeting/01_rain/Bell.cpp:35: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup shirt_on 0.2279 0.1954 0.4644 0.5090
- time: night
- avoid: 0.241 0.000 0.689 0.697
- kuni: 0.500 0.441
- prompt: the same as the first image.

