#pragma once

/**
 * @file
 * @brief Events of folder `ch4/`: chapter 5 «Мэй» and interlude III «жаль» + «Невидимка».
 * @details Docs: docs/chapters/04-mei.md, 04n-invisible.md. The first alternative is the canon one.
 */
#include "story/events/Ch2.h"

namespace story {

// 02_world/01_wedding
namespace world::wedding {

// 4.1 «Созвон с Мэй»: she insists on a call («хочу услышать твой голос»). Nothing about her is false-looking: warm,
// attentive, remembers what he said. She is the «best IRL option», so the call is a gift, not a threat.
struct MeiVideo {   // camera on: the first time he sees her alive
    static constexpr Delta delta { .papikBondToMei = +2, .papikOpenToWorld = +1 };
};
struct MeiVoice {   // «давай без камеры» — she doesn't mind, which is even more charming
    static constexpr Delta delta { .papikBondToMei = +1 };
};
struct MeiLater {   // «потом» — she sulks a little, kindly
    static constexpr Delta delta { .papikBondToMei = -1 };
};
struct MeiNotOffered {};   // meeting::chats::Result.meiBlocked: no call
using Mei = std::variant<MeiVideo, MeiVoice, MeiLater, MeiNotOffered>;

// 4.2 «Единственный вариант»
struct OnlyYes {  // «да.(canon)
    static constexpr Delta delta { .papikBondToKuni = +2 };
};
struct OnlySadly {   // «да. (к сожалению)»
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct OnlyNika {   // «нет, ещё есть Ника» (only if meeting::chats::Result.nika ≠ none)
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikBondToKuni = -1 };
};
struct OnlyDodge {   // «чай остыл»
    static constexpr Delta delta { .papikBondToKuni = -1 };
};
using OnlyOption = std::variant<OnlyYes, OnlySadly, OnlyNika, OnlyDodge>;

// 4.2а «Подкол»: «у меня дома качалка.» (Wedding.cpp gymJab, every route). The Wednesday gym morning quotes it (Gym.cpp wednesdayHome).
struct HomeGymClaim {
    static constexpr Moment moment = Moment::PAPIK_SAID_HE_HAS_A_HOME_GYM;
};

/// 4.3, not a choice: meeting::chats::Result.nika = none → Barsuk forwards her comment under Izya, she writes first.
struct BarsukForwards {
    static constexpr Delta delta { .papikBondToNika = +1 };
};

// 4.3 «Ника жалуется» (if meeting::chats::Result.nika = none, Barsuk forwards her comment first and nika starts at 1)
struct NikaHeard {   // «это пиздец» and just listen
    static constexpr Delta delta { .papikBondToNika = +2 };
};
struct NikaAdvice {};
struct NikaWhy {   // «а зачем ты мне это рассказываешь?» — «…не знаю. думала, тебе можно»
    static constexpr auto remembers = &nika;
    static constexpr Delta delta { .papikBondToNika = -1 };
};
using NikaCall = std::variant<NikaHeard, NikaAdvice, NikaWhy>;
}   // namespace story::world::wedding

// 02_world/02_workshop
namespace world::workshop {

/// 4.5, not a choice: meeting::list::Result.listAdmitted → he runs Yara through the 13 points, she fails, «…и чё».
struct ListFails {
    static constexpr Delta delta { .papikBondToYara = +1 };
};

// 4.5 «Шлем» (ListAdmitted from ch2 gives yara +1 for free before this)
struct YaraHelmet {   // «это ты кому?» — cat ears on the stencil
    // The week is hers, and Nika's chat waits: the mirror of YaraPhone and its harder side, what he won with Yara he lost
    // with Nika (the owner, 2026-12-21: the trade reads; there were no other trades of the girls but the phone and the
    // parents' dinner). With nikaMoveTalk it makes the 3x a road to plan, not one that kindness assembles (GameBalance.XXX,
    // the author's own road ROUTE_AUTHOR stops here). Strengthened to −3 the same day, at his word: at −2 his road with «позвать Нику на созвон
    // ещё раз» in the first chapter was the 3x again; at −3 it stops one short of the move. Every road to Yara pays this, so on the 3x it is a fixed price: all of her eight points are needed
    static constexpr Delta delta { .papikBondToNika = -3, .papikBondToYara = +2, .papikOpenToWorld = +1 };
};
struct YaraPhone {   // nods, texts Nika «я на кружке, тут воняет»
    static constexpr Delta delta { .papikBondToNika = +1, .papikBondToYara = -1 };
};
using Yara = std::variant<YaraHelmet, YaraPhone>;
/// The choice itself: «Заговорить с ней» is not YaraHelmet yet (author 2026-11-25), it is the page of his doubts first;
/// YaraHelmet is applied only when the clicker «соц. неловкость» is beaten.
struct YaraTalk {};
using YaraOpen = std::variant<YaraTalk, YaraPhone>;

// 4.5 «Заговорить с ней»: not at once. A page of his doubts (02_world/02_workshop/Yara.cpp), then «всё-таки» and the clicker
// «соц. неловкость»; backing out or losing ends in the phone to Nika (YaraPhone applied) after all
struct ShyGo {};     // «всё-таки заговорить»: the clicker
struct ShyBack {};   // «…не. в телефон к Нике»
using Shy = std::variant<ShyGo, ShyBack>;
/// Harder than «лень»: a calm hand loses to the clock, clicking hard wins (story/tests/mechanics/ClickerTest.cpp).
inline constexpr kn::clicks::Foe AWKWARDNESS { .hp = 5900 };   // made for 14 strength (LAZINESS beaten): a calm hand loses, ~10 clicks a second win
struct AwkwardnessBeaten {   // he went over and talked to her: and is the stronger for it
    static constexpr int strength = Strength::AWKWARDNESS;
    static constexpr Moment moment = Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA;
};
struct AwkwardnessWon {   // «…а, ну его» or the slap: he hides in the phone, worse than going there straight away
    static constexpr Delta delta { .papikOpenToWorld = -1 };
};

// 4.6 «Колени» — отступить / подразнить / остаться (stay blocked at daughter ≥ 6)
struct LapStay {   // Irina turns the music up (irina_saw_lap → ch7)
    static constexpr bool flirt = true;
    static constexpr Habit breaks = Habit::DENSE;
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct LapTease {
    static constexpr bool flirt = true;
    static constexpr Habit breaks = Habit::DENSE;
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct LapBack {
    static constexpr Delta delta { .papikPerceivesKuniAsDaughter = +1 };
};
using Lap = std::variant<LapStay, LapTease, LapBack>;

/**
 * 4.6б «Вечер» — closes the 🖼 «Камори» hole: before the fireplace he can go paint the portrait instead.
 * «Жаль не настоящая» happens either way (she comes to the studio with her hair wet).
 * Chapter 7 continues the streak: 3 portraits in a row → the 🖼 pseudo-ending.
 */
struct EveningFireplace {};
struct EveningPortrait {
    static constexpr Delta delta { .papikOpenToWorld = -1 };
};
using Evening = std::variant<EveningFireplace, EveningPortrait>;

// 4.7 «Что дальше» after «Ахуенная ты тянка. жаль не настоящая» (not a choice). The toast is there either way.
struct NotRealNoticed {   // «кунь. я хуйню сказал» — «ты правду сказал»
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikBondToKuni = -1 };
    static constexpr Moment moment = Moment::PAPIK_SAID_KUNI_IS_NOT_REAL;
};
struct NotRealList14 {   // writes «14. настоящая» into the list (she reads it in inv3)
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikBondToKuni = -2 };
    static constexpr Moment moment = Moment::PAPIK_SAID_KUNI_IS_NOT_REAL;
};
using NotReal = std::variant<NotRealNoticed, NotRealList14>;

// 4.8 «Заметка» 📝
struct NoteNika {
    static constexpr Note note = Note::NIKA_SAVELIEV;
};
struct NoteYara {
    static constexpr Note note = Note::YARA_HELMET;
};
struct NoteIrina {
    static constexpr Note note = Note::IRINA_30;
};
struct NoteKuni {
    static constexpr Note note = Note::KUNI_CAR_LAP;
};
struct NoteKuniHome {   // the Kuni note when he stayed home (no car, no lap): AirbrushStay
    static constexpr Note note = Note::KUNI_HOME_DAY;
};
using NoteChoice = std::variant<NoteKuni, NoteNika, NoteYara, NoteIrina, NoteKuniHome>;

// 4.4 the answer to Irina's «к тридцати буду знать, чего хочу» (her back to him): it decides whether she jumps in ch7
struct IrinaToo {     // «я тоже не знаю» — his first honest sentence to her
    static constexpr Delta delta { .papikOpenToWorld = +1 };
    static constexpr Moment moment = Moment::PAPIK_TOLD_IRINA_HE_DOESNT_KNOW_EITHER;
};
struct IrinaLeave {   // «так уйди оттуда» (ch11 her call: his «ну что, ушла?», 05_beforeparty/02_irina/Irina.cpp)
    static constexpr Delta delta { .papikOpenToWorld = +1 };
    static constexpr Moment moment = Moment::PAPIK_TOLD_IRINA_TO_QUIT;
};
struct IrinaFine {};  // «да нормально всё будет» → ch7 «ну в целом норм»
using Irina30 = std::variant<IrinaToo, IrinaLeave, IrinaFine>;

/**
 * Chapter 6 «Мастерская» opens on a typical morning: «ну чё, идёшь на аэрографию? тебе собираться пора» (02_world/02_workshop/Morning.cpp).
 * Staying home cuts the airbrush out of the story whole: no workshop, hood, paint shop, Irina's car, Yara never appears
 * again and her ending is locked (story/tests/story/AirbrushTest.cpp). Irina stays his sister: a message, the pie in ch8.
 */
struct AirbrushGo {   // «да, собираемся, выходим»: the trip, and what happened there
    static constexpr Delta delta { .papikOpenToWorld = +1 };
    Yara yara;
    Lap lap;
};
struct AirbrushStay {   // «да нее, дома остаёмся»: a day at home instead
    static constexpr Delta delta { .papikOpenToWorld = -1 };
};
using Airbrush = std::variant<AirbrushGo, AirbrushStay>;

// 6.0а «Сомнения»: «да, собираемся» said, he dresses in the bedroom and «лень» talks him out of it (02_world/02_workshop/Morning.cpp, ch4Doubt)
struct DoubtGo {};      // «всё-таки еду»: on to the front door and the clicker
struct DoubtStay {      // «всё-таки остаюсь дома»: AirbrushStay after all, worse than saying so at breakfast (−1 in all with the +1)
    static constexpr Delta delta { .papikOpenToWorld = -2 };
};
using Doubt = std::variant<DoubtGo, DoubtStay>;

// 6.0б «Сборы»: «да, собираемся, выходим» said, and at the door «лень» stands in the way (a clicker, 02_world/02_workshop/Morning.cpp)
inline constexpr kn::clicks::Foe LAZINESS { .hp = 3500 };   // story/tests/mechanics/ClickerTest.cpp: a calm 5 clicks a second only just, ~51 s
struct LazinessBeaten {   // he is out of the door: and the stronger for it (Strength::LAZINESS)
    static constexpr int strength = Strength::LAZINESS;
    static constexpr Moment moment = Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH;
};
struct LazinessWon {      // «…а, ну его»: AirbrushStay after all, and worse than saying so at breakfast (−1 in all with the +1)
    static constexpr Delta delta { .papikOpenToWorld = -2 };
};
}   // namespace story::world::workshop

// 02_world/01_wedding (continued)
namespace world::wedding {

struct Result {
    Mei mei;
    OnlyOption onlyOption;
    NikaCall nikaCall;
    workshop::Airbrush airbrush;
    workshop::Evening evening;
    workshop::NotReal notReal;
    workshop::NoteChoice note;

