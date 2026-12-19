# Арт: 06_finale/02_saturday

Субботнее утро после пятницы. IRL, квартира Папика. На ветке ночёвки Яра собирается в зал и мастерскую.

- define HANDS: anatomically correct hands, exactly five fingers on each hand, no extra joints

### sat_ceiling
- purpose: «бля. вертолёты» — вид комнаты глазами Папика после тусича
- gen: ref, 1216x832
- world: irl
- time: morning
- refs: docs/locations/apartment/apartment_morning.webp 06_finale/01_friday/yn_door
- prompt: A single softly shaded anime manga panel in the precise cold real-world style of the references. First-person point of view, looking up from a bed at the plain white ceiling of the exact small apartment, with the upper corner of the dull grey wall and the top of its white plastic window at the edge, muted grey morning light entering from the left. The camera is tilted off level. A subtle, hand-drawn curved manga motion effect and slightly doubled outlines at the edges make the ceiling seem to rotate around the center of the image, the familiar sensation of a dizzy hangover. Keep the centre crisp and recognisable. No people, no hands, no additional furniture or window, no literal helicopter. {KAWAII7} No text, letters, speech balloons, captions or panel borders.
- shows: потолок, утренний свет, вращение по краям кадра

### sat_foot
- purpose: просыпается и опускает ногу на пол
- gen: ref, 1216x832
- world: irl
- time: morning
- refs: docs/locations/apartment/apartment_morning.webp 99_endings/paw/e_bed_morning_double docs/characters/owner/papik-irl-full.png
- prompt: A wide detailed horizontal anime manga panel, matching the muted cold real-world art of the first image. Close low first-person view from the edge of the young man's double bed in the exact little flat of the first reference: the edge of the bed and its rumpled dark grey duvet on the right, dark wood laminate floor below, soft grey morning daylight slanting across the floor from the unseen window on the left. The young man's one bare foot and lower shin in dark grey home sweatpants have just reached the floor; a second foot remains out of shot. Only this one leg, no other people, no face, no extra feet, natural anatomy. No objects on the floor, no cat. {KAWAII7} No text, letters, speech balloons, captions or panel borders.
- shows: босая нога касается ламината, край серого одеяла, утренний свет

### sat_yara_dress
- purpose: у Яры свой план на день, она уже готовится идти
- gen: ref, 1216x832
- world: irl
- time: morning
- phone: none
- refs: docs/locations/apartment/apartment_morning.webp 99_endings/paw/e_bed_morning_double 06_finale/01_friday/yn_door docs/characters/yara/yara-party.png
- prompt: A single horizontal anime manga panel, same cool softly painted real-life style as the exact reference frames. Inside Papik's small real apartment in soft grey morning daylight, his wide double bed with two rumpled grey pillows against the plain wall, desk and a portion of the window at left exactly as in the first two references. View from Papik's side of the bed: the adult woman Yara from the third and fourth reference sits at the far edge of the bed, already fully dressed in the same grey zip hoodie over black top, dark cargo trousers and white sneakers from the party; her black hair in a messy high bun, small golden hoop earrings and faint freckles, paint-stained fingers as in the reference. She is pulling the zipper of her hoodie up with one hand and glancing toward the viewer with a small amused smile, as if asking him a question. Her face is at the right half of the frame with clear space beside it, the left part shows the morning apartment. No other visible person, no new props, no visible phone, no nudity. {HANDS} {KAWAII7} No text, letters, speech balloons, captions or panel borders.
- shows: Яра сидит на краю кровати, застёгивает серое худи, смотрит на Папика
- yara: 0.71 0.31
- avoid: 0.65 0.14 0.14 0.27; 0.61 0.35 0.10 0.09
- has: cat

