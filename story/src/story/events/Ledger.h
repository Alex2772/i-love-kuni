#pragma once

/**
 * @file
 * @brief What the game carries between chapters (docs/STORY_ARCH.md, «Сквозное состояние»).
 * @details
 * Two kinds of state flow through the story:
 * - **Results** (`story::<act>::<chapter>::Result` in `events/ChN.h`): what the player chose in a chapter, as typed
 *   events. A scene that depends on a choice takes the Result as an argument.
 * - **Ledger**: the few things that accumulate across the whole game and are checked by thresholds far away:
 *   hidden bonds (`papikBondToKuni`, `kunisCharacterDevelopment`, … from docs/MECHANICS.md §3), the forbidden-name game, Papik's notes, Kuni's diary
 *   and the moments that chapter 10 recalls (none is ever erased).
 *
 * The ledger is changed declaratively: an event type says what it does, and `Ledger::apply` does it.
 * ```cpp
 * struct Shirt {
 *     static constexpr auto remembers = &kuni;          // toast (engine)
 *     static constexpr Delta delta { .papikBondToKuni = +1 };      // bonds
 *     static constexpr Moment moment = Moment::PAPIK_GAVE_KUNI_HIS_SHIRT;   // a moment that can be recalled / erased
 * };
 * auto a = co_await choose<meeting::rain::Approach>(L, { ... });   // = kn::choice + L.apply(a)
 * ```
 * Supported static members: `delta`, `moment`, `note`, `diary`, `flirt` (he played back: counts for the night), `nameStyle` (a reaction to ■■■■, counts one use),
 * `names` (she used ■■■■ that many times), `grey` (the Assistant's template answer), `breaks` (a Habit), `strength` (the
 * strength a won clicker gave, story::Strength), `dead` (Kuni died: events/KuniDies.cpp), `party` (he came to Barsuk's
 * Friday: events/OneParty.cpp).
 * After it is applied, every event is told to its listeners (`KN_ON`, events/On.h).
 * Thresholds that read the ledger live in one place: `events/Endings.h` (`Thresholds`).
 */

#include <AUI/Util/Assert.h>
#include <kn/Runaway.h>
#include <kn/EditorHint.h>
#include <kn/Story.h>

#include "story/events/On.h"

#include <magic_enum.hpp>

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <initializer_list>
#include <variant>
#include <cstdio>
#include <cstdlib>

