# Арт: 06_finale/01_friday

Картинки: `data/img/06_finale/01_friday/`, сцены: `story/src/story/06_finale/01_friday/`, список id: `story/src/story/06_finale/01_friday/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch7.md`.

Из `ch7.md`:

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Картинки: `data/img/06_finale/01_friday/`. Сцены — `story/src/story/06_finale/01_friday/`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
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
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define POV: First-person point of view through the young man's own eyes (a POV shot): the viewer IS him. NO man in the frame: no male face, no male head, no male shoulders or torso, nobody else in the room; at most his own hands and forearms entering from the bottom edge of the frame, light warm skin (as the young man of the hands reference), a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist. She looks straight at the viewer.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible
- define IRINA: Irina, a 31-year-old woman, exactly the woman of the Irina reference images (docs/characters/irina): dark chestnut-brown hair with the LEFT temple cleanly shaved (a very short buzzed undercut on her left side, the scalp visible, a crisp edge), the rest of the hair swept over to her right side and braided into one long loose braid hanging over her right shoulder down to her chest, no grey hair, no glasses, a small stud earring, brown eyes, straight nose and brows, light shadows under the eyes, a calm wry half-smile
- define IRINA_WORK: burnt-orange work coveralls with the sleeves rolled up over a light t-shirt, small paint specks, worn grey sneakers, no respirator anywhere on her

## 7.1 Четыре пары и он

### phone_party_e1
IRL, Party: Kuni on the phone while he thinks about Nika's offer. Keep the same living room and guests as his arrival.
- gen: ref, 1216x832
- world: irl
- refs: art/base/06_finale/01_friday/phone_party_sofa_draft.webp art/base/06_finale/01_friday/party_sofa_ref.webp art/base/06_finale/01_friday/phone_party_foreground_ref.webp
- prompt: The FIRST image is the final composition. Keep its exact view, phone, Kuni on the screen, and the single foreground hand and wrist that hold it. All other elements, including the five seated guests, sofa, pizza, window, and wall, are in the distant background and must be STRONGLY and uniformly out of focus like a fast portrait lens: no legible faces, no sharp outlines, lights become soft bokeh. The background keeps the same five seated anime silhouettes and colors, layout and lighting, exactly as they are, with no added people. The SECOND and THIRD references establish the original party and the foreground hand respectively. Strict first-person view, no Papik in the background, no foreground head/shoulder/body, exactly one phone. The hand, phone bezel, and Kuni stay entirely sharp. {NOTEXT} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: evening

### phone_party_e1_pink
The pink twin of the base `phone_party_e1` (the picture before the Dynamic Island fix of 2026-12-21); the file came from the former `### phone_party_pink`.
- gen: edit phone_party_e1
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background. {IPHONE}
- world: irl
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: evening

### phone_party
IRL, Party: Kuni on the phone while he thinks about Nika's offer. Keep the same living room and guests as his arrival.
Быстрая правка (2026-12-21): the wide bar at the top of the screen is redrawn as the iPhone 15 Pro Dynamic Island (PhoneModelTest).
- world: irl
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: evening
- gen: edit phone_party_e1
- prompt: {QUICK_EDIT} {IPHONE} Change ONLY the top of the phone screen: replace the wide dark bar lying across the top of the screen with the Dynamic Island of an iPhone 15 Pro: a SMALL black pill-shaped cutout floating slightly below the top edge of the screen, with thin even bezels all around it; NOT a notch cut into the edge, no speaker slit. Everything else stays exactly the same: the same phone body, the same catgirl drawn on the screen, the same hand holding the phone, the same blurred party room, the same light.

