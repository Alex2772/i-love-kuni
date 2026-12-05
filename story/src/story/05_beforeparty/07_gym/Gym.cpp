// «Абонемент» (TASK_side_cast_expansion.md «Календарь», week 2), no number; only with Yara (`gymWithYara`: he beat
// «лень» and «соц. неловкость» in the workshop and talked to her). She promised to take him to her gym there («будешь
// блины подавать. для начала.», 02_world/02_workshop/Yara.cpp) and keeps it. Wednesday 7:00, the morning after Barsuk's
// walk (chapter 12 ends on Tuesday night): his first time in a real gym, Kuni pays off his old lie «у меня дома качалка»
// (02_world/01_wedding) with one line from the phone (hers, asked 2026-12-05); he is weak and out of breath, she coaches
// and teases, her hands put his elbows right (the rhyme of her hand over his at the hood), and at the reception he picks
// «полгода» (GymHalfYear: «одиночество» quotes it, 09_not_two_days) or «разовое» (GymOneOff). Her page: alone at the
// rack, «дойдёт ли до завтра». The chapter ends there; the Wednesday goes on with the noon at his desk and chapter 13.
// `gymThursday` (08_hood/GymThursday.cpp) is the next morning, played after chapter 13 by `weekClose`: sore, the second session (a
// one-off buys another one himself), a real talk between the sets (her garage as chapter 11 left it, her mum and the law
// school, what she wants; «а ты?» — ⭐ honest or «ничего интересного»), «в субботу я тут в десять» (the Saturday pings him
// in epWake, 99_endings/Epilogues.cpp). Nothing is decided here: the party (chapter 14) is where she may come with him.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/05_beforeparty/07_gym/Garage.h"
#include "story/05_beforeparty/07_gym/Images.h"

using namespace kn;

