// The gestures on the panel one after another (kn::interact, docs/STORY_API.md «Жесты на панели»), the newest first:
// the laptop lid of «Ника» (pick «(не писать Нике)»), the stencil of «Мастерская» (Yara), the hands of «Четыре пары»,
// the key of «Ключ» (pick «открыть»), the diary of interlude I and its Oracle lever, the sugar bowl of «Подъёбы» (found
// on the art or two buttons), the ear of «Мяу» (pick «почесать за ушком»), the tea of «Имя», the pendulum of «03:47»,
// the steam on the mirror of interlude II. Not part of the story.
#include "story/ch1/Scenes.h"
#include "story/ch2/Scenes.h"
#include "story/ch5/Scenes.h"
#include "story/ch7/Parts.h"

KN_SANDBOX(debug_gestures) {
    story::Ledger L;
    co_await story::ch3Nika(L, story::Ch2Result {});
    L.bonds.papikBondToYara = 4;
    co_await story::c7Workshop(L, story::Ch4Result { .airbrush = story::ch4::AirbrushGo { .yara = story::ch4::YaraHelmet {} } });
    co_await story::c7FourCouples(L);
    co_await story::ch5Key(L);
    co_await story::inv1Diary(L, story::Ch1Result {});
    co_await story::inv1Oracle();
    co_await story::ch2Jabs(L);
    co_await story::ch2Meow(L, story::Ch1Result {});
    co_await story::ch1Name(L);
    co_await story::ch1Clock(story::ch1::MaidFree {});
    co_await story::inv2Mirror(L, story::Ch3Result { .advice = story::ch3::AdviceOwn {} });
}

/// Every minigame in a row: tic-tac-toe of II.3½, then all the gestures above (the race is inv4_race).
KN_SANDBOX(debug_minigames) {
    story::Ledger L;
    co_await story::inv2Chess(L);
    co_await kn_sandbox_debug_gestures();
}
