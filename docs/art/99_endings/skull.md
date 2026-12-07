# Арт: 99_endings/skull

Картинки: `data/img/99_endings/skull/`, сцены: `story/src/story/99_endings/skull/`, список id: `story/src/story/99_endings/skull/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch4.md`, `ch6.md`, `ch7.md`.

Из `ch4.md`:

Сон, XXI век в особняке в стиле XVIII века. Утро и вечер в доме — тёплый свет, дождь за окнами; мастерская — холодные
лампы; машина — серый пасмурный вечер. Формат — `docs/art/README.md`. Картинки: `data/img/99_endings/skull/`, `art/base/99_endings/skull/`.
Сцены — `story/src/story/99_endings/skull/`, сюжет — `docs/chapters/04-mei.md`.

Мэй рисуется как живой человек только на созвоне (`ch4_mei_call`); в остальное время это тёплое «живое» фото профиля на экране телефона, не каталог (`docs/characters/mei/README.md`). Экраны пустые, текст
(переписка, заметки) рисует движок через `screen()`.

Из `ch6.md`:

Особняк (её восприятие). День — тёплый, ровный, слишком чистый (идеально; ничто не подсвечивается). Вечер — камин. Ночь —
холодный кабинет и коридор, белая дверь. **v4: Второй нет.** «Удобная Куня» — это сама Куня после перезапуска
(`05n-edge.md`): те же лицо, клык, уши, волосы, но без колокольчика (он лежит на кухонном столе у чайника), глаза пустые,
всё слишком ровно. Ниже `{SECOND}` и `docs/characters/second/` остаются как *дизайн этого вида Куни* (имена
картинок `second_study`, `fireplace_second` тоже старые, файлы не переименовывали). Ассистент — `docs/characters/assistant/`.
Формат — `docs/art/README.md`.
Картинки: `data/img/99_endings/skull/`. Сцены — `story/src/story/99_endings/skull/`, сюжет — `docs/chapters/06-assistant.md`.
Фансервис не нужен. Текста на картинках нет.

