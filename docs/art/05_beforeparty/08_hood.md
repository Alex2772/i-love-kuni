# Арт: 05_beforeparty/08_hood

Картинки: `data/img/05_beforeparty/08_hood/`, сцены: `story/src/story/05_beforeparty/08_hood/`, список id: `story/src/story/05_beforeparty/08_hood/Images.h`.
Формат — `docs/art/README.md`. Глава «Глава 13. Капот», что в ней: комментарий в начале её `.cpp` и `TASK_side_cast_expansion.md` «Календарь».

**Мир Куни** (автор 2026-12-05: сцены капота — в мире Куни, мастерская как в гл. 6, стиль `{STYLE}` из
`docs/art/02_world/02_workshop.md`, не `{IRL7}`/`{KAWAII7}`). Обе ветки главы в одном мире:
- **Мастерская** — `docs/locations/workshop` (в репликах — «мастерская», не «гараж»: гараж — у Яры, Валерин). Ушла с
  работы: он приходит днём (`*_day`, серый свет из окон под потолком), её первый заказ — бак мотоцикла; потом смеркается,
  и капот красят вечером. Не ушла: вечер с самого начала, она с работы в офисном. Покраска (`hood_*`) — общая для обоих,
  вечер: лампы и прожектор, окна тёмные. Машины в мастерской нет, только капот на стойке.
- **Без мастерской** — ужин у родителей (`docs/locations/parents`, мир Куни): родители в кадре не появляются (голос
  мамы, руки, тарелки, газета папы).

Папик — грёзная версия `{PAPIK}` (чёрная рубашка, рукава закатаны), Ирина — `{IRINA}`; в мастерской — `{IRINA_WORK}`.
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
- prompt: New panel for the same anime manga. {STYLE} A grey late-autumn DAY. The place outside is exactly the exterior of the first image (keep the same building, the same big raised sectional door, the wet grey concrete yard, the chain-link fence, the parked cars far in the background, the overcast sky), but with NO painted car and no car in front of the door: only the empty wet concrete yard. Mirror the composition: the building with its big raised sectional door fills the RIGHT half of the frame, the open yard the LEFT half. Inside the door opening, exactly the airbrush workshop of the second image (the workbench, the grey hood on its paint stand, cold fluorescent light). EXACTLY TWO people in total and Irina appears ONCE only: in the door opening stands a woman ({IRINA}; {IRINA_WORK}) with an airbrush in one hand, waving at him with the other, smiling. Seen from behind him, in the left foreground, OUTSIDE on the wet yard, back to the camera, medium shot: {PAPIK} (the man of the third image), walking towards her across the yard. He is not inside the building. {HANDS} {NOTEXT}
- avoid: 0.62 0.25 0.16 0.50; 0.20 0.35 0.15 0.50
- time: day

### coop_evening
Не ушла: вечер, фонарь, Ирина идёт с работы, в офисном, с ключами; рольставня опущена.
- purpose: то же место вечером, после её работы; она в офисном — сразу видно, что она не ушла
- gen: edit coop_day
- world: house
- refs: docs/characters/irina/irina-face.png docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} Change it to a late-autumn EVENING: dark blue sky, a single street lamp on a pole by the building with warm light, the big sectional door of the workshop building is now CLOSED and padlocked with a heavy padlock at its bottom edge. Keep the building, the yard, the chain-link fence and the parked cars exactly as in the first image (the oka_aquarium exterior), no painted car, no brick boxes. He ({PAPIK}) now stands by the closed door, waiting, facing the camera. From the far side of the yard walks the woman of the second image ({IRINA}), now in {IRINA_OFFICE}, a bunch of keys raised in her hand, tired, mouth open as she calls out to him. Keep the place, the camera and the style. {HANDS} {NOTEXT}
- avoid: 0.55 0.25 0.15 0.50; 0.30 0.35 0.12 0.45
- time: evening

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
- prompt: New panel for the same anime manga. {STYLE} The same workshop and DAY light as the first image, the camera a bit closer and lower. {IRINA} in {IRINA_WORK} sits on an upturned blue plastic bucket on the left, a thermos cup of tea in both hands, talking with a crooked half-smile, looking at him. Opposite her on the right on a second upturned bucket sits {PAPIK}, elbows on his knees, listening. Between and behind them the grey primed hood on its stand; the black motorcycle tank with the orange flames stands drying on the workbench behind her. {HANDS} {NOTEXT}
- avoid: 0.08 0.15 0.25 0.40; 0.65 0.15 0.25 0.40
- time: day

