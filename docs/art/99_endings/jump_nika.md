# Арт: 99_endings/jump_nika

Картинки: `data/img/99_endings/jump_nika/`, сцены: `story/src/story/99_endings/jump_nika/`, список id: `story/src/story/99_endings/jump_nika/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch7.md`.

Из `ch7.md`:

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Картинки: `data/img/99_endings/jump_nika/`. Сцены — `story/src/story/99_endings/jump_nika/`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
`09-epilogues.md`. Фансервис — целомудренная камера (руки, пальцы, волосы). Текста на картинках нет: экраны, записки
и телефоны рисует движок (`screen()`), поэтому у них пустой экран и разметка `- screen:`.
Флешбэки главы 8 — выцветшие (`Tone::MONO`) версии кадров прошлых глав, новых картинок не требуют.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK: the slim young man from the reference (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, brown eyes, calm face; black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, a thin plain gold chain necklace with NO pendant, a silver steel wristwatch on his LEFT wrist, a very thin delicate gold chain bracelet on his RIGHT wrist, black trousers
- define PAPIK_OUT: the young man from the reference (real-life version, going out; NO glasses): slim, younger and more tired than a model, pale skin, dark chestnut-brown hair with an undercut (shaved left side) and a messy fringe swept to the right, brown eyes, dark circles under the eyes, a black zip hoodie worn open over a white tank top, dark grey jeans, black sneakers, a thin gold chain necklace without pendant, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist
- define PAPIK_IRL: the young man from the reference (real-life version): slim, dark chestnut-brown hair with an undercut (shaved left side) and a fringe swept to the right, brown eyes, dark circles under the eyes, white tank top, a thin gold chain necklace without pendant, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with short puffed sleeves ending at the upper arm with a small white frill, bare forearms and wrists, no cuffs, with a black bow, white frilled apron, white frilled headband, black stockings
- define IRL7: New panel for the same anime manga, in the same cold digital anime style as the prologue reference images (clean line art, cool desaturated real-world palette, ordinary modern Russian flat, no candles, no mansion).
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define CAT: the golden bengal cat from the reference, leopard-like rosettes on golden fur, green eyes
- define BLANKSCREEN: the screen is completely blank, plain flat dark grey-blue, with no text, no icons and no reflections of text
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define POV: First-person point of view through the young man's own eyes (a POV shot): the viewer IS him. NO man in the frame: no male face, no male head, no male shoulders or torso, nobody else in the room; at most his own hands and forearms entering from the bottom edge of the frame, light warm skin (as the young man of the hands reference), a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist. She looks straight at the viewer.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible
- define IRINA: Irina, a 31-year-old woman, exactly the woman of the Irina reference images (docs/characters/irina): dark chestnut-brown hair with the LEFT temple cleanly shaved (a very short buzzed undercut on her left side, the scalp visible, a crisp edge), the rest of the hair swept over to her right side and braided into one long loose braid hanging over her right shoulder down to her chest, no grey hair, no glasses, a small stud earring, brown eyes, straight nose and brows, light shadows under the eyes, a calm wry half-smile

## 🖼 «Камори»: та же ночь (IRL, псевдоконцовка)

Автор: «папик никуда не сдвинулся, просто теперь дрочит не код, а кисть. про людей забыл». Псевдоконцовка уходит из её
мира в IRL, в квартиру пролога (`docs/locations/apartment/`), и повторяет ночь пролога кадр в кадр: каждая картинка —
edit-вариант кадра пролога с той же камерой, только вместо клавиатуры и IDE — кисть и холст с Камори. Рифму делает
картинка, текст повторяет фразы пролога («Комната. Стол. Монитор.» → «…Мольберт.», «Так.», «Потом.», «Утром отвечу.»).

### e_laptop_meow_moscow
🪂 Ника, the last frame: «Утро в Москве… кот сидит между экраном и Никой» (e_laptop_meow was his empty flat at night; n_jump_nika, both readers).
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/nika/nika-full.png docs/characters/cat/cat.png
- prompt: {IRL7} A small rented Moscow room in soft grey morning light from a window with snowy rooftops. On a narrow bed by the wall Nika (first image: dark ash-brown choppy hair) sleeps under a blanket, only her hair and one hand seen. On the small desk beside the bed an open laptop glows; between the laptop and the sleeping Nika sits {CAT} (second image), looking at the screen. Calm, warm, a little messy: a mug, a hoodie on the chair. {BLANKSCREEN} {NOTEXT}
- avoid: 0.02 0.02 0.40 0.30
- screen: 0.17 0.38 0.30 0.25
- time: day

## Эпилоги

### e_cat_leaves_irl
- gen: ref, 1216x832
- refs: docs/locations/apartment/apartment.webp docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. {STYLE} Match the first reference: the apartment at night, window on the left, desk and computer tower at the back, bed on the right, no door visible. The golden Bengal cat from the second reference walks left across the bed, head turned three-quarter towards the viewer; curved motion lines show its jump from the computer. Nobody else in the frame. {NOTEXT}
- avoid: 0.67 0.55 0.21 0.40
- time: night

### e_empty_wallet
- gen: ref, 1216x832
- refs: docs/locations/apartment/apartment.webp docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up in the apartment of the first image: {PAPIK_IRL}'s hand (second image) holds a smartphone toward the viewer, cold bluish light, the lamp off. {BLANKSCREEN} {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.43 0.52 0.16 0.45
- screen: 0.447 0.565 0.123 0.36
- time: night
- papik: 0.5 0.3

### e_platform
- gen: ref, 1216x832
- refs: docs/locations/moscow/platform.webp docs/characters/nika/nika-full.png docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga. {STYLE} The station platform of the first image, a cold morning. Nika (second image, in her faded dark-green hoodie with headphones around her neck) waves with a wide tired smile; {PAPIK_IRL} (third image) in a jacket with a travel bag steps off the train toward her, breath visible in the cold. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- nika: 0.65 0.40
- he: 0.35 0.45

### e_platform2
«Кот едет с ним», but there was no cat at the station (wave s, both 🪂 Nika readers): the cat in a carrier in his hand.
- gen: edit e_platform
- refs: docs/characters/cat/cat.png
- prompt: {EDIT_STYLE} Add only one thing: in his free hand (the one not holding the train door) the young man now carries a small pet carrier with a mesh front, and through the mesh the golden bengal cat of the second image looks out, {CAT}. Everything else stays exactly the same: the man, his bag, Nika waving, the train, the station, the light. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.34 0.28 0.07 0.11; 0.74 0.40 0.07 0.12
- nika: 0.78 0.46
- has: cat
- papik: 0.38 0.33
- time: day

### e_nika_late
🪂 Nika, «Она неудобная. Опаздывает…»: the epilogue repeated the bridge of ch7 (wave s, both readers); a new everyday frame.
- gen: ref, 1216x832
- phone: other
- world: irl
- refs: docs/characters/nika/nika-full.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} A Moscow street by a small coffee shop on a grey cold evening, wet pavement, shop lights. Nika (first image: tired young woman, faded dark-green hoodie, headphones around her neck, a backpack) hurries up late, a phone pressed to her ear, talking and rolling her eyes, waving one hand at him apologetically; {PAPIK_OUT} (second image) waits by the door holding two paper coffee cups, a patient crooked half-smile. Exactly two people, each with two hands. {HANDS} {NOTEXT}
- avoid: 0.55 0.02 0.43 0.40
- nika: 0.35 0.40
- he: 0.70 0.40
- time: day

