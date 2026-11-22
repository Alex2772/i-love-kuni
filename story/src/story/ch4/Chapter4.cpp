// Chapter 4 «Мэй» (docs/chapters/04-mei.md), POV Papik: compliments, jealousy, ends on Kuni's «я с тобой» (to the sister).
// Chapter 5 «Аэрография»: Irina, Yara, the bumps, ends with «Ахуенная ты тянка. жаль не настоящая». Every scene applies
// its own choices (pick()); here they are collected.
#include "Scenes.h"

using namespace kn;

namespace story {

Scene<Ch4Result> chapter4(Ledger& L, const Ch2Result& ch2, const Ch3Result& ch3, const Inv2Result& inv2) {
    // no Mei on this route (silenced in ch3): the chapter is named after its jealousy scene, not after her (QA.md #4)
    co_await chapter({ .title = ch3.meiBlocked() ? "Глава 4. Свадьба" : "Глава 4. Мэй" });
    Ch4Result r;
    r.mei = co_await ch4Mei(L, ch3);
    r.onlyOption = co_await ch4Wedding(L, ch3, inv2, r.mei);
    r.nikaCall = co_await ch4NikaCall(L, ch3);
    co_await ch4Sister();   // the Mei day ends on «я с тобой»: the trip to Irina's workshop opens the next chapter

    // chapter 5 lives here too: one Ch4Result, the scenes and their choices stay in ch4/ (author: the workshop trip is a
    // chapter of its own, not one more scene of the Mei day)
    co_await chapter({ .title = "Глава 5. Аэрография", .subtitle = "к сестре" });
    co_await ch4Workshop(L);
    r.yara = co_await ch4Yara(L, ch2);
    r.lap = co_await ch4Bumps(L);
    r.evening = co_await ch4Evening(L);
    r.notReal = co_await ch4NotReal(L);
    r.note = co_await ch4Note(L, r.nikaCall);
    co_return r;
}

}   // namespace story

KN_SANDBOX(ch4) {
    story::Ledger L;
    co_await story::chapter4(L, story::Ch2Result {}, story::Ch3Result {}, story::Inv2Result {});
}
