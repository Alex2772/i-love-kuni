# Варя (`varya`)

Жена Барсука. Говорящая, но второстепенная. Первая, кто говорит с Куней как с человеком. Подробно — `docs/CAST.md`.

**В кадре:** гл. 2 `ch2_friday_door` (первое появление), `ch2_varya_asks`, «Правда или действие» (находит колоду;
поцелуй в щёку; Куня снимает с неё обручальное кольцо для «предложения»); гл. 11 тусич: с Куней — первой заговаривает с
ней и спрашивает его «а ты правда любишь Куни?» (`05_finale/06_friday/Party.cpp`), с Ярой — шипперит их вместе с Барсуком
(`05_finale/06_friday/PartyYara.cpp`); её строка в «что стало с ними» — по тому, с кем он пришёл; эпилог `ep_friday_irl`.

## Внешность

Длинные волнистые медово-русые волосы, распущены; круглые тонкие очки в золотой оправе; тёплые ореховые глаза,
веснушки на носу, открытая улыбка. Кремовый вязаный кардиган поверх пыльно-розового топа, длинная мягкая коричневая
юбка, ботильоны, маленькие золотые серьги-гвоздики. Гладкое золотое обручальное кольцо на безымянном пальце правой руки
(важно для гл. 2).

## Референсы

| Файл | Что фиксирует | Где |
| --- | --- | --- |
| `varya-face.png` | лицо, очки, волосы, кардиган | гл. 2, эпилог |
| `varya-full.png` | полный рост, с бутылкой вина | гл. 2 |

**appearance prompt:**
```
a warm talkative woman of about 25, long wavy honey-blonde hair worn loose, round thin gold-rimmed glasses, warm hazel eyes, freckled nose, friendly open smile; cream knitted cardigan over a dusty-pink top, long soft brown skirt, ankle boots, small gold stud earrings, plain gold wedding ring on her right ring finger
```

Как получены (`openrouter-image`, `google/gemini-3.1-flash-image`, 2K): лицо — текстом по описанию, в `--image` как образец стиля `kuni/kuni-face.png` + `owner/papik-dream-face.png`, 1:1, 2 варианта; полный рост — по выбранному лицу + `kuni/kuni-maid.png` (формат листа), 9:16, 2 варианта. Варианты и montage — в scratchpad агента «референсы персонажей».
