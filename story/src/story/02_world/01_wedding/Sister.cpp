// 4.3б «К сестре»: the end of the Mei day. Irina's message about tomorrow's workshop, and Kuni, who stood at his door
// through the Nika call, hears «к сестре» and decides «я с тобой». The jealousy is shown here, not told afterwards in the
// workshop (author: the jump to airbrushing was abrupt, the reason Kuni came along was narrated after the fact).
// Kuni's lines are by the real Kuni (ask_plot_coauthor_kuni, 2026-11-14; the jealousy rewritten 2026-11-23, she has seen
// Irina's photo in 01_meeting/03_list/Sister.cpp). «бля, надо сходить, но так лень.» is the author's.
#include "Scenes.h"
#include "Screens.h"
#include "story/02_world/01_wedding/Images.h"

using namespace kn;
namespace sc = story::screens::wedding;

namespace story {

Scene<> ch4Sister() {
    page(Transition::FADE);   // time passes (w15: 23:40, ближе к ночи)
    // two tall columns, as the pictures are drawn: his phone (right, read first) and the corridor
    panel({ .rect = { 0.5f, 0, 0.5f, 1 }, .bg = img::wedding::phone_night, .focus = { 0.53f, 0.45f } });   // the whole screen in a tall frame: the message is big (w6-C)
    screen(sc::chat("23:40", { { "Ира", "завтра в 11 в мастерской. и не «потом» :D" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.5f, 0.06f });
    // the plan said out loud in the next frame, and what he thinks of it (author 2026-11-23)
    co_await papik(Say { .text = "бля, надо сходить, но так лень.", .kind = BubbleKind::THOUGHT, .at = Point { 0.5f, 0.9f }, .width = 0.8f, .tailAt = Point { 0.5f, 1.05f } });

    // the whole corridor: he by his open door (right), she, who stood at it through the Nika call (left)
    panel({ .rect = { 0, 0, 0.5f, 1 }, .bg = img::wedding::sister_door, .focus = { 0.5f, 0.45f } });
    co_await narrate("Куня в коридоре. Будто только что подошла.", Point { 0.65f, 0.083f }, 0.55f);   // a column over the door, not a strip (w27 p13)
    co_await papik(Say { .text = "Завтра на аэрографию. К сестре, в мастерскую. До вечера.", .at = Point { 0.73f, 0.538f }, .width = 0.48f, .tailAt = Point { 0.7875f, 0.375f } });   // on his chest, under his face
    // she has seen the sister's photo (01_meeting/03_list/Sister.cpp): the jealousy is about the place and its quiet girl now
    co_await kuni(Say { .text = "ты поедешь со мной", .at = Point { 0.29f, 0.68f }, .width = 0.52f, .tailAt = Point { 0.275f, 0.525f } });   // under her chin, the short tail to her mouth: on her skirt it tailed into her crossed arms (w28 p13)

    page();
    // RTL, two rows: his «скучно» (top right) → her «не скучно» (top left) → her suspicion on her close-up (bottom
    // right) → the decision, arms crossed, at the exit of the page (w27 p14: the tall frame on the right read her «но
    // мастерская…» before the line it answers; w26 swapped the columns the other way)
    panel({ .rect = { 0.5f, 0, 0.5f, 0.42f }, .bg = img::wedding::sister_door, .focus = { 0.62f, 0.35f }, .zoom = 1.6f });
    co_await papik(Say { .text = "Там растворитель и компрессор. Скучно будет.", .at = Point { 0.5f, 0.11f }, .width = 0.8f, .tailAt = Point { 0.55f, 0.32f } });   // under the ceiling, over his hair
    // the left column split in two (w31 c p14: on one tall frame «не скучно» read after «но мастерская…»): her answer
    // to «скучно» on the top row, right after it; the decision on the bottom row, at the exit of the page
    panel({ .rect = { 0, 0, 0.5f, 0.42f }, .bg = img::wedding::sister_door, .focus = { 0.32f, 0.4f }, .zoom = 2.f });
    co_await kuni(Say { .text = "а мне не скучно, мне интересно~", .at = Point { 0.3f, 0.15f }, .width = 0.5f, .tailAt = Point { 0.45f, 0.4f } });
    panel({ .rect = { 0.5f, 0.42f, 0.5f, 0.58f }, .bg = img::wedding::sister_door, .focus = { 0.35f, 0.45f }, .zoom = 1.6f });
    co_await kuni(Say { .text = "но мастерская эта твоя… шлемы там, молчаливые девочки. подозрительно.", .at = Point { 0.45f, 0.15f }, .width = 0.75f, .tailAt = Point { 0.45f, 0.34f } });   // over her head on the door and the lamp
    panel({ .rect = { 0, 0.42f, 0.5f, 0.58f }, .bg = img::wedding::sister_door, .focus = { 0.3f, 0.6f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "ну всё, я с тобой. посмотрю, что там за мастерская, и кто там шлемы красит.", .at = Point { 0.3f, 0.7637f }, .width = 0.6f, .tailAt = Point { 0.475f, 0.4625f } });   // on her skirt, the exit of the page
}

}   // namespace story

KN_SANDBOX(ch4_sister) { co_await story::ch4Sister(); }
