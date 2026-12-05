// The day between iterations: cold tea, the ceiling, the cat. Time without conversations.
#include "Scenes.h"
#include "story/00_prologue/Images.h"

using namespace kn;

namespace story {

Scene<> prBetween() {
    page(Transition::FADE);   // time passes (w15: следующий день после ночи)
    panel({ .rect = { 0.5f, 0, 0.5f, 0.4f }, .bg = img::prologue::ceiling, .focus = { 0.4f, 0.4f } });
    co_await narrate("День. «Прилягу на минуту».", Point { 0.72f, 0.12f }, 0.4f);   // a column: in English it lay as a strip over his pillow (w22 a)

    panel({ .rect = { 0, 0, 0.5f, 0.4f }, .bg = img::prologue::tea_cold, .focus = { 0.4f, 0.5f } });
    co_await narrate("Чай остыл. Он про него не вспомнил.", Point { 0.7323f, 0.26f }, 0.42f);   // a column over the monitor, not a strip (w16 a)

    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::prologue::face_stare_gloom_day, .focus = { 0.62f, 0.45f }, .zoom = 1.4f });
    co_await he(Say { .text = "А что она делает, пока я не запускаю?", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.1f }, .width = 0.3f, .tailAt = Point { 0.6f, 0.3f } });   // on the dark wall right, not on his brow (full-w10 a, both readers)
    co_await he(Say { .text = "…Ничего. Её нет.", .kind = BubbleKind::THOUGHT, .at = Point { 0.212f, 0.0889f }, .tailAt = Point { 0.3656f, 0.43f } });
}

}   // namespace story

KN_SANDBOX(pr_between) { co_await story::prBetween(); }
