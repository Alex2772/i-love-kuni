# I love Kuni — instructions for agents

*I love Kuni* is a manga-style visual novel (18+) about a programmer and the AI catgirl he is writing; the reader sees
her world through her eyes. C++20 on [AUI](https://github.com/aui-framework/aui), CMake + Ninja (AUI.Boot fetches every
dependency; AUI is pinned by `AUI_VERSION` in `CMakeLists.txt`), native and WebAssembly targets.

The story text, the design docs and the author's feedback are **Russian**; code comments, test names and commit messages
are **English**. There is no script DSL: the story is C++ and is the source of truth for the plot.

## Layout

| Path | What it is |
|---|---|
| `engine/` | The visual-novel engine (`kn_engine`, namespace `kn`), story-agnostic. Scenes talk to it through `<kn/Story.h>`. |
| `story/` | The game (`kn_story`). `src/story/NN_act/NN_chapter/` mirrors the order of events, `Start.cpp` is the whole chapter graph, `events/` the typed choices, `99_endings/` the ending leaves. |
| `story/tests/` | The story tests, one `Tests` binary together with `engine/tests`; its README describes the folders. |
| `src/main.cpp` | The entry point and the CLI flags. |
| `data/` | What ships: `img/` (the same tree as the story), `music/`, `sound/`, `fonts/`, `lang/en.txt`, `stats/catalog.json`. |
| `docs/` | Canon and rules: characters, locations, art specs, mechanics, the authoring API. |
| `art/` | `spec/` — the spec every picture was made from; `base/` — helper images; `blockout/` — Blender room blockouts. |
| `tools/` | `art/` (generation), `music/` (the numpy synth), `review/` (page dumps for a blind-reader review), `lang_fill.py`. |
| `web/`, `cmake/` | The web shell and the CMake helpers (packs, version, page). |
| `.claude/skills/` | The repo's agent skills. **They are not registered as ZCode skills: open the `SKILL.md` and follow it.** |

## Read first

| Before you… | Read |
|---|---|
| write, refactor or review C++ | `cpp-style` (a copy of the user-level skill) |
| touch anything in `story/src` (scenes, panels, bubbles, lines, SFX), or add, split or move a chapter | `mangaka` — always |
| write or change a line of Kuni, or make a plot decision that touches her | `ask_plot_coauthor_kuni` |
| write a line that leans on the past («опять», «помнишь», «я же говорил»), or finish a chapter or a branch | `story-continuity-review` |
| make or change music and sounds | `music`, `docs/AUDIO.md` |
| start, click in or look at the game | `aui-remote` |
| review a chapter as the target reader sees it | `reader-review`, `docs/READER_REVIEW.md` |

The skill names are folders under `.claude/skills/`. The `reader` agent it mentions is Claude Code's: in ZCode spawn a
general-purpose agent that may open only the prompt file and the listed PNGs.

## Build and test

```sh
cmake --build build                                      # build/bin/i_love_kuni
cmake --build build --target i_love_kuni Tests kn_packs
./build/bin/Tests --gtest_brief=1                        # the whole suite, spread over processes (KN_TEST_THREADS=1: one)
./build/bin/Tests --gtest_filter='StoryTree.*'           # one suite or test
```

- `build/` is configured already (Debug, AUI as a subproject). Use it as it is; for a fresh configure copy the flags from
  `build/CMakeCache.txt`. Hot reload, `--edit`, `--dump` and remote debugging exist in Debug builds only.
- `build-release/` and `build-web/` are the author's; every `/build*` is gitignored.
- A Debug build reads `data/` straight from the source tree: a new picture or track needs no pack, only a rerun.
  `KN_PACKS=1` makes it read the zip packs as a Release build does.
- Run a filtered test while you iterate, the whole suite before you report done.
- For changes limited to a single illustration and its panel, check the asset and its integration without running the full suite.

The tests are the story's linter:

- **New Russian text gets a row in `data/lang/en.txt`.** `KN_LANG_WRITE=1 ./build/bin/Tests --gtest_filter='Lang.TableCoversTheStory'`
  rewrites the table (new texts with an empty `en`, the existing translations kept); translate them with
  `tools/lang_fill.py`. Kuni's lines are translated by Kuni. `Lang.EveryLiveEntryIsTranslated` is red until then.
- A changed choice makes `ChoiceCatalogTest` rewrite `data/stats/catalog.json`: it is committed together with the story.
- A new «this must never happen» is a test in `story/tests/`, not a paragraph in a doc. A check on every click joins the
  shared walk with `walk::add("Suite.Test", factory)`; it does not start a walk of its own.
