// Visual check of every text box kind; not part of the story.
#include "story/Cast.h"
#include "story/images/Prologue.h"

using namespace kn;

KN_SANDBOX(debug_bubbles) {
    using namespace story;
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::prologue::room });
    layer({ .image = img::prologue::cat_cut, .pos = { 0.25f, 1 }, .h = 0.6f, .as = kuni });
    co_await narrate("Все виды текстбоксов.");
    co_await kuni("Обычная реплика с хвостиком к говорящему");
    co_await kuni.whisper("шёпот пунктиром");
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::prologue::monitor });
    layer({ .image = img::prologue::cat_cut, .pos = { 0.75f, 1 }, .h = 0.6f, .flip = true, .as = kuni });
    co_await kuni.think("мысли облачком…");
    co_await kuni.shout("КРИК!");
    co_await sfx("БАМ");
    co_await ending({ .title = "Текстбоксы" });
}
