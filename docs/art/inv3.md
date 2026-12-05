# Арт: интерлюдия III «жаль» + «Невидимка»

POV Куни, ночь после главы 4. Дом спит: свечи погашены, лунные полосы, дождь, свет экранов. Холоднее, чем дни в
доме, но не синий IRL. Формат — `docs/art/README.md`. Картинки: `data/img/inv3/`, `art/base/inv3/`. Сцены —
`story/src/story/ch4/Inv3*.cpp`, сюжет — `docs/chapters/04n-invisible.md`.

**Фансервис — целомудренная камера.** С середины эпизода Куня невидима и без одежды, поэтому её тела нет ни в одном
кадре: видно только то, что видно ему — сложенная форма, пустой чокер, вмятины на ковре, провод в воздухе, капля
воды, его рука. Единственный кадр с ней самой до рубашки — `silhouette_back`: тёмный силуэт со спины, волосы
закрывают спину, кадр обрезан выше талии. Потом — его рубашка (`shirt`, по `kuni-shirt.png`, без чокера).
Тонкий «призрачный» контур из `04n-invisible.md` движок пока не рисует; вместо него — то, что проступает само (капля).

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define NIGHT: Deep night in the sleeping house: all candles are out, cool silver moonlight through the windows in long stripes, rain on the glass, deep blue-brown shadows, still warm wood tones, not a cold blue computer light.
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with short puffed sleeves with a white frill at the shoulders, bare forearms (no cuffs, no long sleeves) with a black bow, white frilled apron, white frilled headband, black stockings
- define PAPIK: the slim young man from the reference (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, brown eyes; a plain dark grey t-shirt for sleeping, a thin plain gold chain necklace with NO pendant, a silver steel wristwatch on his LEFT wrist, a very thin delicate gold chain bracelet on his RIGHT wrist
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define INVISIBLE: Nobody is visible in the frame: no body, no skin, no limbs, no silhouette, no person at all.
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible

## А. Оракул

### oracle_base
- gen: ref, 1216x832
- refs: docs/locations/mansion/study.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png docs/props/oracle/oracle.webp
- prompt: New panel for the same anime manga. {STYLE} {NIGHT} Exactly the study from the first image: dark wooden panelling, the tall arched windows on the right with rain, and by the nearer right window, standing straight and square against the wall on the floor (the cabinet is upright, its front parallel to the wall, correct one-point perspective, nothing tilted or leaning), on a dark wooden cabinet with a single drawer, the Oracle, exactly the Oracle from the reference docs/props/oracle/oracle.webp: a brass automaton with NO glass dome (the brass gears on top are open), two round glass bulbs on curved brass arms at the front, ONE wide horizontal paper slot in the front, a lever on its right side. Both bulbs are dark. {KUNI} sits on the floor next to the cabinet hugging her knees, her shoulder against the cabinet, looking up at the open brass gears, quiet and small, moonlight on her face. The same girl and uniform as in the second and third images. {NOTEXT}
- avoid: 0.55 0.10 0.32 0.50; 0.38 0.40 0.30 0.45
- kuni: 0.52 0.52
- oracle: 0.74 0.30

### oracle
- gen: edit oracle_base
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} Keep the room, the Oracle and its cabinet, the desk, the window and the framing exactly as they are. Change only the girl's clothes to match the second image: she has short puffed black sleeves with a white frill at the shoulders, and her forearms are bare skin (no cuffs, no long sleeves, no bare shoulders). Everything else about her stays the same. {NOTEXT}
- avoid: 0.60 0.30 0.40 0.70
- kuni: 0.68 0.60
- oracle: 0.88 0.64

### oracle_close
- gen: ref, 1216x832
- refs: oracle docs/locations/mansion/study.webp docs/props/oracle/oracle.webp
- prompt: New panel for the same anime manga. {STYLE} {NIGHT} Close-up of the same Oracle automaton as in the first image, seen from the SAME side and the same facing as in the first image (its front with the slot and the two bulbs faces the camera exactly as there, the lever on the right, the window behind it on the right, the cabinet front parallel to the wall; the camera only comes closer and slightly lower, do NOT rotate the machine or the cabinet), exactly the Oracle from the reference docs/props/oracle/oracle.webp: a brass automaton with NO glass dome (the brass gears on top are open), two round glass bulbs on curved brass arms at the front, ONE wide horizontal paper slot in the front, a lever on its right side, on a dark wooden cabinet, two round glass bulbs both completely dark, not lit, nothing sticking out of the slot. Moonlight and rain reflections on the brass. Silent and still. No labels on the bulbs. {NOTEXT}
- avoid: 0.25 0.05 0.55 0.85
- oracle: 0.50 0.50

### kuni_phone_base
- gen: ref, 832x1216
- refs: docs/characters/kuni/kuni-maid.png docs/locations/mansion/study.webp
- prompt: New panel for the same anime manga. {STYLE} {NIGHT} Close-up from above her shoulder: the small hands of the catgirl maid from the first image (short puffed sleeves with white frills, completely bare forearms and wrists, no cuffs, a lock of long dark navy-blue hair falling over) hold a smartphone in front of her, its screen glowing softly. The screen is completely blank, plain flat dark grey, nothing on it, no interface. Her lap with the white frilled apron below, the dark study floor. The phone stands upright, takes the middle of the frame. {HANDS} {NOTEXT} {IPHONE}