namespace story {
namespace {

using gym::Garage;

/// Tuesday night's chat (after the walk, past the 23:06 notifications), read at Wednesday's dawn: she keeps the workshop's
/// promise. After «ок, поняла» he writes first (his «узнаю как-нибудь, как она» of chapter 11).
std::vector<kn::Notification> invitation(Garage garage) {
    if (garage == Garage::UNKNOWN) {
        return { mine("как ты? как гараж?"), { "Яра", "о. живой." }, { "Яра", "завтра в 7. зал у остановки, над аптекой. обещала взять — беру." },
                 { "Яра", "будешь блины подавать. для начала." } };
    }
    return { { "Яра", "помнишь, обещала взять тебя в зал?" }, { "Яра", "завтра в 7. у остановки, над аптекой." },
             { "Яра", "будешь блины подавать. для начала." }, mine("приду") };
}

/// Wednesday dawn: the alarm, her chat, the sneakers; Kuni from the shoe shelf pays off «у меня дома качалка».
Scene<> wednesdayHome(Garage garage) {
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

/// Wednesday: the gym from the door, the treadmill, the empty bar and her hands on his elbows.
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

/// Wednesday: she shows how (from behind, he in the mirror), the plates he carries for her, his tiny weight, flat on the bench.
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

/// Wednesday: the reception, «полгода» or «разовое» (a real choice: GymHalfYear / GymOneOff), the door; then her page,
/// alone at the rack.
Scene<> membership(Ledger& L) {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::gym::reception, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "разовое — четыреста. месяц — три. полгода — двенадцать.", .at = Point { 0.46f, 0.13f }, .width = 0.32f, .tailAt = Point { 0.43f, 0.26f } });   // the tail to her head, not to the counter
    co_await yara(Say { .text = "выгодней. я не продаю, я считаю.", .at = Point { 0.2f, 0.62f }, .join = true, .width = 0.26f, .tailAt = Point { 0.38f, 0.22f } });
    const auto pass = co_await choose<ch7::GymPass>(L, {
        { .text = "«полгода»", .pick = ch7::GymHalfYear {} },
        { .text = "«разовое»", .pick = ch7::GymOneOff {} },
    });
    const bool halfYear = std::holds_alternative<ch7::GymHalfYear>(pass);
    // the same reception, cropped on who speaks: he on the right (read first), her answer on the left
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::gym::reception, .focus = { 0.73f, 0.4f }, .zoom = 2.f });
    co_await papik(Say { .text = halfYear ? "полгода." : "разовое.", .at = Point { 0.3f, 0.12f }, .width = 0.5f, .tailAt = Point { 0.45f, 0.3f } });
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::gym::reception, .focus = { 0.45f, 0.42f }, .zoom = 2.f });
    co_await yara(Say { .text = halfYear ? "о как." : "честно.", .at = Point { 0.72f, 0.1f }, .width = 0.46f, .tailAt = Point { 0.6f, 0.25f } });
    co_await yara(Say { .text = halfYear ? "ну всё. полгода я тебя пинаю. сам подписался." : "лучше, чем полгода купить и к декабрю сдуться.", .at = Point { 0.3f, 0.78f }, .join = true, .width = 0.5f, .tailAt = Point { 0.72f, 0.1f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::gym::card_tap, .focus = { 0.52f, 0.5f }, .zoom = 2.0f });   // closer: the bank line has to be readable
    // the phone lies sideways over the terminal: the notification runs along it, readable
    screen(screens7::messenger("Банк", { { "Банк", halfYear ? "Покупка 12 000 ₽ · абонемент, 6 месяцев" : "Покупка 400 ₽ · разовое посещение" } })); screenCorners(Quad { { 0.3214f, 0.3329f }, { 0.7629f, 0.4957f }, { 0.7071f, 0.6886f }, { 0.2400f, 0.4786f } });
    co_await sfx("пик", Point { 0.5f, 0.85f });   // the terminal under the phone
    co_await papik(Say { .text = halfYear ? "Полгода вперёд." : "Один раз.", .kind = BubbleKind::THOUGHT, .at = Point { 0.82f, 0.15f }, .width = 0.26f, .tailAt = Point { 1.05f, 0.3f } });
    co_await papik(Say { .text = halfYear ? "Я никогда ничего не планировал на полгода." : "Прийти ещё — решу сам. Без бумажки.", .kind = BubbleKind::THOUGHT, .at = Point { 0.18f, 0.75f }, .width = 0.28f, .tailAt = Point { 0.82f, 0.15f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::gym::door_out, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "завтра в семь.", .at = Point { 0.62f, 0.1f }, .width = 0.22f, .tailAt = Point { 0.76f, 0.3f } });
    co_await yara(Say { .text = "мышцы будут болеть. это нормально.", .at = Point { 0.56f, 0.42f }, .join = true, .width = 0.24f, .tailAt = Point { 0.62f, 0.2f } });
    co_await papik(Say { .text = "а ныть можно?", .at = Point { 0.14f, 0.55f }, .width = 0.2f, .tailAt = Point { 0.36f, 0.3f } });

    // closer on her: the answer gets its own beat; then her page (1–2 thoughts, as Kuni's interludes): people quit after
    // the first time
    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::gym::door_out, .focus = { 0.72f, 0.45f }, .zoom = 1.5f });
    co_await yara(Say { .text = "можно. не мне.", .at = Point { 0.84f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.66f, 0.25f } });
    panel({ .rect = { 0, 0.36f, 1, 0.38f }, .bg = img::gym::yara_alone, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "Сам пришёл. В семь.", .kind = BubbleKind::THOUGHT, .at = Point { 0.84f, 0.12f }, .width = 0.22f, .tailAt = Point { 0.6f, 0.22f } });
    co_await yara(Say { .text = "Гриф чуть не уронил — и не ушёл.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.66f }, .join = true, .width = 0.26f, .tailAt = Point { 0.84f, 0.2f } });
    panel({ .rect = { 0, 0.74f, 1, 0.26f }, .bg = img::gym::yara_alone, .focus = { 0.55f, 0.3f }, .zoom = 1.5f });
    co_await yara(Say { .text = halfYear ? "Полгода купил." : "Разовое взял. Честный.", .kind = BubbleKind::THOUGHT, .at = Point { 0.82f, 0.2f }, .width = 0.26f, .tailAt = Point { 0.62f, 0.3f } });
    co_await yara(Say { .text = "…посмотрим, дойдёт ли до завтра.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.72f }, .join = true, .width = 0.28f, .tailAt = Point { 0.84f, 0.32f } });
}

}   // namespace

Scene<> chapterGym(Ledger& L, const Ch7Result& ch7) {
    co_await chapter({ .title = "Абонемент" });
    co_await wednesdayHome(gym::garageOf(ch7));
    co_await firstSets();
    co_await herTerritory();
    co_await membership(L);
}

}   // namespace story

// default: no chat in chapter 11 (her garage unknown: he writes first); both mornings, as the week plays them
KN_SANDBOX(gym) {
    story::Ledger L;
    co_await story::chapterGym(L, story::Ch7Result {});
    co_await story::gymThursday(L, story::Ch7Result {});
}

// she took the garage herself (yara ≥ epilogueYara in chapter 11)
KN_SANDBOX(gym_garage) {
    story::Ledger L;
    const story::Ch7Result ch7 { .yara = story::ch7::YaraCalled { .garageRented = true } };
    co_await story::chapterGym(L, ch7);
    co_await story::gymThursday(L, ch7);
}

// «может, и правда вернуться»: she still thinks about the law school
KN_SANDBOX(gym_law) {
    story::Ledger L;
    const story::Ch7Result ch7 { .yara = story::ch7::YaraCalled { .future = story::ch7::YaraFuture { story::ch7::FutureBack {} } } };
    co_await story::chapterGym(L, ch7);
    co_await story::gymThursday(L, ch7);
}
