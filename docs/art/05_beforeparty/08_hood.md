# Арт: 05_beforeparty/08_hood

Картинки: `data/img/05_beforeparty/08_hood/`, сцены: `story/src/story/05_beforeparty/08_hood/`, список id: `story/src/story/05_beforeparty/08_hood/Images.h`.
Формат — `docs/art/README.md`. Глава «Глава 13. Капот», что в ней: комментарий в начале её `.cpp` и `TASK_side_cast_expansion.md` «Календарь».

**Мир Куни** (автор 2026-12-05: сцены капота — в мире Куни, мастерская как в гл. 6, стиль `{STYLE}` из
`docs/art/02_world/02_workshop.md`, не `{IRL7}`/`{KAWAII7}`). Ветки главы:
- **Мастерская** — `docs/locations/workshop` (в репликах — «мастерская», не «гараж»: гараж — у Яры, Валерин). Ушла с
  работы: он приходит днём (`*_day`, серый свет из окон под потолком), её первый заказ — бак мотоцикла; потом смеркается,
  и капот красят вечером. Не ушла: вечер с самого начала, она с работы в офисном. Покраска (`hood_*`) — общая для обоих,
  вечер: лампы и прожектор, окна тёмные. Машины в мастерской нет, только капот на стойке.
- **Без мастерской** — ужин у родителей (`docs/locations/parents`): **реальный мир** (автор 2026-12-08), Папик в
  IRL-образе `{PAPIK_OUT}` (раздел «Без мастерской: ужин у родителей», код — `ParentMeet.cpp`). Родители в кадре не
  появляются (голос мамы, руки, тарелки, газета папы).

В мастерской Папик — грёзная версия `{PAPIK}` (чёрная рубашка, рукава закатаны), Ирина — `{IRINA}`; в мастерской — `{IRINA_WORK}`.
Цвет капота после покраски — тёмная вишня, металлик. Телефон утром — `01_meeting/05_chats/phone` (готовый кадр).

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK: the slim young man from the reference (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, brown eyes, calm thoughtful face; black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, thin forearms, a thin plain gold chain necklace with NO pendant, a silver steel wristwatch on his LEFT wrist, a very thin delicate gold chain bracelet on his RIGHT wrist, black trousers
- define IRINA: Irina, a 31-year-old woman, exactly the woman of the Irina reference images (docs/characters/irina): dark chestnut-brown hair with the LEFT temple cleanly shaved (a very short buzzed undercut on her left side, the scalp visible, a crisp edge), the rest of the hair swept over to her right side and braided into one long loose braid hanging over her right shoulder down to her chest, no grey hair, no glasses, a small stud earring, brown eyes, straight nose and brows, light shadows under the eyes, a calm wry half-smile
- define IRINA_WORK: burnt-orange work coveralls with the sleeves rolled up over a light t-shirt, small paint specks, worn grey sneakers, no respirator anywhere on her
- define IRINA_OFFICE: a light cream blouse, dark trousers, a dark grey wool coat open, a black office bag on her shoulder, tired after a work day
- define WORKSHOP: exactly the airbrush workshop of the workshop reference image: Irina's long wooden workbench with spray guns, airbrushes, paint cans, tape and respirators on hooks along the LEFT wall, the paint corner with a plastic curtain and an extractor fan at the far wall, the compressor with the red hose, the long car hood upright on a metal paint stand in the CENTRE, Yara's small table with a blue metallic helmet on a stand, a lamp on an arm and a stencil board on the RIGHT, bags of rags in the right corner, narrow windows under the ceiling, a paint-splattered concrete floor, a half-open roll-up shutter behind the camera
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible
- define BLANKSCREEN: the screen is completely blank, plain flat dark grey-blue, with no text, no icons and no reflections of text
- define IRL7: New panel for the same anime manga, in the same cold digital anime style as the prologue reference images (clean line art, cool desaturated real-world palette, ordinary modern Russian flat, no candles, no mansion).
- define PAPIK_OUT: the young man from the reference (real-life version, going out; NO glasses): slim, younger and more tired than a model, pale skin, dark chestnut-brown hair with an undercut (shaved left side) and a messy fringe swept to the right, brown eyes, dark circles under the eyes, a black zip hoodie over a white tank top, dark grey jeans, a thin gold chain necklace without pendant, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with short puffed sleeves ending at the upper arm with a small white frill, bare forearms and wrists, no cuffs, with a black bow, white frilled apron, white frilled headband, black stockings
- define KSHIRT: she wears only his oversized men's black button-up shirt, far too big, buttoned up, sleeves hanging past her hands, hem at mid-thigh, bare legs, barefoot, modest; no maid dress, no apron, no headband

## Дома: собирается (ср, мир Куни)

Перед мастерской (`Hood.cpp`, `garageLeave`): мир Куни (автор, 2026-12-08: сборы — её интерпретация мира), холл
особняка (`docs/locations/mansion/hall_reverse.webp`, вид к входу: тёмно-зелёная двустворчатая дверь с фрамугой и два
арочных окна на южной стене, лестница слева, зеркало, белая дверь в столовую и напольные часы справа). Папик — грёзный
`{PAPIK}` (чёрная рубашка), поверх неё на выход — тёмная куртка на молнии. Куня — сама, в холле, у низа лестницы.
Свет — к часу, который назвала Ира: `_day` — ушла с работы, «к двум» (серый дождливый день из арочных окон, свечи не
горят); `_evening` — не ушла, «в 19:30» (окна тёмные, горят люстра и бра). Вечерние кадры — правка дневных только по
свету. Каждый кадр — от предыдущего (мангака §10). Кота нет.

### leave_zip_day
Он в холле у зеркала натягивает тёмную куртку поверх рубашки и рывком застёгивает: «вжж».
- purpose: он собирается уходить, быстро; без подписи
- gen: ref, 1216x832
- world: house
- time: day
- refs: docs/locations/mansion/hall_reverse.webp docs/characters/owner/papik-dream-full.png docs/characters/owner/papik-dream-face.png
- prompt: New panel for the same anime manga. {STYLE} The same mansion entrance hall as in the first image, seen towards the entrance: the dark green double front door with the semicircular fanlight and an arched window on each side of it on the far wall, the white marble staircase with the black wrought-iron balustrade on the left, the gilded mirror, the white double door with gold trim and the grandfather clock on the right wall, the black-and-white checkered marble floor, the crystal chandelier. It is a grey rainy DAY: soft grey daylight through the two arched windows, rain on the glass, the candles of the chandelier and the sconces are NOT lit. {PAPIK} (second image, third for the face) stands in the middle of the hall, medium shot from the knees up, turned three-quarters to the viewer; he has just pulled a plain dark charcoal zip jacket on over the black shirt and yanks the zipper up with his right hand, the left hand holding the hem, his head down looking at the zipper, a quick determined face. Thin black manga motion lines along the zipper and short strokes by his pulling hand: he is in a hurry. Nobody else, no cat. {HANDS} {NOTEXT}
- shows: он застёгивает куртку посреди холла; линии движения
- papik: 0.59 0.38

### leave_zip_evening
- purpose: то же вечером («в 19:30»): свет вечерний
- gen: edit leave_zip_day
- world: house
- time: evening
- prompt: {EDIT_STYLE} Change only the light: it is now evening after dark. The two arched windows and the fanlight are dark blue-black with rain on the glass; the crystal chandelier and the wall sconces are lit with warm candle light, warm golden light on the marble and on him. The same man, the same pose, the same clothes, the same motion lines, the same hall. {HANDS} {NOTEXT}
- shows: он застёгивает куртку; за окнами темно, горят свечи
- papik: 0.59 0.38

### leave_keys_day
Крупно: его рука сгребает ключи с низкой деревянной скамьи для обуви у стены холла.
- purpose: ключи — он уходит из дома
- needs: leave_zip_day
- gen: ref, 1216x832
- world: house
- time: day
- refs: leave_zip_day 05_beforeparty/07_gym/h_shoes
- prompt: New panel for the same anime manga. {STYLE} Close-up in the same hall and the same grey rainy daylight as in the first image: the top of the low wooden shoe bench by the wall of the second image, the checkered marble floor below it. His right hand (a very thin gold chain bracelet on the RIGHT wrist, the dark charcoal jacket sleeve of the first image) snatches a small bunch of old keys on a ring off the bench in one grab; the keys swing and jingle. Thin black manga motion lines: an arc of the grab and short strokes around the swinging keys. Only one hand and one arm in the picture, nobody's face. Only what fits the first image, nothing new. {HANDS} {NOTEXT}
- shows: рука хватает ключи со скамьи; линии движения
- phone: none

### leave_keys_evening
- purpose: то же вечером
- gen: edit leave_keys_day
- world: house
- time: evening
- prompt: {EDIT_STYLE} Change only the light: it is evening after dark, the bench, the hand and the marble are lit by warm golden candle light from the sconces above. The same hand, keys, bench and motion lines. {HANDS} {NOTEXT}
- shows: рука хватает ключи; свечи
- phone: none

### leave_kuni_day
Куня у низа лестницы: одной рукой держится за перила, другой обнимает себя за локоть, уши прижаты, смотрит на него
(за кадром справа): «опять уходишь?».
- purpose: ей без него пусто; «опять уходишь?» — его уход виден её глазами
- needs: leave_keys_day
- gen: ref, 1216x832
- world: house
- time: day
- refs: leave_zip_day docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} The same mansion hall and the same grey rainy daylight as in the first image (candles not lit), closer on the foot of the white marble staircase with the black wrought-iron balustrade and the red mahogany handrail. {KUNI} (second image, third for the face) stands on the lowest step, full figure from the knees up, in the left half of the frame; her left hand rests on the round newel post of the banister, her right arm hugs her own waist; her cat ears are lowered, her tail hangs low; she looks to the RIGHT out of the frame, at him, with a small sulky, lonely face, her lips pressed. The right half of the frame is the calm empty hall with the arched window, nothing in it. Exactly one person, no man in the frame, no cat. {HANDS} {NOTEXT}
- shows: Куня у лестницы, уши прижаты
- kuni: 0.32 0.20

