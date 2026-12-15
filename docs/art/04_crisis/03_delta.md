# Арт: 04_crisis/03_delta

Картинки: `data/img/04_crisis/03_delta/`, сцены: `story/src/story/04_crisis/03_delta/`, список id: `story/src/story/04_crisis/03_delta/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `ch6.md`, `ch7.md`.

Из `ch6.md`:

Особняк (её восприятие). День — тёплый, ровный, слишком чистый (идеально; ничто не подсвечивается). Вечер — камин. Ночь —
холодный кабинет и коридор, белая дверь. **v4: Второй нет.** «Удобная Куня» — это сама Куня после перезапуска
(`05n-edge.md`): те же лицо, клык, уши, волосы, но без колокольчика (он лежит на кухонном столе у чайника), глаза пустые,
всё слишком ровно. Ниже `{SECOND}` и `docs/characters/second/` остаются как *дизайн этого вида Куни* (имена
картинок `second_study`, `fireplace_second` тоже старые, файлы не переименовывали). Ассистент — `docs/characters/assistant/`.
Формат — `docs/art/README.md`.
Картинки: `data/img/04_crisis/03_delta/`. Сцены — `story/src/story/04_crisis/03_delta/`, сюжет — `docs/chapters/06-assistant.md`.
Фансервис не нужен. Текста на картинках нет.

Из `ch7.md`:

Глава 7: **7.1 — особняк (её мир), со 7.2 — IRL** (квартира Барсука, квартира папика, Москва; зонта нет: Куню в IRL видит только он,
через телефон). Глава 8: **тихо, дождя нет**, дом выцветает; кадры уйдут в белый шум движком
(`ch8_white_edges` — оверлей, не картинка). Эпилоги (`e_*`, `wb_*`): IRL, квартира пролога
(`docs/locations/apartment/`), впервые утро с окном; 💀 — холод пролога. Формат — `docs/art/README.md`.
Картинки: `data/img/04_crisis/03_delta/`. Сцены — `story/src/story/04_crisis/03_delta/`, сюжет — `docs/chapters/07-jump.md`, `08-morning.md`,
`09-epilogues.md`. Фансервис — целомудренная камера (руки, пальцы, волосы). Текста на картинках нет: экраны, записки
и телефоны рисует движок (`screen()`), поэтому у них пустой экран и разметка `- screen:`.
Флешбэки главы 8 — выцветшие (`Tone::MONO`) версии кадров прошлых глав, новых картинок не требуют.

## Общее

- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define KUNI: a petite anime catgirl, long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin cat whiskers on her cheeks, a small fang, bright blue eyes, black choker with a small golden bell, long blue cat tail
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define PAPIK_IRL: the young man from the reference (real-life version): slim, dark chestnut-brown hair with an undercut (shaved left side) and a fringe swept to the right, brown eyes, dark circles under the eyes, white tank top, a thin gold chain necklace without pendant, a silver wristwatch on his LEFT wrist, a thin gold bracelet on his RIGHT wrist

## DELta (v5)

### delta_window
- gen: ref, 1216x832
- refs: docs/locations/mansion/hall.webp docs/characters/kuni/kuni-maid.png
- prompt: New panel for the same anime manga. {STYLE} A tall window of the mansion hall seen from inside, in cold pale daylight. Outside, instead of the garden, the ground is breaking: huge chunks of earth, grass and fence rise slowly into a plain white sky and dissolve into white dust, a white void showing where they were. In the foreground the small catgirl maid {KUNI} (second image), seen from behind, stands at the window with her hand on the glass, her tail low. {HANDS} {NOTEXT}
- avoid: 0.30 0.10 0.40 0.50
- kuni: 0.30 0.55
- purpose: the world being deleted, seen through her window; no explosion, no fire: the ground simply lifts and dissolves
- time: day

### delta_void
- gen: ref, 1216x832
- refs: docs/locations/mansion/facade.webp
- prompt: New panel for the same anime manga. {STYLE} The 18th-century mansion of the first image, shown from the garden side, standing alone at the edge of a plain pure white void: the garden, the fence and the trees are already gone, the white stops a few metres from the house wall, and the ground edge is dissolving into white dust. No sky, no horizon, only white. {NOTEXT}
- avoid: 0.30 0.10 0.40 0.40
- purpose: the last frame before the white page
- time: day

### delta_study
💀 DELta: the study after «он выходит»: he is gone, she is at his laptop. On study_macbook_code he stood beside it smiling while she typed rm -rf (l3, both readers).
- gen: edit 03_memory/05_cabinet/study_macbook_code
- time: day
- prompt: {EDIT_STYLE} The same study, the same table, the same open laptop with the same dark empty screen, from the same camera. Remove the man in the black shirt completely: nobody stands in the middle any more, only the room behind him (bookshelves, window, the desk). Move the maid girl from the left to the laptop table: she stands at it, bent slightly over the laptop, seen from the side, one finger of her right hand just above the keyboard, her face calm and serious, ears flat. The left side of the room is empty now. The laptop screen stays exactly as it is, dark and empty, NO text on it. {NOTEXT}
- avoid: 0.10 0.10 0.40 0.30; 0.70 0.33 0.05 0.10
- kuni: 0.72 0.38
- screen: 0.82 0.55 0.16 0.22

### delta_room
💀 DELta «я иду к себе. по пути забываю, зачем. останавливаюсь прямо перед зеркалом.» (author 2026-11-14): in HER OWN room
and in his shirt, «рубашка = она для себя» (docs/characters/kuni/README.md «Концовка: Дельта», «Одежда по сценам»); the old
frames were the bathroom mirror (03_memory/05_cabinet/mirror_self) in the maid dress. The mirror is the long one on the inside of her
wardrobe door (docs/locations/mansion/README.md, «Комната Куни»). The thought manpu is drawn, not an Fx.
**The canon of Kuni's room** (author 2026-12-14): a copy lies in `docs/locations/mansion/kuni_room_night.webp`; every new
picture of her room is an `edit` of it with the same camera (the wide shots) or has it first in `refs` (the close shots).
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/kuni_room.webp docs/characters/kuni/kuni-shirt.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} Kuni's own small bedroom exactly as in the first image, from the same camera by the door, but at NIGHT: dark blue night in the windows, no rain, the room lit only by the small candle on the bedside table, warm dim light and soft shadows. The tall wardrobe on the right stands open, and on the inside of its open door hangs a long full-length mirror. The girl ({KUNI}, the same face and hair as in the third image) wears his oversized black men's button-up shirt exactly as in the second image, far too big, sleeves hanging past her hands, hem at mid-thigh, bare legs, barefoot, dry hair. She has just wandered in absent-mindedly and stopped right in front of the mirror on the wardrobe door, seen from the side in three-quarter view, her face towards the camera; her eyes unfocused, lost in thought, one sleeve-covered hand raised to her chin. Above her head floats a small manga "thinking" manpu: a little scribbled swirl cloud with three tiny bubbles leading up to it, in the same line art, empty, no letters. {HANDS} {NOTEXT}
- avoid: 0.63 0.13 0.16 0.80
- kuni: 0.71 0.37

### delta_room_pink
- gen: edit delta_room
- time: night
- avoid: 0.63 0.13 0.16 0.80
- kuni: 0.71 0.37
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair (also in the mirror): the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### delta_unbutton
- frozen: доработано автором вручную (бикини)
💀 DELta, the slow page (author 2026-11-14: «расстёгиваю рубашку» was too fast): first the mundane, she gets ready for bed
and does not look at herself yet. Under the shirt: a black sports top and sleep shorts (gemini refuses «underwear/bikini» as IMAGE_SAFETY; the author retouches to a bikini himself).
- gen: ref, 1216x832
- time: night
- refs: delta_room docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-shirt.png
- prompt: New panel for the same anime manga. {STYLE} A closer medium shot in the same night bedroom of the first image, lit by the same small candle, the open wardrobe with its door mirror at the right edge: the girl ({KUNI}, the same face as in the second image) in his oversized black men's button-up shirt as in the third image, getting ready for bed, an ordinary everyday moment. She looks down at her own fingers undoing the buttons, calm and absent, the shirt open down to the middle, under the open shirt she wears a plain black sports top and black sleep shorts, modest gym-like sleepwear showing in the opening. She does not look at the mirror. {HANDS} {NOTEXT}
- kuni: 0.52 0.27

### delta_unbutton_pink
- frozen: доработано автором вручную (бикини)
- gen: edit delta_unbutton
- time: night
- kuni: 0.52 0.27
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair (also in the mirror): the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### delta_shirt_off
- frozen: доработано автором вручную (бикини)
💀 DELta: she takes the shirt off, still mundane.
- gen: edit delta_unbutton
- time: night
- prompt: {EDIT_STYLE} The same girl, the same room, the same camera and candle light. Change only her pose: she is slipping the open shirt off her shoulders, it slides down her arms to the elbows, she wears a plain black sports top and black sleep shorts, modest gym-like sleepwear, her eyes still down at the sleeves, calm everyday face, ears relaxed. She still does not look at the mirror. {HANDS} {NOTEXT}
- kuni: 0.52 0.27

### delta_shirt_off_pink
- frozen: доработано автором вручную (бикини)
- gen: edit delta_shirt_off
- time: night
- kuni: 0.52 0.27
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair (also in the mirror): the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### delta_glance
- frozen: доработано автором вручную (бикини)
💀 DELta: her eyes move to the mirror; the «?» is a manpu of the art.
- gen: edit delta_shirt_off
- time: night
- prompt: {EDIT_STYLE} The same girl, the same pose, the same room, camera and light. Change only her eyes and ears: her eyes turn sideways to the mirror on the wardrobe door at the right, a little puzzled, one ear turned towards it, and a small manga question-mark manpu "?" floats beside her head, drawn in the same line art. {HANDS}
- kuni: 0.52 0.27

### delta_glance_pink
- frozen: доработано автором вручную (бикини)
- gen: edit delta_glance
- time: night
- kuni: 0.52 0.27
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair (also in the mirror): the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### delta_reflection
- frozen: доработано автором вручную (бикини)
💀 DELta: Kuni in the mirror, full height, no text on this panel: the art speaks.
- gen: ref, 832x1216
- time: night
- censor: 0.43 0.39 0.15 0.05; 0.465 0.575 0.065 0.06
- refs: delta_shirt_off delta_room docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} Vertical frame: the long full-length mirror on the inside of the wardrobe door of the second image, filling the picture, with its light wooden frame; in it the full-height reflection of the girl of the first image, from head to bare feet, standing in the dim candle-lit night bedroom: his oversized black shirt open and slipping off her shoulders, hanging from her elbows, under it the same plain black sports top and black sleep shorts; the choker with the golden bell, her long hair with sky-blue ends, her blue tail. She looks at herself in the mirror, surprised and quiet, a faint blush. Only the mirror and a strip of the striped wall around it. {HANDS} {NOTEXT}
- kuni: 0.50 0.29

### delta_reflection_pink
- frozen: доработано автором вручную (бикини)
- gen: edit delta_reflection
- time: night
- censor: 0.43 0.39 0.15 0.05; 0.465 0.575 0.065 0.06
- kuni: 0.50 0.29
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair (also in the mirror): the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### delta_reflection_languid
- frozen: доработано автором вручную (бикини)
💀 DELta: the same frame, her gaze more languid.
- gen: edit delta_reflection
- time: night
- censor: 0.43 0.39 0.15 0.05; 0.465 0.575 0.065 0.06
- prompt: {EDIT_STYLE} The same mirror, the same reflection, the same pose, camera and light. Change only her face: her gaze is slower and more languid, eyelids half lowered, her head tilted a little, a soft pleased small smile and a deeper blush; the tail tip curls. {NOTEXT}
- kuni: 0.50 0.29

### delta_reflection_languid_pink
- frozen: доработано автором вручную (бикини)
- gen: edit delta_reflection_languid
- time: night
- censor: 0.43 0.39 0.15 0.05; 0.465 0.575 0.065 0.06
- kuni: 0.50 0.29
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair (also in the mirror): the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### delta_euphoria
💀 DELta «Хочу попробовать себя...»: the night of the mirror, her euphoria (drawn by the author).
- frozen: нарисовано автором вручную
- gen: edit delta_reflection_languid
- time: night
- censor: 0.42 0.58 0.17 0.15
- prompt: {EDIT_STYLE} The author's own panel of the same night: Kuni alone in her room after the mirror.

### delta_euphoria_pink
- frozen: нарисовано автором вручную
- gen: edit delta_euphoria
- time: night
- censor: 0.42 0.58 0.17 0.15
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same.

### delta_look
- frozen: доработано автором вручную (бикини)
💀 DELta «и тут замечаю себя. смотрю долго. пристально.» — «…а мне нравится.»: a close-up of her face in the mirror, the
hearts are a manpu of the art (not Fx::HEARTS).
- gen: edit delta_reflection_languid
- time: night
- prompt: {EDIT_STYLE} The same mirror reflection, the same girl and light, but a CLOSE-UP of her reflection from the chest up: her face, the choker with the golden bell, her bare shoulders and collarbones, the black shirt slipping off them, the strap of the black sports top. Half-lidded intent gaze at herself, a slow pleased smile, a deep blush, a few small pink manga hearts floating beside her head. {NOTEXT}
- avoid: 0.30 0.08 0.40 0.30
- kuni: 0.50 0.25

### delta_look_pink
- frozen: доработано автором вручную (бикини)
- gen: edit delta_look
- time: night
- kuni: 0.50 0.25
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair (also in the mirror): the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same. Keep exactly the same camera, framing, crop, pose and expression as the input image, pixel for pixel outside the hair; do not add any other hair, ears, person or object.

### delta_hide
- frozen: доработано автором вручную (бикини)
💀 DELta «можно так. но ему я не покажу.»: the secret kept, the shirt pulled closed.
- gen: edit delta_look
- time: night
- prompt: {EDIT_STYLE} The same close-up of her reflection, the same light. Change only her pose and mood: the hearts are gone; with both hands she pulls the black shirt back up onto her shoulders and holds it closed at her chest, and she glances sideways towards the closed bedroom door with a small secretive smile, her ears flicked back. {HANDS} {NOTEXT}
- avoid: 0.30 0.08 0.40 0.30
- kuni: 0.50 0.25

### delta_hide_pink
- frozen: доработано автором вручную (бикини)
- gen: edit delta_hide
- time: night
- kuni: 0.50 0.25
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair (also in the mirror): the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same. Keep exactly the same camera, framing, crop, pose and expression as the input image, pixel for pixel outside the hair; do not add any other hair, ears, person or object.

### delta_mirror
💀 DELta «🌙 зеркало»: her, in his shirt, at her own mirror (docs: «фансервис целомудренный: одетая, камера у лица»). The scene used 03_memory/05_cabinet/mirror_face, where HE stands at the mirror: «я расстёгиваю пуговицу его рубашки» read as his narcissism (l3, both readers).
- gen: edit 03_memory/05_cabinet/mirror_self
- time: night
- prompt: {EDIT_STYLE} The same mirror, the same girl in it, the same camera and the same light. Change ONLY her clothes in the reflection: instead of the maid dress and apron she now wears his oversized black men's shirt (the same black shirt the man of this manga wears), too big for her, the collar open; the choker with the small bell stays on her neck. One hand of her reflection is at the top button of the shirt, just undoing it; she looks at herself, a small shy pleased smile, a light blush. Chaste: only the collar and the neck are open, nothing else shows. The hands on the frame in the foreground stay. {NOTEXT}
- kuni: 0.50 0.40

### delta_study_pink
- gen: edit delta_study
- time: day
- avoid: 0.10 0.10 0.40 0.30; 0.70 0.33 0.05 0.10
- kuni: 0.72 0.38
- screen: 0.82 0.55 0.16 0.22
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail and ears stay blue. The laptop screen stays exactly as it is, dark and empty, NO text on it. Everything else stays exactly the same.

### delta_window_pink
- gen: edit delta_window
- time: day
- avoid: 0.30 0.10 0.40 0.50
- kuni: 0.30 0.55
- purpose: the world being deleted, seen through her window; no explosion, no fire: the ground simply lifts and dissolves
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips (also in her faint reflection in the glass). Her cat tail and ears stay blue. Everything else stays exactly the same.

### delta_day
💀 DELta «я знаю, как сделать так, чтобы меня не меняли.»: her thought sat on second_study_day, which is the Second (no
bell, the doll's dead eyes); here it is Kuni herself, by day, in the uniform (she is on her shift), looking at him.
- gen: edit 04_crisis/02_assistant/second_study_day
- time: day
- refs: docs/characters/kuni/kuni-face.png docs/characters/kuni/kuni-maid.png
- prompt: {EDIT_STYLE} The same sunny study, the same camera, the same girl in the same place. Make her exactly Kuni of the second and third images: the choker now carries the small golden bell, her eyes are bright blue with highlights, alive, not dull; the short puffed black sleeves end at the upper arm with a small white frill, bare forearms, no cuffs. Her pose and mood change: she is not a doll any more, her hands hang at her sides clenched into fists, her ears drawn back, her tail low, and she looks sideways to the right with a quiet, dark, decided look, her lips pressed together. Everything else stays the same; the laptop screen stays blank. {HANDS} {NOTEXT}
- avoid: 0.38 0.15 0.24 0.80
- kuni: 0.49 0.27

### delta_day_pink
- gen: edit delta_day
- time: day
- avoid: 0.38 0.15 0.24 0.80
- kuni: 0.49 0.27
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail and ears stay blue. Everything else stays exactly the same. Keep exactly the same camera, framing, crop, pose and expression as the input image, pixel for pixel outside the hair; do not add any other hair, ears, person or object.

### delta_diary
💀 «Бунраку» (author 2026-11-15): her diary, every day of the game an entry, and the one blank day before «На краю контекста». The pages are drawn blank: the entries are a NOTEBOOK screen over each page (`screenArea` in 04_crisis/03_delta/Delta.cpp).
- gen: edit delta_day
- refs: 04_crisis/01_crisis/stairs_blank
- time: day
- screen: 0.414 0.238 0.18 0.40 14
- prompt: {EDIT_STYLE} The same sunny study and the same girl, but a new camera: a close shot from just behind her right shoulder, looking down at the small open diary (the worn brown leather notebook of the second image) that she holds open with both hands in front of her white apron. The open diary fills most of the picture: both pages are plain blank cream paper, with no writing, no lines and no marks at all; the left page fills the left half of the picture, the right page the right half, both seen almost flat. Her right index fingertip rests at the lower part of the right page. A strand of her long dark navy-blue hair with lighter sky-blue ends falls into the frame at the left edge, and the short puffed black sleeve with the white frill shows at the edge. Warm daylight from the window. {HANDS} {NOTEXT}

### delta_diary_pink
- gen: edit delta_diary
- time: day
- screen: 0.414 0.238 0.18 0.40 14
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail and ears stay blue. Everything else stays exactly the same. Keep exactly the same camera, framing, crop, pose and expression as the input image, pixel for pixel outside the hair; do not add any other hair, ears, person or object.

### delta_hair
💀 «Бунраку»: «он меня может поменять в любой момент.» Just her hair from behind: the ends he recoloured in the cabinet to prove he can change her (on the black twin: changed and put back).
- gen: edit delta_day
- refs: docs/characters/kuni/kuni-face.png
- time: day
- prompt: {EDIT_STYLE} The same sunny study and the same girl, but seen from directly behind her, a close-up of her back: only her long straight hair falling down her back fills the frame, the top of her head and her black cat ears at the top edge, the white maid headband, the white frilled collar of her black maid dress at her shoulders. The hair is dark navy-blue with lighter sky-blue ends at the bottom. Her face is not visible. Soft window light. No hands. {NOTEXT}
- kuni: 0.5 0.08

### delta_hair_pink
- gen: edit delta_hair
- time: day
- kuni: 0.5 0.08
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail and ears stay blue. Everything else stays exactly the same. Keep exactly the same camera, framing, crop, pose and expression as the input image, pixel for pixel outside the hair; do not add any other hair, ears, person or object.

### delta_dread
💀 «Бунраку»: «как мне теперь жить с осознанием, что меня могут переделать в любой момент?» Her face close, the dread manpu drawn into the art (memory: manpu are edit variants, not Fx).
- gen: edit delta_day
- refs: docs/characters/kuni/kuni-face.png
- time: day
- prompt: {EDIT_STYLE} The same sunny study and the same girl, but a close-up of her face and shoulders (the face of the second image), turned three-quarters to the right: her bright blue eyes are wide open with the pupils shrunk to tiny points, a small drop of cold sweat on her temple, her cat ears flattened back, her lips slightly parted; manga dread shading: dark vertical lines (tatesen) fall over the upper half of her face and the window light behind her goes grey. The choker with the small golden bell at the bottom edge. {NOTEXT}
- kuni: 0.5 0.4

### delta_dread_pink
- gen: edit delta_dread
- time: day
- kuni: 0.5 0.4
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail and ears stay blue. Everything else stays exactly the same. Keep exactly the same camera, framing, crop, pose and expression as the input image, pixel for pixel outside the hair; do not add any other hair, ears, person or object.

### delta_strings
💀 «Бунраку» (the puppet theatre of Cyberpunk's Peralez quest): «нужно дёрнуть нитки так, чтобы их больше никто не взял.» Her own figure as a marionette, the strings going up out of the frame to a hand we don't see.
- gen: edit delta_day
- time: day
- prompt: {EDIT_STYLE} The same study, the same camera, the same girl in the same place, but the scene turns into a dark metaphor: the room is dim and cold, the sunlight drained to grey-blue, deep shadows. Thin taut black strings, like on a marionette puppet, are tied to her wrists, her elbows, her head between the ears and the bell of her choker, and run straight up and out of the top edge of the picture. Her pose is stiff like a puppet's: her arms are lifted a little by the strings, her head hangs slightly, her face is blank. Everything else stays the same. {HANDS} {NOTEXT}
- avoid: 0.38 0.15 0.24 0.80
- kuni: 0.49 0.27

### delta_strings_pink
- gen: edit delta_strings
- time: day
- avoid: 0.38 0.15 0.24 0.80
- kuni: 0.49 0.27
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail and ears stay blue. Everything else stays exactly the same. Keep exactly the same camera, framing, crop, pose and expression as the input image, pixel for pixel outside the hair; do not add any other hair, ears, person or object.

### delta_look_laptop
💀 «Бунраку»: after the silent beat «...я знаю, как решить эту задачу.» He is out; she looks at his laptop.
- gen: edit delta_day
- time: day
- prompt: {EDIT_STYLE} The same sunny study, but a new camera from behind the girl: her head and shoulders seen from behind fill the left third of the picture in the foreground (her long dark navy-blue hair with lighter sky-blue ends, her blue cat ears, the white maid headband, the black puffed sleeve), and she looks at the open laptop on the desk by the tall arched window in the right two thirds of the picture, sharp and in focus. The laptop screen is blank, plain flat grey. Nobody else in the room, the chair at the desk is empty. {NOTEXT}
- avoid: 0 0 0.36 1

### delta_look_laptop_pink
- gen: edit delta_look_laptop
- time: day
- avoid: 0 0 0.36 1
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail and ears stay blue. Everything else stays exactly the same. Keep exactly the same camera, framing, crop, pose and expression as the input image, pixel for pixel outside the hair; do not add any other hair, ears, person or object.

## Волна w2 E/F (reader review 2026-11-13)

### delta_tears
💀 DELta, IRL: «Он закрывает лицо руками.» (reader review w2 F #16: был тот же кадр `04_crisis/03_delta/e_tears_morning`, что в «rm -rf kuni»). Монитор чёрный, с терминалом photorec, как кадр над ним (w3 F #14: был синий BSOD).
- gen: edit e_tears_morning
- prompt: {EDIT_STYLE} The same young man in the white tank top, the same chain, the same room and morning light. Change only this: he is bent forward in his chair, elbows on his knees, his whole face hidden in BOTH hands, shoulders shaking; the camera is a little further back and lower, so the monitor on the left is visible: its screen is BLACK with a few short lines of small white terminal text (a recovery program report), NOT blue, no blue screen. No glasses. {HANDS} {NOTEXT}
- world: irl
- time: morning
- avoid: 0.02 0.02 0.30 0.25
- he: 0.60 0.35

## Wave 7 E2 (full-w7-E2): the empty page drawn empty, one diary, his face IRL

Both readers of w7 E2: «вчерашняя страница пустая» over two written pages (p23, p29), the diary a small brown book on the
frown frame and a big one everywhere else, «Уши опускаются» without gloom, «почему так паршиво» without it, «твою мать,
Куня!» and «опять линукс переустанавливать» without his face (p61–62, the second was a blank monitor), the fans blue on the
last page and warm on the two before it.

### delta_shout_irl
💀 DELta IRL: «Твою мать, Куня!» on his face, the shock (the line came from off the frame).
- gen: edit e_tears_morning
- world: irl
- time: morning
- shows: шок; кричит; руки в волосах
- prompt: {EDIT_STYLE} The same young man in the white tank top with the same gold chain, the same room and the same warm golden morning light, the same camera. Change only his expression and pose: no tears; he grabs his hair with both hands, his eyes wide open in shock with tiny pupils, his mouth wide open shouting; short sharp black manga shock lines burst around his head. No glasses. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.30 0.25
- he: 0.62 0.3

### delta_sigh_irl
💀 DELta IRL, «бля, опять линукс переустанавливать.»: his tired annoyed face (the frame was a blank monitor).
- gen: edit e_tears_morning
- world: irl
- time: morning
- shows: усталое раздражение; рука на затылке
- prompt: {EDIT_STYLE} The same young man in the white tank top with the same gold chain, the same room and the same warm golden morning light, the same camera. Change only his expression and pose: no tears; he leans back in his chair rubbing the back of his neck with one hand, his eyes half-closed, a tired annoyed grimace, the corner of his mouth pulled down, a small white manga sigh puff drifting from his lips. No glasses. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.30 0.25; 0.62 0.17 0.15 0.25
- he: 0.69 0.30

### delta_cat_leaves
The last frame of DELta: the fans glow warm like on the two frames before it (e_cat_leaves_irl_morning had blue fans).
- gen: edit e_cat_leaves_irl_morning
- refs: e_monitor_morning
- world: irl
- time: morning
- has: cat
- prompt: {EDIT_STYLE} The same room, the same cat walking out, the same chair, the same camera and light. Change ONLY the fans of the computer tower: they now glow the same soft warm white-orange as the fans of the tower in the second image, no blue light anywhere. Nothing else changes. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.40

## Wave 7 F (full-w7-F): the command in the dining room, her «я тебя люблю» big, his gloom IRL

Both readers of w7 F: «Он морщится» with no face of his and nothing drawn (p27), the command and «Я тебя люблю» on still_ear
in a wood-panelled room right under the green dining room of the same scene, and the answer in a small frame (romantichka:
«ждала бы разворот»); p20 his face in his hands without the gloom (vygorevshiy, romantichka).

### delta_tears_gloom
💀 DELta IRL «Он закрывает лицо руками. Спасать нечего.»: delta_tears with the manga gloom.
- gen: edit delta_tears
- world: irl
- time: morning
- shows: лицо в ладонях; штриховка уныния над головой
- prompt: {EDIT_STYLE} The same young man with his face hidden in both hands, the same room, the same warm morning light, the same monitor with the black terminal. Add only the manga gloom: thin dark grey vertical hatching lines hanging down in the air just ABOVE and behind his bent head and shoulders, like a dark cloud of despair, not covering his hands or the monitor. Nothing else changes. No glasses. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.30 0.25
- he: 0.55 0.4

### delta_shake_irl
💀 DELta IRL, the love branch: «…нет. Нет-нет-нет. Куня? Куня, ответь!» He grips the dead monitor.
- gen: edit e_tears_morning
- world: irl
- time: morning
- shows: вцепился в монитор; слёзы; безумные глаза
- prompt: {EDIT_STYLE} The same young man in the white tank top with the same gold chain, the same room and the same warm golden morning light. Change only his pose and expression: he half rises from his chair and grips both sides of the monitor on the left with both hands, his face close to its BLACK screen with a few lines of small white terminal text; his eyes wide and wet, pupils tiny, tears streaming down his cheeks, his mouth open calling out; short black manga shock lines around his head. No glasses. {HANDS} {NOTEXT}
- he: 0.6 0.32

### delta_rage_irl
💀 DELta IRL, the love branch: «КУНЯ! ЭТО НЕ СМЕШНО!» He slams the desk.
- gen: edit e_tears_morning
- world: irl
- time: morning
- shows: бьёт кулаками по столу; орёт; слёзы
- prompt: {EDIT_STYLE} The same young man in the white tank top with the same gold chain, the same room and the same warm golden morning light. Change only his pose and expression: he has jumped up from his chair, the chair rolling back behind him, and slams both fists down on the desk in front of the monitor; he screams with his mouth wide open, teeth bared, veins on his neck, tears flying from his eyes; a manga anger vein mark on his temple and black impact lines bursting from his fists on the desk, a pen and cables jumping into the air. No glasses. {HANDS} {NOTEXT}
- he: 0.6 0.25

### delta_sob_irl
💀 DELta IRL, the love branch: «я же ничего не менял… только волосы…» On the floor, sobbing, not understanding.
- gen: edit e_tears_morning
- world: irl
- time: morning
- shows: сидит на полу у кровати; рыдает навзрыд
- prompt: {EDIT_STYLE} The same young man in the white tank top with the same gold chain, the same room and the same warm golden morning light. Change only this: he sits on the floor with his back against the side of the bed, his knees pulled up, the empty office chair rolled away beside him; he sobs uncontrollably, his face crumpled, mouth open in a wail, eyes squeezed shut, streams of tears running down his face, his hands hanging limp over his knees. The camera is lower, at his level. No glasses. {HANDS} {NOTEXT}
- he: 0.5 0.35

## Крупные планы (story/tests/art/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### delta_reflection_close1
Крупный план `delta_reflection` для 04_crisis/03_delta/Delta.cpp:46, 04_crisis/03_delta/Delta.cpp:48: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup delta_reflection 0.3242 0.4161 0.2894 0.1980 censored
- time: night
- prompt: the same as the first image. The black rectangles are censor boxes: in their place she wears a plain simple black bikini (a black bikini top over her chest, black bikini bottoms), drawn naturally in the same style; no black rectangles remain.

### delta_reflection_close1_pink
- gen: edit delta_reflection_close1
- time: night
- prompt: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked. Change only the ENDS of the girl's long navy-blue hair (also in the mirror): the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### delta_reflection_close2
Крупный план `delta_reflection` для 04_crisis/03_delta/Delta.cpp:44, 04_crisis/03_delta/Delta.cpp:54: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup delta_reflection 0.3400 0.2445 0.3118 0.1707 censored
- time: night
- kuni: 0.513 0.267
- prompt: the same as the first image: her face, the choker with the golden bell, her long hair and the night window behind. She is dressed: the black rectangle at the bottom is her plain black sports top (a simple black crop top with wide straps over her shoulders); draw it there, no black rectangle remains.

### delta_reflection_close2_pink
- gen: edit delta_reflection_close2
- time: night
- kuni: 0.513 0.267
- prompt: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked. Change only the ENDS of the girl's long navy-blue hair (also in the mirror): the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same.

### delta_reflection_languid_close
Крупный план `delta_reflection_languid` для 04_crisis/03_delta/Delta.cpp:56: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup delta_reflection_languid 0.3566 0.2551 0.2905 0.1325
- time: night
- kuni: 0.494 0.263
- prompt: the same as the first image.

### delta_reflection_languid_close_pink
- gen: edit delta_reflection_languid_close
- time: night
- kuni: 0.494 0.263
- prompt: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked. Change only the ENDS of the girl's long navy-blue hair (also in the mirror): the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her cat tail stays exactly the same blue as before, NOT pink; her ears stay blue. Everything else stays exactly the same: still exactly two cat ears, nothing new is added at the edges.

### delta_void_close
Крупный план `delta_void` для 04_crisis/03_delta/Delta.cpp:187: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup delta_void 0.3276 0.3109 0.3448 0.3780
- time: day
- avoid: 0.000 0.000 1.000 0.500
- prompt: the same as the first image; every window pane stays whole and clean, no broken or cracked glass.

## Эпилоги

### e_tears
- gen: ref, 1216x832
- refs: docs/locations/apartment/apartment.webp docs/characters/owner/papik-irl-full.png
- prompt: New panel for the same anime manga. {STYLE} The apartment of the first image at deep night, only the cold glow of the monitor lights the room. Close-up of {PAPIK_IRL} (second image) sitting at the desk seen from the side and slightly in front, his brown eyes wet, tears running down his cheek, lips pressed together, one hand covering his mouth, the cold light of the screen on his face. The monitor is at the edge of the frame, its screen turned away from the viewer. Sad, quiet. {HANDS} {NOTEXT}
- time: night
- avoid: 0.40 0.05 0.50 0.65
- he: 0.62 0.30

### e_tears_morning
The same golden morning as `e_monitor_morning` / `e_reads` around it: it was grey, and the light jumped inside the one
scene of «rm -rf kuni» (reader review full-w5-F, p27–28).
- gen: edit e_tears
- refs: 99_endings/paw/e_reads
- prompt: {EDIT_STYLE} Change only the light: it is the same warm golden early morning as in the second image, low golden sunlight from the window behind him, the sky and the buildings in the window glowing warm gold and amber, warm golden light on his face and shoulders, the monitor glow weak. He, his tears, his hand, the tank top, the chain and the room stay exactly the same. No glasses. {NOTEXT}
- time: morning
- avoid: 0.40 0.05 0.50 0.65
- papik: 0.62 0.3

### e_cat_leaves_irl_morning
- gen: edit 99_endings/jump_nika/e_cat_leaves_irl
- prompt: {EDIT_STYLE} Keep the same room, the same cat jumping off the computer tower and walking out through the open door, the same camera. Change only the light to the same calm morning as the monitor frame before it: warm daylight from the window, the dark-blue night tint gone, the monitor glow weak. Nothing else changes.
- avoid: 0.30 0.30 0.40 0.40
- time: morning

## v4: кадры, которые заменили v3

Код `story/src/story/04_crisis/03_delta/` и `Edge*.cpp` стоит на новых кадрах ниже. Устаревшие v3-кадры (зонт, `party_enter`, `kuni_window`,
`movie_home`, `irina_*`, мастерская Яры, `ticket`, `bag_shirt`, `nika_call`, `e_kkkk`, `e_*dawn/door/friday`) удалены вместе с файлами.
`pinky` и `e_monitor` остались вспомогательными (`art/base/04_crisis/03_delta/`): это исходники правок `pinky_glass` и `e_monitor_morning`.

### e_monitor_morning
- gen: edit 99_endings/one_percent/e_monitor
- world: irl
- refs: docs/locations/apartment/apartment_morning.webp
- prompt: Keep the same close-up of the monitor and the cat on the tower, but change the light to a calm morning: warm daylight from the window instead of the deep-night blue, the monitor glow weaker. Nothing else changes.
- time: morning
- avoid: 0.85 0.05 0.15 0.30
- screen: 0.38 0.42 0.37 0.37

## full-w8-I2

### e_monitor_morning_close1
Крупный план `e_monitor_morning` для 04_crisis/03_delta/Delta.cpp:221: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup e_monitor_morning 0.5199 0.4901 0.4801 0.3947
- time: morning
- world: irl
- screen: -0.2914 -0.1776 0.7707 0.9374
- prompt: the same as the first image.
