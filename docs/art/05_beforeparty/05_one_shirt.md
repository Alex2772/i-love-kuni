# Арт: 05_beforeparty/05_one_shirt

Картинки: `data/img/05_beforeparty/05_one_shirt/`, сцены: `story/src/story/05_beforeparty/05_one_shirt/`, список id: `story/src/story/05_beforeparty/05_one_shirt/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch7.md`.

Из `ch7.md`:

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Картинки: `data/img/05_beforeparty/05_one_shirt/`. Сцены — `story/src/story/05_beforeparty/05_one_shirt/`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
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
- define BLANKSCREEN: the screen is completely blank, plain flat dark grey-blue, with no text, no icons and no reflections of text
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible
- define PAPIK_TRIP: the young man of the papik-trip reference (on the trip to Moscow: his real-life self in his best shirt, author 2026-12-04): slim, too thin, about 24, the real-life face, messy dark chestnut-brown hair with an undercut: the shaved temple is on HIS RIGHT side, which is the VIEWER'S LEFT when he faces us; the unkempt longer top is parted there and swept ACROSS to the other side, so the fringe hangs over HIS LEFT eye (the VIEWER'S RIGHT), exactly as on the papik-trip reference (never mirrored), brown eyes, clean skin under the eyes (no dark circles), a narrow young face; a black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, a thin gold chain without pendant at the open collar, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist, dark grey jeans, black sneakers, a black sports bag on a strap over his shoulder
- define NIKA7: Nika, exactly the young woman of the Nika reference images: a messy shoulder-length dark ash-brown choppy bob with blunt ragged bangs, grey-green eyes, sharp straight eyebrows, slight shadows under the eyes, a small silver ring in one ear, an oversized faded dark-green hoodie, black over-ear headphones around her neck, baggy grey jeans, worn white sneakers
- define PHOTOBG: The place is the real place of the photo reference: keep its architecture, layout and landmarks recognisable, but redraw it completely as a hand-drawn anime manga background (clean line art, cel shading, simplified textures, painted sky), NOT a photo, NOT photorealistic, no photographic noise; every sign and inscription on buildings is left blank or unreadable.
- define MANGAPAGE: A full colour anime manga PAGE in the same anime style as the character references: several panels with thin black borders separated by clean white gutters, read like Japanese manga from the top right panel to the bottom left. Draw NO speech balloons, NO captions and NO text anywhere (the balloons are added later): instead leave a calm empty area (a wall, a ceiling, the sky, a dark window) inside the panels named for speech.
- define KAWAII7: STYLE: a cute Japanese TV anime / romcom manga frame (kawaii anime girls: big expressive eyes, small noses, soft blush; clean thin line art, soft cel shading; a luminous painted anime background with soft fluffy clouds), NOT a western comic, NOT semi-realistic, NOT flat vector, NOT a photo.

## 🖼 Портрет вместо людей

⚠ С 2026-11-14 петля портретов идёт в IRL (`kamori_easel`, `kamori_easel_dark` ниже): `easel*` (кабинет особняка, горничная в дверях) в `Portrait.cpp`/`PseudoEndings.cpp` больше не стоят.

### easel_umbrella
- gen: ref, 1216x832
- refs: docs/locations/mansion/study.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} The study of the first image. At an easel by the tall window {PAPIK} (second image) paints with an airbrush, seen from behind and the side, the canvas faces away from the viewer. Far right in the open doorway {KUNI} (third image) stands holding a black umbrella and waits. Warm light, a little stuffy. {HANDS} {NOTEXT}

### easel
- gen: edit easel_umbrella
- prompt: {EDIT_STYLE} Change only this: Kuni in the doorway at the far right no longer holds anything in her hands (remove the black umbrella completely, her hands are folded in front of her apron, no umbrella, no stick, no bag anywhere in the frame). Everything else stays exactly the same: the man at the easel, the airbrush, the study, the light, her uniform (short puffed black sleeves with a small white frill, bare forearms, no cuffs). {NOTEXT}
- avoid: 0.55 0.25 0.35 0.50
- papik: 0.15 0.40
- kuni: 0.88 0.50
- time: evening

### easel_nobody
🖼 «Потом её нет» / «В дверях никого»: the same frame, the doorway empty (m1: door_empty has no door in it).
- gen: edit easel
- prompt: {EDIT_STYLE} Change only this: the open doorway at the far right is now EMPTY: remove the cat-eared maid girl completely, nobody stands in the doorway, only the dim corridor behind it and the floor. The man at the easel on the left stays exactly the same, painting with the airbrush. Everything else stays exactly the same: the room, the windows, the lamp, the mirror, the light. {NOTEXT}
- avoid: 0.55 0.25 0.35 0.50
- papik: 0.15 0.40
- time: evening

## 🖼 «Камори»: та же ночь (IRL, псевдоконцовка)

Автор: «папик никуда не сдвинулся, просто теперь дрочит не код, а кисть. про людей забыл». Псевдоконцовка уходит из её
мира в IRL, в квартиру пролога (`docs/locations/apartment/`), и повторяет ночь пролога кадр в кадр: каждая картинка —
edit-вариант кадра пролога с той же камерой, только вместо клавиатуры и IDE — кисть и холст с Камори. Рифму делает
картинка, текст повторяет фразы пролога («Комната. Стол. Монитор.» → «…Мольберт.», «Так.», «Потом.», «Утром отвечу.»).

### metro_irl
The real world: the IRL Papik (owner/README «два канона, не смешивать»; ArtContinuity.IrlPicturesDrawTheIrlPapik).
- gen: edit metro
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only the embarrassed man with the dead phone and the cable: he is now the real-life man from the second image: {PAPIK_OUT}. The same pose, the same place in the frame, the same action and expression. Everything else stays exactly the same: the other people, the place, the light, the composition. {NOTEXT} {IPHONE}
- avoid: 0.30 0.30 0.40 0.50
- papik: 0.42 0.27
- nika: 0.63 0.37
- time: none

### metro_before
Moscow: the first frame comes before his joke, and everyone in metro_irl already laughs (w3 H#9): the same carriage a second earlier.
- gen: edit metro_irl
- world: irl
- prompt: {EDIT_STYLE} Change only the faces and hands of everyone except the young man in the black hoodie: nobody laughs, nobody smiles, nobody covers the mouth. The girl in the green hoodie with headphones on her neck stands by the wall socket with a calm bored tired face, looking at her own phone, her hands down holding the phone. The other passengers look tired and indifferent: looking at their phones or out of the window, hands on the rails or on their bags. The young man in the black hoodie keeps his pose with the dead phone and the cable, a little embarrassed. Everything else stays exactly the same: the carriage, the clothes, the places in the frame, the light, the composition. {NOTEXT} {IPHONE}
- avoid: 0.30 0.30 0.40 0.50
- papik: 0.40 0.40
- nika: 0.65 0.40
- time: none

### bridge_irl
The real world: the IRL Papik (owner/README «два канона, не смешивать»; ArtContinuity.IrlPicturesDrawTheIrlPapik).
- gen: edit bridge
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only the man walking beside Nika: he is now the real-life man from the second image: {PAPIK_OUT}. The same pose, the same place in the frame, the same action and expression. Everything else stays exactly the same: the other people, the place, the light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- papik: 0.60 0.45
- nika: 0.40 0.45

### bridge_irl2
bridge_irl's dark rings under his eyes, with the hair strands across them, read as eyeglasses at page size (wave s, both 🪂 Nika
readers: «на мосту он вдруг в очках»): softer, thinner shadows under the eyes, the eyes open and clearly bare.
- gen: edit bridge_irl
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only one thing: the face of the dark-haired young man in the open black hoodie on the right. He wears NO eyeglasses: make his eyes clearly bare, no dark ring shapes around them; keep only a faint light tired shadow under the lower eyelids, and move the hair strands off his eyes so nothing crosses them. The same smile, the same pose. Everything else stays exactly the same: Nika, the bridge, the city, the light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- papik: 0.60 0.45
- nika: 0.40 0.45
- time: evening

### wind_hair_irl
The real world: the IRL Papik (owner/README «два канона, не смешивать»; ArtContinuity.IrlPicturesDrawTheIrlPapik).
- gen: edit wind_hair
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only the man with closed eyes: he is now the real-life man from the second image: {PAPIK_OUT}. The same pose, the same place in the frame, the same action and expression. Everything else stays exactly the same: the other people, the place, the light, the composition. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- nika: 0.68 0.45
- papik: 0.35 0.45
- time: evening

### phone_bridge_irl
The real world: the IRL Papik (owner/README «два канона, не смешивать»; ArtContinuity.IrlPicturesDrawTheIrlPapik).
- gen: edit phone_bridge
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only the hand holding the phone (only the hand and the sleeve are seen: a black hoodie sleeve, the silver watch on the LEFT wrist / the thin gold bracelet on the RIGHT wrist as in the reference): he is now the real-life man from the second image: {PAPIK_OUT}. The same pose, the same place in the frame, the same action and expression. Everything else stays exactly the same: the other people, the place, the light, the composition. {NOTEXT} {IPHONE}
- avoid: 0.30 0.10 0.40 0.30
- screen: 0.75 0.38 0.15 0.28

### phone_bridge_irl2
phone_bridge_irl's dark rings under his eyes read as eyeglasses at page size (wave s, both 🪂 Nika readers, like bridge_irl2).
- gen: edit phone_bridge_irl
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only one thing: the face of the young man holding the phone. He wears NO eyeglasses: make his eyes clearly bare, no dark ring shapes around them; keep only a faint light tired shadow under the lower eyelids, and move the hair strands off his eyes so nothing crosses them. The same expression, the same pose, the same phone with the same blank screen. Everything else stays exactly the same: the bridge, the city, the light, the composition. {NOTEXT} {IPHONE}
- avoid: 0.30 0.10 0.40 0.30
- screen: 0.75 0.38 0.15 0.28
- papik: 0.71 0.15
- time: evening

## 7.7–7.8 Ника, Москва

### metro
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/moscow/metro.webp docs/characters/nika/nika-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Inside the metro car of the first image, crowded. {PAPIK} (third image) holds a phone-charger cable in one hand and a dead phone, looking embarrassed with raised eyebrows; Nika (second image) stands by the seat with USB socket laughing, covering her mouth; passengers around stifle laughter. {HANDS} {NOTEXT} No lettering, no sound effects, no speech text drawn anywhere in the picture. {IPHONE}
- avoid: 0.30 0.30 0.40 0.50
- papik: 0.40 0.40
- nika: 0.65 0.40

### bridge
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/moscow/bridge.webp docs/characters/nika/nika-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The bridge of the first image in the evening, city lights. Nika (second image) and {PAPIK} (third image) walk side by side, small in the frame, she gestures tiredly complaining, he looks at her and laughs, cold breath in the air. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- papik: 0.60 0.45
- nika: 0.40 0.45

### wind_hair
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/nika/nika-face.png docs/characters/owner/papik-dream-face.png docs/locations/moscow/bridge.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up on the bridge of the third image at dusk: a gust of wind blows the dark ash-brown choppy hair of the woman from the first image across the face of the man from the second image; she is turned away laughing, he does not brush the hair away, eyes closed, a small smile. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- nika: 0.35 0.45
- papik: 0.65 0.45

### phone_bridge
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/moscow/bridge.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up of {PAPIK}'s hand (second image) holding a smartphone toward the viewer on the bridge of the first image at dusk, city lights as bokeh. {BLANKSCREEN} {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.05 0.05 0.25 0.40
- screen: 0.38 0.18 0.26 0.52

## v4: кадры, которые заменили v3

Код `story/src/story/05_beforeparty/05_one_shirt/` и `Edge*.cpp` стоит на новых кадрах ниже. Устаревшие v3-кадры (зонт, `party_enter`, `kuni_window`,
`movie_home`, `irina_*`, мастерская Яры, `ticket`, `bag_shirt`, `nika_call`, `e_kkkk`, `e_*dawn/door/friday`) удалены вместе с файлами.
`pinky` и `e_monitor` остались вспомогательными (`art/base/05_beforeparty/05_one_shirt/`): это исходники правок `pinky_glass` и `e_monitor_morning`.

### nika_call_flat_v0
- gen: ref, 1216x832
- frozen: the old picture, kept as the base of the edit (its woman on the laptop was not Nika: long straight hair, no bangs)
- world: irl
- refs: docs/locations/apartment/apartment.webp docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga. {STYLE} His apartment of the first image, a laptop on the desk with a video call: a tired young woman in a faded dark-green hoodie with headphones around her neck in a kitchen. {PAPIK_IRL} (second image) at the desk, seen from behind. {HANDS} {NOTEXT}
- time: night

### nika_call_flat
Ника на ноутбуке по `nika-face.png` (автор 2026-12-03: «не похоже на Нику»).
- gen: edit nika_call_flat_v0
- world: irl
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} Replace the young woman on the laptop screen with exactly the woman from the second image: a messy shoulder-length dark ash-brown choppy bob with blunt ragged bangs over the brows, loose uneven strands at the sides, grey-green eyes, sharp straight eyebrows, slight shadows under the eyes, a small silver ring in one ear, a faded dark-green oversized hoodie with black over-ear headphones around her neck. Same size and place on the screen, tired flat look into the camera. Do not touch the row of small call buttons under her at all: grey camera, grey microphone, one red hang-up, copied exactly from the input image (no green buttons). Keep the kitchen behind her on the screen, the man seen from behind, the desk, the cat, the night window, the light, the camera angle and the composition exactly as they are. {NOTEXT}
- avoid: 0.18 0.17 0.21 0.31; 0.62 0.47 0.04 0.07
- nika: 0.64 0.50
- papik: 0.29 0.32
- time: night

### nika_call_flat_smile
«сдала! савельев чуть не плакал», «…а чай там хоть нормальный?» (7 Nika): her face follows what she says (author: one face for the whole call).
- gen: edit nika_call_flat
- world: irl
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} Change only the face of the young woman on the laptop screen: she smiles widely and proudly, eyes bright and squinting a little with joy, chin up, tired but glowing. Keep her hair, bangs, green hoodie, headphones, the kitchen behind her on the screen, the man seen from behind, the desk, the cat, the night window, the light, the camera angle and the composition exactly as they are. {NOTEXT}
- nika: 0.6 0.5
- papik: 0.28 0.32
- time: night

### nika_call_flat_serious
«слушай. приезжай.» (7 Nika): no joke now.
- gen: edit nika_call_flat
- world: irl
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} Change only the face of the young woman on the laptop screen: she looks straight into the camera, serious and quiet, brows slightly raised, lips pressed together, a soft earnest look that asks for something. Only one pair of headphones: they stay around her neck as in the input image, nothing on her head. Keep her hair, bangs, green hoodie, headphones, the kitchen behind her on the screen, the man seen from behind, the desk, the cat, the night window, the light, the camera angle and the composition exactly as they are. {NOTEXT}
- nika: 0.6 0.5
- papik: 0.28 0.32
- time: night

### nika_call_flat_sad
«ну да.», «ладно. не пропадай совсем.» (7 Nika, «посмотрим»): tired of waiting.
- gen: edit nika_call_flat
- world: irl
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} Change only the face of the young woman on the laptop screen: she looks a little down and away from the camera, a small resigned half-smile with the corners of the mouth down, eyelids heavy, tired of waiting. Keep her hair, bangs, green hoodie, headphones, the kitchen behind her on the screen, the man seen from behind, the desk, the cat, the night window, the light, the camera angle and the composition exactly as they are. {NOTEXT}
- nika: 0.6 0.5
- papik: 0.28 0.32
- time: night

### nika_call_flat_laugh
«в твою однушку? ты ебанутый?» (7 Nika, «приезжай ты»): she laughs into her fist.
- gen: edit nika_call_flat
- world: irl
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} Change only the face of the young woman on the laptop screen: she laughs with her eyes squeezed shut and her mouth open, one fist raised to her mouth, shoulders up, an incredulous laugh. Keep her hair, bangs, green hoodie, headphones, the kitchen behind her on the screen, the man seen from behind, the desk, the cat, the night window, the light, the camera angle and the composition exactly as they are. {NOTEXT}
- nika: 0.6 0.5
- papik: 0.28 0.32
- time: night

### ticket_phone
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/apartment/apartment.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Over-the-shoulder close-up: his hand holds a smartphone in the apartment of the first image; on the glowing screen the small figure of {KUNI} (second image) stands at the screen's bottom edge, watching; the screen is otherwise empty. {BLANKSCREEN} {HANDS} {NOTEXT} {IPHONE}
- kuni: 0.57 0.42
- papik: 0.88 0.12
- time: night

### bag_phone
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/apartment/apartment.webp docs/characters/kuni/kuni-self-confident.jpg docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} A still life, no people in the room: an open travel bag on the bed of the apartment of the first image: socks, a charger, a sweater, a black shirt lying on top. On the desk beside it stands the same smartphone as in the second image, leaning upright against a mug, its glowing screen shows the same tiny drawn catgirl maid as in the second image, now pointing at the bag. The catgirl exists ONLY as a small picture inside the phone screen; there is no person standing in the room. {HANDS} {NOTEXT} {IPHONE}
- kuni: 0.27 0.4
- time: night

### ticket_phone_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit ticket_phone
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- world: irl
- kuni: 0.57 0.42
- papik: 0.88 0.12
- time: night

### bag_phone_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit bag_phone
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- world: irl
- kuni: 0.27 0.4
- time: night

### easel_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit easel
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.55 0.25 0.35 0.50
- papik: 0.15 0.40
- kuni: 0.88 0.50
- time: evening

## full-w7-G