### leave_kuni_day_pink
After the cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit leave_kuni_day
- world: house
- time: day
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the hall, the light.
- kuni: 0.32 0.20

### leave_kuni_evening
- purpose: то же вечером
- gen: edit leave_kuni_day
- world: house
- time: evening
- prompt: {EDIT_STYLE} Change only the light: it is evening after dark, the arched window is dark blue-black with rain on the glass, the wall sconces and the chandelier are lit with warm golden candle light on her and on the marble. The girl, her pose and her face stay exactly the same. {HANDS} {NOTEXT}
- shows: Куня у лестницы, вечер
- kuni: 0.32 0.20

### leave_kuni_evening_pink
After the cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit leave_kuni_evening
- world: house
- time: evening
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the hall, the light.
- kuni: 0.32 0.20

### leave_door_day
Он уже у зелёной входной двери, рука на ручке, оглянулся через плечо назад, к лестнице, где она. Молчит.
- purpose: его ответ — взгляд от двери; пауза перед уходом
- needs: leave_kuni_day
- gen: edit leave_zip_day
- world: house
- time: day
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The same hall, the same camera, the same grey rainy daylight, the same man in the same dark charcoal zip jacket (now zipped up) over the black shirt. A few seconds later: he has walked across the hall to the dark green double front door on the far wall and stands right in front of it, smaller in the frame, his right hand on its brass handle, the keys in his left hand; his body faces the door but he has turned his head back over his shoulder and looks back into the hall towards the camera and the staircase, a quiet guilty look, lips closed, brown eyes (the face of the second image). The middle of the hall in front of the camera is now empty checkered marble floor. There is exactly ONE front door, the one he stands at. Nobody else, no cat. {HANDS} {NOTEXT}
- shows: он у двери, оглянулся, молчит; ключи в руке
- phone: none
- papik: 0.52 0.50

### leave_door_evening
- purpose: то же вечером
- gen: edit leave_door_day
- world: house
- time: evening
- prompt: {EDIT_STYLE} Change only the light: it is evening after dark, the fanlight and the arched window are dark blue-black with rain on the glass, warm golden candle light from the sconces and the chandelier on him and on the door. The same man, the same pose, the same look. {HANDS} {NOTEXT}
- shows: он у двери, оглянулся; вечер
- phone: none
- papik: 0.66 0.28

## Мастерская: приход

### coop_day
Ушла с работы: днём он подходит к мастерской, рольставня поднята, в проёме рыжий комбинезон.
- purpose: где мы и когда: мастерская снаружи, день; Ирина уже на месте, у неё теперь каждый день суббота
- gen: ref, 1216x832
- world: house
- refs: 02_world/04_care/oka_aquarium docs/locations/workshop/workshop.webp docs/characters/owner/papik-dream-full.png docs/characters/irina/irina-full.png
- prompt: New panel for the same anime manga. {STYLE} A grey late-autumn DAY. The place outside is exactly the exterior of the first image (keep the same building, the same big raised sectional door, the wet grey concrete yard, the chain-link fence, the parked cars far in the background, the overcast sky), but with NO painted car and no car in front of the door: only the empty wet concrete yard. Mirror the composition: the building with its big raised sectional door fills the LEFT half of the frame, the open yard the RIGHT half. Inside the door opening, exactly the airbrush workshop of the second image (the workbench, the grey hood on its paint stand, cold fluorescent light). EXACTLY TWO people in total and Irina appears ONCE only: in the door opening stands a woman ({IRINA}; {IRINA_WORK}) with an airbrush in one hand, waving at him with the other, smiling. Seen from behind him, in the left foreground, OUTSIDE on the wet yard, back to the camera, medium shot: {PAPIK} (the man of the third image), walking towards her across the yard. He is not inside the building. {HANDS} {NOTEXT}
- avoid: 0.62 0.25 0.16 0.50; 0.20 0.35 0.15 0.50
- time: day

