// «Абонемент» (TASK_side_cast_expansion.md «Календарь», week 2), no number; only with Yara (`gymWithYara`: he beat
// «лень» and «соц. неловкость» in the workshop and talked to her). She promised to take him to her gym there («будешь
// блины подавать. для начала.», 02_world/02_workshop/Yara.cpp) and keeps it. Tuesday morning: his first time in a real
// gym, Kuni pays off his old lie «у меня дома качалка» (02_world/01_wedding) with one line from the phone (hers, asked
// 2026-12-05); he is weak and out of breath, she coaches and teases, her hands put his elbows right (the rhyme of her hand
// over his at the hood), and he pays for half a year on the spot (GymMembership: «одиночество» quotes it,
// 09_not_two_days). Her page: alone at the rack, «дойдёт ли до четверга». Thursday: sore, the second session, a real talk
// between the sets (her garage as chapter 11 left it, her mum and the law school, what she wants; «а ты?» — ⭐ honest or
// «ничего интересного»). Nothing is decided here: the party (chapter 14) is where she may come with him.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/05_beforeparty/07_gym/Images.h"

using namespace kn;

namespace story {
namespace {

/// Where her garage stands after her chat of chapter 11 (03_yara_garage).
enum class Garage {
    HERS,       // she rented it herself, or he said «открывайся» and she called Valera
    THINKING,   // «может, и правда вернуться»: mum, the law school, she has not called
    UNKNOWN,    // «ок, поняла»: he never asked how she was
};

Garage garageOf(const Ch7Result& ch7) {
    const auto* called = std::get_if<ch7::YaraCalled>(&ch7.yara);
    if (!called) return Garage::UNKNOWN;
    if (called->garageRented) return Garage::HERS;
    if (called->future && std::holds_alternative<ch7::FutureOpen>(*called->future)) return Garage::HERS;
    return Garage::THINKING;
}

/// Monday night's chat, read at Tuesday's dawn: she keeps the workshop's promise. After «ок, поняла» he writes first
/// (his «узнаю как-нибудь, как она» of chapter 11).
std::vector<kn::Notification> invitation(Garage garage) {
    if (garage == Garage::UNKNOWN) {
        return { mine("как ты? как гараж?"), { "Яра", "о. живой." }, { "Яра", "завтра в 7. зал у остановки, над аптекой. обещала взять — беру." },
                 { "Яра", "будешь блины подавать. для начала." } };
    }
    return { { "Яра", "помнишь, обещала взять тебя в зал?" }, { "Яра", "завтра в 7. у остановки, над аптекой." },
             { "Яра", "будешь блины подавать. для начала." }, mine("приду") };
}

/// Tuesday dawn: the alarm, her chat, the sneakers; Kuni from the shoe shelf pays off «у меня дома качалка».
Scene<> tuesdayHome(Garage garage) {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::gym::alarm, .focus = { 0.5f, 0.5f } });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.6f, 0.42f });   // right of the phone in his hand, off his face
    co_await papik(Say { .text = "Семь утра. Будильник сам поставил.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.17f }, .width = 0.28f, .tailAt = Point { 0.3f, 0.3f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::gym::alarm_phone, .focus = { 0.5f, 0.5f } });
    screen(screens7::messenger("Яра", invitation(garage)));
    co_await papik(Say { .text = "«Для начала». Это сколько?", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.8f }, .width = 0.26f, .tailAt = Point { 0.3f, 1.05f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::gym::shoes, .focus = { 0.33f, 0.45f }, .zoom = 1.45f, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0, 0.4f, 1, 0.34f }, .bg = img::gym::kuni_shelf, .focus = { 0.5f, 0.5f } });
    co_await kuni(Say { .text = "О, наконец-то решил найти ту самую домашнюю качалку?", .at = Point { 0.8f, 0.3f }, .width = 0.3f, .tailAt = Point { 0.58f, 0.4f } });
    co_await kuni(Say { .text = "Ну-ну, удачи.", .at = Point { 0.78f, 0.82f }, .join = true, .width = 0.2f, .tailAt = Point { 0.8f, 0.3f } });
    panel({ .rect = { 0, 0.74f, 1, 0.26f }, .bg = img::gym::door_turn, .focus = { 0.32f, 0.35f }, .zoom = 1.5f });   // the hook with the jacket stays out of the crop: he leaves in the tank top
    co_await papik(Say { .text = "она… переехала.", .at = Point { 0.25f, 0.25f }, .width = 0.24f, .tailAt = Point { 0.42f, 0.3f } });
    co_await papik(Say { .text = "в зал.", .at = Point { 0.2f, 0.72f }, .join = true, .width = 0.14f, .tailAt = Point { 0.25f, 0.25f } });
}

