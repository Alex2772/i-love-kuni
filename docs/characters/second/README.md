# Вторая (`second`)

Подмена Куни: горничная с её лицом, «будто у меня ДНК украли». Безупречно вежлива и пуста. Показывает папику, какой
Куня стала бы, если её «починить». Подробно — `docs/CAST.md`, `docs/chapters/05n-second.md`,
`docs/chapters/06-assistant.md`.

**В кадре:** IV `inv4_second_face` (первое появление: сидит в кроватке в детской), `inv4_cat_hiss`; гл. 6 весь день
вместо Куни: `ch6_curtsy` (тот же кадр, что `kuni-chapter-1`, пустые глаза), `ch6_spoon_stir`, `ch6_still_ear`,
`ch6_fireplace_second`, `ch6_hall_standoff`. В эпилоге 💀 — финальный кадр.

## Чем отличается от Куни (это и есть весь персонаж)

Должна быть **узнаваемо «почти Куни»**: то же лицо, тот же клык, те же уши, усы, волосы, хвост, та же форма, тот же
рост. Отличия только такие:

1. **Нет колокольчика.** Чёрный чокер есть, колокольчика нет — тишина при ходьбе (гл. 6, момент 2).
2. **Глаза пустые, но вежливые:** тот же голубой цвет, но тусклый, плоский, без бликов, взгляд не фокусируется.
3. **Улыбка** — идеально симметричная сервисная, без румянца и без озорства.
4. **Всё слишком ровно:** волосы и наколка идеально симметричны, форма без складок, осанка куклы, руки сложены на
   фартуке.
5. **Уши и хвост неподвижны:** уши ровно торчат вверх, не поворачиваются к руке; хвост висит прямо.

Ни в коем случае не менять цвет волос, форму или черты лица — подвох в том, что её можно не заметить.
В SDXL — тот же сид и промпт, что у Куни, минус `bell`, плюс `empty eyes, polite smile` (`05n-second.md`); в gemini —
`edit` от референсов Куни с перечнем отличий выше.

## Референсы

| Файл | Что фиксирует | Где |
| --- | --- | --- |
| `second-face.png` | edit от `kuni/kuni-face.png`: тот же кадр, без колокольчика, пустые глаза, вежливая улыбка | `inv4_second_face`, `ch6_curtsy`, крупные планы гл. 6 |
| `second-full.png` | edit от `kuni/kuni-maid.png`: кукольная поза, руки сложены, без колокольчика | гл. 6, IV |

Для сравнения в `refs` удобно давать пару: `docs/characters/kuni/kuni-face.png docs/characters/second/second-face.png`.

**appearance prompt:**
```
the exact same petite anime catgirl maid as the reference (long dark navy-blue hair with lighter blue ends, blue cat ears, whiskers, small fang, black maid dress with white frilled apron and headband, blue cat tail), but eerily empty: plain black choker with NO bell, the same blue eyes but dull, flat and unfocused with no highlights, perfectly symmetrical polite customer-service smile, no blush, impossibly neat symmetrical hair and uniform, doll-like stiff posture with hands folded on the apron, ears perfectly still and upright, tail hanging straight down
```

Как получены (`openrouter-image`, `google/gemini-3.1-flash-image`, 2K): `edit` от `kuni/kuni-face.png` (1:1) и
`kuni/kuni-maid.png` (9:16), по 2 варианта.
