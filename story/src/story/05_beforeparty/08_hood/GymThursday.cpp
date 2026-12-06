// «Абонемент», the second morning (TASK_side_cast_expansion.md «Календарь», week 2 Thursday 7:00), only with Yara
// (`gymWithYara`); no card: `weekClose` (Week.cpp) plays it after chapter 13, so it lives in this folder (the first morning,
// Wednesday 7:00, is the chapter itself, 07_gym/Gym.cpp). He is sore and comes anyway (after «разовое» he buys another one
// himself), a real talk between the sets (her garage as chapter 11 left it, her mum and the law school, what she wants;
// «а ты?» — ⭐ honest or «ничего интересного»), «в субботу я тут в десять» (the Saturday pings him in epWake,
// 99_endings/Epilogues.cpp). Nothing is decided here: the party (chapter 14) is where she may come with him.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/07_gym/Garage.h"
#include "story/05_beforeparty/07_gym/Images.h"

using namespace kn;

namespace story {
namespace {

using gym::Garage;

/// Thursday: he can hardly get up, and comes anyway (after «разовое» he buys another one at the door himself).
Scene<> thursdayBack(bool halfYear) {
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
    co_await yara(Say { .text = halfYear ? "второй раз за неделю." : "и опять разовое взял. сам.", .at = Point { 0.26f, 0.12f }, .width = 0.46f, .tailAt = Point { 0.47f, 0.22f } });
    co_await yara(Say { .text = halfYear ? "ты мне всю статистику портишь." : "упёртый. ты мне всю статистику портишь.", .at = Point { 0.24f, 0.4f }, .join = true, .width = 0.46f, .tailAt = Point { 0.26f, 0.12f } });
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
    co_await yara(Say { .text = "угу. «ничего интересного» в семь утра в качалку не ходит.", .at = Point { 0.82f, 0.18f }, .width = 0.28f, .tailAt = Point { 0.5f, 0.3f } });
    co_await yara(Say { .text = "ладно. не хочешь — не говори. ещё подход.", .at = Point { 0.16f, 0.75f }, .width = 0.26f, .tailAt = Point { 0.33f, 0.45f } });
}

/// The last set: she spots, he presses it himself; her stretch at the mirror, «в субботу в десять», the fist bump, the street.
Scene<> lastSet(bool halfYear) {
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
    co_await yara(Say { .text = halfYear ? "абонемент теперь и у тебя. не отвертишься." : "разовые тоже продают. не отвертишься.", .at = Point { 0.66f, 0.42f }, .join = true, .width = 0.3f, .tailAt = Point { 0.7f, 0.12f } });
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

Scene<> gymThursday(Ledger& L, const Ch7Result& ch7) {
    const auto halfYear = KN_WHY(L.moments.has(Moment::PAPIK_BOUGHT_HALF_YEAR_GYM_MEMBERSHIP));
    co_await thursdayBack(halfYear);
    co_await garageTalk(gym::garageOf(ch7));
    co_await realTalk(L);
    co_await lastSet(halfYear);
}

}   // namespace story
