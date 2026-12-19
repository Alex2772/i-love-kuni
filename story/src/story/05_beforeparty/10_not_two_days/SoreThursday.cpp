// «Абонемент»: Thursday morning after the first time at the gym (the chapter itself is Wednesday, 07_gym/Gym.cpp; there is
// no second session: nobody goes to the gym two days running, the first time least of all, the author 2026-12-08). Only
// with Yara (`gymWithYara`); no card: `weekClose` (WeekClose.cpp) plays it after chapter 13. Just the sore legs.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/07_gym/Images.h"

using namespace kn;

namespace story {

Scene<> soreThursday() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::gym::sore_bed, .focus = { 0.5f, 0.5f } });
    co_await narrate("Четверг, утро.", Point { 0.8f, 0.05f }, 0.36f);
    co_await papik(Say { .text = "Ноги!", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.19f }, .tailAt = Point { 0.42f, 0.25f } });
    co_await papik(Say { .text = "…где мои ноги!", .kind = BubbleKind::THOUGHT, .at = Point { 0.775f, 0.5f }, .join = true, .width = 0.2f, .noTail = true });
    co_await papik(Say { .text = "сходил блять вчера с дамой покачаться", .kind = BubbleKind::THOUGHT, .at = Point { 0.625f, 0.75f }, .join = true, .width = 0.2f, .noTail = true });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::gym::sore_shoes, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "Кеды. Когда они стали так далеко?", .kind = BubbleKind::THOUGHT, .at = Point { 0.1f, 0.25f }, .width = 0.225f, .tailAt = Point { 0.42f, 0.25f } });
}

}   // namespace story
