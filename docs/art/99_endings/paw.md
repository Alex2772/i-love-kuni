# Арт: 99_endings/paw

Картинки: `data/img/99_endings/paw/`, сцены: `story/src/story/99_endings/paw/`, список id: `story/src/story/99_endings/paw/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch7.md`.

Эпилог «Не один» происходит в особняке. В `EpiloguePaw.cpp` кабинет и спальня собраны из готовых кадров особняка
и нового портрета `name_study`. Приезд Вари и Барсука и разговор у камина — из кадров `01_meeting/04_dare`. Панель `99_endings/wb_cat` остаётся
короткой вставкой из квартиры. У блока «Что стало с ними» и у общих для других концовок кадров свои места действия.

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

### phone_hand_day_close
Крупный план `phone_hand_day` для 06_finale/01_friday/Friday.cpp:180: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup phone_hand_day 0.2768 0.0433 0.4594 0.4476
- time: day
- world: irl
- avoid: 0.290 0.238 0.435 0.762
- screen: 0.3117 0.2830 0.3744 1.2689
- prompt: the same as the first image.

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

### name_study_source
Выбранный портрет Куни в кабинете. Исходник для правки: кабинет в утреннем свете, справа на столике старый Оракул.
- gen: ref, 1264x848
- refs: docs/locations/mansion/study.webp 06_finale/03_morning/m_serious_hall_conf
- prompt: A finished horizontal 3:2 panel for the same softly shaded Japanese anime manga as the two reference images. The first reference is the exact room: the mansion's study in calm pale morning daylight. The second reference is the exact adult catgirl: keep her face identity, proportions, clear blue eyes, pale skin, subtle whisker marks, dark navy bangs and blue cat ears, with no maid headband. Compose an intimate, very tight close-up of just Kuni's head and the top of her neck, her face a little right of center, both ears fully inside the picture. The bottom edge cuts her at the high neck just below her chin; there are no shoulders, no clothes, no hands, and no collar within the frame. The long navy side locks run out of the picture at the bottom, so no ends of the long hair and no light-blue or pink tips of those long locks are visible. Her head stays almost frontal with a slight turn and her blue eyes glance toward a person off camera to the left. She replies with a tiny, clearly proud and fond smile, lips slightly parted as she speaks, softly amused and at ease. Show only her. In the soft-focus background, keep recognizable portions of the first image's dark wood floor-to-ceiling bookshelves and soft pale morning light from the mansion study's tall arched window; hint at these shapes without flattening the background or switching to the entrance hall. No other characters, no desk or visible screen, no cat and no text, letters, labels, speech bubbles, captions, sound effects, borders or watermark. Keep clean expressive anime linework, soft painterly shading and natural subdued color, with quiet room around the face and both ears.
- world: house
- time: morning
- has: oracle
- hair: hidden
- outfit: hidden
- kuni: 0.48 0.73

### name_study
🐾 «А то.)»: крупный план Куни в кабинете после того, как она дописала своё имя. На столике ноутбук, на щеках тонкие усы.
- gen: edit name_study_source
- refs: 03_memory/05_cabinet/study_macbook docs/characters/kuni/kuni-face.png
- prompt: Edit image 1 in place. It is the approved final 3:2 daylight manga portrait of Kuni. Make exactly one localized change in the far-right background: on the wooden desk beside the arched window, remove the entire brass Victorian oracle device, including its circular wheel on top, base, gauges, glass bulbs and all attachments, and replace it in the same footprint and perspective with a small open thin unbranded silver laptop with a dark inactive screen and a neutral keyboard. Image 2 is a reference for the model of laptop alone; keep the daytime lighting and the exact panel and character from image 1. Place the laptop low on the same desktop, all within the rightmost 20 percent of the frame and behind Kuni's blue hair. Continue the given window frame, view and sunlight naturally through any area formerly obscured by the tall oracle. The laptop should receive the same soft focus and subtle warm daylight as the original background; it does not draw the eye away from Kuni. Exact same crop, portrait placement, face, gaze, mouth, eyes, ears, hair, exposed neckline, bookshelf, window and desk outside the tiny edit. No writing, logos, cables, other props, or additional changes. Return one full-frame edited image at the same aspect ratio and scale. Then apply the second local edit, using the canonical face reference: Make a tiny local edit on approved anime portrait image 1. Add Kuni's two short, thin catgirl whisker marks on each cheek, four marks in total, on the skin under the eyes just inside the edges where her hair crosses her cheeks. Match how the cat whiskers fan gently outward near eyebrow-to-mouth midline in image 2, the canonical portrait of this exact character. They must be delicately visible fine desaturated warm dark navy-charcoal drawn strokes, not gray scratches, facial stripes, freckles, makeup, or hair, each extending horizontally then gently bending outward. Use the same clean thin anime line work as her face, from the outer part of each cheek toward the hairline, avoid the eyes, nose, lips and center of the face. Keep the four marks on the cheeks and away from the long locks. The reference is only for the whiskers, so preserve the exact portrait from image 1 including eye placement/expression/gaze, hair, lighting and cheek shape. Do not copy the dress, cap, accessories or light background from image 2. Maintain the complete original landscape framing of image 1. Everything outside the tiny whisker regions remains intact. Return the full frame. No text.
- world: house
- time: morning
- outfit: hidden
- has: laptop
- shows: Куня с усами, ноутбук
- avoid: 0.35 0.38 0.29 0.44
- kuni: 0.48 0.73

