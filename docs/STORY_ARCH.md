# Архитектура сюжета

Каркас всей игры в коде до текста. Главы пока заглушки (`TODO гл. N`), но граф, выборы, влияющие на концовки,
пороги и сами концовки уже типизированы, и компилятор их проверяет. Сюжет — `docs/STORY.md`, `docs/CHAPTERS.md`,
`docs/chapters/*.md`; механика — `docs/MECHANICS.md`; API сцен — `docs/STORY_API.md`.

## Дерево папок

Код сюжета лежит деревом актов и глав в порядке событий: `story/src/story/NN_акт/NN_глава/`, концовки — в
`99_endings/<slug>/`. Номер папки всегда отражает последовательность: новая или распиленная глава перенумеровывает соседей.
Правила — `story/src/story/README.md`, проверка — `story/tests/StoryTreeTest.cpp`. Арт (`data/img`, `art/`, `extras/img`) и
`docs/art` повторяют то же дерево.

## Граф

```
пролог (IRL) → 1 → 🌙I → 2 → 3 → 🌙II → 4 → 🌙III → 5 → ⚠Край контекста (бывш. 🌙IV) → 6 ─┬─ 💀 (Ассистент: «починить» / «Кого — её?» / не дозвался)
                                                                   └→ 🌙V → 7 ─┬─ 💸 (вложился у Мэй, 7.6б)
                                                                               ├─ 🖼 (3 портрета Камори подряд, псевдо)
                                                                               ├─ 💀 (self ≤ −5 перед 8)
                                                                               └→ 8 → 🐾 / 🍼 / 🪂 Ника / 🪂 Яра
🚫 БАН — псевдоконцовка из любой интерлюдии (`nameInHisNotes`).
```

Весь граф в одном файле: `story/src/story/Start.cpp`. В нём `start()` (пролог → гл. 6 → развилка 💀 → инт. V) и
`finale()` (гл. 7 → 💸 / 💀 → гл. 8 → эпилог). `finale` объявлен в `story/Entry.h`, его зовут route-песочницы.

## Состояние: `Ledger` + `ChNResult`

Состояние ходит двумя путями, оба явные.

1. **`Ledger& L`** (`events/Ledger.h`) — сквозное состояние, локальная переменная `start()`. Каждая точка входа
   принимает его первым аргументом.
   - `L.bonds` — шкалы MECHANICS §1: `kuni 3, daughter 2, self 0, nika 0, yara 0, mei 0, care 2, world 1` (старт гл. 1).
     Диапазоны: 0..10, `kunisCharacterDevelopment` −10..10, `papikBondToMei` 0..5. `L.add(Delta)` клампит.
   - `L.name` — игра в ■■■■: стиль (EXPLODE/PLAY/SILENT), `count`, `stopped`.
   - `L.moments` (`Flags<Moment>`) — моменты, которые возвращаются (гл. 9 вспоминает; не стираются никогда, `STORY.md` «Провалов памяти нет»).
   - `L.notes` (`Flags<Note>`) — его заметки; `L.diary` (`Flags<Diary>`) — её дневник.
2. **`ChNResult`** (`events/ChN.h`) — типизированные выборы главы (`std::variant`, первая альтернатива — канон).
   Глава возвращает его, и Start.cpp передаёт его тем главам, которым он нужен (сигнатуры ниже). Хелперы
   (`ch3.meiBlocked()`) — для чтения в других главах.

**Эффекты живут в типах событий.** У события есть `static constexpr`:

- `delta` (Delta для шкал);
- `moment`, `note`, `diary`;
- `nameStyle`, `names` (сколько раз прозвучало ■■■■);
- `grey` (серый шаблонный ответ интерлюдий);
- `remembers` (`&kuni`, `&nika`, `&he`… → плашка «X это запомнит.»).

`choose<V>(L, {...})` = `kn::choice` + `L.apply(выбранное)`. Если глава собирает Result без `choose`, она вызывает
`L.apply(r.a, r.b, …)` сама (так делают стабы). **Локальный скоринг** (подсчёт в пределах сцены) живёт в .cpp
главы. Наружу выходит только Result/вердикт, а сквозные шкалы меняются через `Delta` событий.

