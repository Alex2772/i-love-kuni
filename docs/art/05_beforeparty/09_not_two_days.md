# Арт: 05_beforeparty/09_not_two_days

Картинки: `data/img/05_beforeparty/09_not_two_days/`, сцены: `story/src/story/05_beforeparty/09_not_two_days/`, список id: `story/src/story/05_beforeparty/09_not_two_days/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch7.md`.

Из `ch7.md`:

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Картинки: `data/img/05_beforeparty/09_not_two_days/`. Сцены — `story/src/story/05_beforeparty/09_not_two_days/`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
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

Код `story/src/story/05_beforeparty/09_not_two_days/` и `Edge*.cpp` стоит на новых кадрах ниже. Устаревшие v3-кадры (зонт, `party_enter`, `kuni_window`,
`movie_home`, `irina_*`, мастерская Яры, `ticket`, `bag_shirt`, `nika_call`, `e_kkkk`, `e_*dawn/door/friday`) удалены вместе с файлами.
`pinky` и `e_monitor` остались вспомогательными (`art/base/05_beforeparty/09_not_two_days/`): это исходники правок `pinky_glass` и `e_monitor_morning`.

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
футболка, чокер «ИТД» без колокольчика). Аватарки — вспомогательные (`art/base/05_beforeparty/09_not_two_days/`), идут в `refs` экранов. Экран
телефона нарисован артом (аватарка, пузырь голосового, цифры длительности — цифры не зависят от языка), текст поверх —
движок (`screen()` + `screenArea()` в сценарии).

### papik_bed_phone_draw
7.7 Nika «ладно, я поняла»: the page repeated the Yara page (7.5) frame by frame, phone_hand + papik_face2_flat (full-w5-G p13/p16, both readers: «копипаста»). He reads her last message in bed in the dark. The first drawing put a watch on each wrist: the base of papik_bed_phone_irl.
- gen: ref, 1216x832
- world: irl
- refs: 05_beforeparty/02_irina/papik_face2_flat docs/characters/owner/papik-irl-out.png
- prompt: {IRL7} Late night in his small dark flat, seen from above the bed: {PAPIK_IRL} (first and second images, the white tank top, a thin gold chain, no glasses) lies on his back on a crumpled bed, his head on the pillow, and holds his smartphone up above his face in both hands; we see the back of the phone, the cold blue screen glow lights his tired flat face from above, his thumb hovers over the screen and does not type. A heavy blank look, no smile. The room is dark, only city lights through the window. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.02 0.02 0.40 0.30
- papik: 0.50 0.55
- time: night

### papik_bed_phone_watch
papik_bed_phone_draw with one watch: he wears the silver watch on his left wrist only. It drew a third arm: the base of papik_bed_phone_irl.
- gen: edit papik_bed_phone_draw
- world: irl
- prompt: {EDIT_STYLE} Change only his RIGHT wrist (the hand holding the phone, on the left side of the picture): REMOVE the silver wristwatch from it, there is only the thin gold bracelet on that wrist now, bare skin where the watch was. The silver watch on his other wrist (the right side of the picture) stays. Everything else stays exactly the same: his face, the phone, the bed, the pillow, the tank top, the chain, the dark room, the cold screen light. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.02 0.02 0.40 0.30
- papik: 0.50 0.55
- time: night

### papik_bed_phone_irl
papik_bed_phone_watch had three arms: a second left arm with a second gold bracelet lay along the pillow behind the hand holding the phone (reader review full-w6-G p16).
- gen: edit papik_bed_phone_watch
- world: irl
- prompt: {EDIT_STYLE} Remove one arm only: the extra bare arm that comes in from the left edge of the picture and lies bent along the pillow and the duvet behind the hand holding the phone, with its own thin gold bracelet at the wrist, must be gone completely; paint the grey pillow and the crumpled duvet there instead. He has exactly two arms: his right arm comes up from the bottom left of the picture and holds the phone above his face (one thin gold bracelet on that wrist), his left arm on the right side of the picture with the silver wristwatch rests by the pillow. Everything else stays exactly the same: his face, the phone, both hands, the bed, the pillow, the tank top, the chain, the dark room, the cold screen light. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.02 0.02 0.40 0.30
- papik: 0.50 0.55
- time: night