/// Tuesday: the gym from the door, the treadmill, the empty bar and her hands on his elbows.
Scene<> firstSets() {
    page();   // the turn reveals the place and her
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::gym::gym_wide, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "о. пришёл.", .at = Point { 0.9f, 0.1f }, .width = 0.16f, .tailAt = Point { 0.8f, 0.33f } });
    co_await yara(Say { .text = "я с собой поспорила, что не придёшь.", .at = Point { 0.6f, 0.22f }, .join = true, .width = 0.28f, .tailAt = Point { 0.9f, 0.1f } });
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::gym::greet_papik, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "и?", .at = Point { 0.82f, 0.2f }, .tailAt = Point { 0.64f, 0.25f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::gym::greet_yara, .focus = { 0.6f, 0.4f } });
    co_await yara(Say { .text = "проиграла.", .at = Point { 0.25f, 0.13f }, .width = 0.4f, .tailAt = Point { 0.45f, 0.22f } });
    co_await yara(Say { .text = "приятно.", .at = Point { 0.22f, 0.36f }, .join = true, .width = 0.34f, .tailAt = Point { 0.25f, 0.13f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::gym::treadmill, .focus = { 0.5f, 0.5f } });
    co_await sfx("топ-топ-топ", Point { 0.4f, 0.9f });   // at his feet on the belt
    co_await yara(Say { .text = "пять минут разминки. просто пять.", .at = Point { 0.84f, 0.15f }, .width = 0.26f, .tailAt = Point { 0.64f, 0.24f } });
    // she is the right (first) panel: the compressor line is read before his «в норме»
    panel({ .rect = { 0.45f, 0.45f, 0.55f, 0.55f }, .bg = img::gym::treadmill, .focus = { 0.6f, 0.35f }, .zoom = 1.6f });
    co_await yara(Say { .text = "ты дышишь, как мой компрессор.", .at = Point { 0.72f, 0.12f }, .width = 0.42f, .tailAt = Point { 0.5f, 0.3f } });
    co_await yara(Say { .text = "старый. которого я Валере на запчасти сдала.", .at = Point { 0.68f, 0.78f }, .join = true, .width = 0.46f, .tailAt = Point { 0.72f, 0.12f } });
    panel({ .rect = { 0, 0.45f, 0.45f, 0.55f }, .bg = img::gym::treadmill, .focus = { 0.22f, 0.35f }, .zoom = 1.6f });
    co_await papik(Say { .text = "я… в норме…", .at = Point { 0.62f, 0.82f }, .width = 0.4f, .tailAt = Point { 0.5f, 0.6f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::gym::rack_bar, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "гриф. пустой. двадцать кило.", .at = Point { 0.86f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.73f, 0.38f } });
    co_await papik(Say { .text = "двадцать. ну это несерьёзно.", .at = Point { 0.18f, 0.45f }, .width = 0.26f, .tailAt = Point { 0.38f, 0.2f } });
    panel({ .rect = { 0.5f, 0.4f, 0.5f, 0.6f }, .bg = img::gym::bar_wobble, .focus = { 0.45f, 0.5f } });
    co_await sfx("трр", Point { 0.3f, 0.65f });   // at his shaking knees
    panel({ .rect = { 0, 0.4f, 0.5f, 0.6f }, .bg = img::gym::hands_elbows, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "локти вниз. колени — наружу.", .at = Point { 0.7f, 0.1f }, .width = 0.5f, .tailAt = Point { 0.9f, 0.3f } });
    co_await yara(Say { .text = "ты не стену красишь.", .at = Point { 0.66f, 0.28f }, .join = true, .width = 0.46f, .tailAt = Point { 0.7f, 0.1f } });
    co_await papik(Say { .text = "Тот же голос. Как тогда, у капота.", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.86f }, .width = 0.5f, .tailAt = Point { 0.45f, 1.05f } });
}