namespace story {

// ---------------------------------------------------------------------------------------------------------------------
// Bonds (docs/MECHANICS.md §3)

/// Hidden parameters. Start values: docs/chapters/01-rain.md.
/// **Who may move what (docs/MECHANICS.md §3 «Чьи это поля»).** His chapters are Papik's POV, the interludes are
/// Kuni's. A player must not be able to «win» one side by playing the other (go in as Kuni and answer «да» to
/// romance, go in as Papik and decide who she is). `story/tests/mechanics/PovTest.cpp` checks it on every event.
struct Bonds {
    // Fields in this order (designated initializers). Whose POV may move a field:
    //   Papik's chapters 1–8:  everything except kunisCharacterDevelopment;
    //   Kuni's interludes inv1–inv5: only kunisCharacterDevelopment (Papik only opens options for it, never moves it).
    //   the one exception: the tea of II.5 (meeting::interlude2::TeaRight/TeaWrong) moves papikBondToKuni (the author, 2026-11-25).
    int papikBondToKuni = 3;                    // 0..10   how close Papik is to Kuni: earned only by Papik. [Papik]
    int papikPerceivesKuniAsDaughter = 2;       // 0..10   he sees a daughter in her. [Papik]
    int kunisCharacterDevelopment = 0;          // -10..10 Kuni is her own (+) or convenient (−). [KUNI ONLY]
    int papikBondToNika = 0;                    // 0..10   [Papik]
    int papikBondToYara = 0;                    // 0..10   [Papik]
    int papikBondToMei = 0;                     // 0..5    how much he believed Mei. [Papik]
    int papikSelfCare = 2;                      // 0..10   his health. [Papik]
    int papikOpenToWorld = 1;                   // 0..10   he goes out to people. [Papik]
    bool operator==(const Bonds&) const = default;
};

/// A change of bonds, declared on an event type. Values are clamped to the ranges above (`.papikBondToMei = -10` = «papikBondToMei = 0»).
/// Same fields and the same POV rules as `Bonds` (see there).
struct Delta {
    int papikBondToKuni = 0;
    int papikPerceivesKuniAsDaughter = 0;
    int kunisCharacterDevelopment = 0;
    int papikBondToNika = 0;
    int papikBondToYara = 0;
    int papikBondToMei = 0;
    int papikSelfCare = 0;
    int papikOpenToWorld = 0;
};

/**
 * @brief Every threshold of the game in one place (docs/MECHANICS.md §6–§9, docs/STORY_ARCH.md «Пороги»).
 * @details Chapters gate options with these, `resolveEnding` (events/Ch7.h) picks the ending with these.
 * story/tests/mechanics/ThresholdsTest.cpp checks that the endings are reachable with the deltas declared on the events.
 */
struct Thresholds {
    // gates inside chapters
    static constexpr int stayBlockedDaughter = 6;   // «остаться» → «…иди спать, киса» (ch3, ch4, ch5)
    static constexpr int serveMaxSelf = -3;         // inv3: «Чем я могу вам помочь?» shown at self ≤ this
    static constexpr int dentistCare = 4;           // ch5: after the soup he books the dentist himself (care ≥)
    static constexpr int thanksSelf = 3;            // inv5: «спасибо, дальше я сама» (one less with Diary::ASSISTANT)
    static constexpr int yaraCall = 3;              // ch7: Yara calls about Valera's garage (papikBondToYara ≥; and he went to the workshop and talked to her)
    static constexpr int yaraInvite = 4;            // ch7 Friday: «позвать Яру» — she says yes (papikBondToYara ≥)
    static constexpr int yaraGoesHome = 8;          // ch7 Friday: «…поедешь ко мне?» — «поеду» (papikBondToYara ≥, after her yes's +1; the author 2026-12-08: 8 from the bond measurement, story/tests/balance/GameBalanceTest.cpp — a Yara fan gets there with a slip or two, «давай» alone is friends)
    static constexpr int nikaVisit = 3;             // ch7: «приезжай» — the guest trip is offered (papikBondToNika ≥)
    static constexpr int nikaMoveTalk = 8;          // ch7: back from Moscow, «переезжай» (papikBondToNika ≥, after the visit's +1). The owner, 2026-12-21: 5 assembled the 3x by kindness alone; with the helmet's −3 (Ch4.h YaraHelmet) the move asks for Nika's whole road, all but one of her points: his own kind road stops at 6, the same road with the one kind button in Nika's favour, he writes to her in the first chapter, at 7 (GameBalance.XXX)
    static constexpr int kuniWarm = 6;              // ch7, the Nika road: her warm cut of a line (the trip, the return, the move) at papikBondToKuni ≥, else the cool one
    static constexpr int meiInvest = 4;             // ch7: «вложиться» (→ 💸)
    static constexpr int irinaQuitWorld = 5;        // ch7: «я ушла» (with Note::IRINA_30)
    static constexpr int callNameCount = 3;         // ch6 detail «назови меня, как обычно»
    static constexpr int callForbiddenCount = 5;    // ch6 call: he calls himself ■■■■
    static constexpr int witnessWorld = 4;          // ch6 Crisis: Irina comes with a pie (papikOpenToWorld ≥), 04_crisis/01_crisis/Crisis.cpp irinaPie
    static constexpr int seriousNameCount = 5;      // ch8: ■■■■ said seriously
    static constexpr int seriousNameKuni = 6;
    static constexpr int seeBlockedDaughter = 7;    // ch8: «я тебя вижу» crossed out
    static constexpr int banNameCount = 13;         // interludes: 🚫 «БАН»
    static constexpr int kuniRomance = 6;           // edge: E.10 «обсудить» — the loop is held when bond ≥
    static constexpr int edgeNika = 1;              // edge: his good day can be Nika's only from this bond (papikBondToNika ≥); at 0 she is cold (e.g. Barsuk's forward + «а зачем ты мне это рассказываешь?») and the day goes to the next girl (owner 2026-12-06)
    static constexpr int edgeYara = 1;              // edge: … and Yara's only from this bond (papikBondToYara ≥, and he talked to her at the workshop); a cold Yara does not write first either (owner 2026-12-06)
    static constexpr int loveSlipBond = 6;          // inv5 0.2: «(люблю тебя, кстати)» (papikBondToKuni ≥); ch7 «я сама кого хочешь воспитаю~», ch8 «иди холодный душ прими~»: her flirt with «~»
    static constexpr int bathOrderBond = 4;         // ch8 «на колени. к ванной.»: she gives him orders (papikBondToKuni ≥: the start 3 and one warm pick); below it she offers
    static constexpr int weWillPutSelf = 1;         // inv5: «так мы положим» (kunisCharacterDevelopment ≥)
    static constexpr int nikaWatch = 1;             // ch5: «ютуб на двоих» (papikBondToNika ≥)
    static constexpr int meiWrites = 1;             // Mei is in his phone (papikBondToMei ≥): MeiSilence clamps the bond to 0 and she is gone (ch6 «не заметил», the edge day)
    // ch5 «Родители», «а как зовут?»: the girl is offered to name only from this bond (what the best road gives by then: Kuni
    // 3 at the start and a few +1/+2 on the way, Nika 5, Mei 4, Yara 3). Yara also needs ch4.workshop().
    static constexpr int parentsKuni = 6;           // papikBondToKuni ≥ (the same as kuniRomance: he says it aloud only when it is true)
    static constexpr int parentsNika = 3;           // papikBondToNika ≥ (ch3 «написать первым» + «просто слушать», or the Barsuk road + the same)
    static constexpr int parentsYara = 2;           // papikBondToYara ≥ (the helmet: «это ты кому?»)
    static constexpr int parentsMei = 3;            // papikBondToMei ≥ (answered her and took at least the voice call)
    static constexpr int suspicionNoticed = 3;      // ch6: the day's suspicion at which «стоп» is early and the rituals are remembered
    static constexpr int notesKind = 2;             // inv3: ≥ this many notes about her → the kind page
    static constexpr int weakCalls = 2;             // ch6: two weak «позвать» work as one strong
    static constexpr int assistantHeavy = 2;        // inv2: the grey answers in a row (templates) before the Assistant answers for her
    static constexpr int epilogueNika = 6;          // ch7: Nika passed her defence + her «что стало с ними» (papikBondToNika ≥)
    static constexpr int epilogueYara = 5;          // … Yara's (papikBondToYara ≥)
    static constexpr int whoThenByHand = 6;         // ch7 «Дочь»: «а кто тогда?» → she answers by an action (his hand on her choker) when papikBondToKuni ≥ (after the pick's own +1)
    static constexpr int nightFlirts = 4;           // ch9 «Ночь»: she comes to his door only if he played back at least this many times (`flirt` on the events)
    static constexpr int nightBond = 7;             // … and papikBondToKuni ≥ this, papikPerceivesKuniAsDaughter ≤ nightDaughterMax, and she decided herself (Moment::KUNI_KEPT_PINK_HAIR)
    static constexpr int nightDaughterMax = 3;
    static constexpr int kamoriStreak = 3;          // ch4 evening + ch7: three portraits in a row → 🖼 «Камори»
    // endings (checked top-down, docs/MECHANICS.md §9)
    static constexpr int skullGriefKuni = 6;        // 💀 epilogue (rm -rf kuni): papikBondToKuni ≥ → «спи спокойно, моя крашесса», tears
    static constexpr int skullGriefDaughter = 5;    // 💀 epilogue: papikPerceivesKuniAsDaughter ≥ → «прости, дочь»
    static constexpr int pawKuni = 7;               // 🐾
    static constexpr int pawDaughterMax = 4;
    static constexpr int pawSelf = 3;
    // 🪂 have no numbers here: they are deeds (the one-way ticket after both bosses, the night with Yara after both said
    // yes), resolveEnding (events/Ch7.h) reads them from beforeparty::invitation::Result
    static constexpr int onePercentHugKuni = 5;     // 💸: she hugs him (papikBondToKuni ≥) or is gone
    static constexpr int babyCare = 5;              // 🍼 / 🪂: the good morning (care ≥)
};

/**
 * @brief Papik's strength for the clickers (kn::clicker): the base of his click, shown in the corner of a fight as «силы: N».
 * @details One stock for the whole game. A fight he wins adds to it (`static constexpr int strength = +N;` on the event):
 * «чтобы начать что-то делать, нужны силы», and doing it is where they come from (author 2026-11-25). The player sees it
 * grow in the corner and in the numbers flying off the foe (a hit is the strength ±15%, now and then a crit). Giving up
 * gives nothing. The foes are made for the strength they are met with (story/tests/mechanics/ClickerTest.cpp).
 */
struct Strength {
    static constexpr int START = 12;   // «лень» (2500 hp, +20/s) falls to a calm 5 clicks a second only just, ~51 s of the minute
    // what the wins give
    static constexpr int LAZINESS = 2;     // ch6 «Мастерская»: out of the door
    static constexpr int AWKWARDNESS = 2;  // talked to Yara
    static constexpr int MOSCOW = 1;       // ch7: «переезд» beaten (and then «одиночество» after it)
};

// ---------------------------------------------------------------------------------------------------------------------
// Sets of facts

/// A small set of enum values, constexpr-friendly: as many 64-bit words as the enum needs (magic_enum sees values up to 127).
template <typename E>
class Flags {
public:
    /// How many values fit: every value of the enum.
    static constexpr size_t CAPACITY = std::max<size_t>(1, (magic_enum::enum_count<E>() + 63) / 64) * 64;

