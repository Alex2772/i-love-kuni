#pragma once

/**
 * @file
 * @brief What the game carries between chapters (docs/STORY_ARCH.md, «Сквозное состояние»).
 * @details
 * Two kinds of state flow through the story:
 * - **Results** (`Ch1Result`, `Inv1Result`, …, `events/<Folder>.h`): what the player chose in a chapter, as typed
 *   events. A scene that depends on a choice takes the Result as an argument.
 * - **Ledger**: the few things that accumulate across the whole game and are checked by thresholds far away:
 *   hidden bonds (`papikBondToKuni`, `kunisCharacterDevelopment`, … from docs/MECHANICS.md §3), the forbidden-name game, Papik's notes, Kuni's diary
 *   and the moments that chapter 9 recalls (none is ever erased).
 *
 * The ledger is changed declaratively: an event type says what it does, and `Ledger::apply` does it.
 * ```cpp
 * struct Shirt {
 *     static constexpr auto remembers = &kuni;          // toast (engine)
 *     static constexpr Delta delta { .papikBondToKuni = +1 };      // bonds
 *     static constexpr Moment moment = Moment::SHIRT;   // a moment that can be recalled / erased
 * };
 * auto a = co_await choose<ch1::Approach>(L, { ... });   // = kn::choice + L.apply(a)
 * ```
 * Supported static members: `delta`, `moment`, `note`, `diary`, `flirt` (he played back: counts for the night), `nameStyle` (a reaction to ■■■■, counts one use),
 * `names` (she used ■■■■ that many times), `grey` (the Assistant's template answer), `breaks` (a Habit), `strength` (the
 * strength a won clicker gave, story::Strength), `dead` (Kuni died: events/KuniDies.cpp).
 * After it is applied, every event is told to its listeners (`KN_ON`, events/On.h).
 * Thresholds that read the ledger live in one place: `events/Endings.h` (`Thresholds`).
 */

#include <kn/Runaway.h>
#include <kn/Story.h>

#include "story/events/On.h"

