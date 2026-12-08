# Арт: 05_beforeparty/02_irina

Картинки: `data/img/05_beforeparty/02_irina/`, сцены: `story/src/story/05_beforeparty/02_irina/`, список id: `story/src/story/05_beforeparty/02_irina/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch7.md`.

Из `ch7.md`:

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Картинки: `data/img/05_beforeparty/02_irina/`. Сцены — `story/src/story/05_beforeparty/02_irina/`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
`09-epilogues.md`. Фансервис — целомудренная камера (руки, пальцы, волосы). Текста на картинках нет: экраны, записки
и телефоны рисует движок (`screen()`), поэтому у них пустой экран и разметка `- screen:`.
Флешбэки главы 8 — выцветшие (`Tone::MONO`) версии кадров прошлых глав, новых картинок не требуют.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK_IRL: the young man from the reference (real-life version): slim, dark chestnut-brown hair with an undercut (shaved left side) and a fringe swept to the right, brown eyes, dark circles under the eyes, white tank top, a thin gold chain necklace without pendant, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist
- define IRL7: New panel for the same anime manga, in the same cold digital anime style as the prologue reference images (clean line art, cool desaturated real-world palette, ordinary modern Russian flat, no candles, no mansion).
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IRINA: Irina, a 31-year-old woman, exactly the woman of the Irina reference images (docs/characters/irina): dark chestnut-brown hair with the LEFT temple cleanly shaved (a very short buzzed undercut on her left side, the scalp visible, a crisp edge), the rest of the hair swept over to her right side and braided into one long loose braid hanging over her right shoulder down to her chest, no grey hair, no glasses, a small stud earring, brown eyes, straight nose and brows, light shadows under the eyes, a calm wry half-smile

## 7.1 Четыре пары и он

