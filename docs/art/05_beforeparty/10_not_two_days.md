# Арт: 05_beforeparty/10_not_two_days

Картинки: `data/img/05_beforeparty/10_not_two_days/`, сцены: `story/src/story/05_beforeparty/10_not_two_days/`, список id: `story/src/story/05_beforeparty/10_not_two_days/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch7.md`.

Из `ch7.md`:

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Картинки: `data/img/05_beforeparty/10_not_two_days/`. Сцены — `story/src/story/05_beforeparty/10_not_two_days/`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
`09-epilogues.md`. Фансервис — целомудренная камера (руки, пальцы, волосы). Текста на картинках нет: экраны, записки
и телефоны рисует движок (`screen()`), поэтому у них пустой экран и разметка `- screen:`.
Флешбэки главы 8 — выцветшие (`Tone::MONO`) версии кадров прошлых глав, новых картинок не требуют.

## Общее

- define PAPIK_IRL: the young man from the reference (real-life version): slim, dark chestnut-brown hair with an undercut (shaved left side) and a fringe swept to the right, brown eyes, dark circles under the eyes, white tank top, a thin gold chain necklace without pendant, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist
- define IRL7: New panel for the same anime manga, in the same cold digital anime style as the prologue reference images (clean line art, cool desaturated real-world palette, ordinary modern Russian flat, no candles, no mansion).
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible

## 7.1 Четыре пары и он

### phone_irl_kuni_wave
IRL: «Она смотрит на него снизу вверх. Машет. Пальцами, как кошка лапой» (Balcony).
- gen: edit 05_beforeparty/01_invitation/phone_irl_kuni
- world: irl
- prompt: {EDIT_STYLE} Change only the girl on the phone screen: she looks up out of the screen with a small smile and waves with her fingers curled like a cat's paw. Same girl, same clothes, same hair colours. Everything outside the screen stays exactly the same. {IPHONE}
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: night

## v4: кадры, которые заменили v3

Код `story/src/story/05_beforeparty/10_not_two_days/` и `Edge*.cpp` стоит на новых кадрах ниже. Устаревшие v3-кадры (зонт, `party_enter`, `kuni_window`,
`movie_home`, `irina_*`, мастерская Яры, `ticket`, `bag_shirt`, `nika_call`, `e_kkkk`, `e_*dawn/door/friday`) удалены вместе с файлами.
`pinky` и `e_monitor` остались вспомогательными (`art/base/05_beforeparty/10_not_two_days/`): это исходники правок `pinky_glass` и `e_monitor_morning`.

### phone_irl_kuni_wave_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit phone_irl_kuni_wave
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- world: irl
- avoid: 0.41 0.15 0.20 0.62
- kuni: 0.51 0.35
- time: night

## Сёстры и ИТД: 7.10 «Чаты Куни», «что стало с ними», титры, стингер

Персонажи: `docs/characters/yuki/` (Юки — сестра: внешность Куни, но белые волосы, янтарные глаза, без усов; колокольчик
только у Куни), `docs/characters/itd-chan/` (лисодевочка: рыжие волосы и глаза, лисьи уши и хвост, свободная белая
футболка, чокер «ИТД» без колокольчика). Аватарки — вспомогательные (`art/base/05_beforeparty/10_not_two_days/`), идут в `refs` экранов. Экран
телефона нарисован артом (аватарка, пузырь голосового, цифры длительности — цифры не зависят от языка), текст поверх —
движок (`screen()` + `screenArea()` в сценарии).

