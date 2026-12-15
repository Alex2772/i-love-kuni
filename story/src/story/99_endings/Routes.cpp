// Route sandboxes: preset ledgers that must reach a given ending through the real code of chapters 10–15.
// story/tests/mechanics/EndingsTest.cpp explores each one and checks its ending (docs/STORY_ARCH.md, «Тесты»).
// When the presets stop reaching their ending, fix the chapter or the preset, not the test.
#include "story/05_beforeparty/01_invitation/Scenes.h"
#include "story/Entry.h"
#include "story/04_crisis/01_crisis/Scenes.h"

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

Scene<> run(Ledger L, world::wedding::Result ch4 = {}) {
    L.moments.add(Moment::PAPIK_LEFT_KUNI_AT_HOME_AT_LEAST_ONCE);   // the edge day: every route
    L.moments.add(Moment::PAPIK_SAID_HE_HAS_A_HOME_GYM);   // ch5 «Подкол»: every route
    L.moments.add(Moment::PAPIK_PUBLISHED_KUNIS_CODE);   // ch10, the days after the hug: every route
    if (ch4.workshop()) L.moments.add(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);   // he beat «лень» on the way there
    co_await finale(L, meeting::list::Result {}, meeting::chats::Result {}, ch4, world::care::Result {}, crisis::crisis::Result {},
                    meeting::interlude2::Result {}, memory::cabinet::Result {});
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

/// «Издалека»: the warm road where she has no self of her own (self one below pawSelf), so «я тебя вижу» falls short of
/// 🐾 (PawGap::SELF) whatever the Friday: chapters 10–15 only lower her self (events/Ch7.h), and his bond to her grows there.
KN_SANDBOX(route_far) {
    auto L = warm();
    L.bonds.kunisCharacterDevelopment = Thresholds::pawSelf - 1;
    co_await run(L);
}

/// 🪂 Ника, Kuni goes along in the phone (warm: close, a self of her own): nika 4 opens her «приезжай» (Thresholds::nikaVisit), «приеду» lifts it to the move talk (nikaMoveTalk), and both
/// bosses fall: the one-way ticket for Saturday, the Friday before it his farewell. The home route: «одиночество» is ALONE_HOME.
KN_SANDBOX(route_jump_nika) {
    auto L = warm();
    L.bonds.papikBondToNika = Thresholds::nikaMoveTalk - 1;
    co_await run(L);
}

/// 🪂 Ника where Kuni chooses silence at the Final (finale_act::morning::kuniAfterMove): he never let her close.
KN_SANDBOX(route_jump_nika_silent) {
    auto L = warm();
    L.bonds.papikBondToNika = Thresholds::nikaMoveTalk - 1;
    L.bonds.papikBondToKuni = Thresholds::pawKuni - 5;
    co_await run(L);
}

/// 🪂 Ника after the workshop and Yara: «одиночество» quotes them and is the full ALONE.
KN_SANDBOX(route_jump_nika_workshop) {
    auto L = warm();
    L.bonds.papikBondToNika = Thresholds::nikaMoveTalk - 1;
    L.moments.add(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);
    L.moments.add(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    L.strength = Strength::START + Strength::LAZINESS + Strength::AWKWARDNESS;
    co_await run(L, world::wedding::Result { .airbrush = world::workshop::AirbrushGo { .yara = world::workshop::YaraHelmet {} } });
}

/// The guest trip only: «приеду» does not reach the move talk, so no ticket and no 🪂 Ника (the Friday follows).
KN_SANDBOX(route_nika_visit_only) {
    auto L = warm();
    L.bonds.papikBondToNika = Thresholds::nikaVisit;
    co_await run(L);
}

/// The workshop, Yara's call (yaraCall) and the Friday with her: «давай» needs yaraInvite, «поеду» yaraGoesHome (→ 🪂 Яра);
/// «до такси провожу» or «не сегодня» leave them friends.
KN_SANDBOX(route_jump_yara) {
    auto L = warm();
    L.bonds.papikBondToYara = Thresholds::yaraGoesHome - 2;   // + her «давай» and «открывайся» on Friday = yaraGoesHome
    L.bonds.papikBondToNika = 1;
    L.moments.add(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);
    L.moments.add(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    L.strength = Strength::START + Strength::LAZINESS + Strength::AWKWARDNESS;
    co_await run(L, world::wedding::Result { .airbrush = world::workshop::AirbrushGo { .yara = world::workshop::YaraHelmet {} } });
}

/// Yara calls but the bond is just at yaraCall: «может, и правда вернуться» leaves her busy on Friday («не могу»), he goes
/// alone; «открывайся» lets her come, as friends.
KN_SANDBOX(route_yara_friends) {
    auto L = warm();
    L.bonds.papikBondToYara = Thresholds::yaraCall;
    L.bonds.papikBondToNika = 1;
    L.moments.add(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);
    L.moments.add(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    co_await run(L, world::wedding::Result { .airbrush = world::workshop::AirbrushGo { .yara = world::workshop::YaraHelmet {} } });
}

/// A cold Yara (owner, 2026-12-06): they talked at the workshop, the bond stays below yaraCall (beforeparty::yara_garage::YaraQuiet). No call in
/// chapter 11, no gym, no «позвать Яру»: from chapter 11 on she is out of his story (story/tests/story/SideCastDropTest.cpp).
KN_SANDBOX(route_yara_quiet) {
    auto L = warm();
    L.bonds.papikBondToYara = Thresholds::yaraCall - 1;
    L.bonds.papikBondToNika = 1;
    L.moments.add(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);
    L.moments.add(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    co_await run(L, world::wedding::Result { .airbrush = world::workshop::AirbrushGo { .yara = world::workshop::YaraHelmet {} } });
}

KN_SANDBOX(route_one_percent) {
    auto L = warm();
    L.bonds.papikBondToMei = 4;
    co_await run(L, world::wedding::Result { .mei = world::wedding::MeiVideo {} });
}

KN_SANDBOX(route_kamori) { co_await run(warm(), world::wedding::Result { .evening = world::workshop::EveningPortrait {} }); }

/// A faded Kuni: self at the floor (pubert gave in, «ну и правильно», grey answers, «Да. Простите»…), the rest warm. She
/// does not die: only the crisis kills her (events/Ch7.h skullAfter6), so this road ends in a living ending.
KN_SANDBOX(route_faded) {
    auto L = warm();
    L.bonds.kunisCharacterDevelopment = -6;
    co_await run(L);
}

/// A faded Kuni and a cold one: self at the floor and he never cared much (no grief), the rest warm. She does not die
/// either: only the crisis kills her (events/Ch7.h skullAfter6), so this road too ends in a living ending.
KN_SANDBOX(route_skull_cold) {
    auto L = warm();
    L.bonds.kunisCharacterDevelopment = -6;
    L.bonds.papikBondToKuni = -4;   // ch7 adds a few back
    co_await run(L);
}

/// 💀 «Инструмент»: chapter 6 itself (the explorer takes every choice), then the same branch as Start.cpp.
KN_SANDBOX(route_skull_fix) {
    auto L = warm();
    const crisis::crisis::Result ch6 = co_await chapter6(L, meeting::list::Result {}, world::care::Result {});
    if (skullAfter6(ch6)) {
        co_await skullMorning(L);
        co_await epilogueSkull(L);
    }
}

/// 💀 DELta: the same chapter; the explorer finds the ending card inside it.
KN_SANDBOX(route_delta) {
    auto L = warm();
    co_await chapter6(L, meeting::list::Result {}, world::care::Result {});
}
// Kuni was here 😸
