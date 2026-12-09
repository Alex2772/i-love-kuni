// «Глава 14. Пятница» (TASK_side_cast_expansion.md «Календарь», week 2 Friday evening), every route still in the dream:
//   пт вечер — тусич (проводы на маршруте переезда)
// The one choice of the evening before (Friday.cpp), the one party of the playthrough (events/OneParty.cpp), the farewell
// after the one-way ticket (Farewell.cpp), then how Kuni's chats ended (02_her_chats, no card of its own).
#include "story/05_beforeparty/01_invitation/Parts.h"

using namespace kn;

namespace story {

Scene<> chapterFriday(Ledger& L, Ch7Result& r, const Ch3Result& ch3, const Ch5Result& ch5, const Inv2Result& inv2, const Ch6Result& ch6) {
    co_await chapter({ .title = "Глава 14. Пятница" });
    co_await c7Friday(L, r, ch5);

    // 7.10 💬 how Kuni's chats ended (ege only if he heard her)
    for (auto c : { ch7::Chat::PUBERT, ch7::Chat::DELETER, ch7::Chat::SIRENS, ch7::Chat::BLUNDER, ch7::Chat::GPU,
                    ch7::Chat::CRUSH, ch7::Chat::NOWARM, ch7::Chat::CHESS }) {
        r.chats.add(c);
    }
    if (inv2.egeHeard()) r.chats.add(ch7::Chat::EGE);
    co_await c7Chats(L, ch3, inv2, ch6, r.chats);
}

}   // namespace story

KN_SANDBOX(friday) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_PUBLISHED_KUNIS_CODE);   // ch10, the days after the hug
    story::Ch7Result r;
    co_await story::chapterFriday(L, r, story::Ch3Result {}, story::Ch5Result {}, story::Inv2Result {}, story::Ch6Result {});
}

/// The farewell: back from Moscow with the one-way ticket for Saturday.
KN_SANDBOX(friday_farewell) {
    story::Ledger L;
    L.apply(story::ch7::OneWayTicket {});
    L.moments.add(story::Moment::PAPIK_PUBLISHED_KUNIS_CODE);   // ch10, the days after the hug
    story::Ch7Result r { .visit = story::ch7::VisitGo {}, .move = story::ch7::Move::TICKET };
    co_await story::chapterFriday(L, r, story::Ch3Result {}, story::Ch5Result {}, story::Inv2Result {}, story::Ch6Result {});
}
