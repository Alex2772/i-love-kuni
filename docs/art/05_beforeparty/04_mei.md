# Арт: 05_beforeparty/04_mei

Картинки: `data/img/05_beforeparty/04_mei/`, сцены: `story/src/story/05_beforeparty/04_mei/`, список id: `story/src/story/05_beforeparty/04_mei/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch7.md`.

Из `ch7.md`:

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Картинки: `data/img/05_beforeparty/04_mei/`. Сцены — `story/src/story/05_beforeparty/04_mei/`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
`09-epilogues.md`. Фансервис — целомудренная камера (руки, пальцы, волосы). Текста на картинках нет: экраны, записки
и телефоны рисует движок (`screen()`), поэтому у них пустой экран и разметка `- screen:`.
Флешбэки главы 8 — выцветшие (`Tone::MONO`) версии кадров прошлых глав, новых картинок не требуют.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK: the slim young man from the reference (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, brown eyes, calm face; black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, a thin plain gold chain necklace with NO pendant, a silver steel wristwatch on his LEFT wrist, a very thin delicate gold chain bracelet on his RIGHT wrist, black trousers
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with short puffed sleeves ending at the upper arm with a small white frill, bare forearms and wrists, no cuffs, with a black bow, white frilled apron, white frilled headband, black stockings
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

### tea_unstirred_oracle
The base of tea_unstirred: the brass Oracle stood behind the cup.
- has: oracle
- gen: ref, 1216x832
- world: house
- time: night
- refs: docs/locations/mansion/study.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Close-up on a dark wooden desk in the mansion study at night beside the edge of a glowing laptop: a white porcelain teacup on a saucer, two teaspoons standing in it, the tea not stirred, sugar still undissolved at the bottom. A slim girl's bare hand and bare forearm are withdrawing from the cup, only the hand and the bare forearm up to the elbow in frame: NO cuff, NO wristband, NO sleeve, NO frill at the wrist, bare skin. Quiet, cold. {HANDS} {NOTEXT}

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

## v4: кадры, которые заменили v3

Код `story/src/story/05_beforeparty/04_mei/` и `Edge*.cpp` стоит на новых кадрах ниже. Устаревшие v3-кадры (зонт, `party_enter`, `kuni_window`,
`movie_home`, `irina_*`, мастерская Яры, `ticket`, `bag_shirt`, `nika_call`, `e_kkkk`, `e_*dawn/door/friday`) удалены вместе с файлами.
`pinky` и `e_monitor` остались вспомогательными (`art/base/05_beforeparty/04_mei/`): это исходники правок `pinky_glass` и `e_monitor_morning`.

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

## full-w5 leftovers

### phone_library_day
7.6б «Платформа недоступна»: «пользователь не найден» at 07:12 was the IRL flat while he sits in the mansion library over the dashboard (full-w5-I1 p16). The same hand and phone, the library behind.
- gen: edit 99_endings/paw/phone_hand_day
- world: house
- refs: mei_shoulder docs/locations/mansion/study.webp
- prompt: {EDIT_STYLE} Change ONLY the out-of-focus background behind the phone: it is now the dark wood mansion library of the second image, softly blurred: tall bookshelves full of old books, a tall arched window with grey early-morning light and rain on the glass, a leather armchair; NO modern flat, NO sofa, NO TV, NO monitor. The same hand, the same wristwatch, the same phone in the same place and size with the same blank screen. {BLANKSCREEN} {NOTEXT} {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- screen: 0.428 0.195 0.167 0.53
- time: morning

### papik_face_library_morning
7.6 Mei, «Вывелось»: papik_face_home (sunny living room, fireplace) broke the page of the library and the 07:03 phone beside it (author 2026-12-03: «арт выбивается из страницы»). His face from papik_face_home_night, in the library, grey early morning.
- gen: edit 05_beforeparty/01_invitation/papik_face_home_night
- world: house
- refs: docs/locations/mansion/study.webp phone_library_day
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

## full-w7-G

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
- refs: mei_shoulder docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream.png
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

## full-w7-H / I1

### papik_face_crash
💸 7.6б «Платформа недоступна»: the crash had no face of his at all, only the dashboard and the phone (reader review full-w7-I1 p16, the burned-out reader: «нет крупного плана его лица»). His face, the shock drawn.
- gen: edit 05_beforeparty/01_invitation/papik_face_home
- world: house
- prompt: {EDIT_STYLE} Change only his expression and add a manga shock effect: his eyes are wide open and frozen, the irises shrunk to small dots, the mouth slightly open, the face drained pale; dense dark vertical hatching lines hang down over his forehead and the upper half of his face, two small cold sweat drops on his temple and cheek; the warm room behind him is drained to a cold pale grey with a few thin radiating shock lines. Keep exactly as they are: his face shape, his hair and undercut, the black shirt, the chain, the camera angle, the composition. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: morning

### kuni_cold_gloom
7.6 «Куня читает через плечо. Не говорит ничего» and 7.6б «Куня стоит в дверях»: she is jealous and silent, and nothing on her says it (reader review full-w7-H p14, full-w7-I1 p16).
- gen: edit 05_beforeparty/01_invitation/kuni_cold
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

## full-w8-I2

### kuni_cold_gloom_close
Крупный план `kuni_cold_gloom` для 05_beforeparty/04_mei/Mei.cpp:84: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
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

## 7.6в Флакон на полке (2026-12-01)

### perfume_shelf
Финал ветки Мэй: её нет нигде, а флакон стоит. Тот же, что в `02_world/05_second_week/gift_parcel`.
- purpose: от Мэй осталась только вещь
- gen: ref, 1216x832
- world: house
- time: morning
- refs: 02_world/05_second_week/gift_parcel docs/locations/mansion/study.webp
- prompt: New panel for the same anime manga. {STYLE} Grey early-morning light and rain on the tall arched window of the dark wood mansion library of the second image. Close-up at eye level on the edge of one bookshelf: between old leather-bound books stands alone the same smoky dark-amber square perfume bottle with the heavy matte black cap as in the first image, the cold window light glowing through the amber glass and throwing a small warm amber reflection on the wood. Nobody in the frame. Quiet, empty. {NOTEXT}
- shows: флакон
- avoid: 0.00 0.00 0.30 0.30

### mei_shoulder_close
Крупный план `mei_shoulder` для 05_beforeparty/04_mei/Mei.cpp:79: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup mei_shoulder 0.0617 0.2912 0.4161 0.3421
- time: night
- world: house
- avoid: 0.092 0.026 0.908 0.974
- screen: 0.0920 0.0258 0.8412 0.8770
- prompt: the same as the first image. Keep it a rainy night: any window shows rain streaks on dark blue glass, no moon, no snow, no stars.

### mei_shoulder_close_pink
- gen: edit mei_shoulder_close
- time: night
- world: house
- avoid: 0.092 0.026 0.908 0.974
- screen: 0.0920 0.0258 0.8412 0.8770
- prompt: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked. Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
