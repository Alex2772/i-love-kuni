// «Абонемент» (TASK_side_cast_expansion.md «Календарь», week 2), no number; only with Yara (`gymWithYara`: he beat
// «лень» and «соц. неловкость» in the workshop and talked to her). She promised to take him to her gym there («будешь
// блины подавать. для начала.», 02_world/02_workshop/Yara.cpp) and on Tuesday night asks whether he wants to come (the end
// of chapter 12, ch7::GymOffer: he may say no, then this chapter and the sore Thursday are skipped; `gymWithYara` = his «давай»).
// Wednesday 7:00, the morning after Barsuk's
// walk (chapter 12 ends on Tuesday night): his first time in a real gym, Kuni pays off his old lie «у меня дома качалка»
// (02_world/01_wedding) with one line from the phone (hers, asked 2026-12-05); he is weak and out of breath, she coaches
// and teases, her hands put his elbows right (the rhyme of her hand over his at the hood), and at the reception he picks
// «полгода» (GymHalfYear: «одиночество» quotes it, 09_not_two_days) or «разовое» (GymOneOff). Her page: alone at the
// rack, «дойдёт ли до завтра». The chapter ends there; the Wednesday goes on with the noon at his desk and chapter 13.
// Between the sets on the bench: her garage as chapter 11 left it, her mum and the law school, what she wants; «а ты?» —
// ⭐ honest or «ничего интересного»; at the door «в субботу в десять» (the Saturday pings him in epWake,
// 99_endings/Epilogues.cpp). There is no second session: `soreThursday` (08_hood/SoreThursday.cpp, played after chapter 13
// by `weekClose`) is only the sore legs. Nothing is decided here: the party (chapter 14) is where she may come with him.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/05_beforeparty/07_gym/Garage.h"
#include "story/05_beforeparty/07_gym/Images.h"

using namespace kn;