### phone_balcony_wave
IRL, Balcony: «Она смотрит на него снизу вверх. Машет» — on Barsuk's balcony.
- gen: edit 05_beforeparty/10_not_two_days/phone_irl_kuni_wave
- world: irl
- prompt: {EDIT_STYLE} Exactly the same hand, the same smartphone and the same waving girl on its screen, same place and size. Change ONLY the blurred background behind the phone: now it is a night city seen from a high-rise balcony, out of focus: a metal railing, city lights, a string of fairy lights behind a glass door. No room any more. {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: night

### phone_party_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit phone_party
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background. {IPHONE}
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

## 🖼 «Камори»: та же ночь (IRL, псевдоконцовка)

Автор: «папик никуда не сдвинулся, просто теперь дрочит не код, а кисть. про людей забыл». Псевдоконцовка уходит из её
мира в IRL, в квартиру пролога (`docs/locations/apartment/`), и повторяет ночь пролога кадр в кадр: каждая картинка —
edit-вариант кадра пролога с той же камерой, только вместо клавиатуры и IDE — кисть и холст с Камори. Рифму делает
картинка, текст повторяет фразы пролога («Комната. Стол. Монитор.» → «…Мольберт.», «Так.», «Потом.», «Утром отвечу.»).

### icebreaker_irl
The real world: the IRL Papik (owner/README «два канона, не смешивать»; ArtContinuity.IrlPicturesDrawTheIrlPapik).
- gen: edit icebreaker
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only the man pulling Barsuk by the hand: he is now the real-life man from the second image: {PAPIK_OUT}. The same pose, the same place in the frame, the same action and expression. IMPORTANT: the man in the original image wears eyeglasses: REMOVE THEM, his face has no glasses and no frames at all, his bare brown eyes are visible (waves o, p: readers took the man in glasses for someone else). Everything else stays exactly the same: the other people, the place, the light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- papik: 0.42 0.30
- barsuk: 0.57 0.34

### icebreaker_irl2_grey
icebreaker_irl kept his eyeglasses through two edits (waves o, p: three readers): a glasses-only edit of it.
- gen: edit icebreaker_irl
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only one thing: the young man in the open black hoodie pulling the bearded man by the hand wears eyeglasses: REMOVE the eyeglasses from his face completely, no frames, no lenses; his bare brown eyes and eyebrows are visible, like the man in the second image. Everything else stays exactly the same: his hair, his clothes, his pose, the bearded man in the red plaid, the crowd, the kitchen, the light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- papik: 0.45 0.40

### icebreaker_irl2_crowd
The previous `icebreaker_irl2` (file in `art/base/06_finale/01_friday/`): the same Barsuk as on the balcony (w3 G#2), but a crowd of ~20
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

### icebreaker_irl2_close
Крупный план `icebreaker_irl2` для 06_finale/01_friday/Party.cpp:124: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup icebreaker_irl2 0.3626 0.6095 0.4148 0.3411
- time: evening
- world: irl
- avoid: 0.000 0.000 0.813 0.558
- prompt: the same as the first image.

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
- papik: 0.55 0.34
- varya: 0.73 0.28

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
- papik: 0.54 0.36
- varya: 0.74 0.30

### varya_armrest4
varya_armrest3 gave the glasses back to Varya and to him as well (wave r): take only his off.
- gen: edit varya_armrest3
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change only one thing: the dark-haired young man in the black hoodie coughing into his fist on the sofa wears NO eyeglasses at all: remove his glasses completely, show his bare eyes and eyebrows, like the man in the second image. The blonde woman behind the sofa KEEPS her thin round gold-rimmed glasses. Everything else stays exactly the same. {NOTEXT}
- papik: 0.54 0.36
- varya: 0.74 0.30

### varya_armrest5_e1
varya_armrest4 still had his wire glasses on and lost hers (wave w1 G#1): canon is the other way round (IRL he wears no glasses, docs/characters/varya: thin round gold-rimmed glasses).
- gen: edit varya_armrest4
- world: irl
- refs: docs/characters/owner/papik-irl-out.png docs/characters/varya/varya-face.png
- prompt: {EDIT_STYLE} Change only two things. 1) The dark-haired young man in the black hoodie coughing into his fist on the sofa wears NO eyeglasses at all: no frames, no lenses, nothing on his nose; his bare eyes and eyebrows show, like the man in the second image. 2) The blonde woman with long wavy honey hair behind the sofa now wears thin round gold-rimmed glasses, exactly like the woman in the third image. Everything else stays exactly the same: both poses, faces, clothes, the phone, the room, the light. {HANDS} {NOTEXT} {IPHONE}
- papik: 0.52 0.32
- varya: 0.72 0.29
- time: evening

### varya_armrest5
Быстрая правка (2026-12-16): make him not caughing. instead he should just casually sitting
- world: irl
- papik: 0.52 0.32
- varya: 0.72 0.29
- time: evening
- gen: edit varya_armrest5_e1
- prompt: {QUICK_EDIT} make him not caughing. instead he should just casually sitting

### ep_party_yara_out
The same party night in the hoodie he wears below on alone_drink_irl (wave o: tank top above, hoodie below on one page); Irina in the doorway (her line).
- gen: edit 99_endings/jump_nika/ep_party_yara
- world: irl
- refs: docs/characters/owner/papik-irl-out.png docs/characters/irina/irina-face.png
- prompt: {EDIT_STYLE} Change only two things. The young man with the phone who is clapped on the shoulder is now the real-life man from the second image: {PAPIK_OUT}; the same pose, the same tight forced smile, the same glowing phone. In the doorway at the back stands Irina from the third image ({IRINA}; {IRINA_WORK}) with a paper cup of coffee, looking away, clearly visible. Everything else stays exactly the same: the other people, the room, the light, the composition. {NOTEXT} {IPHONE}
- avoid: 0.30 0.30 0.40 0.50
- time: evening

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

### balcony_papik_irl
The party balcony (🐾 bold): his turn «жаль, не настоящая… а мизинец всю ночь держу» on his own face. The epilogue draws new frames (ArtContinuity.EpiloguesDrawNewFrames): papik_face2 is the chapter's flat.
- gen: ref, 1216x832
- world: irl
- time: night
- refs: balcony_barsuk_irl docs/characters/owner/papik-irl-out.png
- prompt: {STYLE} Close-up, head and shoulders, of the slim young man from the first image on the same balcony at night: {PAPIK_OUT}, the same black zip hoodie open over the white tank top, the thin gold chain. He leans on the railing, the night city lights blurred behind him, the warm light of the party room from the left. He looks down at the phone in his hand below the frame, its faint glow on his chin, a quiet thoughtful face, a small sad half smile, eyes soft. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.50 0.03 0.30 0.45
- papik: 0.54 0.27

### metro_irl_sweat
Moscow, «нет!!» after the carriage laughs: his embarrassment drawn as manga marks (full-w6-H readers asked for it; manpu are art, never Fx).
- gen: edit 05_beforeparty/05_one_shirt/metro_irl
- world: irl
- prompt: {EDIT_STYLE} Add manga embarrassment effects on the young man in the black hoodie ONLY: a strong red blush across his cheeks and nose, two or three large hand-inked teardrop sweat drops with a white highlight flying off beside his temple, a few short tension lines near his head, drawn with a pen. Keep exactly as they are: his face, hair, pose, the phone and the cable in his hands, the laughing girl in the green hoodie, the other passengers, the carriage, the light and the composition. {NOTEXT} {IPHONE}
- avoid: 0.30 0.30 0.40 0.50
- papik: 0.42 0.27
- nika: 0.63 0.37
- time: none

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

## 7.2 Тусовка

### icebreaker
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/barsuk/barsuk.webp docs/characters/barsuk/barsuk-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The doorway to the small kitchen with the tall white fridge from the first image, a crowd of guests around. {PAPIK} (third image) elbows through the crowd holding by the hand the big chubby bearded man Barsuk (second image: grey streak in dark hair, flannel shirt), who looks confused; Papik looks back over his shoulder in shock. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- papik: 0.42 0.34
- barsuk: 0.57 0.34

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
- barsuk: 0.32 0.38
- papik: 0.66 0.24

## v4: кадры, которые заменили v3

Код `story/src/story/06_finale/01_friday/` и `Edge*.cpp` стоит на новых кадрах ниже. Устаревшие v3-кадры (зонт, `party_enter`, `kuni_window`,
`movie_home`, `irina_*`, мастерская Яры, `ticket`, `bag_shirt`, `nika_call`, `e_kkkk`, `e_*dawn/door/friday`) удалены вместе с файлами.
`pinky` и `e_monitor` остались вспомогательными (`art/base/06_finale/01_friday/`): это исходники правок `pinky_glass` и `e_monitor_morning`.

### party_enter_phone
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/barsuk/barsuk.webp docs/characters/owner/papik-irl-full.png balcony_varya
- prompt: New panel for the same anime manga. {STYLE} Barsuk's living room of the first image, evening, string lights. In the foreground right {PAPIK_IRL}-like young man (second image) wearing exactly the same buttoned black shirt with sleeves rolled up as the man in the third image (NOT a tank top, NOT a hoodie) enters holding a glowing smartphone in his hand, the screen toward the room; on the grey corner sofa four couples look at him and one girl hides a smile. Nobody else beside him: no second person, no umbrella. {HANDS} {NOTEXT} {IPHONE}

### pinky_glass
- gen: edit pinky
- world: irl
- prompt: {EDIT_STYLE} Remove the large girl completely: the maid girl sitting on the sofa armrest is GONE, there is no full-size girl in the frame at all and the armrest is empty. Instead the man (keep him, his shirt, watch and the sofa with pizza boxes) holds a modern smartphone upright on his knee, its glowing screen toward the viewer; on the screen a TINY version of the same girl (the small maid with navy hair and cat ears, short puffed sleeves, bare forearms) is seen full height inside the glass, pressing her little palm flat against the inside of the glass; his little finger touches the glass exactly at her little finger from outside. Exactly ONE girl in the whole image and she is only on the phone screen, small. Exactly five fingers on each hand. {NOTEXT} {IPHONE}

### ep_party_phone
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/barsuk/barsuk.webp party_enter_phone docs/characters/barsuk/barsuk-full.png docs/characters/varya/varya-full.png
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

## Сёстры и ИТД: 7.10 «Чаты Куни», «что стало с ними», титры, стингер

Персонажи: `docs/characters/yuki/` (Юки — сестра: внешность Куни, но белые волосы, янтарные глаза, без усов; колокольчик
только у Куни), `docs/characters/itd-chan/` (лисодевочка: рыжие волосы и глаза, лисьи уши и хвост, свободная белая
футболка, чокер «ИТД» без колокольчика). Аватарки — вспомогательные (`art/base/06_finale/01_friday/`), идут в `refs` экранов. Экран
телефона нарисован артом (аватарка, пузырь голосового, цифры длительности — цифры не зависят от языка), текст поверх —
движок (`screen()` + `screenArea()` в сценарии).

### phone_party_conf
Глава 9 и дальше, высокий self (Moment::KUNI_SHOWED_HER_OWN_LOOK): её собственный образ на экране на вечеринке (full-w5-G p39–41: на экране снова форма горничной, хотя в гл. 10 она «выбрала сама» топ и юбку, оба читателя).
- gen: edit phone_party
- refs: 06_finale/03_morning/conf_kitchen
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
телефона стоял тут третью страницу подряд (story/tests/layout/RepeatedFrameTest.cpp).
- gen: closeup phone_party 0.3561 0.2000 0.3079 0.3000
- time: night
- world: irl
- avoid: 0.17 0.00 0.65 1.00; 0.39 0.31 0.16 0.23
- kuni: 0.47 0.46
- has: bell
- prompt: the same as the first image, redrawn sharp: keep EXACTLY the black phone frame and the edges of the screen, his fingers holding the phone at both sides, the blurred party behind it; the girl stays a drawing ON the phone screen, the same black maid dress with the white apron and frills. One fix only: a small round shiny GOLDEN bell, clearly yellow-gold, hangs on the front of her black choker. {IPHONE}

### phone_party_close_pink
Ep. party, «Куня замирает. Руки скрещены — так она прячется.»: крупно экран, её лицо и скрещённые руки (`phone_party_pink`). Общий план
телефона стоял тут третью страницу подряд (story/tests/layout/RepeatedFrameTest.cpp).
- gen: closeup phone_party_pink 0.3561 0.2000 0.3079 0.3000
- time: evening
- world: irl
- avoid: 0.17 0.00 0.65 1.00; 0.39 0.31 0.16 0.23
- kuni: 0.47 0.46
- has: bell
- prompt: the same as the first image, redrawn sharp: keep EXACTLY the black phone frame and the edges of the screen, his fingers holding the phone at both sides, the blurred party behind it; the girl stays a drawing ON the phone screen, the same black maid dress with the white apron and frills. One fix only: a small round shiny GOLDEN bell, clearly yellow-gold, hangs on the front of her black choker. Her cat TAIL and cat ears are BLUE (the same navy-to-sky blue as the first close-up of her), NOT pink: only the ends of her hair are pink. {IPHONE}

### phone_party_close_conf
Ep. party, «Куня замирает. Руки скрещены — так она прячется.»: крупно экран, её лицо и скрещённые руки (`phone_party_conf`). Общий план
телефона стоял тут третью страницу подряд (story/tests/layout/RepeatedFrameTest.cpp).
- gen: closeup phone_party_conf 0.3561 0.2000 0.3079 0.3000
- time: night
- world: irl
- avoid: 0.17 0.00 0.65 1.00; 0.39 0.31 0.17 0.23
- kuni: 0.47 0.45
- has: bell
- prompt: the same as the first image.

### phone_party_close_conf_pink
Ep. party, «Куня замирает. Руки скрещены — так она прячется.»: крупно экран, её лицо и скрещённые руки (`phone_party_conf_pink`). Общий план
телефона стоял тут третью страницу подряд (story/tests/layout/RepeatedFrameTest.cpp).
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
- refs: 06_finale/03_morning/conf_kitchen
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
- refs: 06_finale/03_morning/conf_kitchen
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

## full-w6-I2

### alone_drink_irl3
💀 the party alone: on alone_drink_irl2 he had a plain mop of hair and another face, on the balcony a page later he has the undercut (reader review full-w6-I2 p35, both readers).
- gen: edit alone_drink_irl2
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} Change ONLY the head of the dark-haired young man in the open black hoodie sitting alone in the middle of the sofa with a glass: give him the hair and face of the man in the second image: dark chestnut-brown hair, the sides shaved short (undercut), the longer messy top swept into a fringe to one side, brown eyes, tired dark circles under the eyes, a thin gold chain necklace on his neck over the white top. No glasses. Everything else stays exactly the same: his pose, the glass, the hoodie, the other people, the sofa, the pizza, the room, the evening light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.42 0.50 0.05 0.06
- papik: 0.45 0.53
- time: evening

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
Прежняя `balcony_barsuk_phone_irl` (файл в `art/base/06_finale/01_friday/`): телефон не по канону (две камеры вертикально (X/XS)); база правки телефона (автор, 2026-11-22).
- gen: edit balcony_barsuk_irl_onecig
- refs: docs/characters/barsuk/barsuk-face.png docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} The same balcony at night, the same two men in the same clothes, the same places in the frame, the same light and composition. Change only their poses: the slim young man in the black hoodie on the right has turned a little away from the railing and holds his phone up in both hands in front of his chest, looking down at its screen with a soft, warm, absent face, a tiny smile, the cold glow of the screen on his face; the screen faces him, we see only the back of the phone. Barsuk on the left keeps leaning on the railing with the one cigarette in his fingers, but has turned his head to the slim man and looks at HIM, not at the phone, with a mocking, skeptical squint, one eyebrow up. {HANDS} {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### balcony_barsuk_phone_irl
🐾 балкон, «она там, да? ты в экран смотришь, как дебил.»: он смотрит в телефон, Барсук повернулся к нему, на экран не
смотрит. `balcony_barsuk_irl_onecig` тем же общим планом стоял тут третью страницу подряд (story/tests/layout/RepeatedFrameTest.cpp).
- gen: edit balcony_barsuk_phone_irl_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone in the hand of the young man on the right: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: both men, their faces, hair, clothes and poses, the cigarette and its smoke, the railing, the night city, the lit room behind the glass door, the light and the framing. Exactly one such phone. No text, no letters.
- world: irl
- avoid: 0.20 0.20 0.55 0.75; 0.22 0.24 0.15 0.26; 0.58 0.08 0.15 0.27
- barsuk: 0.29 0.37
- papik: 0.65 0.22
- time: night

### varya_armrest5_sweat_e1
«А ты правда любишь Куни?» — he chokes on it: the cough drawn as manga marks (reader review full-w7-G p41, both readers asked for sweat).
- gen: edit varya_armrest5
- world: irl
- prompt: {EDIT_STYLE} Add manga embarrassment marks on the young man in the black hoodie ONLY, who coughs into his fist: a strong red blush across his cheeks and nose, two or three large hand-inked teardrop sweat drops with a white highlight flying off beside his temple, a few short tension lines by his head, drawn with a pen. Keep exactly as they are: his face, hair, pose and fist at his mouth, the phone, the blonde girl with round glasses on the armrest and her face, the sofa, the room, the evening light, the composition. Only ONE pair of glasses in the whole picture: the one on her face; nothing lies on the sofa armrest. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.30 0.30 0.40 0.50; 0.45 0.22 0.15 0.25; 0.65 0.17 0.13 0.20
- papik: 0.53 0.36
- varya: 0.71 0.27
- time: evening

### varya_armrest5_sweat
Быстрая правка (2026-12-16): change HIS eyes to anime dark brown color
- world: irl
- avoid: 0.30 0.30 0.40 0.50; 0.45 0.22 0.15 0.25; 0.65 0.17 0.13 0.20
- papik: 0.53 0.36
- varya: 0.71 0.27
- time: evening
- gen: edit varya_armrest5_sweat_e1
- prompt: {QUICK_EDIT} change HIS eyes to anime dark brown color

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

## full-w8-I2

### alone_drink_irl3_gloom
💀 the party alone: «Скучно. Как всегда.» on an empty face (full-w8-I2 p36, both readers asked for gloom).
- gen: edit alone_drink_irl3
- world: irl
- prompt: {EDIT_STYLE} Add a manga gloom effect on the dark-haired young man in the open black hoodie sitting alone in the middle of the sofa with a glass ONLY: dense dark vertical hatching lines hanging down from above over his forehead and eyes, his eyes shadowed under them, a small dark scribbled cloud of hatching above his head. Keep exactly as they are: his face, hair and undercut, the glass, the hoodie, the other people laughing, the sofa, the pizza, the room, the evening light, the composition. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.42 0.52 0.04 0.05
- papik: 0.44 0.55
- time: evening

## 7.11 Пятница с Ярой: тусич, балкон, кошка на запястье, ночь (WP3, 2026-12-03)

Одна вечеринка за прохождение (`06_finale/01_friday/PartyYara.cpp`, `06_finale/01_friday/YaraNight.cpp`): они приходят вместе, Варя и Барсук их шипперят,
компания сидит до балкона и говорит о работе Яры; после кошки маркером на запястье (жест `gesture::Hold`) друзья шипперят их сильнее; выход с «спроси хотя бы»,
и, если оба сказали «да», ночь у него. Яра — канон `docs/characters/yara` (не `yara-edge.png`: это только день края).
Его кровать — двуспальная (`e_bed_morning_double`).

### py_arrive_e1
7.11 Яра: они входят вместе; Варя вскакивает («ты нам не говорил, что придёшь не один!»), Барсук ухмыляется. Телефона в руке нет.
- purpose: они пришли вдвоём, друзья это видят и радуются
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: alone_drink_irl2 docs/characters/yara/yara-party.png docs/characters/owner/papik-irl-out.png docs/characters/varya/varya-face.png docs/characters/barsuk/barsuk-full.png
- prompt: New panel for the same anime manga, the same art style and the same warm living room of a friends' apartment party at night as the first image: string lights (fairy lights) under the ceiling, a sofa, pizza boxes and bottles on the low table, a big window with city lights. On the RIGHT, just inside the doorway, two people walk in TOGETHER side by side: the real-life young man of the third image ({PAPIK_OUT}), his hands in the pockets of his hoodie, NO phone in his hands, a shy embarrassed half-smile; and close beside him, a half step ahead, Yara, the girl of the second image: black hair in a messy high bun, freckles, a relaxed cocky grin, a light grey zip hoodie worn over a black top, black cargo pants, blue and red paint on her hands, white sneakers. In the middle of the room Varya (fourth image: long wavy honey-blonde hair, round thin gold-rimmed glasses, a cream knitted cardigan) has jumped up from the sofa, eyes wide, mouth open in delighted surprise, pointing at the two of them; beside her Barsuk (fifth image: a bearded man with a grey streak in his dark hair, a red-and-black plaid flannel shirt open over a dark grey t-shirt) leans back on the sofa with raised eyebrows and a big knowing grin. Two more young people on the sofa in the background. Exactly these people, each with two hands. {HANDS} {NOTEXT}
- shows: они вдвоём в дверях; Варя вскочила и показывает на них; Барсук ухмыляется
- phone: none
- avoid: 0.71 0.11 0.12 0.17; 0.82 0.11 0.12 0.17; 0.38 0.21 0.12 0.17; 0.08 0.17 0.12 0.17
- papik: 0.77 0.29
- yara: 0.89 0.35
- varya: 0.39 0.42
- barsuk: 0.16 0.51

### py_arrive
Быстрая правка (2026-12-18): remove the black haired girl behind guy's red shirt
- purpose: они пришли вдвоём, друзья это видят и радуются
- world: irl
- time: evening
- shows: они вдвоём в дверях; Варя вскочила и показывает на них; Барсук ухмыляется
- phone: none
- avoid: 0.71 0.11 0.12 0.17; 0.82 0.11 0.12 0.17; 0.38 0.21 0.12 0.17; 0.08 0.17 0.12 0.17
- papik: 0.77 0.29
- yara: 0.89 0.35
- varya: 0.39 0.42
- barsuk: 0.16 0.51
- gen: edit py_arrive_e1
- prompt: {QUICK_EDIT} remove the black haired girl behind guy's red shirt

### py_company_e1
7.11 Яра: после приветствия компания расселась за столом. Барсук и Варя слева, Яра рядом с Варей, Папик справа близко к Яре; фоновая пара у балкона. Разговор о работе занимает четыре панели на первой странице: вопрос Вари и ответ Яры идут отдельными портретами, её история о клиентах — двумя кадрами на общей рассадке. На второй странице Яра зовёт его на балкон, Барсук и Варя подшучивают, затем отдельный кадр даёт реакцию Яры.
- purpose: Яра впервые проводит время со всей компанией; Папик рядом, можно шептаться
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: py_arrive docs/characters/yara/yara-party.png
- prompt: One wide anime manga panel for the same visual novel. Reference 1 is the exact warm friends apartment and its party atmosphere; preserve the room, furniture, warm string lights, window and balcony door. Use reference 2 for Yara's current clean face, hair and party clothes. Recompose the same evening after the arrival: Barsuk lounges comfortably at the far left end of the gray sofa. Varya sits immediately beside him, turned toward Yara. Yara sits beside Varya at the inner end of the sofa. Papik sits on a chair at the right corner of the coffee table, diagonally opposite Barsuk but close to Yara, within whispering distance. Keep one background couple by the balcony and the partially visible party guest behind Barsuk from the room reference. Exactly one of each main character. No other sofa guests. No text, no letters, no speech bubbles, no word balloons, no caption boxes, no blank panels, no graphic overlays.
- shows: Барсук вальяжно на левом краю дивана; рядом Варя и Яра; Папик близко к Яре по другую сторону стола; пара у балкона
- avoid: 0.1 0.35 0.16 0.24; 0.3 0.34 0.14 0.24; 0.53 0.34 0.14 0.24; 0.75 0.34 0.16 0.24
- papik: 0.8 0.49
- yara: 0.6 0.48
- varya: 0.39 0.48
- barsuk: 0.17 0.48

### py_company_e2
Быстрая правка (2026-12-18): turn the black haired girl towards left (to the guy with red shirt), including her body and knees
- purpose: Яра впервые проводит время со всей компанией; Папик рядом, можно шептаться
- world: irl
- time: evening
- shows: Барсук вальяжно на левом краю дивана; рядом Варя и Яра; Папик близко к Яре по другую сторону стола; пара у балкона
- avoid: 0.1 0.35 0.16 0.24; 0.3 0.34 0.14 0.24; 0.53 0.34 0.14 0.24; 0.75 0.34 0.16 0.24
- papik: 0.8 0.49
- yara: 0.6 0.48
- varya: 0.39 0.48
- barsuk: 0.17 0.48
- gen: edit py_company_e1
- prompt: {QUICK_EDIT} turn the black haired girl towards left (to the guy with red shirt), including her body and knees

### py_company
Быстрая правка (2026-12-18): remove the dark haired girl behind the guy's red shirt.
- purpose: Яра впервые проводит время со всей компанией; Папик рядом, можно шептаться
- world: irl
- time: evening
- shows: Барсук вальяжно на левом краю дивана; рядом Варя и Яра; Папик близко к Яре по другую сторону стола; пара у балкона
- avoid: 0.1 0.35 0.16 0.24; 0.3 0.34 0.14 0.24; 0.53 0.34 0.14 0.24; 0.75 0.34 0.16 0.24
- papik: 0.8 0.49
- yara: 0.6 0.48
- varya: 0.39 0.48
- barsuk: 0.17 0.48
- gen: edit py_company_e2
- prompt: {QUICK_EDIT} remove the dark haired girl behind the guy's red shirt.

### py_balcony
7.11 Яра: «пошли подышим» — она уводит его на балкон, их свой момент. По бутылке пива, не больше.
- purpose: они вдвоём, её инициатива, легко и тепло
- gen: ref, 1216x832
- world: irl
- time: night
- refs: balcony_barsuk_irl_onecig docs/characters/yara/yara-party.png docs/characters/owner/papik-irl-out.png
- prompt: New panel for the same anime manga, the same art style and the same small apartment balcony at night as the first image: the metal rail, the city lights below, warm light and string lights from the room through the open balcony door behind. Yara, the girl of the second image (black hair in a messy high bun, freckles, a light grey zip hoodie worn over a black top, black cargo pants and white sneakers, paint on her hands), stands inside the narrow balcony by the rail with a bottle of beer, leaning towards him, laughing with her nose wrinkled, the other hand pulling at the sleeve of his hoodie to draw him closer. The real-life young man of the third image ({PAPIK_OUT}) stands by the rail with a bottle of beer, looking down at her, a surprised warm smile, a light blush. Only these two people. {HANDS} {NOTEXT}
- shows: балкон ночью; она тянет его за рукав сесть рядом; по бутылке пива
- avoid: 0.25 0.17 0.12 0.17; 0.76 0.04 0.12 0.17
- yara: 0.38 0.36
- papik: 0.64 0.20

### py_balcony_ask
7.11 Яра смотрит на него, серьёзна, он рядом — кадр его мысли о Нике на балконе (`nikaInHisHead`, только когда Ника ждёт ответа).
- purpose: он не говорит ей ни слова; она смотрит прямо, не ревнует
- gen: edit py_balcony
- world: irl
- time: night
- prompt: {EDIT_STYLE} Change only the two people's poses and faces: the young man now sits on the floor of the balcony beside her stool with his back against the rail and his beer in his hands, looking ahead; Yara no longer laughs: she looks straight at him, serious and calm, her chin resting on her hand, the beer bottle on her knee. Everything else stays exactly the same: the balcony, the rail, the city lights, the light from the room, their clothes and faces. {HANDS} {NOTEXT}
- shows: она серьёзно смотрит на него; он сидит у перил
- avoid: 0.26 0.21 0.12 0.17; 0.76 0.07 0.12 0.17
- yara: 0.32 0.30
- papik: 0.63 0.22

### py_wrist
7.11 Яра: кошка маркером на внутренней стороне его запястья — готова. Последний кадр жеста `gesture::Hold`.
- purpose: живое, без Ctrl+Z: её кошка на нём
- gen: ref, 1216x832
- world: irl
- time: night
- refs: py_balcony docs/characters/yara/yara-party.png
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

### py_company_cat_e1
7.11 Яра: они вернулись с балкона. Компания замечает кошку на его запястье и немедленно их шипперит.
- purpose: рисунок на виду у друзей; Варя и Барсук сговариваются свести их
- gen: ref, 1216x832
- world: irl
- time: evening
- refs: py_company py_wrist docs/characters/yara/yara-party.png docs/characters/owner/papik-irl-out.png docs/characters/varya/varya-full.png docs/characters/barsuk/barsuk-full.png
- prompt: One wide anime manga panel for the immediate continuation of the first reference in the same party, same camera, exact room, lighting, and seated positions. Reference 1 is the selected previous frame: preserve its character designs, furniture, table, background couple by the balcony, and the partially visible guest behind Barsuk. Reference 2 shows the exact small black sitting-cat drawing to copy onto the inside of Papik's right wrist. References 3–6 are the current canonical appearance of Yara, Papik, Varya and Barsuk; preserve their faces, hair and clothes. Keep all four main characters in precisely the same seats and relative positions: Barsuk lounges left; Varya next to him; Yara next to Varya; Papik close to Yara at the right corner of the coffee table. This is after they have returned from the balcony. Papik has naturally lifted his right forearm above the table so the small cat drawing is visible to the others. Yara sits close beside him, amused but still a little reserved. Varya has just noticed the drawing and leans forward with delighted surprise. Barsuk grins and points gently toward the cat as if teasing them. Keep the cat mark small, clear and accurate like reference 2, on the inside of Papik's right wrist only. Keep the same background guests in the same places; add and remove nobody. Do not shift the sofa, table, camera or main seating. No text, no letters, no speech bubbles, no word balloons, no caption boxes, no blank panels, no graphic overlays.
- shows: Папик показывает запястье с кошкой; Варя и Барсук заметили рисунок и улыбаются; Яра рядом с Папиком
- needs: py_company py_wrist
- avoid: 0.19 0.29 0.16 0.23; 0.36 0.34 0.15 0.23; 0.54 0.3 0.14 0.22; 0.75 0.28 0.15 0.23
- papik: 0.79 0.44
- yara: 0.61 0.43
- varya: 0.39 0.45
- barsuk: 0.16 0.46

### py_company_cat
Быстрая правка (2026-12-18): remove the black haired girl behind guy's red shirt
- purpose: рисунок на виду у друзей; Варя и Барсук сговариваются свести их
- world: irl
- time: evening
- shows: Папик показывает запястье с кошкой; Варя и Барсук заметили рисунок и улыбаются; Яра рядом с Папиком
- needs: py_company py_wrist
- avoid: 0.19 0.29 0.16 0.23; 0.36 0.34 0.15 0.23; 0.54 0.3 0.14 0.22; 0.75 0.28 0.15 0.23
- papik: 0.79 0.44
- yara: 0.61 0.43
- varya: 0.39 0.45
- barsuk: 0.16 0.46
- gen: edit py_company_cat_e1
- prompt: {QUICK_EDIT} remove the black haired girl behind guy's red shirt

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
- refs: py_condoms docs/characters/yara/yara-party.png docs/characters/owner/papik-irl-out.png
- prompt: New panel for the same anime manga, the same art style and the same narrow hallway of the first image at night: coats on hooks, boots on the floor, warm light. Yara, the girl of the second image (black hair in a messy high bun, freckles, a light grey zip hoodie worn over a black top, black cargo pants and white sneakers), sits on a small shoe bench lacing up her white sneaker and looks up at him with a calm, slightly amused, attentive look. The real-life young man of the third image ({PAPIK_OUT}) stands in front of her by the door, already in his hoodie, one hand rubbing the back of his neck, the other hand in his pocket, nervous. Exactly two people, each with two hands. {HANDS} {NOTEXT}
- shows: она шнурует ботинок и смотрит на него снизу; он мнётся у двери
- avoid: 0.32 0.48 0.12 0.17; 0.66 0.12 0.12 0.17
- yara: 0.38 0.34
- papik: 0.65 0.19

### yn_door_e1
7.11 ночь: его квартира, темно; она первой тянет его к себе за худи, дверь ещё не закрыта.
- purpose: её желание, её инициатива; взаимно
- gen: ref, 1216x832
- world: irl
- time: night
- refs: 99_endings/paw/e_bed_morning_double docs/characters/yara/yara-full.png docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} The same small real-life flat as in the first image, but at night: dark, only the cold light of the stairwell falling in through the half-open front door and the city lights in the window. Just inside the door Yara, the girl of the second image (black hair in a messy high bun, freckles, paint-stained charcoal-grey work coveralls with the top half pulled down and the sleeves tied around her waist over a black t-shirt), stands on tiptoe and pulls the young man towards her by the open front of his black zip hoodie, smiling against his lips, eyes half closed; the real-life young man of the third image ({PAPIK_OUT}) leans down to her, one hand on the door frame, the other on her waist, a flustered happy smile. Both fully dressed. Exactly two people, each with two hands. {HANDS} {NOTEXT}
- shows: она тянет его к себе за худи; дверь приоткрыта; темно
- avoid: 0.65 0.21 0.12 0.17; 0.70 0.13 0.12 0.17
- yara: 0.42 0.25
- papik: 0.48 0.19