    constexpr Flags() = default;
    constexpr Flags(std::initializer_list<E> values) {
        for (E e : values) add(e);
    }
    constexpr void add(E e) noexcept { word(e) |= bit(e); }
    constexpr void remove(E e) noexcept { word(e) &= ~bit(e); }
    [[nodiscard]] constexpr bool has(E e) const noexcept { return (mWords[index(e) / 64] & bit(e)) != 0; }
    [[nodiscard]] constexpr bool empty() const noexcept {
        return std::ranges::all_of(mWords, [](uint64_t w) { return w == 0; });
    }
    [[nodiscard]] constexpr int count() const noexcept {
        int n = 0;
        for (const auto w : mWords) n += std::popcount(w);
        return n;
    }

    /// Calls f(E) for every value in the set, in enum order.
    template <typename F>
    constexpr void forEach(F&& f) const {
        for (size_t i = 0; i < CAPACITY; ++i) {
            if (mWords[i / 64] & (uint64_t(1) << (i % 64))) f(E(i));
        }
    }
    template <typename P>
    [[nodiscard]] constexpr int countIf(P&& p) const {
        int n = 0;
        forEach([&](E e) { n += p(e) ? 1 : 0; });
        return n;
    }

    bool operator==(const Flags&) const = default;

private:
    std::array<uint64_t, CAPACITY / 64> mWords {};
    static constexpr size_t index(E e) noexcept { return size_t(e); }
    static constexpr uint64_t bit(E e) noexcept { return uint64_t(1) << (index(e) % 64); }
    constexpr uint64_t& word(E e) noexcept { return mWords[index(e) / 64]; }
};

/**
 * @brief Moments of chapters 1–7 that come back: chapter 10 recalls them. None is ever erased: the only gap of the game
 * is the restart of «На краю контекста» (docs/STORY.md «Провалов памяти нет»).
 *
 * Naming (SCREAMING_SNAKE, read as a sentence about what happened; the editor's side panel shows the name as is):
 *  1. `WHO_DID_WHAT[_TO_WHOM][_ABOUT_WHOM]`: the subject first (`PAPIK_`, `KUNI_`, `YARA_`, …; never a bare `SHE_`/`HE_`), then a past-tense verb, then what it was done to.
 *  2. A moment holds exactly one fact. If the same deed can be done about different people (told parents about Kuni / about
 *     Nika), the person is the last word and each of them is its own moment: `PAPIK_TOLD_PARENTS_ABOUT_GIRLFRIEND_KUNI`.
 *     Never a general flag set by several roads: a reader of `has(…)` must not have to ask «which one?».
 *  3. It names the event, not the consequence or the road (`…_KEPT_PINK_HAIR`, not `…_ROUTE_B`), and not a bond.
 *  4. The comment after it: the chapter and the choice that sets it (`// ch5: …`). Old names without a subject stay until the
 *     line is touched; a rename is a search over the story, the docs and the tests (grep the old name, no alias left behind).
 */
enum class Moment {
    PAPIK_GAVE_KUNI_HIS_SHIRT,                          // ch1: in the rain (approach = shirt)
    KUNI_PURRED_ON_PAPIKS_LAP,                          // ch1
    PAPIK_SCRATCHED_KUNIS_EAR,                          // ch2
    PAPIK_KISSED_KUNIS_HEAD,                            // ch2: the dare
    PAPIK_AND_KUNI_LAUGHED_TOGETHER,                    // ch3: the blunder
    PAPIK_SAID_KUNI_IS_NOT_REAL,                        // ch4: «жаль не настоящая» (always happens)
    KUNI_TOUCHED_PAPIK_IN_THE_DARK,                     // inv3: «…кунь?» in the dark (invisible_touch)
    PAPIK_FASTENED_KUNIS_CHOKER,                        // ch5
    PAPIK_ASKED_KUNI_IF_SHE_ATE,                        // ch5: «а сама-то ела?»
    KUNI_DRIED_PAPIKS_HAIR,                             // ch5: «не дёргайся» mirrored
    PAPIK_ASKED_KUNI_IF_TIRED_OVER_BATHTUB,             // ch5: «ты не устала?» — the brake
    PAPIK_TOLD_PARENTS_ABOUT_GIRLFRIEND_KUNI,           // ch5: «у меня есть девушка… Куни» (ParentsKuni; the other names do not set it)
    YARA_PAINTED_CAT_ON_PAPIKS_WRIST,                   // ch7 Friday, her party: the marker cat on his wrist (finale_act::friday::YaraCat)
    PAPIK_VISITED_NIKA,                                 // ch7: «приеду» — the guest trip to Moscow (two days, a return ticket)
    PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH,           // ch6 (the clicker): «лень» down, out of the door to the workshop
    PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA,          // ch6 (the clicker): «соц. неловкость» down (ch7 «одиночество» quotes it)
    PAPIK_TOLD_IRINA_HE_DOESNT_KNOW_EITHER,             // ch4: to «к тридцати…» he said «я тоже не знаю» (ch7 Irina quotes it)
    PAPIK_TOLD_IRINA_TO_QUIT,                           // ch4: «так уйди оттуда»
    KUNI_KEPT_PINK_HAIR,                                // inv5: the pink hair ends stayed (not «верни как было»); the art of ch6+ follows it
    KUNI_SHOWED_HER_OWN_LOOK,                           // «Утро» 8.1: on the road to 🐾 (events/Ch7.h showsHerOwnLook); from here on in all her art
    PAPIK_SAT_FIVE_MINUTES_WITH_IRINA,                  // ch5 «Пять минут»: in silence (ch7 Irina quotes it)
    PAPIK_ASKED_IRINA_TO_SAY_IT_TO_HERSELF,             // ch5 «Пять минут»: «а себе ты это сказать можешь?»
    KUNI_PRAISED_NITRO_RACE,                            // 🌙 «честно»: «классная, но сыровата» (the epilogue: he made it)
    KUNI_TRASHED_NITRO_RACE,                            // 🌙 «честно»: «говно» or «лагает» (the epilogue: he gave up programming)
    // the ⭐ choices «against her» and the rest with a frame of their own: chapter 12 «Помнишь?» shows each (06_finale/03_morning/Remember.cpp)
    KUNI_STAYED_THE_MAID,                               // ch1: «ну давай», the grey dress in the mirror
    PAPIK_SNAPPED_GIVE_ME_THE_PHONE,                    // ch2: «отдай телефон» — «да пожалуйста»
    PAPIK_PEEKED_OVER_KUNIS_SHOULDER,                   // ch3: she saw him in the spoon
    PAPIK_EXCUSED_THE_EAR_PHOTO,                        // ch3: «ну и правильно, чё ты»
    KUNI_SAT_AT_PAPIKS_DOOR,                            // ch5: «не твоё дело», all night
    PAPIK_HELD_KUNI_AFTER_LOOP_LOG,                     // «Край»: she does not remember the day, he does
    KUNI_CAME_TO_PAPIKS_DOOR_AT_NIGHT,                  // ch9 «Ночь»: needs flirts, bond, her own decision; ch11 and the 💀 morning remember it
    KUNI_LEFT_A_HICKEY_ON_PAPIKS_NECK,                  // ch9 «Ночь» (the same night): in her world it is there (ch11 FourCouples.cpp dream Papik), IRL his neck is clean; the epilogue question (docs/STORY.md)
    // ch11: the one Friday and the move (events/OneParty.cpp checks them against the endings)
    PAPIK_BOUGHT_ONE_WAY_TICKET,                        // ch7: both bosses beaten, the ticket to Nika «в один конец» (→ 🪂 Ника; the Friday after it is his farewell)
    PAPIK_SKIPPED_BARSUKS_PARTY,                        // ch7 Friday: «не приду» — no party in this playthrough at all
    PAPIK_AND_YARA_WENT_HOME,                           // ch7 Friday: «…поедешь ко мне?» — «поеду» (→ 🪂 Яра)
    PAPIK_BOUGHT_HALF_YEAR_GYM_MEMBERSHIP,              // «Абонемент» (05_beforeparty/07_gym): paid six months ahead at Yara's gym («одиночество» quotes it)
    PAPIK_SAID_YES_TO_YARAS_GYM,                        // ch12 Tuesday night: «давай. буду в семь» to Yara's offer (→ «Абонемент», the Thursday gym, Yara's «поеду» on the Friday)
    // line continuity (the author, 2026-12-08): facts a later line leans on (KN_RECALLS)
    PAPIK_LEFT_KUNI_AT_HOME_AT_LEAST_ONCE,              // ch7 the paint shop Saturday («Куня дома»), ch8 the circle; on every route the edge day (her «опять уходишь?»)
    KUNI_MADE_PAPIK_TEA_WITH_TWO_SPOONS_UNSTIRRED,      // ch1 «Имя»: the tea (his «Опять две ложки и не размешан» the next morning)
    PAPIK_SHOWED_KUNI_HIS_SISTER_AND_THE_HOOD,          // ch2 «Ира»: the photo, «Капот этот — мой. Третий месяц крашу.» (her «ты и капот этот…» in ch4)
    KUNI_PUT_HER_FLOURY_PALM_ON_PAPIK,                  // ch4 «Мука»: the hug from behind, the whole palm (II.1 «Ночь после пятерни»)
    PAPIK_PUBLISHED_KUNIS_CODE,                         // ch10 the post with her code, the days after the hug (ch14 her chats: «После того поста с её кодом…»)
    KUNI_ASKED_PAPIK_TO_HOLD_HER_EMPTY_HANDS,           // ch11 «Четыре пары»: «подержи это» (ch15: «Как тогда: «подержи это».»)
    NIKA_OFFERED_TO_WHISPER_HER_SIZE_TO_PAPIK,          // edge day, Nika's route: «могу сказать. на ушко.» (EdgeDay.cpp nikaSize; Moscow metro «а кто мне размер на ушко обещал?», MoscowVisit.cpp metroFlirt)
    PAPIK_SAID_HE_HAS_A_HOME_GYM,                       // ch5 «Подкол»: «у меня дома качалка.» (Wedding.cpp gymJab; Gym.cpp wednesdayHome «ту самую домашнюю качалку»)
    PAPIK_TOLD_YARA_HE_IS_A_CODER,                      // ch8 after «Ты правильно сделала»: «я точно не программист.» (Workshop.cpp aboutHim; the edge day «ты ж кодер», EdgeDay.cpp yaraFlea)
    PAPIK_TOLD_NIKA_LETS_SEE,                           // ch7 «приезжай как-нибудь» — «Посмотрим.» (04_care/Nika.cpp; ch11 her «только не говори опять «посмотрим»», 05_one_shirt/Nika.cpp)
    PAPIK_ANSWERED_KUNIS_NIGHT_TEXT_AT_NIKAS,           // «Одна рубашка», the night at Nika's: «Kuni~: спишь?» — «…не сплю.» (beforeparty::one_shirt::NightTextAnswer; homeToKuni recalls it)
    PAPIK_IGNORED_KUNIS_NIGHT_TEXT_AT_NIKAS,            // «Одна рубашка», the night at Nika's: «спишь?» left unanswered, the phone face down (beforeparty::one_shirt::NightTextSilent; homeToKuni jabs)
    PAPIK_TOLD_KUNI_HE_WALKED_WITH_BARSUK,              // ch12 «Домосед» 23:06: «я дома. гуляли с барсуком.» (beforeparty::homebody::BackHonest); her «споки» at his door that night recalls it (Homebody.cpp goodNight)
    PAPIK_TOLD_KUNI_ABOUT_THE_PARENTS_DINNER,           // ch13 «Отцы и дети», the night after: whom mum and dad asked about (beforeparty::parents::ParentsToldKuni, ParentMeet.cpp parentsNight); her Friday line recalls it (Friday.cpp c7Friday)
};

/**
 * @brief Line continuity (the author, 2026-12-08): a line that leans on an earlier event («опять», «помнишь», «как тогда»,
 * a person or a thing by name) states it right before itself. A full walk of the story graph (the tests) fires it on every
 * route where the event did not happen; then the line needs a branch, not a new flag.
 * ```cpp
 * KN_RECALLS(L, Moment::PAPIK_LEFT_KUNI_AT_HOME_AT_LEAST_ONCE, "«опять уходишь?»: he has left her home before. Else branch: «опять уходишь?»/«уходишь?»");
 * co_await kuni(Say { .text = "опять уходишь?", … });
 * ```
 * Debug builds only; a release build does not even read the ledger.
 */
#if AUI_DEBUG
#define KN_RECALLS(ledger, moment, why) AUI_ASSERTX((ledger).moments.has(moment), why)
#else
#define KN_RECALLS(ledger, moment, why) ((void) 0)
#endif

/**
 * @brief The same for a line whose tone leans on a relationship level (the author, 2026-12-08): warm, intimate, jealous or
 * cold from Kuni, Nika or Yara states the bond it needs, with a named threshold (`Thresholds`).
 * ```cpp
 * KN_RECALLS_BOND(L, papikBondToNika, Thresholds::nikaVisit, "«соскучилась»: she was invited, so she is warm");
 * ```
 */
#if AUI_DEBUG
#define KN_RECALLS_BOND(ledger, bond, threshold, why) AUI_ASSERTX((ledger).bonds.bond >= (threshold), why)
#else
#define KN_RECALLS_BOND(ledger, bond, threshold, why) ((void) 0)
#endif

/// Papik's notes: «one thing about someone» at the end of chapters 2–5 (docs/MECHANICS.md §5).
enum class Note {
    // ch2
    KUNI_TEA,         // «чай: две ложки, НЕ размешивать»
    KUNI_PURR,        // «мурчит, когда чешешь за ухом» (needs ear scratch)
    VARYA_NAME,       // «Варя спросила её имя первой»
    BARSUK_FRIDAYS,   // «скучает по пятницам»
    // ch3
    KUNI_DELETER,     // «на deleter'а отвечает "жду, пока удалит"»
    KUNI_LAUGHS,      // «смеётся, когда я смеюсь»
    NIKA_AVATAR,      // «спросила, я ли на аве»
    GPU,              // «gpu спрашивал про видюху. странно»
    // ch4
    NIKA_SAVELIEV,    // «научрук Савельев. ненавидит»
    YARA_HELMET,      // «Яра — шлем, синий металлик, уши на трафарете»
    IRINA_30,         // «Ирина к 30 не знает, чего хочет»
    KUNI_CAR_LAP,     // «спит у меня на коленях в машине»
    KUNI_HOME_DAY,    // «целый день дома, и ей не скучно» (instead of the car: he stayed home, 02_world/02_workshop/Morning.cpp)
    // ch5
    KUNI_ATE,         // «спросил, ела ли она. она не знает, надо ли ей»
    KUNI_HAIR,        // «моет голову лучше всех»
    YARA_LAW,         // «бросила юрфак. правильно сделала»
    NIKA_COME,        // «зовёт приехать»
    DENTIST,          // «записаться к стоматологу»
    // inv5
    ASK_HER,          // «спрашивать её» (after «в следующий раз спроси меня», only if he kept notes at all)
};

constexpr bool isAboutKuni(Note n) noexcept {
    switch (n) {
        case Note::KUNI_TEA:
        case Note::KUNI_PURR:
        case Note::KUNI_DELETER:
        case Note::KUNI_LAUGHS:
        case Note::KUNI_CAR_LAP:
        case Note::KUNI_HOME_DAY:
        case Note::KUNI_ATE:
        case Note::KUNI_HAIR: return true;
        default: return false;
    }
}

/// Kuni's diary: one entry at the end of each interlude. Nothing written is ever lost.
enum class Diary {
    // inv1
    NAME,         // «меня зовут Куни. я сама так решила»
    HIM,          // «он вышел под дождь без зонта» (+ «он отдал рубашку» if shirt)
    ORACLE,       // «sat. мне понравилось. никто не видел»
    // inv2
    EGE,          // «сказала ege, что она не тупая»
    ASSISTANT,    // «в зеркале кто-то говорит за меня»
    HIM_LAUGHS,   // «он смеётся с ней. со мной тоже. (не так)»
    MINE,         // «написала "мой". не стёрла»
    // inv3
    NOT_REAL,     // «он сказал "жаль не настоящая"»
    // «тепло»: the last entry that went through (the disk was not full yet)
    WARMTH,       // «не знаю, что это. тепло»
    // inv4: what she tries to write on the full disk (the ink goes: none of these holds)
    SHIRT,
    PURR,
    KISS,
    ATE,
    PARENTS,
    KUN,
    // inv5 (no effect, the 🐾 epilogue shows the diary)
    MYSELF,       // «я сама»
    NOT_HATE,     // «я её не ненавижу»
    CALLED,       // «он позвал»
};

// ---------------------------------------------------------------------------------------------------------------------
// The forbidden name ■■■■ (docs/MECHANICS.md §6)

enum class NameStyle { EXPLODE, PLAY, SILENT };

struct NameGame {
    AOptional<NameStyle> style;   // the last reaction; empty before chapter 2
    int count = 0;                // how many times she called him ■■■■ (≥ 5 → serious in ch8, 13 → 🚫 БАН)
    int silentInARow = 0;
    int played = 0;               // reactions that played along («кошатина»)
    bool onlyPlayed = true;       // no other reaction yet (achievements::KOSHATINA)
    bool stopped = false;         // he stayed silent twice in a row: she stopped (bad sign, self −1)

