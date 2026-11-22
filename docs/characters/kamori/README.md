# Камори (`kamori`)

Фантазия: героиня из сетевого тактического шутера, его «крашесса». В особняке висит её портрет, который он рисует снова и
снова (аэрография). Иногда портрет «говорит» его голосом. Дизайн придуман для игры, это не персонаж существующей
игры. Подробно — `docs/CAST.md`, `docs/chapters/09-epilogues.md` («🖼 Камори»).

**В кадре:** только как **портрет** (холст/лист на мольберте, картина на стене) и на экране игры. Ветка «рисовать
портрет» в гл. 4/7 (`kamori_loop`), псевдоконцовка `ep_kamori_portrait`. Ревность «опять с ней играешься?».

## Внешность

22 на вид. Короткие асимметричные пепельно-белые волосы с длинной прядью сбоку, острые янтарные глаза, тонкий шрам
поперёк переносицы, уверенная холодная полуулыбка. Чёрная тактическая куртка с высоким воротом, тактический жилет с
подсумками, тёмно-серые карго с наколенниками, чёрные берцы, чёрные перчатки без пальцев, тёмно-серая гарнитура на одно
ухо. Оружия в кадре нет.

## Референсы

| Файл | Что фиксирует | Где |
| --- | --- | --- |
| `kamori-face.png` | лицо, волосы, шрам, гарнитура — то, что на портрете | портрет в особняке, `ep_kamori_portrait` |
| `kamori-full.png` | полный рост, игровой костюм | экран игры, наброски |

Для портрета: `refs: docs/characters/kamori/kamori-face.png` + «as an unfinished airbrush painting on a canvas».

**appearance prompt:**
```
an original tactical shooter game heroine, a woman of about 22, short asymmetrical ash-white hair with one long side lock, sharp amber eyes, a thin faint scar across the bridge of her nose, cool confident half-smile; black high-collar tactical jacket, tactical vest with pouches, dark grey cargo trousers with knee pads, black combat boots, black fingerless gloves, dark grey headset with a microphone over one ear
```

Как получены (`openrouter-image`, `google/gemini-3.1-flash-image`, 2K): лицо — текстом по описанию, в `--image` как образец стиля `kuni/kuni-face.png` + `owner/papik-dream-face.png`, 1:1, 2 варианта; полный рост — по выбранному лицу + `kuni/kuni-maid.png` (формат листа), 9:16, 2 варианта. Варианты и montage — в scratchpad агента «референсы персонажей».