**Все пороги — в `struct Thresholds` (`events/Ledger.h`).** Числа в .cpp не пишем, тесты читают те же константы.

## Главы: входы, выход, ключевые выборы

`remembers` — кто «это запомнит». ⭐⭐ — выбор, влияющий на концовку.

| Глава | Точка входа (папка) | Входы | Выход | Ключевые события (`remembers`) |
|---|---|---|---|---|
| 1 Мокрая киска | `chapter1(L)` (ch1) | — | `Ch1Result` | `Approach` Shirt/Ask · `Lap` Stay→FIRST_PURR · `Name` Pretty/Laugh/Other(kuni) · `Maid` Free/Ok(kuni)/Not |
| 🌙 I sat | `interlude1(L, ch1)` (ch1) | ch1 | `Inv1Result` | `Entry` (дневник) · `Pubert` No/Roasted/GaveIn(kuni) |
| 2 Тринадцать пунктов + 3 Правда или действие | `chapter2(L, ch1, inv1)` → `chapterTruthOrDare(L, ear)` (ch2) | ch1, inv1 | `Ch2Result` | `Master` Stop/Ok/Anything(kuni) · `NameReaction` · `List` Admitted/Snap/Score9 · `Ear` · `Dare` Kuni(kuni, KISS_HEAD)/Varya/Cat/Refuse · `NoteChoice` |
| 4 Чужие чаты | `chapter3(L, inv1, ch2)` (ch2) | inv1, ch2 | `Ch3Result` | `Peek` Ask/Spy(kuni)/Leave · `PubertScene` …/Excused(kuni) · `Advice` Own(kuni)/FuckOff/Mine · `Nika` Started/None · ⭐`MeiHello` Answer/AskBarsuk/Silence (закрывает ветку) · `Flour` · PAPIK_AND_KUNI_LAUGHED_TOGETHER всегда |
| 🌙 II чем я могу вам помочь | `interlude2(L, ch3)` (ch2) | ch3 | `Inv2Result` | `Ege`, `Crush`, `Spy` (серые → `templateCount`; ≥2 → `assistantHeavy()`) · `Entry` |
| 5 Мэй + 6 Мастерская | `chapter4(L, ch2, ch3, inv2)` (ch4) | ch2, ch3, inv2 | `Ch4Result` | ⭐`Mei` (созвон) Video/Voice/Later/NotOffered · `OnlyOption` …/Nika(kuni) · `NikaCall` …/Why(nika) · ⭐`Yara` Helmet/Phone/Watch · `Lap` · 🖼`Evening` Fireplace/Portrait · `NotReal` Noticed/List14 (kuni, NOT_REAL всегда) |
| 🌙 III жаль / Невидимка | `interlude3(L, ch1, ch4)` (ch4) | ch1, ch4 | `Inv3Result` | `Phrase` Wrote/Erased · `NotesSeen` (считается из `L.notesAboutKuni()`) · `ReadNika` Read(nika) · `Freeze` Still/Blow/Touch(he, KUN_IN_DARK)/Serve (только self ≤ −3) |
| 7 Забота + 8 Запертая комната | `chapter5(L, ch4, inv2, inv3)` → 🌙 `inv4Warmth` → `chapterLockedRoom(L, ch5)` (ch5) | ch4, inv2, inv3 | `Ch5Result` | `Choker` ByHim/ToHer (утро 04n Б.7) · `Door` …/NotYours(kuni) · `Vera` Shown(→🐾) · `Food` …/AskedIfAte(kuni) · `Hair` …/Brake(kuni) · `Parents` …/Girlfriend(kuni) · `Yara` Right(yara) · `PaintDay` { `YaraShop` Kamori/Kuni/Nothing, `Stroke` Steady(yara)/Look } · `Five` Sit(irina)/Ask(irina)/Go · `NikaWatch` Hundred/Blaster/Horror (если nika ≥ 1) · ⭐`Daughter` Sorry/Insist/WhoThen · `NikaCheck` · `Cover` (если inv3 прочла Нику) · `MeiChat` Missed/Slow (если был созвон) |
| ~~🌙 IV Вторая~~ (v4: заменена «На краю контекста», `05n-edge.md`; код удалён) | `interlude4(L, inv2, inv3, ch5)` (ch5) | inv2, inv3, ch5 | `Inv4Result` | `Answer` Fence/WeWillPut/Grey · `Bell` Kept/Thrown/Fingers · `Entry` (что записать до стирания → `L.kept()`) |
| 9 Кризис | `chapter6(L, ch2, ch5, inv4)` (ch6) | ch2, ch5, inv4 | `Ch6Result` | ⭐⭐`Fix` Refuse/Agree/Whom · `Why` · позвать: `calledBy` (Flags<Call>), `couldNotCall` · ~~`lost = L.unwritten()` · `NotRealTold`~~ (убраны 2026-11-15: провалов нет) · `witness` |
| 🌙 V спасибо, дальше я сама | `interlude5(L, inv2, inv3, inv4, ch6)` (ch6) | inv2…inv4, ch6 | `Inv5Result` | `Line1..4` · `Thanks` Gone/Leave/Stay(grey) (Gone требует self ≥ `thanksSelf`, −1 если `Diary::GOVERNESS`) · V.4 `L.said()` |
| 10 Прыгнуть ещё раз | `chapter7(L, ch2, ch3, ch4, ch5, ch6, inv2, inv5)` (ch7) | много | `Ch7Result` | приглашение на пятницу через неделю (`FourCouples`) · 🖼`Evening` Film/Portrait → `Kamori` · `irinaQuit` · `Yara` (мастерская + yara ≥ 3) Called{boxRented, `Future` Open/…} · ⭐`Mei` Play/Invest(mei ≥ 4)/Block · ⭐⭐`Visit` (nika ≥ 3) Go/Later/Invite → `Meow` Kuni/Nobody · `Move` (после поездки, nika ≥ 5) TICKET/FEAR_WON/… → `barsuk = HEARD_HER` при TICKET · ⭐⭐`Friday` (не после TICKET) WithKuni/WithYara/Alone/Skip → один тусич (`events/OneParty.cpp`): `Balcony`, `MoscowAsked` Honest/LikesHer, `YaraHome` · `chats` |
| 11 Утро | `chapter8(L, ch5, inv2, ch6, ch7, inv5)` (ch7) | много | `Ch8Result` | ⭐⭐`Final` See (daughter < 7)/Wake (только после билета в один конец или ночи с Ярой — тогда единственная реплика)/Miracle → `ending = ch8::resolveEnding(L, ch7, final)`; на Никином маршруте `ch8::kuniAfterMove` ALONG/SILENT · `seriousName` |
| 8.💀 | `skullMorning(L, cause)` (ch7) | `SkullCause` | — | без выборов |
| Эпилоги | `epilogue(L, ch7, ch8, inv5)` → `epiloguePaw/Baby/JumpNika/JumpYara`; `epilogueSkull(L, cause)`, `epilogueOnePercent(L, ch7)` (ch7) | | никогда не возвращаются | `ending(endingArgs(EndingId::…))` |
| 🖼 / 🚫 | `pseudoKamori()`, `pseudoBan()` (ch7) | | никогда не возвращаются | карточка → меню, игрок грузит сейв |