### coop_evening_e1
Не ушла: вечер, фонарь, Ирина идёт с работы, в офисном, с ключами; рольставня опущена.
- purpose: то же место вечером, после её работы; она в офисном — сразу видно, что она не ушла
- gen: edit coop_day
- world: house
- refs: docs/characters/irina/irina-face.png docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} Change it to a late-autumn EVENING: dark blue sky, a single street lamp on a pole by the building with warm light, the big sectional door of the workshop building is now CLOSED and padlocked with a heavy padlock at its bottom edge. Keep the building, the yard, the chain-link fence and the parked cars exactly as in the first image (the oka_aquarium exterior), no painted car, no brick boxes. He ({PAPIK}) now stands by the closed door, waiting, facing the camera. From the far side of the yard walks the woman of the second image ({IRINA}), now in {IRINA_OFFICE}, a bunch of keys raised in her hand, tired, mouth open as she calls out to him. Keep the place, the camera and the style. {HANDS} {NOTEXT}
- avoid: 0.55 0.25 0.15 0.50; 0.30 0.35 0.12 0.45
- time: evening

### coop_evening_e2
Быстрая правка (2026-12-09): make the garage door closed. the interior of the building should not be visible. garage door consists of thin horizontal segments. make the lock smaller. the garage door is locked with the lock in the bottom.
- purpose: то же место вечером, после её работы; она в офисном — сразу видно, что она не ушла
- world: house
- avoid: 0.55 0.25 0.15 0.50; 0.30 0.35 0.12 0.45
- time: evening
- gen: edit coop_evening_e1
- prompt: {QUICK_EDIT} make the garage door closed. the interior of the building should not be visible. garage door consists of thin horizontal segments. make the lock smaller. the garage door is locked with the lock in the bottom.

### coop_evening
Быстрая правка (2026-12-09): rotate the man to the left by 180 degrees. his watch should appear on the left arm, and the golden chain on the right arm. his back should be visible.
- purpose: то же место вечером, после её работы; она в офисном — сразу видно, что она не ушла
- world: house
- avoid: 0.55 0.25 0.15 0.50; 0.30 0.35 0.12 0.45
- time: evening
- gen: edit coop_evening_e2
- prompt: {QUICK_EDIT} rotate the man to the left by 180 degrees. his watch should appear on the left arm, and the golden chain on the right arm. his back should be visible.

### tank_day
Ушла: внутри днём, она аэрографит бак мотоцикла (её первый заказ), он у стойки с капотом.
- purpose: её жизнь после прыжка показана делом: первый заказ на верстаке, она счастлива и сосредоточена
- needs: coop_day
- gen: ref, 1216x832
- world: house
- refs: docs/locations/workshop/workshop.webp docs/characters/irina/irina-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Inside {WORKSHOP}, a grey late-autumn DAY: cold fluorescent light and grey daylight from the narrow windows under the ceiling. At the workbench on the LEFT stands {IRINA} in {IRINA_WORK}, leaning over a black motorcycle fuel tank lying on a towel on the bench, airbrushing thin orange flames onto it with a small airbrush in her right hand, her left hand steadying the tank, eyes narrowed, a happy focused small smile. On the right by the paint stand with the grey primed hood stands {PAPIK}, his hands in his trouser pockets, looking at the tank. Nobody at Yara's table. {HANDS} {NOTEXT}
- avoid: 0.18 0.15 0.22 0.40; 0.62 0.15 0.16 0.45
- time: day

### tank_intro
Ушла: первый кадр внутри, рядом с «о! живой!» снаружи — её заказ крупно, пока он ещё в дверях.
- purpose: что у неё теперь на верстаке: живой заказ, аэрограф в работе, до любых слов
- needs: coop_day
- irina_look: hidden
- gen: ref, 1216x832
- world: house
- refs: tank_day docs/characters/irina/irina-full.png
- prompt: New panel for the same anime manga. {STYLE} An extreme close-up from the same workshop and DAY light as the first image: the black motorcycle fuel tank lying on a towel on the workbench, a small airbrush in a woman's right hand (burnt-orange coverall sleeve rolled up, orange paint specks on her fingers) spraying a thin fresh orange flame onto it, a soft cloud of paint mist at the nozzle, her left fingertips steadying the tank. Only her hands and the tank in the frame, no face. Short thin manga motion lines at the nozzle. {HANDS} {NOTEXT}
- time: day

### tank_close
- purpose: крупно её руки и бак: заказ настоящий, руки в краске
- needs: tank_day
- gen: closeup tank_day 0.0421 0.3269 0.4 0.45
- world: house
- prompt: Close-up of the same moment as the first image, only what is in it, nothing new: her hands with a small airbrush over the black motorcycle fuel tank with fresh thin orange flames, orange paint specks on her fingers, the burnt-orange sleeve rolled up. {HANDS} {NOTEXT}
- time: day

### talk_day
Ушла: бак сохнет, она на ведре с термосом; её жизнь после прыжка — днём.
- purpose: старшая сестра рассказывает про жизнь после прыжка: страх (ипотека) и лёгкость; оба сидят у капота
- needs: tank_day
- gen: ref, 1216x832
- world: house
- refs: tank_day docs/characters/irina/irina-face.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same workshop and DAY light as the first image, the camera a bit closer and lower. {IRINA} in {IRINA_WORK} sits on an upturned blue plastic bucket on the left, a thermos cup of tea in both hands, talking with a crooked half-smile, looking at him. Opposite her on the right on a second upturned bucket sits {PAPIK}, elbows on his knees, listening. Between and behind them the grey primed hood on its stand; the black motorcycle tank with the orange flames stands drying on the workbench behind her. The outdoor lighting should be evening. {HANDS} {NOTEXT}
- avoid: 0.08 0.15 0.25 0.40; 0.65 0.15 0.25 0.40
- time: day

### talk_day_peek_at_hood_e1
- purpose: немая пауза после «страшно до усрачки.»: она молча смотрит на капот (автор, 2026-12-09)
- needs: talk_day
- gen: edit talk_day
- world: house
- prompt: The same panel as the first image, same people, same light, same framing, only one change: the woman on the left on the bucket turns her head and looks silently at the grey primed hood on its stand between them, thoughtful, mouth closed, slight smile, the thermos cup still in both hands. The man on the right stays as he is. {IRINA} {NOTEXT}
- shows: она смотрит на капот, не на него
- time: day

### talk_day_peek_at_hood
Быстрая правка (2026-12-09): change the eyesight of the woman directly at the hood in the background. slightly turn her head toward hood at the background.
- purpose: немая пауза после «страшно до усрачки.»: она молча смотрит на капот (автор, 2026-12-09)
- needs: talk_day
- world: house
- shows: она смотрит на капот, не на него
- time: day
- gen: edit talk_day_peek_at_hood_e1
- prompt: {QUICK_EDIT} change the eyesight of the woman directly at the hood in the background. slightly turn her head toward hood at the background.