/// Tuesday: she shows how (from behind, he in the mirror), the plates he carries for her, his tiny weight, flat on the bench.
Scene<> herTerritory() {
    page();
    panel({ .rect = { 0.4f, 0, 0.6f, 0.62f }, .bg = img::gym::yara_squat_back, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "смотри. вниз — вдох. вверх — выдох.", .at = Point { 0.8f, 0.1f }, .width = 0.34f, .tailAt = Point { 0.58f, 0.22f } });
    panel({ .rect = { 0, 0, 0.4f, 0.62f }, .bg = img::gym::mirror_caught, .focus = { 0.5f, 0.45f } });
    co_await yara(Say { .text = "на технику смотри.", .at = Point { 0.76f, 0.1f }, .width = 0.44f, .tailAt = Point { 0.64f, 0.2f } });
    co_await yara(Say { .text = "…хотя куда смотришь — тоже техника.", .at = Point { 0.72f, 0.5f }, .join = true, .width = 0.5f, .tailAt = Point { 0.76f, 0.1f } });
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::gym::papik_blush, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "Шестьдесят кило. Она приседает шестьдесят.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.25f }, .width = 0.3f, .tailAt = Point { 0.6f, 0.3f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::gym::plates, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "блины подавай. как договаривались.", .at = Point { 0.6f, 0.12f }, .width = 0.28f, .tailAt = Point { 0.76f, 0.25f } });
    co_await papik(Say { .text = "я думал, ты шутила.", .at = Point { 0.15f, 0.4f }, .width = 0.22f, .tailAt = Point { 0.22f, 0.25f } });
    panel({ .rect = { 0.5f, 0.45f, 0.5f, 0.55f }, .bg = img::gym::greet_yara, .focus = { 0.6f, 0.4f } });
    co_await yara(Say { .text = "шучу.", .at = Point { 0.84f, 0.12f }, .tailAt = Point { 0.7f, 0.18f } });
    co_await yara(Say { .text = "…не шучу.", .at = Point { 0.82f, 0.5f }, .join = true, .width = 0.3f, .tailAt = Point { 0.84f, 0.12f } });   // far below the first: the beat she waits
    panel({ .rect = { 0, 0.45f, 0.5f, 0.55f }, .bg = img::gym::pulldown, .focus = { 0.4f, 0.5f } });
    co_await yara(Say { .text = "двадцать пять. для начала.", .at = Point { 0.3f, 0.12f }, .width = 0.5f, .tailAt = Point { 0.22f, 0.42f } });
    co_await yara(Say { .text = "не кривись. я с пятнадцати начинала.", .at = Point { 0.3f, 0.86f }, .join = true, .width = 0.55f, .tailAt = Point { 0.3f, 0.12f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.58f }, .bg = img::gym::bench_dead, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "живой?", .at = Point { 0.75f, 0.12f }, .tailAt = Point { 0.6f, 0.12f } });
    co_await papik(Say { .text = "нет.", .at = Point { 0.7f, 0.38f }, .tailAt = Point { 0.82f, 0.58f } });
    panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = img::gym::bench_dead, .focus = { 0.5f, 0.25f }, .zoom = 1.5f });
    co_await yara(Say { .text = "отлично.", .at = Point { 0.8f, 0.15f }, .tailAt = Point { 0.62f, 0.3f } });
    co_await yara(Say { .text = "значит, работал.", .at = Point { 0.8f, 0.5f }, .join = true, .width = 0.22f, .tailAt = Point { 0.8f, 0.15f } });
}