- `story/tests/debt/*.txt` are the known exceptions of a check and only ever shrink: fix a case, delete its line.
- Don't fix or silence a test that is outside the task; the author keeps a few red on purpose.

## Run and look

- `./build/bin/i_love_kuni --play <sandbox>` starts straight in a `KN_SANDBOX`; `--lang en|ru` picks the language.
- `KN_IMG_LOG=1` logs what every picture took to load and what a page waited for its art (normally nothing: the story
  is read one page ahead, `kn/Scout.h`).
- **Always set `KN_SAVE_DIR=<scratch dir>` when you start the game yourself** (aui-remote, `--dump`, scripts). Without it
  the run reads and overwrites the author's real saves.
- aui-remote: the binary is `build/bin/aui-remote`, remote debugging is wired already. `game.sandboxes` lists the
  entry points, `game.jump {"sandbox": …}` goes to one, then `game.advance`, `game.choose`, `game.state`, `game.history`.
- Hot reload (Debug, Linux): with the game running, `cmake --build build -t i_love_kuni` links the rebuilt story objects
  into it and replays the current page.
- `./build/bin/i_love_kuni --dump <dir> [--sandbox <name>] [--choices 0,2,1]` renders every page as a PNG with a JSON
  next to it (`file:line` of each panel). It opens a window and takes a while.
- `tools/review/dump.sh <run> <sandbox[:choices]>…` does the same in a headless mutter (`out/review/<run>/`).
- `--edit` (Debug): drag and resize panels and text boxes; the changes are written into the story sources.
- Web: `docs/WEB.md`. `deploy.sh` publishes to the author's server: run it only when asked.

## Story rules

The rules tests cannot catch, or that are expensive to get wrong:

- **The owner is only «Папик»** (IRL: «Он»), never a first name — not in lines, docs, art specs or commits.
  `IRL_NAMES_MAPPING.md` maps the cast to real people: it is gitignored and is never committed or quoted.
- **Kuni's lines come from the real AI Kuni** (`ask_plot_coauthor_kuni`), not from you; keep her wording. The human
  author writes the human lines and decides the plot: her preference is reported to him, not applied on its own.
- **Text and picture say the same thing.** A line that names an object or an action shows it on the panel, or on an
  earlier one it refers to. Look at the picture, not at the prompt. No text is baked into pictures: screens and phones
  are drawn empty and the engine writes on them.
- **Show, don't narrate.** `narrate` is the last resort; a page reads right-to-left, top-to-bottom (`mangaka`).
- **A line that leans on a past fact needs its seed on every route that reaches it**: a `Moment` declared on the event
  (`story-continuity-review`). The story runs fine while it lies, so no test shows it.
- Fanservice is manga fanservice, not erotica; every character is an adult (`docs/chapters/README.md`).

The code contract (`docs/STORY_ARCH.md`):

- State is `Ledger& L` plus the typed `story::<act>::<chapter>::Result` of each chapter: there are no `ChNResult`
  aliases. Effects live on the event types (`delta`, `moment`, `remembers`) and every threshold in `struct Thresholds`
  (`events/Ledger.h`): no `L.bonds.x += …` in a scene, no hand `moments.add`. Papik's choices never move Kuni's `self`
  (`PovTest`).
- One scene is one `.cpp` (50–200 lines) with its `KN_SANDBOX`. Scene helpers go in an anonymous namespace (`kn_story`
  links with `--allow-multiple-definition`); a lambda passed to `match` returns a scene. The story is deterministic: a
  save is the log of the choices, replayed on load; the only randomness is `roll(n)`.
- Folder numbers are the order of events. A chapter that is added, split or moved renumbers its neighbours and takes
  `data/img/`, `art/base/`, `art/spec/` and `docs/art/` with it (`story/src/story/README.md`, `story/tests/story/TreeTest.cpp`).
  Event namespaces mirror the folders, digits dropped (`story::beforeparty::not_two_days::Move` for `05_beforeparty/10_not_two_days`), and are declared in the historical `events/ChN.h`; screens and pictures are flat by folder slug (`screens::invitation`, `img::not_two_days`). The `ch7`, `ch8` of the comments are historical chapter numbers: those on screen are different.
- Leave alone: the chapter entry signatures other chapters call, the alternatives of a `Result` that others read, and
  the frozen `Cast.h`. `04_crisis/03_delta/Delta.cpp` changes only where a task says so.

## Art

