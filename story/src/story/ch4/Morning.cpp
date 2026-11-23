// 5.0 «Утро» (chapter 5 «Мастерская»): a typical Saturday morning, Kuni asks if he is going to the airbrush circle. He goes
// (the chapter as it was: the workshop, Irina, Yara, the bumps) or stays home, and then the airbrush is gone from the
// story: no workshop, no paint shop, no Irina's car, no ch7 hood and no Yara at all (story/tests/AirbrushTest.cpp).
// Kuni's question is the author's; her other lines are the real Kuni's (ask_plot_coauthor_kuni, 2026-11-23), cut to the
// balloons. Irina's messages are hers: dry, «:D».
#include "Scenes.h"
#include "../ch2/Common.h"
#include "Screens.h"
#include "story/images/Ch3.h"
#include "story/images/Ch4.h"

using namespace kn;
namespace sc = story::screens::ch4;

namespace story {

Scene<ch4::Airbrush> ch4Morning(Ledger& L) {
    music("daily");
    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::ch3::breakfast, .focus = { 0.6f, 0.45f } });
    co_await narrate("Суббота. Утро как утро: тосты, чай.", Point { 0.16f, 0.14f }, 0.26f);
    co_await kuni(Say { .text = "ну чё, идёшь на аэрографию? тебе собираться пора", .at = Point { 0.38f, 0.55f }, .width = 0.26f, .tailAt = Point { 0.6f, 0.4f } });
    panel({ .rect = { 0, 0.4f, 1, 0.3f }, .bg = img::ch3::papik_kitchen, .focus = { 0.5f, 0.35f } });
    co_await narrate("Он смотрит в чай. Вчера он сам сказал «завтра».", Point { 0.83f, 0.3f }, 0.28f);

    auto airbrush = co_await pick<ch4::Airbrush>(L, {
        { .text = "«да, собираемся, выходим»", .pick = ch4::AirbrushGo {} },
        { .text = "«да нее, дома остаёмся»", .pick = ch4::AirbrushStay {} },
    });

    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::ch3::breakfast, .focus = { 0.64f, 0.35f }, .zoom = 1.8f });
    if (std::holds_alternative<ch4::AirbrushGo>(airbrush)) {
        co_await kuni(Say { .text = "о, чудо! шевели булками, а то Ира опять напишет, что ты всё просрёшь", .at = Point { 0.2f, 0.45f }, .width = 0.3f, .tailAt = Point { 0.5f, 0.4f } });
    } else {
        co_await kuni(Say { .text = "ха, так и знала. ну сиди, ленивая жопа.", .at = Point { 0.2f, 0.45f }, .width = 0.28f, .tailAt = Point { 0.5f, 0.4f } });
    }
    co_return airbrush;
}

/// AirbrushStay: the Saturday at home. The remote, Irina's «я так и знала», his «заболел»; then the evening by the fire
/// (ch4Evening, ch4NotReal) as on the other road.
Scene<> ch4HomeDay() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch3::sofa_quiet, .focus = { 0.55f, 0.4f } });
    co_await narrate("В мастерской сегодня без него. Он полчаса листает каналы.", Point { 0.15f, 0.12f }, 0.26f);   // on the mirror
    co_await kuni(Say { .text = "полчаса уже листаешь, ни хера не выбрал.", .at = Point { 0.86f, 0.12f }, .width = 0.24f, .tailAt = Point { 0.56f, 0.32f } });
    co_await kuni(Say { .text = "давай сюда пульт, пока я не озверела", .at = Point { 0.87f, 0.6f }, .join = true, .width = 0.22f });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch3::papik_kitchen, .focus = { 0.5f, 0.35f } });
    co_await narrate("Потом он варит кофе. Она стоит рядом и комментирует.", Point { 0.84f, 0.12f }, 0.26f);
    co_await kuni(Say { .text = "ты уверен, что это съедобно?", .at = Point { 0.16f, 0.2f }, .width = 0.24f, .tailAt = Point { -0.05f, 0.3f } });   // she is beside him, off the frame
    co_await kuni(Say { .text = "выглядит, как будто я в это плюнула. хотя я не плюю, я культурная.", .at = Point { 0.16f, 0.65f }, .join = true, .width = 0.26f });

    page();
    // the sister, as sarcastic as she is (author 2026-11-23: «:D» is her signature)
    panel({ .rect = { 0.5f, 0, 0.5f, 0.5f }, .bg = img::ch4::phone, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    screen(sc::chat("15:20", { { "Ира", "ну и где ты? я так и знала :D" } }));
    sound("buzz");
    co_await narrate("Днём пишет Ира.", Point { 0.5f, 0.06f }, 0.4f);
    panel({ .rect = { 0, 0, 0.5f, 0.5f }, .bg = img::ch3::sofa_faces, .focus = { 0.66f, 0.45f }, .zoom = 1.6f });
    co_await kuni(Say { .text = "хахахахаха, а я чё говорила?", .at = Point { 0.25f, 0.14f }, .width = 0.42f, .tailAt = Point { 0.55f, 0.3f } });
    co_await kuni(Say { .text = "давай, придумай что-нибудь получше, чем «заболел»", .at = Point { 0.25f, 0.8f }, .join = true, .width = 0.42f });

    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::ch4::phone, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    screen(sc::chat("15:22", { { .from = "→ Ира", .text = "заболел", .mine = true }, { "Ира", "ага. ленью :D" },
                               { "Ира", "в следующую субботу не придёшь — приеду сама. с пирогом" } }));
    co_await narrate("Он всё равно пишет «заболел».", Point { 0.5f, 0.06f }, 0.4f);
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::ch3::sofa_quiet, .focus = { 0.7f, 0.3f }, .zoom = 2.f });
    co_await papik(Say { .text = "Не стыдно. Почти.", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.8f }, .width = 0.4f, .tailAt = Point { 0.6f, 0.4f } });
}

}   // namespace story

KN_SANDBOX(ch4_morning) {
    story::Ledger L;
    if (std::holds_alternative<story::ch4::AirbrushStay>(co_await story::ch4Morning(L))) co_await story::ch4HomeDay();
}

/// The day at home without the morning's choice (AirbrushStay).
KN_SANDBOX(ch4_home_day) { co_await story::ch4HomeDay(); }
