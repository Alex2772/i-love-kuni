#pragma once

/**
 * @file
 * @brief Events of folder `ch5/`: chapter 8 «Запертая комната» and interlude IV «Вторая».
 * @details Docs: docs/chapters/05-locked-room.md, 05n-second.md. The first alternative is the canon one.
 */
#include "story/events/Ch4.h"

namespace story {

// 02_world/04_care
namespace world::care {

// 5.1 the choker left at the Oracle after «Невидимка» (docs/chapters/04n-invisible.md Б.7)
struct ChokerByHim {   // his fingers at her neck, the bell rings (→ ch6: no bell on the Second, he knows the sound)
    static constexpr Moment moment = Moment::PAPIK_FASTENED_KUNIS_CHOKER;
};
struct ChokerToHer {   // «сама»
    static constexpr Delta delta { .papikPerceivesKuniAsDaughter = -1 };
};
using Choker = std::variant<ChokerByHim, ChokerToHer>;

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
    static constexpr Moment moment = Moment::PAPIK_ASKED_KUNI_IF_SHE_ATE;
};
using Food = std::variant<FoodAte, FoodSnap, FoodAskedIfAte>;

// 5.4 / 5.10 he books the dentist himself (care ≥ 4 after the soup, or the note «записаться к стоматологу»)
struct DentistBooked {
    static constexpr Delta delta { .papikSelfCare = +1 };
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
    // Her «ты где? суп стынет» waits unread: the soup goes cold (the owner, 2026-12-21: a trade that reads)
    static constexpr auto remembers = &yara;
    static constexpr Delta delta { .papikBondToKuni = -1, .papikBondToYara = +2 };
};
using Stroke = std::variant<StrokeSteady, StrokeLook>;

/// The paint Saturday: what he showed her at the till and how the line went.
struct PaintDay {
    YaraShop shop;
    Stroke stroke;
};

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

// 5.9 the end of her call: «приезжай как-нибудь». The first time he is offered the move (the real one is ch7: after the
// guest trip, «Переехать» and both bosses); the button runs away from the cursor (kn::runaway). He thinks «херовая идея»
// either way. The ch7 runaway and the bosses are the breaks (2026-12-03, Q2 of the ch7 refactor); only her ch11 call
// remembers which answer he gave (Moment::PAPIK_TOLD_NIKA_LETS_SEE)
struct MoveLater {   // «Посмотрим.» (ch11 Nika's call quotes it: «только не говори опять «посмотрим»», 05_one_shirt/Nika.cpp)
    static constexpr Moment moment = Moment::PAPIK_TOLD_NIKA_LETS_SEE;
};
struct MoveYes {};     // «А если я перееду к тебе?»
using NikaMove = std::variant<MoveLater, MoveYes>;

// 5.9 if world::interlude3::Result.readNikaMessage: «ты в ту ночь прочитал и не ответил»
struct CoverNotMe {};   // «это не я» — «а кто, кот?»
struct CoverHer {       // «да, извини, уснул» — Kuni knows he covered her
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
using Cover = std::variant<CoverHer, CoverNotMe>;

// 5.9б «Мэй: голосовое» — only if world::wedding::Result.meiCalled. A late voice message in Russian (42 s); she remembers his cat, his sister
// and what he said on the call. Nobody asks for anything: that is the point.
struct MeiMissed {   // «и я скучаю. правда»
    static constexpr Delta delta { .papikBondToMei = +1, .papikOpenToWorld = +1 };
};
struct MeiSlow {   // «давай не торопиться» — she answers «конечно. я никуда не спешу»
    static constexpr Delta delta { .papikOpenToWorld = +1 };
};
using MeiChat = std::variant<MeiMissed, MeiSlow>;

// He is out of the house without her: the paint shop circle, the second Saturday and the edge day all raise it (read in the hood / Moscow chapters)
struct LeftKuniAtHome {
    static constexpr Moment moment = Moment::PAPIK_LEFT_KUNI_AT_HOME_AT_LEAST_ONCE;
};
}   // namespace story::world::care

// 03_memory/02_locked
namespace memory::locked {

// 5.2 «Дверь»
struct DoorTold {   // open and tell (vera_told)
    static constexpr Delta delta { .papikBondToKuni = +1 };
};
struct DoorNotYours {   // «не твоё дело» — she sits at the door all night
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikBondToKuni = -1 };
    static constexpr Moment moment = Moment::KUNI_SAT_AT_PAPIKS_DOOR;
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
}   // namespace story::memory::locked

// 02_world/05_second_week
namespace world::second_week {

// 5.5 «Ванная» — отступить / подразнить / остаться / тормоз (stay blocked at daughter ≥ 6)
struct HairStay {   // she dries his hair: «не дёргайся» — «сам не дёргайся»
    static constexpr bool flirt = true;
    static constexpr Delta delta { .papikBondToKuni = +2 };
    static constexpr Moment moment = Moment::KUNI_DRIED_PAPIKS_HAIR;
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
    static constexpr Moment moment = Moment::PAPIK_ASKED_KUNI_IF_TIRED_OVER_BATHTUB;
};
using Hair = std::variant<HairStay, HairTease, HairBack, HairBrake>;

// 5.6 «Родители» (voice only)
struct ParentsJoke {   // canon: «мам, я занят, потом»
    static constexpr Delta delta { .papikBondToKuni = -1 };
};
struct ParentsGirlfriend {};   // «у меня есть девушка»: «а как зовут?» is the next choice (ParentsName), if there is anyone to name
struct ParentsDrop {
    static constexpr Delta delta { .papikOpenToWorld = -1 };
};
using ParentsAnswer = std::variant<ParentsJoke, ParentsGirlfriend, ParentsDrop>;

// 5.6 «а как зовут?»: a girl is offered by her bond (Thresholds::parents*), Yara also only if he met her (ch4.workshop())
struct ParentsKuni {   // «…Куни». Her ears go up.
    static constexpr auto remembers = &kuni;
    static constexpr Delta delta { .papikBondToKuni = +2, .papikPerceivesKuniAsDaughter = -2 };
    static constexpr Moment moment = Moment::PAPIK_TOLD_PARENTS_ABOUT_GIRLFRIEND_KUNI;   // mum's «Только имя у неё странное.» in the epilogues is this name
};
struct ParentsNika {   // Kuni is in the room and hears another name (the frame shows it: no toast)
    static constexpr Delta delta { .papikBondToKuni = -1, .papikBondToNika = +1 };
};
struct ParentsYara {
    static constexpr Delta delta { .papikBondToKuni = -1, .papikBondToYara = +1 };
};
struct ParentsMei {
    static constexpr Delta delta { .papikBondToKuni = -1, .papikBondToMei = +1 };
};
struct ParentsNobody {   // «…никого. Шучу.»: nobody passed by bond (then not asked at all), or he backs out himself
    static constexpr Delta delta { .papikBondToKuni = -1 };
};
using ParentsName = std::variant<ParentsKuni, ParentsNika, ParentsYara, ParentsMei, ParentsNobody>;

using Parents = std::variant<ParentsJoke, ParentsDrop, ParentsKuni, ParentsNika, ParentsYara, ParentsMei, ParentsNobody>;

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

// 5.7 after YaraRight, «а ты чем живёшь?» — «я точно не программист.» — «ахах, ты выглядишь буквально как компуктерщик!»
// (Workshop.cpp aboutHim). The edge day quotes it: «держи. ты ж кодер, у тебя руки для красоты.» (EdgeDay.cpp yaraFlea).
struct CoderToldYara {
    static constexpr Moment moment = Moment::PAPIK_TOLD_YARA_HE_IS_A_CODER;
};

// 5.7 🔍 he noted «синий металлик» in ch4 (Note::YARA_HELMET) and guesses the colour: she laughs, short
struct YaraColour {
    static constexpr Delta delta { .papikBondToYara = +1 };
};

// 5.7б «Пять минут»: after the circle Irina sits at the wheel and does not turn the key. «эти пять минут — мои».
// What he does with her five minutes is one of the reasons she quits in ch7 (chapter7: irinaQuit).
struct FiveSit {   // sits through them in silence: «спасибо, что не спросил»
    static constexpr auto remembers = &irina;
    static constexpr Moment moment = Moment::PAPIK_SAT_FIVE_MINUTES_WITH_IRINA;
};
struct FiveAsk {   // «а себе ты это сказать можешь?» (about Yara's «бросила, что не её»)
    static constexpr auto remembers = &irina;
    static constexpr Delta delta { .papikOpenToWorld = +1 };
    static constexpr Moment moment = Moment::PAPIK_ASKED_IRINA_TO_SAY_IT_TO_HERSELF;
};
struct FiveGo {   // «поехали, поздно»: she turns the key, the minutes are over at the second one
    static constexpr Delta delta { .papikOpenToWorld = -1 };
};
using Five = std::variant<FiveSit, FiveAsk, FiveGo>;

// 5.8б «Ника: ютуб на двоих»: a screen-share evening, three videos with veiled Russian youtubers, no romance. Then she
// shows him her diploma (a 3D model of an abandoned dorm) because there is nobody else to show it to.
// The two they laugh or scream at together bring them closer; the bunker she only sits through (the author, 2026-11-30).
struct WatchHundred {   // «+100400» «ТОП ФЕЙЛОВ НЕДЕЛИ»: the weekly top of fails, they laugh in sync
    static constexpr Delta delta { .papikBondToNika = +1 };
};
struct WatchBlaster {   // «Ваня Бластер»: eats bunker rations with a sapper's face; she is unimpressed
};
struct WatchHorror {    // «лучшийфнафер31» «ЧЕМОДАННЫЕ АНИМАТРОНИКИ»: a horror playthrough, both flinch
    static constexpr Delta delta { .papikBondToNika = +1 };
};
using NikaWatch = std::variant<WatchHundred, WatchBlaster, WatchHorror>;

struct DiplomaLook {   // «покажи» — he notices the lit window, and she says «я нарочно»
    static constexpr Delta delta { .papikBondToNika = +1, .papikOpenToWorld = +1 };
};
struct DiplomaLater {};   // «давай завтра»
using NikaDiploma = std::variant<DiplomaLook, DiplomaLater>;

// «слушай, а я пикми?» after the diploma (author 2026-11-30): only «да» or «нет», then always his «а почему ты спрашиваешь?»
// and her «да просто… не знаю», twirling her hair
struct PickMeYes {   // «Да»
    static constexpr Delta delta { .papikBondToNika = -1 };
};
struct PickMeNo {    // «Нет»
    static constexpr Delta delta { .papikBondToNika = +1 };
};
using PickMe = std::variant<PickMeYes, PickMeNo>;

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

// 5.11б «Мэй: ты же трейдер» (chapter 8, only if world::wedding::Result.meiCalled): her office has gone mad over crypto, and she asks
// him, who trades shitcoins (ch2/ch3 seeds, the ch4 call), for advice. The seed of ch7 «давай вместе вложим»: the answer
// she likes is the expert's one, and she flatters it (author 2026-12-01: «лесть его компетентности»).
struct MeiTips {   // his trader's advice («ставь шорт сейчас…») — «ты лучший) я бы без тебя потерялась»
    static constexpr Delta delta { .papikBondToMei = +1 };
};
struct MeiCasino {};   // «Не лезь. Это казино» — «ой, какой серьёзный) ладно, не полезу. без тебя точно нет»
using MeiAsk = std::variant<MeiTips, MeiCasino>;
}   // namespace story::world::second_week

// 03_memory/01_warmth
namespace memory::warmth {

// «тепло» (interlude after the new chapter 5): the last diary entry before «На краю контекста». She chooses what to
// write, as in every diary scene; every entry is about the heat she has no answer for, so it is the same Diary::WARMTH (the
// memory boundary: 03_memory/04_edge/EdgeAlarm.cpp oldPages, 99_endings/paw/EpiloguePaw.cpp)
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
}   // namespace story::memory::warmth

// 02_world/04_care (continued)
namespace world::care {

/// The airbrush Saturday of chapter 6: the paint shop, Yara's «юрфак», Irina's five minutes. Only if he went to the
/// workshop in chapter 5 (world::wedding::Result.workshop): staying home cut the airbrush out of the story.
struct Saturday {
    PaintDay paint;
    AOptional<second_week::Yara> yara;   // none if he never talked to her (no PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA)
    second_week::Five five;
};

struct Result {
    Choker choker;
    memory::locked::Door door;
    memory::locked::Vera vera;
    Food food;
    second_week::Hair hair;
    second_week::Parents parents;
    Daughter daughter;
    NikaCheck nikaCheck;
    AOptional<Cover> cover; // only if world::interlude3::Result.readNikaMessage
    AOptional<MeiChat> mei; // only if world::wedding::Result.meiCalled
    AOptional<second_week::MeiAsk> meiAsk;   // only if world::wedding::Result.meiCalled (chapter 8)
    AOptional<Saturday> saturday;   // only if world::wedding::Result.workshop
    AOptional<second_week::NikaWatch> watch;   // only if papikBondToNika ≥ 1
    second_week::NoteChoice note;
    bool dentist = false;   // he booked the dentist (5.4 at care ≥ 4, or after the note)