### irina_day_close
- purpose: её лицо крупно, когда она говорит про страх
- needs: talk_day
- gen: closeup talk_day 0.03 0.08 0.42 0.58
- world: house
- prompt: Close-up of the woman on the left of the first image, only what is in it, nothing new: her face and shoulders, the thermos cup in her hands, a serious look under the crooked smile, mouth open as she speaks. {IRINA} {NOTEXT}
- shows: её лицо крупно, глаза открыты; «глаза открыла» — про утро понедельника, не про кадр
- time: day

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

### spraying
- purpose: он красит сам, она командует сбоку («ближе. ты не стену красишь»): облачко вишнёвой краски, первый слой
- needs: paint_pour
- gen: ref, 1216x832
- world: house
- refs: hood_evening docs/characters/owner/papik-dream-full.png docs/characters/irina/irina-full.png
- prompt: New panel for the same anime manga. {STYLE} The same workshop, evening light and camera as the first image. {PAPIK} stands at the hood holding the spray gun in his right hand, spraying: a soft mist of dark-cherry paint, the left half of the grey hood already glossy dark cherry, the right half still grey primer; his face tense and concentrated. {IRINA} in {IRINA_WORK} stands at his left shoulder (the shaved short side of her head clearly visible above her left ear, the braid hanging over her other shoulder), pointing at the hood with two fingers held close together, mouth open, giving a command. Thin black manga motion lines along the gun's sweep. {HANDS} {NOTEXT}
- avoid: 0.12 0.10 0.22 0.40; 0.60 0.10 0.22 0.40
- time: evening

### run_close
- purpose: потёк краски на кромке капота: его «потом» застывает прямо на металле
- needs: spraying
- gen: ref, 1216x832
- world: house
- refs: spraying
- prompt: New panel for the same anime manga. {STYLE} Extreme close-up of the edge of the car hood from the first image in the same evening lamp light: the fresh glossy dark-cherry metallic paint, and on the edge a single thick run of wet paint sagging down in a fat teardrop drip; the grey primer still visible on the unpainted right part far behind, out of focus. A thin black manga focus line or two point at the drip. {NOTEXT}
- shows: мокрый свежий потёк на кромке, блестит
- time: evening

### run_fix
- purpose: он снимает потёк кончиком кисти, пока мокро: «сейчас», не «потом»
- needs: run_close
- gen: edit run_close
- world: house
- refs: docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} Change only this: the fat drip is now being lifted off the edge by the tip of a thin artist's brush held in a young man's right hand (a black rolled shirt sleeve at the edge of the frame, a thin delicate gold chain bracelet on his RIGHT wrist, dark-cherry paint on his fingertips); where the brush has passed the edge is smooth again. Keep the hood, the light and the camera. {HANDS} {NOTEXT}
- time: evening

### buckets_break
- purpose: перерыв между слоями: оба на вёдрах, термос; здесь «я прыгнула, а ты?»
- needs: spraying
- gen: ref, 1216x832
- world: house
- refs: hood_evening docs/characters/irina/irina-face.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same workshop and evening light as the first image, the camera lower. {IRINA} in {IRINA_WORK} (on the left) and {PAPIK} (on the right) sit side by side on two upturned blue plastic buckets, facing the hood: she holds a thermos cup with both hands, he holds a second cup; dark-cherry paint smudges on his fingers. Before them the hood on its stand now all dark cherry metallic with a wet shine (the first coat). The work lamp shines on the hood. Quiet. {HANDS} {NOTEXT}
- avoid: 0.08 0.20 0.28 0.42; 0.55 0.20 0.28 0.42
- shows: оба на вёдрах; он в чёрной рубашке (одежда та, что «из Москвы в одной рубашке»); капот вишнёвый; вечер (время суток) — «каждое утро» про её утро, не про кадр
- time: evening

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

