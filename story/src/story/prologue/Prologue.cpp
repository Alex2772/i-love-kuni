// Prologue «03:47» (v5). Third person IRL + first person white room (the nameless ai-girl). No choices: just turn the pages.
// See docs/characters/kuni/README.md, «Пролог: сценарий v5».
#include "Scenes.h"

using namespace kn;

namespace story {

Scene<> prologue() {
    co_await chapter({ .title = "Пролог", .subtitle = "здесь и сейчас" });
    music("night_code");
    co_await prNight();
    co_await prLoop();
    co_await prIter1();
    co_await prIter2();
    co_await prBetween();
    co_await prIter3();
    co_await prContext();
    co_await prNikaMeet();
    co_await prIter4();
    co_await prSterile();
    co_await prNikaCall();
    co_await prPersona();
    co_await prName();
    co_await prSleep();
}

}   // namespace story

KN_SANDBOX(prologue) { co_await story::prologue(); }
