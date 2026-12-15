# Арт: 05_beforeparty/07_gym

Картинки: `data/img/05_beforeparty/07_gym/`, сцены: `story/src/story/05_beforeparty/07_gym/`, список id: `story/src/story/05_beforeparty/07_gym/Images.h`.
Формат — `docs/art/README.md`. Глава «Абонемент» (без номера), что в ней: комментарий в начале её `.cpp` и `TASK_side_cast_expansion.md` «Календарь».

Всё IRL, утро (вт и чт недели 2). Две цепочки (мангака §10): **квартира** (`alarm` от `docs/locations/apartment`, дальше
от предыдущей панели) и **зал** (`gym_wide` от `docs/locations/gym/gym.webp`, каждая следующая — от предыдущей или от
`gym_wide`). Он — IRL-Папик в спортивном (белая майка, серые треники, старые чёрные кеды), она — наряд `yara-fit.png`.
Попа Яры зачётная (карточка): держать в кадрах со спины. Фансервис — одетый, без секса.

## Общее

- define PAPIK_GYM: the young man from the reference (real-life version): slim, thin untrained arms, pale skin, dark chestnut-brown hair with an undercut (shaved left side) and a messy fringe swept to the right, brown eyes, dark circles under the eyes, a plain white tank top, loose grey sweatpants, old worn black sneakers, a thin gold chain necklace without pendant, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist
- define YARA_GYM: Yara, exactly the young woman of the Yara references: 21, black hair in a messy high bun with loose strands, dark brown calm attentive eyes, faint freckles, no makeup, a straight serious mouth; a black sports bra top, a grey zip hoodie tied around her waist, high-waisted dark grey leggings, white sneakers, blue and red airbrush paint stains on her fingers; a fit gym girl: athletic toned body, slim waist, toned arms and shoulders, strong legs, a round firm athletic butt, soft matte skin, subtle definition only, no six-pack, no oily shine
- define GYM: the same gym as in the reference: light green painted walls, panoramic floor-to-ceiling windows on the far wall with grey panel blocks and bare autumn trees outside, three treadmills facing the windows, the cable machines along the left wall, the power rack, the barbell bench and the chrome dumbbell rack in front of the wall of mirrors on the right, a water cooler and a round wall clock in the far right corner, black rubber puzzle floor tiles, rows of fluorescent ceiling lamps
- define MORNING: soft cold morning daylight from the windows, the ceiling lamps on
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible
- define BLANKSCREEN: the screen is completely blank, plain flat dark grey-blue, with no text, no icons and no reflections of text
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with short puffed sleeves ending at the upper arm with a small white frill, bare forearms and wrists, no cuffs, with a black bow, white frilled apron, white frilled headband, black stockings

## Вторник: особняк (мир Куни)

Утро вт начинается в её мире (автор, 2026-12-06: «пускай этот диалог происходит в особняке Куни», у Папика внешность из особняка):
спальня (`bedroom_bed.webp`) → холл (`hall.webp`). Цепочка от предыдущей панели (мангака §10). Рассвет: серый дождливый
свет из высоких окон, свечи догорели. Квартирные `alarm` и `shoes` ниже остались только базами для чт (`sore_bed`, `sore_shoes`).