### guide_hands
- purpose: второй слой: её рука поверх его руки на краскопульте, как когда-то за багажник велика
- needs: spraying
- gen: ref, 1216x832
- world: house
- refs: spraying docs/characters/irina/irina-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same workshop and evening light as the first image, a closer medium shot: {PAPIK} holds the spray gun at the hood, which is now all dark cherry (the first coat); {IRINA} in {IRINA_WORK} stands just behind his right shoulder and puts her right hand over his right hand on the gun's grip, guiding his arm, her face calm and close, a small big-sister smile; he looks at the hood, concentrated, a little embarrassed. A soft mist of dark-cherry paint from the nozzle. {HANDS} {NOTEXT}
- avoid: 0.30 0.05 0.25 0.40; 0.55 0.05 0.25 0.40
- time: evening

### clear_coat
- purpose: последний слой (лак): капот блестит, отражает лампу
- needs: spraying
- gen: edit spraying
- world: house
- prompt: {EDIT_STYLE} Change only this: the whole hood is now deep glossy dark-cherry metallic, a mirror-like wet clear-coat shine with the white reflection of the lamp on it; he sprays a thin clear mist of lacquer (no colour); she stands at his shoulder with her arms crossed now, silent, watching. Everything else stays the same. {NOTEXT}
- time: evening

### reveal
Пик главы: оба молча смотрят на ровный блестящий капот. Без слов.
- purpose: «докрасили»: капот — зеркало, в нём отражаются оба; немая большая панель
- needs: clear_coat
- gen: ref, 1216x832
- world: house
- refs: clear_coat docs/characters/irina/irina-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same workshop and evening light as the first image. Seen from in front of the hood at a low angle: the long deep glossy dark-cherry metallic hood on its stand fills the lower half, mirror-smooth, with the reflections of the lamp and of the two of them in its shine. Behind it stand side by side {IRINA} in {IRINA_WORK} (left) and {PAPIK} (right) with the spray gun lowered, both silent, both just looking down at the hood with soft tired faces; she has dark-cherry paint on her palms, he on his fingers. Soft sparkle lines on the gloss. {HANDS} {NOTEXT}
- avoid: 0.22 0.05 0.22 0.40; 0.55 0.05 0.22 0.40
- time: evening

### handprint
- purpose: её ладонь в краске шлёпает ему по плечу: вишнёвый отпечаток на чёрной рубашке — «на память», вместо слов
- needs: reveal
- gen: ref, 1216x832
- world: house
- refs: reveal docs/characters/irina/irina-face.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same workshop and evening light, medium shot of the two of them by the glossy dark-cherry hood. {IRINA} in {IRINA_WORK} (on the right) slaps her paint-covered palm onto his shoulder, grinning wide; a fresh glossy dark-cherry handprint on the black shirt of {PAPIK} (on the left), who turns his head to the print, mouth open in protest. A small impact burst at her palm, short manga motion lines. {HANDS} {NOTEXT}
- avoid: 0.10 0.08 0.22 0.42; 0.58 0.08 0.22 0.42
- shows: вишнёвый отпечаток ладони на его чёрной рубашке (одежда); она смеётся, он возмущён
- time: evening

### handprint_close
Крупный план `handprint` для 05_beforeparty/08_hood/Hood.cpp:358: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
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

## Без мастерской: ужин у родителей

### phone_night
- purpose: ночью он сразу шлёт маме фото капота: «сегодня, не потом»; на пальцах вишня
- needs: sink_hands
- gen: edit home_desk
- world: house
- prompt: {EDIT_STYLE} Change only this: remove the plastic food container, the small table beside him is empty; add dried smudges of dark-cherry car paint on his knuckles and fingertips. Keep the phone, its blank lit screen, the hands, the watch, the room and the light exactly the same. {HANDS} {NOTEXT}
- screen: 0.264 0.149 0.313 0.540
- time: night

### podezd
Вечер у подъезда родителей: Ирина ждёт с тортом. Их первая встреча вживую на этом маршруте.
- purpose: новое место (дом родителей) с первого кадра; Ирина вживую — в офисном, с коробкой торта
- gen: ref, 1216x832
- world: house
- refs: docs/locations/parents/kitchen.webp docs/characters/irina/irina-full.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} A late-autumn EVENING by the entrance of an ordinary nine-storey Russian panel apartment block: a concrete porch with a small canopy and a metal door with an intercom panel, a bench, yellow leaves on the asphalt, warm lit windows above, dark blue sky. {IRINA}, wearing {IRINA_OFFICE}, waits by the door holding a white cake box tied with string; she looks at {PAPIK}, who walks up from the left with his hands in his trouser pockets. Her eyebrow raised, sizing him up. {HANDS} {NOTEXT}
- avoid: 0.55 0.15 0.20 0.45; 0.15 0.20 0.18 0.45
- time: evening

