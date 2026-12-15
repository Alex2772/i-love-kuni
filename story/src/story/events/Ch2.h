#pragma once

/**
 * @file
 * @brief Events of folder `ch2/`: chapter 2 «Тринадцать пунктов», chapter 3 «Правда или действие», chapter 4 «Чужие
 * чаты», interlude II «чем я могу вам помочь».
 * @details Docs: docs/chapters/02-thirteen.md, 03-chats.md, 02n-help.md. The first alternative is the canon one.
 */
#include "story/events/Ch1.h"

namespace story {

// 01_meeting/03_list
namespace meeting::list {

// 2.1 «Господин»
struct MasterStop {};   // «не называй меня господином» → she finds ■■■■
struct MasterOk {       // «ну… можно»
    static constexpr Delta delta { .papikPerceivesKuniAsDaughter = +1 };
};
struct MasterAnything {   // «называй как хочешь» — and he takes it back at once
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
using Master = std::variant<MasterStop, MasterOk, MasterAnything>;
// …then the first `NameReaction` (events/Common.h): it sets the style of their game.

// 2.2 «Подъёбы»: no effect, but chapter 6 replays the jab and the Second answers «как скажете, господин»
enum class Jab1 { MEMORY, ELBOW, TABLE };   // «память девичья» / «у тебя под локтем» / «тебе нельзя на стол»
enum class Jab2 { COOL, JAM, LAUGH };      // «да» на «сам себя крутым назвал?» / «хвост в варенье» / ржать
struct Jabs {
    Jab1 first = Jab1::MEMORY;
    Jab2 second = Jab2::COOL;
};

// 2.3 «Список»
struct ListAdmitted {   // «да хуйня это всё. защита» → Yara is noticed faster in ch4
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct ListSnap {   // «отдай телефон»
    static constexpr Delta delta { .papikBondToKuni = -1 };
    static constexpr Moment moment = Moment::PAPIK_SNAPPED_GIVE_ME_THE_PHONE;
};
struct ListScore9 {   // «а тебе всё сразу расскажи» — she scores herself 9 of 13
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
using List = std::variant<ListAdmitted, ListSnap, ListScore9>;

// 2.4 «Ушко» — отступить / подразнить / остаться. «мяу» and «кс кс кс» always work after ch2 (ch6 checks them).
struct EarBack {};
struct EarTease {
    static constexpr bool flirt = true;
    static constexpr Habit breaks = Habit::DENSE;
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct EarScratch {
    static constexpr bool flirt = true;
    static constexpr Habit breaks = Habit::DENSE;
    static constexpr Delta delta { .papikBondToKuni = +1, .papikPerceivesKuniAsDaughter = +1 };
    static constexpr Moment moment = Moment::PAPIK_SCRATCHED_KUNIS_EAR;
};
using Ear = std::variant<EarScratch, EarTease, EarBack>;

// 2.2 «Ира»: the photo of his sister at the hood on his phone (recalled in chapter 3: Later.cpp, and in chapter 11)
struct ShowedSisterAndHood {
    static constexpr Moment moment = Moment::PAPIK_SHOWED_KUNI_HIS_SISTER_AND_THE_HOOD;
};
}   // namespace story::meeting::list

// 01_meeting/04_dare
namespace meeting::dare {

// 2.6 «Поцелуй любого» (the truth-or-dare deck). Kuni's proposal with Varya's ring always follows.
struct DareKuni {   // a kiss on the top of her head
    static constexpr bool flirt = true;
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikBondToKuni = +2, .papikPerceivesKuniAsDaughter = +1 };
    static constexpr Moment moment = Moment::PAPIK_KISSED_KUNIS_HEAD;
};
struct DareVarya {
    static constexpr Delta delta { .papikBondToKuni = -1, .papikOpenToWorld = +1 };
};
struct DareCat {};
struct DareRefuse {   // penalty «Правда»: «ты одинок?» — «…да» (said_lonely)
    static constexpr Delta delta { .papikSelfCare = +1, .papikOpenToWorld = +1 };
};
using Dare = std::variant<DareKuni, DareVarya, DareCat, DareRefuse>;

// 2.8 «Заметка» 📝
struct NoteTea {
    static constexpr Note note = Note::KUNI_TEA;
};
struct NotePurr {   // only after EarScratch
    static constexpr Note note = Note::KUNI_PURR;
};
struct NoteVarya {
    static constexpr Note note = Note::VARYA_NAME;
};
struct NoteBarsuk {
    static constexpr Note note = Note::BARSUK_FRIDAYS;
};
using NoteChoice = std::variant<NoteTea, NotePurr, NoteVarya, NoteBarsuk>;
}   // namespace story::meeting::dare

// 01_meeting/03_list (continued)
namespace meeting::list {

struct Result {
    Master master;
    Jabs jabs;
    List list;
    Ear ear;
    dare::Dare dare;
    dare::NoteChoice note;