### papik_bed_phone_draw
7.7 Nika «ладно, я поняла»: the page repeated the Yara page (7.5) frame by frame, phone_hand + papik_face2_flat (full-w5-G p13/p16, both readers: «копипаста»). He reads her last message in bed in the dark. The first drawing put a watch on each wrist: the base of papik_bed_phone_irl. **Redrawn 2026-12-14** (author: «чтобы окна не было», «слева рука задвоилась» — the old chain kept three arms): the bed and the room are taken from `docs/locations/apartment/bed.webp`, behind the pillow only the dark headboard and a plain wall, exactly two arms; the one watch, the iPhone 15 Pro and the chestnut hair of the old edits (`papik_bed_phone_watch` and the one after it) are in the prompt from the start. The first try is the picture (author: «нормально получилось с первого раза»); the same file is `papik_bed_phone_irl` in the game.
- gen: ref, 1216x832
- world: irl
- refs: 05_beforeparty/02_irina/papik_face2_flat docs/characters/owner/papik-irl-out.png docs/locations/apartment/bed.webp docs/props/iphone/iphone-back.webp
- prompt: {IRL7} Late at night in his small flat. The camera is above the head of the bed, looking down along his body towards his feet: {PAPIK_IRL} (first and second images; NO hoodie, the white tank top with bare arms, no glasses) lies on his back, seen from above: the top of his head on the pillow at the top of the picture, his face in the centre looking straight up at the phone, his shoulders and chest at the bottom of the picture, foreshortened. The bed is the bed of the third image (take ONLY the bed and the room from it, nobody from it): the same plain grey pillow under his head, the same crumpled grey-blue duvet, the same dark headboard and the same plain dark wall behind. He holds his smartphone up above his face in ONE hand, its back towards us, like the phone in the fourth image; the cold blue-white glow of its screen spills around the phone and lights his tired flat face from above. A heavy blank look, no smile. EXACTLY TWO ARMS, one on each side of the picture, and no other arm, elbow or hand anywhere: on the LEFT side of the picture exactly ONE arm, his right arm, rises from the bottom-left corner up to the phone, ONE thin gold bracelet on that wrist and NO watch, its hand grips the near edge of the phone; on the RIGHT side of the picture his left arm is bent and rests on the pillow beside his head, exactly ONE silver wristwatch on that wrist and NO bracelet, its relaxed hand loosely holds a fold of the duvet. The room is dark and quiet, lit like the third image (soft cold blue-grey darkness), and by the phone on his face: behind the pillow there is only the dark headboard and the plain dark wall. NO window, no curtains, no city lights, no cat, no second phone. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.40 0.21 0.22 0.42; 0.28 0.09 0.26 0.32
- papik: 0.50 0.50
- time: night

### papik_bed_phone_watch
papik_bed_phone_draw with one watch: he wears the silver watch on his left wrist only. It drew a third arm: the base of papik_bed_phone_irl. The drawing before the redraw of 2026-12-14, kept as history: nothing is made from it now.
- frozen: the drawing before the redraw of 2026-12-14, kept as history (its source papik_bed_phone_draw is a new picture now)
- gen: edit papik_bed_phone_draw
- world: irl
- prompt: {EDIT_STYLE} Change only his RIGHT wrist (the hand holding the phone, on the left side of the picture): REMOVE the silver wristwatch from it, there is only the thin gold bracelet on that wrist now, bare skin where the watch was. The silver watch on his other wrist (the right side of the picture) stays. Everything else stays exactly the same: his face, the phone, the bed, the pillow, the tank top, the chain, the dark room, the cold screen light. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.02 0.02 0.40 0.30
- papik: 0.50 0.55
- time: night