### irina_day_close_e1
- purpose: её лицо крупно, когда она говорит про страх
- needs: talk_day
- gen: closeup talk_day 0.03 0.08 0.42 0.58
- world: house
- prompt: Close-up of the woman on the left of the first image, only what is in it, nothing new: her face and shoulders, the thermos cup in her hands, a serious look under the crooked smile, mouth open as she speaks. {IRINA} {NOTEXT}
- shows: её лицо крупно, глаза открыты; «глаза открыла» — про утро понедельника, не про кадр
- time: day

### irina_day_close
Быстрая правка (2026-12-09): windows only: make evening
- purpose: её лицо крупно, когда она говорит про страх
- needs: talk_day
- world: house
- shows: её лицо крупно, глаза открыты; «глаза открыла» — про утро понедельника, не про кадр
- time: day
- gen: edit irina_day_close_e1
- prompt: {QUICK_EDIT} windows only: make evening

### arrive_evening
Не ушла: она отпирает рольставню, офисное, усталая.
- purpose: она с работы, тяжёлый замок, ключи; усталость видна
- needs: coop_evening
- gen: ref, 1216x832
- world: house
- refs: coop_evening 02_world/04_care/oka_aquarium docs/characters/irina/irina-face.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same evening place and the same closed big sectional door as in the first image (the building style of the second image: grey corrugated metal and concrete, wet concrete yard, chain-link fence; no brick, no painted car), closer. {IRINA} in {IRINA_OFFICE} (the woman of the third image) crouches at the bottom of the door turning a key in a heavy padlock, her office bag slipping off her shoulder, tired, eyes half closed, a wry smile, saying something over her shoulder. {PAPIK} (the man of the fourth image) stands behind her, ready to lift the door. The street lamp light falls on them. {HANDS} {NOTEXT}
- avoid: 0.15 0.15 0.25 0.40; 0.58 0.08 0.20 0.40
- time: evening

### coveralls_evening
Не ушла: внутри, она натягивает рыжий комбинезон прямо поверх блузки; её телефон жужжит на верстаке.
- purpose: она переодевается в себя: офисное уходит под комбинезон; на верстаке телефон с рабочим звонком
- needs: arrive_evening
- gen: ref, 1216x832
- world: house
- refs: docs/locations/workshop/workshop.webp docs/characters/irina/irina-full.png
- prompt: New panel for the same anime manga. {STYLE} Inside {WORKSHOP} on an EVENING: the narrow windows under the ceiling dark blue, warm lamplight and the cold fluorescent tubes on. {IRINA} stands by her workbench on the LEFT pulling burnt-orange work coveralls up over her cream blouse and dark trousers, one arm already in the sleeve, her grey coat and black office bag thrown on the bench. On the bench in front of her a phone (not his) lies face up, its screen lit and blank, buzzing (a few small vibration lines around it). {HANDS} {BLANKSCREEN} {NOTEXT}
- phone: other
- avoid: 0.15 0.10 0.25 0.45
- screen: 0.145 0.844 0.130 0.093
- time: evening

### phone_off
- purpose: её большой палец гасит рабочий телефон: маленький прыжок той, кто не ушла
- needs: coveralls_evening
- gen: ref, 1216x832
- world: house
- refs: coveralls_evening
- prompt: New panel for the same anime manga. {STYLE} Close-up on the workbench of the first image in the same evening light: her hand with a burnt-orange coverall sleeve holds a phone (not his) upright, screen facing the viewer, her thumb pressing and holding the side button, the screen lit and blank, masking tape rolls and an airbrush on the bench around it. {HANDS} {BLANKSCREEN} {NOTEXT}
- phone: other
- screen: 0.418 0.184 0.176 0.556 11.5
- time: evening

## Мастерская: капот (общая часть, вечер)

### hood_evening
Оба у капота под лампами. Опорный кадр покраски: от него рисуются следующие.
- purpose: капот в грунте — «здравствуй, позор»; оба смотрят на него
- gen: ref, 1216x832
- world: house
- refs: docs/locations/workshop/workshop.webp docs/characters/irina/irina-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Inside {WORKSHOP} on an EVENING, the same camera from the entrance: the narrow windows under the ceiling dark blue, the fluorescent tubes and a warm work lamp aimed at the hood. In the centre the long wide grey primed car hood on its metal paint stand, a few old scratches on it. To the LEFT of the hood stands {IRINA} in {IRINA_WORK}, arms crossed, looking at the hood with a crooked half-smile; to the RIGHT of it stands {PAPIK}, his hand resting on the hood's edge. {HANDS} {NOTEXT}
- avoid: 0.15 0.12 0.20 0.42; 0.64 0.12 0.20 0.42
- time: evening

### hood_sanding
- purpose: подготовка руками: он шкурит грунт серым абразивом, пыль; она пальцем показывает место
- needs: hood_evening
- gen: ref, 1216x832
- world: house
- refs: hood_evening docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Close shot from the first image in the same evening lamp light: the grey primed hood surface fills the lower half, his two hands (black shirt sleeves rolled to the elbows, the silver watch on his LEFT wrist, the thin gold bracelet on his RIGHT wrist) rub it with a grey abrasive pad, fine grey dust in the air; from the left her hand in a burnt-orange rolled-up sleeve points with one finger at a spot on the hood. {HANDS} {NOTEXT}
- time: evening