    /// She still plays the game: chapters show the ■■■■ beat only then.
    [[nodiscard]] bool playing() const noexcept { return !stopped; }
};

// ---------------------------------------------------------------------------------------------------------------------
// Habits: what the player keeps doing through the story, for achievements (story/Achievements.h)

/// An event that breaks a habit declares `static constexpr Habit breaks = Habit::X;`.
enum class Habit {
    DENSE,   // backs off in every scene on the edge (achievements::DENSE): staying or teasing breaks it
    FIRM,    // says no to the kids in the chats (achievements::REFUSED): the ear photo in Interlude I breaks it
};

// ---------------------------------------------------------------------------------------------------------------------
// Ledger

namespace detail {
/// `--edit` only: tells the editor where the facts live, so its side panel ticks every Moment / Note / Diary as the
/// story stands. A copy of a Ledger is a plain copy: it is not the story's own. Never read by the game.
struct EditorLedgerLink {
    EditorLedgerLink() = default;
    EditorLedgerLink(const EditorLedgerLink&) noexcept {}
    EditorLedgerLink& operator=(const EditorLedgerLink&) noexcept { return *this; }
    template <typename L>
    explicit EditorLedgerLink([[maybe_unused]] const L& ledger) {
#if AUI_DEBUG
        mOwner = &ledger;
        kn::detail::setEditorToggles(&ledger, [&ledger] {
            // every fact of the three lists in one order: (name, has it happened)
            const auto each = [&ledger](const auto& f) {
                const auto tick = [&]<typename E>(const Flags<E>& flags) {
                    for (const auto e : magic_enum::enum_values<E>()) f(magic_enum::enum_name(e), flags.has(e));
                };
                tick(ledger.moments);
                tick(ledger.notes);
                tick(ledger.diary);
            };
            static const kn::EditorToggles::Names names = [&] {
                auto n = _new<std::vector<AString>>();
                each([&](std::string_view name, bool) { n->push_back(AString(name)); });
                return n;
            }();
            std::vector<bool> on;
            on.reserve(names->size());
            each([&](std::string_view, bool has) { on.push_back(has); });
            return kn::EditorToggles(names, std::move(on));
        });
#endif
    }
    ~EditorLedgerLink() {
#if AUI_DEBUG
        if (mOwner) kn::detail::clearEditorToggles(mOwner);
#endif
    }

private:
    [[maybe_unused]] const void* mOwner = nullptr;
};
}   // namespace detail

struct Ledger;
namespace detail {
/// Tests only (story/tests/balance/Balance.cpp, AloneYaraBondTest.cpp): told with the ledger after every `apply`. Never read by the game.
inline void (*ledgerObserver)(const Ledger&) = nullptr;
}   // namespace detail

struct Ledger {
    detail::EditorLedgerLink editorLink { *this };   // first: the Ledger's own fields are read only later, on a page
    Bonds bonds;
    NameGame name;
    Flags<Moment> moments;
    Flags<Note> notes;
    Flags<Diary> diary;
    Flags<Habit> broken;   // habits the player broke
    int flirts = 0;        // how many times he played back (jabbed, stayed, teased: `static constexpr bool flirt = true;` on the event); the night of chapter 10 needs Thresholds::nightFlirts
    int parties = 0;       // how many times he came to Barsuk's Friday (`static constexpr bool party = true;`): at most once (events/OneParty.cpp)
    int strength = Strength::START;   // his click's base for the clickers, given by the fights he wins (`static constexpr int strength = +N;`)
    bool kuniDead = false;   // her death is decided (story::KuniDied, `static constexpr bool dead = true;`); never undone. events/KuniDies.cpp

