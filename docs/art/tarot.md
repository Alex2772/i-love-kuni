# Арт: tarot

Картинки: `data/img/tarot/`, сцены: `story/src/story/tarot/`, список id: `story/src/story/tarot/Images.h`.
Формат — `docs/art/README.md`. Собрано из старых доков: `tarot.md`.

Из `tarot.md`:

Три картинки для прототипа. Место — комната Куни (`docs/locations/mansion/`, раздел «Комната Куни»), вечер, свечи.
Текста на картах нет: цифру, имя и ключевые слова рисует движок (`screen()` с `ScreenKind::CARD`). Формат — `docs/art/README.md`.

## Общее

- define STYLE: New panel for the same anime manga. Use the attached images as references and keep exactly their soft painterly anime art style, line work and colour palette. Warm candlelight in a small modest old 18th-century bedroom, deep warm brown shadows, no cold blue light indoors. No text, no letters, no numbers, no logos, no speech bubbles, no frames.
- define KUNI: a petite anime catgirl, long dark navy-blue hair with lighter sky-blue ends, blue cat ears, thin cat whiskers on her cheeks, a small fang, bright blue eyes, black choker with a small golden bell, long blue cat tail
- define MAID: black maid dress with short puff sleeves with a white frill, bare forearms, no cuffs, a black bow, white frilled apron, white frilled maid headband
- define HIM: a slim wiry man about 27, dark chestnut-brown hair with an undercut (shaved left side), longer top swept into a fringe over his right side of the forehead, brown eyes, calm thoughtful face, thin gold chain necklace without pendant, black button-up shirt with the top two buttons open and the sleeves rolled to the elbows, silver steel wristwatch on his LEFT wrist
- define HANDS: anatomically correct hands, exactly five fingers on each hand, no visible veins
- define DESK: The same small writing desk under the night window, the same single candle in a brass holder and the same open wooden card box as in the first image. The card backs are exactly like the third image: deep midnight blue with a gold pattern.
- define HAIR_FIX: Keep the first image exactly as it is: the same style, composition, pose, face, expression, clothes, desk, candle, cards and light. Change only the colour of the girl's hair so it matches the girl in the second and third images exactly: dark navy-blue hair on top and down to the shoulders, gradually turning into lighter sky-blue in the lower part and at the ends, the same hue and the same gradient as on the reference. Her cat ears and tail keep their colour. No text.
- define HAIR_CANON: Keep the first image exactly as it is, pixel for pixel: the same style, composition, pose, face, clothes, ears, tail, desk, candle, cards and light. Change only the colour of the girl's long hair to match the girl in the second image exactly: the hair is dark navy-blue from the top of the head all the way down past the shoulders to the chest; only the last ends of the hair, below the chest, fade softly into a muted sky-blue, exactly like on the second image. No bright cyan, no light blue near the face or the shoulders. Do not change the cat ears or the tail. No text.
- define EDIT_ONE_CANDLE: Keep the image exactly as it is: the same style, composition, the girl, her pose, the desk, the front candle and the cards. Change only this:
- define ILL: A tarot card illustration for the same anime manga. Keep exactly the soft painterly anime art style, line work and colour palette of the first image. Anime catgirls with cat ears, thin cat whiskers on their cheeks and cat tails, 18th-century rococo aristocracy: silk, lace, ruffles, embroidered velvet, powdered elegance. Every figure is fully clothed. Symbolic, a single clear composition readable at a small size, a warm aged parchment tone in the colours. The picture fills the whole frame edge to edge. No border, no frame, no text, no letters, no numbers.

## Из `tarot.md`

### table
- gen: ref, 1216x832
- time: night
- refs: docs/locations/mansion/kuni_room.webp docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png docs/characters/owner/papik-dream-face.png
- prompt: {STYLE} The same small bedroom as in the first image, the small writing desk under the east window, evening, a single candle on the desk. The girl from the second and third images ({KUNI}, {MAID}) sits at the desk on the right side of the frame, leaning on her elbows and smiling mischievously at the viewer, her tail curled. On the desk between her hands lies a wooden-boxed deck of tarot cards, some cards spread face down in a fan, their backs are plain dark blue with no pattern text. On the left stands the man from the fourth image ({HIM}) with his arms crossed, looking sceptically down at the cards with a deadpan face. {HANDS}
- avoid: 0.15 0.08 0.20 0.30; 0.62 0.32 0.18 0.25; 0.45 0.62 0.30 0.20
- kuni: 0.73 0.40
- papik: 0.22 0.22

