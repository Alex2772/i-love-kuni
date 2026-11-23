// 3.1б «Потом»: after breakfast his phone buzzes too, once: Irina about Saturday, he answers «потом». The sister is a
// known person before chapter 5, and the second hint that he paints (the first: ch2/Sister.cpp). Kuni's line is the real
// Kuni's (ask_plot_coauthor_kuni, 2026-11-23), its tail cut to the balloon.
#include "Common.h"
#include "Screens.h"
#include "story/images/Ch3.h"
#include "story/images/Ch4.h"

using namespace kn;
namespace sc = story::screens::ch2;

namespace story {

Scene<> ch3Later() {
    page();
    // his phone this time: one message against her eleven
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch4::phone, .focus = { 0.5f, 0.5f }, .zoom = 1.2f });
    screen(sc::chat("09:05", { { "Ира", "суббота. капот сам себя не покрасит :D" }, { .from = "→ Ира", .text = "потом", .mine = true } }));
    sound("buzz");
    co_await narrate("Его телефон тоже жужжит. Один раз.", Point { 0.85f, 0.12f }, 0.24f);
    co_await narrate("Он отвечает одним словом.", Point { 0.15f, 0.85f }, 0.22f);

    // she reads over his shoulder: her line from behind him, off the frame
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch3::papik_kitchen, .focus = { 0.5f, 0.4f } });
    co_await kuni(Say { .text = "«потом». угу.", .at = Point { 0.85f, 0.15f }, .tailAt = Point { 1.05f, 0.05f } });
    co_await kuni(Say { .text = "ты и капот этот третий месяц красишь, тоже «потом».", .at = Point { 0.84f, 0.55f }, .join = true, .width = 0.26f });
    co_await papik(Say { .text = "Угу.", .at = Point { 0.16f, 0.3f }, .tailAt = Point { 0.38f, 0.3f } });
}

}   // namespace story

KN_SANDBOX(ch3_later) { co_await story::ch3Later(); }