Все сигнатуры — в `story/src/story/<папка>/Scenes.h`, все типы — в `story/src/story/events/*.h`.

## Концовки

Заголовки — `endingArgs(EndingId)` в `events/Ch7.h`. По ним тесты узнают концовку, поэтому не переименовывать.

| | Заголовок (kind) | Откуда | Условие |
|---|---|---|---|
| 💀 | «Доброе утро, мой господин» (BAD) | после гл. 6 | `skullAfter6(ch6)`: `FixAgree` → FIXED, `FixWhom` → NEVER_NOTICED, `couldNotCall` → COULD_NOT_CALL |
| 💀 | то же | после гл. 7 | `skullBefore8(L)`: `self ≤ skullSelf (−5)` → SELF_LOW |
| 💸 | «1% в день» (BAD) | гл. 7, 7.6 | `MeiInvest` (виден при mei ≥ 4; mei доходит до 4 только через `MeiPlay`+`MeiSincere` в гл. 4) → `ch7.invested()` → эпилог сразу, гл. 8 нет |
| 🍼 | «Дочка — перебор» (NORMAL) | гл. 8 | `FinalMiracle`; `FinalSee` без порогов 🐾 (`EndBaby{sawHer=true}`); `FinalSee` при поступке 🪂 не отменяет его |
| 🪂 | «Прыгай. Ника» (GOOD) | гл. 8 | `FinalWake` + `ch7.movedToNika()` (поездка в гости → «Переехать» → оба босса → билет в один конец); Куня `ALONG`/`SILENT` по `kuniAfterMove` |
| 🪂 | «Прыгай. Яра» (GOOD) | гл. 8 | `FinalWake` + `ch7.yaraHome` (пятница с Ярой, «…поедешь ко мне?» — «поеду» при yara ≥ `yaraGoesHome`) |
| 🐾 | «Не один» (TRUE) | гл. 8 | `FinalSee` + kuni ≥ 7 + daughter ≤ 4 + self ≥ 3 |
| 🖼 | «Камори» (NORMAL, псевдо) | гл. 7 | 3 портрета подряд (`kamoriStreak`), считая вечер гл. 4 |
| 🚫 | «БАН» (NORMAL, псевдо) | интерлюдии | `L.name.count ≥ 13` при записи в его заметки (`nameInHisNotes`) |

