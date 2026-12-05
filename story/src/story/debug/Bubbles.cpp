// Visual check of every text box kind; not part of the story.
#include "story/Cast.h"
#include "story/00_prologue/Images.h"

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

    // a clear panel: only the sound, between the rows and a little over the panel before it (PanelArgs::clear)
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::prologue::room });
    co_await kuni("Прозрачная панель со звуком ниже");
    panel({ .rect = { 0.5f, 0.46f, 0.5f, 0.2f }, .clear = true });
    co_await sfx("бжжж", Point { 0.55f, 0.15f });   // its top over the art above: the eye is still there
    panel({ .rect = { 0, 0.64f, 1, 0.36f }, .bg = img::prologue::monitor });
    co_await kuni.think("…и только потом взгляд на телефон");
    co_await ending({ .title = "Текстбоксы" });
}