### table_solo
- gen: edit table
- time: night
- refs: docs/locations/mansion/kuni_room.webp
- prompt: The same panel with the standing man removed (a minimal erase, everything else exactly as it is: the catgirl, the desk, the candle, the cards, the windows, the wardrobe): the left part shows the continuation of the empty room, the warm wooden wall, the tall night window with stars on the left wall, the wooden floor. No people other than the catgirl. No text.
- avoid: 0.62 0.32 0.18 0.25; 0.45 0.62 0.30 0.20
- kuni: 0.73 0.40
- purpose: the same table as `table`, with Papik cut out, for everything she says to the player alone (the reading itself); `table` stays where he is in the frame and speaks (the setup of chapter 2 and his closing lines)

### card_back
- gen: ref, 832x1216
- time: none
- refs: table
- prompt: {STYLE} Flat front view, filling the whole frame: the back of a single tarot card, cropped to the frame edge to edge. Deep midnight-blue background with an ornate symmetrical gold pattern of stars, a crescent moon and a small paw print in the centre, thin gold border. Slight painterly texture, candle-warm highlights. No text, no letters, no numbers.
- needs: table_solo

### card_face
- gen: ref, 832x1216
- refs: card_back
- prompt: {STYLE} Flat front view, filling the whole frame: the face of an EMPTY blank tarot card, cropped edge to edge. An aged cream parchment field with a thin ornate gold border and small gold corner flourishes, a large completely empty cream area in the middle where text will be written, a small gold star ornament at the top centre and a small gold crescent moon at the bottom centre. No picture, no figure, no text, no letters, no numbers.
- screen: 0.14 0.10 0.72 0.80
- needs: table_solo

## Кадры Куни за раскладом

Чтобы сцена не стояла на одной картинке `table_solo`: нижняя панель каждого бита расклада берёт кадр по действию
(тасует → переворачивает карту → думает над картой → наклоняется к игроку → улыбается в конце). На столе нет счётного
ряда карт там, где число карт видно (`turn`: одна карта): игрок выбирает и 1, и 3, и 5 карт.

Волосы Куни после edit'ов уплывают в светлый бирюзовый. Канон (`kuni-face`): тёмно-синие до груди, светлее только самые концы. Поэтому последний шаг цепочки кадра — `HAIR_CANON` целиком через gemini. Не склеивать волосы из edit'а с оригиналом по маске: gemini сдвигает лицо на пару пикселей, на краю маски выходит двоение (ghost).

### shuffle_base
- gen: ref, 1216x832
- refs: table_solo docs/characters/kuni/kuni-maid.png card_back docs/characters/kuni/kuni-face.png
- prompt: {STYLE} {DESK} Medium close-up of the girl from the second and fourth images ({KUNI}, {MAID}) sitting at the desk, shuffling the tarot deck between her hands with an elegant overhand shuffle, eyes half closed in concentration, a tiny smile, ears perked. {HANDS}

### shuffle_clean
- gen: edit shuffle_base
- prompt: {EDIT_ONE_CANDLE} remove the second small candle and its holder on the small table in the background behind the girl, paint the wooden wall and furniture behind it instead. Exactly ONE candle in the whole picture: the big one on the desk in front. No text.

### shuffle_hair1
- gen: edit shuffle_clean
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {HAIR_FIX}

### shuffle
- gen: edit shuffle_hair1
- refs: docs/characters/kuni/kuni-face.png
- prompt: {HAIR_CANON}
- avoid: 0.50 0.05 0.25 0.35; 0.40 0.50 0.25 0.30
- kuni: 0.68 0.22
- time: evening
- needs: table_solo
- purpose: she shuffles before laying the cards («тасую… раскладываю»)

### turn_base
- gen: ref, 1216x832
- refs: table_solo docs/characters/kuni/kuni-maid.png card_back docs/characters/kuni/kuni-face.png
- prompt: {STYLE} The same desk, the same single candle in a brass holder and the same open wooden card box as in the first image; the card back is exactly like the third image: deep midnight blue with a gold pattern. A close-up on the desk: the girl from the second and fourth images ({KUNI}, {MAID}) is turning over ONE single tarot card with her fingertips, the card is half lifted with its back to the viewer, its face still hidden, the rest of the desk around her hand is empty and out of focus, no other cards on the desk, only the candle glow. Her excited face with wide eyes and a slightly open mouth is in the upper right. {HANDS}

### turn_hair1
- gen: edit turn_base
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {HAIR_FIX}

