# Барсук (`barsuk`)

Лучший друг Папика. Пятницы: пицца, генерация картинок, игры. Подкалывает без злобы. Женат на Варе. Подробно —
`docs/CAST.md`.

**В кадре:** гл. 2 `ch2_friday_door` (первое появление: с Варей, коробки пиццы), вечер с генерацией и «Правдой или
действием»; гл. 7 `ch7_icebreaker` (его тащат за руку вместо Куни), `ch7_balcony_barsuk`; эпилог `ep_friday_irl`
(косится на ноутбук). В гл. 4/5/7 также переписка и звонки (телефон на экране).

## Внешность

Большой, широкий, чуть полноватый, добрый. Короткие тёмные волосы с **одной седой прядью спереди** (барсучья полоса —
главная примета), короткая густая тёмная борода, широкая ухмылка, глаза щурятся от смеха. Красно-чёрная фланелевая
рубашка нараспашку поверх тёмной футболки, тёмные джинсы, коричневые ботинки. Гладкое золотое обручальное кольцо на
безымянном пальце правой руки.

## Референсы

| Файл | Что фиксирует | Где |
| --- | --- | --- |
| `barsuk-face.png` | лицо, седая прядь, борода, фланель | гл. 2, 7, эпилог |
| `barsuk-full.png` | полный рост, со стопкой пиццы (`ch2_friday_door`) | гл. 2, 7 |

**appearance prompt:**
```
a big broad slightly chubby kind man of about 25, short dark hair with a single grey-white streak at the front like a badger, short full dark beard, cheerful teasing grin with eyes crinkled from laughing; red and black flannel shirt open over a dark t-shirt, dark jeans, brown boots, plain gold wedding ring on his right ring finger
```

Как получены (`openrouter-image`, `google/gemini-3.1-flash-image`, 2K): лицо — текстом по описанию, в `--image` как образец стиля `kuni/kuni-face.png` + `owner/papik-dream-face.png`, 1:1, 2 варианта; полный рост — по выбранному лицу + `kuni/kuni-maid.png` (формат листа), 9:16, 2 варианта. Варианты и montage — в scratchpad агента «референсы персонажей».