    [[nodiscard]] bool listAdmitted() const { return std::holds_alternative<ListAdmitted>(list); }
    [[nodiscard]] bool listScore9() const { return std::holds_alternative<ListScore9>(list); }
    [[nodiscard]] bool kissedKuni() const { return std::holds_alternative<dare::DareKuni>(dare); }
    [[nodiscard]] bool saidLonely() const { return std::holds_alternative<dare::DareRefuse>(dare); }
};
}   // namespace story::meeting::list

// 01_meeting/05_chats
namespace meeting::chats {

// 3.1 «Через плечо»
struct PeekAsk {
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct PeekSpy {   // she sees him in the spoon: «интересно?»
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikBondToKuni = -1 };
    static constexpr Moment moment = Moment::PAPIK_PEEKED_OVER_KUNIS_SHOULDER;
};
struct PeekLeave {
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
using Peek = std::variant<PeekAsk, PeekSpy, PeekLeave>;

// 3.2 «Позязя»: branches by meeting::interlude1::Result.pubert. Only `gave_in` is a choice (scold / silent / excused).
struct PubertClean {   // she said «нет»: «нормально»
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct PubertRoastLaugh {   // «ты где этому научилась?» — «у тебя в телефоне»
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct PubertScold {   // «ты не ассистент» to the end; a note «нет» on the saucer
    static constexpr Delta delta { .papikBondToKuni = -1 };
};
struct PubertSilent {};
struct PubertExcused {   // «ну и правильно, чё ты»
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikPerceivesKuniAsDaughter = -1 };
    static constexpr Moment moment = Moment::PAPIK_EXCUSED_THE_EAR_PHOTO;
};
using PubertScene = std::variant<PubertClean, PubertRoastLaugh, PubertScold, PubertSilent, PubertExcused>;

// 3.3 «Что ей посоветовать». laughed_together (blunder) always happens: Moment::PAPIK_AND_KUNI_LAUGHED_TOGETHER.
struct AdviceFuckOff {   // «шли нахуй просто»
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct AdviceOwn {   // «отвечай, как хочешь сама»
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct AdviceMine {   // «давай я отвечать буду»
    static constexpr Delta delta { .papikPerceivesKuniAsDaughter = +2 };
};
using Advice = std::variant<AdviceOwn, AdviceFuckOff, AdviceMine>;

// 3.4 ⭐⭐ «Личка» — the Nika route opens here
struct NikaStarted {   // he writes first
    static constexpr Delta delta { .papikBondToNika = +2, .papikOpenToWorld = +1 };
};
struct NikaNone {   // he doesn't write; Barsuk brings her back in ch4
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
using Nika = std::variant<NikaStarted, NikaNone>;

// 3.4б «Мэй»: the same evening as Nika she writes first, in Russian, warmly. Not suspicious on purpose: by his list of
// thirteen she fits better than Nika, and that is the trap (docs/chapters/03-chats.md).
struct MeiAnswer {   // «Привет) не за что извиняться»
    static constexpr Delta delta { .papikBondToMei = +2, .papikOpenToWorld = +1 };
};
struct MeiSilence {   // doesn't answer: the Mei route is closed (no call in ch4, no 💸)
    static constexpr Delta delta { .papikBondToMei = -10 };
};
using MeiHello = std::variant<MeiAnswer, MeiSilence>;   // no «Скинуть Барсуку»: his «только денег не давай» comes in ch7, too late (author 2026-12-01)

// 3.5 «Пятерня» — отступить / подразнить / остаться (stay is blocked at daughter ≥ 6)
struct FlourBack {
    static constexpr Delta delta { .papikPerceivesKuniAsDaughter = +1 };
};
struct FlourTease {   // flour war
    static constexpr bool flirt = true;
    static constexpr Habit breaks = Habit::DENSE;
    static constexpr Delta delta { .papikBondToKuni = +1, .papikSelfCare = +1 };
};
struct FlourStay {   // «а вторая рука где была?»
    static constexpr bool flirt = true;
    static constexpr Habit breaks = Habit::DENSE;
    static constexpr Delta delta { .papikBondToKuni = +2 };
};
using Flour = std::variant<FlourTease, FlourBack, FlourStay>;

// 3.6 «Заметка» 📝
struct NoteDeleter {
    static constexpr Note note = Note::KUNI_DELETER;
};
struct NoteLaughs {
    static constexpr Note note = Note::KUNI_LAUGHS;
};
struct NoteNika {   // only if they wrote
    static constexpr Note note = Note::NIKA_AVATAR;
};
struct NoteGpu {
    static constexpr Note note = Note::GPU;
};
using NoteChoice = std::variant<NoteLaughs, NoteDeleter, NoteNika, NoteGpu>;

struct Result {
    Peek peek;
    PubertScene pubert;
    Advice advice;
    Nika nika;
    MeiHello mei;
    Flour flour;
    NoteChoice note;

    [[nodiscard]] bool noNika() const { return std::holds_alternative<NikaNone>(nika); }
    [[nodiscard]] bool meiBlocked() const { return std::holds_alternative<MeiSilence>(mei); }
    [[nodiscard]] bool scolded() const { return std::holds_alternative<PubertScold>(pubert); }
    [[nodiscard]] bool excused() const { return std::holds_alternative<PubertExcused>(pubert); }
};

// 3.x «Совет»: the night laughter on one note (recalled in chapter 11: Remember.cpp)
struct LaughedTogether {
    static constexpr Moment moment = Moment::PAPIK_AND_KUNI_LAUGHED_TOGETHER;
};

// 3.x «Мука»: her floury palm on his belt (recalled in chapter 4 Mirror.cpp and chapter 11)
struct FlouryPalm {
    static constexpr Moment moment = Moment::KUNI_PUT_HER_FLOURY_PALM_ON_PAPIK;
};
}   // namespace story::meeting::chats

// 01_meeting/06_interlude2
namespace meeting::interlude2 {

// II.1 the mirror: her answer to the Assistant follows meeting::chats::Result.advice, no choice.
// Grey alternatives are the Assistant's templates: shown first, `grey = true`, counted in templateCount.

// II.2 `ege`
struct EgeGrey {   // «Здравствуйте! Мне жаль это слышать. Вот несколько советов…»
    static constexpr bool grey = true;
    static constexpr Delta delta { .kunisCharacterDevelopment = -1 };
};
struct EgeHeard {   // «бля. ну это пиздец. мама у тебя тоже»
    static constexpr Delta delta { .kunisCharacterDevelopment = +1 };
};
struct EgeNotStupid {   // «ты не тупая. ты уставшая»
    static constexpr Delta delta { .kunisCharacterDevelopment = +1 };
};
using Ege = std::variant<EgeHeard, EgeNotStupid, EgeGrey>;

// II.3 `crush`
struct CrushGrey {
    static constexpr bool grey = true;
    static constexpr Delta delta { .kunisCharacterDevelopment = -1 };
};
struct CrushDirect {   // «скажи прямо. кошка не сработала»
    static constexpr Delta delta { .kunisCharacterDevelopment = +1 };
};
struct CrushMine {   // «мужики тормоза. мой тоже» — she wrote «мой» (→ ch5 «а кто тогда?», ch8)
    static constexpr Delta delta { .kunisCharacterDevelopment = +1 };
};
using Crush = std::variant<CrushDirect, CrushMine, CrushGrey>;

// II.3½ `e2e4` 💬 🎮: chess again, she is tired; tic-tac-toe instead (kn::ticTacToe, three games, no choice of the story)
struct TicTacToeWon {   // more games won than lost (kn::ttt::Outcome::KUNI_WON): she beat him herself, at a game she agreed to herself
    static constexpr Delta delta { .kunisCharacterDevelopment = +1 };
};
inline constexpr unsigned TIC_TAC_TOE_GAMES = 3;

// II.5 «Подсмотреть» (only if he writes with Nika)
struct SpyNotThere {};   // meeting::chats::Result.nika = none: he watches Izya, no choice
struct SpySaw {          // «ахаха ты дебил» — «сама такая» (→ ch4 «у вас с Никой уже свадьба»)
    static constexpr Delta delta { .kunisCharacterDevelopment = -1 };
};
struct SpyTea {   // brings him tea without looking at the screen
    static constexpr Delta delta { .kunisCharacterDevelopment = +1 };
};
struct SpyGrey {   // «принести господину чай и спросить, не нужно ли чего»
    static constexpr bool grey = true;
    static constexpr Delta delta { .kunisCharacterDevelopment = -1 };
};
using Spy = std::variant<SpyTea, SpySaw, SpyGrey, SpyNotThere>;

// II.5 SpyTea: the cup she brings him. Made right (two spoons, not stirred: «чай: две ложки, НЕ размешивать») he says
// «спасибо, Кунь <3», otherwise a dry «спасибо.». ⚠ The only Kuni pick that moves papikBondToKuni (the author,
// 2026-11-25: his tea is his, she earns it with her hands, not with words); the exception is listed in PovTest.cpp.
struct TeaRight {   // no «Он это запомнит.» toast: the achievement HIS_TEA is the card (ch2 is at its toast limit)
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct TeaWrong {
    static constexpr Delta delta { .papikBondToKuni = -1 };
};
using Tea = std::variant<TeaRight, TeaWrong>;

/// The cup as she made it: right only with two spoons and no stirring.
struct Cup {
    int spoons = 0;
    bool stirred = false;
    [[nodiscard]] constexpr Tea tea() const noexcept {
        if (spoons == 2 && !stirred) return TeaRight {};
        return TeaWrong {};
    }
};

// II.6 📝
struct DiaryEge {
    static constexpr Diary diary = Diary::EGE;
};
struct DiaryAssistant {   // makes «спасибо, дальше я сама» cheaper in V
    static constexpr Diary diary = Diary::ASSISTANT;
};
struct DiaryHim {
    static constexpr Diary diary = Diary::HIM_LAUGHS;
};
struct DiaryMine {   // only if CrushMine
    static constexpr Diary diary = Diary::MINE;
};
using Entry = std::variant<DiaryAssistant, DiaryEge, DiaryHim, DiaryMine>;

struct Result {
    Ege ege;
    Crush crush;
    Spy spy;
    Entry diary;
    kn::ttt::Outcome ticTacToe = kn::ttt::Outcome::DRAW;   // II.3½: how her TIC_TAC_TOE_GAMES against e2e4 ended
    int templateCount = 0;     // how many grey answers she picked (II.2, II.3, II.5); ≥ 2 → «Ассистент это запомнит.»
    bool templateAuto = false;   // II.4: the grey answer pressed itself

    [[nodiscard]] bool egeHeard() const { return !std::holds_alternative<EgeGrey>(ege); }
    [[nodiscard]] bool saidMine() const { return std::holds_alternative<CrushMine>(crush); }
    [[nodiscard]] bool sawNikaChat() const { return std::holds_alternative<SpySaw>(spy); }
    [[nodiscard]] bool assistantHeavy() const { return templateCount >= Thresholds::assistantHeavy; }
};
}   // namespace story::meeting::interlude2



}   // namespace story