## 7.7 the clickers of the move: «переезд» и «одиночество»

### foe_moscow
«переезд»: белый громила из мема «bigger fish» (больше и тяжелее `foe_laziness`) в фуражке проводника, с огромным потёртым чемоданом на цепи, намотанной на кулак. Вырезка поверх `clicker_irl_room_empty`, надпись рисует движок.
Сделан вручную: openrouter (gemini) по `docs/characters/foes/bigger-fish-ref.webp` и `foe_laziness` на зелёном (`art/base/05_beforeparty/09_not_two_days/foe_moscow_green.webp`), вырезан `python3 -I tools/art/chroma_key.py art/base/05_beforeparty/09_not_two_days/foe_moscow_green.webp data/img/05_beforeparty/09_not_two_days/foe_moscow.webp 1200`.
- frozen: hand-made (green background + tools/art/chroma_key.py cutout)
- gen: ref, 832x1216
- time: none
- refs: docs/characters/foes/bigger-fish-ref.webp art/base/02_world/02_workshop/foe_laziness_green.webp
- prompt: Draw one new character in exactly the crude simple web-comic meme style of the reference images: thick wobbly black outlines, flat pure white body with light grey shading. A colossal hulking menacing muscular brute, even bigger, wider and heavier than the brute in the second reference image, full body, facing the viewer, legs apart, absurdly huge shoulders and arms. Stern heavy brow, angry dark eyes, a flat-top conductor cap with a small plain badge (no letters). In his right hand a gigantic battered travel suitcase with belt straps and corner guards, on a thick iron chain wrapped around his fist, as big as his torso. Left fist clenched. Whole figure fits with margin. Background flat pure green #00FF00, no shadow, no floor. No text, no letters.