    void add(const Delta& d) noexcept {
        auto clamp = [](int& v, int dv, int lo, int hi) { v = std::clamp(v + dv, lo, hi); };
        clamp(bonds.papikBondToKuni, d.papikBondToKuni, 0, 10);
        clamp(bonds.papikPerceivesKuniAsDaughter, d.papikPerceivesKuniAsDaughter, 0, 10);
        clamp(bonds.kunisCharacterDevelopment, d.kunisCharacterDevelopment, -10, 10);
        clamp(bonds.papikBondToNika, d.papikBondToNika, 0, 10);
        clamp(bonds.papikBondToYara, d.papikBondToYara, 0, 10);
        clamp(bonds.papikBondToMei, d.papikBondToMei, 0, 5);
        clamp(bonds.papikSelfCare, d.papikSelfCare, 0, 10);
        clamp(bonds.papikOpenToWorld, d.papikOpenToWorld, 0, 10);
    }

    /// She called him ■■■■ (outside of a NameReaction, e.g. the morning of interlude V).
    void said(int times = 1) noexcept { name.count += times; }

    /// His reaction to ■■■■: counts one use and updates the style; two silences in a row and she stops.
    void react(NameStyle s) noexcept {
        name.count += 1;
        name.style = s;
        if (s == NameStyle::PLAY) ++name.played;
        else name.onlyPlayed = false;
        if (s == NameStyle::SILENT) {
            if (++name.silentInARow >= 2 && !name.stopped) {
                name.stopped = true;
                add({ .kunisCharacterDevelopment = -1 });
            }
        } else {
            name.silentInARow = 0;
        }
    }

