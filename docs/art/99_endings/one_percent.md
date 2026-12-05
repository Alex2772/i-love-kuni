# Арт: 99_endings/one_percent

Картинки: `data/img/99_endings/one_percent/`, сцены: `story/src/story/99_endings/one_percent/`, список id: `story/src/story/99_endings/one_percent/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch7.md`.

Из `ch7.md`:

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Картинки: `data/img/99_endings/one_percent/`. Сцены — `story/src/story/99_endings/one_percent/`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
`09-epilogues.md`. Фансервис — целомудренная камера (руки, пальцы, волосы). Текста на картинках нет: экраны, записки
и телефоны рисует движок (`screen()`), поэтому у них пустой экран и разметка `- screen:`.
Флешбэки главы 8 — выцветшие (`Tone::MONO`) версии кадров прошлых глав, новых картинок не требуют.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK_IRL: the young man from the reference (real-life version): slim, dark chestnut-brown hair with an undercut (shaved left side) and a fringe swept to the right, brown eyes, dark circles under the eyes, white tank top, a thin gold chain necklace without pendant, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist
- define IRL7: New panel for the same anime manga, in the same cold digital anime style as the prologue reference images (clean line art, cool desaturated real-world palette, ordinary modern Russian flat, no candles, no mansion).
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define BLANKSCREEN: the screen is completely blank, plain flat dark grey-blue, with no text, no icons and no reflections of text
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible

## 🖼 «Камори»: та же ночь (IRL, псевдоконцовка)

Автор: «папик никуда не сдвинулся, просто теперь дрочит не код, а кисть. про людей забыл». Псевдоконцовка уходит из её
мира в IRL, в квартиру пролога (`docs/locations/apartment/`), и повторяет ночь пролога кадр в кадр: каждая картинка —
edit-вариант кадра пролога с той же камерой, только вместо клавиатуры и IDE — кисть и холст с Камори. Рифму делает
картинка, текст повторяет фразы пролога («Комната. Стол. Монитор.» → «…Мольберт.», «Так.», «Потом.», «Утром отвечу.»).

### e_laptop_laugh
💸 1%: he sits at the laptop and laughs, it hurts (wave o: the empty chair under «он сидит и смеётся»).
- gen: ref, 1216x832
- world: irl
- time: night
- refs: docs/locations/apartment/apartment.webp docs/characters/owner/papik-irl-full.png docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. {STYLE} The apartment of the first image at dusk, cold dim light. The real-life man from the second image: {PAPIK_IRL}, sits in the chair at the desk in front of an open laptop, turned three-quarters to us, one hand over his eyes, laughing with his mouth open but his brows knitted in pain, tears at the corner of the eye. The laptop screen glows on the left of the frame. The golden bengal cat sits on the desk watching him. {BLANKSCREEN} {HANDS} {NOTEXT}
- papik: 0.40 0.45

## Эпилоги

### e_monitor
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/apartment/apartment.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up of a desktop monitor on the desk of the apartment of the first image at DEEP NIGHT: the window on the side is dark blue night with no daylight, the only light is the cold glow of the screen and the blue computer fans, a golden bengal cat sleeping on top of the computer tower beside it. {BLANKSCREEN} {NOTEXT}
- time: night
- avoid: 0.85 0.05 0.15 0.30
- screen: 0.38 0.42 0.37 0.37

### e_empty_wallet_gloom
💸 «Какой же я еблан.»: his face was empty under it (full-w8-I1 p20, both readers).
- gen: edit 99_endings/jump_nika/e_empty_wallet
- world: irl
- prompt: {EDIT_STYLE} Add a manga gloom effect on the young man ONLY: dense dark vertical hatching lines hanging down from above over his forehead and the upper half of his face, his eyes shadowed under them, the corners of his mouth slightly down. Keep exactly as they are: his hair, the dark circles, the white tank top, the gold chain, his hands holding the phone with its blank screen, the night room, the window, the PC with the sleeping cat, the cold bluish light, the composition. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.43 0.52 0.16 0.45
- screen: 0.447 0.565 0.123 0.36
- time: night
- papik: 0.5 0.3

