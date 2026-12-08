// 2.3б «Сестра»: an evening on the sofa, his phone rings «Ира», he rejects it. The first time the reader meets his sister
// and her workshop (author 2026-11-23: Irina and Yara came out of nowhere in chapter 5), and the first hint that he
// paints himself: the hood on her photo is his. His three lines are the author's; Kuni's «а чё сбросил?» too, the rest of
// hers is the real Kuni's (ask_plot_coauthor_kuni, 2026-11-23).
#include "Common.h"
#include "Screens.h"
#include "story/01_meeting/03_list/Images.h"

using namespace kn;
namespace sc = story::screens::ch2;

namespace story {

Scene<> ch2Sister(Ledger& L) {
    page(Transition::FADE);   // time passes
    music("tender_fire");   // a quiet evening by the fire after her cheeky `assertive` of the list (01_meeting/03_list/List.cpp); the scene had none (author 2026-11-24)
    // shown, not told (author 2026-11-24: «Вечер. Диван…» and «Звонит «Ира». Он сбрасывает.» were captions): his phone
    // close, the call on its screen with the button his thumb is on; the evening is the dark window behind it
    panel({ .rect = { 0.6f, 0, 0.4f, 0.42f }, .bg = img::list::phone_evening, .focus = { 0.5302f, 0.4431f }, .zoom = 1.8112f });
    screen(sc::chat("20:14", { { "Ира", "входящий вызов" } }, "сбросить"));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.2f, 0.12f });   // over the window, off the screen
    // the two of them over his phone: his thumb on the button
    panel({ .rect = { 0, 0, 0.6f, 0.42f }, .bg = img::list::sofa_phones, .focus = { 0.55f, 0.5f }, .zoom = 1.2f });
    co_await sfx("тык", Point { 0.725f, 0.85f });

    // her question, his answer: three balloons joined, over the fire on the left, off both faces
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::list::sofa_phones, .focus = { 0.6f, 0.4f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "а чё сбросил?", .at = Point { 0.88f, 0.1f }, .tailAt = Point { 0.7625f, 0.2875f } });
    co_await papik(Say { .text = "не могу заставить себя пойти на аэрографию.", .at = Point { 0.5f, 0.125f }, .width = 0.26f, .tailAt = Point { 0.4125f, 0.3375f } });
    co_await papik(Say { .text = "сходить-то хочу, поболтать с сестрой, жопу размять.", .at = Point { 0.175f, 0.45f }, .join = true, .width = 0.24f, .tailAt = Point { 0.3375f, 0.5f } });
    co_await papik(Say { .text = "но в моменте накатывает — и хочется остаться дома.", .at = Point { 0.16f, 0.8f }, .join = true, .width = 0.26f, .noTail = true });

    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::list::sofa_phones, .focus = { 0.64f, 0.42f }, .zoom = 2.f });
    co_await kuni(Say { .text = "у тебя есть сестра? покажи", .at = Point { 0.85f, 0.25f }, .width = 0.24f, .tailAt = Point { 0.62f, 0.4f } });

    // the photo on his phone: Irina at his hood (the first hint that he paints, the second is in chapter 3, Breakfast)
    panel({ .rect = { 0, 0.3f, 1, 0.7f }, .bg = img::list::irina_photo, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "Ира. Старшая.", .at = Point { 0.2f, 0.1f }, .width = 0.225f, .tailAt = Point { -0.05f, 0.2f } });   // he is off the frame: behind the phone
    co_await papik(Say { .text = "Капот этот — мой. Третий месяц крашу.", .at = Point { 0.175f, 0.2649f }, .join = true, .width = 0.275f, .noTail = true });
    L.moments.add(Moment::PAPIK_SHOWED_KUNI_HIS_SISTER_AND_THE_HOOD);

    page();
    // her reaction: the two on the sofa, her lines over the fireplace on her side (sofa_phones is on two pages already);
    // `_night`: it is 20:14, the windows are dark (author 2026-11-24: there was daylight)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::list::sofa_quiet_night, .focus = { 0.45f, 0.4f } });
    co_await kuni(Say { .text = "нихуя себе у тебя сестра. бля, она крутая.", .at = Point { 0.409f, 0.15f }, .width = 0.32f, .tailAt = Point { 0.52f, 0.3f } });
    co_await kuni(Say { .text = "скажи спасибо, что она за тебя взялась. а то так и ездил бы на ведре с ржавым капотом", .at = Point { 0.29f, 0.42f }, .join = true, .width = 0.4f, .noTail = true });
    // Yara in one line: the helmets on the bench behind Irina are hers
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::list::irina_photo, .focus = { 0.8763f, 0.5496f }, .zoom = 1.8112f });
    co_await papik(Say { .text = "Там ещё Яра. Шлемы красит. Молчит весь день.", .at = Point { 0.525f, 0.1433f }, .width = 0.8f, .tailAt = Point { 1.05f, 0.1f } });   // he is off the frame
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::list::sofa_quiet_night, .focus = { 0.4f, 0.45f }, .zoom = 1.2f });
    co_await kuni(Say { .text = "молчит весь день… блять, да это же буквально я,", .at = Point { 0.5f, 0.1f }, .width = 0.8f, .tailAt = Point { 0.7375f, 0.3125f } });
    co_await kuni(Say { .text = "только я не молчу и шлемы не крашу", .at = Point { 0.3f, 0.33f }, .join = true, .width = 0.6f, .noTail = true });
    co_await narrate("Телефон гаснет. Суббота опять без него.", Point { 0.3f, 0.88f }, 0.5f);
}

}   // namespace story

KN_SANDBOX(ch2_sister) {
    story::Ledger L;
    co_await story::ch2Sister(L);
}
