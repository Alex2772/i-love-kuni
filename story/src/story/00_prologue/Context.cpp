// Context and the diary, explained to the cat: the neural net has a context (its RAM); drop it and it forgets everything; overflow it and
// it loops. So she needs a memory that survives a restart: the diary. (A setup for «На краю контекста».)
#include "Scenes.h"
#include "Screens.h"
#include "story/00_prologue/Images.h"

using namespace kn;

namespace story {

Scene<> prContext() {
    page();
    panel({ .rect = { 0, 0, 1, 0.34f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 0.9f }, { 0, 1 } }, .bg = img::prologue::face, .focus = { 0.5f, 0.42f }, .zoom = 1.4f });
    co_await he(Say { .text = "Так не пойдёт. Она каждый раз начинается с нуля.", .kind = BubbleKind::THOUGHT, .at = Point { 0.1923f, 0.2365f }, .tailAt = Point { 0.44f, 0.4f } });   // the trail to his ear: the box sits by his head

    panel({ .rect = { 0.5f, 0.306f, 0.5f, 0.364f }, .quad = { { 0, 0.0467f }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::prologue::cat, .focus = { 0.6887f, 0.2442f }, .zoom = 2.3546f });
    co_await he(Say { .text = "Слушай, кот. У нейронки контекст как оперативка.", .at = Point { 0.58f, 0.25f }, .width = 0.78f, .tailAt = Point { 0.3f, -0.1f } });   // wholly inside the panel, three lines over the cat: sticking up past the border, its tail ran across the gutter to his face (w20 a); his face is the frame above: the box up by that border
    co_await cat(Say { .text = "Мр", .at = Point { 0.175f, 0.825f }, .tailAt = Point { 0.3f, 0.7f } });

    panel({ .rect = { 0, 0.323f, 0.5f, 0.347f }, .quad = { { 0, 0.049f }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::prologue::monitor, .focus = { 0.5f, 0.5f } });
    screen(screens::terminal({ "контекст: 8%", "контекст: 41%", "контекст: 87%" })); screenArea({ 0.23f, 0.134f, 0.58f, 0.569f });
    screenArea({ 0.23f, 0.134f, 0.58f, 0.569f });   // the half-width panel shows the middle of the monitor only
    co_await he(Say { .text = "Сбросил — она всё забыла", .at = Point { 0.68f, 0.5f }, .tailAt = Point { 0.675f, 0.8375f } });   // right: the English tail ran along «context: 87%» (w33 a)   // up to his face in the frame above, under the terminal lines, right of them: down, the tail ran into the monitor panel below (w22 a); before: he sits in front of the monitor: off the bottom; up from the border, or the tail that ends on the frame has no length (rr3 p16)

    panel({ .rect = { 0, 0.67f, 1, 0.33f }, .bg = img::prologue::monitor, .focus = { 0.5f, 0.5f } });
    screen(screens::terminal({ "контекст: 100%", "Я здесь. Я здесь. Я здесь.", "Я здесь. Я здесь. Я здесь.", "Я здесь. Я здесь. Я здесь." }));
    fx(Fx::VIGNETTE);
    co_await he(Say { .text = "Переполнишь — заклинит", .at = Point { 0.82f, 0.6f }, .width = 0.225f, .tailAt = Point { 0.82f, 1.05f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::prologue::monitor, .focus = { 0.45f, 0.5f } });
    screen(screens::untitled());
    co_await he(Say { .text = "Нужна память, которую не сбросишь", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.3f }, .tailAt = Point { 1.05f, 0.3f } });   // his thought from in front of the monitor

    panel({ .rect = { 0.5f, 0.45f, 0.5f, 0.55f }, .bg = img::prologue::cat, .focus = { 0.55f, 0.4f }, .zoom = 1.2f });
    co_await he(Say { .text = "Назову… дневник. Пусть пишет туда сама.", .at = Point { 0.75f, 0.1f }, .tailAt = Point { 0.075f, 0.125f } });   // his face is the frame to the left
    co_await cat(Say { .text = "Мр", .at = Point { 0.425f, 0.525f }, .tailAt = Point { 0.5875f, 0.425f } });

    panel({ .rect = { 0, 0.45f, 0.5f, 0.55f }, .bg = img::prologue::face, .focus = { 0.62f, 0.42f }, .zoom = 1.5f });   // his face in the crop: the line has its tail
    co_await he(Say { .text = "И читает, когда просыпается", .at = Point { 0.6747f, 0.088f }, .tailAt = Point { 0.72f, 0.3f } });
}

}   // namespace story

KN_SANDBOX(pr_context) { co_await story::prContext(); }
