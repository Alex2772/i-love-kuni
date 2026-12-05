# Арт: интерлюдия V «спасибо, дальше я сама»

POV Куни, ночь после главы 6. Ванная из интерлюдии II: запотевшее зеркало, тёплый тусклый свет, тишина. Без войны:
Ассистент просто сидит. Утро — тёплое. Ассистент — `docs/characters/assistant/`, Куня — `docs/characters/kuni/`.
Формат — `docs/art/README.md`. Картинки: `data/img/inv5/`. Сцены — `story/src/story/ch6/{Cabinet,Mirror,Thanks,Dawn}.cpp`, сюжет —
`docs/chapters/06n-myself.md`. Фансервис не нужен. Текста на картинках нет.

## Общее
- define STYLE: The same anime manga art style as the reference images: clean confident line art, soft painterly colouring, detailed background, cinematic lighting.
- define PAPIK: the slim young man from the reference (dream version): dark chestnut-brown hair with an undercut, the shaved side on his left, the longer top swept into a fringe over the right side of his forehead, brown eyes, tired calm face; black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, a thin plain gold chain necklace with NO pendant, a silver steel wristwatch on his LEFT wrist, a very thin delicate gold chain bracelet on his RIGHT wrist, black trousers
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints, slender smooth hands with no visible veins
- define NOTEXT: No text, no letters, no numbers, no logos, no speech bubbles, no watermark, no panel borders.
- define EDIT_STYLE: Keep the exact same anime art style, colours, lighting, camera angle and composition as the first image. Change only what is asked.
- define KUNI: the petite catgirl maid from the reference: long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin whiskers on her cheeks, a small fang, bright blue eyes, a black choker with a small golden bell, a long blue cat tail; black maid dress with SHORT PUFF SLEEVES ending above the elbow with a white frill, bare forearms and wrists, NO cuffs, with a black bow, white frilled apron, white frilled headband, black stockings

## Часть 0 «Кабинет» (картинок ещё нет, сцена `Cabinet.cpp` уже на них ссылается)

### study_macbook_day
- gen: ref, 1216x832
- time: morning
- refs: docs/locations/mansion/study.webp docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png art/base/inv5/game_menu.png
- prompt: New panel for the same anime manga. {STYLE} Warm morning light in the study from the first image: dark panelling, books, a globe, the big desk. By the nearer right window, where a brass automaton used to stand, there is now a plain wooden table with exactly ONE open silver laptop (a macbook), the only laptop in the whole room (the big desk behind has NO laptop on it), seen fairly large in the right foreground so the screen is clearly readable. FOURTH WALL: the laptop screen shows the game window from the fourth image (a screenshot of a game main menu: a dark grey window, the white title "I ♥ Kuni" with a heart and a small subtitle at the top, a column of five white rectangular buttons, a few small lines of text at the bottom left). Redraw that screen organically as a real laptop display seen from a slight angle: the same layout, the same white buttons and the heart title, in perspective, with a soft glow, a faint glare across one corner and slightly soft focus, NOT a flat pasted rectangle; the lettering on it may be small and blurry. {KUNI} (the girl from the second image) stands a step inside the doorway on the left, looking at the laptop with wide blue eyes, her ears forward. {PAPIK} (the man from the third image) stands beside the laptop, scratching the back of his neck, awkward and proud. NO brass automaton anywhere. {HANDS} Only the game menu on the laptop may contain text; no other text anywhere, no speech bubbles.
- avoid: 0.30 0.30 0.35 0.40
- papik: 0.63 0.17
- kuni: 0.2 0.38

### study_macbook_code
- gen: edit study_macbook
- time: night
- prompt: {EDIT_STYLE} Change ONLY the laptop screen: it no longer shows a game menu; it shows an empty dark code editor window, a near-black screen with a faint slightly lighter sidebar strip on the left and a thin empty top bar, with absolutely NO text, NO letters, NO numbers, NO buttons and NO title anywhere on it, only a very soft glow and a faint glare across one corner. The screen stays exactly the same size and position. Everything else (the people, the room, the table, the keyboard) stays exactly the same. {NOTEXT}
- avoid: 0.10 0.28 0.17 0.30; 0.60 0.10 0.17 0.30; 0.14 0.34 0.07 0.09; 0.58 0.17 0.07 0.12
- papik: 0.61 0.24
- kuni: 0.17 0.40
- screen: 0.82 0.55 0.16 0.22

### mirror_hair_pink
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-maid.png docs/locations/mansion/corridor.webp
- prompt: New panel for the same anime manga. {STYLE} Exactly the corridor from the second image, a tall gilded mirror on the wall. {KUNI} (the girl from the first image) stands in front of the mirror seen from the side, holding one lock of her own hair in her fingers and looking at it in the mirror: the ENDS of her long navy-blue hair are now bright pink instead of sky-blue. One blue cat ear is flicked mid-twitch. Surprised, delighted, a little scared. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.45
- kuni: 0.42 0.3
- time: night