#include <algorithm>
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
/// **Who may move what (docs/MECHANICS.md §3 «Чьи это поля»).** Chapters 1–8 are Papik's POV, interludes `inv1`–`inv5`
/// are Kuni's. A player must not be able to «win» one side by playing the other (go in as Kuni and answer «да» to
/// romance, go in as Papik and decide who she is). `story/tests/PovTest.cpp` checks it on every event.
struct Bonds {
    // Fields in this order (designated initializers). Whose POV may move a field:
    //   Papik's chapters 1–8:  everything except kunisCharacterDevelopment;
    //   Kuni's interludes inv1–inv5: only kunisCharacterDevelopment (Papik only opens options for it, never moves it).
    //   the one exception: the tea of II.5 (inv2::TeaRight/TeaWrong) moves papikBondToKuni (the author, 2026-11-25).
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
 * story/tests/ThresholdsTest.cpp checks that the endings are reachable with the deltas declared on the events.
 */
struct Thresholds {
    // gates inside chapters
    static constexpr int stayBlockedDaughter = 6;   // «остаться» → «…иди спать, киса» (ch3, ch4, ch5)
    static constexpr int serveMaxSelf = -3;         // inv3: «Чем я могу вам помочь?» shown at self ≤ this
    static constexpr int dentistCare = 4;           // ch5: after the soup he books the dentist himself (care ≥)
    static constexpr int thanksSelf = 3;            // inv5: «спасибо, дальше я сама» (one less with Diary::ASSISTANT)
    static constexpr int yaraScene = 3;             // ch7: the night workshop with Yara
    static constexpr int nikaScene = 3;             // ch7: «приезжай»
    static constexpr int meiInvest = 4;             // ch7: «вложиться» (→ 💸)
    static constexpr int routesClash = 5;           // ch7: nika ≥ 5 && yara ≥ 5 → Irina: «ты Яре то же самое говорил?»
    static constexpr int barsukAcceptsKuni = 6;     // ch7: Barsuk accepts Kuni (papikBondToKuni ≥)
    static constexpr int irinaQuitWorld = 5;        // ch7: «я ушла» (with Note::IRINA_30)
    static constexpr int callNameCount = 3;         // ch6 detail «назови меня, как обычно»
    static constexpr int callForbiddenCount = 5;    // ch6 call: he calls himself ■■■■
    static constexpr int witnessWorld = 4;          // ch6 Crisis: Irina comes with a pie (papikOpenToWorld ≥), ch6/Crisis.cpp irinaPie
    static constexpr int seriousNameCount = 5;      // ch8: ■■■■ said seriously
    static constexpr int seriousNameKuni = 6;
    static constexpr int seeBlockedDaughter = 7;    // ch8: «я тебя вижу» crossed out
    static constexpr int banNameCount = 13;         // interludes: 🚫 «БАН»
    static constexpr int kuniRomance = 6;           // edge: E.10 «обсудить» — the loop is held when bond ≥
    static constexpr int loveSlipBond = 6;          // inv5 0.2: «(люблю тебя, кстати)» (papikBondToKuni ≥)
    static constexpr int weWillPutSelf = 1;         // inv5: «так мы положим» (kunisCharacterDevelopment ≥)
    static constexpr int nikaWatch = 1;             // ch5: «ютуб на двоих» (papikBondToNika ≥)
    static constexpr int suspicionNoticed = 3;      // ch6: the day's suspicion at which «стоп» is early and the rituals are remembered
    static constexpr int notesKind = 2;             // inv3: ≥ this many notes about her → the kind page
    static constexpr int weakCalls = 2;             // ch6: two weak «позвать» work as one strong
    static constexpr int assistantHeavy = 2;        // inv2: the grey answers in a row (templates) before the Assistant answers for her
    static constexpr int epilogueNika = 6;          // ch7: Nika passed her defence + her «что стало с ними» (papikBondToNika ≥)
    static constexpr int epilogueYara = 5;          // … Yara's (papikBondToYara ≥)
    static constexpr int whoThenByHand = 6;         // ch7 «Дочь»: «а кто тогда?» → she answers by an action (his hand on her choker) when papikBondToKuni ≥ (after the pick's own +1)
    static constexpr int nightFlirts = 4;           // ch9 «Ночь»: she comes to his door only if he played back at least this many times (`flirt` on the events)
    static constexpr int nightBond = 7;             // … and papikBondToKuni ≥ this, papikPerceivesKuniAsDaughter ≤ nightDaughterMax, and she decided herself (Moment::PINK_HAIR)
    static constexpr int nightDaughterMax = 3;
    static constexpr int kamoriStreak = 3;          // ch4 evening + ch7: three portraits in a row → 🖼 «Камори»
    // endings (checked top-down, docs/MECHANICS.md §9)
    static constexpr int skullSelf = -5;            // 💀 without the Assistant: self ≤ this before ch8
    static constexpr int skullGriefKuni = 6;        // 💀 epilogue (rm -rf kuni): papikBondToKuni ≥ → «спи спокойно, моя крашесса», tears
    static constexpr int skullGriefDaughter = 5;    // 💀 epilogue: papikPerceivesKuniAsDaughter ≥ → «прости, дочь»
    static constexpr int pawKuni = 7;               // 🐾
    static constexpr int pawDaughterMax = 4;
    static constexpr int pawSelf = 3;
    static constexpr int confidentLookSelf = 5;   // «Утро» 8.1: her own look instead of the uniform (kunisCharacterDevelopment ≥)
    static constexpr int pawBoldKuni = 9;           // 🐾 party: «ей не нужно тело, чтобы я её любил» (kuni ≥); below: «знаю…»
    static constexpr int jumpNika = 6;              // 🪂 Ника: nika ≥, world ≥, went to Moscow
    static constexpr int jumpNikaWorld = 6;
    static constexpr int jumpNikaMoves = 3;         // … and he said «да» to the move three times (ch5 «приезжай», ch7 «переезжай», the ticket): the author 2026-11-22, it breaks him
    static constexpr int jumpYara = 6;              // 🪂 Яра: yara ≥, world ≥, stayed in the workshop
    static constexpr int jumpYaraWorld = 5;
    static constexpr int onePercentHugKuni = 5;     // 💸: she hugs him (papikBondToKuni ≥) or is gone
    static constexpr int babyCare = 5;              // 🍼 / 🪂: the good morning (care ≥)
};

/**
 * @brief Papik's strength for the clickers (kn::clicker): the base of his click, shown in the corner of a fight as «силы: N».
 * @details One stock for the whole game. A fight he wins adds to it (`static constexpr int strength = +N;` on the event):
 * «чтобы начать что-то делать, нужны силы», and doing it is where they come from (author 2026-11-25). The player sees it
 * grow in the corner and in the numbers flying off the foe (a hit is the strength ±15%, now and then a crit). Giving up
 * gives nothing. The foes are made for the strength they are met with (story/tests/ClickerTest.cpp).
 */
struct Strength {
    static constexpr int START = 12;   // «лень» (2500 hp, +20/s) falls to a calm 5 clicks a second only just, ~51 s of the minute
    // what the wins give
    static constexpr int LAZINESS = 2;     // ch6 «Мастерская»: out of the door
    static constexpr int AWKWARDNESS = 2;  // talked to Yara
    static constexpr int MOSCOW = 1;       // ch7: the move beaten (and then the one after it)
};

// ---------------------------------------------------------------------------------------------------------------------
// Sets of facts

/// A small set of enum values (up to 64), constexpr-friendly.
template <typename E>
class Flags {
public:
    constexpr Flags() = default;
    constexpr Flags(std::initializer_list<E> values) {
        for (E e : values) add(e);
    }
    constexpr void add(E e) noexcept { mBits |= bit(e); }
    constexpr void remove(E e) noexcept { mBits &= ~bit(e); }
    [[nodiscard]] constexpr bool has(E e) const noexcept { return (mBits & bit(e)) != 0; }
    [[nodiscard]] constexpr bool empty() const noexcept { return mBits == 0; }
    [[nodiscard]] constexpr int count() const noexcept { return std::popcount(mBits); }

