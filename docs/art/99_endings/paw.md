# Арт: 99_endings/paw

Картинки: `data/img/99_endings/paw/`, сцены: `story/src/story/99_endings/paw/`, список id: `story/src/story/99_endings/paw/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch7.md`.

Из `ch7.md`:

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Картинки: `data/img/99_endings/paw/`. Сцены — `story/src/story/99_endings/paw/`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
`09-epilogues.md`. Фансервис — целомудренная камера (руки, пальцы, волосы). Текста на картинках нет: экраны, записки
и телефоны рисует движок (`screen()`), поэтому у них пустой экран и разметка `- screen:`.
Флешбэки главы 8 — выцветшие (`Tone::MONO`) версии кадров прошлых глав, новых картинок не требуют.

## Общее

- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define BLANKSCREEN: the screen is completely blank, plain flat dark grey-blue, with no text, no icons and no reflections of text
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible

## 7.1 Четыре пары и он

### phone_hand_day
The same hand and phone by day (PhoneClockTest: 14:02, 14:10, 17:40, 07:12 on the night frame).
- gen: edit 05_beforeparty/01_invitation/phone_hand
- world: irl
- prompt: {EDIT_STYLE} Change only the light: it is now daytime. Behind the phone the same small flat is lit by soft grey daylight from the window, the sky outside the window is pale and cloudy, no city lights, no night, the lamp is off, the monitor is dim. The same hand, the same wristwatch, the same phone in the same place and size with the same blank screen, the same out-of-focus room and composition. {NOTEXT} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- screen: 0.42 0.17 0.172 0.568
- time: day

## 🖼 «Камори»: та же ночь (IRL, псевдоконцовка)

Автор: «папик никуда не сдвинулся, просто теперь дрочит не код, а кисть. про людей забыл». Псевдоконцовка уходит из её
мира в IRL, в квартиру пролога (`docs/locations/apartment/`), и повторяет ночь пролога кадр в кадр: каждая картинка —
edit-вариант кадра пролога с той же камерой, только вместо клавиатуры и IDE — кисть и холст с Камори. Рифму делает
картинка, текст повторяет фразы пролога («Комната. Стол. Монитор.» → «…Мольберт.», «Так.», «Потом.», «Утром отвечу.»).

### balcony_earbud_irl
🐾 «Снова пятница у Барсука», after «что стало с ними» (w2 G#11: her line in his earpiece floated over Barsuk, and there was no
earbud on him). The same balcony, a white earbud in his ear: her whisper's tail goes to it.
- gen: edit 06_finale/01_friday/balcony_barsuk_irl
- world: irl
- time: night
- prompt: {EDIT_STYLE} Change only one thing: the slim young man in the black hoodie on the right now has a small white wireless earbud in his visible ear, clearly visible against his dark hair, and his head is tilted a little toward it, listening, the corner of his mouth slightly up. Everything else stays exactly the same: Barsuk, the cigarette, the clothes, the poses, the balcony, the city, the light. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.25 0.30 0.07 0.17; 0.62 0.15 0.10 0.14
- barsuk: 0.28 0.38
- papik: 0.67 0.22

## Эпилоги

### e_bed_morning_double
🐾 «Утром. Пустая половина кровати.»: the bed is his full-size double (ref 02_world/04_care/door_light), the half beside him is empty
and smooth, the second pillow untouched (full-w8-G p52, both readers: on e_bed_morning there was no second half to be empty).
- gen: edit 99_endings/baby/e_bed_morning
- refs: 02_world/04_care/door_light
- prompt: {EDIT_STYLE} Change only the bed. He now sits on the near edge of a wide full-size double bed (the double bed of the second image) that fills the lower right of the room up to the desk: two pillows side by side at its head against the wall; on his side the duvet is thrown back and rumpled, the other half of the bed is empty, the sheet there smooth and flat, its pillow untouched and plumped, with soft morning sunlight falling across that empty half. His pose, face, clothes, the window, the desk and the monitor stay exactly as they are. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.45 0.25 0.10 0.14
- he: 0.49 0.32
- time: morning
- has: double_bed
- shows: двуспальная кровать; пустая половина; вторая подушка нетронута

## v4: кадры, которые заменили v3