    [[nodiscard]] bool meiCalled() const { return !std::holds_alternative<MeiNotOffered>(mei); }
    [[nodiscard]] bool meiSawFace() const { return std::holds_alternative<MeiVideo>(mei); }
    [[nodiscard]] bool nikaHeard() const { return std::holds_alternative<NikaHeard>(nikaCall); }
    /// He went to the workshop: Irina's circle, the hood and Yara exist on this route.
    [[nodiscard]] bool workshop() const { return std::holds_alternative<workshop::AirbrushGo>(airbrush); }
    [[nodiscard]] bool yaraHelmet() const { return went([](const workshop::AirbrushGo& go) { return std::holds_alternative<workshop::YaraHelmet>(go.yara); }); }
    [[nodiscard]] bool irinaSawLap() const { return went([](const workshop::AirbrushGo& go) { return std::holds_alternative<workshop::LapStay>(go.lap); }); }
    [[nodiscard]] bool paintedKamori() const { return std::holds_alternative<workshop::EveningPortrait>(evening); }
    [[nodiscard]] bool list14() const { return std::holds_alternative<workshop::NotRealList14>(notReal); }

private:
    template <typename F>
    [[nodiscard]] bool went(F&& f) const {
        const auto* go = std::get_if<workshop::AirbrushGo>(&airbrush);
        return go && f(*go);
    }
};
}   // namespace story::world::wedding

// 02_world/03_interlude3
namespace world::interlude3 {

// А. «Оракул»: write «жаль не настоящая» into the diary or not
struct PhraseWrote {
    static constexpr Diary diary = Diary::NOT_REAL;
};
struct PhraseErased {};   // «стереть боль заранее»
using Phrase = std::variant<PhraseWrote, PhraseErased>;

// Б.4 «Заметки» — not a choice: what she reads depends on L.notesAboutKuni(); apply the matching one
struct NotesKind {   // ≥ 2 notes about her
    static constexpr Delta delta { .kunisCharacterDevelopment = +1 };
};
struct NotesOne {
    static constexpr Delta delta { .kunisCharacterDevelopment = +1 };
};
struct NotesNone {   // «у Ники есть научрук. у Яры есть шлем. у меня есть… провод»
    static constexpr Delta delta { .kunisCharacterDevelopment = -1 };
};
using NotesSeen = std::variant<NotesKind, NotesOne, NotesNone>;
// …if world::wedding::Result.list14 she also reads «14. настоящая»: kuni −1 (apply by hand).

// Б.4 Nika's unread «спишь? я тоже нет»
struct NikaLeave {};
struct NikaRead {   // → ch5: «ты в ту ночь прочитал и не ответил»
    static constexpr auto remembers = &nika;
};
using ReadNika = std::variant<NikaLeave, NikaRead>;

// Б.5 «Сантиметр» — отступить / подразнить / остаться, for Kuni
struct FreezeStill {};   // canon
struct FreezeBlow {      // blows into his ear — he blames the cat
    static constexpr Delta delta { .kunisCharacterDevelopment = +1 };
};
struct FreezeTouch {   // a finger on his knuckle: «…кунь?»
    static constexpr auto remembers = &he;
    static constexpr Delta delta { .kunisCharacterDevelopment = +1 };
    static constexpr Moment moment = Moment::KUNI_TOUCHED_PAPIK_IN_THE_DARK;
};
struct FreezeServe {   // «Чем я могу вам помочь?» — hands him the cable like a servant. Shown only at self ≤ −3.
    static constexpr Delta delta { .kunisCharacterDevelopment = -2 };
};
using Freeze = std::variant<FreezeStill, FreezeBlow, FreezeTouch, FreezeServe>;

struct Result {
    Phrase phrase;
    NotesSeen notesSeen;
    ReadNika readNika;
    Freeze freeze;
    // The choker («застегнуть ей самому / отдать в руки») is the morning of chapter 5: world::care::Result.choker.

    [[nodiscard]] bool wrotePhrase() const { return std::holds_alternative<PhraseWrote>(phrase); }
    [[nodiscard]] bool readNikaMessage() const { return std::holds_alternative<NikaRead>(readNika); }
    [[nodiscard]] bool touched() const { return std::holds_alternative<FreezeTouch>(freeze); }
    [[nodiscard]] bool served() const { return std::holds_alternative<FreezeServe>(freeze); }
};
}   // namespace story::world::interlude3



}   // namespace story
