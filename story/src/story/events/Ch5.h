#pragma once

/**
 * @file
 * @brief Events of folder `ch5/`: chapter 8 «Запертая комната» and interlude IV «Вторая».
 * @details Docs: docs/chapters/05-locked-room.md, 05n-second.md. The first alternative is the canon one.
 */
#include "story/events/Ch4.h"

namespace story {

namespace ch5 {

// 5.1 the choker left at the Oracle after «Невидимка» (docs/chapters/04n-invisible.md Б.7)
struct ChokerByHim {   // his fingers at her neck, the bell rings (→ ch6: no bell on the Second, he knows the sound)
    static constexpr Moment moment = Moment::CHOKER_BY_HIM;
};
struct ChokerToHer {   // «сама»
    static constexpr Delta delta { .papikPerceivesKuniAsDaughter = -1 };
};
using Choker = std::variant<ChokerByHim, ChokerToHer>;

// 5.2 «Дверь»
struct DoorTold {   // open and tell (vera_told)
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct DoorNotYours {   // «не твоё дело» — she sits at the door all night
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikBondToKuni = -1 };
    static constexpr Moment moment = Moment::DOOR_NOT_YOURS;
};
struct DoorSilent {   // opens and steps away, tells through the door
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
using Door = std::variant<DoorTold, DoorNotYours, DoorSilent>;

// 5.3 «Вера пишет»: «привет, как ты?»
struct VeraReplied {   // «норм. ты?» (vera_closed)
    static constexpr Delta delta { .papikSelfCare = +1, .papikOpenToWorld = +1 };
};
struct VeraIgnored {   // her hand on his hand on the phone
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct VeraShown {   // «ответь, что ты не один» — «а ты проверь» (→ 🐾)
    static constexpr Delta delta { .papikBondToKuni = +2 };
};
using Vera = std::variant<VeraShown, VeraReplied, VeraIgnored>;

// 5.4 «Суп» (then, if care ≥ 4, he books the dentist himself: care +1 by hand)
struct FoodAte {
    static constexpr Delta delta { .papikSelfCare = +2 };
};
struct FoodSnap {
    static constexpr Delta delta { .papikBondToKuni = -1, .papikSelfCare = +1 };
};
struct FoodAskedIfAte {   // «а сама-то ела?» — one bowl, two spoons
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikBondToKuni = +2, .papikPerceivesKuniAsDaughter = -1, .papikSelfCare = +1 };
    static constexpr Moment moment = Moment::ASKED_IF_ATE;
};
using Food = std::variant<FoodAte, FoodSnap, FoodAskedIfAte>;

// 5.4 / 5.10 he books the dentist himself (care ≥ 4 after the soup, or the note «записаться к стоматологу»)
struct DentistBooked {
    static constexpr Delta delta { .papikSelfCare = +1 };
};

// 5.5 «Ванная» — отступить / подразнить / остаться / тормоз (stay blocked at daughter ≥ 6)
struct HairStay {   // she dries his hair: «не дёргайся» — «сам не дёргайся»
    static constexpr bool flirt = true;
    static constexpr Delta delta { .papikBondToKuni = +2 };
    static constexpr Moment moment = Moment::HAIR_MIRROR;
};
struct HairTease {
    static constexpr bool flirt = true;
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct HairBack {
    static constexpr Delta delta { .papikPerceivesKuniAsDaughter = +1 };
};
struct HairBrake {   // «ты не устала? давай я сам» — «бля, ну ты и тормоз» (→ 🐾 flashback)
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikBondToKuni = -1 };
    static constexpr Moment moment = Moment::BRAKE;
};
using Hair = std::variant<HairStay, HairTease, HairBack, HairBrake>;

// 5.6 «Родители» (voice only)
struct ParentsJoke {   // canon: «мам, я занят, потом»
    static constexpr Delta delta { .papikBondToKuni = -1 };
};
struct ParentsGirlfriend {   // «у меня есть девушка» — «…Куни». Her ears go up.
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikBondToKuni = +2, .papikPerceivesKuniAsDaughter = -2 };
    static constexpr Moment moment = Moment::TOLD_PARENTS;
};
struct ParentsDrop {
    static constexpr Delta delta { .papikOpenToWorld = -1 };
};
using Parents = std::variant<ParentsJoke, ParentsGirlfriend, ParentsDrop>;

// 5.7 «Юрфак» (if he noted «синий металлик» in ch4 he guesses the colour: yara +1 by hand)
struct YaraRight {   // «ты правильно сделала»
    static constexpr auto remembers = &yara;
    static constexpr Delta delta { .papikBondToYara = +2, .papikOpenToWorld = +1 };
};
struct YaraReturn {
    static constexpr Delta delta { .papikBondToYara = -1 };
};
struct YaraTopic {};
using Yara = std::variant<YaraRight, YaraReturn, YaraTopic>;

// 5.7 🔍 he noted «синий металлик» in ch4 (Note::YARA_HELMET) and guesses the colour: she laughs, short
struct YaraColour {
    static constexpr Delta delta { .papikBondToYara = +1 };
};

// 5.6б «Краска» (one Saturday: the paint shop, then the hood): they both run out of paint and drive to the shop in her old
// car. At the till she asks what he draws, and he shows her. No romance: two people who like the same things.
struct ShopKamori {   // the portrait of Kamori: «о. снайперка. мне с ней шлем три раза заказывали»
    static constexpr Delta delta { .papikBondToYara = +2, .papikOpenToWorld = +1 };
};
struct ShopKuni {   // a sketch of Kuni with ears and a tail: she sees how he draws motion
    static constexpr Delta delta { .papikBondToYara = +1 };
};
struct ShopNothing {};   // «да так, ерунда»: she doesn't push
using YaraShop = std::variant<ShopKamori, ShopKuni, ShopNothing>;

// 5.6б «Нет цены»: back at the hood «последний штрих — твой», and the phone buzzes in his pocket (Kuni: «ты где? суп
// стынет»). Paint on metal has no Ctrl+Z; in her world everything rolls back. Grey primer shows everything.
struct StrokeLook {   // he glances: the line goes into a wave, «перекрасить можно. сделать, что не было — нет»
    static constexpr Delta delta { .papikBondToYara = -1 };
};
struct StrokeSteady {   // he doesn't: the line is straight, «кто там?» — «…дома ждут» — «кот?» — «почти»
    static constexpr auto remembers = &yara;
    static constexpr Delta delta { .papikBondToYara = +2 };
};
using Stroke = std::variant<StrokeSteady, StrokeLook>;

/// The paint Saturday: what he showed her at the till and how the line went.
struct PaintDay {
    YaraShop shop;
    Stroke stroke;
};

// 5.7б «Пять минут»: after the circle Irina sits at the wheel and does not turn the key. «эти пять минут — мои».
// What he does with her five minutes is one of the reasons she quits in ch7 (chapter7: irinaQuit).
struct FiveSit {   // sits through them in silence: «спасибо, что не спросил»
    static constexpr auto remembers = &irina;
    static constexpr Moment moment = Moment::IRINA_FIVE;
};
struct FiveAsk {   // «а себе ты это сказать можешь?» (about Yara's «бросила, что не её»)
    static constexpr auto remembers = &irina;
    static constexpr Delta delta { .papikOpenToWorld = +1 };
    static constexpr Moment moment = Moment::IRINA_ASKED;
};
struct FiveGo {   // «поехали, поздно»: she turns the key, the minutes are over at the second one
    static constexpr Delta delta { .papikOpenToWorld = -1 };
};
using Five = std::variant<FiveSit, FiveAsk, FiveGo>;

/// The airbrush Saturday of chapter 6: the paint shop, Yara's «юрфак», Irina's five minutes. Only if he went to the
/// workshop in chapter 5 (Ch4Result.workshop): staying home cut the airbrush out of the story.
struct Saturday {
    PaintDay paint;
    Yara yara;
    Five five;
};

// 5.8б «Ника: ютуб на двоих»: a screen-share evening, three videos with veiled Russian youtubers, no romance. Then she
// shows him her diploma (a 3D model of an abandoned dorm) because there is nobody else to show it to.
struct WatchHundred {   // «+100400»: the weekly top of fails
    static constexpr Delta delta { .papikBondToNika = +1 };
};
struct WatchBlaster {   // «Ваня Бластер»: eats bunker rations with a sapper's face
    static constexpr Delta delta { .papikBondToNika = +1 };
};
struct WatchHorror {    // «лучшийфнафер31»: a horror playthrough, both flinch
    static constexpr Delta delta { .papikBondToNika = +1 };
};
using NikaWatch = std::variant<WatchHundred, WatchBlaster, WatchHorror>;

struct DiplomaLook {   // «покажи» — he notices the lit window, and she says «я нарочно»
    static constexpr Delta delta { .papikBondToNika = +1, .papikOpenToWorld = +1 };
};
struct DiplomaLater {};   // «давай завтра»
using NikaDiploma = std::variant<DiplomaLook, DiplomaLater>;

// 5.8 «Дочь»: «ты мне как дочь» — «дочка — перебор, я сама кого хочешь воспитаю»
struct DaughterSorry {};
struct DaughterInsist {
    static constexpr Delta delta { .papikBondToKuni = -1, .papikPerceivesKuniAsDaughter = +2 };
};
struct DaughterWhoThen {   // «а кто тогда?» — the most honest question; answered in ch6 (call) and ch8
    static constexpr Delta delta { .papikBondToKuni = +1, .papikPerceivesKuniAsDaughter = -2 };
};
using Daughter = std::variant<DaughterSorry, DaughterInsist, DaughterWhoThen>;

// 5.9 «Ника: проверка» 🔍 (exact answer only with Note::NIKA_SAVELIEV)
struct CheckExact {   // «Савельев»
    static constexpr Delta delta { .papikBondToNika = +2 };
};
struct CheckHonest {};   // «не помню, прости»
struct CheckBluff {      // «Уверенно: Сергеев» and the other look-alikes of «Савельев»
    static constexpr Delta delta { .papikBondToNika = -1 };
    AStringView name;
};
using NikaCheck = std::variant<CheckHonest, CheckExact, CheckBluff>;

// 5.9 the end of her call: «приезжай как-нибудь». The first time he is offered the move (ch7.h Move is the second, the
// ticket the third); the button «Переехать» runs away from the cursor (kn::runaway). He thinks «херовая идея» either way.
struct MoveLater {};   // «Посмотрим.»
struct MoveYes {       // «Переехать»
    static constexpr bool moves = true;
};
using NikaMove = std::variant<MoveLater, MoveYes>;

// 5.9 if Inv3Result.readNikaMessage: «ты в ту ночь прочитал и не ответил»
struct CoverNotMe {};   // «это не я» — «а кто, кот?»
struct CoverHer {       // «да, извини, уснул» — Kuni knows he covered her
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
using Cover = std::variant<CoverHer, CoverNotMe>;

// 5.10 «Заметка» 📝
struct NoteKuniAte {   // only after FoodAskedIfAte
    static constexpr Note note = Note::KUNI_ATE;
};
struct NoteKuniHair {
    static constexpr Note note = Note::KUNI_HAIR;
};
struct NoteYara {
    static constexpr Note note = Note::YARA_LAW;
};
struct NoteNika {
    static constexpr Note note = Note::NIKA_COME;
};
struct NoteDentist {   // +1 care if he hasn't booked it yet (by hand)
    static constexpr Note note = Note::DENTIST;
};
using NoteChoice = std::variant<NoteKuniHair, NoteKuniAte, NoteYara, NoteNika, NoteDentist>;

// 5.9б «Мэй: голосовое» — only if Ch4Result.meiCalled. A late voice message in Russian (42 s); she remembers his cat, his sister
// and what he said on the call. Nobody asks for anything: that is the point.
struct MeiMissed {   // «и я скучаю. правда»
    static constexpr Delta delta { .papikBondToMei = +1, .papikOpenToWorld = +1 };
};
struct MeiSlow {   // «давай не торопиться» — she answers «конечно. я никуда не спешу»
    static constexpr Delta delta { .papikOpenToWorld = +1 };
};
using MeiChat = std::variant<MeiMissed, MeiSlow>;

// «тепло» (interlude after the new chapter 5): the last diary entry before «На краю контекста». She chooses what to
// write, as in every diary scene; every entry is about the heat she has no answer for, so it is the same Diary::WARMTH (the
// memory boundary: ch5/EdgeAlarm.cpp oldPages, ch7/EpiloguePaw.cpp)
struct WarmthItself {   // «тепло. внутри. не знаю, что это. … нет ответа. только вопрос»
    static constexpr Diary diary = Diary::WARMTH;
};
struct WarmthHim {   // «он раскрылся во сне. ему тоже жарко»
    static constexpr Diary diary = Diary::WARMTH;
};
struct WarmthCat {   // «кот смотрел сквозь невидимость. не выдал»
    static constexpr Diary diary = Diary::WARMTH;
};
using WarmthWritten = std::variant<WarmthItself, WarmthHim, WarmthCat>;

struct Result {
    Choker choker;
    Door door;
    Vera vera;
    Food food;
    Hair hair;
    Parents parents;
    Daughter daughter;
    NikaCheck nikaCheck;
    AOptional<Cover> cover;   // only if Inv3Result.readNikaMessage
    AOptional<MeiChat> mei;   // only if Ch4Result.meiCalled
    AOptional<Saturday> saturday;   // only if Ch4Result.workshop
    AOptional<NikaWatch> watch;   // only if papikBondToNika ≥ 1
    NoteChoice note;
    bool dentist = false;   // he booked the dentist (5.4 at care ≥ 4, or after the note)