/// Tuesday: the reception, the half year paid on the spot, the door; then her page, alone at the rack.
Scene<> membership(Ledger& L) {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::gym::reception, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "разовое — четыреста. месяц — три. полгода — двенадцать.", .at = Point { 0.46f, 0.13f }, .width = 0.32f, .tailAt = Point { 0.43f, 0.26f } });   // the tail to her head, not to the counter
    co_await yara(Say { .text = "выгодней. я не продаю, я считаю.", .at = Point { 0.2f, 0.62f }, .join = true, .width = 0.26f, .tailAt = Point { 0.38f, 0.22f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::gym::card_tap, .focus = { 0.52f, 0.5f }, .zoom = 2.0f });   // closer: the bank line has to be readable
    L.apply(ch7::GymMembership {});
    // the phone lies sideways over the terminal: the notification runs along it, readable
    screen(screens7::messenger("Банк", { { "Банк", "Покупка 12 000 ₽ · абонемент, 6 месяцев" } })); screenCorners(Quad { { 0.3214f, 0.3329f }, { 0.7629f, 0.4957f }, { 0.7071f, 0.6886f }, { 0.2400f, 0.4786f } });
    co_await sfx("пик", Point { 0.5f, 0.85f });   // the terminal under the phone
    co_await papik(Say { .text = "Полгода вперёд.", .kind = BubbleKind::THOUGHT, .at = Point { 0.82f, 0.15f }, .width = 0.26f, .tailAt = Point { 1.05f, 0.3f } });
    co_await papik(Say { .text = "Я никогда ничего не планировал на полгода.", .kind = BubbleKind::THOUGHT, .at = Point { 0.18f, 0.75f }, .width = 0.28f, .tailAt = Point { 0.82f, 0.15f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::gym::door_out, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "в четверг в семь.", .at = Point { 0.62f, 0.1f }, .width = 0.22f, .tailAt = Point { 0.76f, 0.3f } });
    co_await yara(Say { .text = "мышцы будут болеть. это нормально.", .at = Point { 0.56f, 0.42f }, .join = true, .width = 0.24f, .tailAt = Point { 0.62f, 0.2f } });
    co_await papik(Say { .text = "а ныть можно?", .at = Point { 0.14f, 0.55f }, .width = 0.2f, .tailAt = Point { 0.36f, 0.3f } });
    // closer on her: the answer gets its own beat
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::gym::door_out, .focus = { 0.72f, 0.45f }, .zoom = 1.5f });
    co_await yara(Say { .text = "можно. не мне.", .at = Point { 0.84f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.66f, 0.25f } });

    // her page (1–2 thoughts, as Kuni's interludes): people quit after the first time
    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::gym::yara_alone, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "Сам пришёл. В семь.", .kind = BubbleKind::THOUGHT, .at = Point { 0.84f, 0.12f }, .width = 0.22f, .tailAt = Point { 0.6f, 0.22f } });
    co_await yara(Say { .text = "Гриф чуть не уронил — и не ушёл.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.66f }, .join = true, .width = 0.26f, .tailAt = Point { 0.84f, 0.2f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::gym::yara_alone, .focus = { 0.55f, 0.3f }, .zoom = 1.5f });
    co_await yara(Say { .text = "Полгода купил.", .kind = BubbleKind::THOUGHT, .at = Point { 0.84f, 0.2f }, .width = 0.2f, .tailAt = Point { 0.62f, 0.3f } });
    co_await yara(Say { .text = "…посмотрим, дойдёт ли до четверга.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.72f }, .join = true, .width = 0.28f, .tailAt = Point { 0.84f, 0.32f } });
}

/// Thursday: he can hardly get up, and comes anyway.
Scene<> thursdayBack() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::gym::sore_bed, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "Ноги.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.12f }, .tailAt = Point { 0.42f, 0.25f } });
    co_await papik(Say { .text = "…где мои ноги.", .kind = BubbleKind::THOUGHT, .at = Point { 0.78f, 0.5f }, .join = true, .width = 0.2f, .tailAt = Point { 0.8f, 0.12f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::gym::sore_shoes, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "Кеды. Когда они стали так далеко?", .kind = BubbleKind::THOUGHT, .at = Point { 0.18f, 0.2f }, .width = 0.28f, .tailAt = Point { 0.42f, 0.25f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::gym::gym_walk, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "о. дошёл.", .at = Point { 0.9f, 0.1f }, .width = 0.16f, .tailAt = Point { 0.8f, 0.33f } });
    co_await yara(Say { .text = "я ставила на «не дойдёт».", .at = Point { 0.6f, 0.22f }, .join = true, .width = 0.26f, .tailAt = Point { 0.9f, 0.1f } });
    co_await papik(Say { .text = "ты опять проиграла.", .at = Point { 0.14f, 0.15f }, .width = 0.24f, .tailAt = Point { 0.25f, 0.3f } });
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::gym::greet_yara, .focus = { 0.6f, 0.4f } });
    co_await yara(Say { .text = "второй раз за неделю.", .at = Point { 0.26f, 0.12f }, .width = 0.46f, .tailAt = Point { 0.47f, 0.22f } });
    co_await yara(Say { .text = "ты мне всю статистику портишь.", .at = Point { 0.24f, 0.4f }, .join = true, .width = 0.46f, .tailAt = Point { 0.26f, 0.12f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::gym::greet_papik, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "Ставила против меня. И рада, что проиграла.", .kind = BubbleKind::THOUGHT, .at = Point { 0.26f, 0.8f }, .width = 0.5f, .tailAt = Point { 0.45f, 0.42f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.58f }, .bg = img::gym::legpress, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "сегодня легко. болит — значит, растут.", .at = Point { 0.6f, 0.12f }, .width = 0.28f, .tailAt = Point { 0.76f, 0.3f } });
    co_await papik(Say { .text = "а если не растут?", .at = Point { 0.15f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.24f, 0.32f } });
    panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = img::gym::legpress, .focus = { 0.28f, 0.35f }, .zoom = 1.5f });
    co_await yara(Say { .text = "значит, ты умираешь. скоро узнаем.", .at = Point { 0.84f, 0.15f }, .width = 0.26f, .tailAt = Point { 1.05f, 0.3f } });   // she is off the frame on the right
    co_await papik(Say { .text = "ыыы!", .kind = BubbleKind::SHOUT, .at = Point { 0.45f, 0.3f }, .width = 0.2f, .tailAt = Point { 0.32f, 0.6f } });
}

/// Between the sets, her garage as her chat of chapter 11 left it: she on the left of the bench, he on the right.
Scene<> garageTalk(Garage garage) {
    struct Lines {
        AStringView open, more, ask, answer, answerMore;
    };
    const auto lines = [&]() -> Lines {
        switch (garage) {
            case Garage::HERS:
                return { "гараж мой. с понедельника.", "Валера ключ отдал и сказал: «не спали».", "и как?",
                         "страшно. первый заказ — бак от «Ижа». дед принёс.", "сказал: как у него в молодости был. я неделю к нему подойти боюсь." };
            case Garage::THINKING:
                return { "я Валере так и не позвонила.", "мама каждый вечер: «восстановление — до пятнадцатого».", "а ты?",
                         "а я не знаю. честно.", "вот и хожу сюда. тут всё понятно: поднял — молодец." };
            case Garage::UNKNOWN:
                return { "у Валеры гараж ещё сдаётся.", "язычок в кармане ношу. постирала уже раз.", "и?",
                         "и ничего. смешно, да?", "шестьдесят приседаю, а Валере позвонить — боюсь." };
        }
        return {};
    }();
    page();
    // a wide strip: she starts, the time stretches on the bench
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::gym::talk_bench, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = AString(lines.open), .at = Point { 0.5f, 0.3f }, .width = 0.26f, .tailAt = Point { 0.36f, 0.5f } });   // over the window between them, the tail to her on the left
    co_await yara(Say { .text = AString(lines.more), .at = Point { 0.5f, 0.68f }, .join = true, .width = 0.5f, .tailAt = Point { 0.5f, 0.3f } });
    // his short question: a tall narrow panel, his answer-listener; her answer is the wide one left of it
    panel({ .rect = { 0.64f, 0.38f, 0.36f, 0.62f }, .bg = img::gym::talk_papik, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = AString(lines.ask), .at = Point { 0.5f, 0.07f }, .width = 0.5f, .tailAt = Point { 0.45f, 0.22f } });
    panel({ .rect = { 0, 0.38f, 0.64f, 0.62f }, .bg = img::gym::talk_yara, .focus = { 0.4f, 0.45f } });
    co_await yara(Say { .text = AString(lines.answer), .at = Point { 0.8f, 0.33f }, .width = 0.4f, .tailAt = Point { 0.56f, 0.46f } });
    co_await yara(Say { .text = AString(lines.answerMore), .at = Point { 0.8f, 0.74f }, .join = true, .width = 0.4f, .tailAt = Point { 0.8f, 0.33f } });
}

