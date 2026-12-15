// Chapter 15 «Утро» (docs/chapters/08-morning.md): the rain has stopped, 03:48, the porch, «помнишь?», ■■■■ seriously,
// «кто я» and the final choice. The ending is set by finale_act::morning::resolveEnding. (The fade to white at the page edges
// from the doc isn't available: the engine has no such overlay.)
#include "story/05_beforeparty/01_invitation/Parts.h"

using namespace kn;

namespace story {

Scene<finale_act::morning::Result> chapter8(Ledger& L, const world::care::Result& ch5, const meeting::interlude2::Result& inv2,
                                            const crisis::crisis::Result& ch6, const beforeparty::invitation::Result& ch7,
                                            const memory::cabinet::Result& inv5) {
    using T = Thresholds;
    co_await chapter({ .title = "Глава 15. Утро" });
    finale_act::morning::Result r;
    co_await c8Quiet(L, ch7);
    co_await c8Clock(L);
    co_await c8Porch(L, ch7);
    co_await c8Remember(L, ch5, ch6);
    r.seriousName = L.name.playing() && L.name.style != NameStyle::SILENT && L.name.count >= T::seriousNameCount &&
                    L.bonds.papikBondToKuni >= T::seriousNameKuni;
    co_await c8Name(L, r.seriousName);
    if (ch5.whoThen()) co_await c8WhoAmI(L, inv2);
    r.final = co_await c8Final(L, ch6, ch7);
    r.ending = finale_act::morning::resolveEnding(L, ch7, r.final);
    co_return r;
}

}   // namespace story

KN_SANDBOX(ch8) {
    story::Ledger L;
    L.moments.add(story::Moment::KUNI_ASKED_PAPIK_TO_HOLD_HER_EMPTY_HANDS);   // ch11 «Четыре пары»
    co_await story::chapter8(L, story::world::care::Result {}, story::meeting::interlude2::Result {}, story::crisis::crisis::Result {},
                             story::beforeparty::invitation::Result {}, story::memory::cabinet::Result {});
}