### irina_look
- purpose: её лицо: «ну чё, живой? похудел, по роже видно»
- needs: podezd
- gen: closeup podezd 0.48 0.08 0.38 0.50
- world: house
- prompt: Close-up of the woman of the first image, only what is in it, nothing new: her face and shoulders in the evening light, the cake box at her chest, one eyebrow raised, a crooked teasing half-smile, mouth open speaking. {IRINA} {NOTEXT}
- time: evening

### hall_slippers
- purpose: прихожая родителей: мамины руки протягивают ему тапочки (мама без лица); Ирина уже снимает пальто
- needs: podezd
- gen: ref, 1216x832
- world: house
- refs: docs/locations/parents/kitchen.webp docs/characters/owner/papik-dream-full.png docs/characters/irina/irina-face.png
- prompt: New panel for the same anime manga. {STYLE} A narrow hallway of the same old couple's flat as in the first image (the same patterned wallpaper, linoleum, warm yellow light), EVENING: a coat rack with coats, a small mirror, a shoe shelf. From the right edge of the frame only an older woman's hands and forearms (a knitted cardigan sleeve, a wedding ring) hold out a pair of worn checkered house slippers to {PAPIK}, who stands just inside the door looking down at them, awkward; her face is NOT in the frame. Behind him {IRINA} hangs up her grey coat, smirking. {HANDS} {NOTEXT}
- avoid: 0.25 0.10 0.20 0.45; 0.55 0.05 0.18 0.40
- time: evening

### table
Опорный кадр ужина: они друг напротив друга, руки родителей входят с краёв.
- purpose: кухня родителей: стол, он и Ирина; мама (руки с тарелкой) и папа (газета, руки) без лиц
- needs: hall_slippers
- gen: ref, 1216x832
- world: house
- refs: docs/locations/parents/kitchen.webp docs/characters/irina/irina-face.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same kitchen as in the first image, EVENING, the warm flowered lampshade over the table, the window with geraniums and the lit panel block opposite. At the table with the white cherry-pattern oilcloth: {PAPIK} sits on the left side facing right, {IRINA} in a cream blouse sits opposite him facing left, her braid over her shoulder. On the table cutlets, mashed potatoes, salad, bread, a flowered teapot, the cake box. From the top edge only an older woman's hands (knitted cardigan sleeve, wedding ring) set down a plate of cutlets; at the right edge only an older man's hands holding a folded newspaper and a pair of reading glasses lying on the oilcloth. No parent faces in the frame. {HANDS} {NOTEXT}
- avoid: 0.10 0.25 0.22 0.40; 0.62 0.25 0.22 0.40
- time: evening

### papik_table
- purpose: его лицо за столом: мамины вопросы бьют в него
- needs: table
- gen: closeup table 0.05 0.20 0.40 0.55
- world: house
- prompt: Close-up of the young man of the first image, only what is in it, nothing new: his face and shoulders in the warm lamp light, a fork in his hand, a strained awkward smile, a small drop of sweat at his temple. {PAPIK} {NOTEXT}
- time: evening

### irina_table
- purpose: её лицо за столом: смешок старшей сестры
- needs: table
- gen: closeup table 0.55 0.20 0.40 0.55
- world: house
- prompt: Close-up of the woman of the first image, only what is in it, nothing new: her face and shoulders in the warm lamp light, a cup of tea at her lips hiding a smirk, eyes sliding sideways to her brother. {IRINA} {NOTEXT}
- shows: её ухмылка за столом; румянец — у него, он в соседней панели, не здесь
- time: evening

