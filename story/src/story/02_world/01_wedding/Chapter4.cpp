// Chapter 5 «Мэй» (docs/chapters/04-mei.md), POV Papik: compliments, jealousy, ends on Kuni's «я с тобой» (to the sister).
// Chapter 6 «Мастерская»: the morning choice, then Irina, Yara, the bumps (or a day at home), ends with «Ахуенная ты
// тянка. жаль не настоящая» by the fire. Every scene applies
// its own choices (pick()); here they are collected.
#include "Scenes.h"

using namespace kn;

namespace story {

Scene<world::wedding::Result> chapter4(Ledger& L, const meeting::list::Result& ch2, const meeting::chats::Result& ch3,
                                       const meeting::interlude2::Result& inv2) {
    // no Mei on this route (silenced in ch3): the chapter is named after its jealousy scene, not after her (QA.md #4)
    co_await chapter({ .title = ch3.meiBlocked() ? "Глава 5. Свадьба" : "Глава 5. Мэй" });
    world::wedding::Result r;
    r.mei = co_await ch4Mei(L, ch3);
    r.onlyOption = co_await ch4Wedding(L, ch3, inv2, r.mei);
    r.nikaCall = co_await ch4NikaCall(L, ch3);
    co_await ch4Sister();   // the Mei day ends on «я с тобой»: the trip to Irina's workshop opens the next chapter

    // chapter 5 lives here too: one world::wedding::Result, the scenes and their choices stay in ch4/ (author: the workshop trip is a
    // chapter of its own, not one more scene of the Mei day)
    co_await chapter({ .title = "Глава 6. Мастерская", .subtitle = "к сестре" });
    // a typical morning and his choice: go, or stay home (then the airbrush is gone from the story, world::wedding::Result.workshop)
    r.airbrush = co_await ch4Morning(L);
    if (auto* go = std::get_if<world::workshop::AirbrushGo>(&r.airbrush)) {
        co_await ch4Workshop(L);
        go->yara = co_await ch4Yara(L, ch2);
        go->lap = co_await ch4Bumps(L);
    } else {
        co_await ch4HomeDay();
    }
    r.evening = co_await ch4Evening(L, r.workshop());
    r.notReal = co_await ch4NotReal(L);   // at home by the fire either way
    r.note = co_await ch4Note(L, r.nikaCall, r.workshop());
    co_return r;
}

}   // namespace story

KN_SANDBOX(ch4) {
    story::Ledger L;
    co_await story::chapter4(L, story::meeting::list::Result {}, story::meeting::chats::Result {}, story::meeting::interlude2::Result {});
}
