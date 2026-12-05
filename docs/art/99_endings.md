# Арт: 99_endings

Картинки: `data/img/99_endings/`, сцены: `story/src/story/99_endings/`, список id: `story/src/story/99_endings/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch7.md`.

Из `ch7.md`:

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Картинки: `data/img/99_endings/`. Сцены — `story/src/story/99_endings/`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
`09-epilogues.md`. Фансервис — целомудренная камера (руки, пальцы, волосы). Текста на картинках нет: экраны, записки
и телефоны рисует движок (`screen()`), поэтому у них пустой экран и разметка `- screen:`.
Флешбэки главы 8 — выцветшие (`Tone::MONO`) версии кадров прошлых глав, новых картинок не требуют.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible
- define IRINA: Irina, a 31-year-old woman, exactly the woman of the Irina reference images (docs/characters/irina): dark chestnut-brown hair with the LEFT temple cleanly shaved (a very short buzzed undercut on her left side, the scalp visible, a crisp edge), the rest of the hair swept over to her right side and braided into one long loose braid hanging over her right shoulder down to her chest, no grey hair, no glasses, a small stud earring, brown eyes, straight nose and brows, light shadows under the eyes, a calm wry half-smile
- define IRINA_WORK: burnt-orange work coveralls with the sleeves rolled up over a light t-shirt, small paint specks, worn grey sneakers, no respirator anywhere on her
- define YUKI: the petite catgirl sister of Kuni from the reference: exactly Kuni's design (the same face shape, small fang, cat ears, long tail, the black maid dress with short puffed sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs, white frilled apron and headband) but with long SNOW-WHITE hair, white cat ears with pink insides, a white tail, warm AMBER eyes, NO whiskers on her cheeks, and a plain black choker with NO bell

## «Что стало с ними»

### wb_nika
- gen: ref, 1216x832
- refs: docs/characters/nika/nika-full.png docs/locations/moscow/bridge.webp
- prompt: New panel for the same anime manga. {STYLE} Nika (first image) alone with a laptop and a coffee in a bright design-studio window, content, hoodie sleeves pushed up. Warm light, a quiet vignette. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- time: day

### wb_yara
- gen: ref, 1216x832
- refs: docs/characters/yara/yara-full.png docs/locations/workshop/workshop.webp
- prompt: New panel for the same anime manga. {STYLE} Yara (first image) in her own small workshop of the second image, proudly holding a blue helmet with cat ears. Warm light, a quiet vignette. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- time: day

