# Арт: 01_meeting/02_interlude1

Картинки: `data/img/01_meeting/02_interlude1/`, сцены: `story/src/story/01_meeting/02_interlude1/`, список id: `story/src/story/01_meeting/02_interlude1/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `inv1.md`.

Из `inv1.md`:

Первая ночь после гл. 1. Дом спит: свечи погашены, **лунные полосы на паркете** из окон, свет её телефона и тёплые
лампочки Оракула. Можно холоднее, чем в главе, но не синий IRL (`docs/locations/mansion/README.md`, «Свет»). Её хвост в
кадре чаще лица. Она в форме горничной (`kuni-maid.png`) — с утра гл. 1 она в ней при любом выборе `Ch1Maid`.
Формат — `docs/art/README.md`. Картинки: `data/img/01_meeting/02_interlude1/`, вспомогательные — `art/base/01_meeting/02_interlude1/`.

Места — `docs/locations/mansion/`: столовая, кухня, коридор 2-го этажа (зеркало на южной стене), кабинет (Оракул у
южного окна, зеркало у двери), гостиная. Ассистент — `docs/characters/assistant/` (здесь только серое платье, лица нет).

## Общее

- define STYLE: New panel for the same anime manga. Use the attached images as references and keep exactly their soft painterly anime art style, line work and colour palette. The old 18th-century style manor at night, everyone asleep: the candles are out, pale silver moonlight falls through the tall windows in long stripes across the floor, deep soft shadows, a few warm accents. Not cold neon blue. No text, no letters, no logos, no speech bubbles, no frames.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the input image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible
- define KUNI: a petite anime catgirl, long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin cat whiskers on her cheeks, a small fang, bright blue eyes, black choker with a small golden bell, long blue cat tail
- define MAID: sleeveless black maid dress (bare arms, no sleeves, no cuffs) with a black bow, white frilled apron, white frilled maid headband, black stockings, barefoot (she walks around the house without shoes at night)
- define HIM: a slim wiry man about 27, dark chestnut-brown hair with an undercut (shaved left side), longer top swept into a fringe over his right side of the forehead, thin gold chain necklace without pendant, silver steel wristwatch on his LEFT wrist, very thin delicate gold chain bracelet on his RIGHT wrist, black button-up shirt with the sleeves rolled to the elbows, black trousers
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no visible veins
- define ORACLE: exactly the Oracle machine from the reference docs/props/oracle/oracle.webp: a brass automaton on a dark wooden cabinet with one drawer; NO glass dome, no glass cover — the brass gears on top are open; two round clear glass lamps on curved brass arms at the front left and front right; exactly ONE opening, a wide horizontal paper slot with a brass lip in the front of the case below the lamps (no vertical side slot, no paper strip sticking out, no coin slot); one brass lever with a dark wooden knob on a round hub on the RIGHT side; a low round brass base with a blank brass plate

## I.1 Обход

### chairs
- gen: ref, 1216x832
- refs: docs/locations/mansion/dining.webp docs/characters/kuni/kuni-maid.png
- prompt: {STYLE} Exactly the same dining room as in the first image, from the same camera position at the south end of the long marble table, but at night with all candles out: the crystal chandelier hangs dark, moonlight from the three tall arched windows on the LEFT wall falls in long pale stripes across the marble table, the twelve mahogany chairs and the floor. The table is empty. On one of the side chairs halfway along the table sits the girl from the second image ({KUNI}, {MAID}), small in the frame, her hands flat on the seat beside her, looking at the other empty chairs. Her blue tail hangs down off the chair. Lonely and quiet.
- avoid: 0.30 0.00 0.40 0.30
- kuni: 0.40 0.48
- time: night

### chairs_gloom
- gen: edit chairs
- prompt: {EDIT_STYLE} Add a clearly visible manga gloom effect on the girl herself: a short dense curtain of thin hand-inked dark vertical hatching lines drawn on the green wall right behind and above her head, starting a little above her maid headband and ending at her shoulders, only as wide as her shoulders; no glow, no halo, no dripping or blobs of black ink, no drops anywhere, nothing on the ceiling. Her ears droop and her face is sad and still. Keep everything else exactly: the girl's place at the table, the chairs, the room, the ceiling and chandelier, her pose, her outfit.
- shows: тоска, штриховка уныния над ней (w8a p57: тонкая штриховка не читалась в кадре «Ни один не тёплый»)
- kuni: 0.63 0.55
- avoid: 0.25 0.25 0.35 0.45
- time: night

### trash_clean
- gen: ref, 1216x832
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png
- prompt: {STYLE} The kitchen of the first image at night, moonlight from the window. Close-up of a plain metal kitchen trash bin with its lid open by the oak island: inside lie a crumpled brown paper food delivery bag and an empty plastic delivery container with a fork. A girl's hand ({HANDS}) holds the lid, her completely bare arm, forearm and wrist (no sleeve, no cuff) at the edge of the frame, her blue cat tail curled at the bottom of the frame. No faces.

### trash
Еда из доставки → **одноразовая белая пластиковая вилка**, а не металлическая (первая версия: стальная вилка с
блеском — автор заметил сразу). Содержимое мусорки — то, что было на `01_meeting/01_rain/eat`: тот же чёрный пластиковый контейнер
и бумажный пакет. Руки Куни полностью голые (канон: без рукавов и манжет).
- gen: edit trash_clean
- refs: 01_meeting/01_rain/eat
- prompt: {EDIT_STYLE} Change only what is inside the trash bin, so it is exactly the takeaway from the second image: 1) the fork is the same cheap disposable fast-food fork as in his hand in the second image: chunky opaque milky-white plastic, a broad flat thick handle, three or four short thick blunt tines, matte, it stays bright white even in the moonlight, no metallic shine, no thin steel shape — it must read at a glance as a throwaway plastic fork, not as a metal or silver fork; 2) the empty food container is the same black plastic takeaway tray as in the second image, empty, a few noodle smears; 3) the crumpled brown paper delivery bag with twisted paper handles like in the second image. Keep exactly as they are: the open metal bin, the girl's hand holding the lid, the kitchen, the moonlight, the tail, the camera angle.
- shows: пакет из доставки, пустой контейнер, пластиковая вилка
- avoid: 0.25 0.20 0.50 0.60
- time: night

### mirror_late
- gen: ref, 832x1216
- refs: docs/locations/mansion/corridor.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} The upper corridor of the first image at night: dark olive-brown damask walls, herringbone parquet with a long burgundy runner, moonlight from the window at the end. A tall mirror in a gilded frame hangs on the wall. The girl from the second and third images ({KUNI}, black maid dress with SHORT PUFFED BLACK SLEEVES (puff sleeves) trimmed with a white frill at the shoulder, bare forearms, no cuffs, black bow, white frilled apron, white frilled maid headband, black stockings, barefoot; the uniform exactly as in the second image, including the short puff sleeves) stands in front of the mirror in profile, touching the tip of her right cat ear with her fingers, looking at her reflection for a long time. In the mirror her reflection does the same — but the reflected ear is still upright, a moment behind (subtle, easy to miss). Moonlight on her face.
- avoid: 0.10 0.10 0.80 0.45
- kuni: 0.53 0.30
- time: night

### mirror_turn
- gen: ref, 832x1216
- refs: mirror_late docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- purpose: она оборачивается от зеркала (на что-то за спиной); связка между панелью зеркала и панелью «его дверь»
- prompt: {STYLE} The same upper corridor as the first image at night, moonlight, herringbone parquet. The girl ({KUNI}, black maid dress with SHORT PUFFED BLACK SLEEVES trimmed with a white frill, bare forearms, white frilled apron, maid headband, black stockings, barefoot, exactly as in the first image) is NOT looking at the mirror any more and does NOT touch her ear: both arms are down. Her whole body has swung round so that the mirror is now BEHIND her, at the right edge of the frame, only its gilded frame partly visible and cropped by the frame edge; she stands facing the viewer's left, looking back along the corridor towards the far end, three-quarter view from the front, face clearly visible, eyebrows lifted, lips slightly parted, alert and puzzled, both cat ears perked up and turned the same way, tail raised in a question-mark curve. Medium-wide shot, her full figure on the right third, the long dark corridor on the left. No other people.
- avoid: 0.10 0.10 0.80 0.45; 0.70 0.28 0.10 0.09
- kuni: 0.75 0.33
- time: night

### mirror_door
- gen: ref, 832x1216
- refs: docs/locations/mansion/corridor.webp
- purpose: объект внимания, ЕГО дверь в конце коридора с полоской света из-под неё: Куни увидела её в зеркале за спиной; панель читается раньше реплики «Хм»
- prompt: {STYLE} A tall vertical manga panel, the same upper corridor as the first image at night, a straight-on view down to ONE closed tall white panelled door (his bedroom door) set slightly LEFT of the horizontal center and shown COMPLETELY, from the floor to the top of the frame, with nothing cut off and nothing in front of it; a thin strip of warm yellow light shines from under the door onto the dark herringbone parquet. Dark olive damask walls, the corner of a candle sconce. The door is placed so that its center is at about 40% of the image width. Thick, bold black ink manga FOCUS LINES (speed lines) radiate from the door outward and start close to the door frame, filling the wall and floor right around the door on both sides (the lines must be visible within 15% of the image width from the door, not only at the image corners), leaving only the door itself clean and sharp. No people, no text.
- avoid: 0.32 0.10 0.34 0.70
- time: night

## I.2 Оракул

### oracle
Устройство Оракула — `docs/props/oracle/README.md` (купола нет, одна щель спереди, рычаг справа). Принятые картинки
сделаны правкой прежних (с куполом) через gemini: «redraw only the machine as in docs/props/oracle/oracle.webp».
- gen: ref, 1216x832
- refs: docs/locations/mansion/study.webp docs/characters/kuni/kuni-maid.png docs/props/oracle/oracle.webp
- prompt: {STYLE} The same study as in the first image, from the same camera position by the door, at night: the bookcases and the globe on the left, the big mahogany desk with the green lamp switched off in front of the arched window, moonlight through the tall arched windows on the right. On the right, on its dark wooden cabinet by the near window, stands the brass automaton ({ORACLE}), its two lamps dark. In front of it stands the girl from the second image ({KUNI}, {MAID}), seen from behind and the side, looking at the machine with curiosity, her blue tail swaying, one hand on the edge of the cabinet. Dust floating in the moonlight.
- avoid: 0.55 0.15 0.35 0.65
- kuni: 0.62 0.32
- time: night

### oracle_close
- gen: ref, 1216x832
- refs: docs/locations/mansion/study.webp oracle docs/props/oracle/oracle.webp
- prompt: {STYLE} Close-up of the brass automaton from the reference images at night: {ORACLE}. The open intricate brass gears and cogs on top, the two round glass lamps on the front are both dark and unlit, the wide paper slot below them clearly visible, the brass lever on the right side. A brass plate on the base is blank and polished. Moonlight from the window behind, soft reflections on the brass. Old, beautiful, a little magical. No people, no text.
- avoid: 0.20 0.05 0.60 0.85
- time: night

### lamp_sat
- gen: edit oracle_close
- prompt: {EDIT_STYLE} The LEFT round glass lamp on the front of the automaton now glows bright warm golden yellow, casting a warm golden light on the brass and the open gears, a few gears look like they are turning. The right lamp stays dark. No text on the lamps or anywhere.
- avoid: 0.20 0.05 0.60 0.85
- time: night

### oracle_lever_mid
Кадр рычага (`gesture::Drag.frames`, четвёртая бумажка «Оракула»): она сама тянет рычаг — на полпути, лампы ещё тёмные.
- frozen: выровнен по `oracle_close` и вклеен в него только по рычагу и лампам (`tools/art/merge_frame.py data/img/01_meeting/02_interlude1/oracle_close.webp data/img/01_meeting/02_interlude1/oracle_lever_mid.webp 0.33 0.38 0.42 0.5`): иначе комната дрожит при смене кадров
- gen: edit oracle_close
- prompt: {EDIT_STYLE} One change only: the brass lever with the wooden handle on the right side of the automaton is pulled halfway down, pointing straight sideways now. Both round glass lamps stay dark and unlit. Keep exactly the same: the automaton, the gears, the paper slot, the brass plate, the study, the moonlight, the camera and the framing. No hands, no people, no text.
- avoid: 0.20 0.05 0.60 0.85
- time: night

### oracle_lever_unsat
Кадр рычага (`gesture::Drag.frames`): рычаг дотянут до упора — и тут же правая лампа: unsat. Остаётся картинкой панели.
- frozen: выровнен по `oracle_close` и вклеен в него только по рычагу и лампам (`tools/art/merge_frame.py data/img/01_meeting/02_interlude1/oracle_close.webp data/img/01_meeting/02_interlude1/oracle_lever_unsat.webp 0.33 0.38 0.42 0.5`): иначе комната дрожит при смене кадров
- gen: edit oracle_close
- prompt: {EDIT_STYLE} Two changes only: 1) the brass lever with the wooden handle on the right side of the automaton is pulled all the way down, pointing down. 2) The RIGHT round glass lamp on the front now glows a dull deep red, a weak cold glow on the brass; the left lamp stays dark. Keep exactly the same: the automaton, the gears, the paper slot, the brass plate, the study, the moonlight, the camera and the framing. No hands, no people, no text on the lamps or anywhere.
- avoid: 0.20 0.05 0.60 0.85
- time: night

### oracle_lever_sat
Кадр рычага первых трёх раундов «Оракула» (`gesture::Drag.frames`): рычаг дотянут до упора — и загорается левая лампа:
sat. Остаётся картинкой панели вместо `lamp_sat`.
- frozen: выровнен по `oracle_close` и вклеен в него только по рычагу и лампам (`tools/art/merge_frame.py data/img/01_meeting/02_interlude1/oracle_close.webp data/img/01_meeting/02_interlude1/oracle_lever_sat.webp 0.33 0.38 0.42 0.5`)
- gen: edit oracle_lever_unsat
- prompt: {EDIT_STYLE} Two changes only: 1) the RIGHT round glass lamp goes dark and unlit, no red glow anymore. 2) The LEFT round glass lamp now glows bright warm golden yellow, casting a warm golden light on the brass and the open gears. Keep exactly the same: the lever pulled all the way down, the automaton, the gears, the paper slot, the brass plate, the study, the moonlight, the camera and the framing. No hands, no people, no text on the lamps or anywhere.
- avoid: 0.20 0.05 0.60 0.85
- time: night

### oracle_lever_dark
Кадр рычага на «Я тут случайно» (`gesture::Drag.frames`): рычаг дотянут до упора, а обе лампы тёмные — мигнули и
погасли. Остаётся картинкой панели.
- frozen: выровнен по `oracle_close` и вклеен в него только по рычагу и лампам (`tools/art/merge_frame.py data/img/01_meeting/02_interlude1/oracle_close.webp data/img/01_meeting/02_interlude1/oracle_lever_dark.webp 0.33 0.38 0.42 0.5`)
- gen: edit oracle_lever_unsat
- prompt: {EDIT_STYLE} One change only: the RIGHT round glass lamp goes dark and unlit, no red glow anymore, so both lamps are dark now. Keep exactly the same: the lever pulled all the way down, the automaton, the gears, the paper slot, the brass plate, the study, the moonlight, the camera and the framing. No hands, no people, no text on the lamps or anywhere.
- avoid: 0.20 0.05 0.60 0.85
- time: night

### ask
Подводка к выбору бумажки (`Story.ChoicesHaveSetupBeat`): Куня с карандашом у губ и пустой бумажкой думает, что
спросить. Принята после правки рычага (gemini поставил его на заднюю стенку; правка: «lever on the side facing the
viewer»).
- gen: ref, 1216x832
- refs: docs/locations/mansion/study.webp docs/props/oracle/oracle.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} Night in the study from the first image. Medium shot from the side: the girl from the third and fourth images ({KUNI}, {MAID}) stands at the dark wooden cabinet with the Oracle ({ORACLE}); its front with the slot and the lamps faces her, so its lever is on the side facing the viewer. She holds one blank slip of paper in one hand and taps the end of a pencil against her lower lip with the other, looking up at the machine, thinking hard what to ask, ears perked, tail curled into a question mark. A small stack of blank slips lies on the cabinet next to the machine. {HANDS}
- shows: бумажка, карандаш
- avoid: 0.50 0.06 0.22 0.38; 0.17 0.12 0.28 0.66
- kuni: 0.60 0.26
- time: night

### oracle_unfair
«…так нечестно» (`01_meeting/02_interlude1/Oracle.cpp`, бумажка «Я тут случайно»): обе лампы погасли, на панели её лицо, а не один автомат
(рецензия w1a: «на ключевых эмоциях Куни нет»). Правка `ask`: тот же кадр, другой момент.
- gen: edit ask
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The moment right after both lamps of the automaton blinked and went out: both round glass lamps are completely dark and unlit, the room is darker, only pale moonlight from the window. The girl no longer taps the pencil on her lip: she lowers the slip and the pencil and pouts at the machine, cheeks puffed out, lower lip pushed forward, eyebrows drawn together, offended like a child who lost a game, her cat ears turned back and a little flattened, her tail puffed up and bristling. Keep her face, her hair (long dark navy-blue hair with lighter sky-blue ends, exactly as in the second image, not teal, not lighter), her maid uniform with short puffed black sleeves and bare forearms, the automaton, the cabinet and the camera angle exactly as they are.
- shows: надулась, лампы погасли
- purpose: её обида на погасшие лампы: эмоция «…так нечестно» на лице, а не на машине
- avoid: 0.50 0.06 0.22 0.38; 0.17 0.12 0.28 0.66
- kuni: 0.60 0.26
- time: night

### oracle_unsure
«Значит, оставят и без пользы? …мм.» (`01_meeting/02_interlude1/Oracle.cpp`, четвёртая бумажка): правая лампа красная, она перечитывает
бумажку и не знает, радоваться ли. Правка `ask`. w8a p63: красный свет лампы читался как розовая прядь (розовые волосы —
канон только после Кабинета); прядь перекрашена openrouter-правкой старого файла (`art/base/01_meeting/02_interlude1/oracle_unsure_redlock.webp`), `--adopt`.
- gen: edit ask
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The RIGHT round glass lamp of the automaton now glows a dull deep red, the left one stays dark; a faint red glow falls on the brass and on the girl's cheek. The girl no longer looks up at the machine and no longer taps the pencil: she holds the small slip of paper in both hands at her chest and looks down at it, rereading it, unsure whether this is good or bad news: eyebrows slightly raised and drawn together, lips pressed in a small wavering half-smile, one cat ear up and the other turned sideways and down, her tail hanging still with only the tip curled. Keep her face, her hair (long dark navy-blue hair with lighter sky-blue ends, exactly as in the second image, not teal, not lighter), her maid uniform with short puffed black sleeves and bare forearms, the automaton, the cabinet and the camera angle exactly as they are. The red glow does not reach her hair: no red or pink lock anywhere in it.
- shows: красная лампа, бумажка, не понимает
- purpose: её растерянность после unsat на «только если полезной»
- avoid: 0.50 0.06 0.22 0.38; 0.17 0.12 0.28 0.66
- kuni: 0.60 0.26
- time: night

### paper_clean
Первая версия рисовала два автомата (один под куполом). Переделана через `gen: ref` с каноном Оракула: руки голые, `paper` (правка рукавов) совпадает с ней.
- gen: ref, 1216x832
- refs: docs/props/oracle/oracle.webp oracle_close docs/characters/kuni/kuni-maid.png
- prompt: {STYLE} Close-up on the top of the dark wooden cabinet: on the left and in the middle a girl's hand ({HANDS}; completely bare arm, no sleeve, no cuff, sleeveless maid dress from the third image at the edge) writes with a pencil on a small blank slip of paper, the other hand holds the slip flat; a small stack of blank paper slips and a pencil stub next to it. On the right edge of the frame, partly cut off, stands exactly ONE machine: the Oracle from the first image ({ORACLE}) — its round brass base, the front of its case with the wide paper slot, one unlit glass lamp. No glass dome anywhere, no second machine. The slips are blank.

### paper
Руки Куни — **полностью голые**, без рукавов и манжет (`docs/characters/kuni/README.md`). На `paper_clean` «white cuff» из промпта стал отдельной манжетой посреди
предплечья: читалось как рукав рубашки, который не доходит до кисти, с полоской кожи. Слова «cuff»/«sleeve» для Куни пишем только в отрицании.
- gen: edit paper_clean
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} Fix only her sleeves and arms to match the maid uniform of the second image: her maid dress is SLEEVELESS: no sleeves at all, no frills on the arms; her shoulders, upper arms, forearms, wrists and hands are completely bare skin. Remove every white wrist band, strip of fabric or sleeve on her arms entirely: no cuffs, no white bands, no gap of skin between fabric and the hand — just bare arms. Keep exactly as they are: both hands and fingers, the pencil, the paper slips, the pencil stub, the cabinet, the brass automaton, the window, the moonlight, her hair and the black dress with the white frilled apron.
- shows: бумажка, карандаш
- avoid: 0.25 0.20 0.50 0.60
- time: night

### moon
- gen: ref, 1216x832
- refs: docs/locations/mansion/study.webp
- prompt: {STYLE} The herringbone parquet floor of the study from the first image at night, close to the floor: long pale stripes of moonlight from the tall arched window lie across the parquet and creep slowly; the leg of the wooden cabinet of the automaton and a dark corner. A few blank slips of paper on the floor. Very quiet, time passing. No people.
- avoid: 0.30 0.30 0.40 0.40
- time: night

### purr
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png
- prompt: {STYLE} Extreme close-up of the girl from the first image ({KUNI}, white frilled maid headband) at night in the study: one blue cat ear, a strand of navy-blue hair, the corner of a small happy smile with a tiny fang showing, eyes closed, whiskers; she is purring. A warm golden glow from a lamp off-frame lights her cheek, pale moonlight from behind. Tender, private.
- avoid: 0.15 0.05 0.70 0.90; 0.12 0.35 0.48 0.57
- kuni: 0.35 0.60
- time: night

## I.3 Дневник

### diary
- gen: ref, 1216x832
- refs: docs/locations/mansion/study.webp docs/characters/kuni/kuni-maid.png
- prompt: {STYLE} On the green leather top of the big mahogany desk of the study from the first image, at night: an open old notebook with a worn brown leather cover, its cream pages completely blank; a pencil. The drawer of the desk is pulled out. A girl's hand ({HANDS}, bare forearm and wrist, no cuff) rests on the page; at the edge of the frame her arm leads up to the short puffed black sleeve (puff sleeve) with a white frill at the shoulder of the maid dress from the second image, with a bit of the white apron below. The green glass desk lamp is on and casts a small warm circle of light. No writing anywhere.
- avoid: 0.25 0.20 0.55 0.65
- screen: 0.397 0.59 0.11 0.11 -8
- time: night

### diary_page
Her entry on the page, close: on `diary` the handwriting was readable but small (QA w3/w4 №3, «сделай крупный план»).
- gen: edit diary
- time: none
- prompt: Keep the exact same anime art style, colours and warm lamp lighting as the first image. New camera: an extreme close-up looking straight down at the LEFT page of the same open old notebook with the worn brown leather cover, on the same green leather desk top. The cream paper page fills almost the whole frame, flat and evenly lit by the warm desk lamp light, with a narrow strip of the leather cover and the green desk at the frame edges and the spine and the beginning of the right page at the right edge. The girl's fingertips ({HANDS}, bare skin, no cuff) rest at the lower right corner of the page, the pencil lies beside them. The page is completely blank: no writing, no lines, no text, no letters, no numbers, no marks. No speech bubbles, no watermark, no panel borders.
- shows: страница тетради крупно, её пальцы и карандаш (запись пишет движок)
- avoid: 0.60 0.45 0.40 0.55
- screen: 0.20 0.16 0.50 0.40

## I.4 Ну позязя

### phone_glow
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-maid.png docs/locations/mansion/study.webp
- prompt: {STYLE} Close-up at night in the dark study: two girl's hands ({HANDS}) hold a black smartphone upright in the middle of the frame, its big screen completely blank, evenly lit plain grey-white with a soft glow, nothing on it. Her completely bare arms, forearms and wrists (sleeveless maid dress, no sleeves, no cuffs), the white frilled apron below. The phone glow lights her fingers; the room is dark around. {IPHONE}
- avoid: 0.25 0.05 0.50 0.90
- screen: 0.392 0.145 0.218 0.66
- time: night

### phone_hold_daylight
Правка `phone_glow` (рецензия w7a, стр 67–68: пальцы лежали поверх экрана, и чат, нарисованный движком, ложился на
них, «пальцы просвечивают»). Те же руки держат телефон за края и снизу, экран открыт целиком.
- gen: edit phone_glow
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} Redraw her two hands: REMOVE all the fingers that now lie across the front of the phone screen. Instead she cradles the phone from BELOW: the bottom edge of the black phone rests in her two cupped hands, her fingers are hidden behind the phone, only her two thumbs rest on the black bottom corners of the phone frame. Her hands are entirely BELOW the lower third of the phone and at its bottom corners; the upper two thirds and the middle of the screen have no hand on them at all. The whole grey-white glowing screen stays fully visible, plain and blank, nothing on it. Keep the phone exactly the same size, shape and position in the frame, the same dress with short puffy sleeves and white frills, the apron, the dark study and moonlight. {HANDS}. {IPHONE}
- time: night

### phone_hold
Тот же предрассветный свет, что `phone_huh` (w22 a): окно справа было белым днём.
- gen: edit phone_hold_daylight
- prompt: {EDIT_STYLE} Change ONLY the light: it is five in the morning before dawn, still dark outside. The tall windows show a deep dark-blue pre-dawn sky, not white daylight; the patches of window light on the floor become faint, cold and dark blue; the whole room is dim navy-blue night. The only bright light is the white glow of the phone screen. Keep EVERYTHING else exactly: her dark navy-blue hair with lighter blue tips (not teal, not lighter), the cat ears, the maid headdress, the phone, the hands, the framing.
- avoid: 0.25 0.05 0.50 0.90
- screen: 0.392 0.145 0.218 0.66
- time: night

### phone_ew_oldphone
Прежняя `phone_ew` (файл в `art/base/01_meeting/02_interlude1/`): телефон не по канону (одна камера + вспышка (7/8/SE)); база правки телефона (автор, 2026-11-22).
- gen: edit purr
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same extreme close-up of the girl, but now her eyes are OPEN and look down at a phone she holds below the frame: the warm golden lamp glow on the left is gone, instead her face is lit coldly from below by the white glow of a phone screen, the room behind her is dark with pale moonlight. Her expression: disgusted and creeped out, a sour grimace, upper lip pulled up on one side, eyes narrowed, eyebrows knitted; both cat ears pressed flat back against her head. Add manga effects drawn by hand: a few thin vertical blue-grey gloom hatching lines over her upper face (the «ew» shade) and one small cold sweat drop at her temple. Keep her hair exactly dark navy-blue with lighter sky-blue ends (as in the second image, not teal, not lighter), the maid headband, the choker with the small golden bell, the whiskers and the camera angle. {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### phone_ew_daylight
Реакция на «ну и не только ушек))» (`01_meeting/02_interlude1/Pubert.cpp`; рецензия w1a: «хочется её лица»). Правка `purr`: тот же
крупный план, свет телефона снизу вместо тёплой лампы.
- gen: edit phone_ew_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone she holds at the bottom of the picture: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same SMALL size, the same place and the same angle as the old phone: only its upper part peeks in at the very bottom edge of the picture, below her chin; it does NOT grow and does NOT cover her mouth, chin or choker. Dark graphite titanium like the old phone (not gold, not beige), dimly lit. Keep EVERYTHING else exactly as it is: the catgirl's long dark navy-blue hair with lighter blue tips keeps exactly its colour and shape (not teal, not lighter), her face, blue eyes, ears, maid headband, choker with the bell, clothes and pose stay the same; her disgusted face, the cold light from below, the dark room, the window, the light and the framing. Exactly one such phone. No text, no letters.
- time: night

### phone_ew
Тот же предрассветный свет, что `phone_huh` (w22 a).
- gen: edit phone_ew_daylight
- prompt: {EDIT_STYLE} Change ONLY the light: it is five in the morning before dawn, still dark outside. The tall windows show a deep dark-blue pre-dawn sky, not white daylight; the patches of window light on the floor become faint, cold and dark blue; the whole room is dim navy-blue night. The only bright light is the white glow of the phone screen. Keep EVERYTHING else exactly: her face and expression, her dark navy-blue hair with lighter blue tips (not teal, not lighter), the cat ears, the maid headdress, the phone, the hands, the framing.
- shows: брезгливость, уши прижаты, свет телефона
- purpose: её реакция на «и не только ушек»
- avoid: 0.00 0.15 0.60 0.80
- kuni: 0.35 0.55
- time: night

### phone_no
«Я сказала нет.» (`01_meeting/02_interlude1/Pubert.cpp`): её лицо, а не только руки с телефоном. Правка `purr`, как `phone_ew`.
- gen: edit purr
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same extreme close-up of the girl, but now her eyes are OPEN and look down at a phone she holds below the frame: the warm golden lamp glow on the left is gone, instead her face is lit coldly from below by the white glow of a phone screen, the room behind her is dark with pale moonlight. Her expression: calm and firm, a little cold, half-lidded steady eyes, mouth closed in a straight line, chin slightly raised, no smile; both cat ears upright and still. No manga effects. Keep her hair exactly dark navy-blue with lighter sky-blue ends (as in the second image, not teal, not lighter), the maid headband, the choker with the small golden bell, the whiskers and the camera angle. {IPHONE}
- shows: спокойно, твёрдо, свет телефона
- purpose: её «нет» на лице: отплата «ты можешь сказать нет»
- avoid: 0.15 0.05 0.70 0.90
- kuni: 0.50 0.50
- time: night

### photo_ear
Её фото pubert'у (`Pubert.cpp`, выбор «скинуть»: «это же просто уши»): одно ухо крупно, больше ничего. Движок рисует его
карточкой в пузыре чата (автор, 2026-12-08: «[фото: …]» текстом — халтура; страж `Story.ChatPhotosArePictures`).
Свет тот же, что `phone_hold`: пять утра, тёмно-синяя ночь, лицо и ухо светит экран.
- purpose: что она отправила: только ухо — и от этого ей противно
- gen: ref, 1024x768
- phone: none
- refs: phone_hold docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png
- prompt: {STYLE} A selfie snapshot taken with a smartphone camera held close above her head, slightly tilted and a little clumsy: an extreme close-up of ONE single blue cat ear of the girl from the second image, filling most of the frame, the soft fluffy pale inner fur of the ear, the ear upright; at the bottom edge only a strip of her long dark navy-blue hair (not teal, not lighter) and a bit of the white frilled maid headband next to the ear; no face, no eyes, no mouth, no second ear in the frame. Before dawn: the dark navy-blue study behind is out of focus, the ear is lit coldly and flatly from the front by the white glow of the phone screen. An ordinary unposed photo. {HANDS}
- shows: одно синее кошачье ухо крупно; лица нет
- time: night

### grey_mirror
- gen: ref, 832x1216
- refs: docs/locations/mansion/study.webp docs/characters/kuni/kuni-maid.png docs/characters/governess/governess-full.png
- prompt: {STYLE} The tall narrow mirror in a dark gilded frame by the door of the study from the first image, at night, seen straight on and filling almost the whole frame, only a thin strip of dark wall and the gilded frame around it; nothing outside the mirror, no legs, no feet, no people, no skirt in front of it. Everything is only inside the glass: we see the reflection of the girl from the second image ({KUNI}, {MAID}) from the chest up, her face lit from below by the glow of a phone in her hands, her bare arms (no sleeves, no cuffs) holding the phone; she stands naturally centred in the glass, one single girl. Behind her shoulder, also only inside the mirror, stands a tall figure in a plain dove-grey high-collared Victorian dress with long sleeves and grey gloves, like in the third image; the figure is cut off by the top of the mirror frame at the collar: the frame hides everything above the high collar, so no chin, no mouth, no face and no head are visible at all. The reflection is slightly colder and paler than the room. Eerie, quiet. {IPHONE}
- avoid: 0.43 0.33 0.30 0.20
- kuni: 0.58 0.45

## I.5 Рассвет

### grey_mirror_startle
- gen: edit grey_mirror
- prompt: {EDIT_STYLE} Change only HER reflection's expression and add manga effects: her eyes go wide with small shocked pupils, mouth slightly open, a pale face with two large hand-inked cold sweat drops with white highlights at her temple, thin vertical gloom hatching above her head inside the glass. The figure behind her keeps its pose, still faceless and cut off by the top of the frame, but its dress, sleeves and gloves are now clearly GREY: a muted dove-grey / ash-grey colour, noticeably darker than her white apron, not white, not cream, not silver-white (reader review w3a, item 6: «кто-то в сером»). Nothing else changes.
- shows: испуг, пот на лице в зеркале; за плечом фигура в сером платье
- kuni: 0.58 0.45
- avoid: 0.30 0.20 0.40 0.45
- time: night

### floor_sleep_empty
Первый кадр `ch1/Dawn` («Она возвращается в гостиную. Он спит»): он один, она ещё не села (рецензия w2a, п. 13: на
первом кадре она уже сидела на полу, а садится она во втором). Правка `floor_sleep` без неё.
- gen: edit floor_sleep
- prompt: {EDIT_STYLE} Remove the girl completely: nobody sits on the rug by the sofa, no cat ears, no tail, no maid dress anywhere; in her place the empty rug and the front of the sofa, continued naturally. Keep the sleeping man exactly as he is: his pose on his back, mouth slightly open, the smartphone screen-up on his chest, his arm hanging down off the sofa edge. Keep the room, the light, the windows and the camera exactly. {IPHONE}
- shows: он спит, телефон на груди, на полу никого
- avoid: 0.30 0.20 0.45 0.40
- papik: 0.55 0.32
- time: morning

### floor_sleep
- gen: ref, 1216x832
- refs: docs/locations/mansion/living.webp docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: {STYLE} The same living room as in the first image, just before dawn: the fire is out, the first pale bluish-grey light from the tall windows, light rain on the glass. On the old-gold velvet sofa the man from the third image ({HIM}) sleeps on his back, mouth slightly open, a smartphone lying screen-up on his chest, his right arm hanging down off the sofa edge. On the rug below, the girl from the second image ({KUNI}, {MAID}) sits on the floor with her back against the sofa, her head resting on the edge of the sofa next to his hanging hand, asleep, her blue tail curled around her. Quiet, tender. {IPHONE}
- needs: floor_sleep_empty
- avoid: 0.30 0.20 0.45 0.55
- papik: 0.55 0.32
- kuni: 0.45 0.55
- time: morning

### diary_line
Первый кадр «Хозяину?» (`ch1/Diary`): строка ещё не зачёркнута (рецензия w2a, п. 14: слово было зачёркнуто уже на
вопросе). Та же картинка, что `diary_written`, без зачёркивания и приписки. Карандаш лежит на столе, она показывает пальцем на
слово: с карандашом у конца строки читатель w5a решил, что «хозяину» пишет она сама.
- gen: edit diary_written
- prompt: {EDIT_STYLE} Remove only the pencil strike-through over the last word «хозяину» and remove the small pencil word «мне» written above it. The Russian line of neat even dark-ink handwriting «Записывай только то, что важно хозяину» stays exactly as it is, complete and untouched and legible, nothing is crossed out, nothing is written above it, nothing written on the right page. Her hand does not write: the pencil lies flat on the green desk beside the notebook, away from the page, and her empty hand rests on the left page below the line, the index fingertip touching the paper just under the word «хозяину» and pointing at it, as if asking about it. Keep exactly as they are: the notebook, the desk, lamp, drawer, her sleeve and apron, the lighting, the composition.
- shows: чистая страница, палец под строкой; строку «Записывай только то, что важно хозяину» пишет движок (NOTEBOOK, `screen`), переводится; арт: правка «Erase ALL writing» поверх этой
- avoid: 0.25 0.20 0.55 0.65
- screen: 0.355 0.578 0.16 0.08 -10
- time: night

### diary_written
Та же тетрадь, на первой странице чужая строка ровного почерка «Записывай только то, что важно хозяину», последнее
слово зачёркнуто карандашом, над ним её «мне» (`ch1/Diary`). Рецензии w2a/w3a, п. 5: абстрактные петли читались
латинской тарабарщиной, а «сверху пишет» не было видно: строку пишет gemini по-русски (исключение из «текста на
картинках нет»: эта строка — сюжет, перевод пойдёт перерисовкой).
- gen: edit diary
- prompt: {EDIT_STYLE} The notebook page is no longer blank. In the MIDDLE of the LEFT cream page (with empty paper above it) there are two lines of neat, even, upright dark-ink handwriting in RUSSIAN Cyrillic letters, clearly legible: line 1 «Записывай только то,», line 2 «что важно хозяину». The last word «хозяину» is crossed out with one firm horizontal pencil strike-through. The small Russian word «мне» in a rounder grey pencil hand is written ABOVE the crossed-out «хозяину», higher on the page than it, squeezed in between line 1 and line 2 to the right of «то,» — like a correction written above a struck word. Nothing at all is written below the crossed-out word. No other writing anywhere, the right page stays blank. The girl's hand holds the pencil with its tip just above the word «мне» on the left page. Keep exactly as they are: the desk, lamp, drawer, her bare forearm, her sleeve and apron, the lighting, the composition.
- shows: чистая страница, карандаш; строку и «~~хозяину~~ мне» пишет движок (NOTEBOOK, `~~` зачёркивает), переводится; арт: правка «Erase ALL writing» поверх этой
- needs: diary_line
- avoid: 0.25 0.20 0.55 0.65
- screen: 0.38 0.578 0.16 0.08 -11
- time: night

## Волна 8 L1 (остатки рецензий)

### phone_huh_oldphone
Прежняя `phone_huh` (файл в `art/base/01_meeting/02_interlude1/`): телефон не по канону (одна камера (7/8/SE)); база правки телефона (автор, 2026-11-22).
- gen: edit phone_ew_oldphone
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change only her expression: she is puzzled and surprised, eyes wide open and round, blinking at the phone below the frame, eyebrows raised, mouth a small open "o", head tilted a little, both cat ears perked straight up. Remove the disgust: no grimace, no gloom hatching, no sweat drop. Add one small hand-inked manga confusion mark (a little loose spiral squiggle) beside her head. Keep the cold phone light from below, her hair exactly dark navy-blue with lighter sky-blue ends, the maid headband, the choker with the golden bell, the whiskers, the dark room and the camera. No text, no letters, no question marks. {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### phone_huh_daylight
«Телефон? Откуда у меня телефон?» (`ch1/Pubert`): её лицо, а не кабинет.
- gen: edit phone_huh_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone she holds at the bottom of the picture: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: the catgirl's long dark navy-blue hair with lighter blue tips keeps exactly its colour and shape (not teal, not lighter), her face, blue eyes, ears, maid headband, choker with the bell, clothes and pose stay the same; her puzzled face, the swirl mark, the cold light from below, the dark room, the window, the light and the framing. Exactly one such phone. No text, no letters.
- time: night

### phone_huh
Под утро, 05:12 (w22 a, автор): окна были как днём, теперь тёмно-синие предрассветные.
- gen: edit phone_huh_daylight
- prompt: {EDIT_STYLE} Change ONLY the light: it is five in the morning before dawn, still dark outside. The tall windows show a deep dark-blue pre-dawn sky, not white daylight; the patches of window light on the floor become faint, cold and dark blue; the whole room is dim navy-blue night. The only bright light is the white glow of the phone screen. Keep EVERYTHING else exactly: her face and expression, her dark navy-blue hair with lighter blue tips (not teal, not lighter), the cat ears, the maid headdress, the phone, the hands, the framing.
- shows: удивление, свет телефона
- avoid: 0.00 0.15 0.60 0.80; 0.15 0.42 0.36 0.43
- kuni: 0.35 0.67
- time: night

### formula_sheet
«Длинная формула о том, как кот попадает в закрытые комнаты» (`ch1/Oracle`): огромный исписанный лист на весь кадр.
- gen: ref, 832x1216
- refs: paper moon
- prompt: {STYLE} Looking straight down at the dark wooden top of the Oracle cabinet and the parquet below it at night, in the moonlight of the first two images: a very long sheet made of many small paper slips glued end to end, curling off the edge of the cabinet and spilling down onto the floor in loose loops, every slip densely covered edge to edge in small grey pencil scribbles that read as a long hand-written logic formula: illegible tiny handwriting squiggles, brackets, arrows, crossed-out bits, little boxes, and in the middle a tiny doodle of a cat walking through a closed door. Pale silver moonlight stripes cross the paper. At the top edge of the frame only a girl's small hand with a short pencil writes the next line (bare forearm, the edge of a short black puff sleeve with a white frill). {HANDS} No readable words, no letters you could read, no numbers, no speech bubbles.
- shows: огромный исписанный лист, формула, рисунок кота
- avoid: 0.25 0.20 0.50 0.50
- time: night

## Крупные планы (story/tests/art/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### chairs_gloom_close
Крупный план `chairs_gloom` для 01_meeting/02_interlude1/Walk.cpp:21: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup chairs_gloom 0.5312 0.3996 0.1975 0.3607
- time: night
- avoid: 0.000 0.000 0.348 0.833
- kuni: 0.500 0.417
- prompt: the same as the first image.

### diary_written_close
Крупный план `diary_written` для 01_meeting/02_interlude1/Diary.cpp:38: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup diary_written 0.1971 0.3920 0.5060 0.4160
- time: night
- avoid: 0.105 0.000 0.895 1.000
- screen: 0.362 0.447 0.316 0.192 -11
- prompt: the same as the first image.

### lamp_unsat_close
Крупный план `lamp_unsat` для 03_memory/04_edge/EdgeLoop.cpp:181: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup 03_memory/04_edge/lamp_unsat 0.2946 0.3101 0.4308 0.4197
- time: night
- avoid: 0.000 0.000 1.000 1.000
- prompt: the same as the first image.

### oracle_close_close
Крупный план `oracle_close` для 01_meeting/02_interlude1/Oracle.cpp:104 (раунд со щелью): zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup oracle_close 0.3329 0.3496 0.2742 0.5009
- time: night
- avoid: 0.000 0.000 1.000 1.000
- prompt: the same as the first image.
