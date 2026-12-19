// Chapter 15 «Утро» (docs/chapters/08-morning.md): the rain has stopped, their hands, the porch, «помнишь?», ■■■■ seriously,
// «кто я» and the final choice. The ending is set by finale_act::morning::resolveEnding. (The fade to white at the page edges
// from the doc isn't available: the engine has no such overlay.)
#include "story/05_beforeparty/01_invitation/Parts.h"

using namespace kn;

namespace story {

Scene<finale_act::morning::Result> chapter8(Ledger& L, const meeting::chats::Result& ch3, const world::care::Result& ch5, const meeting::interlude2::Result& inv2,
                                            const crisis::crisis::Result& ch6, const beforeparty::invitation::Result& ch7,
                                            const memory::cabinet::Result& inv5) {
    using T = Thresholds;
    co_await chapter({ .title = "Глава 15. Утро" });
    finale_act::morning::Result r;
    co_await c8Quiet(L, ch7);
    co_await c7Chats(L, ch3, inv2, ch6, ch7.chats);
    co_await c8HoldHands(L);
    co_await c8Porch(L, ch7);
    co_await c8Remember(L, ch5, ch6);
    r.seriousName = L.name.playing() && L.name.style != NameStyle::SILENT && L.name.count >= T::seriousNameCount &&
                    L.bonds.papikBondToKuni >= T::seriousNameKuni;
    co_await c8Name(L, r.seriousName);
    r.final = co_await c8Final(L, ch6, ch7);
    r.ending = finale_act::morning::resolveEnding(L, ch7, r.final);
    co_return r;
}

}   // namespace story

KN_SANDBOX(ch8) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_PUBLISHED_KUNIS_CODE);
    L.moments.add(story::Moment::KUNI_ASKED_PAPIK_TO_HOLD_HER_EMPTY_HANDS);   // ch11 «Четыре пары»
    co_await story::chapter8(L, story::meeting::chats::Result {}, story::world::care::Result {}, story::meeting::interlude2::Result {}, story::crisis::crisis::Result {},
                             story::beforeparty::invitation::Result {}, story::memory::cabinet::Result {});
}

namespace story {
namespace {

// Every resolved chat in the Sunday kitchen, with the same appearance events as the full story.
Scene<> chatsPreview(bool own, bool pink) {
    using finale_act::morning::Chat;
    Ledger L;
    L.apply(crisis::crisis::PublishedKunisCode {});
    if (pink) L.apply(memory::cabinet::HairKeep {});
    beforeparty::invitation::Result ch7;
    if (own) {
        L.bonds.papikBondToKuni = Thresholds::pawKuni;
        L.bonds.papikPerceivesKuniAsDaughter = Thresholds::pawDaughterMax;
        L.bonds.kunisCharacterDevelopment = Thresholds::pawSelf;
        ch7.friday = finale_act::friday::FridayWithKuni {};
    }
    co_await chapter({ .title = "Глава 15. Утро" });
    co_await c8Quiet(L, ch7);
    co_await c7Chats(L, meeting::chats::Result {}, meeting::interlude2::Result {}, crisis::crisis::Result {},
                    Flags<Chat> { Chat::PUBERT, Chat::DELETER, Chat::SIRENS, Chat::BLUNDER, Chat::GPU,
                                  Chat::EGE, Chat::CRUSH, Chat::NOWARM, Chat::CHESS });
    co_await c8HoldHands(L);
}

}   // namespace
}   // namespace story

KN_SANDBOX(c8_chats_standard) { co_await story::chatsPreview(false, false); }
KN_SANDBOX(c8_chats_pink) { co_await story::chatsPreview(false, true); }
KN_SANDBOX(c8_chats_own) { co_await story::chatsPreview(true, false); }
KN_SANDBOX(c8_chats_own_pink) { co_await story::chatsPreview(true, true); }
