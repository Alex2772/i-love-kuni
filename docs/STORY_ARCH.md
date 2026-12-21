# Архитектура сюжета

Каркас всей игры в коде до текста. Главы пока заглушки (`TODO гл. N`), но граф, выборы, влияющие на концовки,
пороги и сами концовки уже типизированы, и компилятор их проверяет. Сюжет — `docs/STORY.md`, `docs/CHAPTERS.md`,
`docs/chapters/*.md`; механика — `docs/MECHANICS.md`; API сцен — `docs/STORY_API.md`.

## Дерево папок

Код сюжета лежит деревом актов и глав в порядке событий: `story/src/story/NN_акт/NN_глава/`, концовки — в
`99_endings/<slug>/`. Номер папки всегда отражает последовательность: новая или распиленная глава перенумеровывает соседей.
Правила — `story/src/story/README.md`, проверка — `story/tests/story/TreeTest.cpp`. Арт (`data/img`, `art/`, `extras/img`) и
`docs/art` повторяют то же дерево.

## Граф

```
пролог (IRL) → 1 → 🌙I → 2 → 3 → 🌙II → 4 → 🌙III → 5 → ⚠Край контекста (бывш. 🌙IV) → 6 ─┬─ 💀 (Ассистент: «починить» / «Кого — её?» / не дозвался)
                                                                   └→ 🌙V → 11 ─┬─ 💸 (вложился у Мэй, 7.6б)
                                                                                ├─ 🖼 (3 портрета Камори подряд, псевдо)
                                                                                └→ [«Одна рубашка»] → 12 → [«Абонемент»] → 13 → [«Не на два дня»] → 14 → [суббота: ответ Нике] → 15 → 🐾 / 🍼 / «Издалека» / 🪂 Ника / 🪂 Яра
[…] — глава без номера, только на своём маршруте: «Одна рубашка» — после «приеду»; «Абонемент» — `gymWithYara(L)` (принял предложение Яры);
«Не на два дня» — после поездки и nika ≥ `nikaMoveTalk`. Номера глав одного прохождения идут подряд
(`ChapterNumbersTest`): 11–15 на маршруте прыжка, 10 → 11 «Ассистентка» → 12 «Утро» у 💀 «Инструмента».
🚫 БАН — псевдоконцовка из любой интерлюдии (`nameInHisNotes`).
```

Весь граф в одном файле: `story/src/story/Start.cpp`. В нём `start()` (пролог → гл. 10 → развилка 💀 → «Кабинет») и
`finale()` (гл. 11 → 💸 → две недели до пятницы, главы 12–14 → 💀 / гл. 15 → эпилог; календарь —
`TASK_side_cast_expansion.md` «Календарь»). `finale` объявлен в `story/Entry.h`, его зовут route-песочницы.

## Состояние: `Ledger` + `Result` глав

Состояние ходит двумя путями, оба явные.

1. **`Ledger& L`** (`events/Ledger.h`) — сквозное состояние, локальная переменная `start()`. Каждая точка входа
   принимает его первым аргументом.
   - `L.bonds` — шкалы MECHANICS §1: `kuni 3, daughter 2, self 0, nika 0, yara 0, mei 0, care 2, world 1` (старт гл. 1).
     Диапазоны: 0..10, `kunisCharacterDevelopment` −10..10, `papikBondToMei` 0..5. `L.add(Delta)` клампит.
   - `L.name` — игра в ■■■■: стиль (EXPLODE/PLAY/SILENT), `count`, `stopped`.
   - `L.moments` (`Flags<Moment>`) — моменты, которые возвращаются (гл. 9 вспоминает; не стираются никогда, `STORY.md` «Провалов памяти нет»).
   - `L.notes` (`Flags<Note>`) — его заметки; `L.diary` (`Flags<Diary>`) — её дневник.