### hood_irina_point
Её реплики у капота (шкурка, скотч, «по делу можно»): она в кадре, а не только палец с края `hood_sanding` (автор, 2026-12-09: «ніхуя непонятно, кто говорит»).
- purpose: она командует подготовкой: стоит у капота и пальцем показывает место; на этой панели говорит она
- needs: hood_evening
- gen: ref, 832x1216
- world: house
- refs: hood_evening docs/characters/irina/irina-full.png docs/characters/irina/irina-face.png
- prompt: New panel for the same anime manga. {STYLE} The same workshop, the same evening light as the first image (the narrow windows under the ceiling dark blue, the fluorescent tubes and the warm work lamp), a closer vertical shot: {IRINA} in {IRINA_WORK} stands at the LEFT end of the long grey primed car hood on its metal paint stand, seen from the knees up, her body turned three-quarters towards the viewer, her left hand on her hip, her right arm stretched out, pointing with one index finger down at a spot on the grey hood surface at the right edge of the frame; the cleanly shaved short buzzed LEFT side of her head (above her left ear, on the viewer's right side of her head, the scalp visible, a crisp edge) is clearly visible, all her long hair swept over to her right side into the braid hanging over her right shoulder; her head turned to the viewer (to him, standing where the camera is), her face almost frontal exactly as in the face reference, so the shaved temple is on the viewer's right of her face just like in the face reference; she looks at the viewer, eyebrows slightly raised, a dry bossy half-smile, mouth slightly open as if giving an instruction. Fine grey sanding dust in the lamp light over the hood. Behind her the plastic curtain of the paint corner and the workbench on the left, softly out of focus. Plenty of plain wall and dark ceiling above her head. Only her in the frame, nobody else. {HANDS} {NOTEXT}
- avoid: 0.33 0.20 0.21 0.20
- time: evening

### hood_masking
- purpose: малярный скотч по кромке: «потом поправлю — потом не поправишь» (слова Яры), он прижимает скотч пальцем
- needs: hood_sanding
- gen: ref, 1216x832
- world: house
- refs: hood_sanding docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same evening lamp light and the same grey primed hood as in the first image, the camera at the hood's edge: his right hand (thin gold bracelet, black rolled sleeve) pulls a strip of beige masking tape from a roll along the hood's edge, his left thumb (silver watch) presses it down right away; the tape line is straight. Grey dust on his fingers. {HANDS} {NOTEXT}
- time: evening

### paint_pour
- purpose: краска: тёмная вишня металлик льётся в бачок краскопульта; цвет показан до того, как ляжет на капот
- needs: hood_masking
- gen: ref, 1216x832
- world: house
- refs: hood_evening docs/characters/irina/irina-face.png
- prompt: New panel for the same anime manga. {STYLE} Irina's workbench of the workshop from the first image in the same evening light, close: {IRINA} in {IRINA_WORK} pours deep dark-cherry metallic paint from a small unlabeled tin through a paper strainer funnel into the cup of a spray gun held in her other hand, focused, the tip of her tongue at the corner of her mouth. The paint glints with metallic flakes in the lamp light. {HANDS} {NOTEXT}
- avoid: 0.45 0.05 0.35 0.45
- time: evening

### spraying_e1
- purpose: он красит сам, она командует сбоку («ближе. ты не стену красишь»): облачко вишнёвой краски, первый слой
- needs: paint_pour
- gen: ref, 1216x832
- world: house
- refs: hood_evening docs/characters/owner/papik-dream-full.png docs/characters/irina/irina-full.png
- prompt: New panel for the same anime manga. {STYLE} The same workshop, evening light and camera as the first image. {PAPIK} stands at the hood holding the spray gun in his right hand, spraying: a soft mist of dark-cherry paint, the left half of the grey hood already glossy dark cherry, the right half still grey primer; his face tense and concentrated. {IRINA} in {IRINA_WORK} stands at his left shoulder (the shaved short side of her head clearly visible above her left ear, the braid hanging over her other shoulder), pointing at the hood with two fingers held close together, mouth open, giving a command. Thin black manga motion lines along the gun's sweep. {HANDS} {NOTEXT}
- avoid: 0.12 0.10 0.22 0.40; 0.60 0.10 0.22 0.40
- time: evening

### spraying_e2
Быстрая правка (2026-12-09): change ONLY the outdoor lighting to night
- purpose: он красит сам, она командует сбоку («ближе. ты не стену красишь»): облачко вишнёвой краски, первый слой
- needs: paint_pour
- world: house
- avoid: 0.12 0.10 0.22 0.40; 0.60 0.10 0.22 0.40
- time: evening
- gen: edit spraying_e1
- prompt: {QUICK_EDIT} change ONLY the outdoor lighting to night

### spraying
Быстрая правка (2026-12-09): change the outdoor lighting ONLY to night (windows only). remove light sources and buildings in the windows.
- purpose: он красит сам, она командует сбоку («ближе. ты не стену красишь»): облачко вишнёвой краски, первый слой
- needs: paint_pour
- world: house
- avoid: 0.12 0.10 0.22 0.40; 0.60 0.10 0.22 0.40
- time: evening
- gen: edit spraying_e2
- prompt: {QUICK_EDIT} change the outdoor lighting ONLY to night (windows only). remove light sources and buildings in the windows.

### run_close_e1
- purpose: потёк краски на кромке капота: его «потом» застывает прямо на металле
- needs: spraying
- gen: ref, 1216x832
- world: house
- refs: spraying
- prompt: New panel for the same anime manga. {STYLE} Extreme close-up of the edge of the car hood from the first image in the same evening lamp light: the fresh glossy dark-cherry metallic paint, and on the edge a single thick run of wet paint sagging down in a fat teardrop drip; the grey primer still visible on the unpainted right part far behind, out of focus. A thin black manga focus line or two point at the drip. {NOTEXT}
- shows: мокрый свежий потёк на кромке, блестит
- time: evening

### run_close
Быстрая правка (2026-12-09): change the outdoor lighting ONLY to night (windows only). remove light sources and buildings in the windows.
- purpose: потёк краски на кромке капота: его «потом» застывает прямо на металле
- needs: spraying
- world: house
- shows: мокрый свежий потёк на кромке, блестит
- time: evening
- gen: edit run_close_e1
- prompt: {QUICK_EDIT} change the outdoor lighting ONLY to night (windows only). remove light sources and buildings in the windows.

### run_fix
- purpose: он снимает потёк кончиком кисти, пока мокро: «сейчас», не «потом»
- needs: run_close
- gen: edit run_close
- world: house
- refs: docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} Change only this: the fat drip is now being lifted off the edge by the tip of a thin artist's brush held in a young man's right hand (a black rolled shirt sleeve at the edge of the frame, a thin delicate gold chain bracelet on his RIGHT wrist, dark-cherry paint on his fingertips); where the brush has passed the edge is smooth again. Keep the hood, the light and the camera. {HANDS} {NOTEXT}
- time: evening

### buckets_break_e1
- purpose: перерыв между слоями: оба на вёдрах, термос; здесь «я прыгнула, а ты?»
- needs: spraying
- gen: ref, 1216x832
- world: house
- refs: hood_evening docs/characters/irina/irina-face.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same workshop and evening light as the first image, the camera lower. {IRINA} in {IRINA_WORK} (on the left) and {PAPIK} (on the right) sit side by side on two upturned blue plastic buckets, facing the hood: she holds a thermos cup with both hands, he holds a second cup; dark-cherry paint smudges on his fingers. Before them the hood on its stand now all dark cherry metallic with a wet shine (the first coat). The work lamp shines on the hood. Quiet. {HANDS} {NOTEXT}
- avoid: 0.08 0.20 0.28 0.42; 0.55 0.20 0.28 0.42
- shows: оба на вёдрах; он в чёрной рубашке (одежда та, что «из Москвы в одной рубашке»); капот вишнёвый; вечер (время суток) — «каждое утро» про её утро, не про кадр
- time: evening

### buckets_break
Быстрая правка (2026-12-09): change the outdoor lighting ONLY to night (windows only). remove light sources and buildings in the windows.
- purpose: перерыв между слоями: оба на вёдрах, термос; здесь «я прыгнула, а ты?»
- needs: spraying
- world: house
- avoid: 0.08 0.20 0.28 0.42; 0.55 0.20 0.28 0.42
- shows: оба на вёдрах; он в чёрной рубашке (одежда та, что «из Москвы в одной рубашке»); капот вишнёвый; вечер (время суток) — «каждое утро» про её утро, не про кадр
- time: evening
- gen: edit buckets_break_e1
- prompt: {QUICK_EDIT} change the outdoor lighting ONLY to night (windows only). remove light sources and buildings in the windows.