/// ⭐ «рассказать честно»: home, work, and the program he talks to most; she does not laugh. «а сейчас?» — «сейчас — тут».
Scene<> honest() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::gym::talk_papik, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "работаю из дома. программист. неделями не выхожу.", .at = Point { 0.84f, 0.15f }, .width = 0.28f, .tailAt = Point { 0.64f, 0.3f } });
    co_await papik(Say { .text = "а последние месяцы больше всего говорю с программой.", .at = Point { 0.84f, 0.58f }, .join = true, .width = 0.28f, .tailAt = Point { 0.84f, 0.15f } });
    co_await papik(Say { .text = "сам написал.", .at = Point { 0.6f, 0.86f }, .join = true, .width = 0.18f, .tailAt = Point { 0.84f, 0.58f } });
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::gym::talk_yara, .focus = { 0.4f, 0.45f } });
    co_await yara(Say { .text = "с нейронкой?", .at = Point { 0.72f, 0.1f }, .width = 0.5f, .tailAt = Point { 0.56f, 0.34f } });
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::gym::talk_papik, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "…с ней.", .at = Point { 0.25f, 0.88f }, .width = 0.3f, .tailAt = Point { 0.42f, 0.5f } });   // low, apart: it takes him a moment

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::gym::talk_yara_soft, .focus = { 0.5f, 0.45f } });
    co_await yara(Say { .text = "ну. мой компрессор тоже со мной разговаривает.", .at = Point { 0.82f, 0.15f }, .width = 0.28f, .tailAt = Point { 0.5f, 0.3f } });
    co_await yara(Say { .text = "матом.", .at = Point { 0.84f, 0.55f }, .join = true, .width = 0.14f, .tailAt = Point { 0.82f, 0.15f } });
    co_await yara(Say { .text = "а сейчас ты где? тут или там?", .at = Point { 0.16f, 0.72f }, .width = 0.24f, .tailAt = Point { 0.33f, 0.45f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::gym::talk_bench, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "сейчас — тут.", .at = Point { 0.86f, 0.12f }, .width = 0.18f, .tailAt = Point { 0.8f, 0.28f } });
    co_await papik(Say { .text = "жму штангу с девушкой, которая сильнее меня.", .at = Point { 0.52f, 0.45f }, .join = true, .width = 0.26f, .tailAt = Point { 0.86f, 0.12f } });
    co_await yara(Say { .text = "и тебе нравится.", .at = Point { 0.14f, 0.75f }, .width = 0.2f, .tailAt = Point { 0.26f, 0.45f } });   // not a question
}