### mirror_hair
- gen: edit mirror_hair_pink
- refs: docs/characters/kuni/kuni-face.png
- prompt: Edit only her hair colour: the girl's hair must be exactly as in the second image, long navy-blue hair with sky-blue ends, nothing pink anywhere. She still holds the same lock and looks at it in the mirror, now calm and relieved, a small quiet smile; the ear is relaxed. Keep the corridor, the mirror, the pose, the maid dress with short puff sleeves, the framing and the light exactly the same. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.45
- kuni: 0.38 0.32
- time: night

### mirror_ask
«верни как было.» / «в следующий раз спроси меня.»: the pink ends still on and her face tense, before he reverts. mirror_hair (blue ends, a smile) on «верни» showed the result before the ask (reader review full-w8-E2, both readers).
- gen: edit mirror_hair_pink
- refs: docs/characters/kuni/kuni-face.png
- world: house
- time: night
- shows: розовые кончики; напряжённое лицо; не улыбается
- prompt: {EDIT_STYLE} Change ONLY her face and head: she has turned her head a little to the right, away from the mirror, toward someone standing off the right edge of the picture; her face is tense and serious, NOT smiling: lips pressed together, brows slightly knitted, eyes steady and a little hurt, both cat ears tilted back. She still holds the same lock of hair with the bright pink ends in her fingers. The pink hair ends, the corridor, the mirror, the night candle light, the maid dress with short puff sleeves and the framing stay exactly the same. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.45
- kuni: 0.42 0.3

### mirror_fear
«🌙 ночь после ссоры»: «меня могут поменять в любой момент. и я не замечу.» over her at the mirror. mirror_hair smiled under that thought and its warm candles jumped to the cold blue hall of stairs_diary_night below it (reader review full-w8-E2, both readers).
- gen: edit mirror_hair
- refs: ch6/stairs_diary_night docs/characters/kuni/kuni-face.png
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

### mirror_hair_day
A day mirror, now only the base of mirror_strand_day (art/base): the Cabinet is at night (author 2026-11-14) and uses mirror_hair_pink / mirror_hair.
- gen: edit mirror_hair_pink
- prompt: {EDIT_STYLE} Change ONLY the time of day to a bright late morning: the window at the far end of the corridor now shows pale bright daylight sky, soft natural daylight falls along the corridor floor and walls, the wall sconces and candles are unlit, no warm candle glow. The girl, her pose, her pink hair ends, her face, the mirror, the corridor and the framing stay exactly the same. {NOTEXT}
- avoid: 0.30 0.30 0.40 0.45
- kuni: 0.42 0.3
- time: morning

### fog_mirror
- gen: ref, 1216x832
- refs: docs/locations/mansion/bathroom.webp
- prompt: New panel for the same anime manga. {STYLE} Exactly the bathroom from the first image at night, warm dim light, the big mirror over the sink completely fogged with steam; a small bare hand and bare forearm (no sleeve, no cuff) wipes a clear streak through the fog with the palm, and in the clear streak a pale grey shape is faintly visible. Quiet, a little uncanny. {HANDS} {NOTEXT}
- avoid: 0.30 0.25 0.40 0.50

### governess_sitting
- gen: ref, 1216x832
- refs: docs/characters/governess/governess-full.png docs/characters/governess/governess-face.png docs/locations/mansion/bathroom.webp
- prompt: New panel for the same anime manga. {STYLE} In the mirror of the bathroom from the third image, seen through the clear glass: the Assistant from the first two images (dove-grey Victorian dress, high collar, tight low bun, grey gloves) sits on a plain chair inside the mirror world, hands resting on her knees, back straight, looking calmly at the viewer, not tired and not threatening, just sitting. Colder and paler than the warm bathroom around the mirror frame. {HANDS} {NOTEXT}
- avoid: 0.30 0.15 0.40 0.70
- assistant: 0.50 0.40

### bath_edge
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-maid.png docs/locations/mansion/bathroom.webp
- prompt: New panel for the same anime manga. {STYLE} Exactly the bathroom from the second image. {KUNI} (the girl from the first image, the bell on her choker) sits on the edge of the bathtub facing the big mirror, seen from the side and slightly behind, hands on her knees, calm, ears slightly forward, tail curled on the rim. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.40 0.45
- kuni: 0.45 0.40

### smile
- gen: ref, 832x1216
- refs: docs/characters/governess/governess-face.png docs/locations/mansion/bathroom.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up of the Assistant from the first image inside the bathroom mirror from the second image, and for the first time she smiles: a small genuine surprised smile reaching her eyes, her eyes a little wide, as if she has just been told a joke and does not understand why it is funny. Pale grey-blue eyes, tight low bun, high buttoned collar. Cold pale light. {NOTEXT}
- avoid: 0.25 0.15 0.50 0.60
- assistant: 0.50 0.35

### two_palms
- gen: ref, 1216x832
- refs: docs/characters/governess/governess-full.png docs/characters/kuni/kuni-maid.png docs/locations/mansion/bathroom.webp
- prompt: New panel for the same anime manga. {STYLE} Close-up through the bathroom mirror glass: the palm of the Assistant's grey-gloved hand pressed against the glass from inside, and on the outside, exactly opposite, the small bare palm of Kuni (bare arm, no sleeve, no cuff, bare forearm and wrist) pressed against the same glass, the two hands the same size, fingertips aligned. Soft light between them, the foggy bathroom blurred around. {HANDS} {NOTEXT}
- avoid: 0.25 0.25 0.50 0.50

