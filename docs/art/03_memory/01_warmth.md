# Арт: 03_memory/01_warmth

Картинки: `data/img/03_memory/01_warmth/`, сцены: `story/src/story/03_memory/01_warmth/`, список id: `story/src/story/03_memory/01_warmth/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `inv3.md`, `inv4.md`.

Из `inv3.md`:

POV Куни, ночь после главы 4. Дом спит: свечи погашены, лунные полосы, дождь, свет экранов. Холоднее, чем дни в
доме, но не синий IRL. Формат — `docs/art/README.md`. Картинки: `data/img/03_memory/01_warmth/`, `art/base/03_memory/01_warmth/`. Сцены —
`story/src/story/03_memory/01_warmth/`, сюжет — `docs/chapters/04n-invisible.md`.

**Фансервис — целомудренная камера.** С середины эпизода Куня невидима и без одежды, поэтому её тела нет ни в одном
кадре: видно только то, что видно ему — сложенная форма, пустой чокер, вмятины на ковре, провод в воздухе, капля
воды, его рука. Единственный кадр с ней самой до рубашки — `silhouette_back`: тёмный силуэт со спины, волосы
закрывают спину, кадр обрезан выше талии. Потом — его рубашка (`shirt`, по `kuni-shirt.png`, без чокера).
Тонкий «призрачный» контур из `04n-invisible.md` движок пока не рисует; вместо него — то, что проступает само (капля).

Из `inv4.md`:

POV Куни, ночь после главы 5. Ужас одинаковости, без скримеров: симметрия, ровный белый свет без источника, тишина.
Коридор — ночной (свечи погашены, лунные полосы), детская — белая, без теней. Формат — `docs/art/README.md`.
Картинки: `data/img/03_memory/01_warmth/`. Сцены интерлюдии удалены (архив v3); картинки живы, их берёт «На краю контекста» (`Edge*.cpp`), сюжет —
`docs/chapters/05n-second.md`. Вторая — `docs/characters/second/`, Ассистент — `docs/characters/assistant/`.
Фансервис не нужен. Текста и номеров на бирках на картинках нет.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define NIGHT: Deep night in the sleeping house: all candles are out, cool silver moonlight through the windows in long stripes, rain on the glass, deep blue-brown shadows, still warm wood tones, not a cold blue computer light.
- define INVISIBLE: Nobody is visible in the frame: no body, no skin, no limbs, no silhouette, no person at all.
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with short puffed sleeves with a white frill at the shoulders, bare forearms (no cuffs, no long sleeves) with a black bow, white frilled apron, white frilled headband, black stockings
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins

## Б.1–Б.2 Зелье

### empty_uniform_study
- gen: ref, 832x1216
- time: night
- refs: docs/locations/mansion/study.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} {NIGHT} The tall narrow mirror in a dark gilded frame by the door of the study from the first image, seen straight on, filling most of the frame. In the mirror: the black maid uniform from the second image floats upright in the air with nobody inside it, as if worn by an invisible girl: the black dress with short puffed sleeves and white shoulder frills (bare forearms, no cuffs), the white frilled apron, the white frilled headband hovering where a head would be, the black stockings and black mary jane shoes standing on the floor, the black choker with the small golden bell floating at neck height. The short puffed sleeves hang empty, no arms, no hands; the collar is empty, no neck, no head, no hair. {INVISIBLE} The room behind in the mirror is the dark study. Eerie and a little funny. {NOTEXT}
- avoid: 0.20 0.05 0.60 0.90

### empty_uniform
- gen: edit empty_uniform_study
- time: night
- refs: docs/locations/mansion/corridor.webp
- prompt: {EDIT_STYLE} Keep the mirror, its gilded frame and the floating empty maid uniform (the dress, the apron, the headband, the stockings, the shoes, the choker) exactly as they are. Change only the place: this is the tall mirror in a gilded frame on the wall of the second-floor corridor from the second image, at night. Around the frame and reflected in the mirror is that corridor: olive-brown damask wallpaper, white wainscot panels below, a landscape painting in a gilded frame, an unlit candle sconce, the burgundy runner on the herringbone parquet, moonlight from the tall end window. No study, no bookcases, no desk. {INVISIBLE} {NOTEXT}
- purpose: форма без неё в зеркале коридора, у двери кабинета: здесь она раздевается (то же зеркало пустеет в mirror_empty)
- shows: форма горничной висит в воздухе в зеркале; зеркало в коридоре
- avoid: 0.20 0.05 0.60 0.90

## Б.3–Б.4 Заметки

### warmth_haze
- gen: edit 04_crisis/01_crisis/bedroom_dark
- time: night
- purpose: 🌙 «тепло» (03_memory/01_warmth/Warmth.cpp, смысл 1/5): её жар виден как воздух, а не как тело; холод из окна и горячий воздух, уходящий вверх, показаны кадром, а не только боксами
- prompt: {EDIT_STYLE} Change only the air in the exact horizontal centre of the image, standing on the patterned rug in the foreground just right of the bedpost, in front of the armchair (NOT at the desk, NOT at the window, NOT at the right wall). There the air is subtly distorted like hot air above asphalt in summer: a barely visible, glassy, transparent vertical shimmer, the rug pattern and the far wall behind it look slightly wavy and refracted, rising towards the ceiling. It is NOT smoke, NOT a vortex, NOT a ghost, NOT a column or beam of light, has no straight edges and no glow: only the things behind it look wavy, has no colour of its own and no human shape: no outline, no body, no silhouette. Low on the floor a few very thin faint wisps of cold mist from the open window creep along the parquet towards that spot. The man in the bed keeps sleeping in exactly the same pose. The candle by the bed stays unlit, no new light sources. SCALE: the bed stays the wide DOUBLE bed of the first image, exactly its size and place; the man keeps exactly his size and place in it (he takes less than half of the bed's width, his head on the pillow at the headboard, his feet well before the foot posts). {NOTEXT}
- avoid: 0.06 0.40 0.30 0.30; 0.45 0.35 0.25 0.50
- papik: 0.17 0.66
- shows: дрожащий горячий воздух посреди комнаты; холодный туман из окна

### warmth_shame
- gen: edit warmth_haze
- time: night
- purpose: 🌙 «тепло», смысл 5б: стыд невидимой девушки, манпу в пустом воздухе (тела нет, а стыд видно, как капля в inv3)
- prompt: {EDIT_STYLE} Change only the hot-air shimmer in the horizontal centre of the room. Add classic anime embarrassment manpu floating in that empty air at the height of a standing person's face, as if drawn on an invisible face: two small groups of short diagonal pink blush hatching lines side by side (where cheeks would be), and one small glossy sweat drop just above and to the right of them. Nothing else: NO face, NO eyes, NO outline, NO body, NO silhouette, NO hands — only the floating blush lines and the drop over the shimmering air. The man in the bed keeps sleeping in exactly the same pose, the candle stays unlit. SCALE: the bed stays the wide DOUBLE bed of the first image, exactly its size and place; the man keeps exactly his size and place in it (he takes less than half of the bed's width, his head on the pillow at the headboard, his feet well before the foot posts). {NOTEXT}
- avoid: 0.06 0.40 0.30 0.30; 0.45 0.35 0.25 0.50
- papik: 0.17 0.66
- shows: румянец и капля пота висят в воздухе посреди комнаты

### warmth_slipped
- gen: edit 04_crisis/01_crisis/bedroom_dark
- time: night
- purpose: 🌙 «тепло», смысл 5: он спит и ничего не решает, одеяло сползло; холод из окна
- prompt: {EDIT_STYLE} Change only the blanket: in his sleep the man has pushed the burgundy blanket down to his waist, his shoulder, arm and back are uncovered, and he is STILL WEARING exactly the same plain dark grey t-shirt as in the first image (not shirtless), the edge of the blanket has half slipped off the side of the bed towards the floor. He keeps sleeping peacefully on his side, the same face and pose. Apart from the sleeping man there is nobody else in the room. SCALE: the bed stays the wide DOUBLE bed of the first image, exactly its size and place; the man keeps exactly his size and place in it (he takes less than half of the bed's width, his head on the pillow at the headboard, his feet well before the foot posts). {NOTEXT}
- avoid: 0.06 0.40 0.30 0.30; 0.62 0.40 0.14 0.20
- papik: 0.17 0.66
- shows: он спит, одеяло сползло до пояса

### warmth_sweat
- gen: edit warmth_slipped
- time: night
- purpose: 🌙 «тепло», смысл 1/5 (симметрия): у него во сне та же капля пота, что висит в воздухе у неё (`warmth_shame`). Две одинаковые капли: видимый и невидимая греются одинаково и не выбирали этого
- prompt: {EDIT_STYLE} Add only one thing: a single LARGE classic manga sweat drop (a clean teardrop shape, pale blue-white with a white highlight and a thin dark outline, exactly the cartoon style of an anime sweat drop, about as tall as his ear) sitting ON the side of the sleeping man's head at the temple, touching the skin beside his eye, not floating above his hair. It must be the most noticeable thing on his face. His face stays calm and asleep, the same pose, the same grey t-shirt, the blanket pushed down to the waist as before. Nothing else changes. No other person in the room. SCALE: the bed stays the wide DOUBLE bed of the first image, exactly its size and place; the man keeps exactly his size and place in it (he takes less than half of the bed's width, his head on the pillow at the headboard, his feet well before the foot posts). {NOTEXT}
- avoid: 0.06 0.40 0.30 0.30; 0.62 0.40 0.14 0.20
- papik: 0.17 0.66
- shows: он спит, одеяло сползло до пояса, на виске крупная капля пота (iteration 6: мелкую над волосами не заметил никто)

### warmth_blanket
- gen: edit warmth_slipped
- time: night
- purpose: 🌙 «тепло»: она поправляет одеяло, не касаясь его; действие видно в кадре (читатель: «не касаюсь» и «поправляю» без арта противоречат)
- prompt: {EDIT_STYLE} Change only the blanket: its upper edge floats up in the air by itself above his shoulder, a soft fold hanging in mid-air as if being drawn back up over him by something invisible. Absolutely NO hands, NO fingers, NO fingertips, NO arm are drawn anywhere: the fabric is held by nothing visible, only two tiny dimples in the cloth where it is pinched. No person besides the sleeping man. The man keeps sleeping in exactly the same pose, nothing touches him. SCALE: the bed stays the wide DOUBLE bed of the first image, exactly its size and place; the man keeps exactly his size and place in it (he takes less than half of the bed's width, his head on the pillow at the headboard, his feet well before the foot posts). {NOTEXT}
- avoid: 0.06 0.40 0.30 0.30; 0.62 0.40 0.14 0.20
- papik: 0.17 0.66
- shows: край одеяла сам висит в воздухе над плечом

## Крупные планы (story/tests/art/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### cat_sees_close
Крупный план `cat_sees` для 03_memory/01_warmth/Warmth.cpp:102: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup 02_world/03_interlude3/cat_sees 0.2473 0.5040 0.2838 0.3111
- time: night
- has: cat
- avoid: 0.010 0.148 0.846 0.643
- cat: 0.644 0.276
- prompt: the same as the first image.

## IV.5–IV.6 Дверь и дневник

### white_wall
- gen: ref, 1216x832
- refs: 03_memory/04_edge/chalk_door 03_memory/04_edge/nursery_rows
- prompt: New panel for the same anime manga. {STYLE} Seen from inside the white nursery: a plain smooth white wall without any handle, hinge or keyhole, with only a slightly crooked sun drawn on it in white chalk, soft shadowless white light, a few cots at the very edge. Nobody. Silent, final. {NOTEXT}
- avoid: 0.35 0.30 0.30 0.40

### fence_repeat
- gen: ref, 1216x832
- refs: data/img/01_meeting/01_rain/fence.webp docs/characters/kuni/kuni-maid.png white_wall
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
Reader wave w6 D («Тепло»): on 02_world/03_interlude3/door_stack a bright moonlit square lay on the floor while the window and the pages around it show rain; the rainy night of the scene has no moon.
- gen: edit 02_world/03_interlude3/door_stack
- time: night
- prompt: {EDIT_STYLE} The first image is the base: keep the corridor, the closed door with the thin strip of warm light under it, the dark rainy window, the folded pile of clothes with the black choker and golden bell on top, the pair of shoes and the framing exactly as they are. Change only the light on the floor: it is a rainy overcast night with no moon, so remove the bright pale square of moonlight and the window-frame shadow on the parquet floor completely; the floor is evenly dim and dark, only a faint cold grey sheen near the window and the warm glow from under the door. Rain streaks stay on the window glass. {NOTEXT}
- shows: одежда (форма горничной) и чокер сложены у двери, дождливая ночь без луны
- avoid: 0.33 0.72 0.42 0.20

## Крупные планы (story/tests/art/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### door_stack_rain_close
Крупный план `door_stack_rain` для 03_memory/01_warmth/Warmth.cpp:67: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup door_stack_rain 0.1500 0.6653 0.7000 0.2694
- time: night
- avoid: 0.257 0.203 0.600 0.742
- prompt: the same as the first image.
