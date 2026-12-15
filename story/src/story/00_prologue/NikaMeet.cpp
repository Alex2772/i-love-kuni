// Nika, the first time (moved here from 01_meeting/05_chats/Nika.cpp, «3.4»): the comments under Izya's video, five rounds, the first private messages at 04:00.
// Her job in the prologue: she doesn't agree with him and she says «нет», and he likes it. (docs/characters/nika/README.md, «Зачем Нике пролог»)
#include "Scenes.h"
#include "Screens.h"
#include "story/01_meeting/03_list/Screens.h"
#include "story/00_prologue/Images.h"

using namespace kn;
namespace sc = story::screens::list;

namespace story {

Scene<> prNikaMeet() {
    page(Transition::FADE);   // time passes (w15: другая ночь)
    // over his shoulder, then from the side: the monitor of Context two pages before is not the third same frame
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::prologue::monitor_shoulder, .focus = { 0.55f, 0.47f }, .zoom = 1.2f });
    screen(sc::comments({ "nika_msk: лучший выпуск. наконец без воды" }, 7));   // four lines: big enough to read (full-w8 leftovers: tiny text)   // before «Ответить?» nothing of his is posted yet (w5a)
    co_await narrate("Другая ночь. Опять Изя. Третий раз подряд.", Point { 0.15f, 0.17f }, 0.26f);   // top left over the back of his head: low on the right the time was read after his «Ответить?» (w20 a); was under the screen, over the keyboard; a column, the right box is read before the cloud on the left
    co_await he(Say { .text = "Ответить? Нет. Да.", .kind = BubbleKind::THOUGHT, .at = Point { 0.1366f, 0.85f }, .width = 0.2f, .tailAt = Point { 0.22f, 0.4f } });   // under the back of his head

    panel({ .rect = { 0, 0.4f, 1, 0.34f }, .bg = img::prologue::monitor_side, .focus = { 0.5f, 0.5f } });
    // the same thread scrolled on: her first comment stays line 3, as in the frame above (w22 a: it changed between frames)
    screen(sc::comments({ "nika_msk: лучший выпуск. наконец без воды", "ты: Изя опять всё перепутал. как всегда", "nika_msk: а ты с какой скоростью замечаешь? 1.5x?", "ты: с такой, с какой он путает", "nika_msk: бедный Изя, у него такой внимательный враг",
                          "ты: он мне должен", "nika_msk: нет. тут ты неправ. и не спорь" }));
    co_await narrate("Слово за слово. Всё злее.", Point { 0.16f, 0.84f }, 0.25f);   // over his arm: on the right it hid the chat

    panel({ .rect = { 0, 0.74f, 1, 0.26f }, .bg = img::prologue::face_startle_flash, .focus = { 0.5f, 0.42f }, .zoom = 1.5f });
    co_await narrate("Она ему возражает. В комментариях, при всех.", Point { 0.44f, 0.3f }, 0.32f);   // right edge kept left of his brow, left edge past the cloud below and the box above (w20 a)   // narrower, on the flash left of his face: the 0.42 box lay as a strip (w16 a)   // left, on the flash: on the right it lay on his brow and eye (w12 a EN + FaceZoneTest)
    co_await he(Say { .text = "Мне. Возразили. И никто не умер.", .kind = BubbleKind::THOUGHT, .at = Point { 0.14f, 0.9f }, .tailAt = Point { 0.4875f, 0.85f } });   // a step lower: the English cloud touched the box (w20 a); under and left of the box, the trail under it to his face (w16 a)

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.45f }, .bg = img::prologue::phone_lock, .focus = { 0.407f, 0.4256f }, .zoom = 1.45f });
    screen(sc::chat("03:58", { { "Вы", "я тот, кто про Изю" }, { "nika_msk", "я поняла. у тебя аватарка — кот" } })); screenArea({ 0.264f, 0.2539f, 0.2861f, 0.3432f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.45f, 0.1f });   // left and down: at 0.66 the wider English «bzzz» ran off the page right, both off the top (layout pass 3)
    // co_await narrate("Он пишет первым. В личку.", Point { 0.7962f, 0.2795f });

    panel({ .rect = { 0, 0, 0.5f, 0.45f }, .bg = img::prologue::face_smirk, .focus = { 0.6f, 0.32f }, .zoom = 1.3f });   // his face in the frame, not his chin (w12: the cloud lay where his eyes were cut off)
    co_await he(Say { .text = "Аватарка — кот. Действительно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.24f, 0.17f }, .width = 0.44f, .tailAt = Point { 0.45f, 0.42f } });

    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::prologue::phone_lock, .focus = { 0.407f, 0.4256f }, .zoom = 1.45f });
    screen(sc::chat("04:10", { { "nika_msk", "ты тоже не спишь, да?" }, { "nika_msk", "вайб-чек проходит очень хорошо" } })); screenArea({ 0.264f, 0.2539f, 0.2861f, 0.3432f });
    co_await he(Say { .text = "Из Москвы. Мимо. …но смешная.", .kind = BubbleKind::THOUGHT, .at = Point { 0.1158f, 0.15f }, .tailAt = Point { 0.1625f, 0 } });   // he looks down at the phone: off the bottom
}

}   // namespace story

KN_SANDBOX(pr_nika_meet) { co_await story::prNikaMeet(); }
