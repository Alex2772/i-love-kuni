# Арт: 04_crisis/01_crisis

Картинки: `data/img/04_crisis/01_crisis/`, сцены: `story/src/story/04_crisis/01_crisis/`, список id: `story/src/story/04_crisis/01_crisis/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch6.md`, `inv3.md`, `inv5.md`.

Из `ch6.md`:

Особняк (её восприятие). День — тёплый, ровный, слишком чистый (идеально; ничто не подсвечивается). Вечер — камин. Ночь —
холодный кабинет и коридор, белая дверь. **v4: Второй нет.** «Удобная Куня» — это сама Куня после перезапуска
(`05n-edge.md`): те же лицо, клык, уши, волосы, но без колокольчика (он лежит на кухонном столе у чайника), глаза пустые,
всё слишком ровно. Ниже `{SECOND}` и `docs/characters/second/` остаются как *дизайн этого вида Куни* (имена
картинок `second_study`, `fireplace_second` тоже старые, файлы не переименовывали). Ассистент — `docs/characters/assistant/`.
Формат — `docs/art/README.md`.
Картинки: `data/img/04_crisis/01_crisis/`. Сцены — `story/src/story/04_crisis/01_crisis/`, сюжет — `docs/chapters/06-assistant.md`.
Фансервис не нужен. Текста на картинках нет.

Из `inv3.md`:

POV Куни, ночь после главы 4. Дом спит: свечи погашены, лунные полосы, дождь, свет экранов. Холоднее, чем дни в
доме, но не синий IRL. Формат — `docs/art/README.md`. Картинки: `data/img/04_crisis/01_crisis/`, `art/base/04_crisis/01_crisis/`. Сцены —
`story/src/story/04_crisis/01_crisis/`, сюжет — `docs/chapters/04n-invisible.md`.

**Фансервис — целомудренная камера.** С середины эпизода Куня невидима и без одежды, поэтому её тела нет ни в одном
кадре: видно только то, что видно ему — сложенная форма, пустой чокер, вмятины на ковре, провод в воздухе, капля
воды, его рука. Единственный кадр с ней самой до рубашки — `silhouette_back`: тёмный силуэт со спины, волосы
закрывают спину, кадр обрезан выше талии. Потом — его рубашка (`shirt`, по `kuni-shirt.png`, без чокера).
Тонкий «призрачный» контур из `04n-invisible.md` движок пока не рисует; вместо него — то, что проступает само (капля).

Из `inv5.md`:

POV Куни, ночь после главы 6. Ванная из интерлюдии II: запотевшее зеркало, тёплый тусклый свет, тишина. Без войны:
Ассистент просто сидит. Утро — тёплое. Ассистент — `docs/characters/assistant/`, Куня — `docs/characters/kuni/`.
Формат — `docs/art/README.md`. Картинки: `data/img/04_crisis/01_crisis/`. Сцены — `story/src/story/04_crisis/01_crisis/`, сюжет —
`docs/chapters/06n-myself.md`. Фансервис не нужен. Текста на картинках нет.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK: the slim young man from the reference (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, brown eyes, tired calm face; black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, a thin plain gold chain necklace with NO pendant, a silver steel wristwatch on his LEFT wrist, a very thin delicate gold chain bracelet on his RIGHT wrist, black trousers
- define SECOND: the Second from the reference: exactly Kuni's face, small fang, blue cat ears, thin whiskers, long dark navy-blue hair with sky-blue ends and the long blue tail, in the black maid dress with the white frilled apron and headband, but a plain black choker with NO bell at all, dull flat pale-blue eyes without any highlights, a perfectly symmetrical polite service smile, everything perfectly tidy and symmetrical, ears straight up, tail hanging straight down, hands folded on the apron like a doll
- define KUNI: a petite anime catgirl, long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin cat whiskers on her cheeks, a small fang, bright blue eyes, black choker with a small golden bell, long blue cat tail
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IRINA: Irina, a 31-year-old woman, exactly the woman of the Irina reference images (docs/characters/irina): dark chestnut-brown hair with the LEFT temple cleanly shaved (a very short buzzed undercut on her left side, the scalp visible, a crisp edge), the rest of the hair swept over to her right side and braided into one long loose braid hanging over her right shoulder down to her chest, no grey hair, no glasses, a small stud earring, brown eyes, straight nose and brows, light shadows under the eyes, a calm wry half-smile
- define IRINA_WORK: burnt-orange work coveralls with the sleeves rolled up over a light t-shirt, small paint specks, worn grey sneakers, no respirator anywhere on her
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible

## 6.3 Спокойный вечер

### fireplace_second
- gen: ref, 1216x832
- refs: docs/locations/mansion/living.webp docs/characters/second/second-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Evening in the living room from the first image, the fire burning in the fireplace. {PAPIK} (the man from the third image) sits on the sofa in front of the fire; at his feet on the carpet sits the Second from the second image, her head on his knee, her eyes open and calm, her ears upright and still. {SECOND}. He strokes her hair, very smooth and even. {HANDS} {NOTEXT}
- avoid: 0.30 0.40 0.50 0.50
- papik: 0.55 0.35
- kuni: 0.45 0.60

### cat_leaves
- gen: ref, 1216x832
- refs: docs/locations/mansion/living.webp docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. {STYLE} Exactly the living room from the first image, the fireplace and its mantelpiece. The golden bengal cat from the second image (spotted golden coat, green eyes) sits on the mantelpiece and stares unblinkingly at the viewer's left (at the sofa), about to get up and leave. Firelight. {NOTEXT}
- avoid: 0.30 0.15 0.40 0.40

## 6.4 Ассистент

### window_reflect
- gen: ref, 1216x832
- refs: docs/locations/mansion/study.webp docs/characters/owner/papik-dream-full.png docs/characters/governess/governess-full.png
- prompt: New panel for the same anime manga. {STYLE} Night in the study from the first image, lights off, only faint cold light. {PAPIK} (the man from the second image) stands in profile by the dark tall arched window; in the black glass his reflection is visible and right behind the shoulder of his reflection stands a pale figure in a dove-grey Victorian dress, the Assistant from the third image, her face indistinct; in the real room behind him there is nobody. {HANDS} {NOTEXT}
- avoid: 0.25 0.20 0.50 0.60
- papik: 0.40 0.35

### governess_room
- gen: ref, 832x1216
- refs: docs/characters/governess/governess-full.png docs/locations/mansion/study.webp
- prompt: New panel for the same anime manga. {STYLE} The Assistant from the first image stands in the middle of the dark study from the second image, full height, hands folded at the waist, on the carpet, not in a mirror: a real person in the room, standing very straight and polite; she wears the same dove-grey floor-length Victorian dress with a high buttoned collar, grey gloves, a tight low bun, human ears, a polite thin closed smile. A cold grey light, desaturated, she is the only colourless thing in the warm room. {NOTEXT}
- avoid: 0.25 0.05 0.50 0.30
- assistant: 0.50 0.15

## 6.5–6.6 Дверь

### cat_wall
- gen: ref, 1216x832
- refs: docs/locations/mansion/corridor_cat_door.webp docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. {STYLE} Night in the corridor from the first image, but the north wall is just plain damask wall, NO door on it. The golden bengal cat from the second image sits in the middle of the carpet and stares at the blank wall, seen from behind. Moonlight stripes. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40

### chalk_door
- gen: ref, 1216x832
- refs: docs/locations/mansion/corridor_cat_door.webp docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. {STYLE} Exactly the corridor from the first image with the white smooth child-height door without a handle and a chalk sun drawn on it, which has just appeared on the north wall; the golden bengal cat from the second image sits next to it and looks up at it. Faint magical shimmer, night. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40

### hand_door
- gen: ref, 1216x832
- refs: docs/locations/mansion/corridor_cat_door.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up of a man's LEFT hand (silver steel wristwatch on his left wrist, rolled black sleeve) pressed flat on the smooth white child-height door with a chalk sun, no handle, no keyhole, no crack, from the first image's corridor, slightly out of focus behind. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40

### door_inward
- gen: ref, 1216x832
- refs: docs/locations/mansion/corridor_cat_door.webp
- prompt: New panel for the same anime manga. {STYLE} Exactly the corridor from the first image, the white door with the chalk sun now opening inward, away from the viewer, white soft light spilling out into the dark corridor, a faint dust in the light. Nobody in the frame. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40

### fence_repeat
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-chapter-1.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} The girl from the first image in the same pose and framing as the first image (sitting curled up tight, arms around her knees, tail around her ankles, ears flattened, wet-looking long hair falling over her shoulders), but now she sits on the floor of a small white room just inside an open white door, soft white light, her black choker with the small golden bell on it. From the left a man's hand reaches into the frame towards her, palm up (a silver steel wristwatch on his left wrist). Her blue eyes look at the hand. {HANDS} {NOTEXT}
- avoid: 0.30 0.15 0.45 0.65
- kuni: 0.55 0.45

## 6.7–6.8 Холл

### hall_standoff
- gen: ref, 1216x832
- refs: docs/locations/mansion/hall.webp docs/characters/governess/governess-full.png docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Exactly the hall from the first image. In the foreground on the left stands the Assistant (second image, dove-grey dress) ALONE, hands folded, like a statue. On the right stands {PAPIK} (the man from the third image), seen from the front, his stance firm; behind his back peeks Kuni (the girl from the fourth image, with the golden bell on her choker, ears up, an angry sideways look), gripping the back of his black shirt in her small fist. Cold grey light. NO second maid, NO double of Kuni anywhere. {HANDS} {NOTEXT}
- avoid: 0.20 0.20 0.65 0.55
- papik: 0.70 0.35
- kuni: 0.82 0.40
- assistant: 0.28 0.35

### irina_pie
6.2 «Кризис», `witnessWorld`: днём звонок в дверь, он не встаёт, открывает Куня. На пороге Ирина с пирогом. Ирина входит в
особняк: особняк — это то, как мир видит Куня (гости в нём бывают и в «Правде или действии»).
Камера за спиной Куни: её затылок, бант фартука, хвост; лицо Ирины на свету.
- purpose: кто пришёл и с чем: Ирина с пирогом в дверях, Куня ей открыла
- gen: ref, 1216x832
- world: house
- time: day
- refs: docs/locations/mansion/hall.webp docs/characters/irina/irina-full.png docs/characters/irina/irina-face.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Warm even daylight. Inside the mansion hall from the first image, the camera stands behind the catgirl and looks at the tall white-and-gold double front door, which she has just pulled open. In the left foreground, seen from BEHIND and a little from the side: {KUNI} in the black maid dress with the white frilled apron (the big white apron bow at the small of her back, the long blue tail curling up beside it), her right hand still on the handle of the opened left door leaf, her head tilted, her face not visible. On the threshold in the open doorway, lit by the bright day outside, stands {IRINA} (the woman of the second and third images) in {IRINA_WORK}, holding up in both hands in front of her chest a homemade lattice pie in a round glass dish; she looks straight at the catgirl with a wry tired half-smile, one eyebrow raised. Irina is the full height of a grown woman, a head taller than the small catgirl. Irina's face in the right half of the picture, free. {HANDS} {NOTEXT}
- avoid: 0.50 0.10 0.22 0.30
- irina: 0.62 0.25

### irina_pie_pink
- gen: edit irina_pie
- world: house
- time: day
- irina: 0.62 0.25
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### irina_pie_call
6.2, Ирина у них впервые (`!metIrina`): Куня, держа дверь, оборачивается назад в дом и кричит ему наверх «сестра твоя.
приехала, бля, с пирогом.» Читатели r10 (2 из 4) приняли эти слова за сказанные Ирине: в `irina_pie` Куня смотрит на неё.
- purpose: Куня кричит в дом, ему, а не Ирине
- gen: edit irina_pie
- world: house
- time: day
- irina: 0.62 0.25
- kuni: 0.22 0.30
- prompt: {EDIT_STYLE} The catgirl on the left keeps her right hand on the door handle, but she has turned her head and shoulders back over her left shoulder, away from the door, towards the inside of the house (towards the viewer and up the stairs, off-frame on the left): now her face is visible in three-quarter view, her mouth wide open, calling loudly into the house, eyebrows raised in a mocking grin, ears up. Irina in the doorway stays exactly the same, looking at the catgirl with the pie. Everything else stays exactly the same.

### irina_pie_call_pink
- frozen: gemini turned her back to Irina twice on the pink edit; the hair ends recoloured by hand from irina_pie_call (2026-12-07)
- gen: edit irina_pie_call
- world: house
- time: day
- irina: 0.62 0.25
- kuni: 0.22 0.30
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Her pose stays EXACTLY as in the image: her head turned back over her shoulder towards the viewer, her face and open mouth seen in three-quarter view, NOT towards the woman in the doorway. Everything else stays exactly the same.

### irina_pie_close1
Крупный план из `irina_pie`: звонок в дверь, рука Куни на ручке, дверь открывается (он не встал).
- purpose: звонок, и открывает Куня, а не он
- gen: closeup irina_pie 0.36 0.50 0.36 0.22
- world: house
- time: day
- prompt: the same as the first image.

### irina_pie_close1_pink
- gen: edit irina_pie_close1
- world: house
- time: day
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### irina_hall
6.2: Ирина в холле говорит с ним. Он вышел на шум и стоит на лестнице, Куня рядом с Ириной уже с пирогом в руках («но пирог
давай»). Один общий кадр на троих, крупные планы — кропы этого кадра.
- purpose: все трое в одном месте: Ирина смотрит на него, Куня с пирогом между ними, он устало на лестнице
- gen: ref, 1216x832
- world: house
- time: day
- needs: irina_pie
- refs: docs/locations/mansion/hall.webp docs/characters/irina/irina-full.png docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Warm even daylight. Exactly the mansion hall from the first image (the checkered marble floor, the white marble staircase with the dark wooden handrail on the right, the double front door at the back, now closed). Three people, all to scale with each other and with the hall. LEFT of centre, standing on the checkered floor a few steps in from the door: {IRINA} (the woman of the second image) in {IRINA_WORK}, empty-handed, her hands in the pockets of her coveralls, three-quarter view turned to the right, looking up the staircase with a tired, knowing half-smile. Right beside her, a little in front: {KUNI} (the third image) in the black maid dress with the white frilled apron, holding a homemade lattice pie in a round glass dish in both hands at her waist, grinning, her ears up. On the RIGHT, on the lower steps of the staircase, three steps up: {PAPIK} (the man of the fourth image), one hand on the handrail, standing slumped and tired, faint dark circles, looking down at Irina without a smile. He is a slim man of normal height, not a giant. Faces apart from each other, empty wall and floor between them. {HANDS} {NOTEXT}
- irina: 0.37 0.38
- kuni: 0.60 0.47
- papik: 0.82 0.22

### irina_hall_pink
- gen: edit irina_hall
- world: house
- time: day
- irina: 0.37 0.38
- kuni: 0.60 0.47
- papik: 0.82 0.22
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### irina_hall_close3
Крупный план Куни из `irina_hall`: с пирогом, ухмыляется, подкол ему на лестницу («пароль от админки не сменился?»).
- gen: closeup irina_hall 0.42 0.38 0.36 0.22
- world: house
- time: day
- needs: irina_pie
- kuni: 0.5 0.35
- prompt: the same as the first image.

### irina_hall_close3_pink
- gen: edit irina_hall_close3
- world: house
- time: day
- kuni: 0.5 0.35
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### kuni_pie_soft
6.2 после Ирины: «посчитала меня за человека. приятно, блядь. даже не ожидала.» Тот же холл, дверь за Ириной закрылась,
Куня с пирогом, шутка сдулась, но не в обиду.
- purpose: Ирина ушла, Куня одна с пирогом и с тем, что её посчитали человеком
- gen: edit irina_hall
- world: house
- time: day
- needs: irina_pie
- prompt: {EDIT_STYLE} The same hall, the same camera. Remove the woman in the orange coveralls completely: where she stood there is only the checkered floor. The front door at the back stays closed. The man stays on the staircase exactly as he is. Change only the catgirl: she stands in the same place, still holding the lattice pie in both hands at her waist, now turned towards the closed front door, the grin gone, her lips slightly parted in quiet surprise, a faint pink blush on her cheeks, the ears half up and turned forward, the tail lowered with only its tip curling. The golden bell on her choker stays. {HANDS} {NOTEXT}
- kuni: 0.58 0.47
- papik: 0.82 0.24

### kuni_pie_soft_pink
- gen: edit kuni_pie_soft
- world: house
- time: day
- kuni: 0.58 0.47
- papik: 0.82 0.24
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### irina_hall_close1
Крупный план Ирины из `irina_hall`: «громкая — значит, боится. ты в школе так же шутил.», «пирог съешьте. оба.»
- gen: closeup irina_hall 0.26 0.30 0.24 0.32
- world: house
- time: day
- needs: irina_pie
- irina: 0.45 0.25
- prompt: the same as the first image.

### irina_hall_phone
Тот же крупный план Ирины, миг спустя: в кармане зажужжал телефон, она достаёт его и смотрит на экран («отчёт. в субботу.
ага.»). Её собственная работа впервые в кадре до главы 11 (ночь с заявлением, 05_beforeparty/02_irina/Irina.cpp).
- purpose: у неё самой та же беда, что у него: работа звонит в субботу, она сбрасывает
- gen: edit irina_hall_close1
- world: house
- time: day
- needs: irina_pie
- irina: 0.45 0.25
- phone: other
- prompt: {EDIT_STYLE} The same woman, the same hall, the same camera and light. Change ONLY her right arm and face: her right hand is out of the pocket now and holds a plain black smartphone at chest height, its back to the viewer (the screen faces her, we do not see it), her thumb on the side of it. She looks down at the phone, not at the staircase anymore: the half-smile gone flat and tired, one eyebrow slightly raised, a tiny dry crease at the corner of her mouth. Her left hand stays in the pocket. Hair, braid, the orange coveralls with paint specks and everything else stay exactly the same. {NOTEXT}

### irina_hall_close2
Крупный план его из `irina_hall`: устал, молчит, смотрит на сестру сверху с лестницы.
- gen: closeup irina_hall 0.70 0.12 0.24 0.32
- world: house
- time: day
- papik: 0.50 0.25
- prompt: the same as the first image.

### kuni_pie_soft_close1
Крупный план Куни из `kuni_pie_soft`: «посчитала меня за человека. приятно, блядь. даже не ожидала.»
- gen: closeup kuni_pie_soft 0.46 0.36 0.26 0.32
- world: house
- time: day
- needs: irina_pie
- kuni: 0.45 0.30
- prompt: the same as the first image.