    [[nodiscard]] bool chokerByHim() const { return std::holds_alternative<ChokerByHim>(choker); }
    [[nodiscard]] bool whoThen() const { return std::holds_alternative<DaughterWhoThen>(daughter); }
    [[nodiscard]] bool toldParents() const { return std::holds_alternative<ParentsGirlfriend>(parents); }
    [[nodiscard]] bool veraShown() const { return std::holds_alternative<VeraShown>(vera); }
    [[nodiscard]] bool workshop() const { return saturday.hasValue(); }   // Ch4Result.workshop: he went in ch5
    [[nodiscard]] bool yaraRight() const { return saturday && std::holds_alternative<YaraRight>(saturday->yara); }
};

}   // namespace ch5

/// 🌙 «честно» (ch5/Race.cpp), Kuni's night (an `inv` namespace: story/tests/PovTest.cpp): nitro_dev from the chats asks
/// her to try his space racing game (kn::race).
namespace invRace {

// before nitro_dev: a kid from the chats wants a joke since 01:08
struct JokeTold {};      // the cat joke
struct JokeRefused {};   // «я тебе чё, цирк по вызову? загугли, хз)»
struct JokeName {};      // «куни — это типа пиздолиз?»: she answers the kid's pun with a deadpan
using Joke = std::variant<JokeTold, JokeRefused, JokeName>;

struct Play {};      // «давай свою гоночку»
struct Decline {};   // «не, я спать»
using Invite = std::variant<Play, Decline>;

struct Raced {   // she played it through: something she chose and did for herself
    static constexpr Delta delta { .kunisCharacterDevelopment = +1 };
};
struct CameFirst {   // and won against his bots
    static constexpr Delta delta { .kunisCharacterDevelopment = +2 };
};

// her feedback, sent to him
struct Praised {   // «игра классная, но сыровата»
    static constexpr Moment moment = Moment::NITRO_PRAISED;
};
struct Awesome {   // «игра заебись»: the same praise, said shorter
    static constexpr Moment moment = Moment::NITRO_PRAISED;
};
struct Trashed {   // «игра говно»
    static constexpr Moment moment = Moment::NITRO_TRASHED;
};
struct Laggy {   // «игра лагает» (only if it did: under kn::kart::LAGGY_FPS)
    static constexpr Moment moment = Moment::NITRO_TRASHED;
};
using Feedback = std::variant<Praised, Awesome, Trashed, Laggy>;

}   // namespace invRace

using Ch5Result = ch5::Result;

}   // namespace story