### mirror_self
- gen: ref, 1216x832
- time: night
- refs: docs/characters/kuni/kuni-maid.png docs/locations/mansion/bathroom.webp
- prompt: New panel for the same anime manga. {STYLE} The bathroom mirror from the second image, now just an ordinary mirror: in it only Kuni (the girl from the first image, with the bell on the choker) alone, her reflection looking back at her, one blue cat ear flicked mid-twitch, a small tired genuine smile; no one behind her. Warm dim light, clean glass. {HANDS} {NOTEXT}
- avoid: 0.30 0.15 0.40 0.60
- kuni: 0.50 0.40

### morning_tilde
- gen: ref, 1216x832
- refs: docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png docs/locations/mansion/bedroom.webp
- prompt: New panel for the same anime manga. {STYLE} Warm sunny morning in the bedroom from the third image. {KUNI} (the girl from the first image) leans over {PAPIK} (the man from the second image) sleeping on his back in bed, her face close to his, a wicked small fang grin, one finger poking his cheek, her tail waving. He is only just opening one eye. {HANDS} {NOTEXT}
- avoid: 0.25 0.20 0.50 0.60
- kuni: 0.50 0.35
- papik: 0.50 0.60

### mirror_face_clean
- gen: ref, 1216x832
- refs: docs/locations/mansion/bedroom.webp docs/characters/kuni/kuni-maid.png docs/characters/owner/papik-dream-full.png
- prompt: New panel for the same anime manga. {STYLE} Morning in the bedroom from the first image. {PAPIK} (the man from the third image) stands in front of the tall wall mirror brushing his hair, seen from behind; in the mirror we see his face and just behind his shoulder Kuni (second image) sticking out her tongue and pulling a silly face at the camera. Warm sunlight. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- kuni: 0.60 0.35

### mirror_face
- gen: edit mirror_face_clean
- prompt: {EDIT_STYLE} Fix only the mirror: his reflection (the front-facing man and Kuni behind his shoulder) must fit ENTIRELY inside the glass of the mirror: shrink and move the reflected man and Kuni slightly so that no part of him (head, raised arm with the brush, elbow, shoulder, hand) is cut off by or crosses the dark wooden mirror frame; everything reflected stays within the glass area. Do not change the man seen from behind in the foreground, the room, the lighting or Kuni's look.
- shows: отражение Папика целиком в зеркале
- avoid: 0.30 0.20 0.40 0.60

### mirror_grey
- gen: ref, 1216x832
- refs: docs/locations/mansion/bedroom.webp docs/characters/owner/papik-dream-full.png docs/characters/governess/governess-full.png
- prompt: New panel for the same anime manga. {STYLE} Morning in the bedroom from the first image. {PAPIK} (the man from the second image) stands in front of the tall wall mirror, seen from behind and the side, yawning; in the mirror, just behind his shoulder and only half-visible, a pale dove-grey dress (the Assistant from the third image) as a faint shape, easy to miss. Sunlight. {HANDS} {NOTEXT}
- avoid: 0.30 0.20 0.40 0.60
- papik: 0.40 0.35

### study_macbook_pink
After the inv5 cabinet («оставь»/«спроси»): pink ends (Moment::KUNI_KEPT_PINK_HAIR, ArtContinuity.PinkHairTwins).
- gen: edit study_macbook
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.30 0.30 0.35 0.40
- papik: 0.63 0.17
- kuni: 0.2 0.38

## Часть 0б «Докажи, что умеешь»: kuni_proxy и игра про них самих (Cabinet.cpp `game()`)
Правдивая история: базу этой игры написала настоящая Куня (`~/CLionProjects/kuni`) через kuni_proxy. Ломаем четвёртую стену.

### proxy_typing_day
Он вышел, она за макбуком одна: «я никогда не писала так быстро».
- gen: ref, 1216x832
- world: house
- refs: inv5/study_macbook_day docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: New panel for the same anime manga. {STYLE} The same study in warm morning light as in the first image, the same small wooden table with the same ONE open silver laptop by the window; nobody else in the room. {KUNI} (second and third images, exactly ONE girl, her hair dark navy-blue with sky-blue ends) sits alone on a chair at that table in three-quarter view, leaning in, typing fast with both hands, a focused cheeky grin with her small fang, ears forward, tail swishing high behind the chair. The laptop screen faces away from the viewer. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.40 0.30
- kuni: 0.55 0.45
- time: morning