Код `story/src/story/99_endings/paw/` и `Edge*.cpp` стоит на новых кадрах ниже. Устаревшие v3-кадры (зонт, `party_enter`, `kuni_window`,
`movie_home`, `irina_*`, мастерская Яры, `ticket`, `bag_shirt`, `nika_call`, `e_kkkk`, `e_*dawn/door/friday`) удалены вместе с файлами.
`pinky` и `e_monitor` остались вспомогательными (`art/base/99_endings/paw/`): это исходники правок `pinky_glass` и `e_monitor_morning`.

### e_reads
🐾 «а ты проверь. посмотри в записях»: he reads her diary (w1 G#10: readers did not see his turn from «жаль не
настоящая» to «ей не нужна оболочка»). The same frame as e_tears_morning, before the tears, in the warm morning light of
e_monitor_morning (one light in the beat).
- gen: edit 04_crisis/03_delta/e_tears_morning
- world: irl
- refs: 04_crisis/03_delta/e_monitor_morning docs/characters/owner/papik-irl-full.png
- prompt: {EDIT_STYLE} The same young man, the same room, the same camera. Change only this: his hand is no longer at his mouth, it rests on the edge of the desk; his face is dry, NO tears; he leans a little toward the monitor and reads it intently, eyes on the screen, eyebrows slightly raised, lips a little parted, as if he has just read something he did not expect. The light becomes the warm golden morning sun of the second image coming from the window, the monitor glow soft on his face. He is the real-life man of the third image, NOT a handsome model: younger and more tired, pale skin, his dark chestnut-brown hair darker and messier with the fringe falling over his eyes, heavy tired eyelids and clear dark circles under the eyes; NO eyeglasses. The tank top, the gold chain, the bracelet stay exactly the same. {HANDS} {NOTEXT}
- time: morning
- avoid: 0.40 0.05 0.50 0.65; 0.45 0.24 0.18 0.27
- he: 0.52 0.38
- shows: he reads the monitor; the IRL face, dark circles (w3 G#4: the smooth «mansion» look the same morning as p33)

### e_reads_wet
The second silent frame of the same beat: what he read reached him.
- gen: edit e_reads
- world: irl
- prompt: {EDIT_STYLE} The same young man, the same pose, the same room and the same warm morning light. Change only his face: his brown eyes are wet and glistening, ONE small tear just gathering at the corner of one eye (not running down), his eyebrows soft, and a small, quiet, disbelieving smile at the corner of his lips, as if he has understood something warm. The dark circles under his eyes, his pale tired skin and his dark messy hair stay exactly as they are. Everything else stays exactly the same. {HANDS} {NOTEXT}
- time: morning
- avoid: 0.40 0.05 0.50 0.65
- he: 0.62 0.30
- shows: wet eyes; a small smile

### e_shoulder_morning
💀 «rm -rfv kuni»: the monitor over his shoulder in the same morning while her files scroll by (author 2026-11-14: «он
смотрит, как удаляются файлы»). Another frame than the e_monitor_morning crops (RepeatedFrameTest).
- gen: edit 04_crisis/03_delta/e_monitor_morning
- world: irl
- refs: 04_crisis/03_delta/e_tears_morning 00_prologue/monitor_shoulder
- prompt: {EDIT_STYLE} New camera, the same room, monitor, cat on the tower and the same warm golden morning light: an over-the-shoulder shot from behind the young man of the second image sitting at this monitor, like the third image. In the lower left foreground, slightly out of focus, the back of his head with the messy dark chestnut-brown hair with the undercut, his bare shoulder with the white tank top strap and the thin gold chain at the back of his neck, warm sunlight on his hair and shoulder. Beyond his shoulder, in the right two thirds of the image, the same monitor faces us almost straight on, its screen an empty evenly lit dark surface: {BLANKSCREEN}. His right hand rests on the keyboard in front of it. NO eyeglasses. {HANDS} {NOTEXT}
- time: morning
- papik: 0.25 0.35
- screen: 0.37 0.41 0.38 0.41

## full-w8-I2

### e_monitor_morning_close2
Крупный план `e_monitor_morning` для 99_endings/paw/EpiloguePaw.cpp:99: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup 04_crisis/03_delta/e_monitor_morning 0.3104 0.3907 0.5090 0.4185
- time: morning
- world: irl
- screen: 0.137 0.070 0.727 0.884
- prompt: the same as the first image.
