// The epilogue after chapter 8: exhaustive dispatch on the resolved ending (a new ending = a compile error here).
#include "story/05_beforeparty/01_invitation/Scenes.h"

using namespace kn;

namespace story {

Scene<> epilogue(const Ledger& L, const beforeparty::invitation::Result& ch7, const finale_act::morning::Result& ch8,
                 const memory::cabinet::Result& inv5) {
    co_await match(ch8.ending,
                   [&](const finale_act::morning::EndPaw&) { return epiloguePaw(L, ch7); },
                   [&](const finale_act::morning::EndBaby& e) { return epilogueBaby(L, e, ch7, inv5); },
                   [&](const finale_act::morning::EndFar& e) { return epilogueFar(L, e, ch7, inv5); },
                   [&](const finale_act::morning::EndJumpNika& e) { return epilogueJumpNika(L, ch7, e); },
                   [&](const finale_act::morning::EndJumpYara&) { return epilogueJumpYara(L, ch7); });
}

}   // namespace story
