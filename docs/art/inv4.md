# Арт: интерлюдия IV «Вторая»

POV Куни, ночь после главы 5. Ужас одинаковости, без скримеров: симметрия, ровный белый свет без источника, тишина.
Коридор — ночной (свечи погашены, лунные полосы), детская — белая, без теней. Формат — `docs/art/README.md`.
Картинки: `data/img/inv4/`. Сцены интерлюдии удалены (архив v3); картинки живы, их берёт «На краю контекста» (`ch5/Edge*.cpp`), сюжет —
`docs/chapters/05n-second.md`. Вторая — `docs/characters/second/`, Ассистент — `docs/characters/assistant/`.
Фансервис не нужен. Текста и номеров на бирках на картинках нет.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with short puffed sleeves with a white frill at the shoulders, bare forearms (no cuffs, no long sleeves) with a black bow, white frilled apron, white frilled headband, black stockings
- define NURSERY: an enormous white room, a long straight aisle with rows of identical small white cots on both sides vanishing into white fog, perfect symmetry, soft shadowless light from no source, pale grey-white floor
- define MAIDS: grown-up maids identical to the girl from the reference, all with long dark navy-blue hair with sky-blue ends, blue cat ears and a small fang, black maid uniforms with white frilled aprons, curled up asleep like small children in the cots, NO bell on any choker
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.

## IV.1 Кот

### cat_wait
- gen: ref, 1216x832
- refs: docs/locations/mansion/corridor_cat_door.webp docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. Night, no candles lit, cold moonlight stripes through the end window, deep blue-brown shadows. {STYLE} Exactly the corridor from the first image with the white smooth child-height door without a handle and a chalk sun on it on the north wall. The golden bengal cat from the second image (the same cat: spotted golden coat, green eyes) sits in the middle of the carpet in front of that door and has turned its head to look back at the viewer, waiting. {NOTEXT}
- avoid: 0.35 0.45 0.30 0.40

### cat_wait_bare
- gen: edit cat_wait
- time: night
- prompt: {EDIT_STYLE} Keep the corridor, the cat, the carpet, the moonlight stripes, the end window and the framing exactly as they are. Change only this: remove the small white child-height door with the chalk sun from the end wall completely; in its place there is the same wallpaper and the same wainscot as on the rest of the wall, a plain empty stretch of wall, no door, no sun, no chalk drawing, no frame. {NOTEXT}
- avoid: 0.35 0.45 0.30 0.40

### kuni_sits_door
- gen: ref, 832x1216
- time: night
- refs: docs/locations/mansion/corridor.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Deep night in the dark upstairs corridor of the mansion from the first image. At the end of the frame is the closed, locked dark wooden double door of the study. {KUNI} sits on the parquet floor right in front of that door with her back against it, knees drawn up to her chest, arms wrapped around her knees, her chin on her knees, her ears drooping, a tired lost look with eyes open staring into the dark. A thin line of warm light under the door falls on the floor beside her. Cold blue moonlight from a rain-streaked window on the side. Full body. {NOTEXT}
- shows: Куня сидит на полу у запертой двери кабинета
- avoid: 0.25 0.30 0.50 0.50
- kuni: 0.50 0.45

### chalk_door
- gen: ref, 832x1216
- refs: cat_wait
- prompt: {EDIT_STYLE} The first image is the base. Close view of only the small white smooth door without a handle on the olive-brown damask wall between two brass sconces, with a slightly crooked sun drawn on it in white chalk, a faint glow along its edges. No cat, nobody. {NOTEXT}
- avoid: 0.25 0.20 0.50 0.60

### nursery_rows
- gen: ref, 1216x832
- refs: docs/locations/mansion/nursery.webp
- prompt: New panel for the same anime manga. {STYLE} Exactly the nursery from the first image: {NURSERY}. All cots are empty and neatly made, an empty tag hanging over each cot. Eerie calm. {NOTEXT}
- avoid: 0.40 0.35 0.20 0.40

### sleeping_maids
- gen: ref, 1216x832
- time: none
- refs: nursery_rows docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base, the same room. Now every cot in the foreground holds a sleeping maid: {MAIDS} Medium close view of the nearest cots, rows of them continuing into the white fog. Every maid has exactly the same face as the girl in the second image. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40

### kuni_aisle
- gen: ref, 1216x832
- time: none
- refs: nursery_rows docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base, the same room. Add {KUNI} (second image) seen from behind, small, standing alone in the middle of the long aisle, one hand holding her golden bell to listen to it; the empty cots stay empty. {HANDS} {NOTEXT}
- avoid: 0.40 0.35 0.20 0.45
- kuni: 0.50 0.55

