// 1.1 «Столовая на 12 персон». He eats alone from a delivery container at the end of a table for twelve. 03:47 on
// the phone, zero new messages. Slow, almost silent: the reader who saw the prologue recognises the time and the hum.
#include "Scenes.h"
#include "story/00_prologue/Images.h"
#include "story/01_meeting/01_rain/Images.h"

using namespace kn;

namespace story {

Scene<> ch1Dining() {
    page();
    // the wide dining frame closes the prologue one page before: the chapter opens closer, not on the same shot (w5a)
    panel({ .rect = { 0.5f, 0, 0.5f, 0.48f }, .bg = img::rain::phone_zero, .focus = { 0.5f, 0.5f }, .zoom = 1.1f });
    screen({ .kind = ScreenKind::PHONE, .title = "03:47" }); screenArea({ 0.4041f, 0.3304f, 0.2444f, 0.43f });
    co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)

    panel({ .rect = { 0, 0, 0.5f, 0.48f }, .bg = img::rain::eat, .focus = { 0.5f, 0.4f }, .zoom = 1.2f });
    co_await papik(Say { .text = "Ну хоть время показывает", .kind = BubbleKind::THOUGHT, .at = Point { 0.34f, 0.84f }, .width = 0.6f, .tailAt = Point { 0.425f, 0.475f } });   // down-left on the empty table: at 0.75 it lay on his hands with the fork (w20 a)

    panel({ .rect = { 0, 0.48f, 1, 0.52f }, .bg = img::rain::eat_apathy, .focus = { 0.5f, 0.46f }, .zoom = 1.0f });   // the apathy cloud over his head on «зачем?» (full-w8 leftovers)   // his head must stay in the frame: the bubble tails point at it
    // co_await narrate("Лапша из доставки. Прямо из контейнера, пластиковой вилкой. Рядом — ноутбук, даже за едой.", Point { 0.8342f, 0.3534f });
    co_await papik(Say { .text = "…остыло", .at = Point { 0.175f, 0.375f }, .tailAt = Point { 0.4f, 0.325f } });
    co_await papik(Say { .text = "Греть — это вставать. Вставать — это... зачем?", .kind = BubbleKind::THOUGHT, .at = Point { 0.175f, 0.775f }, .tailAt = Point { 0.3875f, 0.45f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::rain::rain_window, .focus = { 0.5f, 0.35f }, .zoom = 1.6f });
    fx(Fx::RAIN);
    co_await sfx("шшшшшш", Point { 0.5f, 0.5f });

    panel({ .rect = { 0.5f, 0.36f, 0.5f, 0.3f }, .bg = img::prologue::dining, .focus = { 0.15f, 0.45f }, .zoom = 2.2f });   // indoors: no rain fx, only the window shows it
    // co_await narrate("Дождь идёт третью неделю. Или третий год. Он перестал считать.", Point { 0.725f, 0.1f });

    panel({ .rect = { 0, 0.36f, 0.5f, 0.3f }, .bg = img::prologue::dining, .focus = { 0.5f, 0.85f }, .zoom = 2.4f });
    fx(Fx::DOTS);
    // co_await narrate("А под полом гудит. Ровно и низко. Как кулеры.", Point { 0.7334f, 0.1884f });   // p34–35 already said whose world it is (w8a p38: explained twice)

    panel({ .rect = { 0, 0.66f, 1, 0.34f }, .bg = img::prologue::dining, .focus = { 0.5f, 0.4f }, .zoom = 1.15f });
    fx(Fx::VIGNETTE);
    co_await narrate("Большой дом. Так тихо, что слышно свечу.", Point { 0.8623f, 0.26f });   // level with the cloud on the left: lower, it read after it (layout pass 1)
    co_await papik(Say { .text = "Богат и одинок. Звучит как название плохого сериала.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2235f, 0.2759f }, .tailAt = Point { 0.425f, 0.55f } });
    co_await papik(Say { .text = "Я бы не смотрел", .kind = BubbleKind::THOUGHT, .at = Point { 0.175f, 0.6f }, .join = true, .noTail = true });
}

}   // namespace story

KN_SANDBOX(ch1_dining) { co_await story::ch1Dining(); }