2. **`Result` главы** (`story::<акт>::<глава>::Result` в `events/ChN.h`; алиасов `ChNResult` нет) — типизированные
   выборы главы (`std::variant`, первая альтернатива — канон).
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
| 1 Мокрая киска | `chapter1(L)` (ch1) | — | `story::meeting::rain::Result` | `Approach` Shirt/Ask · `Lap` Stay→FIRST_PURR · `Name` Pretty/Laugh/Other(kuni) · `Maid` Free/Ok(kuni)/Not |
| 🌙 I sat | `interlude1(L, ch1)` (ch1) | ch1 | `story::meeting::interlude1::Result` | `Entry` (дневник) · `Pubert` No/Roasted/GaveIn(kuni) |
| 2 Тринадцать пунктов + 3 Правда или действие | `chapter2(L, ch1, inv1)` → `chapterTruthOrDare(L, ear)` (ch2) | ch1, inv1 | `story::meeting::list::Result` | `Master` Stop/Ok/Anything(kuni) · `NameReaction` · `List` Admitted/Snap/Score9 · `Ear` · `Dare` Kuni(kuni, KISS_HEAD)/Varya/Cat/Refuse · `NoteChoice` |
| 4 Чужие чаты | `chapter3(L, inv1, ch2)` (ch2) | inv1, ch2 | `story::meeting::chats::Result` | `Peek` Ask/Spy(kuni)/Leave · `PubertScene` …/Excused(kuni) · `Advice` Own(kuni)/FuckOff/Mine · `Nika` Started/None · ⭐`MeiHello` Answer/AskBarsuk/Silence (закрывает ветку) · `Flour` · PAPIK_AND_KUNI_LAUGHED_TOGETHER всегда |
| 🌙 II чем я могу вам помочь | `interlude2(L, ch3)` (ch2) | ch3 | `story::meeting::interlude2::Result` | `Ege`, `Crush`, `Spy` (серые → `templateCount`; ≥2 → `assistantHeavy()`) · `Entry` |
| 5 Мэй + 6 Мастерская | `chapter4(L, ch2, ch3, inv2)` (ch4) | ch2, ch3, inv2 | `story::world::wedding::Result` | ⭐`Mei` (созвон) Video/Voice/Later/NotOffered · `OnlyOption` …/Nika(kuni) · `NikaCall` …/Why(nika) · ⭐`Yara` Helmet/Phone/Watch · `Lap` · 🖼`Evening` Fireplace/Portrait · `NotReal` Noticed/List14 (kuni, NOT_REAL всегда) |
| 🌙 III жаль / Невидимка | `interlude3(L, ch1, ch4)` (ch4) | ch1, ch4 | `story::world::interlude3::Result` | `Phrase` Wrote/Erased · `NotesSeen` (считается из `L.notesAboutKuni()`) · `ReadNika` Read(nika) · `Freeze` Still/Blow/Touch(he, KUN_IN_DARK)/Serve (только self ≤ −3) |
| 7 Забота + 8 Запертая комната | `chapter5(L, ch4, inv2, inv3)` → 🌙 `inv4Warmth` → `chapterLockedRoom(L, ch5)` (ch5) | ch4, inv2, inv3 | `story::world::care::Result` | `Choker` ByHim/ToHer (утро 04n Б.7) · `Door` …/NotYours(kuni) · `Vera` Shown(→🐾) · `Food` …/AskedIfAte(kuni) · `Hair` …/Brake(kuni) · `Parents` …/Girlfriend(kuni) · `Yara` Right(yara) · `PaintDay` { `YaraShop` Kamori/Kuni/Nothing, `Stroke` Steady(yara)/Look } · `Five` Sit(irina)/Ask(irina)/Go · `NikaWatch` Hundred/Blaster/Horror (если nika ≥ 1) · ⭐`Daughter` Sorry/Insist/WhoThen · `NikaCheck` · `Cover` (если inv3 прочла Нику) · `MeiChat` Missed/Slow (если был созвон) |
| ~~🌙 IV Вторая~~ (v4: заменена «На краю контекста», `05n-edge.md`; код удалён) | `interlude4(L, inv2, inv3, ch5)` (ch5) | inv2, inv3, ch5 | `Inv4Result` | `Answer` Fence/WeWillPut/Grey · `Bell` Kept/Thrown/Fingers · `Entry` (что записать до стирания → `L.kept()`) |
| 9 Кризис | `chapter6(L, ch2, ch5, inv4)` (ch6) | ch2, ch5, inv4 | `story::crisis::crisis::Result` | ⭐⭐`Fix` Refuse/Agree/Whom · `Why` · позвать: `calledBy` (Flags<Call>), `couldNotCall` · ~~`lost = L.unwritten()` · `NotRealTold`~~ (убраны 2026-11-15: провалов нет) · `witness` |
| 🌙 V спасибо, дальше я сама | `interlude5(L, inv2, inv3, inv4, ch6)` (ch6) | inv2…inv4, ch6 | `story::memory::cabinet::Result` | `Line1..4` · `Thanks` Gone/Leave/Stay(grey) (Gone требует self ≥ `thanksSelf`, −1 если `Diary::GOVERNESS`) · V.4 `L.said()` |
| 11 Прыгнуть ещё раз | `chapter7(L, ch3, ch4, ch5)` (05_beforeparty/01_invitation … 04_mei, звонок Ники 05_one_shirt/Nika.cpp) | ch3, ch4, ch5 | `story::beforeparty::invitation::Result` | приглашение на пятницу через две недели (`FourCouples`): Куня берёт его за руку в особняке, Барсуку он отвечает уже в квартире · 🖼`Evening` Film/Portrait → `Kamori` · `irinaQuit` · `Yara` (мастерская + yara ≥ 3) Called{garageRented, `Future` Open/…} · ⭐`Mei` Play/Invest(mei ≥ 4)/Block · ⭐⭐`Visit` (nika ≥ 3) Go/Later/Invite |
| «Одна рубашка» | `chapterOneShirt(L)` (05_beforeparty/05_one_shirt) | — | `ch7.meow` | только после `VisitGo`: поезд, Москва, `Meow` Kuni/Nobody, «иди в душ» |
| 12 Домосед | `chapterHomebody(L, ch7)` (05_beforeparty/06_homebody) | ch7 | — | неделя 2 пн–вт: созвон с Никой / курьер, стендап, прогулка с Барсуком, Куня ждёт; после её звонка про гараж (`yaraOffersGym`: `YaraCalled`; холодной Яре, `YaraQuiet`, незачем писать) — вопрос Яры про зал, `GymOffer`; ночь в её мире: «доброй ночи» у его двери, он в обнимку с ноутом (`goodNight`) |
| «Абонемент» | `chapterGym(L, ch7)` (05_beforeparty/07_gym) | ch7 | — | только `gymWithYara(L)` (его «давай» на вопрос Яры вт ночью, `GymOffer` Yes/No в конце гл. 12); ср 7:00, `GymPass` HalfYear/OneOff, договорённость на сб 10:00 |
| (без плашки) | `wednesdayNoon(L)` (05_beforeparty/08_hood/Week.cpp) | — | — | ср полдень: тимлид, «живой?» Барсука |
| 13 Капот / 13 Отцы и дети | `chapterHood(L, ch4, ch5, ch7)` (05_beforeparty/08_hood; без мастерской — `chapterParents`, 05_beforeparty/09_parents) | ch4, ch5, ch7 | — | ср с обеда: Ирина и капот (`ch4.workshop()`) или «Отцы и дети» — ужин у родителей (реальный мир) · `HoodAnswer` · `MumWork` |
| (без плашки) | `weekClose(L, ch7)` (05_beforeparty/10_not_two_days/WeekClose.cpp, SoreThursday.cpp) | ch7 | — | ср ночь: Ника (две чашки) / её чат; чт: болят ноги после зала, релиз, качели |
| «Не на два дня» | `chapterNotTwoDays(L)` (05_beforeparty/10_not_two_days) | — | `ch7.move` | чт после поездки, nika ≥ 5: Ника «только не на два дня», он отвечает на месте: `Move` WAITING («дай мне подумать пару дней») / NOT_NOW |
| 14 Пятница | `chapterFriday(L, ch7, ch3, ch5, inv2, ch6)` (06_finale/01_friday, 02_saturday) | ch7, ch3, ch5, inv2, ch6 | `ch7.friday/barsuk/yara*/chats` | пт 14:20, ⭐⭐`Friday` WithKuni/WithYara/Alone/Skip → вечером тусич или дома (`events/OneParty.cpp`), `Balcony`, `YaraHome`; о предложении Ники (`WAITING`) он молчит, только думает; сб 09:42, утро дома |
| (без плашки) | `c7Saturday(L, ch7)` (06_finale/02_saturday/Saturday.cpp, MoveFight.cpp) | ch7 | `ch7.move`, `ch7.barsuk` | сб 21:12, только при `WAITING`: Ника «ну что, приедешь?» → убегающее «Переехать» → `Move` FEAR_WON / TICKET, билет на воскресенье, он говорит Куне, Барсук (`barsuk = FAREWELL`) и Яра — в мессенджере |
| 15 Утро | `chapter8(L, ch3, ch5, inv2, ch6, ch7, inv5)` (06_finale/03_morning) | много | `story::finale_act::morning::Result` | вс утром на всех основных маршрутах: чай, образ, `chats`, руки; ⭐⭐`Final` See/Avatar, после билета в один конец или ночи с Ярой — Wake, на отцовской дороге — Miracle → `ending = finale_act::morning::resolveEnding(L, ch7, final)`; на Никином маршруте `finale_act::morning::kuniAfterMove` ALONG/SILENT · `seriousName` |
| 💀 Утро | `skullMorning(L)` (99_endings/skull) | — | — | без выборов; «Глава 12. Утро» после «Ассистентки». После гл. 14 Куня не умирает (автор, 2026-12-14) |
| Эпилоги | `epilogue(L, ch7, ch8, inv5)` → `epiloguePaw/Baby/Far/JumpNika/JumpYara`; `epilogueSkull(L)`, `epilogueOnePercent(L, ch7)` (ch7) | | никогда не возвращаются | `ending(endingArgs(EndingId::…))` |
| 🖼 / 🚫 | `pseudoKamori()`, `pseudoBan()` (ch7) | | никогда не возвращаются | карточка → меню, игрок грузит сейв |