### papik_bed_phone_irl_gloom_oldphone
Прежняя `papik_bed_phone_irl_gloom` (файл в `art/base/05_beforeparty/05_one_shirt/`): телефон не по канону (одна круглая камера в углу (7/8/SE)); база правки телефона (автор, 2026-11-22). С 2026-12-14 мрачный кадр правится от перерисованного `papik_bed_phone_irl`: эта старая картинка — история, ничего не делается из неё.
- gen: edit 05_beforeparty/10_not_two_days/papik_bed_phone_irl
- prompt: {EDIT_STYLE} Add a manga gloom effect on the young man lying in bed ONLY: dense dark vertical hatching lines hanging down from the top over his forehead and eyes, a faint dark scribbled cloud of hatching above his head. Keep exactly as they are: his face and tired eyes, his hair, exactly two arms, the phone in his hand, the bracelet and the watch, the pillow, the blanket, the night light, the composition. {HANDS} {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### papik_bed_phone_irl_gloom
Nika: «ладно, я поняла» — he types and erases; readers wanted the gloom on him (reader review full-w7-G p16). Remade 2026-12-14 from the redrawn `05_beforeparty/10_not_two_days/papik_bed_phone_irl` (no window, two arms): the gloom hatching on him only; the phone is the iPhone 15 Pro of that picture, nothing left to fix.
- gen: edit 05_beforeparty/10_not_two_days/papik_bed_phone_irl
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Add a manga gloom effect on the young man lying in bed ONLY: dense dark vertical hatching lines hanging down from the top over his forehead and eyes, a faint dark scribbled cloud of hatching above his head. Keep exactly as they are: his face and tired eyes, his hair, exactly two arms, the phone in his hand (the iPhone 15 Pro back of the second image stays as it is), the bracelet and the watch, the pillow, the blanket, the dark headboard and the plain wall with no window, the night light, the composition. {HANDS} {NOTEXT} {IPHONE}
- world: irl
- avoid: 0.40 0.21 0.22 0.42; 0.28 0.09 0.26 0.32
- papik: 0.50 0.50
- time: night

## full-w8-I2

### metro_irl_shirt_oldphone
Прежняя `metro_irl_shirt` (файл в `art/base/05_beforeparty/05_one_shirt/`): телефон не по канону (одна камера); база правки телефона (автор, 2026-11-22).
- gen: edit metro_irl
- prompt: {EDIT_STYLE} Change only the clothes of the young man in the open black hoodie with the dead phone and the cable: instead of the hoodie and the white tank top he now wears a black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, tucked into the dark grey jeans, the thin gold chain at the open collar. His face, hair, hands, watch, bracelet, pose, expression and any manga marks stay exactly the same. Everything else stays exactly the same: the other people, the place, the light, the composition. {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### metro_irl_shirt
Moscow 🪂: Kuni told him «возьми чёрную рубашку», so on the trip he wears it, not the hoodie (author, QA wave 8 #14).
- gen: edit metro_irl_shirt_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the dead smartphone in the hand of the young man in the middle (the one with the cable): redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: every passenger exactly as they are, their own phones too, the laughing people; his face, hair, shirt, cable, watch, bracelet and pose; the woman in the green hoodie; the metro car, the light and the framing. Exactly one such phone. No text, no letters.
- world: irl
- avoid: 0.30 0.30 0.40 0.50; 0.41 0.17 0.09 0.15; 0.58 0.38 0.10 0.13
- papik: 0.45 0.26
- nika: 0.63 0.45
- time: none

### metro_before_shirt_oldphone
Прежняя `metro_before_shirt` (файл в `art/base/05_beforeparty/05_one_shirt/`): телефон не по канону (одна камера); база правки телефона (автор, 2026-11-22).
- gen: edit metro_before
- prompt: {EDIT_STYLE} Change only the clothes of the young man in the open black hoodie with the phone: instead of the hoodie and the white tank top he now wears a black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, tucked into the dark grey jeans, the thin gold chain at the open collar. His face, hair, hands, watch, bracelet, pose, expression and any manga marks stay exactly the same. Everything else stays exactly the same: the other people, the place, the light, the composition. {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### metro_before_shirt
Moscow 🪂: Kuni told him «возьми чёрную рубашку», so on the trip he wears it, not the hoodie (author, QA wave 8 #14).
- gen: edit metro_before_shirt_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the dead smartphone in the hand of the young man in the middle (the one with the cable): redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: every passenger exactly as they are, their own phones too; his face, hair, shirt, cable, watch, bracelet and pose; the woman in the green hoodie; the metro car, the light and the framing. Exactly one such phone. No text, no letters.
- world: irl
- avoid: 0.30 0.30 0.40 0.50; 0.37 0.15 0.10 0.17; 0.57 0.38 0.10 0.14
- papik: 0.42 0.23
- nika: 0.61 0.45
- time: none

### metro_irl_sweat_shirt_oldphone
Прежняя `metro_irl_sweat_shirt` (файл в `art/base/05_beforeparty/05_one_shirt/`): телефон не по канону (одна камера); база правки телефона (автор, 2026-11-22).
- gen: edit 06_finale/01_friday/metro_irl_sweat
- prompt: {EDIT_STYLE} Change only the clothes of the blushing young man in the open black hoodie with the dead phone and the cable: instead of the hoodie and the white tank top he now wears a black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, tucked into the dark grey jeans, the thin gold chain at the open collar. His face, hair, hands, watch, bracelet, pose, expression and any manga marks stay exactly the same. Everything else stays exactly the same: the other people, the place, the light, the composition. {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### metro_irl_sweat_shirt
Moscow 🪂: Kuni told him «возьми чёрную рубашку», so on the trip he wears it, not the hoodie (author, QA wave 8 #14).
- gen: edit metro_irl_sweat_shirt_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the dead smartphone in the hand of the young man in the middle (the one with the cable): redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: every passenger exactly as they are, their own phones too, the laughing people; his blush, the sweat drops and lines, his face, hair, shirt, cable, watch, bracelet and pose; the woman in the green hoodie; the metro car, the light and the framing. Exactly one such phone. No text, no letters.
- world: irl
- avoid: 0.30 0.30 0.40 0.50; 0.38 0.05 0.12 0.22; 0.56 0.22 0.12 0.18
- papik: 0.44 0.17
- nika: 0.62 0.31
- time: none

### bridge_irl2_shirt_v0
Moscow 🪂: Kuni told him «возьми чёрную рубашку», so on the trip he wears it, not the hoodie (author, QA wave 8 #14).
- frozen: the old picture, kept as the base of the edit (author 2026-12-03: the place was not Moscow / Nika not by her reference)
- gen: edit bridge_irl2
- prompt: {EDIT_STYLE} Change only the clothes of the dark-haired young man in the open black hoodie on the right: instead of the hoodie and the white tank top he now wears a black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, tucked into the dark grey jeans, the thin gold chain at the open collar. His face, hair, hands, watch, bracelet, pose, expression and any manga marks stay exactly the same. Everything else stays exactly the same: the other people, the place, the light, the composition. {NOTEXT}
- world: irl
- avoid: 0.30 0.30 0.40 0.50; 0.60 0.44 0.07 0.09; 0.41 0.56 0.05 0.07
- papik: 0.64 0.49
- nika: 0.43 0.59
- time: evening

### bridge_irl2_shirt
Moscow 🪂: Kuni told him «возьми чёрную рубашку», so on the trip he wears it, not the hoodie (author, QA wave 8 #14).
- gen: edit bridge_irl2_shirt_v0
- refs: art/refs-local/moscow/kotelnicheskaya-embankment.webp
- prompt: {EDIT_STYLE} Replace ONLY the background behind the two people with the real place of the second image: the granite embankment of the Moscow river with the Kotelnicheskaya Stalin high-rise across the water and the low bridge, seen from the same eye level, now on a cold windy late-autumn evening: a dark-blue sky with the last orange strip at the horizon, the high-rise and the bridge lit with warm lights, the river reflecting them, the embankment lamps lit. The two people stand on the embankment pavement by the granite parapet. {PHOTOBG} Keep both people exactly as they are: their faces, hair, clothes, hands, poses, sizes and places in the frame. Keep the camera angle and the composition. {NOTEXT}
- world: irl
- avoid: 0.30 0.30 0.40 0.50; 0.60 0.44 0.07 0.09; 0.41 0.56 0.05 0.07
- papik: 0.64 0.49
- nika: 0.43 0.59
- time: evening

### phone_bridge_irl2_shirt_v0
Moscow 🪂: Kuni told him «возьми чёрную рубашку», so on the trip he wears it, not the hoodie (author, QA wave 8 #14).
- frozen: the old picture, kept as the base of the edit (author 2026-12-03: the place was not Moscow / Nika not by her reference)
- gen: edit phone_bridge_irl2
- prompt: {EDIT_STYLE} Change only the clothes of the young man in the open black hoodie holding the phone: instead of the hoodie and the white tank top he now wears a black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, tucked into the dark grey jeans, the thin gold chain at the open collar. His face, hair, hands, watch, bracelet, pose, expression and any manga marks stay exactly the same. Everything else stays exactly the same: the other people, the place, the light, the composition. {NOTEXT} {IPHONE}
- world: irl
- avoid: 0.30 0.10 0.40 0.30
- screen: 0.75 0.38 0.15 0.28
- papik: 0.71 0.15
- time: evening

### phone_bridge_irl2_shirt
Moscow 🪂: Kuni told him «возьми чёрную рубашку», so on the trip he wears it, not the hoodie (author, QA wave 8 #14).
- gen: edit phone_bridge_irl2_shirt_v0
- refs: art/refs-local/moscow/kotelnicheskaya-embankment.webp
- prompt: {EDIT_STYLE} Replace ONLY the background behind the young man with the real place of the second image: the granite embankment of the Moscow river with the Kotelnicheskaya Stalin high-rise across the water and the low bridge, on a cold late-autumn evening: a dark-blue sky with the last orange strip, the high-rise lit warm, the embankment lamps lit; the granite parapet beside him instead of the iron railing. {PHOTOBG} Keep him exactly as he is: face, hair, clothes, the phone in his hand with its blank screen in the same place and size, watch, bracelet, pose and framing. {NOTEXT} {IPHONE}
- world: irl
- avoid: 0.30 0.10 0.40 0.30
- screen: 0.75 0.38 0.15 0.28
- papik: 0.71 0.15
- time: evening

### wind_hair_irl_shirt_v0
Moscow 🪂: Kuni told him «возьми чёрную рубашку», so on the trip he wears it, not the hoodie (author, QA wave 8 #14).
- frozen: the old picture, kept as the base of the edit (author 2026-12-03: the place was not Moscow / Nika not by her reference)
- gen: edit wind_hair_irl
- prompt: {EDIT_STYLE} Change only the clothes of the man with closed eyes in the black hoodie: instead of the hoodie and the white tank top he now wears a black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, tucked into the dark grey jeans, the thin gold chain at the open collar. His face, hair, hands, watch, bracelet, pose, expression and any manga marks stay exactly the same. Everything else stays exactly the same: the other people, the place, the light, the composition. {NOTEXT}
- world: irl
- avoid: 0.30 0.20 0.40 0.60; 0.08 0.18 0.34 0.54; 0.58 0.40 0.13 0.27
- nika: 0.64 0.52
- papik: 0.25 0.45
- time: evening

### wind_hair_irl_shirt_v1
Moscow 🪂, the embankment in the evening (author 2026-12-03: «момент где у Ники развеваются волосы — вайбовый, нарисуй новый арт: она радуется/смеётся, волосы развеваются, он смотрит на неё»).
- purpose: вайб вечера: она смеётся на ветру, он смотрит на неё — и понимает, что живой
- frozen: the composition the author asked for (2026-12-03), kept as the base of the eyes/hair edit
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: art/refs-local/moscow/kotelnicheskaya-embankment.webp docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} The evening embankment of the first image: the Kotelnicheskaya Stalin high-rise across the Moscow river lit warm against a dark-blue sky with the last orange strip, the granite parapet, river lights, softly out of focus. {PHOTOBG} A strong cold wind. Medium close shot of the two of them at the parapet, from the chest up. On the RIGHT the young woman {NIKA7} (third and fourth images) laughing out loud with her eyes squeezed happily shut and her head tilted back a little, one hand holding the headphones on her neck, her messy dark ash-brown bob and bangs whipped sideways by the wind in long flowing strands across the frame, sparkling city lights behind her, thin manga wind lines. On the LEFT the young man {PAPIK_TRIP} (second image) turned towards her, eyes OPEN, looking at her with a quiet soft stunned smile, a faint blush, the wind ruffling his fringe. Exactly two people, each with two hands. {HANDS} {NOTEXT}
- shows: набережная вечером; ветер; она смеётся, волосы развеваются; он смотрит на неё
- avoid: 0.30 0.20 0.40 0.60
- nika: 0.66 0.45
- papik: 0.25 0.45

### wind_hair_irl_shirt
Moscow 🪂, the embankment in the evening (author 2026-12-03: «момент где у Ники развеваются волосы — вайбовый, нарисуй новый арт: она радуется/смеётся, волосы развеваются, он смотрит на неё»).
- purpose: вайб вечера: она смеётся на ветру, он смотрит на неё — и понимает, что живой
- gen: edit wind_hair_irl_shirt_v1
- refs: docs/characters/nika/nika-face.png docs/characters/owner/papik-trip.png
- prompt: {EDIT_STYLE} Fix two details only. The man on the left: his eyes are warm BROWN like the third image (not grey, not green). The laughing woman on the right: her hair is the darker muted ash-brown of the second image (a dark grey-brown, not light grey, not green), the same windblown shape. Faces, expressions, poses, clothes, the wind lines and the background stay exactly the same. {NOTEXT}
- world: irl
- time: evening
- avoid: 0.30 0.20 0.40 0.60
- nika: 0.66 0.45
- papik: 0.25 0.45

### msk_look
7.8 набережная вечером: они остановились у парапета, посмотрели друг на друга (автор 2026-12-04: «не хватает панели: встали, посмотрели друг на друга, отвернулись, только после этого „чё уставился?“ — растяни этот момент»). Немая.
- purpose: пауза перед «чё уставился?»: взгляд глаза в глаза
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: art/refs-local/moscow/kotelnicheskaya-embankment.webp docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png data/img/05_beforeparty/05_one_shirt/wind_hair_irl_shirt.webp
- prompt: {IRL7} The evening embankment of the first image: the Kotelnicheskaya Stalin high-rise across the Moscow river lit warm against a dark-blue sky with the last orange strip, the granite parapet, river lights, softly out of focus; the same place, light and clothes as the fourth image. {PHOTOBG} A quiet moment: the two of them have stopped at the parapet and stand face to face in profile, close, looking straight into each other's eyes, no smiles yet, lips slightly parted, a faint blush on both; the wind lifts a few strands of her hair between them. On the LEFT the young man {PAPIK_TRIP} (second image), brown eyes; on the RIGHT the young woman {NIKA7} (third image). Chest-up, the high-rise between and behind their faces. Exactly two people, each with two hands. {HANDS} {NOTEXT}
- shows: набережная вечером; они остановились и смотрят друг на друга
- avoid: 0.35 0.0 0.3 0.25
- papik: 0.3 0.45
- nika: 0.7 0.45

### bridge_irl2_shirt_close
Крупный план `bridge_irl2_shirt` для 05_beforeparty/05_one_shirt/MoscowVisit.cpp: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup bridge_irl2_shirt 0.0667 0.0581 0.4667 0.3837
- time: evening
- world: irl
- avoid: 0.500 0.630 0.500 0.370
- prompt: the same as the first image.

### nika_call_flat_close
Крупный план `nika_call_flat` для 05_beforeparty/05_one_shirt/Nika.cpp:41: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup nika_call_flat 0.5402 0.3667 0.1796 0.4667
- time: night
- world: irl
- nika: 0.333 0.286
- prompt: the same as the first image. The call buttons under her stay grey camera, grey microphone and one red hang-up, no green button.

### nika_call_flat_sad_close
Крупный план `nika_call_flat_sad` для 05_beforeparty/05_one_shirt/Nika.cpp:52, 05_beforeparty/05_one_shirt/Nika.cpp:86: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup nika_call_flat_sad 0.3967 0.3442 0.4667 0.5116
- time: night
- world: irl
- nika: 0.436 0.305
- prompt: the same as the first image.

### nika_call_flat_serious_close
Крупный план `nika_call_flat_serious` для 05_beforeparty/05_one_shirt/Nika.cpp:46: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup nika_call_flat_serious 0.3967 0.4081 0.4667 0.3837
- time: night
- world: irl
- nika: 0.436 0.239
- prompt: the same as the first image.

### nika_call_flat_smile_close
Крупный план `nika_call_flat_smile` для 05_beforeparty/05_one_shirt/Nika.cpp:97: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup nika_call_flat_smile 0.5298 0.3396 0.2004 0.5206
- time: night
- world: irl
- avoid: 0.445 0.25 0.2 0.135
- nika: 0.545 0.32
- prompt: the same as the first image.

## 7.8–7.9 гостевая поездка к Нике и ночь в Москве (WP4, 2026-12-03)

Комната Ники — та же съёмная комнатка, что в `e_laptop_meow_moscow` (узкая кровать вдоль стены под окном, столик с
ноутбуком у изголовья, худи на стуле): в гостях он засыпает там одетым, после переезда это их первая ночь. В гостях на
нём чёрная рубашка (Куня: «Чёрную рубашку возьми»), в эпилоге — домашний IRL-вид (худи нараспашку поверх майки).

### nika_room_guest_night_v0
7.8 гостевая ночь: фильм на ноутбуке, она уснула у него на плече, он боится пошевелиться. Близость — только эта.
- purpose: устала по-настоящему, а он рядом и одет
- frozen: the old picture, kept as the base of the edit (author 2026-12-03: the place was not Moscow / Nika not by her reference)
- gen: ref, 1216x832
- world: irl
- time: night
- refs: 99_endings/jump_nika/e_laptop_meow_moscow docs/characters/nika/nika-full.png docs/characters/owner/papik-irl-full.png
- prompt: {IRL7} The same small rented Moscow room as in the first image (the narrow bed along the wall under the window, the small desk beside it, a hoodie on the chair), late at night now: the window dark with a few city lights, only a small warm desk lamp and the cold blue glow of an open laptop that stands on a chair in front of the bed, a film playing (the screen just a soft blue glow). Nika (second image: messy shoulder-length dark ash-brown choppy bob with blunt bangs, an oversized faded dark-green hoodie, baggy grey jeans, socks) and the young man (third image: dark chestnut-brown hair with an undercut, brown eyes, dark circles under the eyes, a black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, dark grey jeans, a silver wristwatch on his LEFT wrist) sit side by side on the bed with their backs against the wall and their legs stretched out, both fully dressed. She has fallen asleep with her head on his shoulder, lips slightly parted; he sits very still, awake, afraid to move, looking down at her with a soft surprised half-smile. Exactly two people, each with two hands. No cat. {HANDS} {NOTEXT}
- shows: она спит у него на плече; оба одеты; ноутбук с фильмом
- avoid: 0.02 0.02 0.30 0.25
- nika: 0.65 0.34
- papik: 0.77 0.22

### nika_room_guest_night
7.8 гостевая ночь: фильм на ноутбуке, она уснула у него на плече, он боится пошевелиться. Близость — только эта.
- gen: edit nika_room_guest_night_v0
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} Make the young woman asleep on his shoulder exactly Nika of the second image: her hair colour is dark ash-BROWN like in the second image (NOT green, NOT grey-green, NOT teal), a messy shoulder-length choppy bob with blunt ragged bangs, a small silver ring in one ear, the same faded dark-green hoodie with the black headphones around her neck. Keep her pose, her closed eyes and her place; keep the young man, the room, the laptop, the lamp light and the composition exactly as they are. {NOTEXT}
- purpose: устала по-настоящему, а он рядом и одет
- world: irl
- time: night
- shows: она спит у него на плече; оба одеты; ноутбук с фильмом
- avoid: 0.02 0.02 0.30 0.25
- nika: 0.65 0.34
- papik: 0.77 0.22

### nika_guest_whisper_close
Основа для nika_guest_whisper: кусок кадра nika_room_guest_night (она у него на плече), вырезанный кодом (`closeup`),
так что композиция та же, что на панели над ней.
- gen: closeup nika_room_guest_night 0.43 0.154 0.5 0.349
- world: irl
- time: night
- refs: docs/characters/nika/nika-face.png docs/characters/owner/papik-trip.png
- prompt: the young woman asleep with her head on the young man's shoulder, her eyes closed, he smiles to himself in the dark room.

### nika_guest_whisper
7.8 гостевая ночь: «…на диван не уходи. он сломан.» (автор 2026-12-05: другая эмоция, не сон). Она не спит: из-под
чёлки, почти не открывая глаз, смотрит на него и врёт про диван (он в углу целый), чтобы он остался; он замер.
- purpose: «…на диван не уходи. он сломан.»
- gen: edit nika_guest_whisper_close
- world: irl
- time: night
- prompt: {QUICK_EDIT} she is not asleep any more: her eyes are half-open, sleepy, looking up at him from under her bangs; a faint blush on her cheeks; her lips slightly parted as if whispering, with a tiny shy, guilty smile at the corner of her mouth (she is asking him to stay). He stopped smiling: his eyes are turned down to her, a little surprised, holding still. Her head stays on his shoulder, the same pose.
- shows: она не спит, шепчет снизу ему; он замер, смотрит на неё
- nika: 0.45 0.55
- papik: 0.68 0.35

### guest_night_glow
7.8 гостевая ночь, «спишь?» (A1, 2026-12-09): тот же кадр, что nika_room_guest_night; на кровати у его свободной руки
загорелся телефон, холодный свет снизу на руку; он скосил глаза на экран, Ника спит у него на плече.
- purpose: ночью пишет Куня, а рядом спит Ника
- has: nika_room_guest_night (она на плече), его телефон (iPhone)
- gen: edit nika_room_guest_night
- refs: docs/props/iphone/iphone-back.webp
- world: irl
- time: night
- prompt: {EDIT_STYLE} The film is over: the laptop screen on the chair is now dark. On the blanket beside the young man's free right hand lies his phone ({IPHONE}), face up, and its screen has just lit up: a small cold white rectangle of light, the brightest thing in the dark room, throwing a faint cold glow on his fingers and his jeans. He has not moved his body, but his eyes are turned down to the phone. Nika stays exactly as she is, asleep on his shoulder. Keep the room, the lamp, the window, both people's clothes, poses and the composition exactly as they are. {BLANKSCREEN} {NOTEXT}
- shows: она спит у него на плече; телефон горит на кровати у его руки
- avoid: 0.02 0.02 0.30 0.25
- nika: 0.65 0.34
- papik: 0.77 0.22

### guest_night_phone
7.8 гостевая ночь, «спишь?»: его рука с телефоном крупно, экран — движок; у края кадра её волосы и зелёный худи на его плече.
- purpose: «Kuni~: спишь?»
- has: guest_night_glow
- gen: ref, 1024x920
- world: irl
- time: night
- refs: guest_night_glow docs/props/iphone/iphone-back.webp docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png
- prompt: {IRL7} {KAWAII7} Continue the scene of the first image, the same dark room at night: a close-up of his right hand (a dark sleeve rolled to the elbow) holding his phone ({IPHONE}) low against his chest, screen towards the viewer, large in the frame; his fingers are BEHIND the phone and only his thumb rests on the side edge, so the WHOLE screen is free, no finger on it; the screen is the only bright thing and lights his fingers in cold white. In the top left corner, small and soft, out of focus, a bit of the messy DARK ASH-BROWN hair (warm dark brown, NOT grey, NOT silver) of the young woman asleep on his shoulder and a bit of her dark-green hoodie; the phone is held upright, not tilted. Behind, darkness and the faint warm light of the desk lamp. {BLANKSCREEN} {HANDS} {NOTEXT}
- shows: его телефон крупно в темноте; её волосы у края
- screen: 0.385 0.095 0.325 0.8 0

### guest_night_face_down
7.8 гостевая ночь, «спишь?» без ответа: его рука кладёт телефон экраном вниз на одеяло, свет экрана гаснет под ним.
- purpose: он не отвечает
- has: guest_night_phone
- gen: ref, 1216x552
- world: irl
- time: night
- refs: guest_night_phone guest_night_glow docs/props/iphone/iphone-back.webp
- prompt: {IRL7} {KAWAII7} Continue the scene of the first image, the same dark room at night: a close-up of his right hand (a dark sleeve rolled to the elbow) pressing his phone ({IPHONE}) FACE DOWN onto the grey blanket of the bed: we see the back of the phone with the triple camera, and only a thin cold rim of light leaks out from under its edges onto the blanket. Beside it, the knee of his dark grey jeans. Dark, quiet, only the warm lamp far away. {HANDS} {NOTEXT}
- shows: телефон экраном вниз на одеяле

### nika_room_guest_morning_v0
7.8 второй день: он проснулся там же, сидя, кто-то накинул на него плед; она в дверях с двумя кружками.
- purpose: утро второго дня, уставшие оба, быт
- frozen: the old picture, kept as the base of the edit (author 2026-12-03: the place was not Moscow / Nika not by her reference)
- gen: ref, 1216x832
- world: irl
- time: morning
- refs: nika_room_guest_night docs/characters/nika/nika-full.png docs/characters/owner/papik-irl-full.png
- prompt: {IRL7} The same small rented Moscow room as in the first image, now in grey early morning daylight from the window (cloudy sky, rooftops). The young man from the first image (black button-up shirt, rumpled now, dark grey jeans, silver watch on his LEFT wrist) wakes up still sitting on the narrow bed against the wall, a checked plaid blanket thrown over his legs, rubbing one eye with his hand, hair messy. Nika (second image: messy dark ash-brown choppy bob, the same faded dark-green hoodie) stands in the doorway on the right, sleepy, hair even messier, holding two mugs and stretching one out towards him, a crooked yawning half-smile. The laptop is closed on the chair. Exactly two people, each with two hands. No cat. {HANDS} {NOTEXT}
- shows: он проснулся на кровати сидя, плед; она с двумя кружками
- avoid: 0.02 0.02 0.30 0.25
- papik: 0.35 0.35
- nika: 0.78 0.30

### nika_room_guest_morning
7.8 второй день: он проснулся там же, сидя, кто-то накинул на него плед; она в дверях с двумя кружками.
- gen: edit nika_room_guest_morning_v0
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} Make the young woman in the doorway exactly Nika of the second image: her hair colour is dark ash-BROWN like in the second image (NOT green, NOT grey-green, NOT teal), a messy shoulder-length choppy bob with blunt ragged bangs (sleep-messy), grey-green eyes, sharp straight eyebrows, a small silver ring in one ear, the same faded dark-green hoodie. Keep her pose, the two mugs and her place; keep the young man, the plaid, the room, the morning light and the composition exactly as they are. {NOTEXT}
- purpose: утро второго дня, уставшие оба, быт
- world: irl
- time: morning
- shows: он проснулся на кровати сидя, плед; она с двумя кружками
- avoid: 0.02 0.02 0.30 0.25
- papik: 0.35 0.35
- nika: 0.78 0.30

### msk_m01
7.8 метро, панель 1 (автор 2026-12-04: метро панелями движка, каждая следующая рисуется от предыдущей): утро его города, он спускается в метро.
- purpose: дорога начинается
- gen: ref, 1216x464
- world: irl
- time: morning
- refs: docs/characters/owner/papik-trip.png docs/locations/moscow/metro.webp
- prompt: {IRL7} An early grey cold morning in his ordinary Russian city. Seen from BEHIND him: the young man {PAPIK_TRIP} (first image) walks down the steps into an underground metro entrance, we see his back, the back of his head with the undercut, the black sports bag on the strap over his shoulder, one hand on the steel handrail; the stairs go down into the lit station below him; grey apartment blocks and a cold sky around the entrance. {HANDS} {NOTEXT}
- shows: его город утром; спускается в метро
- papik: 0.5 0.5
- avoid: 0.0 0.0 1.0 0.25

### msk_m02_v0
7.8 метро, панель 2: телефон сел.
- purpose: сел телефон — причина шутки
- frozen: variant 3a the author chose, base of the doors fix
- gen: ref, 912x1024
- world: irl
- time: morning
- refs: msk_m03 docs/characters/owner/papik-trip.png
- prompt: {IRL7} Continue the scene of the previous panel (the first image): the same carriage, the same light, the same young man in the same clothes, the same art style. He STANDS in the carriage: a close-up of his two hands in front of his chest holding his only phone, {IPHONE}: the black screen shows only a small red empty-battery icon; the white charging cable coiled in his other hand; the silver watch on his LEFT wrist, the thin gold bracelet on his RIGHT wrist; behind, softly out of focus, the carriage and its blue benches. No knees, no seat under him. {HANDS} {NOTEXT}
- shows: сел телефон; кабель в руке

### msk_m02
7.8 метро, панель 2: телефон сел.
- purpose: сел телефон — причина шутки
- gen: edit msk_m02_v0
- prompt: {EDIT_STYLE} Fix the background only (author: «дверь продублировалась»): behind his hands the carriage doors are drawn twice; keep exactly ONE pair of sliding doors behind his hands and make the rest a plain carriage wall with a window, poles and the blue bench. His hands, the phone ({IPHONE}) with the red empty-battery icon, the cable, the watch and the bracelet stay exactly the same. {HANDS} {NOTEXT}
- world: irl
- time: morning
- shows: сел телефон; кабель в руке

### msk_m03_face0
7.8 метро, панель 3: он заходит в вагон.
- frozen: the panel the author approved before the trip look was redrawn (2026-12-04), base of the face swap
- purpose: он входит в вагон
- gen: ref, 1216x912
- world: irl
- time: morning
- refs: msk_m01 docs/characters/owner/papik-trip.png docs/locations/moscow/metro.webp
- prompt: {IRL7} Continue the scene of the previous panel (the first image): the same young man, the same clothes, bag and morning, the same art style. The camera is now INSIDE a metro carriage (like the third image: light grey walls, long blue benches, steel poles, handles), looking at the open sliding doors: from the platform he {PAPIK_TRIP} steps in through the doors towards the camera, the bag over his shoulder, his hands empty; a few seated passengers with ordinary faces at the edges of the frame. {HANDS} {NOTEXT}
- shows: заходит в вагон
- papik: 0.5 0.45

### msk_m03
7.8 метро, панель 3: он заходит в вагон.
- purpose: он входит в вагон
- gen: edit msk_m03_face0
- refs: docs/characters/owner/papik-trip.png
- prompt: {EDIT_STYLE} Replace ONLY the face and the hair of the young man in the black shirt with those of the second image (author 2026-12-04: «заменить, не перерисовывая, лицо»): his real-life face, younger and thinner, messy dark chestnut-brown hair with an undercut and an unkempt fringe over the right side of his forehead, brown eyes, clean skin under the eyes. Keep his expression, head angle, pose, body, clothes, hands and everything else in the picture exactly the same: the other people, the place, the light, the composition, the panel borders. {NOTEXT}
- world: irl
- time: morning
- shows: заходит в вагон
- papik: 0.5 0.45

### msk_m04_face0
7.8 метро, панель 4: общий план вагона — он стоит, с краю сидит тянка, за ней небольшая розетка (автор: «нарисуй 1 кадр, где Папик стоит в вагоне метро, с краю сидит тянка, сзади неё — USB-розетка, не так крупно»).
- frozen: the panel the author approved before the trip look was redrawn (2026-12-04), base of the face swap
- purpose: расстановка шутки
- gen: ref, 1216x832
- world: irl
- time: morning
- refs: msk_m03 docs/characters/owner/papik-trip.png
- prompt: {IRL7} Continue the scene of the previous panel (the first image): the very same carriage, the same light, the same colours and the same art style, the same people in the same clothes; nothing changes between the panels except the camera and the moment. Inside the carriage, seen from the aisle: he {PAPIK_TRIP} stands holding a vertical steel pole with one hand, the dead phone ({IPHONE}) in the other, looking around. On the right, a young woman, a stranger: long straight black hair with blunt bangs in a low ponytail, a beige trench coat over a white top, black trousers, wired white earbuds, a paperback book, reads her book. She sits on the very END seat of the long blue bench, right by the doors, her shoulder against the steel-and-glass partition at the end of the bench; on that partition, directly behind her shoulder, is the only USB socket of the carriage, a SMALL steel plate, half hidden by her shoulder and ponytail. A few other seated passengers with ordinary faces further along the benches; the bench right next to her is taken by a sleepy man. {HANDS} {NOTEXT}
- shows: он стоит в вагоне; с краю сидит тянка; за её плечом небольшая розетка
- papik: 0.4 0.4

### msk_m04
7.8 метро, панель 4: общий план вагона — он стоит, с краю сидит тянка, за ней небольшая розетка (автор: «нарисуй 1 кадр, где Папик стоит в вагоне метро, с краю сидит тянка, сзади неё — USB-розетка, не так крупно»).
- purpose: расстановка шутки
- gen: edit msk_m04_face0
- refs: docs/characters/owner/papik-trip.png
- prompt: {EDIT_STYLE} Replace ONLY the face and the hair of the young man in the black shirt with those of the second image (author 2026-12-04: «заменить, не перерисовывая, лицо»): his real-life face, younger and thinner, messy dark chestnut-brown hair with an undercut and an unkempt fringe over the right side of his forehead, brown eyes, clean skin under the eyes. Keep his expression, head angle, pose, body, clothes, hands and everything else in the picture exactly the same: the other people, the place, the light, the composition, the panel borders. {NOTEXT}
- world: irl
- time: morning
- shows: он стоит в вагоне; с краю сидит тянка; за её плечом небольшая розетка
- papik: 0.4 0.4

### msk_m05_v0
7.8 метро, панель 5: розетка за её плечом.
- purpose: что он заметил
- frozen: variant 5c the author chose, base of the zoom-in
- gen: ref, 1024x864
- world: irl
- time: morning
- refs: msk_m04
- prompt: {IRL7} Continue the scene of the previous panel (the first image): the very same carriage, the same light, the same colours and the same art style, the same people in the same clothes; nothing changes between the panels except the camera and the moment. A closer shot of the end of the bench from the previous panel: the same young woman reading, her shoulder and ponytail; peeking out from behind her shoulder on the partition, the small USB socket plate; thin manga focus lines pointing at the socket. She does not notice anything. {HANDS} {NOTEXT}
- shows: розетка за её плечом
- phone: none

### msk_m05
7.8 метро, панель 5: розетка за её плечом.
- purpose: что он заметил
- gen: edit msk_m05_v0
- prompt: {EDIT_STYLE} Make the USB socket the clear focus of the panel (author 2026-12-04: «больший акцент на разъёме: приблизить + манпу»). Zoom the camera in closer on the partition and the small USB socket plate behind her shoulder: the socket plate is near the centre of the frame and well visible, her shoulder, ponytail and the side of her face with the earbud still in the frame at the side, the same young woman, the same carriage and light. Bold black manga focus lines radiate from the socket over the whole panel, a small white manga sparkle and a little glint burst on the socket. The plate has only USB ports, NO mains power outlet. Exactly ONE woman in the frame, on one side only. {NOTEXT}
- world: irl
- time: morning
- shows: розетка за её плечом
- phone: none

### msk_m06
7.8 метро, панель 6: он замечает розетку — крупный план его лица из панели 4, та же композиция (автор 2026-12-04: «приблизить к лицу Папика, взгляд — на разъём, куда-то вправо, не меняя композицию»).
- purpose: его реакция на розетку
- gen: closeup msk_m04 0.26 0.0 0.3 0.37
- refs: docs/characters/owner/papik-trip.png
- prompt: his face and shoulders from the same angle and in the same light; only his eyes and expression change: his brown eyes turn to the RIGHT of the frame, towards the socket behind the young woman, eyebrows slightly up, a hopeful spark, the corner of the mouth lifting; small thin manga focus lines by his eyes. His face and messy hair exactly as on the reference image.
- world: irl
- time: morning
- shows: он замечает розетку
- phone: none

### msk_m07_face0
7.8 метро, панель 7: он тянется к ней с кабелем — «девушка, можно я вам вставлю?»
- frozen: the panel the author approved before the trip look was redrawn (2026-12-04), base of the face swap
- purpose: просьба: без неё до розетки не достать
- gen: ref, 1216x736
- world: irl
- time: morning
- refs: msk_m04 docs/characters/owner/papik-trip.png
- prompt: {IRL7} Continue the scene of the previous panel (the first image): the very same carriage, the same light, the same colours and the same art style, the same people in the same clothes; nothing changes between the panels except the camera and the moment. He {PAPIK_TRIP} has stepped to the end of the bench and bends towards her a little, holding the cable out and pointing with it at the spot behind her shoulder, a polite clumsy hopeful smile, the phone ({IPHONE}) in his other hand; she, the same young woman, lifts her eyes from the book, her back still covering the small socket. Leave the carriage ceiling above them plain and empty for a balloon. {HANDS} {NOTEXT}
- shows: он просит у неё доступ к розетке
- papik: 0.45 0.35
- avoid: 0.0 0.0 1.0 0.22

### msk_m07
7.8 метро, панель 7: он тянется к ней с кабелем — «девушка, можно я вам вставлю?»
- purpose: просьба: без неё до розетки не достать
- gen: edit msk_m04
- prompt: {EDIT_STYLE} The same moment a second later (author 2026-12-04: drawn from panel 4, same composition): the young man is asking the young woman whether he can charge his phone from the USB socket behind her. He holds his iPhone at his chest with a thin white charging cable plugged into its bottom, the cable runs in one unbroken line to the USB plug that he holds in his other hand, held out a little towards the socket behind her; his mouth slightly open, as if speaking to her. She has lowered her book and looks up at him. Keep the carriage, the other passengers, the light, the art style, their clothes and the whole composition exactly as they are. {HANDS} {NOTEXT}
- world: irl
- time: morning
- shows: он просит у неё доступ к розетке
- papik: 0.45 0.35
- avoid: 0.0 0.0 1.0 0.22

### msk_m08
7.8 метро, панель 8: её удивление.
- purpose: её реакция на фразу
- gen: ref, 1024x1024
- world: irl
- time: morning
- refs: msk_m07 msk_m05
- prompt: {IRL7} Continue the scene of the previous panel (the first image): the very same carriage, light, colours and art style, the same young woman in the same clothes on the same end seat. A close-up of her as she reacts to what he just said: he stands right next to her on the LEFT, out of the frame, so she looks UP and to the LEFT at him (author 2026-12-04: «девушка должна смотреть выше, на него, он же стоит рядом»): eyes wide, mouth a small open "o"; with one hand she pulls ONE earbud out of her ear; the earbuds have a single thin white Y-cable running down to her coat, drawn once, not doubled; the book lowered on her knees; a manga surprise burst behind her; behind her on the RIGHT, on the steel-and-glass partition right behind her shoulder, the small steel USB socket plate of the second image is clearly VISIBLE (author: «не видно сзади панели с USB-портами»), and the edge of the blue bench. {HANDS} {NOTEXT}
- shows: её удивление
- phone: none

### msk_m09
7.8 метро, панель 9: его осознание. Голова отражена вручную после генерации (автор 2026-12-04: чёлка на его правый бок, выбритый висок слева на картинке), фон не тронут; перегенерация должна сохранить эту сторону.
- purpose: он понял, что сказал
- gen: ref, 1024x1024
- world: irl
- time: morning
- refs: msk_m07 docs/characters/owner/papik-trip.png
- prompt: {IRL7} Continue the scene of the previous panel (the first image): the very same carriage, the same light, the same colours and the same art style, the same people in the same clothes; nothing changes between the panels except the camera and the moment. A close-up of his face ({PAPIK_TRIP}): frozen, the polite smile stuck, pupils shrunk to dots, colour draining from his face, a dark manga gloom with vertical lines behind him, one big sweat drop. {HANDS} {NOTEXT}
- shows: его осознание
- phone: none

### msk_m10
7.8 метро, панель 10: его неловкость на фоне её озадаченного взгляда — «я про зарядку!»
- purpose: неловкость
- gen: ref, 1216x704
- world: irl
- time: morning
- refs: msk_m07
- prompt: {IRL7} Continue the scene of the previous panel (the first image): the very same carriage, the same light, the same colours and the same art style, the same people in the same clothes; nothing changes between the panels except the camera and the moment. In the foreground on the right, over her shoulder, the young woman on her end seat in profile, deadpan, one eyebrow raised, puzzled; facing her he {PAPIK_TRIP} has a BEET-RED face (red cheeks and ears) with a few clear transparent sweat drops on his forehead, waving his open free hand in front of his chest in denial, mouth open mid-sentence, his black bag unchanged, the cable dangling from the other hand with the phone ({IPHONE}); two seated passengers turn their heads; on the partition right behind her shoulder the small steel USB socket plate stays visible. Leave the empty carriage ceiling on the left plain: NO balloons, NO empty bubbles, NO thought bubbles drawn. {HANDS} {NOTEXT}
- shows: его неловкость; её озадаченный взгляд
- avoid: 0.0 0.0 0.45 0.3

### msk_m11_v0
7.8 метро, панель 11: она отсаживается.
- purpose: ей пришлось подвинуться
- frozen: variant 11c the author chose (2026-12-04), base of the look-at-the-socket fix
- gen: ref, 1024x864
- refs: msk_m04
- prompt: {IRL7} The same carriage, the same young woman and the same art style as in the first image. Close-up on her: she silently slides over from the end seat to the second seat, freeing the end seat by the socket. {NOTEXT}
- world: irl
- time: morning
- phone: none

### msk_m11
7.8 метро, панель 11: фокус на ней — она, глядя на разъём, отсаживается на второе место и освобождает ему крайнее (автор 2026-12-04: распилить плоскую панель на два арта; от 11c: «акцентировать внимание девушки на разъёме и показать лёгкое недовольство»).
- purpose: ей пришлось подвинуться
- gen: edit msk_m11_v0
- world: irl
- time: morning
- prompt: {EDIT_STYLE} Change only her eyes, head and face: she turns her head up and glances sideways at the small USB socket on the wall above the empty seat, her eyes clearly on the socket; mild displeasure: a flat mouth pressed to one side, half-lowered eyelids, one eyebrow slightly down, and a small manga sweat drop of annoyance by her temple. Add a few short thin manga focus lines around the USB socket so it draws the eye. Keep everything else exactly the same: her pose, the book, the seats, the carriage, the light, the composition. {NOTEXT}
- shows: она отсаживается, косясь на розетку с лёгким недовольством
- phone: none

### msk_m11b
7.8 метро, панель 11б: только его рука, провод и движение — втыкает кабель в разъём (автор 2026-12-04: рефы — панель 4 и 11c-1).
- purpose: он наконец втыкает кабель
- gen: ref, 1024x864
- world: irl
- time: morning
- refs: msk_m04 msk_m11
- prompt: {IRL7} The same metro carriage and the same art style as in both images. A close-up of the wall above the end seat that the young woman of the second image has just freed: the small steel USB socket plate on the wall (the one with focus lines in the second image) fills the centre of the frame, the top of the empty blue end seat below it. The hand of the young man of the first image (his dark sleeve rolled up, a thin bracelet on the wrist) comes in from the left edge holding the plug of a thin white USB cable and pushes it into the socket; the cable hangs from the plug in a loose curve down and out of the frame; short thin black manga motion lines along the push and a tiny impact burst at the socket. Only his hand and forearm are in the frame, no faces, no other people. Underground: any window shows only the dark tunnel. {HANDS} {NOTEXT}
- shows: его рука втыкает кабель в разъём
- phone: none

### msk_m12_v0
7.8 метро, панель 12: развязка — он стоит у освободившегося крайнего места и заряжает телефон от розетки на стене, она отсела на второе место и читает.
- purpose: развязка
- frozen: variant 12a the author chose (2026-12-04), base of adding her in the corner
- gen: ref, 1216x736
- world: irl
- time: morning
- refs: msk_m04 msk_m11 msk_m11b
- prompt: {IRL7} The same carriage, the same two people in the same clothes and the same art style as in the images. A wide shot from the same angle as the first image: the young man of the first image stands stiffly by the EMPTY end seat, one hand on the pole, the phone ({IPHONE}) at his chest, the short white cable running from it to the USB socket on the wall above the empty end seat (as plugged in on the third image); he stares hard at the ceiling, face pink with embarrassment. The young woman of the second image now sits on the SECOND seat, one seat further from the socket, reading her book pointedly and not looking at him. The other passengers ignore them. {HANDS} {NOTEXT}
- shows: он стоит и заряжает телефон; она отсела и читает
- papik: 0.4 0.4

### msk_m12
7.8 метро, панель 12: развязка — он стоит у освободившегося крайнего места и заряжает телефон, она отсела на второе место (в углу кадра, автор 2026-12-04: «должно быть видно по крайней мере её ногу, волосы и плечо»).
- purpose: развязка
- gen: edit msk_m12_v0
- world: irl
- time: morning
- refs: msk_m11
- prompt: {EDIT_STYLE} Add only the young woman of the second image, sitting on the second seat in the very bottom-right corner of the picture, cut off by the right edge of the frame: at least her leg in black trousers, her long black hair with the ponytail and her shoulder in the beige trench coat are visible, her book in her lap; she does not look at him. Keep everything else exactly the same: him, the cable, the socket, the empty end seat, the other passengers, the carriage, the light, the composition. {NOTEXT}
- shows: он стоит и заряжает телефон; она отсела, видна в углу
- papik: 0.4 0.4

### msk_page_train_face0
7.8 дорога в Москву, стр. 2: ночной поезд, телефон наконец заряжается в купе, он не спит; рассвет за окном; поезд входит под навесы Ленинградского вокзала (фото платформ). Без слов.
- frozen: the panel the author approved before the trip look was redrawn (2026-12-04), base of the face swap
- purpose: процесс дороги и ожидание встречи; молчаливая страница-пауза
- gen: ref, 1216x1824
- world: irl
- time: none
- refs: docs/characters/owner/papik-trip.png art/refs-local/moscow/leningradsky-platforms.jpg
- prompt: {MANGAPAGE} Four panels, no people talk. The young man is {PAPIK_TRIP} (first image), always the same. Panel 1 (top row, full width): night inside a Russian long-distance sleeper carriage, dim warm night lights, upper bunks with sleeping passengers; he sits on the lower bunk by the dark window, his forearms on the little fold-down table, looking at his only phone that lies on the table finally charging from the socket under it (a white cable, a small green charging glow on the screen, {IPHONE}); his hands are empty, exactly one phone in the panel; streaks of passing lights in the glass. Panel 2 (second row, right, narrow and tall): a close-up of his face in the dark lit by the window, eyes wide open, he cannot sleep, a nervous tight mouth. Panel 3 (second row, left, wide): dawn through the carriage window: misty grey fields, birch woods, wet suburbs of a big city, the first pale light. Panel 4 (the bottom half of the page, full width, big): morning: the long-distance train slides into the real platforms of the second image (the Leningradsky station in Moscow: the long canopies on dark red granite columns, the rows of white globe lamps, the tracks with grey gravel), {PHOTOBG} People wait on the platform, too small to see faces. {HANDS} {NOTEXT}
- shows: ночной поезд; заряжается телефон; не спит; рассвет; поезд входит на платформу Ленинградского вокзала
- papik: 0.5 0.2

### msk_page_train
7.8 дорога в Москву, стр. 2: ночной поезд, телефон наконец заряжается в купе, он не спит; рассвет за окном; поезд входит под навесы Ленинградского вокзала (фото платформ). Без слов.
- purpose: процесс дороги и ожидание встречи; молчаливая страница-пауза
- gen: edit msk_page_train_face0
- refs: docs/characters/owner/papik-trip.png
- prompt: {EDIT_STYLE} In EVERY panel where the young man in the black shirt appears (the sleeper carriage at the table and the close-up of his face), replace his face and hair with those of the second image, fully (author 2026-12-04: the first try changed too little and he looked 30): a 24-year-old with smooth youthful skin, no wrinkles, no deep lines by the nose or under the eyes, a narrow young face, messy dark chestnut-brown hair in the very same colour as on the second image with an unkempt fringe over the right side of his forehead, brown eyes. Recolour his hair and skin to match the second image under the panel's light. Keep his expression, head angle, pose, body, clothes and hands, and everything else on the page exactly the same. {NOTEXT}
- world: irl
- time: none
- shows: ночной поезд; заряжается телефон; не спит; рассвет; поезд входит на платформу Ленинградского вокзала
- papik: 0.5 0.2

### msk_page_meet
7.8 встреча на перроне Ленинградского вокзала (автор 2026-12-03: «я не видел их эмоции при встрече»): он выходит из вагона и ищет её, она у колонны на цыпочках — узнаёт его, лицо загорается; он улыбается; она разгоняется и врезается в него объятием, сумка падает.
- purpose: эмоции встречи вживую после месяцев созвонов
- frozen: only its top panels are shown (the search and the faces); the hug is msk_hug (author 2026-12-04: «пропал поезд, а сумка упала на рельсы»)
- gen: ref, 1216x1216
- world: irl
- time: morning
- refs: docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png art/refs-local/moscow/leningradsky-platforms.jpg
- prompt: {MANGAPAGE} Four panels on the platform of the fourth image (the Leningradsky station in Moscow: canopies on dark red granite columns, white globe lamps, a long-distance train standing at the platform), a cold bright morning. {PHOTOBG} The young man is {PAPIK_TRIP} (first image); the young woman is {NIKA7} (second and third images). Panel 1 (top row, right, wide): he steps down from the carriage door onto the platform with the bag, among other passengers, and looks around searching. Panel 2 (top row, left, narrow): by a red granite column under a globe lamp she stands on tiptoe, hands in her hoodie pocket, scanning the crowd, then she sees him: her face lights up, eyes wide, a big crooked grin. Panel 3 (middle row, full width, short): a close-up of his face: he sees her, surprise melting into a shy warm smile, a faint blush. Panel 4 (the bottom, big, full width): she runs the last steps and crashes into him in a tight hug, her arms around his neck, her feet off the ground for a moment, her face buried in his shoulder laughing; his arms around her, eyes closed, his sports bag dropped on the platform; thin manga motion lines of her run and a small burst where they meet; leave the empty canopy roof above them for balloons. Exactly two main people, each with two hands. {HANDS} {NOTEXT}
- shows: перрон Ленинградского вокзала; он ищет; она узнаёт его; объятие, сумка на полу
- papik: 0.6 0.72
- nika: 0.45 0.72

### msk_hug_v0
7.8 объятие на перроне (автор 2026-12-04: «пропал поезд, а сумка упала на рельсы»; рисуется от предыдущих панелей — верх msk_page_meet, `docs/locations/moscow/msk-meet-top.webp`, иначе окружение «разъезжается»): она с разбега врезается в него, поезд стоит у платформы, сумка падает на перрон у его ног.
- purpose: пик встречи
- frozen: the hug the author approved («объятия заебись»), base of the one-platform fix
- gen: ref, 1216x640
- world: irl
- time: morning
- refs: docs/locations/moscow/msk-meet-top.webp docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png
- prompt: {IRL7} The next panel of the manga page of the first image: continue exactly its platform (the same canopies, red granite columns, globe lamps, the same grey long-distance train with the red stripe, the same light and colours), the same art style and line work, the same two people in the same clothes (he is the young man stepping out of the train, {PAPIK_TRIP}, second image; she is the young woman by the column, {NIKA7}, third image). On the RIGHT side of the frame the same train stands at the platform with an open carriage door. In the middle of the platform she runs the last steps and crashes into him in a tight hug, her arms around his neck, one foot kicked up behind her, her face laughing into his shoulder; his arms around her, eyes closed, a happy grin; his black sports bag has just dropped onto the PLATFORM floor at his feet, well away from the edge. Thin manga motion lines of her run, a small burst where they meet. Leave the canopy roof in the upper left empty. Exactly two main people, each with two hands. {HANDS} {NOTEXT}
- shows: объятие; поезд у платформы; сумка на перроне
- avoid: 0.0 0.0 0.45 0.3
- papik: 0.55 0.45
- nika: 0.45 0.45

### msk_hug
7.8 объятие на перроне (автор 2026-12-04: «пропал поезд, а сумка упала на рельсы»; рисуется от предыдущих панелей — верх msk_page_meet, `docs/locations/moscow/msk-meet-top.webp`, иначе окружение «разъезжается»): она с разбега врезается в него, поезд стоит у платформы, сумка падает на перрон у его ног.
- purpose: пик встречи
- gen: edit msk_hug_v0
- prompt: {EDIT_STYLE} Fix the background on the LEFT only (author 2026-12-04: «два перрона», then «слева был поезд — убери здание, там поезд»): the platform they stand on is an island platform between TWO trains. On the left, beyond the red columns, remove the second platform with its tracks; instead a second grey long-distance train with a red stripe stands right along the left edge of THIS platform, close, its carriages receding into the distance, a few passengers with bags walking by it. No buildings. The two people, their hug, faces, poses, the motion lines, the bag, the red columns with globe lamps, the canopy and the train on the right stay exactly the same. {NOTEXT}
- world: irl
- time: morning
- shows: объятие; поезд у платформы; сумка на перроне
- avoid: 0.0 0.0 0.45 0.3
- papik: 0.55 0.45
- nika: 0.45 0.45

### msk_walk_platform_face0
7.8 после объятия: идут по перрону к выходу, она спрашивает «как дорога?» — он «весело.» (автор 2026-12-03: при встрече она должна спросить).
- frozen: the panel the author approved before the trip look was redrawn (2026-12-04), base of the face swap
- purpose: первые слова после встречи; «весело» — отсылка к шутке в метро
- gen: ref, 1216x608
- refs: msk_hug docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} The next panel after the first image: the very same platform, light, colours and art style, the same two people in the same clothes. The platform is an island between TWO grey long-distance trains with a red stripe, one on each side; the canopy stands on ONE SINGLE ROW of red granite columns with globe lamps running down the middle of the platform, exactly as in the first image (author 2026-12-04: «колонны идут в один ряд») — no second row of columns, no buildings. Camera low in front of them: the two of them walk side by side along the platform towards the camera and the exit, beside the row of columns: on the LEFT the young man {PAPIK_TRIP} (second image), the black sports bag back on his shoulder, a slightly haunted sheepish grin and one manga sweat drop as if remembering something; on the RIGHT the young woman {NIKA7} (third and fourth images) turned towards him while walking, looking up at him with a bright curious grin, hands in her hoodie pocket. Leave the canopy roof above them empty. Exactly two main people, each with two hands. {HANDS} {NOTEXT}
- world: irl
- time: morning
- shows: перрон; идут к выходу; она спрашивает, он вспоминает метро
- avoid: 0.0 0.0 1.0 0.3
- papik: 0.38 0.55
- nika: 0.62 0.55

### msk_walk_platform
7.8 после объятия: идут по перрону к выходу, она спрашивает «как дорога?» — он «весело.» (автор 2026-12-03: при встрече она должна спросить).
- purpose: первые слова после встречи; «весело» — отсылка к шутке в метро
- gen: edit msk_walk_platform_face0
- refs: docs/characters/owner/papik-trip.png
- prompt: {EDIT_STYLE} Replace ONLY the face and the hair of the young man in the black shirt with those of the second image (author 2026-12-04: «заменить, не перерисовывая, лицо»): his real-life face, younger and thinner, messy dark chestnut-brown hair with an undercut and an unkempt fringe over the right side of his forehead, brown eyes, clean skin under the eyes. Keep his expression, head angle, pose, body, clothes, hands and everything else in the picture exactly the same: the other people, the place, the light, the composition, the panel borders. {NOTEXT}
- world: irl
- time: morning
- shows: перрон; идут к выходу; она спрашивает, он вспоминает метро
- avoid: 0.0 0.0 1.0 0.3
- papik: 0.38 0.55
- nika: 0.62 0.55

### msk_walk_square
7.8 выходят из Ленинградского вокзала на площадь (по фото автора 2026-12-04: от стены Ленинградского вокзала на Казанский вокзал и высотку, уровень улицы): она показывает ему площадь, он задрал голову на шпиль; она: «добро пожаловать. не впечатляйся, тут всегда так орут.».
- purpose: Москва вокруг них, первая реплика в городе
- gen: ref, 1216x684
- world: irl
- time: morning
- refs: art/refs-local/moscow/three-stations-street.webp docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png data/img/05_beforeparty/05_one_shirt/wind_hair_irl_shirt.webp
- prompt: {IRL7} STYLE: a Japanese TV anime frame, exactly the anime style of the fifth image (anime faces and proportions, soft cel shading, clean thin line art), the background a painted Japanese anime background (luminous painted sky with soft fluffy anime clouds, soft light and gentle colour gradients on the buildings, painterly but clean), NOT a western comic, NOT flat vector, NOT a photo. A wide establishing shot at street level of the real place of the first image (the square of three stations in Moscow, seen from the forecourt along the white-and-red wall of the Leningradsky station on the left: the Kazansky station with its tall stepped spire tower in the middle, the tall stepped Stalinist skyscraper hotel with its spire on the right, the paved square with the metro entrance and street lamps), the same camera position and composition as the photo, in a cold bright autumn morning with a pale blue sky, a few yellow trees. {PHOTOBG} Small in the middle ground on the left, by the station wall where they have just come out, seen from behind three-quarter, walking into the square: the young man on the LEFT, nearer the wall, the young woman on the RIGHT, nearer the square. The young woman {NIKA7} (third and fourth images) half turned to him, her right arm spread out towards the square (away from the wall) like a tour guide, a cheeky grin in profile; the young man {PAPIK_TRIP} (second image) with the sports bag, head tilted up at the huge spire tower. Around them anonymous travellers with suitcases, a taxi, pigeons. Leave the sky above the towers empty. All signs and letters on the buildings are removed: plain blank facades, NO letters, NO words, no metro logo anywhere. Exactly two main people, each with two hands. {HANDS} {NOTEXT}
- shows: площадь уровнем улицы; она показывает ему город; он смотрит на шпиль
- avoid: 0.0 0.0 1.0 0.3
- papik: 0.25 0.55
- nika: 0.35 0.6

### msk_square
7.8 обзорный кадр площади трёх вокзалов (по фото): немая панель, людей-героев в кадре нет (автор 2026-12-03: «здесь не должно быть ники и папика»).
- purpose: немая обзорная панель: где мы — Москва, сразу после встречи
- gen: ref, 1216x684
- world: irl
- time: morning
- refs: art/refs-local/moscow/three-stations-square.webp
- prompt: {IRL7} A wide establishing shot of the real square of the first image (Komsomolskaya square, the square of three stations in Moscow: the yellow Leningradsky station with its clock tower on the left, the Yaroslavsky station with its dark pointed roofs on the right, the busy road with traffic in front), seen from a little above, but in a cold bright autumn morning with a pale blue sky instead of the evening. {PHOTOBG} Only anonymous tiny crowds and traffic: no main characters. Leave the sky empty. All signs and letters on the station buildings are removed: plain blank facades, NO letters, NO words anywhere. {HANDS} {NOTEXT}
- shows: площадь трёх вокзалов, немой общий план
- avoid: 0.0 0.0 1.0 0.3

### station_goodbye
7.8 вечер второго дня: перрон, она обнимает его у двери вагона.
- purpose: прощание; возвращение домой показано, а не пересказано
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: metro_before_shirt art/refs-local/moscow/leningradsky-platforms.jpg docs/characters/nika/nika-full.png docs/characters/owner/papik-trip.png
- prompt: {IRL7} {KAWAII7} The real platform of the first image (the Leningradsky station in Moscow: canopies on dark red granite columns, rows of white globe lamps, a long-distance train standing at the platform), but in the evening: the globe lamps are lit, the sky is dark blue, a little steam. {PHOTOBG} At the open door of a train carriage Nika (second image: messy dark ash-brown choppy bob, faded dark-green hoodie, black headphones around her neck, baggy grey jeans) hugs the young man ({PAPIK_TRIP}, third image) tightly, her face pressed into his chest, eyes shut; his arms around her, his chin on the top of her head, eyes closed. A conductor small and far behind. Exactly two people in front, each with two hands. {HANDS} {NOTEXT} The young man looks exactly like the young man of the FIRST image (the same young, slim, too thin face of about 24, the same messy dark chestnut-brown hair with the undercut, the same black shirt), NOT older, NOT broad-shouldered, NOT a mature handsome man.
- shows: перрон вечером; объятие у двери вагона
- avoid: 0.62 0.02 0.36 0.30
- nika: 0.48 0.42
- papik: 0.52 0.28

### train_back_night
7.8 ночной поезд обратно: он у окна, телефон в руке, отражение в стекле.
- purpose: дорога домой, пауза после прощания
- gen: ref, 1216x832
- world: irl
- time: night
- refs: metro_before_shirt docs/characters/owner/papik-trip.png docs/props/iphone/iphone-back.webp
- prompt: {IRL7} {KAWAII7} Inside a Russian long-distance sleeper train carriage at night, dim warm night lights, upper bunks with sleeping passengers blurred in the background. {PAPIK_TRIP} (first image) sits by the dark window at a small fold-down table, his tired face reflected in the glass with streaks of passing station lights outside; he holds a smartphone in his hand, the screen dark ({IPHONE}), and smiles quietly to himself. Only him awake. {HANDS} {NOTEXT} The young man looks exactly like the young man of the FIRST image (the same young, slim, too thin face of about 24, the same messy dark chestnut-brown hair with the undercut, the same black shirt), NOT older, NOT broad-shouldered, NOT a mature handsome man.
- shows: ночной поезд; он у окна; телефон в руке
- avoid: 0.02 0.02 0.40 0.30
- papik: 0.55 0.35

## 7.8б Поездка к Нике: Москва вторым заходом и Куня одна (раскадровка автора 2026-12-04)

Папик всю поездку в чёрной рубашке (`{PAPIK_TRIP}`, тест TripShirt). Москва — каваи-аниме, не западный комикс (`{KAWAII7}`). Каждая панель рисуется от предыдущей (refs).

### msk_usb_plug
7.8б метро Москвы: её рука втыкает его провод в USB на стенке у двери (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: повод для его истории: в Москве розетки прямо в стене
- gen: ref, 1024x920
- world: irl
- time: morning
- refs: metro_before_shirt docs/locations/moscow/metro.webp docs/characters/nika/nika-face.png
- prompt: {IRL7} {KAWAII7} The same Moscow metro carriage, the same light and the same art style as the first image. A close-up by the carriage door: the USB charging panel on the wall by the door (as in the second image, small and plain, no letters), and the young woman's hand (the sleeve of an oversized faded dark-green hoodie) pushing the plug of a thin white cable into one of its USB sockets; the cable runs up out of the frame to her phone. Small sharp manga impact lines around the plug. {HANDS} {NOTEXT}
- shows: её рука, провод, USB-панель на стене вагона
- phone: other

### msk_usb_stare
7.8б метро Москвы: его лицо, тупо смотрит на панель (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: его реакция: у них так нельзя
- gen: ref, 1024x920
- world: irl
- time: morning
- refs: metro_before_shirt docs/characters/owner/papik-trip.png
- prompt: {IRL7} {KAWAII7} The same Moscow metro carriage and the same art style as the first image. A close-up of {PAPIK_TRIP} (second image), head and shoulders, staring sideways and slightly down at something on the carriage wall off the frame on the RIGHT with a blank, deadpan face, eyebrows slightly raised, a small sweat drop by his temple (manga style). Blurred carriage behind him. {NOTEXT}
- shows: он тупо смотрит на розетку

### msk_usb_ask
7.8б метро Москвы: оба у двери, её телефон заряжается от стены (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «у вас тут розетки в стенах?» — «ну да. а у вас?»
- gen: ref, 1216x728
- world: irl
- time: morning
- refs: metro_before_shirt msk_usb_plug docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The same Moscow metro carriage, the same light and art style as the first image. A medium two-shot by the carriage door: the young woman {NIKA7} (fourth and fifth images) leans her shoulder casually on the wall by the door, her phone in her hands charging through a thin white cable from the USB panel on the wall beside her (as in the second image); she glances at him, unbothered. Facing her, the young man {PAPIK_TRIP} (third image) points a finger at the USB panel, eyebrows up, half amazed, half outraged. Other passengers blurred behind. Exactly two people, each with two hands, both fully dressed. No cat. {HANDS} {NOTEXT}
- shows: она заряжается от стены; он показывает на панель
- avoid: 0.0 0.0 1.0 0.25
- phone: other

### msk_story_tell
7.8б метро Москвы: он рассказывает, показывает руками, она скептически слушает (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: его история про розетку за спиной у девушки
- gen: edit msk_usb_ask
- world: irl
- time: morning
- refs: docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The same carriage, the same two people in the same clothes and the same places, a few seconds later: the young man now tells a story, both hands up in front of him miming the size of a small socket, an awkward embarrassed grin; the young woman listens with her arms crossed and one eyebrow raised, sceptical, her phone still charging from the wall. Keep his face exactly as in the second image and hers as in the third. {HANDS} {NOTEXT}
- shows: он рассказывает руками; она скрестила руки, бровь вверх
- avoid: 0.0 0.0 1.0 0.22
- phone: other

### msk_story_close
7.8б метро Москвы: её лицо, глаза медленно расширяются (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: реакция на «можно я вам вставлю?»
- gen: ref, 1088x816
- world: irl
- time: morning
- refs: msk_story_tell docs/characters/nika/nika-face.png
- prompt: {IRL7} {KAWAII7} The same carriage and art style as the first image. A close-up of the young woman of the first image ({NIKA7}, second image for her face): head and shoulders, she is just getting the joke: her grey-green eyes widen, eyebrows slowly rising, lips pressed tight, the beginning of a disbelieving smile in one corner. The carriage blurred behind her. {NOTEXT}
- shows: её глаза расширяются
- avoid: 0.25 0.1 0.5 0.85

### msk_story_freeze
7.8б метро Москвы: немая пауза, она застыла (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: пауза перед взрывом смеха
- gen: edit msk_story_close
- world: irl
- time: morning
- prompt: {EDIT_STYLE} The same close-up a second later: she is frozen, eyes wide and round, mouth a tiny tight line, cheeks puffed as she holds back a laugh, a small manga sweat drop. A plain light screentone background behind her instead of the carriage. {NOTEXT}
- shows: она застыла, держит смех

### msk_story_laugh
7.8б метро Москвы: пик — она складывается пополам от смеха (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: её смех — то, ради чего он рассказал
- gen: ref, 1216x640
- world: irl
- time: morning
- refs: msk_story_tell docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The same carriage, the same two people in the same clothes and art style as the first image. A wide panel: the young woman {NIKA7} doubles over with laughter, one hand clutching the pole, the other over her stomach, eyes squeezed shut, tears of laughter in the corners, mouth wide open; short manga laughter shake lines around her. The young man {PAPIK_TRIP} (second image) stands beside her, his face bright red, scratching the back of his head, but smiling despite himself. Two other passengers turn their heads to look at them. Exactly two people, each with two hands, both fully dressed. No cat. {HANDS} {NOTEXT}
- shows: она хохочет согнувшись; он красный, улыбается; пассажиры оборачиваются
- avoid: 0.0 0.0 1.0 0.25
- phone: other

### uni_steps
7.8б кафедра: общий план у входа в универ, она бежит к двери, он с сумкой (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: её жизнь не останавливается ради гостя
- gen: ref, 1216x640
- world: irl
- time: day
- refs: art/refs-local/moscow/stroganovka-entrance.jpg docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png msk_walk_square
- prompt: {IRL7} {KAWAII7} A wide shot of the real place of the first image: the entrance of an old classical university building with columns over the door, the paved path, the benches along the right side, bare autumn trees, students walking in. {PHOTOBG} Cold bright autumn day, pale sky. In the middle ground the young woman {NIKA7} (third and fourth images) is seen from BEHIND, her back to the camera, walking away from us towards the entrance doors with a cardboard folder under her arm, her face NOT visible, only raising one hand over her shoulder with a finger pointing back at him («stay here»); the young man {PAPIK_TRIP} (second image) stands on the path with his sports bag, looking up at the building. The style of the people exactly as in the fifth image. Exactly two main people, students around them small. {HANDS} {NOTEXT}
- shows: вход в универ; она с папкой, оборачивается; он с сумкой
- avoid: 0.0 0.0 1.0 0.25

### uni_bench
7.8б кафедра: он на лавке с сумкой среди студентов, голуби (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: пятнадцать минут среди людей для затворника
- gen: ref, 1024x896
- world: irl
- time: day
- refs: uni_steps docs/characters/owner/papik-trip.png
- prompt: {IRL7} {KAWAII7} The same university forecourt as the first image, the same day and art style. {PAPIK_TRIP} (second image) sits alone on one of the benches with his sports bag on his knees, hunched a little, eyes following the crowd of chatting students passing by, uneasy among so many people; two pigeons at his feet. {HANDS} {NOTEXT}
- shows: он на лавке с сумкой, студенты, голуби
- avoid: 0.0 0.0 1.0 0.25

### uni_phone
7.8б кафедра: его телефон в руке, открыт чат (экран — движок) (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: от Куни тишина
- gen: ref, 896x952
- world: irl
- time: day
- refs: uni_bench docs/props/iphone/iphone-back.webp docs/characters/owner/papik-trip.png
- prompt: {IRL7} {KAWAII7} his hand (black shirt sleeve rolled to the elbow, a silver wristwatch on the LEFT wrist) holds his phone ({IPHONE}) screen up, the screen large in the frame. {BLANKSCREEN} His bag and the paving blurred below. {HANDS} {NOTEXT}
- shows: его телефон крупно
- screen: 0.377 0.219 0.202 0.439 -12

### uni_out
7.8б кафедра: она слетает со ступенек с папкой, он встаёт (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «приняли. с правками. пиздец.»
- gen: ref, 1216x608
- world: irl
- time: day
- refs: uni_steps docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The same university entrance and the same day as the first image. The young woman {NIKA7} (third and fourth images) comes out of the door with the folder clamped under her arm, dishevelled and fuming, a dark manga gloom cloud over her head but a crooked relieved grin; the young man {PAPIK_TRIP} (second image) gets up from the bench with his bag to meet her. Exactly two people, each with two hands, both fully dressed. No cat. {HANDS} {NOTEXT}
- shows: она выходит с папкой, злая и довольная; он встаёт
- avoid: 0.0 0.0 1.0 0.25

### uni_wait
7.8б кафедра: он ждёт на лавке, студенты идут мимо, время тянется (автор 2026-12-04: страница после монолога Куни, «время потянуть»).
- purpose: пятнадцать минут тянутся; он один среди потока
- gen: ref, 1216x608
- world: irl
- time: day
- refs: uni_steps art/refs-local/moscow/stroganovka-entrance.jpg uni_bench docs/characters/owner/papik-trip.png
- prompt: {IRL7} {KAWAII7} EXACTLY the same university building as the first image and the real photo of the second image (the classical facade with a portico of columns and statues on its roof line, NO dome), the same forecourt and the same day, the same wide view; the young man {PAPIK_TRIP} (fourth image) on the same bench as the third image sits alone and small on the bench with his sports bag on his knees, still, waiting. Crowds of students stream past him in both directions, blurred, with thin black manga speed lines and afterimages: time runs past, he does not move. The shadows of the bare trees lie longer than before. Nobody sits by him. {HANDS} {NOTEXT}
- shows: он один на лавке, мимо идёт размытый поток студентов
- avoid: 0.0 0.0 1.0 0.2

### uni_door
7.8б кафедра: тяжёлая дверь под колоннами распахивается, выходит Ника с папкой (автор 2026-12-04, страница ожидания).
- purpose: она вышла: стимул перед его взглядом
- gen: ref, 896x864
- world: irl
- time: day
- refs: uni_out uni_steps docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} A closer view of the entrance of the first image, the same day: one leaf of the heavy old wooden door under the columns is flung open, thin black manga motion lines around its edge, and the young woman {NIKA7} (third and fourth images) steps out through it with the folder clamped under her arm, dishevelled and fuming, the same small dark manga gloom cloud over her head as in the first image. She is alone in the doorway, she does not see him yet. Exactly one person, two hands, fully dressed. {HANDS} {NOTEXT}
- shows: дверь распахнута, Ника выходит с папкой, тучка над головой
- avoid: 0.0 0.0 1.0 0.2

### uni_look_up
7.8б кафедра: он на лавке поднимает голову на звук двери (автор 2026-12-04, страница ожидания).
- purpose: реакция: дождался
- gen: ref, 896x864
- world: irl
- time: day
- refs: uni_bench docs/characters/owner/papik-trip.png
- prompt: {IRL7} {KAWAII7} A medium close-up of the young man {PAPIK_TRIP} (second image) on the same bench as the first image, the same day: the sports bag on his knees, his head just lifting and turning up to the right, towards the university door outside the frame, his face easing with a small relief. The forecourt paving and a blurred passing student behind him. Exactly one person, two hands, fully dressed. {HANDS} {NOTEXT}
- shows: он поднимает голову к двери, отпустило
- avoid: 0.0 0.0 1.0 0.2

### msk_embankment_walk
7.8б: прогулка по набережной на всю страницу, переход от дня к вечеру (автор 2026-12-04: «сначала день, потом мысли Куни, а потом хуяк уже вечер»).
- purpose: им хорошо вместе, день перетекает в вечер; ведёт на мост
- gen: ref, 832x1248
- world: irl
- time: day
- refs: bridge_irl2_shirt art/refs-local/moscow/kotelnicheskaya-embankment.webp docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} A tall full-page manga splash: the granite embankment of the Moscow river of the second image, the Kotelnicheskaya Stalin high-rise across the water, the low bridge, late afternoon of a cold late-autumn day: low golden sun, long shadows on the pavement, the sky just starting to turn warm peach at the horizon, no lights lit yet, no dusk. The young woman {NIKA7} (fourth and fifth images) walks backwards in front of the young man, laughing with her eyes squeezed shut, gesturing wildly as she tells him something, her hair blown by the wind, headphones around her neck; the young man {PAPIK_TRIP} (third image) walks after her with his black sports bag on his shoulder, laughing too, his hand raised as if to catch her before she bumps into a lamp post. Seen from a little behind and to the side, the river and the high-rise filling the upper half of the tall frame, a few pigeons taking off from the parapet. The same two people and clothes as the first image. Exactly two people, each with two hands, both fully dressed. No cat. {HANDS} {NOTEXT}
- shows: набережная, высотка; она пятится и смеётся, он идёт за ней с сумкой
- papik: 0.62 0.55
- nika: 0.40 0.58

### nika_hall_shoes
7.8б ночь: тесная прихожая её квартиры, оба разуваются (автор 2026-12-04: «прихожая не рядом с кроватью, добавить панель, где они раздеваются»).
- purpose: прихожая отдельно от комнаты: в Москве разуваются у двери
- gen: ref, 1216x728
- world: irl
- time: night
- refs: nika_stair_keys docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} A cramped narrow entrance hallway of an old Moscow rented apartment at night, one ceiling lamp: a coat rack with hooks on the wall, a small mirror, a shoe shelf with a pile of her sneakers and slippers, worn linoleum, the metal front door just closed behind them; further down the hallway a closed wooden door to her room. The young woman {NIKA7} (third and fourth images) balances on one foot, pulling off a sneaker by the heel with the other, hoodie on; the young man {PAPIK_TRIP} (second image) has put his black sports bag on the floor and bends down to untie his shoes, both squeezed together in the narrow space. The same people and clothes as the first image. Exactly two people, each with two hands, both fully dressed. No cat. {HANDS} {NOTEXT}
- shows: прихожая, вешалка, обувная полка; оба разуваются
- avoid: 0.0 0.0 1.0 0.2

### guest_him_shrug
7.8б утро: он на кровати под пледом пожимает плечами — «ничего?» (автор 2026-12-04: развести баблы по панелям).
- purpose: его «ничего?» отдельным кадром
- gen: ref, 1216x728
- world: irl
- time: morning
- refs: guest_wake_wide docs/characters/owner/papik-trip.png
- prompt: {IRL7} {KAWAII7} The same room, the same bed and the same grey morning light as the first image, closer: the young man {PAPIK_TRIP} (second image) sits on that bed, the beige-grey checked plaid over his legs, a mug of tea in his hand, and shrugs with a lazy, content smile, looking up to the RIGHT at someone off the frame. His sports bag lies on the floor: NO bag strap across his chest, nothing over his shoulder. Exactly one person, two hands, nobody else in the frame. No cat. {HANDS} {NOTEXT}
- shows: он пожимает плечами под пледом

### park_arch_talk
7.8б А: под аркой ВДНХ поближе: она потерянно крутится с картой в телефоне, он ухмыляется (автор 2026-12-04: развести баблы по панелям).
- purpose: «ты тут четыре года живёшь» — «в общаге и в универе»
- gen: ref, 1216x728
- world: irl
- time: day
- phone: other
- refs: park_arch docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} Under the same white triumphal arch of the first image, autumn afternoon, a medium shot of the two: the young woman {NIKA7} (third and fourth images) on the LEFT turns around helplessly, holding her own phone (a plain smartphone in a mint-green case) with a map, looking up at the arch, lost; the young man {PAPIK_TRIP} (second image) on the RIGHT, his black sports bag on his shoulder, watches her with an amused smirk, arms crossed. Exactly two people, each with two hands, both fully dressed. No cat. {HANDS} {NOTEXT}
- shows: она потерялась с картой, он ухмыляется
- avoid: 0.0 0.0 1.0 0.15

### msk_flirt_smirk
7.8б Москва, метро: флирт: «…придурок» — смотрит в сторону, рот приоткрыт, улыбка сквозь сжатые зубы (автор 2026-12-04).
- purpose: её «…придурок»
- gen: ref, 1216x832
- world: irl
- time: morning
- refs: msk_story_laugh docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The same Moscow metro carriage, the same people, clothes and art style as the first image. A close-up of the young woman {NIKA7} (second and third images) after the laugh: she looks away to the side, lips slightly parted showing her clenched teeth in a crooked, embarrassed smile she can not hold back, a light blush, the last tear of laughter in the corner of her eye. Exactly one person in focus. {NOTEXT}
- shows: она отвела взгляд, улыбка сквозь зубы

### msk_flirt_tease
7.8б Москва, метро: флирт: он подкалывает «сама-то небось половой гигант?» (автор 2026-12-04).
- purpose: его подкол
- gen: ref, 1216x832
- world: irl
- time: morning
- refs: msk_story_laugh docs/characters/owner/papik-trip.png
- prompt: {IRL7} {KAWAII7} The same Moscow metro carriage, the same people, clothes and art style as the first image. A close-up of the young man {PAPIK_TRIP} (second image) leaning a little towards someone off the frame on the RIGHT, one eyebrow raised, a sly teasing grin, still a little red after his story. Exactly one person in focus. {HANDS} {NOTEXT}
- shows: он ухмыляется, бровь поднята

### msk_flirt_ey
7.8б Москва, метро: флирт: «эй! я щас ревновать начну!» — она злится и выкрикивает (автор 2026-12-04).
- purpose: её выкрик про ревность
- gen: ref, 1216x832
- world: irl
- time: morning
- refs: msk_story_laugh docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The same Moscow metro carriage, the same people, clothes and art style as the first image. A close-up of the young woman {NIKA7} (second and third images) snapping at someone off the frame on the LEFT: eyebrows drawn together, cheeks flushed red, mouth open in a shout, one finger jabbing forward, a small manga anger mark (a red cross-shaped vein) near her temple, short sharp manga emphasis lines around her head. Only HER in the frame: NO young man anywhere, not in the background, not at the edge; only blurred strangers far behind. {HANDS} {NOTEXT}
- shows: она злится, кричит

### msk_flirt_oops
7.8б Москва, метро: флирт: она опешила — сказанула больше, чем хотела (автор 2026-12-04).
- purpose: пауза: она поняла, что сказала
- gen: ref, 1216x832
- world: irl
- time: morning
- refs: msk_story_laugh docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The same Moscow metro carriage, the same people, clothes and art style as the first image. The same young woman {NIKA7} (second and third images) a second later, close-up: frozen, eyes wide and round, mouth still half open, her face turning bright red up to the ears, a manga sweat drop, a plain light screentone background behind her. {NOTEXT}
- shows: она опешила, краснеет

### msk_flirt_gotit
7.8б Москва, метро: флирт: он раскусил её — тёплая хитрая улыбка (автор 2026-12-04).
- purpose: его «осторожнее… из-за тебя?»
- gen: ref, 1216x832
- world: irl
- time: morning
- refs: msk_story_laugh docs/characters/owner/papik-trip.png
- prompt: {IRL7} {KAWAII7} The same Moscow metro carriage, the same people, clothes and art style as the first image. A close-up of the young man {PAPIK_TRIP} (second image) looking at someone off the frame on the RIGHT with a soft, knowing, warm smile, eyes gentle, his head tilted a little. Exactly one person in focus. {NOTEXT}
- shows: он мягко улыбается, раскусил

### msk_flirt_shut
7.8б Москва, метро: флирт: «замолчи! дурак..» — отводит взгляд (автор 2026-12-04).
- purpose: её «замолчи! дурак..»
- gen: ref, 1216x832
- world: irl
- time: morning
- refs: msk_story_laugh docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The same Moscow metro carriage, the same people, clothes and art style as the first image. A close-up of the young woman {NIKA7} (second and third images) turning her face away from someone on the LEFT, eyes sliding to the side, unable to hold his gaze, deeply blushing, lips pressed and pouting, one hand pulling the drawstring of her hoodie, flustered manga lines. {HANDS} {NOTEXT}
- shows: она отворачивается, краснеет

### msk_esc_board
7.8б Москва, метро: эскалатор (немая сцена, автор 2026-12-04): внизу эскалатора: она встаёт первой, он прямо за ней; плоский участок, он выше её на голову.
- purpose: они встают на эскалатор
- gen: ref, 1216x640
- world: irl
- time: morning
- refs: msk_esc_board docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The same strict side view of the bottom of the Moscow metro escalator as the first image (the belt rising towards the upper LEFT). The two people are WALKING onto it in motion: she, in front on the left, is mid-stride, her front foot just landing on the first moving flat step past the metal comb plate, her back foot still on the floor; he walks right behind her, one step after her, his foot lifted mid-stride, his hand reaching for the black handrail. Thin manga motion lines behind them and along the moving belt, her hair and hoodie strings swinging with the step. One behind the other in a single line, NOT side by side; she is a head shorter. The young woman {NIKA7} (third and fourth images; green hoodie, headphones round her neck, grey jeans, white sneakers); the young man {PAPIK_TRIP} (second image; black shirt, sports bag on his shoulder, watch on his left wrist). Exactly two people, each with two hands. {HANDS} {NOTEXT}
- shows: плоский участок, она впереди, он сзади, она ему по подбородок

### msk_esc_rise
7.8б Москва, метро: эскалатор (немая сцена, автор 2026-12-04): её ступенька поднимается, и её голова выравнивается с его.
- purpose: ступенька поднимает её до него
- gen: ref, 1024x920
- world: irl
- time: morning
- refs: msk_esc_turn msk_esc_board docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} A close side view in PROFILE, heads and shoulders only, of the young man {PAPIK_TRIP} (third image: black shirt) and the young woman {NIKA7} (fourth and fifth images: green hoodie, headphones round her neck) on the Moscow metro escalator from the first two images, both facing LEFT, up the escalator. She is in front on the left with her BACK to him; he is right behind her on the right. Her step has just risen, so now the back of her head is EXACTLY at the height of his face: her messy ash hair is right in front of his eyes and nose, a few centimetres away, and he looks at her hair, soft and a little lost. The handrail and bronze lamps glide past in a warm blur behind; thin motion lines rising under the bottom edge. Exactly two people. {NOTEXT}
- shows: её ступенька выше, голова на уровне его глаз

### msk_esc_hair
7.8б Москва, метро: эскалатор (немая сцена, автор 2026-12-04): он смотрит ей в спину, на её волосы.
- purpose: он разглядывает её волосы
- gen: ref, 1216x640
- world: irl
- time: morning
- refs: msk_esc_rise docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} A close view over HIS shoulder (we see only a bit of his dark shoulder and the side of his head blurred in the near foreground, a dark sleeve): right in front, at eye level, the back of the young woman's head from the first image: her messy dark ash shoulder-length hair, a few strands lifted by the draft of the tunnel, the back of her neck, the black headphones resting round her neck, the hood of her green hoodie. Warm escalator lamps slide past in a soft golden blur. Tender, quiet. Only her and the edge of his shoulder. {HANDS} {NOTEXT}
- shows: её волосы и шея крупно, из-за его плеча

### msk_esc_half
7.8б Москва, метро: эскалатор (немая сцена, автор 2026-12-04): она оборачивается вполоборота.
- purpose: она чувствует взгляд и оборачивается
- gen: edit msk_esc_rise
- world: irl
- time: morning
- prompt: {EDIT_STYLE} The same frame, the same two people in the same places and the same heights, the same escalator and lamps. Change only her: she has turned her HEAD half round over her right shoulder towards him (three-quarter view), her eye looking back at him from the corner, a faint blush on her cheek, lips closed; her shoulders still face left. And he: his eyes meet hers, a tiny warm smile. {PAPIK_TRIP} {NOTEXT}
- shows: она глянула через плечо, вполоборота

### msk_esc_turn
7.8б Москва, метро: эскалатор: она оборачивается к нему; из-за ступеньки их лица на одном уровне (автор 2026-12-04).
- purpose: она обернулась
- gen: ref, 1216x640
- world: irl
- time: morning
- refs: msk_esc_board docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The same escalator, closer, from the side: the young woman {NIKA7} (third and fourth images) stands on the step ABOVE him on the SAME belt (one behind the other along the moving steps, NOT side by side) and has turned around to face DOWN the escalator towards him; because he stands one step lower, the young man {PAPIK_TRIP} (second image) has his face exactly level with hers. The warm lamp posts glide past in a soft blur behind them. Both silent, neither speaks. Exactly two people, each with two hands. {HANDS} {NOTEXT}
- shows: она обернулась, лица на одном уровне

### msk_esc_eyes
7.8б Москва, метро: эскалатор: лицом к лицу, просто смотрят друг другу в глаза, тепло (автор 2026-12-04).
- purpose: им хорошо просто смотреть
- gen: ref, 1216x832
- world: irl
- time: morning
- refs: msk_esc_turn docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png
- prompt: {IRL7} {KAWAII7} A close-up in profile of the two faces from the first image, on the escalator that rises towards the LEFT: the young woman {NIKA7} on the LEFT stands one step HIGHER, so her face is level with his, even a little higher; the young man {PAPIK_TRIP} (second image) on the RIGHT, one step lower. Behind them the black handrail runs diagonally UP towards the upper left corner, behind her. They just look into each other's eyes, saying nothing, both with a small shy warm smile and a faint blush; soft warm light from the escalator lamps, a soft golden blur with a few sparkles. Romantic, quiet. Exactly two people. {NOTEXT}
- shows: смотрят друг другу в глаза

### msk_esc_long
7.8б Москва, метро: эскалатор, выбран автором из трёх вариантов (2026-12-04): весь эскалатор сбоку, средний план
- purpose: вариант кадра
- gen: ref, 1216x640
- world: irl
- time: morning
- refs: msk_esc_turn docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} Exactly the same strict side camera angle and the same two people in the same places and poses as the first image (she on the LEFT turned to face him, he on the RIGHT), but the camera pulled back to show them full length on the steps: the escalator steps run in a diagonal staircase from the lower RIGHT up to the upper LEFT, and her feet are on a step clearly HIGHER and further LEFT than his feet, a full step riser between them, so their faces are level although he is taller. Around them the long escalator continues far up to the upper left and far down to the lower right, warm bronze lamps along it. They just look at each other. The young woman {NIKA7} (third and fourth images; green hoodie, headphones round her neck, grey jeans, white sneakers); the young man {PAPIK_TRIP} (second image; black shirt, sports bag on his shoulder, watch on his left wrist). Exactly two people, each with two hands. {HANDS} {NOTEXT}
- shows: весь эскалатор сбоку, средний план

### msk_esc_hands
7.8б Москва, метро: эскалатор (немая сцена, автор 2026-12-04): их руки на поручне рядом, почти касаются.
- purpose: мелочь между ними: руки не решаются
- gen: ref, 832x1216
- world: irl
- time: morning
- refs: msk_esc_turn docs/characters/owner/papik-trip.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} A close-up of the black rubber handrail of the Moscow metro escalator from the first image, gliding up diagonally through the frame towards the upper left; ahead, at the top of the escalator, the end of the tunnel and the light of the station entrance hall are already close. A slim young woman's hand (the cuff of a green hoodie sleeve) rests on the handrail, and a young man's hand (a dark sleeve, a silver watch on the wrist) rests just below it, their little fingers a finger's width apart, not touching. Thin motion lines along the handrail. Only two hands, nothing else. No clouds. Arms should appear from the side of escalator. Wooden finish and lamps between escalators. {NOTEXT}
- shows: две руки на поручне, почти касаются

### msk_esc_top
7.8б Москва, метро: эскалатор, выбран автором из трёх вариантов (2026-12-04): наверху сбоку: эскалатор уходит вниз в шахту, они идут к дверям
- purpose: вариант кадра
- gen: ref, 832x1216
- world: irl
- time: morning
- refs: msk_esc_half docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} A side view of the upper entrance hall of a Moscow metro station. On the RIGHT side of the frame, the escalator emerges from a deep shaft BELOW the floor: we see its balustrade and handrail sloping DOWNWARD to the lower right corner, the steps sinking down below floor level into the pit, the far end lost in the depth below; it does NOT rise above the floor, there is nothing above it but the hall's ceiling. On the LEFT, the wooden-and-glass exit doors with daylight from the street. The two people, already on the floor of the hall, walk LEFT away from the escalator towards the doors: she in front, looking away with a flustered blush, a hand tucking her hair behind her ear; he behind her, a small warm smile. The young woman {NIKA7} (third and fourth images; green hoodie, headphones round her neck, grey jeans, white sneakers); the young man {PAPIK_TRIP} (second image; black shirt, sports bag on his shoulder, watch on his left wrist). Exactly two people in front, each with two hands. {HANDS} {NOTEXT}
- shows: наверху сбоку: эскалатор уходит вниз в шахту, они идут к дверям

### msk_embankment_page_a
7.8б: вариант A страницы-прогулки по набережной (автор 2026-12-04: «они любят друг друга, но ещё об этом не знают», 2–3 панели, не обязательно с чёрными рамками). На выбор автора, в игре пока не используется.
- purpose: вариант страницы прогулки
- gen: ref, 832x1248
- world: irl
- time: day
- refs: msk_embankment_walk docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} A full manga PAGE (a whole page layout, not one picture) about the same two people walking along the same Moscow river embankment as the first image, late afternoon golden light, the Stalin high-rise across the water. The mood of the page: they love each other but do not know it yet. Three borderless panels flowing into each other without black frames, soft vignette edges. Moments: laughing side by side; a gust of wind blowing her hair, he looks at her a second too long while she looks at the river; their shoulders almost touching, both looking away and smiling. No speech balloons, no text, no letters. The same faces, clothes and art style as the first image; he has his black sports bag. {HANDS} {NOTEXT}
- shows: страница-прогулка, a

### msk_embankment_page_b
7.8б: вариант B страницы-прогулки по набережной (автор 2026-12-04: «они любят друг друга, но ещё об этом не знают», 2–3 панели, не обязательно с чёрными рамками). На выбор автора, в игре пока не используется.
- purpose: вариант страницы прогулки
- gen: ref, 832x1248
- world: irl
- time: day
- refs: msk_embankment_walk docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} A full manga PAGE (a whole page layout, not one picture) about the same two people walking along the same Moscow river embankment as the first image, late afternoon golden light, the Stalin high-rise across the water. The mood of the page: they love each other but do not know it yet. Two panels: a big top one and a smaller bottom close-up, separated by a thin white gutter, the bottom panel slightly overlapping the top one. Moments: laughing side by side; a gust of wind blowing her hair, he looks at her a second too long while she looks at the river; their shoulders almost touching, both looking away and smiling. No speech balloons, no text, no letters. The same faces, clothes and art style as the first image; he has his black sports bag. {HANDS} {NOTEXT}
- shows: страница-прогулка, b

### msk_embankment_page_c
7.8б: вариант C страницы-прогулки по набережной (автор 2026-12-04: «они любят друг друга, но ещё об этом не знают», 2–3 панели, не обязательно с чёрными рамками). Выбран автором («С заебись»), стоит в игре; A и B остались вариантами.
- purpose: вариант страницы прогулки
- gen: ref, 832x1248
- world: irl
- time: day
- refs: msk_embankment_walk docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} A full manga PAGE (a whole page layout, not one picture) about the same two people walking along the same Moscow river embankment as the first image, late afternoon golden light, the Stalin high-rise across the water. The mood of the page: they love each other but do not know it yet. Three panels at different angles, irregular shapes, one of them borderless bleeding to the page edge. Moments: laughing side by side; a gust of wind blowing her hair, he looks at her a second too long while she looks at the river; their shoulders almost touching, both looking away and smiling. No speech balloons, no text, no letters. The same faces, clothes and art style as the first image; he has his black sports bag. {HANDS} {NOTEXT}
- shows: страница-прогулка, c

### nika_stair_keys
7.8б ночь: тёмный подъезд, она роется в ключах (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: они пришли к ней
- gen: ref, 1216x576
- world: irl
- time: night
- refs: nika_room_guest_night docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} A dim stairwell landing of an old Moscow panel apartment block at night: green-painted walls, one weak bulb, a metal apartment door. The young woman {NIKA7} (third and fourth images) digs through a big bunch of keys at the door, frowning; behind her on the stairs the young man {PAPIK_TRIP} (second image) with his sports bag, tired, looking at her with a small smile. The same art style as the first image. Exactly two people, each with two hands, both fully dressed. No cat. {HANDS} {NOTEXT}
- shows: подъезд, ключи, он с сумкой позади
- avoid: 0.0 0.0 1.0 0.25

### nika_room_enter_e1
7.8б ночь: её комната общим планом, она запихивает шмотки под кровать, он в дверях (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: у неё срач; посев: диванчик целый
- gen: ref, 1216x728
- world: irl
- time: night
- refs: nika_room_guest_night docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The same small rented room as the first image (the narrow bed along the wall under the dark window, the small desk with the lamp and laptop beside it, a hoodie on the chair), seen wide from the doorway, at night, the desk lamp on. In the corner by the door stands a small old two-seat SOFA with a grey fabric cover and one cushion, perfectly intact and tidy (a sofa, NOT a chair, NOT a folding frame). Clothes lie scattered on the floor; the young woman {NIKA7} (third and fourth images) frantically kicks a pile of clothes under the bed with one foot, flushed with embarrassment, thin manga motion lines along her kicking leg and the flying socks. The young man {PAPIK_TRIP} (second image) stands in the doorway with his sports bag, eyebrows raised, amused. Exactly two people, each with two hands, both fully dressed. No cat. {HANDS} {NOTEXT}
- shows: комната; она запихивает шмотки под кровать; он в дверях; диванчик целый
- avoid: 0.0 0.0 1.0 0.22

### nika_room_enter_e2
Быстрая правка (2026-12-05): replace shoes with black socks on both characters
- purpose: у неё срач; посев: диванчик целый
- world: irl
- time: night
- shows: комната; она запихивает шмотки под кровать; он в дверях; диванчик целый
- avoid: 0.0 0.0 1.0 0.22
- gen: edit nika_room_enter_e1
- prompt: {QUICK_EDIT} replace shoes with black socks on both characters

### nika_room_enter
Быстрая правка (2026-12-05): add curtains to the window
- purpose: у неё срач; посев: диванчик целый
- world: irl
- time: night
- shows: комната; она запихивает шмотки под кровать; он в дверях; диванчик целый
- avoid: 0.0 0.0 1.0 0.22
- gen: edit nika_room_enter_e2
- prompt: {QUICK_EDIT} add curtains to the window

### nika_room_chair_e1
7.8б ночь: его сумка у диванчика (посев) (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: посев: «он сломан» потом окажется враньём
- gen: ref, 1024x920
- world: irl
- time: night
- refs: nika_room_enter docs/characters/owner/papik-trip.png
- prompt: {IRL7} {KAWAII7} A closer view of the right part of the first image, the same room, the same night lamp light: the small grey two-seat sofa in the corner, perfectly intact and tidy, with one cushion, and the young man {PAPIK_TRIP} standing next to it, seen only from the chest down (his jeans, his hand with the watch), his black sports bag now set down on the floor right in front of the sofa. ONLY what is in the first image: the same wall, the same door frame; no plants, no pots, no lamps or furniture that are not in the first image. {HANDS} {NOTEXT}
- shows: сумка у целого диванчика

### nika_room_chair
Быстрая правка (2026-12-05): replace shoes with black socks
- purpose: посев: «он сломан» потом окажется враньём
- world: irl
- time: night
- shows: сумка у целого диванчика
- gen: edit nika_room_chair_e1
- prompt: {QUICK_EDIT} replace shoes with black socks

### nika_room_flop_e1
7.8б ночь: она плюхается на кровать и хлопает по ноутбуку (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «ужин — доширак. кино выбираю я.»
- gen: ref, 1024x920
- world: irl
- time: night
- refs: nika_room_enter docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The same room, night, desk lamp. The young woman {NIKA7} (second and third images) has just flopped backwards onto the narrow bed, legs dangling over the edge, patting the closed laptop beside her with one hand, a lazy satisfied grin. {HANDS} {NOTEXT}
- shows: она на кровати, хлопает по ноуту
- avoid: 0.0 0.0 1.0 0.3

### nika_room_flop
Быстрая правка (2026-12-05): replace shoes with black socks
- purpose: «ужин — доширак. кино выбираю я.»
- world: irl
- time: night
- shows: она на кровати, хлопает по ноуту
- avoid: 0.0 0.0 1.0 0.3
- gen: edit nika_room_flop_e1
- prompt: {QUICK_EDIT} replace shoes with black socks

### nika_room_noodles_e1
7.8б ночь: оба на кровати с дошираком, ноут открыт между ними (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: выбор фильма
- gen: ref, 1216x728
- world: irl
- time: night
- refs: nika_room_enter docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The same room at night, lamp and the blue glow of the laptop. The young man {PAPIK_TRIP} (second image, without the bag now) and the young woman {NIKA7} (third and fourth images) sit cross-legged on the narrow bed facing each other, each holding a cup of instant noodles with a plastic fork, steam rising; the open laptop lies on the bed between them (its screen a soft blank glow). He suggests something with his fork raised; she makes a disgusted face. Exactly two people, each with two hands, both fully dressed. No cat. Socks. Center - wall; to the left - window's corner. Objects in the room should stay in place as on the reference. {HANDS} {NOTEXT}
- shows: оба на кровати с дошираком; ноут между ними
- avoid: 0.0 0.0 1.0 0.22

### nika_room_noodles
Быстрая правка (2026-12-05): replace shoes with black socks; improve anime quality of eyes. the girl to the left has dark green, gray eyes. the boy to the right has dark brown eyes.
- purpose: выбор фильма
- world: irl
- time: night
- shows: оба на кровати с дошираком; ноут между ними
- avoid: 0.0 0.0 1.0 0.22
- gen: edit nika_room_noodles_e1
- prompt: {QUICK_EDIT} replace shoes with black socks; improve anime quality of eyes. the girl to the left has dark green, gray eyes. the boy to the right has dark brown eyes.

### nika_room_noodles_nobody
7.8б ночь: то же, его телефон на столе экраном вниз (после «никто») (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: немой след «никто»
- gen: edit nika_room_noodles
- world: irl
- time: night
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Add one thing: on the small desk on the LEFT, right under the lamp in its warm circle of light, lies his phone ({IPHONE}) FACE DOWN, its back with the square three-lens camera bump facing up, clearly visible and not too small. Everything else stays exactly the same. {NOTEXT}
- shows: телефон экраном вниз на столе
- avoid: 0.0 0.0 1.0 0.22

### nika_noodles_him_close
Основа для nika_noodles_him: его кусок кадра nika_room_noodles, вырезанный кодом (`closeup`), так что поза, вилка,
стакан, ноутбук и стена стоят там же, где на прошлой панели. `gen: ref` с «the same image but close-up» рисовал
обратный план из-за её плеча (автор 2026-12-05).
- gen: closeup nika_room_noodles 0.50 0.06 0.40 0.60
- world: irl
- time: night
- refs: docs/characters/owner/papik-trip.png
- prompt: the young man in the black shirt sitting cross-legged on the bed, the fork raised in his right hand, the noodle cup in his left, the laptop glowing at the left edge.

### nika_noodles_him
7.8б ночь: он крупно, оскорблён (автор 2026-12-04, раскадровка «Поездка к Нике»). Крупный план куска прошлой панели
(nika_noodles_him_close), поверх только лицо.
- purpose: «это классика.»
- gen: edit nika_noodles_him_close
- world: irl
- time: night
- prompt: {QUICK_EDIT} his face is offended, as if she insulted his favourite film: brows drawn together, eyes narrowed at her (to the left, off the picture), mouth slightly open in protest; the fork in his hand points at her.
- shows: он оскорблён
- avoid: 0.0 0.0 1.0 0.25

### nika_noodles_her_e1
7.8б ночь: она крупно, тише, смотрит в экран (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «…странно. без дискорда.»
- gen: ref, 1024x920
- world: irl
- time: night
- refs: nika_room_noodles docs/characters/nika/nika-face.png
- prompt: {IRL7} {KAWAII7} The same room at night as the first image. A close-up of the young woman {NIKA7} (second image) in the blue glow of the laptop screen, the noodle cup forgotten in her hands, looking at the screen rather than at him, a small shy almost-smile, slight blush. {HANDS} {NOTEXT}
- shows: она тихо смотрит в экран
- avoid: 0.0 0.0 1.0 0.25

### nika_noodles_her
Быстрая правка (2026-12-05): remove window, lamp, table, knee (on the right side), radiator. the background should be plain wall.
- purpose: «…странно. без дискорда.»
- world: irl
- time: night
- shows: она тихо смотрит в экран
- avoid: 0.0 0.0 1.0 0.25
- gen: edit nika_noodles_her_e1
- prompt: {QUICK_EDIT} remove window, lamp, table, knee (on the right side), radiator. the background should be plain wall.

### nika_noodles_poke
7.8б ночь: она тычет его локтем, он улыбается (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «лага не хватает.»
- gen: edit nika_room_noodles
- world: irl
- time: night
- refs: docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The same two people a moment later, now sitting side by side against the wall: ONLY she nudges him in the ribs with her elbow, grinning, a small manga impact star at the elbow (a drawn star burst only, NO letters, NO words, NO sound effect text); he laughs, leaning away. He DOESN'T nudge her. Keep their faces as in the second and third images, the room and the light. {HANDS} {NOTEXT}
- shows: она тычет локтем, он смеётся
- avoid: 0.0 0.0 1.0 0.22

### film_glow
7.8б ночь: тёмная комната, два лица в свете ноутбука (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: начало фильма
- gen: edit nika_room_guest_night
- world: irl
- time: night
- prompt: {EDIT_STYLE} The same room, the same two people sitting side by side on the bed against the wall, but EARLIER: both are awake, sitting upright, watching the film on the laptop; their faces lit cold blue by the screen; the lamp off, the rest of the room dark. She is not on his shoulder yet. {NOTEXT}
- shows: оба смотрят фильм, лица в свете экрана

### film_nod1
7.8б ночь: её веки тяжелеют (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: засыпает
- gen: closeup film_glow 0.45 0.15 0.3 0.6
- world: irl
- time: night
- prompt: The same young woman, close: in the blue screen light her eyelids are heavy, half closed, she is fighting sleep.
- shows: её веки тяжелеют

### film_nod2
7.8б ночь: голова клонится (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: засыпает
- gen: edit film_nod1
- world: irl
- time: night
- prompt: {EDIT_STYLE} The same close-up, seconds later: her eyes closed, her head tilting sideways towards the left edge of the frame, about to fall. {NOTEXT}
- shows: голова клонится

### film_nod3
7.8б ночь: голова у него на плече (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: уснула
- refs: docs/characters/owner/papik-trip.png
- gen: closeup nika_room_guest_night 0.5 0.1 0.35 0.65
- world: irl
- time: night
- prompt: The same young woman asleep, her head resting on the young man's shoulder (his black shirt), lips slightly parted, the blue screen light on her face.
- shows: её голова у него на плече

### film_freeze_e1
7.8б ночь: крупно его глаза, застыл (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: он боится пошевелиться
- gen: closeup nika_room_guest_night 0.62 0.05 0.3 0.25
- world: irl
- time: night
- prompt: The young man's eyes, close: wide open, frozen, not daring to move, the blue screen light on his face.
- shows: его широко открытые глаза

### film_freeze
Быстрая правка (2026-12-05): change his eye color to dark brown.
- purpose: он боится пошевелиться
- world: irl
- time: night
- shows: его широко открытые глаза
- gen: edit film_freeze_e1
- prompt: {QUICK_EDIT} change his eye color to dark brown.

### night_chair_look
7.8б ночь: диванчик в углу целёхонькое (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: развязка: «он сломан» — враньё
- gen: closeup nika_room_enter 0.66 0.42 0.34 0.5
- world: irl
- time: night
- prompt: The small grey two-seat sofa in the corner, perfectly intact, his black sports bag on the floor in front of it, deep NIGHT: the lamp is off, only the faint cold blue glow of a laptop screen falls on the sofa from the left; nobody in the frame.
- shows: диванчик целый

### guest_wake_wide
7.8б утро: серый рассвет, он спит сидя, укрыт пледом, её нет (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: утро; она укрыла его и ушла
- gen: edit nika_room_guest_night
- world: irl
- time: morning
- refs: docs/characters/owner/papik-trip.png nika_room_guest_morning
- prompt: {EDIT_STYLE} The same room, the same camera, but grey early MORNING: pale cold daylight from the window, the lamp off, the laptop closed. Only the young man is on the bed: LYING asleep along the bed, stretched out on his back the way he dropped onto it in his clothes (black shirt, jeans, socks), his head on the pillow by the wall, mouth slightly open, one arm along his side; a plaid blanket laid over his torso only, the way someone covered him (author 2026-12-04: nobody sleeps sitting up): exactly the same muted beige-grey checked plaid as in the third image (NOT red, NOT tartan). The young woman is gone. Keep him and his black shirt as in the second image. {NOTEXT}
- shows: он спит сидя под пледом, её нет; диванчик нетронуто

### guest_wake_eye
7.8б утро: его глаз открывается (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: он просыпается от голоса
- gen: closeup guest_wake_wide 0.36 0.3 0.24 0.26
- world: irl
- time: morning
- prompt: The young man's face close, lying asleep with his head on the pillow: one eye just opening, sleepy, grey morning light.
- shows: глаз открывается

### guest_door_e1
7.8б утро: закрытая дверь комнаты, полоска света (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: за дверью она говорит с мамой
- gen: ref, 1024x920
- world: irl
- time: morning
- frozen: нарисовано gemini-3-pro-image поверх рендера `cam_bed_door` из art/blockout/nika_room.blend (рендер первым, nika_room_guest_morning вторым, промпт «перерисуй рендер, камеру не трогать» + легенда), обрезано до 1024x920; выбран автором 2026-12-05 — не перегенерировать по промпту ниже, он даст другой ракурс
- refs: nika_room_guest_morning
- prompt: {IRL7} {KAWAII7} The door of the same small room as the first image, now CLOSED, seen from the bed: a plain grey-blue wall from floor to ceiling around it (no window, no sky, no clouds anywhere), a strip of warm light from the kitchen under the door, cold grey morning light on the wall. Nobody in the frame. {NOTEXT}
- shows: закрытая дверь, свет под ней

### guest_door_e2
Быстрая правка (2026-12-05): replace griddish texture with crumpled gray bed blanket. the lining is too strict - add more anime coziness vibe. do not change layout of the objects and textures of the objects.
- purpose: за дверью она говорит с мамой
- world: irl
- time: morning
- shows: закрытая дверь, свет под ней
- gen: edit guest_door_e1
- prompt: {QUICK_EDIT} replace griddish texture with crumpled gray bed blanket. the lining is too strict - add more anime coziness vibe. do not change layout of the objects and textures of the objects.

### guest_door
Быстрая правка (2026-12-05): remove sun and make the room a bit darker
- purpose: за дверью она говорит с мамой
- world: irl
- time: morning
- shows: закрытая дверь, свет под ней
- gen: edit guest_door_e2
- prompt: {QUICK_EDIT} remove sun and make the room a bit darker

### guest_sit_up
7.8б утро: он садится, плед сползает, трёт лицо, слушает (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: слышит её разговор
- gen: edit guest_wake_wide
- world: irl
- time: morning
- prompt: {EDIT_STYLE} The same room and morning light: the young man has just sat up from lying on the bed (the pillow dented behind him), the plaid sliding off his chest onto his lap, rubbing his face with one hand, turning his head towards the closed door, listening. {HANDS} {NOTEXT}
- shows: он садится, трёт лицо, слушает дверь

### guest_shirt_squint
7.8б утро: она щурится на его мятую рубашку (автор 2026-12-04, раскадровка «Поездка к Нике»).
- gen: edit nika_room_guest_morning
- prompt: {EDIT_STYLE} The same room, the same camera, the same bed, window, desk, laptop and door, the same light. He still SITS on the edge of the bed exactly where he is, the plaid on his knees, now holding the mug of tea she brought in his hand. She has come from the doorway to the bed and stands right in front of him, a little to the right, her own mug in one hand, bending to poke her index finger straight at the creases of his rumpled dark shirt on his chest, squinting at the shirt with one eye narrowed and a smirk. Exactly two people, each with two hands. {PAPIK_TRIP} {HANDS} {NOTEXT}
- purpose: «ты в ней спал.»
- world: irl
- time: morning
- shows: она щурится
- avoid: 0.0 0.0 1.0 0.25

### guest_shirt_him
7.8б утро: он смотрит на свою мятую рубашку (автор 2026-12-04, раскадровка «Поездка к Нике»).
- gen: edit guest_shirt_squint
- prompt: {EDIT_STYLE} The same frame, the same room, the same two people in the same places. Change only them: she has pulled her finger back and holds her mug with both hands, smirking; he looks down at his own badly rumpled dark shirt, deadpan, with a tiny shrug, the mug in his hand, messy bed hair. Exactly two people, each with two hands. {PAPIK_TRIP} {HANDS} {NOTEXT}
- purpose: «она у меня одна.»
- world: irl
- time: morning
- shows: он смотрит на мятую рубашку
- avoid: 0.0 0.0 1.0 0.25

### guest_tea_two
7.8б утро: оба с кружками, она ухмыляется (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «зато первое впечатление.»
- gen: edit nika_room_guest_morning
- world: irl
- time: morning
- refs: docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The same room and morning light, a minute later: the young woman now sits on the bed beside the young man, both holding their mugs; she smirks at him sideways, he hides a smile in his mug. Keep their faces as in the second and third images. {HANDS} {NOTEXT}
- shows: оба с кружками на кровати; она ухмыляется
- avoid: 0.0 0.0 1.0 0.22

### guest_window
7.8б утро: она на стуле у окна, ноги под себя, кружка (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «мама хочет, чтоб я вернулась домой.»
- gen: ref, 1216x640
- world: irl
- time: morning
- refs: nika_room_guest_morning docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The same small room as the first image, morning. The young woman {NIKA7} (second and third images) sits sideways on the desk chair by the window with her knees pulled up, the mug in both hands, looking out of the grey window at the rooftops, a tired, thoughtful, slightly sad face. {HANDS} {NOTEXT}
- shows: она у окна с кружкой, грустная
- avoid: 0.0 0.0 1.0 0.25

### guest_turn
7.8б утро: она поворачивается к нему, светлеет (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «так. что делаем?»
- gen: edit guest_window
- world: irl
- time: morning
- prompt: {EDIT_STYLE} The same moment a second later: she has turned her head from the window to face the viewer (him), her face brightening into a mischievous grin. {NOTEXT}
- shows: она повернулась, улыбается

### guest_laptop_grab
7.8б утро: она тащит ноут на кровать, плед на двоих (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «ничего? — идеально.»
- gen: ref, 1216x640
- world: irl
- time: morning
- refs: guest_him_shrug guest_wake_wide docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The same room, the same camera angle, the same bed and the same young man as the first image: he sits on the bed exactly as there, the checked plaid on his knees; morning light. The young woman {NIKA7} (fourth and fifth images) climbs onto the bed next to him: her LEFT arm hugs her closed laptop to her chest, her RIGHT hand pulls the beige-grey checked plaid over both of them. He makes room for her, surprised and pleased, one hand on the mattress. She has exactly TWO arms and two hands (the left one on the laptop, the right one on the plaid), he has exactly two; no other hands anywhere. His sports bag on the floor. Both fully dressed. No cat. {NOTEXT}
- shows: она с ноутом лезет на кровать, плед на двоих
- avoid: 0.0 0.0 1.0 0.22

### laptop_bed
7.8б Б: оба на кровати под одним пледом, ноут у неё на коленях (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «смотри молча.»
- gen: edit guest_laptop_grab
- world: irl
- time: day
- prompt: {EDIT_STYLE} The same two people a moment later: they sit side by side against the wall under the one checked plaid, the open laptop on her knees, its screen a soft blank glow turned away from us; she glances at him sternly, one finger raised («quietly»). {HANDS} {NOTEXT}
- shows: оба под пледом, ноут у неё на коленях
- avoid: 0.0 0.0 1.0 0.22

### render_logo
7.8б Б: на экране — логотип шаурмы (без букв) (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: её халтура за 800 рублей
- gen: text, 1024x896
- world: irl
- time: none
- prompt: A cheap freelance logo design: a cute cartoon mascot of a smiling shawarma roll with little arms and a chef hat, bold outlines, red and yellow, centred on a plain white square artboard on a flat grey background. Only the artboard and the grey around it: NO program interface, no menus, no toolbars, no rulers. Flat vector graphic. No text, no letters, no numbers anywhere.
- shows: логотип-шаурма

### render_kitchen
7.8б Б: на экране — глянцевая кухня (3D-рендер) (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: её работа для клиента
- gen: text, 1024x896
- world: irl
- time: none
- prompt: A glossy photorealistic 3D architectural visualization render of a modern kitchen interior: white glossy cabinets, a marble island, pendant lamps, morning light from a big window, a bowl of lemons. Clean, polished, a bit soulless, like a furniture catalogue. No text, no logos.
- shows: 3D-кухня

### laptop_face
7.8б Б: его лицо в свете экрана, впечатлён (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «охуенно же.»
- gen: ref, 1216x728
- world: irl
- time: day
- refs: laptop_bed docs/characters/owner/papik-trip.png
- prompt: {IRL7} {KAWAII7} The same room and art style as the first image. A close-up of {PAPIK_TRIP} (second image) lit by the laptop screen from below, genuinely impressed: eyebrows raised, lips parted, leaning towards the screen. {NOTEXT}
- shows: он впечатлён
- avoid: 0.0 0.0 1.0 0.25

### render_diploma
7.8б Б: рендер-диплом — домик у воды ночью, тёплые окна, крыльцо (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: её диплом: «дом, где я бы жила»
- gen: text, 1216x832
- world: irl
- time: none
- prompt: A warm, slightly stylized 3D architectural visualization render: a small wooden house with a porch at the edge of a calm lake at night, warm yellow light in its windows reflecting in the water, pine trees, a starry sky. On the porch stand two simple wooden chairs side by side, a mug on each armrest. Cozy and lonely and hopeful. No people, no text.
- shows: домик у воды, два стула на крыльце

### render_chairs
7.8б Б: зум в крыльцо — два стула, две кружки (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «стульев два.»
- gen: closeup render_diploma 0.35 0.45 0.3 0.3
- world: irl
- time: none
- prompt: The outside of the same lake house at night, close: on the wooden DECK by the water, outdoors under the starry sky, two wooden chairs stand side by side, a mug on each armrest, the warm window light falling on them and the dark lake beyond the deck.
- shows: два стула, две кружки

### laptop_blush
7.8б Б: она краснеет (манпу) (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «это композиция.»
- gen: ref, 1024x920
- world: irl
- time: day
- refs: laptop_bed docs/characters/nika/nika-face.png
- prompt: {IRL7} {KAWAII7} The same room as the first image. A close-up of the young woman {NIKA7} (second image) turning away from him, bright red to the ears, flustered, manga blush lines on her cheeks and a small embarrassed sweat drop, lips pressed together. {NOTEXT}
- shows: она красная до ушей
- avoid: 0.0 0.0 1.0 0.25

### laptop_slam
7.8б Б: ноут захлопнут, она уже встаёт (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «всё. гулять.»
- gen: edit laptop_bed
- world: irl
- time: day
- prompt: {EDIT_STYLE} The same two people a second later: she snaps the laptop shut with both hands (a small manga impact burst at the lid) and is already getting up off the bed, throwing the plaid off; he looks at her, startled. {HANDS} {NOTEXT}
- shows: ноут захлопнут, она встаёт
- avoid: 0.0 0.0 1.0 0.22

### park_arch
7.8б А: арка ВДНХ, две маленькие фигуры, она в телефоне (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «мы где.» — она тут четыре года и ничего не видела
- gen: ref, 1216x728
- world: irl
- time: day
- refs: art/refs-local/moscow/vdnh-arch.jpg docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png msk_walk_square
- prompt: {IRL7} {KAWAII7} A wide shot of the real place of the first image: the monumental triumphal arch gate of the exhibition park with the sculpture on top, the wide paved square before it, ornate street lamps. {PHOTOBG} Cold bright autumn afternoon, a few yellow trees. Small in the foreground, seen three-quarter from behind: the young woman {NIKA7} (third and fourth images) stares at her phone map, turning it sideways, lost; the young man {PAPIK_TRIP} (second image, WITHOUT the bag) looks around. The people in the style of the fifth image. {HANDS} {NOTEXT}
- shows: арка; она в карте, потерялась; он оглядывается
- avoid: 0.0 0.0 1.0 0.25
- phone: other

### park_landmark_pose
7.8б А: она позирует у «Рабочего и колхозницы», он фотографирует (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: им весело вместе
- gen: ref, 704x1216
- world: irl
- time: day
- refs: art/refs-local/moscow/vdnh-worker-kolkhoz.jpg docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} A tall shot of the real place of the first image: the huge steel monument of a worker and a collective-farm woman raising a hammer and sickle on its tall pedestal. {PHOTOBG} Autumn afternoon sky. In front of it the young woman {NIKA7} (third and fourth images) strikes the same heroic pose as the statue, one fist raised, chin up, grinning; in the foreground, from behind, the young man {PAPIK_TRIP} (second image) holds up his phone ({IPHONE}) to take her photo: its screen is the CAMERA app viewfinder showing her small heroic figure and the statue live (a white round shutter button at the bottom of the screen), NOT a home screen, NOT a wallpaper, NOT app icons. {HANDS} {NOTEXT}
- shows: она повторяет позу статуи; он снимает
- avoid: 0.0 0.0 1.0 0.2

### phone_bad_photo
7.8б А: экран его телефона — плохое фото: она полувне кадра, статуя обрезана (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «ты как вообще живёшь.»
- gen: ref, 1024x920
- world: irl
- time: day
- prompt: {IRL7} {KAWAII7} A close-up of a man's hand holding his phone ({IPHONE}) up, the phone filling most of the frame, the park of the first image blurred behind. On the phone screen: the PHOTO he has just taken in the first image, the same scene as the camera viewfinder there: the young woman in the dark-green hoodie striking the heroic pose with one fist raised in front of the WHOLE steel monument of the worker and the collective-farm woman (the statue complete, heads, hammer and sickle all inside the photo, as in the second image), only the photo is badly taken: tilted, the horizon crooked, a bit blurred by a shaking hand, her eyes half closed mid-blink. No interface icons. {HANDS} {NOTEXT}
- shows: плохое фото на экране
- refs: park_landmark_pose art/refs-local/moscow/vdnh-worker-kolkhoz.jpg

### park_him_pose
7.8б А: теперь она снимает его — стоит как солдат, она давится смехом (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: им хорошо вместе
- gen: ref, 704x1216
- phone: other
- world: irl
- time: day
- refs: park_landmark_pose docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The same place and the same art style as the first image, roles swapped. In the middle ground the young man {PAPIK_TRIP} (second image) stands ALONE in front of the monument, stiff as a soldier, arms straight at his sides, a strained awkward smile, a manga sweat drop. In the foreground, seen from behind over her shoulder, the young woman {NIKA7} (third and fourth images) holds up her phone to photograph him, her shoulders shaking with laughter. Exactly TWO people in the frame: one young man, one young woman. {HANDS} {NOTEXT}
- shows: он позирует как солдат; она давится смехом

### park_icecream
7.8б А: мороженое в холод, пар изо рта, оба трясутся и смеются (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: им хорошо вместе
- gen: ref, 1216x608
- world: irl
- time: day
- refs: art/refs-local/moscow/vdnh-trees-alley.jpg docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The real alley of the first image (square-trimmed trees, white lamp posts, the spire in the distance) in cold late autumn, the trimmed trees turning yellow-brown. {PHOTOBG} The young woman {NIKA7} and the young man {PAPIK_TRIP} (second, third, fourth images) walk side by side each with an ice cream cone, shivering, shoulders up, breath steaming, laughing at each other. Exactly two people, each with two hands, both fully dressed. No cat. {HANDS} {NOTEXT}
- shows: мороженое в холод, оба смеются
- avoid: 0.0 0.0 1.0 0.2

### park_fountain_dry
7.8б А: фонтан «Дружба народов» выключен, оба смотрят (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «ну конечно.»
- gen: ref, 896x944
- world: irl
- time: day
- refs: art/refs-local/moscow/vdnh-fountain-druzhba.jpg docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The real fountain of the first image (the golden statues of girls in a ring around a golden sheaf, the pavilion with a spire behind) but switched OFF for the winter: no water at all, the basin dry and empty with a few fallen leaves, the golden statues dull under a grey sky. Remove the woman in red from the photo: nobody sits on the rim. {PHOTOBG} In the foreground from behind the young woman {NIKA7} and the young man {PAPIK_TRIP} stand side by side staring at the dry fountain, both with their hands in their pockets, deflated. {HANDS} {NOTEXT}
- shows: фонтан выключен, сухой; они смотрят
- avoid: 0.0 0.0 1.0 0.2

### park_pigeons
7.8б А: голубь ворует её мороженое, он ржёт открыто (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: он живой
- gen: ref, 896x944
- world: irl
- time: day
- refs: park_icecream docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The same alley and autumn light as the first image. A fat pigeon flaps off with a big bite of the young woman's ice cream cone, feathers flying, speed lines; she shrieks, arms up; beside her the young man {PAPIK_TRIP} laughs openly for the first time, head thrown back, eyes squeezed shut. {HANDS} {NOTEXT}
- shows: голубь с мороженым; он смеётся открыто

### park_alley_wide
7.8б А: широко — аллея, листья, золотой час, две фигуры рядом (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: им хорошо вместе — без слов
- gen: ref, 1216x608
- world: irl
- time: day
- refs: art/refs-local/moscow/vdnh-alley-druzhba.webp docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png
- prompt: {IRL7} {KAWAII7} A wide shot of the real alley of the first image (the tall white decorative light columns in a row, the benches, the bare and golden trees) in the low golden light of a late autumn afternoon, long shadows, leaves on the paving. {PHOTOBG} Two small figures walk side by side away from us down the alley: the young man in a black shirt and the young woman in a dark-green hoodie, close together. {NOTEXT}
- shows: аллея в золотом свете, двое вдали

### park_phone_dead
7.8б А: её телефон с картой гаснет (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: карта сдохла
- gen: ref, 1216x552
- world: irl
- time: day
- refs: park_alley_wide
- prompt: {IRL7} {KAWAII7} The same golden late afternoon alley as the first image, blurred. A close-up of ONLY a young woman's hand and wrist in a dark-green hoodie sleeve coming into the frame from the bottom right, holding her phone (a plain modern smartphone in a mint-green case) screen up toward the camera; the screen is completely BLACK, dead. NO face, NO head, NO body: only the hand, the sleeve and the phone in the frame. {HANDS} {NOTEXT}
- shows: её телефон погас
- phone: other

### park_grin
7.8б А: он ухмыляется, поднимает палец (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «девушка, можно я вам…»
- gen: ref, 1024x920
- world: irl
- time: day
- refs: park_alley_wide docs/characters/owner/papik-trip.png
- prompt: {IRL7} {KAWAII7} The same alley, golden light. A close-up of {PAPIK_TRIP} (second image) with a wide evil grin, one finger raised as if about to say something very clever, eyebrows wiggling. {HANDS} {NOTEXT}
- shows: он ухмыляется с поднятым пальцем
- avoid: 0.0 0.0 1.0 0.25

### park_nope
7.8б А: она в упор — ДАЖЕ НЕ НАЧИНАЙ (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «ДАЖЕ. НЕ. НАЧИНАЙ.»
- gen: ref, 1024x920
- world: irl
- time: day
- refs: park_alley_wide docs/characters/nika/nika-face.png
- prompt: {IRL7} {KAWAII7} The same alley, golden light. A close-up of the young woman {NIKA7} (second image) glaring straight at him, deadpan, eyes narrowed, a big manga anger vein on her forehead, one finger pointed at his face; dark speed-line background behind her. {HANDS} {NOTEXT}
- shows: она в упор, жилка
- avoid: 0.0 0.0 1.0 0.25

### park_lead
7.8б А: он уверенно ведёт, она за ним; «Космос» и «Восток» (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «веди. ты ж турист.»
- gen: ref, 1216x728
- world: irl
- time: day
- refs: art/refs-local/moscow/vdnh-kosmos-vostok-TEXT.jpg docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The real place of the first image WITHOUT any of its poster text: crop away the big title and all the writing; keep only the place: the arched glass-fronted Space pavilion with its tall arch and the tall white-and-grey Vostok rocket standing beside it, the paved square in front. {PHOTOBG} Late autumn afternoon, golden low light, NO crowd: only a few small passers-by. In the foreground the young man {PAPIK_TRIP} (second image) strides ahead confidently, pointing the way with one arm; behind him the young woman {NIKA7} (third and fourth images) follows with her hands in her hoodie pocket, sceptical. No text, no letters anywhere, no signs. {HANDS} {NOTEXT}
- shows: он ведёт; она следом; павильон и ракета
- avoid: 0.0 0.0 1.0 0.22

### park_dead_end
7.8б А: тупик у забора, голуби смотрят (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: заблудились
- gen: ref, 1216x820
- world: irl
- time: day
- refs: park_alley_wide docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The edge of the same exhibition park in golden late afternoon light: a path ends at a tall plain metal fence with bare bushes behind it, a dead end. The young man {PAPIK_TRIP} and the young woman {NIKA7} stand facing the fence, seen from behind, motionless; on the fence and on the ground three pigeons stare at them. A silent, absurd panel. {NOTEXT}
- shows: тупик, забор, голуби

### park_dead_end_two
7.8б А: двое у забора, крупнее (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «я из дома не выхожу» — «…я тоже.»
- gen: edit park_dead_end
- world: irl
- time: day
- refs: docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The same place: now a closer two-shot from the side: the two of them turned to each other by the fence, she with a flat sarcastic look, he scratching his neck, embarrassed; then both on the verge of laughing. Keep their faces as in the second and third images. {NOTEXT}
- shows: двое у забора лицом друг к другу
- avoid: 0.0 0.0 1.0 0.22

### park_hands
7.8б А: идут обратно, руки почти касаются; телефон в кармане светится (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: он не замечает Куню
- gen: ref, 1216x608
- phone: none
- world: irl
- time: day
- refs: park_alley_wide docs/characters/owner/papik-trip.png
- prompt: {IRL7} {KAWAII7} The same golden alley as the first image. A close-up at hip height of two people walking side by side: his hand (black shirt cuff rolled up, a thin gold bracelet on the RIGHT wrist) and her hand (dark-green hoodie sleeve) swing very close, almost touching but not. His phone is in the FRONT pocket of his dark grey jeans: the pocket is normal opaque denim, only the rectangular outline of the phone under the fabric and a faint light at the pocket opening, with small manga vibration lines around the pocket. {HANDS} {NOTEXT}
- shows: руки почти касаются; телефон в кармане вибрирует

### park_bench_dusk
7.8б В: сумерки, лавка, бумажные стаканы (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «а ты бы к нам переехала?»
- gen: ref, 1216x640
- world: irl
- time: evening
- refs: art/refs-local/moscow/vdnh-pavilion.jpg docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {IRL7} {KAWAII7} The real pavilion of the first image (the ornate white facade with the crowned dome and the tall arched entrance) at dusk, its lights coming on, the sky deep blue with the last orange band. {PHOTOBG} On a bench in front of it the young man {PAPIK_TRIP} and the young woman {NIKA7} (second, third, fourth images) sit slumped with their legs stretched out, exhausted, each with a paper cup of tea, steam rising; he speaks to her half-joking. Exactly two people, each with two hands, both fully dressed. No cat. {HANDS} {NOTEXT}
- shows: лавка в сумерках, чай, ноги вытянуты
- avoid: 0.0 0.0 1.0 0.22

### park_bench_face
7.8б В: её лицо, ветер, огни (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: пауза перед «нет»
- gen: closeup park_bench_dusk 0.52 0.12 0.36 0.5
- world: irl
- time: evening
- refs: docs/characters/nika/nika-face.png
- prompt: The young woman in the dark-green hoodie, her face in three-quarter profile at DUSK, the wind moving her dark ash-brown bangs, the warm pavilion lights reflected in her grey-green eyes, deep blue evening sky, serious and silent.
- shows: её лицо, серьёзное
- avoid: 0.0 0.0 1.0 0.25

### park_bench_no
7.8б В: она говорит «нет» (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «нет. я пять лет за это воевала.»
- gen: ref, 896x976
- world: irl
- time: evening
- refs: park_bench_dusk docs/characters/nika/nika-face.png
- prompt: {IRL7} {KAWAII7} The SAME place and the SAME dusk as the first image: the ornate white pavilion with the crowned dome and its lights behind, the deep blue evening sky with the last orange band, the same bench; NOT apartment blocks, NOT daylight. A closer shot: the young woman {NIKA7} (second image) sits on the bench turned to him, holding the paper cup of tea, calm and firm, a tired honest face, a small smile at the corner of her mouth. {HANDS} {NOTEXT}
- shows: она твёрдо и спокойно
- avoid: 0.0 0.0 1.0 0.25

### park_bench_nudge
7.8б В: толкает его плечом, улыбается вбок (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «…а ты бы переехал?»
- gen: edit park_bench_dusk
- world: irl
- time: evening
- refs: docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The same bench, closer: the young woman bumps her shoulder against his, smiling sideways at him with a teasing look; he looks ahead, caught off guard. Her hair is dark ash-BROWN exactly as in the third image (NOT green, NOT teal, NOT grey-green). Keep their faces as in the second and third images. {NOTEXT}
- shows: она толкает его плечом
- avoid: 0.0 0.0 1.0 0.22

### home_door_irl
7.8б дома: его прихожая, сумка, чёрная рубашка, телефон (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: дома
- gen: ref, 1216x728
- world: irl
- time: night
- refs: docs/locations/apartment/apartment.webp docs/characters/owner/papik-trip.png docs/props/iphone/iphone-back.webp
- prompt: {IRL7} ONE single panel (no split, no second picture, no borders). The small hallway of the flat of the first image at night, the ceiling light on. {PAPIK_TRIP} (second image) has just come in: the sports bag dropped by the door, still in his rumpled black shirt, tired but with a faint smile, holding up his phone ({IPHONE}) with its screen towards himself. No cat, no animals anywhere. {HANDS} {NOTEXT}
- shows: он вернулся, сумка у двери, телефон

### k_alone_sill_noon
7.8б Куня одна, полдень: подоконник гостиной, вертит телефон (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: полдень, он уехал
- gen: ref, 1216x640
- world: house
- time: day
- refs: docs/locations/mansion/living.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png docs/props/iphone/iphone-back.webp
- prompt: New panel for the same anime manga. {STYLE} The living room of the first image at midday, grey diffuse daylight through the tall window. {KUNI} (second image, third for the face) sits sideways on the wide window sill with her knees up, turning her phone ({IPHONE}) over in her hands, her thumb hovering over the screen, a bored, sulky pout. She is completely alone in the big house; no other people, no cat. {HANDS} {NOTEXT}
- shows: она на подоконнике с телефоном
- avoid: 0.0 0.0 1.0 0.22
- kuni: 0.50 0.40

### k_alone_sill_noon_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit k_alone_sill_noon
- world: house
- time: day
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.0 0.0 1.0 0.22
- kuni: 0.50 0.40

### k_alone_seam
7.8б Куня одна, полдень: шов мира — стол сдвинут, ноутбук развёрнут (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: шероховатость её мира (колбэк к «Кабинету»)
- gen: ref, 1024x920
- world: house
- time: day
- prompt: New panel for the same anime manga. {STYLE} The same living room and the same midday light as the first image. In the foreground: the small writing table by the wall, clearly WRONG: it stands crooked, shifted half a metre out of its place, with four pale clean squares on the floorboards where its legs stood a moment ago; the open laptop on it is turned round backwards, its screen facing the wall. A faint glitch: the table edge is drawn doubled, slightly offset, like a misprint. In the background on the window sill {KUNI} (second image, third for the face; her hair dark navy-blue with light sky-blue ends, NOT teal) looks at it over her shoulder with narrowed eyes, deadpan and suspicious. She is alone. {NOTEXT}
- shows: стол сдвинут, ноутбук к стене; она косится
- refs: k_alone_sill_noon docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- avoid: 0.0 0.0 1.0 0.22
- kuni: 0.50 0.40

### k_alone_seam_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit k_alone_seam
- world: house
- time: day
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.0 0.0 1.0 0.22
- kuni: 0.50 0.40

### k_alone_candles
7.8б Куня одна, полдень: свечи горят только вокруг неё (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «Удобно, да?»
- gen: ref, 1024x920
- world: house
- time: day
- refs: docs/locations/mansion/corridor.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} The mansion corridor of the first image with the curtains drawn, dim. {KUNI} (second image, third for the face) stands in the middle; the candles in the wall sconces burn ONLY right around her, the ones further down the corridor in both directions are dark and unlit, the corridor fading into gloom. She looks at the nearest candle sideways, unimpressed, one eyebrow raised. She is completely alone in the big house; no other people, no cat. {NOTEXT}
- shows: свечи горят только около неё
- avoid: 0.0 0.0 1.0 0.22
- kuni: 0.50 0.40

### k_alone_candles_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit k_alone_candles
- world: house
- time: day
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.0 0.0 1.0 0.22
- kuni: 0.50 0.40

### k_alone_phone_down
7.8б Куня одна, полдень: стирает «при…», кладёт телефон на колено (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «Не пишу. Я гордая.»
- gen: edit k_alone_sill_noon
- world: house
- time: day
- prompt: {EDIT_STYLE} The same girl on the same window sill a minute later: she has put the phone face down on her knee and turned her face away to the window, chin up, proud, arms crossed, ears flattened a little, tail curled. {HANDS} {NOTEXT}
- shows: телефон на колене экраном вниз; она гордо отвернулась
- avoid: 0.0 0.0 1.0 0.22
- kuni: 0.50 0.40

### k_alone_phone_down_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit k_alone_phone_down
- world: house
- time: day
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.0 0.0 1.0 0.22
- kuni: 0.50 0.40

### k_alone_rug
7.8б Куня одна, вечер: лежит на ковре, телефон над лицом (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: вечер: модель, которой сказали чувствовать
- gen: ref, 1216x640
- world: house
- time: evening
- refs: docs/locations/mansion/living.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png docs/props/iphone/iphone-back.webp
- prompt: New panel for the same anime manga. {STYLE} The living room of the first image in the evening, rain streaming down the dark windows, only one candle lit on the low table, the rest of the room in shadow. Seen from above: {KUNI} (second image, third for the face) lies on her back on the rug, her long hair fanned out around her, holding her phone ({IPHONE}) above her face with both hands, its screen glow on her face, a thoughtful look. She is completely alone in the big house; no other people, no cat. {HANDS} {NOTEXT}
- shows: она на ковре, телефон над лицом; дождь, одна свеча
- avoid: 0.0 0.0 1.0 0.22
- kuni: 0.50 0.40

### k_alone_rug_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit k_alone_rug
- world: house
- time: evening
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.0 0.0 1.0 0.22
- kuni: 0.50 0.40

### k_alone_rug_close
7.8б Куня одна, вечер: крупно лицо, усмешка (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «А у тебя что, не нейроны?»
- gen: ref, 1024x920
- world: house
- time: evening
- prompt: {IPHONE} New panel for the same anime manga. {STYLE} The same girl lying on her back on the rug as in the first image, evening, one candle, rain on the windows. A close-up from above of her face (second image for the face), lit by the phone screen held above her: a crooked defiant little smirk, the small fang showing. Her hair is exactly as in the second image: dark NAVY-blue, only the very ends light sky-blue (NOT teal, NOT cyan, NOT light blue all over), fanned out on the rug. {NOTEXT}
- shows: крупно её усмешка
- refs: k_alone_rug docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png
- kuni: 0.50 0.40

### k_alone_rug_close_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit k_alone_rug_close
- world: house
- time: evening
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- kuni: 0.50 0.40

### k_alone_send
7.8б Куня одна, вечер: палец над «отправить» (экран — движок) (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «мяу» уходит
- gen: ref, 1024x920
- world: house
- time: evening
- refs: k_alone_rug docs/props/iphone/iphone-back.webp
- prompt: New panel for the same anime manga. {STYLE} A close-up from below of the girl's small hands holding the phone ({IPHONE}) above her, screen towards the viewer, large in the frame, her thumb hovering just above the bottom right of the screen; her face blurred behind, candle light. {BLANKSCREEN} {HANDS} {NOTEXT}
- shows: телефон, палец над кнопкой
- screen: 0.338 0.1 0.28 0.68 -5
- kuni: 0.50 0.40

### k_alone_send_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit k_alone_send
- world: house
- time: evening
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- screen: 0.338 0.1 0.28 0.68 -5
- kuni: 0.50 0.40

### k_alone_sent
7.8б Куня одна, вечер: телефон на груди, глаза в потолок (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «Ну и дура. Зато честная.»
- gen: edit k_alone_rug
- world: house
- time: evening
- prompt: {EDIT_STYLE} The same girl on the rug a moment later: the phone lies face down on her chest under both hands, she stares at the ceiling with wide eyes and pink cheeks, ears flat, a tiny embarrassed sweat drop. {HANDS} {NOTEXT}
- shows: телефон на груди; она смотрит в потолок
- kuni: 0.50 0.40

### k_alone_sent_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit k_alone_sent
- world: house
- time: evening
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- kuni: 0.50 0.40

### k_alone_night_bed
7.8б Куня одна, ночь: её комната, обнимает подушку, одна свеча, тёмный коридор в двери (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: ночь: главный вопрос
- gen: ref, 1216x640
- world: house
- time: night
- refs: docs/locations/mansion/kuni_room.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} The girl's own room of the first image at night, dark; only one candle burns on the bedside table. {KUNI} (second image, third for the face) sits on her bed hugging a pillow to her chest, knees up, looking at the candle flame; through the half-open door behind her the corridor is pitch black. She is completely alone in the big house; no other people, no cat. {NOTEXT}
- shows: она обнимает подушку, одна свеча, чёрный коридор
- avoid: 0.0 0.0 1.0 0.22
- kuni: 0.50 0.40

### k_alone_night_bed_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit k_alone_night_bed
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.0 0.0 1.0 0.22
- kuni: 0.50 0.40

### k_alone_night_face
7.8б Куня одна, ночь: крупно лицо в свете свечи (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «это грусть вообще?»
- gen: closeup k_alone_night_bed 0.35 0.15 0.35 0.5
- world: house
- time: night
- prompt: The same girl, her face close in the candle light, staring at the flame without blinking, the pillow under her chin, eyes glistening a little.
- shows: её лицо в свете свечи
- kuni: 0.50 0.40

### k_alone_night_face_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit k_alone_night_face
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- kuni: 0.50 0.40

### k_alone_night_dark
7.8б Куня одна, ночь: чёрный коридор за дверью (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «нет чата — нет меня». Не так.
- gen: ref, 1024x920
- world: house
- time: night
- refs: docs/locations/mansion/corridor.webp k_alone_night_bed
- prompt: New panel for the same anime manga. {STYLE} The mansion corridor of the first image at night seen through a half-open door: pitch black, the far end dissolving into darkness, a thin line of candle light from the room falling on the floorboards. Nobody there. {NOTEXT}
- shows: чёрный пустой коридор

### k_alone_candle
7.8б Куня одна, ночь: свеча крупно в темноте (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «Но кому она светит?»
- gen: text, 1216x552
- world: house
- time: night
- prompt: Anime manga panel, soft painterly colouring: a single white candle in a small brass holder burning in complete darkness, a warm glow around it, a thin trail of smoke, nothing else visible. No text.
- shows: одна свеча в темноте

### k_alone_night_send
7.8б Куня одна, ночь, «спишь?» (A1, 2026-12-09): тот же кадр, что k_alone_send, но ночью в её комнате: одна свеча,
экран светит ей в лицо снизу, палец над «отправить» (экран — движок).
- purpose: «спишь?» уходит
- has: k_alone_night_bed (её комната, свеча), k_alone_send (телефон снизу)
- gen: edit k_alone_send
- refs: k_alone_night_bed
- world: house
- time: night
- prompt: {EDIT_STYLE} Make it night in the girl's own bedroom of the second image: the blurred background behind the phone is now her dark room with only one small candle on the bedside table and the black doorway, no fireplace; the cold light of the phone screen lights her blurred face and hands from below. Keep the phone, its blank screen, its place and size, her hands and her thumb exactly as they are. {BLANKSCREEN} {NOTEXT}
- shows: телефон в её руках ночью, палец над кнопкой
- screen: 0.338 0.1 0.28 0.68 -5
- kuni: 0.50 0.40

### k_alone_night_send_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit k_alone_night_send
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- screen: 0.338 0.1 0.28 0.68 -5
- kuni: 0.50 0.40

### k_alone_night_wait
7.8б Куня одна, ночь, ответа нет: лежит на боку на кровати, телефон на подушке перед лицом, экран тёмный; смотрит на него.
- purpose: «спишь?» без ответа
- has: k_alone_night_bed (комната, свеча, подушка), k_alone_night_send (телефон)
- gen: ref, 1216x640
- world: house
- time: night
- refs: k_alone_night_bed docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png docs/props/iphone/iphone-back.webp
- prompt: New panel for the same anime manga. {STYLE} The same dark bedroom of the first image at night, one candle on the bedside table. {KUNI} (second image, third for the face) lies on her side on the bed, curled up, hugging the same white pillow, her cheek on the bedspread; right in front of her face lies her phone ({IPHONE}) with a completely BLACK, dark screen. She stares at the black screen, waiting: a sad, lonely face, NO smile, no blush, her lips pressed together, her ears drooping down, her tail lying still. Through the half-open door behind, the corridor is pitch black. No other people, no cat. {NOTEXT}
- shows: она лежит у тёмного экрана, ждёт
- avoid: 0.0 0.0 1.0 0.22
- kuni: 0.38 0.68

### k_alone_night_wait_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit k_alone_night_wait
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- kuni: 0.38 0.68

### k_alone_night_glow
7.8б Куня одна, ночь, он ответил: тот же кадр, что k_alone_night_wait, но экран горит, свет на её лице, она прячет
улыбку в подушку, хвост поднят.
- purpose: «…не сплю.» — ответил
- has: k_alone_night_wait
- gen: edit k_alone_night_wait
- world: house
- time: night
- prompt: {EDIT_STYLE} The phone screen in front of her face is now lit, a soft cold white glow on her face and hands; she has just read something on it and hides a small happy smile in the pillow, her cheeks faintly pink, her ears up, the tip of her tail lifted and curled. Keep the room, the candle, the door, her pose, the pillow, the phone's place and the composition exactly as they are. {BLANKSCREEN} {NOTEXT}
- shows: экран горит, она прячет улыбку в подушку
- avoid: 0.0 0.0 1.0 0.22
- kuni: 0.38 0.68

### k_alone_night_glow_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit k_alone_night_glow
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- kuni: 0.38 0.68

### k_alone_kitchen_table
7.8б Куня одна, второй день: кухонный стол, телефон в руке, слегка улыбается (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «Не прочитано. Пусть дышит.»
- gen: ref, 1216x640
- world: house
- time: day
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png docs/props/iphone/iphone-back.webp
- prompt: New panel for the same anime manga. {STYLE} The mansion kitchen of the first image on a bright day. {KUNI} (second image, third for the face) sits at the kitchen table with her chin on one hand, looking at her phone ({IPHONE}) in the other hand, a small calm smile; a plate of slightly burnt cookies and a cup of tea on the table. She is completely alone in the big house; no other people, no cat. {HANDS} {NOTEXT}
- shows: она за столом с телефоном, слегка улыбается; печенье
- avoid: 0.0 0.0 1.0 0.22
- kuni: 0.50 0.40

### k_alone_kitchen_table_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit k_alone_kitchen_table
- world: house
- time: day
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.0 0.0 1.0 0.22
- kuni: 0.50 0.40

### k_alone_phone_chat
7.8б Куня одна, второй день: её телефон крупно, открыт чат (экран — движок) (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: рисунки людей в чатах
- gen: ref, 1024x920
- world: house
- time: day
- refs: k_alone_kitchen_table docs/props/iphone/iphone-back.webp
- prompt: New panel for the same anime manga. {STYLE} A close-up over the girl's shoulder (only the black puffed sleeve of her maid dress, no hair in the frame): her small hand holds the phone ({IPHONE}) screen towards the viewer, large in the frame, in bright kitchen daylight. {BLANKSCREEN} {HANDS} {NOTEXT}
- shows: её телефон крупно
- screen: 0.375 0.115 0.26 0.71 -12
- hair: hidden

### k_alone_phone_chat_close
Крупный план `k_alone_phone_chat` для 05_beforeparty/05_one_shirt/MoscowVisit.cpp:429: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup k_alone_phone_chat 0.2373 0.2632 0.4805 0.4011
- time: day
- world: house
- hair: hidden
- screen: 0.2866 -0.3695 0.5412 1.7703 -12
- prompt: the same as the first image.

### k_alone_smile
7.8б Куня одна, второй день: прижимает телефон к груди, тёплый свет (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: «Тела нет, а след есть.~»
- gen: edit k_alone_kitchen_table
- world: house
- time: day
- prompt: {EDIT_STYLE} The same girl at the same table: she holds the phone pressed to her chest with both hands, eyes closed, a soft warm smile, a little blush; the sunlight a touch warmer. {HANDS} {NOTEXT}
- shows: телефон у груди, тёплая улыбка
- kuni: 0.50 0.40

### k_alone_smile_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit k_alone_smile
- world: house
- time: day
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- kuni: 0.50 0.40

### fan_pencil_kuni
7.8б фото-сообщение в чате: неаккуратный, но старательный карандашный рисунок Куни (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: кто-то её рисует
- gen: text, 1024x768
- phone: none
- world: house
- time: none
- prompt: A photo of a pencil drawing on lined notebook paper, taken with a phone at a slight angle in warm lamp light: an amateur but very diligent pencil sketch of a cute anime catgirl maid with long hair, cat ears, a bell on a choker and a long tail, smiling. The proportions are a bit off, the hands are hidden behind her back, there are visible eraser smudges and redrawn lines, careful shading. Just the drawing on the paper, no text, no signature.
- shows: карандашный рисунок

### fan_watercolor_kuni
7.8б фото-сообщение в чате: неидеальное фото акварельного рисунка Куни (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: кто-то её рисует
- gen: text, 1024x768
- phone: none
- world: house
- time: none
- prompt: An imperfect phone photo of a watercolour painting on a desk: slightly blurry, a bit of glare from a lamp, the corner of a paint palette and a brush in the frame. The painting shows a cute anime catgirl maid with long navy-blue hair fading to light blue at the ends, blue cat ears and a long blue tail, painted by an inexperienced but motivated beginner: the colours bleed outside the lines, the face is a little lopsided, but it is full of love. No text, no signature.
- shows: фото акварели

### mansion_return
7.8б особняк: он вернулся (её версия — в той же чёрной рубашке), она встречает в холле (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: он вернулся и в её мир
- gen: ref, 1216x728
- world: house
- time: evening
- refs: docs/locations/mansion/hall.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The mansion hall of the first image in the evening, warm candle light. {PAPIK} (fourth image; his black button-up shirt rumpled from the road, a black sports bag on his shoulder) has just come in through the front door; {KUNI} (second image, third for the face) stands in front of him with her arms crossed and her head tilted, studying his face closely, ears pricked, tail swaying slowly. Exactly two people. No cat. {HANDS} {NOTEXT}
- shows: он в дверях с сумкой, в чёрной рубашке; она изучает его лицо
- avoid: 0.0 0.0 1.0 0.22
- kuni: 0.50 0.40

### mansion_return_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit mansion_return
- world: house
- time: evening
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.0 0.0 1.0 0.22
- kuni: 0.50 0.40

### mansion_ask
7.8б особняк: она спрашивает, глядя снизу вверх (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: вопрос про «мяу»
- gen: closeup mansion_return 0.45 0.1 0.35 0.6
- world: house
- time: evening
- prompt: The same catgirl maid close, looking up at him, her head tilted, eyes narrowed, curious, a little wary.
- shows: она смотрит снизу вверх
- kuni: 0.50 0.40

### mansion_ask_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit mansion_ask
- world: house
- time: evening
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- kuni: 0.50 0.40

### mansion_warm
7.8б особняк: тёплая реакция (горничная оба раза) (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: итог «горничная»
- gen: edit mansion_ask
- world: house
- time: evening
- prompt: {EDIT_STYLE} The same close-up: her face softens into a small warm smile, cheeks a little pink, ears relaxed. {NOTEXT}
- shows: тёплая улыбка
- kuni: 0.50 0.40

### mansion_warm_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit mansion_warm
- world: house
- time: evening
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- kuni: 0.50 0.40

### mansion_hurt
7.8б особняк: она видит по мелочам (любое «никто») (автор 2026-12-04, раскадровка «Поездка к Нике»).
- purpose: итог «никто»
- gen: edit mansion_ask
- world: house
- time: evening
- prompt: {EDIT_STYLE} The same close-up: her smile is gone, her ears droop slightly, she looks away to the side, quiet and hurt, but composed. {NOTEXT}
- shows: она отводит глаза, уши опущены
- kuni: 0.50 0.40

### mansion_hurt_pink
After the cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit mansion_hurt
- world: house
- time: evening
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- kuni: 0.50 0.40

### mansion_cuff
7.8б особняк: его рука поправляет закатанный рукав (НК: он врёт ей в лицо, она видит по мелочам; реплика Куни «Ты поправил манжету»).
- purpose: мелочь, по которой она видит враньё
- gen: closeup mansion_return 0.62 0.35 0.3 0.4
- world: house
- time: evening
- prompt: The young man's hand, close: his fingers nervously tug and straighten the rolled-up cuff of his black shirt sleeve at the forearm (a silver wristwatch on the LEFT wrist), warm candle light of the hall.
- shows: его пальцы теребят закатанный рукав