### e_laptop_meow
- gen: ref, 1216x832
- refs: docs/locations/apartment/apartment.webp docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. {STYLE} The empty apartment of the first image in cold dim light, the chair pulled out. An open laptop stands on the desk, glowing. The golden bengal cat sits on the desk facing the laptop screen. Nobody else. {BLANKSCREEN} {NOTEXT}
- avoid: 0.25 0.25 0.50 0.50
- screen: 0.25 0.25 0.40 0.34
- time: night

## «Что стало с ними»

### wb_barsuk_serious_grey
💸 «развели. на всё»: Barsuk reads it and does not laugh (w3 I#8: on wb_barsuk he laughed and both readers read mockery).
- gen: edit 99_endings/wb_barsuk_grey
- phone: other
- refs: docs/characters/barsuk/barsuk-face.png
- prompt: {EDIT_STYLE} Change only Barsuk and Varya's expressions and his hands: the bearded man in the red plaid shirt no longer laughs, his mouth is closed, his face serious and concerned, eyebrows drawn together a little, he looks down at a smartphone he holds in both hands in his lap; the blonde woman beside him leans toward him and looks at the phone too, worried, no smile. Everything else stays exactly the same: their clothes, his beard and hair, the sofa, the pizza box between them, the room, the warm light. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- shows: Barsuk serious, looking at his phone

### wb_barsuk_serious
The same Barsuk as everywhere (w3 G#2): one grey streak in front, a dark beard.
- gen: edit wb_barsuk_serious_grey
- phone: other
- refs: docs/characters/barsuk/barsuk-face.png
- prompt: {EDIT_STYLE} Change only Barsuk, the big bearded man in the red-and-black plaid flannel: he is about 25 years old, as in the second image: his short hair is DARK brown-black all over, with ONE single grey-white streak only at the front of his hair like a badger stripe; NO grey temples, NO grey sides, NO salt-and-pepper; his short full beard is completely DARK with NO grey in it; a young face without wrinkles. The same pose, the same place in the frame, the same expression and action. Everything else stays exactly the same: the blonde woman in glasses beside him, the sofa, the pizza box, the room, the warm light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- shows: Barsuk serious, looking at his phone
- time: none

### wb_cat_night
💸 «1% в день» (`99_endings/one_percent/EpilogueOnePercent.cpp`): the wake of the epilogue is that Thursday evening, the night of the empty wallet; the sunny wb_cat broke it (author 2026-12-03: «арты не вяжутся», night, not day). Drawn anew by the room plan (docs/locations/apartment): an edit of wb_cat kept its tower by a window, but the tower stands ON THE DESK at the far cable wall between the two monitors, the only window is on the left wall, far from it (author: «за окном другая ситуация, посмотри референс комнаты»).
- gen: ref, 1216x832
- world: irl
- time: night
- refs: docs/locations/apartment/apartment.webp 00_prologue/cat docs/characters/cat/cat.png e_monitor
- prompt: {IRL7} The same small one-room flat as the first image, at night, a closer view of the far end of the dark desk against the dark back wall with black cables hanging down it in loops: the black mid-tower PC case with a glass side panel and three glowing blue front fans stands ON the dark desk between the smaller monitor on the left and the bigger monitor on the right (both monitors glowing cold blue at the edges of the frame, as in the first and fourth images). On top of the case the golden Bengal cat of the second and third images sleeps curled up, its tail hanging down over the fans. A man's bare forearm and hand (a thin gold bracelet on the RIGHT wrist) reaches in from the right edge and gently pets the sleeping cat. NO window in this frame: only the dark cable wall behind the case. The only light is the cold blue glow of the monitors and the fans. A black keyboard on the desk in front at the bottom edge. {HANDS} {NOTEXT}
- avoid: 0.48 0.12 0.52 0.30
- shows: кот спит на системнике на столе между мониторами; рука гладит кота; ночь, свет от мониторов и вентиляторов