## v4: кадры, которые заменили v3

Код `story/src/story/99_endings/jump_nika/` и `Edge*.cpp` стоит на новых кадрах ниже. Устаревшие v3-кадры (зонт, `party_enter`, `kuni_window`,
`movie_home`, `irina_*`, мастерская Яры, `ticket`, `bag_shirt`, `nika_call`, `e_kkkk`, `e_*dawn/door/friday`) удалены вместе с файлами.
`pinky` и `e_monitor` остались вспомогательными (`art/base/99_endings/jump_nika/`): это исходники правок `pinky_glass` и `e_monitor_morning`.

### phone_kuni
- gen: ref, 832x1216
- world: house
- refs: docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Over-the-shoulder close-up of {PAPIK} (second image) holding a smartphone toward the viewer; on its glowing screen {KUNI} (first image, short puffed black sleeves with a white frill at the shoulder, bare forearms, no cuffs) stands full height, arms crossed, a small smile; a soft cool glow on his hand. The room is blurred. {HANDS} {NOTEXT} {IPHONE}
- purpose: кадр «она на экране телефона, во весь рост»: 7.1, 7.2, 7.3, 7.7, эпилог 🐾
- hair: hidden

### yara_balcony_lamp
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/apartment/apartment.webp docs/characters/yara/yara-full.png
- prompt: New panel for the same anime manga. {STYLE} The balcony door and the desk of his apartment (first image) at night, one desk lamp, a blue helmet on the table with cat-ear stencils, an airbrush case open; Yara (second image, hands in blue paint) bends over it. Cold light of the apartment but warmer under the lamp. {HANDS} {NOTEXT}
- yara: 0.66 0.25
- time: night

### yara_balcony_sandpaper
7.5 «ну. мне тут до утра. шкурка, грунт, лак. не обязан, если что.»: она откинулась на стуле со шкуркой в руке и смотрит
через стол на него. `yara_balcony_lamp` тем же кадром стоял тут третью страницу подряд (story/tests/layout/RepeatedFrameTest.cpp).
- gen: edit yara_balcony_lamp
- world: irl
- refs: docs/characters/yara/yara-face.png
- prompt: {EDIT_STYLE} The same balcony desk at night, the same lamp, the blue helmet, the open airbrush case, the bottles, the window and the light, the same girl in the same paint-stained work jacket and messy bun, in the same place in the frame. Change only her pose and face: she has sat back in the chair, away from the helmet, one hand resting on the table holding a folded sheet of grey sandpaper, the other hand rubbing the back of her neck; she looks up across the table straight at the viewer, tired but trying to look casual, a small crooked half smile, eyebrows slightly raised, as if she has just said "you don't have to stay". Her fingers still stained with blue paint. {HANDS} {NOTEXT}
- yara: 0.66 0.25
- time: night

### yara_wrist
7.5: «Она берёт его руку. Кладёт трафарет на запястье. Ведёт аэрографом» — кошка на запястье должна быть нарисована (QA 2026-11-12).
- gen: ref, 1216x832
- world: irl
- refs: yara_balcony_lamp docs/characters/yara/yara-full.png
- prompt: New panel for the same anime manga, same style and the same desk lamp light as the first image. Close-up on the desk under the lamp: Yara (second image, short dark hair in a bun, paint-stained jacket, blue paint on her fingers) holds a young man's bare forearm flat on the desk with one hand (his black hoodie sleeve is rolled up to the elbow, a silver watch on that wrist pushed up out of the way) and with the other hand sprays with a small airbrush pen through a paper stencil laid on the inside of his wrist; under the stencil a tiny blue cat silhouette is already visible on his skin. Her face is close, concentrated, lips pursed as if blowing on the paint. Only his forearm and hand are visible from him, nothing else of him. Exactly two of her hands and one of his. {NOTEXT}
- avoid: 0.02 0.02 0.40 0.35; 0.54 0.04 0.30 0.40
- yara: 0.68 0.24
- papik: 0.06 0.04
- time: night

### yara_wrist_stencil
7.5: трафарет уже на запястье, краски ещё нет — игрок держит руку неподвижно (`gesture::Hold`), пока она красит.
- frozen: выровнен по `yara_wrist` и вклеен в него только по запястью, трафарету и аэрографу (`tools/art/merge_frame.py data/img/99_endings/jump_nika/yara_wrist.webp data/img/99_endings/jump_nika/yara_wrist_stencil.webp 0.3 0.3 0.55 0.65`): иначе комната дрожит при смене кадров
- gen: edit yara_wrist
- world: irl
- prompt: {EDIT_STYLE} The paper stencil stays EXACTLY where it is in the input image: the same place on his wrist, the same size, the same shape and angle, nothing about it moves. One change only: there is no blue paint on his skin and none on the paper stencil yet: the stencil on the inside of his wrist is clean white paper with the small cat-shaped hole cut in it, his bare skin shows through the hole, no blue cat yet. The airbrush pen is held just above it, about to spray. Keep exactly the same: Yara, her face, her hands, the blue paint on her fingers, his forearm, the watch, the desk, the lamp and its light, the camera and the framing. Exactly two of her hands and one of his. {NOTEXT}
- avoid: 0.02 0.02 0.40 0.35; 0.54 0.04 0.30 0.40
- yara: 0.68 0.24
- papik: 0.06 0.04
- time: night

### yara_wrist_mist
Кадр трафарета (`gesture::Hold.frames`): пол-дела — синий туман над трафаретом, кошка только проступает.
- frozen: выровнен по `yara_wrist` и вклеен в него только по запястью, трафарету и аэрографу (`tools/art/merge_frame.py data/img/99_endings/jump_nika/yara_wrist.webp data/img/99_endings/jump_nika/yara_wrist_mist.webp 0.3 0.3 0.55 0.65`): иначе комната дрожит при смене кадров
- gen: edit yara_wrist
- world: irl
- prompt: {EDIT_STYLE} The paper stencil stays EXACTLY where it is in the input image: the same place on his wrist, the same size, the same shape and angle, nothing about it moves. One change only: the paint is half done: a fine blue mist sprays from the airbrush pen onto the paper stencil on his wrist, the small cat shape under it only faintly visible, pale and patchy blue. Keep exactly the same: Yara, her face, her hands, his forearm, the watch, the desk, the lamp and its light, the camera and the framing. Exactly two of her hands and one of his. {NOTEXT}
- avoid: 0.02 0.02 0.40 0.35; 0.54 0.04 0.30 0.40
- yara: 0.68 0.24
- papik: 0.06 0.04
- time: night

