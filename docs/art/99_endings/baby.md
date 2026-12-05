# Арт: 99_endings/baby

Картинки: `data/img/99_endings/baby/`, сцены: `story/src/story/99_endings/baby/`, список id: `story/src/story/99_endings/baby/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch7.md`.

Из `ch7.md`:

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Картинки: `data/img/99_endings/baby/`. Сцены — `story/src/story/99_endings/baby/`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
`09-epilogues.md`. Фансервис — целомудренная камера (руки, пальцы, волосы). Текста на картинках нет: экраны, записки
и телефоны рисует движок (`screen()`), поэтому у них пустой экран и разметка `- screen:`.
Флешбэки главы 8 — выцветшие (`Tone::MONO`) версии кадров прошлых глав, новых картинок не требуют.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK_IRL: the young man from the reference (real-life version): slim, dark chestnut-brown hair with an undercut (shaved left side) and a fringe swept to the right, brown eyes, dark circles under the eyes, white tank top, a thin gold chain necklace without pendant, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define CAT: the golden bengal cat from the reference, leopard-like rosettes on golden fur, green eyes
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible

## Эпилоги

### e_lid_close
- gen: ref, 1216x832
- refs: docs/locations/apartment/apartment.webp docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga. {STYLE} Cold bluish night-apartment palette of the first image. {PAPIK_IRL} (second image) sits at the desk seen from behind and the side, closing the lid of a laptop with a flat tired look, only the thin slit of cold light remains. The golden bengal cat on the tower behind. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.27 0.31 0.11 0.19
- he: 0.33 0.40
- time: night

### e_bed_morning
- gen: ref, 1216x832
- refs: docs/locations/apartment/apartment_morning.webp docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga. {STYLE} The apartment of the first image: warm morning sun on a made-up bed in the corner where he has just slept in the bed for the first time; {PAPIK_IRL} (second image) sits on the edge of the bed stretching, rested, hair messy. The desk with the monitor in the background. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50; 0.45 0.25 0.10 0.14
- he: 0.49 0.32
- time: morning

### e_lid_open
🍼 the last frame «кот спит, ноут гудит» (w2 G#13: the cat was a ginger tabby, not the canon Bengal). The same room, the canon cat,
and the monitor of e_monitor_morning beside the laptop (the page before: «макбук рядом с монитором»).
- gen: edit e_lid_open_base
- refs: docs/characters/cat/cat.png 04_crisis/03_delta/e_monitor_morning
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

## v4: кадры, которые заменили v3

Код `story/src/story/99_endings/baby/` и `Edge*.cpp` стоит на новых кадрах ниже. Устаревшие v3-кадры (зонт, `party_enter`, `kuni_window`,
`movie_home`, `irina_*`, мастерская Яры, `ticket`, `bag_shirt`, `nika_call`, `e_kkkk`, `e_*dawn/door/friday`) удалены вместе с файлами.
`pinky` и `e_monitor` остались вспомогательными (`art/base/99_endings/baby/`): это исходники правок `pinky_glass` и `e_monitor_morning`.

### e_lid_close_morning
💀 the same morning as e_monitor_morning: e_lid_close was deep night and read as another day in another room (w1 I#10).
- gen: edit e_lid_close
- world: irl
- refs: 04_crisis/03_delta/e_monitor_morning
- prompt: {EDIT_STYLE} The same young man closing the same laptop, the same room, the same camera and pose. Change only the light: it is now the warm golden morning of the second image: low sun through the window on the left, a pale morning sky and sunlit buildings outside instead of the night, warm light on the walls, the desk and his skin; the computer fans glow only faintly. The right monitor is still on, a plain blank glowing screen. The cat on the tower stays. {HANDS} {NOTEXT}
- time: morning
- avoid: 0.30 0.30 0.40 0.50
- he: 0.33 0.33

## full-w6-I2

### e_lid_close_wet
💀 with grief: he closes the macbook a minute after sobbing out loud; the dry calm face of e_lid_close_morning read as nothing had happened (reader review full-w6-I2 p46).
- gen: edit e_lid_close_morning
- world: irl
- prompt: {EDIT_STYLE} Change only his face: he has just stopped sobbing: red, swollen, wet eyes looking down, wet tear tracks shining on his cheek, his eyebrows drawn up in exhausted grief, his lips pressed together. Everything else stays exactly the same: his pose, his hands closing the laptop, the tank top, the chain, the room, the cat on the tower, the warm golden morning light, the glowing blank right monitor. The computer fans in the tower glow faint warm white like the morning light, not blue (full-w8-F: blue here, warm on every frame before). {HANDS} {NOTEXT}
- time: morning
- avoid: 0.30 0.30 0.40 0.50
- he: 0.33 0.33

## full-w7-G

### e_phone_bed_sun
🍼 09:30: the same morning as the warm monitor panel under it; the phone in bed was grey and cold (reader review full-w7-G p61).
- gen: edit 03_memory/04_edge/phone_bed
- world: irl
- refs: 04_crisis/03_delta/e_monitor_morning
- prompt: {EDIT_STYLE} Change only the light: warm golden morning sunlight now comes in through the window, the same warm sun as in the second image: warm sun patches on the blanket and the wall, warm skin tones, no grey cold light. The same phone in the same place and size with the same blank screen, the same hand, the same bed, the same composition. {HANDS} {NOTEXT} {IPHONE}
- screen: 0.31 0.195 0.165 0.505
- avoid: 0.29 0.17 0.21 0.58
- time: morning
