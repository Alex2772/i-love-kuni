# story/tests

The tests of the story (`kn_story`): one `Tests` binary with engine/tests, built by `aui_enable_tests` from every
`*.cpp` under this folder, subfolders included. Run them all:

```sh
cmake --build build --target i_love_kuni Tests kn_packs
./build/bin/Tests --gtest_brief=1
```

`infra/TestMain.cpp` spreads the tests over processes by name; the folders below do not matter to it. Helpers are
included by their path from here: `#include "infra/SharedWalk.h"` (story/CMakeLists.txt adds this folder to the
include path).

| folder | what lives there |
|---|---|
| `mechanics/` | the ledger and the rules of the game: thresholds and the romance ladder, endings, choices, the clickers, POV, «Помнишь?», tarot, achievements |
| `balance/` | the game's balance in numbers: `GameBalanceTest` (shares of outcomes over random players, saved routes), the route search, the playthrough bench |
| `story/` | facts of particular scenes and chapters: the prologue, the airbrush, the side cast, closed holes, «На краю контекста» (`Edge*Test.cpp`), the epilogues, the story tree, the credits |
| `layout/` | how a page is laid out: bubble order and crowding, whose line or tail it is (`OwnerTest.cpp`), page fill, SFX, VN text box, every click shows something |
| `art/` | art against text and canon: continuity (`ArtContinuity*Test.cpp`), density, the bed, Irina's look, the phone model, pink twins, audio files |
| `text/` | the words: the English table, the text lint, quoted messages, chat screens, questions, the phone clock |
| `reports/` | reports that fail nothing (`MangaLanguageReport`, run with `KN_MANGA_REPORT`) |
| `infra/` | the machinery: `TestMain`, the shared walk of the story (`SharedWalk`), the base walk tests (`StoryTest`), the author-checked panels guard, the debt reader |
| `debt/` | debt files: the known cases a check still lets pass |

A file of several checks (`layout/OwnerTest.cpp`, `layout/SfxTest.cpp`, `story/EpilogueTest.cpp`…) is split into
`// ==== section: <Name> ====` parts, each in its own namespace with its own helpers; the test names are those of the
files they came from. `infra/CheckedByAuthorTest.cpp` judges such a file section by section.

## Debt files

`debt/<name>.txt`, read only through `infra/Debt.h` (`debts::entries("<name>.txt")`): one known case per line, `#`
comments. They only shrink: fix a case, delete its line. A missing file is no debt, so a paid-off file is deleted, not
left empty. A new check starts at zero debt; what a line says (`file:line`, `<file> <count>`, an id) is in the comment
of its test. `debt/dominated_options_whitelist.txt` is not a debt: the options that are dominated on purpose.

## GameBalance

`balance/GameBalanceTest.cpp` runs with the suite (`GameBalance.*`): a Monte Carlo sample of random players at 10 and
50 clicks a second, the same seeds every run, shares with their 95% Wilson interval, and saved routes
(`balance/GameBalanceRoutes.h`) replayed as proofs, and players aimed at a route who stray from it now and then (`aimed()`:
the 3x, which random players never assemble). A chart next to a tile shows the tile's population, blue = the tile's
outcome (the rule at the top of `balance/BalanceReport.h`); a zero tile says why it is zero. Every run writes `out/game_balance.html`, a section per test with
its shares, histograms and routes: each test leaves its fragment in `out/game_balance/`, the page is assembled from all
of them in declaration order, so a filtered run or the split over processes keeps the other sections
(`BalanceReportTest`). A route that stops replaying is found again by `KN_BALANCE_SEARCH=<name>`
(`balance/GameBalanceSearch.cpp`, skipped without it); `KN_BENCH=<playthroughs>` runs the playthrough bench (`balance/PlaythroughBench.cpp`).