### kuni_phone
- gen: edit kuni_phone_base
- time: night
- prompt: {EDIT_STYLE} Keep everything in the frame exactly as it is: the composition, the camera, every object, her hands, the phone and its blank glowing screen, her hair and sleeves. Change only the light: this is a dark rainy night, the moon is behind thick rain clouds. Remove the bright sharp window-shaped patches of light and the light beams on the floor and walls completely: no crisp window shadows on the parquet, no sunbeams, no shafts of light. The floor is evenly dark, in deep shadow everywhere, with NO light patches at all: the pale window-shaped rectangles on the floor in the first image are painted over with the same dark wood parquet in shadow as around them, and the diagonal beam of light from the window is gone. The phone screen stays plain flat dark grey and dim, not white. The windows are dark blue-grey with rain streaks; the room is lit only by a faint cold glow from the rainy windows and the soft light of the phone screen on her hands, deep blue-brown shadows, still warm wood tones. It must read as 3 a.m., never as day. {NOTEXT} {IPHONE}
- purpose: ночь 03:14 (w5-C: светлые оконные прямоугольники на полу читались как день)
- screen: 0.3781 0.2626 0.1899 0.2928 -19.5
- avoid: 0.28 0.14 0.44 0.64


## Б.1–Б.2 Зелье

### drawer
- gen: ref, 1216x832
- refs: oracle_close docs/locations/mansion/study.webp docs/props/oracle/oracle.webp
- prompt: New panel for the same anime manga. {STYLE} {NIGHT} Close-up of the dark wooden cabinet under the brass Oracle from the first image (no glass dome, only its brass base and case at the top edge): its single drawer is pulled half open. Inside on dark velvet lies one small bottle of dark brown glass with a cork, and a handwritten-looking paper label tied to its neck with string, the label completely blank, no writing at all. A thin shimmer of moonlight on the glass. A small hand of a catgirl maid (bare arm, no sleeve, no cuff, bare forearm and wrist) reaches in from the edge of the frame towards the bottle. {HANDS} {NOTEXT}
- avoid: 0.30 0.25 0.45 0.55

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

### empty_uniform_tremble
Б.2 «Рук нет. Пустые рукава»: the empty uniform trembles in the air (w8 leftovers, inv3 ~p32): her shock without a face.
- gen: edit empty_uniform
- time: night
- prompt: {EDIT_STYLE} Keep the mirror, its gilded frame, the corridor and the floating empty maid uniform (the dress, the apron, the headband, the stockings, the shoes, the choker with the bell) exactly as they are, still with nobody inside. Add only classic hand-inked manga trembling lines: short double wavy strokes along both sides of the empty dress, the empty puffed sleeves and the headband, as if the invisible girl inside is shaking, plus three tiny motion ticks beside the swinging bell. No arms, no hands, no face, no body appear. {INVISIBLE} {NOTEXT}
- shows: пустая форма дрожит в воздухе в зеркале коридора
- avoid: 0.20 0.05 0.60 0.90
### mirror_empty
- gen: edit empty_uniform
- time: night
- prompt: {EDIT_STYLE} Keep the mirror, its gilded frame, the corridor around it and the corridor reflected in it exactly as they are. Change only this: remove the floating maid uniform completely: no dress, no apron, no headband, no stockings, no shoes, no choker, no bell. The mirror reflects only the empty dark corridor: NOBODY and NOTHING else, no figure, no ghost, no floating objects. Completely empty and quiet. {NOTEXT}
- shows: пустое зеркало, в нём никого и ничего
- avoid: 0.20 0.05 0.60 0.90
### floor_stack
- gen: edit study_door
- time: night
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} Keep the corridor, the closed study door, the thin strip of warm light under it, the dark rainy window, the night darkness on the parquet and the framing exactly as they are. Change only this: remove the girl completely; on the parquet right at the foot of the study door lies a very neat pile of folded clothes, folded precisely like a maid would: on top the white frilled apron folded in a square, under it the folded black maid dress with short puffed sleeves, the black stockings rolled neatly, the white frilled headband laid on top; a pair of black mary jane shoes stands side by side next to the pile. No choker on the pile. {INVISIBLE} {NOTEXT}
- purpose: сложенная форма у той самой двери кабинета, к которой она прижималась ухом (чокер ляжет сверху в door_stack)
- shows: форма сложена на полу у двери кабинета, туфли рядом; чокера ещё нет
- avoid: 0.33 0.72 0.42 0.20

### choker
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-face.png oracle_close docs/props/oracle/oracle.webp
- prompt: New panel for the same anime manga. {STYLE} {NIGHT} Extreme close-up: the black velvet choker with the small golden bell from the first image lies coiled on the dark wooden top of the cabinet, next to the brass foot of the Oracle machine from the second image. The bell is still. Moonlight glints on the gold. {INVISIBLE} Quiet, lonely. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40