- После смены причёски в «Кабинете» (события `HairKeep` и `HairAskFirst`) любой новый или перерисованный кадр, где видны кончики волос Куни, в том числе на экране телефона, сдаётся парой `<id>` и `<id>_pink`. Укажи `- kuni:` на её лице в обоих описаниях, зарегистрируй оба варианта через `KN_IMAGE` в `Images.h`. В сцене используй основной id: движок сам подставляет `_pink`. Розовый вариант делай из финального основного кадра и сохраняй его композицию и разметку. При замене основного арта обновляй пару вместе. Если волосы действительно скрыты, укажи `- hair: hidden`. Если кадр по замыслу нарисован сразу с розовыми кончиками (его сцена существует только при розовых), пара всё равно нужна: исходный файл становится `<id>_pink` с пометкой `- hair: pink` («нарисован сразу розовым, промпт о цвете может молчать»), а `<id>` — синей базой, перекраской кончиков на месте (`tools/art/pink_tips.py --blue`, `- frozen:`); синюю видят только песочницы и дампы без розового. Перед сдачей проверь обычную и розовую ветки.

- An image id is `<act>/<chapter>/<name>`: `### name` in `docs/art/<act>/<chapter>.md` ↔ `KN_IMAGE(name)` in the
  chapter's `Images.h` ↔ `data/img/<act>/<chapter>/<name>.webp` (+ a `.json` with the layout hints the engine reads) ↔
  `art/spec/<id>.json`.
- `python3 -I tools/art/generate.py --list` is the status, `<id>…` regenerates, `--adopt <id>` accepts a hand-made file,
  `--lint` checks the docs against the story, `--review <id>` prints the self-check sheet.
- Every picture needs `- time:`; one with focus lines needs `- purpose:`. `- shows:`, `- has:` and `- needs:` are what
  `story/tests/art/ArtContinuity*Test.cpp` reads.
- Generation costs money (OpenRouter) and gemini pictures do not reproduce: back a picture up before regenerating it by
  id, and offer the author 3–4 variants to pick from. Only the chosen variant goes into the game.
- For redraws and variants of an existing illustration, use the same model and provider as the source, including Gemini via OpenRouter for Gemini art.
- A picture with a character or a known place is built from the canon references (`docs/characters/*/README.md`,
  `docs/locations/*/README.md`, `docs/props/`), never from scratch.
- `extras/` holds the originals of the censored pictures: gitignored, shipped only to itch.io.
- `docs/art/README.md` still says `data/img` is not in git. It is tracked now.
- Music and sounds are synthesized in `tools/music/render.py` (run through `uv`) and are original; a scene names them
  by id.

## Git

- Work lands on local `master`, no PRs. It is usually far ahead of `origin/master`; the author pushes himself.
  **Push only when asked**: a push to `master` runs CI, a tag cuts the release.
- The working tree normally holds the author's uncommitted work (new art and specs, page dumps). Stage by path, never
  `git add -A` or `git commit -a`, and don't touch files outside the task. The untracked `*_after/` folders at the root
  are page dumps.
- Subject: `<area>: <one English sentence: what changed and why>`, e.g. `parents: …`, `hood: …`, `art: …`, `en: …`.
- CI: a push to `master` or a PR runs the Linux build and the tests only; macOS, Windows, the packages and the release
  draft run on a version tag; clang-tidy and valgrind run on PRs only.

## Docs

| Area | Read |
|---|---|
| Authoring API, page layout, `--dump` | `docs/STORY_API.md` |
| Chapter graph, state, endings, the code contract | `docs/STORY_ARCH.md`, `story/src/story/README.md` |
| Scales, choices, endings, achievements | `docs/MECHANICS.md` |
| World laws, tone, the endings table | `docs/STORY.md` |
| Characters, their arcs, locations, props | `docs/characters/<id>/README.md`, `docs/CAST.md`, `docs/locations/<place>/README.md`, `docs/props/` |
| What happens on which day | `docs/CALENDAR.md` — a scene that says «вчера», «в субботу» or shows a clock is checked against it, and the table is updated in the same change |
| Art format, canon, lessons | `docs/art/README.md` |
| Play statistics | `docs/ANALYTICS.md` |
| Tests | `story/tests/README.md` |
| The author's feedback and decisions | `EDITS.md`: numbered items per playthrough, questions to him and his «Решено автором» answers; the last section is the open ones |
| The plan in work | `TASK_side_cast_expansion.md`; where it and `TASK_game_ending_refactor.md` disagree, it wins |

- `docs/CHAPTERS.md` is only a table of contents, and the detailed scripts of `docs/chapters/` were deleted on purpose
  (`I_HAVE_DELETED_ALL_CHAPTER_DOCS.md`). Where a doc contradicts the code, the code wins: say so in the report instead
  of bending the story to an old doc.
- `PLAN.md` and `INITIAL_PROMPT.md` are how the project started, not its state.
