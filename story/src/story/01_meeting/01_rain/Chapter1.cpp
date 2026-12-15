// Chapter 1 «Мокрая киска» (docs/chapters/01-rain.md). The first chapter in her world (v4: no dream): warm candles against the
// cold monitor of the prologue. POV Papik. Four choices, two of them may be remembered (the name, the maid).
#include "Scenes.h"

using namespace kn;

namespace story {

Scene<meeting::rain::Result> chapter1(Ledger& L) {
    music("rain");   // the prologue ends in the rain: the fans already became it
    co_await chapter({ .title = "Глава 1. Мокрая киска", .subtitle = "конец XVIII века. или нет" });
    co_await ch1Dining();

    meeting::rain::Result r;
    r.approach = co_await ch1Bell(L);
    co_await ch1Marble();
    r.lap = co_await ch1Fireplace(L);
    r.name = co_await ch1Name(L);
    co_await ch1Night(r.lap);
    L.add({ .papikSelfCare = +1 });   // 1.6: he falls asleep on the sofa, not at the laptop
    r.maid = co_await ch1Morning(L, r.name);
    co_await ch1Clock();
    co_return r;
}

}   // namespace story

KN_SANDBOX(ch1) {
    story::Ledger L;
    co_await story::chapter1(L);
}
// Kuni was here 😸