### yn_door_e2
Быстрая правка (2026-12-14): replace the background, bed, window and room with plain wall
- purpose: её желание, её инициатива; взаимно
- world: irl
- time: night
- shows: она тянет его к себе за худи; дверь приоткрыта; темно
- avoid: 0.65 0.21 0.12 0.17; 0.70 0.13 0.12 0.17
- yara: 0.42 0.25
- papik: 0.48 0.19
- gen: edit yn_door_e1
- prompt: {QUICK_EDIT} replace the background, bed, window and room with plain wall

### yn_door
7.11 ночь: у приоткрытой входной двери Яра тянет его к себе за худи. Они тихо смеются. Слева из спальни падает синий свет.
- purpose: её желание, её инициатива; взаимно
- world: irl
- time: night
- shows: она тянет его к себе за худи; дверь приоткрыта; темно
- avoid: 0.61 0.22 0.14 0.13
- yara: 0.67 0.31
- papik: 0.71 0.30
- gen: ref, 1264x848
- refs: yn_door_e2 docs/characters/yara/yara-party.png docs/characters/owner/papik-irl-out.png
- frozen: выбранный автором вариант 3 по Blender-референсу квартиры
- prompt: Cold digital manga panel looking into the dark apartment hallway. Blue light grazes a rumpled bed through the opening on the left. Dark wood laminate, an intercom and a coat rack. Warm stairwell light spills around the textured front door with a peephole on the right. Yara wears her grey party hoodie, dark cargo trousers and hoop earrings, pulling Papik closer by his black hoodie as they softly laugh. Matte surfaces, soft painted shadows, fine linework. {NOTEXT}

