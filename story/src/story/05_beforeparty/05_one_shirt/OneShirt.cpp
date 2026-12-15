// «Одна рубашка» (TASK_side_cast_expansion.md «Календарь», author's decision 4): a chapter without a number, only after
// «приеду» (Nika.cpp, the Thursday of chapter 11). From the train there on Friday night of week 1 through the two days in
// Moscow in one shirt to «иди в душ» at home on Monday of week 2 (MoscowVisit.cpp). Who did not go never sees it.
#include "story/05_beforeparty/01_invitation/Parts.h"

using namespace kn;

namespace story {

Scene<beforeparty::one_shirt::Meow> chapterOneShirt(Ledger& L) {
    co_await chapter({ .title = "Одна рубашка" });
    co_return co_await c7MoscowVisit(L);
}

}   // namespace story

KN_SANDBOX(one_shirt) {
    story::Ledger L;
    L.bonds.papikBondToNika = story::Thresholds::nikaVisit;   // she asked him to come
    co_await story::chapterOneShirt(L);
}
