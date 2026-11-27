// 5.6 «Родители» (voice only): Mom calls, he puts her on speaker, Kuni is in the room with the towel. Only the phone
// and the bubbles from it are drawn. The word «настоящую». ⭐ Ch5Parents.
#include "Scenes.h"
#include "story/images/Ch5.h"

using namespace kn;

namespace story {

namespace {

Scene<> joke() {
    co_await papik(Say { .text = "Мам, я занят. Потом, ладно? Целую.", .at = Point { 0.8f, 0.15f }, .tailAt = Point { 1.05f, 0.25f } });   // he sits right of the phone, off the frame
    sound("buzz");
    co_await sfx("пик", Point { 0.62f, 0.62f });   // the hang-up (full-w8-D p. 14)
    co_await narrate("Сбрасывает. Уходит к себе. С мокрой головой.", Point { 0.5f, 0.1725f });
}

Scene<> girlfriend() {
    co_await papik(Say { .text = "У меня есть девушка.", .at = Point { 0.8364f, 0.175f }, .width = 0.225f, .tailAt = Point { 1, 0.2625f } });
    co_await narrate("Тишина в трубке. Долгая. Даже вода из крана капает тише.", Point { 0.5589f, 0.1725f });
    co_await mom(Say { .text = "…правда? а как зовут?", .at = Point { 0.525f, 0.5f }, .tailAt = Point { 0.6625f, 0.625f } });
    // her name lands on her ears: the second half of the call is on the ears_up frame
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch5::ears_up, .focus = { 0.5f, 0.4f } });
    fx(Fx::SPARKLE);
    co_await papik(Say { .text = "…Куни", .at = Point { 0.88f, 0.14f }, .tailAt = Point { 1, 0.1f } });
    co_await mom(Say { .text = "какое странное имя", .at = Point { 0.14f, 0.7f }, .width = 0.22f, .tailAt = Point { 0, 0.5f } });
    // co_await narrate("Уши встали.", Point { 0.88f, 0.75f });
    // co_await narrate("Оба. Сразу.", Point { 0.12f, 0.8f });
}

Scene<> drop() {
    co_await narrate("Он сбрасывает. Не дослушав.", Point { 0.833f, 0.133f });
    co_await kuni(Say { .text = "это мама была", .at = Point { 0.2f, 0.2f }, .width = 0.3f, .tailAt = Point { -0.05f, 0.3f } });   // she, with the towel, left of the frame
    co_await papik(Say { .text = "Я знаю", .at = Point { 0.3f, 0.917f }, .width = 0.2f, .tailAt = Point { 0.34f, 1.05f } });   // under hers, from his hand with the phone off the bottom: from the right it stood right of her line (Story.NoBoxRightOfOrAboveAnEarlierOne)
}

}   // namespace