### yn_pov_close
7.11 ночь его глазами (автор 2026-12-03: длиннее, от первого лица, мужика в кадре нет; одеты — автор ретуширует). Её ухмылка близко, пальцы в краске тянут вниз молнию его худи: «по технике безопасности положен анекдот».
- purpose: её инициатива и шутка, которая на такт длиннее
- gen: ref, 1216x832
- world: irl
- time: night
- refs: 99_endings/paw/e_bed_morning_double docs/characters/yara/yara-face.png docs/characters/owner/papik-irl-full.png yn_door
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
- refs: 99_endings/paw/e_bed_morning_double docs/characters/yara/yara-face.png docs/characters/owner/papik-irl-full.png yn_pov_close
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
- refs: 99_endings/paw/e_bed_morning_double docs/characters/yara/yara-face.png docs/characters/owner/papik-irl-full.png yn_pov_close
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
- refs: 99_endings/paw/e_bed_morning_double docs/characters/yara/yara-face.png docs/characters/owner/papik-irl-full.png yn_pov_close py_wrist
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
- refs: 99_endings/paw/e_bed_morning_double docs/characters/yara/yara-face.png docs/characters/owner/papik-irl-full.png yn_pov_close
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
- refs: 99_endings/paw/e_bed_morning_double docs/characters/yara/yara-face.png docs/characters/owner/papik-irl-full.png yn_pov_close
- prompt: {IRL7} {POV} Close-up on the pillow of the same double bed as in the first image, the same dark bluish light: her BARE slender arm (no sleeve, no coveralls) and hand with small paint stains on the fingers and the viewer's BARE forearm (no sleeve) and hand (a thin gold bracelet on his RIGHT wrist, the small black marker cat on the inside of that wrist) with fingers laced together, pressed into the pillow beside a few strands of her black hair. No faces. Exactly two hands. {HANDS} {NOTEXT}
- shows: пальцы переплетены; краска на её пальцах; кошка на его запястье
- avoid: 0.30 0.15 0.50 0.70