namespace story {
namespace {

using gym::Garage;

/// Tuesday night's chat (chapter 12 ends on it: her offer and his «давай», gym::offerAccepted), read again at Wednesday's
/// dawn: its tail, from her question on.
std::vector<kn::Notification> invitation() {
    const auto thread = gym::offerAccepted();
    return { thread.end() - 4, thread.end() };
}

/// Wednesday dawn: the alarm, her chat, the sneakers; Kuni from the shoe shelf pays off «у меня дома качалка».
Scene<> wednesdayHome() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::gym::h_alarm, .focus = { 0.5f, 0.5f } });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.6f, 0.42f });   // right of the phone in his hand, off his face
    co_await papik(Say { .text = "Шесть утра. Будильник сам поставил.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.17f }, .width = 0.28f, .tailAt = Point { 0.3f, 0.3f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::gym::h_alarm_phone, .focus = { 0.5f, 0.5f } });
    screen(screens7::messenger("Яра", invitation())); screenArea({ 0.3875f, 0.1597f, 0.225f, 0.6291f });
    co_await papik(Say { .text = "«Для начала». Это сколько?", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.8f }, .width = 0.26f, .tailAt = Point { 0.3f, 1.05f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::gym::h_shoes, .focus = { 0.42f, 0.66f }, .zoom = 1.3f, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0, 0.4f, 1, 0.34f }, .bg = img::gym::h_kuni, .focus = { 0.62f, 0.45f } });
    co_await kuni(Say { .text = "О, наконец-то решил найти ту самую домашнюю качалку?", .at = Point { 0.52f, 0.3f }, .width = 0.3f, .tailAt = Point { 0.7f, 0.3f } });
    co_await kuni(Say { .text = "Ну-ну, удачи.", .at = Point { 0.5f, 0.84f }, .join = true, .width = 0.2f, .tailAt = Point { 0.52f, 0.3f } });
    panel({ .rect = { 0, 0.74f, 1, 0.26f }, .bg = img::gym::h_door, .focus = { 0.4f, 0.42f }, .zoom = 1.3f });
    co_await papik(Say { .text = "она… переехала.", .at = Point { 0.6357f, 0.225f }, .width = 0.2f, .tailAt = Point { 0.85f, 0.275f } });
    co_await papik(Say { .text = "в качалку.", .at = Point { 0.5381f, 0.775f }, .join = true, .width = 0.12f, .tailAt = Point { 0.6375f, 0.225f } });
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
    co_await papik(Say { .text = "я… в норме…", .at = Point { 0.275f, 0.6f }, .width = 0.4f, .tailAt = Point { 0.5375f, 0.4625f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::gym::rack_bar, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "гриф. пустой. двадцать кило.", .at = Point { 0.9f, 0.4f }, .width = 0.175f, .tailAt = Point { 0.7875f, 0.3875f } });
    co_await papik(Say { .text = "двадцать. ну это несерьёзно.", .at = Point { 0.175f, 0.525f }, .width = 0.26f, .tailAt = Point { 0.4375f, 0.3625f } });
    panel({ .rect = { 0.5f, 0.4f, 0.5f, 0.6f }, .bg = img::gym::bar_wobble, .focus = { 0.45f, 0.5f } });
    co_await sfx("трр", Point { 0.3f, 0.65f });   // at his shaking knees
    panel({ .rect = { 0, 0.4f, 0.5f, 0.6f }, .bg = img::gym::hands_elbows, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "локти вниз. колени — наружу.", .at = Point { 0.375f, 0.175f }, .width = 0.5f, .tailAt = Point { 0, 0.175f } });
    co_await yara(Say { .text = "ты не стену красишь.", .at = Point { 0.32f, 0.475f }, .join = true, .width = 0.46f, .tailAt = Point { 0.4125f, 0.225f } });
    co_await papik(Say { .text = "Тот же голос. Как тогда, у капота.", .kind = BubbleKind::THOUGHT, .at = Point { 0.28f, 0.8f }, .width = 0.5f, .tailAt = Point { 0.62f, 0.62f } });   // the trail to his back: no face in this frame
}

/// Wednesday: she shows how (from behind, he in the mirror), the plates he carries for her, his tiny weight, flat on the bench.
Scene<> herTerritory() {
    page();
    panel({ .rect = { 0.4f, 0, 0.6f, 0.62f }, .bg = img::gym::yara_squat_back, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "смотри. вниз — вдох. вверх — выдох.", .at = Point { 0.425f, 0.2f }, .width = 0.34f, .tailAt = Point { 0.4875f, 0.4625f } });
    panel({ .rect = { 0, 0, 0.4f, 0.62f }, .bg = img::gym::mirror_caught, .focus = { 0.5f, 0.45f } });
    co_await yara(Say { .text = "на технику смотри.", .at = Point { 0.9f, 0.175f }, .width = 0.44f, .tailAt = Point { 0.625f, 0.2625f } });
    co_await yara(Say { .text = "…хотя куда смотришь — тоже техника.", .at = Point { 0.8555f, 0.625f }, .join = true, .width = 0.55f, .tailAt = Point { 0.9125f, 0.1125f } });
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::gym::papik_blush, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "Шестьдесят кило. Она приседает шестьдесят.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.25f }, .width = 0.3f, .tailAt = Point { 0.6f, 0.3f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::gym::plates, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "блины подавай. как договаривались.", .at = Point { 0.563f, 0.2f }, .width = 0.28f, .tailAt = Point { 0.725f, 0.3375f } });
    co_await papik(Say { .text = "я думал, ты шутила.", .at = Point { 0.45f, 0.55f }, .width = 0.22f, .tailAt = Point { 0.2625f, 0.4f } });
    panel({ .rect = { 0.58f, 0.45f, 0.42f, 0.55f }, .bg = img::gym::greet_yara, .focus = { 0.6f, 0.4f } });
    co_await yara(Say { .text = "шучу.", .at = Point { 0.84f, 0.12f }, .tailAt = Point { 0.6625f, 0.2125f } });
    co_await yara(Say { .text = "…не шучу.", .at = Point { 0.82f, 0.5f }, .join = true, .width = 0.3f, .tailAt = Point { 0.85f, 0.1f } });   // far below the first: the beat she waits
    panel({ .rect = { 0, 0.45f, 0.58f, 0.55f }, .bg = img::gym::bench_light, .focus = { 0.56f, 0.5f } });
    co_await yara(Say { .text = "двадцать пять. для начала.", .at = Point { 0.68f, 0.1f }, .width = 0.48f, .tailAt = Point { 0.25f, 0.2f } });
    co_await yara(Say { .text = "не кривись. я с пятнадцати начинала.", .at = Point { 0.625f, 0.35f }, .join = true, .width = 0.5f, .tailAt = Point { 0.68f, 0.1f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.58f }, .bg = img::gym::bench_dead, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "живой?", .at = Point { 0.75f, 0.12f }, .tailAt = Point { 0.6375f, 0.1625f } });
    co_await papik(Say { .text = "нет.", .at = Point { 0.7f, 0.38f }, .tailAt = Point { 0.82f, 0.58f } });
    panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = img::gym::bench_pov, .focus = { 0.5f, 0.4f } });   // his eyes from the bench (owner 2026-12-07: not bench_dead twice)
    co_await yara(Say { .text = "отлично.", .at = Point { 0.82f, 0.15f }, .tailAt = Point { 0.58f, 0.22f } });
    co_await yara(Say { .text = "значит, работал.", .at = Point { 0.85f, 0.45f }, .join = true, .width = 0.22f, .tailAt = Point { 0.82f, 0.15f } });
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
        }
        return {};
    }();
    page();
    // a wide strip: she starts, the time stretches on the bench
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::gym::talk_bench, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = AString(lines.open), .at = Point { 0.55f, 0.25f }, .width = 0.26f, .tailAt = Point { 0.36f, 0.5f } });   // over the window between them, the tail to her on the left
    co_await yara(Say { .text = AString(lines.more), .at = Point { 0.5f, 0.825f }, .join = true, .width = 0.5f, .tailAt = Point { 0.5f, 0.3f } });
    // his short question: a tall narrow panel, his answer-listener; her answer is the wide one left of it
    panel({ .rect = { 0.64f, 0.38f, 0.36f, 0.62f }, .bg = img::gym::talk_papik, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = AString(lines.ask), .at = Point { 0.525f, 0.675f }, .width = 0.5f, .tailAt = Point { 0.5f, 0.5375f } });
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
    co_await yara(Say { .text = "угу. «ничего интересного» в семь утра в качалку не ходит.", .at = Point { 0.82f, 0.18f }, .width = 0.28f, .tailAt = Point { 0.5f, 0.3f } });
    co_await yara(Say { .text = "ладно. не хочешь — не говори. ещё подход.", .at = Point { 0.16f, 0.75f }, .width = 0.26f, .tailAt = Point { 0.33f, 0.45f } });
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