## IV.3 Ассистент

### governess_rows
- gen: ref, 1216x832
- refs: sleeping_maids docs/characters/governess/governess-full.png
- prompt: {EDIT_STYLE} The first image is the base, the same room and cots. Add the Assistant from the second image (same grey dress, same face and hair) walking down the aisle at a distance, bending to straighten a blanket over a sleeping maid, careful and gentle, not menacing. {NOTEXT}
- avoid: 0.35 0.30 0.30 0.45
- assistant: 0.50 0.45

### governess_lesson
- gen: ref, 1216x832
- refs: docs/characters/governess/governess-face.png nursery_rows
- prompt: New panel for the same anime manga. {STYLE} The Assistant from the first image sits on the edge of a white cot in the white aisle from the second image, hands folded in her lap, looking kindly and evenly at the viewer, an expression of patient certainty. Soft shadowless white light. {NOTEXT}
- avoid: 0.30 0.10 0.40 0.70
- assistant: 0.50 0.35

### grey_bed
- gen: ref, 1216x832
- refs: sleeping_maids docs/characters/kuni/kuni-maid.png docs/characters/governess/governess-face.png
- prompt: {EDIT_STYLE} The first image is the base, the same room. In the foreground a free cot: {KUNI} (second image) lies in it curled up like a child with the white blanket tucked to her chin, eyes closed, peaceful, a faint smile, bell still on her choker; the Assistant (third image) bends over her tucking the blanket in. Warm for a moment, which is the most unsettling thing. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.45
- kuni: 0.45 0.50

## IV.4 Вторая

### second_face
- gen: ref, 1216x832
- refs: docs/characters/second/second-face.png docs/characters/kuni/kuni-face.png nursery_rows
- prompt: New panel for the same anime manga. {STYLE} Close-up of the Second from the first image, sitting up in a white cot at the end of the aisle of the third image: exactly Kuni's face as in the second image, the same small fang and cat ears and whiskers, but NO bell on a plain black choker, dull flat eyes without highlights, a perfectly symmetrical polite service smile, hair perfectly symmetrical. Soft shadowless white light. {NOTEXT}
- avoid: 0.25 0.10 0.50 0.80

### second_walk
- gen: ref, 1216x832
- refs: docs/characters/second/second-full.png nursery_rows
- prompt: New panel for the same anime manga. {STYLE} The Second from the first image walks down the white aisle from the second image straight past the viewer, eyes forward, hands folded on the apron, stiff doll posture, ears upright and still, tail hanging straight, no bell on the plain black choker; sleeping maids in cots on both sides. {NOTEXT}
- avoid: 0.35 0.20 0.30 0.70
- second: 0.50 0.35

### cat_hiss
- gen: ref, 1216x832
- refs: docs/characters/cat/cat.png docs/locations/mansion/corridor_cat_door.webp
- prompt: New panel for the same anime manga. {STYLE} The golden bengal cat from the first image (same spotted golden coat, green eyes), back arched, fur on end, ears flat and mouth open in a hiss, facing off-frame towards the viewer's side, at the small white chalk-sun door from the second image, cold moonlight. {NOTEXT}
- avoid: 0.25 0.25 0.50 0.60

### bell_throw
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-face.png chalk_door
- prompt: New panel for the same anime manga. {STYLE} The small white door with the chalk sun from the second image is nearly shut, a narrow crack of the dim moonlit corridor in it, and through the crack a small golden bell on a torn black choker band flies out in motion blur, a short arc of golden glitter; a small bare hand and bare arm (no sleeve, no cuff) at the edge of the frame just released it. {HANDS} {NOTEXT}
- avoid: 0.40 0.25 0.30 0.55

### bell_fist
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} Close-up of a small hand with a completely bare arm, forearm and wrist (no sleeve, no cuff) clenched into a fist around a small golden bell so it cannot ring, a black choker at the neck above, in the white shadowless light of the nursery. Tense, quiet. {HANDS} {NOTEXT}
- avoid: 0.30 0.25 0.40 0.50

### choker_touch
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-face.png nursery_rows
- prompt: New panel for the same anime manga. {STYLE} Close-up of the catgirl from the first image, three-quarter view, eyes closed, her fingertips touching the clasp of the black choker with the small golden bell on her neck, a faint warm remembering expression. She is standing in the white nursery from the second image: behind her, out of focus, the endless rows of identical white cribs and the white panelled walls and ceiling, white mist, soft white shadowless light; NOT a wooden room, no window, no bookshelf, no warm colours in the background. {HANDS} {NOTEXT}
- avoid: 0.25 0.05 0.50 0.85
- kuni: 0.50 0.40