### yn_pov_after
Ночь Яры его глазами, после: её ухмылка на подушке рядом («теперь можно анекдот?»).
- purpose: после: её шутка вернулась
- gen: ref, 1216x832
- world: irl
- time: night
- refs: 99_endings/paw/e_bed_morning_double docs/characters/yara/yara-face.png docs/characters/owner/papik-irl-full.png yn_pov_close
- prompt: {IRL7} {POV} The same small real-life flat at night as in the first image, the wide full-size DOUBLE bed with two pillows, dark, only the bluish city light from the window and a faint cold glow of the monitor. Yara is the girl of the second image: black hair in a messy high bun coming loose, freckles across her nose and cheeks, dark eyes, small paint stains on her fingers; the viewer lies on his side on the same double bed: her face is on the other pillow close by, turned to him, the duvet pulled up to her bare shoulders (black sports-top straps visible), her black hair loose and messy, a sleepy cheeky grin, freckles. Exactly one person in the picture. {HANDS} {NOTEXT}
- shows: её лицо на подушке рядом; одеяло до плеч; ухмылка
- avoid: 0.28 0.30 0.30 0.42
- yara: 0.39 0.43

### yn_pov_sleep
Ночь Яры его глазами: она спит у него на предплечье, город в окне — пауза перед утром.
- purpose: пауза перед утром
- gen: ref, 1216x832
- world: irl
- time: night
- refs: 99_endings/paw/e_bed_morning_double docs/characters/yara/yara-face.png docs/characters/owner/papik-irl-full.png yn_pov_close
- prompt: {IRL7} {POV} The same small real-life flat at night as in the first image, the wide full-size DOUBLE bed with two pillows, dark, only the bluish city light from the window and a faint cold glow of the monitor. Yara is the girl of the second image: black hair in a messy high bun coming loose, freckles across her nose and cheeks, dark eyes, small paint stains on her fingers; a wider calm view from the pillow: she sleeps sprawled under the duvet on the double bed with her head on the viewer's bare forearm that enters from the bottom edge (the small black marker cat on the inside of his RIGHT wrist), her face peaceful, a paint-stained hand under her cheek; the cold blue city light from the window, the monitor dark. Exactly one person in the picture. {HANDS} {NOTEXT}
- shows: спит у него на предплечье; город в окне
- avoid: 0.36 0.28 0.28 0.38
- yara: 0.50 0.45