### sat_yara_door_e1
- purpose: возвращение к той же двери утром, теперь Яра выходит по своим делам
- gen: edit 06_finale/01_friday/yn_door
- world: irl
- time: morning
- refs: docs/characters/yara/yara-party.png docs/characters/owner/papik-irl-full.png docs/locations/apartment/apartment_morning.webp
- prompt: Edit the FIRST picture into the next morning, preserving EXACTLY the camera, same hallway geometry, left opening into the bedroom, laminate, intercom, coat rack, open front door, and soft painted cold digital manga style. Change the light to soft natural grey morning daylight spilling out of the bedroom opening on the left, the stairwell evenly lit rather than a nighttime orange or blue contrast. Change their poses: Yara in the very same grey hoodie, black cargo trousers, white sneakers and hoop earrings has stepped onto the far side of the open front-door threshold, her body facing out to the corridor but her head turned back toward Papik with a fond little smile and a casual raised hand goodbye. Papik is on the interior side to her left, awake but tired, with the same messy dark undercut, white tank top and dark grey home sweatpants, barefoot, one hand resting at his side, smiling faintly as he sees her off. His silver watch is on the LEFT wrist and thin gold bracelet on RIGHT; keep the inside of the right wrist out of view. Leave the blank wall in the middle and on the left for dialogue. Exactly two people, no other changes to the composition or apartment. {HANDS} {KAWAII7} No text, letters, speech balloons, captions or panel borders.
- shows: Яра вышла за порог и обернулась, Папик провожает её, та же прихожая при утреннем свете
- yara: 0.77 0.33
- papik: 0.65 0.27
- avoid: 0.61 0.21 0.08 0.12; 0.74 0.26 0.06 0.11

### sat_yara_door_e2
Быстрая правка (2026-12-18): Change ONLY what is visible through the OPEN apartment front doorway behind Yara on the right. Replace the stairs and the perpendicular stairwell with a normal flat narrow apartment-building corridor extending laterally along the apartment from left to right, PARALLEL to the apartment's entrance wall and perpendicular to the viewer's line of sight. Its plain pale-grey opposite wall runs horizontally across the entire view through the door, just about 1.5 metres beyond the threshold, with a continuous simple baseboard and a level gray floor. The corridor continues sideways out of the frame on the left and right, not away from the viewer. Any light is soft natural neutral corridor light. No stairs, steps, stairwell, landing, railings, raised floor, ramps, elevation change, tunnel or perspective hallway extending away. Under both her shoes the same continuous flat floor. Preserve everything else exactly pixel for pixel insofar as possible: characters and their faces, expressions, body positions, clothes and gestures, this exact camera angle and composition, open door and frame, door hardware, intercom, coat rack, sleeping room, grey morning light and apartment floor.
- purpose: возвращение к той же двери утром, теперь Яра выходит по своим делам
- world: irl
- time: morning
- shows: Яра вышла за порог и обернулась, Папик провожает её, та же прихожая при утреннем свете
- yara: 0.77 0.33
- papik: 0.65 0.27
- avoid: 0.61 0.21 0.08 0.12; 0.74 0.26 0.06 0.11
- gen: edit sat_yara_door_e1
- refs: docs/locations/apartment/corridor_door_perspective.png docs/locations/apartment/corridor_door_blockout.webp
- prompt: Edit FIRST image. In the RIGHT doorway only, replace the stairs behind the girl with a flat pale yellow wall above a plain grey floor. The SECOND reference is a precise pixel-aligned drawing guide of the required doorway. Read its colored areas: yellow wall, gray floor, ochre strip at their boundary. In the target artwork the far wall/floor dividing line MUST go DIAGONALLY DOWNWARD FROM LEFT TO RIGHT, from the left edge of the opening at approximately y=500 to its right edge at approximately y=550 (image 1264 by 848). The grey floor is BELOW that diagonal. Trace that exact yellow/gray boundary from the guide even in the area to the RIGHT of the woman's hip and leg. It must slope in the same downward-right direction as the doorway threshold directly below. Do not retain or infer the direction of the stairs or the earlier floor-wall seam. There is only one mustard-yellow flat plaster wall visible in the open doorway, and the smooth gray floor below, no wall corner, ceiling line, stairway or hallway leading forward. The accurate 3D apartment rendering in THIRD reference independently confirms this direction. Preserve precisely every pixel outside the opening of the FIRST artwork, and preserve the foreground door leaf and the girl exactly, so the yellow wall and grey flat floor sit naturally BEHIND her in the original anime painting, not covering her. Preserve original lighting and painting style, no lettering or speech bubbles. The side corridor continues along the direction of this wall, out of frame to left and right.