### turn
- gen: edit turn_hair1
- refs: docs/characters/kuni/kuni-face.png
- prompt: {HAIR_CANON}
- avoid: 0.66 0.00 0.34 0.40; 0.38 0.35 0.25 0.40
- kuni: 0.82 0.20
- time: evening
- needs: table_solo
- purpose: the moment a card is turned face up; one card only, the spread can be 1, 3 or 5

### think_base
- gen: ref, 1216x832
- refs: table_solo docs/characters/kuni/kuni-maid.png card_back docs/characters/kuni/kuni-face.png
- prompt: {STYLE} {DESK} The girl from the second and fourth images ({KUNI}, {MAID}) sits at the desk and looks down at three tarot cards laid in a row in front of her, one finger on her chin, thoughtful, ears tilted, tail curling, the candle on the left lighting her face. The cards are seen from the side so their faces are not readable. {HANDS}

### think_hair1
- gen: edit think_base
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {HAIR_FIX}

### think
- gen: edit think_hair1
- refs: docs/characters/kuni/kuni-face.png
- prompt: {HAIR_CANON}
- avoid: 0.40 0.02 0.25 0.35; 0.25 0.70 0.35 0.20
- kuni: 0.50 0.22
- time: evening
- needs: table_solo
- purpose: she thinks over the card she has just read, the box fitted to the question

### lean_base
- gen: ref, 1216x832
- refs: table_solo docs/characters/kuni/kuni-maid.png card_back docs/characters/kuni/kuni-face.png
- prompt: {STYLE} {DESK} The girl from the second and fourth images ({KUNI}, {MAID}) leans over the desk towards the viewer, chin resting on her folded hands, a mysterious knowing smile, the candle flame below lighting her face from beneath, deep shadows, a row of face-down tarot cards in front of her. {HANDS}

### lean_hair1
- gen: edit lean_base
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {HAIR_FIX}

### lean
- gen: edit lean_hair1
- refs: docs/characters/kuni/kuni-face.png
- prompt: {HAIR_CANON}
- avoid: 0.33 0.05 0.32 0.42; 0.42 0.42 0.16 0.18
- kuni: 0.47 0.25
- time: evening
- needs: table_solo
- purpose: she talks to the player directly (the rules of the question, the major arcana)

### smile_base
- gen: ref, 1216x832
- refs: table_solo docs/characters/kuni/kuni-maid.png card_back docs/characters/kuni/kuni-face.png
- prompt: {STYLE} {DESK} The girl from the second and fourth images ({KUNI}, {MAID}) sits at the desk with a warm soft gentle smile, eyes closed happily, holding one tarot card with its back to the viewer against her cheek, other cards lie in a row on the desk, the candle on the left. {HANDS}

### smile_clean
- gen: edit smile_base
- prompt: {EDIT_ONE_CANDLE} remove the second small candle on the small table in the background on the right behind the girl, paint the wooden wall behind it instead. Exactly ONE candle in the whole picture: the one on the desk. No text.

### smile
- gen: edit smile_clean
- refs: docs/characters/kuni/kuni-maid.png docs/characters/kuni/kuni-face.png
- prompt: {HAIR_FIX}
- avoid: 0.55 0.10 0.25 0.35
- kuni: 0.68 0.28
- time: evening
- needs: table_solo
- purpose: the end of a reading («это не приговор, это зеркало»)

## Карты

У каждой из 22 карт своя лицевая сторона. Рамка у всех одна и та же по построению: gemini рисует только
иллюстрацию (`ill_<карта>`, вспомогательная, `art/base/tarot/`), а `tools/art/tarot_card.py` вписывает её в окно пустой
`card_face` (края растворяются в пергаменте). Поэтому `card_<карта>` — `frozen`: после новой `ill_*` пересобрать
скриптом и `--adopt`. Номер (над окном, под звездой) и имя (под окном, над луной) рисует движок и переворачивает
вместе с картой; ключевые слова — на бумаге под картой, всегда прямо (`drawCardCaption`).

Стиль: кошкодевочки (уши, тонкие усы, хвосты), аристократия рококо, у каждой карты своя героиня (не Куня).

### ill_fool
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} The Fool: a carefree young aristocratic catgirl with short ginger hair in a light travelling cloak over a lace blouse and an embroidered waistcoat, a small bundle on a stick over her shoulder and a white rose in her hand, steps happily towards the edge of a high cliff looking up at the sky, a small white kitten jumps at her feet, mountains and a bright pale sky behind.