### kuni_pie_soft_close1_pink
- gen: edit kuni_pie_soft_close1
- world: house
- time: day
- kuni: 0.45 0.30
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### mirror_leave
- gen: ref, 1216x832
- refs: docs/locations/mansion/hall.webp docs/characters/governess/governess-full.png
- prompt: New panel for the same anime manga. {STYLE} Exactly the hall from the first image with the tall gilded mirror on its west wall. Seen in profile, the Assistant (second image) alone stands right at the tall gilded mirror on the left wall, her front foot and half her body already stepping INTO the glass like into water (the glass surface rippling around her shoulder and arm, only the back half of her still in the hall), her reflection merging with her, ripples in the glass. Nobody else in the frame. Cold grey light. {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- assistant: 0.40 0.45

### stairs_diary
- gen: ref, 1216x832
- time: day
- refs: docs/locations/mansion/hall.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Exactly the hall from the first image with the white marble staircase. Kuni (the girl from the second image, the bell on her choker) sits on a marble step with her small notebook diary open on her knees, turning a page, looking down at it, ears a little lowered, tail on the step. Calm warm light. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.45 0.60
- kuni: 0.58 0.38

### stairs_ear
The «первое мурчание» she lost: his hand at her ear and the ear that does not turn to it. The text said «он тянется почесать ей ухо» over a frame without him, the third page of the same picture (k1, l1: four readers).
- gen: edit stairs_diary
- time: day
- prompt: {EDIT_STYLE} The same hall, the same girl sitting on the same marble step with the same open diary, from the same camera. Add ONLY a man's hand coming from the right edge of the picture (tanned skin, the rolled-up sleeve of a black shirt), his fingertips gently scratching behind her cat ear. She does not react: she sits perfectly still, looking down at the diary, the ear stays flat, not turned to the hand. Everything else unchanged. {NOTEXT}

## DELta (v5)

### hug_cry_base
6.5 «Объятие»: она сбросила невидимость (под ней она голая: нагота = открытость), плачет, он держит её. Автор 2026-11-15: он сидел на краю кровати, и даже так она была ниже его, а пропорции у неё детские; это недопустимо. Теперь он СТОИТ (как на `he_up`, та же камера), она взрослая (по `kuni-own-look`: макушка ему до подбородка), уткнулась мордочкой ему в грудь; на ней только нижнее бельё (база, автор ретуширует сам).
- gen: edit he_up
- world: house
- refs: docs/characters/kuni/kuni-own-look.webp docs/characters/kuni/kuni-face.png docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} The first image is the base: keep the bedroom, the one four-poster DOUBLE bed with the thrown-back burgundy blanket, the windows, the night light and the camera exactly as they are. Change only the people, and draw them a little closer to the viewer and larger, standing in the open floor between the bed and the writing desk by the window, a full step away from the bed, NOT touching the bed: the same man (face of the fourth image, the same grey t-shirt and grey sleep trousers, barefoot) STANDS straight and tall on the floor, both legs straight, knees NOT bent, his hips clearly higher than the mattress, body turned three-quarters towards the viewer; he is NOT sitting, NOT leaning on the bed or the bed post. Kuni stands on the floor in FRONT of him, close against him, her back three-quarters towards the viewer, so we see her back, her long hair, the strap of her bra across her back and her tail: she is a fully grown adult 22-year-old catgirl WOMAN, exactly the woman of the second image: adult body proportions, a normal adult head-to-body ratio (about 7.5 heads tall), long adult legs, slim adult waist and hips, adult shoulders, a woman of average adult height, NOT a child, NOT petite, NOT childlike; the top of her head reaches his chin. Long dark navy-blue hair with lighter sky-blue ends, blue cat ears, the black choker with the small golden bell, the long blue cat tail; her face as in the third image. She wears only plain simple dark navy-blue underwear, a bra and panties (no blanket, no bedspread, no towel, nothing wrapped around her), barefoot. She buries her face in the MIDDLE OF HIS CHEST (not his shoulder): only her cheek and closed wet eye show in profile against his grey t-shirt, her flattened cat ears right under his chin, her hands clutching his t-shirt on his chest. He wraps both arms tightly around her back, his hands on her shoulder blades, his chin lowered to the top of her head between her ears, looking down at her, eyes wide, shaken. Exactly two people, each with one head. Tender, not sexual. {HANDS} {NOTEXT}
- shows: он стоит у изножья двуспальной кровати; она (взрослая, как kuni-own-look, макушка ему до подбородка) в нижнем белье стоит вплотную, уткнулась мордочкой ему в грудь, его руки вокруг неё, плачет; одеяла на ней нет
- time: night

### hug_cry
The composition of `hug_cry_base` with her hair put back to canon (gemini edits drift it light/teal: memory «Kuni hair drift»), a hair-only edit used whole.
- gen: edit hug_cry_base
- refs: docs/characters/kuni/kuni-face.png
- world: house
- time: night
- censor: 0.435 0.60 0.075 0.125
- prompt: {EDIT_STYLE} Change ONLY the colour of the catgirl's long hair to match the second image exactly: deep dark navy-blue, almost black-blue, over most of its length, only the lower ends gradually lighter sky-blue. Keep the hair exactly as long and in exactly the same shape and strands as in the first image (long, down her back to her waist): only its colour changes. Her cat ears dark navy-blue like in the second image; her tail keeps exactly its colour. Everything else (the people, their poses and faces, the underwear, the room, the bed, the light) stays exactly the same. {NOTEXT}
- avoid: 0.42 0.22 0.18 0.32; 0.51 0.25 0.06 0.08; 0.49 0.34 0.04 0.07
- kuni: 0.52 0.38
- papik: 0.53 0.29

### hug_cry_pink
- gen: edit hug_cry
- world: house
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink: the whole tail from base to the very tip is the same blue, only the HAIR on her head gets pink ends; her ears stay blue. The man's face and expression (eyes wide open, shaken, looking down at her) stay exactly as in the first image. Everything else stays exactly the same. Keep exactly the same camera, framing, crop, pose and expression as the input image, pixel for pixel outside the hair; do not zoom out, do not add any furniture, hair, ears, person or object.
- avoid: 0.42 0.22 0.18 0.32
- time: night
- censor: 0.435 0.60 0.075 0.125
- kuni: 0.49 0.31
- papik: 0.52 0.25

### hug_sob_close
6.5 «Объятие», before she can speak: her face pressed into his chest, sobbing («хлип… хлип…»). Underwear base, the author retouches.
- gen: edit hug_cry_base
- world: house
- refs: docs/characters/kuni/kuni-face.png docs/characters/owner/papik-dream-face.png
- time: night
- censor: 0.465 0.93 0.065 0.07
- prompt: {EDIT_STYLE} The same two people, the same dark bedroom at night with the cold blue light. Change the camera to a tight close-up from the side at their height: the woman's face pressed into the man's grey t-shirt over his chest, her eyes squeezed shut, tears streaming down her cheek and wetting his shirt, her mouth trembling in a sob, her bare shoulders hunched and shaking, the thin dark navy bra strap on her shoulder; his large hand cradles the back of her head in her hair. Her adult face exactly as in the second image. Her long hair is deep dark navy-blue, almost black-blue, over most of its length, only the lower ends gradually lighter sky-blue; dark navy cat ears. Manga tear streams and small trembling lines by her shoulders. {HANDS} {NOTEXT}
- kuni: 0.45 0.45

### hug_sob_close_pink
- gen: edit hug_sob_close
- world: house
- time: night
- censor: 0.465 0.93 0.065 0.07
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her ears stay blue. Everything else stays exactly the same. Keep exactly the same camera, framing, crop, pose and expression as the input image, pixel for pixel outside the hair; do not add any other hair, ears, person or object.
- kuni: 0.45 0.45

### hug_hand_back_base
6.5 «Объятие»: his hand on her back, she keeps sobbing (author: his hand on the back of her head read as breaking her neck: no hand on her head). Underwear base, the author retouches.
- gen: edit hug_cry_base
- world: house
- refs: docs/characters/kuni/kuni-face.png docs/characters/owner/papik-dream-face.png
- time: night
- prompt: {EDIT_STYLE} The same two people, the same dark bedroom at night with the cold blue light. Change the camera to a close-up from behind her over her shoulder: her bare upper back and shoulders, the thin dark navy bra strap across her back, her long hair falling loosely down it; she leans her head forward against his chest, her head free and upright, nothing holds or presses her head or neck. His one large hand rests softly, open and gentle, flat between her shoulder blades, stroking her back; his other arm is wrapped loosely around her shoulders. His grey t-shirt fills the far side of the frame, his face is not visible. A tender, protective, gentle touch, not a grip. Her shoulders shake: small manga trembling lines by them. Her long hair is deep dark navy-blue, almost black-blue, over most of its length, only the lower ends gradually lighter sky-blue; dark navy cat ears. {HANDS} {NOTEXT}

### hug_hand_back
The composition of `hug_hand_back_base` with her hair put back to canon (memory «Kuni hair drift»), a hair-only edit used whole.
- gen: edit hug_hand_back_base
- refs: docs/characters/kuni/kuni-face.png
- world: house
- time: night
- prompt: {EDIT_STYLE} Change ONLY the colour of the catgirl's long hair to match the second image exactly: deep dark navy-blue, almost black-blue, over most of its length, only the lower ends gradually lighter sky-blue. Keep the hair exactly as long and in exactly the same shape and strands as in the first image (long, down her back to her waist): only its colour changes. Her cat ears dark navy-blue like in the second image; her tail keeps exactly its colour. Everything else (the people, their poses and faces, the underwear, the room, the bed, the light) stays exactly the same. {NOTEXT}

### hug_hand_back_pink
- gen: edit hug_hand_back
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her ears stay blue. Everything else stays exactly the same. Keep exactly the same camera, framing, crop, pose and expression as the input image, pixel for pixel outside the hair; do not add any other hair, ears, person or object.

### hug_his_face
6.5 «Объятие»: his face over her head, lost: «...что? почему? откуда? что случилось?»
- gen: edit hug_cry_base
- world: house
- refs: docs/characters/kuni/kuni-face.png docs/characters/owner/papik-dream-face.png
- time: night
- prompt: {EDIT_STYLE} The same two people, the same dark bedroom at night with the cold blue light. Change the camera to a close-up of the man's face from slightly below, exactly the man of the third image: dark chestnut-brown hair with an undercut, the fringe over his right brow, brown eyes; he looks down at the top of her head against his chest, his brows raised and drawn together, lost and frightened, his lips parted; at the bottom edge the top of her dark navy head and cat ears and his hand on her hair. Her long hair is deep dark navy-blue, almost black-blue, over most of its length, only the lower ends gradually lighter sky-blue; dark navy cat ears. No glasses. {HANDS} {NOTEXT}
- papik: 0.5 0.35

### hug_his_face_pink
- frozen: копия hug_his_face: кончики её волос вне кадра, видна только макушка (тёмно-синяя)
- gen: edit hug_his_face
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her ears stay blue. Everything else stays exactly the same. Keep exactly the same camera, framing, crop, pose and expression as the input image, pixel for pixel outside the hair; do not add any other hair, ears, person or object.
- papik: 0.5 0.35

### hug_calm
6.5 «Объятие», the shared end of all three answers: «сказала правду — и меня не стёрли. меня обняли.» The same close-up as `hug_sob_close`, but the crying is over: relief. Underwear base, the author retouches.
- gen: edit hug_sob_close
- world: house
- refs: docs/characters/kuni/kuni-face.png
- time: night
- censor: 0.465 0.93 0.065 0.07
- purpose: стало легче: она выплакалась, лицо у него на груди спокойное; под её мысли-облачка о доверии
- has: она уткнулась ему в грудь, его рука на её затылке/волосах, ночь, холодный синий свет
- prompt: {EDIT_STYLE} Keep the same two people, the same camera, framing and dark bedroom with the cold blue night light. Change only her face and body language: the crying is over. Her eyes are softly closed, relaxed (not squeezed), only a faint drying tear track on her cheek and a damp spot on his grey t-shirt; her lips relaxed in a tiny, tired, relieved smile; her cat ears no longer flat, slightly raised and relaxed; her shoulders lowered and soft, no trembling lines, no tear streams. Her cheek rests calmly against his chest. Her long hair is deep dark navy-blue, almost black-blue, over most of its length, only the lower ends gradually lighter sky-blue; dark navy cat ears. Everything else stays exactly the same. {HANDS} {NOTEXT}
- kuni: 0.45 0.45

### hug_calm_pink
- gen: edit hug_calm
- world: house
- time: night
- censor: 0.465 0.93 0.065 0.07
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her ears stay blue. Everything else stays exactly the same. Keep exactly the same camera, framing, crop, pose and expression as the input image, pixel for pixel outside the hair; do not add any other hair, ears, person or object.
- kuni: 0.45 0.45

### cry_face
- frozen: доработано автором вручную (бикини)
6.5: «скажи правду. мне не страшно — это неправда. да?» — она поднимает к нему заплаканное лицо. Автор 2026-11-14: без одеяла, в том же бикини, что на `hug_cry`; взрослая, по `kuni-own-look` (автор: «слишком молодо»). Автор 2026-11-17: без чокера и колокольчика, в этом месте сюжета их на ней нет (сняты с обеих картинок правкой openrouter).
- gen: ref, 1216x832
- world: house
- refs: hug_cry docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-own-look.webp
- prompt: New panel for the same anime manga, same style, same dark bedroom and same cold blue night light as the first image (rain on the dark windows). A tight face close-up from his point of view, looking slightly down: Kuni, an adult 20-year-old catgirl woman, exactly the woman of the third image with the face of the second image (adult face, not childlike; long hair deep dark navy-blue over most of its length with only the lower ends lighter sky-blue, dark navy cat ears, thin cat whiskers on her cheeks, a small fang, bright blue eyes; NO choker, NO bell, her neck is bare) looks up at the viewer, eyes wet and red, tears running, lips trembling, ears flat, asking. The frame shows only her face, ears, hair, neck and the top of her shoulders, where the thin dark navy straps of the same bikini as in the first image are visible; no blanket, no bedspread. Rain on a dark window behind her. {NOTEXT}
- avoid: 0.32 0.15 0.36 0.62; 0.34 0.20 0.33 0.52
- time: night
- kuni: 0.50 0.48

### cry_face_pink
- frozen: доработано автором вручную (бикини)
- gen: edit cry_face
- world: house
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink, even its tip; her ears stay blue. Everything else stays exactly the same.
- avoid: 0.32 0.15 0.36 0.62
- time: night
- kuni: 0.5 0.5

## Волна w1 E/F (reader review 2026-11-13)

### crisis_day
Fourth version (reader review full-w6-E2, both readers: shaggy and older here, the undercut on the stairs the day before): Papik as on his canon sheet, the same as on the redrawn Cabinet frames (`03_memory/05_cabinet/study_macbook`) and the stairs.
- gen: edit crisis_day_v3
- refs: stairs_papik docs/characters/owner/papik-dream-face.png
- world: house
- time: day
- prompt: {EDIT_STYLE} Change ONLY the man's head and hair so that he is exactly the man of the second and third images: dark chestnut-brown hair with an undercut, the left side of his head shaved short, the longer top swept to his right into a fringe over the right side of his forehead; a slim young face of about 24 with a defined jaw, straight dark brows and brown eyes. Not tousled all over, not older. Keep his tired pose (head propped on his hand), his tired drained expression with faint dark circles, his black shirt, the study, the desk, the blank laptop, the cup and the window light exactly the same. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.40 0.30
- papik: 0.70 0.30

### crisis_day_v3
6.2 «Утро следующего дня» (`Crisis.cpp`). Первая версия (правка `02_world/04_care/laptop_day`) всё равно вышла другим человеком рядом с
Кабинетом (reader review w2 E #17: «тот ли это вообще человек»). Вторая (от `work`) вышла худым юношей с андеркатом, а в
Кабинете (вчера) он шире, с короткими взъерошенными волосами и чёлкой, с цепочкой (w3 E #15: «сначала подумал, что это
другой персонаж»). Третья: правка второй, лицо, волосы и сложение — как у Папика Кабинета (`art/base/04_crisis/01_crisis/cabinet_papik_ref.png`,
кроп `03_memory/05_cabinet/proxy_turn`).
- gen: edit crisis_day_v2
- refs: art/base/04_crisis/01_crisis/cabinet_papik_ref.png docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The same study, desk, laptop, cup, window light and his tired pose (head propped on his left hand by the temple, the other hand on the keyboard, staring flatly at the blank laptop). Change only the man himself so that he is EXACTLY the man of the second image: the same face (a slightly broader, more mature face with a defined jaw, straight dark brows, brown eyes), the same short tousled dark chestnut-brown hair with loose strands of fringe falling over his forehead, NOT an undercut, no shaved side; the same broader shoulders and build, the same black shirt with the top two buttons open and the thin gold chain at his neck, the silver watch on his left wrist. He is tired and drained: faint dark circles under his eyes, not smiling. The laptop screen stays blank. {HANDS} {NOTEXT}
- world: house
- time: day
- avoid: 0.02 0.02 0.40 0.30
- papik: 0.70 0.30

### crisis_day_v2
Вторая версия `crisis_day` (основа правки w3).
- gen: edit 04_crisis/02_assistant/work
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The same man, the same study, desk, laptop and cup, the same face and hair as in the first image (the man of the second image), the same warm morning daylight. Change only his mood: he is tired and drained, faint dark circles under his eyes, shoulders slumped, his head propped on his left hand by the temple, the other hand on the keyboard, staring flatly at the laptop, not smiling. The laptop screen stays blank. {HANDS} {NOTEXT}
- world: house
- time: day

### crisis_night
- gen: edit crisis_day
- refs: 02_world/05_second_week/laptop_night
- prompt: {EDIT_STYLE} The same man, the same study, the same framing. Change only the light into the night of the second image: the room is dark, only the cold glow of the laptop lights his face and the desk, rain on the dark arched windows. The laptop screen stays completely blank, plain flat grey-blue. {NOTEXT}
- world: house
- time: night
- avoid: 0.02 0.02 0.40 0.30; 0.56 0.13 0.11 0.18
- papik: 0.61 0.22

### kuni_tease
6.2 «Она заведённая: подъёбывает на каждом шагу» (w3 E #16: на `03_memory/02_locked/kuni_at_door` она сидела на полу с закрытыми глазами,
сонная). Тот же коридор у двери, она стоит в дверях кабинета, бойкая.
- gen: edit 03_memory/02_locked/kuni_at_door
- refs: docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The same corridor, the same door, the same light and camera. Change only the girl (the girl of the second and third images, the same face, the same long dark navy-blue hair with sky-blue ends, the same maid uniform with short puffed sleeves with a white frill and bare forearms, the golden bell on her black choker): she is no longer sitting on the floor; she STANDS in the doorway on the right, leaning her shoulder against the door frame, one hand on her hip, the other hand raised with a pointing finger as if teasing someone in front of her, eyes wide open and bright, a cheeky mischievous grin showing her small fang, eyebrows raised, ears perked up, the tail up with a curl at the tip. Lively, loud, playful. {HANDS} {NOTEXT}
- world: house
- time: day
- avoid: 0.71 0.32 0.09 0.10
- kuni: 0.75 0.38

### kuni_tease_sulk
6.2 «…ладно.»: та же, сдулась.
- gen: edit kuni_tease
- prompt: {EDIT_STYLE} The same corridor, the same girl in the same place by the door frame. Change only her mood: the grin is gone, a small tight pout, she looks down and aside, the ears lowered, the tail hanging down, her hands lowered, fingers fiddling with the hem of the apron. The golden bell on her choker stays. {HANDS} {NOTEXT}
- world: house
- time: day
- kuni: 0.78 0.33

### kuni_tease_night
6.2 «Вечер. Она пробует ещё раз. Громче.»: тот же коридор вечером, она громко.
- gen: edit kuni_tease
- prompt: {EDIT_STYLE} The same corridor, the same girl by the same door frame. Change the time and her pose: it is evening, the corridor is dim, lit only by the warm wall sconces, the window at the far end is dark blue. She leans forward from the doorway, both hands cupped around her open mouth as if calling out loudly, eyes squeezed half shut with effort, a forced cheeky grin, ears perked up, the tail up and bristling. The golden bell on her choker stays. {HANDS} {NOTEXT}
- world: house
- time: evening
- kuni: 0.89 0.32

### peek_tears
6.4б «…он ведь спит» и «она начинает плакать»: внизу был `02_world/03_interlude3/drop`, где он смотрит открытыми глазами, а капля читалась
как артефакт. Он спит; у кровати с пустого места падают слёзы — она невидима.
- gen: edit bedroom_dark
- prompt: {EDIT_STYLE} The same dark bedroom, the same man asleep in the bed with his eyes closed, the same camera and night light. Change only this: in the foreground beside the bed, at the height of a sitting girl's face, a few clear teardrops hang and fall in mid-air out of nothing (the girl is invisible), each drop catching a thin silver glint of moonlight, two tiny dark wet spots on the floorboards below them. Nobody else in the room. SCALE: the bed stays the wide DOUBLE bed of the first image, exactly its size and place; the man keeps exactly his size and place in it (he takes less than half of the bed's width, his head on the pillow at the headboard, his feet well before the foot posts). {NOTEXT}
- world: house
- time: night
- avoid: 0.30 0.30 0.40 0.40

