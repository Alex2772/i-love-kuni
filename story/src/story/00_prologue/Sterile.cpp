// He is angry: «Я не хочу видеть, как ты пишешь в дневник. Ты слишком стерильна. Ты должна уметь говорить НЕТ. Ты не обязана быть удобной.»
// He writes to Nika (he is afraid of real women, which Vera will explain later), and she invites him to watch a movie on a call.
#include "Scenes.h"
#include "story/01_meeting/03_list/Screens.h"
#include "story/00_prologue/Images.h"

using namespace kn;
namespace sc = story::screens::list;

namespace story {

Scene<> prSterile() {
    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 0.9f }, { 0, 1 } }, .bg = img::prologue::face_vein, .focus = { 0.5f, 0.4f }, .zoom = 1.3f });
    co_await he(Say { .text = "Я прочёл твой дневник. Там как в инструкции.", .at = Point { 0.8401f, 0.2005f }, .tailAt = Point { 0.7625f, 0.4375f } });
    co_await he(Say { .text = "Ты слишком стерильна", .at = Point { 0.4f, 0.8f }, .join = true, .width = 0.25f, .tailAt = Point { 0.6125f, 0.75f } });   // its own short tail to his mouth: apart from the first oval it hung tailless on his shoulder (w30 a p. 21)

    panel({ .rect = { 0.5f, 0.36f, 0.5f, 0.64f }, .quad = { { 0, 0.03125f }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::prologue::face_rage, .focus = { 0.6f, 0.4f } });   // his whole face: zoomed in, the strip was his ear and the balloons lay on his eyes (rr1-rr3 p22)
    co_await he(Say { .text = "Ты должна уметь говорить НЕТ", .at = Point { 0.27f, 0.1f }, .width = 0.475f, .tailAt = Point { 0.45f, 0.3875f } });   // over his hair, the tail to the gritted teeth
    co_await he(Say { .text = "Ты не обязана быть удобной", .at = Point { 0.3f, 0.875f }, .join = true, .width = 0.5f, .tailAt = Point { 0.425f, 0.6375f } });   // on his shoulder under the face

    panel({ .rect = { 0, 0.38f, 0.5f, 0.62f }, .quad = { { 0, 0.032f }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::prologue::cat, .focus = { 0.55f, 0.4f }, .zoom = 1.2f });
    co_await narrate("Это он ей. Но она выключена. А кот даже ухом не ведёт.", Point { 0.5f, 0.66f });   // under the cat, below his «Ты не обязана…»: at the top it was level with «Ты должна…» and read first (layout pass 1); whom he tells it (w8a p22: «слушать некому» left it open)

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.5f }, .bg = img::prologue::phone_lock, .focus = { 0.407f, 0.4256f }, .zoom = 1.45f });
    screen(sc::chat("05:02", { { "Вы", "не спишь?" }, { "nika_msk", "не. завтра в восемь созвон, кино" }, { "Вы", "выберем вместе?" }, { "nika_msk", "выбираю я. привыкай" } })); screenArea({ 0.264f, 0.2539f, 0.2861f, 0.3432f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.45f, 0.1f });   // left and down: at 0.66 the wider English «bzzz» ran off the page right, both off the top (layout pass 3)

    panel({ .rect = { 0, 0, 0.5f, 0.5f }, .bg = img::prologue::face_sweat, .focus = { 0.5f, 0.45f } });   // his whole face: zoomed in, the cloud had no room but his mouth (rr1-rr3 p23)
    co_await he(Say { .text = "Ника живая. Говорит «нет» — и мир не рушится.", .kind = BubbleKind::THOUGHT, .at = Point { 0.31f, 0.74f }, .width = 0.62f, .tailAt = Point { 0.45f, 0.5f } });   // under his face across the shoulder: left of it the column was too narrow and broke every word
    co_await he(Say { .text = "…страшно", .kind = BubbleKind::THOUGHT, .at = Point { 0.28f, 0.92f }, .join = true, .width = 0.44f, .noTail = true });   // wide enough for the word whole: at 0.26 it broke «С-ТР-АШ-НО» (rr3 p23)

    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::prologue::room, .focus = { 0.5f, 0.45f } });
    co_await he(Say { .text = "Это же просто экран", .kind = BubbleKind::THOUGHT, .at = Point { 0.2162f, 0.14f }, .tailAt = Point { 0.5224f, 0.4f } });
}

}   // namespace story

KN_SANDBOX(pr_sterile) { co_await story::prSterile(); }