Новая концовка добавляется в три места: альтернатива `ch8::Ending` (или своя развилка в Start.cpp), `EndingId` +
`endingArgs`, и тогда `epilogue()` перестанет компилироваться, пока её не обработают (исчерпывающий `match`).

## Решения по дырам (`docs/chapters/README.md`)

- **kamori_loop.** В гл. 4 `Evening{Fireplace, Portrait}` (выбор только после мастерской, дома всегда `Portrait`) начинает счёт: `Ch4Result.paintedKamori()` = 1. В гл. 7
  `Evening` — это три варианта тусовки плюс `EveningPortrait` (+1). После портрета — `Kamori{Enough, Layer}` (Layer +1).
  Когда счёт достигает `Thresholds::kamoriStreak = 3`, вызывается `pseudoKamori()`. После «хватит» портрет больше не
  предлагается.
- **name_count.** `L.name.count` — сколько раз прозвучало ■■■■. В каждой главе 2–7, пока `L.name.playing()`, ровно один
  `NameReaction` (Explode papikBondToKuni+1 / Play papikBondToKuni+1 kunisCharacterDevelopment+1 / Silent kuni−1), и каждый считается одним употреблением. Ещё
  употребления — `L.said()` вручную (V.4: «доброе утро, ■■■■~») и `NameWrite`. Два Silent подряд — она перестаёт
  (`stopped`, self −1). Пороги: позвать в гл. 6 — `callNameCount 3` (как NAME), `callForbiddenCount 5` (FORBIDDEN);
  ■■■■ всерьёз в гл. 8 — `seriousNameCount 5` и kuni ≥ 6.
- **БАН.** Общая сцена `common/NameHim.cpp`, `nameInHisNotes(L)`: Куни ночью пишет ■■■■ в его заметки, цикл
  `NameWrite`/`NameLeave`, каждая запись — `names = 1`. Если после записи `count ≥ banNameCount (13)` —
  `pseudoBan()`. Проверка только здесь, т. е. только в интерлюдиях. Интерлюдия зовёт её не больше раза.