### name_study_pink
Розовый вариант портрета. Окрашенные части длинных прядей видны по обе стороны лица в кадрировании панели.
- gen: edit name_study
- refs: 06_finale/03_morning/m_serious_hall_conf_pink
- prompt: Edit the first image as the fixed animation frame. Keep the canvas, characters, face, composition and every object in exactly the same place. Make only one local color edit: change the lower portions of the long navy-blue front locks falling down BOTH sides of the adult catgirl's face to the saturated warm pink tips seen in the second image (approximately #ff7fb0). The top, bangs, dark roots, blue cat ears, eyes and short locks stay their original blue. Use each long lock's existing shape and shading; smoothly transition from dark blue at roughly the height of her mouth to vivid rose pink above the height of her chin and keep that color down to the bottom edge. Color both the lock to the viewer's right of her chin and the skinny hanging lock on the viewer's left, so the dyed ends are clearly visible within the central horizontal comic crop even if the very bottom of the picture is cropped. Keep her face, both pairs of whisker marks, nose, mouth and exposed neck pixel-identical wherever practical. Keep the same laptop, window, furniture, outlines, shadows, crop, horizon and lighting. The second image is a swatch reference for hair color alone. No wardrobe changes, hair reshaping, additions, text, watermarks or other changes. Return one full landscape image at the same aspect ratio and scale as the first image.
- world: house
- time: morning
- outfit: hidden
- has: laptop
- shows: Куня с усами, ноутбук
- avoid: 0.35 0.38 0.29 0.44
- kuni: 0.48 0.73

### music_break
🐾 «посижу, послушаю музыку»: Куня откинулась на спинку кресла в вечернем кабинете.
- gen: ref, 1264x848
- refs: name_study 06_finale/03_morning/study_nobody
- prompt: Draw one finished horizontal 3:2 manga panel for this visual novel in the style of image 1. This is the same adult catgirl Kuni: preserve her face identity, clear blue eyes, pale skin, two fine dark whisker marks on each cheek, navy blue fringe, separate blue cat ears, and traditionally blue tips on her long front locks. Use the same night-time Gothic mansion study of image 2 as the room and lighting reference only: dark honey-brown wood bookshelves, a tall arched window with dark navy sky, warm small lamplight. Kuni is relaxing alone, sitting back in the study armchair. Show her head and only the upper neck, cropping before the collar, shoulders and outfit so no clothing is visible, in a relaxed three-quarter view with her face turned gently to the right, with a small confident lopsided smile and her lips slightly parted as she speaks. She has simple compact dark padded over-ear headphones resting over the sides of her head; her pointed blue cat ears stick up clearly. The headphones are a small detail and her face and whisker marks are the focus. Let both long strands curve forward near her jaw so their bright cornflower-to-sky-blue tips are visible, with naturally dark blue roots. Her nose and mouth are about 35 percent from the left edge, in the left half, and her head fits comfortably in the composition. The right 45 percent is open background of the softly out-of-focus dark wooden study with a window or plain paneling. Keep the table, screens and all computers completely out of frame. Only Kuni, her headphones, the armchair back and the mansion study background. No human figure or reflected figure aside from Kuni. Anime illustration with confident linework, natural proportions and soft painterly warm-against-cool night lighting. The image contains no writing, text, letters, logos, sound-effect symbols, speech bubbles, panel borders, or watermark.
- world: house
- time: night
- outfit: hidden
- shows: Куня в кресле, наушники
- avoid: 0.15 0.13 0.41 0.70
- kuni: 0.44 0.68

### music_break_pink
Тот же кадр с розовыми кончиками волос.
- gen: edit music_break
- refs: name_study_pink
- prompt: Edit the first image as a registered alternate of the exact same finished manga panel. Make only one localized color change. Change every clearly visible sky-blue dyed tip and lower highlight of Kuni's two long front locks to the same vivid warm pink as the dyed tips in image 2, about #ff7fb0, keeping the gradient from dark navy-blue above. Keep the navy bangs, dark roots, blue cat ears, blue eyes, same ink lines, skin and mouth, both sets of whisker marks, black headphones, head placement, expression, crop, bookshelf, night window, chair, warm lamp and all background colors exactly as in image 1. Preserve every lock's shape. The pink starts on the lower locks where the first image's highlights were conspicuously light blue, so it remains clearly visible around the jaw in the comic crop. Image 2 is the hair color swatch only. No added clothing, screens, objects, text, watermarks or other changes. Return one full landscape image at the same aspect ratio and scale as the first image.
- world: house
- time: night
- outfit: hidden
- shows: Куня в кресле, наушники
- avoid: 0.15 0.13 0.41 0.70
- kuni: 0.44 0.68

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