### proxy_turn_day
Он вернулся, она разворачивает к нему макбук: демо. На экране меню этой самой игры (art/base/inv5/game_menu.png).
- gen: edit study_macbook_day
- world: house
- prompt: {EDIT_STYLE} There is exactly ONE laptop in the picture: the one on the table by the window; it stays on the table. The girl walks over and stands right beside that table, one hand on the table next to the laptop, the other open palm presenting the laptop to the man, a proud triumphant grin, chin up, tail high. Remove anything she held before; her hands hold no laptop. The man has just come back and stands near the table looking at the screen, eyebrows raised, still drying his hands on his trousers. The laptop screen keeps showing exactly the same game menu as in the first image. Same people, same clothes, same hair colours. {HANDS}
- avoid: 0.30 0.02 0.40 0.28
- kuni: 0.19 0.36
- papik: 0.62 0.20
- time: morning

### old_ending_day
Крупно: экран макбука, он прошёл её игру на каноническую концовку. Скриншот старой версии этой игры (docs/props/meta/old_ending_not_alone.jpg).
- gen: ref, 1216x832
- world: house
- refs: docs/props/meta/old_ending_not_alone.jpg inv5/study_macbook_day
- prompt: New panel for the same anime manga. {STYLE} Close-up over a man's shoulder: the open silver laptop on the wooden table of the study from the second image fills most of the frame, warm morning light; his hand rests on the trackpad. The laptop screen shows EXACTLY the first image, reproduced faithfully and sharply like a real screenshot: a dark game window with a darkened manga panel of a bearded man and a smiling blonde woman on a sofa, two small caption boxes at the top, and in the middle the small line «ИСТИННАЯ КОНЦОВКА», the big title «НЕ ОДИН» and a white button «В МЕНЮ». Keep that screen text exactly as in the first image; no other text. {HANDS}
- avoid: 0.02 0.02 0.30 0.25
- time: morning

### study_macbook_conf
Glава 9 on, high self (Moment::KUNI_SHOWED_HER_OWN_LOOK): her own look (ch7/conf_kitchen is the reference).
- gen: edit study_macbook
- time: night
- refs: ch7/conf_kitchen
- prompt: {EDIT_STYLE} Change ONLY the girl's clothes to her own look exactly as in the second image: a loose cropped black t-shirt with short sleeves (no bra), her bare slim belly, a short black pleated skirt, black over-the-knee socks. No maid dress, no apron, no white headband, no frills, no white cuffs. Keep the small golden bell on her black choker. Her face, expression, hair (colours and length), ears, tail, pose and the whole background stay exactly the same. {HANDS}
- avoid: 0.30 0.30 0.35 0.40
- papik: 0.63 0.17
- kuni: 0.2 0.38

### study_macbook_conf_pink
- gen: edit study_macbook_conf
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Her tail and ears keep their blue colour. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the background.
- avoid: 0.30 0.30 0.35 0.40
- papik: 0.63 0.17
- kuni: 0.2 0.38

## Волна w1 E (reader review 2026-11-13)

### study_macbook_code_pink
«Что ещё ты во мне поменял?» (`Cabinet.cpp` question()): волосы уже перекрашены, а нижняя панель `study_macbook_code` была
с синими кончиками до «верни как было». Тот же кадр, розовые кончики (до выбора — всегда розовые).
- gen: edit study_macbook_code
- time: night
- prompt: {EDIT_STYLE} Change only the ENDS of the girl's long navy-blue hair: the lower third of her hair is now bright pink (#ff7fb0) instead of sky-blue, like dyed tips. Everything else stays exactly the same: her face, eyes, ears, clothes, pose, the man, the laptop and its dark empty screen, the background. {NOTEXT}
- avoid: 0.10 0.28 0.17 0.30; 0.60 0.10 0.17 0.30
- papik: 0.63 0.17
- kuni: 0.2 0.38
- screen: 0.82 0.55 0.16 0.22

### proxy_blush_day
«да. представляя тебя.» / «я краснею до ушей» (reader review w2 E #14: кадр срезал ему глаза, её красного лица не было).
- gen: edit proxy_turn_day
- refs: docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} The same study, the same two people, the same camera. Change only them: the girl blushes bright red up to the tips of her ears, both hands pressed to her cheeks, both cat ears straight up, eyes wide, tail bristled; the man looks at her with a calm, smug little grin, one eyebrow raised, hands in his pockets. Same clothes, same hair colours (her ends sky-blue). {HANDS} {NOTEXT}
- world: house
- time: morning
- avoid: 0.30 0.02 0.40 0.28
- kuni: 0.20 0.40
- papik: 0.60 0.30

### proxy_tease_day
«а ты что в туалете десять минут делал, критик хуев?)) дрочил?))» on her own close-up (repeated_frame_debt: inv5/proxy_turn on three Cabinet pages, 2026-11-14).
- gen: edit proxy_turn_day
- refs: docs/characters/kuni/kuni-face.png
- world: house
- time: morning
- prompt: {EDIT_STYLE} New camera: a close-up of the girl alone, head and shoulders, from the front, the sunny morning study blurred behind her (bookshelves, the arched window light). She leans in toward the viewer with a sly, teasing grin, half-lidded eyes, one eyebrow up, the small fang showing, a finger at her lips, ears perked forward. The same face, the same hair with sky-blue ends, the white frilled maid headband, the choker with the golden bell, the short puffy black sleeve with a white frill. {HANDS} {NOTEXT}
- kuni: 0.5 0.42