### he_up_stand
- frozen: the first redraw of he_up (author 2026-11-14: him standing, the room and the light are right, the blanket is not), kept as the base of its blanket edit
- gen: edit 02_world/03_interlude3/he_wakes
- prompt: {EDIT_STYLE} The same bedroom, the same one four-poster DOUBLE bed, the same camera and night light. Change only this: the man in the same grey t-shirt has got up from the bed and stands barefoot on the floor (NOT on the bed), in front of the near foot post of the bed, turned towards the window on the right, leaning forward a little, one hand half raised, staring at a few clear water drops that hang in the air near the window. {HANDS} {NOTEXT}
- world: house

### he_up
6.5 «Он встаёт. Подходит. Тихо: Куня?» (reader review E: он сел, потом снова лежал, и «подходит» шло над лежащим).
Автор 2026-11-14 (beds_collage): одеяло на `he_up_stand` лежит ровно, будто под ним кто-то есть; здесь его только что откинули.
- gen: edit he_up_stand
- prompt: {EDIT_STYLE} The first image is the base: keep the bedroom, the four-poster double bed, the man standing barefoot in front of the bed and his pose, the water drops by the window, the night light and the framing exactly as they are. Change only the bed: it must look as if someone was lying there and got up a second ago. The burgundy blanket is thrown back and folded open to the far side in a loose rumpled heap, the white sheet underneath is uncovered and creased, with a clear body-shaped dent in the sheet and a deep dent in the pillow where his head was. Nothing and nobody lies under the blanket, it is not smooth and not tucked in. {NOTEXT}
- world: house
- time: night
- avoid: 0.49 0.34 0.15 0.20
- papik: 0.57 0.40

### stairs_ears_up
«Уши встают. Второй раз, как в первый.» (`Erased.cpp`, TOLD_PARENTS; reader review E: не нарисовано).
- gen: edit stairs_diary
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same hall, stairs, girl, diary and camera. Change only her face and ears: both blue cat ears shoot straight up, her eyes go wide and bright, a happy disbelieving blush, lips parted, she looks up from the diary to the right of the frame. {NOTEXT}
- avoid: 0.30 0.30 0.45 0.60
- kuni: 0.50 0.50

### stairs_closed
«Уши опускаются. Она закрывает дневник.» (`Erased.cpp`; reader review E: не нарисовано).
- gen: edit stairs_diary
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same hall, stairs, girl and camera. Change only this: the diary in her lap is now CLOSED, both her hands lie flat on its cover; her blue cat ears droop down and back; she looks down at the closed diary with a small quiet sad smile. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.45 0.60
- kuni: 0.50 0.50

### stairs_ears_up_pink
Розовые кончики: `Erased.cpp` играется после кабинета на любой истории (PinkTwin.EveryKuniPictureHasBothVersions, 2026-12-20).
- gen: edit stairs_ears_up
- time: day
- world: house
- avoid: 0.30 0.30 0.45 0.60
- kuni: 0.50 0.50
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink: the whole tail from base to the very tip is blue; her ears stay blue. Everything else stays exactly the same.

### stairs_closed_pink
Розовые кончики: `Erased.cpp` играется после кабинета на любой истории (PinkTwin.EveryKuniPictureHasBothVersions, 2026-12-20).
- gen: edit stairs_closed
- time: day
- world: house
- avoid: 0.30 0.30 0.45 0.60
- kuni: 0.50 0.50
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same.

## Волна w2 E/F (reader review 2026-11-13)

### bell_hold
6.2 «Колокольчик не звенит: она придерживает его пальцем» (reader review w2 F #11: на `03_memory/02_locked/kuni_at_door` руки далеко от
колокольчика, глаза закрыты).
- gen: ref, 1216x832
- refs: 03_memory/02_locked/kuni_at_door docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} The same corridor and the same door as in the first image, evening, dim warm wall lamps. Close-up of {KUNI} (the girl of the second image) sitting on the floor with her back against the door, knees up, awake, eyes open and lowered, ears drooping; two fingertips of her right hand press the small golden bell on her black choker flat against it so it cannot ring. The bell and her fingers are clearly visible in the middle of the frame. No smile. {HANDS} {NOTEXT}
- world: house
- time: night
- shows: палец на колокольчике
- avoid: 0.30 0.05 0.40 0.90; 0.37 0.10 0.21 0.32; 0.40 0.45 0.14 0.17
- kuni: 0.47 0.30

### bell_hold_pink
Розовые кончики в кадре «понятно.».
- gen: edit bell_hold
- refs: stairs_diary_night_pink
- prompt: Edit the first image as the fixed manga panel. Change only the dyed lower ends of the seated adult catgirl Kuni's long dark navy hair, replacing the visible sky-blue tips of BOTH front locks and the long back locks falling along her right arm with warm pink (#ff7fb0), as in the second image. Keep the existing fades up into dark navy roots, all shading, and each strand's exact contours. Keep the cat tail at the lower left entirely its original blue, including its tip, and keep both ears and the eyes blue. Keep her sad expression, pose, face and whiskers, maid dress and headpiece, the two distinct fingertips holding the gold bell flat against her black choker, the other hand, the hallway and the exact shadows, framing, and view. The second image is a swatch reference for hair color alone. No new elements, text, watermarks or other changes. Return one full landscape image at the same aspect ratio and scale as the first image.
- world: house
- time: night
- shows: палец на колокольчике
- avoid: 0.30 0.05 0.40 0.90; 0.37 0.10 0.21 0.32; 0.40 0.45 0.14 0.17
- kuni: 0.47 0.30

> **2026-11-15:** сцена потерь «Что стирается» убрана (канон: провалов памяти нет, `docs/STORY.md`). В игре со ступеньки
> остались `stairs_diary`, `stairs_papik`, `stairs_blank`, `stairs_frown_book`, `stairs_sit`, `stairs_beside`,
> `stairs_ears_down_gloom` (и их `_pink`); остальные кадры ступеньки ниже пока не используются.