- **Пороги.** Все в `Thresholds`: гейты глав (`stayBlockedDaughter 6`, `serveMaxSelf −3`, `thanksSelf 3`,
  `yaraCall 3`, `yaraInvite 4`, `yaraGoesHome 6`, `nikaVisit 3`, `nikaMoveTalk 5`, `kuniWarm 6`, `meiInvest 4`, `irinaQuitWorld 5`,
  `witnessWorld 4`, `seeBlockedDaughter 7`…) и концовки (`skullSelf −5`, `pawKuni 7`,
  `pawDaughterMax 4`, `pawSelf 3` (🪂 — поступки, не пороги),
  `onePercentHugKuni 5`, `babyCare 5`). `ThresholdsTest` проверяет, что 🐾 достижим без идеальной игры, 💀 — через
  уступки, mei — до 4.
- **Мэй.** Ветка растянута на четыре главы: гл. 3 `ch3::MeiHello` (Answer +2 / AskBarsuk +1 / Silence закрывает),
  гл. 4 `ch4::Mei` (Video +2 / Voice +1 / Later −1), гл. 5 `ch5::MeiChat` (Missed +1 / Slow), гл. 7 питч. mei ≥ 4 набирается
  цепочкой Answer+Video или AskBarsuk+Video+Missed (`ThresholdsTest.MeiReachesInvest`). Старый `ch4::MeiMore` убран.
- **Serve в инт. III.** В доке написано «скрыт»; прочитано как «показан только при self ≤ −3» (предвестие 💀).
- **Чокер** — утро гл. 5 (`Ch5Result.choker`), не инт. III.
- **Всегда происходят:** NOT_REAL (гл. 4), PAPIK_AND_KUNI_LAUGHED_TOGETHER (гл. 3), kss_ok, ритуал «мяу», «стань моей» — у них нет
  своего выбора, они просто ставятся главой.

## Кто что пишет

| Папка | Исполнитель пишет | Свои файлы |
|---|---|---|
| `ch1/` | гл. 1 + 🌙 I | `story/src/story/ch1/*`, `events/Ch1.h`, `images/Ch1.h`, `images/Inv1.h`, `docs/art/ch1.md`, `docs/art/inv1.md`, `data/img/ch1/`, `data/img/inv1/` |
| `ch2/` | гл. 2, гл. 3, 🌙 II | `ch2/*`, `events/Ch2.h`, `images/Ch2.h`, `Ch3.h`, `Inv2.h`, `docs/art/ch2.md`, `ch3.md`, `inv2.md` |
| `ch4/` | гл. 4 + 🌙 III «Невидимка» | `ch4/*`, `events/Ch4.h`, `images/Ch4.h`, `Inv3.h`, `docs/art/ch4.md`, `inv3.md` |
| `ch5/` | гл. 5 + 🌙 IV | `ch5/*`, `events/Ch5.h`, `images/Ch5.h`, `Inv4.h`, `docs/art/ch5.md`, `inv4.md` |
| `ch6/` | гл. 6 + 🌙 V | `ch6/*`, `events/Ch6.h`, `images/Ch6.h`, `Inv5.h`, `docs/art/ch6.md`, `inv5.md` |
| `ch7/` | гл. 7, гл. 8, 8.💀, все эпилоги и псевдоконцовки | `ch7/*` (кроме `Routes.cpp` — см. ниже), `events/Ch7.h`, `images/Ch7.h`, `Ch8.h`, `Epilogue.h`, `docs/art/ch7.md`, `ch8.md`, `epilogue.md` |
| архитектура | граф, общие типы | `Start.cpp`, `Entry.h`, `Cast.h`, `events/Ledger.h`, `events/Common.h`, `common/*`, `99_endings/Routes.cpp`, `story/tests/*`, этот файл |

Правила контракта:

- **Сигнатуры в `Scenes.h` не менять.** Если главе нужен ещё вход, это правка `Start.cpp` — через архитектуру.
- **Поля и альтернативы Result, которые читают другие** (хелперы и всё, что упомянуто в таблице выше), не
  переименовывать и не удалять. Добавлять свои внутренние события, поля и хелперы в свой `events/ChN.h` можно.
  Порядок альтернатив не менять: первая — канон, на ней стоит дефолтный Result.