### wb_irina_draw
The first drawing of wb_irina, her hair came out reddish-light (w3 G#3); the base of the hair-only edit.
- gen: ref, 1216x832
- refs: docs/characters/irina/irina-full.png docs/locations/workshop/workshop.webp
- prompt: New panel for the same anime manga. {STYLE} Irina (first image: {IRINA}; {IRINA_WORK}) painting a car hood with an airbrush in the workshop of the second image, relaxed, concentrated. Warm light, a quiet vignette. {HANDS} {NOTEXT}

### wb_irina
Irina's canon hair is dark chestnut, as in ch7 Irina (w3 G#3: on wb_irina it was reddish-light; full-w5-G p48, both readers: still red-haired after the first edit). Hair-only edit.
- gen: edit wb_irina_draw
- refs: docs/characters/irina/irina-face.png
- prompt: {EDIT_STYLE} Change ONLY the colour of the woman's hair: it is now dark chestnut-brown, exactly the hair colour of the woman in the second image (not black), with NO red or copper sheen, NOT light, NOT red, NOT auburn, NOT ginger, NOT blonde; the same hairstyle: the shaved left temple and the long braid over her right shoulder. Everything else stays exactly the same: her face, her warm brown eyes, the airbrush, the hood, the coveralls, the headphones on her neck, the workshop, the light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.58 0.18 0.11 0.20
- shows: dark chestnut hair
- irina: 0.63 0.27
- time: day

### wb_barsuk_grey
- gen: ref, 1216x832
- refs: docs/characters/barsuk/barsuk-full.png docs/characters/varya/varya-full.png
- prompt: New panel for the same anime manga. {STYLE} Barsuk and Varya (first and second images) on a sofa at home, a pizza box between them, Varya asking a question, Barsuk laughing. Warm light, a quiet vignette. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50

### wb_barsuk
The same Barsuk as on the balcony and at the party (w3 G#2): one grey streak in front, a dark beard.
- gen: edit wb_barsuk_grey
- refs: docs/characters/barsuk/barsuk-face.png
- prompt: {EDIT_STYLE} Change only Barsuk, the big bearded man in the red-and-black plaid flannel: he is about 25 years old, as in the second image: his short hair is DARK brown-black all over, with ONE single grey-white streak only at the front of his hair like a badger stripe; NO grey temples, NO grey sides, NO salt-and-pepper; his short full beard is completely DARK with NO grey in it; a young face without wrinkles. The same pose, the same place in the frame, the same expression and action. Everything else stays exactly the same: the blonde woman in glasses beside him, the sofa, the pizza box, the room, the warm light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.29 0.14 0.11 0.19; 0.63 0.23 0.09 0.18
- barsuk: 0.34 0.23
- varya: 0.67 0.32
- time: none

### wb_varya
- gen: ref, 1216x832
- refs: docs/characters/varya/varya-full.png docs/locations/barsuk/barsuk.webp
- prompt: New panel for the same anime manga. {STYLE} Varya (first image) in the doorway of the living room of the second image, friendly, extending a hand toward a shy stranger out of frame, as if asking her name. Warm light, a quiet vignette. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.67 0.17 0.12 0.20
- varya: 0.72 0.27
- time: evening

### wb_chats
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-maid.png docs/locations/mansion/living.webp
- prompt: New panel for the same anime manga. {STYLE} a smartphone lying on a table next to a teacup, with a small sticky note, nobody in the frame; the screen is blank. Warm light, a quiet vignette. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.30 0.30 0.40 0.50
- hair: hidden
- time: none

### wb_cat
- gen: ref, 1216x832
- refs: docs/characters/cat/cat.png docs/locations/apartment/apartment_morning.webp
- prompt: New panel for the same anime manga. {STYLE} the golden bengal cat from the first image asleep on top of a computer tower in the sunny apartment of the second image. Warm light, a quiet vignette. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- time: morning

## v4: кадры, которые заменили v3

Код `story/src/story/99_endings/` и `Edge*.cpp` стоит на новых кадрах ниже. Устаревшие v3-кадры (зонт, `party_enter`, `kuni_window`,
`movie_home`, `irina_*`, мастерская Яры, `ticket`, `bag_shirt`, `nika_call`, `e_kkkk`, `e_*dawn/door/friday`) удалены вместе с файлами.
`pinky` и `e_monitor` остались вспомогательными (`art/base/99_endings/`): это исходники правок `pinky_glass` и `e_monitor_morning`.

### wb_mei
«Что стало с ними»: Mei (w1 G#11: she was missing). Nobody is behind the account (docs/characters/mei), so the frame is the
place of her profile photo with nobody in it.
- gen: ref, 1216x832
- phone: none
- world: irl
- refs: 02_world/05_second_week/mei_profile
- prompt: New panel for the same anime manga. {STYLE} The bright window seat from the photo on the phone screen in the first image, seen as a real place and full frame: the same bright window, the same wooden sill with a cup of tea and a few fashion sketches, but NOBODY is there: an empty chair pushed back, the tea long cold with no steam, the sketches a little dusty, a pale empty light. No phone, no hand, no person anywhere. Quiet, slightly uncanny, a quiet vignette. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- time: day

## Сёстры и ИТД: 7.10 «Чаты Куни», «что стало с ними», титры, стингер

Персонажи: `docs/characters/yuki/` (Юки — сестра: внешность Куни, но белые волосы, янтарные глаза, без усов; колокольчик
только у Куни), `docs/characters/itd-chan/` (лисодевочка: рыжие волосы и глаза, лисьи уши и хвост, свободная белая
футболка, чокер «ИТД» без колокольчика). Аватарки — вспомогательные (`art/base/99_endings/`), идут в `refs` экранов. Экран
телефона нарисован артом (аватарка, пузырь голосового, цифры длительности — цифры не зависят от языка), текст поверх —
движок (`screen()` + `screenArea()` в сценарии).

### wb_yuki
«Что стало с ними» (только где Куня жива): «Юки. Через два месяца владелец забросил проект. Последнее голосовое — 0:07.
Куня его не удаляет.» Голосовое уже записано, отвечать некому: телефон погас, она одна (full-w9 программист: над
грустным текстом была счастливая Юки с телефоном, исходник — `wb_yuki_voice`).
- gen: edit wb_yuki_voice
- phone: other
- refs: docs/characters/yuki/yuki.jpg
- prompt: {EDIT_STYLE} The same girl in the same empty white room by the same window, the same outfit, hair, ears, tail and place in the frame. Change only her mood and the phone: she is alone and forgotten. The smile and the blush are gone; her golden eyes are lowered and dull, looking at nothing, her lips closed in a quiet sad line, her cat ears drooping flat to the sides, the tail lying limp on the floor. She sits hugging her knees, the phone lowered onto her knees in both loose hands, its screen DARK and off, black glass, not lit. The light from the window is colder and paler, greyish, the long shadows the same. {HANDS} {NOTEXT}
- avoid: 0.40 0.10 0.30 0.70
- purpose: Юки — та самая сестра; владелец её бросил, последнее голосовое осталось без ответа
- time: day

### wb_yuki_voice
Исходник `wb_yuki` (art/base): Юки записывает голосовое, улыбается. Над текстом про брошенный проект читалась счастливой.
- gen: ref, 1216x832
- phone: other
- refs: docs/characters/yuki/yuki.jpg docs/characters/kuni/kuni-maid.png 06_finale/02_her_chats/yuki_avatar
- prompt: New panel for the same anime manga. {STYLE} {YUKI} (her face, hair and eyes from the first and third images, the outfit and the body from the second image) sits alone on the floor by a tall bright window in an empty, almost white room, knees drawn up, holding a smartphone to her lips and recording a voice message, eyes half-closed, a small sad smile. Soft pale evening light from the window, long shadows, the room fades into white toward the edges. {HANDS} {NOTEXT}
- avoid: 0.40 0.10 0.30 0.70
- purpose: Юки — та самая сестра; её последнее голосовое
- time: day

## full-w5 leftovers

### wb_cat_moscow
«Что стало с ними», 🪂 Ника: «Кот спит на системнике — уже в Москве» stood on the old flat's sunny window (full-w5-H p47). The same cat and tower, the Moscow room of e_laptop_meow_moscow behind.
- gen: edit wb_cat
- world: irl
- refs: 99_endings/jump_nika/e_laptop_meow_moscow
- prompt: {EDIT_STYLE} Change ONLY the window and the light: through the window there are now the snowy Moscow rooftops of the second image (old five-storey houses, snow on the roofs and on the window ledge, light snowfall, a pale overcast winter sky); the light in the room is cool soft winter daylight, grey-blue, no warm golden sun, no sunbeams. Everything else stays exactly the same: the sleeping cat on the computer tower, its pose and fur, the hand stroking it, the tower, the monitor, the keyboard, the framing. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- time: day

### wb_nika_story
«Что стало с ними», Nika gone quiet (7.7 never offered): «Ника больше не пишет. В сторис — диплом и чужая кухня» stood on the happy Nika-beside-him frame (full-w5-H p65). His hand, his phone, her story on it.
- gen: edit 05_beforeparty/01_invitation/phone_irl_kuni
- world: irl
- refs: docs/characters/nika/nika-full.png docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} Exactly the same hand, smartphone, framing and blurred background as in the first image. Change ONLY what is on the phone screen: the small drawn catgirl is gone; the screen now shows a vertical social-media story photo: the young woman of the second and third images (same face, brown hair, green hoodie) standing in a bright unfamiliar kitchen (white tiles, a window with a plant, someone else's flat), smiling a little, holding up an open dark-blue diploma booklet next to her face. A thin row of short white progress bars along the very top edge of the screen, like a story. Everything outside the phone screen stays exactly the same. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- time: none
