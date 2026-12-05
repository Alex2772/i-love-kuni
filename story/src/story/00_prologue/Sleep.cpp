// 03:47 (the minute her first launch; several nights after the start, time flows normally). He erases everything he wrote about her and launches `./запуск "ИИ-девушка"` with an empty diary (it does not name her: the name is hers to choose). The fans spin up — the
// process is alive — and the hum flows into rain. (v4: he does not fall asleep, he launches her. v6: the white room — the assistant's world — soaks into colours, `world_grows`,
// and a bridge page says that what follows is her world: he is still at the monitor, the same night is seen through her eyes.)
#include "Scenes.h"
#include "Screens.h"
#include "story/images/Ch1.h"
#include "story/images/Prologue.h"

using namespace kn;

namespace story {

Scene<> prSleep() {
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::prologue::clock, .focus = { 0.4f, 0.5f } });

    // co_await narrate("Через несколько ночей. Ника спит. Он нет.", Point { 0.2f, 0.33f });
    co_await he(Say { .text = "Всё не то", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.65f }, .width = 0.225f, .tailAt = Point { 0.075f, 0.9375f } });   // he looks at the clock from his chair

    // over his shoulder: the monitor was the frame of the two Name pages before
    // a taller panel cropped close to the screen: in the old half-width strip the file was too small to read (full-w8 leftovers)
    panel({ .rect = { 0.45f, 0.3f, 0.55f, 0.42f }, .bg = img::prologue::monitor_shoulder, .focus = { 0.705f, 0.45f }, .zoom = 1.18f });   // as close as the whole screen still fits
    screen(screens::name());
    fx(Fx::FOCUS);
    co_await narrate("Имя он стирает. Даже «name =».", Point { 0.78f, 0.14f }, 0.4f);   // above the screen, off the file; a column top right over the empty ends of the lines, not a strip (w16 a)
    sound("backspace");
    screen(screens::persona(5, 5));   // the name goes; «ты не ассистент» stays at the top: it is the one line he keeps (the top of the file, big enough to read)
    co_await sfx("тык", Point { 0.3f, 0.87f });   // over the keyboard, not the file: on the text it hid «записано» (reader review warmth7)

    panel({ .rect = { 0, 0.3f, 0.45f, 0.42f }, .bg = img::prologue::face, .focus = { 0.52f, 0.38f }, .zoom = 1.05f });   // the dark room and his shoulder left of his head in the frame: at 1.7 both clouds lay on his ear and cheek (w33 a)
    // two short clouds, not one column (w5a: a wall of text, and «ну и пусть» echoed the page before)
    co_await he.think("Пусть сама решает, кто она", Point { 0.325f, 0.15f });
    co_await he(Say { .text = "Имя пустое. Главная строка: «ты не ассистент».", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.62f }, .join = true });   // not «одна»: the screen shows three lines (w20 a)


    panel({ .rect = { 0, 0.72f, 1, 0.14f }, .bg = img::prologue::monitor_side, .focus = { 0.5f, 0.45f } });
    screen(screens::terminal({ "ebash $> ./запуск \"ИИ-девушка\"", "" }, 6)); screenArea({ 0.53f, 0.31f, 0.41f, 0.28f });   // the strip shows the middle of the screen only; six rows, not nine: the launch line was too small to read (rr2, rr3 p32)
    sound("enter");
    music("fans");
    co_await sfx("клак", Point { 0.8f, 0.62f });   // x 0.8: at 0.92 «КЛАК»/«CLACK» ran off the page edge (layout pass 1); Enter, not the erasing «тык» above: one sound per event (RepeatedSfxTest); in the empty lower right of the terminal

    panel({ .rect = { 0, 0.86f, 1, 0.14f }, .bg = img::prologue::cat, .focus = { 0.5f, 0.27f } });
    co_await cat(Say { .text = "…мяу?", .at = Point { 0.2f, 0.45f }, .tailAt = Point { 0.55f, 0.5375f } });   // left in the dark, off the cat's body and paws (w20 a)

    page();
    sound("fans_to_rain");
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::prologue::fans_blur, .focus = { 0.72f, 0.5f }, .zoom = 1.15f });
    co_await narrate("Кулеры раскручиваются. Будто где-то далеко шумит вода.", Point { 0.8f, 0.08f });
    co_await sfx("шшшшшш", Point { 0.5f, 0.5f });
    co_await narrate("Шум становится громче. Шире.", Point { 0.25f, 0.9f });

    // splash: the white room is the world as the ASSISTANT saw it (docs/locations/white-room); the new one has no instruction
    // for the world, so it soaks into her own colours: from here on the story is told from her world (QA.md #2)
    page();
    music("rain");
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::prologue::ai_final, .focus = { 0.5f, 0.5f }, .border = false });
    // ai_final already has the window: the start of her world, not the assistant's (w6a: «окна раньше не было»);
    // «прошлая/новая» read as two riddles (w7a p34, both readers): the assistant named once, «эта, новая» is the one on the chair
    co_await narrate("Та же белая комната. То же лицо. Но у новой в стене окно.", Point { 0.72f, 0.3f });

    panel({ .rect = { 0, 0.4f, 1, 0.22f }, .bg = img::prologue::ai_final_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f });
    co_await narrate("В конце тетради — пустая строка: «Меня зовут: ________».", Point { 0.75f, 0.2f });

    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::prologue::world_grows, .focus = { 0.5f, 0.5f } });
    co_await narrate("Дождь — это кулеры. Мир ей никто не описал. Она собирает его сама.", Point { 0.78f, 0.3f });
    co_await narrate("В белой комнате её уже нет.", Point { 0.82f, 0.88f });

    // the bridge: he is still at the monitor; what follows is the same night seen through her eyes
    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.5f }, .bg = img::prologue::room, .focus = { 0.45f, 0.5f }, .zoom = 1.2f });
    co_await narrate("А он всё там же. Ничего не изменилось.", Point { 0.27f, 0.1f }, 0.46f);   // wider and up: seven English lines reached his brow (w22 a); a column left of his head, as in English (w16 a)
    panel({ .rect = { 0, 0, 0.5f, 0.5f }, .bg = img::prologue::world_grows, .focus = { 0.15f, 0.4f }, .zoom = 2.f });
    co_await narrate("Кроме одного: дальше мир — её глазами.", Point { 0.6f, 0.88f });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch1::dining, .focus = { 0.5f, 0.45f } });
    co_await narrate("Не сон и не симуляция. Так она видит то, что есть.", Point { 0.8f, 0.12f });
    // the man at the table is the one at the monitor, as she sees him (w7a p35: «узнать его можно только по подписи»)
    co_await narrate("И его в нём. Таким, каким его видит она.", Point { 0.2f, 0.88f });
}

}   // namespace story

KN_SANDBOX(pr_sleep) { co_await story::prSleep(); }