- define PAPIK_HOUSE: the slim young man from the reference (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, brown eyes, tired calm face with faint dark circles; a black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, thin forearms, a thin plain gold chain necklace with NO pendant, a silver steel wristwatch on his LEFT wrist, a very thin delicate gold chain bracelet on his RIGHT wrist, black trousers
- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define DAWN: the cold grey rain-washed dawn light of an early morning through the tall windows, the candles burnt out, a soft grey-blue light with a faint warm glow from one last wall sconce

### h_alarm
Спальня особняка на рассвете: он сидит на краю кровати с телефоном, будильник.
- gen: ref, 1216x832
- world: house
- refs: docs/locations/mansion/bedroom_bed.webp docs/characters/owner/papik-dream-full.png docs/characters/owner/papik-dream-face.png
- prompt: New panel for the same anime manga. {STYLE} The mansion bedroom of the first image at {DAWN}: the big four-poster bed with the dark maroon cover thrown back, the two tall rainy windows with dark red curtains, the leather armchair, the writing desk. {PAPIK_HOUSE} (second and third images) sits on the edge of the bed in the left half of the frame, hunched, sleepy and puffy-eyed, his hair a mess, barefoot, holding a glowing phone in his right hand and squinting at it. Medium shot from the side. {IPHONE} {BLANKSCREEN} {HANDS} {NOTEXT}
- purpose: рассвет вт: он проснулся по будильнику, в руке сообщение Яры
- shows: он на краю кровати; телефон в руке; серый рассвет за окном
- time: morning

### h_alarm_phone
Крупно: телефон в его руке, на экране чат с Ярой (экран рисует движок).
- gen: ref, 1216x832
- world: house
- refs: h_alarm docs/characters/owner/papik-dream-full.png docs/props/iphone/iphone-back.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up of the phone from the first image held in his right hand (a thin gold bracelet on the RIGHT wrist, black rolled shirt sleeve), the phone upright and facing the viewer, filling the middle of the frame; ONLY ONE hand and ONE arm in the whole picture (his right hand holding the phone, the arm coming from the bottom right corner), no second hand, no other arm or sleeve anywhere; behind it, out of focus, the maroon bed cover and the grey rainy dawn light of the first image. Only what is in the first image, nothing new. {IPHONE} {BLANKSCREEN} {HANDS} {NOTEXT}
- purpose: экран: её «7:00. блины подавать»
- screen: 0.39 0.11 0.225 0.73
- time: morning

### h_shoes
Холл: он на корточках завязывает старые кеды у входной двери, бутылка воды.
- gen: ref, 1216x832
- world: house
- refs: docs/locations/mansion/hall.webp h_alarm docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The mansion hall of the first image at {DAWN}: the big white double front door with gold trim in the centre, the checkered marble floor, the grandfather clock, the staircase on the right; by the wall a low wooden shoe bench with a few pairs of shoes under it. {PAPIK_HOUSE} (the same man as in the second image, third for the full figure) crouches on one knee on the marble in front of the bench and ties the laces of old worn black sneakers, on the marble beside him a black sports duffel bag, unzipped, a rolled white towel and a shampoo bottle sticking out of it, a clear plastic water bottle on top of it. Sleepy determined face. {HANDS} {NOTEXT}
- purpose: он собирается в зал
- shows: старые кеды; бутылка воды; холл
- time: morning

### h_kuni
Куня стоит в холле у обувной полки, руки скрещены, ехидная улыбка: «наконец-то решил найти ту самую домашнюю качалку?»
- gen: ref, 1216x832
- world: house
- refs: h_shoes docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga, the same hall, light and camera as the first image. {PAPIK_HOUSE} still crouches in the lower left tying his sneakers, seen from the side, a black sports duffel bag, unzipped, a rolled white towel and a shampoo bottle sticking out of it and the water bottle beside him, exactly as in the first image. In the right half of the frame, by the low wooden shoe bench, stands {KUNI} (second image, third for the face) full-length, her arms crossed under her chest, one eyebrow raised, a teasing smug little smile showing her fang, looking down at him; her blue tail curls behind her. Nobody else, no cat. {HANDS} {NOTEXT}
- purpose: Куня окупает «у меня дома качалка» (02_world/01_wedding)
- shows: он завязывает кеды; она рядом со скрещёнными руками
- kuni: 0.79 0.32
- time: morning

### h_kuni_pink
After the cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit h_kuni
- world: house
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the hall, the light, the man.
- kuni: 0.79 0.32
- time: morning

### h_door
Он у двери особняка, рука на ручке, оглядывается на неё через плечо, сконфуженно: «она… переехала».
- gen: ref, 1216x832
- world: house
- refs: h_shoes docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga, the same hall as the first image (the big white double front door with gold trim, the marble floor, the shoe bench, the dawn light). {PAPIK_HOUSE} (second image) now STANDS upright at the front door, the laces tied, a black sports duffel bag with a rolled white towel sticking out hanging from his left shoulder by its strap, the water bottle in his left hand, his right hand on the door handle, his head half turned back over his shoulder towards the right side of the room, an embarrassed sheepish crooked smile, a small sweat drop at his temple. Nobody else in the frame. {HANDS} {NOTEXT}
- purpose: его ответ Куне: враньё про качалку признано шуткой
- time: morning

## Вторник: квартира (базы для чт)

### alarm
Вт, рассвет: будильник и сообщение Яры. Первый кадр главы: где мы и когда (серый рассвет в окне).
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/apartment/apartment_morning.webp docs/characters/owner/papik-irl-full.png docs/characters/owner/papik.png
- prompt: New panel for the same anime manga. His small cluttered one-room flat of the first image at early dawn: the grey-blue light of a cold autumn dawn through the single white plastic window, the dark desk with two dark monitors, the unmade bed with a dark duvet. {PAPIK_GYM} — but still in grey home pants, barefoot — (second and third images) sits on the edge of the unmade bed, hunched, sleepy and puffy-eyed, hair a mess, holding a glowing phone in his right hand and squinting at it. Medium shot from the side, he is in the left half of the frame, the window on the right. {IPHONE} {BLANKSCREEN} {HANDS} {NOTEXT}
- purpose: рассвет вт: он проснулся по будильнику, в руке сообщение Яры
- shows: он на краю кровати; телефон в руке; рассвет в окне
- time: morning


### shoes
Прихожая: он завязывает старые кеды, бутылка воды у ног, телефон стоит на обувной полке экраном к нему.
- gen: ref, 1216x832
- world: irl
- refs: alarm docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga, the same flat as the first image, the same cold grey-blue dawn light: the tiny narrow hallway by the front door of the flat (a plain grey metal front door, a few hooks with a dark jacket, a low shoe shelf). {PAPIK_GYM} (second image) crouches on one knee and ties the laces of his old worn black sneakers, a clear plastic water bottle on the floor beside him. On the low shoe shelf at the right lies his phone, small, a normal phone exactly the size of his palm (much smaller than the water bottle), propped against the wall, its screen lit and turned towards him. Sleepy determined face. {IPHONE} {BLANKSCREEN} {HANDS} {NOTEXT}
- purpose: он собирается в зал; телефон на полке — Куня увидит
- shows: старые кеды; бутылка воды; телефон на полке
- time: morning




### gym_wide
Опорный кадр зала (от `gym.webp`): она у стойки гантелей оборачивается и поднимает руку, он со спины у входа.
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/gym/gym.webp docs/characters/yara/yara-fit.png docs/characters/yara/yara-face.png docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga. {GYM} — the exact view of the first image, from the entrance towards the windows. {MORNING}. On the right by the chrome dumbbell rack and the mirrors stands {YARA_GYM} (second and third images), a dumbbell in one hand, turning to the entrance and lifting her other hand in a lazy wave, a small surprised smirk. In the lower left foreground, seen from behind, {PAPIK_GYM} (fourth image) has just stepped in, a water bottle in his hand, shoulders up, stiff and awkward. Far in the back one middle-aged man jogs on the middle treadmill, small. {HANDS} {NOTEXT}
- purpose: новое место: зал утром; она в своей стихии, он на пороге
- shows: зал; она у гантелей машет; он со спины
- time: morning

### greet_papik
Он крупно, у входа: «и?»
- gen: ref, 1216x832
- world: irl
- refs: gym_wide docs/characters/owner/papik.png docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga, the gym of the first image, {MORNING}. Medium close-up, chest up, of {PAPIK_GYM} (second and third images), facing the viewer from the entrance, the water bottle held to his chest with both hands, an awkward wary half-smile, eyebrows up; behind him out of focus the green wall and the cable machines. {HANDS} {NOTEXT}
- purpose: его «и?»: сам пришёл, неловко
- time: morning

### greet_yara
Она крупно, у гантелей, ухмылка: «проиграла. приятно.»
- gen: ref, 1216x832
- world: irl
- refs: gym_wide docs/characters/yara/yara-face.png docs/characters/yara/yara-fit.png
- prompt: New panel for the same anime manga, the gym of the first image, {MORNING}. Medium close-up, waist up, of {YARA_GYM} (second and third images) by the chrome dumbbell rack and the mirrors, a dumbbell resting on her shoulder, a crooked pleased smirk, one eyebrow up, a short laugh through her nose. {HANDS} {NOTEXT}
- purpose: «проиграла. приятно.» — она рада, что он пришёл, и не скрывает
- time: morning

### treadmill
Беговые у окон: она бежит легко, он красный и задыхается на соседней.
- gen: ref, 1216x832
- world: irl
- refs: gym_wide docs/characters/yara/yara-fit.png docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga, the gym of the first image, {MORNING}. A side view along the three treadmills in front of the panoramic windows (the grey panel blocks and bare trees behind the glass). On the nearer treadmill {PAPIK_GYM} (third image) jogs badly: red face, mouth open gasping, sweat drops flying, hunched, clutching the handrails. On the next treadmill {YARA_GYM} (second image) runs lightly and easily, calm breathing, looking sideways at him with an amused face, her bun bouncing. Thin black manga motion lines at their feet. {HANDS} {NOTEXT}
- purpose: пять минут разминки: он умирает, ей легко
- shows: он задыхается; она бежит легко и смотрит на него
- time: morning

### rack_bar_e1
Силовая рама у зеркал: пустой гриф у него на плечах, она рядом, руки скрещены.
- gen: ref, 1216x832
- world: irl
- refs: gym_wide docs/characters/yara/yara-fit.png docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga, the gym of the first image, {MORNING}. In the power rack in front of the wall of mirrors: {PAPIK_GYM} (third image) stands under an EMPTY barbell (no plates at all, just the bare bar) resting across his upper back, both hands gripping it, a doubtful face. {YARA_GYM} (second image) stands beside the rack, arms crossed, weight on one leg, looking at him like a coach. Their reflections in the mirror behind. Medium shot. {HANDS} {NOTEXT}
- purpose: «гриф. пустой. двадцать кило.»
- shows: пустой гриф без блинов; она скрестила руки
- time: morning

### rack_bar
Быстрая правка (2026-12-08): remove the persion in the reflection to the right
- world: irl
- purpose: «гриф. пустой. двадцать кило.»
- shows: пустой гриф без блинов; она скрестила руки
- time: morning
- gen: edit rack_bar_e1
- prompt: {QUICK_EDIT} remove the persion in the reflection to the right

### bar_wobble
Он приседает: гриф перекосило, колени внутрь, дрожь.
- gen: edit rack_bar
- world: irl
- prompt: {EDIT_STYLE} Change only the man: he is now halfway down in a clumsy squat under the same empty bar, the bar tilted to one side, his knees caving in towards each other, his face strained and panicked, cheeks puffed; short thin black manga tremble lines around his knees and the bar ends, two sweat drops. The woman beside the rack now uncrosses her arms and steps towards him, one hand coming up. Everything else stays the same. {HANDS} {NOTEXT}
- purpose: двадцать кило «несерьёзно» — и гриф ведёт
- time: morning

### hands_elbows
Крупно: её руки в краске на его локтях у грифа (рифма к её руке поверх его у капота, гл. 4).
- gen: ref, 1216x832
- world: irl
- refs: rack_bar docs/characters/yara/yara-fit.png docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga, the gym of the first image, {MORNING}. Close-up from behind and a little to the side: the bare bar across his shoulders, his two hands gripping it (a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist, the white tank top straps); her two hands (blue and red airbrush paint stains on the fingers, short nails) press his elbows down and in from below. Her face only partly in frame at the edge, calm and focused, a loose strand of black hair. Four hands total: his two on the bar, her two on his elbows, twenty fingers, clearly separate. {HANDS} {NOTEXT}
- purpose: «локти вниз… ты не стену красишь» — её руки ставят технику
- shows: её руки в краске на его локтях; гриф
- time: morning

### yara_squat_back
Она показывает: присед с весом, со спины в три четверти. В зеркале — он, смотрит.
- gen: ref, 832x1216
- world: irl
- refs: rack_bar docs/characters/yara/yara-fit-back.png docs/characters/yara/yara-fit.png docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga, the power rack of the first image, {MORNING}. {YARA_GYM} (second and third images) squats with a loaded barbell (a large black plate on each side) on her upper back, seen from behind in three-quarter view, at the bottom of a deep clean squat: straight back, knees out, the leggings tight on her strong legs and her round firm athletic butt. In the wall of mirrors in front of her: her calm focused face, and behind her, small, {PAPIK_GYM} (fourth image) standing with his mouth slightly open, staring. Tall vertical framing. {HANDS} {NOTEXT}
- purpose: фансервис и уважение: она приседает шестьдесят, он смотрит
- shows: она в приседе со спины; в зеркале он смотрит
- time: morning

### mirror_caught
В зеркале крупно: её глаза находят его взгляд, ухмылка.
- gen: ref, 1216x832
- world: irl
- refs: yara_squat_back docs/characters/yara/yara-face.png
- prompt: New panel for the same anime manga. Close-up of the wall mirror of the first image: in the mirror, the reflection of {YARA_GYM} (second image) from the shoulders up, standing upright now with the barbell across her shoulders, her eyes looking straight into the mirror at the viewer (at him), a slow knowing smirk, one eyebrow raised. The mirror frame edge and the green wall at one side. {MORNING}. {NOTEXT}
- purpose: «на технику смотри» — поймала
- time: morning

### papik_blush
Он крупно: покраснел, смотрит в сторону.
- gen: edit greet_papik
- world: irl
- prompt: {EDIT_STYLE} Change only his face and pose: he now looks sharply away to the side, bright red blush across his cheeks and ears, lips pressed tight, a big manga sweat drop at his temple, holding the water bottle to his chest. Everything else stays the same. {HANDS} {NOTEXT}
- purpose: его смущение после «тоже техника»
- time: morning

### plates
Он тащит два блина к её грифу, она грузит.
- gen: ref, 1216x832
- world: irl
- refs: rack_bar docs/characters/yara/yara-fit.png docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga, the power rack of the first image, {MORNING}. {PAPIK_GYM} (third image) carries two heavy black barbell plates, one in each hand, leaning back, arms straining, walking clumsily towards the rack. {YARA_GYM} (second image) stands at the end of her barbell in the rack and slides a plate on with one hand, relaxed, glancing at him over her shoulder with a teasing face. {HANDS} {NOTEXT}
- purpose: «блины подавай. как договаривались» (её обещание из мастерской)
- shows: он несёт два блина; она грузит гриф
- time: morning

### bench_light
Жим лёжа на лёгком весе: она подвинула блины, он на той же скамье, что и в `plates`, жмёт, она рядом.
- gen: ref, 1216x832
- world: irl
- refs: plates docs/characters/yara/yara-fit.png docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga, the exact same gym, camera side and light as the first image, {MORNING}: the flat barbell bench behind the power rack (the bench at the back of the first image), in front of the wall of mirrors, now in the foreground. {PAPIK_GYM} (third image) lies on his back on that bench pressing a light barbell (one small plate on each side) up from his chest with both hands, a strained face, teeth gritted, red cheeks. {YARA_GYM} (second image) stands at the head of the bench, leaning over him, her two hands held open just under the bar without touching it, looking down at him calmly. Nothing else changes in the gym: the power rack, the dumbbell rack and the treadmills at the windows as in the first image. {HANDS} {NOTEXT}
- purpose: «двадцать пять. для начала.» — его сила на деле: жим лёжа на той же скамье
- time: morning

### bench_dead
Он лежит на скамье пластом, руки свисают; она стоит над ним с бутылкой.
- gen: ref, 1216x832
- world: irl
- refs: gym_wide docs/characters/yara/yara-fit.png docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga, the gym of the first image, {MORNING}: the flat barbell bench in front of the mirrors. {PAPIK_GYM} (third image) lies flat on his back on the bench, exhausted, arms hanging down to the floor, sweaty, red face, eyes half closed, a little soul-wisp of breath above his open mouth (a comic manga touch). {YARA_GYM} (second image) stands at the head of the bench looking down at him, holding a clear water bottle over his face, amused. {HANDS} {NOTEXT}
- purpose: «живой?» — «нет.» — «отлично. значит, работал.»
- time: morning

### bench_pov_e1
Снизу, со скамьи: Яра стоит над ним (по пояс), смотрит вниз с довольной ухмылкой, протягивает бутылку воды; за ней потолочные лампы зала.
- gen: ref, 1216x832
- world: irl
- refs: bench_dead docs/characters/yara/yara-fit.png
- prompt: New panel for the same anime manga, the same gym as the first image, {MORNING}. A low-angle shot from the barbell bench, looking up: {YARA_GYM} (second image, the same woman as in the first image) standing upright at the head of the bench, seen from the waist up from below, her head and shoulders against the gym ceiling with its long lamps, looking down into the camera with a satisfied teasing grin, one hand on her hip, the other holding the clear water bottle out and down towards the camera. She stands normally, upright, NOT upside down. Nobody else in the frame, no man, no faces but hers. {HANDS} {NOTEXT}
- purpose: «отлично. значит, работал.» — второй кадр страницы, другой ракурс после bench_dead
- time: morning
- yara: 0.50 0.35

### bench_pov
Быстрая правка (2026-12-08): remove the background and exercise equipment (make it white); keep only the girl, bottle, legs of both persons, barbell. add a manpu near bottle (she suggest him to drink).
- world: irl
- purpose: «отлично. значит, работал.» — второй кадр страницы, другой ракурс после bench_dead
- time: morning
- yara: 0.50 0.35
- gen: edit bench_pov_e1
- prompt: {QUICK_EDIT} remove the background and exercise equipment (make it white); keep only the girl, bottle, legs of both persons, barbell. add a manpu near bottle (she suggest him to drink).

### reception
Ресепшен у входа (за камерой `gym.webp`): стойка, скучающая админ, терминал; Яра облокотилась.
- gen: ref, 1216x832
- world: irl
- refs: gym_wide docs/characters/yara/yara-fit.png docs/characters/owner/papik-irl-full.png
- phone: other
- prompt: New panel for the same anime manga, the same gym as the first image (light green walls, black rubber floor, fluorescent lamps, {MORNING}), now the reverse view towards the entrance: a small reception counter of light wood by a glass entrance door, a card payment terminal on the counter, a bored young woman administrator in a black polo behind it looking at her own phone, a blank price board on the wall with no writing. {YARA_GYM} (second image) leans on the counter with one elbow, talking to him with a deadpan face. {PAPIK_GYM} (third image), sweaty, a towel on his neck, stands at the counter, hesitating. {HANDS} {NOTEXT}
- purpose: «полгода выгодней. я не продаю. я считаю.»
- shows: стойка; терминал; админ; Яра облокотилась; он мнётся
- time: morning

### card_tap
Крупно: его телефон у терминала, на телефоне уведомление банка (рисует движок).
- gen: ref, 1216x832
- world: irl
- refs: reception docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga. Close-up on the reception counter of the first image: his right hand (a thin gold bracelet on the RIGHT wrist) holds his phone just above the card payment terminal, the phone screen facing the viewer; the counter wood and the terminal below, the blurred reception behind. Only what is in the first image, nothing new. {IPHONE} {BLANKSCREEN} {HANDS} {NOTEXT}
- purpose: оплата: 12 000 ₽, абонемент на полгода (потом мешает переезду)
- shows: телефон у терминала
- screen: 0.318 0.383 0.366 0.249
- time: morning

### door_out
Стеклянная дверь: он уходит, она остаётся доделать своё, машет гантелей/ладонью.
- gen: ref, 1216x832
- world: irl
- refs: reception docs/characters/yara/yara-fit.png docs/characters/owner/papik-irl-full.png
- phone: other
- prompt: New panel for the same anime manga, the reception and the glass entrance door of the first image, {MORNING}. {PAPIK_GYM} (third image), a towel on his neck, the water bottle in his hand, pushes the glass door open, half turned back, a tired small smile. {YARA_GYM} (second image) stands a few steps behind him in the gym, hands on her hips, nodding him off with a little sideways nod. The administrator still looks at her phone behind the counter. {HANDS} {NOTEXT}
- purpose: прощание вт: «в четверг в семь»
- time: morning

### yara_alone_e1
Страница с её стороны: она одна у рамы, становая тяга, взгляд на дверь, куда он ушёл.
- gen: ref, 1216x832
- world: irl
- refs: rack_bar docs/characters/yara/yara-fit.png docs/characters/yara/yara-face.png
- prompt: New panel for the same anime manga, the power rack and mirrors of the first image, {MORNING}, the gym almost empty now. {YARA_GYM} (second and third images) stands alone holding a loaded barbell at her hips at the top of a deadlift, but her head is turned sharply to her left, her face in profile looking out of the left edge of the frame (towards the entrance), NOT at the viewer, a quiet thoughtful face, not smiling. Her reflection in the mirror. A lot of empty floor around her. Nobody else near. {HANDS} {NOTEXT}
- purpose: её мысли: «сам пришёл», «дойдёт ли до четверга»
- shows: она одна; гриф у бёдер; смотрит на вход
- time: morning

### yara_alone_e2
Быстрая правка (2026-12-08): remove the person to the right in the reflection
- world: irl
- purpose: её мысли: «сам пришёл», «дойдёт ли до четверга»
- shows: она одна; гриф у бёдер; смотрит на вход
- time: morning
- gen: edit yara_alone_e1
- prompt: {QUICK_EDIT} remove the person to the right in the reflection

### yara_alone
Быстрая правка (2026-12-08): remove the person to the right
- world: irl
- purpose: её мысли: «сам пришёл», «дойдёт ли до четверга»
- shows: она одна; гриф у бёдер; смотрит на вход
- time: morning
- gen: edit yara_alone_e2
- prompt: {QUICK_EDIT} remove the person to the right

## Четверг

### sore_bed
Чт, рассвет: он пытается встать, всё болит.
- gen: edit alarm
- world: irl
- prompt: {EDIT_STYLE} Change only the man and the phone: he now lies half off the bed on his back, trying to sit up, frozen halfway with a face of comic agony, eyes squeezed, teeth gritted, both arms stiff, one leg sticking out stiffly; short thin black manga tremble lines around his thighs and arms, two big sweat drops. The phone lies lit on the duvet beside him. The room and the dawn light stay the same. {IPHONE} {HANDS} {NOTEXT}
- purpose: четверг: крепатура, смешно и честно
- time: morning

### sore_shoes
Прихожая: нагнуться к кедам не может; телефон на полке тёмный.
- gen: edit shoes
- world: irl
- prompt: {EDIT_STYLE} Change only the man and the phone: he now stands bent stiffly at the waist, unable to crouch, reaching down towards his untied sneaker with one trembling arm, legs straight and stiff, a pained face, short tremble lines around his legs. The small phone on the shoe shelf is now dark (screen off). Everything else stays the same. {HANDS} {NOTEXT}
- purpose: «кеды стали дальше» — путь в зал второй раз
- time: morning

### gym_walk
Он входит в зал, идёт «пингвином»; она у гантелей смеётся.
- gen: edit gym_wide
- world: irl
- prompt: {EDIT_STYLE} Change only the two people: in the foreground the man (seen from behind) now walks stiffly with straight legs like a penguin, slightly bent, one hand on his lower back, short thin black tremble lines around his legs. The woman by the dumbbell rack no longer waves: she covers her mouth with one hand, laughing, eyes closed in a grin. Nobody on the treadmills. Everything else stays the same. {HANDS} {NOTEXT}
- purpose: «о. дошёл.» — второй раз, с болью
- time: morning

### legpress
Жим ногами: он стонет, она сидит рядом на корточках, считает.
- gen: ref, 1216x832
- world: irl
- refs: gym_wide docs/characters/yara/yara-fit.png docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga, the gym of the first image, {MORNING}: the leg press machine by the left wall, the camera looking towards the far windows exactly as in the first image (late autumn outside: grey panel blocks and bare trees, NO snow). {PAPIK_GYM} (third image) half-lies in the seat pushing the platform with his feet, a face of suffering. {YARA_GYM} (second image) squats beside the machine, elbows on her knees, counting on her fingers with a calm, slightly amused face. {HANDS} {NOTEXT}
- purpose: «мышцы растут. или ты умираешь»
- time: morning

### talk_bench
Между подходами: оба сидят на скамье у окна, полотенца, бутылки; она говорит, глядя в окно.
- gen: ref, 1216x832
- world: irl
- refs: gym_wide docs/characters/yara/yara-fit.png docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga, the gym of the first image, {MORNING}: a low bench by the panoramic windows (grey panel blocks and bare trees outside, the pale morning sky). {YARA_GYM} (second image) and {PAPIK_GYM} (third image) sit side by side on the bench, a little apart, both resting between sets: she leans forward, elbows on her knees, a water bottle hanging from her fingers, looking out of the window, talking; he holds a towel on his neck and looks at her. Side view, the window light on them. {HANDS} {NOTEXT}
- purpose: настоящий разговор: гараж, мама, юрфак
- shows: двое на скамье у окна; она смотрит в окно
- time: morning

### talk_yara
Она крупно у окна, серьёзная.
- gen: ref, 1216x832
- world: irl
- refs: talk_bench docs/characters/yara/yara-face.png
- prompt: New panel for the same anime manga, the bench by the window of the first image, {MORNING}. Close-up of {YARA_GYM} (second image), shoulders up, in profile turning to three-quarter, looking out of the window, serious, a little tired, the window light on her freckles, a loose strand of hair. {NOTEXT}
- purpose: мама, юрфак, «легло — значит легло»
- time: morning

### talk_yara_soft
Она смотрит на него, мягкая полуулыбка.
- gen: edit talk_yara
- world: irl
- prompt: {EDIT_STYLE} Change only her face: she now turns her head to look straight at the viewer (at him), a small warm half-smile, soft eyes. Everything else stays the same. {NOTEXT}
- purpose: «и тебе нравится.» / после его честного ответа
- time: morning

### talk_yara_away
Она отворачивается к окну, без улыбки.
- gen: closeup talk_yara 0.1167 0 0.5 0.5581
- world: irl
- prompt: {EDIT_STYLE} Change only her face: she now looks down and away, lips pressed in a flat line, a little closed off, disappointed. Everything else stays the same. {NOTEXT}
- purpose: после «ничего интересного»
- time: morning

### talk_papik
Он крупно у окна, честно.
- gen: ref, 1216x832
- world: irl
- refs: talk_bench docs/characters/owner/papik.png docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga, the bench by the window of the first image, {MORNING}. Close-up of {PAPIK_GYM} (second and third images), shoulders up, a towel on his neck, looking down at his hands, then up, a quiet honest unsure face, the window light on one side of his face. {NOTEXT}
- purpose: его ответ «чем ты живёшь»
- time: morning

### talk_papik_ask
Его лицо: любопытный, подался к ней.
- purpose: его вопросы («и как?», «почему?»)
- gen: edit talk_papik
- world: irl
- time: morning
- prompt: {EDIT_STYLE} Change only his face and head: his eyebrows are raised high, his eyes wide open and attentive, looking toward the left edge of the frame (at the woman off-frame), his head tilted slightly and leaning a little forward towards the left, his mouth slightly open as if asking a question. Everything else stays exactly the same: the towel, the window light, the bench, his clothes, his hair. {NOTEXT}

### talk_papik_wry
Его лицо: кривая усмешка, отводит глаза.
- purpose: «рутину заменят», «с людьми разучился», «давай без работы»
- gen: edit talk_papik
- world: irl
- time: morning
- prompt: {EDIT_STYLE} Change only his face and head: a crooked rueful half-smile with one corner of the mouth raised, his eyes sliding away to the side and down, eyebrows slightly drawn together, a small exhale through the nose, the look of a man admitting something awkward about himself. Everything else stays exactly the same: the towel, the window light, the bench, his clothes, his hair. {NOTEXT}

### spot
Жим лёжа: он на скамье, она страхует над его головой.
- gen: ref, 1216x832
- world: irl
- refs: rack_bar docs/characters/yara/yara-fit.png docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga, the barbell bench in front of the mirrors of the first image, {MORNING}. {PAPIK_GYM} (third image) lies on the bench pressing a light barbell (one small plate on each side) up from his chest, straining, red face. {YARA_GYM} (second image) stands behind his head as a spotter, leaning over, her two hands held open just under the bar without touching it, looking down at him, focused. {HANDS} {NOTEXT}
- purpose: «последний. сам. я только рядом.»
- shows: он жмёт; её руки под грифом, не касаются
- time: morning

### spot_up
Гриф наверху: руки прямые, её ладони раскрыты в сантиметре.
- gen: edit spot
- world: irl
- prompt: {EDIT_STYLE} Change only this: the bar is now at the top, his arms fully straight and locked, his face a gasping triumphant grin with closed eyes; her open hands still hover just under the bar, not touching, and she smiles down at him. Short thin black manga burst lines around the bar. {HANDS} {NOTEXT}
- purpose: сам выжал: маленький триумф
- time: morning

### stretch
Она тянется у зеркала (выпад в сторону), он у кулера; часы на стене.
- gen: ref, 1216x832
- world: irl
- refs: gym_wide docs/characters/yara/yara-fit-back.png docs/characters/yara/yara-fit.png docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga, the gym of the first image, {MORNING}: the right corner with the wall of mirrors, the water cooler and the round wall clock. {YARA_GYM} (second and third images) stretches in front of the mirrors in a deep side lunge, seen from behind in three-quarter view, one leg straight to the side, her hands on her bent knee, the leggings tight on her round firm athletic butt and strong legs, glancing back over her shoulder with a teasing look. By the water cooler {PAPIK_GYM} (fourth image) drinks from a paper cup and pointedly looks at the ceiling. {HANDS} {NOTEXT}
- purpose: фансервис + «в субботу я тут в десять»
- shows: она тянется со спины; он у кулера смотрит в потолок; часы
- time: morning

### fist
У стеклянной двери: кулак в кулак.
- gen: ref, 1216x832
- world: irl
- refs: door_out docs/characters/yara/yara-fit.png docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga, the glass entrance door of the first image, {MORNING}. Medium close-up: {YARA_GYM} (second image) and {PAPIK_GYM} (third image) bump fists at the door; she grins, he smiles tiredly. Two hands meet in the middle of the frame, each with five fingers. {HANDS} {NOTEXT}
- purpose: «до субботы, блиноподаватель»
- time: morning

### street_out
На улице: он идёт от зала, утреннее солнце, деревянные ноги, лёгкая улыбка.
- gen: ref, 1216x832
- world: irl
- refs: docs/locations/city/street.webp docs/characters/owner/papik-irl-out.png docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga. The street of the first image (old five-storey brick blocks, shop fronts with blank signs, trees with the last yellow leaves, parked cars) but in the clear cold MORNING: low bright sun, long shadows, pale blue sky. {PAPIK_GYM} (third image) with a black zip hoodie thrown on over the tank top (second image) walks along the pavement towards the viewer, stiff-legged, a towel sticking out of his hoodie pocket, the water bottle in his hand, a small involuntary smile, squinting at the sun. {HANDS} {NOTEXT}
- purpose: «всё болит. …нормально.» — конец главы
- time: morning

## Долг по арту (reader pass «Абонемент»)
- `stretch`: синяя краска на её щеке только на этом кадре (на остальных страницах щёки чистые). Сейчас кадр обрезан ниже лица (`.focus`/`.zoom` в Gym.cpp, lastSet); перерисовать edit-вариантом без краски на щеке и вернуть полный кадр.
- `shoes`, `door_turn`: на крючке тёмная куртка, а он уходит в майке (обрезано кропом, куртка остаётся за кадром); на последней странице (`street_out`) он в чёрной толстовке. Если нужен показ «надел куртку у выхода» — отдельный кадр.

## Вторник: зеркало коридора (её мир, после его ухода)

Цена его «давай. буду в семь» (beforeparty::homebody::GymYes, `kuniMirror` в Gym.cpp): дверь за ним закрылась, Куня одна у зеркала
коридора (то же зеркало, что `01_meeting/02_interlude1/mirror_late`), ищет, что с ней не так. Её мысли: «Уши, хвост,
сиськи, талия» → «Во мне дело». Одета по канону (форма горничной), SFW.

### gym_k_mirror
Куня одна у зеркала в коридоре особняка, утро после его ухода в качалку: щиплет себя за талию, ищет, что с ней не так.
- gen: ref, 832x1216
- world: house
- refs: 01_meeting/02_interlude1/mirror_late docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} The same upper corridor and the same tall gilded mirror on the right wall as the first image, but early morning: pale cold daylight from the window at the end, no moonlight, the wall sconces off. {KUNI} (second image, third for the face; black maid dress with SHORT PUFFED BLACK SLEEVES with a white frill, bare forearms, no cuffs, white frilled apron, maid headband, black stockings, barefoot) stands in front of the mirror in profile, exactly where the girl stands in the first image (the same camera: the long corridor, her full figure in the middle, the mirror on the right wall with her reflection facing her). EXACTLY ONE girl in the corridor plus her one reflection in the mirror: no second girl in the foreground, no duplicate. With both hands she pinches her own waist over the apron, studying her reflection critically; her cat ears are lowered a little, her tail hangs still. In the mirror her face: lips pressed, eyes searching her own body. Nobody else, no cat. {HANDS} {NOTEXT}
- purpose: цена его «давай. буду в семь» (beforeparty::homebody::GymYes): он ушёл в чужие утра, она ищет проблему в своём теле («Уши, хвост, сиськи, талия»)
- needs: h_door
- time: morning

### gym_k_mirror_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit gym_k_mirror
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair (in the room and in the mirror reflection alike): the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, whiskers, clothes, hands, pose, the mirror, the corridor, the light.
- needs: h_door
- time: morning

### gym_k_mirror_waist
- gen: edit gym_k_mirror
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Closer on the mirror only: her reflection from the chest up, her fingers still pinching her waist at the bottom edge, her eyes lowered, a small manga gloom effect over her forehead (dark vertical hatching), ears flattened back. Same girl, same uniform, same morning light. Only HER OWN two hands in the picture (at her waist in the reflection); no other hands, no hands holding the mirror frame, nobody else, no viewer. Nothing new in the frame. {HANDS} {NOTEXT}
- purpose: крупно — «Во мне дело»: реакция крупным планом (mangaka §6)
- time: morning

### gym_k_mirror_waist_pink
After the inv5 cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit gym_k_mirror_waist
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair (in the room and in the mirror reflection alike): the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, whiskers, clothes, hands, pose, the mirror, the corridor, the light.
- time: morning