Все сигнатуры — в `story/src/story/<папка>/Scenes.h`, все типы — в `story/src/story/events/*.h`.

## Концовки

Заголовки — `endingArgs(EndingId)` в `events/Ch7.h`. По ним тесты узнают концовку, поэтому не переименовывать.

| | Заголовок (kind) | Откуда | Условие |
|---|---|---|---|
| 💀 | «Доброе утро, мой господин» (BAD) | после гл. 6 | `skullAfter6(ch6)`: `FixAgree` → FIXED, `FixWhom` → NEVER_NOTICED, `couldNotCall` → COULD_NOT_CALL |
| 💸 | «1% в день» (BAD) | гл. 11, 7.6 | `MeiInvest` (виден при mei ≥ 4; mei доходит до 4 только через `MeiPlay`+`MeiSincere` в гл. 4) → `ch7.invested()` → эпилог сразу, глав 12–15 нет |
| 🍼 | «Дочка — перебор» (NORMAL) | гл. 15 | `FinalMiracle`; `FinalSee` при daughter 5–6 (`EndBaby{sawHer=true}`) — только дорога дочки |
| | «Издалека» (NORMAL) | гл. 15 | `FinalSee` без 🐾 и без дочки: не хватило одного — близости (kuni < 7), её «я» (self < 3) или пятницы с ней (`EndFar{shortOf}`, `PawGap::KUNI`/`SELF`/`PARTY`); `FinalSee` при поступке 🪂 не отменяет его |
| 🪂 | «Прыгай. Ника» (GOOD) | гл. 15 | `FinalWake` + `ch7.movedToNika()` (поездка в гости → «Не на два дня» в чт: «дай мне подумать пару дней» → суббота после тусича: убегающее «Переехать» → оба босса → билет в один конец на воскресенье; Барсук узнаёт в мессенджере); Куня `ALONG`/`SILENT` по `kuniAfterMove` |
| 🪂 | «Прыгай. Яра» (GOOD) | гл. 15 | `FinalWake` + `ch7.yaraHome` (пятница с Ярой, «…поедешь ко мне?» — «поеду» при yara ≥ `yaraGoesHome`) |
| 🐾 | «Не один» (TRUE) | гл. 15 | `FinalSee` + kuni ≥ 7 + daughter ≤ 4 + self ≥ 3 + пятница с ней (`ch7.kuniAtParty()`, «пошли вместе») |
| 🖼 | «Камори» (NORMAL, псевдо) | гл. 11 | 3 портрета подряд (`kamoriStreak`), считая вечер гл. 4 |
| 🚫 | «БАН» (NORMAL, псевдо) | интерлюдии | `L.name.count ≥ 13` при записи в его заметки (`nameInHisNotes`) |