### kick
- purpose: под столом: её нога в офисной туфле пинает его кроссовок — «скажи уже»
- needs: table
- gen: ref, 1216x832
- world: house
- refs: table
- prompt: New panel for the same anime manga. {STYLE} Under the same kitchen table, evening light: the cherry-pattern oilcloth hanging over the edge at the top, the table legs, linoleum floor; a woman's foot in a dark flat office shoe and dark trousers kicks the ankle of a man's black leather shoe under black trousers. A small wordless white impact star at the kick and short manga motion lines, absolutely no letters or sound-effect words anywhere. {NOTEXT}
- time: evening

### phone_lap
- purpose: под столом в его руке жужжит телефон: Kuni~
- needs: table
- gen: ref, 1216x832
- world: house
- refs: kick
- prompt: New panel for the same anime manga. {STYLE} Under the same kitchen table, the same evening light: his hand (black rolled shirt sleeve) holds his phone low on his lap over black trousers, the phone's FRONT with its lit blank screen facing up towards the viewer (the back and the cameras of the phone NOT visible), the Dynamic Island pill at the top of the screen,, half hidden under the cherry-pattern oilcloth edge, the screen lit and blank, buzzing (small vibration lines). The silver watch on his LEFT wrist. {IPHONE} {BLANKSCREEN} {HANDS} {NOTEXT}
- screen: 0.40 0.25 0.20 0.55
- screen: 0.408 0.175 0.176 0.494 -9.5
- time: evening

### dad_hands
- purpose: папа: газета опускается, руки снимают очки — он впервые что-то спрашивает (лица нет)
- needs: table
- gen: ref, 1216x832
- world: house
- refs: table
- prompt: New panel for the same anime manga. {STYLE} The same kitchen table and evening light, close on the right side of the table: an older man's big hands (a worn checkered flannel shirt cuff, a wedding ring, an old steel wristwatch) lower a folded newspaper onto the oilcloth and take off a pair of reading glasses; his face is out of the frame above. A cup of tea and a plate with a cutlet in front of him. {HANDS} {NOTEXT}
- time: evening

### irina_surprised
- purpose: «…серьёзно?» — она ставит чашку, впервые без усмешки
- needs: irina_table
- gen: edit irina_table
- world: house
- prompt: {EDIT_STYLE} Change only this: she has put the cup down, her eyes are wide open, her eyebrows up, lips parted, surprised, no smirk at all. Everything else stays the same. {NOTEXT}
- time: evening

### album_hands
- purpose: мамины руки листают альбом: мальчик с моделькой; мама без лица
- needs: table
- gen: ref, 1216x832
- world: house
- refs: table
- prompt: New panel for the same anime manga. {STYLE} The same kitchen table with the white cherry-pattern oilcloth and the same warm evening lamp light as the first image, close from above: an older woman's hands (a knitted beige cardigan sleeve, a wedding ring) hold open an old family photo album on the table, her finger pointing at one faded photo glued in it: a small boy of about ten at a desk proudly holding a turquoise plastic model car with a bare grey hood. Teacups and a plate with a cutlet at the edges. Her face is NOT in the frame. {HANDS} {NOTEXT}
- avoid: 0.65 0.05 0.30 0.30
- time: evening

### old_room
- purpose: его старая комната у родителей: всё как было, на полке модель американца 60-х с некрашеным капотом
- needs: table
- gen: ref, 1216x832
- world: house
- refs: docs/locations/parents/kitchen.webp docs/characters/owner/papik-dream-full.png docs/characters/irina/irina-face.png
- prompt: New panel for the same anime manga. {STYLE} A small teenage boy's room in the same old couple's flat (the same wallpaper style and warm light), EVENING, a desk lamp on: a narrow bed with a plaid blanket, space posters with planets and a rocket on the wall (no text), an old CRT monitor and a console on the desk, a bookshelf. On the shelf a plastic scale model of a 1960s American sedan: its body painted turquoise, but its hood still bare unpainted grey plastic. {PAPIK} stands at the shelf holding the model car in his hands, looking at it; {IRINA} in a cream blouse leans on the doorframe behind him, arms crossed, smiling softly. {HANDS} {NOTEXT}
- avoid: 0.55 0.15 0.20 0.45; 0.10 0.10 0.20 0.45
- time: evening