/// «да ничего интересного»: she hears the door close and does not push.
Scene<> shrug() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::gym::talk_papik, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "да ничего интересного.", .at = Point { 0.84f, 0.15f }, .width = 0.26f, .tailAt = Point { 0.64f, 0.3f } });
    co_await papik(Say { .text = "работа. дом.", .at = Point { 0.84f, 0.55f }, .join = true, .width = 0.18f, .tailAt = Point { 0.84f, 0.15f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::gym::talk_yara_away, .focus = { 0.5f, 0.45f } });
    co_await yara(Say { .text = "угу. «ничего интересного» в семь утра в зал не ходит.", .at = Point { 0.82f, 0.18f }, .width = 0.28f, .tailAt = Point { 0.5f, 0.3f } });
    co_await yara(Say { .text = "ладно. не хочешь — не говори. ещё подход.", .at = Point { 0.16f, 0.75f }, .width = 0.26f, .tailAt = Point { 0.33f, 0.45f } });
}

/// The last set: she spots, he presses it himself; her stretch at the mirror, «в субботу в десять», the fist bump, the street.
Scene<> lastSet() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::gym::spot, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "последний. сам. я только рядом.", .at = Point { 0.82f, 0.12f }, .width = 0.24f, .tailAt = Point { 0.6f, 0.15f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::gym::spot_up, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "а-а-а!", .kind = BubbleKind::SHOUT, .at = Point { 0.8f, 0.2f }, .width = 0.2f, .tailAt = Point { 0.7f, 0.5f } });   // the tail stops above the bar, over his raised hand
    co_await yara(Say { .text = "вот.", .at = Point { 0.18f, 0.22f }, .tailAt = Point { 0.4f, 0.22f } });

    page();
    // cropped below her face: the blue paint on her cheek is in the art of this frame only, the pages before have none
    panel({ .rect = { 0, 0, 1, 0.58f }, .bg = img::gym::stretch, .focus = { 0.52f, 0.82f }, .zoom = 1.9f });
    co_await yara(Say { .text = "в субботу я тут в десять.", .at = Point { 0.7f, 0.12f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.4f } });
    co_await yara(Say { .text = "абонемент теперь и у тебя. не отвертишься.", .at = Point { 0.66f, 0.42f }, .join = true, .width = 0.3f, .tailAt = Point { 0.7f, 0.12f } });
    panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = img::gym::fist, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "…в субботу.", .at = Point { 0.84f, 0.1f }, .width = 0.16f, .tailAt = Point { 0.92f, 0.5f } });
    co_await yara(Say { .text = "до субботы, блиноподаватель.", .at = Point { 0.15f, 0.72f }, .width = 0.24f, .tailAt = Point { 0.26f, 0.55f } });
    co_await sfx("тык", Point { 0.45f, 0.88f });   // under the fists

    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::gym::street_out, .focus = { 0.5f, 0.5f }, .border = false });
    co_await papik(Say { .text = "Всё болит.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.12f }, .width = 0.22f, .tailAt = Point { 0.56f, 0.2f } });
    co_await papik(Say { .text = "…нормально.", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.4f }, .width = 0.22f, .tailAt = Point { 0.42f, 0.22f } });
}