### card_fool
- gen: edit ill_fool
- time: none
- prompt: composite of ill_fool into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_magician
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} The Magician: a confident aristocratic catgirl with short black hair in a crimson brocade frock coat over a white lace jabot stands behind a small table, her right hand raises a glowing wand to the sky, her left hand points to the ground, on the table lie a golden cup, a sword, a golden coin with a star and a wooden wand, a golden infinity loop floats above her head, red roses and white lilies around.

### card_magician
- gen: edit ill_magician
- time: none
- prompt: composite of ill_magician into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_priestess
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} The High Priestess: a serene mysterious catgirl with long black hair under a soft white veil, in flowing blue and white silk robes, sits between a black pillar and a white pillar, a rolled scroll in her lap, a crescent moon at her feet, a curtain embroidered with pomegranates behind her, night blue tones.

### card_priestess
- gen: edit ill_priestess
- time: none
- prompt: composite of ill_priestess into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_empress
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} The Empress: a gracious gentle catgirl with long wavy golden-brown hair and a crown of twelve little stars, in a flowing cream gown embroidered with pomegranates, reclines on soft cushions in a golden wheat field, a forest and a small waterfall behind her, warm and lush.

### card_empress
- gen: edit ill_empress
- time: none
- prompt: composite of ill_empress into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_emperor
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} The Emperor: a stern regal catgirl with short silver hair in steel armour under a red ermine-trimmed mantle sits on a massive stone throne carved with ram heads, holding a golden sceptre and an orb, barren red mountains behind her.

### card_emperor
- gen: edit ill_emperor
- time: none
- prompt: composite of ill_emperor into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_hierophant
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} The Hierophant: a dignified catgirl headmistress in scarlet and gold robes and a tall golden crown sits between two grey stone pillars, raising her right hand in a blessing, a golden triple-cross staff in her left hand, two crossed golden keys at her feet, two young catgirl pupils kneel before her.

### card_hierophant
- gen: edit ill_hierophant
- time: none
- prompt: composite of ill_hierophant into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_lovers
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} The Lovers: a young aristocratic catgirl in a pale pink rococo gown and a cat-eared young gentleman in a blue silk coat stand in a blooming garden reaching their hands towards each other, between them a fruit tree, above them in the clouds a radiant winged figure with spread arms, a bright sun.

### card_lovers
- gen: edit ill_lovers
- time: none
- prompt: composite of ill_lovers into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_chariot
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} The Chariot: a determined catgirl with a ponytail in polished silver armour and a laurel crown stands in a stone chariot under a starry blue canopy, holding a wand, the chariot is drawn by a black and a white sphinx with cat ears, a walled city behind her.

### card_chariot
- gen: edit ill_chariot
- time: none
- prompt: composite of ill_chariot into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_strength
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} Strength: a gentle catgirl with long rose-pink hair in a simple white silk dress with a garland of red roses calmly and tenderly closes the jaws of a big golden lion with her hands, the lion is docile, a golden infinity loop above her head, a green meadow and blue mountains.

### card_strength
- gen: edit ill_strength
- time: none
- prompt: composite of ill_strength into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_hermit
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} The Hermit: a quiet elegant catgirl with long silver-grey hair in a deep grey hooded velvet cloak with gold embroidery stands alone on a snowy mountain peak at night, holding up a brass lantern with a glowing six-pointed star inside, a long staff in her other hand, eyes lowered, calm, a dark blue starry sky.

### card_hermit
- gen: edit ill_hermit
- time: none
- prompt: composite of ill_hermit into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_wheel
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} Wheel of Fortune: a huge ornate golden wheel with abstract symbols (no letters) turning among the clouds in a blue sky, a little cheerful catgirl in a frilly dress clings to its rim riding it upwards, a sphinx with a sword sits on top, a golden snake slides down its side, four small winged creatures with books in the clouds in the four corners.

### card_wheel
- gen: edit ill_wheel
- time: none
- prompt: composite of ill_wheel into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_justice
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} Justice: a calm fair catgirl with straight dark-red hair in a red robe with a green cape and a small golden crown sits on a throne between two grey pillars, an upright sword in her right hand and balanced golden scales in her left hand, a purple curtain behind her.

### card_justice
- gen: edit ill_justice
- time: none
- prompt: composite of ill_justice into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_hanged
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} The Hanged One: a serene catgirl with long pale lavender hair hangs upside down by one ankle from the beam of a living wooden T-shaped tree, the other leg bent behind the knee, hands behind her back, her face calm with a soft golden halo, her hair and tail hang down, she wears a blue velvet doublet, breeches and red stockings, fully dressed.

