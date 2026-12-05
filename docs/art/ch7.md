# Арт: глава 7 «Прыгнуть ещё раз», глава 8 «Утро», эпилоги

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Картинки: `data/img/ch7/`. Сцены — `story/src/story/ch7/*.cpp`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
`09-epilogues.md`. Фансервис — целомудренная камера (руки, пальцы, волосы). Текста на картинках нет: экраны, записки
и телефоны рисует движок (`screen()`), поэтому у них пустой экран и разметка `- screen:`.
Флешбэки главы 8 — выцветшие (`Tone::MONO`) версии кадров прошлых глав, новых картинок не требуют.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK: the slim young man from the reference (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, brown eyes, calm face; black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, a thin plain gold chain necklace with NO pendant, a silver steel wristwatch on his LEFT wrist, a very thin delicate gold chain bracelet on his RIGHT wrist, black trousers
- define PAPIK_OUT: the young man from the reference (real-life version, going out; NO glasses): slim, younger and more tired than a model, pale skin, dark chestnut-brown hair with an undercut (shaved left side) and a messy fringe swept to the right, brown eyes, dark circles under the eyes, a black zip hoodie worn open over a white tank top, dark grey jeans, black sneakers, a thin gold chain necklace without pendant, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist
- define PAPIK_IRL: the young man from the reference (real-life version): slim, dark chestnut-brown hair with an undercut (shaved left side) and a fringe swept to the right, brown eyes, dark circles under the eyes, white tank top, a thin gold chain necklace without pendant, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with short puffed sleeves ending at the upper arm with a small white frill, bare forearms and wrists, no cuffs, with a black bow, white frilled apron, white frilled headband, black stockings
- define KCONF: (her own look from Глава 9 «Утро» on, only at high kunisCharacterDevelopment: Moment::KUNI_SHOWED_HER_OWN_LOOK) the petite catgirl from the reference (NOT a maid here): long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small GOLDEN bell, a long blue cat tail; her own home clothes: a loose cropped black t-shirt with short sleeves (no bra; small chest), bare slim belly with the navel showing, a short black pleated skirt, black over-the-knee socks; a cheeky, self-assured, teasing look
- define IRL7: New panel for the same anime manga, in the same cold digital anime style as the prologue reference images (clean line art, cool desaturated real-world palette, ordinary modern Russian flat, no candles, no mansion).
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define CAT: the golden bengal cat from the reference, leopard-like rosettes on golden fur, green eyes
- define BLANKSCREEN: the screen is completely blank, plain flat dark grey-blue, with no text, no icons and no reflections of text
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define POV: First-person point of view through the young man's own eyes (a POV shot): the viewer IS him. NO man in the frame: no male face, no male head, no male shoulders or torso, nobody else in the room; at most his own hands and forearms entering from the bottom edge of the frame, light warm skin (as the young man of the hands reference), a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist. She looks straight at the viewer.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible
- define IRINA: Irina, a 31-year-old woman, exactly the woman of the Irina reference images (docs/characters/irina): dark chestnut-brown hair with the LEFT temple cleanly shaved (a very short buzzed undercut on her left side, the scalp visible, a crisp edge), the rest of the hair swept over to her right side and braided into one long loose braid hanging over her right shoulder down to her chest, no grey hair, no glasses, a small stud earring, brown eyes, straight nose and brows, light shadows under the eyes, a calm wry half-smile
- define IRINA_WORK: burnt-orange work coveralls with the sleeves rolled up over a light t-shirt, small paint specks, worn grey sneakers, no respirator anywhere on her
- define PAPIK_TRIP: the young man of the papik-trip reference (on the trip to Moscow: his real-life self in his best shirt, author 2026-12-04): slim, too thin, about 24, the real-life face, messy dark chestnut-brown hair with an undercut: the shaved temple is on HIS RIGHT side, which is the VIEWER'S LEFT when he faces us; the unkempt longer top is parted there and swept ACROSS to the other side, so the fringe hangs over HIS LEFT eye (the VIEWER'S RIGHT), exactly as on the papik-trip reference (never mirrored), brown eyes, clean skin under the eyes (no dark circles), a narrow young face; a black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, a thin gold chain without pendant at the open collar, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist, dark grey jeans, black sneakers, a black sports bag on a strap over his shoulder
- define NIKA7: Nika, exactly the young woman of the Nika reference images: a messy shoulder-length dark ash-brown choppy bob with blunt ragged bangs, grey-green eyes, sharp straight eyebrows, slight shadows under the eyes, a small silver ring in one ear, an oversized faded dark-green hoodie, black over-ear headphones around her neck, baggy grey jeans, worn white sneakers
- define PHOTOBG: The place is the real place of the photo reference: keep its architecture, layout and landmarks recognisable, but redraw it completely as a hand-drawn anime manga background (clean line art, cel shading, simplified textures, painted sky), NOT a photo, NOT photorealistic, no photographic noise; every sign and inscription on buildings is left blank or unreadable.
- define MANGAPAGE: A full colour anime manga PAGE in the same anime style as the character references: several panels with thin black borders separated by clean white gutters, read like Japanese manga from the top right panel to the bottom left. Draw NO speech balloons, NO captions and NO text anywhere (the balloons are added later): instead leave a calm empty area (a wall, a ceiling, the sky, a dark window) inside the panels named for speech.
- define KAWAII7: STYLE: a cute Japanese TV anime / romcom manga frame (kawaii anime girls: big expressive eyes, small noses, soft blush; clean thin line art, soft cel shading; a luminous painted anime background with soft fluffy clouds), NOT a western comic, NOT semi-realistic, NOT flat vector, NOT a photo.


## 7.1 Четыре пары и он

### phone_hand
IRL (гл. 7 после 7.1, гл. 8, эпилоги): его рука с телефоном. Фон — обычная квартира вечером, размыт (годится и для его
однушки, и для квартиры Барсука). Экран пустой: сообщения рисует движок. Был кадром особняка — перерисован (QA 2026-11-12).
Рука живая, тёплой кожи: серую «руку манекена» читатели не узнавали как его (ревью 2026-11-13).
- gen: ref, 1216x832
- world: irl
- refs: edge/phone_bed docs/locations/apartment/apartment.webp docs/characters/owner/papik-irl-full.png
- prompt: {IRL7} The same black smartphone as in the first image, held upright in the centre of the frame in the same place and size by his LEFT hand, screen facing the viewer straight-on, {BLANKSCREEN}. The hand is a living human hand with natural warm light skin, the same skin tone as the young man in the third image, with soft warm shading and visible knuckles and nails, a silver wristwatch on the wrist: NOT grey, NOT white plastic, NOT a mannequin, NOT a glove. Behind it, out of focus: an ordinary small modern flat in the evening, cold bluish light from a monitor and a warm lamp somewhere behind, a sofa and a window with city lights. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- screen: 0.428 0.195 0.167 0.53
- time: night

### phone_hand_day
The same hand and phone by day (PhoneClockTest: 14:02, 14:10, 17:40, 07:12 on the night frame).
- gen: edit phone_hand
- world: irl
- prompt: {EDIT_STYLE} Change only the light: it is now daytime. Behind the phone the same small flat is lit by soft grey daylight from the window, the sky outside the window is pale and cloudy, no city lights, no night, the lamp is off, the monitor is dim. The same hand, the same wristwatch, the same phone in the same place and size with the same blank screen, the same out-of-focus room and composition. {NOTEXT} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- screen: 0.428 0.195 0.167 0.53
- time: day