### sat_yara_door_e3
Быстрая правка (2026-12-18): Very small local detail refinement: keep the current yellow wall and grey floor EXACTLY where they are, the straight diagonal boundary between them is already perfectly correct, descending down toward the right. Paint subtle soft realistic plaster texture and warm corridor ambient shading on the yellow wall, and delicate shading/texture on the grey floor, and a narrow simple ochre-gray skirting board exactly along the existing boundary, following its existing descending-right diagonal. Keep its exact location and angle, do not rotate, move, extend or redraw this geometry. The front door, characters, and all other areas remain exactly untouched. No stairs, corners, additional openings or objects.
- purpose: возвращение к той же двери утром, теперь Яра выходит по своим делам
- world: irl
- time: morning
- shows: Яра вышла за порог и обернулась, Папик провожает её, та же прихожая при утреннем свете
- yara: 0.77 0.33
- papik: 0.65 0.27
- avoid: 0.61 0.21 0.08 0.12; 0.74 0.26 0.06 0.11
- gen: edit sat_yara_door_e2
- prompt: {QUICK_EDIT} Very small local detail refinement: keep the current yellow wall and grey floor EXACTLY where they are, the straight diagonal boundary between them is already perfectly correct, descending down toward the right. Paint subtle soft realistic plaster texture and warm corridor ambient shading on the yellow wall, and delicate shading/texture on the grey floor, and a narrow simple ochre-gray skirting board exactly along the existing boundary, following its existing descending-right diagonal. Keep its exact location and angle, do not rotate, move, extend or redraw this geometry. The front door, characters, and all other areas remain exactly untouched. No stairs, corners, additional openings or objects.

### sat_yara_door_e4
Быстрая правка (2026-12-18): Edit a TINY region, the gray floor INSIDE the rectangular open DOORWAY ON THE FAR RIGHT only, visible beyond the metal threshold between the door leaf, Yara's legs and the right vertical jamb. Its entire visible area fits within x=841–1097, y=518–716 in the original 1264×848 image. Fill this SMALL FOUR-SIDED REGION BEYOND the threshold with square pale yellow-green ceramic tiles, muted pastel chartreuse and yellow-green, thin grout lines matching the existing floor plane. All tiles are strictly confined behind the entrance door threshold. Keep the entire dark wood laminate floor that occupies the bottom/foreground of the image, under Papik's bare feet and the near side of Yara's right shoe, fully unchanged in its original dark wood texture and color. The apartment laminate continues uninterrupted from the room and through the foreground entrance hall up to the dark metal threshold; only the small gray region visible through the doorway beyond that threshold becomes tile. The floor-wall boundary, yellow wall, skirting board, door geometry, both people, lighting and everything outside that small region are completely unchanged. Do NOT tile any part of the grey-brown laminate inside the room or in front of the metal threshold. Do not repaint the apartment floor. No new objects or words.
- purpose: возвращение к той же двери утром, теперь Яра выходит по своим делам
- world: irl
- time: morning
- shows: Яра вышла за порог и обернулась, Папик провожает её, та же прихожая при утреннем свете
- yara: 0.77 0.33
- papik: 0.65 0.27
- avoid: 0.61 0.21 0.08 0.12; 0.74 0.26 0.06 0.11
- gen: edit sat_yara_door_e3
- prompt: {QUICK_EDIT} Edit a TINY region, the gray floor INSIDE the rectangular open DOORWAY ON THE FAR RIGHT only, visible beyond the metal threshold between the door leaf, Yara's legs and the right vertical jamb. Its entire visible area fits within x=841–1097, y=518–716 in the original 1264×848 image. Fill this SMALL FOUR-SIDED REGION BEYOND the threshold with square pale yellow-green ceramic tiles, muted pastel chartreuse and yellow-green, thin grout lines matching the existing floor plane. All tiles are strictly confined behind the entrance door threshold. Keep the entire dark wood laminate floor that occupies the bottom/foreground of the image, under Papik's bare feet and the near side of Yara's right shoe, fully unchanged in its original dark wood texture and color. The apartment laminate continues uninterrupted from the room and through the foreground entrance hall up to the dark metal threshold; only the small gray region visible through the doorway beyond that threshold becomes tile. The floor-wall boundary, yellow wall, skirting board, door geometry, both people, lighting and everything outside that small region are completely unchanged. Do NOT tile any part of the grey-brown laminate inside the room or in front of the metal threshold. Do not repaint the apartment floor. No new objects or words.

