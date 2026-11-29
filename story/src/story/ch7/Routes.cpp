// Route sandboxes: preset ledgers that must reach a given ending through the real code of chapters 6–8.
// story/tests/EndingsTest.cpp explores each one and checks its ending (docs/STORY_ARCH.md, «Тесты»).
// When the presets stop reaching their ending, fix the chapter or the preset, not the test.
#include "Scenes.h"
#include "story/Entry.h"
#include "story/ch6/Scenes.h"

using namespace kn;

namespace story {
namespace {

/// A warm playthrough up to chapter 7: every route starts from it and moves a few bonds.
Ledger warm() {
    Ledger L;
    L.bonds = { .papikBondToKuni = 8, .papikPerceivesKuniAsDaughter = 3, .kunisCharacterDevelopment = 5, .papikBondToNika = 2, .papikBondToYara = 2, .papikBondToMei = 0, .papikSelfCare = 5, .papikOpenToWorld = 4 };
    L.name.style = NameStyle::PLAY;
    L.name.count = 6;
    L.moments = { Moment::PAPIK_GAVE_KUNI_HIS_SHIRT, Moment::KUNI_PURRED_ON_PAPIKS_LAP, Moment::PAPIK_SAID_KUNI_IS_NOT_REAL, Moment::PAPIK_AND_KUNI_LAUGHED_TOGETHER };
    L.notes = { Note::KUNI_TEA, Note::NIKA_SAVELIEV };
    L.diary = { Diary::NAME, Diary::NOT_REAL };
    return L;
}

Scene<> run(Ledger L, Ch4Result ch4 = {}) {
    co_await finale(L, Ch2Result {}, Ch3Result {}, ch4, Ch5Result {}, Ch6Result {}, Inv2Result {}, Inv5Result {});
}

}   // namespace
}   // namespace story

using namespace story;

KN_SANDBOX(route_paw) { co_await run(warm()); }

/// 🐾 without the best picks: exactly the thresholds (kuni 7, daughter 4, self 3), nothing more (docs/chapters/README.md «дыры»).
KN_SANDBOX(route_paw_min) {
    auto L = warm();
    L.bonds.papikBondToKuni = Thresholds::pawKuni;
    L.bonds.papikPerceivesKuniAsDaughter = Thresholds::pawDaughterMax;
    L.bonds.kunisCharacterDevelopment = Thresholds::pawSelf;
    L.moments = {};
    L.notes = {};
    L.diary = {};
    co_await run(L);
}

KN_SANDBOX(route_baby) {
    auto L = warm();
    L.bonds.papikPerceivesKuniAsDaughter = 7;   // he can't say «я тебя вижу»: «…ты моё чудо», no menu
    co_await run(L);
}

KN_SANDBOX(route_jump_nika) {
    auto L = warm();
    L.bonds.papikBondToNika = 4;
    L.moves = 1;   // the first «да» was in ch5 (start() walks it)
    co_await run(L);
}

KN_SANDBOX(route_jump_yara) {
    auto L = warm();
    L.bonds.papikBondToYara = 4;
    L.bonds.papikBondToNika = 1;
    co_await run(L);
}

KN_SANDBOX(route_one_percent) {
    auto L = warm();
    L.bonds.papikBondToMei = 4;
    co_await run(L, Ch4Result { .mei = ch4::MeiVideo {} });
}

KN_SANDBOX(route_kamori) { co_await run(warm(), Ch4Result { .evening = ch4::EveningPortrait {} }); }

KN_SANDBOX(route_skull_self) {
    auto L = warm();
    L.bonds.kunisCharacterDevelopment = -6;   // convenient: pubert gave in, «ну и правильно», grey answers, «Да. Простите»…
    co_await run(L);
}

/// 💀 cold: she became convenient and he never cared much: no grief, he goes to «четыре пары» alone (Party.cpp)
KN_SANDBOX(route_skull_cold) {
    auto L = warm();
    L.bonds.kunisCharacterDevelopment = -6;
    L.bonds.papikBondToKuni = -4;   // ch7 adds a few back
    co_await run(L);
}

/// 💀 «Инструмент»: chapter 6 itself (the explorer takes every choice), then the same branch as Start.cpp.
KN_SANDBOX(route_skull_fix) {
    auto L = warm();
    const Ch6Result ch6 = co_await chapter6(L, Ch2Result {}, Ch5Result {});
    if (auto cause = skullAfter6(ch6)) {
        co_await skullMorning(L, *cause);
        co_await epilogueSkull(L, *cause);
    }
}

/// 💀 DELta: the same chapter; the explorer finds the ending card inside it.
KN_SANDBOX(route_delta) {
    auto L = warm();
    co_await chapter6(L, Ch2Result {}, Ch5Result {});
}
// Kuni was here 😸
