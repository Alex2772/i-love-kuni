# Арт: 03_memory/03_race

Картинки: `data/img/03_memory/03_race/`, сцены: `story/src/story/03_memory/03_race/`, список id: `story/src/story/03_memory/03_race/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch5.md`, `inv2.md`, `race.md`.

Из `ch5.md`:

Сон, особняк. Дни в доме: тёплый свет, дождь за окнами; ночи: лампы и свечи. Мастерская: холодные лампы. POV Папика,
фансервис — целомудренная камера (ванная: пар, он на коленях спиной к зрителю, она одетая). Формат — `docs/art/README.md`.
Картинки: `data/img/03_memory/03_race/`. Сцены — `story/src/story/03_memory/03_race/`, сюжет — `docs/chapters/05-locked-room.md`.
Все экраны и записки пустые, текст рисует движок. Веры в кадре нет, только предметы (`docs/characters/vera/README.md`).

Из `inv2.md`:

Ночь, зеркало, Ассистент. Холоднее и тише, но тёплый свет дома сохраняется. Канон — `docs/characters/`, `docs/locations/mansion/`. Формат — `docs/art/README.md`.

Из `race.md`:

Текстуры 3D-гонки, которую чел из чата написал сам (`story/src/story/03_memory/03_race/Race.cpp`): дорога, космос вокруг, раскраска
карта. Не панели: их рисует `kn::ui::RaceView` на геометрии, поэтому без персонажей, без текста и размером в степень
двойки (WebGL 1 повторяет и mip-мапит только такие). Стиль — простенькая инди-игра «в аниме-космосе», не стиль манги.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK: the slim young man from the reference (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, brown eyes, tired calm face; black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, a thin plain gold chain necklace with NO pendant, a silver steel wristwatch on his LEFT wrist, a very thin delicate gold chain bracelet on his RIGHT wrist, black trousers
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; sleeveless black maid dress (bare arms, no sleeves, no cuffs) with a black bow, white frilled apron, white frilled headband, black stockings
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define IPHONE: the phone is an iPhone 15 Pro: flat titanium frame, a small Dynamic Island pill at the top of the screen (not a notch), thin even bezels, no home button; back: a square camera bump with exactly three lenses in a triangle; no Apple logo visible
- define HANDS_INV2: anatomically correct hands, exactly five fingers on each hand, no visible veins
- define EDIT_STYLE_INV2: Keep the exact same anime art style, colours, lighting, camera angle and composition as the input image. Change only what is asked.
- define FLAT: Flat game texture for a simple indie 3D racing game, seen straight on, evenly lit, no perspective, no shadows of objects, no vignette. No text, no letters, no numbers, no logos, no watermark, no frame.

## 5.3 Вера

### two_cups_night
Те же две чашки глубокой ночью (02:14, его рассказ и Вера пишет): никакого дневного луча, только свеча.
- gen: edit 03_memory/02_locked/two_cups
- prompt: {EDIT_STYLE} The first image is the base: keep the nightstand, the two white cups on saucers, the lipstick mark, the bed behind and the framing exactly as they are. Change only the light: it is deep night. There is NO daylight and NO shaft of light from the window at all; the room is dark, lit only by the warm small glow of one candle standing off the left edge of the frame (warm orange light on the cups from the left), and a faint cold blue moonlight on the bedspread behind. Deep shadows, the dust still on the cups. {NOTEXT}
- time: night
- avoid: 0.25 0.25 0.50 0.50

### floor_talk_old
Прошлая версия `floor_talk` (в `art/base/03_memory/03_race/`), исходник для правки волос.
- gen: ref, 1216x832
- refs: docs/locations/mansion/guest_vera.webp docs/characters/owner/papik-dream-full.png docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} Night in the same guest room from the first image, lit by one candle and the light of a phone: {PAPIK} (the man from the second image) and {KUNI} (the girl from the third image, uniform, bell) sit on the dusty floor side by side with their backs against the carved bed frame, a short gap between them, both looking ahead rather than at each other, quiet. {HANDS} {NOTEXT} {IPHONE}
- frozen: the previous floor_talk kept as the base of its hair edit; do not regenerate