### irina_break_close
- purpose: её лицо крупно в перерыве: вопрос, на который ему отвечать
- needs: buckets_break
- gen: closeup buckets_break 0.03 0.10 0.42 0.55
- world: house
- prompt: Close-up of the woman of the first image, only what is in it, nothing new: her face and shoulders in the warm lamp light, the thermos cup at her chin, she looks sideways at him with raised eyebrows and a crooked half-smile, mouth open asking. {IRINA} {NOTEXT}
- shows: её лицо крупно, стакан термоса; телефона в кадре нет: «выключила телефон» — про этот вечер, а не жест
- phone: none
- time: evening

### papik_break_close
- purpose: его лицо крупно: он думает, что ответить
- needs: buckets_break
- gen: closeup buckets_break 0.50 0.10 0.42 0.55
- world: house
- prompt: Close-up of the young man of the first image, only what is in it, nothing new: his face and shoulders in the warm lamp light, the cup in his hands with cherry paint on his fingers, looking down at the cup, thinking. {PAPIK} {NOTEXT}
- time: evening

### phone_bench
- purpose: его телефон жужжит на верстаке рядом с банкой вишнёвой краски: Kuni~
- needs: paint_pour
- gen: ref, 1216x832
- world: house
- refs: paint_pour
- prompt: New panel for the same anime manga. {STYLE} The workbench of the first image in the same evening light, close, seen from above at an angle: his phone lies face up between the open tin of dark-cherry paint, masking tape and a rag, the screen lit and blank, buzzing (small vibration lines around it), a cherry fingerprint on its frame. {IPHONE} {BLANKSCREEN} {NOTEXT}
- screen: 0.316 0.280 0.488 0.425
- time: evening

### hands_type
- purpose: он отвечает ей руками в краске; Ирина у плеча смотрит в экран
- needs: phone_bench
- gen: ref, 1216x832
- world: house
- refs: phone_bench docs/characters/irina/irina-face.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same workshop and evening light. Over-the-shoulder close shot: his hands (black rolled sleeves, the silver watch on his LEFT wrist) with dark-cherry paint on the fingers hold his phone upright, screen facing the viewer, and type with one thumb, the screen lit and blank; from the right {IRINA} in {IRINA_WORK} leans in over his shoulder looking at the screen with a curious sideways look. {IPHONE} {BLANKSCREEN} {HANDS} {NOTEXT}
- avoid: 0.60 0.05 0.30 0.50
- screen: 0.291 0.200 0.139 0.440 4
- shows: телефон в его руках в краске, экран к читателю; Ирина заглядывает через плечо
- time: evening

### guide_hands_e1
- purpose: второй слой: её рука поверх его руки на краскопульте, как когда-то за багажник велика
- needs: spraying
- gen: ref, 1216x832
- world: house
- refs: spraying docs/characters/irina/irina-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same workshop and evening light as the first image, a closer medium shot: {PAPIK} holds the spray gun at the hood, which is now all dark cherry (the first coat); {IRINA} in {IRINA_WORK} stands just behind his right shoulder and puts her right hand over his right hand on the gun's grip, guiding his arm, her face calm and close, a small big-sister smile; he looks at the hood, concentrated, a little embarrassed. A soft mist of dark-cherry paint from the nozzle. {HANDS} {NOTEXT}
- avoid: 0.30 0.05 0.25 0.40; 0.55 0.05 0.25 0.40
- time: evening

### guide_hands
Быстрая правка (2026-12-09): change the outdoor lighting ONLY to night (windows only). remove light sources and buildings in the windows.
- purpose: второй слой: её рука поверх его руки на краскопульте, как когда-то за багажник велика
- needs: spraying
- world: house
- avoid: 0.30 0.05 0.25 0.40; 0.55 0.05 0.25 0.40
- time: evening
- gen: edit guide_hands_e1
- prompt: {QUICK_EDIT} change the outdoor lighting ONLY to night (windows only). remove light sources and buildings in the windows.

### clear_coat
- purpose: последний слой (лак): капот блестит, отражает лампу
- needs: spraying
- gen: edit spraying
- world: house
- refs: docs/characters/irina/irina-face.png
- prompt: {EDIT_STYLE} Change only this: the whole hood is now deep glossy dark-cherry metallic, a mirror-like wet clear-coat shine with the white reflection of the lamp on it; he sprays a thin clear mist of lacquer (no colour); she stands at his shoulder with her arms crossed now, silent, watching. Everything else stays the same. {NOTEXT}
- time: evening

### reveal_e1
Пик главы: оба молча смотрят на ровный блестящий капот. Без слов.
- purpose: «докрасили»: капот — зеркало, в нём отражаются оба; немая большая панель
- needs: clear_coat
- gen: ref, 1216x832
- world: house
- refs: clear_coat docs/characters/irina/irina-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same workshop and evening light as the first image. Seen from in front of the hood at a low angle: the long deep glossy dark-cherry metallic hood on its stand fills the lower half, mirror-smooth, with the reflections of the lamp and of the two of them in its shine. Behind it stand side by side {IRINA} in {IRINA_WORK} (left) and {PAPIK} (right) with the spray gun lowered, both silent, both just looking down at the hood with soft tired faces; she has dark-cherry paint on her palms, he on his fingers. Soft sparkle lines on the gloss. {HANDS} {NOTEXT}
- avoid: 0.22 0.05 0.22 0.40; 0.55 0.05 0.22 0.40
- time: evening

### reveal
Быстрая правка (2026-12-09): change the outdoor lighting ONLY to night (windows only). remove light sources and buildings in the windows.
- purpose: «докрасили»: капот — зеркало, в нём отражаются оба; немая большая панель
- needs: clear_coat
- world: house
- avoid: 0.22 0.05 0.22 0.40; 0.55 0.05 0.22 0.40
- time: evening
- gen: edit reveal_e1
- prompt: {QUICK_EDIT} change the outdoor lighting ONLY to night (windows only). remove light sources and buildings in the windows.

### handprint_e1
- purpose: её ладонь в краске шлёпает ему по плечу: вишнёвый отпечаток на чёрной рубашке — «на память», вместо слов
- needs: reveal
- gen: ref, 1216x832
- world: house
- refs: reveal docs/characters/irina/irina-face.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same workshop and evening light, medium shot of the two of them by the glossy dark-cherry hood. {IRINA} in {IRINA_WORK} (on the right) slaps her paint-covered palm onto his shoulder, grinning wide; a fresh glossy dark-cherry handprint on the black shirt of {PAPIK} (on the left), who turns his head to the print, mouth open in protest. A small impact burst at her palm, short manga motion lines. {HANDS} {NOTEXT}
- avoid: 0.10 0.08 0.22 0.42; 0.58 0.08 0.22 0.42
- shows: вишнёвый отпечаток ладони на его чёрной рубашке (одежда); она смеётся, он возмущён
- time: evening