### papik_bed_phone_irl
papik_bed_phone_watch had three arms: a second left arm with a second gold bracelet lay along the pillow behind the hand holding the phone (reader review full-w6-G p16). **Redrawn 2026-12-14** (author: «чтобы окна не было», «слева рука задвоилась»; the old edit from papik_bed_phone_watch never removed the arm, and the author's own retry of it in the redraw window drew it again): this is `papik_bed_phone_draw` after its redraw, its first try, put here as is — no window behind the pillow, two arms.
- frozen: the author's pick of the papik_bed_phone_draw redraw (2026-12-14): the same file as the base, put in the game as is
- gen: ref, 1216x832
- world: irl
- refs: 05_beforeparty/02_irina/papik_face2_flat docs/characters/owner/papik-irl-out.png docs/locations/apartment/bed.webp docs/props/iphone/iphone-back.webp
- prompt: {IRL7} Late at night in his small flat. The camera is above the head of the bed, looking down along his body towards his feet: {PAPIK_IRL} (first and second images; NO hoodie, the white tank top with bare arms, no glasses) lies on his back, seen from above: the top of his head on the pillow at the top of the picture, his face in the centre looking straight up at the phone, his shoulders and chest at the bottom of the picture, foreshortened. The bed is the bed of the third image (take ONLY the bed and the room from it, nobody from it): the same plain grey pillow under his head, the same crumpled grey-blue duvet, the same dark headboard and the same plain dark wall behind. He holds his smartphone up above his face in ONE hand, its back towards us, like the phone in the fourth image; the cold blue-white glow of its screen spills around the phone and lights his tired flat face from above. A heavy blank look, no smile. EXACTLY TWO ARMS, one on each side of the picture, and no other arm, elbow or hand anywhere: on the LEFT side of the picture exactly ONE arm, his right arm, rises from the bottom-left corner up to the phone, ONE thin gold bracelet on that wrist and NO watch, its hand grips the near edge of the phone; on the RIGHT side of the picture his left arm is bent and rests on the pillow beside his head, exactly ONE silver wristwatch on that wrist and NO bracelet, its relaxed hand loosely holds a fold of the duvet. The room is dark and quiet, lit like the third image (soft cold blue-grey darkness), and by the phone on his face: behind the pillow there is only the dark headboard and the plain dark wall. NO window, no curtains, no city lights, no cat, no second phone. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.40 0.21 0.22 0.42; 0.28 0.09 0.26 0.32
- papik: 0.50 0.50
- time: night

## 7.7 the clickers of the move: «переезд» и «одиночество»

### foe_moscow
«переезд»: белый громила из мема «bigger fish» (больше и тяжелее `foe_laziness`) в фуражке проводника, с огромным потёртым чемоданом на цепи, намотанной на кулак. Вырезка поверх `clicker_irl_room_empty`, надпись рисует движок.
Сделан вручную: openrouter (gemini) по `docs/characters/foes/bigger-fish-ref.webp` и `foe_laziness` на зелёном (`art/base/05_beforeparty/10_not_two_days/foe_moscow_green.webp`), вырезан `python3 -I tools/art/chroma_key.py art/base/05_beforeparty/10_not_two_days/foe_moscow_green.webp data/img/05_beforeparty/10_not_two_days/foe_moscow.webp 1200`.
- frozen: hand-made (green background + tools/art/chroma_key.py cutout)
- gen: ref, 832x1216
- time: none
- refs: docs/characters/foes/bigger-fish-ref.webp art/base/02_world/02_workshop/foe_laziness_green.webp
- prompt: Draw one new character in exactly the crude simple web-comic meme style of the reference images: thick wobbly black outlines, flat pure white body with light grey shading. A colossal hulking menacing muscular brute, even bigger, wider and heavier than the brute in the second reference image, full body, facing the viewer, legs apart, absurdly huge shoulders and arms. Stern heavy brow, angry dark eyes, a flat-top conductor cap with a small plain badge (no letters). In his right hand a gigantic battered travel suitcase with belt straps and corner guards, on a thick iron chain wrapped around his fist, as big as his torso. Left fist clenched. Whole figure fits with margin. Background flat pure green #00FF00, no shadow, no floor. No text, no letters.

### foe_moscow_windup
Время вышло: чемодан за цепь вверх над головой, обе руки (первый кадр замаха). Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/05_beforeparty/10_not_two_days/foe_moscow_windup_green.webp data/img/05_beforeparty/10_not_two_days/foe_moscow_windup.webp 1200`.
- frozen: hand-made (green background + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/05_beforeparty/10_not_two_days/foe_moscow_green.webp
- prompt: Edit: the brute lifts the huge suitcase by its chain STRAIGHT UP HIGH ABOVE HIS HEAD with BOTH hands gripping the chain, both arms fully stretched upwards, leaning back slightly, legs planted wide, facing the viewer. Keep the same character, crude web-comic meme style, same cap, same suitcase. Background flat pure green #00FF00. No text, no motion lines.

### foe_moscow_swing
Второй кадр: чемодан на вытянутой цепи летит дугой на тебя. Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/05_beforeparty/10_not_two_days/foe_moscow_swing_green.webp data/img/05_beforeparty/10_not_two_days/foe_moscow_swing.webp 1200`. Gemini оставлял второй чемодан у ноги, пока в промпте не появилось «exactly ONE suitcase, floor empty».
- frozen: hand-made (green background + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/05_beforeparty/10_not_two_days/foe_moscow_green.webp
- prompt: Edit: the brute whirls the huge suitcase on its long chain: the suitcase flies at the end of the stretched chain in a big arc towards the viewer, big and close from foreshortening, in front of and to the right of his body. He holds the chain end with his right hand wrapped in chain; his left hand is an empty clenched fist, NO suitcase on the floor and NO second suitcase, exactly ONE suitcase in the picture. Body twisted into the blow, leaning forward, glaring at the viewer. Same character and style. Background flat pure green #00FF00. No text, no motion lines.

### foe_moscow_impact
Удар: чемодан огромный в кадре, угол прямо на тебя; за ним злое лицо под фуражкой. Дальше белая вспышка и тряска (движок). Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/05_beforeparty/10_not_two_days/foe_moscow_impact_green.webp data/img/05_beforeparty/10_not_two_days/foe_moscow_impact.webp 1200`.
- frozen: hand-made (green background + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/05_beforeparty/10_not_two_days/foe_moscow_green.webp
- prompt: Edit: the moment of IMPACT from the victim's point of view: the ONE huge suitcase is big in the foreground in the lower and middle part of the image, corner guards pointing at the viewer, strong foreshortening, but the whole suitcase SMALLER than the frame and fully visible with clear green margin left, right and bottom; behind it the brute leans in towards the viewer, angry face under the cap, both hands on the chain. Same character and style. Background flat pure green #00FF00. No text, no motion lines.

### foe_alone
«одиночество»: финальный босс, самый большой громила. Референс автора (мем Julius Augustus): белая кривая надетая маска со стежками, улыбка и чёрные дорожки слёз, на лысой белой голове видны край маски и резинка, шипастая деревянная дубина на плече. Цепи крестом на груди и кандалы на запястьях, на цепях висят серые силуэты-«друзья». Без капюшона. Вырезан `python3 -I tools/art/chroma_key.py art/base/05_beforeparty/10_not_two_days/foe_alone_green.webp data/img/05_beforeparty/10_not_two_days/foe_alone.webp 1200`. Остальные кадры — edit от этой базы (фрейм выбран автором из трёх вариантов, 2026-11-26).
- frozen: hand-made (green background + chroma_key cutout)
- gen: ref, 832x1216
- time: none
- refs: docs/characters/foes/bigger-fish-ref.webp art/base/02_world/02_workshop/foe_laziness_green.webp
- prompt: Draw one character in exactly the crude simple web-comic meme style of the reference image (huge white brute with a mask and a spiked club): thick wobbly black outlines, flat white body with light grey shading, absurdly huge muscular shoulders and arms, small head. FINAL BOSS, filling almost the whole frame, full body, facing the viewer, legs apart, whole figure fits with margin. The mask is worn CROOKEDLY: tilted about 25 degrees, shifted off-centre so a strip of the white bald head shows past one edge, a thin black elastic strap around the side of the head. Smooth white mask with a vertical row of tiny stitch dots, two hollow black eye holes with short black tear streaks and a wide creepy fixed SMILE (thin black slit curved upward). No hood. Thick black iron chains with shackles on both wrists and crossed over the chest, small flat grey human silhouettes dangling from the chains. In his right hand, on his shoulder, a huge battered wooden club studded with black iron spikes. Background flat pure green #00FF00, no floor. No text.

### foe_alone_windup
Время вышло: дубина вертикально над головой обеими руками. Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/05_beforeparty/10_not_two_days/foe_alone_windup_green.webp data/img/05_beforeparty/10_not_two_days/foe_alone_windup.webp 1200`. Gemini держал дубину горизонтально одной рукой; вышло у `openai/gpt-5.4-image-2` (тело вышло уже и меньше базы).
- frozen: hand-made (openai/gpt-5.4-image-2 edit + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/05_beforeparty/10_not_two_days/foe_alone_green.webp
- prompt: Edit: the brute raises the spiked wooden club straight UP, VERTICALLY upright with the spiked fat head at the TOP, gripping the handle with BOTH hands stacked in front of his face, both arms stretched up, like a lumberjack about to chop; NOT horizontal, NOT on his shoulder. Exactly ONE club. Same character: crookedly worn smiling mask, crossed chains, grey silhouettes. Background flat pure green #00FF00. Whole figure fits with margin. No text.

### foe_alone_swing
Второй кадр: дубина идёт вниз-вперёд на тебя, цепи летят, маска скалится. Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/05_beforeparty/10_not_two_days/foe_alone_swing_green.webp data/img/05_beforeparty/10_not_two_days/foe_alone_swing.webp 1200`. Без «ровно ОДНА дубина, плечо пустое» gemini оставляет вторую дубину на плече.
- frozen: hand-made (green background + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/05_beforeparty/10_not_two_days/foe_alone_green.webp
- prompt: Edit: the brute is mid-SWING: exactly ONE spiked club swings down and forward towards the viewer in a big arc held in both hands in front of his body, big and close from foreshortening, body twisted into the blow, leaning forward, grinning mask glaring at the viewer, chains flying. The shoulder is EMPTY: NO second club. Same character. Background flat pure green #00FF00. Whole figure fits with margin. No text.

### foe_alone_impact
Удар: шипастая голова дубины огромная на переднем плане шипами на тебя, за ней нависает босс. Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/05_beforeparty/10_not_two_days/foe_alone_impact_green.webp data/img/05_beforeparty/10_not_two_days/foe_alone_impact.webp 1200`. Вышло у `openai/gpt-5.4-image-2` (gemini оставлял вторую дубину на плече).
- frozen: hand-made (openai/gpt-5.4-image-2 edit + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/05_beforeparty/10_not_two_days/foe_alone_green.webp
- prompt: Edit: the moment of IMPACT from the victim's point of view: exactly ONE huge spiked wooden club, its fat spiked head big in the foreground, spikes pointing at the viewer, strong foreshortening, but the whole club head smaller than the frame with green margin; behind it the brute leans in, both hands on the handle, smiling crooked mask above the club. His shoulder is EMPTY: no second club. Same character. Background flat pure green #00FF00. No text.

### foe_alone_landing
Босс падает в арену сверху: колени согнуты, цепи и силуэты тянутся вверх, над головой тонкие манга-линии скорости. Падение анимирует движок. Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/05_beforeparty/10_not_two_days/foe_alone_landing_green.webp data/img/05_beforeparty/10_not_two_days/foe_alone_landing.webp 1200`.
- frozen: hand-made (green background + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/05_beforeparty/10_not_two_days/foe_alone_green.webp
- prompt: Edit: the brute is in MID-AIR falling from above and about to land, facing the viewer, both knees bent, feet below him, arms down at his sides, the spiked club in his right hand pointing down and fully inside the frame. Chains and silhouettes trail upward. Several thin black manga speed lines above him pointing up. Same character. Background flat pure green #00FF00. No text.

### clicker_irl_room_empty
Фон кликера главы 7: IRL-комната Папика ночью (холодный синий свет окна и мониторов, стол с двумя мониторами и системником, кресло, кровать справа), без людей; посередине и внизу широкий пустой пол, где стоят громилы. Сжат до 1216x832.
- frozen: hand-made (openrouter edit of papik_bed_phone_irl with docs/locations/apartment as reference)
- gen: ref, 1216x832
- time: night
- phone: none
- refs: data/img/05_beforeparty/10_not_two_days/papik_bed_phone_irl.webp docs/locations/apartment/apartment.webp
- prompt: Edit: remove all people from this room: nobody in the image, no hands, no phone. Show an EMPTY small cluttered flat room at night, cold blue palette from the window light and monitors, wide landscape view; the bed with grey pillow and crumpled duvet on the right, the curtained window with city lights at the back left. The middle of the picture and the whole lower half is a wide clear empty floor area. Same drawing style, same night lighting as the first image. No text.

### clicker_papik_irl
Папик со спины для кликера главы 7 в домашнем IRL-виде (белая майка, серые спортивные штаны, цепочка на шее, часы слева, браслет справа) вместо особняка `clicker_papik`. Правкой `art/base/02_world/02_workshop/clicker_papik_green.webp` с `docs/characters/owner/papik-irl-full.png` (одежда): `python3 -I tools/art/chroma_key.py --keep-frame art/base/05_beforeparty/10_not_two_days/clicker_papik_irl_green.webp data/img/05_beforeparty/10_not_two_days/clicker_papik_irl.webp 1200`. Холст чуть мельче и выше, чем у кадров ударов (макушка выше на ~3%).
- frozen: hand-made (openai/gpt-5.4-image-2 edit of the green clicker_papik + chroma_key --keep-frame)
- gen: ref, 832x1216
- time: none
- refs: art/base/02_world/02_workshop/clicker_papik_green.webp docs/characters/owner/papik-irl-full.png
- prompt: Redraw the FIRST image exactly: identical pose, framing, scale and position, same drawing style, same flat pure green #00FF00 background, same cut at the bottom edge. Change ONLY the clothes: the black shirt becomes a plain white sleeveless tank top (bare arms and shoulders, thin gold chain at the neck) and the black trousers become loose light grey sweatpants (second image: the same man in this outfit, clothes only). Keep the silver watch on his left wrist and the thin gold bracelet on his right wrist. No text.

### clicker_papik_irl_punch_right
Удар правой в домашнем IRL-виде: тот же кадр, что `clicker_papik_punch_right`, но в белой майке и серых штанах. Правкой `art/base/02_world/02_workshop/clicker_papik_punch_right_green.webp` (`openai/gpt-5.4-image-2`, gemini терял позу и рисовал лишние руки), вырезан `python3 -I tools/art/chroma_key.py --keep-frame art/base/05_beforeparty/10_not_two_days/clicker_papik_irl_punch_right_green.webp data/img/05_beforeparty/10_not_two_days/clicker_papik_irl_punch_right.webp 1200`.
- frozen: hand-made (openai/gpt-5.4-image-2 edit + chroma_key --keep-frame)
- gen: ref, 832x1216
- time: none
- refs: art/base/02_world/02_workshop/clicker_papik_punch_right_green.webp art/base/05_beforeparty/10_not_two_days/clicker_papik_irl_green.webp
- prompt: Redraw the FIRST image exactly: identical pose (same twisted torso, arm and fist positions, head angle), framing, scale, style, flat pure green #00FF00 background, same cut at the bottom, two arms. Change ONLY the clothes: black shirt becomes a plain white sleeveless tank top with thin gold chain at the neck, black trousers become loose light grey sweatpants (second image: same man in this outfit). Keep the silver watch on his left wrist and the thin gold bracelet on his right wrist. No text.

### clicker_papik_irl_punch_left
Удар левой в домашнем IRL-виде: тот же кадр, что `clicker_papik_punch_left`, но в белой майке и серых штанах. Правкой `art/base/02_world/02_workshop/clicker_papik_punch_left_green.webp` (`openai/gpt-5.4-image-2`, gemini терял позу и рисовал лишние руки), вырезан `python3 -I tools/art/chroma_key.py --keep-frame art/base/05_beforeparty/10_not_two_days/clicker_papik_irl_punch_left_green.webp data/img/05_beforeparty/10_not_two_days/clicker_papik_irl_punch_left.webp 1200`.
- frozen: hand-made (openai/gpt-5.4-image-2 edit + chroma_key --keep-frame)
- gen: ref, 832x1216
- time: none
- refs: art/base/02_world/02_workshop/clicker_papik_punch_left_green.webp art/base/05_beforeparty/10_not_two_days/clicker_papik_irl_green.webp
- prompt: Redraw the FIRST image exactly: identical pose (same twisted torso, arm and fist positions, head angle), framing, scale, style, flat pure green #00FF00 background, same cut at the bottom, two arms. Change ONLY the clothes: black shirt becomes a plain white sleeveless tank top with thin gold chain at the neck, black trousers become loose light grey sweatpants (second image: same man in this outfit). Keep the silver watch on his left wrist and the thin gold bracelet on his right wrist. No text.

## «Не на два дня» (нед. 2, чт вечер): его вечер, её кухня, после билета

Четверг, три дня после Москвы, вечер (в конце осени уже темно в семь). Сначала он: работа кончилась, рубашка из
поездки висит выстиранная. Потом она в Москве: мама на телефоне, на столе две кружки (её с отбитой ручкой и его
синяя, из которой он пил у неё), она решает позвонить. Про кружки — ни слова, только кадр. После боссов — реакция:
он садится на кровати, кот, Ника отвечает на «взял».

- define NIKA7: Nika, exactly the young woman of the Nika reference images: a messy shoulder-length dark ash-BROWN choppy bob with blunt ragged bangs (NOT green, NOT teal), grey-green eyes, sharp straight eyebrows, slight shadows under the eyes, a small silver ring in one ear, an oversized faded dark-green hoodie, black over-ear headphones around her neck, baggy grey jeans

### desk_evening
Его сторона перед звонком: рабочий день кончился, он откидывается в кресле, на мониторе — код (текст рисует движок).
На ручке окна на плечиках висит чёрная рубашка из поездки, выстиранная. Тот же стол, что на созвонах с Никой.
- purpose: он работает, а не бездельничает; Москва висит на окне рубашкой
- gen: edit 05_beforeparty/05_one_shirt/nika_call_flat
- world: irl
- refs: docs/characters/owner/papik-irl-full.png docs/characters/cat/cat.png
- prompt: {EDIT_STYLE} The same room, desk, monitors, PC tower with the sleeping cat and the young man seen from behind, the same camera. Change: the laptop is now CLOSED (its lid shut, no call, no woman anywhere); the big monitor behind it shows a dark code editor, its screen otherwise a plain flat dark grey-blue, no text, no letters. The young man leans back in his chair stretching, both hands clasped behind his head, elbows out, a tired end-of-the-workday stretch. In the window on the left: a dark late-autumn evening with city lights, NO rain; on the window handle hangs a black button-up shirt on a plastic hanger, freshly washed. {HANDS} {NOTEXT} {KAWAII7}
- screen: 0.51 0.36 0.24 0.12
- has: cat
- papik: 0.52 0.55
- time: night

### shirt_hold
Он встал из-за стола и снял рубашку с ручки окна: держит её на плечиках перед собой, смотрит. Не нюхает, просто держит.
- purpose: скучает по Москве, без слов
- gen: edit desk_evening
- world: irl
- refs: docs/characters/owner/papik-irl-full.png
- prompt: {EDIT_STYLE} The same room, desk, closed laptop, monitors, PC tower with the sleeping cat, the same dark evening window, the same camera. Change: the chair is empty and turned a little; the young man of the second image (white tank top, gold chain, silver wristwatch on his LEFT wrist, thin gold bracelet on his RIGHT wrist) now stands by the window on the left in three-quarter view, holding the black button-up shirt on its plastic hanger up in front of him with one hand, the other hand smoothing its sleeve; he looks at the shirt with a quiet, lost little smile. Exactly one person, two hands. {HANDS} {NOTEXT} {KAWAII7}
- has: cat
- papik: 0.31 0.22
- time: night

### nika_kitchen_mum
Её сторона: та же кухня, что в эпилоге (`99_endings/jump_nika/nika_kitchen_moscow`), его нет. Она одна, телефон
зажат плечом у уха (мама), закатывает глаза; чайник; на столе две кружки: её зелёная с отбитой ручкой перед ней и его
синяя напротив, на его месте. Ноутбук закрыт.
- purpose: её вечер; мама на телефоне; вторая кружка на его месте, никто про неё не говорит
- gen: edit 99_endings/jump_nika/nika_kitchen_moscow
- world: irl
- refs: docs/characters/nika/nika-face.png docs/characters/nika/nika-full.png
- prompt: {EDIT_STYLE} The same small Moscow kitchen at night, the same window with the city lights, the same lamp, kettle, table, the same two mugs on the table in the same places. REMOVE the young man completely: his stool on the right is empty, nobody else in the kitchen. {NIKA7} (second and third images) sits alone at the table on the left as before, but now she holds a smartphone pressed to her ear with her raised shoulder and her hand, talking to her mum: she rolls her eyes up at the ceiling, a crooked tired half-smile, her other hand plays with the chipped handle of the green mug in front of her. The blue mug stands across the table on the empty side, by the empty stool. A closed laptop lies on the table by her elbow. Exactly one person, two hands. {HANDS} {NOTEXT} {KAWAII7}
- phone: other
- nika: 0.29 0.42
- time: night

### nika_mugs
Крупнее: она с телефоном у уха и две кружки на столе, её в руке и его напротив. Про кружки ни слова — кадр наводит, читатель понимает сам.
- purpose: вторая кружка; конец разговора с мамой
- phone: other
- gen: closeup nika_kitchen_mum 0.3305 0.6021 0.48 0.3
- world: irl
- prompt: only what is in the first image, nothing new: two mugs on a small kitchen table, the green mug with a chipped handle and the blue mug, the kettle behind, night window light.
- time: night

### nika_kitchen_laptop
Она договорила с мамой: телефон экраном вниз на столе, ноутбук открыт, она смотрит в него, подперев щёку, чуть
улыбается и косится в сторону (на синюю кружку). Решает позвонить.
- purpose: решает позвонить, «просто как каждый вечер»
- gen: edit nika_kitchen_mum
- world: irl
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The same kitchen, the same girl on the same stool, the same mugs, kettle, window and light. Change: her phone now lies face down on the table; the laptop in front of her is OPEN, its screen facing her (we see the back of the lid and the soft glow on her face). She rests her cheek on one fist and looks sideways across the table at the blue mug, a small unguarded smile she does not notice herself, her other hand on the laptop touchpad. Exactly one person, two hands. {HANDS} {NOTEXT} {KAWAII7}
- phone: other
- nika: 0.27 0.38
- time: night

### nika_kitchen_said
«только не на два дня» — и она слышит, что сказала: крупно, глаза распахнуты, рукав худи у рта, румянец.
- purpose: она сама не знала, что хочет этого, пока не сказала
- phone: other
- gen: edit nika_kitchen_laptop
- world: irl
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The same kitchen and the same girl at the open laptop. Change only her: she has just heard herself say something she did not plan to: her eyes are wide open, surprised at herself, her hand in the long hoodie sleeve pressed over her mouth, a strong pink blush across her cheeks and ears, she sits up straight, still looking at the laptop screen. Same hair, hoodie, headphones. {HANDS} {NOTEXT} {KAWAII7}
- nika: 0.27 0.36
- time: night

### nika_kitchen_never
После «не сейчас» Ника опускает взгляд, сутулится и прячет рот в рукаве. На щеках ещё румянец.
- purpose: смущение остаётся, пока до неё доходит отказ
- phone: other
- gen: edit nika_kitchen_said
- world: irl
- refs: docs/characters/nika/nika-face.png
- prompt: Edit the first image as the next manga panel, matching its exact camera, blue night lighting and cel shading. Nika is alone in the same kitchen. She has just heard a quiet rejection. She lowers her eyes and slightly hunches, with a hurt expression and inner brows gently raised. Retain the blush and keep her hoodie sleeve near her lips. Keep identity, headphones, laptop, empty stool, and space in upper right. No tears, no text.
- nika: 0.27 0.38
- time: night

### nika_kitchen_reply
Её сторона после его «взял»: она в той же кухне читает сообщение, телефон в обеих руках у лица, улыбается во весь рот,
глаза блестят, колени подтянуты на табуретку.
- purpose: её радость, которую он не видит
- gen: edit nika_kitchen_laptop
- world: irl
- refs: docs/characters/nika/nika-face.png
- prompt: {EDIT_STYLE} The same kitchen, the same girl, the same mugs, kettle, open laptop, window and light. Change only her pose and face: she has pulled her knees up onto the stool and holds her phone in both hands close to her face, reading a message on it; a huge helpless grin, eyes shining with happy tears, a pink blush; the phone's back faces us. Exactly one person, two hands. {HANDS} {NOTEXT} {KAWAII7}
- phone: other
- nika: 0.27 0.38
- time: night

### bed_sit_cat_e1
После билета (реакция): он сел на край кровати в тёмной комнате, телефон светится в руках на коленях, кот запрыгнул
рядом и смотрит на него. Та же кровать и окно, что на `papik_bed_phone_irl`.
- purpose: билет куплен; осознаёт; кот — что он оставляет и что заберёт
- gen: ref, 1216x832
- world: irl
- refs: papik_bed_phone_irl docs/characters/owner/papik-irl-full.png docs/characters/cat/cat.png docs/locations/apartment/apartment.webp
- prompt: {IRL7} The same dark bedroom corner as in the first image (the same grey bed linen and pillow, the same night window with city lights behind the bed), now seen from a little further away. The young man of the second image (white tank top, gold chain, silver wristwatch on his LEFT wrist, thin gold bracelet on his RIGHT wrist) sits on the edge of the bed, feet on the floor, elbows on his knees, holding the lit smartphone in both hands low between his knees, its screen facing him; the cold glow lights his face from below; he does not look at the phone but straight ahead into the dark room, stunned, quiet. The golden bengal cat of the third image has jumped onto the bed beside him and sits looking up at his face. Exactly one person with two hands, one cat. {HANDS} {NOTEXT} {IPHONE} {KAWAII7}
- has: cat
- papik: 0.50 0.22
- time: night

### bed_sit_cat
Быстрая правка (2026-12-11): remove the window and шторы on background. adjust lighting accordingly. remove the pillow to the right.
- purpose: билет куплен; осознаёт; кот — что он оставляет и что заберёт
- world: irl
- has: cat
- papik: 0.50 0.22
- time: night
- gen: edit bed_sit_cat_e1
- prompt: {QUICK_EDIT} remove the window and шторы on background. adjust lighting accordingly. remove the pillow to the right.

### cat_look
Кот смотрит на него снизу: «кота — с собой».
- purpose: кот едет с ним (эпилог 🪂 Ника), его первая мысль после билета
- gen: closeup bed_sit_cat 0.55 0.35 0.35 0.45
- world: irl
- prompt: only what is in the first image, nothing new: the golden bengal cat sitting on the bed in the dark, looking up, the man's knee and hand with the glowing phone at the edge.
- has: cat
- time: night

## После билета: зеркало коридора (её мир)

Цена билета «в один конец» (beforeparty::not_two_days::OneWayTicket, конец `tellKuniMove` в MoscowRelocation.cpp): он собран, звонок кончился,
Куня одна у зеркала коридора (`01_meeting/02_interlude1/mirror_late`) в особняке, который скоро опустеет. Её мысли:
«С ней он «дышит». А со мной что — задыхается?» → «Я что, душила его всё это время?» (рука на собственном чокере).
Одета по канону, SFW.

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with short puffed sleeves ending at the upper arm with a small white frill, bare forearms and wrists, no cuffs, with a black bow, white frilled apron, white frilled headband, black stockings

### nt_k_mirror
Ночь после билета «в один конец»: она его собрала, звонок кончился. Она одна у зеркала в особняке, который скоро опустеет.
- gen: ref, 832x1216
- world: house
- refs: 01_meeting/02_interlude1/mirror_late docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {STYLE} The same upper corridor and the same tall gilded mirror on the right wall as the first image at night, moonlight from the window at the end, the corridor behind her long, empty and darker than before. {KUNI} (as in the second image, third for the face; black maid dress with SHORT PUFFED BLACK SLEEVES with a white frill, bare forearms, no cuffs, white frilled apron, maid headband, black stockings, barefoot) stands in front of the mirror hugging her own elbows, shoulders up, seen over her shoulder so that her reflected face is clearly visible; in the reflection her eyes are lowered, her cat ears flat, her tail hanging straight down. Behind her in the mirror the empty corridor. Nobody else, no cat. {HANDS} {NOTEXT}
- purpose: цена билета (beforeparty::not_two_days::OneWayTicket): «С ней он «дышит». А со мной что — задыхается?»
- time: night

### nt_k_mirror_pink
After the inv5 cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit nt_k_mirror
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair (in the room and in the mirror reflection alike): the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, whiskers, clothes, hands, pose, the mirror, the corridor, the light.
- time: night

### nt_k_mirror_close
- gen: edit nt_k_mirror
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Re-frame as a TIGHT CLOSE-UP of the mirror: zoom in so that her reflected face, neck and shoulders fill the whole picture, the corridor out of frame (only a strip of the gilded frame at one edge). In the reflection her right hand now rests on her own black choker at the throat, fingers under the small golden bell, holding it so it does not ring; eyes lowered, ears flat. Only what is in the first image, nothing new. {HANDS} {NOTEXT}
- purpose: «Я что, душила его всё это время?» — рука на собственном чокере
- time: night

### nt_k_mirror_close_pink
After the inv5 cabinet: pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit nt_k_mirror_close
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair (in the room and in the mirror reflection alike): the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, whiskers, clothes, hands, pose, the mirror, the corridor, the light.
- time: night