    [[nodiscard]] bool chokerByHim() const { return std::holds_alternative<ChokerByHim>(choker); }
    [[nodiscard]] bool whoThen() const { return std::holds_alternative<DaughterWhoThen>(daughter); }
    [[nodiscard]] bool toldParents() const { return std::holds_alternative<second_week::ParentsKuni>(parents); }
 /// «у меня есть девушка» → the girl he named to mum (Куни, Ника, Яра or Мэй); none for «мам, я занят», the dropped call
 /// and «…никого. Шучу». Read by: ParentMeet (mum's «фотку пришли», dad's «а Ника эта твоя» on the balcony).
    [[nodiscard]] AOptional<AStringView> girlNamedToMum() const {
        if (std::holds_alternative<second_week::ParentsKuni>(parents)) return AStringView("Куни");
        if (std::holds_alternative<second_week::ParentsNika>(parents)) return AStringView("Ника");
        if (std::holds_alternative<second_week::ParentsYara>(parents)) return AStringView("Яра");
        if (std::holds_alternative<second_week::ParentsMei>(parents)) return AStringView("Мэй");
        return std::nullopt;
    }
 /// He named a girl to mum (girlNamedToMum). Read by: PseudoEndings (pseudoKamori: mum's text on his phone).
    [[nodiscard]] bool namedAGirlToParents() const { return girlNamedToMum().hasValue(); }
 /// He opened the room and told her about Vera (DoorTold, or through the door DoorSilent); «не твоё дело» = he told nothing.
 /// Read by: EdgeEvening (edgeTaskManager), Race (awake).
    [[nodiscard]] bool toldAboutVera() const { return !std::holds_alternative<memory::locked::DoorNotYours>(door); }
    [[nodiscard]] bool veraShown() const { return std::holds_alternative<memory::locked::VeraShown>(vera); }
    [[nodiscard]] bool meiTips() const { return meiAsk && std::holds_alternative<second_week::MeiTips>(*meiAsk); }
    [[nodiscard]] bool meiGift() const { return meiAsk.hasValue(); }   // the parcel came right before her question (02_world/05_second_week/MeiGift.cpp)
    [[nodiscard]] bool workshop() const { return saturday.hasValue(); }   // world::wedding::Result.workshop: he went in ch5
    [[nodiscard]] bool yaraRight() const { return saturday && saturday->yara && std::holds_alternative<second_week::YaraRight>(*saturday->yara); }
};
}   // namespace story::world::care

/// 🌙 «честно» (03_memory/03_race/Race.cpp), Kuni's night (her chapter: story/tests/mechanics/PovTest.cpp names the interludes hers): nitro_dev from the chats asks
/// her to try his space racing game (kn::race).
// 03_memory/03_race
namespace memory::race {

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
    static constexpr Moment moment = Moment::KUNI_PRAISED_NITRO_RACE;
};
struct Awesome {   // «игра заебись»: the same praise, said shorter
    static constexpr Moment moment = Moment::KUNI_PRAISED_NITRO_RACE;
};
struct Trashed {   // «игра говно»
    static constexpr Moment moment = Moment::KUNI_TRASHED_NITRO_RACE;
};
struct Laggy {   // «игра лагает» (only if it did: under kn::kart::LAGGY_FPS)
    static constexpr Moment moment = Moment::KUNI_TRASHED_NITRO_RACE;
};
using Feedback = std::variant<Praised, Awesome, Trashed, Laggy>;
}   // namespace story::memory::race



}   // namespace story