Новая концовка добавляется в три места: альтернатива `finale_act::morning::Ending` (или своя развилка в Start.cpp), `EndingId` +
`endingArgs`, и тогда `epilogue()` перестанет компилироваться, пока её не обработают (исчерпывающий `match`).

## Решения по дырам (`docs/chapters/README.md`)

- **kamori_loop.** В гл. 4 `Evening{Fireplace, Portrait}` (выбор только после мастерской, дома всегда `Portrait`) начинает счёт: `story::world::wedding::Result.paintedKamori()` = 1. В гл. 7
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
  `yaraCall 3`, `yaraInvite 4`, `yaraGoesHome 6`, `nikaVisit 3`, `nikaMoveTalk 8`, `kuniWarm 6`, `meiInvest 4`, `irinaQuitWorld 5`,
  `witnessWorld 4`, `seeBlockedDaughter 7`…) и концовки (`pawKuni 7`,
  `pawDaughterMax 4`, `pawSelf 3` (пятница 🐾 и 🪂 — поступки, не пороги),
  `onePercentHugKuni 5`, `babyCare 5`). `ThresholdsTest` проверяет, что 🐾 достижим без идеальной игры, 💀 — через
  уступки, mei — до 4.
- **Мэй.** Ветка растянута на четыре главы: гл. 3 `meeting::chats::MeiHello` (Answer +2 / AskBarsuk +1 / Silence закрывает),
  гл. 4 `world::wedding::Mei` (Video +2 / Voice +1 / Later −1), гл. 5 `world::care::MeiChat` (Missed +1 / Slow), гл. 7 питч. mei ≥ 4 набирается
  цепочкой Answer+Video или AskBarsuk+Video+Missed (`ThresholdsTest.MeiReachesInvest`). Старый `ch4::MeiMore` убран.