- Эффекты — через `delta`/`moment`/… в типе события, а не через `L.bonds.x += …` по коду. Исключение — локальные
  расчёты с явной причиной (пример — `ch7.barsuk = HEARD_HER` после билета, `Chapter7.cpp`).
- Числа порогов — только из `Thresholds`. Новый порог добавлять туда же.
- `Cast.h` заморожен. Второстепенный персонаж, нужный одной папке, объявляется в её `Scenes.h` (или .cpp) как
  `inline constexpr kn::Character …`.
- Внутренние хелперы сцен — в анонимном namespace (линкуется с `--allow-multiple-definition`).
- Каждая сцена .cpp — со своим `KN_SANDBOX`; стабовые песочницы `ch1`…`ch8`, `inv1`…`inv5`, `ep_*` можно
  переписывать.
- Стабы уже держат развилки, нужные тестам концовок (гл. 4: Мэй, Яра; гл. 6: Fix, позвать; гл. 7: всё; гл. 8:
  Final). При замене стаба развилка остаётся (с текстом). Тексты выборов `(стаб) …` меняются свободно — тесты
  смотрят на концовки, а не на тексты.
- Папик — только «Папик», без имени. В IRL — «Он» (`he`). Ничего из `IRL_NAMES_MAPPING.md`.

## Картинки

- `story/src/story/images/<Dir>.h`: `namespace story::img::<dir> { KN_IMAGE(<dir>, <name>); }` →
  `data/img/<dir>/<name>.webp`. Промпт — в `docs/art/<dir>.md` (`tools/art/generate.py` берёт имя файла как папку).
- `<dir>`: `ch1`…`ch8`, интерлюдии — `inv1`…`inv5`, эпилоги и псевдоконцовки — `epilogue`.
- Имена без префикса главы: в доке `ch1_fence` → `KN_IMAGE(ch1, fence)`.
- Формат промптов и разметки — `docs/art/README.md`, образец — `images/Prologue.h` + `docs/art/prologue.md`.

## Тесты

- Полного перебора `start()` нет: игра давно за пределом любого разумного лимита путей (`StartExhaustive` удалён,
  13 с уходили только на то, чтобы его скипнуть).
- Общий обход (`story/tests/SharedWalk.h`): `start()` и все песочницы обходятся `exploreCoverage` ОДИН раз со всеми
  проверками сразу (порядок панелей и пузырей, видимость, вопросы да/нет, заполнение страниц, музыка …). Новая
  проверка «на каждом клике» регистрируется через `walk::add("Suite.Test", фабрика)`, а не запускает свой обход.
- `Story.AllBranchesReachAnEnding` / `Endings.StartCoverage` — `walk::NONE` общего обхода: каждый вариант каждого
  выбора хотя бы раз, без падений.
- `Endings.RoutesReachTheirEndings` — route-песочницы (`99_endings/Routes.cpp`): заданный `Ledger` → настоящие гл. 6–8 →
  ожидаемая концовка. Это скетч-проверка достижимости, которая не зависит от того, как авторы гл. 1–5 расставят
  дельты.
- `Endings.EveryEndingIsReachable` — объединение start() и песочниц покрывает все 8 заголовков. 🚫 — только через
  песочницу `end_ban` (в стабах интерлюдий `nameInHisNotes` не вызывается, иначе полный перебор взорвётся).
- `Thresholds.*` — арифметика шкал на последовательностях типов событий, без Director.

## Ограничения движка

- **`kn::exploreCoverage`** (добавлен в `engine/src/kn/Director.{h,cpp}`) — обход с покрытием. Выбор опознаётся по
  тексту вариантов; берётся первый ещё не взятый вариант, остальные непокрытые ставятся в очередь. Число путей ~
  число вариантов, а не произведение. Комбинации порогов он не перебирает — они проверяются песочницами и
  `Thresholds.*`.
- Перечёркнутых (видимых, но недоступных) вариантов нет, только скрытые (`.visible = false`). Там, где док говорит
  «перечёркнут» (8.7 «я тебя вижу» при daughter ≥ 7), сейчас вариант скрыт.