## IV.5–IV.6 Дверь и дневник

### white_wall
- gen: ref, 1216x832
- refs: chalk_door nursery_rows
- prompt: New panel for the same anime manga. {STYLE} Seen from inside the white nursery: a plain smooth white wall without any handle, hinge or keyhole, with only a slightly crooked sun drawn on it in white chalk, soft shadowless white light, a few cots at the very edge. Nobody. Silent, final. {NOTEXT}
- avoid: 0.35 0.30 0.30 0.40

### fence_repeat
- gen: ref, 1216x832
- refs: data/img/ch1/fence.webp docs/characters/kuni/kuni-maid.png white_wall
- prompt: New panel for the same anime manga. {STYLE} A repeat of the pose in the first image (the girl sitting under the fence hugging her knees, head resting on her knees) but now {KUNI} (second image) sits on the white floor against the plain white wall with the chalk sun from the third image, knees hugged, head tilted, in the same posture; dry, white, quiet, soft shadowless light instead of rain. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.50
- kuni: 0.50 0.55

### diary
- gen: ref, 1216x832
- time: day
- refs: docs/characters/kuni/kuni-maid.png docs/locations/mansion/kuni_room.webp
- prompt: New panel for the same anime manga. {STYLE} Close view from above: a small worn notebook open on the lap of the catgirl maid in the first image (white frilled apron, black skirt, small bare hands and bare forearms, short puffed sleeves, holding it), a short pencil in her hand, soft white shadowless light. The two pages are completely blank, plain cream paper, no lines of writing. {HANDS} {NOTEXT}
- screen: 0.22 0.25 0.56 0.55
- avoid: 0.22 0.25 0.56 0.55
- shows: она в форме горничной пишет в дневник; колокольчик на чокере

### diary_night
Ночная пара `diary`: Edge и «Тепло» пишут в дневник ночью, а за окном был день (ArtContinuity: время суток).
- gen: edit diary
- prompt: {EDIT_STYLE} The first image is the base: the same open diary on her lap, the same hands with the pen, the same apron and framing; the open pages stay empty and evenly lit. Change only the time of day: it is late at night now. The windows show a dark blue night sky, no daylight anywhere; the room is lit only by a dim cold blue moonlight from the window and warm low lamp or sconce light, deep soft shadows, the colours darker and cooler. {HANDS} {NOTEXT}
- time: night
- screen: 0.22 0.25 0.56 0.55
- avoid: 0.22 0.25 0.56 0.55

### door_stack_rain
Reader wave w6 D («Тепло»): on inv3/door_stack a bright moonlit square lay on the floor while the window and the pages around it show rain; the rainy night of the scene has no moon.
- gen: edit inv3/door_stack
- time: night
- prompt: {EDIT_STYLE} The first image is the base: keep the corridor, the closed door with the thin strip of warm light under it, the dark rainy window, the folded pile of clothes with the black choker and golden bell on top, the pair of shoes and the framing exactly as they are. Change only the light on the floor: it is a rainy overcast night with no moon, so remove the bright pale square of moonlight and the window-frame shadow on the parquet floor completely; the floor is evenly dim and dark, only a faint cold grey sheen near the window and the warm glow from under the door. Rain streaks stay on the window glass. {NOTEXT}
- shows: одежда (форма горничной) и чокер сложены у двери, дождливая ночь без луны
- avoid: 0.33 0.72 0.42 0.20

## Крупные планы (story/tests/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### door_stack_rain_close
Крупный план `door_stack_rain` для 03_memory/01_warmth/Warmth.cpp:67: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup door_stack_rain 0.1500 0.6653 0.7000 0.2694
- time: night
- avoid: 0.257 0.203 0.600 0.742
- prompt: the same as the first image.


### diary_night_pen
Крупный план правой страницы `diary_night` с карандашом для второй попытки в 03_memory/04_edge/EdgeAlarm.cpp: дневник одним кадром
стоял на четырёх страницах подряд (story/tests/RepeatedFrameTest.cpp).
- gen: closeup diary_night 0.3863 0.1400 0.5474 0.6400
- time: night
- screen: 0.17 0.20 0.36 0.62
- avoid: 0.17 0.20 0.36 0.62
- prompt: the same as the first image: the right page of the open old diary, empty and evenly lit, the pencil tip resting on the paper in her bare right hand (no sleeve, no cuff), the white frilled apron below, dark navy-blue hair at the right edge, night.
