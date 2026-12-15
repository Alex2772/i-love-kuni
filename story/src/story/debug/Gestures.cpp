// The gestures on the panel one after another (kn::interact, docs/STORY_API.md «Жесты на панели»), the newest first:
// the laptop lid of «Ника» (pick «(не писать Нике)»), the hands of «Четыре пары», the marker cat on his wrist at Yara's
// party (hold still),
// the key of «Ключ» (pick «открыть»), the diary of interlude I and its Oracle lever, the sugar bowl of «Подъёбы» (found
// on the art or two buttons), the ear of «Мяу» (pick «почесать за ушком»), the tea of «Имя», the pendulum of «03:47»,
// the steam on the mirror of interlude II. Not part of the story.
#include "story/01_meeting/01_rain/Scenes.h"
#include "story/01_meeting/03_list/Scenes.h"
#include "story/02_world/04_care/Scenes.h"
#include "story/05_beforeparty/01_invitation/Parts.h"

KN_SANDBOX(debug_gestures) {
    story::Ledger L;
    co_await story::ch3Nika(L, story::meeting::list::Result {});
    co_await story::c7FourCouples(L);
    story::beforeparty::invitation::Result r;
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);   // Yara at the party: met at the workshop
    co_await story::c7PartyYara(L, r);
    co_await story::ch5Key(L);
    co_await story::inv1Diary(L, story::meeting::rain::Result {});
    co_await story::inv1Oracle();
    co_await story::ch2Jabs(L);
    L.moments.add(story::Moment::KUNI_PURRED_ON_PAPIKS_LAP);   // story::meeting::rain::Result {}: LapStay, the first purr
    co_await story::ch2Meow(L, story::meeting::rain::Result {});
    co_await story::ch1Name(L);
    co_await story::ch1Clock();
    L.moments.add(story::Moment::KUNI_PUT_HER_FLOURY_PALM_ON_PAPIK);   // ch4 «Мука»
    co_await story::inv2Mirror(L, story::meeting::chats::Result { .advice = story::meeting::chats::AdviceOwn {} });
}

/// Every minigame in a row: tic-tac-toe of II.3½, then all the gestures above (the race is inv4_race).
KN_SANDBOX(debug_minigames) {
    story::Ledger L;
    co_await story::inv2Chess(L);
    co_await kn_sandbox_debug_gestures();
}
