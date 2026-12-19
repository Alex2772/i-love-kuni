// «Глава 14. Пятница» (TASK_side_cast_expansion.md «Календарь», week 2 Friday):
//   пт вечер — тусич (о предложении Ники он молчит: ответ и боссы — суббота, 02_saturday/Saturday.cpp)
// The afternoon choice (Friday.cpp), the one party of the playthrough, then Saturday morning in his flat.
#include "story/05_beforeparty/01_invitation/Parts.h"

using namespace kn;

namespace story {

Scene<> chapterFriday(Ledger& L, beforeparty::invitation::Result& r, const meeting::chats::Result&, const world::care::Result& ch5,
                      const meeting::interlude2::Result& inv2, const crisis::crisis::Result&) {
    co_await chapter({ .title = "Глава 14. Пятница" });
    co_await c7Friday(L, r, ch5);

    // The archives she will show him in «Утро». Ege only if he heard her.
    for (auto c : { finale_act::morning::Chat::PUBERT, finale_act::morning::Chat::DELETER, finale_act::morning::Chat::SIRENS, finale_act::morning::Chat::BLUNDER, finale_act::morning::Chat::GPU,
                    finale_act::morning::Chat::CRUSH, finale_act::morning::Chat::NOWARM, finale_act::morning::Chat::CHESS }) {
        r.chats.add(c);
    }
    if (inv2.egeHeard()) r.chats.add(finale_act::morning::Chat::EGE);
    co_await c7SaturdayMorning(L);
}

}   // namespace story

KN_SANDBOX(friday) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_PUBLISHED_KUNIS_CODE);   // ch10, the days after the hug
    story::beforeparty::invitation::Result r;
    co_await story::chapterFriday(L, r, story::meeting::chats::Result {}, story::world::care::Result {}, story::meeting::interlude2::Result {},
                                  story::crisis::crisis::Result {});
}

/// She called about the garage but their bond cooled before the party.
KN_SANDBOX(friday_yara_refuses) {
    story::Ledger L;
    L.bonds.papikBondToYara = story::Thresholds::yaraInvite - 1;
    L.moments.add(story::Moment::PAPIK_PUBLISHED_KUNIS_CODE);
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    story::beforeparty::invitation::Result r { .yara = story::beforeparty::yara_garage::YaraCalled {} };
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
