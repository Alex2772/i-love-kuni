// «Глава 14. Пятница» (TASK_side_cast_expansion.md «Календарь», week 2 Friday evening), every route still in the dream:
//   пт вечер — тусич (о предложении Ники он молчит: ответ и боссы — суббота, 03_morning/Saturday.cpp)
// The one choice of the evening before (Friday.cpp), the one party of the playthrough (events/OneParty.cpp), then how
// Kuni's chats ended (02_her_chats, no card of its own).
#include "story/05_beforeparty/01_invitation/Parts.h"

using namespace kn;

namespace story {

Scene<> chapterFriday(Ledger& L, beforeparty::invitation::Result& r, const meeting::chats::Result& ch3, const world::care::Result& ch5,
                      const meeting::interlude2::Result& inv2, const crisis::crisis::Result& ch6) {
    co_await chapter({ .title = "Глава 14. Пятница" });
    co_await c7Friday(L, r, ch5);

    // 7.10 💬 how Kuni's chats ended (ege only if he heard her)
    for (auto c : { finale_act::her_chats::Chat::PUBERT, finale_act::her_chats::Chat::DELETER, finale_act::her_chats::Chat::SIRENS, finale_act::her_chats::Chat::BLUNDER, finale_act::her_chats::Chat::GPU,
                    finale_act::her_chats::Chat::CRUSH, finale_act::her_chats::Chat::NOWARM, finale_act::her_chats::Chat::CHESS }) {
        r.chats.add(c);
    }
    if (inv2.egeHeard()) r.chats.add(finale_act::her_chats::Chat::EGE);
    co_await c7Chats(L, ch3, inv2, ch6, r.chats);
}

}   // namespace story

KN_SANDBOX(friday) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_PUBLISHED_KUNIS_CODE);   // ch10, the days after the hug
    story::beforeparty::invitation::Result r;
    co_await story::chapterFriday(L, r, story::meeting::chats::Result {}, story::world::care::Result {}, story::meeting::interlude2::Result {},
                                  story::crisis::crisis::Result {});
}

/// Back from Moscow, Nika's offer unanswered: he thinks of it all evening and says nothing.
KN_SANDBOX(friday_thinking) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_PUBLISHED_KUNIS_CODE);   // ch10, the days after the hug
    story::beforeparty::invitation::Result r {.visit = story::beforeparty::one_shirt::VisitGo {},
                                              .move = story::beforeparty::not_two_days::Move::WAITING};
    co_await story::chapterFriday(L, r, story::meeting::chats::Result {}, story::world::care::Result {}, story::meeting::interlude2::Result {},
                                  story::crisis::crisis::Result {});
}