    /// Calls f(E) for every value in the set, in enum order.
    template <typename F>
    constexpr void forEach(F&& f) const {
        for (unsigned i = 0; i < 64; ++i) {
            if (mBits & (uint64_t(1) << i)) f(E(i));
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
    uint64_t mBits = 0;
    static constexpr uint64_t bit(E e) noexcept { return uint64_t(1) << unsigned(e); }
};

/**
 * @brief Moments of chapters 1–7 that come back: chapter 9 recalls them. None is ever erased: the only gap of the game
 * is the restart of «На краю контекста» (docs/STORY.md «Провалов памяти нет»).
 */
enum class Moment {
    SHIRT,              // ch1: he gave her his shirt in the rain (approach = shirt)
    FIRST_PURR,         // ch1: she purred on his lap
    EAR_SCRATCH,        // ch2: scratched behind the ear
    KISS_HEAD,          // ch2: the dare, a kiss on the top of her head
    LAUGHED_TOGETHER,   // ch3: blunder, they laughed together
    NOT_REAL,           // ch4: «жаль не настоящая» (always happens)
    KUN_IN_DARK,        // inv3: «…кунь?» in the dark (invisible_touch)
    CHOKER_BY_HIM,      // ch5: he fastened her choker himself
    ASKED_IF_ATE,       // ch5: «а сама-то ела?»
    HAIR_MIRROR,        // ch5: she dried his hair, «не дёргайся» mirrored
    BRAKE,              // ch5: «ты не устала?» over the bathtub — the brake
    TOLD_PARENTS,       // ch5: «у меня есть девушка»
    CAT_STENCIL,        // ch7: Yara painted a cat on his wrist
    MOSCOW,             // ch7: he went to Moscow
    LAZINESS_BEATEN_AND_STARTED_TO_VISIT_AIRBRUSH,    // ch6: «лень» down, out of the door to the workshop (the clicker)
    AWKWARDNESS_BEATEN_AND_STARTED_TO_TALK_TO_YARA, // ch6: «соц. неловкость» down, he talked to Yara (the clicker; ch7 «одиночество» quotes it)
    IRINA_TOO,          // ch4: to «к тридцати…» he said «я тоже не знаю» (ch7 Irina quotes it)
    IRINA_LEAVE,        // ch4: «так уйди оттуда»
    PINK_HAIR,
    CONFIDENT_LOOK,     // «Утро» 8.1: at high kunisCharacterDevelopment she shows her own look; from here on in all her art          // inv5: the pink hair ends stayed (not «верни как было»); the art of ch6+ follows it
    IRINA_FIVE,         // ch5 «Пять минут»: he sat her five minutes through in silence (ch7 Irina quotes it)
    IRINA_ASKED,        // ch5 «Пять минут»: «а себе ты это сказать можешь?»
    NITRO_PRAISED,      // 🌙 «честно»: she told nitro_dev his race is «классная, но сыровата» (the epilogue: he made it)
    NITRO_TRASHED,      // 🌙 «честно»: «говно» or «лагает» (the epilogue: he gave up programming)
    // the ⭐ choices «against her» and the rest with a frame of their own: chapter 11 «Помнишь?» shows each (ch7/Remember.cpp)
    MAID_GREY,          // ch1: «ну давай» — she stayed the maid, the grey dress in the mirror
    LIST_SNAP,          // ch2: «отдай телефон» — «да пожалуйста»
    PEEK_SPOON,         // ch3: he peeked over her shoulder, she saw him in the spoon
    PUBERT_EXCUSED,     // ch3: «ну и правильно, чё ты» about the ear photo
    DOOR_NOT_YOURS,     // ch5: «не твоё дело» — she sat at his door all night
    LOOP_HELD,          // «Край»: he read her loop log and held her (she does not remember the day, he does)
    NIGHT_TOGETHER,     // ch9 «Ночь»: she came to his door herself (needs flirts, bond, her own decision); ch11 and the 💀 morning remember it
};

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
    NIKA_AVATAR,      // «аватарка у меня кот, она заметила первая»
    GPU,              // «gpu спрашивал про видюху. странно»
    // ch4
    NIKA_SAVELIEV,    // «научрук Савельев. ненавидит»
    YARA_HELMET,      // «Яра — шлем, синий металлик, уши на трафарете»
    IRINA_30,         // «Ирина к 30 не знает, чего хочет»
    KUNI_CAR_LAP,     // «спит у меня на коленях в машине»
    KUNI_HOME_DAY,    // «целый день дома, и ей не скучно» (instead of the car: he stayed home, ch4/Morning.cpp)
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

struct Ledger {
    Bonds bonds;
    NameGame name;
    Flags<Moment> moments;
    Flags<Note> notes;
    Flags<Diary> diary;
    Flags<Habit> broken;   // habits the player broke
    int flirts = 0;        // how many times he played back (jabbed, stayed, teased: `static constexpr bool flirt = true;` on the event); the night of chapter 9 needs Thresholds::nightFlirts
    int moves = 0;         // how many times he said «да» to Moscow (ch5, ch7: `static constexpr bool moves = true;` on the event)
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
            case Moment::SHIRT: return diary.has(Diary::SHIRT) || (diary.has(Diary::HIM) && moments.has(Moment::SHIRT));
            case Moment::FIRST_PURR: return diary.has(Diary::PURR) || notes.has(Note::KUNI_PURR);
            case Moment::KISS_HEAD: return diary.has(Diary::KISS);
            case Moment::ASKED_IF_ATE: return diary.has(Diary::ATE) || notes.has(Note::KUNI_ATE);
            case Moment::TOLD_PARENTS: return diary.has(Diary::PARENTS);
            case Moment::NOT_REAL: return diary.has(Diary::NOT_REAL);
            case Moment::KUN_IN_DARK: return diary.has(Diary::KUN);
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
        if constexpr (requires { T::moves; }) moves += T::moves ? 1 : 0;
        if constexpr (requires { T::flirt; }) flirts += T::flirt ? 1 : 0;
        if constexpr (requires { T::strength; }) strength += T::strength;
        if constexpr (requires { T::dead; }) kuniDead = kuniDead || T::dead;
        tell(*this, event);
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
 * auto lap = co_await choose<ch1::Lap>(L, {
 *     { .text = "«эм. давай ты на диван»", .pick = ch1::LapBack {} },
 *     { .text = "(сушить дальше)", .pick = ch1::LapStay {} },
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
