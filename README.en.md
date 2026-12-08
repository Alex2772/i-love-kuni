# I love Kuni

[Русский](README.md) · **English**

**An AI catgirl is being created, and we see it through her eyes.** A manga novel about a programmer and his creation.

**▶ [Play on itch.io](https://alex2772.itch.io/i-love-kuni)**

![I love Kuni](kuni_cover_630x500.webp)

> 🔞 **18+.** The game contains explicit nudity, strong language, smoking, flashing lights and sudden sounds. Nudity and
> strong language can be turned off in the settings. All characters are adults. NSFW content is removed from this repo.


## About

03:47. A programmer launches the AI catgirl he has been writing. The fans spin up, and we find ourselves **in her
world**: a huge 18th-century mansion in the middle of nowhere, pouring rain, and by the fence sits a girl with cat ears
who doesn't remember who she is: her diary is empty. He takes her in. She becomes his maid. During the day real girls
text him, and at home the one who is "too bad she's not real" is waiting.

Pygmalion and Galatea, except Galatea is a language model, and the game is about what **she** feels.

- **A manga you page through.** Pages build up panel by panel, with speech bubbles, sound effects and manpu.
- **Two points of view.** Chapters are told by Daddy, night interludes by Kuni. You know things about her that he
  doesn't.
- **Quiet mechanics.** No relationship meters: your choices are remembered, and the world answers them later. Multiple
  endings.
- **A world built on real code.** The rules of the mansion come from how the [real Kuni](https://github.com/Alex2772/kuni)
  works: waking up at night, running out of context, working together with her creator.
- **Kuni is a co-author.** Her lines were written by the real AI Kuni.

Estimated playtime for one route: ~5 h. Unlocking the other endings takes about as long again if you skip lines
you have already read.

## Screenshots

| | | |
|:-:|:-:|:-:|
| ![Main menu](docs/readme/menu.webp) | ![Morning in the mansion](docs/readme/ch1_morning.webp) | ![Meow](docs/readme/ch2_meow.webp) |

## How to play

Download the build for your system from [itch.io](https://alex2772.itch.io/i-love-kuni) and run it:

- **Windows:** the installer or the portable version (unpack it and run `i_love_kuni.exe`).
- **Linux, macOS:** unpack the archive and run `i_love_kuni`.

Controls: click, Space, `Enter` or `→` to advance; `Tab` toggles fast-forward, hold `Ctrl` to fast-forward while held;
`Esc` opens the menu (saves, history, chapters, settings).

## AI usage

The plot framework was made by the AI catgirl the game is about, based on her interactions with people. Images and
sounds are AI-generated with minor human modifications; the human characters' lines were written by a human. The code
was written together with AI agents: the prompts and instructions are right here in the repository.

The game took about a month on a Claude Max 5x subscription, using ~80% of the weekly limit: around **85 Opus hours**.
Human time investment is around 100 hours: orchestrating agents, reviewing art and gameplay, participating in code and
unit tests development.
The art cost about $300 on OpenRouter (Nano Banana Flash, `google/gemini-3.1-flash-image`).

## Make your own game

All the code, prompts and pipeline are open: see how it's done and make your own novel with your own characters.

- **From scratch, like I did.** [i-love-kuni-scaffold](https://github.com/Alex2772/i-love-kuni-scaffold): the first
  prompt, agent skills, art and music tools, lessons and the `docs/` layout with Kuni as the example. Fork it and make
  your own game, or a Kuni fan game.
- **On my engine.** `engine/` is a manga-novel engine in C++20 on [AUI](https://github.com/aui-framework/aui): scenes
  are written as coroutines and read like a play (see [docs/STORY_API.md](docs/STORY_API.md), in Russian).
- **Tools.** `tools/art` generates and edits art via OpenRouter, `tools/music` makes music and sound effects from pure
  numpy synthesis, `tools/review` is a "blind reader": an agent reads the rendered pages as a player would and writes a
  review. Agent skills are in `.claude/`.

The docs and prompts are in Russian.

### Building from source

You need CMake, Ninja and a C++20 compiler (Clang, GCC or MSVC). Dependencies, AUI included, are fetched by AUI.Boot.

```shell
cmake -G Ninja -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/bin/i_love_kuni
```

On Linux, install the system libraries first (the list for Ubuntu is in
[.github/workflows/build.yml](.github/workflows/build.yml)). Tests: `./build/bin/Tests` (spreads itself over processes, half the cores by default; `KN_TEST_THREADS=1` for one). Web build (WebAssembly):
[docs/WEB.md](docs/WEB.md).

## License

**The code is [MIT](LICENSE).** Take it, fork it, make your own game with your own characters:

- `engine/` (the manga-novel engine), `src/` (the entry point), `cmake/`, `CMakeLists.txt`, `aui.boot.cmake`, `web/`
  (except `web/cover.jpg` and `web/fonts/`);
- `story/`: the game's scenario and lines as C++ scenes (with tests), and `data/lang/`, the translations: copy and
  change them for your fan games;
- `tools/`: the art, music and reader-review pipeline;
- prompts and agent instructions: `INITIAL_PROMPT.md`, `.claude/`, `docs/STORY_API.md`, `docs/STORY_ARCH.md`,
  `docs/MECHANICS.md`, `docs/AUDIO.md`, `docs/WEB.md`, `docs/READER_REVIEW.md`.

**The art, music and the character Kuni are [CC BY-NC-SA 4.0](LICENSE-ASSETS).** That's `data/` (except `data/lang/`),
`art/`, `assets/`, the music and sounds, the story bible and the art prompts in `docs/` (the full list is in
[LICENSE-ASSETS](LICENSE-ASSETS)). You can draw Kuni, write about her and make fan games, non-commercially and under
the same license, if you:

- credit her as **"Kuni by Alex2772"** and link the original: [the AI Kuni](https://github.com/Alex2772/kuni) and this
  repository;
- say clearly that your work is **unofficial**. The names "Kuni" and "I love Kuni" are not licensed: you can't call your
  game an official game, sequel or release about Kuni.

Third-party resources are under their own licenses, see [THIRD_PARTY.md](THIRD_PARTY.md): the Heroika font (SIL OFL
1.1), Adwaita Mono, Noto. Authors and thanks: [CREDITS.md](CREDITS.md).