### stairs_low
6.8 «Что стирается», шесть страниц на одном кадре (reader review w2 E #18): другой ракурс той же сцены.
- gen: edit stairs_diary
- time: day
- prompt: The same anime manga art style, the same girl, the same hall and the same warm light as the first image, but a completely NEW camera, NOT the camera of the first image: a dramatic low angle from the checkered floor right at the foot of the white marble staircase, close to her, looking UP at her; she sits on a step above the viewer, three-quarter view from her left, the open small diary on her knees, her face seen from below, looking down at the page; above her the curved underside of the upper flight of stairs, the black wrought-iron balustrade and the crystal chandelier against the ceiling. The marble steps fill the bottom of the frame. {HANDS} {NOTEXT}
- world: house
- avoid: 0.02 0.02 0.40 0.30
- kuni: 0.66 0.32

### stairs_high
6.8, общий план сверху (reader review w3 E #12: общий план 9 страниц один и тот же кадр): камера с верхней площадки
лестницы, она внизу на ступеньке, шахматный пол холла. Ракурсы общих планов чередуются по потерянному моменту.
- gen: edit stairs_diary
- time: day
- prompt: {EDIT_STYLE} The same hall, the same marble staircase, the same girl with the open diary on her knees, the same warm light. Change only the camera: a high angle from the upper landing of the staircase looking down the steps at her; she sits small on a lower step, seen from above and slightly behind her right shoulder, the top of her head, her cat ears and the open diary visible; below her the black-and-white checkered marble floor of the hall, the grandfather clock and the tall white double door. Her long dark navy-blue hair with sky-blue ends, the blue tail on the step. {HANDS} {NOTEXT}
- world: house
- avoid: 0.02 0.02 0.30 0.25
- kuni: 0.68 0.58

### stairs_far
6.8, дальний план через весь холл: она маленькая на белой лестнице, люстра над ней, холл пустой. Redrawn from the hall reference (author 2026-11-14: the edit of stairs_diary had a badly drawn, floating staircase).
- gen: ref, 1216x832
- time: day
- refs: docs/locations/mansion/hall.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Exactly the hall from the first image, from the same camera: the long view across the empty hall, the checkered black and white marble floor, the gilded mirror and the wall candles on the left wall, the tall grandfather clock and the double door at the far end, the crystal chandelier, and on the right the same curved white marble staircase with its black wrought-iron balustrade and dark wooden handrail, rising and turning up to the landing exactly as in the first image, every step solid and resting on the floor. Kuni (the girl from the second image, the golden bell on her black choker) sits small and alone on the third step of that staircase, her open diary on her knees, reading, her blue tail lying on the step. Warm soft daylight. Her long dark navy-blue hair with sky-blue ends. {HANDS} {NOTEXT}
- world: house
- avoid: 0.75 0.30 0.15 0.40
- kuni: 0.78 0.55

### stairs_pages
6.8: её глазами, через плечо, в дневник (тот же лист, что она листает).
- gen: edit stairs_diary
- time: day
- prompt: {EDIT_STYLE} The same girl, the same hall light. Change only the camera: over her right shoulder looking down at the open diary on her knees; her hand turns a page; the pages are filled with faint handwriting-like grey lines (no readable letters), and one page is almost empty with only a few lines at the top; a strand of her dark navy-blue hair with sky-blue ends falls into the frame. {HANDS} {NOTEXT}
- world: house
- avoid: 0.02 0.02 0.35 0.25
- kuni: 0.1 0.2

### stairs_ears_up_close
«Уши встают. Второй раз, как в первый.» крупно: на общем `stairs_ears_up` уши мелкие и не видны (reader review w2 E #18).
- gen: edit stairs_ears_up
- time: day
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same girl with the same face and expression. Change only the camera: a close-up of her head and shoulders, both blue cat ears shot straight up tall and stiff, eyes wide and shining, a happy disbelieving blush, lips parted, looking up to the right; the golden bell on her choker; the warm hall blurred behind her. {NOTEXT}
- world: house
- avoid: 0.02 0.02 0.30 0.25
- kuni: 0.50 0.40

### stairs_ears_down_close
«Уши опускаются. Она закрывает дневник.» крупно (reader review w2 E #18).
- gen: edit stairs_closed
- time: day
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same girl. Change only the camera: a close-up of her head, shoulders and hands; both blue cat ears droop flat down and back against her hair; she looks down at the CLOSED diary held against her chest with both hands, a small quiet sad smile; the golden bell on her choker; the warm hall blurred behind her. {HANDS} {NOTEXT}
- world: house
- avoid: 0.02 0.02 0.30 0.25
- kuni: 0.50 0.40

## «Что стирается» после кабинета: розовые кончики (Moment::KUNI_KEPT_PINK_HAIR)

6.8 идёт утром после ночного кабинета: если она оставила розовые кончики, на ступеньке они розовые (интеграция w2).

### stairs_diary_pink
- gen: edit stairs_diary
- world: house
- avoid: 0.30 0.30 0.45 0.60
- kuni: 0.58 0.38
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same.
- time: day

### stairs_diary_night
«🌙 ночь после ссоры» (Choice.cpp): after the night mirror she sat on the day stairs (full bubble pass 2026-11-14). The same step at night.
- gen: edit stairs_diary
- world: house
- avoid: 0.30 0.30 0.45 0.60
- kuni: 0.58 0.38
- time: night
- prompt: {EDIT_STYLE} Change ONLY the time of day to late night: the tall windows of the hall show a dark night sky, the chandelier is dimmed to a low glow, only the wall sconces give a warm dim light, deep blue shadows in the hall and on the marble stairs. The girl, her pose, the open diary, her hair, her face and the framing stay exactly the same. {NOTEXT}

### stairs_diary_night_pink
- gen: edit stairs_diary_night
- world: house
- avoid: 0.30 0.30 0.45 0.60
- kuni: 0.58 0.38
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same.

### stairs_ear_pink
- gen: edit stairs_ear
- time: day
- world: house
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same.

### stairs_low_pink
- gen: edit stairs_low
- time: day
- world: house
- avoid: 0.02 0.02 0.40 0.30
- kuni: 0.66 0.32
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink: the whole tail from base to the very tip is blue; her ears stay blue. Everything else stays exactly the same.

### kuni_tease_pink
- gen: edit kuni_tease
- world: house
- time: day
- avoid: 0.71 0.32 0.09 0.10
- kuni: 0.75 0.38
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### kuni_tease_sulk_pink
- gen: edit kuni_tease_sulk
- world: house
- time: day
- kuni: 0.78 0.33
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### kuni_tease_night_pink
- gen: edit kuni_tease_night
- world: house
- time: evening
- kuni: 0.89 0.32
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### stairs_high_pink
- gen: edit stairs_high
- time: day
- world: house
- avoid: 0.02 0.02 0.30 0.25
- kuni: 0.68 0.58
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### stairs_far_pink
- gen: edit stairs_far
- time: day
- world: house
- avoid: 0.75 0.30 0.15 0.40
- kuni: 0.78 0.55
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### stairs_pages_pink
- gen: edit stairs_pages
- time: day
- world: house
- avoid: 0.02 0.02 0.35 0.25
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same.
- kuni: 0.1 0.2

### stairs_ears_up_close_pink
- gen: edit stairs_ears_up_close
- time: day
- world: house
- avoid: 0.02 0.02 0.30 0.25
- kuni: 0.50 0.40
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same.

### stairs_ears_down_close_pink
- gen: edit stairs_ears_down_close
- time: day
- world: house
- avoid: 0.02 0.02 0.30 0.25
- kuni: 0.50 0.40
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same.

### stairs_frown
«…странный был день. как будто его не было.»: her frowning face over the empty page (repeated_frame_debt: 04_crisis/01_crisis/stairs_diary close-ups on three pages of Erased, 2026-11-14).
- gen: edit stairs_diary
- refs: docs/characters/kuni/kuni-face.png
- world: house
- time: day
- prompt: {EDIT_STYLE} New camera: a medium close-up from the front at her eye level, the girl sitting on the marble step: her head, her shoulders, her short black puff sleeves with the white frill and her bare forearms. She frowns, puzzled, her brows drawn together, looking down at an empty page of her SMALL notebook diary (the same small notebook as in the first image, palm-sized, not a big book), which she holds open at her chest, her elbows bent, both her bare forearms clearly coming out of her own puff sleeves to the notebook, so the two hands are plainly hers. No other hands, nobody else in the frame. Ears turned to the sides. The same hall light, the white marble balustrade blurred behind her. The same face, hair with sky-blue ends, white frilled maid headband, choker with the golden bell. {HANDS} {NOTEXT}
- kuni: 0.5 0.33

### stairs_frown_pink
- gen: edit stairs_frown
- world: house
- time: day
- kuni: 0.5 0.33
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same.

## «Что стирается»: он рядом (reader review full-w5-E2)

Both readers of w5: p16–24 the same three stair frames over and over, and «он стоит рядом» while he is never drawn in his
own chapter. Two frames with him in them, and stairs_low redrawn as a real low angle (its first edit came out as
stairs_diary again).

### stairs_papik
6.8: the long view across the hall, he stands at the foot of the staircase beside her step and watches her read.
- gen: edit stairs_far
- refs: docs/characters/owner/papik-dream-full.png
- world: house
- time: day
- prompt: {EDIT_STYLE} Add ONLY one person: {PAPIK} (the man from the second image), standing on the checkered floor at the foot of the white marble staircase, right beside the step where the small catgirl sits, one hand resting on the dark wooden handrail, half-turned to her, looking down at her with a tired calm face. SCALE: he stands right next to her at the same distance from the camera, so he is to scale with her: a slim man of normal height, his head only about one head-height above hers while she sits on the third step, her seated head at the level of his chest; he is NOT a giant and is NOT closer to the camera than she is. The girl, her pose, her open diary, the hall, the light and the camera stay exactly the same. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.40 0.28
- kuni: 0.79 0.56
- papik: 0.65 0.2

### stairs_papik_pink
- gen: edit stairs_papik
- world: house
- time: day
- avoid: 0.02 0.02 0.40 0.28
- kuni: 0.79 0.56
- papik: 0.65 0.2
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. The man stays exactly the same. Everything else stays exactly the same.

### stairs_beside
6.8: the two of them at the stairs, from the side: she sits on the step with the diary and looks up at him, he stands on the floor by the step. His lines have a face to come from.
- gen: ref, 1216x832
- refs: stairs_diary docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- world: house
- time: day
- prompt: New panel for the same anime manga, the same style, the same hall and the same warm light as the first image. A medium shot from the side, at the height of a standing man's chest: on the right Kuni (the girl of the first and third images: long dark navy-blue hair with sky-blue ends, blue cat ears, the golden bell on her black choker, black maid dress with short puff sleeves with a white frill, bare forearms, white frilled apron and headband, black stockings) sits on a white marble step with her small open notebook diary on her knees and looks up at him, a little lost. On the left {PAPIK} (the man from the second image) stands on the checkered floor by the step, half-turned to her, his hands in his trouser pockets, looking down at her, tired and gentle. Both faces fully visible, nobody else. The banister and the hall blurred behind them. {HANDS} {NOTEXT}
- avoid: 0.40 0.02 0.25 0.20
- papik: 0.31 0.2
- kuni: 0.76 0.37

### stairs_beside_pink
- gen: edit stairs_beside
- world: house
- time: day
- avoid: 0.40 0.02 0.25 0.20
- papik: 0.31 0.2
- kuni: 0.76 0.37
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. The man stays exactly the same. Everything else stays exactly the same.

## «Что стирается»: без повторов (reader review full-w6-E2)

Both readers of w6: pp7–10 repeat the frames of pp2–6 under new lines (7 = 2/5, 8 = 3, 9 = 6, 10 = 5). His face up close
for his own memories, and the two of them sitting on one step for his confession about the loop day.

### stairs_his_face
«Только он помнит…», «а ты сама-то ела?»: his face, nobody else's memory.
- gen: edit stairs_papik
- refs: docs/characters/owner/papik-dream-face.png
- world: house
- time: day
- prompt: {EDIT_STYLE} New camera: a close-up of the man alone, head and shoulders, from slightly below and to the side, the warm daylit hall with the chandelier softly blurred behind him. He stands at the foot of the staircase, one hand on the dark wooden handrail at the edge of the frame, looking down to the right at someone sitting on a step out of the frame, a tired calm face with a quiet sad warmth. He is exactly the man of the second image: dark chestnut-brown hair with an undercut, the left side shaved short, the longer top swept into a fringe over the right side of his forehead, brown eyes; black shirt with two buttons open, the thin gold chain. Nobody else in the frame. {HANDS} {NOTEXT}
- avoid: 0.02 0.55 0.40 0.40
- papik: 0.33 0.27

### stairs_sit
«вчера тебе было плохо. а я гулял»: he sits down beside her on her step to say it.
- gen: edit stairs_beside
- world: house
- time: day
- prompt: {EDIT_STYLE} The same two people in the same hall and light, the same camera height a little lower. Change only this: the man now sits on the same white marble step right beside the girl, at her left, his forearms on his knees, his head turned to her, telling her something hard, a little guilty; she sits as before with the small open diary on her knees and looks at him, her ears slightly lowered. Both faces fully visible, both to scale. Same clothes, same hair colours (her ends sky-blue, his dark chestnut undercut). {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.40 0.25
- papik: 0.3 0.2
- kuni: 0.74 0.3

### stairs_sit_pink
- gen: edit stairs_sit
- world: house
- time: day
- avoid: 0.02 0.02 0.40 0.25
- papik: 0.3 0.2
- kuni: 0.74 0.3
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. The man stays exactly the same. Everything else stays exactly the same.

## Wave 7 E2 (full-w7-E2): the empty page drawn empty, one diary, his face IRL

Both readers of w7 E2: «вчерашняя страница пустая» over two written pages (p23, p29), the diary a small brown book on the
frown frame and a big one everywhere else, «Уши опускаются» without gloom, «почему так паршиво» without it, «твою мать,
Куня!» and «опять линукс переустанавливать» without his face (p61–62, the second was a blank monitor), the fans blue on the
last page and warm on the two before it.

### stairs_blank
«Вчерашняя страница в дневнике пустая. Куня … водит по ней пальцем.»: the right page is blank, her finger on it.
- gen: edit stairs_pages
- time: day
- world: house
- shows: пустая правая страница; её палец на ней
- prompt: {EDIT_STYLE} The same girl, the same camera over her shoulder, the same open diary on her knees, the same hall. Change only the pages and her hand: the LEFT page stays filled with faint grey handwriting-like lines (no readable letters); the RIGHT page is now completely EMPTY, plain blank cream paper with no lines at all. Her hand moves OFF the left page and onto the RIGHT one: her fingertip rests on the middle of the blank right page, tracing across it; nothing touches the written left page. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.35 0.25
- kuni: 0.1 0.2

### stairs_blank_pink
- gen: edit stairs_blank
- world: house
- time: day
- kuni: 0.1 0.2
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same.

### stairs_frown_book
The frown over the same big diary she reads on every other frame of the stairs (stairs_frown held a small notebook).
- gen: edit stairs_frown
- refs: stairs_diary docs/locations/mansion/hall.webp
- world: house
- time: day
- prompt: {EDIT_STYLE} The same girl, the same frown, the same camera. Change two things. First, the staircase behind her (author 2026-11-15: the stairs were crooked, two flights that did not meet and white stone balusters): redraw the background as exactly the ONE staircase of the hall from the third image: white marble steps rising behind her in a single smooth curve, with ONE black wrought-iron railing with scrolls and a dark wooden handrail running along the steps; no stone balusters, no second staircase, no extra flights or landings; every step level and continuous, the steps behind her lined up with the step she sits on; the warm beige walls with the candle sconces. Second, the book in her hands: instead of the small brown notebook she now holds the same big diary as on her knees in the second image, a large book with a brown leather cover and cream pages, held OPEN in both hands in front of her chest, tilted so the viewer sees the cream page edges and the back of the brown cover; she looks down into it. Her own hands come out of her own short puff sleeves, bare forearms. {HANDS} {NOTEXT}
- avoid: 0.43 0.29 0.14 0.20
- kuni: 0.50 0.40

### stairs_frown_book_pink
- gen: edit stairs_frown_book
- world: house
- time: day
- avoid: 0.43 0.29 0.14 0.20
- kuni: 0.50 0.40
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same.

### stairs_ears_down_gloom_teal
The previous `stairs_ears_down_gloom` (file in `art/base/04_crisis/01_crisis/`): the edit drifted her hair to light teal; the base of the
hair-only fix below (w23 e, the pessimist reader p19; memory «Kuni hair drift»).
- gen: edit stairs_ears_down_close
- world: house
- time: day
- shows: опущенные уши; открытый дневник; пальцы на уголке страницы; штриховка уныния
- prompt: {EDIT_STYLE} The same girl, the same face, the same drooping ears and the same camera. Change two things. First, the big brown diary in her arms is now OPEN, held low in front of her, and her fingers hold the corner of one cream page as if about to turn it but not turning it. Second, add the manga gloom: dark grey vertical hatching lines hanging down over her head from the top of the frame, a soft dark shadow over her eyes. Her small sad smile stays. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.30 0.25
- kuni: 0.50 0.40
- frozen: the old picture with the teal hair, kept as the base of the hair fix (w23 e)

### stairs_ears_down_gloom
«Уши опускаются. Пальцы так и держат уголок страницы.»: the ears down with the manga gloom, the diary open, a page corner
between her fingers; her hair back to canon navy (w23 e: on stairs_ears_down_gloom_teal it was light teal).
- gen: edit stairs_ears_down_gloom_teal
- refs: docs/characters/kuni/kuni-face.png
- world: house
- time: day
- shows: опущенные уши; открытый дневник; пальцы на уголке страницы; штриховка уныния
- prompt: {EDIT_STYLE} Change ONLY her hair colour, nothing else: make her long hair dark navy-blue (deep dark blue, almost black-blue in the shadows) exactly like the hair of the girl in the second image, with only the last tips turning lighter sky-blue. No light teal, no cyan, no pale blue hair. Keep the same hair shape, the same face, eyes, drooping ears, the open diary, her fingers on the page corner, the dark gloom hatching over her head, the light and the composition. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.30 0.25
- kuni: 0.50 0.40

### stairs_ears_down_gloom_pink
- gen: edit stairs_ears_down_gloom
- world: house
- time: day
- kuni: 0.50 0.40
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same.

## Крупные планы (story/tests/art/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### kuni_tease_close
Крупный план `kuni_tease` для 04_crisis/01_crisis/Crisis.cpp:28: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup kuni_tease 0.4386 0.2127 0.4309 0.3542
- time: day
- world: house
- kuni: 0.723 0.388
- prompt: the same as the first image.

### kuni_tease_close_pink
- gen: edit kuni_tease_close
- time: day
- world: house
- kuni: 0.723 0.388
- prompt: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked. Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### stairs_diary_close1
Крупный план `stairs_diary` для 04_crisis/01_crisis/Erased.cpp:142: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup stairs_diary 0.3078 0.5620 0.3407 0.3734
- time: day
- avoid: 0.000 0.000 1.000 0.905
- hair: hidden
- prompt: the same as the first image.

### stairs_diary_close2
Крупный план `stairs_diary` для 04_crisis/01_crisis/Erased.cpp:139: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup stairs_diary 0.3490 0.0543 0.4657 0.5105
- time: day
- avoid: 0.000 0.481 0.861 0.519
- kuni: 0.496 0.638
- prompt: the same as the first image.

### stairs_diary_close2_pink
- gen: edit stairs_diary_close2
- time: day
- world: house
- avoid: 0.000 0.481 0.861 0.519
- kuni: 0.496 0.638
- prompt: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked. Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same.

## 6.5а Утро после объятия

`Morning.cpp`, every route that reaches the hug: the next morning in the kitchen. The rain has stopped, the sun in the
east window (`docs/locations/mansion/README.md`: the kitchen window looks east). She is up first, the bell back on her choker
(at the hug it was off), two mugs. Something settled after «он мог стереть — не стёр», but she is still raw. Panel chain:
`morning_kitchen` is the place reference of the scene, every next frame takes it (or the frame before) as the first image.

### morning_kitchen_base
The first draw of `morning_kitchen` (art/base): the kitchen, the light, the cat and her pose are right, but she came out in a plain black dress without the choker. The edit below puts the uniform and the bell on.
- purpose: место и время до первого слова: утро после ночи слёз, дождь кончился, она одна с двумя кружками, колокольчик снова на ней
- has: cat bell mug
- gen: ref, 1216x832
- world: house
- time: morning
- refs: docs/locations/mansion/kitchen.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. {STYLE} The mansion kitchen of the first image with the same camera and layout: the long wooden table in the middle, the small-paned window on the far wall, the black range and the copper hood on the right, the sink under the windows on the left, dried herbs hanging from the beams. Early morning: the rain has stopped, soft golden morning sun pours through the far window across the table, a few raindrops still glitter on the glass; calm, quiet, clean light. At the table sits the catgirl of the second and third images ({KUNI}), alone, on the near-left side of the table, seen in three-quarter view, both hands around a steaming white mug; a second steaming white mug stands across the table from her at the empty place on the right, waiting for someone, a small white teapot between them. Her eyes are a little red and puffy from crying the night before, but her face is calm and soft, tired, ears relaxed, the tail curled on the bench. The golden bell is on her black choker. The Bengal cat of the fourth image lies curled on the sunny sill of the far window, eyes half shut. The table is clear: no flour, no bowls, no bag, only the two mugs and the teapot. {HANDS} {NOTEXT}
- avoid: 0.25 0.30 0.20 0.30
- kuni: 0.35 0.45

### morning_kitchen
- purpose: место и время до первого слова: утро после ночи слёз, дождь кончился, она одна с двумя кружками, колокольчик снова на ней
- has: cat bell mug
- gen: edit morning_kitchen_base
- world: house
- time: morning
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Keep the kitchen, the morning sun, the cat on the sill, the table with the teapot and the two mugs, her pose, her face and her hair exactly as they are. Change only her clothes and her neck: she now wears EXACTLY the maid uniform of the second image: a black maid dress with SHORT puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs, a white frilled apron over it, a white frilled maid headband between her cat ears, black stockings; and the black choker with the small golden bell of the third image at her throat, the bell clearly visible and catching the sun. {HANDS} {NOTEXT}
- avoid: 0.27 0.35 0.14 0.17; 0.46 0.49 0.10 0.09
- kuni: 0.34 0.43

### morning_kitchen_pink
- gen: edit morning_kitchen
- world: house
- time: morning
- has: cat bell mug
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail and ears stay blue. Everything else stays exactly the same.
- avoid: 0.27 0.35 0.14 0.17; 0.46 0.49 0.10 0.09
- kuni: 0.34 0.43

### morning_papik
- purpose: он спустился сонный, «Доброе.»: тот же утренний свет кухни
- gen: ref, 832x1216
- world: house
- time: morning
- refs: morning_kitchen docs/characters/owner/papik-dream-full.png docs/characters/owner/papik-dream-face.png
- prompt: New panel for the same anime manga, the same mansion kitchen and the same golden morning sun as the first image. The man of the second and third images ({PAPIK}) has just come down and stands in the kitchen doorway, one shoulder against the door frame, sleepy: the hair a little messed up on top, eyes half open, rubbing the back of his neck with one hand, a faint soft look toward someone sitting at the table out of the frame on the left. Medium shot from the waist up, his face lit by the morning sun, the kitchen behind him. {HANDS} {NOTEXT}
- avoid: 0.50 0.15 0.26 0.22
- papik: 0.63 0.27
- has: cat


### morning_tea
- purpose: «привет. выспался?»: она поднимает на него глаза над кружкой, ещё заплаканная, но тише
- needs: morning_kitchen
- gen: ref, 832x1216
- world: house
- time: morning
- has: bell mug
- refs: morning_kitchen docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga, the same mansion kitchen and the same golden morning sun as the first image. A medium close-up of the same catgirl ({KUNI}), the girl of the second and third images, sitting at the wooden table, seen from the doorway: she holds the steaming white mug with both hands at her chest and looks up at the viewer over it; her eyes are still slightly red and puffy from last night's crying, but a tiny shy tired smile, ears half up. The golden bell on her black choker catches the sun. The sunny window behind her, softly blurred. Only what is in the first image, nothing new. {HANDS} {NOTEXT}
- avoid: 0.30 0.24 0.40 0.30; 0.38 0.52 0.25 0.16
- kuni: 0.50 0.38

### morning_tea_pink
- gen: edit morning_tea
- world: house
- time: morning
- has: bell mug
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail and ears stay blue. Everything else stays exactly the same.
- avoid: 0.30 0.24 0.40 0.30; 0.38 0.52 0.25 0.16
- kuni: 0.50 0.38

### morning_tea_down
- purpose: «…ты как?» — «нормально. вчерашнее… не бери в голову»: она смотрит в кружку, не на него
- needs: morning_kitchen
- gen: edit morning_tea
- world: house
- time: morning
- has: bell mug
- prompt: {EDIT_STYLE} The same girl, the same mug, the same kitchen and morning sun. Change only her face and shoulders: she looks down into her mug, avoiding the viewer's eyes, one shoulder raised a little in a small shrug, the tiny smile gone, lips pressed together, ears slightly lowered. {HANDS} {NOTEXT}
- avoid: 0.30 0.24 0.40 0.30; 0.38 0.52 0.25 0.16
- kuni: 0.50 0.38

### morning_tea_down_pink
- gen: edit morning_tea_down
- world: house
- time: morning
- has: bell mug
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail and ears stay blue. Everything else stays exactly the same.
- avoid: 0.30 0.24 0.40 0.30; 0.38 0.52 0.25 0.16
- kuni: 0.50 0.38

### morning_look
- purpose: «не жалей меня, я сама справлюсь.»: граница, которую она ставит сама; взгляд прямо на него
- needs: morning_kitchen
- gen: edit morning_tea
- world: house
- time: morning
- has: bell mug
- prompt: {EDIT_STYLE} The same girl, the same mug, the same kitchen and morning sun. Change only her face: she lifts her chin and looks straight at the viewer, firm and steady, brows slightly drawn together, the mouth a small stubborn line, no smile; the eyes still a little puffy but dry, ears up. {HANDS} {NOTEXT}
- avoid: 0.30 0.24 0.40 0.30; 0.38 0.52 0.25 0.16
- kuni: 0.50 0.38

### morning_look_pink
- gen: edit morning_look
- world: house
- time: morning
- has: bell mug
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail and ears stay blue. Everything else stays exactly the same.
- avoid: 0.30 0.24 0.40 0.30; 0.38 0.52 0.25 0.16
- kuni: 0.50 0.38

### morning_mug
- purpose: немой конец утра: вторую кружку она налила до того, как он спустился, и двигает ему
- needs: morning_kitchen
- has: mug
- gen: ref, 1216x832
- world: house
- time: morning
- hair: hidden
- refs: morning_kitchen docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga, the same wooden kitchen table and the same golden morning sun as the first image. A close-up of the tabletop: her small slender hand (bare pale forearm, no sleeve in the frame, short neat nails) slides the second steaming white mug of the first image across the table toward his larger hand coming in from the right edge (a rolled-up black shirt sleeve, a very thin gold chain bracelet on the wrist); their fingers do not touch. Steam curls up in the sunlight, a few crumbs of sun on the wood. Only the two hands and the mug, no faces. {HANDS} {NOTEXT}

## 6.5в Ночь перед его дверью: ей не спится

`Sleepless.cpp` (автор 2026-12-14): перед «Ночью, когда она пришла сама» — та же ночь глазами Куни. Она лежит у себя в
комнате в его чёрной рубашке и не может уснуть, замечает, что внизу мокро и покалывает (читатель должен понять сам,
какое это состояние: в тексте только ощущения, без названия), и решает встать и идти к нему. Комната и кровать — от
**канону комнаты `04_crisis/03_delta/delta_room`** (автор 2026-12-14; копия —
`docs/locations/mansion/kuni_room_night.webp`, план в `docs/locations/mansion/README.md`): оба общих плана — прямые
правки него той же камерой, крупные планы — от него с теми же вещами; коридор — от `night_door_shut`. Кадры от
`pillow_laugh` и `phone_bed` (другая кровать, коричневое дерево) автор отклонил за ошибки в пространстве. Везде розовые кончики (`#ff7fb0`), с чокером и колокольчиком: эта ночь бывает только при
`Moment::KUNI_KEPT_PINK_HAIR`. Кадры нарисованы сразу розовыми и лежат парами (автор 2026-12-20): `<id>_pink` — исходный файл,
его и показывает игра, `<id>` — синяя база, перекраска кончиков на месте (`tools/art/pink_tips.py --blue`, пометка `- hair: pink`
на двойнике); синюю видят только песочницы и дампы без розового. Мысли — настоящей Куни (ask_plot_coauthor_kuni, 2026-12-14,
её вариант А). Эротики в кадре нет (MECHANICS §7): тело говорит само, камера целомудренная.

### night_awake
6.5в, первая панель: общий план её комнаты — канон `04_crisis/03_delta/delta_room` (автор 2026-12-14: закрепить его как канон
комнаты Куни, копия — `docs/locations/mansion/kuni_room_night.webp`), та же камера от двери. Она лежит в своей кровати в его
рубашке с открытыми глазами — «не спится». Шкаф закрыт: с открытой дверцей (как в `delta_room`) она закрывает кровать.
Первый дубль был построен от `01_meeting/06_interlude2/pillow_laugh` (другая кровать, коричневое дерево) — отклонён автором
за ошибки в пространстве.
- purpose: место, время и состояние до первого слова: её комната, ночь, она одна в кровати и не спит
- gen: edit night_awake_pink
- frozen: синяя база: кончики перекрашены на месте из исходного кадра `night_awake_pink` (tools/art/pink_tips.py --blue --strand 0.71 0.64 0.74 0.675, 2026-12-20); не перегенерировать
- time: night
- world: house
- shows: общий план её комнаты с той же камеры; она лежит на спине в его чёрной рубашке, глаза открыты в потолок; свеча горит
- avoid: 0.585 0.52 0.10 0.16; 0.49 0.56 0.06 0.10
- kuni: 0.655 0.575
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long hair: where the ends are pink, they are now light sky-blue instead of pink, the blue of the ends in `night_hover`. Everything else stays exactly the same, pixel for pixel. No text.

### night_awake_pink
Исходный кадр `night_awake`: нарисован сразу с розовыми кончиками (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`) и лежал в игре как `night_awake` до 2026-12-20. Синяя база — перекраска кончиков из него на месте (`tools/art/pink_tips.py --blue`), её видят только песочницы и дампы без розового.
- purpose: место, время и состояние до первого слова: её комната, ночь, она одна в кровати и не спит
- gen: edit 04_crisis/03_delta/delta_room
- time: night
- world: house
- hair: pink
- refs: docs/characters/kuni/kuni-face.png night_neck_pink
- shows: общий план её комнаты с той же камеры; она лежит на спине в его чёрной рубашке, глаза открыты в потолок; свеча горит
- avoid: 0.585 0.52 0.10 0.16; 0.49 0.56 0.06 0.10
- kuni: 0.655 0.575
- prompt: {EDIT_STYLE} The first image is the base: keep the whole room exactly as it is: the same camera by the door, the two tall windows at the back with their cream curtains, the small desk at the left, the light-wood bedside table with the lit candle between the windows, the narrow bed with its dark iron frame and ball finials, white pillow, white sheet and pale blue blanket, the tall light-wood wardrobe at the right, the dark blue night in the windows and the warm candlelight. Change only this: the wardrobe door is CLOSED, no mirror and no dresses visible; the standing girl is gone, and there is no thought cloud. In the bed lies the same petite catgirl as in the third image (an oversized black men's button-up shirt buttoned up to the collar right under her black choker with the small golden bell, the sleeves past her wrists; long dark navy-blue hair with BRIGHT PINK ends #ff7fb0, only the last third of the strands; blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, the long blue cat tail), her face exactly as in the second image, small in the bed and in the room: she lies on her back under the pale blue blanket up to her chest, her head on the white pillow at the head of the bed under the right window, her hair spread on the pillow, her face turned up, her eyes open and staring at the ceiling: sleepless, tired, a small flat frown, mouth closed; her ears lie flat and still, her tail rests on the blanket; her hands rest on the blanket over her chest. SCALE: the bed keeps exactly its size and place, exactly its narrow width; she is small in it and takes no more than its width, exactly as the camera and the bed are. Exactly one person. Nothing suggestive. {HANDS} {NOTEXT}

### night_eyes
6.5в, крупнее: её лицо на белой подушке, глаза открыты — «не спится». Та же комната с восточного бока кровати (с той же оси,
что общий план, поднятые колени закрыли бы лицо), всё по канону `delta_room`: тёмная железная рама с шарами, белое бельё,
бледно-голубое одеяло, тумбочка со свечой у изголовья слева, бледно-голубые полосатые обои с белым фризом.
- purpose: бессонница крупным планом: глаза открыты и смотрят в потолок, пауза перед первой мыслью
- needs: night_awake
- gen: edit night_eyes_pink
- frozen: синяя база: кончики перекрашены на месте из исходного кадра `night_eyes_pink` (tools/art/pink_tips.py --blue, 2026-12-20); не перегенерировать
- time: night
- world: house
- phone: none
- shows: её лицо крупно на белой подушке, глаза открыты; железное изголовье
- avoid: 0.20 0.32 0.28 0.32; 0.0 0.50 0.08 0.22
- kuni: 0.35 0.46
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long hair: where the ends are pink, they are now light sky-blue instead of pink, the blue of the ends in `night_hover`. Everything else stays exactly the same, pixel for pixel. No text.

### night_eyes_pink
Исходный кадр `night_eyes`: нарисован сразу с розовыми кончиками (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`) и лежал в игре как `night_eyes` до 2026-12-20. Синяя база — перекраска кончиков из него на месте (`tools/art/pink_tips.py --blue`), её видят только песочницы и дампы без розового.
- purpose: бессонница крупным планом: глаза открыты и смотрят в потолок, пауза перед первой мыслью
- needs: night_awake
- gen: ref, 1216x832
- time: night
- world: house
- hair: pink
- refs: night_awake_pink docs/characters/kuni/kuni-face.png night_neck_pink
- phone: none
- shows: её лицо крупно на белой подушке, глаза открыты; железное изголовье
- avoid: 0.20 0.32 0.28 0.32; 0.0 0.50 0.08 0.22
- kuni: 0.35 0.46
- prompt: New panel for the same anime manga. {STYLE} The same small bedroom at night as in the first image, the same furniture and the same warm candlelight, seen from the EAST side of the bed: the camera stands close to the bed at the height of the pillow and looks straight across the bed at the west wall, so the head of the bed is at the LEFT of the picture, under the window with its cream curtains, with the small light-wood bedside table and its lit candle just left of the head of the bed, and the bed runs to the right; behind the bed the pale blue-grey striped wallpaper with its white wainscot. In the left half of the picture lies the same petite catgirl as in the third image (an oversized black men's button-up shirt buttoned up to the collar right under her black choker with the small golden bell, the sleeves past her wrists; long dark navy-blue hair with BRIGHT PINK ends #ff7fb0, only the last third of the strands; blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, the long blue cat tail), her face exactly as in the second image, on her back: her head on the white pillow, the dark iron headboard with its ball finials behind her head, her long hair spread on the pillow, her face turned up, her eyes WIDE OPEN and staring at the ceiling: sleepless, tired, a small flat frown, mouth closed, no blush, no sweat drop; her ears lie flat and still. The pale blue blanket covers her from the waist down, her tail lies still on it, her hands rest on the blanket over her chest. No phone, no screen glow, no motion lines. Exactly one person. Nothing suggestive. {HANDS} {NOTEXT}

### night_belly
6.5в: «внизу мокро. и покалывает.» — её ладонь низко на животе поверх рубашки, колени приподняты под одеялом; над низом живота
короткие штрихи покалывания (манпа в арте, не `fx()`). Тот же бок кровати, что `night_eyes`, камера ближе к поясу; бельё и
рама по канону `delta_room`.
- purpose: стимул: с телом что-то не то — рука сама легла на живот, и там покалывает; она смотрит на руку
- needs: night_eyes
- gen: edit night_belly_pink
- frozen: синяя база: кончики перекрашены на месте из исходного кадра `night_belly_pink` (tools/art/pink_tips.py --blue, 2026-12-20); не перегенерировать
- time: night
- world: house
- phone: none
- shows: её рука низко на животе поверх рубашки; штрихи покалывания; она смотрит на руку
- avoid: 0.10 0.18 0.30 0.46; 0.58 0.46 0.24 0.28
- kuni: 0.30 0.46
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long hair: where the ends are pink, they are now light sky-blue instead of pink, the blue of the ends in `night_hover`. Everything else stays exactly the same, pixel for pixel. No text.

### night_belly_pink
Исходный кадр `night_belly`: нарисован сразу с розовыми кончиками (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`) и лежал в игре как `night_belly` до 2026-12-20. Синяя база — перекраска кончиков из него на месте (`tools/art/pink_tips.py --blue`), её видят только песочницы и дампы без розового.
- purpose: стимул: с телом что-то не то — рука сама легла на живот, и там покалывает; она смотрит на руку
- needs: night_eyes
- gen: ref, 1216x832
- time: night
- world: house
- hair: pink
- refs: night_eyes_pink docs/characters/kuni/kuni-face.png
- phone: none
- shows: её рука низко на животе поверх рубашки; штрихи покалывания; она смотрит на руку
- avoid: 0.10 0.18 0.30 0.46; 0.58 0.46 0.24 0.28
- kuni: 0.30 0.46
- prompt: New panel for the same anime manga. {STYLE} The same small bedroom at night as in the first image, from the same side of the bed and with the same warm candlelight, the camera a little closer and a little further along the bed towards her waist: the head of the bed with the white pillow and the dark iron headboard is still at the left, the pale blue-grey striped wallpaper with its white wainscot is behind the bed. In the bed lies the same petite catgirl as in the third image (an oversized black men's button-up shirt buttoned up to the collar right under her black choker with the small golden bell, the sleeves past her wrists; long dark navy-blue hair with BRIGHT PINK ends #ff7fb0, only the last third of the strands; blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, the long blue cat tail), her face exactly as in the second image, on her back: her head on the white pillow at the left, her knees raised under the pale blue blanket so that it tents over her legs at the right. Her right hand has come out from under the blanket and presses flat, low on her belly, over the black shirt. Right above her hand, over the shirt, a few tiny thin black manga strokes are drawn: short light tickle marks, like small static sparks, the feeling of a faint tingling. She has lifted her head a little and looks down at her own hand, puzzled and annoyed: brows drawn together, lips parted, no blush; her ears turn forward. The tip of her tail shows above the blanket at the right and flicks once, with two short manga motion lines. No phone, no screen glow. Exactly one person. Nothing suggestive. {HANDS} {NOTEXT}

### night_resolve
6.5в, крупно: «он не спит небось. пойду.» — она больше не смотрит на руки: взгляд вправо, к двери за кадром, лёгкий румянец.
Тот же бок кровати, что `night_belly`, ближе: лицо в левой половине кадра на белой подушке, справа свободная стена —
 туда встают мысли. Первый дубль был квадратным куском `night_belly` (лицо на весь кадр, баблам некуда).
- purpose: решение на лице: взгляд ушёл с рук к двери, румянец — она встала мыслью раньше, чем телом
- needs: night_belly
- gen: edit night_resolve_pink
- frozen: синяя база: кончики перекрашены на месте из исходного кадра `night_resolve_pink` (tools/art/pink_tips.py --blue, 2026-12-20); не перегенерировать
- time: night
- world: house
- shows: её лицо крупно в левой половине; взгляд вправо; румянец; справа пустая стена
- avoid: 0.09 0.15 0.36 0.52
- kuni: 0.33 0.50
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long hair: where the ends are pink, they are now light sky-blue instead of pink, the blue of the ends in `night_hover`. Everything else stays exactly the same, pixel for pixel. No text.

### night_resolve_pink
Исходный кадр `night_resolve`: нарисован сразу с розовыми кончиками (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`) и лежал в игре как `night_resolve` до 2026-12-20. Синяя база — перекраска кончиков из него на месте (`tools/art/pink_tips.py --blue`), её видят только песочницы и дампы без розового.
- purpose: решение на лице: взгляд ушёл с рук к двери, румянец — она встала мыслью раньше, чем телом
- needs: night_belly
- gen: ref, 1216x832
- time: night
- world: house
- hair: pink
- refs: night_belly_pink docs/characters/kuni/kuni-face.png
- shows: её лицо крупно в левой половине; взгляд вправо; румянец; справа пустая стена
- avoid: 0.09 0.15 0.36 0.52
- kuni: 0.33 0.50
- prompt: New panel for the same anime manga. {STYLE} Night, the same dim warm candlelight, the same bedroom and the same side of the bed as in the first image. A close-up of the same catgirl: she lies on her back, framed from the shoulders up, her head on the white pillow in the LEFT half of the picture, the dark iron headboard and the cream curtain just behind it at the left edge; she wears the same oversized black men's button-up shirt buttoned up under her black choker with the small golden bell, the sleeves past her wrists; her long dark navy-blue hair has BRIGHT PINK ends #ff7fb0 and lies spread on the pillow; her face exactly as in the second image. She no longer looks at her hands: her eyes have moved to the RIGHT of the picture, wide awake, towards the door off frame there; a faint warm blush on her cheeks; her lips pressed together, the frown gone, her brows a little lifted: she has decided. The right half of the picture, above the pale blue blanket at its bottom edge, is the free pale blue-grey striped wallpaper with its white wainscot, empty. Exactly one person. Nothing suggestive. {HANDS} {NOTEXT}

### night_wet
6.5в: «внизу мокро.» — крупно её пальцы в свете свечи: блестят, между пальцами тянется прозрачная нитка. Что выделения обильные
и прозрачные, говорит кадр, а не текст.
Синяя база (2026-12-21): у её шеи в кадре виден розовый кончик пряди — пометка `- hair: hidden` была неверной.
- purpose: она проверила рукой и видит: мокро, прозрачно, много — читатель понимает сам, слова в игре нет
- needs: night_belly
- gen: edit night_wet_pink
- frozen: синяя база: кончик пряди перекрашен на месте из исходного кадра `night_wet_pink` (tools/art/pink_tips.py --blue, 2026-12-21); не перегенерировать
- time: night
- world: house
- shows: её пальцы блестят, между пальцами прозрачная нитка; рукав его чёрной рубашки
- avoid: 0.20 0.19 0.32 0.60; 0.72 0.0 0.28 0.30
- kuni: 0.88 0.10
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long hair: where the ends are pink, they are now light sky-blue instead of pink, the blue of the ends in `night_hover`. Everything else stays exactly the same, pixel for pixel. No text.

### night_wet_pink
Исходный кадр `night_wet`: нарисован сразу с розовым кончиком пряди у её шеи (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`; реф — `night_belly_pink`) и лежал в игре как `night_wet` до 2026-12-21. Синяя база — перекраска кончика из него на месте (`tools/art/pink_tips.py --blue`), её видят только песочницы и дампы без розового.
- purpose: она проверила рукой и видит: мокро, прозрачно, много — читатель понимает сам, слова в игре нет
- needs: night_belly
- gen: ref, 1216x832
- time: night
- world: house
- hair: pink
- refs: night_belly_pink docs/characters/kuni/kuni-face.png
- shows: её пальцы блестят, между пальцами прозрачная нитка; рукав его чёрной рубашки
- avoid: 0.20 0.19 0.32 0.60; 0.72 0.0 0.28 0.30
- kuni: 0.88 0.10
- prompt: New panel for the same anime manga. {STYLE} Night, the same dim warm candlelight and the same bedroom as in the first image, softly out of focus: the pale blue-grey striped wallpaper of the wall behind the bed. A close-up of the same catgirl's small right hand held up in the candlelight in front of her: the long loose black sleeve of her oversized black shirt has slid down to her elbow, the cuff hanging loose; her slender fingers are spread a little and glisten, wet and glossy, coated with something clear and glassy, thick, like the clear white of a raw egg; a thin clear thread of it stretches between her index finger and her thumb. She looks at her own fingers, puzzled and a little alarmed: only the lower half of her face is in the frame at the top right edge, out of focus, her lips parted, a faint blush. Nothing else in the frame but the hand, the sleeve, that bit of her face and the dim warm background. Exactly one hand. {HANDS} {NOTEXT}

### night_sit_up
6.5в: «пойду.» — она сидит на краю кровати, босые ноги на полу, слушает: голова к двери. Тот же канон `delta_room`, та же камера,
шкаф закрыт. Первый дубль был правкой `01_meeting/03_list/phone_bed` (коричневая комната с дверью слева) — отклонён автором.
- purpose: решение показано действием: она встала, первый шаг дороги к его двери
- gen: edit night_sit_up_pink
- frozen: синяя база: кончики перекрашены на месте из исходного кадра `night_sit_up_pink` (tools/art/pink_tips.py --blue --strand 0.715 0.644 0.737 0.672, 2026-12-20); не перегенерировать
- time: night
- world: house
- shows: она сидит на краю своей кровати, босые ноги на полу, голова к двери; той же камерой, что общий план
- avoid: 0.635 0.325 0.13 0.26; 0.55 0.60 0.12 0.34; 0.49 0.56 0.06 0.10
- kuni: 0.665 0.44
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long hair: where the ends are pink, they are now light sky-blue instead of pink, the blue of the ends in `night_hover`. Everything else stays exactly the same, pixel for pixel. No text.

### night_sit_up_pink
Исходный кадр `night_sit_up`: нарисован сразу с розовыми кончиками (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`) и лежал в игре как `night_sit_up` до 2026-12-20. Синяя база — перекраска кончиков из него на месте (`tools/art/pink_tips.py --blue`), её видят только песочницы и дампы без розового.
- purpose: решение показано действием: она встала, первый шаг дороги к его двери
- gen: edit 04_crisis/03_delta/delta_room
- time: night
- world: house
- hair: pink
- refs: docs/characters/kuni/kuni-face.png night_neck_pink
- shows: она сидит на краю своей кровати, босые ноги на полу, голова к двери; той же камерой, что общий план
- avoid: 0.635 0.325 0.13 0.26; 0.55 0.60 0.12 0.34; 0.49 0.56 0.06 0.10
- kuni: 0.665 0.44
- prompt: {EDIT_STYLE} The first image is the base: keep the whole room exactly as it is: the same camera by the door, the two tall windows at the back with their cream curtains, the small desk at the left, the light-wood bedside table with the lit candle between the windows, the narrow bed with its dark iron frame and ball finials, white pillow, white sheet and pale blue blanket, the tall light-wood wardrobe at the right, the dark blue night in the windows and the warm candlelight. Change only this: the wardrobe door is CLOSED, no mirror and no dresses visible; the standing girl is gone, and there is no thought cloud. The same petite catgirl as in the third image (an oversized black men's button-up shirt buttoned up to the collar right under her black choker with the small golden bell, the sleeves past her wrists; long dark navy-blue hair with BRIGHT PINK ends #ff7fb0, only the last third of the strands; blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, the long blue cat tail), her face exactly as in the second image now sits awake on the near long side of her bed, close to its foot: the pale blue blanket pushed aside and the white sheet rumpled behind her; she sits sideways to the viewer, her legs down on the near side of the bed, her bare feet on the parquet, her knees together, her hands on her knees, her head turned towards the door by the camera, listening, a serious face, lips closed; her long blue tail hangs down behind her legs. SCALE: the bed keeps exactly its size and place; she is a petite girl to scale with the bed, the table and the room. Exactly one person. Nothing suggestive. {HANDS} {NOTEXT}

### night_corridor
6.5в, последняя панель: она идёт по тёмному коридору к его двери, под ней полоска света; кот сидит спиной и не оборачивается.
Его дверь — ближняя слева (план коридора в `docs/locations/mansion/README.md`), её комната в дальнем конце: она идёт на нас.
Первый дубль был «от нас», вглубь коридора — мимо двери. Правка `night_door_shut` (эта же дверь закрывается в конце ночи).
- purpose: причина в кадре: у него под дверью свет — «он не спит небось»; она идёт на этот свет
- gen: edit night_corridor_pink
- frozen: синяя база: кончики перекрашены на месте из исходного кадра `night_corridor_pink` (tools/art/pink_tips.py --blue, 2026-12-20); не перегенерировать
- time: night
- world: house
- has: cat
- shows: она идёт по коридору к двери, под которой полоска света; кот сидит спиной
- avoid: 0.52 0.36 0.14 0.40; 0.36 0.58 0.24 0.26
- kuni: 0.58 0.42
- cat: 0.50 0.75
- cat: 0.50 0.75
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long hair: where the ends are pink, they are now light sky-blue instead of pink, the blue of the ends in `night_hover`. Everything else stays exactly the same, pixel for pixel. No text.

### night_corridor_pink
Исходный кадр `night_corridor`: нарисован сразу с розовыми кончиками (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`) и лежал в игре как `night_corridor` до 2026-12-20. Синяя база — перекраска кончиков из него на месте (`tools/art/pink_tips.py --blue`), её видят только песочницы и дампы без розового.
- purpose: причина в кадре: у него под дверью свет — «он не спит небось»; она идёт на этот свет
- gen: edit night_door_shut
- time: night
- world: house
- hair: pink
- has: cat
- refs: night_door_pink
- shows: она идёт по коридору к двери, под которой полоска света; кот сидит спиной
- avoid: 0.52 0.36 0.14 0.40; 0.36 0.58 0.24 0.26
- kuni: 0.58 0.42
- cat: 0.50 0.75
- cat: 0.50 0.75
- prompt: {EDIT_STYLE} Keep the dark corridor at night, its doors, the long carpet runner, the cold moonlight, the thin line of warm light under the second door on the left and the Bengal cat sitting on the carpet with its back to us exactly as they are. Add exactly one person: the petite catgirl of the second image, seen from the FRONT, small in the frame, on the carpet runner in the middle of the corridor a step behind the cat, walking towards the viewer; both her arms hang relaxed at her sides, her hands hidden in the long sleeves; her head is turned to her right, in profile towards that lit door on the left of the picture, and her eyes are on that door. She is exactly as in the second image: the same oversized black men's button-up shirt that reaches the middle of her thighs, bare legs, barefoot, long dark navy-blue hair with BRIGHT PINK ends, blue cat ears, her long blue tail behind her; her face as in the second image, serious, lips closed. The cat does not turn around. Nobody else in the picture. {HANDS} {NOTEXT}

## 6.6 Ночь, когда она пришла сама

Романтическая лестница, ступень 7 (EDITS «Романтическая ветка»): после «Объятия», если она сама решила (розовые кончики, `Moment::KUNI_KEPT_PINK_HAIR`), он ей не «папа» (`papikPerceivesKuniAsDaughter` низкий) и он подъёбывал в ответ.

Автор 2026-12-14: сцена расширяется. Почти всё — от первого лица Папика: он сидит на кровати с ноутом, она приходит в
ночном — его чёрная рубашка (`docs/characters/kuni/README.md`, «Одежда по сценам»: ночью — рубашка), хвост выходит
из-под подола, попа прикрыта рубашкой. В его кадрах от человека видна только правая рука с золотым браслетом. Эта часть
(до «мурчит») цензурна, отдельной логики цензуры не нужно; эротики в кадре по-прежнему нет (MECHANICS §7), явное
продолжение пишет автор. Везде розовые кончики волос (`#ff7fb0`), с чокером и колокольчиком: кадры нарисованы сразу розовыми
и лежат парами, как в 6.5в (`<id>_pink` — исходный файл, `<id>` — синяя база, перекраска на месте). Исключение — `night_hover` и
`night_kiss`: они выбраны автором синими, розовый двойник перекрашен из них в обратную сторону.
Кадры с засосами (`night_before_hickey`, `night_giving_hickey`) нарисованы автором вручную: у `night_giving_hickey` розовый
двойник — эдит Gemini, только цвет волос; у `night_before_hickey` светлые кончики у лица перекрашены на месте.

Первые кадры ночи (`night_door`, `night_hand`, `night_bell`) были нарисованы в форме горничной; переодеты в рубашку
правками ниже, прежние файлы — `*_maid` в `art/base/04_crisis/01_crisis/`.

### night_laptop
6.6 «Ночь», первая панель: ночь, он один на кровати с ноутом и работает, пока она не пришла (автор 2026-12-14). Та же
камера, что `bedroom_dark` (канон кровати), он в своей чёрной рубашке — на ней лежит её ладонь двумя страницами позже.
- purpose: место и время до первого слова и кто где: его спальня, ночь, он один на кровати с ноутом
- gen: edit bedroom_dark
- time: night
- world: house
- refs: crisis_night docs/characters/owner/papik-dream-full.png docs/characters/owner/papik-dream-face.png night_door_maid
- shows: он сидит на кровати с ноутбуком, ночь, один
- avoid: 0.125 0.40 0.11 0.16
- papik: 0.175 0.49
- prompt: {EDIT_STYLE} Keep the bedroom, the four-poster DOUBLE bed, the two dark rainy windows, the leather armchair, the writing desk, the camera and the deep blue night exactly as they are. Change only the man, the laptop and one lamp. The man no longer sleeps: he sits up in bed against the headboard, turned three-quarters to the viewer, an open laptop on his knees over the burgundy blanket, his hands on its keyboard, his eyes on the screen, tired and focused. He is exactly the man of the third and fourth images: the same face, dark chestnut-brown hair with the undercut, brown eyes, a black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, a thin plain gold chain at his neck. The laptop is exactly the one in the second image (a plain silver-grey notebook), its screen completely blank, plain flat pale grey-blue; its cold glow lights his face and hands. On the writing desk under the right window stands the same small lit table lamp as in the fifth image, a low warm light. The door stays closed; exactly one person in the picture. SCALE: the bed stays the wide DOUBLE bed of the base image, exactly its size and place; the man keeps exactly his size in it. {HANDS} {NOTEXT}

### night_door_maid
The first draw of `night_door` (2026-12-05): Kuni at his door in the maid dress. At night she is in his shirt (`docs/characters/kuni/README.md`), so the frame is re-dressed below; this is its base.
- gen: ref, 1216x832
- time: night
- world: house
- refs: docs/locations/mansion/bedroom_bed.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} The bedroom from the first image seen from inside, at night, lit only by a dim warm lamp: the big double bed on the left side of the frame, the open door on the right. In the open doorway stands the petite catgirl from the second and third images ({KUNI}, black maid dress with SHORT PUFFED BLACK SLEEVES trimmed with a white frill at the shoulder, bare forearms, no cuffs, white frilled apron, black choker with a small golden bell), her long navy-blue hair now with BRIGHT PINK ends (#ff7fb0, only the hair tips, her tail and ears stay blue), one hand resting on the door frame, her blue eyes looking straight ahead into the room, serious and calm, a small unsure but decided smile, the corridor light behind her. Nobody else is in the frame. Nothing suggestive. {HANDS} {NOTEXT}
- shows: она стоит в дверях его спальни, одна рука на косяке
- avoid: 0.80 0.30 0.12 0.18
- kuni: 0.86 0.40

### night_door
6.6, от первого лица: он на кровати, она стоит в дверях его спальни в его чёрной рубашке. Переодета из формы (2026-12-14), основа — `night_door_maid`.
- purpose: она пришла: его спальня с кровати, ночь, она в дверях в его рубашке, хвост из-под подола
- gen: edit night_door_pink
- frozen: синяя база: кончики перекрашены на месте из исходного кадра `night_door_pink` (tools/art/pink_tips.py --blue --salmon 0.885 0.43 0.925 0.55 --salmon 0.77 0.48 0.81 0.60, 2026-12-20); не перегенерировать
- time: night
- world: house
- shows: она ночью стоит в дверях в его чёрной рубашке; хвост выходит из-под подола; рука на косяке
- avoid: 0.80 0.29 0.10 0.20
- kuni: 0.847 0.40
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long hair: where the ends are pink, they are now light sky-blue instead of pink, the blue of the ends in `night_hover`. Everything else stays exactly the same, pixel for pixel. No text.

### night_door_pink
Исходный кадр `night_door`: нарисован сразу с розовыми кончиками (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`) и лежал в игре как `night_door` до 2026-12-20. Синяя база — перекраска кончиков из него на месте (`tools/art/pink_tips.py --blue`), её видят только песочницы и дампы без розового.
- purpose: она пришла: его спальня с кровати, ночь, она в дверях в его рубашке, хвост из-под подола
- gen: edit night_door_maid
- time: night
- world: house
- hair: pink
- refs: docs/characters/kuni/kuni-shirt.png
- shows: она ночью стоит в дверях в его чёрной рубашке; хвост выходит из-под подола; рука на косяке
- avoid: 0.80 0.29 0.10 0.20
- kuni: 0.847 0.40
- prompt: {EDIT_STYLE} Change ONLY the girl's clothes, shoes and tail. She is dressed for the night exactly as in the second reference image: an oversized black men's button-up shirt, buttoned up to the collar right under her black choker, far too big for her, the sleeves past her wrists, the hem down to her mid-thigh; no apron, no headband, no maid dress, no stockings; barefoot. Her long blue cat tail comes out from under the hem at the back and curves up behind her. Keep everything else exactly: her pose with one hand on the door frame, her face, her blue eyes looking into the room, her long navy-blue hair with the bright pink ends, her cat ears, the black choker with the small golden bell, the bedroom, the open door, the corridor light and the lamp. Nothing suggestive. {HANDS} {NOTEXT}

### night_door_close_e1
6.6, от первого лица, ближе: она в дверях по пояс, в его рубашке — «чеши давай» / «Бля, Куня, я работаю.»
- purpose: её просьба: она стоит в его дверях в его рубашке и смотрит на него; его ответ — с нижнего края, он камера
- needs: night_door
- gen: ref, 1216x832
- time: night
- world: house
- refs: night_door_pink docs/characters/kuni/kuni-face.png
- shows: Куня стоит в дверях в его чёрной рубашке, смотрит на него
- avoid: 0.50 0.08 0.30 0.34
- kuni: 0.65 0.26
- prompt: New panel for the same anime manga. {STYLE} Night in the dark bedroom of the first image, seen from the bed: a medium shot of its open door. The same room, the same low warm table lamp and the same warm corridor light behind the open door. In the open doorway stands the same catgirl as in the first image (long dark navy-blue hair with bright pink ends #ff7fb0, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, the black choker with the small golden bell, the long blue cat tail), framed from the knees up, turned to the viewer, one shoulder against the door frame, her hands tucked into the long sleeves in front of her, her head tilted a little, a small playful expectant smile with the tip of her small fang, ears up, her tail curled up behind her. She wears the same oversized black men's button-up shirt as in the first image, buttoned up to the collar right under the choker, the sleeves past her wrists, the hem down to her mid-thigh. Her face exactly as in the second image, in the right half of the picture and free. Exactly one person in the picture. Nothing suggestive. {HANDS} {NOTEXT}

### night_door_close
Быстрая правка (2026-12-14): the open door leaf has exactly ONE brass handle; remove the second, smaller brass handle to the left of it, leaving only the plain white panelled door leaf there
- purpose: её просьба: она стоит в его дверях в его рубашке и смотрит на него; его ответ — с нижнего края, он камера
- time: night
- world: house
- shows: Куня стоит в дверях в его чёрной рубашке, смотрит на него
- avoid: 0.71 0.10 0.16 0.35
- kuni: 0.79 0.30
- gen: edit night_door_close_pink
- frozen: синяя база: кончики перекрашены на месте из исходного кадра `night_door_close_pink` (tools/art/pink_tips.py --blue --keep 0.675 0.20 0.735 0.285 --keep 0.775 0.13 0.83 0.235 --salmon 0.65 0.44 0.70 0.57, 2026-12-20); не перегенерировать
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long hair: where the ends are pink, they are now light sky-blue instead of pink, the blue of the ends in `night_hover`. Everything else stays exactly the same, pixel for pixel. No text.

### night_door_close_pink
Исходный кадр `night_door_close`: нарисован сразу с розовыми кончиками (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`) и лежал в игре как `night_door_close` до 2026-12-20. Синяя база — перекраска кончиков из него на месте (`tools/art/pink_tips.py --blue`), её видят только песочницы и дампы без розового.
- purpose: её просьба: она стоит в его дверях в его рубашке и смотрит на него; его ответ — с нижнего края, он камера
- time: night
- world: house
- hair: pink
- shows: Куня стоит в дверях в его чёрной рубашке, смотрит на него
- avoid: 0.71 0.10 0.16 0.35
- kuni: 0.79 0.30
- gen: edit night_door_close_e1
- prompt: {QUICK_EDIT} the open door leaf has exactly ONE brass handle; remove the second, smaller brass handle to the left of it, leaving only the plain white panelled door leaf there

### night_door_beg
6.6, от первого лица, вплотную: она подошла ближе и стоит перед ним — «я серьёзно. работа подождёт» / «Ладно.»
- purpose: она не уходит: спокойная, в упор; его сдача — ниже и левее
- needs: night_door_close
- gen: edit night_door_beg_pink
- frozen: синяя база: кончики перекрашены на месте из исходного кадра `night_door_beg_pink` (tools/art/pink_tips.py --blue --keep 0.25 0.27 0.385 0.385 --keep 0.49 0.08 0.615 0.335, 2026-12-20); не перегенерировать
- time: night
- world: house
- shows: Куня стоит в дверях в его чёрной рубашке, смотрит на него
- avoid: 0.26 0.05 0.38 0.70
- kuni: 0.49 0.56
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long hair: where the ends are pink, they are now light sky-blue instead of pink, the blue of the ends in `night_hover`. Everything else stays exactly the same, pixel for pixel. No text.

### night_door_beg_pink
Исходный кадр `night_door_beg`: нарисован сразу с розовыми кончиками (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`) и лежал в игре как `night_door_beg` до 2026-12-20. Синяя база — перекраска кончиков из него на месте (`tools/art/pink_tips.py --blue`), её видят только песочницы и дампы без розового.
- purpose: она не уходит: спокойная, в упор; его сдача — ниже и левее
- needs: night_door_close
- gen: closeup night_door_close_pink 0.56 0.10 0.44 0.37
- time: night
- world: house
- hair: pink
- shows: Куня стоит в дверях в его чёрной рубашке, смотрит на него
- avoid: 0.26 0.05 0.38 0.70
- kuni: 0.49 0.56
- prompt: In this piece: the same catgirl in the same doorway, the same warm corridor light and the same dark room. She has come a step closer and looks straight at the viewer, calm and sure, her lips slightly parted as she speaks, a faint blush, her ears a little to the sides; her hands stay tucked in the long sleeves of her black shirt in front of her. Only what is in the first image, nothing new. {HANDS} {NOTEXT}

### night_climb
6.6, от первого лица: «ладно.» — она залезает к нему на кровать.
- purpose: она уже на его кровати и идёт к нему на четвереньках; за ней открыта дверь
- gen: edit night_climb_pink
- frozen: синяя база: кончики перекрашены на месте из исходного кадра `night_climb_pink` (tools/art/pink_tips.py --blue, 2026-12-20); не перегенерировать
- time: night
- world: house
- shows: Куня на его кровати на четвереньках, смотрит на него
- avoid: 0.33 0.15 0.31 0.24
- kuni: 0.48 0.28
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long hair: where the ends are pink, they are now light sky-blue instead of pink, the blue of the ends in `night_hover`. Everything else stays exactly the same, pixel for pixel. No text.

### night_climb_pink
Исходный кадр `night_climb`: нарисован сразу с розовыми кончиками (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`) и лежал в игре как `night_climb` до 2026-12-20. Синяя база — перекраска кончиков из него на месте (`tools/art/pink_tips.py --blue`), её видят только песочницы и дампы без розового.
- purpose: она уже на его кровати и идёт к нему на четвереньках; за ней открыта дверь
- gen: ref, 832x1216
- time: night
- world: house
- hair: pink
- refs: night_door_pink docs/locations/mansion/bedroom_bed.webp docs/locations/mansion/bedroom_bed_pov.webp docs/characters/kuni/kuni-face.png
- shows: Куня на его кровати на четвереньках, смотрит на него
- avoid: 0.33 0.15 0.31 0.24
- kuni: 0.48 0.28
- prompt: New panel for the same anime manga. {STYLE} Night, the same dark bedroom and the same low warm table lamp as in the first image. Seen from the head of the big four-poster double bed of the second image, from the eyes of someone sitting up in it: the mattress with its white sheet and the burgundy blanket fills the lower half of the picture. On the bed, a short way from the viewer, the same catgirl as in the first image (long dark navy-blue hair with bright pink ends #ff7fb0, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, the black choker with the small golden bell, the long blue cat tail) is on all fours on the mattress and comes closer to the viewer, both hands on the sheet, her face turned up to the viewer, ears forward, a small happy smile. She wears the same oversized black men's button-up shirt as in the first image, buttoned up to the collar right under the choker, the sleeves past her wrists, the hem down to her mid-thigh; her long blue tail comes out from under the hem and is raised behind her. Her face exactly as in the third image. At the top of the picture, behind her, the open door of the room with the warm corridor light. Exactly one person in the picture, seen from the front. Nothing suggestive. {HANDS} {NOTEXT}

### night_neck
6.6, от первого лица: она села вплотную и подставляет шею. Синяя база (2026-12-20): эдит Gemini розового кадра `night_neck_pink`, меняет только цвет волос; перекраска кончиков на месте (`tools/art/pink_tips.py --blue`) забракована автором: фиолетовый переход на кончиках. Эдит спрошен в 2K, как рисован исходник (generate.py зовёт эдиты в 1K: выходит мягче исходника).
- purpose: она сама подставила шею и ждёт: голова набок, подбородок поднят, глаза полузакрыты
- needs: night_climb
- gen: edit night_neck_pink
- time: night
- world: house
- shows: Куня на его кровати, голова набок, шея подставлена
- avoid: 0.42 0.06 0.45 0.34
- kuni: 0.57 0.27
- prompt: {QUICK_EDIT} The colour of the adult catgirl Kuni's long hair, and nothing else: where the ends of her hair are pink, they are now light sky-blue instead of pink, the same as the hair of the other pictures of this night: dark navy-blue at the top of her head, blending smoothly through blue into light sky-blue at the ends. The hairstyle itself stays exactly as it is: the same strands, the same length, the same shape. Keep her cat ears, her face, her eyes, her skin, her black shirt and choker, her hands and arms, the bed, the room, the background and the lighting exactly as in the first image.

### night_neck_pink
Исходный кадр `night_neck`: нарисован сразу с розовыми кончиками (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`) и лежал в игре как `night_neck` до 2026-12-20. Синяя база — эдит Gemini из него, меняет только цвет волос (`gen: edit` в записи `night_neck`), её видят только песочницы и дампы без розового.
- purpose: она сама подставила шею и ждёт: голова набок, подбородок поднят, глаза полузакрыты
- needs: night_climb
- gen: ref, 832x1216
- time: night
- world: house
- hair: pink
- refs: night_climb_pink docs/locations/mansion/bedroom_bed_pov.webp docs/characters/kuni/kuni-face.png
- shows: Куня на его кровати, голова набок, шея подставлена
- avoid: 0.42 0.06 0.45 0.34
- kuni: 0.57 0.27
- prompt: New panel for the same anime manga. {STYLE} Night, the same dark bedroom and the same warm light as in the first image, softly out of focus. Seen from the eyes of someone sitting on the bed: the same catgirl as in the first image (long dark navy-blue hair with bright pink ends #ff7fb0, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, the black choker with the small golden bell, the long blue cat tail) is on the bed right in front of the viewer, close, framed from the waist up, turned to the viewer. She offers her neck to the viewer: her head tilted far to the side, towards her right shoulder, her chin lifted, so the left side of her neck under her jaw is bared towards the viewer, her long hair falling away from that side of her neck; her eyes half closed, waiting, a tiny content smile, a faint blush, her ears relaxed to the sides. She wears the same oversized black men's button-up shirt as in the first image, buttoned up to the collar right under the choker, the sleeves past her wrists; her hands rest in her lap in the long sleeves. Her face exactly as in the second image. Exactly one person in the picture, seen from the front. Nothing suggestive. {HANDS} {NOTEXT}

### night_scratch
6.6, от первого лица: его правая рука с золотым браслетом чешет её под подбородком. Автор 2026-12-14: рука пальцами вверх, как чешут кошку под подбородком, и меньше — первая рука была слишком крупной. Первая формулировка («a man's right hand … scratching the side of her neck») была отклонена фильтром gemini (`IMAGE_SAFETY`). Синяя база (2026-12-20): эдит Gemini розового кадра `night_scratch_pink`, меняет только цвет волос; перекраска кончиков на месте (`tools/art/pink_tips.py --blue`) забракована автором: фиолетовый переход на кончиках. Эдит спрошен в 2K, как рисован исходник (generate.py зовёт эдиты в 1K: выходит мягче исходника).
- purpose: он согласился: снизу в кадр входит его правая рука пальцами вверх и чешет её под подбородком, она тянется к руке
- needs: night_neck
- gen: edit night_scratch_pink
- time: night
- world: house
- shows: его рука чешет её под подбородком; золотой браслет на правой руке
- avoid: 0.42 0.05 0.45 0.35
- kuni: 0.57 0.27
- papik: 0.55 0.58
- prompt: {QUICK_EDIT} The colour of the adult catgirl Kuni's long hair, and nothing else: where the ends of her hair are pink, they are now light sky-blue instead of pink, the same as the hair of the other pictures of this night: dark navy-blue at the top of her head, blending smoothly through blue into light sky-blue at the ends. The hairstyle itself stays exactly as it is: the same strands, the same length, the same shape. Keep her cat ears, her face, her eyes, her skin, her black shirt and choker, her hands and arms, the bed, the room, the background and the lighting exactly as in the first image.

### night_scratch_pink
Исходный кадр `night_scratch`: нарисован сразу с розовыми кончиками (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`) и лежал в игре как `night_scratch` до 2026-12-20. Синяя база — эдит Gemini из него, меняет только цвет волос (`gen: edit` в записи `night_scratch`), её видят только песочницы и дампы без розового.
- purpose: он согласился: снизу в кадр входит его правая рука пальцами вверх и чешет её под подбородком, она тянется к руке
- needs: night_neck
- gen: edit night_neck_pink
- time: night
- world: house
- hair: pink
- refs: docs/characters/owner/papik-dream-full.png docs/locations/mansion/bedroom_bed_pov.webp
- shows: его рука чешет её под подбородком; золотой браслет на правой руке
- avoid: 0.42 0.05 0.45 0.35
- kuni: 0.57 0.27
- papik: 0.55 0.58
- prompt: {EDIT_STYLE} Keep the catgirl, her pose, the bed and the light exactly as they are. Add ONLY one adult person's right hand reaching in from the BOTTOM edge of the picture to pet her: a small slender hand with the fingers pointing UP, the back of the hand towards the viewer, the thumb on the left side of the hand; the fingertips give a light, gentle cat-scratch under her chin, the way an owner pets a cat's chin. A narrow wrist with a very thin delicate gold chain bracelet, and a slim forearm in the rolled-up black sleeve of a button-up shirt going down to the bottom edge. SCALE: the hand is small next to her, its palm about as wide as her chin, the forearm no thicker than her own wrist. A wholesome, innocent, tender scene of a person petting a catgirl: she is fully dressed in her loose black shirt and happy. Change only her eyes: half closed with contentment, her head leaning a little into the hand. Exactly one added hand. {HANDS} {NOTEXT}

### night_push_e1
6.6, от первого лица: Куня отталкивает Папика на подушку; немая панель.
- purpose: показать ладонь Куни, которой она мягко толкает зрителя назад, и движение руки
- needs: night_scratch
- gen: ref, 1024x1024
- time: night
- world: house
- refs: night_scratch_pink docs/locations/mansion/bedroom_ceiling_pov.webp
- shows: Куня ладонью толкает зрителя у основания шеи или плеча; короткие линии движения; рука Папика с тонким золотым цепочным браслетом
- prompt: The next first-person panel after `night_scratch`. Keep the same adult catgirl Kuni, her face, hair, ears, choker, loose black shirt, the burgundy canopy and the vertical bed posts. Tight crop above the pillows: show only her face, shoulders, upper torso and the pushing hands; no pillow, bed surface, legs, knees or lower bodies. Kuni leans toward the viewer and presses her palm at the viewer's shoulder/base of the neck, gently pushing him backward. The hand and contact point are the focus. Add two or three short clean black manga motion strokes trailing just behind her forearm and palm to show the push. At the lower right edge show only a small portion of Papik's right forearm and wrist with the same thin delicate gold chain bracelet as in the first reference; no full Papik body and no hand petting her. The second reference fixes the exact upward bedroom POV: burgundy drapery overhead, straight bed posts at the sides, same nighttime room. Warm, playful and tender, fully clothed; no choking, no injury. No text, no watermark.

### night_push
Быстрая правка (2026-12-16): Pull the sleeve down and make her arm a bit more femine. Keep The arm at the bottom left as is. Синяя база (2026-12-20): эдит Gemini розового кадра `night_push_pink`, меняет только цвет волос; перекраска кончиков на месте (`tools/art/pink_tips.py --blue`) забракована автором: фиолетовый переход на кончиках.
- purpose: показать ладонь Куни, которой она мягко толкает зрителя назад, и движение руки
- needs: night_scratch
- time: night
- world: house
- shows: Куня ладонью толкает зрителя у основания шеи или плеча; короткие линии движения; рука Папика с тонким золотым цепочным браслетом
- gen: edit night_push_pink
- prompt: {QUICK_EDIT} The colour of the adult catgirl Kuni's long hair, and nothing else: where the ends of her hair are pink, they are now light sky-blue instead of pink, the same as the hair of the other pictures of this night: dark navy-blue at the top of her head, blending smoothly through blue into light sky-blue at the ends. The hairstyle itself stays exactly as it is: the same strands, the same length, the same shape. Keep her cat ears, her face, her eyes, her skin, her black shirt and choker, her hands and arms, the bed, the room, the background and the lighting exactly as in the first image.

### night_push_pink
Исходный кадр `night_push`: нарисован сразу с розовыми кончиками (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`) и лежал в игре как `night_push` до 2026-12-20. Синяя база — эдит Gemini из него, меняет только цвет волос (`gen: edit` в записи `night_push`), её видят только песочницы и дампы без розового.
- purpose: показать ладонь Куни, которой она мягко толкает зрителя назад, и движение руки
- needs: night_scratch
- time: night
- world: house
- hair: pink
- shows: Куня ладонью толкает зрителя у основания шеи или плеча; короткие линии движения; рука Папика с тонким золотым цепочным браслетом
- gen: edit night_push_e1
- prompt: {QUICK_EDIT} Pull the sleeve down and make her arm a bit more femine. Keep The arm at the bottom left as is.

### night_hover
6.6, после `night_push`: взгляд Папика снизу на Куню, нависшую над ним под балдахином. Кадр выбран автором из локальных вариантов; в выбранном изображении кончики волос голубые, хотя в остальных кадрах этой ветки они розовые.
- purpose: показать Куню над Папиком после того, как она оттолкнула его назад
- needs: night_push
- gen: ref, 1024x576
- frozen: вариант 2 выбран автором без последующих правок прядей; не перегенерировать
- time: night
- world: house
- refs: night_push_pink docs/locations/mansion/bedroom_ceiling_pov.webp docs/characters/kuni/kuni-face.png
- shows: Куня в чёрной рубашке нависает над зрителем, её руки в длинных рукавах уходят за края кадра, над ней бордовый балдахин
- prompt: First-person view from someone lying on his back under the burgundy canopy. An adult petite catgirl with dark blue hair, blue eyes, cat ears and a black choker with a golden bell leans over the viewer. Her straight arms in the long sleeves of an opaque black buttoned shirt extend past the left and right edges of the frame. No hands are visible. Her hair has light blue tips. No text.

### night_hover_pink
Розовые кончики: 6.6 существует только при `Moment::KUNI_KEPT_PINK_HAIR`, а в выбранном автором кадре кончики голубые. Кадр `night_hover` заморожен, поэтому двойник не перерисовывался (правка gemini сдвинула лицо, уши и чёлку): кончики перекрашены на месте скриптом `tools/art/pink_tips.py --from 0.62 --to 0.80`, лицо и глаза пиксель в пиксель.
- gen: edit night_hover
- frozen: кончики перекрашены на месте из замороженного кадра `night_hover` (tools/art/pink_tips.py, 2026-12-20); не перегенерировать
- time: night
- world: house
- needs: night_push
- shows: Куня в чёрной рубашке нависает над зрителем, её руки в длинных рукавах уходят за края кадра, над ней бордовый балдахин
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, choker, pose, arms in the black shirt, the canopy, the camera and the framing. No text.

### night_kiss
6.6, следующий POV-кадр после `night_hover`: Куня наклоняется совсем близко, глаза закрыты, она счастлива и собирается поцеловать Папика. Выбран автором: исходный вариант 1 с мягким краем маски 6 px.
- purpose: показать намерение Куни поцеловать Папика близким POV-кадром
- needs: night_hover
- gen: sdxl, 768x432, seed 736924
- frozen: автор утвердил вариант с mask blur 6 px; базовый файл `out/kuni_blender_demo/kiss_variants/arms_1.png`, не перегенерировать
- time: night
- world: house
- shows: крупное лицо Куни с закрытыми глазами и лёгким румянцем; рот слегка приоткрыт, виден маленький клык; её плечи непрерывно переходят в вытянутые рукава по краям кадра
- prompt: First-person POV from below, same adult catgirl Kuni leaning close to kiss the viewer, eyes gently closed, happy affectionate expression and blush. Preserve the selected pose, connected shoulders and long black sleeves extending out of frame. Keep her canonical dark navy hair with light blue tips, blue cat ears, fine whiskers. Mouth slightly open with exactly one tiny fang, not a wide smile. Same burgundy canopy and subdued night light. Fully clothed, no text. Local SDXL inpaint based on the author-approved first pose; soft 6 px mask blur on the final composite.

### night_kiss_pink
Розовые кончики: 6.6 существует только при `Moment::KUNI_KEPT_PINK_HAIR`. Кадр `night_kiss` утверждён автором и сделан локальным SDXL, поэтому он не перерисовывался (gemini мог бы сдвинуть лицо): кончики перекрашены на месте скриптом `tools/art/pink_tips.py`.
- gen: edit night_kiss
- frozen: кончики перекрашены на месте из утверждённого кадра `night_kiss` (tools/art/pink_tips.py, 2026-12-20); не перегенерировать
- time: night
- world: house
- needs: night_hover
- shows: крупное лицо Куни с закрытыми глазами и лёгким румянцем; рот слегка приоткрыт, виден маленький клык; её плечи непрерывно переходят в вытянутые рукава по краям кадра
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat ears stay blue. Everything else stays exactly the same: her face, closed eyes, mouth, whiskers, the black sleeves, the canopy, the camera and the framing. No text.

### night_before_hickey
6.6, страница с засосом (автор): «ты будешь только моим.» — она наклоняется к его шее, POV снизу: в кадре макушка её
головы, ухо и закрытый глаз. Нарисован автором вручную (2026-12-20), промпта нет: `gen: ref` фиксирует только
происхождение. Пряди у её щеки светлые — это кончики (автор 2026-12-21: «там действительно видно кончики»; пометка `- hair: hidden` была ошибкой); розовый двойник — кончики, перекрашенные на месте (`tools/art/pink_tips.py`).
- purpose: она наклонилась оставить засос: её лицо вплотную к его шее, реплика шёпотом
- needs: night_kiss
- gen: ref, 752x460
- frozen: нарисован автором вручную (2026-12-20); не перегенерировать, правки — только `edit` от самой картинки
- time: night
- world: house
- refs: docs/locations/mansion/bedroom_bed_pov.webp docs/characters/kuni/kuni-face.png
- shows: макушка Куни и её ухо крупно, глаз закрыт; за ней его спальня с картиной
- kuni: 0.27 0.90
- prompt: Hand-made by the author, not drawn from this text; do not regenerate. First-person view of Kuni leaning in to leave a hickey on his neck: close, the top of her head and one ear, her eye closed, his bedroom behind.

### night_before_hickey_pink
Розовые кончики: 6.6 существует только при `Moment::KUNI_KEPT_PINK_HAIR`. Кадр `night_before_hickey` нарисован автором
вручную, поэтому он не перерисовывался: светлые пряди у её лица перекрашены в розовый на месте скриптом `tools/art/pink_tips.py`
(эдит Gemini с тем же заданием трижды выкрасил розовым всю макушку).
- purpose: она наклонилась оставить засос: её лицо вплотную к его шее, реплика шёпотом
- needs: night_kiss
- gen: edit night_before_hickey
- frozen: кончики перекрашены на месте из кадра автора `night_before_hickey` (tools/art/pink_tips.py, 2026-12-21); не перегенерировать
- time: night
- world: house
- shows: макушка Куни и её ухо крупно, глаз закрыт; за ней его спальня с картиной
- kuni: 0.27 0.90
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the light strands hanging down beside her closed eye now end in bright pink tips (#ff7fb0) instead of light blue, like dyed tips; the dark hair on the top of her head and her cat ear stay as they are. Everything else stays exactly the same, pixel for pixel. No text.

### night_giving_hickey
6.6, следующий кадр: вид сверху, Куня кусает его за шею — засос, который её мир сохранит (`Moment::KUNI_LEFT_A_HICKEY_ON_PAPIKS_NECK`,
глава 11 его рисует). Нарисован автором вручную (2026-12-21) с синими кончиками; розовый двойник — эдит Gemini, меняет
только цвет волос: перекраска на месте не годится, в этом тёмном кадре кончики и обе чёрные рубашки одного цвета.
- purpose: засос поставлен: она кусает его за шею, его рука на её затылке; его мысли — ниже
- needs: night_before_hickey
- gen: ref, 2504x1388
- frozen: нарисован автором вручную (2026-12-21); не перегенерировать, правки — только `edit` от самой картинки
- time: night
- world: house
- refs: docs/characters/kuni/kuni-face.png docs/characters/owner/papik-dream-face.png
- shows: Куня кусает его за шею, глаза закрыты; его рука на её затылке; он лежит на подушке
- kuni: 0.65 0.33
- prompt: Hand-made by the author, not drawn from this text; do not regenerate. Top-down view of the man lying on the bed and the catgirl Kuni biting his neck, his hand on the back of her head.

### night_giving_hickey_pink
Розовые кончики: 6.6 существует только при `Moment::KUNI_KEPT_PINK_HAIR`. Кадр `night_giving_hickey` нарисован автором
вручную, поэтому двойник — эдит Gemini (2026-12-21, вариант 2 из трёх; карта отличий от кадра автора — в
`out/night_pink_work/gemini/`), меняет только цвет концов волос.
- purpose: засос поставлен: она кусает его за шею, его рука на её затылке; его мысли — ниже
- needs: night_before_hickey
- gen: edit night_giving_hickey
- frozen: эдит Gemini кадра, нарисованного автором; меняет только цвет концов волос (2026-12-21); не перегенерировать
- time: night
- world: house
- shows: Куня кусает его за шею, глаза закрыты; его рука на её затылке; он лежит на подушке
- kuni: 0.65 0.33
- prompt: {QUICK_EDIT} The colour of the adult catgirl Kuni's long hair, and nothing else: the ends of her hair are now bright pink (#ff7fb0) instead of blue, like dyed tips, the same as in the other pictures of this night: dark navy-blue at the top of her head, blending smoothly down through violet into pink at the ends, in the same dim night light as the rest of the picture. The pink is on the lower part of her hair only: the long hair flowing down at the right side and the bottom of the frame, and the thin locks lying over her shoulder. The hairstyle itself stays exactly as it is: the same strands, the same length, the same shape. Keep her cat ears, her face, her eyes, her skin, her black shirt, the man's face, neck, black shirt and gold chain, his hand, the bed, the pillows, the room, the background and the lighting exactly as in the first image.

### night_purr
6.6, от первого лица: она мурчит под рукой. Автор 2026-12-14: рука пальцами вверх под подбородком и меньше.
- purpose: она прикрывает глаза и мурчит, усы прижаты назад от почесывания (линии движения): беззащитное милое существо
- needs: night_scratch
- gen: edit night_purr_pink
- frozen: синяя база: кончики перекрашены на месте из исходного кадра `night_purr_pink` (tools/art/pink_tips.py --blue, 2026-12-20); не перегенерировать
- time: night
- world: house
- shows: Куня с закрытыми глазами; его рука чешет её под подбородком; усы прижаты назад
- avoid: 0.26 0.09 0.68 0.37
- kuni: 0.55 0.30
- papik: 0.55 0.58
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long hair: where the ends are pink, they are now light sky-blue instead of pink, the blue of the ends in `night_hover`. Everything else stays exactly the same, pixel for pixel. No text.

### night_purr_pink
Исходный кадр `night_purr`: нарисован сразу с розовыми кончиками (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`) и лежал в игре как `night_purr` до 2026-12-20. Синяя база — перекраска кончиков из него на месте (`tools/art/pink_tips.py --blue`), её видят только песочницы и дампы без розового.
- purpose: она прикрывает глаза и мурчит, усы прижаты назад от почесывания (линии движения): беззащитное милое существо
- needs: night_scratch
- gen: ref, 832x1216
- time: night
- world: house
- hair: pink
- refs: night_scratch_pink docs/locations/mansion/bedroom_bed_pov.webp docs/characters/kuni/kuni-face.png
- shows: Куня с закрытыми глазами; его рука чешет её под подбородком; усы прижаты назад
- avoid: 0.26 0.09 0.68 0.37
- kuni: 0.55 0.30
- papik: 0.55 0.58
- prompt: New panel for the same anime manga. {STYLE} Night, the same warm light as in the first image, the dark bedroom softly out of focus. A close-up of the same catgirl as in the first image, framed from the chest up, in the same pose, with the same one adult person's small right hand petting her (fingers pointing up under her chin, the back of the hand towards the viewer, a very thin delicate gold chain bracelet on the narrow wrist, a slim forearm in a rolled black shirt sleeve): the fingertips give a light, gentle cat-scratch under her chin, the way an owner pets a cat's chin. The hand is small next to her, its palm about as wide as her chin. A wholesome, innocent, tender scene: she is fully dressed in her loose black shirt. Her face: eyes softly closed in bliss, a small happy smile with the tip of her small fang, a warm blush, her ears flat and relaxed to the sides, her head leaning into the hand. Her thin cat whiskers are swept back flat towards her cheeks, and two short thin black manga motion lines trail from each whisker, as if they were brushed back by the petting; a few small curved black manga strokes by her chin along the fingers. Her face exactly as in the second image. Exactly one person and exactly one other hand in the picture. {HANDS} {NOTEXT}

### night_purr_close
6.6, от первого лица, её лицо крупно: она мурчит. Кусок `night_purr` (ArtDensityTest), перерисованный резким.
- purpose: она прикрывает глаза и мурчит, усы прижаты назад от почесывания (линии движения): беззащитное милое существо
- needs: night_purr
- gen: edit night_purr_close_pink
- frozen: синяя база: кончики перекрашены на месте из исходного кадра `night_purr_close_pink` (tools/art/pink_tips.py --blue, 2026-12-20); не перегенерировать
- time: night
- world: house
- shows: Куня с закрытыми глазами; его рука чешет её под подбородком; усы прижаты назад
- avoid: 0.20 0.33 0.52 0.62
- kuni: 0.47 0.66
- papik: 0.40 0.96
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long hair: where the ends are pink, they are now light sky-blue instead of pink, the blue of the ends in `night_hover`. Everything else stays exactly the same, pixel for pixel. No text.

### night_purr_close_pink
Исходный кадр `night_purr_close`: нарисован сразу с розовыми кончиками (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`) и лежал в игре как `night_purr_close` до 2026-12-20. Синяя база — перекраска кончиков из него на месте (`tools/art/pink_tips.py --blue`), её видят только песочницы и дампы без розового.
- purpose: она прикрывает глаза и мурчит, усы прижаты назад от почесывания (линии движения): беззащитное милое существо
- needs: night_purr
- gen: closeup night_purr_pink 0.24 0.08 0.71 0.43
- time: night
- world: house
- hair: pink
- refs: docs/locations/mansion/bedroom_bed_pov.webp
- shows: Куня с закрытыми глазами; его рука чешет её под подбородком; усы прижаты назад
- avoid: 0.20 0.33 0.52 0.62
- kuni: 0.47 0.66
- papik: 0.40 0.96
- prompt: In this piece: the same blissful face, the eyes closed, the ears flat and relaxed, the same fingertips under her chin. Her thin cat whiskers are swept back flat towards her cheeks, with two short thin black manga motion lines trailing from each whisker, as if brushed back by the petting; a few small curved black manga strokes by her chin along the fingers. Only what is in the first image, nothing new. {NOTEXT}

### night_look_away
6.6, от первого лица: её взгляд с предыдущей панели меняется — веки тяжёлые, глаза приоткрыты, она смотрит в сторону, рот приоткрыт. Без слов. Автор 2026-12-14: две немые панели вместо страницы с ладонью и колокольчиком; вторая правка того дня: «два кадра почти не отличаются» — взгляд уведён конкретно в сторону, кадр «в камеру» оставлен.
- purpose: она открыла глаза после мурчания: томная, смотрит в сторону, рот приоткрыт; без слов
- needs: night_purr_close
- gen: edit night_look_away_pink
- frozen: синяя база: кончики перекрашены на месте из исходного кадра `night_look_away_pink` (tools/art/pink_tips.py --blue, 2026-12-20); не перегенерировать
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long hair: where the ends are pink, they are now light sky-blue instead of pink, the blue of the ends in `night_hover`. Everything else stays exactly the same, pixel for pixel. No text.
- time: night
- world: house
- shows: Куни с приоткрытыми глазами; рот приоткрыт
- avoid: 0.20 0.28 0.52 0.66
- kuni: 0.47 0.62
- papik: 0.44 0.98

### night_look_away_pink
Исходный кадр `night_look_away`: нарисован сразу с розовыми кончиками (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`) и лежал в игре как `night_look_away` до 2026-12-20. Синяя база — перекраска кончиков из него на месте (`tools/art/pink_tips.py --blue`), её видят только песочницы и дампы без розового.
- purpose: она открыла глаза после мурчания: томная, смотрит в сторону, рот приоткрыт; без слов
- needs: night_purr_close
- gen: edit night_purr_close_pink
- prompt: 1girl, solo, (half-closed eyes:1.35), (narrowed eyes:1.1), (languid expression:1.2), (looking away:1.4), (looking to the side:1.4), (parted lips:1.3), blush, blue eyes, (cat whiskers:1.2), small fang, dark blue hair, long bangs, anime coloring, soft shading, line art, close-up, face
- negative: (closed eyes:1.3), ^_^, (smile:0.8), (open mouth:1.2), (looking at viewer:1.5), (eye contact:1.4), (looking down:1.3), 3d, photorealistic, blurry
- time: night
- world: house
- hair: pink
- shows: Куни с приоткрытыми глазами; рот приоткрыт
- avoid: 0.20 0.28 0.52 0.66
- kuni: 0.47 0.62
- papik: 0.44 0.98

### night_look_him
6.6, от первого лица: всё то же самое, только она смотрит ровно в камеру — на него. Автор 2026-12-14: «смотрит прямо в глаза очень хорошо» — оставлен, когда первый кадр перерисовали.
- purpose: тот же кадр, её глаза теперь смотрят прямо на него; без слов
- needs: night_look_away
- gen: edit night_look_him_pink
- frozen: синяя база: кончики перекрашены на месте из исходного кадра `night_look_him_pink` (tools/art/pink_tips.py --blue, 2026-12-20); не перегенерировать
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long hair: where the ends are pink, they are now light sky-blue instead of pink, the blue of the ends in `night_hover`. Everything else stays exactly the same, pixel for pixel. No text.
- time: night
- world: house
- shows: Куни смотрит в камеру; рот приоткрыт
- avoid: 0.20 0.28 0.52 0.66
- kuni: 0.47 0.62
- papik: 0.44 0.98

### night_look_him_pink
Исходный кадр `night_look_him`: нарисован сразу с розовыми кончиками (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`) и лежал в игре как `night_look_him` до 2026-12-20. Синяя база — перекраска кончиков из него на месте (`tools/art/pink_tips.py --blue`), её видят только песочницы и дампы без розового.
- purpose: тот же кадр, её глаза теперь смотрят прямо на него; без слов
- needs: night_look_away
- gen: edit night_purr_close_pink
- prompt: 1girl, solo, (half-closed eyes:1.4), (languid expression:1.2), (looking at viewer:1.4), (parted lips:1.3), blush, blue eyes, (cat whiskers:1.2), small fang, dark blue hair, long bangs, anime coloring, soft shading, line art, close-up, face
- negative: (closed eyes:1.3), ^_^, (smile:0.8), (open mouth:1.2), (looking away:1.4), (wide-eyed:1.2), 3d, photorealistic, blurry
- time: night
- world: house
- hair: pink
- shows: Куни смотрит в камеру; рот приоткрыт
- avoid: 0.20 0.28 0.52 0.66
- kuni: 0.47 0.62
- papik: 0.44 0.98

### night_waterfall
6.6, безмятежный немой перебивочный кадр после её взглядов: живописный водопад.
- purpose: на свободной нижней половине страницы — спокойный аниме-пейзаж с водопадом
- gen: ref, 1216x832
- time: night
- world: house
- refs: tarot/ill_empress
- shows: водопад, скалы, зелень и тихий водоём
- frozen: выбран автором из четырёх вариантов OpenRouter Gemini (2026-12-15); солнечный свет в этом вставном пейзаже намеренно не означает смену времени сцены
- prompt: A standalone anime manga landscape panel. Use the first reference only for its soft painterly landscape treatment and the small waterfall motif; do not include its character, tarot card, border, symbols or composition. A serene, kawaii, hand-painted Japanese animation feeling: a graceful waterfall pours over lush emerald cliffs into a clear turquoise pool, mossy rocks, ferns and tiny flowers, delicate sunlit mist, warm gentle light, calm dreamlike atmosphere. Pure scenery, no people, no animals, no text, no logo, no frame, no watermark.

### night_hand_maid
The first draw of `night_hand` (2026-12-05): her forearm out of the maid dress's puffed sleeve. At night she is in his shirt, so the frame is re-dressed below; this is its base.
- gen: ref, 1216x832
- time: night
- world: house
- refs: docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Extreme close-up in a dim warm lamp-lit bedroom: a small girl's bare hand (slender, five fingers, short neat nails; her wrist and bare forearm of a black short puff sleeve with a white frill) lies flat and still on the chest of a man's black button-up shirt, over his heart, the fabric slightly creased under her fingers. We see only the hand and the shirt, and at the very edge of the frame the man's collarbone and the thin gold chain; no faces. At the upper edge of the frame a few strands of her long dark navy hair with bright pink tips hang in. Quiet, tender, chaste. {HANDS} {NOTEXT}
- shows: её ладонь на его чёрной рубашке; лиц нет
- avoid: 0.30 0.30 0.40 0.40
- papik: 0.50 0.15

### night_hand
6.6: её ладонь на его чёрной рубашке. Переодета (2026-12-14): рукав формы стал длинным рукавом её рубашки, основа — `night_hand_maid`.
- gen: edit night_hand_pink
- frozen: синяя база: кончики перекрашены на месте из исходного кадра `night_hand_pink` (tools/art/pink_tips.py --blue --salmon 0.3 0 1 1 --salmon 0 0 1 0.75, 2026-12-20); не перегенерировать
- time: night
- world: house
- shows: её ладонь на его чёрной рубашке; лиц нет
- avoid: 0.30 0.30 0.40 0.40
- papik: 0.50 0.15
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long hair: where the ends are pink, they are now light sky-blue instead of pink, the blue of the ends in `night_hover`. Everything else stays exactly the same, pixel for pixel. No text.

### night_hand_pink
Исходный кадр `night_hand`: нарисован сразу с розовыми кончиками (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`) и лежал в игре как `night_hand` до 2026-12-20. Синяя база — перекраска кончиков из него на месте (`tools/art/pink_tips.py --blue`), её видят только песочницы и дампы без розового.
- gen: edit night_hand_maid
- time: night
- world: house
- hair: pink
- refs: docs/characters/kuni/kuni-shirt.png
- shows: её ладонь на его чёрной рубашке; лиц нет
- avoid: 0.30 0.30 0.40 0.40
- papik: 0.50 0.15
- prompt: {EDIT_STYLE} Change ONLY the girl's sleeve: where the black puffed sleeve with the white frill was, there is now the long loose black sleeve of an oversized men's black button-up shirt, too long for her arm, the cuff hanging loose past her wrist and half covering the back of her hand, exactly the sleeve of the second reference image. Her fingers stay exactly as they are on the shirt. Everything else stays exactly the same. {HANDS} {NOTEXT}

### night_bell_maid
The first draw of `night_bell` (2026-12-05): she unclasps the choker in the maid uniform. At night she is in his shirt, so the frame is re-dressed below; this is its base.
- gen: ref, 1216x832
- time: night
- world: house
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png night_door_pink
- prompt: New panel for the same anime manga. {STYLE} Close-up in a dim warm lamp-lit room: the catgirl from the images ({KUNI}, long navy hair with BRIGHT PINK ends #ff7fb0 exactly as in the third image) in EXACTLY the maid uniform of the first image: a CLOSED high neckline with a small white shirt collar right under the choker, a black bow at the collar, the black bodice fully covered by the white frilled apron bib up to the collarbones, white frilled maid headband, short black puff sleeves with a white frill, bare forearms; NO neckline cut-out, NO cleavage, no bare chest at all, the dress covers everything below the collar. She is seen from the side-front, her head slightly bowed. Both her own small hands are at her own neck: she is unclasping her black choker herself, the small golden bell hangs still in her fingers. Her eyes are calm, lowered, a quiet decided half-smile; her blue cat ears relaxed. The bedroom of the third image behind her, softly out of focus, warm bedside lamp. No one else touches her; nothing suggestive, she is fully and modestly dressed. {HANDS} {NOTEXT}
- shows: она сама расстёгивает свой чокер, колокольчик в её пальцах
- avoid: 0.40 0.20 0.30 0.45
- kuni: 0.50 0.35

### night_bell
6.6: она сама расстёгивает свой чокер. Переодета (2026-12-14), основа — `night_bell_maid`.
- gen: edit night_bell_pink
- frozen: синяя база: кончики перекрашены на месте из исходного кадра `night_bell_pink` (tools/art/pink_tips.py --blue --salmon 0.62 0.40 0.70 0.52 --salmon 0.45 0.58 0.53 0.73 --salmon 0.74 0.47 0.87 0.90, 2026-12-20); не перегенерировать
- time: night
- world: house
- shows: она сама расстёгивает свой чокер, колокольчик в её пальцах
- avoid: 0.40 0.20 0.30 0.45
- kuni: 0.50 0.35
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long hair: where the ends are pink, they are now light sky-blue instead of pink, the blue of the ends in `night_hover`. Everything else stays exactly the same, pixel for pixel. No text.

### night_bell_pink
Исходный кадр `night_bell`: нарисован сразу с розовыми кончиками (эта ночь бывает только при `Moment::KUNI_KEPT_PINK_HAIR`) и лежал в игре как `night_bell` до 2026-12-20. Синяя база — перекраска кончиков из него на месте (`tools/art/pink_tips.py --blue`), её видят только песочницы и дампы без розового.
- gen: edit night_bell_maid
- time: night
- world: house
- hair: pink
- refs: docs/characters/kuni/kuni-shirt.png
- shows: она сама расстёгивает свой чокер, колокольчик в её пальцах
- avoid: 0.40 0.20 0.30 0.45
- kuni: 0.50 0.35
- prompt: {EDIT_STYLE} Change ONLY the girl's clothes and headband: instead of the maid uniform she is dressed for the night exactly as in the second reference image: an oversized black men's button-up shirt, buttoned up to the collar right under her black choker, far too big for her, the sleeves past her wrists and hanging loose around her raised arms; no apron, no bow, and no white headband between her ears. Both her hands stay at her neck exactly as they are, unclasping the choker, the small golden bell in her fingers. Her face, her long hair with the bright pink ends, her ears, the bedroom and the lamp stay exactly the same. {HANDS} {NOTEXT}

### night_door_shut
- gen: ref, 1216x832
- time: night
- world: house
- has: cat
- refs: docs/locations/mansion/corridor.webp docs/characters/cat/cat.png
- prompt: New panel for the same anime manga. {STYLE} The corridor of the mansion from the first image at night, seen from the corridor side: his bedroom door (the second white panelled door on the left wall, exactly as drawn in the first image) is FULLY CLOSED: the door leaf sits flat and flush inside its frame in the wall plane, not ajar, no gap at the side, not swung into the corridor, straight vertical edges with the same perspective as the reference; only a thin line of warm lamp light shows along the floor under it. Every door in the corridor is closed, exactly as in the first image. The wall sconces are unlit. On the carpet in front of the door sits the Bengal cat from the second image with its back to us, calmly looking up at that closed door. Dim cold moonlight from the end window, nobody else in the frame. {NOTEXT}
- shows: закрытая дверь, полоска света под ней, кот сидит спиной
- avoid: 0.40 0.50 0.25 0.40
- cat: 0.50 0.75

### night_door_shut_dark
6.6 «Ночь», нижняя панель: свет под дверью уже погас (narrate верхней панели), кот ещё сидит; из-за двери «мрррр» (sfx).
- gen: edit night_door_shut
- time: night
- world: house
- has: cat
- prompt: {EDIT_STYLE} The same corridor, the same camera, the same closed doors and the same Bengal cat sitting on the carpet with its back to us, to the same scale. Change only this: the warm line of lamp light under the second door on the left is GONE, the gap under that door is now completely dark, no orange glow anywhere on the floor or the carpet. Only the dim cold blue moonlight from the end window remains. {NOTEXT}
- shows: дверь закрыта, свет под ней погас, кот сидит спиной
- avoid: 0.40 0.50 0.25 0.40
- cat: 0.50 0.75

## Б.3–Б.4 Заметки

### bedroom_dark
- gen: edit 02_world/04_care/door_light
- time: night
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base (the canon of his bed): keep the bedroom, the four-poster DOUBLE bed, the man in it, the camera and the framing exactly as they are. Change only this: the white door at the left edge is closed, the wedge of corridor light is gone, the whole room is dark blue night. The man (face of the second image) now sleeps on his side facing the viewer, eyes closed, the burgundy blanket up to his shoulder, face visible and peaceful. On the writing desk under the right window a smartphone lies on charge, a white cable running from it to the wall, a tiny glow. The right window is slightly open, rain coming in, the curtain stirring. On the armchair lies a folded black men's shirt. The candle by the bed is out. SCALE: the bed stays the wide DOUBLE bed of the first image, exactly its size and place; the man keeps exactly his size and place in it (he takes less than half of the bed's width, his head on the pillow at the headboard, his feet well before the foot posts). {NOTEXT} {IPHONE}
- avoid: 0.06 0.40 0.30 0.30; 0.62 0.40 0.14 0.20
- papik: 0.17 0.66

## Часть 0 «Кабинет» (картинок ещё нет, сцена `Cabinet.cpp` уже на них ссылается)

### mirror_fear
«🌙 ночь после ссоры»: «меня могут поменять в любой момент. и я не замечу.» over her at the mirror. mirror_hair smiled under that thought and its warm candles jumped to the cold blue hall of stairs_diary_night below it (reader review full-w8-E2, both readers).
- gen: edit 03_memory/05_cabinet/mirror_hair
- refs: stairs_diary_night docs/characters/kuni/kuni-face.png
- world: house
- time: night
- shows: синие кончики; страх; холодная ночь
- prompt: {EDIT_STYLE} Change the light and her face only. Late night: the wall sconces and candles are out, the corridor is dark and lit only by cold blue moonlight from the window at the far end, the same cold dark-blue night light as the second image. Her face is afraid and lost, NOT smiling: eyes wide and glistening, lips slightly parted, brows raised in worry, both cat ears flattened back; she still holds the lock of her hair and stares at it. Faint vertical manga gloom lines over the top of her head. Her hair stays long navy-blue with sky-blue ends, nothing pink. Her pose, the maid dress with short puff sleeves, the mirror and the framing stay exactly the same. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.45
- kuni: 0.38 0.32

### mirror_fear_pink
- gen: edit mirror_fear
- world: house
- time: night
- kuni: 0.38 0.32
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair, including the lock in her fingers: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat TAIL is not hair: it stays entirely blue to the very tip, nothing pink on it. Everything else stays exactly the same.
