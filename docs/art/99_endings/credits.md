# Арт: 99_endings/credits

Картинки: `data/img/99_endings/credits/`, сцены: `story/src/story/99_endings/credits/`, список id: `story/src/story/99_endings/credits/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch7.md`.

Из `ch7.md`:

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Картинки: `data/img/99_endings/credits/`. Сцены — `story/src/story/99_endings/credits/`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
`09-epilogues.md`. Фансервис — целомудренная камера (руки, пальцы, волосы). Текста на картинках нет: экраны, записки
и телефоны рисует движок (`screen()`), поэтому у них пустой экран и разметка `- screen:`.
Флешбэки главы 8 — выцветшие (`Tone::MONO`) версии кадров прошлых глав, новых картинок не требуют.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible
- define ITD: the fox-girl from the reference, 25-30 years old, curvy: messy shoulder-length bright RED hair, red eyes, big red fox ears with white fluffy insides, a huge fluffy red fox tail, a loose oversized plain white t-shirt, a black choker with the white letters «ИТД» and NO bell, black nail polish

## Сёстры и ИТД: 7.10 «Чаты Куни», «что стало с ними», титры, стингер

Персонажи: `docs/characters/yuki/` (Юки — сестра: внешность Куни, но белые волосы, янтарные глаза, без усов; колокольчик
только у Куни), `docs/characters/itd-chan/` (лисодевочка: рыжие волосы и глаза, лисьи уши и хвост, свободная белая
футболка, чокер «ИТД» без колокольчика). Аватарки — вспомогательные (`art/base/99_endings/credits/`), идут в `refs` экранов. Экран
телефона нарисован артом (аватарка, пузырь голосового, цифры длительности — цифры не зависят от языка), текст поверх —
движок (`screen()` + `screenArea()` в сценарии).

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
- gen: edit 05_beforeparty/01_invitation/phone_irl_kuni
- refs: 06_finale/02_her_chats/itd_avatar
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
Глава 9 и дальше, высокий self (Moment::KUNI_SHOWED_HER_OWN_LOOK): её собственный образ (эталон — 06_finale/03_morning/conf_kitchen).
- gen: edit stinger_blush
- refs: 06_finale/03_morning/conf_kitchen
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