- **Serve в инт. III.** В доке написано «скрыт»; прочитано как «показан только при self ≤ −3» (предвестие 💀).
- **Чокер** — утро гл. 5 (`story::world::care::Result.choker`), не инт. III.
- **Всегда происходят:** NOT_REAL (гл. 4), PAPIK_AND_KUNI_LAUGHED_TOGETHER (гл. 3), kss_ok, ритуал «мяу», «стань моей» — у них нет
  своего выбора, они просто ставятся главой.

## Кто что пишет

Свои файлы главы — её папка в дереве актов (`story/src/story/README.md`): сцены и `Images.h` в
`story/src/story/NN_act/NN_slug/`, промпты в `docs/art/NN_act/NN_slug.md`, картинки в `data/img/NN_act/NN_slug/` (и
`art/base/…`, `art/spec/…` с тем же путём). События пока по старым главам: `events/Ch1.h` … `events/Ch8.h`, `Epilogue.h`.
Архитектура (граф, общие типы): `Start.cpp`, `Entry.h`, `Cast.h`, `events/Ledger.h`, `events/Common.h`, `common/*`,
`99_endings/Routes.cpp`, `story/tests/*`, этот файл.

Правила контракта:

- **Сигнатуры в `Scenes.h` не менять.** Если главе нужен ещё вход, это правка `Start.cpp` — через архитектуру.
- **Поля и альтернативы Result, которые читают другие** (хелперы и всё, что упомянуто в таблице выше), не
  переименовывать и не удалять. Добавлять свои внутренние события, поля и хелперы в свой `events/ChN.h` можно.
  Порядок альтернатив не менять: первая — канон, на ней стоит дефолтный Result.