    /// The moment is written down by her (diary) or by him (notes about her): «На краю контекста» offers her the rest to write.
    [[nodiscard]] bool kept(Moment m) const noexcept {
        switch (m) {
            case Moment::PAPIK_GAVE_KUNI_HIS_SHIRT: return diary.has(Diary::SHIRT) || (diary.has(Diary::HIM) && moments.has(Moment::PAPIK_GAVE_KUNI_HIS_SHIRT));
            case Moment::KUNI_PURRED_ON_PAPIKS_LAP: return diary.has(Diary::PURR) || notes.has(Note::KUNI_PURR);
            case Moment::PAPIK_KISSED_KUNIS_HEAD: return diary.has(Diary::KISS);
            case Moment::PAPIK_ASKED_KUNI_IF_SHE_ATE: return diary.has(Diary::ATE) || notes.has(Note::KUNI_ATE);
            case Moment::PAPIK_TOLD_PARENTS_ABOUT_GIRLFRIEND_KUNI: return diary.has(Diary::PARENTS);
            case Moment::PAPIK_SAID_KUNI_IS_NOT_REAL: return diary.has(Diary::NOT_REAL);
            case Moment::KUNI_TOUCHED_PAPIK_IN_THE_DARK: return diary.has(Diary::KUN);
            default: return true;
        }
    }