## Проводы (маршрут переезда, `Farewell.cpp`)

Поздний вечер той же пятницы, после тусича: гости расходятся, Барсук считает, кто придёт в следующую пятницу. Он
выходит курить, Папик за ним и на балконе говорит, что завтра уезжает в Москву насовсем. Балкон — тот же, что
`balcony_barsuk_irl_onecig` (первый референс каждой картинки цепочки — предыдущий кадр балкона), только позже: в городе
горит меньше окон. Телефона у Папика в руках нет (на маршруте «один» он дома; с Куней — в кармане, её кадр —
`phone_balcony_wave`).

- define BARSUK: Barsuk, exactly the big bearded man of the Barsuk reference images: a big broad slightly chubby kind man of about 25, short dark hair with a single grey-white streak at the front like a badger, short full dark beard; red and black flannel shirt open over a dark t-shirt, dark jeans, a plain gold wedding ring on his right ring finger
- define VARYA: Varya, exactly the woman of the Varya reference image: long wavy honey-blonde hair worn loose, round thin gold-rimmed glasses, warm hazel eyes, freckles, a cream knitted cardigan over a dusty-pink top, a long soft brown skirt, a plain gold wedding ring on her right ring finger

### fw_room_late
Конец тусича: та же комната, что на входе (`party_enter_irl`), только поздно: коробки пиццы пустые, одна пара
надевает куртки, Барсук посреди комнаты машет им — «в следующую пятницу все» (нарисовался взмах, а не счёт на пальцах). Папик справа, руки
в карманах худи, без телефона.
- purpose: страх Барсука (пятницы кончатся) в его счёте; Папик знает, что его в следующую пятницу не будет
- gen: edit party_enter_irl
- world: irl
- refs: docs/characters/barsuk/barsuk-full.png docs/characters/barsuk/barsuk-face.png
- prompt: {EDIT_STYLE} The same living room with the fairy lights, the sofa, the window with the night city and the young man in the black hoodie standing on the right, the same camera. It is late now: the pizza boxes are empty and open, empty glasses and bottles on the table, fewer people. The young man has NO phone: both his hands are in the pockets of his hoodie, he looks across the room at the big bearded man. {BARSUK} (second and third images) stands in the middle of the room by the table, facing the sofa, counting on the fingers of one raised hand, a cheerful bossy grin. On the left one couple has stood up from the sofa and puts on their jackets to leave, laughing; the others are gone, the sofa half empty. {HANDS} {NOTEXT} {KAWAII7}
- avoid: 0.62 0.05 0.25 0.45
- phone: none
- barsuk: 0.50 0.33
- papik: 0.78 0.25
- time: night

### fw_balcony_late
Тот же балкон позже: Барсук прикуривает новую сигарету, ладони домиком у зажигалки, огонёк; Папик рядом у перил,
руки на перилах, без телефона.
- purpose: «пошли покурим» — «ты ж не куришь» — «постою»: они одни
- gen: edit balcony_barsuk_irl_onecig
- world: irl
- prompt: {EDIT_STYLE} The same balcony, the same two men in the same clothes and places, the same camera. It is later at night: fewer windows lit in the city, the sky darker. The big bearded man on the left now lights a NEW cigarette in his mouth: both his hands are cupped around a small lighter flame at his lips, the warm flame lighting his beard from below; no other cigarette. The slim young man in the black hoodie on the right rests both hands on the railing, looking down at the city, quiet; no phone anywhere. {HANDS} {NOTEXT} {KAWAII7}
- avoid: 0.30 0.30 0.40 0.50; 0.22 0.24 0.15 0.26; 0.58 0.08 0.15 0.27
- phone: none
- barsuk: 0.30 0.40
- papik: 0.66 0.20
- time: night

### fw_barsuk_laugh
«ага. ты. в Москву.»: Барсук ржёт, запрокинув голову, тычет сигаретой в его сторону. Папик серьёзен.
- purpose: сначала шутка
- gen: edit fw_balcony_late
- world: irl
- prompt: {EDIT_STYLE} The same balcony, the same two men, the same camera and light. Change: the big bearded man on the left laughs loudly with his head thrown back, eyes squeezed shut, mouth open, holding the lit cigarette between two fingers and pointing it at the young man; no lighter now. The slim young man in the black hoodie on the right has turned to him and looks at him seriously, not laughing, his hands on the railing. {HANDS} {NOTEXT} {KAWAII7}
- avoid: 0.30 0.30 0.40 0.50; 0.22 0.20 0.15 0.26; 0.58 0.08 0.15 0.27
- phone: none
- barsuk: 0.27 0.36
- papik: 0.66 0.20
- time: night

### fw_barsuk_still
«…погоди. серьёзно?»: смех кончился. Барсук смотрит на него, рот приоткрыт, сигарета забыта в пальцах, длинный
столбик пепла.
- purpose: до него дошло
- gen: edit fw_barsuk_laugh
- world: irl
- prompt: {EDIT_STYLE} The same balcony, the same two men, the same camera and light. Change only the big bearded man on the left: he has stopped laughing, he stares at the young man, his mouth a little open, eyebrows up, stunned; the forgotten cigarette hangs low in his fingers by the railing with a long curved column of grey ash on its tip. The young man stays as he is. {HANDS} {NOTEXT} {KAWAII7}
- avoid: 0.30 0.30 0.40 0.50; 0.22 0.22 0.15 0.26; 0.58 0.08 0.15 0.27
- phone: none
- barsuk: 0.27 0.37
- papik: 0.66 0.20
- time: night

### fw_barsuk_city
Он отвернулся к городу: выпрямился, грудь вперёд, руки сцеплены сзади на пояснице (его поза на ходу), сигарета в
сцепленных пальцах дымит. Молчит.
- purpose: тишина; страх, который он не скажет вслух
- gen: edit fw_barsuk_still
- world: irl
- refs: docs/characters/barsuk/barsuk-walk.png docs/characters/barsuk/barsuk-face.png
- prompt: {EDIT_STYLE} The same balcony, the same two men, the same camera and light. Change only the big bearded man on the left: he has straightened up from the railing and turned away towards the night city on the left, standing upright with his chest pushed out and shoulders back, chin slightly up, BOTH hands clasped behind his back at the small of his back exactly like in the second image; the lit cigarette is held in his clasped fingers behind his back, a thin curl of smoke rising from it. We see him in three-quarter view from behind, his face in profile looking at the city, his jaw set. The young man on the right stays as he is, looking at him. His hair is exactly as on the Barsuk reference: short DARK, almost black hair with ONE single grey-white streak only at the front of his fringe; the rest of his hair, the sides and the back are dark, NOT grey. {HANDS} {NOTEXT} {KAWAII7}
- avoid: 0.22 0.22 0.15 0.26; 0.58 0.08 0.15 0.27
- phone: none
- barsuk: 0.28 0.25
- papik: 0.66 0.18
- time: night

