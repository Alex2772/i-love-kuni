// The epilogue after chapter 8: exhaustive dispatch on the resolved ending (a new ending = a compile error here).
#include "story/05_beforeparty/01_invitation/Scenes.h"

using namespace kn;

namespace story {

Scene<> epilogue(const Ledger& L, const Ch7Result& ch7, const Ch8Result& ch8, const Inv5Result& inv5) {
    co_await match(ch8.ending,
                   [&](const ch8::EndPaw&) { return epiloguePaw(L, ch7); },
                   [&](const ch8::EndBaby& e) { return epilogueBaby(L, e, ch7, inv5); },
                   [&](const ch8::EndJumpNika& e) { return epilogueJumpNika(L, ch7, e); },
                   [&](const ch8::EndJumpYara&) { return epilogueJumpYara(L, ch7); });
}

}   // namespace story
