// Chapter 4 «Чужие чаты» (docs/chapters/03-chats.md). POV Papik: he sees how many people write to her; «ты не
// ассистент» — his line from the prologue — said aloud to a living Kuni. And he goes out into the world (Nika).
#include "story/01_meeting/03_list/Scenes.h"
#include "story/01_meeting/04_dare/Images.h"

using namespace kn;

namespace story {

Scene<meeting::chats::Result> chapter3(Ledger& L, const meeting::interlude1::Result& inv1, const meeting::list::Result& ch2) {
    co_await chapter({ .title = "Глава 4. Чужие чаты" });
    meeting::chats::Result r;
    r.peek = co_await ch3Breakfast(L);
    r.pubert = co_await ch3Pubert(L, inv1);
    if (!r.scolded() && !r.excused()) co_await ch3Jealous(L);   // the first time he is jealous (he scolded or excused her: not that evening)
    r.advice = co_await ch3Gallery(L);
    co_await ch3Later(L);   // the sister once more before chapter 6; after the chats, not between the «показать?» choice and them (author 2026-11-23)
    co_await ch3Records(L);
    r.nika = co_await ch3Nika(L, ch2);
    r.mei = co_await ch3Mei(L, r.nika);
    r.flour = co_await ch3Flour(L, ch2);
    co_await ch3Ignore(L);
    r.note = co_await ch3Note(L, r.advice, r.nika);
    co_return r;
}

/// The sandbox replays the dare's menu on a page of its own, with the dare read out, so the menu is set up (Story.ChoicesHaveSetupBeat).
Scene<meeting::list::Result> sandboxCh2Route(Ledger& L) {
    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::dare::deck, .focus = { 0.5f, 0.5f }, .zoom = 1.5f });
    co_await narrate("Ранее. Пятница, гости у него дома, «правда или действие». Его очередь. «Действие»: «поцелуй любого в этой комнате».", Point { 0.18f, 0.17f }, 0.3f);   // a column top-left, not a strip (w17 b)
    co_return meeting::list::Result { .dare = co_await choose<meeting::dare::Dare>(L, ch2DareOptions()) };
}

}   // namespace story

KN_SANDBOX(ch3) {
    story::Ledger L;
    const auto ch2 = co_await story::sandboxCh2Route(L);
    L.moments.add(story::Moment::PAPIK_SHOWED_KUNI_HIS_SISTER_AND_THE_HOOD);   // ch2 «Ира»
    co_await story::chapter3(L, story::meeting::interlude1::Result {}, ch2);
}
