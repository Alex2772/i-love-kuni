# Арт: 06_finale/02_her_chats

Архив исходников вечерней сцены в `art/base/06_finale/02_her_chats/`. Сцена чатов перенесена на воскресное утро: `03_morning/Chats.cpp`, актуальные картинки и разметка — в `docs/art/06_finale/03_morning.md`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch7.md`.

Из `ch7.md`:

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Исходные картинки: `art/base/06_finale/02_her_chats/`. Сцена — `story/src/story/06_finale/03_morning/Chats.cpp`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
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
- define YUKI: the petite catgirl sister of Kuni from the reference: exactly Kuni's design (the same face shape, small fang, cat ears, long tail, the black maid dress with short puffed sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs, white frilled apron and headband) but with long SNOW-WHITE hair, white cat ears with pink insides, a white tail, warm AMBER eyes, NO whiskers on her cheeks, and a plain black choker with NO bell
- define ITD: the fox-girl from the reference, 25-30 years old, curvy: messy shoulder-length bright RED hair, red eyes, big red fox ears with white fluffy insides, a huge fluffy red fox tail, a loose oversized plain white t-shirt, a black choker with the white letters «ИТД» and NO bell, black nail polish

## 7.1 Четыре пары и он

### phone_close_home
7.10 «Чаты»: the phone close, in his left hand. With `phone_shoulder_home` and `phone_her_hands_home` the chats change
the frame from page to page: on `phone_hand_home` alone four pages in a row read as one stuck frame (QA w3/w4 №4, w3 G #13;
Story.NoFrameIsStuckForThreePages).
- gen: ref, 1216x832
- world: house
- refs: 05_beforeparty/01_invitation/phone_hand_home docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Extreme close-up in the warm evening living room (the fireplace glowing softly blurred far behind, as in the second image): the smartphone held upright in the man's LEFT hand fills the middle of the frame, its big screen faces the viewer straight on and takes about a third of the frame; his thumb rests at the side of the phone, the silver steel wristwatch on his left wrist and the rolled black shirt sleeve of the man in the third image at the lower edge. Warm firelight on his fingers. {BLANKSCREEN} {HANDS} {NOTEXT} {IPHONE}
- shows: телефон крупно в его левой руке, часы на запястье, камин за ним
- time: evening
- avoid: 0.34 0.25 0.40 0.75
- screen: 0.41 0.115 0.19 0.65

### phone_shoulder_home
7.10 «Чаты»: over his shoulder, he reads her phone by the fire (see `phone_close_home`).
- gen: ref, 1216x832
- world: house
- refs: 05_beforeparty/01_invitation/phone_hand_home docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png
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

## 7.10 Чаты Куни

### kuni_chats
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-maid.png docs/locations/mansion/living.webp
- prompt: New panel for the same anime manga. {STYLE} {KUNI} (first image) in the living room of the second image holds out a smartphone toward the viewer with a shy proud smile, her tail curled. The phone screen faces the viewer. {BLANKSCREEN} {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.36 0.05 0.28 0.88; 0.42 0.21 0.16 0.23
- kuni: 0.50 0.34
- screen: 0.454 0.58 0.096 0.282
- time: evening

## v4: кадры, которые заменили v3

Вечерние кадры ниже были исходниками дневной сцены `03_morning/Chats.cpp`. Устаревшие v3-кадры (зонт, `party_enter`, `kuni_window`,
`movie_home`, `irina_*`, мастерская Яры, `ticket`, `bag_shirt`, `nika_call`, `e_kkkk`, `e_*dawn/door/friday`) удалены вместе с файлами.
`pinky` и `e_monitor` остались вспомогательными (`art/base/06_finale/02_her_chats/`): это исходники правок `pinky_glass` и `e_monitor_morning`.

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

## Сёстры и ИТД: 7.10 «Чаты Куни», «что стало с ними», титры, стингер

Персонажи: `docs/characters/yuki/` (Юки — сестра: внешность Куни, но белые волосы, янтарные глаза, без усов; колокольчик
только у Куни), `docs/characters/itd-chan/` (лисодевочка: рыжие волосы и глаза, лисьи уши и хвост, свободная белая
футболка, чокер «ИТД» без колокольчика). Аватарки — вспомогательные (`art/base/06_finale/02_her_chats/`), идут в `refs` экранов. Экран
телефона нарисован артом (аватарка, пузырь голосового, цифры длительности — цифры не зависят от языка), текст поверх —
движок (`screen()` + `screenArea()` в сценарии).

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
- refs: kuni_chats yuki_avatar
- prompt: New panel for the same anime manga. {STYLE} A close-up of the smartphone of the first image, held upright in both of the girl's small hands (only her hands, her bare forearms and the black puffed sleeve frills at the edges of the frame), in the warm firelit living room of the first image, blurred behind. The phone screen faces the viewer straight-on and shows a dark-theme messenger chat: at the top a header bar with a small ROUND avatar of the white-haired catgirl of the second image; under it, on the left, ONE incoming voice-message bubble: a round play button, a waveform of short vertical bars, and the duration "0:07" in small digits. Everything below that bubble, the lower 60% of the screen, is the empty plain dark chat background with nothing on it. No other text. {HANDS} {IPHONE}
- avoid: 0.36 0.05 0.28 0.90
- hair: hidden
- purpose: читатель видит, что пишет Юки (аватарка — Куня, только белая) и что это голосовое 0:07, перед формулой
- shows: аватарка Юки; голосовое 0:07
- screen: 0.385 0.38 0.23 0.48
- time: evening

### kuni_yuki_frozen_oldphone
Прежняя `kuni_yuki_frozen` (файл в `art/base/06_finale/02_her_chats/`): телефон не по канону (квадратный блок с двумя камерами (11/12)); база правки телефона (автор, 2026-11-22).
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

## full-w8-I2

### phone_hand_home_close
Крупный план `phone_hand_home` для 06_finale/03_morning/Chats.cpp:61: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup 05_beforeparty/01_invitation/phone_hand_home 0.3695 0.1859 0.5210 0.4283
- time: evening
- world: house
- avoid: 0.558 0.000 0.442 0.407
- screen: 0.154 0.173 0.193 0.69 -9
- prompt: the same as the first image.

### phone_shoulder_home_close
Крупный план `phone_shoulder_home` для 06_finale/03_morning/Chats.cpp:61: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup phone_shoulder_home 0.3700 0.2451 0.4000 0.3897
- time: evening
- world: house
- avoid: 0.000 0.000 0.075 0.782
- screen: 0.361 0.241 0.236 0.76 12
- prompt: the same as the first image.

### kuni_chats_flat_close_base
Крупный план `kuni_chats_flat` для 06_finale/03_morning/Chats.cpp:72 (ege на 💀 SELF_LOW, её глаза): zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp). Волосы в нём ушли в серо-голубой: правка волос — `kuni_chats_flat_close`.
- gen: closeup 05_beforeparty/01_invitation/kuni_chats_flat 0.3000 0.1356 0.4000 0.3288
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