### papik_wrist_blush
7.5 «…не дыши. Не дыши, блять.»: his face as Yara blows on the paint on his wrist; the thought hung under her close-up with
nobody's face in the frame (full-w8-H p54, romantichka: «ждала его красного лица и капли пота»).
- gen: ref, 1216x832
- world: irl
- refs: yara_balcony_lamp docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} Close-up, head and shoulders, of {PAPIK_IRL} (second image), a black zip hoodie open over the white tank top, sitting at the desk by the balcony door of his flat at night (first image), lit warmly from below by the brass desk lamp, the dark balcony window with blurred city lights behind him. He holds his breath and does not move: lips pressed tight, shoulders stiff, eyes looking down at his own wrist below the frame, a strong red manga blush across his cheeks and the tips of his ears, one large hand-inked teardrop sweat drop with a white highlight by his temple, a few short tension lines by his head, drawn with a pen. Only his head and shoulders, no hands in the frame. {NOTEXT}
- avoid: 0.30 0.10 0.40 0.60; 0.39 0.18 0.23 0.40
- papik: 0.50 0.44
- time: night

### yara_sofa
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/apartment/apartment.webp docs/characters/yara/yara-full.png
- prompt: New panel for the same anime manga. {STYLE} His apartment at dawn: Yara (second image) asleep on the sofa under a man's dark jacket, one paint-stained hand hanging down; on the table a sanded blue helmet; the window light is pale. {HANDS} {NOTEXT}
- time: morning

### nika_kitchen_moscow
Эпилог 🪂 Ника: признание про Куню — уже в Москве, вживую, у неё на кухне (раньше был созвон из его квартиры = дыра).
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/nika/nika-full.png docs/characters/owner/papik-irl-full.png
- prompt: {IRL7} A small rented Moscow kitchen at night, a window with cold city lights, a kettle, two mugs on a small table. Nika (first image: tired young woman, faded dark-green hoodie, headphones around her neck) sits at the table close beside {PAPIK_IRL} (second image, open black zip hoodie over a white tank top), turned to him, listening seriously; he looks down at his hands. Exactly two people, each with two hands. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.45 0.30
- time: night
- nika: 0.3 0.37
- papik: 0.66 0.35

### e_tell_phone
Эпилог 🪂 Ника: «Он рассказывает всё» — показано, а не одной подписью (w1 H R2): его рука двигает к ней по столу телефон, её руки держат кружку.
- gen: ref, 1216x832
- world: irl
- time: night
- refs: nika_kitchen_moscow
- prompt: {IRL7} Close-up of the small table of the Moscow kitchen at night from the first image (the same two mugs, the kettle, the cold city lights in the window blurred behind). A man's hand with a silver wristwatch on the wrist (only the hand and forearm) slowly slides for the silver iPhone 15 Pro. On the left side of the table, at the edge of the frame, a young woman's hands in the sleeves of a faded dark-green hoodie rest around a mug. No faces. {HANDS} {NOTEXT} {IPHONE}. keep the cups from original art - one to the left of the table, another - to the right of the table. No black jacket.
- avoid: 0.40 0.55 0.30 0.30

### e_tell_nika
Эпилог 🪂 Ника: она слушает признание (w1 H R2). Её лицо, крупно, молча; потом её «…ты хочешь сказать, что я научила твою нейронку говорить «нет»?».
- gen: ref, 1216x832
- world: irl
- time: night
- refs: nika_kitchen_moscow docs/characters/nika/nika-face.png
- prompt: {IRL7} Close-up, head and shoulders, of Nika from the first and second images (tired young woman, messy dark hair, faded dark-green hoodie, headphones around her neck) at the small Moscow kitchen table at night, the cold city lights in the window blurred behind her, the warm ceiling lamp above. She listens to someone out of the frame on the right: eyes wide, brows slowly rising, lips slightly parted, one hand frozen halfway to her mug, a dawning disbelief that is about to turn into a crooked half smile. {HANDS} {NOTEXT}
- avoid: 0.12 0.12 0.28 0.80; 0.28 0.28 0.12 0.21
- nika: 0.34 0.41

### e_tell_nika_blush
Эпилог 🪂 Ника, «…ладно. вы мне обе нравитесь.»: она принимает это не гладко — смущается (full-w8-H p44, оба читателя:
«ни румянца, ни смущения»).
- gen: edit e_tell_nika
- world: irl
- prompt: {EDIT_STYLE} Change only her face: a soft pink-red manga blush across her cheeks and the bridge of her nose, one small hand-inked sweat drop with a white highlight by her temple, her eyes glancing aside and down, away from the person on the right, a shy crooked half smile she tries to hide. Keep exactly as they are: her hair, the hoodie, the headphones, her hand, the kitchen, the window, the lamp, the light, the composition. {HANDS} {NOTEXT}
- avoid: 0.30 0.10 0.40 0.55
- nika: 0.50 0.35
- time: night

### e_selfie_kiss
Эпилог 🪂 Ника: селфи «на память» — он целует её в щёку, она соглашается. На самом деле фото уйдёт маме (автор 2026-11-19).
- gen: ref, 1216x832
- phone: none
- world: irl
- time: night
- refs: nika_kitchen_moscow docs/characters/nika/nika-face.png docs/characters/owner/papik-irl-full.png
- prompt: {IRL7} A selfie photo taken with a smartphone camera from his outstretched arm, slightly from above, in the same small Moscow kitchen at night as in the first image (the cold city lights in the window blurred behind, the warm ceiling lamp, the kettle). Two heads close together filling the frame: Nika (second image: tired young woman, messy dark hair, faded dark-green hoodie, headphones around her neck) looks into the camera with a crooked embarrassed half smile and a soft blush, eyes half rolled up in mock annoyance; {PAPIK_IRL} (third image, open black zip hoodie over a white tank top) kisses her on the cheek, eyes closed, his face pressed to her cheek. His one arm goes out of the frame towards the camera, no phone visible. Exactly two people. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.30 0.30
- nika: 0.44 0.40
- papik: 0.63 0.32

### e_phone_mom_moscow
Эпилог 🪂 Ника: он отправляет селфи маме, «Мы рады за тебя.» Его рука с телефоном — уже на её московской кухне.
- gen: edit 05_beforeparty/01_invitation/phone_hand
- world: irl
- prompt: {EDIT_STYLE} Change only the out-of-focus background behind the hand and the phone: now it is a small rented Moscow kitchen at night, blurred, a window with cold city lights, a warm ceiling lamp, a kettle and two mugs on a small table. Keep exactly as they are: the black smartphone, its blank dark screen, its place and size, the hand holding it, the wristwatch, the light on the hand, the composition. {NOTEXT} {IPHONE}
- avoid: 0.40 0.15 0.21 0.60
- screen: 0.413 0.165 0.185 0.565
- time: night

### nika_holds_phone
Эпилог 🪂 Ника: «Она берёт телефон. Долго смотрит на экран» — Куня на экране смотрит на Нику.
- gen: ref, 1216x832
- world: irl
- refs: nika_kitchen_moscow 05_beforeparty/01_invitation/phone_irl_kuni docs/characters/nika/nika-face.png
- prompt: {IRL7} The same Moscow kitchen at night as in the first image. Over-the-shoulder shot from behind Nika (third image: messy dark hair, faded dark-green hoodie, headphones around her neck): we see the side of her face and her two hands holding a black smartphone upright, its screen facing US, the viewer. On the flat glowing screen, drawn INSIDE the screen glass like a video and nowhere outside it, the small catgirl maid from the second image raises one hand in a shy hello. Nothing floats above the phone, no hologram. Only Nika in the frame, exactly two hands. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.02 0.02 0.40 0.30
- time: night
- nika: 0.78 0.15

