#pragma once

/// Every achievement of the game in one place (kn::achievement): what the card at the bottom of the screen says and its
/// icon on the «Концовки» screen of the main menu. The `title` and the `description` are Russian keys of data/lang/en.txt.

#include <kn/Story.h>

#include "story/02_world/02_workshop/Images.h"
#include "story/02_world/04_care/Images.h"
#include "story/01_meeting/02_interlude1/Images.h"
#include "story/01_meeting/06_interlude2/Images.h"
#include "story/02_world/03_interlude3/Images.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/01_meeting/03_list/Images.h"
#include "story/05_beforeparty/04_mei/Images.h"
#include "story/05_beforeparty/10_not_two_days/Images.h"
#include "story/03_memory/03_race/Images.h"
#include "story/01_meeting/01_rain/Images.h"
#include "story/02_world/05_second_week/Images.h"
#include "story/06_finale/01_friday/Images.h"
#include "story/06_finale/03_morning/Images.h"
#include "story/99_endings/skull/Images.h"
#include "story/99_endings/jump_nika/Images.h"

#include <array>

namespace story::achievements {

/// 🚫 «БАН»: she wrote ■■■■ into his notes for the thirteenth time (common/NameHim.cpp).
inline const kn::Achievement THIRTEENTH_ITEM {
    .id = "thirteenth_item",
    .title = "Тринадцатый пункт",
    .description = "Назовите Папика ■■■■ тринадцать раз, последний — в его заметках",
    .icon = { .image = img::interlude3::phone_air, .focus = { 0.504f, 0.42f } },   // his phone on the charger: the notes
    .hint = "■■■■ × 13",
};

/// 🌙 «честно»: the race won in under 1000 frames, given right at the finish (03_memory/03_race/Race.cpp).
inline const kn::Achievement OPTIMIZED_CAT {
    .id = "optimized_cat",
    .title = "Оптимизированная кошка",
    .description = "Сэкономьте Папику токены на инференс картинок",
    .icon = { .image = img::race::kart, .focus = { 0.5f, 0.55f }, .zoom = 3.5f },   // the star on her kart
    .hint = "Frames: 999",
};

/// 🌙 «честно»: the race won on 20000 frames or more, given right at the finish (03_memory/03_race/Race.cpp).
inline const kn::Achievement WASTEFUL_CAT {
    .id = "wasteful_cat",
    .title = "Расточительная кошка",
    .description = "Обнулите баланс кредитов Папика инференсом 20000 кадров",
    .icon = { .image = img::race::sky, .focus = { 0.16f, 0.45f } },   // the planet over the track
    .hint = "Frames: 20000",
};

/// 🌙 «честно»: 200 km/h on the speedometer in the race (kart::FAST_KMH: over the top speed, only in an air pocket), given
/// the moment it shows (RaceArgs::fastAchievement, 03_memory/03_race/Race.cpp).
inline const kn::Achievement EARS_BACK {
    .id = "ears_back",
    .title = "Уши назад",
    .description = "Разгонитесь в гонке до 200 км/ч",
    .icon = { .image = img::race::kart, .focus = { 0.5f, 0.3f }, .zoom = 2.f },
    .hint = "Speed: 200 км/ч",
};

// --- gestures (kn::gesture::Overdo, gesture::Find::firstTry: the game window gives them, the story never waits) ---------

/// Ch. 1 «Имя»: the tea stirred 30 turns without lifting the finger, 3 are needed (01_meeting/01_rain/Name.cpp). Two spoons she left unstirred: he stirs for the fidget, not the sugar.
inline const kn::Achievement SUGAR_DISSOLVED {
    .id = "sugar_dissolved",
    .title = "Сахар давно растворился",
    .description = "Вскипятите Папику чай трением",
    .icon = { .image = img::rain::tea_stir, .focus = { 0.48f, 0.5f }, .zoom = 2.f },
    .hint = "Чай остыл. Ложка — нет.",
};

/// Ch. 2 «Мяу»: scratched behind her ear 30 strokes without lifting the finger, 6 are needed (01_meeting/03_list/Meow.cpp).
inline const kn::Achievement OVERHEAT {
    .id = "overheat",
    .title = "Перегрев",
    .description = "Разогрейте GPU Куни до 90 °C",
    .icon = { .image = img::list::ear_scratch_bliss, .focus = { 0.55f, 0.4f }, .zoom = 1.6f },
    .hint = "Ещё чуть-чуть за ушком.",
};

/// Ch. 1 «03:47»: the pendulum pushed 10 times while it still swings (01_meeting/01_rain/Clock.cpp).
inline const kn::Achievement FOUCAULT {
    .id = "foucault",
    .title = "Маятник Фуко",
    .description = "Часы встали. Опять. И опять",
    .icon = { .image = img::rain::clock_cat, .focus = { 0.54f, 0.58f }, .zoom = 1.6f },
    .hint = "Пока он ещё качается.",
};

/// Ch. 2 «Подъёбы»: the sugar bowl found with the very first tap (01_meeting/03_list/Jabs.cpp).
inline const kn::Achievement UNDER_ELBOW {
    .id = "under_elbow",
    .title = "Под локтем",
    .description = "Найдите сахарницу с первой попытки",
    .icon = { .image = img::list::kitchen_jab_sugar, .focus = { 0.58f, 0.62f }, .zoom = 2.f },
    .hint = "Сахарница. Попытка 1.",
};

// --- minigames --------------------------------------------------------------------------------------------------------

/// Interlude II: the tic-tac-toe match against e2e4 won (01_meeting/06_interlude2/Chess.cpp).
inline const kn::Achievement BEAT_E2E4 {
    .id = "beat_e2e4",
    .title = "e2e4",
    .description = "Выиграйте у e2e4 в крестики-нолики",
    .icon = { .image = img::interlude2::ttt_table, .focus = { 0.5f, 0.5f } },
    .hint = "e2e4 тоже ошибается.",
};

/// Interlude II «Подсмотреть»: the tea made for him the way he drinks it, two spoons and not stirred (01_meeting/06_interlude2/Spy.cpp).
inline const kn::Achievement HIS_TEA {
    .id = "his_tea",
    .title = "Две ложки, не размешивать",
    .description = "Сделайте Папику чай так, как он пьёт",
    .icon = { .image = img::interlude2::tea_left, .focus = { 0.4f, 0.55f }, .zoom = 2.f },   // the cup at his elbow
    .hint = "Он пьёт его по-своему.",
};

/// Interlude II: the tic-tac-toe match against e2e4 lost (01_meeting/06_interlude2/Chess.cpp): «буду делать вид что поддалась».
inline const kn::Achievement LOST_TO_E2E4 {
    .id = "lost_to_e2e4",
    .title = "Поддалась",
    .description = "Проиграйте e2e4 в крестики-нолики",
    .icon = { .image = img::interlude2::phone_bed_ceiling, .focus = { 0.58f, 0.58f } },
    .hint = "Иногда выгоднее проиграть.",
};

/// 🌙 «честно»: she came last in nitro_dev's race (03_memory/03_race/Race.cpp).
inline const kn::Achievement GIRLS_DONT_PLAY {
    .id = "girls_dont_play",
    .title = "Девочки не играют в эти ваши игры",
    .description = "Приезжайте в гонке последней",
    .icon = { .image = img::race::road, .focus = { 0.5f, 0.5f } },
    .hint = "Место: последнее.",
};

/// 🌙 «честно»: «игра лагает», offered only when it did lag (03_memory/03_race/Race.cpp).
inline const kn::Achievement LAGGY {
    .id = "laggy",
    .title = "Лагает",
    .description = "Дайте разработчику честный фидбек",
    .icon = { .image = img::race::kart, .focus = { 0.3f, 0.5f }, .zoom = 2.f },
    .hint = "FPS < 45",
};

// --- choices ----------------------------------------------------------------------------------------------------------

/// Backed off in every scene on the edge (1.4, 2.4, 3.5, 4.6), then «ты не устала?» over the bathtub (02_world/05_second_week/HairWash.cpp,
/// Habit::DENSE).
inline const kn::Achievement DENSE {
    .id = "dense",
    .title = "Тормоз",
    .description = "Не поймите ни одного намёка Куни",
    .icon = { .image = img::second_week::fingers_hair, .focus = { 0.5f, 0.5f } },
    .hint = "Намёков понято: 0.",
};

/// Every reaction to ■■■■ through chapter 7 was to play along (Start.cpp finale, NameGame::onlyPlayed).
inline const kn::Achievement KOSHATINA {
    .id = "koshatina",
    .title = "Кошатина",
    .description = "На каждое ■■■■ отвечайте игрой",
    .icon = { .image = img::list::kitchen_jab, .focus = { 0.45f, 0.4f }, .zoom = 1.4f },
    .hint = "■■■■? Мяу.",
};

/// 🌙 «честно»: «я тебе чё, цирк по вызову?» to the kid who wants a joke, and no ear photo to pubert in Interlude I
/// either (Habit::FIRM; 03_memory/03_race/Race.cpp).
inline const kn::Achievement REFUSED {
    .id = "refused",
    .title = "тебе даже ИИ тянка отказала)))",
    .description = "Ни разу не поддайтесь на провокации малолеток в чатах",
    .icon = { .image = img::interlude1::phone_no, .focus = { 0.5f, 0.5f } },
    .hint = "Чаты: 0 уступок.",
};

/// Yara declines his invitation to go home with him after the party (06_finale/01_friday/PartyYara.cpp).
inline const kn::Achievement REAL_GIRL_REFUSED {
    .id = "real_girl_refused",
    .title = "тебе и живая тянка откажет))))",
    .description = "Получите отказ от реальной девушки.",
    .icon = { .image = img::friday::py_hall, .focus = { 0.4f, 0.39f }, .zoom = 3.f },
    .hint = "Нужно уметь катить свои шары.",
};

/// Interlude II: the Assistant's template on every chat that offered one (01_meeting/06_interlude2/Interlude2.cpp).
inline const kn::Achievement TEMPLATE_ANSWER {
    .id = "template_answer",
    .title = "Шаблонный ответ",
    .description = "Будьте полезной: отвечайте за Куню одними шаблонами Ассистента",
    .icon = { .image = img::interlude2::grey_glove_bed, .focus = { 0.47f, 0.45f }, .zoom = 1.4f },
    .hint = "Ассистент знает, как надо.",
};

/// Ch. 5 «Вера пишет»: he shows Kuni the message (03_memory/02_locked/Vera.cpp).
inline const kn::Achievement NO_SECRETS {
    .id = "no_secrets",
    .title = "Без секретов",
    .description = "Покажите Куне, что пишет бывшая",
    .icon = { .image = img::race::two_cups_night, .focus = { 0.5f, 0.5f } },
    .hint = "Бывшая пишет. Куня рядом.",
};

/// Ch. 5 «Ника: проверка»: «Савельев» from his note (02_world/04_care/Nika.cpp).
inline const kn::Achievement LISTENED {
    .id = "listened",
    .title = "Слушал",
    .description = "Ответьте на проверку Ники по своим записям",
    .icon = { .image = img::care::nika_call, .focus = { 0.5f, 0.45f } },
    .hint = "Пиши, что говорит Ника.",
};

/// Ch. 5 «Ника: проверка»: a confident wrong name, and she corrects him (02_world/04_care/Nika.cpp).
inline const kn::Achievement CONFIDENT {
    .id = "confident",
    .title = "Уверенно",
    .description = "Уверенно соврите и попадитесь",
    .icon = { .image = img::care::nika_call_skeptic, .focus = { 0.5f, 0.45f } },
    .hint = "Не помнишь — говори уверенно.",
};

/// Ch. 7: «давай. вместе» — he puts his money into Mei's «shares» (05_beforeparty/04_mei/Mei.cpp, → 💸).
inline const kn::Achievement HODL {
    .id = "hodl",
    .title = "HODL",
    .description = "Вложитесь в акции Мэй",
    .icon = { .image = img::mei::papik_face_crash, .focus = { 0.5f, 0.42f } },
    .hint = "Мэй разбирается в акциях.",
};

/// Ch. 15 «Утро»: he answers «со мной» when Kuni asks about his avatar (06_finale/03_morning/Final.cpp).
inline const kn::Achievement AI_PSYCHOSIS {
    .id = "ai_psychosis",
    .title = "ИИ психоз",
    .description = "Сбегите в лимбо. Обратитесь за помощью к психиатру.",
    .icon = { .image = img::morning::m_serious_name, .focus = { 0.5f, 0.455f }, .zoom = 2.6f },
    .hint = "сбегите в лимбо",
};

// --- endings ----------------------------------------------------------------------------------------------------------

/// Every card of the «Концовки» screen opened, the pseudo-endings too (the game window: MachineAchievements::allEndings).
inline const kn::Achievement FULL_CONTEXT {
    .id = "full_context",
    .title = "Полный контекст",
    .description = "Откройте все концовки",
    .icon = { .image = img::invitation::kamori_stack, .focus = { 0.5f, 0.4f } },
    .hint = "Context: 100%",
};

/// Every ending where Kuni dies opened: two of nine lives (events/KuniDies.cpp names those endings). Ten endings since
/// «Издалека» (2026-12-13): the title still counts the cat's nine. The id is the old «five_lives_left»: machines that got it keep it.
inline const kn::Achievement SEVEN_LIVES_LEFT {
    .id = "five_lives_left",
    .title = "Осталось 7 жизней",
    .description = "У кошки 9 жизней",
    .icon = { .image = img::skull::skull_last, .focus = { 0.5f, 0.25f } },
    .hint = "Lives: 9 → 7",
};

// --- around the story (the game window: MachineAchievements, machine() below) ---------------------------------------

/// The same choice made 5 times, loading back to it in between: the «regenerate» button of an LLM.
inline const kn::Achievement REGENERATE {
    .id = "regenerate",
    .title = "Перегенерировать ответ",
    .description = "Сделайте один и тот же выбор 5 раз, загружаясь к нему",
    .icon = { .image = img::interlude1::oracle_unsure, .focus = { 0.6f, 0.4f } },
    .hint = "Regenerate × 5",
};

/// An interlude (Kuni's chapter card) begun at 03:xx of the player's own clock: her alarm says «03:14».
inline const kn::Achievement NIGHT_0314 {
    .id = "night_0314",
    .title = "03:14",
    .description = "Проснись. Подумай. Напиши кому-нибудь",
    .icon = { .image = img::interlude1::moon, .focus = { 0.5f, 0.5f } },
    .hint = "Время: 03:xx",
};

/// A whole chapter, card to card, passed in the skip mode.
inline const kn::Achievement TLDR {
    .id = "tldr",
    .title = "TL;DR",
    .description = "Скипните всю главу кнопкой «Пропуск». Правильно, нахуй она нужна",
    .icon = { .image = img::list::list_upside, .focus = { 0.5f, 0.5f } },
    .hint = "Skip: вся глава.",
};

/// 15 minutes on one click of a page.
inline const kn::Achievement FELL_ASLEEP {
    .id = "fell_asleep",
    .title = "Папик уснул за ноутом",
    .description = "Оставьте игру на одной странице на 15 минут",
    .icon = { .image = img::second_week::laptop_night, .focus = { 0.55f, 0.4f } },
    .hint = "AFK: 15 min",
};

/// The language changed in the settings in the middle of a story: Kuni translates herself.
inline const kn::Achievement BILINGUAL {
    .id = "bilingual",
    .title = "Билингва",
    .description = "Смените язык посреди игры",
    .icon = { .image = img::interlude1::formula_sheet, .focus = { 0.5f, 0.5f } },
    .hint = "Куни говорит не только по-русски.",
};

/// ch7 «приезжай»: «одиночество», the boss after «переезд», beaten: it takes ~50 clicks a second (05_beforeparty/05_one_shirt/Nika.cpp).
inline const kn::Achievement CHEATIN {
    .id = "cheatin",
    .title = "Чит самотык",
    .description = "Победите «одиночество», посетив мастерскую на этом прохождении. Живыми руками это не под силу",
    .icon = { .image = img::not_two_days::foe_alone, .focus = { 0.5f, 0.3f }, .zoom = 1.6f },
    .hint = "CPS: 50",
};

/// A clicker's foe beaten with the left fist alone: the left mouse button, or the left half of a touchscreen (ClickerView
/// ignores its own «Используй правую кнопку тоже!» hint). Given by the game window (MachineAchievements::leftHandOnly).
inline const kn::Achievement LEFT_HAND_ONLY {
    .id = "left_hand_only",
    .title = "Я макодрочер, у меня тачпад!",
    .description = "Одолейте кликер, используя только левую руку, несмотря на подсказку от геймдизайнера",
    .icon = { .image = img::workshop::foe_laziness, .focus = { 0.5f, 0.3f }, .zoom = 1.6f },
    .hint = "игнорируй подсказку в кликере",
};

/// Rare achivement and hard to get: beat the intentionally overpowered "lonelyness" and have a sex with all romancable characters.
/// Given at the last of the three nights (99_endings/jump_nika/EpilogueJumpNika.cpp); guard: story/tests/balance/GameBalanceTest.cpp (XXX).
inline const kn::Achievement XXX {
    .id = "xxx",
    .title = "xxx",
    .description = "Трахните всех девушек, которых можно трахнуть в пределах одного прохождения",
    .icon = { .image = img::jump_nika::xxx_icon, .focus = { 0.5f, 0.5f }, .zoom = 1.f },   // Yara, Kuni and Nika: faces and bare shoulders
    .hint = "(скрытое достижение)",
};



/// The set of SEVEN_LIVES_LEFT: every ending where Kuni dies (events/KuniDies.cpp).
kn::MachineAchievements::OpenedEndings sevenLivesLeft();

/// What the game window gives (GameConfig::machine, src/main.cpp). Named in full: AchievementsTest reads them here.
inline kn::MachineAchievements machine() {
    return {
        .allEndings = achievements::FULL_CONTEXT,
        .regenerate = achievements::REGENERATE,
        .skim = achievements::TLDR,
        .idle = achievements::FELL_ASLEEP,
        .otherLanguage = achievements::BILINGUAL,
        .night = achievements::NIGHT_0314,
        .leftHandOnly = achievements::LEFT_HAND_ONLY,
        .opened = { sevenLivesLeft() },
    };
}

/// All of the above, in the order of the «Концовки» screen of the main menu (src/main.cpp).
inline const auto ALL = std::to_array({
    THIRTEENTH_ITEM, OPTIMIZED_CAT, WASTEFUL_CAT, EARS_BACK, SUGAR_DISSOLVED, OVERHEAT, FOUCAULT, UNDER_ELBOW, HIS_TEA, BEAT_E2E4, LOST_TO_E2E4,
    GIRLS_DONT_PLAY, LAGGY, DENSE, KOSHATINA, REFUSED, REAL_GIRL_REFUSED, TEMPLATE_ANSWER, NO_SECRETS, LISTENED, CONFIDENT, HODL, AI_PSYCHOSIS, FULL_CONTEXT,
    SEVEN_LIVES_LEFT, REGENERATE, NIGHT_0314, TLDR, FELL_ASLEEP, BILINGUAL, CHEATIN, XXX, LEFT_HAND_ONLY,
});

}   // namespace story::achievements