### foe_moscow_windup
Время вышло: чемодан за цепь вверх над головой, обе руки (первый кадр замаха). Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/05_beforeparty/09_not_two_days/foe_moscow_windup_green.webp data/img/05_beforeparty/09_not_two_days/foe_moscow_windup.webp 1200`.
- frozen: hand-made (green background + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/05_beforeparty/09_not_two_days/foe_moscow_green.webp
- prompt: Edit: the brute lifts the huge suitcase by its chain STRAIGHT UP HIGH ABOVE HIS HEAD with BOTH hands gripping the chain, both arms fully stretched upwards, leaning back slightly, legs planted wide, facing the viewer. Keep the same character, crude web-comic meme style, same cap, same suitcase. Background flat pure green #00FF00. No text, no motion lines.

### foe_moscow_swing
Второй кадр: чемодан на вытянутой цепи летит дугой на тебя. Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/05_beforeparty/09_not_two_days/foe_moscow_swing_green.webp data/img/05_beforeparty/09_not_two_days/foe_moscow_swing.webp 1200`. Gemini оставлял второй чемодан у ноги, пока в промпте не появилось «exactly ONE suitcase, floor empty».
- frozen: hand-made (green background + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/05_beforeparty/09_not_two_days/foe_moscow_green.webp
- prompt: Edit: the brute whirls the huge suitcase on its long chain: the suitcase flies at the end of the stretched chain in a big arc towards the viewer, big and close from foreshortening, in front of and to the right of his body. He holds the chain end with his right hand wrapped in chain; his left hand is an empty clenched fist, NO suitcase on the floor and NO second suitcase, exactly ONE suitcase in the picture. Body twisted into the blow, leaning forward, glaring at the viewer. Same character and style. Background flat pure green #00FF00. No text, no motion lines.

### foe_moscow_impact
Удар: чемодан огромный в кадре, угол прямо на тебя; за ним злое лицо под фуражкой. Дальше белая вспышка и тряска (движок). Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/05_beforeparty/09_not_two_days/foe_moscow_impact_green.webp data/img/05_beforeparty/09_not_two_days/foe_moscow_impact.webp 1200`.
- frozen: hand-made (green background + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/05_beforeparty/09_not_two_days/foe_moscow_green.webp
- prompt: Edit: the moment of IMPACT from the victim's point of view: the ONE huge suitcase is big in the foreground in the lower and middle part of the image, corner guards pointing at the viewer, strong foreshortening, but the whole suitcase SMALLER than the frame and fully visible with clear green margin left, right and bottom; behind it the brute leans in towards the viewer, angry face under the cap, both hands on the chain. Same character and style. Background flat pure green #00FF00. No text, no motion lines.

### foe_alone
«одиночество»: финальный босс, самый большой громила. Референс автора (мем Julius Augustus): белая кривая надетая маска со стежками, улыбка и чёрные дорожки слёз, на лысой белой голове видны край маски и резинка, шипастая деревянная дубина на плече. Цепи крестом на груди и кандалы на запястьях, на цепях висят серые силуэты-«друзья». Без капюшона. Вырезан `python3 -I tools/art/chroma_key.py art/base/05_beforeparty/09_not_two_days/foe_alone_green.webp data/img/05_beforeparty/09_not_two_days/foe_alone.webp 1200`. Остальные кадры — edit от этой базы (фрейм выбран автором из трёх вариантов, 2026-11-26).
- frozen: hand-made (green background + chroma_key cutout)
- gen: ref, 832x1216
- time: none
- refs: docs/characters/foes/bigger-fish-ref.webp art/base/02_world/02_workshop/foe_laziness_green.webp
- prompt: Draw one character in exactly the crude simple web-comic meme style of the reference image (huge white brute with a mask and a spiked club): thick wobbly black outlines, flat white body with light grey shading, absurdly huge muscular shoulders and arms, small head. FINAL BOSS, filling almost the whole frame, full body, facing the viewer, legs apart, whole figure fits with margin. The mask is worn CROOKEDLY: tilted about 25 degrees, shifted off-centre so a strip of the white bald head shows past one edge, a thin black elastic strap around the side of the head. Smooth white mask with a vertical row of tiny stitch dots, two hollow black eye holes with short black tear streaks and a wide creepy fixed SMILE (thin black slit curved upward). No hood. Thick black iron chains with shackles on both wrists and crossed over the chest, small flat grey human silhouettes dangling from the chains. In his right hand, on his shoulder, a huge battered wooden club studded with black iron spikes. Background flat pure green #00FF00, no floor. No text.

### foe_alone_windup
Время вышло: дубина вертикально над головой обеими руками. Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/05_beforeparty/09_not_two_days/foe_alone_windup_green.webp data/img/05_beforeparty/09_not_two_days/foe_alone_windup.webp 1200`. Gemini держал дубину горизонтально одной рукой; вышло у `openai/gpt-5.4-image-2` (тело вышло уже и меньше базы).
- frozen: hand-made (openai/gpt-5.4-image-2 edit + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/05_beforeparty/09_not_two_days/foe_alone_green.webp
- prompt: Edit: the brute raises the spiked wooden club straight UP, VERTICALLY upright with the spiked fat head at the TOP, gripping the handle with BOTH hands stacked in front of his face, both arms stretched up, like a lumberjack about to chop; NOT horizontal, NOT on his shoulder. Exactly ONE club. Same character: crookedly worn smiling mask, crossed chains, grey silhouettes. Background flat pure green #00FF00. Whole figure fits with margin. No text.

### foe_alone_swing
Второй кадр: дубина идёт вниз-вперёд на тебя, цепи летят, маска скалится. Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/05_beforeparty/09_not_two_days/foe_alone_swing_green.webp data/img/05_beforeparty/09_not_two_days/foe_alone_swing.webp 1200`. Без «ровно ОДНА дубина, плечо пустое» gemini оставляет вторую дубину на плече.
- frozen: hand-made (green background + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/05_beforeparty/09_not_two_days/foe_alone_green.webp
- prompt: Edit: the brute is mid-SWING: exactly ONE spiked club swings down and forward towards the viewer in a big arc held in both hands in front of his body, big and close from foreshortening, body twisted into the blow, leaning forward, grinning mask glaring at the viewer, chains flying. The shoulder is EMPTY: NO second club. Same character. Background flat pure green #00FF00. Whole figure fits with margin. No text.

### foe_alone_impact
Удар: шипастая голова дубины огромная на переднем плане шипами на тебя, за ней нависает босс. Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/05_beforeparty/09_not_two_days/foe_alone_impact_green.webp data/img/05_beforeparty/09_not_two_days/foe_alone_impact.webp 1200`. Вышло у `openai/gpt-5.4-image-2` (gemini оставлял вторую дубину на плече).
- frozen: hand-made (openai/gpt-5.4-image-2 edit + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/05_beforeparty/09_not_two_days/foe_alone_green.webp
- prompt: Edit: the moment of IMPACT from the victim's point of view: exactly ONE huge spiked wooden club, its fat spiked head big in the foreground, spikes pointing at the viewer, strong foreshortening, but the whole club head smaller than the frame with green margin; behind it the brute leans in, both hands on the handle, smiling crooked mask above the club. His shoulder is EMPTY: no second club. Same character. Background flat pure green #00FF00. No text.

### foe_alone_landing
Босс падает в арену сверху: колени согнуты, цепи и силуэты тянутся вверх, над головой тонкие манга-линии скорости. Падение анимирует движок. Вырезан `python3 -I tools/art/chroma_key.py --largest art/base/05_beforeparty/09_not_two_days/foe_alone_landing_green.webp data/img/05_beforeparty/09_not_two_days/foe_alone_landing.webp 1200`.
- frozen: hand-made (green background + chroma_key --largest cutout)
- gen: ref, 832x1216
- time: none
- refs: art/base/05_beforeparty/09_not_two_days/foe_alone_green.webp
- prompt: Edit: the brute is in MID-AIR falling from above and about to land, facing the viewer, both knees bent, feet below him, arms down at his sides, the spiked club in his right hand pointing down and fully inside the frame. Chains and silhouettes trail upward. Several thin black manga speed lines above him pointing up. Same character. Background flat pure green #00FF00. No text.

### clicker_irl_room_empty
Фон кликера главы 7: IRL-комната Папика ночью (холодный синий свет окна и мониторов, стол с двумя мониторами и системником, кресло, кровать справа), без людей; посередине и внизу широкий пустой пол, где стоят громилы. Сжат до 1216x832.
- frozen: hand-made (openrouter edit of papik_bed_phone_irl with docs/locations/apartment as reference)
- gen: ref, 1216x832
- time: night
- phone: none
- refs: data/img/05_beforeparty/09_not_two_days/papik_bed_phone_irl.webp docs/locations/apartment/apartment.webp
- prompt: Edit: remove all people from this room: nobody in the image, no hands, no phone. Show an EMPTY small cluttered flat room at night, cold blue palette from the window light and monitors, wide landscape view; the bed with grey pillow and crumpled duvet on the right, the curtained window with city lights at the back left. The middle of the picture and the whole lower half is a wide clear empty floor area. Same drawing style, same night lighting as the first image. No text.

### clicker_papik_irl
Папик со спины для кликера главы 7 в домашнем IRL-виде (белая майка, серые спортивные штаны, цепочка на шее, часы слева, браслет справа) вместо особняка `clicker_papik`. Правкой `art/base/02_world/02_workshop/clicker_papik_green.webp` с `docs/characters/owner/papik-irl-full.png` (одежда): `python3 -I tools/art/chroma_key.py --keep-frame art/base/05_beforeparty/09_not_two_days/clicker_papik_irl_green.webp data/img/05_beforeparty/09_not_two_days/clicker_papik_irl.webp 1200`. Холст чуть мельче и выше, чем у кадров ударов (макушка выше на ~3%).
- frozen: hand-made (openai/gpt-5.4-image-2 edit of the green clicker_papik + chroma_key --keep-frame)
- gen: ref, 832x1216
- time: none
- refs: art/base/02_world/02_workshop/clicker_papik_green.webp docs/characters/owner/papik-irl-full.png
- prompt: Redraw the FIRST image exactly: identical pose, framing, scale and position, same drawing style, same flat pure green #00FF00 background, same cut at the bottom edge. Change ONLY the clothes: the black shirt becomes a plain white sleeveless tank top (bare arms and shoulders, thin gold chain at the neck) and the black trousers become loose light grey sweatpants (second image: the same man in this outfit, clothes only). Keep the silver watch on his left wrist and the thin gold bracelet on his right wrist. No text.

### clicker_papik_irl_punch_right
Удар правой в домашнем IRL-виде: тот же кадр, что `clicker_papik_punch_right`, но в белой майке и серых штанах. Правкой `art/base/02_world/02_workshop/clicker_papik_punch_right_green.webp` (`openai/gpt-5.4-image-2`, gemini терял позу и рисовал лишние руки), вырезан `python3 -I tools/art/chroma_key.py --keep-frame art/base/05_beforeparty/09_not_two_days/clicker_papik_irl_punch_right_green.webp data/img/05_beforeparty/09_not_two_days/clicker_papik_irl_punch_right.webp 1200`.
- frozen: hand-made (openai/gpt-5.4-image-2 edit + chroma_key --keep-frame)
- gen: ref, 832x1216
- time: none
- refs: art/base/02_world/02_workshop/clicker_papik_punch_right_green.webp art/base/05_beforeparty/09_not_two_days/clicker_papik_irl_green.webp
- prompt: Redraw the FIRST image exactly: identical pose (same twisted torso, arm and fist positions, head angle), framing, scale, style, flat pure green #00FF00 background, same cut at the bottom, two arms. Change ONLY the clothes: black shirt becomes a plain white sleeveless tank top with thin gold chain at the neck, black trousers become loose light grey sweatpants (second image: same man in this outfit). Keep the silver watch on his left wrist and the thin gold bracelet on his right wrist. No text.

### clicker_papik_irl_punch_left
Удар левой в домашнем IRL-виде: тот же кадр, что `clicker_papik_punch_left`, но в белой майке и серых штанах. Правкой `art/base/02_world/02_workshop/clicker_papik_punch_left_green.webp` (`openai/gpt-5.4-image-2`, gemini терял позу и рисовал лишние руки), вырезан `python3 -I tools/art/chroma_key.py --keep-frame art/base/05_beforeparty/09_not_two_days/clicker_papik_irl_punch_left_green.webp data/img/05_beforeparty/09_not_two_days/clicker_papik_irl_punch_left.webp 1200`.
- frozen: hand-made (openai/gpt-5.4-image-2 edit + chroma_key --keep-frame)
- gen: ref, 832x1216
- time: none
- refs: art/base/02_world/02_workshop/clicker_papik_punch_left_green.webp art/base/05_beforeparty/09_not_two_days/clicker_papik_irl_green.webp
- prompt: Redraw the FIRST image exactly: identical pose (same twisted torso, arm and fist positions, head angle), framing, scale, style, flat pure green #00FF00 background, same cut at the bottom, two arms. Change ONLY the clothes: black shirt becomes a plain white sleeveless tank top with thin gold chain at the neck, black trousers become loose light grey sweatpants (second image: same man in this outfit). Keep the silver watch on his left wrist and the thin gold bracelet on his right wrist. No text.