### choker_air_study
- gen: ref, 1216x832
- time: night
- refs: docs/characters/kuni/kuni-face.png docs/locations/mansion/study.webp
- prompt: New panel for the same anime manga. {STYLE} {NIGHT} Close-up in the dark study: the black velvet choker with the small golden bell from the first image floats alone in mid-air at the height of a girl's neck, its clasp open, the band bent as if held at both ends by fingers that are not there. The golden bell swings slightly, a tiny motion blur. Behind it, out of focus, the arched window with rain. {INVISIBLE} {NOTEXT}
- avoid: 0.30 0.25 0.40 0.45


### choker_air
- gen: edit choker_air_study
- time: night
- refs: docs/locations/mansion/corridor.webp
- prompt: {EDIT_STYLE} Keep the floating black velvet choker with the golden bell, its open clasp, its bend and the motion blur of the bell exactly as they are. Change only the background behind it: out of focus, the dark second-floor corridor from the second image at night (olive-brown damask wallpaper, white wainscot panels, a gilded picture frame, the tall end window with rain and moonlight). No arched window, no bookcases, no armchair, no study. {INVISIBLE} {NOTEXT}
- avoid: 0.30 0.25 0.40 0.45
## Б.3–Б.4 Заметки

### carpet_steps
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/corridor.webp
- prompt: New panel for the same anime manga. {STYLE} {NIGHT} The second-floor corridor from the reference, low camera close to the floor looking along the long burgundy runner with the gold border: a line of small bare footprints is pressed into the soft carpet pile, one after another, the newest one just forming, as if someone invisible is walking away from the camera. {INVISIBLE} Moonlight from the end window, dim sconces out. {NOTEXT}
- avoid: 0.30 0.40 0.40 0.45

### bedroom_dark
- gen: edit ch5/door_light
- time: night
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base (the canon of his bed): keep the bedroom, the four-poster DOUBLE bed, the man in it, the camera and the framing exactly as they are. Change only this: the white door at the left edge is closed, the wedge of corridor light is gone, the whole room is dark blue night. The man (face of the second image) now sleeps on his side facing the viewer, eyes closed, the burgundy blanket up to his shoulder, face visible and peaceful. On the writing desk under the right window a smartphone lies on charge, a white cable running from it to the wall, a tiny glow. The right window is slightly open, rain coming in, the curtain stirring. On the armchair lies a folded black men's shirt. The candle by the bed is out. SCALE: the bed stays the wide DOUBLE bed of the first image, exactly its size and place; the man keeps exactly his size and place in it (he takes less than half of the bed's width, his head on the pillow at the headboard, his feet well before the foot posts). {NOTEXT} {IPHONE}
- avoid: 0.06 0.40 0.30 0.30; 0.62 0.40 0.14 0.20
- papik: 0.17 0.66


### bedroom_dark_cat
- gen: edit bedroom_dark
- time: night
- refs: cat_sees docs/characters/cat/cat.png
- prompt: {EDIT_STYLE} Keep the bedroom, the sleeping man, the bed, the windows, the armchair with the shirt, the desk with the phone and the framing exactly as they are. Add only this: the Bengal cat from the second image (golden fur with dark leopard rosettes) lies curled up on the burgundy blanket at the foot of the four-poster bed, exactly where it lies in the second image. SCALE: a normal house cat, small next to the big bed. SCALE: the bed stays the wide DOUBLE bed of the first image, exactly its size and place; the man keeps exactly his size and place in it (he takes less than half of the bed's width, his head on the pillow at the headboard, his feet well before the foot posts). {NOTEXT} {IPHONE}
- has: cat
- shows: кот на кровати, в ногах
- avoid: 0.08 0.60 0.20 0.20; 0.36 0.65 0.13 0.10; 0.60 0.58 0.14 0.18; 0.15 0.65 0.04 0.05; 0.43 0.67 0.04 0.06
- papik: 0.17 0.67
- cat: 0.46 0.70

### warmth_haze
- gen: edit bedroom_dark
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
- gen: edit bedroom_dark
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

### phone_air_base
- gen: ref, 832x1216
- refs: docs/locations/mansion/bedroom.webp
- prompt: New panel for the same anime manga. {STYLE} {NIGHT} In the dark bedroom from the reference, by the writing desk under the window: a smartphone floats upright in mid-air at chest height, held by nothing, its screen glowing softly towards the viewer; the screen is completely blank, plain flat dark grey, no interface. Its white charging cable has been pulled out and hangs in the air below it, curling down to the floor. {INVISIBLE} Rain on the window behind, a curtain stirring. {NOTEXT} {IPHONE}

### phone_air
- gen: edit phone_air_base
- frozen: two hand-run openrouter passes over the old tilted phone_air (w6-C), the prompt below is both passes in one; do not regenerate
- time: night
- prompt: {EDIT_STYLE} Keep the bed, the desk, the chair, the windows with rain and the curtains. The floating smartphone now hangs perfectly upright and straight, not tilted, facing the viewer squarely, a little larger, in mid-air in front of the dark wall between the bed and the window, held by nothing; its screen is a plain flat blank glowing pale grey-blue rectangle, fully visible. The curtain hangs straight down by the window and does NOT touch or wrap the phone. The white charging cable hangs loosely from the phone to the floor. The floor in the lower third is evenly dark: the pale window-shaped patches of light on the rug and the parquet and the diagonal beam are painted over with the same rug and parquet in deep even shadow. {INVISIBLE} {NOTEXT} {IPHONE}
- purpose: ночь 03:31 (w5-C: светлые оконные квадраты на полу читались как утро); w6-C: телефон был наклонён и прилип к шторе, прямоугольник экрана с текстом вылезал за телефон (стр. 37–39) — теперь телефон прямой, экран совпадает с `screen`
- screen: 0.42 0.285 0.168 0.23
- avoid: 0.40 0.25 0.21 0.29


## Б.5 Сантиметр

### he_wakes
Автор 2026-11-14: кровать двуспальная, Папик в масштабе. Кадр от канона его кровати (`bedroom_dark` ← `ch5/door_light`,
`docs/locations/mansion/bedroom_bed.webp`), та же камера: прежний крупный план делал кровать односпальной.
- gen: edit bedroom_dark
- refs: docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} The first image is the base: keep the bedroom, the one four-poster DOUBLE bed, the camera and the framing exactly as they are. Change only the man: he has just woken up and sits half up in the bed at the headboard, the blanket slid down to his waist, hair messy, squinting sleepily into the dark, his left arm (silver watch on that wrist) reaching out towards the writing desk with the glowing phone on the right. Moonlight from the window on his face. The same face and grey t-shirt. SCALE: he keeps the size he has lying in the first image: sitting up he takes a small part of the big bed, his head well below the canopy. Exactly one bed, one man. {HANDS} {NOTEXT} {IPHONE}
- time: night
- avoid: 0.22 0.42 0.12 0.16; 0.27 0.50 0.04 0.06
- papik: 0.29 0.53

