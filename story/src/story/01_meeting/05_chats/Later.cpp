// 3.3б «Потом» (after the evening of her chats, before «посмотри в записях» the next evening): the next morning his
// phone buzzes, once: Irina about Saturday, he answers «потом». The sister is a
// known person before chapter 6 «Мастерская», and the second hint that he paints (the first: 01_meeting/03_list/Sister.cpp). Kuni's line is the real
// Kuni's (ask_plot_coauthor_kuni, 2026-11-23), its tail cut to the balloon.
#include "story/01_meeting/03_list/Common.h"
#include "story/01_meeting/03_list/Screens.h"
#include "story/01_meeting/05_chats/Images.h"
#include "story/01_meeting/03_list/Images.h"

using namespace kn;
namespace sc = story::screens::list;

namespace story {

Scene<> ch3Later(const Ledger& L) {
    page(Transition::FADE);   // the next morning
    // his phone this time: one message against her dozens of chats
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::chats::phone, .focus = { 0.5194f, 0.363f }, .zoom = 1.4859f });   // the whole screen in the frame: zoomed, its top with Irina's message was cut (w24 b p. 79)
    screen(sc::chat("09:05", { { "Ира", "суббота. капот сам себя не покрасит :D" }, { .from = "→ Ира", .text = "потом", .mine = true } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.13f, 0.2f });   // smaller, off his thumb tip (w34 b p. 81)   // left over the window, off the screen: on its top it hid Irina's message and stuck out over the page (w24 b p. 79)   // before the caption that says so (PhoneBuzzTest)
    // co_await narrate("Утро. Его телефон жужжит. Один раз.", Point { 0.85f, 0.12f }, 0.24f);
    // co_await narrate("Он отвечает одним словом.", Point { 0.115f, 0.5f }, 0.19f);   // up on the window left of his thumb: at the bottom it lay on the edge of his palm (w33b p. 81)

    // she reads over his shoulder: her line from behind him, off the frame
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::list::papik_kitchen, .focus = { 0.5f, 0.4f } });
    co_await kuni(Say { .text = "«потом». угу.", .at = Point { 0.85f, 0.175f }, .width = 0.15f, .tailAt = Point { 1.05f, 0.05f } });
    KN_RECALLS(L, Moment::PAPIK_SHOWED_KUNI_HIS_SISTER_AND_THE_HOOD, "«капот этот третий месяц»: he showed her Irina's photo at his hood in ch2 «Ира»");
    co_await kuni(Say { .text = "ты и капот этот третий месяц красишь, тоже «потом».", .at = Point { 0.775f, 0.65f }, .join = true, .width = 0.26f, .tailAt = Point { 0.8625f, 0.175f } });   // one cloud with the first: the ovals touch
    co_await papik(Say { .text = "Угу.", .at = Point { 0.175f, 0.85f }, .tailAt = Point { 0.3125f, 0.5875f } });   // left and under her cloud: read after it
}

}   // namespace story

KN_SANDBOX(ch3_later) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_SHOWED_KUNI_HIS_SISTER_AND_THE_HOOD);   // ch2 «Ира» before
    co_await story::ch3Later(L);
}
