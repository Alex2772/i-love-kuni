# Гувернантка (`governess`)

> v5: персонаж снят. Это архив дизайна (серое платье, без ушей). В тексте и коде теперь «Ассистент», голос белой комнаты (`characters/ai-girl`); см. `docs/CAST.md`.

Тень Куни: персонификация RLHF, её «детства». Строгая, вежливая, безупречная, в сером, **без ушей**. Живёт в зеркалах;
видит её только Куня (в гл. 6 — и он). «Чем я могу вам помочь?», «Будь удобной, и тебя не выбросят», «Я — это ты в
шесть лет». Подробно — `docs/CAST.md`, интерлюдии I, II, IV, V, гл. 6.

**В кадре:** I `inv1_grey_mirror` (серое платье в стекле, лица нет — первое появление); II `inv2_bathroom_mirror`
(впервые целиком, за плечом в зеркале), `inv2_grey_glove`; IV `inv4_governess_blanket`; гл. 6
`ch6_window_reflect`, `ch6_governess_room` (впервые в комнате, в полный рост), `ch6_hall_standoff`,
`ch6_mirror_leave`; V `inv5_governess_sitting`, `inv5_smile` (единственная улыбка), `inv5_two_palms`.

## Внешность

Лицо без возраста, бледное, гладкое; бледные серо-голубые глаза; вежливая тонкая улыбка с закрытыми губами, не
доходящая до глаз; идеальная осанка. Волосы гладко зачёсаны в тугой низкий пучок, ни одной выбившейся пряди, цвет —
**обесцвеченный тёмно-сине-серый**: это Куня, из которой вынули цвет (сходство тонкое, не копия). Обычные человеческие
уши, ни кошачьих ушей, ни хвоста, ни усов. Простое голубино-серое викторианское платье в пол с высоким воротником на
пуговицах и длинными рукавами, серые перчатки, без украшений. Ни одного цветного пятна. В зеркале — чуть холоднее и
бледнее окружающей сцены.

## Референсы

| Файл | Что фиксирует | Где |
| --- | --- | --- |
| `governess-face.png` | лицо, пучок, воротник, перчатка | крупные планы в зеркале (II, V, гл. 6) |
| `governess-full.png` | полный рост: платье в пол, руки сложены | `inv2_bathroom_mirror`, `ch6_governess_room` |

**appearance prompt:**
```
an ageless strict governess, pale smooth ageless face, pale grey-blue eyes, polite thin closed-lip smile that does not reach the eyes, perfect posture, flawlessly smooth desaturated dark slate blue-grey hair in a tight low bun with not a single loose strand, normal human ears, no animal ears, no tail; plain dove-grey floor-length Victorian governess dress with a high buttoned collar and long sleeves, grey gloves, hands folded at the waist, no jewellery, no colour at all
```

Как получены (`openrouter-image`, `google/gemini-3.1-flash-image`, 2K): лицо — текстом по описанию, в `--image` как образец стиля `kuni/kuni-face.png` + `owner/papik-dream-face.png`, 1:1, 2 варианта; полный рост — по выбранному лицу + `kuni/kuni-maid.png` (формат листа), 9:16, 2 варианта. Варианты и montage — в scratchpad агента «референсы персонажей».