### fw_barsuk_glad
«рад за тебя, отшельник. честно.»: он обернулся через плечо, кривая широкая ухмылка, глаза блестят. Руки так и
сцеплены сзади.
- purpose: его радость и его потеря в одном лице
- gen: edit fw_barsuk_city
- world: irl
- refs: docs/characters/barsuk/barsuk-face.png
- prompt: {EDIT_STYLE} The same balcony, the same two men, the same camera and light. Change only the big bearded man on the left: he has turned his head back over his shoulder to the young man, with a wide crooked grin, his eyes wet and shining with held-back tears, crinkled; his hands still clasped behind his back with the cigarette. His hair is exactly as on the Barsuk reference: short DARK, almost black hair with ONE single grey-white streak only at the front of his fringe; the rest of his hair, the sides and the back are dark, NOT grey. {HANDS} {NOTEXT} {KAWAII7}
- avoid: 0.22 0.22 0.15 0.26; 0.58 0.08 0.15 0.27
- phone: none
- barsuk: 0.28 0.27
- papik: 0.66 0.18
- time: night

### fw_varya_hug
Варя вышла на балкон и обняла Барсука сбоку, прижалась к нему; его рука на её спине. Смотрит на
Папика грустно и тепло.
- purpose: Варя слышала; «мы на майские приедем»
- gen: edit fw_barsuk_glad
- world: irl
- refs: docs/characters/varya/varya-face.png docs/characters/barsuk/barsuk-face.png
- prompt: {EDIT_STYLE} The same balcony, the same two men, the same camera and light. Add {VARYA} (second image): she has come out onto the balcony and hugs the big bearded man from behind, her arms around his belly, her chin on his shoulder, looking at the young man with a warm, sad little smile behind her round glasses. The bearded man faces the young man now, his big hand resting over her clasped hands on his belly, the cigarette gone. The young man stays as he is. Exactly three people, each with two hands. His hair is exactly as on the Barsuk reference: short DARK, almost black hair with ONE single grey-white streak only at the front of his fringe; the rest of his hair, the sides and the back are dark, NOT grey. {HANDS} {NOTEXT} {KAWAII7}
- avoid: 0.20 0.12 0.30 0.30; 0.56 0.08 0.17 0.27
- phone: none
- barsuk: 0.31 0.30
- varya: 0.40 0.34
- papik: 0.62 0.20
- time: night

### fw_hug
Барсук обнимает его первым и долго, медвежьи, глаза закрыты, ладони у Папика на спине. Варя в дверях балкона, рука у
груди.
- purpose: проводы: Барсук обнимает первым и долго
- gen: edit fw_varya_hug
- world: irl
- refs: docs/characters/barsuk/barsuk-face.png docs/characters/varya/varya-face.png
- prompt: {EDIT_STYLE} The same balcony at night, the same camera and light, the city on the left. Change the poses: the big bearded man and the slim young man in the black hoodie now hug each other tightly in the middle of the balcony, a big bear hug started by the bearded man: his arms wrapped around the young man's shoulders, his eyes shut, his chin on the young man's shoulder. The young man's face is turned towards us over the bearded man's shoulder, eyes half-closed; his two arms go around the bearded man's back and his two hands are clasped together on the bearded man's back at the small of his back, clearly visible. The blonde woman in round glasses stands back in the open glass balcony door on the right, smiling, one hand pressed to her chest. Exactly three people, each with two hands. His hair is exactly as on the Barsuk reference: short DARK, almost black hair with ONE single grey-white streak only at the front of his fringe; the rest of his hair, the sides and the back are dark, NOT grey. {HANDS} {NOTEXT} {KAWAII7}
- avoid: 0.22 0.12 0.32 0.35; 0.80 0.20 0.16 0.25
- phone: none
- barsuk: 0.30 0.27
- papik: 0.38 0.33
- varya: 0.80 0.37
- time: night

## Пятница: зеркало коридора (её мир, после «я Яру позову»)

**Не используется с 2026-12-09** (второе зеркало за три дня было повтором `07_gym` kuniMirror; вместо него её прямой вопрос «а меня ты спросил…?», Friday.cpp `askedHer`). Картинки оставлены автору.
Цена «позвать Яру» (finale_act::friday::FridayYara, бывший `kuniMirrorYara` в Friday.cpp): он сказал, звонок кончился, Куня одна у зеркала
коридора (`01_meeting/02_interlude1/mirror_late`). Её мысли: «Усики, ушки… я думала, это мило» → «Может, это не плюс,
а минус?». Ночь, как у звонка перед ней (`papik_face2`, `phone_irl_kuni`), свет одного бра. Одета по канону, SFW.

### fy_k_mirror
Ночь накануне тусича: он только что сказал «я Яру позову». Она у зеркала трогает свои усики.
- gen: ref, 832x1216
- world: house
- refs: 01_meeting/02_interlude1/mirror_late docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} The same upper corridor and the same tall gilded mirror on the right wall as the first image, late evening: the warm low light of one lit wall sconce by the mirror, the window at the end dark blue night. {KUNI} (as in the second image, third for the face; black maid dress with SHORT PUFFED BLACK SLEEVES with a white frill, bare forearms, no cuffs, white frilled apron, maid headband, black stockings, barefoot) stands close to the mirror, facing it, three-quarter view from behind her shoulder so that her reflected face is clearly visible; the fingertips of her right hand touch the thin cat whiskers on her cheek, her left hand holds the tip of one cat ear. In the reflection her face: a tired, questioning look, as if seeing the whiskers for the first time and not liking them. Her tail curls tight around her leg. Nobody else, no cat. {HANDS} {NOTEXT}
- purpose: цена «позвать Яру» (finale_act::friday::FridayYara): «Усики, ушки… я думала, это мило»
- time: night

### fy_k_mirror_pink
After the inv5 cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit fy_k_mirror
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair (in the room and in the mirror reflection alike): the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Only the lower third of the hair: the top and the middle stay dark navy-blue. Her cat TAIL stays blue, not pink. Do not add any lamps, lanterns or objects. Everything else stays exactly the same: her face, eyes, ears, whiskers, clothes, hands, pose, the mirror, the corridor, the light.
- time: night

### fy_k_mirror_whiskers
- gen: edit fy_k_mirror
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} A close-up of the reflection only: her face, the fingertip on a whisker, the eyes wet at the lower lids and looking down, ears pressed back, a thin dark gloom hatching over her brow. Only what is in the first image, nothing new. {NOTEXT}
- purpose: «Может, это не плюс, а минус?» крупно
- time: night

### fy_k_mirror_whiskers_pink
After the inv5 cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit fy_k_mirror_whiskers
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair (in the room and in the mirror reflection alike): the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, whiskers, clothes, hands, pose, the mirror, the corridor, the light.
- time: night

### barsuk_opens_freezer
- gen: ref, 1216x832
- world: irl
- refs: art/base/06_finale/01_friday/kitchen_fridge_ref.png docs/characters/barsuk/barsuk-face.png art/base/06_finale/01_friday/beige_guest_ref.png
- prompt: {STYLE} Inside the small apartment kitchen at the party, matching ONLY the kitchen in the first cropped reference. One tall white fridge-freezer with its lower freezer door open and the ice tray still visibly in the drawer. No other fridge or freezer. Barsuk, the broad dark-bearded man with one white streak from reference two, in red flannel, stands LEFT of the fridge holding its door open. On the RIGHT the guest from the third reference, same short wavy brown hair, no beard, same plain beige crewneck sweater, talks to him. Only these two men. Warm evening light. Keep both faces and the ice tray close to the middle horizontal band of the picture, with clear wall above each face for the game's bubbles. {NOTEXT}
- time: evening