### cable_air_floor
Base of `cable_air`: the old gen: ref, where gemini laid the cable on the floor to the socket (reader wave w2-C, п. 6).
- gen: ref, 832x1216
- time: night
- refs: docs/locations/mansion/bedroom.webp
- prompt: New panel for the same anime manga. {STYLE} {NIGHT} The dark bedroom from the reference, the writing desk under the window. A white phone charging cable runs from the wall socket low on the wall to the right of the desk, and its far end, a small white plug, floats in the middle of the air at hip height about a metre from the desk and the wall: the cable lifted in a taut arc off the floor, held by NOTHING and touching nothing, clear empty air all around the plug, one glint of moonlight on it. A smartphone lies face down on the desk (nothing on the floor). {INVISIBLE} In the dark foreground, out of focus, bottom-left, a man seen from behind in a plain dark grey t-shirt with short dark chestnut-brown hair, walking towards the desk. Rain, moonlight. {NOTEXT} {IPHONE}
- frozen: the old picture, kept as the base of the edit

### cable_air_nophone
Base of `cable_air`: the raised cable, but gemini dropped the phone from the desk («телефон на стол, экраном вниз», reader wave w3-C, п. 9).
- gen: edit cable_air_floor
- time: night
- prompt: {EDIT_STYLE} Keep the bedroom, the window, the desk with the phone face down, the man in the foreground and the framing exactly as they are. Change only the white charging cable: raise its free end much HIGHER. From the wall socket the cable climbs steeply up into the air and its plug end hangs at the height of the desk top (the man's waist height), about half a metre in front of the desk, clearly high above the floor with a lot of empty floor visible under it, the plug pointing down and slightly swinging, as if held up by an invisible hand. Nothing holds it: no hand, no body. The cable touches nothing between the socket and the plug. {NOTEXT} {IPHONE}
- frozen: the old picture, kept as the base of the edit

### cable_air_plugswap
Base of `cable_air`: the cable with the phone on the desk, but its ends swapped: the charger plug floats in the air and the USB-C end is in the wall socket (author, 2026-11-18).
- gen: edit cable_air_nophone
- time: night
- prompt: {EDIT_STYLE} Keep the bedroom, the window, the desk, the white cable hanging in the air, the man in the foreground and the framing exactly as they are. Add only this: on the top of the writing desk under the window, near its front edge, lies one black smartphone FACE DOWN, clearly visible as a phone: a flat dark rectangle with a slight moonlight glint along its edge and the camera bump on its back facing up. Exactly ONE phone, on the desk, nothing on the floor. {NOTEXT} {IPHONE}
- frozen: the old picture, kept as the base of the edit

### cable_air
- gen: edit cable_air_plugswap
- time: night
- prompt: {EDIT_STYLE} Keep the bedroom, the window, the desk with the phone face down, the man in the foreground, the path of the white cable and the framing exactly as they are. Swap only the two ends of the cable: at the wall socket low on the wall on the right, the cable now ends in a small white phone charger brick plugged into the socket (its body flat against the wall). The free end hanging in the air in front of the desk is now just a small slim USB-C phone plug: a tiny short white housing with a thin metal tip pointing down, much smaller than a charger, no prongs, glowing faintly in the moonlight. Nothing holds it. Exactly ONE cable. {NOTEXT} {IPHONE}
- avoid: 0.36 0.50 0.64 0.26
- papik: 0.20 0.78
- shows: провод в воздухе, ничем не удерживаемый; телефон экраном вниз на столе (не на полу)

### cable_hand
- gen: ref, 1216x832
- time: night
- refs: docs/characters/owner/papik-dream-full.png docs/locations/mansion/bedroom.webp
- prompt: New panel for the same anime manga. {STYLE} {NIGHT} Extreme close-up in the dark: a man's LEFT hand with a silver steel wristwatch on the wrist (dark grey t-shirt sleeve) follows a white charging cable with his fingers, sliding along it upwards. The cable rises from the bottom of the frame and ends in empty air at the top, its end held by nothing. His knuckles are a finger-width from the empty space where the cable ends. {INVISIBLE} Moonlight on his hand. {HANDS} {NOTEXT}
- avoid: 0.30 0.10 0.45 0.80


### cable_caught_usba
Base of `cable_caught`: the old fist edit, its plug was the charger's USB-A end, and he «втыкает телефон» with it (reader wave w2-C, п. 9).
- gen: edit cable_hand
- time: night
- prompt: {EDIT_STYLE} Keep the man's left hand, the silver wristwatch, the grey t-shirt sleeve, the moonlight and the framing exactly as they are. Change only this: the cable has fallen into his hand: his fingers are closed around the white charging cable in a loose fist, the cable is caught in his fist and its upper end with the plug flops down over his knuckles. The cable no longer rises into the air: nothing holds it above his hand. {HANDS} {NOTEXT}
- frozen: the old picture, kept as the base of the edit

### cable_caught_double
Base of `cable_caught`: the USB-C fist edit, but the cable split in two: a loop in the fist plus a second strand over the nightstand (author, 2026-11-18).
- gen: edit cable_caught_usba
- phone: none
- time: night
- prompt: {EDIT_STYLE} Keep his hand, the loose fist around the white cable, the silver wristwatch, the sleeve and the framing exactly as they are. Change only the plug on the cable end that flops over his knuckles: it is a small slim USB-C phone plug (a tiny flat oval metal tip on a short white housing), NOT a large rectangular USB-A plug. The other end of the cable runs down out of the frame towards the wall. {HANDS} {NOTEXT}
- frozen: the old picture, kept as the base of the edit

### cable_caught
- gen: edit cable_caught_double
- phone: none
- time: night
- prompt: {EDIT_STYLE} Keep his hand, the silver wristwatch, the sleeve, the USB-C plug end flopping over his knuckles, the nightstand and the background exactly as they are. Fix only the cable: it is ONE single white cable, not two. It passes once through his loose fist: from the USB-C plug over his knuckles, through the fist, and then a single strand runs down out of his fist, across the nightstand and out of the frame towards the wall. Remove the extra loop and any second parallel strand: exactly one cable in the whole picture, one strand entering the fist and one leaving it. {HANDS} {NOTEXT}
- shows: провод упал ему в кулак; на конце — маленький штекер для телефона (USB-C), не USB-A
- avoid: 0.30 0.10 0.45 0.80
### cat_sees
- gen: ref, 1216x832
- time: night
- refs: docs/characters/cat/cat.png docs/locations/mansion/bedroom.webp
- prompt: New panel for the same anime manga. {STYLE} {NIGHT} The Bengal cat from the first image (golden fur with dark leopard rosettes, green eyes) lies on the burgundy blanket at the foot of the four-poster bed in the dark bedroom from the second image. SCALE: a normal house cat, its body length about one quarter of the bed's width, the big bed clearly dwarfs it. It has raised its head and stares straight at the viewer, at empty space, ears forward, eyes glowing green in the dark, pupils wide. It clearly sees something that is not there. {NOTEXT}
- avoid: 0.25 0.55 0.24 0.20
- cat: 0.43 0.59
- has: cat
- shows: кот размером с обычного кота, мелкий на фоне кровати

### drop
- gen: ref, 1216x832
- time: night
- refs: he_wakes
- prompt: New panel for the same anime manga. {STYLE} {NIGHT} Extreme close-up in the dark bedroom by the open window: a single raindrop has landed in the empty air and spreads into a thin glassy line of water, a short curved trickle that traces nothing but a soft curve like the top of a small shoulder, catching the moonlight. Nothing else is there: no skin, no body, only the thin line of water hanging in the air. In the background, out of focus, the face of the young man from the reference squinting at it. {NOTEXT}
- avoid: 0.25 0.20 0.45 0.50
- papik: 0.80 0.40

### two_hands
- gen: ref, 1216x832
- time: night
- refs: cable_hand
- prompt: New panel for the same anime manga. {STYLE} {NIGHT} The same extreme close-up as in the first image: the man's left hand with the silver wristwatch holding the white cable has frozen. On his knuckle rests one invisible fingertip: we see only a tiny dent in his skin and a faint glassy shimmer of moonlight in the shape of a single slender fingertip, nearly transparent, like a drop of water. Nothing else of the other person is visible. Long, tender, still. {HANDS} {NOTEXT}
- avoid: 0.25 0.15 0.50 0.70

## Б.6 Пока сама не захочешь

### silhouette_back_noshirt
Base of `silhouette_back`: the armchair was empty, the shirt she takes «с кресла» was nowhere (readers asked which armchair, w3-C p25/p42).
- gen: ref, 832x1216
- time: night
- refs: docs/locations/mansion/bedroom.webp docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} {NIGHT} In the dark bedroom from the first image, seen from behind and against the moonlit window: the catgirl from the second image slowly appears, only as a dark backlit silhouette from behind, head, cat ears and shoulders, her very long dark navy-blue hair falling straight down and completely covering her back, the frame cropped at mid-back. A thin rim of moonlight along her hair and ears, no other detail. Beyond her the four-poster bed with the sleeping man. Quiet, vulnerable, tasteful, fully covered by hair and shadow. {NOTEXT}
- avoid: 0.25 0.10 0.50 0.60
- frozen: the old picture, kept as the base of the edit