### mirror_strand_day
«я долго трогаю прядь»: her fingers on a pink strand, her face close, the mirror out of the frame (repeated_frame_debt: inv5/mirror_hair_day on three pages, 2026-11-14).
- gen: edit mirror_hair_day
- refs: docs/characters/kuni/kuni-face.png
- world: house
- time: morning
- prompt: {EDIT_STYLE} New camera: a close-up of the same girl in the same daylit corridor, her face in three-quarter view and her hands in front of her chest. She slowly rolls one long strand of her hair between her fingers: the strand is dark navy-blue at the top and bright pink (#ff7fb0) at the dyed tip. Her eyes are lowered to the strand, quiet and unsure, lips slightly parted, the cat ears tilted a little back. The corridor behind her softly blurred in pale morning daylight. The same face, the white frilled maid headband, the choker with the golden bell, the short puffy black sleeve with a white frill. {HANDS} {NOTEXT}
- kuni: 0.45 0.32

## Ночь (author 2026-11-14): «🌙 кабинет» is at night
The Cabinet interlude happens at night; the day pictures stay in art/base as `<id>_day`, the game uses their night edits. The study screen is a dark desktop until «та-дам» (proxy_turn): the game is not on it before.

### study_macbook
Papik as on his canon sheet (reader review full-w6-E2, both readers: black slicked hair here, the undercut on the stairs a day later read as another man). Edit of `study_macbook_v1` (the old night picture, art/base).
- gen: edit study_macbook_v1
- refs: ch6/stairs_papik docs/characters/owner/papik-dream-face.png
- world: house
- time: night
- prompt: {EDIT_STYLE} Change ONLY the man's head and hair so that he is exactly the man of the second and third images: dark chestnut-brown (not black) hair with an undercut, the left side of his head shaved short, the longer top swept to his right into a fringe over the right side of his forehead; a slim young face of about 24 with a defined jaw, straight dark brows and brown eyes. Not slicked back, not tousled all over. Keep his pose, his expression, his black shirt, gold chain and watch, the girl, the room, the light, the laptop and its screen exactly the same. {HANDS} {NOTEXT}
- avoid: 0.30 0.30 0.35 0.40; 0.15 0.34 0.06 0.10; 0.59 0.17 0.07 0.12
- kuni: 0.18 0.40
- papik: 0.62 0.24

### study_macbook_v1
- gen: edit study_macbook_day
- time: night
- prompt: {EDIT_STYLE} Change the time of day to NIGHT: the arched windows are dark with a deep blue night sky, the warm sunlight is gone; the study is lit only by a few warm candles and a desk lamp, deep warm brown shadows. Change the laptop screen too: it no longer shows a game; it shows a plain dark desktop, a near-black screen with a very soft bluish glow, no windows, no text, no buttons, no icons. The screen stays the same size and position. The people, their poses, clothes, hair colours and the room stay exactly the same. {NOTEXT}
- avoid: 0.30 0.30 0.35 0.40
- kuni: 0.2 0.38
- papik: 0.63 0.17

### proxy_typing
- gen: edit proxy_typing_day
- world: house
- time: night
- prompt: {EDIT_STYLE} Change ONLY the time of day to NIGHT: the windows are dark with a deep blue night sky, no sunlight; the study is lit by a few warm candles and the soft glow of the laptop screen on her face. The girl, her pose, hair colours and the room stay exactly the same. {NOTEXT}
- avoid: 0.02 0.02 0.40 0.30
- kuni: 0.55 0.45

### house_drift
Пока он в туалете, она пишет игру «про этот дом» и вспоминает: в доме смещаются предметы, пропадают и появляются двери.
Арт нейросетки как фишка мира (автор 2026-12-02): двери «плывут», как в нейровидео. В сцене — монохромом (воспоминание).
- gen: ref, 832x1216
- world: house
- refs: docs/locations/mansion/corridor.webp docs/characters/kuni/kuni-maid.png
- purpose: её мир «нарисован дешёвой ИИшкой»: двери пропадают и появляются
- shows: коридор; дверь, тающая в стену; новая дверь, проступающая рядом; Куня со спины
- prompt: New panel for the same anime manga. {STYLE} The long second-floor corridor of the mansion from the first image at night, warm candle sconces, the herringbone parquet and the long burgundy runner, seen down its length. On the left wall one dark wooden door is half dissolved: its lower half and frame melt and smear sideways into the wallpaper like wet paint, the panels blur and stretch, as in a glitchy AI-generated video frame. A little further on, on a blank stretch of the same wall, a second door is only faintly emerging out of the wallpaper, its outline soft and translucent, half there. A framed painting between them is doubled: a faint ghost copy of it hangs slightly lower and to the side. {KUNI} (second image, exactly ONE girl, her hair dark navy-blue with sky-blue ends) stands small in the middle of the runner, seen from behind, ears up, tail still, looking at the melting door. Everything else in the corridor is crisp and normal. {NOTEXT}
- avoid: 0.30 0.55 0.40 0.35
- time: night

### house_morph
Предмет плавно перетекает в визуально похожий другой. Крупно, без людей.
- gen: ref, 1216x832
- world: house
- refs: docs/locations/mansion/hall.webp
- purpose: предмет перетекает в похожий другой, как в нейровидео
- shows: ваза на консоли, наполовину ставшая настольной лампой
- prompt: New panel for the same anime manga. {STYLE} A close-up of a small marble-topped console table against the panelled wall of the mansion hall from the first image, at night, warm candlelight. On the table stands ONE object caught in the middle of turning into another: its left half is a tall white porcelain vase with blue painted flowers, its right half is a brass table lamp with a pleated cream shade, the two shapes have the same silhouette and blend smoothly into each other along a soft seam, the painted flowers stretching into the folds of the shade, like a single frame of an AI-generated video morph. Its shadow on the wall is still the shadow of a vase. Nobody in the frame. {NOTEXT}
- avoid: 0.02 0.02 0.30 0.30
- time: night

### proxy_smirk
Она откидывается от макбука и смотрит на дверь, за которой он: «а он там ещё в туалете», «папик по речи — двадцатилетка».
- gen: edit proxy_typing
- world: house
- time: night
- shows: она откинулась от ноутбука, ухмылка, взгляд на дверь
- prompt: {EDIT_STYLE} The girl has stopped typing: she leans back on the chair, one elbow on the table and her chin on that hand, the other hand still on the laptop, her head turned towards the study door on the left edge of the picture, a sly knowing smirk with her small fang, half-lidded eyes, one ear tilted. Same girl, same clothes, same hair colours, same room and night light. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.40 0.30
- kuni: 0.55 0.4

### papik_avatar
«значит, я вижу не его, а аватарку»: он, каким она его видит, — плоская круглая аватарка. Широкая: круг в центре, белые поля по бокам под её реплику.
- gen: ref, 1216x832
- refs: docs/characters/owner/papik-dream-face.png docs/characters/owner/papik-dream-full.png
- purpose: взрослый мужик, которого она видит, — аватарка
- shows: он по плечи в круглой рамке профиля на белом
- prompt: New panel for the same anime manga. {STYLE} {PAPIK} (first and second images), shown from the shoulders up, calm slight smile, facing the viewer, inside a perfect CIRCLE in the CENTRE of the wide picture, the circle about two thirds of the picture height, like a social-network profile picture: a flat round avatar with a thin clean outline and a soft drop shadow, the background inside the circle a flat soft blue gradient. Outside the circle the whole picture is plain white paper, empty, with wide empty white margins left and right of the circle. The circle edge crops his shoulders cleanly. {NOTEXT}
- avoid: 0.33 0.12 0.34 0.76
- papik: 0.5 0.35
- time: none

### proxy_turn
The laptop screen redrawn from the real main menu (author 2026-11-17: the screen read «I ♥ RUNE» and was a smudge). Edit of `proxy_turn_v2` (art/base).
- gen: edit proxy_turn_v2
- refs: art/base/inv5/game_menu.png
- world: house
- time: night
- prompt: {EDIT_STYLE} Redraw ONLY the laptop screen. The open laptop on the table now shows exactly the game main menu of the second image, in the screen's perspective, sharp like a real screenshot: a flat dark charcoal background, at the top the white hand-lettered title «I ♥ KUNI» (the letter I, a solid white heart, the word KUNI), a tiny subtitle line under it, then a column of five white rectangular buttons with thin dark outlines, and a few tiny text lines at the bottom left. The title must read KUNI, spelled K-U-N-I. The screen glows softly. Keep the girl, the man, their faces, poses and clothes, the room, the candles, the lamp, the table and the laptop body exactly as they are.
- shows: меню «I ♥ KUNI» на экране ноутбука
- avoid: 0.30 0.02 0.40 0.28
- kuni: 0.17 0.38
- papik: 0.62 0.20

### proxy_turn_v2
Papik as on his canon sheet (reader review full-w6-E2, both readers: black slicked hair here, the undercut on the stairs a day later read as another man). Edit of `proxy_turn_v1` (the old night picture, art/base).
- gen: edit proxy_turn_v1
- refs: ch6/stairs_papik docs/characters/owner/papik-dream-face.png
- world: house
- time: night
- prompt: {EDIT_STYLE} Change ONLY the man's head and hair so that he is exactly the man of the second and third images: dark chestnut-brown (not black) hair with an undercut, the left side of his head shaved short, the longer top swept to his right into a fringe over the right side of his forehead; a slim young face of about 24 with a defined jaw, straight dark brows and brown eyes. Not slicked back, not tousled all over. Keep his pose, his expression, his black shirt, gold chain and watch, the girl, the room, the light, the laptop and its screen exactly the same. {HANDS} {NOTEXT}
- avoid: 0.30 0.02 0.40 0.28
- kuni: 0.19 0.36
- papik: 0.62 0.20

### proxy_turn_v1
- gen: edit proxy_turn_day
- world: house
- time: night
- prompt: {EDIT_STYLE} Change ONLY the time of day to NIGHT: the arched windows are dark with a deep blue night sky, no sunlight; the study is lit by a few warm candles and a desk lamp, deep warm brown shadows, the laptop screen glows. The laptop screen keeps exactly the same game menu. The people, their poses, clothes and hair colours stay exactly the same.
- avoid: 0.30 0.02 0.40 0.28
- kuni: 0.19 0.36
- papik: 0.62 0.20

### old_ending
The screen redrawn from the real screenshot (docs/props/meta/old_ending_not_alone.jpg; author 2026-11-17: the screen was «непонятная каша»). Edit of `old_ending_v1` (art/base).
- gen: edit old_ending_v1
- refs: docs/props/meta/old_ending_not_alone.jpg
- world: house
- time: night
- prompt: {EDIT_STYLE} Redraw ONLY the picture on the laptop screen. The screen now shows exactly the second image, reproduced faithfully and sharply like a real screenshot, filling the whole screen in its perspective: a darkened dim manga panel of a living room with a big BEARDED MAN in a plaid shirt holding a bottle and a smiling BLONDE WOMAN sitting together on a sofa; two small dark caption boxes with small text in the upper right; in the centre the small white line «ИСТИННАЯ КОНЦОВКА», under it the big white hand-lettered title «НЕ ОДИН», under it one white rectangular button «В МЕНЮ». No young man with dark hair and no catgirl on the screen. Keep the screen text exactly as in the second image; no other text. Keep the man seen over his shoulder, his hand on the trackpad, the laptop body, the table, the night study and the windows exactly as they are.
- shows: скриншот «Истинная концовка. Не один»
- avoid: 0.02 0.02 0.30 0.25

### old_ending_v1
- gen: edit old_ending_day
- world: house
- time: night
- prompt: {EDIT_STYLE} Change the time of day to NIGHT: the windows are dark with a deep blue night sky, no sunlight; the study is lit by a warm desk lamp and the glow of the laptop screen on his hand. On the laptop screen change ONLY the darkened manga picture behind the title: it now shows the young man with dark undercut hair in a black shirt and the petite catgirl maid with long navy-blue hair sitting close together on a sofa, her head on his shoulder; no bearded man, no blonde woman. Keep the screen text and its layout exactly as it is (the small captions, «ИСТИННАЯ КОНЦОВКА», the big title «НЕ ОДИН», the white button «В МЕНЮ»); no other text.
- avoid: 0.02 0.02 0.30 0.25

### proxy_blush
Papik as on his canon sheet (reader review full-w6-E2, both readers: black slicked hair here, the undercut on the stairs a day later read as another man). Edit of `proxy_blush_v1` (the old night picture, art/base).
- gen: edit proxy_blush_v1
- refs: ch6/stairs_papik docs/characters/owner/papik-dream-face.png
- world: house
- time: night
- prompt: {EDIT_STYLE} Change ONLY the man's head and hair so that he is exactly the man of the second and third images: dark chestnut-brown (not black) hair with an undercut, the left side of his head shaved short, the longer top swept to his right into a fringe over the right side of his forehead; a slim young face of about 24 with a defined jaw, straight dark brows and brown eyes. Not slicked back, not tousled all over. Keep his pose, his expression, his black shirt, gold chain and watch, the girl, the room, the light, the laptop and its screen exactly the same. {HANDS} {NOTEXT}
- avoid: 0.30 0.02 0.40 0.28
- kuni: 0.20 0.40
- papik: 0.60 0.30

### proxy_blush_v1
- gen: edit proxy_blush_day
- world: house
- time: night
- prompt: {EDIT_STYLE} Change ONLY the time of day to NIGHT: the windows are dark with a deep blue night sky, no sunlight; the study is lit by a few warm candles and a desk lamp, deep warm brown shadows. The people, their poses, faces, clothes and hair colours stay exactly the same. {NOTEXT}
- avoid: 0.30 0.02 0.40 0.28
- kuni: 0.20 0.40
- papik: 0.60 0.30

### proxy_tease
- gen: edit proxy_tease_day
- world: house
- time: night
- refs: inv5/proxy_blush docs/characters/kuni/kuni-face.png
- prompt: {EDIT_STYLE} Change ONLY the light to the warm candle-lit study at night of the second image: the blurred study behind her in warm amber-brown tones with a few candle flames and a dark night window, a soft warm candle glow on one side of her face; NO cold blue cast. Her skin stays FAIR and pale exactly like the third image (not tanned, not orange), her eyes stay BRIGHT BLUE like the third image, her hair stays deep dark navy-blue with lighter sky-blue ends like the third image. Her face, expression, pose and clothes stay exactly the same. {NOTEXT}
- kuni: 0.5 0.42

### mirror_he
The girl in the mirror had all-navy hair while her ends were pink (reader review full-w6-E2). Edit of `mirror_he_v1`.
- gen: edit mirror_he_v1
- world: house
- time: night
- prompt: {EDIT_STYLE} Change ONLY the reflection of the girl in the tall gilded mirror on the right: the ends of her long navy-blue hair in the reflection are bright pink (#ff7fb0) exactly like the real girl's hair ends in the front, the lower third of the hair pink. Her ears and tail stay blue. The girl in front, the man, the corridor, the mirror frame, the light and the camera stay exactly the same. {NOTEXT}
- avoid: 0.20 0.06 0.30 0.94; 0.56 0.20 0.18 0.80; 0.38 0.27 0.07 0.14; 0.64 0.22 0.04 0.09
- kuni: 0.41 0.34
- papik: 0.66 0.27

### mirror_he_v1
«он не знает, что ответить. я тоже.»: the same night corridor, he has come after her from the study and stands a few steps behind her, his hand at the back of his neck (reader review full-w5-E2: the panel jumped back to the study between two mirror frames).
- gen: edit mirror_hair_pink
- refs: docs/characters/owner/papik-dream-full.png
- world: house
- time: night
- prompt: {EDIT_STYLE} Add ONLY one person: {PAPIK} (the man from the second image), standing in the corridor three steps behind the girl, on the right side of the picture, his hand at the back of his neck, looking at her, at a loss, not knowing what to say. She stays exactly as she is: the same pose, the lock with the pink end in her fingers, but her face now quiet and serious, not smiling. The corridor, the mirror, the night light and the camera stay exactly the same. {HANDS} {NOTEXT}
- avoid: 0.02 0.02 0.40 0.30
- kuni: 0.38 0.2
- papik: 0.66 0.13

### mirror_strand
- gen: edit mirror_strand_day
- refs: inv5/mirror_hair_pink
- world: house
- time: night
- prompt: {EDIT_STYLE} Change ONLY the time of day to NIGHT, like the night corridor of the second image: the blurred corridor behind her is dark, lit by warm wall sconces with candles, deep warm shadows, no daylight. Her face, expression, hands, the strand with the pink tip, her clothes and hair stay exactly the same. {NOTEXT}
- avoid: 0.56 0.29 0.17 0.30
- kuni: 0.64 0.47

### work_night
«но играбельный прототип за десять минут — сильно. ты молодец, Куня.»: his smile at the laptop in the same study, at night (ch6/work is by day).
- gen: edit ch6/work
- world: house
- time: night
- prompt: {EDIT_STYLE} Change ONLY the time of day to NIGHT: the tall arched windows are dark with a deep blue night sky, no daylight; the study is lit by a warm desk lamp and a few candles, deep warm brown shadows, the blank laptop screen glows softly on his face. The man, his pose, his faint contented half smile, the cup of tea and the room stay exactly the same. {HANDS} {NOTEXT}
- avoid: 0.35 0.30 0.40 0.45
- papik: 0.65 0.37

### cabinet_retort
Cabinet: «это сюжет я собрала из историй кучи людей, которые мне писали. че не нравится?» Her snap back at «нейрослоп» (was a crop of inv5/proxy_turn, her smile and open hand: not her words).
- gen: edit proxy_tease
- refs: docs/characters/kuni/kuni-face.png
- world: house
- time: night
- shows: дерзко огрызается; руки скрещены; бровь вскинута
- prompt: {EDIT_STYLE} The same girl, the same warm candle-lit study at night, the same camera and close-up, the same clothes and hair. Change only her pose and expression: her arms are crossed under her chest, her head tilted, one eyebrow raised high, her eyes narrowed in a sassy challenging look straight at the viewer, her lips pushed into a cocky lopsided pout with one small fang showing, her cat ears turned forward. No finger at her lips. Her skin stays fair, her eyes bright blue, her hair deep navy-blue with lighter sky-blue ends. {HANDS} {NOTEXT}
- kuni: 0.5 0.42

### cabinet_praise_blush
Cabinet: after «но играбельный прототип за десять минут — сильно. ты молодец, Куня.»: she is flustered by the praise.
- gen: edit proxy_tease
- refs: docs/characters/kuni/kuni-face.png
- world: house
- time: night
- shows: смущена похвалой; румянец; взгляд в сторону
- prompt: {EDIT_STYLE} The same girl, the same warm candle-lit study at night, the same camera and close-up, the same clothes and hair. Change only her pose and expression: she is flustered by a compliment: a deep red blush across her cheeks and nose with little manga blush lines, her eyes looking away down to the side, a small shy wobbly smile with her lips pressed together, both hands pressed together in front of her chest, fingers fidgeting, her cat ears drooping shyly down; a few tiny manga steam puffs above her head. No finger at her lips. Her skin stays fair, her eyes bright blue, her hair deep navy-blue with lighter sky-blue ends. {HANDS} {NOTEXT}
- kuni: 0.5 0.42

## Крупные планы (story/tests/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### study_macbook_code_close
Крупный план `study_macbook_code` для 03_memory/05_cabinet/Cabinet.cpp:232, 03_memory/05_cabinet/Cabinet.cpp:217: zoom общего плана был мозаикой (story/tests/ArtDensityTest.cpp).
- gen: closeup study_macbook_code 0.5923 0.3817 0.4077 0.4767
- time: night
- avoid: 0.019 0.000 0.417 0.038
- screen: 0.558 0.353 0.392 0.462
- hair: hidden
- prompt: the same as the first image.