### papik_waits_for_ice
- gen: edit party_enter_irl
- world: irl
- refs: docs/characters/owner/papik-irl-out.png
- prompt: {EDIT_STYLE} A later moment at the same party, same sofa, coffee table, window and warm lights. Mid shot of the same young man in an open black hoodie and white T-shirt, bare eyes, no glasses. He is getting up from the sofa, leaning forward, holding a clear tumbler with a small amount of amber soda and absolutely no ice in his right hand. His left hand pushes up from the seat. No phone visible. He glances toward the kitchen doorway. Keep the glass and his face close enough vertically to both fit in a wide horizontal manga strip. Leave room to his right for a speech bubble. {NOTEXT}
- time: evening

### phone_party_jealous_e1
- gen: ref, 832x1216
- world: irl
- refs: party_enter_irl phone_party_close
- prompt: {STYLE} New vertical manga panel at exactly the same party in the first reference, immediately afterward. Tight over-the-shoulder view from behind the young black-hoodie man's shoulder, past the upright smartphone in his hand. The same party guests are softly out of focus on the same living room sofa, with the same window and string lights from the first reference. The phone is the sharp focal point, upright, centered slightly left, and large enough to read Kuni's expression. On the display only, show the same adult blue-haired catgirl in her maid outfit from reference two, framed waist up. Both arms are firmly crossed over her chest. One eyebrow is slightly raised, she gives him a sideways jealous look and a restrained pout, playful and a little stung. No gestures toward the glass. His other hand is outside the frame. Leave quiet background space to the upper right of the phone for a game-rendered speech bubble. No text, letters, UI, balloons or graphic symbols. {NOTEXT} {IPHONE}
- kuni: 0.48 0.56
- time: evening

### phone_party_jealous_e1_pink
The pink twin of the base `phone_party_jealous_e1` (the picture before the Dynamic Island fix of 2026-12-21); the file came from the former `### phone_party_jealous_pink`.
- gen: edit phone_party_jealous_e1
- prompt: {EDIT_STYLE} Change only the lower third of Kuni's visible long hair on the phone display: recolor the existing sky-blue tips to pink (#ff7fb0). Keep her navy roots, hairstyle, ears, expression, pose and clothing exactly the same. Preserve the phone, both hands and every finger exactly as drawn, the background, framing and lighting. Do not add text or any other changes. {NOTEXT} {IPHONE}
- kuni: 0.48 0.56
- time: evening

### phone_party_jealous
Быстрая правка (2026-12-21): the notch at the top of the screen is redrawn as the iPhone 15 Pro Dynamic Island (PhoneModelTest).
- world: irl
- kuni: 0.48 0.56
- time: evening
- gen: edit phone_party_jealous_e1
- prompt: {QUICK_EDIT} {IPHONE} In the first image, replace ONLY the black notch at the top of the phone screen (the notch cut into the top edge of the screen with its speaker slit and camera dot) with the Dynamic Island of an iPhone 15 Pro: a small black pill-shaped cutout floating slightly below the top edge of the screen, thin even bezels around it; the top edge of the screen becomes a clean unbroken bezel, NOT a notch, no speaker slit. NOTHING ELSE CHANGES. The tiny catgirl on the screen keeps her EXACT face from the first image: the same half-lidded bored eyes, the same thin CLOSED mouth, the same faint blush, the same navy hair with sky-blue ends, cat ears, maid dress, crossed arms; her expression must stay a deadpan jealous pout exactly as it is. The man seen from behind, his fingers on the phone, the blurred guests, the window, the string lights, the room and the light stay exactly as they are, pixel for pixel.

### palm_glass_pinky_e1
- gen: ref, 1216x704
- world: irl
- refs: phone_party_jealous docs/characters/owner/papik-irl-out.png
- prompt: {STYLE} Wide horizontal close-up in the same evening living room. First-person close-up from Papik's eyes, after he sat down. Focus on the smartphone and the gentle contact on its glass. One ordinary palm-sized 6-inch smartphone, upright in portrait orientation and held solely by his LEFT hand. Show exactly TWO real hands in the entire frame, both belonging to Papik. The left hand supports the phone from the back and left edge, left thumb on the left bezel. His RIGHT hand enters separately from lower right, in an unmistakable PINKY PROMISE gesture like a pinky swear: palm facing the camera, right thumb on the far RIGHT away from the phone, thumb folded OVER the index and middle fingers to hold them tightly CLOSED in the fist, ring finger also tightly curled. The little finger rises by itself from the left (ulnar) edge of the fist nearest the phone, thin and short, distinctly separated from the curled knuckles. Only the very tip of that small digit touches the screen. The viewer can see all four folded digits clustered together away from the screen, including the thumb. He is not pointing; his index finger is folded under his thumb and farthest from the screen. On the display, the same blue-haired adult catgirl as in the first reference softly uncrosses her arms and raises one open palm toward him. His little fingertip meets her illustrated palm at the exact same spot through intact glass, like they are trying to hold hands. Her hand is entirely inside the display; no other human hand anywhere, no second person in foreground. Natural proportions, phone about as wide as his palm. Intimate, restrained, slightly awkward gesture. Both hands and the COMPLETE phone fit inside the central 70 percent of the wide frame. Everything behind the phone and hands is strongly defocused bokeh, warm party string lights and indistinct shapes of guests, no sharp faces in background. Quiet blurred space at the right for the game's thought bubble. No text, no UI, no lettering or speech bubbles. {NOTEXT} {IPHONE}
- kuni: 0.45 0.35
- time: evening

### palm_glass_pinky_e1_pink
The pink twin of the base `palm_glass_pinky_e1` (the picture before the Dynamic Island fix of 2026-12-21); the file came from the former `### palm_glass_pinky_pink`.
- gen: edit palm_glass_pinky_e1
- prompt: {EDIT_STYLE} Change only the lower third of Kuni's visible long hair on the phone display: recolor the existing sky-blue tips to pink (#ff7fb0). Keep her navy roots, hairstyle, ears, expression, pose and clothing exactly the same. Preserve the phone, both hands and every finger exactly as drawn, the background, framing and lighting. Do not add text or any other changes. {NOTEXT} {IPHONE}
- kuni: 0.45 0.35
- time: evening

### palm_glass_pinky
Быстрая правка (2026-12-21): the notch at the top of the screen is redrawn as the iPhone 15 Pro Dynamic Island (PhoneModelTest).
- world: irl
- kuni: 0.45 0.35
- time: evening
- gen: edit palm_glass_pinky_e1
- prompt: {QUICK_EDIT} {IPHONE} In the first image, replace ONLY the black notch at the top of the phone screen (the notch cut into the top edge of the screen with its speaker slit and camera dot) with the Dynamic Island of an iPhone 15 Pro: a small black pill-shaped cutout floating slightly below the top edge of the screen, thin even bezels around it; the top edge of the screen becomes a clean unbroken bezel, NOT a notch, no speaker slit. NOTHING ELSE CHANGES. Keep the tiny catgirl on the screen EXACTLY as she is: the same soft smile, the same raised palm against the glass, the same navy hair with sky-blue ends, cat ears, maid dress, golden bell. Keep BOTH hands of the man exactly as they are: the left hand holding the phone and the right hand with the little finger touching the glass, every finger and knuckle in place. Keep the blurred party, the string lights, the room and the light exactly as they are, pixel for pixel.

### phone_party_jealous_pink
- gen: edit phone_party_jealous
- world: irl
- prompt: {EDIT_STYLE} Change only the lower third of Kuni's visible long hair on the phone display: recolor the existing sky-blue tips to pink (#ff7fb0). Keep her navy roots, hairstyle, ears, expression, pose and clothing exactly the same. Preserve the phone, both hands and every finger exactly as drawn, the background, framing and lighting. Do not add text or any other changes. {NOTEXT} {IPHONE}
- kuni: 0.48 0.56
- time: evening

### palm_glass_pinky_pink
- gen: edit palm_glass_pinky
- world: irl
- prompt: {EDIT_STYLE} Change only the lower third of Kuni's visible long hair on the phone display: recolor the existing sky-blue tips to pink (#ff7fb0). Keep her navy roots, hairstyle, ears, expression, pose and clothing exactly the same. Preserve the phone, both hands and every finger exactly as drawn, the background, framing and lighting. Do not add text or any other changes. {NOTEXT} {IPHONE}
- kuni: 0.45 0.35
- time: evening