### silhouette_back
- gen: edit silhouette_back_noshirt
- time: night
- prompt: {EDIT_STYLE} Keep the catgirl's backlit silhouette, her long hair, her cat ears, the window, the curtains, the bed with the sleeping man, the armchair and the framing exactly as they are. Add only this: a man's black button-up shirt, carelessly tossed onto the armchair by the window, to the LEFT of her silhouette. It is limp empty fabric obeying gravity: crumpled on the seat cushion, partly slung over the armrest, one empty sleeve hanging down over the front edge of the seat towards the floor. It lies low and flat, NOT standing up, NO shoulders or collar raised in the air, nothing propping it up, no body shape. A soft rim of silver moonlight on its folds so it is clearly visible against the leather. Exactly one shirt. {NOTEXT}
- shows: его чёрная рубашка на кресле у окна, слева от её силуэта (её она потом надевает); лежит смятой, не «торчком» (QA w3/w4 №2: прежняя стояла, как надетая на невидимку; «over the armchair» и «draped over the backrest» gemini рисует торсом, «crumpled on the seat … NOT standing up» — нет)
- avoid: 0.25 0.10 0.50 0.60; 0.10 0.56 0.24 0.14
- kuni: 0.50 0.22

### shirt_base
- gen: ref, 832x1216
- refs: docs/characters/kuni/kuni-shirt.png docs/characters/kuni/kuni-face.png docs/locations/mansion/bedroom.webp
- prompt: New panel for the same anime manga. {STYLE} {NIGHT} Exactly the catgirl from the first image, full body, standing by the dark leather armchair between the windows of the bedroom from the third image, wearing only his oversized men's black button-up shirt, far too big, buttoned up, the sleeves hanging past her hands, the hem at mid-thigh, bare legs, barefoot, her long dark navy-blue hair loose, her tail curled around her leg. Her neck is bare: NO choker and NO bell this time. She clutches the too-long sleeves to her chest and looks back over her shoulder towards the bed with a small, uncertain smile. Moonlight on her. Modest. {NOTEXT}
- avoid: 0.28 0.06 0.44 0.30
- kuni: 0.50 0.18

