// 1.7 «Утро. Форма». The plaid is folded on the sofa (his old shirt stays hers for good, he takes a new black one from the wardrobe), she is gone, dishes clatter in the kitchen: she is in the maid
// uniform («в шкафу. они всегда тут висели»). ⭐ Choice 4: the maid. «ну давай» shows the grey dress in the hall mirror.
#include "Scenes.h"
#include "story/01_meeting/01_rain/Images.h"

using namespace kn;

namespace story {

Scene<meeting::rain::Maid> ch1Morning(Ledger& L, const meeting::rain::Name& name) {
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::rain::morning_shirt, .focus = { 0.45f, 0.5f } });
    music("daily");
    co_await narrate("Утро. Кресло пустое.", Point { 0.8336f, 0.475f });
    sound("dishes");
    co_await sfx("дзынь… бряк", Point { 0.4f, 0.27f });   // up onto the curtains, smaller: it ran over the empty armchair the caption is about (w26 a p53)   // up to the middle: the shirt box below needs the bottom right (w20 a); higher: the turned word's left end went under «Куни?», «д» lost its foot and read «л» (rr2 p52)
    co_await narrate("Рубашка на нём новая. Старая осталась у неё. Насовсем.", Point { 0.82f, 0.79f }, 0.32f);   // a step up, «Куни?» a step down: level, the call read first (w22 a); his shirt in his own room, before he calls: in the kitchen panel she is in the uniform and he is not there (w20 a)
    co_await papik(Say { .text = "Куни?", .at = Point { 0.175f, 0.9f }, .tailAt = Point { -0.05f, 0.9f } });   // under the shirt box's top, read after it (w22 a)   // he calls her, out loud: a balloon, not a cloud (rr3, both readers); from off the frame by the page edge, not down into the kitchen

    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::rain::kitchen_maid, .focus = { 0.5f, 0.35f } });
    // co_await narrate("На кухне. В чёрном платье, белом фартуке и чокере. Рукава в муке.", Point { 0.8441f, 0.2091f });
    // he is off the panel in the doorway: the tail to the left edge says whose line it is (reader review w1a, item 7)
    co_await papik(Say { .text = "Нашла форму, значит", .at = Point { 0.225f, 0.175f }, .width = 0.2f, .tailAt = Point { 0.0125f, 0.1875f } });   // a column: in English it lay as a strip twice the Russian width (w16 a)   // no surprise: the house has maid clothes, so he takes it as a matter of course
    co_await kuni(Say { .text = "В шкафу. Они всегда тут висели.", .at = Point { 0.215f, 0.5f }, .width = 0.22f, .tailAt = Point { 0.4375f, 0.4f } });
    if (std::holds_alternative<meeting::rain::NameOther>(name)) {
        co_await papik(Say { .text = "Кнопка. Кнопка бы так не сказала.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2466f, 0.8126f }, .tailAt = Point { -0.05f, 0.8f } });   // from the doorway, off the left edge, as his line above
    }

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::rain::kitchen_maid, .focus = { 0.3749f, 0.72f }, .zoom = 1.8f });   // the table, her face above the crop: his thoughts alone with her face read as hers (ThoughtOwnerTest)
    sound("dishes");
    // co_await narrate("Завтрак: тосты со второй попытки и идеально заваренный чай.", Point { 0.2f, 0.2f });
    co_await papik(Say { .text = "Чай — лучший в моей жизни", .kind = BubbleKind::THOUGHT, .at = Point { 0.325f, 0.175f }, .width = 0.3f, .tailAt = Point { 0.01f, 0.4f } });
    // the second hint after ch1 «Имя»: two spoons, never stirred, the stirring is his own (the author, 2026-11-25)
    KN_RECALLS(L, Moment::KUNI_MADE_PAPIK_TEA_WITH_TWO_SPOONS_UNSTIRRED, "«Опять две ложки»: her tea of ch1 «Имя»");
    co_await papik(Say { .text = "Опять две ложки и не размешан. Мешать я люблю сам.", .kind = BubbleKind::THOUGHT, .at = Point { 0.313f, 0.475f }, .join = true, .width = 0.3f, .tailAt = Point { 0.2856f, 0.3f } });
    co_await papik(Say { .text = "Первые тосты — в мусорке. Сковородку не отмыть. Баланс.", .kind = BubbleKind::THOUGHT, .at = Point { 0.18f, 0.825f }, .join = true, .width = 0.3f, .tailAt = Point { 0.2f, 0.725f } });   // one thought in two clouds: in one the first line ran out of it   // to the left edge (w5a: an off-frame trail spilled past the page): a trail down read as hers; wide: in the narrow cloud the first line ran out of it, «Ч» was clipped (w2a, item 11)

    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::rain::kitchen_maid_plead, .focus = { 0.5f, 0.45f }, .zoom = 1.f });   // a close-up: she asks, half-turned, fingertips together
    co_await kuni(Say { .text = "Я хочу остаться горничной. Я же должна как-то…", .at = Point { 0.1711f, 0.775f }, .tailAt = Point { 0.4375f, 0.575f } });

    // the next morning reads this choice: 03_list/Morning.cpp maidRecall «Я правда вчера это разрешил» / «Я же вчера сказал: не горничной»
    auto maid = co_await choose<meeting::rain::Maid>(L, {
        { .text = "«Тебе не надо ничего отрабатывать.»", .pick = meeting::rain::MaidFree {} },
        { .text = "«Ну давай.»", .pick = meeting::rain::MaidOk {} },
        { .text = "«Оставайся, но не горничной.»", .pick = meeting::rain::MaidNot {} },
    });

    page();
    co_await match(maid,
        [](meeting::rain::MaidFree) -> Scene<> {
            panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::rain::kitchen_maid_worry_close2, .focus = { 0.5000f, 0.4552f }, .zoom = 1.0983f });   // her face: the page differs from the previous one
            co_await papik(Say { .text = "Тебе не надо ничего отрабатывать", .at = Point { 0.8412f, 0.1334f }, .tailAt = Point { 1.05f, 0.13f } });   // off the frame: the tail leaves by the nearest edge
            co_await kuni(Say { .text = "Я знаю", .at = Point { 0.25f, 0.5642f }, .tailAt = Point { 0.38f, 0.72f } });   // beside her face, not under the ceiling
            co_await kuni(Say { .text = "Хочу", .at = Point { 0.22f, 0.66f }, .join = true });
            panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::rain::kitchen_maid_worry_close1, .focus = { 0.5000f, 0.5194f }, .zoom = 1.0983f });   // her hands on the edge of the table: the whole kitchen again was the face panel repeated (w5a)
            co_await narrate("Завтрак стынет. Она так и не садится.", Point { 0.2f, 0.15f });   // up off the toasts (w22 a); the art has no hands on the table (w6a)
        },
        [](meeting::rain::MaidOk) -> Scene<> {
            panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::rain::kitchen_maid, .focus = { 0.5f, 0.25f } });
            // his voice from off the frame (the art draws only her): the tail past the right border (OffFrameVoiceTest), in
            // the first corner: the box below it, not right of it
            co_await papik(Say { .text = "Ну давай", .at = Point { 0.86f, 0.12f }, .tailAt = Point { 1.05f, 0.12f } });
            co_await narrate("Она кивает слишком быстро. Как будто ждала именно этого.", Point { 0.84f, 0.55f }, 0.26f);
            panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::rain::mirror_grey, .focus = { 0.5f, 0.45f } });
            sound("shimmer");
            co_await narrate("В зеркале холла на миг мелькает серое платье. Он не оборачивается.", Point { 0.8579f, 0.2046f });
        },
        [](meeting::rain::MaidNot) -> Scene<> {
            panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::rain::kitchen_maid, .focus = { 0.5f, 0.25f } });
            co_await papik(Say { .text = "Оставайся. Но не горничной.", .at = Point { 0.8395f, 0.107f }, .tailAt = Point { 1.05f, 0.107f } });   // off the frame, as above
            fx(Fx::FOCUS);
            co_await kuni(Say { .text = "Нет.", .at = Point { 0.3f, 0.15f }, .tailAt = Point { 0.5f, 0.3625f } });
            co_await kuni(Say { .text = "Хочу так. Точка.", .at = Point { 0.2119f, 0.25f }, .join = true, .noTail = true });
            panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::rain::kitchen_maid_close, .focus = { 0.5f, 0.5f }, .zoom = 1.1197f, .ignoreValidationErrors = true });
            // co_await narrate("Она стоит на своём. Хвост дёргается, но взгляд не отводит.", Point { 0.2f, 0.75f });
        });
    co_return maid;
}

}   // namespace story

KN_SANDBOX(ch1_morning) {
    story::Ledger L;
    L.moments.add(story::Moment::KUNI_MADE_PAPIK_TEA_WITH_TWO_SPOONS_UNSTIRRED);   // ch1 «Имя» before
    co_await story::ch1Morning(L, story::meeting::rain::NamePretty {});
}