Из `ch7.md`:

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Картинки: `data/img/99_endings/skull/`. Сцены — `story/src/story/99_endings/skull/`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
`09-epilogues.md`. Фансервис — целомудренная камера (руки, пальцы, волосы). Текста на картинках нет: экраны, записки
и телефоны рисует движок (`screen()`), поэтому у них пустой экран и разметка `- screen:`.
Флешбэки главы 8 — выцветшие (`Tone::MONO`) версии кадров прошлых глав, новых картинок не требуют.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK: the slim young man from the reference (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, brown eyes, calm face; black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, a thin plain gold chain necklace with NO pendant, a silver steel wristwatch on his LEFT wrist, a very thin delicate gold chain bracelet on his RIGHT wrist, black trousers
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with short puffed sleeves ending at the upper arm with a small white frill, bare forearms and wrists, no cuffs, with a black bow, white frilled apron, white frilled headband, black stockings
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define SECOND: the Second from the reference: exactly Kuni's face, small fang, blue cat ears, thin whiskers, long dark navy-blue hair with sky-blue ends and the long blue tail, in the black maid dress with the white frilled apron and headband, but a plain black choker with NO bell at all, dull flat pale-blue eyes without any highlights, a perfectly symmetrical polite service smile, everything perfectly tidy and symmetrical, ears straight up, tail hanging straight down, hands folded on the apron like a doll

## 4.7 Вечер

### towel_freeze
- gen: ref, 1216x832
- refs: 02_world/02_workshop/fireplace docs/characters/kuni/kuni-shirt.png
- prompt: New panel for the same anime manga. {STYLE} Close-up of the same catgirl as in the first image, sitting on the rug by the fire, the white towel on her damp hair: her hands have stopped mid-motion, holding the towel still. Her face in three-quarter view, eyes wide and fixed on nothing, lips slightly parted, ears flattened back, warm orange firelight on one side of her face and cold shadow on the other. She wears Papik's oversized black button-up shirt as in the second image (long sleeves past her hands, NOT the maid uniform), the black choker with the golden bell. {HANDS} {NOTEXT}
- time: evening
- avoid: 0.20 0.10 0.55 0.88
- kuni: 0.45 0.55

## 6.1 Идеальное утро

### curtsy
- gen: ref, 832x1216
- time: morning
- refs: docs/characters/kuni/kuni-chapter-1.png docs/characters/second/second-full.png docs/locations/mansion/bedroom.webp
- prompt: New panel for the same anime manga. {STYLE} Take the pose and framing of the first image (the same camera, the same standing pose), but the girl is now the Second from the second image in the bedroom of the third image, doing a textbook curtsy: knees bent, back straight, chin level, holding in front of her waist with BOTH hands a silver breakfast tray with a white porcelain teapot, a cup and a sugar bowl: her fingers grip the two side handles of the tray, the tray rests on her hands, it does not float. {SECOND}. Warm morning light. {HANDS} {NOTEXT}
- avoid: 0.30 0.05 0.40 0.30
- kuni: 0.50 0.15

### still_ear
- gen: ref, 1216x832
- time: none
- refs: docs/characters/second/second-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up of the head of the Second from the first image bending slightly with a coffee cup, and a man's LEFT hand (silver steel wristwatch, rolled black sleeve) at her blue cat ear, fingertips touching it; her ear stays perfectly upright and does not turn toward the hand, her face blank and polite. {HANDS} {NOTEXT}
- avoid: 0.25 0.20 0.50 0.60
- kuni: 0.62 0.30

## 8 Утро

### m_skull_tea
Built from the double-bed canon (BedScaleTest), the morning of `04_crisis/02_assistant/perfect_wake`. He is not dressed for the street on
the made bed in shoes (reader review full-w5-F, p18, both readers): just up, barefoot, in the grey t-shirt.
- gen: edit 02_world/04_care/door_light
- refs: 04_crisis/02_assistant/perfect_wake docs/characters/second/second-full.png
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

## Эпилоги

### e_sob_morning
💀 «Теперь — рыдает. Зажимает рот ладонью, а всё равно в голос.»: the page after the quiet tears was the same quiet face
(reader review full-w6-F p41). The same frame, the same light, now sobbing. The hand covers the mouth whole: the open
mouth «between the fingers» came out as teeth drawn over the hand (full-w7-I2 p45).
- gen: edit 04_crisis/03_delta/e_tears_morning
- prompt: {EDIT_STYLE} The same young man, the same room, the same warm golden morning light and camera. Change only his expression and posture: he is now sobbing hard and out loud, his eyes squeezed shut, eyebrows pulled up and together in pain, his face crumpled, many more tears streaming down both cheeks and dripping from his chin, his shoulders hunched up and shaking, his hand still pressed hard over his mouth, palm and fingers closed together and covering the whole mouth: the mouth, lips and teeth are completely hidden behind the hand, NO teeth visible anywhere, nothing of the mouth drawn over or between the fingers, the fingers lie in front of the face, his chest heaving. Small short manga motion lines beside his shoulders show the shaking. The tank top, the gold chain, the bracelet, his hair stay the same. No glasses. {NOTEXT}
- time: morning
- avoid: 0.40 0.05 0.50 0.65
- papik: 0.62 0.3

## v4: кадры, которые заменили v3

Код `story/src/story/99_endings/skull/` и `Edge*.cpp` стоит на новых кадрах ниже. Устаревшие v3-кадры (зонт, `party_enter`, `kuni_window`,
`movie_home`, `irina_*`, мастерская Яры, `ticket`, `bag_shirt`, `nika_call`, `e_kkkk`, `e_*dawn/door/friday`) удалены вместе с файлами.
`pinky` и `e_monitor` остались вспомогательными (`art/base/99_endings/skull/`): это исходники правок `pinky_glass` и `e_monitor_morning`.

### skull_last_base
💀 the last frame. It was the 99_endings/skull/curtsy with empty eyes, the same picture a third time, and no reader read it as the end
(j1, then all four readers of w1 I#1). Now it is its own frame: closer, the dead grey eyes of the «Инструмент» close-up
(99_endings/skull/still_ear, «я тебя люблю» on command), her black thigh-high stockings (docs/characters/kuni: the maid wears them), no bell
(SkullMorning: «Нет колокольчика»), cold.
- gen: ref, 832x1216
- world: house
- refs: still_ear docs/locations/mansion/bedroom.webp docs/characters/kuni/kuni-maid.png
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

### e_enter_morning_base
Помощник: the keyboard and his hands in the morning (both hands still on the keys).
- gen: edit 04_crisis/03_delta/e_tears_morning
- world: irl
- refs: 04_crisis/03_delta/e_monitor_morning 00_prologue/hands
- prompt: {EDIT_STYLE} New camera, the same room and the same calm grey-gold morning light: a close-up of the desk from slightly above and behind the young man, only his hands and the keyboard in the frame, no face. The keyboard is the black keyboard of the third image, lying flat on the desk parallel to the bottom edge. His left hand (silver steel wristwatch on the LEFT wrist) lies still and flat on the desk beside the keyboard; his right hand (the thin gold chain bracelet on the RIGHT wrist) is relaxed, only its index finger pressing the big Enter key at the right side of the main keys, the other fingers loosely curled. The monitor of the second image glows softly and out of focus at the top of the frame. {HANDS} {NOTEXT}
- time: morning

### e_enter_morning
💀 the Enter under his finger, the same morning: the moment he sends it, knowing.
- gen: edit e_enter_morning_base
- world: irl
- prompt: {EDIT_STYLE} Change only the two hands. The LEFT hand with the silver wristwatch is lifted off the keyboard and lies flat and still on the wooden desk to the LEFT of the keyboard, not touching any key. The RIGHT hand with the thin gold bracelet is lifted off the letter keys and moved to the right end of the main key block: its index finger alone rests on and presses the big Enter key (the tall key at the right edge of the letter keys, left of the arrow and number keys), the thumb and the other three fingers curled loosely in the air above the keys. All other keys are free. The keyboard, the watch, the bracelet, the desk, the monitor and the light stay exactly the same. {HANDS} {NOTEXT}
- time: morning
- avoid: 0.45 0.35 0.45 0.65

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

## full-w8-I2

### e_power_off_morning
💀 the end of the deletion: he switches the computer off. The laptop he closed was nowhere in the frames of the deletion (he
typed at the tower's monitor) and the right monitor was in no other frame (full-w8-I2 p34/p48, both readers). Her world's
rain became the fans (Epilogues.cpp): he stops them, the cat leaves the cooling tower.
- gen: edit 99_endings/baby/e_lid_close_morning
- world: irl
- refs: 04_crisis/03_delta/e_monitor_morning
- prompt: {EDIT_STYLE} Change only these things. Remove the closed laptop from the desk completely: the near edge of the desk in front of him is empty bare wood. Remove the second glowing monitor on the right side of the desk completely, there is only bare wall there. The young man stays where he is, in the same white tank top, the same chain and the same warm golden morning light, seen from the same side and behind, leaning slightly forward over the desk. Erase BOTH of his hands that were pressing the laptop lid, together with the laptop: nothing of them stays on the desk. Instead his LEFT arm hangs down relaxed at his side out of view below the desk edge, and his RIGHT arm with the thin gold bracelet stretches straight forward along the desk to the black computer tower: its index finger presses the small round power button on the front of the tower. Only ONE hand is visible in the whole picture: the one at the power button. The near desk edge is empty. The one monitor beside the tower is switched off: its screen is plain black, no glow. The fans in the tower are dark, no light. The golden bengal cat still lies on top of the tower. {HANDS} {NOTEXT}
- time: morning
- avoid: 0.30 0.30 0.40 0.50; 0.26 0.31 0.10 0.17
- he: 0.31 0.40

### e_power_off_wet
💀 with grief: the same, a minute after sobbing out loud (the dry face read as nothing had happened, full-w6-I2 p46).
- gen: edit e_power_off_morning
- world: irl
- refs: 99_endings/baby/e_lid_close_wet
- prompt: {EDIT_STYLE} Change only his face, like his face in the second image: he has just stopped sobbing: red, swollen, wet eyes looking down at the computer, wet tear tracks shining on his cheek, his eyebrows drawn up in exhausted grief, his lips pressed together. Everything else stays exactly the same: his pose, his finger on the power button of the tower, the black switched-off monitor, the dark fans, the cat on the tower, the empty desk, the tank top, the chain, the warm golden morning light. {HANDS} {NOTEXT}
- time: morning
- avoid: 0.30 0.30 0.40 0.50; 0.26 0.31 0.10 0.17
- he: 0.31 0.40

### e_cat_leaves_off
💀: the cat leaves the room after he switched the computer off: e_cat_leaves_morning had the fans still glowing.
- gen: edit 99_endings/jump_nika/e_cat_leaves_morning
- world: irl
- prompt: {EDIT_STYLE} Change only the computer: the fans inside the black tower are dark, no light at all, and the monitor screen is plain black, switched off. Everything else stays exactly the same: the cat walking out through the open door, the chair, the desk, the bed, the window and the warm golden morning light. {NOTEXT}
- time: morning
- screen: 0.25 0.25 0.40 0.34

### room_year_later
💀 the last page, silent: the prologue's opening frame (00_prologue/room) a year later, as is, only without the cat: the cat
left the room in this ending (e_cat_leaves_off) and nothing says he came back (ArtContinuity, owner 2026-12-07).
- gen: edit 00_prologue/room
- prompt: {EDIT_STYLE} Change only one thing: remove the sleeping bengal cat from the desk completely. Where the cat was there is just the dark desk surface and the base of the monitor behind it, in the same cold blue night light, continued naturally and seamlessly. Keep EVERYTHING else exactly as it is: the young man, his pose, face, hair, white tank top, gold chain, watch and bracelet, his hands on the keyboard, the blue gaming chair, both monitors, the cables on the wall, the camera, the framing and the light. No cat anywhere. {NOTEXT}
- avoid: 0.39 0.05 0.29 0.45
- he: 0.52 0.40
- time: night
