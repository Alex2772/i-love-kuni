// 4.3б «К сестре»: the end of the Mei day. Irina's message about tomorrow's workshop, and Kuni, who stood at his door
// through the Nika call, hears «к сестре» and decides «я с тобой». The jealousy is shown here, not told afterwards in the
// workshop (author: the jump to airbrushing was abrupt, the reason Kuni came along was narrated after the fact).
// Kuni's lines are by the real Kuni (ask_plot_coauthor_kuni, 2026-11-14; the jealousy rewritten 2026-11-23, she has seen
// Irina's photo in ch2/Sister.cpp). «бля, надо сходить, но так лень.» is the author's.
#include "Scenes.h"
#include "Screens.h"
#include "story/images/Ch4.h"

using namespace kn;
namespace sc = story::screens::ch4;

namespace story {

Scene<> ch4Sister() {
    page(Transition::FADE);   // time passes (w15: 23:40, ближе к ночи)
    panel({ .rect = { 0.5f, 0, 0.5f, 0.5f }, .bg = img::ch4::phone_night, .focus = { 0.53f, 0.42f }, .zoom = 1.4f });   // closer: the message was tiny (w6-C)
    screen(sc::chat("23:40", { { "Ира", "завтра в 11 в мастерской? капот сам себя не покрасит" } }));
    sound("buzz");
    // the plan said out loud below, and what he thinks of it (author 2026-11-23)
    co_await papik(Say { .text = "бля, надо сходить, но так лень.", .kind = BubbleKind::THOUGHT, .at = Point { 0.5f, 0.88f }, .width = 0.6f, .tailAt = Point { 0.5f, 1.05f } });
    // co_await narrate("Ближе к ночи пишет сестра. Ирина, старшая: у неё кружок аэрографии и его недокрашенный капот.", Point { 0.5f, 0.88f }, 0.86f);

    // the whole corridor: he by his open door (right), she, who stood at it through the Nika call (left)
    panel({ .rect = { 0, 0, 0.5f, 0.5f }, .bg = img::ch4::sister_door, .focus = { 0.5f, 0.45f } });
    co_await narrate("Куня в коридоре. Будто только что подошла.", Point { 0.665f, 0.1f }, 0.64f);   // narrower, top right above his head, not a page-wide strip; right, so his line under it is not past it (w13 c)
    co_await papik(Say { .text = "Завтра на аэрографию. К сестре, в мастерскую. До вечера.", .at = Point { 0.875f, 0.6f }, .tailAt = Point { 0.6875f, 0.375f } });
    // she has seen the sister's photo (ch2/Sister.cpp): the jealousy is about the place and its quiet girl now
    co_await kuni(Say { .text = "ага, «к сестре». теперь я хотя бы знаю, что сестра реальная.", .at = Point { 0.25f, 0.86f }, .width = 0.5f, .tailAt = Point { 0.35f, 0.4875f } });   // lower left, on the door and her legs: it covered her whole torso (w17 c)

    // both faces: she decides, he answers from his doorway
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch4::sister_door, .focus = { 0.5f, 0.4f }, .zoom = 1.5f });
    co_await kuni(Say { .text = "но мастерская эта твоя… шлемы там, молчаливые девочки. подозрительно.", .at = Point { 0.42f, 0.17f }, .width = 0.26f, .tailAt = Point { 0.26f, 0.5f } });
    co_await kuni(Say { .text = "ну всё, я с тобой. посмотрю, что там за мастерская, и кто там шлемы красит.", .at = Point { 0.13f, 0.3f }, .join = true, .width = 0.24f });   // a column over her head, off his hair: by his head it read as his (w16 c)
    co_await papik(Say { .text = "Там растворитель и компрессор. Скучно будет.", .at = Point { 0.545f, 0.6f }, .width = 0.26f, .tailAt = Point { 0.7f, 0.38f } });   // right, off her cheek and eye (w20 c)   // left of his chin, between them (full-w10 c, 2 readers: on his cheek); left under her column, not right of it (w16 c)
    co_await kuni(Say { .text = "а мне не скучно, мне интересно~", .at = Point { 0.115f, 0.92f }, .tailAt = Point { 0.33f, 0.6f } });   // down left: it touched her jaw (w17 c)
}

}   // namespace story

KN_SANDBOX(ch4_sister) { co_await story::ch4Sister(); }
