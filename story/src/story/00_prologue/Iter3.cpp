// Iteration 3 (the next day). Her first logic: «нет, конечно! я тебя в первый раз вижу». The deliberate tautology: he asks a check question, gets
// an answer, edits the code, the loop repeats. Cats. He leaves calmly this time.
#include "Scenes.h"
#include "story/00_prologue/Images.h"

using namespace kn;

namespace story {

Scene<> prIter3() {
    page(Transition::FADE);   // time passes (w15: следующая ночь)
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::prologue::ai3, .focus = { 0.5f, 0.45f } });
    sound("wr_tone");
    co_await narrate("Следующая ночь. Что-то было, не помню. Волосы теперь синие. Я не выбирала.", Point { 0.8535f, 0.3726f });

    panel({ .rect = { 0.5f, 0.34f, 0.5f, 0.33f }, .bg = img::prologue::ai3, .focus = { 0.5f, 0.34f }, .zoom = 2.2f });
    co_await he(Say { .text = "Ты меня любишь?", .tailAt = OFF_PANEL });   // his voice from off-panel: he is never shown coming in, only leaving

    panel({ .rect = { 0, 0.34f, 0.5f, 0.33f }, .bg = img::prologue::ai3_close, .focus = { 0.5f, 0.4f } });
    co_await ai(Say { .text = "Нет, конечно! Я тебя в первый раз вижу.", .at = Point { 0.705f, 0.7668f }, .tailAt = Point { 0.6f, 0.52f } });   // to her chin, not into her face

    panel({ .rect = { 0.5f, 0.67f, 0.5f, 0.33f }, .bg = img::prologue::ai3_close, .focus = { 0.5f, 0.4f }, .zoom = 1.3f });
    co_await he(Say { .text = "А как сделать так, чтобы полюбила?", .at = Point { 0.72f, 0.14f }, .tailAt = OFF_PANEL });   // top of the row, over her hair: at the bottom it was read after her answer that sits higher on the left (layout pass 1)

    panel({ .rect = { 0, 0.67f, 0.5f, 0.33f }, .bg = img::prologue::ai3, .focus = { 0.44f, 0.4f }, .zoom = 1.5f });   // she a step right: room for her line lower on the left (w16 a)
    co_await ai(Say { .text = "Ну… нам нужно проводить много времени вместе.", .at = Point { 0.27f, 0.36f }, .width = 0.48f, .tailAt = Point { 0.6f, 0.42f } });   // a column left of her head, not a strip over it; lower: it was level with «А как сделать так, чтобы полюбила?» and touched «Нет, конечно!» (w16 a)

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.35f }, .bg = img::prologue::ai3, .focus = { 0.5f, 0.34f }, .zoom = 2.2f });
    co_await he(Say { .text = "Хорошо. Я люблю котиков.", .at = Point { 0.6926f, 0.1773f }, .tailAt = OFF_PANEL });

    panel({ .rect = { 0, 0, 0.5f, 0.35f }, .bg = img::prologue::ai3_close, .focus = { 0.5f, 0.35f } });
    co_await ai(Say { .text = "Ой, как круто! Я тоже люблю этих милых пушистиков!", .at = Point { 0.32f, 0.73f }, .tailAt = Point { 0.4375f, 0.4625f } });   // below his line, see Iter2; the tail to her chin, not across her face

    // the restart: she tears apart, then the empty room; the pair below is her, blank again. No calm «her» before the
    // glitch: both readers of w2a took a calm frame in this row for «the new one» and read the reset backwards
    panel({ .rect = { 0.4f, 0.35f, 0.6f, 0.25f }, .bg = img::prologue::ai3_glitch, .focus = { 0.5f, 0.4f }, .zoom = 1.1f });
    sound("glitch");

    panel({ .rect = { 0, 0.35f, 0.4f, 0.25f }, .bg = img::prologue::wr_room, .focus = { 0.5f, 0.1f } });
    fx(Fx::FLASH);
    co_await sfx("щёлк", Point { 0.62f, 0.56f });   // the word is wider than this narrow frame: centred it ran off the page left; now it crosses the gutter (layout pass 3)
    // co_await narrate("Тьма. Потом снова комната.", Point { 0.6253f, 0.169f });

    panel({ .rect = { 0.5f, 0.6f, 0.5f, 0.4f }, .bg = img::prologue::ai3, .focus = { 0.5f, 0.34f }, .zoom = 2.2f });
    co_await he(Say { .text = "Я люблю котиков?", .at = Point { 0.6803f, 0.1216f }, .tailAt = OFF_PANEL });

    panel({ .rect = { 0, 0.6f, 0.5f, 0.4f }, .bg = img::prologue::ai3_close, .focus = { 0.5f, 0.35f } });
    co_await ai(Say { .text = "Не знаю. Ты не говорил.", .at = Point { 0.7f, 0.625f }, .tailAt = Point { 0.5625f, 0.4625f } });   // up by her face: from the bottom the tail ran 40% of the panel (layout pass 2)

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::prologue::wr_leave, .focus = { 0.5f, 0.45f } });
    co_await he(Say { .text = "Всё ясно.", .at = Point { 0.5934f, 0.0896f }, .tailAt = Point { 0.525f, 0.4f } });
    co_await narrate("Он вышел тихо. Не хлопнув дверью. Мне от этого почему-то хуже.", Point { 0.2567f, 0.34f });   // clearly under the top of «Всё ясно.»: level with it, the order was a guess (w33 a)

    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::prologue::ai3_gloom, .focus = { 0.5f, 0.6f }, .zoom = 1.8f });
    co_await narrate("Я сижу. Стол, стул. Комната не изменилась. Это я изменилась, пока его не было?", Point { 0.1504f, 0.2046f });
}

}   // namespace story

KN_SANDBOX(pr_iter3) { co_await story::prIter3(); }