### handprint
Быстрая правка (2026-12-09): change the outdoor lighting ONLY to night (windows only). remove light sources and buildings in the windows.
- purpose: её ладонь в краске шлёпает ему по плечу: вишнёвый отпечаток на чёрной рубашке — «на память», вместо слов
- needs: reveal
- world: house
- avoid: 0.10 0.08 0.22 0.42; 0.58 0.08 0.22 0.42
- shows: вишнёвый отпечаток ладони на его чёрной рубашке (одежда); она смеётся, он возмущён
- time: evening
- gen: edit handprint_e1
- prompt: {QUICK_EDIT} change the outdoor lighting ONLY to night (windows only). remove light sources and buildings in the windows.

### handprint_close
Крупный план `handprint` для 05_beforeparty/08_hood/Hood.cpp:358: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup handprint 0.4654 0.0907 0.5090 0.4185
- time: evening
- world: house
- avoid: 0.225 0.000 0.432 0.978
- prompt: the same as the first image.
- irina: 0.47 0.48

### gun_wash
- purpose: уборка: она промывает пистолет, он оттирает руки тряпкой; капот блестит сзади; «сутки не трогать»
- needs: handprint
- gen: ref, 1216x832
- world: house
- refs: handprint docs/characters/irina/irina-face.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same workshop and evening light as the first image: at Irina's workbench on the LEFT, {IRINA} in {IRINA_WORK} (the shaved short side of her head above her LEFT ear clearly visible, all the long hair swept to her right side into the braid) rinses the spray gun in a glass jar of clear solvent, swishing it, talking over her shoulder with a crooked smile; next to her on the right {PAPIK} wipes his paint-smudged fingers with a rag, a glossy dark-cherry handprint on the shoulder of his black shirt. Behind them in the centre the glossy dark-cherry hood on its stand reflects the lamp. {HANDS} {NOTEXT}
- avoid: 0.15 0.05 0.25 0.40; 0.50 0.05 0.25 0.40
- time: evening

### lock_up
- purpose: они закрывают мастерскую; ночь, фонарь; «в субботу?» — «в субботу»
- needs: handprint
- gen: edit coop_evening
- world: house
- refs: docs/characters/irina/irina-full.png docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} Change it to late NIGHT: black-blue sky, only the street lamp. In front of the closed big sectional door of the workshop building, the woman of the second image ({IRINA}; {IRINA_WORK} with a grey coat over it) crouches snapping the heavy padlock shut; the young man of the third image ({PAPIK}) stands next to her, a glossy dark-cherry handprint on the shoulder of his black shirt. Their breath is visible in the cold. Nobody else around. Keep the place (the oka_aquarium exterior building, yard and fence, no painted car) and the camera. {HANDS} {NOTEXT}
- avoid: 0.50 0.25 0.20 0.45; 0.72 0.25 0.18 0.45
- time: night

### sink_hands
- purpose: дома ночью: он моет руки, вода розовая от вишнёвой краски, краска под ногтями не отходит
- gen: ref, 1216x832
- world: house
- refs: docs/locations/mansion/bathroom.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Close-up at NIGHT in the same old-fashioned bathroom of the mansion as in the first image (marble, brass tap), candle-warm light, seen from his eyes: his two male hands (black shirt sleeves rolled up, the silver watch on his LEFT wrist, the thin gold bracelet on his RIGHT wrist), palms DOWN, rubbing each other under the running brass tap over a white basin, irregular dried smudges and specks of dark-cherry car paint on his knuckles and fingertips and a dark line of paint in the creases at the nail edges (unpainted short male nails, NOT nail polish, NOT a manicure), the water running pinkish-red into the drain, a cake of soap. {HANDS} {NOTEXT}
- time: night

### sink_kuni_door
Та же ночь, та же ванная: Куня заглядывает в дверь, пока он отмывает руки. Ночь, она для себя — в его рубашке
(`docs/characters/kuni/README.md`, «Одежда по сценам»).
- purpose: «ну чё, смывается?» — она заглядывает к нему в ванную ночью (автор, 2026-12-09)
- needs: sink_hands
- gen: ref, 1216x832
- world: house
- time: night
- refs: docs/locations/mansion/bathroom.webp sink_hands docs/characters/kuni/kuni-shirt.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} NIGHT in the same old-fashioned marble bathroom of the mansion as in the first image, candle-warm light from the brass wall sconces, the window dark. Seen from where he stands at the basin (the basin, the mirror and the tap are BEHIND the camera and NOT in the frame): a closer medium shot of the bathroom doorway only, the tall panelled door swung open, the dark corridor behind it, a strip of marble wall with one brass candle sconce on the left. The petite catgirl of the third image (fourth for the face): long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; {KSHIRT}; she leans her shoulder on the door frame and peeks in, holding the frame with one hand, her head tilted, her cat ears up and turned forward, a small curious teasing smile with the little fang, looking at the viewer (at him by the basin). Her tail curls around the door frame. She is close and large: from the knees up, filling the right two thirds of the frame height, her face in the upper part of the frame; the left third is the quiet marble wall with the sconce. Exactly one person, no man in the frame. {HANDS} {NOTEXT}
- shows: Куня в его рубашке заглядывает в ванную, ночь
- kuni: 0.81 0.25

### sink_kuni_door_pink
After the cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit sink_kuni_door
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the bathroom, the light.
- kuni: 0.81 0.25

### sink_shirt
Он у раковины боком, мокрые руки в краске, оттягивает рубашку и показывает ей отпечаток Иры.
- purpose: «прикинь, Ира на рубашке мне след оставила!»
- needs: sink_kuni_door
- gen: ref, 1216x832
- world: house
- time: night
- refs: sink_hands docs/locations/mansion/bathroom.webp docs/characters/owner/papik-dream-full.png handprint
- prompt: New panel for the same anime manga. {STYLE} The same marble bathroom of the mansion at NIGHT as in the first two images, candle-warm light, the brass tap still running into the white basin in the LEFT foreground, the gilded mirror on the wall behind it. There is exactly ONE basin in the room, only that one; behind him plain marble wall. {PAPIK} (third image), medium shot from the waist up, stands at the basin, his body and his head turned to the RIGHT of the frame, looking at the open bathroom door at the right edge (where she stands, out of the frame); with his wet left hand (the silver watch on the LEFT wrist, paint specks on the knuckles) he pulls the black shirt away from his chest to show the big glossy dark-cherry handprint on it (the same handprint as in the fourth image), grinning half indignant, half proud, eyebrows up, telling her about it. Water drips from his fingers. Exactly one person, nobody else in the frame. {HANDS} {NOTEXT}
- shows: вишнёвый отпечаток на его рубашке; он рассказывает ей
- papik: 0.68 0.18

### sink_kuni_smile
- purpose: «ну и славно. такие вещи не отстирываются.» — её тёплая реакция, крупнее
- needs: sink_shirt
- gen: edit sink_kuni_door
- world: house
- time: night
- prompt: {EDIT_STYLE} The same girl in the same doorway, the same shirt and light; only her face and head change: she rests her temple on the door frame, her eyes softly half closed, a warm gentle smile, a light blush, her ears relaxed. Nothing else changes. {HANDS} {NOTEXT}
- shows: Куня тепло улыбается, прислонившись виском к косяку
- kuni: 0.82 0.20

