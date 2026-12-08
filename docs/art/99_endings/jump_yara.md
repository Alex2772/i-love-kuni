# Арт: 99_endings/jump_yara

Картинки: `data/img/99_endings/jump_yara/`, сцены: `story/src/story/99_endings/jump_yara/`, список id: `story/src/story/99_endings/jump_yara/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch7.md`.

Из `ch7.md`:

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Картинки: `data/img/99_endings/jump_yara/`. Сцены — `story/src/story/99_endings/jump_yara/`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
`09-epilogues.md`. Фансервис — целомудренная камера (руки, пальцы, волосы). Текста на картинках нет: экраны, записки
и телефоны рисует движок (`screen()`), поэтому у них пустой экран и разметка `- screen:`.
Флешбэки главы 8 — выцветшие (`Tone::MONO`) версии кадров прошлых глав, новых картинок не требуют.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK_OUT: the young man from the reference (real-life version, going out; NO glasses): slim, younger and more tired than a model, pale skin, dark chestnut-brown hair with an undercut (shaved left side) and a messy fringe swept to the right, brown eyes, dark circles under the eyes, a black zip hoodie worn open over a white tank top, dark grey jeans, black sneakers, a thin gold chain necklace without pendant, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist
- define PAPIK_IRL: the young man from the reference (real-life version): slim, dark chestnut-brown hair with an undercut (shaved left side) and a fringe swept to the right, brown eyes, dark circles under the eyes, white tank top, a thin gold chain necklace without pendant, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist
- define IRL7: New panel for the same anime manga, in the same cold digital anime style as the prologue reference images (clean line art, cool desaturated real-world palette, ordinary modern Russian flat, no candles, no mansion).
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define CAT: the golden bengal cat from the reference, leopard-like rosettes on golden fur, green eyes
- define BLANKSCREEN: the screen is completely blank, plain flat dark grey-blue, with no text, no icons and no reflections of text
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible

## 🖼 «Камори»: та же ночь (IRL, псевдоконцовка)

Автор: «папик никуда не сдвинулся, просто теперь дрочит не код, а кисть. про людей забыл». Псевдоконцовка уходит из её
мира в IRL, в квартиру пролога (`docs/locations/apartment/`), и повторяет ночь пролога кадр в кадр: каждая картинка —
edit-вариант кадра пролога с той же камерой, только вместо клавиатуры и IDE — кисть и холст с Камори. Рифму делает
картинка, текст повторяет фразы пролога («Комната. Стол. Монитор.» → «…Мольберт.», «Так.», «Потом.», «Утром отвечу.»).

### e_yara_site
🪂 Яра, «те же грабли, что с Верой» (`docs/characters/owner/README.md`, концовки): три ночи он верстает ей сайт мастерской, ебашит как лошадь; она спит на его диване в комбинезоне. «За компом было интереснее» из гл. 6 — снова, только теперь в одной комнате. Вторые грабли, «первая, кто согласилась. я боялся, что ничего получше в моей жизни не будет», — его мысль кадром выше, на `alone_drink_irl2` (EDITS.md w1 №5).
- gen: ref, 1216x832
- world: irl
- time: night
- refs: docs/locations/apartment/apartment.webp docs/characters/yara/yara-full.png docs/characters/owner/papik-irl-full.png docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. {STYLE} The real-life apartment of the first image at night, ordinary small Russian flat, cool desaturated palette, the only light is the computer monitor. In the foreground on the RIGHT the real-life man from the third image: {PAPIK_IRL}, NO glasses, sits hunched at his desk typing on the keyboard, face lit blue by the big monitor, exhausted and stubborn, an energy drink can and a cold mug by the keyboard. The monitor faces three-quarters to the viewer: {BLANKSCREEN}. Behind him in the background on the LEFT, on the sofa, Yara (the girl of the second image: black hair in a messy high bun, charcoal-grey work coveralls with paint stains, paint on her hands, black work boots still on) is asleep curled up on her side, one paint-stained hand hanging down. {CAT} sleeps on top of the PC case. They are in one room but apart. {HANDS} {NOTEXT}
- screen: 0.35 0.28 0.24 0.46
- avoid: 0.00 0.50 0.32 0.30; 0.70 0.30 0.22 0.30; 0.09 0.57 0.06 0.06; 0.75 0.46 0.08 0.14
- yara: 0.12 0.60
- papik: 0.79 0.52
- has: cat