### shirt
- gen: edit shirt_base
- time: night
- refs: docs/characters/kuni/kuni-shirt.png
- prompt: {EDIT_STYLE} Keep the room, the armchair, the lighting, her face, pose, hair, tail and the framing exactly as they are. Change only the length of her shirt to match the second image (the character reference): the hem of the oversized black men's shirt ends high on her thighs, roughly at the upper third of the thigh, with much more of her bare thighs and knees visible; the sleeves end at the wrists, with the cuffs at her wrist bones and her hands visible, not hanging past her fingers. {NOTEXT}
- avoid: 0.28 0.06 0.44 0.30
- kuni: 0.50 0.18


## Нужно нарисовать (v3, 2026-11-09)

Сцена переписана под v3 (`04n-invisible.md`): зелье её собственное, из кармана фартука, Оракула в кабинете нет (он заперт).
Старые `oracle`, `oracle_close`, `drawer` остались в репо, но код их больше не показывает. Новых картинок пока нет
(баланс OpenRouter кончился): в коде они объявлены в `images/Inv3.h`, а на их местах стоят заглушки (панель-«тон» без
картинки или ближайший готовый кадр). Рисовать так же, через `gen: ref` с референсами персонажей и мест.

### vial_base
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-maid.png docs/locations/mansion/study.webp
- prompt: New panel for the same anime manga. Exactly ONE girl in the frame (one head, one pair of cat ears, two arms), seen from behind and above, her head at the right edge of the frame, nobody else. {STYLE} {NIGHT} Close view from above her shoulder: in the small bare palm of the catgirl maid from the first image lies a small bottle of dark brown glass with a cork and a paper label tied to its neck with string (the label completely blank, no writing); her other hand has just pulled it out of the pocket of her white frilled apron. Her short puffed sleeves end at the upper arm with a small white frill; below that her forearms, wrists and hands are completely bare skin: NO white cuff, NO frill, NO band, NO lace at the wrists. Both hands are visible: one palm holds the bottle, the other hand pulls at the apron pocket. {HANDS} {NOTEXT}

### vial_study
- gen: edit vial_base
- time: night
- prompt: {EDIT_STYLE} Keep everything in the frame exactly as it is: the composition, the camera, every object, her hands, the bottle and its blank label, her hair and sleeve, the desk and the bookcases. Change only the light: this is a dark rainy night, the moon is behind thick rain clouds. Remove the bright sharp window-shaped patches of light and the light beams on the floor and walls completely: no crisp window shadows on the parquet, no sunbeams, no shafts of light. The windows are dark blue-grey with rain streaks; the room is lit only by a faint cold glow from the rainy windows and a faint glint on the glass of the bottle, deep blue-brown shadows, still warm wood tones. It must read as 3 a.m., never as day. {NOTEXT}
- purpose: ночь (w5-C: луч и солнечный прямоугольник на полу читались как день)
- avoid: 0.30 0.30 0.40 0.40