Scene<ch5::Parents> ch5Parents(Ledger& L, const Ch4Result& ch4, const ch5::Hair& hair) {
    page();
    // the towel right, read first: it answers «Дальше я сам» of the page before; the call comes after it (w16 c: the
    // phone right was read first)
    // still shirtless from the wash (wave 5 D: the hair wash left him bare, here he was suddenly in the black shirt)
    panel({ .rect = { 0.55f, 0, 0.45f, 0.36f }, .bg = img::ch5::towel_reverse_bare, .focus = { 0.4801f, 0.4102f }, .zoom = 1.219f });
    if (std::holds_alternative<ch5::HairBrake>(hair)) {
        co_await narrate("Куня возвращается — забрать полотенце. Молча берёт и сушит ему голову. Злобно.", Point { 0.5f, 0.85f }, 0.92f);   // 0.85: at 0.8 its top lay on his chin (layout pass 3)   // low: at the top the four lines ran off the page and over her face (layout pass 1; pass 3: the head marks of towel_reverse_bare moved onto the faces)   // low: at the top the four lines ran off the page and over her face (layout pass 1)
    } else if (!std::holds_alternative<ch5::HairStay>(hair)) {
        co_await narrate("Полотенце Куня всё-таки отбирает. Сушит сама.", Point { 0.3f, 0.8f }, 0.58f);   // low: their faces are at the top (layout pass 3); a column on her apron, not a strip (w13 c)
    }

    panel({ .rect = { 0, 0, 0.55f, 0.36f }, .bg = img::ch5::phone_speaker, .focus = { 0.5f, 0.5f } });   // left now, read second (w16 c)
    screen({ .kind = ScreenKind::PHONE, .title = "19:40", .notifications = { { "Мама", "Входящий вызов" } } });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.3f, 0.9f });   // on the phone's body: at the top the English «bzzz» ran off the page and over «19:40» (layout pass 3); low on the towel under the phone, smaller by the page edge: it covered the ringing phone (w16 c)

    // co_await narrate("«Мама». Руки заняты. Громкую связь он жмёт локтем.", Point { 0.5f, 0.85f }, 0.92f);

    panel({ .rect = { 0, 0.36f, 1, 0.34f }, .bg = img::ch5::phone_speaker, .focus = { 0.5091f, 0.5711f }, .zoom = 1.3f });
    music("tension");
    co_await mom(Say { .text = "ну как ты там? нашёл кого-нибудь?", .at = Point { 0.75f, 0.1979f }, .tailAt = Point { 0.7f, 0.6125f } });   // a bit lower, off the long caption of the towel frame above, now on the right (w16 c)
    co_await mom(Say { .text = "когда уже настоящую найдёшь?", .at = Point { 0.425f, 0.375f }, .join = true, .tailAt = Point { 0.7f, 0.225f } });   // joined to her first line: one voice, one tail (w13 c)
    co_await mom(Say { .text = "а работаешь-то ты кем, скажи наконец?", .at = Point { 0.1381f, 0.75f }, .join = true, .tailAt = Point { 0.4625f, 0.3f } });   // the phone on the table; higher: ran out of the panel bottom (layout pass 1); the pair a bit apart: in English the two texts ran into each other (layout pass 3); touching the moved «когда уже…» (w13 c)

    // gloom over her, her hands stop (wave 7 D: «"Настоящую".» over a calm face)
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::ch5::towel_reverse_bare_gloom, .focus = { 0.5f, 0.35f }, .zoom = 1.6f });
    fx(Fx::FOCUS);
    // layout pass 3: both boxes right of him, over the steam: on the left they lay on her gloomy face, the point of the frame
    co_await narrate("Полотенце на его голове замирает.", Point { 0.88f, 0.18f }, 0.22f);
    co_await narrate(ch4.list14() ? "«Настоящую». Четырнадцатый пункт. Он сам его вписал."
                                  : "«Настоящую».", Point { 0.88f, 0.62f }, 0.22f);

    auto parents = co_await choose<ch5::Parents>(L, {
        { .text = "Отшутиться и уйти к себе", .pick = ch5::ParentsJoke {} },
        { .text = "«У меня есть девушка»", .pick = ch5::ParentsGirlfriend {} },
        { .text = "Сбросить", .pick = ch5::ParentsDrop {} },
    });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch5::phone_speaker, .focus = { 0.5f, 0.5f }, .zoom = 1.1f });
    co_await match(parents,
                   [](ch5::ParentsJoke) { return joke(); },
                   [](ch5::ParentsGirlfriend) { return girlfriend(); },
                   [](ch5::ParentsDrop) { return drop(); });

    if (!std::holds_alternative<ch5::ParentsGirlfriend>(parents)) {   // the girlfriend answer has its ears_up frame
        // no smile after «настоящую» (full-w8-D p. 14: she smiled and blushed over the wet towel)
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch5::towel_alone_hurt, .focus = { 0.5f, 0.45f } });
        fx(Fx::VIGNETTE);
        // «остаётся… с полотенцем в руках» on the frame where she holds it (wave 2 D: it stood on the towel on the sink)
        co_await narrate(std::holds_alternative<ch5::ParentsJoke>(parents) ? "Куня остаётся в ванной. Полотенце в её руках так и висит. Мокрое."
                                                                         : "Полотенце в её руках так и висит. Мокрое.", Point { 0.8436f, 0.1196f });
    }
    co_return parents;
}

}   // namespace story

KN_SANDBOX(ch5_parents) {
    story::Ledger L;
    co_await story::ch5Parents(L, story::Ch4Result {}, story::ch5::HairStay {});
}