/// Wednesday: the reception, «полгода» or «разовое» (a real choice: GymHalfYear / GymOneOff), the door; then her page,
/// alone at the rack.
Scene<> membership(Ledger& L) {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::gym::reception, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "разовое — четыреста. месяц — три. полгода — двенадцать.", .at = Point { 0.55f, 0.175f }, .width = 0.32f, .tailAt = Point { 0.4625f, 0.3625f } });   // the tail to her head, not to the counter
    co_await yara(Say { .text = "когда полгода берут, на третьей неделе сливаются.", .at = Point { 0.5392f, 0.7f }, .join = true, .width = 0.32f, .tailAt = Point { 0.5625f, 0.25f } });
    const auto pass = co_await choose<ch7::GymPass>(L, {
        { .text = "«полгода»", .pick = ch7::GymHalfYear {} },
        { .text = "«разовое»", .pick = ch7::GymOneOff {} },
    });
    const bool halfYear = std::holds_alternative<ch7::GymHalfYear>(pass);
    // the same reception, cropped on who speaks: he on the right (read first), her answer on the left
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::gym::reception, .focus = { 0.73f, 0.4f }, .zoom = 2.f });
    co_await papik(Say { .text = halfYear ? "полгода." : "разовое.", .at = Point { 0.3f, 0.6f }, .width = 0.5f, .tailAt = Point { 0.3625f, 0.4125f } });
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::gym::reception, .focus = { 0.45f, 0.42f }, .zoom = 2.f });
    co_await yara(Say { .text = halfYear ? "о как." : "как знаешь.", .at = Point { 0.72f, 0.1f }, .width = 0.46f, .tailAt = Point { 0.6f, 0.25f } });
    co_await yara(Say { .text = halfYear ? "ну всё. полгода я тебя пинаю. сам подписался." : "многие после первого раза не возвращаются.", .at = Point { 0.3f, 0.78f }, .join = true, .width = 0.5f, .tailAt = Point { 0.4125f, 0.4875f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::gym::card_tap, .focus = { 0.52f, 0.5f }, .zoom = 2.0f });   // closer: the bank line has to be readable
    // the phone lies sideways over the terminal: the notification runs along it, readable
    screen(screens7::messenger("Банк", { { "Банк", halfYear ? "Покупка 12 000 ₽ · абонемент, 6 месяцев" : "Покупка 400 ₽ · разовое посещение" } })); screenCorners(Quad { { 0.3327f, 0.4918f }, { 0.3996f, 0.3749f }, { 0.6748f, 0.4948f }, { 0.6219f, 0.6176f } });
    co_await sfx("пик", Point { 0.5f, 0.85f });   // the terminal under the phone
    co_await papik(Say { .text = halfYear ? "Полгода вперёд." : "Один раз.", .kind = BubbleKind::THOUGHT, .at = Point { 0.82f, 0.15f }, .width = 0.26f, .tailAt = Point { 1.05f, 0.3f } });
    co_await papik(Say { .text = halfYear ? "Я никогда ничего не планировал на полгода." : "Прийти ещё — решу сам. Без бумажки.", .kind = BubbleKind::THOUGHT, .at = Point { 0.18f, 0.75f }, .width = 0.28f, .tailAt = Point { 0.82f, 0.15f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::gym::door_out, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "в субботу в десять.", .at = Point { 0.65f, 0.1f }, .width = 0.22f, .tailAt = Point { 0.76f, 0.3f } });
    co_await yara(Say { .text = "мышцы будут болеть. это нормально.", .at = Point { 0.575f, 0.5f }, .join = true, .width = 0.24f, .tailAt = Point { 0.625f, 0.1375f } });
    co_await papik(Say { .text = "а ныть можно?", .at = Point { 0.3f, 0.7f }, .width = 0.2f, .tailAt = Point { 0.4f, 0.45f } });

    // closer on her: the answer gets its own beat; then her page (1–2 thoughts, as Kuni's interludes): people quit after
    // the first time
    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::gym::door_out, .focus = { 0.72f, 0.45f }, .zoom = 1.5f });
    co_await yara(Say { .text = "можно. не мне.", .at = Point { 0.84f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.66f, 0.25f } });
    panel({ .rect = { 0, 0.36f, 1, 0.38f }, .bg = img::gym::yara_alone, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "Сам пришёл. В семь.", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.2f }, .width = 0.22f, .tailAt = Point { 0.4f, 0.2625f } });
    co_await yara(Say { .text = "Гриф почти уронил — и не сдался.", .kind = BubbleKind::THOUGHT, .at = Point { 0.175f, 0.65f }, .join = true, .width = 0.26f, .tailAt = Point { 0.2875f, 0.5625f } });
    panel({ .rect = { 0, 0.74f, 1, 0.26f }, .bg = img::gym::yara_alone, .focus = { 0.55f, 0.3f }, .zoom = 1.5f });
    co_await yara(Say { .text = halfYear ? "Полгода купил." : "Разовое взял", .kind = BubbleKind::THOUGHT, .at = Point { 0.625f, 0.275f }, .width = 0.26f, .tailAt = Point { 0.4875f, 0.575f } });
    co_await yara(Say { .text = "…посмотрим, дойдёт ли до субботы", .kind = BubbleKind::THOUGHT, .at = Point { 0.175f, 0.625f }, .width = 0.28f, .tailAt = Point { 0.35f, 0.625f } });
}

}   // namespace