### vial_corked
Пузырёк ещё закрыт; база для `vial`.
- gen: edit vial_study
- time: night
- refs: docs/locations/mansion/corridor.webp
- prompt: {EDIT_STYLE} Keep her hands, the small dark brown glass bottle in her palm with its cork and its blank paper label on a string, the other hand with the cork, her hair, her ear and her sleeve exactly as they are, the same camera from above her shoulder. Change only the place behind her hands: this is NOT a study any more, it is the dark second-floor corridor from the second image at night, right by the closed heavy wooden study door: olive-brown damask wallpaper, white wainscot panels, the long burgundy runner on the herringbone parquet, an unlit candle sconce, the tall end window with rain far away. A thin strip of warm golden light under the closed door at the edge of the frame. No desk, no bookcases, no shelves of books, no arched windows, no armchair. Deep night, all candles out. {NOTEXT}
- purpose: она у запертой двери кабинета, не внутри (w8-C, оба читателя: стол и шкафы с книгами читались как кабинет, в который «нельзя»)

### vial
Пузырёк открыт, она сейчас выпьет («глоть», 02_world/03_interlude3/Inv3Potion.cpp). На `vial_corked` горлышко было заткнуто пробкой, а белое
в другой руке читалось второй пробкой (reader review w10 c, стр. 6).
- gen: edit vial_corked
- prompt: {EDIT_STYLE} The bottle is now OPEN: remove the cork from the neck of the small dark brown glass bottle, so its round glass mouth is open and empty at the top. The pulled-out cork is a small light-brown cork stopper held between the thumb and index finger of her other (upper right) hand; nothing white is in that hand any more. Keep the bottle in exactly the same place, size and angle in her palm, with its blank paper label on a string; keep both hands, every finger, her hair, her ear, her sleeve, the corridor and the strip of light under the door exactly as they are. {NOTEXT}
- purpose: она у запертой двери кабинета, не внутри (w8-C); пузырёк открыт перед «глоть» (w10 c)
- shows: пузырёк открыт, пробка в другой руке; рукав формы с оборкой (фартука в кадре нет)
- time: night
- avoid: 0.30 0.30 0.40 0.40

### vial_empty
«глоть» и «вкус дождя» под пузырьком, ещё полным в ладони: читатель не понял, выпила ли она (reader review w13 c, стр. 32).
Нижняя панель той же страницы, после мысли про «пользовательское соглашение».
- gen: edit vial
- prompt: {EDIT_STYLE} She has just drunk it: the small dark brown glass bottle in her open palm is now EMPTY and lies tipped on its side, its open round mouth toward the viewer, one single clear drop hanging at the rim of the mouth; the blank paper label on its string lies loose across her fingers. The cork is still between the thumb and index finger of her other (upper right) hand. Keep both hands, every finger, her hair, her ear, her sleeve with the white frill, the corridor and the strip of light under the door exactly as they are. {NOTEXT}
- purpose: пузырёк уже выпит под «глоть» (w13 c)
- shows: пустой пузырёк на боку в ладони, капля на горлышке; пробка в другой руке
- time: night
- avoid: 0.30 0.30 0.40 0.40

### study_door_base
- gen: ref, 832x1216
- refs: docs/locations/mansion/corridor.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} {NIGHT} The second-floor corridor from the first image at night, the heavy closed dark wooden door of the study (the study door on the end wall), a thin strip of warm light under it on the parquet. The catgirl maid from the second image stands in profile, small in the frame, her cat ear and cheek pressed to the door, listening, one hand flat on the wood. {KUNI} {NOTEXT}

### study_door
- gen: edit study_door_base
- time: night
- prompt: {EDIT_STYLE} Keep everything in the frame exactly as it is: the composition, the camera, every object, the girl, her pose, the closed study door and the corridor. Change only the light: this is a dark rainy night, the moon is behind thick rain clouds. Remove the bright sharp window-shaped patches of light and the light beams on the floor and walls completely: no crisp window shadows on the parquet, no sunbeams, no shafts of light. The floor is evenly dark, in deep shadow everywhere, with NO light patches at all: the pale window-shaped rectangles on the floor in the first image are painted over with the same dark herringbone parquet in shadow as around them, and the diagonal beam of light from the window is gone. The windows are dark blue-grey with rain streaks; the room is lit only by a faint cold glow from the rainy windows, and the thin strip of warm golden light under the closed study door is clearly visible on the dark parquet: the brightest thing in the frame, deep blue-brown shadows, still warm wood tones. It must read as 3 a.m., never as day. {NOTEXT}
- purpose: ночь, свет под дверью кабинета виден (w5-C: «Под дверью свет» не было видно, пол днём)
- avoid: 0.25 0.15 0.50 0.65
- kuni: 0.45 0.40

