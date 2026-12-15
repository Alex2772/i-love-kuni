// 5.7б «Пять минут»: after the circle Irina drives him home, parks by the workshop and does not turn the key. «пять минут.
// дома отчёт. эти пять минут — мои.» Kuni writes «ты скоро?», and this once she is on Irina's side: «сестра — это важно.
// сиди». ⭐ Five: sit them through / «а себе ты это сказать можешь?» / «поехали, поздно». The first two are reasons for her
// «я ушла» in ch7 (chapter7: irinaQuit); the last costs papikOpenToWorld. Her arc (docs/CAST.md): she also has to jump.
#include "story/02_world/04_care/Scenes.h"
#include "story/02_world/05_second_week/Images.h"

using namespace kn;

namespace story {

namespace {

/// He sits beside her, off the frame on the right (only his knee is drawn): his voice from there, not on her face
constexpr Point PASSENGER_AT { 0.84f, 0.12f };   // at 0.9 the English cloud ran off the page edge (layout pass 1)
constexpr Point PASSENGER { 1.05f, 0.1f };

Scene<> sit() {
    // co_await narrate("Он молчит. Она молчит. Дворники стоят.", Point { 0.2f, 0.25f });
    co_await sfx("шшш", Point { 0.25f, 0.475f });   // the rain on the roof, up by the windscreen (wave 7 D); «тук-тук» read as a knock (full-w8-D p. 29)
    // co_await narrate("Пять минут — это долго, если их не заполнять.", Point { 0.2f, 0.64f });
    co_await irina(Say { .text = "…не спросил. редкость. спасибо.", .at = Point { 0.55f, 0.74f }, .tailAt = Point { 0.675f, 0.475f } });
}

Scene<> ask() {
    co_await papik(Say { .text = "А себе ты это сказать можешь?", .at = Point { 0.54f, 0.15f }, .tailAt = PASSENGER });
    // co_await narrate("Ирина открывает глаза.", Point { 0.25f, 0.2f }, 0.45f);   // under his question, wide: left of it it was read first, and her answer under it stays left of its edge (passed zone)
    co_await irina(Say { .text = "…через пять минут скажу", .at = Point { 0.32f, 0.6f }, .tailAt = Point { 0.6f, 0.3875f } });
    // co_await narrate("Ключ так и не повёрнут.", Point { 0.25f, 0.88f });
}

Scene<> go() {
    co_await papik(Say { .text = "Поехали, поздно", .at = PASSENGER_AT, .tailAt = PASSENGER });
    co_await irina(Say { .text = "да. поздно.", .at = Point { 0.5826f, 0.8f }, .width = 0.225f, .tailAt = Point { 0.6625f, 0.5f } });
    sound("buzz");
    co_await narrate("Ключ поворачивается. Её пять минут кончились на второй.", Point { 0.2147f, 0.7861f }, 0.36f);   // a column, not a banner (layout pass 1)
}

}   // namespace

Scene<world::second_week::Five> ch5IrinaCar(Ledger& L) {
    music("daily");
    page();
    // the middle row taller (layout pass 1: in 0.3 of the page her two clouds ran off the frame at the top and the bottom)
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::second_week::irina_car_wait, .focus = { 0.6f, 0.4f } });
    // co_await narrate("После кружка Ирина садится за руль. И не заводит.", Point { 0.9f, 0.475f }, 0.19f);   // a column right of her head: it lay on her hair (w28 p103)
    co_await irina(Say { .text = "пять минут", .at = Point { 0.3883f, 0.525f }, .width = 0.14f, .tailAt = Point { 0.5875f, 0.425f } });   // a column on the windscreen glass by her face: the strip lay under her chin (w20 c reader)
    panel({ .rect = { 0.4f, 0.3f, 0.6f, 0.45f }, .bg = img::second_week::irina_car_wait, .focus = { 0.6f, 0.35f }, .zoom = 1.4f });   // wider than the key frame: at 0.55 her joined clouds were a column of ten lines over the frame top (w25 c)   // her face on the right, her clouds left of it (at 2 the first lay on her eye: FaceZoneTest)
    // whose report (wave 2 D: «дома отчёт — перед кем?»): her job, docs/CAST.md «работа, ипотека»; YaraShop sets it up
    co_await irina(Say { .text = "дома квартальный отчёт. седьмой год пишу, что у нас всё по плану.", .at = Point { 0.27f, 0.34f }, .width = 0.52f, .tailAt = Point { 0.58f, 0.45f } });
    // layout pass 2: the first cloud wider (in English the two texts touched)
    co_await irina(Say { .text = "эти пять минут — мои", .at = Point { 0.225f, 0.85f }, .join = true, .width = 0.44f, .tailAt = Point { 0.2625f, 0.4625f } });   // the tail on the first cloud only (w25 c)
    // something of her own besides the report (wave 3 D: «о ней самой кроме отчёта ничего»): the key ring. Her first
    // airbrush job, crooked and never redone, like the cars she does not finish (05_beforeparty/02_irina/Irina.cpp)
    panel({ .rect = { 0, 0.3f, 0.4f, 0.45f }, .bg = img::second_week::irina_keys_star, .focus = { 0.6377f, 0.5f } });
    // both boxes inside the frame (wave 5 D: the narrow second box ran out of the frame under the «вжжж»)
    co_await narrate("На брелоке кривая звезда. Её первая работа.", Point { 0.675f, 0.225f }, 0.575f);   // a column top left, off the key, not a strip (w13 c)
    // co_await narrate("Перекрашивать не стала.", Point { 0.34f, 0.88f }, 0.64f);
    panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = img::second_week::car_phone, .focus = { 0.5647f, 0.3232f }, .zoom = 1.7496f });
    screen(Screen { .kind = ScreenKind::PHONE, .title = "19:15", .notifications = { { "Kuni~", "ты скоро?" } } }); screenArea({ 0.42f, 0.2379f, 0.17f, 0.4771f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.775f, 0.4f });   // over the wheel, not on her face; in and lower: the English «bzzz» ran off the page left and up into the frame above (layout pass 3)

    page();
    panel({ .rect = { 0.55f, 0, 0.45f, 0.46f }, .bg = img::second_week::car_phone, .focus = { 0.504f, 0.4458f }, .zoom = 1.8866f });

    // typo is intentional.
    screen(Screen { .kind = ScreenKind::PHONE, .title = "19:41",
                    .notifications = { { "Kuni~", "ты скоро?" }, mine("бля куня тут у сестры какие-то переживания погодм"), { "Kuni~", "сестра — это важно. сиди." } } }); screenArea({ 0.42f, 0.2232f, 0.17f, 0.4918f });
    panel({ .rect = { 0, 0, 0.55f, 0.46f }, .bg = img::second_week::irina_car_wait, .focus = { 0.65f, 0.3f }, .zoom = 1.5f });
    co_await irina(Say { .text = "Яра бросила чужое. и ничего, дышит.", .at = Point { 0.275f, 0.225f }, .width = 0.4f, .tailAt = Point { 0.475f, 0.4125f } });   // wide, on the window left of her: the longer English ran off the strip (layout pass 1)   // split in two joined clouds: in English the one cloud was taller than the strip (w20 c)
    co_await irina(Say { .text = "а что, так можно было?", .at = Point { 0.225f, 0.725f }, .join = true, .width = 0.325f, .tailAt = Point { 0.3f, 0.175f } });   // the second half, left and lower (w20 c)
    // his thought sets up the choice on a strip of rain; the answer gets the big frame below, no beat squeezed
    panel({ .rect = { 0, 0.46f, 1, 0.14f }, .bg = img::second_week::irina_car_wait, .focus = { 0.25f, 0.35f }, .zoom = 2.f });
    co_await papik(Say { .text = "Она не меня спрашивает", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.5f }, .tailAt = Point { 0.25f, 1.05f } });   // from the passenger seat, the camera
    auto five = co_await choose<world::second_week::Five>(L, {
        { .text = "Сидеть молча", .pick = world::second_week::FiveSit {} },
        { .text = "«А себе ты это сказать можешь?»", .pick = world::second_week::FiveAsk {} },
        { .text = "«Поехали, поздно»", .pick = world::second_week::FiveGo {} },
    });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::second_week::irina_car_wait, .focus = { 0.5f, 0.45f }, .zoom = 1.2f, .ignoreValidationErrors = true });   // the boxes touching: checked by the author (2026-11-30)
    co_await match(five, [](world::second_week::FiveSit) { return sit(); }, [](world::second_week::FiveAsk) { return ask(); },
                   [](world::second_week::FiveGo) { return go(); });
    co_return five;
}

}   // namespace story

KN_SANDBOX(ch5_irina_car) {
    story::Ledger L;
    co_await story::ch5IrinaCar(L);
}
