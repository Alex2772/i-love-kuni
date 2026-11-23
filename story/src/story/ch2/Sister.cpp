// 2.3б «Сестра»: an evening on the sofa, his phone rings «Ира», he rejects it. The first time the reader meets his sister
// and her workshop (author 2026-11-23: Irina and Yara came out of nowhere in chapter 5), and the first hint that he
// paints himself: the hood on her photo is his. His three lines are the author's; Kuni's «а чё сбросил?» too, the rest of
// hers is the real Kuni's (ask_plot_coauthor_kuni, 2026-11-23).
#include "Common.h"
#include "Screens.h"
#include "story/images/Ch2.h"
#include "story/images/Ch3.h"

using namespace kn;
namespace sc = story::screens::ch2;

namespace story {

Scene<> ch2Sister() {
    page(Transition::FADE);   // time passes
    // the two of them over his phone: the call comes on his screen
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::ch3::sofa_phones, .focus = { 0.5f, 0.45f } });
    co_await narrate("Вечер. Диван. Они вдвоём над его телефоном.", Point { 0.86f, 0.14f }, 0.24f);
    screen(sc::chat("20:14", { { "Ира", "входящий вызов" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.42f, 0.88f });
    co_await narrate("Звонит «Ира». Он сбрасывает.", Point { 0.13f, 0.16f }, 0.22f);   // on the mirror over the fireplace

    // her question, his answer: three balloons joined, over the fire on the left, off both faces
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::ch3::sofa_phones, .focus = { 0.6f, 0.4f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "а чё сбросил?", .at = Point { 0.88f, 0.1f }, .tailAt = Point { 0.66f, 0.3f } });
    co_await papik(Say { .text = "не могу заставить себя пойти на аэрографию.", .at = Point { 0.16f, 0.12f }, .width = 0.26f, .tailAt = Point { 0.4f, 0.2f } });
    co_await papik(Say { .text = "сходить-то хочу, поболтать с сестрой, жопу размять.", .at = Point { 0.14f, 0.45f }, .join = true, .width = 0.24f });
    co_await papik(Say { .text = "но в моменте накатывает — и хочется остаться дома.", .at = Point { 0.16f, 0.8f }, .join = true, .width = 0.26f });

    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::ch3::sofa_phones, .focus = { 0.64f, 0.42f }, .zoom = 2.f });
    co_await kuni(Say { .text = "у тебя есть сестра? покажи", .at = Point { 0.85f, 0.25f }, .width = 0.24f, .tailAt = Point { 0.62f, 0.4f } });

    // the photo on his phone: Irina at his hood (the first hint that he paints, the second is in chapter 3, Breakfast)
    panel({ .rect = { 0, 0.3f, 1, 0.42f }, .bg = img::ch2::irina_photo, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "Ира. Старшая.", .at = Point { 0.12f, 0.12f }, .tailAt = Point { -0.05f, 0.3f } });   // he is off the frame: behind the phone
    co_await papik(Say { .text = "Капот этот — мой. Третий месяц крашу.", .at = Point { 0.13f, 0.5f }, .join = true, .width = 0.22f });

    panel({ .rect = { 0, 0.72f, 1, 0.28f }, .bg = img::ch3::sofa_phones, .focus = { 0.66f, 0.45f }, .zoom = 2.2f });
    co_await kuni(Say { .text = "нихуя себе у тебя сестра. бля, она крутая.", .at = Point { 0.86f, 0.3f }, .width = 0.24f, .tailAt = Point { 0.6f, 0.45f } });
    co_await kuni(Say { .text = "скажи спасибо, что она за тебя взялась. а то так и ездил бы на ведре с ржавым капотом", .at = Point { 0.15f, 0.5f }, .join = true, .width = 0.27f });

    page();
    // Yara in one line: the helmets on the bench behind Irina are hers
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::ch2::irina_photo, .focus = { 0.86f, 0.55f }, .zoom = 2.2f });
    co_await papik(Say { .text = "Там ещё Яра. Шлемы красит. Молчит весь день.", .at = Point { 0.16f, 0.2f }, .width = 0.26f, .tailAt = Point { -0.05f, 0.4f } });
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::ch3::sofa_phones, .focus = { 0.62f, 0.42f }, .zoom = 1.6f });
    co_await kuni(Say { .text = "молчит весь день… блять, да это же буквально я,", .at = Point { 0.86f, 0.14f }, .width = 0.24f, .tailAt = Point { 0.64f, 0.4f } });
    co_await kuni(Say { .text = "только я не молчу и шлемы не крашу", .at = Point { 0.85f, 0.75f }, .join = true, .width = 0.24f });
    co_await narrate("Телефон гаснет. Суббота опять без него.", Point { 0.15f, 0.82f }, 0.24f);
}

}   // namespace story

KN_SANDBOX(ch2_sister) { co_await story::ch2Sister(); }
