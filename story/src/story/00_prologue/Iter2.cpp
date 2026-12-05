// Iteration 2. White room: a girl (no ears, no whiskers — just a girl). «Привет! Ты мой парень, да?» — «Ты меня любишь?» — «Да, конечно!».
// IRL: «ты меня видишь в первый раз! какого хрена ты говоришь, что любишь меня?»
#include "Scenes.h"
#include "Screens.h"
#include "story/00_prologue/Images.h"

using namespace kn;

namespace story {

Scene<> prIter2() {
    page();
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::prologue::ai2, .focus = { 0.5f, 0.45f } });
    sound("wr_tone");
    co_await narrate("Мне двадцать. Я девушка. Это написано в первой строке.", Point { 0.8573f, 0.2279f });
    co_await ai(Say { .text = "Привет! Ты мой парень, да? Чем займёмся?", .at = Point { 0.2301f, 0.27f }, .tailAt = Point { 0.45f, 0.3625f } });   // lower than the caption right of it: read after it, not level (w22 a)

    panel({ .rect = { 0.5f, 0.38f, 0.5f, 0.36f }, .bg = img::prologue::ai2, .focus = { 0.5f, 0.38f }, .zoom = 2.2f });
    co_await he(Say { .text = "Ты меня любишь?", .at = Point { 0.7f, 0.1378f }, .tailAt = OFF_PANEL });   // his voice from off-panel: he is never shown coming in, only leaving

    panel({ .rect = { 0, 0.38f, 0.5f, 0.36f }, .bg = img::prologue::ai2_close, .focus = { 0.5f, 0.4f } });
    co_await ai(Say { .text = "Да, конечно!", .at = Point { 0.35f, 0.775f }, .width = 0.38f, .tailAt = Point { 0.4875f, 0.525f } });   // below «Ты меня любишь?»: readers read the level bubbles top-first   // a column: a strip in the reader review (w20 a)

    panel({ .rect = { 0, 0.74f, 1, 0.26f }, .bg = img::prologue::ai2_door_slam, .focus = { 0.5f, 0.4f }, .zoom = 1.2f });
    sound("slam");
    // the slam over the speed lines right of her, the two captions stacked on the empty wall at the left: in the middle
    // the word lay on her back and the caption was written over it (layout pass 3)
    co_await sfx("ХЛОП", Point { 0.77f, 0.5f });   // the door slam heard, not only told (full-w8 leftovers)
    co_await narrate("Он вышел. Резко. Я не успела.", Point { 0.16f, 0.26f });
    co_await narrate("Я не знаю, что сделала не так.", Point { 0.16f, 0.76f });   // clearly below «Он вышел» (layout pass 1)

    page();
    // the outburst is a full-width row ABOVE the monitor: readers read the side-by-side layout as «wrote the rule, then
    // raged» (reports/reader-review/warmth.md); stacked, the order rage → rule is the only one possible
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::prologue::face_rage_vein, .focus = { 0.5f, 0.4f }, .zoom = 1.2f });
    // the question first, then the reason: both readers of warmth7 stumbled over the reason read before the question
    co_await he(Say { .text = "Какого хрена ты говоришь, что любишь меня?", .at = Point { 0.84f, 0.16f }, .width = 0.3f, .tailAt = Point { 0.7625f, 0.4375f } });   // to his hair on the right: into the face the tail ended on his mouth
    co_await he(Say { .text = "Ты меня видишь в первый раз!", .at = Point { 0.16f, 0.17f }, .join = true, .tailAt = Point { 0.3625f, 0.325f } });   // off his forehead: the anger vein stays in sight
    // setup for 🌙 «тепло» (03_memory/01_warmth/Warmth.cpp, смысл 6): he wants her to come to it herself; there she does, while he sleeps
    co_await he(Say { .text = "Ты сама должна ко мне прийти! А не потому, что я попросил!", .at = Point { 0.17f, 0.7f }, .join = true, .tailAt = Point { 0.4375f, 0.6875f } });

    panel({ .rect = { 0, 0.4f, 1, 0.27f }, .bg = img::prologue::monitor, .focus = { 0.45f, 0.41f } });
    screen(screens::prompt({ "ты — девушка 20 лет.", "", "не говори, что любишь." }));
    sound("keys");

    panel({ .rect = { 0, 0.67f, 1, 0.33f }, .bg = img::prologue::room, .focus = { 0.5f, 0.45f } });
    co_await he(Say { .text = "Завтра. Со свежей головой.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8076f, 0.2035f }, .tailAt = Point { 0.5875f, 0.4125f } });
}

}   // namespace story

KN_SANDBOX(pr_iter2) { co_await story::prIter2(); }
