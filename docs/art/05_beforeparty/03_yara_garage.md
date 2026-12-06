# Арт: 05_beforeparty/03_yara_garage

Картинки: `data/img/05_beforeparty/03_yara_garage/`, сцены: `story/src/story/05_beforeparty/03_yara_garage/`, список id: `story/src/story/05_beforeparty/03_yara_garage/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch7.md`.

Из `ch7.md`:

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Картинки: `data/img/05_beforeparty/03_yara_garage/`. Сцены — `story/src/story/05_beforeparty/03_yara_garage/`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
`09-epilogues.md`. Фансервис — целомудренная камера (руки, пальцы, волосы). Текста на картинках нет: экраны, записки
и телефоны рисует движок (`screen()`), поэтому у них пустой экран и разметка `- screen:`.
Флешбэки главы 8 — выцветшие (`Tone::MONO`) версии кадров прошлых глав, новых картинок не требуют.

## Общее

- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.

## full-w7-H / I1

### papik_face2_flat_gloom
Drawn for Yara's «ок, поняла» (the page is cut, owner 2026-12-06: a cold Yara does not write); his face flat with the gloom, as on Nika's «поняла» (reader review full-w7-I2 p16). Used now in 09_not_two_days (MoscowRelocation.cpp).
- gen: edit 05_beforeparty/02_irina/papik_face2_flat
- world: irl
- prompt: {EDIT_STYLE} Add a manga gloom effect on the young man ONLY: dense dark vertical hatching lines hanging down from above over his forehead and eyes, his eyes shadowed under them, a faint dark scribbled cloud of hatching above his head. Keep exactly as they are: his face shape and flat expression, his hair and undercut, the white tank top, the chain, the camera angle, the flat behind him, the composition. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.50 0.40
- time: night
