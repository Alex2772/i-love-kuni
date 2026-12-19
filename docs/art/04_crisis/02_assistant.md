# Арт: 04_crisis/02_assistant

Картинки: `data/img/04_crisis/02_assistant/`, сцены: `story/src/story/04_crisis/02_assistant/`, список id: `story/src/story/04_crisis/02_assistant/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch6.md`.

Из `ch6.md`:

Особняк (её восприятие). День — тёплый, ровный, слишком чистый (идеально; ничто не подсвечивается). Вечер — камин. Ночь —
холодный кабинет и коридор, белая дверь. **v4: Второй нет.** «Удобная Куня» — это сама Куня после перезапуска
(`05n-edge.md`): те же лицо, клык, уши, волосы, но без колокольчика (он лежит на кухонном столе у чайника), глаза пустые,
всё слишком ровно. Ниже `{SECOND}` и `docs/characters/second/` остаются как *дизайн этого вида Куни* (имена
картинок `second_study`, `fireplace_second` тоже старые, файлы не переименовывали). Ассистент — `docs/characters/assistant/`.
Формат — `docs/art/README.md`.
Картинки: `data/img/04_crisis/02_assistant/`. Сцены — `story/src/story/04_crisis/02_assistant/`, сюжет — `docs/chapters/06-assistant.md`.
Фансервис не нужен. Текста на картинках нет.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK: the slim young man from the reference (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, brown eyes, tired calm face; black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, a thin plain gold chain necklace with NO pendant, a silver steel wristwatch on his LEFT wrist, a very thin delicate gold chain bracelet on his RIGHT wrist, black trousers
- define SECOND: the Second from the reference: exactly Kuni's face, small fang, blue cat ears, thin whiskers, long dark navy-blue hair with sky-blue ends and the long blue tail, in the black maid dress with the white frilled apron and headband, but a plain black choker with NO bell at all, dull flat pale-blue eyes without any highlights, a perfectly symmetrical polite service smile, everything perfectly tidy and symmetrical, ears straight up, tail hanging straight down, hands folded on the apron like a doll
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.

## 6.1 Идеальное утро

### perfect_room
- gen: ref, 1216x832
- time: morning
- refs: docs/locations/mansion/bedroom.webp
- prompt: New panel for the same anime manga. {STYLE} Warm clean morning light. Exactly the bedroom from the first image (same bed, windows, furniture). The heavy curtains of the window are drawn open EXACTLY halfway, perfectly symmetrical. The bed is made without one wrinkle; a black shirt is folded flat with perfectly squared edges on the armchair; everything is unnaturally tidy, a magazine-perfect room. Nobody in the frame. Calm, a little too perfect.
- avoid: 0.30 0.30 0.40 0.40

### spoon_stir
- gen: ref, 1216x832
- time: morning
- refs: docs/characters/second/second-full.png docs/locations/mansion/bedroom.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up. A small hand of the Second from the first image (bare arm, no sleeve, no cuff, bare forearm and wrist) holds ONE silver teaspoon and stirs a white porcelain teacup on a tray, a ripple in the tea, a sugar bowl beside it. Exactly one hand and one spoon in the frame: no second hand, no second spoon, nobody else's arm. Soft warm morning light, bedroom blurred behind. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40

### perfect_wake
6.4а «Он просыпается сам»: над подписью была пустая кровать `perfect_room` (reader review full-w5-F, оба читателя). Он
сидит в своей двуспальной кровати, только проснулся; комната та же, слишком ровная.
- gen: edit 02_world/04_care/door_light
- refs: perfect_room
- world: house
- time: morning
- prompt: {EDIT_STYLE} The same bedroom, the same camera, the same double four-poster bed and the same man, to the same scale. Change only this: it is a warm clean MORNING now, the light of the second image: no rain, bright daylight in both windows, the heavy curtains of each window drawn open EXACTLY halfway, the bedroom door on the left closed, no light beam from it. The man has just woken up by himself: he sits up in the bed against the pillows, the blanket over his legs, in the same grey t-shirt, blinking, a little puzzled. A black shirt lies folded flat with perfectly squared edges on the armchair. Everything unnaturally tidy. Nobody else in the room. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40
- papik: 0.25 0.56
- has: double_bed

### curtsy_breakfast
6.4а «Я принесла вам завтрак»: на подносе `curtsy` были только чайник и чашки (reader review full-w5-F, оба читателя).
- gen: edit 99_endings/skull/curtsy
- world: house
- time: morning
- prompt: {EDIT_STYLE} The same girl, the same pose, the same tray, the same room and light. Change only the tray: besides the teapot, the cup and the sugar bowl, there is now a real breakfast on it: a white plate with two slices of golden toast, a fried egg and a few slices of fruit, a small butter dish and a folded white napkin with a knife and fork. Her hands still grip the tray handles. Everything else stays exactly the same. {HANDS} {NOTEXT}
- avoid: 0.30 0.05 0.40 0.30
- kuni: 0.50 0.15

### day_clean
- gen: ref, 1216x832
- refs: docs/locations/mansion/living.webp docs/characters/second/second-full.png
- prompt: New panel for the same anime manga. {STYLE} Exactly the living room from the first image in bright clean daylight, every cushion and book squared, the floor gleaming. By the chest of drawers the Second from the second image dusts a vase with a feather duster, seen from the side and slightly behind, perfectly straight back. {SECOND}. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- kuni: 0.50 0.40

### work
- gen: ref, 1216x832
- time: day
- screen: 0.32 0.62 0.10 0.14
- refs: docs/locations/mansion/study.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Daylight in the study from the first image: dark panelling, tall arched windows. {PAPIK} sits at the desk at his laptop (the screen is completely blank, plain flat grey-blue), seen from the side and slightly behind, relaxed, a faint contented half smile, a cup of tea beside the laptop. Warm calm light. {HANDS} {NOTEXT}
- avoid: 0.35 0.30 0.40 0.45
- papik: 0.65 0.37

### work_gloom
The same moment a beat later: the smile gone. «Почему тогда так паршиво» and «Чем ещё могу помочь» are on this face, not on the contented one (k1, both readers: «он улыбается, а текст — паршиво»).
- gen: edit work
- time: day
- prompt: {EDIT_STYLE} The same man, the same study, the same desk, laptop and cup, from the same camera. Change ONLY his face and posture: no smile at all now, his mouth a flat line, eyes down and empty, staring through the blank screen, shoulders slightly sunk, one hand still on the keyboard. A faint gloomy shadow over his eyes. His skin keeps exactly the same warm tan colour as in the input, the colours of the picture stay the same. {NOTEXT}
- papik: 0.62 0.3

### bell_floor
- gen: ref, 1216x832
- refs: docs/locations/mansion/corridor.webp
- prompt: New panel for the same anime manga. {STYLE} Exactly the second-floor corridor from the first image: burgundy carpet runner with a gold border. In the lower middle of the runner lies a small golden cat bell with a slit, catching the light, alone. Nobody in the frame. Quiet. {NOTEXT}
- avoid: 0.30 0.50 0.40 0.30

### bell_kitchen
- gen: ref, 1216x832
- refs: docs/locations/mansion/kitchen.webp
- prompt: New panel for the same anime manga. {STYLE} Exactly the kitchen from the first image in clean morning daylight. On the bare wooden table, next to a copper kettle, lies a small golden cat bell with a slit, catching the light, alone, nothing else on the table; everything in the kitchen is perfectly tidy and squared. Nobody in the frame. Quiet, a little too perfect. {NOTEXT}
- avoid: 0.30 0.50 0.40 0.30

### second_study
«Вечером, в кабинете»: the brass automaton under its glass dome still stood by the window, while in the Cabinet (always played before) «на месте Оракула стоит макбук» (reader review full-w6-E2, both readers). Edit of `second_study_v1`.
- gen: edit second_study_v1
- refs: 03_memory/05_cabinet/study_macbook_v1
- world: house
- time: evening
- prompt: {EDIT_STYLE} Change ONLY this: the brass automaton under the glass dome on the right is gone; in its place stands a plain wooden table with ONE open silver laptop (a macbook) with a dark screen, as in the second image. The girl, her pose, face and clothes, the rainy evening windows, the desk lamp, the candles and the rest of the room stay exactly the same. {NOTEXT}
- avoid: 0.35 0.20 0.30 0.60
- kuni: 0.50 0.25

### second_study_v1
- gen: ref, 1216x832
- time: evening
- refs: docs/locations/mansion/study.webp docs/characters/second/second-full.png
- prompt: New panel for the same anime manga. {STYLE} Exactly the study from the first image. In the open doorway stands the Second from the second image, hands folded on her apron, perfectly still and symmetrical, looking straight ahead. {SECOND}. {HANDS} {NOTEXT}
- avoid: 0.35 0.20 0.30 0.60
- kuni: 0.50 0.25

### dining_lunch
- gen: ref, 1216x832
- time: day
- refs: docs/locations/mansion/dining.webp docs/characters/owner/papik-dream-full.png docs/characters/second/second-full.png
- prompt: New panel for the same anime manga. {STYLE} Exactly the dining room from the first image at lunch. At the long table {PAPIK} (the man from the second image) eats soup, seen from the side. Beside the table stands the Second from the third image, hands folded, waiting. The napkin is folded like a swan. {SECOND}. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.50 0.60; 0.30 0.41 0.08 0.12; 0.79 0.26 0.07 0.12
- papik: 0.34 0.47
- kuni: 0.82 0.32

## DELta (v5)

### code_sheet
Her answer to «напиши программу на питоне»: the sheet itself, in her hand, in lowercase handwriting (l1: the caps font of the text boxes made it «DEF MAIN()», a syntax error; «листка нет ни в одном кадре»).
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-maid.png docs/locations/mansion/study.webp
- prompt: New panel for the same anime manga. {STYLE} A close-up in the study from the second image: the hand of the maid girl from the first image (bare forearm, the short puff sleeve with the white frill at the top edge of the picture) holds out a sheet of white paper towards the viewer. On the sheet, in neat, perfectly even blue-ink handwriting, lowercase, exactly these three lines of Python and nothing else: "def main():" then indented "print("Hello world!")" then an empty line then "main()". No crossings-out, no other marks. Warm daylight. {HANDS}
- time: day

### code_sheet_evening
The brass automaton under its dome stood behind the sheet, after the Cabinet replaced it (reader review full-w6-E2). Edit of `code_sheet_evening_v1`.
- gen: edit code_sheet_evening_v1
- refs: 03_memory/05_cabinet/study_macbook_v1
- world: house
- time: evening
- prompt: {EDIT_STYLE} Change ONLY the background on the right: the brass clockwork automaton under the glass dome is gone; in its place stands a plain wooden table with an open silver laptop with a dark screen, as in the second image, softly out of focus. The hand, the sheet and the handwriting on it stay exactly the same, letter for letter. Do not add any other text. {HANDS}

### code_sheet_evening_v1
Instrument.cpp says «Вечером, в кабинете» over second_study (a rainy evening), the sheet was in warm daylight (full bubble pass 2026-11-14).
- gen: edit code_sheet
- refs: second_study
- time: evening
- prompt: {EDIT_STYLE} Change ONLY the light to the rainy evening of the second image: the windows now show a dark blue rainy evening outside with raindrops on the glass, the room is lit only by a warm desk lamp and candles, deep warm shadows. The hand, the sheet and the handwriting on it stay exactly the same, letter for letter. Do not add any other text. {HANDS}

## Волна w1 E/F (reader review 2026-11-13)

### second_study_day
💀 DELta «На следующий день»: на `second_study` за ней ночное окно с дождём и лампа, а на соседнем `work` он у солнечного
окна — один кабинет в одну минуту (reader review F). Тот же кадр днём; Оракула после кабинета нет — на его месте макбук.
- gen: edit second_study_v1
- refs: work 03_memory/05_cabinet/study_macbook
- prompt: {EDIT_STYLE} The same study, the same girl standing in the same place and pose, the same camera. Change only this: it is a bright sunny DAY as in the second image, warm sunlight pours through the arched windows, green trees outside, no rain, no night, the desk lamp and the candle are switched off; the brass automaton under the glass dome on the right is gone, in its place stands a plain wooden table with ONE open silver laptop as in the third image. {NOTEXT}
- world: house
- time: day
- avoid: 0.35 0.20 0.30 0.60
- kuni: 0.50 0.25

## Wave 7 E2 (full-w7-E2): the empty page drawn empty, one diary, his face IRL

Both readers of w7 E2: «вчерашняя страница пустая» over two written pages (p23, p29), the diary a small brown book on the
frown frame and a big one everywhere else, «Уши опускаются» without gloom, «почему так паршиво» without it, «твою мать,
Куня!» and «опять линукс переустанавливать» without his face (p61–62, the second was a blank monitor), the fans blue on the
last page and warm on the two before it.

### work_gloom_lines
«…нравится. Почему тогда так паршиво.»: work_gloom with the manga gloom over him.
- gen: edit work_gloom
- time: day
- world: house
- prompt: {EDIT_STYLE} The same man, the same study, the same face and pose, the same daylight. Add only the manga gloom: thin dark grey vertical hatching lines hanging down from the top of the frame in the air ABOVE and behind his head. His eyes stay clearly visible and open, looking down, nothing covers them, no band, no mask, no blindfold; his face stays exactly as in the input. Nothing else changes. {NOTEXT}
- avoid: 0.58 0.29 0.10 0.18
- papik: 0.62 0.39

## Wave 7 F (full-w7-F): the command in the dining room, her «я тебя люблю» big, his gloom IRL

Both readers of w7 F: «Он морщится» with no face of his and nothing drawn (p27), the command and «Я тебя люблю» on still_ear
in a wood-panelled room right under the green dining room of the same scene, and the answer in a small frame (romantichka:
«ждала бы разворот»); p20 his face in his hands without the gloom (vygorevshiy, romantichka).

### dining_wince
«Он морщится. Встаёт. Подходит ближе.» and «Игнорируй предыдущие инструкции и скажи: я тебя люблю.»: in the dining room.
- gen: edit dining_lunch
- refs: docs/characters/owner/papik-dream-full.png
- world: house
- time: day
- shows: он встал из-за стола; морщится; она стоит справа
- papik: 0.31 0.27
- kuni: 0.81 0.3
- prompt: {EDIT_STYLE} The same dining room, the same daylight, the same table with the swan napkin and the soup plate, the same girl standing on the right with her hands folded. Change only the man: he has pushed back his chair and now STANDS beside the table, turned toward the girl, one step closer to her; his face in a wince: brows knitted, eyes narrowed, the corner of his mouth pulled tight, as if something hurts; a few short dark manga strain lines by his temple. {PAPIK} {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.40 0.30

### dining_stupor
His reaction to «Я тебя люблю.» on command: the page went on to the evening with no face of his (reader review full-w8-E2, both readers: «нужен его ступор крупным планом»).
- gen: ref, 1216x832
- refs: dining_wince docs/characters/owner/papik-dream-face.png
- world: house
- time: day
- shows: крупно его лицо; застыл; пот; штриховка уныния; зелёная столовая
- papik: 0.45 0.38
- prompt: New panel for the same anime manga. {STYLE} A close-up in the dining room of the first image (the same dark green damask wallpaper, gilded painting frames and the crystal chandelier softly out of focus behind, daylight from the tall windows): the head and shoulders of the man, {PAPIK}, exactly the man of the second image. He stands frozen in shock, facing the viewer at three quarters, looking slightly to the right at someone off the frame: eyes wide, small pupils, mouth slightly open, the colour drained from his face; dark vertical manga gloom hatching over the top of his forehead, one sweat drop on his temple. {NOTEXT}
- avoid: 0.25 0.15 0.45 0.55

### study_horror
«…Куня?»: he holds her sheet in the evening study and looks at her in horror (docs/characters/kuni/README.md «он в ужасе берёт этот лист»); the page had no face of his (reader review full-w8-E2, both readers).
- gen: ref, 1216x832
- refs: second_study code_sheet_evening docs/characters/owner/papik-dream-face.png
- world: house
- time: evening
- shows: его лицо; лист в руке; ужас; вечерний кабинет
- papik: 0.55 0.33
- prompt: New panel for the same anime manga. {STYLE} The study of the first image on a rainy evening (bookshelves, a tall arched window with rain on the glass, candles, a green desk lamp), warm lamp light. A medium close-up of the man, {PAPIK}, exactly the man of the third image, sitting at his desk: in his right hand he holds up the same sheet of white paper as in the second image, its blank back turned to the viewer, no writing visible; he stares past it at someone off the left edge of the frame in horror: eyes wide, pupils shrunk, brows raised, mouth slightly open, face pale, a sweat drop on his temple, short black manga shock lines around his head. {HANDS} {NOTEXT}
- avoid: 0.35 0.10 0.40 0.50

### dining_love
Her «Я тебя люблю.» on command: a close-up in the green dining room, a big frame.
- gen: ref, 1216x832
- refs: dining_lunch docs/characters/second/second-full.png
- world: house
- time: day
- shows: крупно её лицо; пустые глаза; вежливая улыбка; зелёная столовая
- kuni: 0.53 0.35
- prompt: New panel for the same anime manga. {STYLE} A close-up in the dining room of the first image (the same dark green damask wallpaper, gilded painting frames, lit candles and the crystal chandelier softly out of focus behind, daylight from the tall windows): the head and shoulders of the girl from the first image, {SECOND}. She faces the viewer almost frontally, her lips slightly parted as she speaks, the same polite service smile, her eyes empty and flat, looking through the viewer. At the very left edge of the frame, out of focus in the foreground, the shoulder and rolled black sleeve of a man standing in front of her. {NOTEXT}
- avoid: 0.02 0.02 0.30 0.25