### model_close
- purpose: крупно модель в его руках: кузов покрашен, капот — голый серый пластик, «потом» с детства
- needs: old_room
- gen: ref, 1216x832
- world: house
- refs: old_room
- prompt: New panel for the same anime manga. {STYLE} Close-up in the same room and warm evening light: his two hands hold a small plastic scale model of a 1960s American sedan, the body painted turquoise with a little dust, the hood bare unpainted grey plastic, a tiny tube of model paint with a dried cap lying in his palm. The silver watch on his LEFT wrist. {HANDS} {NOTEXT}
- time: evening

### sink_dishes
- purpose: после ужина они моют посуду вдвоём: она моет, он вытирает — разговор сестры
- needs: table
- gen: ref, 1216x832
- world: house
- refs: table docs/characters/irina/irina-face.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same parents' kitchen in the same evening light, the camera by the window looking towards the sink on the left wall: {IRINA} in a cream blouse with the sleeves rolled up washes a plate at the sink, soap foam on her hands, talking without looking at him; beside her {PAPIK} dries a plate with a checkered towel, listening. Steam, a stack of washed plates, the gas stove beside them. {HANDS} {NOTEXT}
- avoid: 0.20 0.10 0.20 0.40; 0.50 0.10 0.20 0.40
- time: evening

### balcony_dad
- purpose: застеклённый балкон ночью: папа и он у перил, папа без лица (со спины/руки), стакан чая в подстаканнике
- needs: sink_dishes
- gen: ref, 1216x832
- world: house
- refs: docs/locations/parents/kitchen.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} A narrow old glazed balcony of the same panel-block flat at NIGHT: wooden-framed windows, jars and a folded drying rack, a dim warm light from the kitchen door behind, the lit windows of the panel block opposite and dark blue sky. Seen from behind at a slight angle: on the LEFT {PAPIK} leans his forearms on the rail, looking out; on the RIGHT an older heavy-set man in a worn checkered flannel shirt, seen strictly from BEHIND (only his back, grey short hair at the nape and shoulders, his face NOT visible), holds a glass of tea in an old metal glass holder on the rail with his big hand, an old steel wristwatch and a wedding ring. Quiet. {HANDS} {NOTEXT}
- avoid: 0.10 0.10 0.30 0.45
- shows: ночь на балконе (время суток); телефона мамы в кадре нет — папа рассказывает о нём
- time: night
- phone: none

### door_container
- purpose: у двери мамины руки суют ему контейнер с котлетами (лица нет): «звони. и фотку пришли!»
- needs: hall_slippers
- gen: edit hall_slippers
- world: house
- prompt: {EDIT_STYLE} Change only this: the older woman's hands at the right edge now hold out a plastic food container with cutlets inside instead of the slippers, and he has his shoes on, taking it with both hands, a small embarrassed smile; Irina behind him is putting her grey coat on. The mother's face stays out of the frame. Everything else stays the same. {HANDS} {NOTEXT}
- time: evening

### street_night
- purpose: у подъезда ночью: Ирина уходит к остановке, «в субботу в гараже. и не «потом»»
- needs: podezd
- gen: edit podezd
- world: house
- prompt: {EDIT_STYLE} Change only this: it is later, NIGHT, the sky black-blue, fewer lit windows, the porch lamp on. Irina, now without the cake box, a grey coat buttoned, walks away to the right looking back over her shoulder with a crooked smile and a two-finger salute; he (the only man in the picture, exactly ONE of him, standing where he stood before) holds a plastic food container with cutlets, watching her go; nobody at the door. {HANDS} {NOTEXT}
- time: night

### home_desk
- purpose: дома ночью: контейнер маминых котлет у монитора, он пишет маме сам
- gen: ref, 1216x832
- world: house
- refs: 05_beforeparty/01_invitation/phone_hand_home docs/locations/mansion/living.webp docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} The same close-up as the first image, but at NIGHT: his hand holds the smartphone in the living room of the mansion, the fireplace embers glowing low and warm behind, dark windows; on the small table beside him in the frame stands a plastic food container with cutlets. The screen faces the viewer, lit and blank, his thumb typing. Only his forearm with the rolled black sleeve and the silver watch on the LEFT wrist. {IPHONE} {BLANKSCREEN} {HANDS} {NOTEXT}
- screen: 0.40 0.30 0.20 0.55
- screen: 0.280 0.147 0.300 0.536
- time: night