Scene<> chapterGym(Ledger& L, const Ch7Result& ch7) {
    co_await chapter({ .title = "Абонемент" });
    co_await wednesdayHome();
    co_await firstSets();
    co_await herTerritory();
    // between the sets, on the bench (it was a second morning on Thursday: nobody goes to the gym two days running, the
    // first time least of all, the author 2026-12-08)
    co_await garageTalk(gym::garageOf(ch7));
    co_await realTalk(L);
    co_await membership(L);
}

}   // namespace story

// default: her call of chapter 11 without his answer on record (the garage «thinking»); both mornings, as the week plays them
KN_SANDBOX(gym) {
    story::Ledger L;
    const story::Ch7Result ch7 { .yara = story::ch7::YaraCalled {} };
    co_await story::chapterGym(L, ch7);
    co_await story::soreThursday();
}

// she took the garage herself (yara ≥ epilogueYara in chapter 11)
KN_SANDBOX(gym_garage) {
    story::Ledger L;
    const story::Ch7Result ch7 { .yara = story::ch7::YaraCalled { .garageRented = true } };
    co_await story::chapterGym(L, ch7);
    co_await story::soreThursday();
}

// «может, и правда вернуться»: she still thinks about the law school
KN_SANDBOX(gym_law) {
    story::Ledger L;
    const story::Ch7Result ch7 { .yara = story::ch7::YaraCalled { .future = story::ch7::YaraFuture { story::ch7::FutureBack {} } } };
    co_await story::chapterGym(L, ch7);
    co_await story::soreThursday();
}