### floor_talk_oldphone
Прежняя `floor_talk` (файл в `art/base/03_memory/03_race/`): телефон не по канону (одна камера (XR/SE)); база правки телефона (автор, 2026-11-22).
- gen: edit floor_talk_old
- refs: docs/characters/owner/papik-dream-face.png docs/characters/owner/papik-dream-full.png
- prompt: {EDIT_STYLE} The first image is the base: keep the guest room at night, the candle, the bed, the catgirl, both poses, the phone light and the framing exactly as they are. Change only the young man: give him exactly the face and hair of the man in the second and third images — DARK CHESTNUT-BROWN hair (clearly brown, NOT black), the undercut with the shaved side on his left and the longer top swept into a fringe over the right side of his forehead, brown eyes, his tired calm face from the reference. Keep his black shirt with the rolled sleeves, the thin gold chain, the silver watch on his LEFT wrist and his pose. {NOTEXT} {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### floor_talk
Его волосы — тёмно-каштановые, как в `papik-dream` (волна 1 D: на старой версии он вышел черноволосым и с другим лицом).
- gen: edit floor_talk_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone in the man's hand: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: the man's face, brown eyes, dark chestnut-brown hair, clothes, watch, bracelet and pose stay the same; the catgirl's long dark navy-blue hair with lighter blue tips keeps exactly its colour and shape (not teal, not lighter), her face, blue eyes, ears, maid headband, choker with the bell, clothes and pose stay the same; the room, the candle, the bed, the glow of the screen, the light and the framing. Exactly one such phone. No text, no letters.
- time: night
- avoid: 0.30 0.10 0.45 0.85; 0.28 0.12 0.14 0.30; 0.59 0.18 0.15 0.27; 0.32 0.15 0.09 0.18; 0.69 0.26 0.08 0.13
- papik: 0.36 0.24
- kuni: 0.72 0.33

### floor_talk_sweat_oldphone
Прежняя `floor_talk_sweat` (файл в `art/base/03_memory/03_race/`): телефон не по канону (одна камера (XR/SE), как floor_talk); база правки телефона (автор, 2026-11-22).
- gen: edit floor_talk_oldphone
- prompt: {EDIT_STYLE} The first image is the base: keep the guest room at night, the candle, the bed, the catgirl, both poses and the framing exactly as they are. Change only the young man's face: he stares straight ahead in shock, eyes wide with small pupils, a big manga sweat drop running down his temple and two smaller drops on his cheek, a few thin shock lines radiating beside his head. His hair stays dark chestnut-brown with the same undercut. {NOTEXT}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### floor_talk_sweat
Манпу к «…ну охуеть теперь.» (5.3, сообщение Веры): у него пот и шок (волна 7 D: лицо каменное). Вариант `floor_talk`.
- gen: edit floor_talk_sweat_oldphone
- refs: docs/props/iphone/iphone-back.webp
- prompt: {EDIT_STYLE} Change ONLY the smartphone in the man's hand: redraw it as a modern iPhone 15 Pro ({IPHONE}). Its back faces us: a flat titanium back with a square camera bump in its upper corner holding exactly THREE round lenses in a triangle and a small flash, no logo, like the phone in the second image. The same size, the same place, the same angle and the same colour as the old phone. Keep EVERYTHING else exactly as it is: his shocked face with the sweat drops and the shock lines, the man's face, brown eyes, dark chestnut-brown hair, clothes, watch, bracelet and pose stay the same; the catgirl's long dark navy-blue hair with lighter blue tips keeps exactly its colour and shape (not teal, not lighter), her face, blue eyes, ears, maid headband, choker with the bell, clothes and pose stay the same; the room, the candle, the bed, the glow of the screen, the light and the framing. Exactly one such phone. No text, no letters.
- time: night
- avoid: 0.30 0.10 0.45 0.85
- papik: 0.36 0.20
- kuni: 0.63 0.28

### floor_talk_down
«…ну, я так решил / Она нормальная…» на своей странице (w24 d): `floor_talk` стоял бы третью страницу подряд
(story/tests/layout/RepeatedFrameTest.cpp) — другой ракурс: ближе, он смотрит в пол.
- gen: edit floor_talk
- time: night
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} A new closer shot of the same man in the same candlelit room at night: only his head and shoulders now, seen from a little lower and from his left, his face in three-quarter view turned to the left of the picture, his eyes cast down at the floor, a tired crooked half-smile, the same dark brown hair and the same face as the second image, the same black shirt. He is in the right half of the picture; the left half is the dim warm blurred room with the candle glow, empty, room for words. {HANDS} {NOTEXT}
- avoid: 0.55 0.10 0.40 0.80
- papik: 0.70 0.40