### e_yara_evening_oldphone
Прежняя `e_yara_evening` (файл в `art/base/99_endings/jump_yara/`): телефон не по канону (синий задник, две камеры в вертикальной «таблетке»); база правки телефона (автор, 2026-11-22).
- gen: ref, 1216x832
- refs: docs/locations/apartment/apartment.webp docs/characters/yara/yara-full.png docs/characters/owner/papik-irl-full.png docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. {STYLE} The apartment of the first image in the evening, a warm desk lamp. On the left Yara (second image) sits on the floor by the low table, alone with an airbrush, painting a blue helmet with cat ears, absorbed, her back half to him. On the right the real-life man from the third image: {PAPIK_IRL}, sits at his desk with his face lit by his smartphone, scrolling, not looking at her. Between them on the table two mugs, no steam. Behind him on the desk the computer monitor glows. The golden bengal cat sleeps on top of the PC case. Two people in one room, each alone. {BLANKSCREEN} {HANDS} {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### e_yara_evening
🧡 Яра, the last frame (wave o: the old frame repeated her asleep at dawn under «он за столом, Яра красит шлем, две чашки остыли»).
- gen: edit e_yara_evening_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone in the hand of the young man in the white tank top: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: him, his face, hair, chain, bracelet, watch and pose; the woman at the table with the helmet, the cat on the computer, the room, the window, the light and the framing. Exactly one such phone. No text, no letters.
- world: irl
- time: night
- yara: 0.25 0.60
- papik: 0.72 0.45
- screen: 0.49 0.41 0.12 0.14

## Эпилоги

### e_stencil_fade
- gen: ref, 1216x832
- refs: 06_finale/01_friday/py_wrist docs/characters/owner/papik-irl-full.png
- world: irl
- purpose: 🪂 Яра, месяц спустя, другая пятница у Барсука: кошка маркером с её тусича (py_wrist) почти смылась — «перерисую в субботу»
- prompt: New panel for the same anime manga, the same art style as the first image. {STYLE} Close-up at a friends' apartment party in the evening: a man's RIGHT wrist coming out of the cuff of an open BLACK hoodie sleeve (the real-life man of the second image), a thin gold bracelet on it, held out palm up in a woman's paint-stained hand; on the inside of the wrist the same small black marker line drawing of a sitting cat as in the first image, but a month old: faded to pale grey, broken lines, half washed away, barely there. Behind them, out of focus: a warm indoor living room at night, string lights (fairy lights) bokeh. Warm indoor lamp light, evening, NOT daylight, NOT outdoors, no ground or sand. Exactly five fingers on each hand. {HANDS} {NOTEXT}
- time: night

## full-w8-I2

### e_yara_evening_close
Крупный план `e_yara_evening` для 99_endings/jump_yara/EpilogueJumpYara.cpp:84: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup e_yara_evening 0.2740 0.2431 0.5519 0.4537
- time: night
- world: irl
- papik: 0.808 0.456
- screen: 0.391 0.368 0.217 0.309
- prompt: the same as the first image.

## 7.11 Пятница с Ярой: тусич, балкон, кошка на запястье, ночь (WP3, 2026-12-03)

Одна вечеринка за прохождение (`06_finale/01_friday/PartyYara.cpp`, `06_finale/01_friday/YaraNight.cpp`): они приходят вместе, Варя и Барсук их шипперят,
свой момент на балконе по её инициативе, кошка маркером на запястье (жест `gesture::Hold`), выход с «спроси хотя бы»,
и, если оба сказали «да», ночь у него. Яра — канон `docs/characters/yara` (не `yara-edge.png`: это только день края).
Его кровать — двуспальная (`e_bed_morning_double`).

### e_yara_part
🪂 Яра, через год: спокойно расходятся у её гаража (мастерская аэрографии). День, дверь гаража открыта, обнимаются коротко, без слёз.
- purpose: тихий конец: никто не виноват
- gen: ref, 1216x832
- world: irl
- time: day
- refs: 03_memory/04_edge/garage_wide docs/characters/yara/yara-full.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} The same row of garage boxes as in the first image on a calm grey autumn day, one box door rolled open showing a small paint workshop inside (a spray booth curtain, shelves of paint cans, a blue motorcycle helmet with cat ears on a stand). In front of it Yara, the girl of the second image (black hair in a messy high bun, freckles, paint-stained charcoal-grey work coveralls with the sleeves tied around her waist over a black t-shirt), and the real-life young man of the third image ({PAPIK_OUT}, a backpack on one shoulder) hug briefly, a loose friendly hug, her cheek on his shoulder, both with calm sad small smiles, eyes closed. A few yellow leaves on the asphalt. Exactly two people, each with two hands. {HANDS} {NOTEXT}
- shows: у её гаража днём, коротко обнимаются, спокойно
- avoid: 0.32 0.23 0.12 0.17; 0.37 0.13 0.12 0.17
- yara: 0.38 0.32
- papik: 0.43 0.22