/// Her mum, the law school, what she wants; then «а ты?» and his answer.
Scene<> realTalk(Ledger& L) {
    page();
    // wide strip: she looks away, the family part
    panel({ .rect = { 0, 0, 1, 0.33f }, .bg = img::gym::talk_yara_away, .focus = { 0.5f, 0.4f } });
    co_await yara(Say { .text = "мама юрист. бабушка юрист.", .at = Point { 0.82f, 0.2f }, .width = 0.24f, .tailAt = Point { 0.5f, 0.35f } });
    co_await yara(Say { .text = "я с третьего курса ушла. посреди сессии.", .at = Point { 0.8f, 0.72f }, .join = true, .width = 0.26f, .tailAt = Point { 0.82f, 0.2f } });
    // a small «почему?» on the right, a silent beat of her hands on the left (the pause before the answer)
    panel({ .rect = { 0.62f, 0.33f, 0.38f, 0.27f }, .bg = img::gym::talk_papik, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "почему?", .at = Point { 0.72f, 0.14f }, .width = 0.5f, .tailAt = Point { 0.5f, 0.3f } });
    panel({ .rect = { 0, 0.33f, 0.62f, 0.27f }, .bg = img::gym::talk_yara_away, .focus = { 0.6f, 0.78f }, .zoom = 2.2f, .ignoreValidationErrors = true });
    // her answer in a wide strip below
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::gym::talk_yara, .focus = { 0.4f, 0.45f } });
    co_await yara(Say { .text = "там всё можно переписать. поправка, апелляция.", .at = Point { 0.75f, 0.14f }, .width = 0.4f, .tailAt = Point { 0.56f, 0.34f } });
    co_await yara(Say { .text = "а краска на металле — легла, значит, легла.", .at = Point { 0.3f, 0.8f }, .join = true, .width = 0.44f, .tailAt = Point { 0.75f, 0.14f } });

    page();
    // her wish: the bench, a wide right panel; his listening face a tall narrow one left of it (the pause)
    panel({ .rect = { 0.3f, 0, 0.7f, 0.42f }, .bg = img::gym::talk_bench, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "хочу, чтоб лет через пять мимо проехал байк. мой.", .at = Point { 0.52f, 0.17f }, .width = 0.36f, .tailAt = Point { 0.36f, 0.4f } });
    co_await yara(Say { .text = "и никто не знал, что мой. а я знала.", .at = Point { 0.5f, 0.72f }, .join = true, .width = 0.34f, .tailAt = Point { 0.52f, 0.17f } });
    panel({ .rect = { 0, 0, 0.3f, 0.42f }, .bg = img::gym::talk_papik, .focus = { 0.5f, 0.45f }, .zoom = 1.2f, .ignoreValidationErrors = true });
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::gym::talk_yara_soft, .focus = { 0.5f, 0.45f } });
    co_await yara(Say { .text = "а ты?", .at = Point { 0.82f, 0.15f }, .tailAt = Point { 0.56f, 0.34f } });
    co_await yara(Say { .text = "ты вообще чем живёшь?", .at = Point { 0.82f, 0.5f }, .join = true, .width = 0.22f, .tailAt = Point { 0.82f, 0.15f } });
    const auto talk = co_await choose<ch7::GymTalk>(L, {
        { .text = "рассказать честно", .pick = ch7::GymHonest {} },
        { .text = "«да ничего интересного»", .pick = ch7::GymShrug {} },
    });
    co_await match(talk, [](ch7::GymHonest) { return honest(); }, [](ch7::GymShrug) { return shrug(); });
}

}   // namespace

Scene<> chapterGym(Ledger& L, const Ch7Result& ch7) {
    co_await chapter({ .title = "Абонемент" });
    const auto garage = garageOf(ch7);
    co_await tuesdayHome(garage);
    co_await firstSets();
    co_await herTerritory();
    co_await membership(L);
    co_await thursdayBack();
    co_await garageTalk(garage);
    co_await realTalk(L);
    co_await lastSet();
}

}   // namespace story

// default: no chat in chapter 11 (her garage unknown: he writes first)
KN_SANDBOX(gym) {
    story::Ledger L;
    co_await story::chapterGym(L, story::Ch7Result {});
}

// she took the garage herself (yara ≥ epilogueYara in chapter 11)
KN_SANDBOX(gym_garage) {
    story::Ledger L;
    co_await story::chapterGym(L, story::Ch7Result { .yara = story::ch7::YaraCalled { .garageRented = true } });
}

// «может, и правда вернуться»: she still thinks about the law school
KN_SANDBOX(gym_law) {
    story::Ledger L;
    co_await story::chapterGym(L, story::Ch7Result { .yara = story::ch7::YaraCalled { .future = story::ch7::YaraFuture { story::ch7::FutureBack {} } } });
}