### floor_talk_ask
«Показать Куне», «Чё отвечать?» (5.3): он поворачивается к ней и протягивает ей телефон. `floor_talk` с тем же кадром на
его лице стоял тут третью страницу подряд (story/tests/layout/RepeatedFrameTest.cpp).
- gen: edit floor_talk
- refs: docs/characters/owner/papik-dream-face.png
- prompt: {EDIT_STYLE} The first image is the base: keep the room, the candle, the bed, the girl on the right (her face, hair, ears, maid dress, choker with the bell, pose) and the framing exactly as they are. Change only the man on the left: he has turned his head and shoulders towards the girl, looking at her with a lost, helpless, asking face, eyebrows raised, his brown eyes on her; his right hand holds the glowing phone out towards her, screen turned to her, at the height of his chest. Same face, same dark chestnut-brown hair with the undercut, same black shirt, watch and bracelet. {NOTEXT} {IPHONE}
- time: night
- has: bell
- avoid: 0.30 0.10 0.45 0.85; 0.32 0.07 0.10 0.18; 0.66 0.17 0.08 0.15
- papik: 0.37 0.16
- kuni: 0.69 0.25

### floor_kuni_check
«а ты проверь» (волна 3 D #6: четыре реплики над телефоном без лиц): её лицо, близко, в той же комнате.
- gen: edit floor_talk
- refs: docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: the same guest room at night, the same candlelight and the same catgirl from it. Change the shot into a close-up of only the catgirl: her head and shoulders fill the frame, she sits on the floor by the bed and has turned her face to the viewer (to him, off frame on the left), looking him straight in the eye, chin slightly up, a small fang showing in a barely-there challenging half-smile, ears up, a faint blush; candlelight on one side of her face. Her face exactly as in the second image, dark navy-blue hair with sky-blue ends, blue eyes, black choker with the small golden bell. Her uniform exactly as in the reference: short puffed black sleeves ending at the upper arm with a small white frill, bare forearms, no cuffs. {NOTEXT}
- shows: её лицо, взгляд на него
- time: night
- avoid: 0.25 0.10 0.50 0.70; 0.40 0.28 0.20 0.25
- kuni: 0.50 0.42

### hand_on_phone
- gen: edit 02_world/05_second_week/phone
- time: none
- refs: docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The first image is the base: keep his LEFT hand with the silver steel wristwatch and his black sleeve, the phone, the room and the framing exactly as they are. Change only this: the smartphone is now lying screen down on his open palm, and the small right hand of the catgirl from the second image lies gently over his hand and the phone, covering it. Her hand and her whole arm coming in from the lower right edge are completely bare skin from the fingertips through the wrist and forearm up to the shoulder: no sleeve, no cuff, no frill, no fabric of any kind on her arm. {HANDS} {NOTEXT} {IPHONE}
- avoid: 0.25 0.25 0.50 0.50

## Крупные планы (story/tests/art/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### floor_talk_close
Крупный план `floor_talk` для 03_memory/02_locked/Vera.cpp:169: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup floor_talk 0.2702 0.0649 0.1796 0.3500
- time: night
- avoid: 0.166 0.100 0.834 0.900
- papik: 0.500 0.386
- prompt: the same as the first image.

## Дозаказ после читательского прогона c4a (стр. 104–105: арт не совпадал с текстом)

### phone_bed_top_oldphone
Прежняя `phone_bed_top` (файл в `art/base/03_memory/03_race/`): телефон не по канону (квадратный блок с двумя камерами + вспышка (11/12)); база правки телефона (автор, 2026-11-22).
- gen: edit 01_meeting/03_list/phone_bed
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE_INV2} New camera: straight from above. The same girl lies on her back in the bed in the dark, her long navy-blue hair with sky-blue ends spread over the pillow, ears flat on the pillow, his oversized black shirt, the blanket up to her chest. She holds the smartphone up above her face with both hands, its back toward the camera, its glow on her face; she does not look at it, her eyes have drifted off it to the ceiling, thoughtful, a little sad. The phone is at the lower left, her face in the middle right. {HANDS_INV2} No text, no letters. {IPHONE}
- frozen: the old picture with the wrong phone body, kept as the base of the phone edit (author 2026-11-22)