### card_hanged
- gen: edit ill_hanged
- time: none
- prompt: composite of ill_hanged into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_death
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} Death: a pale ghostly catgirl knight with long white hair in black armour rides a white horse slowly, holding a black banner with a large white rose, a fallen golden crown on the ground, a sunrise between two distant towers, solemn but not gory, no skulls, no blood.

### card_death
- gen: edit ill_death
- time: none
- prompt: composite of ill_death into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_temperance
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} Temperance: a winged angelic catgirl with long auburn hair in a white robe with a golden triangle on her chest stands with one foot in a pool and one on the shore, pouring a stream of water between two golden cups, yellow irises by the water, a path leading to a glowing crown over the mountains.

### card_temperance
- gen: edit ill_temperance
- time: none
- prompt: composite of ill_temperance into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_devil
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} The Devil: a mischievous horned devil catgirl with black curly hair, small black horns and black bat wings in a dark burgundy velvet gown sits on a black stone pedestal holding a torch, below her two small cat-eared figures in plain clothes stand loosely chained to the pedestal, the chains are slack and could be slipped off, a dark smoky background, playful rather than scary.

### card_devil
- gen: edit ill_devil
- time: none
- prompt: composite of ill_devil into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_tower
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} The Tower: a tall grey stone tower on a craggy peak is struck by a bolt of lightning at night, its golden crown roof blasted off, flames burst from its windows, two aristocratic catgirls in rococo gowns fall through the air with their skirts and tails fluttering, dramatic dark sky.

### card_tower
- gen: edit ill_tower
- time: none
- prompt: composite of ill_tower into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_star
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} The Star: a gentle catgirl with long silver-blue hair in a light flowing white gown kneels at the edge of a clear pool at night, pouring water from two jugs, one into the pool and one onto the grass, above her one large shining eight-pointed golden star and seven small white stars, a small bird on a tree behind, calm and hopeful.

### card_star
- gen: edit ill_star
- time: none
- prompt: composite of ill_star into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_moon
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} The Moon: a large pale full moon with a sleeping face over a misty landscape at night, a winding path between two stone towers leads to distant mountains, a cat and a wolf howl at the moon on either side of the path, a crayfish crawls out of a pool in the foreground, a small catgirl in a dark cloak with a lantern stands on the path looking up uneasily.

### card_moon
- gen: edit ill_moon
- time: none
- prompt: composite of ill_moon into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_sun
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} The Sun: a joyful little aristocratic catgirl with blonde curls in a white lace dress with a red sash rides a white horse, arms open wide, under a huge radiant smiling-faced golden sun, tall sunflowers behind a low garden wall, a clear warm sky.

### card_sun
- gen: edit ill_sun
- time: none
- prompt: composite of ill_sun into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_judgement
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} Judgement: a winged angelic catgirl with flowing golden hair blows a long golden trumpet with a small white banner with a red cross from the clouds, below her catgirls in pale robes rise from the misty sea with their arms raised joyfully towards the sky, snowy mountains behind.

### card_judgement
- gen: edit ill_judgement
- time: none
- prompt: composite of ill_judgement into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

### ill_world
- gen: ref, 928x1152
- refs: table_solo docs/characters/kuni/kuni-face.png
- prompt: {ILL} The World: a joyful dancing catgirl with long flowing dark-green hair wrapped in a violet silk sash dances inside a large laurel wreath tied with red ribbons, holding a small golden wand in each hand, in the four corners in the clouds an angel, an eagle, a bull and a lion, a blue sky.

### card_world
- gen: edit ill_world
- time: none
- prompt: composite of ill_world into the window of card_face (tools/art/tarot_card.py)
- frozen: composed by tools/art/tarot_card.py, not by a model
- screen: 0.11 0.12 0.78 0.77

## Крупные планы (story/tests/art/ArtDensityTest.cpp)

Куски общих планов, перерисованные в 1K `gen: closeup`: панель с большим zoom показывала пиксели.

### table_close
Крупный план `table` для tarot/Play.cpp:335: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup table 0.0223 0.0168 0.4628 0.5072
- time: night
- avoid: 0.276 0.125 0.432 0.591
- papik: 0.427 0.401
- prompt: the same as the first image.

### table_solo_close
Крупный план `table_solo` для tarot/Play.cpp:43: zoom общего плана был мозаикой (story/tests/art/ArtDensityTest.cpp).
- gen: closeup table_solo 0.2850 0.5525 0.3797 0.4162
- time: night
- avoid: 0.882 0.000 0.118 0.042; 0.435 0.162 0.565 0.481
- prompt: the same as the first image.