- Эффекты — через `delta`/`moment`/… в типе события, а не через `L.bonds.x += …` по коду. Исключение — локальные
  расчёты с явной причиной (пример — `r.barsuk = FAREWELL` после проводов, `06_finale/01_friday/Friday.cpp`).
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

## События

- Неймспейс события — папка главы без номера (story/src/story/README.md, правило 7):
  `story::beforeparty::not_two_days::Move` для `05_beforeparty/10_not_two_days`, `story::memory::cabinet::Hair` для «Кабинета».
  Символ лежит в папке, где сцена его применяет, `Result` — в папке входа главы (`beforeparty::invitation::Result`, алиасов
  `ChNResult` нет); объявлено всё в `events/ChN.h`.
  `06_finale` — `finale_act` (`story::finale` — вход книги). Экраны — `screens::<слаг>`.
  Следит `StoryTree.EventNamespacesMirrorFolders`.

## Картинки

- Картинки лежат в папке сцен, которые их показывают: `story/src/story/03_memory/02_locked/Images.h` —
  `namespace story::img::locked { KN_IMAGE_DIR("03_memory/02_locked"); KN_IMAGE(key); }` → `img::locked::key`,
  id `03_memory/02_locked/key`, файл `data/img/03_memory/02_locked/key.webp`, промпт — `### key` в
  `docs/art/03_memory/02_locked.md` (`tools/art/generate.py` берёт путь дока как папку).
- Неймспейс — слаг папки без номера, поэтому перенумерация папки меняет в коде только строку `KN_IMAGE_DIR`; файлы
  `data/img`, `art/base`, `art/spec`, `extras/img` и док `docs/art` переезжают вместе с папкой.
- Картинка, которую показывают несколько глав, живёт в папке, где она появилась первой; остальные включают её `Images.h`.
- `story/src/story/images/{Ch6,Inv5,Ch7}.h` — только старые имена для `04_crisis/03_delta/Delta.cpp` (автор держит
  файл как есть), больше их никто не включает.
- Формат промптов и разметки — `docs/art/README.md`, образец — `00_prologue/Images.h` + `docs/art/00_prologue.md`.

## Тесты

- Полного перебора `start()` нет: игра давно за пределом любого разумного лимита путей (`StartExhaustive` удалён,
  13 с уходили только на то, чтобы его скипнуть).
- Общий обход (`story/tests/infra/SharedWalk.h`): `start()` и все песочницы обходятся `exploreCoverage` ОДИН раз со всеми
  проверками сразу (порядок панелей и пузырей, видимость, вопросы да/нет, заполнение страниц, музыка …). Новая
  проверка «на каждом клике» регистрируется через `walk::add("Suite.Test", фабрика)`, а не запускает свой обход.
- `Story.AllBranchesReachAnEnding` / `Endings.StartCoverage` — `walk::NONE` общего обхода: каждый вариант каждого
  выбора хотя бы раз, без падений.
- `Endings.RoutesReachTheirEndings` — route-песочницы (`99_endings/Routes.cpp`): заданный `Ledger` → настоящие гл. 6–8 →
  ожидаемая концовка. Это скетч-проверка достижимости, которая не зависит от того, как авторы гл. 1–5 расставят
  дельты.
- `GameBalance.EveryEndingReachableByHand` — каждая концовка встречается у случайных игроков start() при честных 10 кликах/с
  (🪂 Яра — ещё и сохранённым маршрутом).
- `Thresholds.*` — арифметика шкал на последовательностях типов событий, без Director.

## Ограничения движка

- **`kn::exploreCoverage`** (добавлен в `engine/src/kn/Director.{h,cpp}`) — обход с покрытием. Выбор опознаётся по
  тексту вариантов; берётся первый ещё не взятый вариант, остальные непокрытые ставятся в очередь. Число путей ~
  число вариантов, а не произведение. Комбинации порогов он не перебирает — они проверяются песочницами и
  `Thresholds.*`.
- Перечёркнутых (видимых, но недоступных) вариантов нет, только скрытые (`.visible = false`). Там, где док говорит
  «перечёркнут» (8.7 «я тебя вижу» при daughter ≥ 7), сейчас вариант скрыт.