### sat_yara_door
Вариант 3 утверждён автором 2026-12-18: напрямую из ночного кадра yn_door, с исходным углом открытия двери.
- purpose: возвращение к той же двери утром, теперь Яра выходит по своим делам
- world: irl
- time: morning
- shows: Яра оборачивается к Папику перед выходом, та же прихожая и приоткрытая дверь при утреннем свете; в щели видны жёлтая стена и жёлто-салатовая плитка коридора
- yara: 0.66 0.32
- papik: 0.50 0.29
- avoid: 0.46 0.19 0.08 0.15; 0.62 0.25 0.07 0.13
- gen: edit 06_finale/01_friday/yn_door
- prompt: Edit the supplied single reference image into the following morning. It is the EXACT same hallway and the exact fixed camera shot, a restrained minimal edit of the reference. Keep the entire background as close as possible to the original, down to its original straight lines, proportions, crop, visible bedroom doorway with the original rumpled bedding and headboard, dark laminate boards, pale gray-blue wall, subtle original wall shadows, intercom with its coiled cord, original coat rack and the very same hanging coat. Keep every detail of the entrance door: the exact original doorframe, the beige-gray heavy door leaf, the textured paint, hinges on the left, its centered peephole, latch, lever handle and lock positions. MOST IMPORTANT: the original front door is only slightly ajar, its big door leaf covers nearly all of the doorway and a very narrow stripe of warm light is visible to the right of the leaf and above/below it. Preserve THE EXACT POSITION of all its four original corners and lines, the exact angle and orientation of the door leaf, exactly the same narrow gaps, and all its hardware. Do not rotate or open the door any further; no wide opening, no new view into another room. Inside the very tiny exposed gap the building corridor's wall is muted yellow and the little exposed strip of its floor is light yellow-lime square ceramic tiles. The corridor runs parallel to the entrance wall and the floor stays level, no stairs. Keep the original dark wood laminate on the inside. Change the night lighting to soft overcast cool grey natural morning light coming from the bedroom on the left and warm yellow ambient light through the same narrow door gap; the original contrast of spaces and matte painterly line work remain as in the reference. The morning characters are the exact same two adults at the same scale, original features, hairstyles and silhouette, acting out a quiet goodbye just before she goes. Yara has her same exact grey hoodie, black cargo trousers, white sneakers and little earrings from the first image, her hair up in the same loose high bun. Papik's same face and messy chestnut undercut, now dressed at home in a simple white tank top and dark charcoal sweatpants, barefoot, with the original silver watch on his LEFT wrist and thin gold bracelet on RIGHT. No other people, no added objects, no picture borders or text or speech balloons. Preserve the likenesses and the original fine shading of this very illustration. Keep the original close distance between the pair but they are standing normally, not kissing. Yara by the door, near the right-hand door handle, half turns for a last glance and friendly little wave before leaving, while Papik near the left side of the door, by the intercom, makes room for her to go, a tired half-smile. Preserve the same almost-closed door, same exact handle and lock and wall layout. Their bodies are on the apartment side of the threshold.