### door_stack
- gen: edit floor_stack
- time: night
- prompt: {EDIT_STYLE} Keep the corridor, the closed study door, the thin strip of warm light under it, the dark rainy window, the folded pile of clothes at the foot of the door, the pair of shoes next to it and the framing exactly as they are. Change only this: on top of the folded pile now lies the black velvet choker with the small golden bell, laid neatly in a small circle, perfectly still. {INVISIBLE} {NOTEXT}
- purpose: та же стопка у той же двери, что в floor_stack, теперь с чокером (w5-C: на стр. 33 стопка у двери с туфлями, на стр. 34 посреди дорожки без туфель)
- shows: одежда (форма горничной) и чокер сложены у двери кабинета
- avoid: 0.33 0.72 0.42 0.20
### burn
- gen: ref, 1216x832
- refs: cable_hand
- prompt: {EDIT_STYLE} The first image is the base: the same extreme close-up in the dark, the man's left hand with the silver watch. Now his open palm lies flat on nothing, in empty air, the fingers slightly curved as if resting on an invisible small shape (a shoulder or a chest) that is not there; the white cable runs up and ends against that emptiness. His fingers have just flinched: tense, a faint warm reddish glow on the skin of the palm as if it touched something hot. {INVISIBLE} {NOTEXT}
- avoid: 0.30 0.10 0.45 0.80

### palm
- gen: ref, 1216x832
- refs: cable_hand
- prompt: {EDIT_STYLE} The first image is the base. Now the man's left hand (silver watch on the wrist) is held up in front of his face in the dark bedroom, palm towards the viewer, the palm visibly red, the fingers spread, moonlight on it; behind it, blurred, his squinting sleepy face. No other person in the frame. {NOTEXT}
- avoid: 0.25 0.15 0.50 0.60
- papik: 0.50 0.65

### door_stack_morning
ch5 Morning: the same pile at the same study door, found in the morning (author 2026-11-15: «форма была сложенной у двери кабинета»).
- gen: edit door_stack
- time: morning
- prompt: {EDIT_STYLE} The same corridor, the same study door, the same folded pile of clothes with the black velvet choker and the small golden bell on top, the same pair of shoes next to it, the same framing. Change only the light: it is now a grey rainy morning; soft cold grey daylight from the window fills the corridor; there is NO strip of warm light under the study door any more, the lamps are off. {NOTEXT}
- shows: утро, сложенная форма и чокер у двери кабинета
- avoid: 0.33 0.72 0.42 0.20

### door_stack_morning_taken
ch5 Morning, later: he has taken the choker, the folded uniform stays at the door.
- gen: edit door_stack_morning
- time: morning
- prompt: {EDIT_STYLE} Keep everything exactly as it is: the corridor, the study door, the grey morning light, the folded pile of clothes, the shoes, the framing. Change only this: the black velvet choker with the golden bell is gone from the top of the pile; the folded white apron lies on top, nothing on it. {NOTEXT}
- shows: утро, сложенная форма у двери кабинета, чокера уже нет (он его забрал)
- avoid: 0.33 0.72 0.42 0.20

## Крупные планы (story/tests/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### bedroom_dark_cat_close
Крупный план `bedroom_dark_cat` для 02_world/03_interlude3/Interlude3.cpp:21: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup bedroom_dark_cat 0.0000 0.4524 0.4077 0.3352
- time: night
- has: cat
- avoid: 0.196 0.440 0.491 0.560; 0.932 0.381 0.068 0.298
- papik: 0.417 0.619
- cat: 0.981 0.470
- prompt: the same as the first image.

### cable_hand_close
Крупный план `cable_hand` для 02_world/03_interlude3/Inv3Centimetre.cpp:46: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup cable_hand 0.4964 0.2758 0.5036 0.4907
- time: night
- avoid: 0.000 0.000 0.504 1.000
- prompt: the same as the first image.

### cat_sees_close
Крупный план `cat_sees` для 03_memory/01_warmth/Warmth.cpp:102: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup cat_sees 0.2473 0.5040 0.2838 0.3111
- time: night
- has: cat
- avoid: 0.010 0.148 0.846 0.643
- cat: 0.644 0.276
- prompt: the same as the first image.

### phone_air_close
Крупный план `phone_air` для 02_world/03_interlude3/Interlude3.cpp:23, 04_crisis/01_crisis/Peek.cpp:22: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup phone_air 0.2539 0.2216 0.5072 0.3471
- time: night
- avoid: 0.288 0.082 0.414 0.836
- screen: 0.3257 0.1579 0.3355 0.7105
- prompt: the same as the first image.


### kuni_phone_glass
Крупный план телефона `kuni_phone` для 02_world/03_interlude3/Inv3Alarm.cpp «отвечает только nowarm»: общий план стоял на трёх страницах
подряд (story/tests/RepeatedFrameTest.cpp).
- gen: closeup kuni_phone 0.2398 0.2000 0.4604 0.4200
- time: night
- avoid: 0.22 0.12 0.62 0.72
- screen: 0.3004 0.1490 0.4125 0.6971 -19.5
- prompt: the same as the first image: her two small hands holding the phone, its blank glowing dark grey screen (nothing on it), the dark rainy study behind. Her wrists and forearms are completely bare skin down to the bottom edge of the image: NO sleeves, NO cuffs, no fabric at all on her arms (her short sleeves end high at the shoulders, out of the frame). The phone keeps exactly the shape and tilt of the first image. {IPHONE}