### sink_kuni_smile_pink
After the cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit sink_kuni_smile
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the bathroom, the light.
- kuni: 0.82 0.20

### sink_kuni_flat
💀 угасает (`fading(L)`): на смене и ночью — в форме, стоит прямо, руки сложены, вежливое пустое лицо.
- purpose: «чем могу помочь?» / «отстирается. утром скажите — закажу новую.» — сервис вместо тепла (от Куни, 2026-12-09)
- needs: sink_hands
- gen: ref, 1216x832
- world: house
- time: night
- refs: sink_kuni_door docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} The same marble bathroom at NIGHT, the same half-open door on the RIGHT and the same camera and candle light as in the first image. {KUNI} (second image for the uniform, third for the face) stands upright in the doorway, NOT leaning, her hands folded in front of the white apron, like a servant waiting for an order; a polite, empty, flat face, no smile, her cat ears lowered to the sides, her tail hanging straight down. She looks at the viewer. Only her, from the knees up, in the right half of the frame; the left half is the quiet bathroom wall with the brass sconce. Exactly one person, no man in the frame. {HANDS} {NOTEXT}
- shows: Куня в форме в дверях, руки сложены, пустое лицо
- kuni: 0.83 0.25

### sink_kuni_flat_pink
After the cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit sink_kuni_flat
- world: house
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the bathroom, the light.
- kuni: 0.83 0.25

### home_desk_e1
Основа: гостиная особняка ночью; от неё `phone_night` (здесь); тот же кадр — `09_parents/home_desk`.
- purpose: дома ночью: контейнер маминых котлет у монитора, он пишет маме сам
- gen: ref, 1216x832
- world: house
- refs: 05_beforeparty/01_invitation/phone_hand_home docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same close-up as the first image, but at NIGHT: his hand holds the smartphone in the living room of the mansion, the fireplace embers glowing low and warm behind, dark windows; on the small table beside him in the frame stands a plastic food container with cutlets. The screen faces the viewer, lit and blank, his thumb typing. Only his forearm with the rolled black sleeve and the silver watch on the LEFT wrist. {IPHONE} {BLANKSCREEN} {HANDS} {NOTEXT}
- screen: 0.40 0.30 0.20 0.55
- screen: 0.280 0.147 0.300 0.536
- time: night

### phone_night
- purpose: ночью он сразу шлёт маме фото капота: «сегодня, не потом»; на пальцах вишня
- needs: sink_hands
- gen: edit home_desk_e1
- world: house
- prompt: {EDIT_STYLE} Change only this: remove the plastic food container, the small table beside him is empty; add dried smudges of dark-cherry car paint on his knuckles and fingertips. Keep the phone, its blank lit screen, the hands, the watch, the room and the light exactly the same. {HANDS} {NOTEXT}
- screen: 0.264 0.149 0.313 0.540
- time: night

## Фото в чатах

Фото, которые он шлёт с телефона (`kn::minePhoto`): движок рисует их карточкой 4:3 в пузыре чата (автор, 2026-12-08:
«[фото: …]» текстом — халтура; страж `Story.ChatPhotosArePictures`). Снимок с руки, первым лицом, чуть косо, без людей.

### photo_bar
Его снимок Барсуку в ср полдень (`Week.cpp`, «пиздишь» → фото → «охуеть. прогресс»): утром он был в зале у Яры
(`05_beforeparty/07_gym`), пустой гриф в той же силовой раме у зеркал.
- purpose: доказательство «в качалку сходил»: гриф в раме зала Яры, как его снимают на телефон
- gen: ref, 1024x768
- world: irl
- phone: none
- refs: 05_beforeparty/07_gym/rack_bar docs/locations/gym/gym.webp
- prompt: New picture for the same anime manga, in its anime art style (not a real photo). {STYLE} A quick casual snapshot taken with a smartphone camera from the hand, first person, slightly tilted, in the same gym as the two images (light green walls, black rubber puzzle floor tiles, the wall of mirrors, fluorescent ceiling lamps), soft cold morning daylight from the windows. Taken at chest height from one side of the power rack of the first image, close and at a casual diagonal (the horizon tilted about ten degrees, the rack cut off by the frame edges, not centred, not symmetrical): the bare steel barbell (no plates on it) resting on the hooks of the dark power rack, the bar running diagonally across the frame from the near lower left to the far right, the steel shine of the bar in the window light; at the bottom two plain black rubber plates leaning on the rack's foot on the black puzzle floor. The plates and the bar are completely blank: no numbers, no letters, no markings on them. In the background, out of focus, a piece of the green wall and the windows; the wall of mirrors is behind the camera, not in the picture. Nobody in the picture, no hands. A little motion blur at one edge, an ordinary unposed photo. {NOTEXT}
- shows: пустой гриф в силовой раме; людей нет
- time: morning

### photo_hood_half
Ему пишет Kuni~ посреди первого слоя (`Hood.cpp`, `hoodKuni`): «скоро буду. руки в краске» и фото капота — левая
половина уже вишнёвая, правая ещё в грунте, как в `spraying`.
- purpose: его снимок для Kuni~: капот наполовину вишнёвый — чем он занят
- needs: spraying
- gen: ref, 1024x768
- world: house
- phone: none
- refs: spraying hood_evening
- prompt: New picture for the same anime manga, in its anime art style (not a real photo). {STYLE} A quick casual snapshot taken with a smartphone camera from the hand, first person, slightly tilted, in the same workshop and evening lamp light as the first image. The long car hood on its metal paint stand fills the frame: its LEFT half already glossy dark-cherry metallic paint, fresh and wet with the white reflection of the work lamp, its RIGHT half still matte grey primer, a straight soft edge of paint mist between them; beige masking tape along the hood's edge. Behind it the paint-splattered workshop out of focus. Nobody in the picture, no hands. An ordinary unposed photo, slightly soft focus. {NOTEXT}
- shows: капот: левая половина вишнёвая, правая в грунте; людей нет
- time: evening

### photo_hood
Фото маме ночью (`Hood.cpp`, `hoodDone`): «маме фотку скинь» — готовый капот, как в `reveal`, снятый перед уходом.
- purpose: его снимок для мамы: докрашенный блестящий капот
- needs: reveal
- gen: ref, 1024x768
- world: house
- phone: none
- refs: reveal clear_coat
- prompt: New picture for the same anime manga, in its anime art style (not a real photo). {STYLE} A quick casual snapshot taken with a smartphone camera from the hand, first person, slightly from above and tilted, in the same workshop and evening lamp light as the first image. The long car hood on its metal paint stand fills the frame, all of it deep glossy dark-cherry metallic, mirror-smooth, the white reflection of the work lamp on the gloss, the masking tape already removed. Behind it the workshop out of focus. Nobody in the picture, no people reflected in the paint, no hands. An ordinary proud unposed photo. {NOTEXT}
- shows: весь капот вишнёвый, блестит; людей нет
- time: evening