### ep_party_yara
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/barsuk/barsuk.webp docs/characters/yara/yara-full.png docs/characters/owner/papik-irl-full.png docs/characters/irina/irina-face.png
- prompt: New panel for the same anime manga. {STYLE} Barsuk's living room (first image): the girls lead Yara (second image, paint on her hands) away to the kitchen, the guys clap {PAPIK_IRL} (third image) on the shoulder, he smiles with a tight forced smile and holds a glowing smartphone in his other hand. Irina (fourth image: {IRINA}; a dark grey jacket) in the doorway with a coffee looks away. {HANDS} {NOTEXT} {IPHONE}

### m_white_door
- gen: edit 99_endings/skull/m_cat_leaves
- prompt: Replace the empty wall section with a plain white door with a small chalk sun drawn on it; no cat in the frame, nobody in the hall. Calm, uncanny.

### nika_holds_phone_pink
After the cabinet: pink ends on the screen (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit nika_holds_phone
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- world: irl
- avoid: 0.02 0.02 0.40 0.30
- time: night
- nika: 0.78 0.15

### nika_holds_phone_conf
Glава 9 on, high self (Moment::KUNI_SHOWED_HER_OWN_LOOK): her own look (06_finale/03_morning/conf_kitchen is the reference).
- gen: edit nika_holds_phone
- refs: 06_finale/03_morning/conf_kitchen
- prompt: {EDIT_STYLE} Change ONLY the small drawn girl on the phone screen: she now wears her own look exactly as in the second image: a loose cropped black t-shirt, bare belly, a short black pleated skirt, black over-the-knee socks, the golden bell on her choker, no maid dress and no headband. Everything outside the phone screen stays exactly the same. {HANDS} {IPHONE}
- world: irl
- avoid: 0.02 0.02 0.40 0.30
- time: night
- nika: 0.78 0.15

### nika_holds_phone_conf_pink
- gen: edit nika_holds_phone_conf
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- world: irl
- avoid: 0.02 0.02 0.40 0.30
- time: night
- nika: 0.78 0.15

### e_cat_leaves_morning
💀 and 🪂 Ника: the cat leaves in the same morning as e_lid_close_morning / e_monitor_morning; the night e_cat_leaves_irl
in the middle of a morning beat read as another day (w1 I#10).
- gen: edit e_cat_leaves_irl
- world: irl
- refs: 99_endings/baby/e_lid_close_morning
- prompt: {EDIT_STYLE} Preserve the same room, camera, cat on the bed and motion lines. Change the light to warm golden morning daylight from the left window, with a pale sky outside; the computer fans glow faint warm white and the monitors are dim. {NOTEXT}
- time: morning

## full-w8-I2

### phone_hand_dusk
💀 Friday 19:58 after the deletion: on phone_hand a monitor glowed blue in the room behind the phone, right after «монитор гаснет» (full-w8-I2 p49).
- gen: edit 05_beforeparty/01_invitation/phone_hand
- world: irl
- prompt: {EDIT_STYLE} Change only the out-of-focus room behind the phone: there is NO glowing monitor and NO bluish screen light anywhere in it; the flat is dim in the early evening, lit only by a warm lamp and the grey-blue dusk from the window. The same hand, the same wristwatch, the same phone in the same place and size with the same blank screen, {BLANKSCREEN}. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- screen: 0.42 0.17 0.172 0.568
- time: evening

## 7.8–7.9 гостевая поездка к Нике и ночь в Москве (WP4, 2026-12-03)

Комната Ники — та же съёмная комнатка, что в `e_laptop_meow_moscow` (узкая кровать вдоль стены под окном, столик с
ноутбуком у изголовья, худи на стуле): в гостях он засыпает там одетым, после переезда это их первая ночь. В гостях на
нём чёрная рубашка (Куня: «Чёрную рубашку возьми»), в эпилоге — домашний IRL-вид (худи нараспашку поверх майки).

### e_nika_room_pull
Эпилог 🪂 Ника, первая ночь насовсем: её инициатива — тянет его за шнурок худи; оба одеты.
- purpose: она хочет и показывает это первой
- gen: ref, 1216x832
- world: irl
- time: night
- refs: e_laptop_meow_moscow docs/characters/nika/nika-face.png docs/characters/owner/papik-irl-full.png
- prompt: {IRL7} The same small rented Moscow room as in the first image (the narrow bed along the wall under the window, the small desk with the closed laptop), at night: the window dark with city lights, a warm small desk lamp. Nika (second image: messy dark ash-brown choppy bob with blunt bangs, grey-green eyes, faded oversized dark-green hoodie) sits on the edge of the narrow bed and looks up at him with a sly warm half-smile and a soft blush, pulling him down towards her by the drawstring of his hoodie; {PAPIK_IRL} (third image, an open black zip hoodie over the white tank top, grey sweatpants) stands in front of her, bending down to her, a flustered smile, a light blush. Both fully dressed. On the desk a smartphone lies screen up, softly glowing ({IPHONE}). No cat. Exactly two people, each with two hands. {HANDS} {NOTEXT}
- shows: она тянет его за шнурок худи; телефон на столе светится
- avoid: 0.02 0.02 0.30 0.25
- nika: 0.40 0.45
- papik: 0.62 0.25

### e_nika_phone_down
Эпилог 🪂 Ника: он сам кладёт телефон экраном вниз (её правило: экраном вниз — её нет).
- purpose: Куня в курсе, он выключает её сам
- gen: edit 05_beforeparty/01_invitation/phone_down_bed
- world: irl
- time: night
- refs: e_nika_room_pull
- prompt: {EDIT_STYLE} Change the place and add a hand: the same black smartphone now lies FACE DOWN on the small wooden desk of the Moscow room of the second image, next to a closed laptop and a mug, at night in the warm light of a small desk lamp; a man's hand with a silver wristwatch on the wrist (the sleeve of a black zip hoodie) is just pressing it down with two fingers, the last thin line of light glowing out from under its edges. Out of focus behind: the narrow bed and the dark window with city lights. Keep the phone's back exactly: three lenses in a triangle, no logo. {HANDS} {NOTEXT} {IPHONE}
- shows: телефон экраном вниз; его рука
- avoid: 0.02 0.02 0.30 0.30

### e_nika_pov_close
Эпилог 🪂 Ника, ночь его глазами (автор 2026-12-03: длиннее, от первого лица, мужика в кадре нет; одеты — автор ретуширует). Её лицо близко, она ещё держит шнурок его худи: «только не ржи».
- purpose: её лицо близко; она сомневается и хочет
- gen: ref, 1216x832
- world: irl
- time: night
- refs: e_nika_room_pull docs/characters/nika/nika-face.png docs/characters/owner/papik-irl-full.png
- prompt: {IRL7} {POV} The same small rented Moscow room at night as in the first image (the narrow single bed along the wall under the window, the small desk with a low warm desk lamp, the dark window with blurred city lights). Nika is the girl of the second image: messy dark ash-brown choppy bob with blunt bangs, grey-green eyes, straight sharp brows, light shadows under the eyes, a small silver ring in her ear; she sits on the edge of the narrow bed in her faded oversized dark-green hoodie and looks up at the viewer from very close, a shy crooked half-smile, a soft blush, eyes a little unsure; her hand holds the drawstring of a black zip hoodie that enters from the bottom edge of the frame (his chest, only the bottom edge, no face). Exactly one person in the picture. {HANDS} {NOTEXT}
- shows: её лицо близко, смотрит на него; держит шнурок худи
- avoid: 0.40 0.14 0.24 0.40
- nika: 0.51 0.36

### e_nika_pov_kiss
Ночь Ники его глазами: поцелуй, глаза закрыты, крупно.
- purpose: первый поцелуй, тишина
- gen: ref, 1216x832
- world: irl
- time: night
- refs: e_nika_room_pull docs/characters/nika/nika-face.png docs/characters/owner/papik-irl-full.png e_nika_pov_close
- prompt: {IRL7} {POV} The same small rented Moscow room at night as in the first image (the narrow single bed along the wall under the window, the small desk with a low warm desk lamp, the dark window with blurred city lights). Nika is the girl of the second image: messy dark ash-brown choppy bob with blunt bangs, grey-green eyes, straight sharp brows, light shadows under the eyes, a small silver ring in her ear; extreme close-up straight on, as if the camera were his lips: her face fills the frame, leaning in towards the viewer, eyes closed, lashes down, lips slightly parted just in front of the camera, a deep blush, her bob falling forward around her face; behind her only the dark blurred room and the warm lamp glow. NO second face, NO male face or profile, NO male head anywhere: the viewer is the camera. No hands in the picture. Exactly one person in the picture. {HANDS} {NOTEXT}
- shows: поцелуй; её глаза закрыты
- avoid: 0.12 0.05 0.65 0.90
- nika: 0.47 0.45

### e_nika_pov_hoodie
Ночь Ники его глазами: снимает худи через голову и застревает в нём («бля. застряла.»); под ним чёрный спортивный топ.
- purpose: смешно и тепло: живая, неидеальная
- gen: ref, 1216x832
- world: irl
- time: night
- refs: e_nika_room_pull docs/characters/nika/nika-face.png docs/characters/owner/papik-irl-full.png e_nika_pov_close
- prompt: {IRL7} {POV} The same small rented Moscow room at night as in the first image (the narrow single bed along the wall under the window, the small desk with a low warm desk lamp, the dark window with blurred city lights). Nika is the girl of the second image: messy dark ash-brown choppy bob with blunt bangs, grey-green eyes, straight sharp brows, light shadows under the eyes, a small silver ring in her ear; she sits on the narrow bed and pulls her faded dark-green hoodie off over her head and is stuck in it: her arms raised, her face hidden inside the hoodie up to the nose, only her mouth and chin showing in a laughing grimace, tufts of her bob sticking out; under the hoodie a plain black sports top and black shorts (clothed). Exactly one person in the picture. {HANDS} {NOTEXT}
- shows: застряла в худи, лицо внутри; чёрный топ
- avoid: 0.33 0.05 0.25 0.40
- nika: 0.43 0.30

### e_nika_pov_hands
Ночь Ники его глазами: его руки держат её руки у неё на коленях, она сжимает их в ответ («можно?» — «нужно.»). (Руки на талии — gemini IMAGE_SAFETY.)
- purpose: согласие: её рука держит его руки
- gen: ref, 1216x832
- world: irl
- time: night
- refs: e_nika_room_pull docs/characters/nika/nika-face.png docs/characters/owner/papik-irl-full.png e_nika_pov_close
- prompt: {IRL7} {POV} The same small rented Moscow room at night as in the first image (the narrow single bed along the wall under the window, the small desk with a low warm desk lamp, the dark window with blurred city lights). Nika is the girl of the second image: messy dark ash-brown choppy bob with blunt bangs, grey-green eyes, straight sharp brows, light shadows under the eyes, a small silver ring in her ear; she sits cross-legged on the narrow bed facing the viewer in a plain black sports top and black shorts, the green hoodie thrown on the bed beside her; the viewer's two hands (the watch on his LEFT wrist, the gold bracelet on his RIGHT) enter from the bottom of the frame and hold both of her hands on her knees, and she squeezes them back; her face is in the upper part of the frame, looking at the viewer, a soft serious look and a blush. Exactly one person in the picture plus his two hands. {HANDS} {NOTEXT}
- shows: его руки держат её руки; она сжимает
- avoid: 0.38 0.12 0.24 0.38
- nika: 0.50 0.30

### e_nika_pov_lying
Ночь Ники его глазами: она лежит на спине на узкой кровати, смотрит вверх на него: «а если я не такая… как ты себе придумал?».
- purpose: её страх «пикми»: увидит ли он её настоящую
- gen: ref, 1216x832
- world: irl
- time: night
- refs: e_nika_room_pull docs/characters/nika/nika-face.png docs/characters/owner/papik-irl-full.png e_nika_pov_close
- prompt: {IRL7} {POV} The same small rented Moscow room at night as in the first image (the narrow single bed along the wall under the window, the small desk with a low warm desk lamp, the dark window with blurred city lights). Nika is the girl of the second image: messy dark ash-brown choppy bob with blunt bangs, grey-green eyes, straight sharp brows, light shadows under the eyes, a small silver ring in her ear; seen from directly above: she LIES ON HER BACK on the narrow bed, her head on the pillow, her bob spread messily over it, in a plain black sports top, both her own hands up by her face on the pillow, looking up at the viewer, unsure and open at once, a faint vulnerable smile, a blush. The viewer's two hands lean on the mattress on both sides of her shoulders, entering from the bottom corners (the watch on his LEFT wrist, the gold bracelet on his RIGHT wrist). Exactly four hands in the picture: her two and his two; no other arms. Exactly one person in the picture. {HANDS} {NOTEXT}
- shows: лежит на спине, смотрит вверх; держит его предплечье
- avoid: 0.36 0.24 0.22 0.30
- nika: 0.47 0.40

### e_nika_pov_lamp
свет: его рука выключает настольную лампу («свет выруби. придурок.», автор 2026-12-04: в постели она стесняшка).
- purpose: щёлк, темно
- gen: edit e_nika_pov_lying
- world: irl
- time: night
- prompt: {EDIT_STYLE} The same room and the same first-person view, but turned to the small desk beside the bed: a close-up of the low warm desk lamp, and the viewer's hand (the silver watch on his LEFT wrist, a dark sleeve) reaching in from the bottom and pressing its switch. No girl in the frame. Short manga motion lines at his fingers on the switch. {HANDS} {NOTEXT}
- shows: рука на выключателе лампы

### e_nika_pov_lying_dark
лампа выключена: она лежит, теперь лица почти не видно, только холодный свет города из окна.
- purpose: в темноте ей смелее
- gen: edit e_nika_pov_lying
- world: irl
- time: night
- prompt: {EDIT_STYLE} The same picture, the same girl, pose and camera, but the desk lamp is now switched OFF: the room is dark, lit only by the cold dim blue light of the city through the window; deep blue night shadows, her face softly lit from the side, her hands slipping down from her face to her collarbones, a shy small smile, still blushing. {HANDS} {NOTEXT}
- shows: она в темноте, руки соскользнули с лица

### e_nika_pov_after_dark
после: тот же кадр, лампа так и выключена (свет вырубили до того).
- purpose: после, в темноте
- gen: edit e_nika_pov_after
- world: irl
- time: night
- prompt: {EDIT_STYLE} The same picture, the same girl, pose and camera, but the desk lamp is switched OFF: the room is dark, lit only by the cold dim blue city light through the window, deep blue night shadows; everything else stays the same. {NOTEXT}
- shows: после, лампа выключена

### e_nika_pov_fingers
Ночь Ники его глазами: немой кадр — пальцы переплетены на простыне у её волос.
- purpose: немая пауза: близость без слов
- gen: ref, 1216x832
- world: irl
- time: night
- refs: e_nika_room_pull docs/characters/nika/nika-face.png docs/characters/owner/papik-irl-full.png e_nika_pov_close
- prompt: {IRL7} {POV} Close-up on the sheet of the same narrow bed as in the first image, in the dark now (the lamp is switched off): only the cold dim blue city light through the window: exactly TWO hands: HER small slim pale hand (short plain nails, no watch, no bracelet) coming from the right, palm up on the pillow, and ONE hand of the viewer (his LEFT hand with the silver watch, a dark sleeve) coming from the bottom left, their fingers laced together between each other. NO second hand of his, no bracelet, pressed into the pillow beside a few strands of her dark ash-brown hair. No faces. {HANDS} {NOTEXT}
- shows: пальцы переплетены на подушке у её волос
- avoid: 0.30 0.20 0.45 0.65

### e_nika_pov_after
Ночь Ники его глазами, после: её лицо на подушке рядом, одеяло до плеч («кровать узкая.»).
- purpose: после: тихо, тепло, её колкость
- gen: ref, 1216x832
- world: irl
- time: night
- refs: e_nika_room_pull docs/characters/nika/nika-face.png docs/characters/owner/papik-irl-full.png e_nika_pov_close
- prompt: {IRL7} {POV} The same small rented Moscow room at night as in the first image (the narrow single bed along the wall under the window, the small desk with a low warm desk lamp, the dark window with blurred city lights). Nika is the girl of the second image: messy dark ash-brown choppy bob with blunt bangs, grey-green eyes, straight sharp brows, light shadows under the eyes, a small silver ring in her ear; the viewer lies on his side on the same narrow bed: her face is on the same pillow very close, turned to him, the blanket pulled up to her bare shoulders (black sports-top straps visible), her bob tousled, eyes half-open and sleepy, a lopsided teasing smile; the desk lamp behind her even lower. Exactly one person in the picture. {HANDS} {NOTEXT}
- shows: её лицо на подушке рядом; одеяло до плеч
- avoid: 0.38 0.24 0.32 0.45
- nika: 0.54 0.48

### e_nika_pov_sleep
Ночь Ники его глазами: она спит у него на предплечье, в окне город — пауза перед утром.
- purpose: пауза перед утром
- gen: ref, 1216x832
- world: irl
- time: night
- refs: e_nika_room_pull docs/characters/nika/nika-face.png docs/characters/owner/papik-irl-full.png e_nika_pov_close
- prompt: {IRL7} {POV} The same small rented Moscow room at night as in the first image (the narrow single bed along the wall under the window, the small desk with a low warm desk lamp, the dark window with blurred city lights). Nika is the girl of the second image: messy dark ash-brown choppy bob with blunt bangs, grey-green eyes, straight sharp brows, light shadows under the eyes, a small silver ring in her ear; a wider calm view from the pillow: she sleeps curled up under the blanket with her head on the viewer's bare forearm (the silver watch on his LEFT wrist) that enters from the bottom edge, her face peaceful, mouth slightly open; the lamp is off now, only the cold blue city light from the window over the narrow bed. Exactly one person in the picture. {HANDS} {NOTEXT}
- shows: спит у него на предплечье; лампа выключена; город в окне
- avoid: 0.34 0.24 0.30 0.44
- nika: 0.48 0.48

### e_nika_phone_ask
Эпилог 🪂 Ника, ALONG: он спрашивает Куню «до утра — экраном вниз. хорошо?»; она отвечает с телефона (её не рисуем: кадр
эпилога, без близнецов `_pink`/`_conf`).
- purpose: Куня в курсе и отпускает сама
- gen: ref, 1216x832
- world: irl
- time: night
- refs: e_nika_room_pull docs/props/iphone/iphone-back.webp
- prompt: {IRL7} Close-up in the same small Moscow room at night as in the first image, the warm small desk lamp, the dark window with city lights blurred behind. A man's hand with a silver wristwatch on the wrist (the sleeve of a black zip hoodie) holds a black smartphone screen towards the viewer at chest height; the screen glows softly, plain and empty ({IPHONE}). Out of focus in the background: the edge of the narrow bed and a faded dark-green hoodie sleeve of someone sitting on it, waiting. No faces. {HANDS} {NOTEXT}
- shows: его рука с телефоном экраном к нам; ночь у Ники
- avoid: 0.33 0.1 0.34 0.72

### e_train_earbud
Эпилог 🪂 Ника, ALONG: день отъезда насовсем, «она с ним: в кармане, в одном наушнике».
- purpose: Куня едет с ним, показана наушником, а не картинкой
- gen: ref, 1216x832
- world: irl
- time: morning
- refs: 05_beforeparty/05_one_shirt/train_back_night docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} Inside a Russian long-distance train carriage in the bright morning: sunlit fields and birch trees blur past the window. The young man from the first image (dark chestnut-brown undercut hair, brown eyes, a black jacket open over a white tank top) sits by the window, seen in profile from the side, a single white wireless earbud in his ear (only one), smiling a little as if listening to someone; a small sports bag on the seat beside him, the black smartphone peeking out of his jacket pocket ({IPHONE}). Only him in the foreground. {HANDS} {NOTEXT}
- shows: поезд утром; он у окна с одним наушником
- avoid: 0.02 0.02 0.40 0.30
- papik: 0.55 0.35

### e_empty_wallet_close
Крупный план `e_empty_wallet` для 99_endings/one_percent/EpilogueOnePercent.cpp:43: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup e_empty_wallet 0.4041 0.5149 0.2381 0.3480
- time: night
- avoid: 0.109 0.015 0.672 0.985
- screen: 0.1800 0.1440 0.5166 1.0345
- prompt: the same as the first image. The phone is a modern iPhone 15 Pro: a small black pill-shaped Dynamic Island at the top centre of the screen (NOT a notch), very thin even black bezels, flat dark titanium frame, no logo; the blank screen stays dark. {IPHONE}

## Эпилог 🪂 Ника: первая ночь насовсем — заново (автор 2026-12-14)

Порядок: селфи маме → она встаёт: «я иду в душ, ты пока ложись» → «а ты перед моим приездом в душ не сходила?» →
«завали хлебало!» → он лежит на её кровати с телефоном (Барсук, Ирина, телефон экраном вниз) → вода стихла, из-за
двери «выключи свет» → «зачем?» → «выруби свет, придурок!» → пожал плечами, встал, щёлк, лёг → в кромешной тьме она над
ним, опираясь на руки слева и справа. Дальше — текст и ретушь автора: кадры до силуэта — SFW-базы для его ретуши.
Комната та же, что выше (узкая кровать вдоль стены под окном, столик с ноутбуком), дверь и выключатель у неё — как в
`05_beforeparty/05_one_shirt/guest_door`. Шторы задёрнуты: без света в комнате не видно ничего, прятать нечего.
Кадры прежней ночи (`e_nika_room_pull`, `e_nika_phone_ask`, `e_nika_pov_close` … `e_nika_pov_lamp`) с 2026-12-14 не
показываются и ждут ретуши автора.

### e_nika_shower_go
Эпилог 🪂 Ника: она встаёт из-за кухонного стола с полотенцем на плече — «я иду в душ, ты пока ложись» (его глаза).
- purpose: она уходит мыться, его отправляет на кровать
- gen: ref, 1216x832
- world: irl
- time: night
- refs: nika_kitchen_moscow docs/characters/nika/nika-face.png
- prompt: {IRL7} The same small rented Moscow kitchen at night as in the first image (the lamp over the table, the kettle, two mugs, the cold city lights in the window). Nika is the girl of the second image (messy dark ash-brown choppy bob with blunt bangs, grey-green eyes, straight sharp brows, light shadows under the eyes, a small silver ring in her ear, a faded oversized dark-green hoodie, black headphones around her neck): she has just got up from the table and stands at its left side, seen from the eye level of the seated viewer, a folded plain light-grey towel over one shoulder, one hand still on the table edge; she looks down at the viewer, tired and calm, a small crooked half-smile, saying something ordinary. The viewer's black smartphone lies on the table face up in the lower right ({IPHONE}). Exactly one person in the picture. {HANDS} {NOTEXT}
- shows: она стоит с полотенцем на плече, смотрит на него вниз, усталая полуулыбка
- avoid: 0.40 0.08 0.20 0.32
- nika: 0.50 0.27

### e_nika_shower_glare
Эпилог 🪂 Ника: «завали хлебало!» — её лицо крупно, она кричит на него.
- purpose: её резкий ответ; после него она уходит
- gen: edit e_tell_nika
- world: irl
- time: night
- prompt: {EDIT_STYLE} Change only her face: she turns her head towards the viewer and snaps at him, brows knitted low, eyes narrowed in a sharp annoyed glare, mouth wide open mid-shout. Keep exactly as they are: her hair, the hoodie, the headphones, her hand, the kitchen, the window, the lamp, the light, the composition. {HANDS} {NOTEXT}
- shows: кричит на него, злой взгляд, рот открыт
- avoid: 0.12 0.12 0.28 0.80; 0.28 0.28 0.12 0.21
- nika: 0.34 0.41

### e_nika_bed_wait_e1
База (не в игре): он лежит на её узкой кровати с телефоном в правой руке, стены бежевые — до быстрой правки.
- purpose: где он и что делает, пока она в душе
- gen: edit 05_beforeparty/05_one_shirt/nika_room_flop
- world: irl
- time: night
- refs: docs/characters/owner/papik-irl-full.png
- prompt: {EDIT_STYLE} Keep the room, the camera and the bed exactly as in the first image: it is a NARROW SINGLE bed, one person wide, and it must not become wider. Change only who lies on it and the light: the girl is gone; the young man of the second image ({PAPIK_IRL}: an open black zip hoodie over the white tank top, grey sweatpants, barefoot, a thin gold chain necklace, a silver wristwatch on his LEFT wrist) lies on his back on this narrow bed in her place and in her pose, stretched along it, his shoulders barely fitting between its edges, his head on the pillow, holding a black smartphone up above his face in one hand and looking at its glowing screen with a small tired smile, his other hand on his stomach; the ceiling light is on as well as the desk lamp, so the whole room is evenly lit. The laptop is gone from the bed. Exactly one person in the picture, exactly two hands. {HANDS} {NOTEXT} {IPHONE}
- shows: он лежит на спине на кровати, телефон в руке над лицом, свет включён, Ники нет
- papik: 0.50 0.35

### e_nika_bed_wait
Эпилог 🪂 Ника: он лежит на её узкой кровати с телефоном над лицом, свет горит, за стеной душ.
Быстрая правка (2026-12-14): телефон в левой руке (часы, как во всех крупных планах с телефоном), стены серо-голубые
- purpose: где он и что делает, пока она в душе
- world: irl
- time: night
- shows: он лежит на спине на кровати, телефон в левой руке над лицом, свет включён, Ники нет
- avoid: 0.63 0.12 0.24 0.30
- papik: 0.75 0.27
- gen: edit e_nika_bed_wait_e1
- prompt: {QUICK_EDIT} Put the smartphone into his OTHER hand: now his LEFT hand (the wrist with the silver wristwatch) holds the phone up above his face, and his RIGHT hand (the wrist with the thin gold bracelet) rests on his stomach. Change only the walls as well: plain cool grey-blue wallpaper, not beige, not tan. Everything else exactly the same.

### e_nika_bed_phone
Эпилог 🪂 Ника: его рука с телефоном над лицом, он лежит — чаты с Барсуком и Ириной, слово Куне.
- purpose: экран для переписки; камера — его глаза, он лежит
- gen: edit 05_beforeparty/01_invitation/phone_hand
- world: irl
- time: night
- prompt: {EDIT_STYLE} Change only the out-of-focus background behind the hand and the phone: now it is what someone lying on a bed in a small rented Moscow room sees looking up at the phone: plain grey-blue wallpaper and the ceiling, the warm glow of a ceiling lamp at the top edge, the top of a window with closed curtains at the left, all blurred. Keep exactly as they are: the black smartphone, its blank dark screen, its place and size, the hand holding it, the wristwatch, the light on the hand, the composition. {NOTEXT} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- screen: 0.42 0.17 0.172 0.568
- shows: его рука держит телефон экраном к нему

### e_nika_door_peek_e1
База (не в игре): Ника выглядывает из-за двери после душа; петли слева, ручка и щель справа.
- purpose: причина: она вернулась из душа и требует темноту
- gen: edit 05_beforeparty/05_one_shirt/guest_door
- world: irl
- time: night
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The room at night, lit by a warm ceiling lamp, with cool grey-blue walls, the bed in the foreground and the sofa. The wooden door is hinged on the left and opens a narrow crack on the right, where its handle is. The light switch is on the wall to the right of the door. Nika (second image) peeks from the dark hallway around the right edge: only her head and a few fingers are visible; her body and towel are hidden behind the door. Wet dark ash-brown bob, grey-green eyes, tired impatient expression. {HANDS} {NOTEXT}
- shows: дверь приоткрыта, из-за края двери голова Ники, мокрые волосы, выключатель у двери
- nika: 0.64 0.36

### e_nika_door_peek
Эпилог 🪂 Ника: вода стихла, дверь приоткрыта — из-за косяка выглядывает голова Ники: «выключи свет».
Выбранный автором вариант: петли слева, ручка и Ника справа; тело скрыто дверью.
- purpose: причина: она вернулась из душа и требует темноту
- world: irl
- time: night
- shows: дверь приоткрыта, из-за косяка голова Ники, мокрые волосы, выключатель у двери
- avoid: 0.60 0.27 0.10 0.20
- nika: 0.64 0.36
- gen: edit e_nika_door_peek_e1
- prompt: {QUICK_EDIT} Keep the approved picture unchanged: cool grey-blue walls, left-hinged door with the handle and Nika on its right edge, only her head and fingertips visible.

### e_nika_bed_shrug
Эпилог 🪂 Ника: «выруби свет, придурок!» — он пожимает плечами и садится.
- purpose: его реакция: не спорит
- gen: edit e_nika_bed_wait
- world: irl
- time: night
- prompt: {EDIT_STYLE} Keep the room, the bed, the desk, the lamp, the window and the light exactly. Change only the man: he has sat up on the edge of the bed, his legs over the side, the smartphone lying on the blanket, both shoulders raised in a shrug, both hands open with the palms up, a puzzled half-smile, looking towards the door. Exactly one person in the picture, exactly two hands. {HANDS} {NOTEXT}
- shows: он сел на край кровати, пожимает плечами, ладони вверх, телефон лежит экраном вниз
- avoid: 0.62 0.09 0.17 0.26
- papik: 0.70 0.19

### e_nika_door_closed
Эпилог 🪂 Ника: вода стихла — он смотрит на закрытую дверь, свет горит.
- purpose: тишина перед тем, как дверь откроется
- gen: edit e_nika_door_peek
- world: irl
- time: night
- prompt: {EDIT_STYLE} Keep the camera, the composition, the door, the light switch beside it, the small sofa, the bed and the light exactly. Change only one thing: Nika is no longer there and the door is pulled to, closed. No person in the picture. {NOTEXT}
- shows: закрытая дверь, свет горит, выключатель у двери

### e_nika_switch_off
Эпилог 🪂 Ника: его рука на выключателе у двери — «щёлк».
- purpose: свет гаснет
- gen: edit e_nika_door_closed
- world: irl
- time: night
- prompt: {EDIT_STYLE} Keep the camera, the door and the light switch beside it exactly, but scale entire image extremely, so the switch is in focus. The viewer's right hand (a thin gold chain bracelet on its wrist, the sleeve of a black zip hoodie) enters from the bottom right corner and its index finger presses the light switch beside the door; short manga motion lines at the fingertip. No other person in the picture. {HANDS} {NOTEXT}
- shows: его рука жмёт выключатель, дверь закрыта

### e_nika_dark_room
Эпилог 🪂 Ника: тот же вид с кровати на дверь после «щёлк» — кромешная тьма, шторы задёрнуты.
- purpose: темнота: дальше только звуки
- gen: edit e_nika_door_peek
- world: irl
- time: night
- prompt: {EDIT_STYLE} The same room, the same camera, the light switched OFF: almost total darkness, the curtains drawn, no light source at all. The hand is gone. Only the faintest dark blue-grey shapes of the door and the wall can be guessed, everything else is black. No highlights, no glowing edges, no light under the door. {NOTEXT}
- shows: темно, дверь, ничего не видно

### e_nika_dark_loom_lit
База (не в игре): она нависает над ним, опираясь на руки слева и справа от его головы, при свете — для ретуши автора.
- gen: ref, 1216x832
- world: irl
- time: night
- refs: docs/characters/nika/nika-face.png
- prompt: {IRL7} {POV} The viewer lies on his back on a narrow bed in a small rented Moscow room and looks straight up from the pillow. Nika (second image: messy dark ash-brown choppy bob with blunt bangs, grey-green eyes, straight sharp brows, a small silver ring in her ear, her hair damp after a shower) leans over him from the side of the bed, looking down into the camera from very close, calm and sure, a small crooked half-smile: both her arms are straight, both her hands flat on the mattress, one to the left and one to the right of the viewer's head, in the lower corners of the frame. She wears a plain oversized dark T-shirt with short sleeves and shorts (fully dressed, modest). A warm desk lamp lights the scene from the left. Exactly one person in the picture, exactly two hands. {HANDS} {NOTEXT}
- nika: 0.50 0.35

### e_nika_dark_loom
Эпилог 🪂 Ника: она у кровати, опирается на руки по обе стороны и смотрит на него. Выбранный автором вариант при свете.
- purpose: он понял, что она нависает над ним
- gen: edit e_nika_door_peek
- refs: docs/characters/nika/nika-face.png
- world: irl
- time: night
- prompt: Edit the first image as the next moment in the same anime scene. Keep the camera absolutely fixed at the same position on the bed, exactly the same framing and perspective, the same grey-blue walls, wooden door and light switch at their exact positions, the same small sofa on the right, and the same rumpled grey blanket in the foreground. Preserve the existing warm illumination and anime line art. The door is now closed. Nika, the adult woman from the first and second reference images, has come to the bedside. Her damp dark ash-brown bob, grey-green eyes and small silver ear ring match the references. She wears a plain oversized dark T-shirt and shorts. She bends forward close to the bed, her face near the camera looking downward, supporting her weight on two straight arms, both palms resting on the blanket, one on the left and one on the right near the lower edges of the frame. Her expression is calm, confident, with a slight crooked smile. The familiar door and sofa remain visible behind her in their original positions. One woman, exactly two arms and two hands, natural anatomy. No other person visible. No text, letters, speech bubbles, or watermark.
- shows: Ника у кровати, опирается руками на покрывало, комната освещена
- nika: 0.50 0.32

## Иконка достижения «xxx»

Автор: «нарисуй Яру, Нику, Куню вместе (только лица, плечи у всех голые, но SFW)». `achievements::XXX` в
`story/src/story/Achievements.h`; квадрат, чтобы кроп иконки не резал лица.

### xxx_icon
- gen: ref, 1024x1024
- world: house
- refs: docs/characters/kuni/kuni-face.png docs/characters/yara/yara-face.png docs/characters/nika/nika-face.png
- prompt: {STYLE} A cheerful square anime group portrait of three young women friends side by side, head and shoulders only, heads close together, all smiling warmly at the viewer, like a friendly photo-booth picture. Centre: the catgirl of the first image (long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, NO maid headband), a little in front, a playful wink. Left: Yara of the second image (21, black hair in a messy high bun with loose strands, dark brown calm eyes, faint freckles, a small smudge of blue paint on her cheek, a straight half-smile). Right: Nika of the third image (a messy shoulder-length dark ash-BROWN choppy bob with blunt ragged bangs, NOT green, grey-green eyes, sharp straight eyebrows, a small silver ring in one ear, a shy half-smile). Tight close-up framing, like a skincare ad: the bottom edge of the square sits right at their collarbones. All three wear strapless tops, and the tops are entirely out of frame below the bottom edge, so in the picture you see only faces, necks and shoulders. The three heads fill most of the square. Wholesome and modest. Soft warm pink-violet background with a soft bokeh glow, warm light on the faces. All three faces fully inside the central part of the square, nothing cut at the top. {NOTEXT}
- purpose: иконка скрытого достижения «xxx» (все три девушки одного прохождения)
- time: none
