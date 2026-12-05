// STUB. The farewell at Barsuk's Friday (TASK_side_cast_expansion.md, author's decision 3; «Пятница» +6–10 pages): after
// the one-way ticket (Move::TICKET, «Не на два дня») this party is his last with his friends. There is no call to Barsuk on
// the speaker any more: Barsuk learns of the move here, live, and Varya, and whoever came. Barsuk's own fear that everyone
// leaves and there will be no Fridays (docs/characters/barsuk). The epilogue pays it off (Epilogues.cpp, Barsuk::FAREWELL).
// TODO(content): write the farewell into the party itself (Party.cpp with Kuni, c7PartyAlone alone) and drop this page.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/06_finale/01_friday/Images.h"

using namespace kn;

namespace story {

Scene<> c7Farewell([[maybe_unused]] Ledger& L, [[maybe_unused]] const Ch7Result& r) {
    // placeholder page: Barsuk on the balcony of the party, until the farewell is written
    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::friday::balcony_barsuk_irl, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });
    co_await beat();
}

}   // namespace story

KN_SANDBOX(c7_farewell) {
    story::Ledger L;
    co_await story::c7Farewell(L, story::Ch7Result { .move = story::ch7::Move::TICKET });
}