### phone_bed_top
She lies on her back holding the phone above her face, seen from above (repeated_frame_debt: 01_meeting/03_list/phone_bed, 2026-11-14). Redrawn whole (author 2026-11-23: the old iPhone looked pasted on at the last moment): an edit of phone_bed_ceiling, her eyes on the screen instead of the ceiling.
- gen: edit 01_meeting/06_interlude2/phone_bed_ceiling
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE_INV2} Change ONLY her eyes: she now looks up at the phone screen she holds above her (her eyes turned up toward the phone, its glow in her eyes), calm, a little sleepy. Keep the phone, her hands, her hair colour (dark navy-blue with lighter sky-blue tips, exactly as in the input, not teal), the face, the bed and the light exactly as they are. {HANDS_INV2}
- time: night
- kuni: 0.72 0.5
## Из `race.md`

### road
Полотно трассы, тайлится по длине (низ стыкуется с верхом): космический трамплин.
- gen: text, 1024x1024
- time: none
- prompt: {FLAT} A seamlessly tiling square texture of a futuristic space race track road surface seen from directly above, the track running from the bottom to the top of the image: smooth dark violet-navy metal panels with a fine hexagon pattern, glowing cyan neon lane edge stripes running straight up along both the left and the right border, a row of glowing magenta chevron arrows pointing up in the middle like a booster ramp, thin panel seams across. The top edge continues seamlessly into the bottom edge. Anime sci-fi style, clean cel-shaded look.
- shows: полотно дороги, неоновые края, стрелки вперёд

### sky
Космос вокруг трассы: эквиректангулярная панорама 2:1 (горизонт посередине).
- gen: text, 2048x1024
- time: none
- prompt: {FLAT} An equirectangular 360 degree panorama environment map of outer space in a simple anime style, 2:1, horizon exactly in the middle: deep indigo and violet starry space, a big soft pink-and-cyan nebula across the middle band, a large ringed planet with pastel stripes on the left half, a small crescent moon and scattered big four-pointed sparkle stars, many tiny stars. The left edge continues seamlessly into the right edge. Simplified flat cel-shaded colours, smooth gradients, cute and dreamy.
- shows: звёзды, туманность, планета с кольцами

### kart
Раскраска карта, вид строго сверху, нос — вверху (боты тонируют её своим цветом).
- gen: text, 1024x1024
- time: none
- prompt: {FLAT} A top-down paint livery texture for a small racing go-kart body, the nose pointing to the top of the image, filling the whole square: glossy white base paint with bold racing stripes in cyan and hot pink running from the top to the bottom, a big star decal in the centre, sharp angular sponsor-free shapes along the left and right edges, small cat paw print decals. Clean anime cel-shaded game art, high contrast.
- shows: белая раскраска с полосами, звезда

### air
Маска непрозрачности колец воздушного кармана (`RaceView`, кольца за соперником): чёрно-белая, белое = видно. Полоса
тайлится по горизонтали (по кругу кольца), поперёк — толщина кольца. Сгенерена openrouter'ом как 21:9, потом обрезана по
полосе, сшита в бесшовную (последняя четверть растворена в первую) и сжата в 1024x256.
- gen: text, 1024x256
- time: none
- prompt: A black and white alpha map texture for a video game: a horizontal band of swirling wind / air turbulence, wispy streaks of white smoke flowing left to right on a pure black background. The band fills the middle of the image vertically and fades softly to pure black at the top and bottom edges. Seamlessly tileable horizontally (left edge continues into the right edge). Grayscale only, no color, no text, no objects, flat, high contrast soft wisps.
- shows: вихри воздуха
