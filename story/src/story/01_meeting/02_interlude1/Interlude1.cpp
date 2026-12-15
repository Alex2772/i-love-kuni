// Interlude I «sat» (docs/chapters/01n-sat.md), POV Kuni, the night after ch1's morning. She walks the house, plays with the Oracle,
// writes the first line into the diary, says «нет» to a stranger in the chat, and falls asleep by his sofa.
#include "story/01_meeting/01_rain/Scenes.h"

using namespace kn;

namespace story {

Scene<meeting::interlude1::Result> interlude1(Ledger& L, const meeting::rain::Result& ch1) {
    music("night_kuni");
    co_await chapter({ .title = "🌙 I. sat", .subtitle = "пока он спит", .pov = Pov::KUNI });
    co_await inv1Walk();
    co_await inv1Oracle();
    meeting::interlude1::Result r;
    r.diary = co_await inv1Diary(L, ch1);
    r.pubert = co_await inv1Pubert(L);
    co_await inv1Dawn(r.pubert);
    co_return r;
}

}   // namespace story

KN_SANDBOX(inv1) {
    story::Ledger L;
    co_await story::interlude1(L, story::meeting::rain::Result {});
}