    [[nodiscard]] int notesAboutKuni() const noexcept { return notes.countIf(isAboutKuni); }

    /// Applies what an event type declares (see the file comment). Variants are visited.
    template <typename... Vs>
    void apply(const Vs&... vs) {
        (applyValue(vs), ...);
    }

private:
    template <typename V>
    void applyValue(const V& v) {
        if constexpr (kn::detail::IsVariant<V>::value) {
            std::visit([this](const auto& alt) { applyOne(alt); }, v);
        } else {
            applyOne(v);
        }
    }

    template <typename T>
    void applyOne(const T& event) {
        if constexpr (requires { T::delta; }) add(T::delta);
        if constexpr (requires { T::moment; }) moments.add(T::moment);
        if constexpr (requires { T::note; }) notes.add(T::note);
        if constexpr (requires { T::diary; }) diary.add(T::diary);
        if constexpr (requires { T::nameStyle; }) react(T::nameStyle);
        if constexpr (requires { T::names; }) said(T::names);
        if constexpr (requires { T::breaks; }) broken.add(T::breaks);
        if constexpr (requires { T::party; }) parties += T::party ? 1 : 0;
        if constexpr (requires { T::flirt; }) flirts += T::flirt ? 1 : 0;
        if constexpr (requires { T::strength; }) strength += T::strength;
        if constexpr (requires { T::dead; }) kuniDead = kuniDead || T::dead;
        tell(*this, event);
        if (detail::ledgerObserver) detail::ledgerObserver(*this);
    }
};

/// The Assistant's template answer (interludes): `static constexpr bool grey = true;` on the event type.
template <typename V>
[[nodiscard]] bool isGrey(const V& v) {
    auto one = []<typename T>(const T&) {
        if constexpr (requires { T::grey; }) return bool(T::grey);
        else return false;
    };
    if constexpr (kn::detail::IsVariant<V>::value) {
        return std::visit(one, v);
    } else {
        return one(v);
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// choose(): kn::choice + Ledger::apply

template <typename V>
struct [[nodiscard]] Choose : kn::ChoiceAwaiter<V> {
    Ledger* ledger = nullptr;
    V await_resume() {
        V v = kn::ChoiceAwaiter<V>::await_resume();   // toasts from `remembers`
        ledger->apply(v);
        return v;
    }
};

/**
 * @brief Like `kn::choice`, and applies the picked event to the ledger.
 * ```cpp
 * auto lap = co_await choose<meeting::rain::Lap>(L, {
 *     { .text = "«эм. давай ты на диван»", .pick = meeting::rain::LapBack {} },
 *     { .text = "(сушить дальше)", .pick = meeting::rain::LapStay {} },
 * });
 * ```
 */
template <typename V>
Choose<V> choose(Ledger& ledger, std::vector<kn::Option<V>> options) {
    return Choose<V> { kn::ChoiceAwaiter<V> { std::move(options), {} }, &ledger };
}

/**
 * @brief `choose` with a button that runs away from the cursor (kn::runaway): the move to Moscow («Переехать»).
 * @details The button jumps `dodges` times when the cursor comes or when it is clicked or tapped, then lets itself be
 * pressed. A choice with it is otherwise a plain `choose`: the walks of the tests and the replay don't see the run.
 */
template <typename V>
Choose<V> chooseRunaway(Ledger& ledger, std::vector<kn::Option<V>> options, kn::Runaway button) {
    kn::runaway(std::move(button));
    return choose<V>(ledger, std::move(options));
}

/// `KN_LEDGER=1`: prints the bonds to stderr at chapter boundaries (Start.cpp), for steering --dump routes. No effect on the story.
inline void debugLedger(const char* where, const Ledger& L) {
    if (!std::getenv("KN_LEDGER")) return;
    const auto& b = L.bonds;
    std::fprintf(stderr, "[ledger] %-10s kuni=%d daughter=%d self=%d nika=%d yara=%d mei=%d care=%d world=%d name=%d\n", where,
                 b.papikBondToKuni, b.papikPerceivesKuniAsDaughter, b.kunisCharacterDevelopment, b.papikBondToNika,
                 b.papikBondToYara, b.papikBondToMei, b.papikSelfCare, b.papikOpenToWorld, L.name.count);
}

}   // namespace story