### papik_face2_flat
papik_face2 smiles under «долго смотрит… не отвечает» and «набирает… стирает» (w3 H#8): the same frame without the smile.
- gen: edit 05_beforeparty/01_invitation/papik_face2
- world: irl
- prompt: {EDIT_STYLE} Change only his mouth and eyes: NO smile at all, his lips closed in a flat straight line, the corners of his mouth slightly down, his eyes tired and fixed down on something below the frame, a blank heavy face. Everything else stays exactly the same: his hair, the tank top, the chain, the light, the flat behind him. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: night

## v4: кадры, которые заменили v3

Код `story/src/story/05_beforeparty/02_irina/` и `Edge*.cpp` стоит на новых кадрах ниже. Устаревшие v3-кадры (зонт, `party_enter`, `kuni_window`,
`movie_home`, `irina_*`, мастерская Яры, `ticket`, `bag_shirt`, `nika_call`, `e_kkkk`, `e_*dawn/door/friday`) удалены вместе с файлами.
`pinky` и `e_monitor` остались вспомогательными (`art/base/05_beforeparty/02_irina/`): это исходники правок `pinky_glass` и `e_monitor_morning`.

### irina_call_hand
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/irina/irina-full.png docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga. {STYLE} A video-call frame: Irina (first image: {IRINA}; a dark work jacket over a grey t-shirt; her look comes ONLY from the first image: hair not tied back, the shaved left temple and the long braid over her right shoulder; nothing around her neck) on her own small balcony in the evening, in the LEFT half of the frame, waist up, the evening city behind her on the right, a lit cigarette held awkwardly, not looking into the camera: her face turned a little to the LEFT side of the picture, so that her shaved LEFT temple is on the RIGHT side of the picture (as on the first image) and her braid hangs over her right shoulder on the LEFT side of the picture. No other hands, no pen, nobody else in the foreground. In the small self-view picture in the TOP RIGHT corner of the call: {PAPIK_IRL} at home in the evening, not Irina: exactly the young man of the second image, PALE skin (not tanned), tired face (the readers saw a different, tanned man there). {HANDS} {NOTEXT}
- avoid: 0.24 0.04 0.26 0.42; 0.70 0.03 0.29 0.41; 0.05 0.40 0.12 0.10
- irina: 0.36 0.28
- papik: 0.86 0.14
- time: night

### irina_call
A stray hand with a pen at the left edge of the call (w3 G#11, H#13: both waves): the same frame without it.
- gen: edit irina_call_hand
- world: irl
- prompt: {EDIT_STYLE} Change only one thing: REMOVE the stray hand holding a pen in the foreground at the far left edge of the picture; there is no hand, no pen and no fingers there any more, only the evening balcony railing and the city lights continue behind. Everything else stays exactly the same: Irina, her hair with the shaved temple and the braid, her cigarette, the self-view inset with the young man in the corner, the city, the light, the composition. {NOTEXT}
- avoid: 0.24 0.04 0.26 0.42; 0.70 0.03 0.29 0.41; 0.05 0.40 0.12 0.10; 0.29 0.12 0.15 0.30; 0.79 0.05 0.12 0.18
- irina: 0.36 0.28
- papik: 0.86 0.14
- time: night

### irina_call_day
7 «Стычка» (`Clash.cpp`): её телефон в этом звонке показывает 14:02, так что свет дневной; вечерний `irina_call` остаётся звонку гл. 7 «Вечер. Ирина звонит по видео» (`05_beforeparty/02_irina/Irina.cpp`).
- gen: edit irina_call
- world: irl
- prompt: {EDIT_STYLE} Change only the time of day: it is now the early afternoon, plain bright overcast daylight. The sky over the city is a pale grey-blue daytime sky, no dusk, no sunset glow, no lit windows, no city lights; Irina's face and the balcony are lit by soft even daylight. The self-view inset in the corner is lit by day too. Everything else stays exactly the same: Irina, her face, her hair with the shaved left temple and the long braid, the dark work jacket, the cigarette, the self-view inset with the young man, the balcony, the camera and the composition. {NOTEXT}
- avoid: 0.24 0.04 0.26 0.42; 0.70 0.03 0.29 0.41; 0.05 0.40 0.12 0.10
- irina: 0.36 0.28
- papik: 0.86 0.14
- time: day

### irina_call_ask
7.4 «я тоже тяну. молча.» / «а эту свою… в телефоне… тоже не докрашиваешь?»: она повернулась и смотрит прямо в камеру.
`irina_call` тем же кадром стоял тут третью страницу подряд (story/tests/layout/RepeatedFrameTest.cpp).
- gen: edit irina_call
- world: irl
- refs: docs/characters/irina/irina-face.png
- prompt: {EDIT_STYLE} Change only Irina's head and gaze: she has turned her face to the camera and looks straight at the viewer, frank and a little sly, one eyebrow slightly raised, the corner of her mouth tucked in, as if she has just asked an awkward question and waits. Everything else stays exactly the same: her face, hair with the shaved left temple and the long braid, the dark work jacket, the cigarette in her fingers, the self-view inset with the young man in the corner, the balcony, the evening city, the light, the camera and the composition. {NOTEXT}
- avoid: 0.24 0.04 0.26 0.42; 0.70 0.03 0.29 0.41; 0.05 0.40 0.12 0.10
- irina: 0.36 0.28
- papik: 0.86 0.14
- time: night

### irina_call_smile
7.4 «просто так, значит» / «ещё месяц.»: последний кадр звонка, её тихая усталая улыбка, глаза вниз. `irina_call` тем же
кадром стоял тут третью страницу подряд (story/tests/layout/RepeatedFrameTest.cpp).
- gen: edit irina_call
- world: irl
- refs: docs/characters/irina/irina-face.png
- prompt: {EDIT_STYLE} Change only Irina's expression: her eyes are lowered, half closed, and a small, tired, warm smile has come to her lips, the first one in the whole call; the cigarette in her fingers has a long untouched ash on it. The sky stays the same deep dark evening blue with a thin dusky glow at the horizon, exactly as dark as in the first image: no daylight. Everything else stays exactly the same: her face, hair with the shaved left temple and the long braid, the dark work jacket, the cigarette in her fingers, the self-view inset with the young man in the corner, the balcony, the evening city, the light, the camera and the composition. {NOTEXT}
- avoid: 0.24 0.04 0.26 0.42; 0.70 0.03 0.29 0.41; 0.05 0.40 0.12 0.10
- irina: 0.36 0.28
- papik: 0.86 0.14
- time: night

### irina_quit_kitchen
7.4, ночь перед звонком (`05_beforeparty/02_irina/Irina.cpp` `irinaDecides`), и две прежние ночи над заявлением в гл. 8 и 10 (`common/IrinaNights.cpp`): Ирина одна на своей кухне, заявление на экране ноутбука, рядом блокнот с эскизами и остывший кофе, на телефоне горит рабочий чат. Показано, а не пересказано, как она решается.
- gen: ref, 1216x832
- world: irl
- time: night
- phone: other
- refs: docs/characters/irina/irina-face.png docs/characters/irina/irina-full.png
- prompt: {IRL7} A small ordinary Russian kitchen at night, only the cold light of a laptop and a small lamp. Irina (first and second images: {IRINA}; in a grey home hoodie and a light t-shirt, NOT work coveralls, no respirator) sits at the kitchen table in the LEFT half of the frame, waist up, close to the camera, in three-quarter view, both hands over the laptop keyboard, her tired eyes on the laptop screen in front of her; the screen is turned away from us, we see only its cold glow on her face. On the table: a cold cup of coffee, an open sketchbook with pencil sketches of an airbrushed car hood and a helmet, and a smartphone lying face up with its screen lit. Her jaw is tight, a deep breath, no smile. Only her in the frame. {HANDS} {NOTEXT}
- shows: Ирина ночью на кухне за ноутбуком; блокнот с эскизами; телефон лежит экраном вверх
- avoid: 0.00 0.70 0.50 0.30; 0.55 0.85 0.25 0.15
- irina: 0.58 0.30

### irina_quit_keys
7.4 и гл. 8 (`common/IrinaNights.cpp`): крупно её палец над клавишей Enter, на экране ноутбука белое поле письма без читаемого текста; рядом лежит телефон, рабочий чат светится.
- gen: ref, 1216x832
- world: irl
- time: night
- phone: other
- refs: docs/characters/irina/irina-face.png
- prompt: {IRL7} Extreme close-up at night, cold light: a woman's hand (Irina's: slender, a few small old paint specks on the knuckles, short plain nails, a plain grey hoodie sleeve) hovering with one finger a centimetre over the Enter key of a laptop keyboard, not pressing. Above the keyboard the laptop screen shows a plain white blank letter field with a few short dark grey lines drawn as unreadable abstract smudges, no legible letters. At the right edge a smartphone with a lit screen shows a work chat drawn as plain grey bars, no legible text. Dark kitchen blurred behind. Only the hand, the keyboard, the screen and the phone, no face. {HANDS} {NOTEXT}
- shows: палец над Enter; письмо на экране; телефон с чатом справа
- irina_look: hidden
- avoid: 0.28 0.52 0.50 0.35; 0.77 0.58 0.23 0.30

### irina_quit_balcony
7.4, ночь перед звонком (`05_beforeparty/02_irina/Irina.cpp` `irinaDecides`): после «отправить» она вышла на балкон, в руке незажжённая сигарета, плечи опустились, взгляд в ночной город; в окне позади неё на кухне светится ноутбук.
- gen: ref, 1216x832
- world: irl
- time: night
- refs: docs/characters/irina/irina-face.png docs/characters/irina/irina-full.png
- prompt: {IRL7} Irina (first and second images: {IRINA}; a grey home hoodie over a light t-shirt, NOT work coveralls, no respirator) stands on her small apartment balcony at night in the RIGHT half of the frame, waist up in three-quarter view, leaning her forearms on the railing, an unlit cigarette held awkwardly between her fingers, her face turned to the left towards the sleeping night city with a few lit windows, and a tired, shaky, relieved half-smile with wet eyes, a sense of a heavy weight just put down. Behind her through the open balcony door the kitchen is dark, only a laptop glows on the table. Only her in the frame. {HANDS} {NOTEXT}
- shows: Ирина на балконе ночью; незажжённая сигарета; свет ноутбука на кухне позади
- avoid: 0.46 0.80 0.14 0.12; 0.85 0.50 0.15 0.15
- irina: 0.64 0.28

### irina_quit_phone
7.4, та же ночь, сразу после `irina_quit_balcony` (`05_beforeparty/02_irina/Irina.cpp` `irinaDecides`): второй кадр балкона, чтобы не давать один арт дважды подряд. Крупнее и с другой стороны: она достала телефон, большой палец над контактом брата (не звонит — «завтра позвоню брату»), кривая улыбка «я тоже делаю глупости»; незажжённая сигарета всё ещё в другой руке.
- gen: ref, 1344x756
- world: irl
- time: night
- phone: other
- refs: docs/characters/irina/irina-face.png docs/characters/irina/irina-full.png data/img/05_beforeparty/02_irina/irina_quit_balcony.webp
- prompt: {IRL7} The same night on the same balcony as the third image (same grey hoodie over a light t-shirt, same railing, same night city with a few lit windows), a closer shot from her other side. Irina (first and second images: {IRINA}; NOT work coveralls, no respirator) in the RIGHT half of the frame, chest up, in three-quarter view facing left, leaning with one forearm on the railing; in that hand the unlit cigarette between two fingers. In her other hand, held low near her chest, a smartphone with its lit screen showing a contact card drawn as one round avatar circle and plain grey bars, no legible text; her thumb rests next to it, not pressing. Her eyes are down on the phone, eyes still a little wet, and a crooked, wry, mischievous half-smile, one brow up, as if she has decided to do something silly. The cold glow of the phone lights her chin. The LEFT half of the frame is the dark night sky over the city, empty. Only her in the frame. {HANDS} {NOTEXT}
- shows: Ирина на балконе крупнее; телефон с контактом в руке; незажжённая сигарета в другой; кривая улыбка
- avoid: 0.45 0.55 0.25 0.35
- irina: 0.66 0.32

## full-w8-I2

### papik_face2_flat_close
Крупный план `papik_face2_flat` для 05_beforeparty/02_irina/Irina.cpp:115: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup papik_face2_flat 0.2846 0.2029 0.4308 0.3541
- time: night
- world: irl
- avoid: 0.036 0.000 0.929 1.000
- papik: 0.500 0.557
- prompt: the same as the first image.