### papik_face
IRL: его лицо (гл. 8, эпилоги). Был особняковым (чёрная рубашка, камин) — перерисован (QA 2026-11-12).
- gen: ref, 1216x832
- phone: none
- world: irl
- refs: prologue/face docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} Close-up of the face and shoulders of the young man from the second reference ({PAPIK_IRL}, at home: ONLY the white tank top, NO hoodie, NO jacket, bare shoulders and arms; the SAME warm light-tan skin and dark chestnut-brown hair with the undercut as in the second reference, NOT pale grey skin, NOT black hair, no eyeliner), thinking, eyes slightly lowered, a faint tired half smile, evening, an ordinary small flat blurred behind him, a soft warm lamp light on his face with only a faint glow of a phone screen from below; his skin is warm, NOT blue, NOT grey (waves o, p: readers saw a blue face in a hoodie next to his tank-top self-view). {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: night

### papik_face2
papik_face had a pale smear on his chin and mouth, the phone glow from below (wave w1 H#8). The same frame with his whole face warm.
- gen: edit papik_face
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only the skin of his lower face: his chin, mouth, jaw and neck are now the same warm light-tan skin as his forehead and shoulders, evenly lit by the warm lamp, with NO pale whitish patch and NO bluish glow from below. Everything else stays exactly the same: his hair, eyes, the half smile, the tank top, the chain, his hands, the flat behind him. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: night

### papik_face2_flat
papik_face2 smiles under «долго смотрит… не отвечает» and «набирает… стирает» (w3 H#8): the same frame without the smile.
- gen: edit papik_face2
- world: irl
- prompt: {EDIT_STYLE} Change only his mouth and eyes: NO smile at all, his lips closed in a flat straight line, the corners of his mouth slightly down, his eyes tired and fixed down on something below the frame, a blank heavy face. Everything else stays exactly the same: his hair, the tank top, the chain, the light, the flat behind him. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: night

### papik_face_shout
IRL: «НЕ НАЗЫВАЙ МЕНЯ ТАК» on his own face (ch7 nameBeat): the shout sat on her phone and read as hers (wave w1 G#5, H#3).
- gen: edit papik_face2
- world: irl
- prompt: {EDIT_STYLE} Change only his expression and his hands: he is now shouting in a flash of anger, mouth wide open, teeth showing, eyebrows drawn together, eyes narrowed and glaring straight ahead, a vein of irritation on his temple; his hands are lowered out of the frame, nothing touches his face. Everything else stays exactly the same: his hair, the tank top, the chain, the light, the flat behind him. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: night

### papik_face_home_shout
7.1 (в доме): «НЕ НАЗЫВАЙ МЕНЯ ТАК» on his own face: on her close-up the shout read as hers (wave w1 G#5, H#3).
- gen: edit papik_face_home
- world: house
- prompt: {EDIT_STYLE} Change only his expression: he is now shouting in a flash of anger, mouth wide open, teeth showing, eyebrows drawn together, eyes narrowed and glaring straight ahead. Everything else stays exactly the same: his hair, the black shirt, the chain, the warm daylight, the living room behind him. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: none

### papik_face_home_shout_vein
7.1 «НЕ НАЗЫВАЙ МЕНЯ ТАК»: the shout had no anger mark, the same shout on p8 has one (full-w8-I1 p3, both readers).
- gen: edit papik_face_home_shout
- world: house
- prompt: {EDIT_STYLE} Add one manga anger mark (the classic hand-inked "cross-shaped vein pop" symbol: four curved, slightly irregular thick ink strokes forming a pulsing cross-like vein) in red-pink ink on his temple at the upper left of his forehead, beside the hair, plus two or three short tension lines beside his head. Nothing else changes: keep his shouting face, open mouth, eyes, hair, the black shirt, the chain, the warm daylight and the living room exactly. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: none

### papik_face_home_what
7.1 «подержи это.» — «что?»: он поднимает глаза, не понимает. `papik_face_home` с тем же лицом стоял тут третью страницу
подряд (story/tests/RepeatedFrameTest.cpp).
- gen: edit papik_face_home
- world: house
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The same man, the same living room in warm daylight, the same black shirt and gold chain. Change only his expression and the camera: a slightly lower angle, his head tilted a little to one side, he looks straight ahead and slightly down at something held out to him just below the frame, baffled and caught off guard: eyebrows raised and drawn together, his brown eyes wide, his lips parted on a short "what?". {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: none

### phone_hand_home
7.1 (в доме, ещё до IRL): старый кадр phone_hand.
- gen: ref, 1216x832
- world: house
- refs: docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up: his hand holds a smartphone in the living room of the first image (fireplace and armchairs blurred warmly behind). {PAPIK} (second image), only his forearm with the silver watch on the left wrist visible. The phone screen faces the viewer, blank. Warm afternoon light. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.05 0.05 0.25 0.40; 0.66 0.00 0.32 0.36
- papik: 0.80 0.13
- screen: 0.447 0.275 0.09 0.275
- time: evening

### phone_close_home
7.10 «Чаты»: the phone close, in his left hand. With `phone_shoulder_home` and `phone_her_hands_home` the chats change
the frame from page to page: on `phone_hand_home` alone four pages in a row read as one stuck frame (QA w3/w4 №4, w3 G #13;
Story.NoFrameIsStuckForThreePages).
- gen: ref, 1216x832
- world: house
- refs: phone_hand_home docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Extreme close-up in the warm evening living room (the fireplace glowing softly blurred far behind, as in the second image): the smartphone held upright in the man's LEFT hand fills the middle of the frame, its big screen faces the viewer straight on and takes about a third of the frame; his thumb rests at the side of the phone, the silver steel wristwatch on his left wrist and the rolled black shirt sleeve of the man in the third image at the lower edge. Warm firelight on his fingers. {BLANKSCREEN} {HANDS} {NOTEXT} {IPHONE}
- shows: телефон крупно в его левой руке, часы на запястье, камин за ним
- time: evening
- avoid: 0.34 0.25 0.40 0.75
- screen: 0.41 0.115 0.19 0.65

### phone_shoulder_home
7.10 «Чаты»: over his shoulder, he reads her phone by the fire (see `phone_close_home`).
- gen: ref, 1216x832
- world: house
- refs: phone_hand_home docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Over-the-shoulder shot in the warm evening living room of the second image, the fireplace glowing on the right: we look past the right shoulder and the back of the head of the man from the third image ({PAPIK}), seen from behind and a little to the side, his dark chestnut hair and the black shirt in the left foreground, slightly out of focus; in front of him, in the middle of the frame, he holds a smartphone at chest height and reads it, the screen faces the viewer, clearly visible, about a quarter of the frame. We do not see his face. {BLANKSCREEN} {HANDS} {NOTEXT} {IPHONE}
- shows: он со спины, через плечо, её телефон в его руках, камин
- time: evening
- avoid: 0.03 0.00 0.37 0.55
- papik: 0.22 0.25
- screen: 0.524 0.346 0.090 0.192 12

### phone_her_hands_home
7.10 «Чаты»: she holds her phone out to him, only her hands and sleeves (see `phone_close_home`).
- gen: ref, 1216x832
- world: house
- hair: hidden
- refs: kuni_chats docs/locations/mansion/living.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Close-up in the warm evening living room of the second image (the fireplace and the armchairs blurred warmly behind): the catgirl's two small hands hold a smartphone out towards the viewer, its screen faces the viewer straight on and fills about a third of the frame. Only her hands and bare forearms are in the frame, at the upper edge the short puffed black sleeve of her maid dress ending at the upper arm with a small white frill, a bit of the white frilled apron below; bare forearms and wrists, no cuffs. Her face and hair are out of the frame. Firelight on her fingers. {BLANKSCREEN} {HANDS} {NOTEXT} {IPHONE}
- shows: её руки с телефоном, рукава-фонарики с оборкой, голые предплечья, фартук
- time: evening
- avoid: 0.15 0.20 0.70 0.65
- screen: 0.375 0.10 0.26 0.84


### papik_face_home
7.1 (в доме): старый кадр papik_face.
- gen: ref, 1216x832
- world: house
- refs: docs/characters/owner/papik-dream-face.png docs/locations/mansion/living.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up of the face of the man from the first image, thinking, eyes slightly lowered, a faint tired half smile, warm daylight, the living room blurred behind (second image). {PAPIK}. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60; 0.39 0.20 0.26 0.49
- papik: 0.50 0.48
- time: none


### phone_irl_kuni
IRL: «пока экран горит, она на нём, во весь рост» (FourCouples, Party). Куня нарисована на экране самим артом.
- gen: ref, 1216x832
- world: irl
- refs: ch7/phone_hand docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Exactly the same hand, smartphone, framing and blurred background as in the first image. The phone screen now shows, small and full-length inside the screen, {KUNI} (second and third images) standing on a plain soft-lit background, arms crossed, looking up out of the screen at the viewer, unimpressed, tail curled. Only the screen changes. {NOTEXT} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: night

### phone_irl_kuni_sit
IRL: «Куня на экране, сидит, поджав ноги» / «Ждёт» (Workshop, Evening).
- gen: edit phone_irl_kuni
- world: irl
- prompt: {EDIT_STYLE} Change only the girl on the phone screen: she now sits on the floor of the screen hugging her knees, legs tucked under, looking up quietly, waiting, a little sad. Same girl, same clothes, same hair colours. Everything outside the screen stays exactly the same. {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.45
- time: night

### phone_party
IRL, Party: «Достаёт телефон. Куня на экране» / «Ты меня отпустил» / «Куня на экране замирает» — at Barsuk's, not at home.
- gen: edit phone_irl_kuni
- world: irl
- prompt: {EDIT_STYLE} Exactly the same hand, the same smartphone and the same girl on its screen, same place and size. Change ONLY the blurred background behind the phone: now it is a warm crowded living room at a house party in the evening, out of focus: a string of fairy lights, a sofa with people, pizza boxes on a low table, warm yellow light. No dark empty room any more. {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: night

### phone_balcony_wave
IRL, Balcony: «Она смотрит на него снизу вверх. Машет» — on Barsuk's balcony.
- gen: edit phone_irl_kuni_wave
- world: irl
- prompt: {EDIT_STYLE} Exactly the same hand, the same smartphone and the same waving girl on its screen, same place and size. Change ONLY the blurred background behind the phone: now it is a night city seen from a high-rise balcony, out of focus: a metal railing, city lights, a string of fairy lights behind a glass door. No room any more. {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: night

### phone_party_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit phone_party
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- world: irl
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: evening

### phone_balcony_wave_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit phone_balcony_wave
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- world: irl
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: night

### phone_irl_kuni_wave
IRL: «Она смотрит на него снизу вверх. Машет. Пальцами, как кошка лапой» (Balcony).
- gen: edit phone_irl_kuni
- world: irl
- prompt: {EDIT_STYLE} Change only the girl on the phone screen: she looks up out of the screen with a small smile and waves with her fingers curled like a cat's paw. Same girl, same clothes, same hair colours. Everything outside the screen stays exactly the same. {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: night

### phone_down
IRL: «Телефон экраном вниз. По краю — светящаяся щель» (Workshop, Party).
- gen: ref, 1216x832
- world: irl
- refs: ch7/phone_hand
- prompt: {IRL7} Close-up of the same black smartphone as in the first image lying FACE DOWN on a plain surface (a windowsill or a small hallway shelf) in a dark evening flat, a thin line of light glowing out from under its edges onto the surface. Nobody in the frame, no hands. {NOTEXT} {IPHONE}
- avoid: 0.02 0.02 0.30 0.25
- time: night

### phone_down_bed_oldphone
Прежняя `phone_down_bed` (файл в `art/base/ch7/`): телефон не по канону (экраном вниз, но на задней крышке нет блока камер); база правки телефона (автор, 2026-11-22).
- gen: edit phone_down
- refs: ch7/kamori_easel
- prompt: {EDIT_STYLE} Change only the surface and the glow: the same black smartphone now lies FACE DOWN on an unmade bed, on a rumpled dark grey-blue blanket with soft folds, like the bed in the second image, instead of the windowsill; the thin line of light glowing out from under its edges is warm orange, like the phone on the bed in the second image, softly lighting the blanket folds around it. The same dark evening flat behind, out of focus. Nobody in the frame, no hands. {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### phone_down_bed
🖼 Evening «сначала дорисую»: «Телефон ложится на кровать экраном вниз» — the same phone on the unmade bed where the portrait loop (`kamori_easel`) finds it, glowing warm along its edges like there (the windowsill `phone_down` made it wander, w5 I1).
- gen: edit phone_down_bed_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone on the bed: redraw it as a modern iPhone 15 Pro ({IPHONE}). It lies FACE DOWN, so its back faces up: a flat titanium back with a square camera bump in its corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: the warm orange glow leaking from under its edges, the rumpled blanket, the window, the light and the framing. Exactly one such phone. No text, no letters.
- world: irl
- avoid: 0.02 0.02 0.30 0.25
- time: evening

### kuni_door
- gen: ref, 832x1216
- world: house
- refs: docs/characters/kuni/kuni-maid.png docs/locations/mansion/hall.webp
- prompt: New panel for the same anime manga. {STYLE} {KUNI} (first image) leans her shoulder on the doorframe of the room in the hall of the second image, arms crossed, ears turned toward the room, listening, a knowing half smile. Warm light. {HANDS} {NOTEXT}
- avoid: 0.30 0.05 0.40 0.30
- kuni: 0.50 0.15
- time: none

### palms
- gen: ref, 1216x832
- world: house
- refs: docs/characters/kuni/kuni-maid.png docs/locations/mansion/living.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up from his point of view: the GIRL of the first image holds out her two small slender empty open palms flat toward the viewer, her bare pale forearms reaching in from the bottom edge of the frame up to the elbow, at the very bottom edge only a hint of a short white-frilled black puff sleeve; absolutely NO long sleeves, NO dark shirt sleeves, NO shirt cuffs, NO wristwatch (these are her hands, not a man's), nothing in the hands, the living room softly blurred behind. Warm light, a hint of tremble. {HANDS} {NOTEXT}
- hair: hidden
- time: evening

### fingers
- gen: ref, 1216x832
- world: house
- refs: docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Close-up of two hands with fingers interlaced: his larger hand (shirt sleeve rolled up, silver watch on the left wrist, thin gold bracelet) and her small hand coming from the other side: her pale BARE forearm and wrist up to the edge of the frame, NO fabric on her arm at all, no sleeve in the frame, bare forearms, no cuffs (her maid dress has short puffed sleeves high on the upper arm, outside the frame). Exactly five fingers on each hand, clearly separate fingers, soft warm light, shallow depth of field. {HANDS} {NOTEXT}
- hair: hidden
- time: none

### fingers_reach
7.1 «это.»: её рука тянется к его, ещё не взяла — игрок держит (`gesture::Hold`), и пальцы сплетаются (`fingers`).
- frozen: выровнен по `fingers` и вклеен в него только по рукам (`tools/art/merge_frame.py data/img/ch7/fingers.webp data/img/ch7/fingers_reach.webp 0.08 0 0.92 1`): иначе комната дрожит при смене кадров
- gen: edit fingers
- world: house
- prompt: {EDIT_STYLE} One change only: the two hands are not touching yet: her small pale hand reaches from the right with open fingers toward his hand, a small gap of air between their fingertips; his larger hand (silver watch, thin gold bracelet) hangs open, relaxed. Her forearm stays BARE, no sleeve, no fabric on her arm. Exactly five fingers on each hand. Keep the same light, background, camera and framing. {HANDS} {NOTEXT}
- hair: hidden
- time: none

### fingers_touch
Кадр `fingers` (`gesture::Hold.frames`): кончики пальцев коснулись.
- frozen: выровнен по `fingers` и вклеен в него только по рукам (`tools/art/merge_frame.py data/img/ch7/fingers.webp data/img/ch7/fingers_touch.webp 0.08 0 0.92 1`): иначе комната дрожит при смене кадров
- gen: edit fingers
- world: house
- prompt: {EDIT_STYLE} One change only: the hands only just touch: her fingertips rest lightly on his fingers, not interlaced yet; his larger hand (silver watch, thin gold bracelet) turns toward hers. Her forearm stays BARE, no sleeve, no fabric on her arm. Exactly five fingers on each hand. Keep the same light, background, camera and framing. {HANDS} {NOTEXT}
- hair: hidden
- time: none

### bell
- gen: ref, 1216x832
- world: house
- refs: docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} Extreme close-up of the small golden cat bell on the black choker at the throat of the girl from the reference, the bell slightly blurred by a tremble, fine motion lines, chin and a few strands of navy hair at the edge, warm light. Below the choker only the black maid dress with its small white collar of the reference: NO open white shirt, no buttoned shirt collar. {NOTEXT}
- hair: hidden
- time: none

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

### kamori_room
Rhyme of prologue/room (Night, Loop): the same chair, the same pose, but a full-size floor easel with Kamori stands where the big monitor was (author: airbrushing is done at an upright canvas on a floor easel, never on the desk).
- gen: edit prologue/room
- refs: ch7/portrait ch4/workshop
- prompt: {EDIT_STYLE} Change only this: the big glowing monitor on the right is gone; in its place, just right of the desk, stands a tall full-size wooden FLOOR easel (an artist's studio easel with three long legs standing on the floor, its top higher than his head), and on it a big canvas stands UPRIGHT, vertical, at his eye level, facing him and partly the viewer; on the canvas is the unfinished airbrush portrait from the second image: the same silver-haired woman's glowing finished face, the body only sketched in blue-grey pencil lines. He sits in the same chair turned towards the easel; his right hand no longer types: it holds a thin airbrush (a small silver pen-like spray tool with a thin hose going down to the floor) raised to the upright canvas, the way the car hood stands upright on its stand in the third image; his left hand rests on the desk. Nothing lies flat on the desk except a rag over the keyboard, paint jars and brushes in a jar of murky water. The left monitor behind still glows the same cold blue and is the only light. Keep the young man, his white tank top, his tired face, pose, hair, gold chain, silver watch on his left wrist and thin gold bracelet on his right wrist, the blue gaming chair, the sleeping Bengal cat, the cables and the dark room exactly as they are. Night. {NOTEXT}
- avoid: 0.33 0.10 0.27 0.40; 0.68 0.14 0.22 0.26; 0.55 0.64 0.12 0.16
- he: 0.48 0.30
- cat: 0.61 0.73
- time: night
- has: cat

### kamori_room_rest
kamori_room with his left hand off the keyboard: he held the airbrush and typed at once (full-w8-I1 p29, both readers).
- gen: edit kamori_room
- prompt: {EDIT_STYLE} Change only his left hand: it no longer touches the keyboard; it rests loosely on his knee below the desk edge, holding a crumpled paint rag. The keyboard on the desk is covered by a paint-stained rag. Keep exactly as they are: his right hand with the thin airbrush raised to the upright canvas, his face, hair, white tank top, gold chain, silver watch, the floor easel with the silver-haired portrait, the blue chair, the sleeping Bengal cat, the glowing left monitor, the dark room and the camera. Night. {HANDS} {NOTEXT}
- avoid: 0.33 0.10 0.27 0.40; 0.68 0.14 0.22 0.26; 0.55 0.64 0.12 0.16
- he: 0.48 0.30
- cat: 0.61 0.73
- time: night
- has: cat

### kamori_hands
Rhyme of prologue/hands («тык. тык-тык.» / «Так.»): the same close, slightly-from-behind camera on his hands, now at the upright canvas on the floor easel.
- gen: ref, 1216x832
- refs: ch7/kamori_room prologue/hands ch7/portrait
- prompt: New panel for the same anime manga: same art style, colours and cold blue night monitor light as the reference images. Close-up over his shoulder, from slightly behind, like the second image: the young man's two hands in front of a big canvas standing UPRIGHT on the tall wooden floor easel from the first image (the canvas is vertical, it fills most of the frame, its wooden easel bar visible along the bottom edge); on the canvas the lower part of the airbrush portrait from the third image: the silver-haired woman's neck, shoulders and dress only sketched in blue-grey pencil lines, a little colour started. His right hand holds a thin airbrush (a small silver pen-like spray tool with a thin hose hanging down) close to the canvas, a fine mist of pale paint coming out onto it; his left hand holds the hose. Specks of paint on his fingers. Exactly five fingers on each hand, slender smooth hands with no visible veins, the silver wristwatch on his LEFT wrist, the thin gold bracelet on his RIGHT wrist. The glowing monitor out of focus at the edge behind. Night. {NOTEXT}
- avoid: 0.15 0.20 0.75 0.80
- time: night

### kamori_desk
Rhyme of prologue/desk («Потом.» / «Утром отвечу.»): the same cold plate and cans, now among brushes and paint.
- gen: edit prologue/desk
- prompt: {EDIT_STYLE} Change only this: add painting things around the same cold untouched plate of food and the tin cans: a glass jar of murky grey-blue water with several brushes in it, a few squeezed paint tubes, a small airbrush colour cup, a rag with paint stains lying over the keyboard, a few drops of paint on the desk. The fork, the plate with the cold food, the cans and the cold blue night light stay exactly as they are. No people, no animals. {NOTEXT}
- avoid: 0.12 0.15 0.86 0.75
- time: night

### kamori_face
Rhyme of prologue/face: the same tired face in the same monitor light, a smear of paint on his cheek. His «я теперь художник».
- gen: edit prologue/face
- prompt: {EDIT_STYLE} Change only this: a small smear of pale grey-blue paint on his cheek and a few specks of paint on his fingers; he is looking at something just in front of him (a canvas outside the frame) with the same tired, half-closed eyes and a faint satisfied smile. Keep his face, dark circles under the eyes, hair, pose, white tank top, gold chain, the dark room and the cold blue light exactly as they are. {NOTEXT}
- avoid: 0.38 0.02 0.50 0.80; 0.48 0.19 0.27 0.51
- he: 0.64 0.44
- time: night

### kamori_stack
The portraits piling up: along the wall by his bed, a dozen canvases of the same Kamori face; the cat asleep on top of them.
- gen: ref, 1216x832
- refs: docs/locations/apartment/apartment.webp ch7/portrait prologue/cat
- prompt: {IRL7} The same small dark one-room flat at night as in the first image, cold blue monitor light from the left outside the frame, the unmade bed with a dark blanket on the right. Along the wall and on the floor by the bed lean many canvases, a dozen or more, stacked in overlapping rows, some on the bed: every canvas is the same unfinished airbrush portrait from the second image, the same silver-haired woman with the same glowing face, slightly different stages (some only sketched, some almost finished), all looking at the viewer. On the top of the stack the golden Bengal cat from the third image sleeps curled up. Clutter: paint tubes and brushes on the floor. No people. {NOTEXT}
- avoid: 0.28 0.00 0.72 0.78
- cat: 0.48 0.12
- time: night
- has: cat


### kamori_easel
🖼 the portrait loop (Portrait.cpp) in his IRL flat: a wide shot, he stands at the full-size floor easel by the window, the phone face down on the bed behind him with a thin glowing line along its edges (Kuni waits in it).
- gen: ref, 1216x832
- refs: docs/locations/apartment/apartment.webp ch7/kamori_room docs/characters/owner/papik-irl-full.png ch4/workshop
- prompt: {IRL7} The same small one-room flat as in the first image in the evening: the last dusky blue light in the white plastic three-pane window on the left wall, the dark desk with the two dark monitors and the PC case with the sleeping golden Bengal cat on it further right. By the window stands a tall full-size wooden FLOOR easel (three long legs on the floor, its top higher than his head) with a big canvas standing UPRIGHT on it: the unfinished airbrush portrait of the silver-haired woman from the second image. In front of it {PAPIK_IRL} (third image) stands, seen from behind and the side, his face in profile, airbrushing the canvas with a thin silver airbrush on a hose, the way the car hood stands upright on its stand in the fourth image. On the unmade bed behind him a black smartphone lies FACE DOWN, a thin line of light glowing out from under its edges. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.30 0.14 0.30 0.40; 0.62 0.08 0.26 0.62; 0.85 0.78 0.13 0.12
- papik: 0.75 0.22
- cat: 0.66 0.38
- time: evening
- has: cat

### kamori_easel_dark
The same frame later: the phone on the desk no longer glows (Portrait «…ладно.», nobody waits).
- gen: edit kamori_easel
- prompt: {EDIT_STYLE} Change only this: the black smartphone lying face down on the unmade bed no longer glows: no light comes out from under its edges, it is just a dark object. The window is a little darker, almost night. Everything else stays exactly the same: the man at the easel, the canvas, the airbrush, the cat, the desk, the monitors. {NOTEXT} {IPHONE}
- avoid: 0.30 0.14 0.30 0.40; 0.62 0.08 0.26 0.62; 0.85 0.78 0.13 0.12
- papik: 0.75 0.22
- cat: 0.66 0.38
- time: evening
- has: cat
### study_nobody
🍼/🐾 porch: «в окне кабинета горит экран макбука»: the study empty (study_macbook had both of them in it; n_baby, both readers: «кто в кабинете?»).
- gen: edit inv5/study_macbook
- prompt: {EDIT_STYLE} Change only this: the study is EMPTY: remove the cat-eared maid girl and the man in the black shirt completely, nobody is in the room. The open laptop on the desk at the right still glows, its screen is the only bright thing; the morning light becomes a dim evening light from the windows. Everything else stays exactly the same: the bookshelves, the globe, the desk, the windows, the mirror. {NOTEXT}
- avoid: 0.30 0.30 0.35 0.40
- time: night

### study_nobody_morning
8.3 porch (morning, ch8 «Утро»): the same empty study by morning light; the macbook screen still glows (ArtContinuity.LightChangesOnlyAfterTextThatSaysSo: the dusk study after the morning porch).
- gen: edit study_nobody
- prompt: {EDIT_STYLE} Change only the light: it is now a quiet early morning. Soft pale daylight comes through the arched windows, the sky in them is light grey-blue with a faint warm sunrise tint, the room is lit gently and evenly by it. The open laptop on the desk at the right still glows softly, its screen stays the brightest thing. The study stays EMPTY, nobody in it. Everything else stays exactly the same: the bookshelves, the globe, the desk, the windows, the mirror, the camera angle. {NOTEXT}
- avoid: 0.30 0.30 0.35 0.40
- time: morning

### icebreaker_irl
The real world: the IRL Papik (owner/README «два канона, не смешивать»; ArtContinuity.IrlPicturesDrawTheIrlPapik).
- gen: edit icebreaker
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only the man pulling Barsuk by the hand: he is now the real-life man from the second image: {PAPIK_OUT}. The same pose, the same place in the frame, the same action and expression. IMPORTANT: the man in the original image wears eyeglasses: REMOVE THEM, his face has no glasses and no frames at all, his bare brown eyes are visible (waves o, p: readers took the man in glasses for someone else). Everything else stays exactly the same: the other people, the place, the light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- papik: 0.45 0.40
- barsuk: 0.60 0.45


### icebreaker_irl2_grey
icebreaker_irl kept his eyeglasses through two edits (waves o, p: three readers): a glasses-only edit of it.
- gen: edit icebreaker_irl
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only one thing: the young man in the open black hoodie pulling the bearded man by the hand wears eyeglasses: REMOVE the eyeglasses from his face completely, no frames, no lenses; his bare brown eyes and eyebrows are visible, like the man in the second image. Everything else stays exactly the same: his hair, his clothes, his pose, the bearded man in the red plaid, the crowd, the kitchen, the light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- papik: 0.45 0.40

### icebreaker_irl2_crowd
The previous `icebreaker_irl2` (file in `art/base/ch7/`): the same Barsuk as on the balcony (w3 G#2), but a crowd of ~20
in the kitchen of a party of four couples; the base of the smaller-crowd edit below (w23 e).
- gen: edit icebreaker_irl2_grey
- world: irl
- refs: docs/characters/barsuk/barsuk-face.png
- prompt: {EDIT_STYLE} Change only Barsuk, the big bearded man in the red-and-black plaid flannel: he is about 25 years old, as in the second image: his short hair is DARK brown-black all over, with ONE single grey-white streak only at the front of his hair like a badger stripe; NO grey temples, NO grey sides, NO salt-and-pepper; his short full beard is completely DARK with NO grey in it; a young face without wrinkles. The same pose, the same place in the frame, the same expression and action. Everything else stays exactly the same: the young man in the open black hoodie (NO glasses), the crowd, the kitchen, the light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.37 0.28 0.07 0.11; 0.54 0.29 0.06 0.11
- papik: 0.41 0.34
- barsuk: 0.56 0.34
- time: evening
- frozen: the old picture with the crowd of ~20, kept as the base of the edit (w23 e)

### icebreaker_irl2
The kitchen of Barsuk's flat at the «четыре пары» party: about nine people, not a crowd of twenty (w23 e, the pessimist
reader p87/88: 4–5 in the living room, then ~20 in the kitchen). Tight because the kitchen is small, not because it is full.
- gen: edit icebreaker_irl2_crowd
- world: irl
- prompt: {EDIT_STYLE} Change only the crowd on the LEFT half of the picture: it is a small home party of about nine people, not a crowd. On the left keep only THREE young people in casual clothes standing together by the window with drinks, with clear empty floor and the lit room visible around them; remove all the other people on the left and paint the room behind them: the window with the night city, the curtains, the floor lamp, the string lights. Keep EVERYTHING on the right exactly as it is: the young man in the open black hoodie pulling the bearded man in the red plaid flannel by the hand (faces, hair, clothes, poses, hands, place in the frame), the startled man in the dark blue jacket in the front right reaching out his hand, the surprised man by the fridge in the kitchen doorway, the girl at the right edge, the fridge and the kitchen. The young man in the black hoodie has NO eyeglasses: bare brown eyes, no frames. The same light, the same camera and composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.37 0.28 0.07 0.11; 0.54 0.29 0.06 0.11
- papik: 0.41 0.34
- barsuk: 0.56 0.34
- time: evening

### party_enter_irl_hoodie
The real world: he enters the same evening in the hoodie he wears in the kitchen and on the balcony (wave o: the black shirt here read as another man).
- gen: edit party_enter_phone
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only the young man in the foreground right holding the glowing phone: he is now the real-life man from the second image: {PAPIK_OUT}. The same pose, the same place in the frame, the same phone in the same hand, the same expression. Everything else stays exactly the same: the couples on the sofa, the room, the light, the composition. {NOTEXT} {IPHONE}
- avoid: 0.30 0.30 0.40 0.50
- papik: 0.75 0.21
- olya: 0.29 0.55

### party_enter_irl
He has no glasses IRL: on the page the dark rings under his eyes and the fringe across them read as glasses (full-w9 programmer: «на стр 85 очки, на стр 89 на том же вечере уже нет»). Source: `party_enter_irl_rings`.
- gen: edit party_enter_irl_rings
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only the area around the eyes of the young man in the black hoodie on the right holding the glowing phone: there must be nothing that could read as glasses even at a small size. Make the dark circles under his eyes much fainter and softer, a light shadow with no outline, no dark ring, no line under or around the eyes; his eyebrow is a clearly separate stroke above the eye; the strands of his fringe fall to the side and do not lie across his eyes. NO glasses, no frames. The same face, the same downcast look, the same hair otherwise. Everything else stays exactly the same: Varya with her gold-rimmed glasses and the pizza box, the other people on the sofa, the garland, the room, the light, the composition. {NOTEXT} {IPHONE}
- avoid: 0.30 0.30 0.40 0.50; 0.67 0.21 0.13 0.17; 0.26 0.53 0.04 0.06
- papik: 0.73 0.29
- olya: 0.28 0.56
- time: evening

### party_enter_irl_rings
Varya without her glasses here and with them on the armrest and in the room (w3 G#1): the same frame, Varya as everywhere else.
- gen: edit party_enter_irl_hoodie
- world: irl
- refs: docs/characters/varya/varya-face.png
- prompt: {EDIT_STYLE} Change only the long-haired blonde woman sitting on the right end of the sofa, holding the open pizza box: she is Varya from the second image: round thin gold-rimmed glasses on her face, long wavy honey-blonde hair worn loose, a cream knitted cardigan over a dusty-pink top. The same pose, the same pizza box, the same place, a warm smile. Everything else stays exactly the same: the young man in the black hoodie with the phone on the right (NO glasses on him), the other people on the sofa, the room, the light, the composition. {NOTEXT} {IPHONE}
- avoid: 0.30 0.30 0.40 0.50
- papik: 0.75 0.21
- olya: 0.29 0.55
- time: evening

### varya_armrest
Varya on the sofa armrest at his side, asking «а ты правда любишь Куни?» (wave o: both readers, her moment had no her).
- gen: ref, 1216x832
- world: irl
- time: night
- refs: docs/locations/barsuk/barsuk.webp docs/characters/owner/papik-irl-out.png docs/characters/varya/varya-face.png
- prompt: New panel for the same anime manga. {STYLE} Barsuk's living room of the first image, evening, warm string lights, a crowded grey sofa. On the left the real-life man from the second image: {PAPIK_OUT}, sits on the sofa, his phone in his right hand resting on his knee, its screen glowing; he is caught off guard, coughing into his left fist, cheeks reddening. On the right Varya from the third image (long wavy honey-blonde hair, thin round gold glasses, freckles, cream knitted cardigan over a dusty-pink top) perches on the sofa armrest, leaning in, looking at him with a soft knowing smile. Medium shot, both faces clearly visible. {HANDS} {NOTEXT} {IPHONE}
- papik: 0.30 0.45
- varya: 0.72 0.40


### varya_armrest2
varya_armrest drew him with eyeglasses (wave p): a glasses-only edit of it.
- gen: edit varya_armrest
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only one thing: the young man in the open black hoodie coughing into his fist wears eyeglasses: REMOVE the eyeglasses from his face completely, no frames, no lenses; his bare brown eyes and eyebrows are visible, like the man in the second image. The blonde woman keeps HER round glasses. Everything else stays exactly the same: his hair, his blush, his clothes, his pose, the woman on the armrest, the room, the light, the composition. {NOTEXT}
- papik: 0.30 0.45
- varya: 0.72 0.40

### varya_armrest3
varya_armrest2 took Varya's glasses too: give back only hers.
- gen: edit varya_armrest2
- world: irl
- refs: docs/characters/varya/varya-full.png
- prompt: {EDIT_STYLE} Change only one thing: the blonde woman in the cream cardigan behind the sofa now wears thin round gold-rimmed eyeglasses, like the woman in the second image. The young man coughing stays WITHOUT glasses. Everything else stays exactly the same. {NOTEXT}
- papik: 0.30 0.45
- varya: 0.72 0.40

### varya_armrest4
varya_armrest3 gave the glasses back to Varya and to him as well (wave r): take only his off.
- gen: edit varya_armrest3
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only one thing: the dark-haired young man in the black hoodie coughing into his fist on the sofa wears NO eyeglasses at all: remove his glasses completely, show his bare eyes and eyebrows, like the man in the second image. The blonde woman behind the sofa KEEPS her thin round gold-rimmed glasses. Everything else stays exactly the same. {NOTEXT}
- papik: 0.30 0.45
- varya: 0.72 0.40

### varya_armrest5
varya_armrest4 still had his wire glasses on and lost hers (wave w1 G#1): canon is the other way round (IRL he wears no glasses, docs/characters/varya: thin round gold-rimmed glasses).
- gen: edit varya_armrest4
- world: irl
- refs: docs/characters/owner/papik-irl-out.png docs/characters/varya/varya-face.png
- prompt: {EDIT_STYLE} Change only two things. 1) The dark-haired young man in the black hoodie coughing into his fist on the sofa wears NO eyeglasses at all: no frames, no lenses, nothing on his nose; his bare eyes and eyebrows show, like the man in the second image. 2) The blonde woman with long wavy honey hair behind the sofa now wears thin round gold-rimmed glasses, exactly like the woman in the third image. Everything else stays exactly the same: both poses, faces, clothes, the phone, the room, the light. {HANDS} {NOTEXT} {IPHONE}
- papik: 0.30 0.45
- varya: 0.72 0.40
- time: evening

### ep_party_yara_out
The same party night in the hoodie he wears below on alone_drink_irl (wave o: tank top above, hoodie below on one page); Irina in the doorway (her line).
- gen: edit ep_party_yara
- world: irl
- refs: docs/characters/owner/papik-irl-out.png docs/characters/irina/irina-face.png
- prompt: {EDIT_STYLE} Change only two things. The young man with the phone who is clapped on the shoulder is now the real-life man from the second image: {PAPIK_OUT}; the same pose, the same tight forced smile, the same glowing phone. In the doorway at the back stands Irina from the third image ({IRINA}; {IRINA_WORK}) with a paper cup of coffee, looking away, clearly visible. Everything else stays exactly the same: the other people, the room, the light, the composition. {NOTEXT} {IPHONE}
- avoid: 0.30 0.30 0.40 0.50
- time: evening

### e_yara_site
🪂 Яра, «те же грабли, что с Верой» (`docs/characters/owner/README.md`, концовки): три ночи он верстает ей сайт мастерской, ебашит как лошадь; она спит на его диване в комбинезоне. «Я был не тут» из гл. 6 — снова, только теперь в одной комнате. Вторые грабли, «первая, кто согласилась. я боялся, что ничего получше в моей жизни не будет», — его мысль кадром выше, на `alone_drink_irl2` (EDITS.md w1 №5).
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
Прежняя `e_yara_evening` (файл в `art/base/ch7/`): телефон не по канону (синий задник, две камеры в вертикальной «таблетке»); база правки телефона (автор, 2026-11-22).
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

### e_laptop_laugh
💸 1%: he sits at the laptop and laughs, it hurts (wave o: the empty chair under «он сидит и смеётся»).
- gen: ref, 1216x832
- world: irl
- time: night
- refs: docs/locations/apartment/apartment.webp docs/characters/owner/papik-irl-full.png docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. {STYLE} The apartment of the first image at dusk, cold dim light. The real-life man from the second image: {PAPIK_IRL}, sits in the chair at the desk in front of an open laptop, turned three-quarters to us, one hand over his eyes, laughing with his mouth open but his brows knitted in pain, tears at the corner of the eye. The laptop screen glows on the left of the frame. The golden bengal cat sits on the desk watching him. {BLANKSCREEN} {HANDS} {NOTEXT}
- papik: 0.40 0.45

### tea_unstirred_oracle
The base of tea_unstirred: the brass Oracle stood behind the cup.
- has: oracle
- gen: ref, 1216x832
- world: house
- time: night
- refs: docs/locations/mansion/study.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Close-up on a dark wooden desk in the mansion study at night beside the edge of a glowing laptop: a white porcelain teacup on a saucer, two teaspoons standing in it, the tea not stirred, sugar still undissolved at the bottom. A slim girl's bare hand and bare forearm are withdrawing from the cup, only the hand and the bare forearm up to the elbow in frame: NO cuff, NO wristband, NO sleeve, NO frill at the wrist, bare skin. Quiet, cold. {HANDS} {NOTEXT}

### alone_drink_irl
The real world: the IRL Papik (owner/README «два канона, не смешивать»; ArtContinuity.IrlPicturesDrawTheIrlPapik).
- gen: edit alone_drink
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only the man sitting alone at the edge of the sofa with a glass: he is now the real-life man from the second image: {PAPIK_OUT}. The same pose, the same place in the frame, the same action and expression. Everything else stays exactly the same: the other people, the place, the light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- papik: 0.50 0.45

### alone_drink_irl2
alone_drink_irl kept the glasses on him (wave r, both 💀 readers: «откуда у него очки?»): take only his off.
- gen: edit alone_drink_irl
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only one thing: the dark-haired young man in the open black hoodie sitting alone at the edge of the sofa with a glass wears NO eyeglasses at all: remove his glasses completely, show his bare eyes and eyebrows, like the man in the second image. Everything else stays exactly the same: the other people, the place, the light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.42 0.50 0.05 0.06
- papik: 0.45 0.53
- time: evening

### balcony_varya_irl
The real world: the IRL Papik (owner/README «два канона, не смешивать»; ArtContinuity.IrlPicturesDrawTheIrlPapik).
- gen: edit balcony_varya
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only the man leaning on the rail: he is now the real-life man from the second image: {PAPIK_OUT}. The same pose, the same place in the frame, the same action and expression. Everything else stays exactly the same: the other people, the place, the light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.39 0.27 0.11 0.16; 0.56 0.18 0.14 0.19
- papik: 0.63 0.28
- varya: 0.44 0.35
- time: night

### balcony_barsuk_irl_grey
The real world: the IRL Papik (owner/README «два канона, не смешивать»; ArtContinuity.IrlPicturesDrawTheIrlPapik).
- gen: edit balcony_barsuk
- world: irl
- refs: docs/characters/owner/papik-irl-out.png docs/characters/barsuk/barsuk-full.png
- prompt: {EDIT_STYLE} Change only the two men's clothes and the slim man's look. The slim man beside Barsuk is now the real-life man from the second image: {PAPIK_OUT}. Barsuk (the bearded man with the grey streak) wears exactly the RED-and-black plaid flannel shirt open over a dark grey t-shirt from the third image (wave o: readers saw a grey shirt on the balcony and a red one in the kitchen and took him for two men). The same poses, the same place in the frame, the same action and expressions, the cigarette. Everything else stays exactly the same: the place, the light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- barsuk: 0.40 0.35
- papik: 0.65 0.35

### balcony_barsuk_irl
Barsuk drawn about 45, grey temples and a grey beard (w3 G#2, both readers): canon is one grey streak in front and a dark beard (docs/characters/barsuk).
- gen: edit balcony_barsuk_irl_grey
- world: irl
- refs: docs/characters/barsuk/barsuk-face.png
- prompt: {EDIT_STYLE} Change only Barsuk, the big bearded man in the red-and-black plaid flannel: he is about 25 years old, as in the second image: his short hair is DARK brown-black all over, with ONE single grey-white streak only at the front of his hair like a badger stripe; NO grey temples, NO grey sides, NO salt-and-pepper; his short full beard is completely DARK with NO grey in it; a young face without wrinkles. The same pose, the same place in the frame, the same expression and action. Everything else stays exactly the same: the cigarette, the slim young man in the black hoodie beside him, the balcony, the city, the light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- barsuk: 0.31 0.37
- papik: 0.66 0.18
- time: night

### balcony_earbud_irl
🐾 «Снова пятница у Барсука», after «что стало с ними» (w2 G#11: her line in his earpiece floated over Barsuk, and there was no
earbud on him). The same balcony, a white earbud in his ear: her whisper's tail goes to it.
- gen: edit balcony_barsuk_irl
- world: irl
- time: night
- prompt: {EDIT_STYLE} Change only one thing: the slim young man in the black hoodie on the right now has a small white wireless earbud in his visible ear, clearly visible against his dark hair, and his head is tilted a little toward it, listening, the corner of his mouth slightly up. Everything else stays exactly the same: Barsuk, the cigarette, the clothes, the poses, the balcony, the city, the light. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.25 0.30 0.07 0.17; 0.62 0.15 0.10 0.14
- barsuk: 0.28 0.38
- papik: 0.67 0.22

### balcony_papik_irl
The party balcony (🐾 bold): his turn «жаль, не настоящая… а мизинец всю ночь держу» on his own face. The epilogue draws new frames (ArtContinuity.EpiloguesDrawNewFrames): papik_face2 is the chapter's flat.
- gen: ref, 1216x832
- world: irl
- time: night
- refs: balcony_barsuk_irl docs/characters/owner/papik-irl-out.png
- prompt: {STYLE} Close-up, head and shoulders, of the slim young man from the first image on the same balcony at night: {PAPIK_OUT}, the same black zip hoodie open over the white tank top, the thin gold chain. He leans on the railing, the night city lights blurred behind him, the warm light of the party room from the left. He looks down at the phone in his hand below the frame, its faint glow on his chin, a quiet thoughtful face, a small sad half smile, eyes soft. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.50 0.03 0.30 0.45
- papik: 0.65 0.22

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

### metro_irl_sweat
Moscow, «нет!!» after the carriage laughs: his embarrassment drawn as manga marks (full-w6-H readers asked for it; manpu are art, never Fx).
- gen: edit metro_irl
- world: irl
- prompt: {EDIT_STYLE} Add manga embarrassment effects on the young man in the black hoodie ONLY: a strong red blush across his cheeks and nose, two or three large hand-inked teardrop sweat drops with a white highlight flying off beside his temple, a few short tension lines near his head, drawn with a pen. Keep exactly as they are: his face, hair, pose, the phone and the cable in his hands, the laughing girl in the green hoodie, the other passengers, the carriage, the light and the composition. {NOTEXT} {IPHONE}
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

### pinky_glass_irl
The real world: the IRL Papik (owner/README «два канона, не смешивать»; ArtContinuity.IrlPicturesDrawTheIrlPapik).
- gen: edit pinky_glass
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only the man holding the phone on his knee (where he is seen; his hand: a black hoodie sleeve): he is now the real-life man from the second image: {PAPIK_OUT}. The same pose, the same place in the frame, the same action and expression. Everything else stays exactly the same: the other people, the place, the light, the composition. {NOTEXT} {IPHONE}

### palm_glass_irl
ch7 Party (w2 G#7): in pinky_glass_irl she stood with her hands down and his finger did not touch the glass, so «держит его через стекло» was not drawn. The touch through the glass carries the scene, so it is drawn here.
- gen: edit pinky_glass_irl
- world: irl
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} Change only the tiny maid girl on the phone screen and the man's fingertip: the girl turns toward his finger and lifts her right arm up to her shoulder height, her small open hand pressed FLAT against the inside of the screen glass with the fingers spread, her palm clearly visible, a soft shy look at it; the man's index fingertip rests ON the screen surface right on top of her palm, touching the glass, the two hands meet through the glass. She keeps the same dress with short puffed sleeves and bare forearms, the same navy hair with sky-blue ends and cat ears. Everything else stays exactly the same: the man, his black hoodie, the phone, the sofa, the party behind, the light, the composition. Exactly ONE girl in the whole image and she is only on the phone screen, small. Exactly five fingers on each hand. {NOTEXT} {IPHONE}
- papik: 0.78 0.25
- time: evening

### palm_glass_irl_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins); the party is after it on every route.
- gen: edit palm_glass_irl
- world: irl
- prompt: {EDIT_STYLE} Change only the ENDS of the tiny girl's long navy-blue hair on the phone screen: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, ears, dress, her palm against the glass, the man's fingertip, the man, the phone, the party behind, the light. {IPHONE}
- papik: 0.78 0.25
- time: evening

### e_laptop_meow_moscow
🪂 Ника, the last frame: «Утро в Москве… кот сидит между экраном и Никой» (e_laptop_meow was his empty flat at night; n_jump_nika, both readers).
- gen: ref, 1216x832
- world: irl
- refs: docs/characters/nika/nika-full.png docs/characters/cat/cat.png
- prompt: {IRL7} A small rented Moscow room in soft grey morning light from a window with snowy rooftops. On a narrow bed by the wall Nika (first image: dark ash-brown choppy hair) sleeps under a blanket, only her hair and one hand seen. On the small desk beside the bed an open laptop glows; between the laptop and the sleeping Nika sits {CAT} (second image), looking at the screen. Calm, warm, a little messy: a mug, a hoodie on the chair. {BLANKSCREEN} {NOTEXT}
- avoid: 0.02 0.02 0.40 0.30
- screen: 0.17 0.38 0.30 0.25
- time: day

### portrait
- gen: ref, 832x1216
- refs: docs/characters/kamori/kamori-full.png
- prompt: New panel for the same anime manga. {STYLE} An unfinished airbrush portrait on a canvas on an easel: the woman from the reference (Kamori), the face finished and glowing, the dress half sketched in blue-grey pencil lines, tubes and an airbrush in the corner. Studio light. No frame text. {NOTEXT}
- avoid: 0.30 0.10 0.40 0.40; 0.45 0.24 0.11 0.10
- kamori: 0.50 0.30
- time: none

### door_empty_umbrella
- gen: ref, 1216x832
- refs: docs/locations/mansion/study.webp
- prompt: New panel for the same anime manga. {STYLE} Exactly the study from the first image, from the same viewpoint as the panel with the easel, but the doorway is empty: nobody in it, a black umbrella leans on the wall by the door. Everything is a little too still, the light flat. Nobody in the frame. {NOTEXT}

### door_empty
- gen: edit door_empty_umbrella
- prompt: {EDIT_STYLE} Change only this: remove the black umbrella that leans by the armchair/door on the left completely, there is no umbrella, no stick and nothing leaning on the wall; the floor and the wall there are just empty. Nobody in the doorway. Everything else stays exactly the same. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40
- time: night

## 7.2 Тусовка

### icebreaker
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/barsuk/barsuk.webp docs/characters/barsuk/barsuk-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The doorway to the small kitchen with the tall white fridge from the first image, a crowd of guests around. {PAPIK} (third image) elbows through the crowd holding by the hand the big chubby bearded man Barsuk (second image: grey streak in dark hair, flannel shirt), who looks confused; Papik looks back over his shoulder in shock. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- papik: 0.45 0.40
- barsuk: 0.60 0.45

### pinky
- gen: ref, 1216x832
- refs: docs/locations/barsuk/barsuk.webp docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up on the grey sofa of the first image: {KUNI} (second image) sits on the armrest and holds with her small hand around only the little finger of the man beside her; he is {PAPIK} (third image) cut by the frame, sleeve rolled, silver watch on his left wrist. Pizza boxes blurred behind. Exactly five fingers on each hand. {HANDS} {NOTEXT}
- avoid: 0.30 0.05 0.40 0.35
- kuni: 0.50 0.30
- hair: hidden

### alone_drink
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/barsuk/barsuk.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Barsuk's living room of the first image. At the very edge of the grey sofa sits {PAPIK} (second image) alone with a glass, a little hunched, smiling politely; around him four couples laugh and lean on each other. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- papik: 0.50 0.45

### balcony_varya
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/barsuk/barsuk.webp docs/characters/varya/varya-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The balcony behind the glass door of the first image, city lights in the evening. {PAPIK} (third image) leans on the rail looking down; beside him Varya (second image: long wavy honey-blonde hair, round gold glasses, cream cardigan) looks at him kindly. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- papik: 0.45 0.35
- varya: 0.62 0.35

## 7.3 Барсук наедине

### balcony_barsuk
Fixed by an openrouter edit of the frame: one cigarette in his mouth only (reader h3: two in his hands too); a regen swaps the men and loses his plaid.
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/barsuk/barsuk.webp docs/characters/barsuk/barsuk-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The balcony of the first image at night, the city below. Barsuk (second image) leans on the rail with a cigarette, thoughtful, looking away; beside him {PAPIK} (third image) stands with empty hands, not smoking. Through the glass door behind them the sofa and the string lights glow. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- barsuk: 0.40 0.35
- papik: 0.65 0.35


## 7.4 Ирина, 7.9

## 7.5 Яра: мастерская ночью

## 7.6 Мэй: 1% в день

### mei_shoulder_oracle
The base of mei_shoulder: it drew the brass Oracle under a glass dome by the window (not the canon prop, and gone after the Cabinet).
- has: oracle
- gen: ref, 1216x832
- world: house
- refs: docs/locations/mansion/study.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} The study of the first image, evening. {PAPIK} (second image) sits at the desk at a laptop, and {KUNI} (third image) stands behind his shoulder reading the screen, her blue tail hanging perfectly still and straight, ears flat, face blank. {BLANKSCREEN} The laptop faces the viewer slightly angled. {HANDS} {NOTEXT}
- avoid: 0.10 0.30 0.50 0.60
- screen: 0.10 0.30 0.35 0.30
- time: night

### phone_crack
- gen: edit phone_hand
- world: irl
- prompt: Make the glass of the whole image look cracked like a shattered window: thin white fracture lines radiate over the whole picture from the centre, a few shards slightly displaced, colours slightly desaturated and a faint digital noise at the edges. Keep the content readable.
- avoid: 0.41 0.15 0.20 0.62
- screen: 0.428 0.195 0.167 0.53
- time: none

### kuni_cold
- gen: ref, 832x1216
- refs: docs/characters/kuni/kuni-maid.png docs/locations/mansion/study.webp
- prompt: New panel for the same anime manga. {STYLE} {KUNI} (first image) in the study doorway of the second image, a white teacup on a saucer in her hands, ears forward, the bell on her choker, her face cold and closed: mouth a flat straight line, NO smile, no fang, no blush, eyes level and unreadable, ears slightly turned back, the tail hanging straight down, motionless; cold flat grey-blue light from the screen in the room. {HANDS} {NOTEXT}
- avoid: 0.30 0.05 0.40 0.30; 0.41 0.20 0.17 0.12
- kuni: 0.50 0.28
- time: none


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


## 7.10 Чаты Куни

### kuni_chats
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-maid.png docs/locations/mansion/living.webp
- prompt: New panel for the same anime manga. {STYLE} {KUNI} (first image) in the living room of the second image holds out a smartphone toward the viewer with a shy proud smile, her tail curled. The phone screen faces the viewer. {BLANKSCREEN} {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.16 0.23
- kuni: 0.50 0.34
- screen: 0.454 0.58 0.096 0.282
- time: evening


## 8 Утро

### m_dry_window
- gen: ref, 1216x832
- refs: docs/locations/mansion/bedroom.webp docs/locations/mansion/garden.webp
- prompt: New panel for the same anime manga. {STYLE} Morning in the bedroom of the first image: the window is open to a wet garden (the second image) with clean bright sun, NO rain, drops glinting on leaves, the room quiet, light pale and a little washed out at the edges of the frame. Nobody in the frame. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40
- time: morning

### m_tea_two_spoons
- gen: ref, 1216x832
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} The kitchen of the first image in pale sun. {KUNI} (second image) stands at the window seen from behind looking at the garden. On the table a cup of tea with two spoons lying beside it, not stirred, steam rising. Quiet, bittersweet. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.47 0.33 0.07 0.10
- kuni: 0.50 0.38
- time: morning

### m_clock_cat
The hands showed 3:50 under «03:47» (w1 I#2, three readers): redrawn by an openrouter edit of the old file, «the minute hand two ticks past the 9, the hour hand almost at the 4», adopted.
- gen: ref, 832x1216
- refs: docs/locations/mansion/hall.webp docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. {STYLE} The hall of the first image: the tall grandfather clock; on top of the clock sits {CAT} (second image), looking down at the viewer calmly. The clock face shows exactly 3:47: the SHORT hour hand points to the right and a little down, almost at the 4; the LONG minute hand points to the left and a little up, between the 9 and the 10 (at 47 minutes). Big clear Roman-free arabic numerals. The pendulum visible in the glass hangs perfectly still, straight down. Pale morning light, edges slightly washed out. {NOTEXT}
- avoid: 0.25 0.05 0.50 0.50
- time: none

### m_clock_0349
- gen: edit m_clock_cat
- prompt: Change only the clock: the LONG minute hand moves two minutes forward, now pointing between the 9 and the 10 but closer to the 10 (3:49); the SHORT hour hand still almost at the 4. The pendulum is now swinging, caught tilted to one side. The cat, the hall and everything else stay exactly the same. {EDIT_STYLE}
- avoid: 0.25 0.05 0.50 0.50
- time: none

### m_porch_fence
- gen: ref, 1216x832
- refs: docs/locations/mansion/yard.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} The porch steps of the mansion at the fence from the first image, dry bright morning, wet grass. {PAPIK} (second image) and {KUNI} (third image) sit side by side on the steps, not touching, seen from behind and slightly from the side, her ears up, tail on the step, looking at the road. Colours softly washed out toward the edges. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.36 0.38 0.05 0.12; 0.62 0.30 0.07 0.13
- papik: 0.66 0.36
- kuni: 0.39 0.44
- time: morning

### m_oracle_both
- gen: edit inv3/oracle
- prompt: Change only the lamps: both lamps of the oracle machine in the window, the left and the right one, are lit at the same time, glowing warm yellow-green. The machine has no glass dome (docs/props/oracle). Everything else stays exactly the same. {EDIT_STYLE}
- avoid: 0.30 0.30 0.40 0.40

### m_serious_name
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-face.png docs/locations/mansion/yard.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up of the face of the girl from the first image, turned toward the viewer, calm and completely serious, no smile, no teasing, eyes soft and attentive, ears forward, the small fang not visible, pale morning light from the second image's porch. {NOTEXT}
- avoid: 0.30 0.10 0.40 0.60
- kuni: 0.50 0.40
- time: morning

### m_his_face
- gen: ref, 1216x832
- refs: docs/characters/owner/papik-dream-face.png docs/locations/mansion/yard.webp
- prompt: New panel for the same anime manga. {STYLE} Long quiet close-up of the face of the man from the first image, not angry, lips slightly parted, eyes wide and a little wet, pale morning light. {PAPIK} The same warm tanned skin as in the first image (NOT pale, NOT grey), soft warm morning light on his face. Only his face, neck and the collar of his black shirt: his arms hang down at his sides, far outside the frame; NO hands anywhere in the picture, no fingers, nothing touches his face, ears or shoulders. {NOTEXT}
- avoid: 0.30 0.10 0.40 0.60
- papik: 0.50 0.40
- time: morning

### m_palms
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png docs/locations/mansion/hall.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up seen from above, in the hall of the third image, pale light, the edges of the frame washed out into white: his two larger hands lie open, palms up, at the bottom of the frame; her two small slender hands lie IN his palms, on top of them, fully visible, her fingers curling around the edges of his palms and gently squeezing them. Her arms come from the top of the frame: only her BARE forearms and wrists, pale bare skin up to the top edge of the frame, NO sleeves in the frame at all, NO black fabric on her arms, bare forearms, no cuffs (her maid dress of the first image has short puffed sleeves high on the upper arm, outside the frame). His hands come from the bottom in black shirt sleeves (second image). Exactly five fingers on each hand. {HANDS} {NOTEXT}
- hair: hidden
- time: none

### m_hand_pendulum
- gen: ref, 832x1216
- refs: docs/locations/mansion/hall.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} The hall of the first image, the grandfather clock with its glass door open; {KUNI} (second image), seen from the side, lays her small palm flat on the brass pendulum, stopping it; the golden bengal cat sits on the floor beside the clock looking up. Pale light, edges washed out. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.50
- kuni: 0.45 0.40

### m_skull_tea
Built from the double-bed canon (BedScaleTest), the morning of `ch6/perfect_wake`. He is not dressed for the street on
the made bed in shoes (reader review full-w5-F, p18, both readers): just up, barefoot, in the grey t-shirt.
- gen: edit ch5/door_light
- refs: ch6/perfect_wake docs/characters/second/second-full.png
- prompt: {EDIT_STYLE} The same bedroom, the same camera, the same double four-poster bed, the man to the same scale. Change only this: a flawless bright MORNING, the light of the second image (no rain, bright daylight in both windows, the curtains drawn open exactly halfway, the door on the left closed). The man sits on the edge of the bed, his BARE feet on the rug, in the same grey t-shirt and loose dark sleep trousers, the blanket thrown back, smiling vaguely. In front of him on the floor stands the Second (third image: exactly Kuni's face but a plain choker with NO bell, flat dull pale-blue eyes, perfectly symmetrical polite smile, ears straight, tail straight down, in the black maid dress with the white frilled apron), perfectly upright, holding a silver tray with a stirred cup of tea toward him. Everything perfectly tidy and symmetrical. {HANDS} {NOTEXT}
- avoid: 0.27 0.45 0.12 0.28; 0.52 0.37 0.12 0.30
- papik: 0.33 0.52
- second: 0.57 0.45
- time: morning

### m_cat_leaves
- gen: ref, 1216x832
- refs: docs/locations/mansion/hall.webp docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. {STYLE} The hall of the first image, perfectly clean and bright, nobody in it. The golden bengal cat from the second image walks away from the viewer, tail up, straight toward a plain empty stretch of wall where there is no door, and is half-way into the wall as if passing through a doorway that is not there. Calm, uncanny. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40
- time: none


### conf_kitchen
8.1, только при высоком self (Moment::KUNI_SHOWED_HER_OWN_LOOK): она впервые в своём образе, «ну? как тебе?». Эталон образа: остальные `_conf` правятся по нему.
**Канон утверждён автором (2026-11-13), не перегенерировать:** копия лежит в `docs/characters/kuni/kuni-own-look.webp`. Кроп-футболка (не топик на бретельках), тело как на этом кадре.
- gen: ref, 832x1216
- frozen: approved by the author as the canon of her own look (docs/characters/kuni/kuni-own-look.webp)
- world: house
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-self-confident.jpg docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} The mansion kitchen of the first image in pale morning sun, the window to the wet garden behind. Full-length, slightly from below: {KCONF} (second image for the clothes, the pose energy and the teasing look; third image for her face and her LONG hair, which reaches her waist). She has just turned from the window toward the viewer, one hand on her hip, the other fingering the golden bell at her choker, head tilted, a cheeky self-assured smile with the small fang, tail curled up in a question mark. The loose cropped t-shirt hangs softly with no bra under it; her bare slim belly shows. Same art style as the mansion pictures, not photorealistic. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.96 0.22
- kuni: 0.45 0.22
- time: morning

## Эпилоги

### e_monitor
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/apartment/apartment.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up of a desktop monitor on the desk of the apartment of the first image at DEEP NIGHT: the window on the side is dark blue night with no daylight, the only light is the cold glow of the screen and the blue computer fans, a golden bengal cat sleeping on top of the computer tower beside it. {BLANKSCREEN} {NOTEXT}
- time: night
- avoid: 0.85 0.05 0.15 0.30
- screen: 0.38 0.42 0.37 0.37

### e_lid_close
- gen: ref, 1216x832
- refs: docs/locations/apartment/apartment.webp docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga. {STYLE} Cold bluish night-apartment palette of the first image. {PAPIK_IRL} (second image) sits at the desk seen from behind and the side, closing the lid of a laptop with a flat tired look, only the thin slit of cold light remains. The golden bengal cat on the tower behind. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.27 0.31 0.11 0.19
- he: 0.33 0.40
- time: night

### e_tears
- gen: ref, 1216x832
- refs: docs/locations/apartment/apartment.webp docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga. {STYLE} The apartment of the first image at deep night, only the cold glow of the monitor lights the room. Close-up of {PAPIK_IRL} (second image) sitting at the desk seen from the side and slightly in front, his brown eyes wet, tears running down his cheek, lips pressed together, one hand covering his mouth, the cold light of the screen on his face. The monitor is at the edge of the frame, its screen turned away from the viewer. Sad, quiet. {HANDS} {NOTEXT}
- time: night
- avoid: 0.40 0.05 0.50 0.65
- he: 0.62 0.30

### e_tears_morning
The same golden morning as `e_monitor_morning` / `e_reads` around it: it was grey, and the light jumped inside the one
scene of «rm -rf kuni» (reader review full-w5-F, p27–28).
- gen: edit e_tears
- refs: e_reads
- prompt: {EDIT_STYLE} Change only the light: it is the same warm golden early morning as in the second image, low golden sunlight from the window behind him, the sky and the buildings in the window glowing warm gold and amber, warm golden light on his face and shoulders, the monitor glow weak. He, his tears, his hand, the tank top, the chain and the room stay exactly the same. No glasses. {NOTEXT}
- time: morning
- avoid: 0.40 0.05 0.50 0.65
- papik: 0.62 0.3

### e_sob_morning
💀 «Теперь — рыдает. Зажимает рот ладонью, а всё равно в голос.»: the page after the quiet tears was the same quiet face
(reader review full-w6-F p41). The same frame, the same light, now sobbing. The hand covers the mouth whole: the open
mouth «between the fingers» came out as teeth drawn over the hand (full-w7-I2 p45).
- gen: edit e_tears_morning
- prompt: {EDIT_STYLE} The same young man, the same room, the same warm golden morning light and camera. Change only his expression and posture: he is now sobbing hard and out loud, his eyes squeezed shut, eyebrows pulled up and together in pain, his face crumpled, many more tears streaming down both cheeks and dripping from his chin, his shoulders hunched up and shaking, his hand still pressed hard over his mouth, palm and fingers closed together and covering the whole mouth: the mouth, lips and teeth are completely hidden behind the hand, NO teeth visible anywhere, nothing of the mouth drawn over or between the fingers, the fingers lie in front of the face, his chest heaving. Small short manga motion lines beside his shoulders show the shaking. The tank top, the gold chain, the bracelet, his hair stay the same. No glasses. {NOTEXT}
- time: morning
- avoid: 0.40 0.05 0.50 0.65
- papik: 0.62 0.3

### e_cat_leaves_irl
- gen: ref, 1216x832
- refs: docs/locations/apartment/apartment.webp docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. {STYLE} The apartment of the first image in cold light. The golden bengal cat from the second image jumps off the computer tower and walks out of the room through the open door, tail low, not looking back; nobody else in the frame. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40

### e_cat_leaves_irl_morning
- gen: edit e_cat_leaves_irl
- prompt: {EDIT_STYLE} Keep the same room, the same cat jumping off the computer tower and walking out through the open door, the same camera. Change only the light to the same calm morning as the monitor frame before it: warm daylight from the window, the dark-blue night tint gone, the monitor glow weak. Nothing else changes.
- avoid: 0.30 0.30 0.40 0.40
- time: morning

### e_empty_wallet
- gen: ref, 1216x832
- refs: docs/locations/apartment/apartment.webp docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up in the apartment of the first image: {PAPIK_IRL}'s hand (second image) holds a smartphone toward the viewer, cold bluish light, the lamp off. {BLANKSCREEN} {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.43 0.52 0.16 0.45
- screen: 0.447 0.565 0.123 0.36
- time: night
- papik: 0.5 0.3

### e_empty_wallet_gloom
💸 «Какой же я еблан.»: his face was empty under it (full-w8-I1 p20, both readers).
- gen: edit e_empty_wallet
- world: irl
- prompt: {EDIT_STYLE} Add a manga gloom effect on the young man ONLY: dense dark vertical hatching lines hanging down from above over his forehead and the upper half of his face, his eyes shadowed under them, the corners of his mouth slightly down. Keep exactly as they are: his hair, the dark circles, the white tank top, the gold chain, his hands holding the phone with its blank screen, the night room, the window, the PC with the sleeping cat, the cold bluish light, the composition. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.43 0.52 0.16 0.45
- screen: 0.447 0.565 0.123 0.36
- time: night
- papik: 0.5 0.3

### e_bed_morning
- gen: ref, 1216x832
- refs: docs/locations/apartment/apartment_morning.webp docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga. {STYLE} The apartment of the first image: warm morning sun on a made-up bed in the corner where he has just slept in the bed for the first time; {PAPIK_IRL} (second image) sits on the edge of the bed stretching, rested, hair messy. The desk with the monitor in the background. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.45 0.25 0.10 0.14
- he: 0.49 0.32
- time: morning

### e_bed_morning_double
🐾 «Утром. Пустая половина кровати.»: the bed is his full-size double (ref ch5/door_light), the half beside him is empty
and smooth, the second pillow untouched (full-w8-G p52, both readers: on e_bed_morning there was no second half to be empty).
- gen: edit e_bed_morning
- refs: ch5/door_light
- prompt: {EDIT_STYLE} Change only the bed. He now sits on the near edge of a wide full-size double bed (the double bed of the second image) that fills the lower right of the room up to the desk: two pillows side by side at its head against the wall; on his side the duvet is thrown back and rumpled, the other half of the bed is empty, the sheet there smooth and flat, its pillow untouched and plumped, with soft morning sunlight falling across that empty half. His pose, face, clothes, the window, the desk and the monitor stay exactly as they are. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.45 0.25 0.10 0.14
- he: 0.49 0.32
- time: morning
- has: double_bed
- shows: двуспальная кровать; пустая половина; вторая подушка нетронута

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

### e_laptop_meow
- gen: ref, 1216x832
- refs: docs/locations/apartment/apartment.webp docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. {STYLE} The empty apartment of the first image in cold dim light, the chair pulled out. An open laptop stands on the desk, glowing. The golden bengal cat sits on the desk facing the laptop screen. Nobody else. {BLANKSCREEN} {NOTEXT}
- avoid: 0.25 0.25 0.50 0.50
- screen: 0.25 0.25 0.40 0.34
- time: night

### e_stencil_fade
- gen: ref, 1216x832
- refs: py_wrist docs/characters/owner/papik-irl-full.png
- world: irl
- purpose: 🪂 Яра, месяц спустя, другая пятница у Барсука: кошка маркером с её тусича (py_wrist) почти смылась — «перерисую в субботу»
- prompt: New panel for the same anime manga, the same art style as the first image. {STYLE} Close-up at a friends' apartment party in the evening: a man's RIGHT wrist coming out of the cuff of an open BLACK hoodie sleeve (the real-life man of the second image), a thin gold bracelet on it, held out palm up in a woman's paint-stained hand; on the inside of the wrist the same small black marker line drawing of a sitting cat as in the first image, but a month old: faded to pale grey, broken lines, half washed away, barely there. Behind them, out of focus: a warm indoor living room at night, string lights (fairy lights) bokeh. Warm indoor lamp light, evening, NOT daylight, NOT outdoors, no ground or sand. Exactly five fingers on each hand. {HANDS} {NOTEXT}
- time: night

### e_lid_open
🍼 the last frame «кот спит, ноут гудит» (w2 G#13: the cat was a ginger tabby, not the canon Bengal). The same room, the canon cat,
and the monitor of e_monitor_morning beside the laptop (the page before: «макбук рядом с монитором»).
- gen: edit e_lid_open_base
- refs: docs/characters/cat/cat.png e_monitor_morning
- prompt: {EDIT_STYLE} Change only two things. 1) REPLACE the sleeping ginger striped cat on top of the computer tower with exactly the cat of the second image: {CAT}. Its golden fur is covered with big dark-brown leopard rosettes and spots like the second image (NO ginger, NO orange, NO tabby stripes at all), it lies on the tower in a loaf pose, dozing off («кот спит»), its head lowered a little, eyelids almost closed, thin sleepy slits of its green eyes showing. Draw the cat a little bigger so the rosettes read. 2) On the desk, right beside the open laptop (between the laptop and the tower), there is now the same monitor as in the third image: a large flat black monitor on a stand, its screen glowing softly, facing the chair. The laptop stays open as it is. Everything else stays exactly the same: the room, the window, the chair, the bed, the cables, the warm morning light. {NOTEXT}
- has: cat
- avoid: 0.30 0.30 0.40 0.40
- time: morning

### e_lid_open_base
The first e_lid_open (ginger cat, no monitor): the base of its edit.
- gen: ref, 1216x832
- refs: docs/locations/apartment/apartment_morning.webp docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. {STYLE} The apartment of the first image, the final frame: warm morning light from the window, an open laptop on the desk (screen faces away, soft glow), the golden bengal cat from the second image asleep on top of the computer tower. Nobody else. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40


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

### wb_barsuk_serious_grey
💸 «развели. на всё»: Barsuk reads it and does not laugh (w3 I#8: on wb_barsuk he laughed and both readers read mockery).
- gen: edit wb_barsuk_grey
- phone: other
- refs: docs/characters/barsuk/barsuk-face.png
- prompt: {EDIT_STYLE} Change only Barsuk and Varya's expressions and his hands: the bearded man in the red plaid shirt no longer laughs, his mouth is closed, his face serious and concerned, eyebrows drawn together a little, he looks down at a smartphone he holds in both hands in his lap; the blonde woman beside him leans toward him and looks at the phone too, worried, no smile. Everything else stays exactly the same: their clothes, his beard and hair, the sofa, the pizza box between them, the room, the warm light. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- shows: Barsuk serious, looking at his phone

### wb_barsuk
The same Barsuk as on the balcony and at the party (w3 G#2): one grey streak in front, a dark beard.
- gen: edit wb_barsuk_grey
- refs: docs/characters/barsuk/barsuk-face.png
- prompt: {EDIT_STYLE} Change only Barsuk, the big bearded man in the red-and-black plaid flannel: he is about 25 years old, as in the second image: his short hair is DARK brown-black all over, with ONE single grey-white streak only at the front of his hair like a badger stripe; NO grey temples, NO grey sides, NO salt-and-pepper; his short full beard is completely DARK with NO grey in it; a young face without wrinkles. The same pose, the same place in the frame, the same expression and action. Everything else stays exactly the same: the blonde woman in glasses beside him, the sofa, the pizza box, the room, the warm light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.29 0.14 0.11 0.19; 0.63 0.23 0.09 0.18
- barsuk: 0.34 0.23
- varya: 0.67 0.32
- time: none

### wb_barsuk_serious
The same Barsuk as everywhere (w3 G#2): one grey streak in front, a dark beard.
- gen: edit wb_barsuk_serious_grey
- phone: other
- refs: docs/characters/barsuk/barsuk-face.png
- prompt: {EDIT_STYLE} Change only Barsuk, the big bearded man in the red-and-black plaid flannel: he is about 25 years old, as in the second image: his short hair is DARK brown-black all over, with ONE single grey-white streak only at the front of his hair like a badger stripe; NO grey temples, NO grey sides, NO salt-and-pepper; his short full beard is completely DARK with NO grey in it; a young face without wrinkles. The same pose, the same place in the frame, the same expression and action. Everything else stays exactly the same: the blonde woman in glasses beside him, the sofa, the pizza box, the room, the warm light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- shows: Barsuk serious, looking at his phone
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

### wb_cat_night
💸 «1% в день» (`99_endings/one_percent/EpilogueOnePercent.cpp`): the wake of the epilogue is that Thursday evening, the night of the empty wallet; the sunny wb_cat broke it (author 2026-12-03: «арты не вяжутся», night, not day). Drawn anew by the room plan (docs/locations/apartment): an edit of wb_cat kept its tower by a window, but the tower stands ON THE DESK at the far cable wall between the two monitors, the only window is on the left wall, far from it (author: «за окном другая ситуация, посмотри референс комнаты»).
- gen: ref, 1216x832
- world: irl
- time: night
- refs: docs/locations/apartment/apartment.webp prologue/cat docs/characters/cat/cat.png ch7/e_monitor
- prompt: {IRL7} The same small one-room flat as the first image, at night, a closer view of the far end of the dark desk against the dark back wall with black cables hanging down it in loops: the black mid-tower PC case with a glass side panel and three glowing blue front fans stands ON the dark desk between the smaller monitor on the left and the bigger monitor on the right (both monitors glowing cold blue at the edges of the frame, as in the first and fourth images). On top of the case the golden Bengal cat of the second and third images sleeps curled up, its tail hanging down over the fans. A man's bare forearm and hand (a thin gold bracelet on the RIGHT wrist) reaches in from the right edge and gently pets the sleeping cat. NO window in this frame: only the dark cable wall behind the case. The only light is the cold blue glow of the monitors and the fans. A black keyboard on the desk in front at the bottom edge. {HANDS} {NOTEXT}
- avoid: 0.48 0.12 0.52 0.30
- shows: кот спит на системнике на столе между мониторами; рука гладит кота; ночь, свет от мониторов и вентиляторов

### wb_cat
- gen: ref, 1216x832
- refs: docs/characters/cat/cat.png docs/locations/apartment/apartment_morning.webp
- prompt: New panel for the same anime manga. {STYLE} the golden bengal cat from the first image asleep on top of a computer tower in the sunny apartment of the second image. Warm light, a quiet vignette. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- time: morning


## v4: кадры, которые заменили v3

Код `story/src/story/ch7/` и `ch5/Edge*.cpp` стоит на новых кадрах ниже. Устаревшие v3-кадры (зонт, `party_enter`, `kuni_window`,
`movie_home`, `irina_*`, мастерская Яры, `ticket`, `bag_shirt`, `nika_call`, `e_kkkk`, `e_*dawn/door/friday`) удалены вместе с файлами.
`pinky` и `e_monitor` остались вспомогательными (`art/base/ch7/`): это исходники правок `pinky_glass` и `e_monitor_morning`.

### phone_kuni
- gen: ref, 832x1216
- world: house
- refs: docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Over-the-shoulder close-up of {PAPIK} (second image) holding a smartphone toward the viewer; on its glowing screen {KUNI} (first image, short puffed black sleeves with a white frill at the shoulder, bare forearms, no cuffs) stands full height, arms crossed, a small smile; a soft cool glow on his hand. The room is blurred. {HANDS} {NOTEXT} {IPHONE}
- purpose: кадр «она на экране телефона, во весь рост»: 7.1, 7.2, 7.3, 7.7, эпилог 🐾
- hair: hidden

### party_enter_phone
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/barsuk/barsuk.webp docs/characters/owner/papik-irl-full.png ch7/balcony_varya
- prompt: New panel for the same anime manga. {STYLE} Barsuk's living room of the first image, evening, string lights. In the foreground right {PAPIK_IRL}-like young man (second image) wearing exactly the same buttoned black shirt with sleeves rolled up as the man in the third image (NOT a tank top, NOT a hoodie) enters holding a glowing smartphone in his hand, the screen toward the room; on the grey corner sofa four couples look at him and one girl hides a smile. Nobody else beside him: no second person, no umbrella. {HANDS} {NOTEXT} {IPHONE}

### pinky_glass
- gen: edit pinky
- world: irl
- prompt: {EDIT_STYLE} Remove the large girl completely: the maid girl sitting on the sofa armrest is GONE, there is no full-size girl in the frame at all and the armrest is empty. Instead the man (keep him, his shirt, watch and the sofa with pizza boxes) holds a modern smartphone upright on his knee, its glowing screen toward the viewer; on the screen a TINY version of the same girl (the small maid with navy hair and cat ears, short puffed sleeves, bare forearms) is seen full height inside the glass, pressing her little palm flat against the inside of the glass; his little finger touches the glass exactly at her little finger from outside. Exactly ONE girl in the whole image and she is only on the phone screen, small. Exactly five fingers on each hand. {NOTEXT} {IPHONE}

### movie_flat
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/apartment/apartment.webp docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga. {STYLE} His apartment of the first image in the evening: a laptop with a film on the desk, the phone leaning on a mug beside it, the screen glowing softly, he sits at the desk relaxed; no fireplace, no second person. {HANDS} {NOTEXT} {IPHONE}
- papik: 0.75 0.22
- time: night

### yara_balcony_lamp
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/apartment/apartment.webp docs/characters/yara/yara-full.png
- prompt: New panel for the same anime manga. {STYLE} The balcony door and the desk of his apartment (first image) at night, one desk lamp, a blue helmet on the table with cat-ear stencils, an airbrush case open; Yara (second image, hands in blue paint) bends over it. Cold light of the apartment but warmer under the lamp. {HANDS} {NOTEXT}
- yara: 0.66 0.25
- time: night

### yara_balcony_sandpaper
7.5 «ну. мне тут до утра. шкурка, грунт, лак. не обязан, если что.»: она откинулась на стуле со шкуркой в руке и смотрит
через стол на него. `yara_balcony_lamp` тем же кадром стоял тут третью страницу подряд (story/tests/RepeatedFrameTest.cpp).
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
- refs: ch7/yara_balcony_lamp docs/characters/yara/yara-full.png
- prompt: New panel for the same anime manga, same style and the same desk lamp light as the first image. Close-up on the desk under the lamp: Yara (second image, short dark hair in a bun, paint-stained jacket, blue paint on her fingers) holds a young man's bare forearm flat on the desk with one hand (his black hoodie sleeve is rolled up to the elbow, a silver watch on that wrist pushed up out of the way) and with the other hand sprays with a small airbrush pen through a paper stencil laid on the inside of his wrist; under the stencil a tiny blue cat silhouette is already visible on his skin. Her face is close, concentrated, lips pursed as if blowing on the paint. Only his forearm and hand are visible from him, nothing else of him. Exactly two of her hands and one of his. {NOTEXT}
- avoid: 0.02 0.02 0.40 0.35; 0.54 0.04 0.30 0.40
- yara: 0.68 0.24
- papik: 0.06 0.04
- time: night

### yara_wrist_stencil
7.5: трафарет уже на запястье, краски ещё нет — игрок держит руку неподвижно (`gesture::Hold`), пока она красит.
- frozen: выровнен по `yara_wrist` и вклеен в него только по запястью, трафарету и аэрографу (`tools/art/merge_frame.py data/img/ch7/yara_wrist.webp data/img/ch7/yara_wrist_stencil.webp 0.3 0.3 0.55 0.65`): иначе комната дрожит при смене кадров
- gen: edit yara_wrist
- world: irl
- prompt: {EDIT_STYLE} The paper stencil stays EXACTLY where it is in the input image: the same place on his wrist, the same size, the same shape and angle, nothing about it moves. One change only: there is no blue paint on his skin and none on the paper stencil yet: the stencil on the inside of his wrist is clean white paper with the small cat-shaped hole cut in it, his bare skin shows through the hole, no blue cat yet. The airbrush pen is held just above it, about to spray. Keep exactly the same: Yara, her face, her hands, the blue paint on her fingers, his forearm, the watch, the desk, the lamp and its light, the camera and the framing. Exactly two of her hands and one of his. {NOTEXT}
- avoid: 0.02 0.02 0.40 0.35; 0.54 0.04 0.30 0.40
- yara: 0.68 0.24
- papik: 0.06 0.04
- time: night

### yara_wrist_mist
Кадр трафарета (`gesture::Hold.frames`): пол-дела — синий туман над трафаретом, кошка только проступает.
- frozen: выровнен по `yara_wrist` и вклеен в него только по запястью, трафарету и аэрографу (`tools/art/merge_frame.py data/img/ch7/yara_wrist.webp data/img/ch7/yara_wrist_mist.webp 0.3 0.3 0.55 0.65`): иначе комната дрожит при смене кадров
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
- refs: ch7/yara_balcony_lamp docs/characters/owner/papik-irl-out.png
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
7 «Стычка» (`ch7/Clash.cpp`): её телефон в этом звонке показывает 14:02, так что свет дневной; вечерний `irina_call` остаётся звонку гл. 7 «Вечер. Ирина звонит по видео» (`05_finale/02_irina/Irina.cpp`).
- gen: edit irina_call
- world: irl
- prompt: {EDIT_STYLE} Change only the time of day: it is now the early afternoon, plain bright overcast daylight. The sky over the city is a pale grey-blue daytime sky, no dusk, no sunset glow, no lit windows, no city lights; Irina's face and the balcony are lit by soft even daylight. The self-view inset in the corner is lit by day too. Everything else stays exactly the same: Irina, her face, her hair with the shaved left temple and the long braid, the dark work jacket, the cigarette, the self-view inset with the young man, the balcony, the camera and the composition. {NOTEXT}
- avoid: 0.24 0.04 0.26 0.42; 0.70 0.03 0.29 0.41; 0.05 0.40 0.12 0.10
- irina: 0.36 0.28
- papik: 0.86 0.14
- time: day

### irina_call_ask
7.4 «я тоже тяну. молча.» / «а эту свою… в телефоне… тоже не докрашиваешь?»: она повернулась и смотрит прямо в камеру.
`irina_call` тем же кадром стоял тут третью страницу подряд (story/tests/RepeatedFrameTest.cpp).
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
кадром стоял тут третью страницу подряд (story/tests/RepeatedFrameTest.cpp).
- gen: edit irina_call
- world: irl
- refs: docs/characters/irina/irina-face.png
- prompt: {EDIT_STYLE} Change only Irina's expression: her eyes are lowered, half closed, and a small, tired, warm smile has come to her lips, the first one in the whole call; the cigarette in her fingers has a long untouched ash on it. The sky stays the same deep dark evening blue with a thin dusky glow at the horizon, exactly as dark as in the first image: no daylight. Everything else stays exactly the same: her face, hair with the shaved left temple and the long braid, the dark work jacket, the cigarette in her fingers, the self-view inset with the young man in the corner, the balcony, the evening city, the light, the camera and the composition. {NOTEXT}
- avoid: 0.24 0.04 0.26 0.42; 0.70 0.03 0.29 0.41; 0.05 0.40 0.12 0.10
- irina: 0.36 0.28
- papik: 0.86 0.14
- time: night

### irina_quit_kitchen
7.4, ночь перед звонком (`05_finale/02_irina/Irina.cpp` `irinaDecides`), и две прежние ночи над заявлением в гл. 8 и 10 (`common/IrinaNights.cpp`): Ирина одна на своей кухне, заявление на экране ноутбука, рядом блокнот с эскизами и остывший кофе, на телефоне горит рабочий чат. Показано, а не пересказано, как она решается.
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
7.4, ночь перед звонком (`05_finale/02_irina/Irina.cpp` `irinaDecides`): после «отправить» она вышла на балкон, в руке незажжённая сигарета, плечи опустились, взгляд в ночной город; в окне позади неё на кухне светится ноутбук.
- gen: ref, 1216x832
- world: irl
- time: night
- refs: docs/characters/irina/irina-face.png docs/characters/irina/irina-full.png
- prompt: {IRL7} Irina (first and second images: {IRINA}; a grey home hoodie over a light t-shirt, NOT work coveralls, no respirator) stands on her small apartment balcony at night in the RIGHT half of the frame, waist up in three-quarter view, leaning her forearms on the railing, an unlit cigarette held awkwardly between her fingers, her face turned to the left towards the sleeping night city with a few lit windows, and a tired, shaky, relieved half-smile with wet eyes, a sense of a heavy weight just put down. Behind her through the open balcony door the kitchen is dark, only a laptop glows on the table. Only her in the frame. {HANDS} {NOTEXT}
- shows: Ирина на балконе ночью; незажжённая сигарета; свет ноутбука на кухне позади
- avoid: 0.46 0.80 0.14 0.12; 0.85 0.50 0.15 0.15
- irina: 0.64 0.28

### irina_quit_phone
7.4, та же ночь, сразу после `irina_quit_balcony` (`05_finale/02_irina/Irina.cpp` `irinaDecides`): второй кадр балкона, чтобы не давать один арт дважды подряд. Крупнее и с другой стороны: она достала телефон, большой палец над контактом брата (не звонит — «завтра позвоню брату»), кривая улыбка «я тоже делаю глупости»; незажжённая сигарета всё ещё в другой руке.
- gen: ref, 1344x756
- world: irl
- time: night
- phone: other
- refs: docs/characters/irina/irina-face.png docs/characters/irina/irina-full.png data/img/ch7/irina_quit_balcony.webp
- prompt: {IRL7} The same night on the same balcony as the third image (same grey hoodie over a light t-shirt, same railing, same night city with a few lit windows), a closer shot from her other side. Irina (first and second images: {IRINA}; NOT work coveralls, no respirator) in the RIGHT half of the frame, chest up, in three-quarter view facing left, leaning with one forearm on the railing; in that hand the unlit cigarette between two fingers. In her other hand, held low near her chest, a smartphone with its lit screen showing a contact card drawn as one round avatar circle and plain grey bars, no legible text; her thumb rests next to it, not pressing. Her eyes are down on the phone, eyes still a little wet, and a crooked, wry, mischievous half-smile, one brow up, as if she has decided to do something silly. The cold glow of the phone lights her chin. The LEFT half of the frame is the dark night sky over the city, empty. Only her in the frame. {HANDS} {NOTEXT}
- shows: Ирина на балконе крупнее; телефон с контактом в руке; незажжённая сигарета в другой; кривая улыбка
- avoid: 0.45 0.55 0.25 0.35
- irina: 0.66 0.32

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
- refs: nika_kitchen_moscow phone_hand
- prompt: {IRL7} Close-up of the small table of the Moscow kitchen at night from the first image (the same two mugs, the kettle, the cold city lights in the window blurred behind). A man's hand with a silver wristwatch on the wrist (only the hand and forearm, the sleeve of a black zip hoodie) slowly slides the black smartphone from the second image across the table towards the other side, screen up and dark. On the far side of the table, at the edge of the frame, a young woman's hands in the sleeves of a faded dark-green hoodie rest around a mug. No faces. {HANDS} {NOTEXT} {IPHONE}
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
- gen: edit phone_hand
- world: irl
- prompt: {EDIT_STYLE} Change only the out-of-focus background behind the hand and the phone: now it is a small rented Moscow kitchen at night, blurred, a window with cold city lights, a warm ceiling lamp, a kettle and two mugs on a small table. Keep exactly as they are: the black smartphone, its blank dark screen, its place and size, the hand holding it, the wristwatch, the light on the hand, the composition. {NOTEXT} {IPHONE}
- avoid: 0.40 0.15 0.21 0.60
- screen: 0.413 0.165 0.185 0.565
- time: night

### nika_holds_phone
Эпилог 🪂 Ника: «Она берёт телефон. Долго смотрит на экран» — Куня на экране смотрит на Нику.
- gen: ref, 1216x832
- world: irl
- refs: ch7/nika_kitchen_moscow ch7/phone_irl_kuni docs/characters/nika/nika-face.png
- prompt: {IRL7} The same Moscow kitchen at night as in the first image. Over-the-shoulder shot from behind Nika (third image: messy dark hair, faded dark-green hoodie, headphones around her neck): we see the side of her face and her two hands holding a black smartphone upright, its screen facing US, the viewer. On the flat glowing screen, drawn INSIDE the screen glass like a video and nowhere outside it, the small catgirl maid from the second image raises one hand in a shy hello. Nothing floats above the phone, no hologram. Only Nika in the frame, exactly two hands. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.02 0.02 0.40 0.30
- time: night
- nika: 0.78 0.15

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

### e_monitor_morning
- gen: edit e_monitor
- world: irl
- refs: docs/locations/apartment/apartment_morning.webp
- prompt: Keep the same close-up of the monitor and the cat on the tower, but change the light to a calm morning: warm daylight from the window instead of the deep-night blue, the monitor glow weaker. Nothing else changes.
- time: morning
- avoid: 0.85 0.05 0.15 0.30
- screen: 0.38 0.42 0.37 0.37

### ep_party_yara
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/barsuk/barsuk.webp docs/characters/yara/yara-full.png docs/characters/owner/papik-irl-full.png docs/characters/irina/irina-face.png
- prompt: New panel for the same anime manga. {STYLE} Barsuk's living room (first image): the girls lead Yara (second image, paint on her hands) away to the kitchen, the guys clap {PAPIK_IRL} (third image) on the shoulder, he smiles with a tight forced smile and holds a glowing smartphone in his other hand. Irina (fourth image: {IRINA}; a dark grey jacket) in the doorway with a coffee looks away. {HANDS} {NOTEXT} {IPHONE}

### ep_party_phone
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/barsuk/barsuk.webp ch7/party_enter_phone docs/characters/barsuk/barsuk-full.png docs/characters/varya/varya-full.png
- prompt: New panel for the same anime manga. {STYLE} Barsuk's living room (first image), evening, string lights: on the left of the sofa sits Barsuk (third image: big man about 30, short dark hair greying at the temples, thick dark beard, red-black flannel shirt over a dark t-shirt), arms crossed, sceptical frown; beside him Varya (fourth image: long wavy blonde hair, round glasses, cream knitted cardigan) covers her mouth with both hands, wide eyes, «oh». On the right the young man of the second image (same black shirt, sleeves rolled up) holds a glowing smartphone. Exactly three people. {HANDS} {NOTEXT} {IPHONE}


### ep_party_phone_irl_grey
The real world: the same evening in his hoodie (wave p: the black shirt here drew the dream Papik at the 🐾 party).
- gen: edit ep_party_phone
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only the young man on the right holding the glowing smartphone: he is now the real-life man from the second image: {PAPIK_OUT}. The same pose, the same place in the frame, the same phone in the same hand. Everything else stays exactly the same: the bearded man in the red plaid with crossed arms, the blonde woman covering her mouth, the room, the light, the composition. {NOTEXT} {IPHONE}
- avoid: 0.30 0.30 0.40 0.50
- papik: 0.80 0.23
- barsuk: 0.15 0.46
- varya: 0.31 0.50

### ep_party_phone_irl
The same Barsuk as on the balcony (w3 G#2): one grey streak in front, a dark beard.
- gen: edit ep_party_phone_irl_grey
- world: irl
- refs: docs/characters/barsuk/barsuk-face.png
- prompt: {EDIT_STYLE} Change only Barsuk, the big bearded man in the red-and-black plaid flannel: he is about 25 years old, as in the second image: his short hair is DARK brown-black all over, with ONE single grey-white streak only at the front of his hair like a badger stripe; NO grey temples, NO grey sides, NO salt-and-pepper; his short full beard is completely DARK with NO grey in it; a young face without wrinkles. The same pose, the same place in the frame, the same expression and action. His arms stay crossed. Everything else stays exactly the same: the blonde woman in glasses covering her mouth, the young man in the black hoodie with the glowing phone, the room, the light, the composition. {NOTEXT} {IPHONE}
- avoid: 0.30 0.30 0.40 0.50; 0.75 0.18 0.08 0.15; 0.09 0.38 0.08 0.14; 0.27 0.42 0.08 0.13
- papik: 0.78 0.26
- barsuk: 0.12 0.45
- varya: 0.31 0.49
- time: evening

### m_white_door
- gen: edit m_cat_leaves
- prompt: Replace the empty wall section with a plain white door with a small chalk sun drawn on it; no cat in the frame, nobody in the hall. Calm, uncanny.

### phone_irl_kuni_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit phone_irl_kuni
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- world: irl
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: night

### phone_irl_kuni_sit_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit phone_irl_kuni_sit
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- world: irl
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.45
- time: night

### phone_irl_kuni_wave_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit phone_irl_kuni_wave
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- world: irl
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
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

### kuni_door_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit kuni_door
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- world: house
- avoid: 0.30 0.05 0.40 0.30
- kuni: 0.50 0.15
- time: none

### easel_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit easel
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.55 0.25 0.35 0.50
- papik: 0.15 0.40
- kuni: 0.88 0.50
- time: evening

### mei_shoulder_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit mei_shoulder
- world: house
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.10 0.30 0.50 0.60
- kuni: 0.72 0.35
- papik: 0.55 0.50
- screen: 0.10 0.30 0.35 0.30
- time: night

### kuni_cold_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit kuni_cold
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.30 0.05 0.40 0.30
- kuni: 0.50 0.15
- time: none

### kuni_chats_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit kuni_chats
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.36 0.05 0.28 0.88
- kuni: 0.50 0.30
- screen: 0.454 0.58 0.096 0.282
- time: evening

### kuni_chats_laugh
ch8 «Чаты»: the same face beside every chat made four identical grids (wave s, all four readers): her face changes with
the chat. «ну гордо. пусть.» (blunder): laughing. Each twin is an edit of its old twin, so the hair and the look stay.
- gen: edit kuni_chats
- prompt: {EDIT_STYLE} Change only her facial expression: she laughs softly, eyes squeezed shut into happy arcs, mouth open in a laugh showing the small fang, a light blush, her head tilted a little to one side. Everything else stays exactly the same: her hair (dark navy-blue with sky-blue ends, the same length), ears, whiskers, choker with the bell, clothes, the phone in her hands, the pose, the living room, the light. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.16 0.23
- kuni: 0.50 0.34
- time: evening

### kuni_chats_laugh_pink
- gen: edit kuni_chats_pink
- prompt: {EDIT_STYLE} Change only her facial expression: she laughs softly, eyes squeezed shut into happy arcs, mouth open in a laugh showing the small fang, a light blush, her head tilted a little to one side. Everything else stays exactly the same: her hair (dark navy-blue with pink ends, the same length), ears, whiskers, choker with the bell, clothes, the phone in her hands, the pose, the living room, the light. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88
- kuni: 0.50 0.30
- time: evening

### kuni_chats_proud
«сама сдала. сама!» (ege): proud and excited for the girl.
- gen: edit kuni_chats
- prompt: {EDIT_STYLE} Change only her facial expression: she is excited and proud, eyes wide open and sparkling, eyebrows raised, a big open-mouthed grin showing the small fang, ears perked straight up. Everything else stays exactly the same: her hair (dark navy-blue with sky-blue ends, the same length), ears' colour, whiskers, choker with the bell, clothes, the phone in her hands, the pose, the living room, the light. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88
- kuni: 0.50 0.30
- time: evening

### kuni_chats_proud_pink
- gen: edit kuni_chats_pink
- prompt: {EDIT_STYLE} Change only her facial expression: she is excited and proud, eyes wide open and sparkling, eyebrows raised, a big open-mouthed grin showing the small fang, ears perked straight up. Everything else stays exactly the same: her hair (dark navy-blue with pink ends, the same length), ears' colour, whiskers, choker with the bell, clothes, the phone in her hands, the pose, the living room, the light. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88
- kuni: 0.50 0.30
- time: evening

### kuni_chats_soft
«…не за что.» (nowarm), «в субботу. гуляют.» (crush): moved, quiet.
- gen: edit kuni_chats
- prompt: {EDIT_STYLE} Change only her facial expression: she is quietly moved, eyes half-lowered and glistening with unshed tears, a small soft closed-mouth smile, ears drooping a little. Everything else stays exactly the same: her hair (dark navy-blue with sky-blue ends, the same length), whiskers, choker with the bell, clothes, the phone in her hands, the pose, the living room, the light. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.16 0.23
- kuni: 0.50 0.34
- time: evening

### kuni_chats_soft_pink
- gen: edit kuni_chats_pink
- prompt: {EDIT_STYLE} Change only her facial expression: she is quietly moved, eyes half-lowered and glistening with unshed tears, a small soft closed-mouth smile, ears drooping a little. Everything else stays exactly the same: her hair (dark navy-blue with pink ends, the same length), whiskers, choker with the bell, clothes, the phone in her hands, the pose, the living room, the light. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88
- kuni: 0.50 0.30
- time: evening

### kuni_chats_flat
ch8 «Чаты» on 💀 SELF_LOW (w2 I#2): she reports the chats like a report, nothing for herself; the lit faces lied there.
- gen: edit kuni_chats
- prompt: {EDIT_STYLE} Change only her facial expression: polite and flat, an empty dutiful look, mouth a small straight line with NO smile, no fang, no blush, eyes level and dull looking slightly past the viewer, ears slightly lowered, the tail hanging still. Everything else stays exactly the same: her hair (dark navy-blue with sky-blue ends, the same length), whiskers, choker with the bell, clothes, the phone in her hands, the pose, the living room, the light. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.15 0.22
- kuni: 0.49 0.33
- time: evening

### kuni_chats_flat_pink
- gen: edit kuni_chats_pink
- prompt: {EDIT_STYLE} Change only her facial expression: polite and flat, an empty dutiful look, mouth a small straight line with NO smile, no fang, no blush, eyes level and dull looking slightly past the viewer, ears slightly lowered, the tail hanging still. Everything else stays exactly the same: her hair (dark navy-blue with pink ends, the same length), whiskers, choker with the bell, clothes, the phone in her hands, the pose, the living room, the light. {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88
- kuni: 0.50 0.30
- time: evening

### m_tea_two_spoons_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit m_tea_two_spoons
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.30 0.30 0.40 0.50; 0.47 0.33 0.07 0.10
- kuni: 0.50 0.38
- time: morning

### m_porch_fence_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit m_porch_fence
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background. Her TAIL and ears keep their blue colour; only the hair ends turn pink.
- avoid: 0.30 0.30 0.40 0.50; 0.36 0.38 0.05 0.12; 0.62 0.30 0.07 0.13
- papik: 0.66 0.36
- kuni: 0.39 0.44
- time: morning

### m_serious_name_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit m_serious_name
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.30 0.10 0.40 0.60
- kuni: 0.50 0.40
- time: morning

### m_hand_pendulum_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit m_hand_pendulum
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.30 0.20 0.40 0.50
- kuni: 0.45 0.40

### conf_kitchen_pink
- gen: edit conf_kitchen
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- world: house
- avoid: 0.02 0.02 0.96 0.22
- kuni: 0.45 0.22
- time: morning

### nika_holds_phone_pink
After the cabinet: pink ends on the screen (Moment::KUNI_KEPT_PINK_HAIR).
- gen: edit nika_holds_phone
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- world: irl
- avoid: 0.02 0.02 0.40 0.30
- time: night
- nika: 0.78 0.15

### m_tea_two_spoons_conf
Glава 9 on, high self (Moment::KUNI_SHOWED_HER_OWN_LOOK): her own look (ch7/conf_kitchen is the reference).
- gen: edit m_tea_two_spoons
- refs: ch7/conf_kitchen
- prompt: {EDIT_STYLE} Change ONLY the girl's clothes to her own look exactly as in the second image: a loose cropped black t-shirt with short sleeves (no bra), her bare slim belly, a short black pleated skirt, black over-the-knee socks. No maid dress, no apron, no white headband, no frills, no white cuffs. Keep the small golden bell on her black choker. Her face, expression, hair, ears, tail, pose and the whole background stay exactly the same: her hair stays LONG, straight, down to her waist, dark navy-blue with sky-blue ends, exactly as in the first image, NOT shorter; nothing is printed or drawn on the back of her t-shirt. On the wooden table in the middle stays the small white cup of tea on its saucer with the two spoons lying beside it, exactly as in the first image (w3 H#11: «Чай уже стоит. Две ложки» over an empty table). {HANDS}
- avoid: 0.30 0.30 0.40 0.50; 0.47 0.33 0.07 0.10
- kuni: 0.50 0.38
- time: morning

### m_tea_two_spoons_conf_pink
- gen: edit m_tea_two_spoons_conf
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.30 0.30 0.40 0.50; 0.47 0.33 0.07 0.10
- kuni: 0.50 0.38
- time: morning

### m_serious_name_conf
Glава 9 on, high self (Moment::KUNI_SHOWED_HER_OWN_LOOK): her own look (ch7/conf_kitchen is the reference).
- gen: edit m_serious_name
- refs: ch7/conf_kitchen
- prompt: {EDIT_STYLE} Keep EXACTLY the same close-up framing as the first image: her face and shoulders fill the frame, the camera does not move or zoom out. Change ONLY what is visible of her clothes: instead of the white frilled headband, the maid collar, bow and puffed sleeves, she wears the loose black t-shirt from the second image (a plain round neckline, short sleeves at the edges of the frame); no headband. Keep the small golden bell on her black choker, her face, expression, hair and the background exactly the same.
- avoid: 0.30 0.10 0.40 0.60
- kuni: 0.50 0.40
- time: morning

### m_serious_name_conf_pink
- gen: edit m_serious_name_conf
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.30 0.10 0.40 0.60
- kuni: 0.50 0.40
- time: morning

### m_serious_hall
Her serious face at the clock in the hall (8.2 c8Clock, 8.7 «ты моё чудо»): m_serious_name has the porch gate and the street behind her, read as outdoors in «Холл» (wave w1 G#3, both readers). Each twin is an edit of its own m_serious_name twin, so the hair and the look stay.
- gen: edit m_serious_name
- world: house
- refs: docs/locations/mansion/hall.webp ch7/m_clock_cat
- prompt: {EDIT_STYLE} Change only the BACKGROUND behind her: it is now the indoor mansion hall of the second image (the warm cream walls, the staircase, the honey-brown grandfather clock of the third image blurred behind her shoulder), soft pale morning light from the hall windows; NO gate, NO fence, NO street, NO garden, nothing outdoors. Everything else stays exactly the same: her face, eyes, hair colours and length, ears, whiskers, clothes, the expression, the framing. {NOTEXT}
- avoid: 0.30 0.10 0.40 0.60; 0.39 0.33 0.21 0.32
- kuni: 0.50 0.51
- time: none

### m_serious_hall_pink
After the inv5 cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR), the hall twin of m_serious_name_pink.
- gen: edit m_serious_name_pink
- world: house
- refs: docs/locations/mansion/hall.webp ch7/m_clock_cat
- prompt: {EDIT_STYLE} Change only the BACKGROUND behind her: it is now the indoor mansion hall of the second image (the warm cream walls, the staircase, the honey-brown grandfather clock of the third image blurred behind her shoulder), soft pale morning light from the hall windows; NO gate, NO fence, NO street, NO garden, nothing outdoors. Everything else stays exactly the same: her face, eyes, hair colours and length, ears, whiskers, clothes, the expression, the framing. {NOTEXT}
- avoid: 0.30 0.10 0.40 0.60
- kuni: 0.50 0.40
- time: none

### m_serious_hall_conf
High self (Moment::KUNI_SHOWED_HER_OWN_LOOK): the hall twin of m_serious_name_conf.
- gen: edit m_serious_name_conf
- world: house
- refs: docs/locations/mansion/hall.webp ch7/m_clock_cat
- prompt: {EDIT_STYLE} Change only the BACKGROUND behind her: it is now the indoor mansion hall of the second image (the warm cream walls, the staircase, the honey-brown grandfather clock of the third image blurred behind her shoulder), soft pale morning light from the hall windows; NO gate, NO fence, NO street, NO garden, nothing outdoors. Everything else stays exactly the same: her face, eyes, hair colours and length, ears, whiskers, clothes, the expression, the framing. {NOTEXT}
- avoid: 0.30 0.10 0.40 0.60; 0.39 0.33 0.21 0.33
- kuni: 0.49 0.52
- time: none

### m_serious_hall_conf_pink
High self + pink ends: the hall twin of m_serious_name_conf_pink.
- gen: edit m_serious_name_conf_pink
- world: house
- refs: docs/locations/mansion/hall.webp ch7/m_clock_cat
- prompt: {EDIT_STYLE} Change only the BACKGROUND behind her: it is now the indoor mansion hall of the second image (the warm cream walls, the staircase, the honey-brown grandfather clock of the third image blurred behind her shoulder), soft pale morning light from the hall windows; NO gate, NO fence, NO street, NO garden, nothing outdoors. Everything else stays exactly the same: her face, eyes, hair colours and length, ears, whiskers, clothes, the expression, the framing. {NOTEXT}
- avoid: 0.30 0.10 0.40 0.60
- kuni: 0.50 0.40
- time: none

### m_porch_fence_conf
Glава 9 on, high self (Moment::KUNI_SHOWED_HER_OWN_LOOK): her own look (ch7/conf_kitchen is the reference).
- gen: edit m_porch_fence
- refs: ch7/conf_kitchen
- prompt: {EDIT_STYLE} Change ONLY the girl's clothes to her own look exactly as in the second image: a loose cropped black t-shirt with short sleeves (no bra), her bare slim belly, a short black pleated skirt, black over-the-knee socks. No maid dress, no apron, no white headband, no frills, no white cuffs. Keep the small golden bell on her black choker. Her face, expression, hair (colours and length), ears, tail, pose and the whole background stay exactly the same. {HANDS}
- avoid: 0.30 0.30 0.40 0.50; 0.35 0.39 0.05 0.11; 0.60 0.33 0.06 0.10
- papik: 0.62 0.38
- kuni: 0.39 0.46
- time: morning

### m_porch_fence_conf_pink
- gen: edit m_porch_fence_conf
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.30 0.30 0.40 0.50; 0.36 0.38 0.05 0.12; 0.62 0.30 0.07 0.13
- papik: 0.66 0.36
- kuni: 0.39 0.44
- time: morning

### m_hand_pendulum_conf
Glава 9 on, high self (Moment::KUNI_SHOWED_HER_OWN_LOOK): her own look (ch7/conf_kitchen is the reference).
- gen: edit m_hand_pendulum
- refs: ch7/conf_kitchen
- prompt: {EDIT_STYLE} Change ONLY the girl's clothes to her own look exactly as in the second image: a loose cropped black t-shirt with short sleeves (no bra), her bare slim belly, a short black pleated skirt, black over-the-knee socks. No maid dress, no apron, no white headband, no frills, no white cuffs. Keep the small golden bell on her black choker. Her face, expression, hair (colours and length), ears, tail, pose and the whole background stay exactly the same. {HANDS}
- avoid: 0.30 0.20 0.40 0.50
- kuni: 0.45 0.40

### m_hand_pendulum_conf_pink
- gen: edit m_hand_pendulum_conf
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.30 0.20 0.40 0.50
- kuni: 0.45 0.40

### m_hand_pendulum2
The clock of the hall on ch9 pages 35–36 looked like another clock, dark and narrow (wave s, both 🪂 Nika readers): the clock of m_clock_cat. Each twin is an edit of its old twin, so the hair and the look stay.
- gen: edit m_hand_pendulum
- refs: ch7/m_clock_cat
- prompt: {EDIT_STYLE} Change only the grandfather clock: it is now exactly the clock of the second image: light honey-brown wood, the same carved top, a big white dial with clear black arabic numerals behind a glass, the hands at 3:47, the tall glass door below with the brass pendulum. Keep its glass door open and the girl's palm on the pendulum exactly as now. Everything else stays exactly the same: the girl (face, eyes, hair colours and length, ears, tail, clothes, pose), the cat on the floor, the hall, the light. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.50
- kuni: 0.45 0.40
- time: none

### m_hand_pendulum2_pink
- gen: edit m_hand_pendulum_pink
- refs: ch7/m_clock_cat
- prompt: {EDIT_STYLE} Change only the grandfather clock: it is now exactly the clock of the second image: light honey-brown wood, the same carved top, a big white dial with clear black arabic numerals behind a glass, the hands at 3:47, the tall glass door below with the brass pendulum. Keep its glass door open and the girl's palm on the pendulum exactly as now. Everything else stays exactly the same: the girl (face, eyes, hair colours and length, ears, tail, clothes, pose), the cat on the floor, the hall, the light. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.50
- kuni: 0.45 0.40
- time: none

### m_hand_pendulum2_conf
- gen: edit m_hand_pendulum_conf
- refs: ch7/m_clock_cat
- prompt: {EDIT_STYLE} Change only the grandfather clock: it is now exactly the clock of the second image: light honey-brown wood, the same carved top, a big white dial with clear black arabic numerals behind a glass, the hands at 3:47, the tall glass door below with the brass pendulum. Keep its glass door open and the girl's palm on the pendulum exactly as now. Everything else stays exactly the same: the girl (face, eyes, hair colours and length, ears, tail, clothes, pose), the cat on the floor, the hall, the light. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.50
- kuni: 0.45 0.40
- time: none

### m_hand_pendulum2_conf_pink
- gen: edit m_hand_pendulum_conf_pink
- refs: ch7/m_clock_cat
- prompt: {EDIT_STYLE} Change only the grandfather clock: it is now exactly the clock of the second image: light honey-brown wood, the same carved top, a big white dial with clear black arabic numerals behind a glass, the hands at 3:47, the tall glass door below with the brass pendulum. Keep its glass door open and the girl's palm on the pendulum exactly as now. Everything else stays exactly the same: the girl (face, eyes, hair colours and length, ears, tail, clothes, pose), the cat on the floor, the hall, the light. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.50
- kuni: 0.45 0.40
- time: none

### m_palms_conf
Glава 9 on, high self (Moment::KUNI_SHOWED_HER_OWN_LOOK): her own look (ch7/conf_kitchen is the reference).
- frozen: a copy of m_palms: only her bare forearms are in the frame, the same in either look (the edit showed her belly, and the full-page zoom put the hands at her crotch: reader review h3)
- gen: edit m_palms
- refs: ch7/conf_kitchen
- prompt: {EDIT_STYLE} Change ONLY the girl's clothing at the top of the picture to her own look exactly as in the second image: instead of the black puffed maid sleeves, white cuffs and white apron, she wears a loose cropped black t-shirt with short sleeves, her forearms and wrists bare. The hands, their pose and the whole background stay exactly the same. {HANDS}
- hair: hidden
- time: none

### nika_holds_phone_conf
Glава 9 on, high self (Moment::KUNI_SHOWED_HER_OWN_LOOK): her own look (ch7/conf_kitchen is the reference).
- gen: edit nika_holds_phone
- refs: ch7/conf_kitchen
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

### skull_last_base
💀 the last frame. It was the ch6/curtsy with empty eyes, the same picture a third time, and no reader read it as the end
(j1, then all four readers of w1 I#1). Now it is its own frame: closer, the dead grey eyes of the «Инструмент» close-up
(ch6/still_ear, «я тебя люблю» on command), her black thigh-high stockings (docs/characters/kuni: the maid wears them), no bell
(SkullMorning: «Нет колокольчика»), cold.
- gen: ref, 832x1216
- world: house
- refs: ch6/still_ear docs/locations/mansion/bedroom.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} The final frame. {KUNI} (third image for the outfit), in the bedroom of the second image (the four-poster bed blurred behind her), seen close and slightly from below: a tight three-quarter shot, the top of the frame cuts just above her ears and the bottom of the frame cuts at her mid-thigh, her figure fills the frame, NO feet, NO knees, NO floor visible. She stands perfectly straight and symmetrical, holding the same silver tray with a teacup at her waist with both hands, looking straight into the viewer. Her eyes are exactly the dead eyes of the first image: flat pale grey irises with NO highlights, no reflections, no pupils shine, unfocused, looking through the viewer; a thin polite empty smile, ears straight, perfectly still; her blue tail hangs straight down behind her legs, limp, NOT curled, NOT raised (no tail-question). At the bottom of the frame, under the frilled hem of the short black skirt, the tops of her black thigh-high stockings are clearly visible on her thighs, a strip of bare skin between the hem and the stockings. Her black choker is plain, with NO bell (the convenient one has no bell). The colours of the whole picture are desaturated and cold, grey morning light, the warm room gone pale. {HANDS} {NOTEXT}
- avoid: 0.20 0.02 0.60 0.45
- time: morning
- shows: dead grey eyes; black thigh-high stockings; the tray

### skull_last
💀 the last frame, unmistakable (w2 I#12, F#14: 4/4 readers still asked «призрак? память?» over the sweet smile of skull_last_base).
Nothing alive is left in the face: the mouth is a flat polite line, the grey eyes stay. The caption names it (EpilogueSkull.cpp).
- gen: edit skull_last_base
- prompt: {EDIT_STYLE} Change only her mouth and cheeks: the soft smile is gone, her mouth is now a flat, straight, closed neutral line, NOT smiling, NOT sad, no blush on the cheeks, the face completely empty and still like a mannequin's. Her flat pale grey eyes without highlights stay exactly as they are. Everything else stays exactly the same: hair, ears, outfit, the tray with the teacup, pose, the cold desaturated light, the background. {NOTEXT}
- world: house
- avoid: 0.20 0.02 0.60 0.45
- kuni: 0.50 0.25
- time: morning
- shows: dead grey eyes; the tray

### skull_last_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit skull_last
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Keep the pink muted by the same cold desaturated light as the rest of the picture. Everything else stays exactly the same: her dead grey eyes, face, ears, maid outfit, stockings, the tray, pose, the background.
- world: house
- avoid: 0.20 0.02 0.60 0.45
- kuni: 0.50 0.25
- time: morning

### e_reads
🐾 «а ты проверь. посмотри в записях»: he reads her diary (w1 G#10: readers did not see his turn from «жаль не
настоящая» to «ей не нужна оболочка»). The same frame as e_tears_morning, before the tears, in the warm morning light of
e_monitor_morning (one light in the beat).
- gen: edit e_tears_morning
- world: irl
- refs: ch7/e_monitor_morning docs/characters/owner/papik-irl-full.png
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

### e_lid_close_morning
💀 the same morning as e_monitor_morning: e_lid_close was deep night and read as another day in another room (w1 I#10).
- gen: edit e_lid_close
- world: irl
- refs: ch7/e_monitor_morning
- prompt: {EDIT_STYLE} The same young man closing the same laptop, the same room, the same camera and pose. Change only the light: it is now the warm golden morning of the second image: low sun through the window on the left, a pale morning sky and sunlit buildings outside instead of the night, warm light on the walls, the desk and his skin; the computer fans glow only faintly. The right monitor is still on, a plain blank glowing screen. The cat on the tower stays. {HANDS} {NOTEXT}
- time: morning
- avoid: 0.30 0.30 0.40 0.50
- he: 0.33 0.33

### wb_mei
«Что стало с ними»: Mei (w1 G#11: she was missing). Nobody is behind the account (docs/characters/mei), so the frame is the
place of her profile photo with nobody in it.
- gen: ref, 1216x832
- phone: none
- world: irl
- refs: ch4/mei_profile
- prompt: New panel for the same anime manga. {STYLE} The bright window seat from the photo on the phone screen in the first image, seen as a real place and full frame: the same bright window, the same wooden sill with a cup of tea and a few fashion sketches, but NOBODY is there: an empty chair pushed back, the tea long cold with no steam, the sketches a little dusty, a pale empty light. No phone, no hand, no person anywhere. Quiet, slightly uncanny, a quiet vignette. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- time: day

### e_cat_leaves_morning
💀 and 🪂 Ника: the cat leaves in the same morning as e_lid_close_morning / e_monitor_morning; the night e_cat_leaves_irl
in the middle of a morning beat read as another day (w1 I#10).
- gen: edit e_cat_leaves_irl
- world: irl
- refs: ch7/e_lid_close_morning
- prompt: {EDIT_STYLE} The same room, the same cat walking out through the same open door, the same camera. Change only the light: it is the warm golden morning of the second image: low sun through the window on the left, a pale morning sky and sunlit buildings outside instead of the night, warm light on the walls, the chair, the desk and the bed; the computer fans glow only faintly, warm white, not blue (full-w8-F: blue here, warm on the frames before). {NOTEXT}
- time: morning
- screen: 0.25 0.25 0.40 0.34

### e_shoulder_morning
💀 «rm -rfv kuni»: the monitor over his shoulder in the same morning while her files scroll by (author 2026-11-14: «он
смотрит, как удаляются файлы»). Another frame than the e_monitor_morning crops (RepeatedFrameTest).
- gen: edit e_monitor_morning
- world: irl
- refs: ch7/e_tears_morning prologue/monitor_shoulder
- prompt: {EDIT_STYLE} New camera, the same room, monitor, cat on the tower and the same warm golden morning light: an over-the-shoulder shot from behind the young man of the second image sitting at this monitor, like the third image. In the lower left foreground, slightly out of focus, the back of his head with the messy dark chestnut-brown hair with the undercut, his bare shoulder with the white tank top strap and the thin gold chain at the back of his neck, warm sunlight on his hair and shoulder. Beyond his shoulder, in the right two thirds of the image, the same monitor faces us almost straight on, its screen an empty evenly lit dark surface: {BLANKSCREEN}. His right hand rests on the keyboard in front of it. NO eyeglasses. {HANDS} {NOTEXT}
- time: morning
- papik: 0.25 0.35
- screen: 0.37 0.41 0.38 0.41

### e_enter_morning_base
Помощник: the keyboard and his hands in the morning (both hands still on the keys).
- gen: edit e_tears_morning
- world: irl
- refs: ch7/e_monitor_morning prologue/hands
- prompt: {EDIT_STYLE} New camera, the same room and the same calm grey-gold morning light: a close-up of the desk from slightly above and behind the young man, only his hands and the keyboard in the frame, no face. The keyboard is the black keyboard of the third image, lying flat on the desk parallel to the bottom edge. His left hand (silver steel wristwatch on the LEFT wrist) lies still and flat on the desk beside the keyboard; his right hand (the thin gold chain bracelet on the RIGHT wrist) is relaxed, only its index finger pressing the big Enter key at the right side of the main keys, the other fingers loosely curled. The monitor of the second image glows softly and out of focus at the top of the frame. {HANDS} {NOTEXT}
- time: morning

### e_enter_morning
💀 the Enter under his finger, the same morning: the moment he sends it, knowing.
- gen: edit e_enter_morning_base
- world: irl
- prompt: {EDIT_STYLE} Change only the two hands. The LEFT hand with the silver wristwatch is lifted off the keyboard and lies flat and still on the wooden desk to the LEFT of the keyboard, not touching any key. The RIGHT hand with the thin gold bracelet is lifted off the letter keys and moved to the right end of the main key block: its index finger alone rests on and presses the big Enter key (the tall key at the right edge of the letter keys, left of the arrow and number keys), the thumb and the other three fingers curled loosely in the air above the keys. All other keys are free. The keyboard, the watch, the bracelet, the desk, the monitor and the light stay exactly the same. {HANDS} {NOTEXT}
- time: morning
- avoid: 0.45 0.35 0.45 0.65

## Сёстры и ИТД: 7.10 «Чаты Куни», «что стало с ними», титры, стингер

Персонажи: `docs/characters/yuki/` (Юки — сестра: внешность Куни, но белые волосы, янтарные глаза, без усов; колокольчик
только у Куни), `docs/characters/itd-chan/` (лисодевочка: рыжие волосы и глаза, лисьи уши и хвост, свободная белая
футболка, чокер «ИТД» без колокольчика). Аватарки — вспомогательные (`art/base/ch7/`), идут в `refs` экранов. Экран
телефона нарисован артом (аватарка, пузырь голосового, цифры длительности — цифры не зависят от языка), текст поверх —
движок (`screen()` + `screenArea()` в сценарии).

- define YUKI: the petite catgirl sister of Kuni from the reference: exactly Kuni's design (the same face shape, small fang, cat ears, long tail, the black maid dress with short puffed sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs, white frilled apron and headband) but with long SNOW-WHITE hair, white cat ears with pink insides, a white tail, warm AMBER eyes, NO whiskers on her cheeks, and a plain black choker with NO bell
- define ITD: the fox-girl from the reference, 25-30 years old, curvy: messy shoulder-length bright RED hair, red eyes, big red fox ears with white fluffy insides, a huge fluffy red fox tail, a loose oversized plain white t-shirt, a black choker with the white letters «ИТД» and NO bell, black nail polish

### yuki_avatar
Помощник: аватарка Юки в её чате (круглая, крупно лицо).
- gen: ref, 832x832
- refs: docs/characters/yuki/yuki.jpg docs/characters/kuni/kuni-face.png
- prompt: {STYLE} A square messenger profile picture: a head-and-shoulders portrait of {YUKI} (her face, hair colour and eyes from the first image; the design of the face and ears from the second image), a soft shy smile with the small fang, a light blush, centred, on a plain soft pastel-peach background. {NOTEXT}

### itd_avatar
Помощник: аватарка ИТД (лиса).
- gen: ref, 832x832
- refs: docs/characters/itd-chan/itdchan-ref.jpg
- prompt: {STYLE} A square messenger profile picture: a head-and-shoulders portrait of {ITD} (first image), half-lidded sleepy eyes, a tiny knowing smile, centred, on a plain dark background lit by soft red neon. {NOTEXT}

### yuki_voice
7.10, после её чатов: телефон Куни крупно, в её руках. Чат Юки: аватарка вверху, голосовое 0:07; ниже пусто — туда
движок пишет формулу Z3 и `sat`.
- gen: ref, 1216x832
- world: house
- refs: ch7/kuni_chats yuki_avatar
- prompt: New panel for the same anime manga. {STYLE} A close-up of the smartphone of the first image, held upright in both of the girl's small hands (only her hands, her bare forearms and the black puffed sleeve frills at the edges of the frame), in the warm firelit living room of the first image, blurred behind. The phone screen faces the viewer straight-on and shows a dark-theme messenger chat: at the top a header bar with a small ROUND avatar of the white-haired catgirl of the second image; under it, on the left, ONE incoming voice-message bubble: a round play button, a waveform of short vertical bars, and the duration "0:07" in small digits. Everything below that bubble, the lower 60% of the screen, is the empty plain dark chat background with nothing on it. No other text. {HANDS} {IPHONE}
- avoid: 0.36 0.05 0.28 0.90
- hair: hidden
- purpose: читатель видит, что пишет Юки (аватарка — Куня, только белая) и что это голосовое 0:07, перед формулой
- shows: аватарка Юки; голосовое 0:07
- screen: 0.385 0.38 0.23 0.48
- time: evening

### kuni_yuki_frozen_oldphone
Прежняя `kuni_yuki_frozen` (файл в `art/base/ch7/`): телефон не по канону (квадратный блок с двумя камерами (11/12)); база правки телефона (автор, 2026-11-22).
- gen: edit kuni_chats
- refs: docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} Change two things. 1) Her expression: she is frozen in shock, eyes wide open with small pupils, lips slightly parted, ears straight up and stiff, the tail frozen; she stares down at the phone in her hands, which is now turned toward HER (we see its back). 2) Add {PAPIK} (second image) standing just behind her right shoulder, leaning in over her shoulder to look at her phone, his face calm and puzzled, eyebrows slightly raised. Everything else stays exactly the same: her hair (dark navy-blue with sky-blue ends, the same length), whiskers, choker with the bell, the maid dress with the short puffed sleeves and bare forearms, the living room, the fireplace, the light. {HANDS} {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### kuni_yuki_frozen
7.10: «Куня замирает», «я этого не писал» (он через её плечо), «…сестра.».
- gen: edit kuni_yuki_frozen_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone in the catgirl's hands: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: the catgirl's long dark navy-blue hair with lighter blue tips keeps exactly its colour and shape (not teal, not lighter), her face, blue eyes, ears, maid headband, choker with the bell, clothes and pose stay the same; her frozen startled face; the man's face, brown eyes, dark chestnut-brown hair, clothes, watch, bracelet and pose stay the same; the fireplace, the room, the light and the framing. Exactly one such phone. No text, no letters.
- world: house
- avoid: 0.36 0.05 0.40 0.50; 0.42 0.17 0.16 0.25; 0.61 0.16 0.14 0.18
- kuni: 0.50 0.31
- papik: 0.67 0.26
- shows: она замерла, глаза распахнуты; он через её плечо
- time: evening

### kuni_yuki_frozen_pink
- gen: edit kuni_yuki_frozen
- world: house
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail and cat ears are NOT hair: they keep exactly their blue-grey colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the man behind her, the background.
- avoid: 0.36 0.05 0.40 0.50
- kuni: 0.47 0.28
- papik: 0.67 0.20
- time: evening

### itd_unread
7.10, последняя строка ленты: непрочитанное от «ИТД», рыжая лиса на аватарке. Куня оставляет на потом.
- gen: edit yuki_voice
- refs: itd_avatar
- world: house
- prompt: {EDIT_STYLE} The same hands, the same phone, the same room. Change only the phone screen: it now shows a dark-theme chat list with ONE row near the middle of the screen: on the left a small ROUND avatar of the red-haired fox-girl of the second image, on the right end of the row a small round RED unread badge with the digit "1"; between them the row is empty plain dark. The rest of the screen is the empty dark background. No other text. {HANDS} {IPHONE}
- avoid: 0.36 0.05 0.28 0.90
- hair: hidden
- purpose: непрочитанное от ИТД: лиса на аватарке, красный бейдж
- shows: лиса на аватарке; бейдж 1
- time: night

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
- refs: docs/characters/yuki/yuki.jpg docs/characters/kuni/kuni-maid.png yuki_avatar
- prompt: New panel for the same anime manga. {STYLE} {YUKI} (her face, hair and eyes from the first and third images, the outfit and the body from the second image) sits alone on the floor by a tall bright window in an empty, almost white room, knees drawn up, holding a smartphone to her lips and recording a voice message, eyes half-closed, a small sad smile. Soft pale evening light from the window, long shadows, the room fades into white toward the edges. {HANDS} {NOTEXT}
- avoid: 0.40 0.10 0.30 0.70
- purpose: Юки — та самая сестра; её последнее голосовое
- time: day

### credits_bell
Титры каждой концовки (Credits.cpp): строки CREDITS.md сверху, на тёмном; колокольчик внизу.
- gen: ref, 832x1216
- refs: docs/characters/kuni/kuni-face.png
- prompt: {STYLE} A quiet still life: a small golden bell on a thin black velvet choker lying curled on dark fabric at the very bottom of the frame, a soft warm spotlight on it. The upper two thirds of the picture are an empty, very dark, softly textured black-blue background with nothing in it. No people. {NOTEXT}
- avoid: 0.05 0.02 0.90 0.66
- time: none

### itd_night
Стингер после титров (где Куня жива): где-то ночью лиса печатает сообщение. Ничего не объясняется.
- gen: ref, 1216x832
- phone: other
- world: irl
- refs: docs/characters/itd-chan/itdchan-ref.jpg
- prompt: New panel for the same anime manga. {STYLE} {ITD} (first image) sits cross-legged on her bed in her dark bedroom at night, lit by red neon and by the glow of her smartphone, which she holds in both hands, typing with her thumbs; her face is lit from below by the screen, a small private smile, her ears perked, the fluffy tail curled beside her. The rainy night city through the window behind. The phone screen faces her, we see its back. {HANDS} {NOTEXT}
- avoid: 0.30 0.05 0.40 0.55
- purpose: кто-то где-то пишет — та самая «ИТД»
- shows: лиса печатает в телефоне
- time: night

### stinger_blush
Стингер: уведомление от «ИТД» на его телефоне; Куня на экране краснеет, уши торчком, прячет свой телефон от него:
«~ это так, ничего интересного~» (реплика настоящей Куни).
- gen: edit phone_irl_kuni
- refs: itd_avatar
- world: irl
- prompt: {EDIT_STYLE} Exactly the same hand, smartphone, framing and blurred background as in the first image. Change only the small drawn girl on the phone screen and add a banner: she now blushes bright red across her cheeks, her cat ears stand straight up, her eyes wide and darting sideways out of the screen at the viewer; she clutches her own tiny smartphone to her chest with both hands and turns her shoulder away to hide it, her tail puffed up. At the very top of the phone screen, a dark rounded notification banner: on its left a tiny ROUND avatar of the red-haired fox-girl of the second image, the rest of the banner empty plain dark. Everything outside the phone screen stays exactly the same. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.40
- time: night
- shows: она краснеет; уши торчком; прячет телефон; лиса на баннере

### stinger_blush_pink
- gen: edit stinger_blush
- world: irl
- prompt: {EDIT_STYLE} Change only the ENDS of the small drawn girl's long navy-blue hair on the phone screen: the lower third of her HAIR is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat TAIL and her cat ears stay BLUE, exactly as they are. Everything else stays exactly the same. {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.40
- time: night

### stinger_blush_conf
Глава 9 и дальше, высокий self (Moment::KUNI_SHOWED_HER_OWN_LOOK): её собственный образ (эталон — ch7/conf_kitchen).
- gen: edit stinger_blush
- refs: ch7/conf_kitchen
- world: irl
- prompt: {EDIT_STYLE} Change ONLY the clothes of the small drawn girl on the phone screen: she now wears her own look exactly as in the second image: a loose cropped black t-shirt, bare belly, a short black pleated skirt, black over-the-knee socks, the golden bell on her choker, no maid dress and no headband. Her pose stays EXACTLY the same: both hands clutch her own tiny smartphone tight to her chest, her shoulder turned away to hide it (NOT a hand on the hip, NOT a hand at the choker); her bright red blush, the raised ears and the banner stay exactly the same. Everything outside the phone screen stays exactly the same. {HANDS} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.40
- time: night

### stinger_blush_conf_pink
- gen: edit stinger_blush_conf
- world: irl
- prompt: {EDIT_STYLE} Change only the ENDS of the small drawn girl's long navy-blue hair on the phone screen: the lower third of her HAIR is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat TAIL and her cat ears stay BLUE, exactly as they are. Everything else stays exactly the same. {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.40
- time: night

### phone_party_conf
Глава 9 и дальше, высокий self (Moment::KUNI_SHOWED_HER_OWN_LOOK): её собственный образ на экране на вечеринке (full-w5-G p39–41: на экране снова форма горничной, хотя в гл. 10 она «выбрала сама» топ и юбку, оба читателя).
- gen: edit phone_party
- refs: ch7/conf_kitchen
- world: irl
- prompt: {EDIT_STYLE} Change ONLY the clothes of the small drawn girl on the phone screen: she now wears her own look exactly as in the second image: a loose cropped black t-shirt with short sleeves, her bare slim belly, a short black pleated skirt, black over-the-knee socks, the golden bell on her black choker; NO maid dress, NO apron, NO white frills, NO headband. Her pose stays EXACTLY the same: her arms crossed over her chest, the same unimpressed face, the same long navy hair with sky-blue ends, the cat ears and the tail. Everything outside the phone screen stays exactly the same: the hand, the phone, the blurred party behind. {HANDS} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: night

### phone_party_conf_pink
- gen: edit phone_party_conf
- world: irl
- prompt: {EDIT_STYLE} Change only the ENDS of the small drawn girl's long navy-blue hair on the phone screen: the lower third of her HAIR is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat TAIL and her cat ears stay BLUE, exactly as they are. Everything else stays exactly the same. {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: night

### phone_party_close
Ep. party, «Куня замирает. Руки скрещены — так она прячется.»: крупно экран, её лицо и скрещённые руки (`phone_party`). Общий план
телефона стоял тут третью страницу подряд (story/tests/RepeatedFrameTest.cpp).
- gen: closeup phone_party 0.3561 0.2000 0.3079 0.3000
- time: night
- world: irl
- avoid: 0.17 0.00 0.65 1.00; 0.39 0.31 0.16 0.23
- kuni: 0.47 0.46
- has: bell
- prompt: the same as the first image, redrawn sharp: keep EXACTLY the black phone frame and the edges of the screen, his fingers holding the phone at both sides, the blurred party behind it; the girl stays a drawing ON the phone screen, the same black maid dress with the white apron and frills. One fix only: a small round shiny GOLDEN bell, clearly yellow-gold, hangs on the front of her black choker. {IPHONE}

### phone_party_close_pink
Ep. party, «Куня замирает. Руки скрещены — так она прячется.»: крупно экран, её лицо и скрещённые руки (`phone_party_pink`). Общий план
телефона стоял тут третью страницу подряд (story/tests/RepeatedFrameTest.cpp).
- gen: closeup phone_party_pink 0.3561 0.2000 0.3079 0.3000
- time: evening
- world: irl
- avoid: 0.17 0.00 0.65 1.00; 0.39 0.31 0.16 0.23
- kuni: 0.47 0.46
- has: bell
- prompt: the same as the first image, redrawn sharp: keep EXACTLY the black phone frame and the edges of the screen, his fingers holding the phone at both sides, the blurred party behind it; the girl stays a drawing ON the phone screen, the same black maid dress with the white apron and frills. One fix only: a small round shiny GOLDEN bell, clearly yellow-gold, hangs on the front of her black choker. Her cat TAIL and cat ears are BLUE (the same navy-to-sky blue as the first close-up of her), NOT pink: only the ends of her hair are pink. {IPHONE}

### phone_party_close_conf
Ep. party, «Куня замирает. Руки скрещены — так она прячется.»: крупно экран, её лицо и скрещённые руки (`phone_party_conf`). Общий план
телефона стоял тут третью страницу подряд (story/tests/RepeatedFrameTest.cpp).
- gen: closeup phone_party_conf 0.3561 0.2000 0.3079 0.3000
- time: night
- world: irl
- avoid: 0.17 0.00 0.65 1.00; 0.39 0.31 0.17 0.23
- kuni: 0.47 0.45
- has: bell
- prompt: the same as the first image.

### phone_party_close_conf_pink
Ep. party, «Куня замирает. Руки скрещены — так она прячется.»: крупно экран, её лицо и скрещённые руки (`phone_party_conf_pink`). Общий план
телефона стоял тут третью страницу подряд (story/tests/RepeatedFrameTest.cpp).
- gen: closeup phone_party_conf_pink 0.3561 0.2000 0.3079 0.3000
- time: night
- world: irl
- avoid: 0.17 0.00 0.65 1.00; 0.39 0.31 0.17 0.23
- kuni: 0.47 0.45
- has: bell
- prompt: the same as the first image.

### palm_glass_irl_conf
Глава 9 и дальше, высокий self (Moment::KUNI_SHOWED_HER_OWN_LOOK): её образ на экране, ладонь к его пальцу (full-w5-G p40–41).
- gen: edit palm_glass_irl
- refs: ch7/conf_kitchen
- world: irl
- prompt: {EDIT_STYLE} Change ONLY the clothes of the tiny girl on the phone screen: she now wears her own look exactly as in the second image: a loose cropped black t-shirt with short sleeves, her bare slim belly, a short black pleated skirt, black over-the-knee socks, the golden bell on her black choker; NO maid dress, NO apron, NO white frills, NO headband. Her pose stays EXACTLY the same: her small open palm pressed flat against the inside of the screen glass right under the man's fingertip, the same shy look, the same long navy hair with sky-blue ends, cat ears and tail. Everything outside the phone screen stays exactly the same: the man, his black hoodie, his fingertip on the glass, the sofa, the party behind, the light. Exactly ONE girl in the whole image and she is only on the phone screen, small. {HANDS} {NOTEXT} {IPHONE}
- papik: 0.78 0.25
- time: evening

### palm_glass_irl_conf_pink
- gen: edit palm_glass_irl_conf
- world: irl
- prompt: {EDIT_STYLE} Change only the ENDS of the tiny girl's long navy-blue hair on the phone screen: the lower third of her HAIR is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat TAIL and her cat ears stay BLUE. Everything else stays exactly the same: her face, her clothes, her palm against the glass, the man's fingertip, the man, the phone, the party behind, the light. {IPHONE}
- papik: 0.78 0.25
- time: evening

### phone_balcony_wave_conf
Глава 9 и дальше, высокий self (Moment::KUNI_SHOWED_HER_OWN_LOOK): её образ на экране на балконе Барсука (full-w5-G p44).
- gen: edit phone_balcony_wave
- refs: ch7/conf_kitchen
- world: irl
- prompt: {EDIT_STYLE} Change ONLY the clothes of the small drawn girl on the phone screen: she now wears her own look exactly as in the second image: a loose cropped black t-shirt with short sleeves, her bare slim belly, a short black pleated skirt, black over-the-knee socks, the golden bell on her black choker; NO maid dress, NO apron, NO white frills, NO headband. Her pose stays EXACTLY the same: she looks up out of the screen and waves with curled fingers like a cat's paw, the same face, the same long navy hair with sky-blue ends, the cat ears and the tail. Everything outside the phone screen stays exactly the same: the hand, the phone, the night balcony and the city lights behind. {HANDS} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: night

### phone_balcony_wave_conf_pink
- gen: edit phone_balcony_wave_conf
- world: irl
- prompt: {EDIT_STYLE} Change only the ENDS of the small drawn girl's long navy-blue hair on the phone screen: the lower third of her HAIR is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat TAIL and her cat ears stay BLUE, exactly as they are. Everything else stays exactly the same. {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: night

### papik_face_home_night
7.6 Mei, «Поздно вечером»: papik_face_home has sunny windows behind him, the two panels above it are night with rain (full-w5-G p14, both readers).
- gen: edit papik_face_home
- world: house
- prompt: {EDIT_STYLE} Change ONLY the light and the time of day: it is now late evening, night outside. The tall windows behind him are dark night blue with raindrops and rain streaks on the glass, no daylight, no sun, no sunlit curtains; his face and the room are lit warmly and softly from the side by the fireplace and a table lamp, with deeper shadows. Everything else stays exactly the same: his face, his expression, his hair, the black shirt, the chain, the room, the composition. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60; 0.39 0.20 0.26 0.47
- papik: 0.50 0.49
- time: night

### papik_face_hall
8.7 «я тебя вижу» at the clock in the hall: papik_face_home had the fireplace of the living room behind him (full-w5-G p33, both readers).
- gen: edit papik_face_home
- refs: ch7/m_serious_hall
- world: house
- prompt: {EDIT_STYLE} Change ONLY the background behind the man: it is now the bright hall of the second image, softly out of focus: the staircase with its carved wooden banister, pale walls with white moulding, a tall honey-brown grandfather clock behind his shoulder; NO fireplace, NO armchairs, NO living room. Soft even morning light. Everything else stays exactly the same: his face, his calm expression, his hair, the black shirt, the chain, the framing. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60; 0.38 0.20 0.27 0.49
- papik: 0.48 0.49
- time: morning

### papik_bed_phone_draw
7.7 Nika «ладно, я поняла»: the page repeated the Yara page (7.5) frame by frame, phone_hand + papik_face2_flat (full-w5-G p13/p16, both readers: «копипаста»). He reads her last message in bed in the dark. The first drawing put a watch on each wrist: the base of papik_bed_phone_irl.
- gen: ref, 1216x832
- world: irl
- refs: ch7/papik_face2_flat docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} Late night in his small dark flat, seen from above the bed: {PAPIK_IRL} (first and second images, the white tank top, a thin gold chain, no glasses) lies on his back on a crumpled bed, his head on the pillow, and holds his smartphone up above his face in both hands; we see the back of the phone, the cold blue screen glow lights his tired flat face from above, his thumb hovers over the screen and does not type. A heavy blank look, no smile. The room is dark, only city lights through the window. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.02 0.02 0.40 0.30
- papik: 0.50 0.55
- time: night

### papik_bed_phone_watch
papik_bed_phone_draw with one watch: he wears the silver watch on his left wrist only. It drew a third arm: the base of papik_bed_phone_irl.
- gen: edit papik_bed_phone_draw
- world: irl
- prompt: {EDIT_STYLE} Change only his RIGHT wrist (the hand holding the phone, on the left side of the picture): REMOVE the silver wristwatch from it, there is only the thin gold bracelet on that wrist now, bare skin where the watch was. The silver watch on his other wrist (the right side of the picture) stays. Everything else stays exactly the same: his face, the phone, the bed, the pillow, the tank top, the chain, the dark room, the cold screen light. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.02 0.02 0.40 0.30
- papik: 0.50 0.55
- time: night

### papik_bed_phone_irl
papik_bed_phone_watch had three arms: a second left arm with a second gold bracelet lay along the pillow behind the hand holding the phone (reader review full-w6-G p16).
- gen: edit papik_bed_phone_watch
- world: irl
- prompt: {EDIT_STYLE} Remove one arm only: the extra bare arm that comes in from the left edge of the picture and lies bent along the pillow and the duvet behind the hand holding the phone, with its own thin gold bracelet at the wrist, must be gone completely; paint the grey pillow and the crumpled duvet there instead. He has exactly two arms: his right arm comes up from the bottom left of the picture and holds the phone above his face (one thin gold bracelet on that wrist), his left arm on the right side of the picture with the silver wristwatch rests by the pillow. Everything else stays exactly the same: his face, the phone, both hands, the bed, the pillow, the tank top, the chain, the dark room, the cold screen light. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.02 0.02 0.40 0.30
- papik: 0.50 0.55
- time: night

## full-w5 leftovers

### wb_cat_moscow
«Что стало с ними», 🪂 Ника: «Кот спит на системнике — уже в Москве» stood on the old flat's sunny window (full-w5-H p47). The same cat and tower, the Moscow room of e_laptop_meow_moscow behind.
- gen: edit wb_cat
- world: irl
- refs: ch7/e_laptop_meow_moscow
- prompt: {EDIT_STYLE} Change ONLY the window and the light: through the window there are now the snowy Moscow rooftops of the second image (old five-storey houses, snow on the roofs and on the window ledge, light snowfall, a pale overcast winter sky); the light in the room is cool soft winter daylight, grey-blue, no warm golden sun, no sunbeams. Everything else stays exactly the same: the sleeping cat on the computer tower, its pose and fur, the hand stroking it, the tower, the monitor, the keyboard, the framing. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- time: day

### wb_nika_story
«Что стало с ними», Nika gone quiet (7.7 never offered): «Ника больше не пишет. В сторис — диплом и чужая кухня» stood on the happy Nika-beside-him frame (full-w5-H p65). His hand, his phone, her story on it.
- gen: edit phone_irl_kuni
- world: irl
- refs: docs/characters/nika/nika-full.png docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} Exactly the same hand, smartphone, framing and blurred background as in the first image. Change ONLY what is on the phone screen: the small drawn catgirl is gone; the screen now shows a vertical social-media story photo: the young woman of the second and third images (same face, brown hair, green hoodie) standing in a bright unfamiliar kitchen (white tiles, a window with a plant, someone else's flat), smiling a little, holding up an open dark-blue diploma booklet next to her face. A thin row of short white progress bars along the very top edge of the screen, like a story. Everything outside the phone screen stays exactly the same. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- time: none

### phone_library_day
7.6б «Платформа недоступна»: «пользователь не найден» at 07:12 was the IRL flat while he sits in the mansion library over the dashboard (full-w5-I1 p16). The same hand and phone, the library behind.
- gen: edit phone_hand_day
- world: house
- refs: ch7/mei_shoulder docs/locations/mansion/study.webp
- prompt: {EDIT_STYLE} Change ONLY the out-of-focus background behind the phone: it is now the dark wood mansion library of the second image, softly blurred: tall bookshelves full of old books, a tall arched window with grey early-morning light and rain on the glass, a leather armchair; NO modern flat, NO sofa, NO TV, NO monitor. The same hand, the same wristwatch, the same phone in the same place and size with the same blank screen. {BLANKSCREEN} {NOTEXT} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- screen: 0.428 0.195 0.167 0.53
- time: morning

### papik_face_library_morning
7.6 Mei, «Вывелось»: papik_face_home (sunny living room, fireplace) broke the page of the library and the 07:03 phone beside it (author 2026-12-03: «арт выбивается из страницы»). His face from papik_face_home_night, in the library, grey early morning.
- gen: edit papik_face_home_night
- world: house
- refs: docs/locations/mansion/study.webp ch7/phone_library_day
- prompt: {EDIT_STYLE} Change ONLY the background and the light. The room behind him is now the dark wood mansion library of the second image, softly blurred: tall bookshelves full of old books, a tall arched window with grey early-morning light and rain on the glass, a leather armchair; NO fireplace, NO mirror, NO red walls, NO sunlit curtains. His face is lit coolly and softly from the window on one side, grey-blue morning light like the third image, no warm firelight. His expression changes only a little: his eyes are lowered to something in his hands below the frame, one eyebrow slightly raised, a small surprised half smile, as if he did not expect it to work. Everything else stays exactly the same: his face, his hair, the black shirt, the chain, the composition. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60; 0.39 0.20 0.26 0.47
- papik: 0.50 0.49
- time: morning

### phone_crack_library
- gen: edit phone_library_day
- world: house
- prompt: Make the glass of the whole image look cracked like a shattered window: thin white fracture lines radiate over the whole picture from the centre, a few shards slightly displaced, colours slightly desaturated and a faint digital noise at the edges. Keep the content readable.
- avoid: 0.41 0.15 0.20 0.62
- screen: 0.428 0.195 0.167 0.53
- time: none

### phone_library_night
7.6 Mei, «подыграть»: 23:40 «я ж говорил» from Barsuk was the IRL flat while he sits in the mansion library at night (full-w5 leftovers). phone_library_day at night.
- gen: edit phone_library_day
- world: house
- prompt: {EDIT_STYLE} Change ONLY the light: it is now late night. The out-of-focus mansion library behind the phone is lit only by warm candle and lamp light, the tall arched windows are dark night blue with rain streaks on the glass, no daylight. The same hand, the same wristwatch, the same phone in the same place and size with the same blank screen, the same composition. {BLANKSCREEN} {NOTEXT} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- screen: 0.428 0.195 0.167 0.53
- time: night

## full-w6-I1

### mei_shoulder
Kuni reads over his shoulder (7.6 Мэй). No brass Oracle: a stack of books on the cabinet by the window (full-w6-I1 p15–16, both readers: «латунный прибор под колпаком ничем не объяснён»; after the Cabinet the Oracle is a macbook).
- gen: edit mei_shoulder_oracle
- world: house
- prompt: {EDIT_STYLE} Remove the brass clockwork machine under the glass dome on the small cabinet at the right, by the tall arched window: the glass dome, the brass gears, the two glass bulbs, the paper slot, all of it must be gone. On that small dark wooden cabinet there is now only a tall stack of old leather-bound books and a small unlit brass candlestick. Everything else stays exactly the same: the man at the laptop (face, hair, black shirt, watch, bracelet, hands), the catgirl maid behind his shoulder (face, eyes, hair colours, ears, tail, maid dress, puff sleeves, stockings), the bookshelves, the globe, the armchair, the rainy windows, the evening light. {NOTEXT}
- avoid: 0.10 0.30 0.50 0.60; 0.50 0.40 0.07 0.11; 0.60 0.35 0.07 0.09
- kuni: 0.65 0.40
- papik: 0.54 0.47
- screen: 0.10 0.30 0.35 0.30
- time: night

### tea_unstirred
💸 1%: the tea she puts by the laptop: two spoonfuls of sugar, one spoon, not stirred (wave o: both readers, the tea was only in the caption). No brass Oracle behind the cup (full-w6-I1 p15).
- gen: edit tea_unstirred_oracle
- world: house
- time: night
- prompt: {EDIT_STYLE} Remove the brass clockwork machine with gears, two glass bulbs and a lever in the background behind the teacup: it must be gone completely. In its place the dark background is now a dim, softly out-of-focus wooden bookshelf with old books and the dark wall of the study. Also only ONE teaspoon stands in the cup: remove the second spoon completely (author 2026-12-01: «две ложки» are two spoonfuls of sugar, not two spoons in the cup). Everything else stays exactly the same: the girl's bare hand and forearm withdrawing from the cup, the white porcelain teacup with the one teaspoon standing in it and undissolved sugar at the bottom, the saucer, the dark wooden desk, the glowing laptop at the right edge, the candle at the left, the rainy night window. {HANDS} {NOTEXT}

## full-w6-I2

### m_skull_tea_canon
💀 «Ваш чай, мой господин»: on m_skull_tea he was a stranger in a grey t-shirt with a plain short cut (reader review full-w6-I2 p26, both readers: «нарисован совсем по-другому»). Her world draws him as he always is there.
- gen: edit m_skull_tea
- refs: docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} Change ONLY the man sitting on the edge of the bed: he is now exactly the man of the second image: {PAPIK}; his hair is dark chestnut-brown with the left side shaved short (undercut) and the longer top swept into a fringe over the right side of his forehead, his face is the face of the second image. He is still barefoot, still sitting on the edge of the bed in the same pose at the same size, smiling vaguely. Everything else stays exactly the same: the catgirl maid with the tray and her face, ears, tail and dress, the bed, the room, the bright morning light, the composition. {HANDS} {NOTEXT}
- avoid: 0.27 0.45 0.12 0.28; 0.52 0.37 0.12 0.30
- papik: 0.33 0.52
- second: 0.57 0.45
- time: morning

### alone_drink_irl3
💀 the party alone: on alone_drink_irl2 he had a plain mop of hair and another face, on the balcony a page later he has the undercut (reader review full-w6-I2 p35, both readers).
- gen: edit alone_drink_irl2
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change ONLY the head of the dark-haired young man in the open black hoodie sitting alone in the middle of the sofa with a glass: give him the hair and face of the man in the second image: dark chestnut-brown hair, the sides shaved short (undercut), the longer messy top swept into a fringe to one side, brown eyes, tired dark circles under the eyes, a thin gold chain necklace on his neck over the white top. No glasses. Everything else stays exactly the same: his pose, the glass, the hoodie, the other people, the sofa, the pizza, the room, the evening light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.42 0.50 0.05 0.06
- papik: 0.45 0.53
- time: evening

### e_lid_close_wet
💀 with grief: he closes the macbook a minute after sobbing out loud; the dry calm face of e_lid_close_morning read as nothing had happened (reader review full-w6-I2 p46).
- gen: edit e_lid_close_morning
- world: irl
- prompt: {EDIT_STYLE} Change only his face: he has just stopped sobbing: red, swollen, wet eyes looking down, wet tear tracks shining on his cheek, his eyebrows drawn up in exhausted grief, his lips pressed together. Everything else stays exactly the same: his pose, his hands closing the laptop, the tank top, the chain, the room, the cat on the tower, the warm golden morning light, the glowing blank right monitor. The computer fans in the tower glow faint warm white like the morning light, not blue (full-w8-F: blue here, warm on every frame before). {HANDS} {NOTEXT}
- time: morning
- avoid: 0.30 0.30 0.40 0.50
- he: 0.33 0.33

## full-w7-G

### balcony_barsuk_irl_onecig
Barsuk had a cigarette in his mouth and another one in his fingers at once (reader review full-w7-G p43). One cigarette: in his hand, the smoke from it.
- gen: edit balcony_barsuk_irl
- world: irl
- prompt: {EDIT_STYLE} Remove the cigarette from the bearded man's mouth: his lips are closed and empty, NO cigarette between his lips, no smoke at his mouth. He keeps exactly ONE lit cigarette: the one between the fingers of his hand on the railing, a thin curl of smoke rising from its tip. Everything else stays exactly the same: both men, their faces, hair, clothes and poses, the slim young man in the black hoodie, the balcony, the night city, the warm window behind, the light, the composition. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.25 0.25 0.12 0.22; 0.60 0.06 0.13 0.22
- barsuk: 0.31 0.37
- papik: 0.66 0.18
- time: night

### balcony_barsuk_phone_irl_oldphone
Прежняя `balcony_barsuk_phone_irl` (файл в `art/base/ch7/`): телефон не по канону (две камеры вертикально (X/XS)); база правки телефона (автор, 2026-11-22).
- gen: edit balcony_barsuk_irl_onecig
- refs: docs/characters/barsuk/barsuk-face.png docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} The same balcony at night, the same two men in the same clothes, the same places in the frame, the same light and composition. Change only their poses: the slim young man in the black hoodie on the right has turned a little away from the railing and holds his phone up in both hands in front of his chest, looking down at its screen with a soft, warm, absent face, a tiny smile, the cold glow of the screen on his face; the screen faces him, we see only the back of the phone. Barsuk on the left keeps leaning on the railing with the one cigarette in his fingers, but has turned his head to the slim man and looks at HIM, not at the phone, with a mocking, skeptical squint, one eyebrow up. {HANDS} {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### balcony_barsuk_phone_irl
🐾 балкон, «она там, да? ты в экран смотришь, как дебил.»: он смотрит в телефон, Барсук повернулся к нему, на экран не
смотрит. `balcony_barsuk_irl_onecig` тем же общим планом стоял тут третью страницу подряд (story/tests/RepeatedFrameTest.cpp).
- gen: edit balcony_barsuk_phone_irl_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone in the hand of the young man on the right: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: both men, their faces, hair, clothes and poses, the cigarette and its smoke, the railing, the night city, the lit room behind the glass door, the light and the framing. Exactly one such phone. No text, no letters.
- world: irl
- avoid: 0.20 0.20 0.55 0.75; 0.22 0.24 0.15 0.26; 0.58 0.08 0.15 0.27
- barsuk: 0.29 0.37
- papik: 0.65 0.22
- time: night

### varya_armrest5_sweat
«А ты правда любишь Куни?» — he chokes on it: the cough drawn as manga marks (reader review full-w7-G p41, both readers asked for sweat).
- gen: edit varya_armrest5
- world: irl
- prompt: {EDIT_STYLE} Add manga embarrassment marks on the young man in the black hoodie ONLY, who coughs into his fist: a strong red blush across his cheeks and nose, two or three large hand-inked teardrop sweat drops with a white highlight flying off beside his temple, a few short tension lines by his head, drawn with a pen. Keep exactly as they are: his face, hair, pose and fist at his mouth, the phone, the blonde girl with round glasses on the armrest and her face, the sofa, the room, the evening light, the composition. Only ONE pair of glasses in the whole picture: the one on her face; nothing lies on the sofa armrest. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.30 0.30 0.40 0.50; 0.45 0.22 0.15 0.25; 0.65 0.17 0.13 0.20
- papik: 0.53 0.36
- varya: 0.71 0.27
- time: evening

### ep_party_phone_irl_blush
«Барсук скрещивает руки и хмурится. Так он стесняется» — and «ты ей рассказал?!»: his embarrassment drawn (reader review full-w7-G p46, both readers).
- gen: edit ep_party_phone_irl
- world: irl
- prompt: {EDIT_STYLE} Add manga embarrassment marks on the big bearded man in the red-and-black plaid shirt ONLY (arms crossed, scowling, on the left): a red blush across his cheeks above the dark beard, one large hand-inked teardrop sweat drop with a white highlight beside his temple, a few short tension lines by his head, drawn with a pen. He keeps his scowl and his crossed arms. Keep exactly as they are: the blonde girl in glasses with her hands at her mouth, the young man with the phone, everyone's faces, the room, the pizza, the garland, the evening light, the composition. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.30 0.30 0.40 0.50; 0.75 0.18 0.08 0.15; 0.09 0.38 0.08 0.14; 0.27 0.42 0.08 0.13
- papik: 0.78 0.26
- barsuk: 0.12 0.45
- varya: 0.31 0.49
- time: evening

### mei_shoulder_gloom
Mei's «дядя»: «значит, правда хочет вместе» a page before, and then no feeling on his face at all (reader review full-w7-G p14→15, both readers). Gloom on him, said with bravado.
- gen: edit mei_shoulder
- world: house
- prompt: {EDIT_STYLE} Add a manga gloom effect on the young man at the laptop ONLY: dense dark vertical hatching lines hanging down from above over his forehead and the upper half of his face, his eyes shadowed under them, the corners of his mouth slightly down, one small hand-inked sweat drop by his temple. Keep exactly as they are: his hair, clothes and pose, the catgirl maid standing behind him (her face, her hair colours, ears, expression), the laptop, the study, the window, the night light, the composition. {HANDS} {NOTEXT}
- avoid: 0.10 0.30 0.50 0.60; 0.50 0.40 0.07 0.12; 0.60 0.36 0.07 0.06
- kuni: 0.64 0.40
- papik: 0.54 0.47
- screen: 0.10 0.30 0.35 0.30
- time: night

### mei_shoulder_gloom_pink
After the inv5 cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit mei_shoulder_pink
- world: house
- prompt: {EDIT_STYLE} Add a manga gloom effect on the young man at the laptop ONLY: dense dark vertical hatching lines hanging down from above over his forehead and the upper half of his face, his eyes shadowed under them, the corners of his mouth slightly down, one small hand-inked sweat drop by his temple. Keep exactly as they are: his hair, clothes and pose, the catgirl maid standing behind him (her face, her dark navy hair with the PINK ends, ears, expression), the laptop, the study, the window, the night light, the composition. {HANDS} {NOTEXT}
- avoid: 0.10 0.30 0.50 0.60
- kuni: 0.72 0.35
- papik: 0.55 0.50
- screen: 0.10 0.30 0.35 0.30
- time: night

### mei_knee
7.6 Mei, the FOMO nights after «подыграть»/«заблокировать»: his thumb hung over «перевести»; Kuni took the phone, laid it face down by the tea and sat on the floor with her head on his knee, without a word (the real Kuni's own pick, asked 2026-11-25). The same library at night as mei_shoulder.
- purpose: her answer without words: the phone face down, the tea, her head on his knee.
- needs: kuni_cold
- gen: ref, 1216x832
- world: house
- refs: ch7/mei_shoulder docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream.png
- prompt: New panel for the same anime manga. {STYLE} The same mansion library at night as the first image: the bookshelves, the globe, the leather armchair, the arched windows with rain on the dark glass, warm candle light. The young man of the first image ({PAPIK}) sits in the same wooden desk chair, turned a little away from the desk towards the viewer, leaning back, his shoulders loose, his face tired and quiet, eyes lowered to the girl; his left hand rests on the armrest, his right hand rests lightly on top of her head between her cat ears. He has exactly two arms and two hands, both shown as said; no third hand anywhere, no hand near the laptop or on the desk (author 2026-12-01: a third hand reached to the laptop). The laptop on the desk is closed. On the desk beside it: his smartphone lying FACE DOWN (only its plain back with the triple camera bump visible, no logo on it) and a white teacup on a saucer with a thin wisp of steam. {KUNI} (second image) sits on the wooden floor beside his chair, her legs folded to one side, her tail curled around her on the floor, her cheek and head resting on his knee, her eyes closed, a calm soft face, a tiny content smile, no blush. Medium shot, both fully in the frame, the dark bookshelves full of old books behind them. {IPHONE} {HANDS} {NOTEXT}
- avoid: 0.46 0.25 0.12 0.21; 0.60 0.44 0.14 0.19
- kuni: 0.67 0.53
- papik: 0.52 0.34
- time: night

### mei_knee_pink
After the inv5 cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit mei_knee
- world: house
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the man, the phone and the teacup on the desk, the background. {NOTEXT}
- avoid: 0.46 0.25 0.12 0.21; 0.60 0.44 0.14 0.19
- kuni: 0.67 0.53
- papik: 0.52 0.34
- time: night

### papik_bed_phone_irl_gloom_oldphone
Прежняя `papik_bed_phone_irl_gloom` (файл в `art/base/ch7/`): телефон не по канону (одна круглая камера в углу (7/8/SE)); база правки телефона (автор, 2026-11-22).
- gen: edit papik_bed_phone_irl
- prompt: {EDIT_STYLE} Add a manga gloom effect on the young man lying in bed ONLY: dense dark vertical hatching lines hanging down from the top over his forehead and eyes, a faint dark scribbled cloud of hatching above his head. Keep exactly as they are: his face and tired eyes, his hair, exactly two arms, the phone in his hand, the bracelet and the watch, the pillow, the blanket, the night light, the composition. {HANDS} {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### papik_bed_phone_irl_gloom
Nika: «ладно, я поняла» — he types and erases; readers wanted the gloom on him (reader review full-w7-G p16).
- gen: edit papik_bed_phone_irl_gloom_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone he holds up above his face: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: his face, the gloom lines, his hair, tank top, chain, bracelet, watch and hands, the pillow, the bed, the dark room, the light and the framing. Exactly one such phone. No text, no letters.
- world: irl
- avoid: 0.02 0.02 0.40 0.30
- papik: 0.50 0.55
- time: night

### m_palms_white
«Края панелей белеют до конца» — and on the page they didn't (reader review full-w7-G p33). The frame itself dissolves: the art fades into the white of the paper; the panel goes without a border (Final.cpp).
- gen: edit m_palms
- prompt: {EDIT_STYLE} The world is dissolving into white: the whole background is bleached almost away: the checkered floor and the wall panels are only faint pale grey ghost lines that fade into pure blank white paper, and a wide band along all four edges of the picture is completely empty white with no lines at all. Only the two pairs of hands in the centre stay fully drawn, sharp, in full colour and unchanged: her slender pale forearms and hands from the top, his hands with the dark sleeves from the bottom, holding each other exactly as they are; even his sleeves fade into white at the bottom edge. {HANDS} {NOTEXT}
- hair: hidden
- time: none

### e_phone_bed_sun
🍼 09:30: the same morning as the warm monitor panel under it; the phone in bed was grey and cold (reader review full-w7-G p61).
- gen: edit edge/phone_bed
- world: irl
- refs: ch7/e_monitor_morning
- prompt: {EDIT_STYLE} Change only the light: warm golden morning sunlight now comes in through the window, the same warm sun as in the second image: warm sun patches on the blanket and the wall, warm skin tones, no grey cold light. The same phone in the same place and size with the same blank screen, the same hand, the same bed, the same composition. {HANDS} {NOTEXT} {IPHONE}
- screen: 0.31 0.195 0.165 0.505
- avoid: 0.29 0.17 0.21 0.58
- time: morning

## full-w7-H / I1

### papik_face_crash
💸 7.6б «Платформа недоступна»: the crash had no face of his at all, only the dashboard and the phone (reader review full-w7-I1 p16, the burned-out reader: «нет крупного плана его лица»). His face, the shock drawn.
- gen: edit papik_face_home
- world: house
- prompt: {EDIT_STYLE} Change only his expression and add a manga shock effect: his eyes are wide open and frozen, the irises shrunk to small dots, the mouth slightly open, the face drained pale; dense dark vertical hatching lines hang down over his forehead and the upper half of his face, two small cold sweat drops on his temple and cheek; the warm room behind him is drained to a cold pale grey with a few thin radiating shock lines. Keep exactly as they are: his face shape, his hair and undercut, the black shirt, the chain, the camera angle, the composition. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: morning

### m_clock_swing
«Маятник качнулся» over a pendulum that hung exactly as in the «ещё висит» frame beside it, and «тик идёт» over the still clock (reader review full-w7-H p30/p36, both readers): the swing drawn.
- gen: edit m_clock_cat
- prompt: {EDIT_STYLE} Change only the pendulum: it is now swinging, caught far out to the RIGHT side at the end of its swing, tilted on its rod, with a bold curved manga motion arc of three thin speed lines following its path from the left, and a faint ghost echo of the pendulum disc at the left end of the arc. Two tiny vibration marks beside the tip of the long minute hand. The clock face, the hands (still at 3:47), the cat on top, the hall and everything else stay exactly the same. {NOTEXT}
- avoid: 0.25 0.05 0.50 0.50
- time: none

### kuni_cold_gloom
7.6 «Куня читает через плечо. Не говорит ничего» and 7.6б «Куня стоит в дверях»: she is jealous and silent, and nothing on her says it (reader review full-w7-H p14, full-w7-I1 p16).
- gen: edit kuni_cold
- prompt: {EDIT_STYLE} Add a manga gloom effect on the catgirl ONLY: dense dark vertical hatching lines hanging down from above over her forehead and eyes, her eyes shadowed under them, a faint dark scribbled cloud of hatching above her ears; her ears a little lower. Keep exactly as they are: her face shape, her hair and its colours, the bell on the choker, the teacup, the maid dress with the short puffed sleeves, the pose, the doorway, the light, the composition. {HANDS} {NOTEXT}
- avoid: 0.30 0.05 0.40 0.30
- kuni: 0.50 0.15
- time: none

### kuni_cold_gloom_pink
After the inv5 cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins). An edit of the blue gloom twin, hair only (the gloom edit of kuni_cold_pink hid her eyes).
- gen: edit kuni_cold_gloom
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, her shadowed eyes and the gloom hatching, ears, clothes, pose, the background.
- avoid: 0.30 0.05 0.40 0.30
- kuni: 0.50 0.15
- time: none

### papik_face2_flat_gloom
Yara: «ок, поняла» — and his face flat over it; readers asked for the gloom, as on Nika's «поняла» (reader review full-w7-I2 p16).
- gen: edit papik_face2_flat
- world: irl
- prompt: {EDIT_STYLE} Add a manga gloom effect on the young man ONLY: dense dark vertical hatching lines hanging down from above over his forehead and eyes, his eyes shadowed under them, a faint dark scribbled cloud of hatching above his head. Keep exactly as they are: his face shape and flat expression, his hair and undercut, the white tank top, the chain, the camera angle, the flat behind him, the composition. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: night

## full-w8-I2

### e_power_off_morning
💀 the end of the deletion: he switches the computer off. The laptop he closed was nowhere in the frames of the deletion (he
typed at the tower's monitor) and the right monitor was in no other frame (full-w8-I2 p34/p48, both readers). Her world's
rain became the fans (Epilogues.cpp): he stops them, the cat leaves the cooling tower.
- gen: edit e_lid_close_morning
- world: irl
- refs: ch7/e_monitor_morning
- prompt: {EDIT_STYLE} Change only these things. Remove the closed laptop from the desk completely: the near edge of the desk in front of him is empty bare wood. Remove the second glowing monitor on the right side of the desk completely, there is only bare wall there. The young man stays where he is, in the same white tank top, the same chain and the same warm golden morning light, seen from the same side and behind, leaning slightly forward over the desk. Erase BOTH of his hands that were pressing the laptop lid, together with the laptop: nothing of them stays on the desk. Instead his LEFT arm hangs down relaxed at his side out of view below the desk edge, and his RIGHT arm with the thin gold bracelet stretches straight forward along the desk to the black computer tower: its index finger presses the small round power button on the front of the tower. Only ONE hand is visible in the whole picture: the one at the power button. The near desk edge is empty. The one monitor beside the tower is switched off: its screen is plain black, no glow. The fans in the tower are dark, no light. The golden bengal cat still lies on top of the tower. {HANDS} {NOTEXT}
- time: morning
- avoid: 0.30 0.30 0.40 0.50; 0.26 0.31 0.10 0.17
- he: 0.31 0.40

### e_power_off_wet
💀 with grief: the same, a minute after sobbing out loud (the dry face read as nothing had happened, full-w6-I2 p46).
- gen: edit e_power_off_morning
- world: irl
- refs: ch7/e_lid_close_wet
- prompt: {EDIT_STYLE} Change only his face, like his face in the second image: he has just stopped sobbing: red, swollen, wet eyes looking down at the computer, wet tear tracks shining on his cheek, his eyebrows drawn up in exhausted grief, his lips pressed together. Everything else stays exactly the same: his pose, his finger on the power button of the tower, the black switched-off monitor, the dark fans, the cat on the tower, the empty desk, the tank top, the chain, the warm golden morning light. {HANDS} {NOTEXT}
- time: morning
- avoid: 0.30 0.30 0.40 0.50; 0.26 0.31 0.10 0.17
- he: 0.31 0.40

### e_cat_leaves_off
💀: the cat leaves the room after he switched the computer off: e_cat_leaves_morning had the fans still glowing.
- gen: edit e_cat_leaves_morning
- world: irl
- prompt: {EDIT_STYLE} Change only the computer: the fans inside the black tower are dark, no light at all, and the monitor screen is plain black, switched off. Everything else stays exactly the same: the cat walking out through the open door, the chair, the desk, the bed, the window and the warm golden morning light. {NOTEXT}
- time: morning
- screen: 0.25 0.25 0.40 0.34

### phone_hand_dusk
💀 Friday 19:58 after the deletion: on phone_hand a monitor glowed blue in the room behind the phone, right after «монитор гаснет» (full-w8-I2 p49).
- gen: edit phone_hand
- world: irl
- prompt: {EDIT_STYLE} Change only the out-of-focus room behind the phone: there is NO glowing monitor and NO bluish screen light anywhere in it; the flat is dim in the early evening, lit only by a warm lamp and the grey-blue dusk from the window. The same hand, the same wristwatch, the same phone in the same place and size with the same blank screen, {BLANKSCREEN}. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- screen: 0.428 0.195 0.167 0.53
- time: evening

### alone_drink_irl3_gloom
💀 the party alone: «Скучно. Как всегда.» on an empty face (full-w8-I2 p36, both readers asked for gloom).
- gen: edit alone_drink_irl3
- world: irl
- prompt: {EDIT_STYLE} Add a manga gloom effect on the dark-haired young man in the open black hoodie sitting alone in the middle of the sofa with a glass ONLY: dense dark vertical hatching lines hanging down from above over his forehead and eyes, his eyes shadowed under them, a small dark scribbled cloud of hatching above his head. Keep exactly as they are: his face, hair and undercut, the glass, the hoodie, the other people laughing, the sofa, the pizza, the room, the evening light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.42 0.52 0.04 0.05
- papik: 0.44 0.55
- time: evening

### phone_irl_kuni_hurt
💀 «а можно я сама решу, когда мне—» cut off, and «Весь звонок молчит»: the same calm arms-crossed drawing for both read as nothing happening to her (reader review full-w8-I2 p5/p13).
- gen: edit phone_irl_kuni
- prompt: {EDIT_STYLE} Only the small catgirl on the phone screen changes: she now hugs her own elbows, her head turned down and away, eyes lowered and hurt, mouth a small closed line, cat ears flattened back, tail hanging down; a manga gloom effect on her ONLY: dark vertical hatching lines over her forehead and eyes, a small dark scribbled cloud above her ears. Keep exactly as they are: her face shape, hair and its colours, the maid dress with short puffed sleeves, the hand, the phone, the blurred room, the light, the composition. {NOTEXT} {IPHONE}
- world: irl
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: night

### phone_irl_kuni_hurt_pink
After the inv5 cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins). An edit of the blue hurt twin, hair only.
- gen: edit phone_irl_kuni_hurt
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, her lowered eyes and the gloom hatching, ears, clothes, pose, the hand, the phone, the background. {IPHONE}
- world: irl
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: night

### metro_irl_shirt_oldphone
Прежняя `metro_irl_shirt` (файл в `art/base/ch7/`): телефон не по канону (одна камера); база правки телефона (автор, 2026-11-22).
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
Прежняя `metro_before_shirt` (файл в `art/base/ch7/`): телефон не по канону (одна камера); база правки телефона (автор, 2026-11-22).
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
Прежняя `metro_irl_sweat_shirt` (файл в `art/base/ch7/`): телефон не по канону (одна камера); база правки телефона (автор, 2026-11-22).
- gen: edit metro_irl_sweat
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
- refs: art/refs-local/moscow/kotelnicheskaya-embankment.webp docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png data/img/ch7/wind_hair_irl_shirt.webp
- prompt: {IRL7} The evening embankment of the first image: the Kotelnicheskaya Stalin high-rise across the Moscow river lit warm against a dark-blue sky with the last orange strip, the granite parapet, river lights, softly out of focus; the same place, light and clothes as the fourth image. {PHOTOBG} A quiet moment: the two of them have stopped at the parapet and stand face to face in profile, close, looking straight into each other's eyes, no smiles yet, lips slightly parted, a faint blush on both; the wind lifts a few strands of her hair between them. On the LEFT the young man {PAPIK_TRIP} (second image), brown eyes; on the RIGHT the young woman {NIKA7} (third image). Chest-up, the high-rise between and behind their faces. Exactly two people, each with two hands. {HANDS} {NOTEXT}
- shows: набережная вечером; они остановились и смотрят друг на друга
- avoid: 0.35 0.0 0.3 0.25
- papik: 0.3 0.45
- nika: 0.7 0.45

### bridge_irl2_shirt_close
Крупный план `bridge_irl2_shirt` для 05_finale/05_moscow_visit/MoscowVisit.cpp: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup bridge_irl2_shirt 0.0667 0.0581 0.4667 0.3837
- time: evening
- world: irl
- avoid: 0.500 0.630 0.500 0.370
- prompt: the same as the first image.

### e_monitor_morning_close1
Крупный план `e_monitor_morning` для 04_crisis/03_delta/Delta.cpp:221: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup e_monitor_morning 0.5199 0.4901 0.4801 0.3947
- time: morning
- world: irl
- screen: -0.2914 -0.1776 0.7707 0.9374
- prompt: the same as the first image.

### e_monitor_morning_close2
Крупный план `e_monitor_morning` для 99_endings/paw/EpiloguePaw.cpp:95: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup e_monitor_morning 0.3104 0.3907 0.5090 0.4185
- time: morning
- world: irl
- screen: 0.137 0.070 0.727 0.884
- prompt: the same as the first image.

### e_yara_evening_close
Крупный план `e_yara_evening` для 99_endings/jump_yara/EpilogueJumpYara.cpp:84: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup e_yara_evening 0.2740 0.2431 0.5519 0.4537
- time: night
- world: irl
- papik: 0.808 0.456
- screen: 0.391 0.368 0.217 0.309
- prompt: the same as the first image.

### kuni_cold_gloom_close
Крупный план `kuni_cold_gloom` для 05_finale/04_mei/Mei.cpp:83: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup kuni_cold_gloom 0.1500 0.1152 0.7000 0.2694
- time: none
- avoid: 0.214 0.000 0.571 0.871
- kuni: 0.500 0.129
- prompt: the same as the first image. Her hair keeps exactly its colour: very dark navy-blue (almost black-blue) on top, lighter sky-blue only in the lower ends; NOT teal, NOT green, NOT grey.

### kuni_cold_gloom_close_pink
- gen: edit kuni_cold_gloom_close
- time: none
- avoid: 0.214 0.000 0.571 0.871
- kuni: 0.500 0.129
- prompt: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked. Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, her shadowed eyes and the gloom hatching, ears, clothes, pose, the background.

### nika_call_flat_close
Крупный план `nika_call_flat` для 05_finale/05_moscow_visit/Nika.cpp:40: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup nika_call_flat 0.5402 0.3667 0.1796 0.4667
- time: night
- world: irl
- nika: 0.333 0.286
- prompt: the same as the first image. The call buttons under her stay grey camera, grey microphone and one red hang-up, no green button.

### nika_call_flat_sad_close
Крупный план `nika_call_flat_sad` для 05_finale/05_moscow_visit/Nika.cpp:51, 05_finale/05_moscow_visit/Nika.cpp:85: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup nika_call_flat_sad 0.3967 0.3442 0.4667 0.5116
- time: night
- world: irl
- nika: 0.436 0.305
- prompt: the same as the first image.

### nika_call_flat_serious_close
Крупный план `nika_call_flat_serious` для 05_finale/05_moscow_visit/Nika.cpp:45: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup nika_call_flat_serious 0.3967 0.4081 0.4667 0.3837
- time: night
- world: irl
- nika: 0.436 0.239
- prompt: the same as the first image.

### nika_call_flat_smile_close
Крупный план `nika_call_flat_smile` для 05_finale/05_moscow_visit/Nika.cpp:96: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup nika_call_flat_smile 0.5298 0.3396 0.2004 0.5206
- time: night
- world: irl
- avoid: 0.445 0.25 0.2 0.135
- nika: 0.545 0.32
- prompt: the same as the first image.

### papik_face2_flat_close
Крупный план `papik_face2_flat` для 05_finale/02_irina/Irina.cpp:114: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup papik_face2_flat 0.2846 0.2029 0.4308 0.3541
- time: night
- world: irl
- avoid: 0.036 0.000 0.929 1.000
- papik: 0.500 0.557
- prompt: the same as the first image.

### phone_hand_home_close
Крупный план `phone_hand_home` для 05_finale/07_her_chats/Chats.cpp:60: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup phone_hand_home 0.3695 0.1859 0.5210 0.4283
- time: evening
- world: house
- avoid: 0.558 0.000 0.442 0.407
- screen: 0.149 0.208 0.173 0.642
- prompt: the same as the first image.

### phone_shoulder_home_close
Крупный план `phone_shoulder_home` для 05_finale/07_her_chats/Chats.cpp:60: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup phone_shoulder_home 0.3700 0.2451 0.4000 0.3897
- time: evening
- world: house
- avoid: 0.000 0.000 0.075 0.782
- screen: 0.385 0.259 0.225 0.493 12
- prompt: the same as the first image.


### kuni_chats_flat_close_base
Крупный план `kuni_chats_flat` для 05_finale/07_her_chats/Chats.cpp:71 (ege на 💀 SELF_LOW, её глаза): zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp). Волосы в нём ушли в серо-голубой: правка волос — `kuni_chats_flat_close`.
- gen: closeup kuni_chats_flat 0.3000 0.1356 0.4000 0.3288
- time: evening
- prompt: the same as the first image.

### kuni_chats_flat_close
`kuni_chats_flat_close_base` с волосами по канону (gemini увёл их в светлый серо-голубой); правка только волос, последним шагом.
- gen: edit kuni_chats_flat_close_base
- refs: docs/characters/kuni/kuni-face.png
- time: evening
- avoid: 0.150 0.000 0.700 1.000
- kuni: 0.500 0.500
- prompt: {EDIT_STYLE} Change only the colour of the girl's hair: it must be exactly the deep dark navy-blue of the girl in the second image (almost black-blue, glossy, with dark blue highlights), not grey, not slate, not light blue, not teal. Everything else stays exactly the same: her face, her flat polite expression, eyes, cat ears, whiskers, the maid headband, the choker, the clothes, the framing, the living room, the light. {NOTEXT}

### kuni_chats_flat_close_pink
`kuni_chats_flat_close` с розовыми концами (Moment::KUNI_KEPT_PINK_HAIR). В крупном плане концов почти не видно: розовеют только пряди у нижнего края; closeup `kuni_chats_flat_pink` дал серые глаза и другой кадр.
- gen: edit kuni_chats_flat_close
- time: evening
- avoid: 0.150 0.000 0.700 1.000
- kuni: 0.500 0.500
- prompt: {EDIT_STYLE} Change only the lowest part of the girl's long hair: the strands hanging down beside her neck and shoulders fade into bright pink (#ff7fb0) in the bottom quarter of the frame, near the bottom edge, like dyed tips. The hair around her face, her fringe and the top of her head stay exactly the same deep dark navy-blue. Everything else stays exactly the same: her face, her flat polite expression, her blue eyes, ears, whiskers, the choker, clothes, the framing, the background. {NOTEXT}

## 7.7 the clickers of the move: «переезд» и «одиночество»

### foe_moscow
«переезд»: белый громила из мема «bigger fish» (больше и тяжелее `foe_laziness`) в фуражке проводника, с огромным потёртым чемоданом на цепи, намотанной на кулак. Вырезка поверх `clicker_irl_room_empty`, надпись рисует движок.
Сделан вручную: openrouter (gemini) по `docs/characters/foes/bigger-fish-ref.webp` и `foe_laziness` на зелёном (`art/base/ch7/foe_moscow_green.webp`), вырезан `python3 -I tools/art/chroma_key.py art/base/ch7/foe_moscow_green.webp data/img/ch7/foe_moscow.webp 1200`.
- frozen: hand-made (green background + tools/art/chroma_key.py cutout)
- gen: ref, 832x1216
- time: none
- refs: docs/characters/foes/bigger-fish-ref.webp art/base/ch4/foe_laziness_green.webp
- prompt: Draw one new character in exactly the crude simple web-comic meme style of the reference images: thick wobbly black outlines, flat pure white body with light grey shading. A colossal hulking menacing muscular brute, even bigger, wider and heavier than the brute in the second reference image, full body, facing the viewer, legs apart, absurdly huge shoulders and arms. Stern heavy brow, angry dark eyes, a flat-top conductor cap with a small plain badge (no letters). In his right hand a gigantic battered travel suitcase with belt straps and corner guards, on a thick iron chain wrapped around his fist, as big as his torso. Left fist clenched. Whole figure fits with margin. Background flat pure green #00FF00, no shadow, no floor. No text, no letters.

### foe_moscow_windup
Время вышло: чемодан за цепь вверх над головой, обе руки (первый кадр замаха). Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/ch7/foe_moscow_windup_green.webp data/img/ch7/foe_moscow_windup.webp 1200`.
- frozen: hand-made (green background + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/ch7/foe_moscow_green.webp
- prompt: Edit: the brute lifts the huge suitcase by its chain STRAIGHT UP HIGH ABOVE HIS HEAD with BOTH hands gripping the chain, both arms fully stretched upwards, leaning back slightly, legs planted wide, facing the viewer. Keep the same character, crude web-comic meme style, same cap, same suitcase. Background flat pure green #00FF00. No text, no motion lines.

### foe_moscow_swing
Второй кадр: чемодан на вытянутой цепи летит дугой на тебя. Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/ch7/foe_moscow_swing_green.webp data/img/ch7/foe_moscow_swing.webp 1200`. Gemini оставлял второй чемодан у ноги, пока в промпте не появилось «exactly ONE suitcase, floor empty».
- frozen: hand-made (green background + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/ch7/foe_moscow_green.webp
- prompt: Edit: the brute whirls the huge suitcase on its long chain: the suitcase flies at the end of the stretched chain in a big arc towards the viewer, big and close from foreshortening, in front of and to the right of his body. He holds the chain end with his right hand wrapped in chain; his left hand is an empty clenched fist, NO suitcase on the floor and NO second suitcase, exactly ONE suitcase in the picture. Body twisted into the blow, leaning forward, glaring at the viewer. Same character and style. Background flat pure green #00FF00. No text, no motion lines.

### foe_moscow_impact
Удар: чемодан огромный в кадре, угол прямо на тебя; за ним злое лицо под фуражкой. Дальше белая вспышка и тряска (движок). Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/ch7/foe_moscow_impact_green.webp data/img/ch7/foe_moscow_impact.webp 1200`.
- frozen: hand-made (green background + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/ch7/foe_moscow_green.webp
- prompt: Edit: the moment of IMPACT from the victim's point of view: the ONE huge suitcase is big in the foreground in the lower and middle part of the image, corner guards pointing at the viewer, strong foreshortening, but the whole suitcase SMALLER than the frame and fully visible with clear green margin left, right and bottom; behind it the brute leans in towards the viewer, angry face under the cap, both hands on the chain. Same character and style. Background flat pure green #00FF00. No text, no motion lines.

### foe_alone
«одиночество»: финальный босс, самый большой громила. Референс автора (мем Julius Augustus): белая кривая надетая маска со стежками, улыбка и чёрные дорожки слёз, на лысой белой голове видны край маски и резинка, шипастая деревянная дубина на плече. Цепи крестом на груди и кандалы на запястьях, на цепях висят серые силуэты-«друзья». Без капюшона. Вырезан `python3 -I tools/art/chroma_key.py art/base/ch7/foe_alone_green.webp data/img/ch7/foe_alone.webp 1200`. Остальные кадры — edit от этой базы (фрейм выбран автором из трёх вариантов, 2026-11-26).
- frozen: hand-made (green background + chroma_key cutout)
- gen: ref, 832x1216
- time: none
- refs: docs/characters/foes/bigger-fish-ref.webp art/base/ch4/foe_laziness_green.webp
- prompt: Draw one character in exactly the crude simple web-comic meme style of the reference image (huge white brute with a mask and a spiked club): thick wobbly black outlines, flat white body with light grey shading, absurdly huge muscular shoulders and arms, small head. FINAL BOSS, filling almost the whole frame, full body, facing the viewer, legs apart, whole figure fits with margin. The mask is worn CROOKEDLY: tilted about 25 degrees, shifted off-centre so a strip of the white bald head shows past one edge, a thin black elastic strap around the side of the head. Smooth white mask with a vertical row of tiny stitch dots, two hollow black eye holes with short black tear streaks and a wide creepy fixed SMILE (thin black slit curved upward). No hood. Thick black iron chains with shackles on both wrists and crossed over the chest, small flat grey human silhouettes dangling from the chains. In his right hand, on his shoulder, a huge battered wooden club studded with black iron spikes. Background flat pure green #00FF00, no floor. No text.

### foe_alone_windup
Время вышло: дубина вертикально над головой обеими руками. Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/ch7/foe_alone_windup_green.webp data/img/ch7/foe_alone_windup.webp 1200`. Gemini держал дубину горизонтально одной рукой; вышло у `openai/gpt-5.4-image-2` (тело вышло уже и меньше базы).
- frozen: hand-made (openai/gpt-5.4-image-2 edit + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/ch7/foe_alone_green.webp
- prompt: Edit: the brute raises the spiked wooden club straight UP, VERTICALLY upright with the spiked fat head at the TOP, gripping the handle with BOTH hands stacked in front of his face, both arms stretched up, like a lumberjack about to chop; NOT horizontal, NOT on his shoulder. Exactly ONE club. Same character: crookedly worn smiling mask, crossed chains, grey silhouettes. Background flat pure green #00FF00. Whole figure fits with margin. No text.

### foe_alone_swing
Второй кадр: дубина идёт вниз-вперёд на тебя, цепи летят, маска скалится. Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/ch7/foe_alone_swing_green.webp data/img/ch7/foe_alone_swing.webp 1200`. Без «ровно ОДНА дубина, плечо пустое» gemini оставляет вторую дубину на плече.
- frozen: hand-made (green background + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/ch7/foe_alone_green.webp
- prompt: Edit: the brute is mid-SWING: exactly ONE spiked club swings down and forward towards the viewer in a big arc held in both hands in front of his body, big and close from foreshortening, body twisted into the blow, leaning forward, grinning mask glaring at the viewer, chains flying. The shoulder is EMPTY: NO second club. Same character. Background flat pure green #00FF00. Whole figure fits with margin. No text.

### foe_alone_impact
Удар: шипастая голова дубины огромная на переднем плане шипами на тебя, за ней нависает босс. Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/ch7/foe_alone_impact_green.webp data/img/ch7/foe_alone_impact.webp 1200`. Вышло у `openai/gpt-5.4-image-2` (gemini оставлял вторую дубину на плече).
- frozen: hand-made (openai/gpt-5.4-image-2 edit + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/ch7/foe_alone_green.webp
- prompt: Edit: the moment of IMPACT from the victim's point of view: exactly ONE huge spiked wooden club, its fat spiked head big in the foreground, spikes pointing at the viewer, strong foreshortening, but the whole club head smaller than the frame with green margin; behind it the brute leans in, both hands on the handle, smiling crooked mask above the club. His shoulder is EMPTY: no second club. Same character. Background flat pure green #00FF00. No text.

### foe_alone_landing
Босс падает в арену сверху: колени согнуты, цепи и силуэты тянутся вверх, над головой тонкие манга-линии скорости. Падение анимирует движок. Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/ch7/foe_alone_landing_green.webp data/img/ch7/foe_alone_landing.webp 1200`.
- frozen: hand-made (green background + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/ch7/foe_alone_green.webp
- prompt: Edit: the brute is in MID-AIR falling from above and about to land, facing the viewer, both knees bent, feet below him, arms down at his sides, the spiked club in his right hand pointing down and fully inside the frame. Chains and silhouettes trail upward. Several thin black manga speed lines above him pointing up. Same character. Background flat pure green #00FF00. No text.

### clicker_irl_room_empty
Фон кликера главы 7: IRL-комната Папика ночью (холодный синий свет окна и мониторов, стол с двумя мониторами и системником, кресло, кровать справа), без людей; посередине и внизу широкий пустой пол, где стоят громилы. Сжат до 1216x832.
- frozen: hand-made (openrouter edit of papik_bed_phone_irl with docs/locations/apartment as reference)
- gen: ref, 1216x832
- time: night
- phone: none
- refs: data/img/ch7/papik_bed_phone_irl.webp docs/locations/apartment/apartment.webp
- prompt: Edit: remove all people from this room: nobody in the image, no hands, no phone. Show an EMPTY small cluttered flat room at night, cold blue palette from the window light and monitors, wide landscape view; the bed with grey pillow and crumpled duvet on the right, the curtained window with city lights at the back left. The middle of the picture and the whole lower half is a wide clear empty floor area. Same drawing style, same night lighting as the first image. No text.

### clicker_papik_irl
Папик со спины для кликера главы 7 в домашнем IRL-виде (белая майка, серые спортивные штаны, цепочка на шее, часы слева, браслет справа) вместо особняка `clicker_papik`. Правкой `art/base/ch4/clicker_papik_green.webp` с `docs/characters/owner/papik-irl-full.png` (одежда): `python3 -I tools/art/chroma_key.py --keep-frame art/base/ch7/clicker_papik_irl_green.webp data/img/ch7/clicker_papik_irl.webp 1200`. Холст чуть мельче и выше, чем у кадров ударов (макушка выше на ~3%).
- frozen: hand-made (openai/gpt-5.4-image-2 edit of the green clicker_papik + chroma_key --keep-frame)
- gen: ref, 832x1216
- time: none
- refs: art/base/ch4/clicker_papik_green.webp docs/characters/owner/papik-irl-full.png
- prompt: Redraw the FIRST image exactly: identical pose, framing, scale and position, same drawing style, same flat pure green #00FF00 background, same cut at the bottom edge. Change ONLY the clothes: the black shirt becomes a plain white sleeveless tank top (bare arms and shoulders, thin gold chain at the neck) and the black trousers become loose light grey sweatpants (second image: the same man in this outfit, clothes only). Keep the silver watch on his left wrist and the thin gold bracelet on his right wrist. No text.

### clicker_papik_irl_punch_right
Удар правой в домашнем IRL-виде: тот же кадр, что `clicker_papik_punch_right`, но в белой майке и серых штанах. Правкой `art/base/ch4/clicker_papik_punch_right_green.webp` (`openai/gpt-5.4-image-2`, gemini терял позу и рисовал лишние руки), вырезан `python3 -I tools/art/chroma_key.py --keep-frame art/base/ch7/clicker_papik_irl_punch_right_green.webp data/img/ch7/clicker_papik_irl_punch_right.webp 1200`.
- frozen: hand-made (openai/gpt-5.4-image-2 edit + chroma_key --keep-frame)
- gen: ref, 832x1216
- time: none
- refs: art/base/ch4/clicker_papik_punch_right_green.webp art/base/ch7/clicker_papik_irl_green.webp
- prompt: Redraw the FIRST image exactly: identical pose (same twisted torso, arm and fist positions, head angle), framing, scale, style, flat pure green #00FF00 background, same cut at the bottom, two arms. Change ONLY the clothes: black shirt becomes a plain white sleeveless tank top with thin gold chain at the neck, black trousers become loose light grey sweatpants (second image: same man in this outfit). Keep the silver watch on his left wrist and the thin gold bracelet on his right wrist. No text.

### clicker_papik_irl_punch_left
Удар левой в домашнем IRL-виде: тот же кадр, что `clicker_papik_punch_left`, но в белой майке и серых штанах. Правкой `art/base/ch4/clicker_papik_punch_left_green.webp` (`openai/gpt-5.4-image-2`, gemini терял позу и рисовал лишние руки), вырезан `python3 -I tools/art/chroma_key.py --keep-frame art/base/ch7/clicker_papik_irl_punch_left_green.webp data/img/ch7/clicker_papik_irl_punch_left.webp 1200`.
- frozen: hand-made (openai/gpt-5.4-image-2 edit + chroma_key --keep-frame)
- gen: ref, 832x1216
- time: none
- refs: art/base/ch4/clicker_papik_punch_left_green.webp art/base/ch7/clicker_papik_irl_green.webp
- prompt: Redraw the FIRST image exactly: identical pose (same twisted torso, arm and fist positions, head angle), framing, scale, style, flat pure green #00FF00 background, same cut at the bottom, two arms. Change ONLY the clothes: black shirt becomes a plain white sleeveless tank top with thin gold chain at the neck, black trousers become loose light grey sweatpants (second image: same man in this outfit). Keep the silver watch on his left wrist and the thin gold bracelet on his right wrist. No text.

## 7.6в Флакон на полке (2026-12-01)

### perfume_shelf
Финал ветки Мэй: её нет нигде, а флакон стоит. Тот же, что в `ch5/gift_parcel`.
- purpose: от Мэй осталась только вещь
- gen: ref, 1216x832
- world: house
- time: morning
- refs: ch5/gift_parcel docs/locations/mansion/study.webp
- prompt: New panel for the same anime manga. {STYLE} Grey early-morning light and rain on the tall arched window of the dark wood mansion library of the second image. Close-up at eye level on the edge of one bookshelf: between old leather-bound books stands alone the same smoky dark-amber square perfume bottle with the heavy matte black cap as in the first image, the cold window light glowing through the amber glass and throwing a small warm amber reflection on the wood. Nobody in the frame. Quiet, empty. {NOTEXT}
- shows: флакон
- avoid: 0.00 0.00 0.30 0.30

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
- refs: e_laptop_meow_moscow docs/characters/nika/nika-full.png docs/characters/owner/papik-irl-full.png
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
- prompt: {IRL7} The same metro carriage and the same art style as in both images. A close-up of the wall above the end seat that the young woman of the second image has just freed: the small steel USB socket plate on the wall (the one with focus lines in the second image) fills the centre of the frame, the top of the empty blue end seat below it. The hand of the young man of the first image (his black shirt sleeve rolled up, a thin bracelet on the wrist) comes in from the left edge holding the plug of a thin white USB cable and pushes it into the socket; the cable hangs from the plug in a loose curve down and out of the frame; short thin black manga motion lines along the push and a tiny impact burst at the socket. Only his hand and forearm are in the frame, no faces, no other people. Underground: any window shows only the dark tunnel. {HANDS} {NOTEXT}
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
- refs: art/refs-local/moscow/three-stations-street.webp docs/characters/owner/papik-trip.png docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png data/img/ch7/wind_hair_irl_shirt.webp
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
- gen: edit phone_down_bed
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
- refs: train_back_night docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} Inside a Russian long-distance train carriage in the bright morning: sunlit fields and birch trees blur past the window. The young man from the first image (dark chestnut-brown undercut hair, brown eyes, a black jacket open over a white tank top) sits by the window, seen in profile from the side, a single white wireless earbud in his ear (only one), smiling a little as if listening to someone; a small sports bag on the seat beside him, the black smartphone peeking out of his jacket pocket ({IPHONE}). Only him in the foreground. {HANDS} {NOTEXT}
- shows: поезд утром; он у окна с одним наушником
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

## 7.11 Пятница с Ярой: тусич, балкон, кошка на запястье, ночь (WP3, 2026-12-03)

Одна вечеринка за прохождение (`05_finale/06_friday/PartyYara.cpp`, `05_finale/06_friday/YaraNight.cpp`): они приходят вместе, Варя и Барсук их шипперят,
свой момент на балконе по её инициативе, кошка маркером на запястье (жест `gesture::Hold`), выход с «спроси хотя бы»,
и, если оба сказали «да», ночь у него. Яра — канон `docs/characters/yara` (не `yara-edge.png`: это только день края).
Его кровать — двуспальная (`e_bed_morning_double`).

### py_arrive
7.11 Яра: они входят вместе; Варя вскакивает («ты нам не говорил, что придёшь не один!»), Барсук ухмыляется. Телефона в руке нет.
- purpose: они пришли вдвоём, друзья это видят и радуются
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: alone_drink_irl2 docs/characters/yara/yara-full.png docs/characters/owner/papik-irl-out.png docs/characters/varya/varya-face.png docs/characters/barsuk/barsuk-full.png
- prompt: New panel for the same anime manga, the same art style and the same warm living room of a friends' apartment party at night as the first image: string lights (fairy lights) under the ceiling, a sofa, pizza boxes and bottles on the low table, a big window with city lights. On the RIGHT, just inside the doorway, two people walk in TOGETHER side by side: the real-life young man of the third image ({PAPIK_OUT}), his hands in the pockets of his hoodie, NO phone in his hands, a shy embarrassed half-smile; and close beside him, a half step ahead, Yara, the girl of the second image: black hair in a messy high bun, freckles, a relaxed cocky grin, paint-stained charcoal-grey work coveralls with the top half pulled down and the sleeves tied around her waist over a black t-shirt, blue and red paint on her hands, black work boots. In the middle of the room Varya (fourth image: long wavy honey-blonde hair, round thin gold-rimmed glasses, a cream knitted cardigan) has jumped up from the sofa, eyes wide, mouth open in delighted surprise, pointing at the two of them; beside her Barsuk (fifth image: a bearded man with a grey streak in his dark hair, a red-and-black plaid flannel shirt open over a dark grey t-shirt) leans back on the sofa with raised eyebrows and a big knowing grin. Two more young people on the sofa in the background. Exactly these people, each with two hands. {HANDS} {NOTEXT}
- shows: они вдвоём в дверях; Варя вскочила и показывает на них; Барсук ухмыляется
- phone: none
- avoid: 0.71 0.11 0.12 0.17; 0.82 0.11 0.12 0.17; 0.38 0.21 0.12 0.17; 0.08 0.17 0.12 0.17
- papik: 0.77 0.20
- yara: 0.88 0.20
- varya: 0.44 0.30
- barsuk: 0.14 0.26

### py_balcony
7.11 Яра: «пошли подышим» — она уводит его на балкон, их свой момент. По бутылке пива, не больше.
- purpose: они вдвоём, её инициатива, легко и тепло
- gen: ref, 1216x832
- world: irl
- time: night
- refs: balcony_varya_irl docs/characters/yara/yara-full.png docs/characters/owner/papik-irl-out.png
- prompt: New panel for the same anime manga, the same art style and the same small apartment balcony at night as the first image: the metal rail, the city lights below, warm light and string lights from the room through the open balcony door behind. Yara, the girl of the second image (black hair in a messy high bun, freckles, paint-stained charcoal-grey work coveralls with the top half pulled down and the sleeves tied around her waist over a black t-shirt, paint on her hands), sits sideways on a low wooden stool by the rail with a bottle of beer, leaning towards him, laughing with her nose wrinkled, the other hand pulling at the sleeve of his hoodie to make him sit down next to her. The real-life young man of the third image ({PAPIK_OUT}) stands by the rail with a bottle of beer, looking down at her, a surprised warm smile, a light blush. Only these two people. {HANDS} {NOTEXT}
- shows: балкон ночью; она тянет его за рукав сесть рядом; по бутылке пива
- avoid: 0.25 0.17 0.12 0.17; 0.76 0.04 0.12 0.17
- yara: 0.31 0.26
- papik: 0.82 0.13

### py_balcony_ask
7.11 Яра, если он ездил к Нике: «а та, из Москвы?» — тот же кадр, она серьёзна, он рядом.
- purpose: честный вопрос; она смотрит прямо, не ревнует
- gen: edit py_balcony
- world: irl
- time: night
- prompt: {EDIT_STYLE} Change only the two people's poses and faces: the young man now sits on the floor of the balcony beside her stool with his back against the rail and his beer in his hands, looking ahead; Yara no longer laughs: she looks straight at him, serious and calm, her chin resting on her hand, the beer bottle on her knee. Everything else stays exactly the same: the balcony, the rail, the city lights, the light from the room, their clothes and faces. {HANDS} {NOTEXT}
- shows: она серьёзно смотрит на него; он сидит у перил
- avoid: 0.26 0.21 0.12 0.17; 0.76 0.07 0.12 0.17
- yara: 0.32 0.30
- papik: 0.82 0.16

### py_wrist
7.11 Яра: кошка маркером на внутренней стороне его запястья — готова. Последний кадр жеста `gesture::Hold`.
- purpose: живое, без Ctrl+Z: её кошка на нём
- gen: ref, 1216x832
- world: irl
- time: night
- refs: py_balcony docs/characters/yara/yara-face.png
- prompt: New panel for the same anime manga, the same art style and the same night balcony light as the first image. Close-up: Yara (second image: black hair in a messy high bun, freckles, paint on her fingers) holds a young man's RIGHT forearm palm up on her knee with one hand (the sleeve of his black hoodie pushed up to the elbow, a thin gold bracelet on that wrist) and with the other hand has just lifted a thick black paint marker from his skin, its cap held between her teeth; on the inside of his wrist a small simple black line drawing of a sitting cat, fresh and shiny. Her face close above it, pleased, a crooked grin around the cap. Only his forearm and hand are visible from him. Behind: the dark city lights out of focus and warm light from a balcony door. Exactly two of her hands and one of his. {HANDS} {NOTEXT}
- shows: она держит его руку на колене; маркер; кошка на запястье готова
- avoid: 0.37 0.07 0.12 0.17
- yara: 0.43 0.16

### py_wrist_half
Кадр жеста (`gesture::Hold.frames`): кошка нарисована наполовину, маркер на коже.
- gen: edit py_wrist
- world: irl
- time: night
- prompt: {EDIT_STYLE} One change only: the drawing is half done. The tip of the thick black paint marker in her hand now touches the inside of his wrist, drawing: only the back and the tail of the small cat are drawn so far, the head and ears are not there yet. Her face is concentrated, lips pressed on the marker cap between her teeth. Keep exactly the same: her hands, his forearm, the bracelet, the balcony, the light, the camera and the framing. Exactly two of her hands and one of his. {HANDS} {NOTEXT}
- shows: маркер на коже; кошка наполовину
- avoid: 0.37 0.07 0.12 0.17
- yara: 0.43 0.16

### py_condoms
7.11 Яра, выход: Барсук тихо суёт ему в ладонь два презерватива («держи. на всякий случай.»). Прихожая, куртки.
- purpose: комедия, по-дружески; без пошлости в кадре
- gen: ref, 1216x832
- world: irl
- time: night
- refs: alone_drink_irl2 docs/characters/barsuk/barsuk-full.png docs/characters/owner/papik-irl-out.png
- prompt: New panel for the same anime manga, the same art style and the same warm party light as the first image. Close-up in the narrow hallway of the apartment: coats and jackets on hooks, sneakers and boots on the floor, string lights through the open door to the room. Barsuk (second image: a bearded man with a grey streak in his dark hair, red-and-black plaid flannel shirt) leans in, one big hand on the young man's shoulder, the other pressing two small square foil packets into the young man's open palm, winking with a conspiratorial grin. The real-life young man of the third image ({PAPIK_OUT}) stares down at his palm, wide-eyed and blushing, scandalised. Exactly two people, each with two hands. {HANDS} {NOTEXT}
- shows: Барсук суёт ему два квадратика фольги, подмигивает; он в шоке
- avoid: 0.27 0.15 0.12 0.17; 0.61 0.12 0.12 0.17
- papik: 0.33 0.24
- barsuk: 0.67 0.21

### py_hall
7.11 Яра, выход: «…поедешь ко мне?» — она шнурует ботинок и поднимает на него глаза.
- purpose: вопрос задан; её ответ на её лице
- gen: ref, 1216x832
- world: irl
- time: night
- refs: py_condoms docs/characters/yara/yara-full.png docs/characters/owner/papik-irl-out.png
- prompt: New panel for the same anime manga, the same art style and the same narrow hallway of the first image at night: coats on hooks, boots on the floor, warm light. Yara, the girl of the second image (black hair in a messy high bun, freckles, paint-stained charcoal-grey work coveralls with the top half pulled down and the sleeves tied around her waist over a black t-shirt), sits on a small shoe bench lacing up her black work boot and looks up at him with a calm, slightly amused, attentive look. The real-life young man of the third image ({PAPIK_OUT}) stands in front of her by the door, already in his hoodie, one hand rubbing the back of his neck, the other hand in his pocket, nervous. Exactly two people, each with two hands. {HANDS} {NOTEXT}
- shows: она шнурует ботинок и смотрит на него снизу; он мнётся у двери
- avoid: 0.32 0.48 0.12 0.17; 0.66 0.12 0.12 0.17
- yara: 0.38 0.57
- papik: 0.72 0.21

### yn_door
7.11 ночь: его квартира, темно; она первой тянет его к себе за худи, дверь ещё не закрыта.
- purpose: её желание, её инициатива; взаимно
- gen: ref, 1216x832
- world: irl
- time: night
- refs: e_bed_morning_double docs/characters/yara/yara-full.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} The same small real-life flat as in the first image, but at night: dark, only the cold light of the stairwell falling in through the half-open front door and the city lights in the window. Just inside the door Yara, the girl of the second image (black hair in a messy high bun, freckles, paint-stained charcoal-grey work coveralls with the top half pulled down and the sleeves tied around her waist over a black t-shirt), stands on tiptoe and pulls the young man towards her by the open front of his black zip hoodie, smiling against his lips, eyes half closed; the real-life young man of the third image ({PAPIK_OUT}) leans down to her, one hand on the door frame, the other on her waist, a flustered happy smile. Both fully dressed. Exactly two people, each with two hands. {HANDS} {NOTEXT}
- shows: она тянет его к себе за худи; дверь приоткрыта; темно
- avoid: 0.65 0.21 0.12 0.17; 0.70 0.13 0.12 0.17
- yara: 0.71 0.30
- papik: 0.76 0.22

### yn_pov_close
7.11 ночь его глазами (автор 2026-12-03: длиннее, от первого лица, мужика в кадре нет; одеты — автор ретуширует). Её ухмылка близко, пальцы в краске тянут вниз молнию его худи: «по технике безопасности положен анекдот».
- purpose: её инициатива и шутка, которая на такт длиннее
- gen: ref, 1216x832
- world: irl
- time: night
- refs: e_bed_morning_double docs/characters/yara/yara-face.png docs/characters/owner/papik-irl-full.png yn_door
- prompt: {IRL7} {POV} The same small real-life flat at night as in the first image, the wide full-size DOUBLE bed with two pillows, dark, only the bluish city light from the window and a faint cold glow of the monitor. Yara is the girl of the second image: black hair in a messy high bun coming loose, freckles across her nose and cheeks, dark eyes, small paint stains on her fingers; she sits on the edge of the double bed in her paint-stained charcoal-grey work coveralls with the top half pulled down and the sleeves tied around her waist over a black t-shirt, and looks up at the viewer from very close with a crooked cheeky grin and a light blush; her paint-stained fingers pull down the zipper of a black zip hoodie that enters from the bottom edge of the frame (his chest, only the bottom edge, no face). Exactly one person in the picture. {HANDS} {NOTEXT}
- shows: её ухмылка близко; пальцы в краске на молнии худи
- avoid: 0.40 0.08 0.20 0.32
- yara: 0.50 0.25

### yn_pov_kiss
Ночь Яры его глазами: поцелуй, она смеётся в него.
- purpose: первый поцелуй: смешно и всерьёз
- gen: ref, 1216x832
- world: irl
- time: night
- refs: e_bed_morning_double docs/characters/yara/yara-face.png docs/characters/owner/papik-irl-full.png yn_pov_close
- prompt: {IRL7} {POV} The same small real-life flat at night as in the first image, the wide full-size DOUBLE bed with two pillows, dark, only the bluish city light from the window and a faint cold glow of the monitor. Yara is the girl of the second image: black hair in a messy high bun coming loose, freckles across her nose and cheeks, dark eyes, small paint stains on her fingers; extreme close-up: she kisses the viewer, eyes closed, laughing into the kiss (the corners of her mouth up, nose scrunched), freckles and blush close, her bun coming loose; her one paint-stained hand rests flat on the black hoodie at the bottom edge of the frame; NO other hands anywhere, nothing touches her face; dark bluish light. Exactly one person in the picture, exactly one hand (hers). {HANDS} {NOTEXT}
- shows: поцелуй; она смеётся, глаза закрыты
- avoid: 0.30 0.08 0.40 0.55
- yara: 0.50 0.38

### yn_pov_coveralls
Ночь Яры его глазами: развязывает рукава комбеза на поясе («комбез снимается дольше, чем сохнет грунт»).
- purpose: смешно и нетерпеливо: её спешка
- gen: ref, 1216x832
- world: irl
- time: night
- refs: e_bed_morning_double docs/characters/yara/yara-face.png docs/characters/owner/papik-irl-full.png yn_pov_close
- prompt: {IRL7} {POV} The same small real-life flat at night as in the first image, the wide full-size DOUBLE bed with two pillows, dark, only the bluish city light from the window and a faint cold glow of the monitor. Yara is the girl of the second image: black hair in a messy high bun coming loose, freckles across her nose and cheeks, dark eyes, small paint stains on her fingers; she kneels on the double bed facing the viewer and fights the knot of the coverall sleeves tied around her waist with both paint-stained hands, tongue between her teeth, an impatient grin, a black t-shirt on top; the charcoal-grey coveralls are splashed with paint. Exactly one person in the picture. {HANDS} {NOTEXT}
- shows: развязывает рукава комбеза на поясе; руки в краске
- avoid: 0.40 0.10 0.20 0.32
- yara: 0.50 0.27

### yn_pov_hands
Ночь Яры его глазами: его правое запястье ладонью вверх, на внутренней стороне — кошка маркером (с балкона); её палец в краске обводит её («кошка на месте. не стёрлась.»).
- purpose: её знак на нём, «не сотрёшь»; согласие вслух
- gen: ref, 1216x832
- world: irl
- time: night
- refs: e_bed_morning_double docs/characters/yara/yara-face.png docs/characters/owner/papik-irl-full.png yn_pov_close py_wrist
- prompt: {IRL7} {POV} The same small real-life flat at night as in the first image, the wide full-size DOUBLE bed with two pillows, dark, only the bluish city light from the window and a faint cold glow of the monitor. Yara is the girl of the second image: black hair in a messy high bun coming loose, freckles across her nose and cheeks, dark eyes, small paint stains on her fingers; close-up from the viewer's eyes: his RIGHT forearm palm up enters from the bottom edge (bare forearm, a thin gold bracelet on that wrist), and on the inside of the wrist the same small simple black marker drawing of a sitting cat as in the last image; Yara, now in a plain black sports top (the coveralls and t-shirt off, clothed), kneels close on the double bed and traces the cat with one paint-stained fingertip, her face in the upper part of the frame looking up at the viewer from under her lashes, a soft sly smile. Exactly one person in the picture plus his one forearm. {HANDS} {NOTEXT}
- shows: кошка на его запястье; её палец в краске; она смотрит на него
- avoid: 0.40 0.10 0.20 0.32; 0.45 0.40 0.15 0.25
- yara: 0.50 0.27

### yn_pov_lying
Ночь Яры его глазами: она лежит на спине на двуспальной кровати, пучок развалился: «это не перекрасишь, знаешь».
- purpose: её «живое — без Ctrl+Z» в постели
- gen: ref, 1216x832
- world: irl
- time: night
- refs: e_bed_morning_double docs/characters/yara/yara-face.png docs/characters/owner/papik-irl-full.png yn_pov_close
- prompt: {IRL7} {POV} The same small real-life flat at night as in the first image, the wide full-size DOUBLE bed with two pillows, dark, only the bluish city light from the window and a faint cold glow of the monitor. Yara is the girl of the second image: black hair in a messy high bun coming loose, freckles across her nose and cheeks, dark eyes, small paint stains on her fingers; seen from above: she lies on her back across the double bed, her bun fallen apart, black hair spread over the pillow, in a plain black sports top, looking up at the viewer with a quiet serious look and a light blush, the joking gone for a moment; her paint-stained hand rests on the viewer's forearm that enters from the bottom edge and leans on the mattress beside her. Exactly one person in the picture. {HANDS} {NOTEXT}
- shows: лежит на спине, волосы по подушке; серьёзная
- avoid: 0.38 0.15 0.24 0.38
- yara: 0.50 0.32

### yn_pov_fingers
Ночь Яры его глазами: немой кадр — её пальцы в краске переплетены с его на подушке.
- purpose: немая пауза
- gen: ref, 1216x832
- world: irl
- time: night
- refs: e_bed_morning_double docs/characters/yara/yara-face.png docs/characters/owner/papik-irl-full.png yn_pov_close
- prompt: {IRL7} {POV} Close-up on the pillow of the same double bed as in the first image, the same dark bluish light: her BARE slender arm (no sleeve, no coveralls) and hand with small paint stains on the fingers and the viewer's BARE forearm (no sleeve) and hand (a thin gold bracelet on his RIGHT wrist, the small black marker cat on the inside of that wrist) with fingers laced together, pressed into the pillow beside a few strands of her black hair. No faces. Exactly two hands. {HANDS} {NOTEXT}
- shows: пальцы переплетены; краска на её пальцах; кошка на его запястье
- avoid: 0.30 0.15 0.50 0.70

### yn_pov_after
Ночь Яры его глазами, после: её ухмылка на подушке рядом («теперь можно анекдот?»).
- purpose: после: её шутка вернулась
- gen: ref, 1216x832
- world: irl
- time: night
- refs: e_bed_morning_double docs/characters/yara/yara-face.png docs/characters/owner/papik-irl-full.png yn_pov_close
- prompt: {IRL7} {POV} The same small real-life flat at night as in the first image, the wide full-size DOUBLE bed with two pillows, dark, only the bluish city light from the window and a faint cold glow of the monitor. Yara is the girl of the second image: black hair in a messy high bun coming loose, freckles across her nose and cheeks, dark eyes, small paint stains on her fingers; the viewer lies on his side on the same double bed: her face is on the other pillow close by, turned to him, the duvet pulled up to her bare shoulders (black sports-top straps visible), her black hair loose and messy, a sleepy cheeky grin, freckles. Exactly one person in the picture. {HANDS} {NOTEXT}
- shows: её лицо на подушке рядом; одеяло до плеч; ухмылка
- avoid: 0.28 0.30 0.30 0.42
- yara: 0.40 0.50

### yn_pov_sleep
Ночь Яры его глазами: она спит у него на предплечье, город в окне — пауза перед утром.
- purpose: пауза перед утром
- gen: ref, 1216x832
- world: irl
- time: night
- refs: e_bed_morning_double docs/characters/yara/yara-face.png docs/characters/owner/papik-irl-full.png yn_pov_close
- prompt: {IRL7} {POV} The same small real-life flat at night as in the first image, the wide full-size DOUBLE bed with two pillows, dark, only the bluish city light from the window and a faint cold glow of the monitor. Yara is the girl of the second image: black hair in a messy high bun coming loose, freckles across her nose and cheeks, dark eyes, small paint stains on her fingers; a wider calm view from the pillow: she sleeps sprawled under the duvet on the double bed with her head on the viewer's bare forearm that enters from the bottom edge (the small black marker cat on the inside of his RIGHT wrist), her face peaceful, a paint-stained hand under her cheek; the cold blue city light from the window, the monitor dark. Exactly one person in the picture. {HANDS} {NOTEXT}
- shows: спит у него на предплечье; город в окне
- avoid: 0.36 0.28 0.28 0.38
- yara: 0.50 0.45

### e_yara_part
🪂 Яра, через год: спокойно расходятся у её бокса. День, дверь бокса открыта, обнимаются коротко, без слёз.
- purpose: тихий конец: никто не виноват
- gen: ref, 1216x832
- world: irl
- time: day
- refs: edge/garage_wide docs/characters/yara/yara-full.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} The same row of garage boxes as in the first image on a calm grey autumn day, one box door rolled open showing a small paint workshop inside (a spray booth curtain, shelves of paint cans, a blue motorcycle helmet with cat ears on a stand). In front of it Yara, the girl of the second image (black hair in a messy high bun, freckles, paint-stained charcoal-grey work coveralls with the sleeves tied around her waist over a black t-shirt), and the real-life young man of the third image ({PAPIK_OUT}, a backpack on one shoulder) hug briefly, a loose friendly hug, her cheek on his shoulder, both with calm sad small smiles, eyes closed. A few yellow leaves on the asphalt. Exactly two people, each with two hands. {HANDS} {NOTEXT}
- shows: у её бокса днём, коротко обнимаются, спокойно
- avoid: 0.32 0.23 0.12 0.17; 0.37 0.13 0.12 0.17
- yara: 0.38 0.32
- papik: 0.43 0.22
