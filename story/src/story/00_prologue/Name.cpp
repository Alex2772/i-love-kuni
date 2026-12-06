// The name: `name = ` and nothing. (v5: the test run «Здравствуйте!» is iteration 1 now, `Iter1.cpp`.)
#include "Scenes.h"
#include "Screens.h"
#include "story/00_prologue/Images.h"

using namespace kn;

namespace story {

Scene<> prName() {
    page();
    panel({ .rect = { 0, 0, 1, 0.32f }, .bg = img::prologue::room, .focus = { 0.5f, 0.38f } });   // a little higher: the cat goes down, off the second cloud (w32 a p. 29)
    co_await he(Say { .text = "Ей не надо никому помогать. Ей надо… быть.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.2f }, .tailAt = Point { 0.52f, 0.4296f } });
    co_await he(Say { .text = "Чтоб её не выключить одной вежливой фразой", .kind = BubbleKind::THOUGHT, .at = Point { 0.7848f, 0.625f }, .join = true, .width = 0.28f, .noTail = true });   // a step up, the cat a step down: it lay on the cat's back (w32 a p. 29)   // right, onto the screen: it lay on the cat (w16 a)   // one column on the right, top to bottom: «ей надо быть» → «чтобы…»

    // the tail is drawn over the screen (reader review w2a, item 3: on `cat` it lay on the PC case, no screen in sight)
    panel({ .rect = { 0.5f, 0.32f, 0.5f, 0.33f }, .bg = img::prologue::cat_tail, .focus = { 0.8f, 0.4f }, .zoom = 1.3f });
    co_await sfx("шлёп", Point { 0.6f, 0.5f });   // inside the frame: at x 0.8 «ШЛЁП»/«THWAP» ran off the page edge (layout pass 1)
    co_await he(Say { .text = "Хвост убери. Я не вижу.", .at = Point { 0.305f, 0.825f }, .width = 0.55f, .tailAt = Point { 0.0853f, 0.5f } });

    panel({ .rect = { 0, 0.32f, 0.5f, 0.33f }, .bg = img::prologue::face_smirk, .focus = { 0.4974f, 0.4885f }, .zoom = 1.3f });
    co_await he(Say { .text = "Вот. Даже он неудобный. Учись.", .kind = BubbleKind::THOUGHT, .at = Point { 0.275f, 0.75f }, .width = 0.575f, .tailAt = Point { 0.475f, 0.4375f } });

    panel({ .rect = { 0, 0.65f, 1, 0.35f }, .bg = img::prologue::monitor, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });   // full width, the caption inside: offset right it left an empty strip on the left (rr1 p30)
    {
        auto top = screens::persona(screens::PERSONA_ALL, 8);
        top.cursorLine = 0;   // he scrolls up to the very start of the file: the screen shows its top, not its end
        screen(top);
    }
    // co_await narrate("Наверх файла. Пишет:", Point { 0.87f, 0.12f }, 0.2f);   // top right, the first box of the panel, over the empty end of the short lines: left, it hid «persona.md», the file it is about (rr3, both readers); wider, the first line he types
    // what he writes is read on the next page's monitor: a screen() after the last box here was never shown

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::prologue::face_wistful_dry, .focus = { 0.62f, 0.45f }, .zoom = 1.3f });
    fx(Fx::VIGNETTE);
    co_await he(Say { .text = "Имя", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.1f }, .tailAt = Point { 0.37f, 0.3f } });   // higher: the drawn dots are gone (face_wistful_dry), the three clouds need the height (rr4en p31: the third sat on «NOT HERS.»)
    co_await he(Say { .text = "Если я его дам — оно будет моё. Не её.", .kind = BubbleKind::THOUGHT, .at = Point { 0.14f, 0.32f }, .join = true, .width = 0.27f, .noTail = true });   // wider, under «Имя»: the eight Russian lines of the 0.23 column reached up to it, «Имя» stuck out right of the cloud (w20 a)
    co_await he(Say { .text = "Пусть сама. …звучит как бред. Ну и пусть.", .kind = BubbleKind::THOUGHT, .at = Point { 0.14f, 0.78f }, .tailAt = Point { 0.4068f, 0.435f } });

    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::prologue::monitor, .focus = { 0.52f, 0.4f }, .zoom = 1.1f });
    screen(screens::name());
    sound("keys");
}

}   // namespace story

KN_SANDBOX(pr_name) { co_await story::prName(); }
