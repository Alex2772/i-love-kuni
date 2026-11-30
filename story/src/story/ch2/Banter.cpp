// 2.2б «Подъём» and 3.2б «Ревность»: two of her jabs where the flirt is held by the player (EDITS «Романтическая ветка»).
// Three answers each: jab back (`BanterBack`, counts for the night of chapter 9), wave it off, or «как папаша» (the daughter in her).
// The first is a kitchen morning; the second is the first time he is jealous, silently, on the sofa over her phone.
#include "Common.h"
#include "story/images/Ch2.h"
#include "story/images/Ch3.h"

using namespace kn;

namespace story {

namespace {

// Two tall half-pages, his on the right (read first), hers on the left: the faces fill the width, so the boxes sit in the free
// strip under the heads (the layout tests keep the boxes off the faces)
constexpr Rect HIS = { 0.5f, 0, 0.5f, 1 };
constexpr Rect HERS = { 0, 0, 0.5f, 1 };
constexpr Point UNDER = { 0.5f, 0.84f };   // the box under the face
constexpr Point SIDE = { 0.1f, 0.72f };    // for the long ones: the box fills the strip, the tail goes out of its side
constexpr Point CHIN = { 0.5f, 0.72f };    // where its tail ends: below the chin, off the face

// her long jab in two joined bubbles on the body under the face (one very narrow column ran off the bottom of the frame, w38 b)
Scene<> kuniTwo(AStringView first, AStringView second) {
    co_await kuni(Say { .text = first, .at = Point { 0.525f, 0.6827f }, .width = 0.7f, .tailAt = Point { 0.6f, 0.5625f } });
    co_await kuni(Say { .text = second, .at = Point { 0.4f, 0.8901f }, .join = true, .width = 0.7f, .tailAt = Point { 0.5625f, 0.6625f } });
}

}   // namespace

Scene<Banter> ch2Banter(Ledger& L) {
    page(Transition::FADE);   // another morning
    panel({ .rect = HIS, .bg = img::ch3::papik_kitchen, .focus = { 0.5f, 0.5f } });
    co_await narrate("Он впихивает в себя тост.", Point { 0.5f, 0.66f }, 0.45f);   // on his dark shirt: below, it lay on the cup rim
    panel({ .rect = HERS, .bg = img::ch2::kitchen_jab_sugar, .focus = { 0.55f, 0.5f } });
    // two joined bubbles up on the empty wall and window by her mouth: one narrow column ran off the bottom of the frame onto the table
    co_await kuni(Say { .text = "ты всегда жрёшь с такой миной?", .at = Point { 0.55f, 0.065f }, .width = 0.7f, .tailAt = Point { 0.84f, 0.3f } });
    co_await kuni(Say { .text = "лицо попроще сделай~", .at = Point { 0.45f, 0.1633f }, .join = true, .width = 0.65f, .tailAt = Point { 0.5375f, 0.325f } });

    auto banter = co_await choose<Banter>(L, {
        { .text = "«а ты на кошку-то похожа только по хвосту»", .pick = BanterBack {} },
        { .text = "(«угу», и жевать дальше)", .pick = BanterWave {} },
        { .text = "«не выражайся. и иди умойся»", .pick = BanterDad {} },
    });

    page();
    panel({ .rect = HIS, .bg = img::ch3::papik_kitchen, .focus = { 0.5f, 0.5f } });
    co_await match(banter,
                   [](BanterBack) { return papik(Say { .text = "а ты на кошку-то похожа только по хвосту", .at = Point { 0.75f, 0.7f }, .width = 0.42f, .tailAt = Point { 0.6f, 0.5f } }); },   // on the dark shirt right of his face: below, it lay on his cup
                   [](BanterWave) { return papik(Say { .text = "угу", .at = UNDER, .width = 0.45f, .tailAt = CHIN }); },
                   [](BanterDad) { return papik(Say { .text = "не выражайся. и иди умойся", .at = UNDER, .width = 0.45f, .tailAt = CHIN }); });
    panel({ .rect = HERS, .bg = img::ch2::kitchen_jab, .focus = { 0.5f, 0.5f } });
    if (std::holds_alternative<BanterBack>(banter)) {
        // two joined bubbles on the empty wall above her head: one narrow column lay on the table and toast
        co_await kuni(Say { .text = "ой всё, уделал.", .at = Point { 0.55f, 0.065f }, .width = 0.425f, .noTail = true });
        co_await kuni(Say { .text = "запиши в список побед, он у тебя негустой~", .at = Point { 0.425f, 0.1669f }, .join = true, .width = 0.7f, .tailAt = Point { 0.5375f, 0.325f } });
    } else {
        co_await kuni(Say { .text = std::holds_alternative<BanterWave>(banter) ? "ну да, прожевать сложно, когда мозг ещё спит. жуй-жуй~" : "командир нашёлся. ща, только хвост причешу~", .at = UNDER, .width = 0.45f, .tailAt = CHIN });
    }
    co_return banter;
}

Scene<Banter> ch3Jealous(Ledger& L) {
    page(Transition::FADE);   // the same evening
    panel({ .rect = HIS, .bg = img::ch3::sofa_glance, .focus = { 0.75f, 0.5f }, .ignoreValidationErrors = true });   // «это читаю» after the cut caption: checked by the author (2026-11-30)
    // co_await narrate("Вечер. Она листает телефон. Он — книгу. Не читает.", Point { 0.5f, 0.06f }, 0.45f);
    // two joined thoughts on his shirt under the face: one narrow column ran off the bottom of the frame
    co_await papik(Say { .text = "Сколько им лет? Пятнадцать? Шестнадцать?", .kind = BubbleKind::THOUGHT, .at = Point { 0.6f, 0.55f }, .width = 0.65f, .tailAt = Point { 0.475f, 0.4125f } });
    co_await papik(Say { .text = "Почему я вообще это читаю. Это не про возраст. Нет. Совсем не про возраст.", .kind = BubbleKind::THOUGHT, .at = Point { 0.35f, 0.85f }, .join = true, .width = 0.65f, .noTail = true });
    panel({ .rect = HERS, .bg = img::ch3::sofa_glance, .focus = { 0.5f, 0.5f } });
    co_await kuniTwo("ой, смотри, кто-то экран прожигает взглядом.", "я тебе мешаю? или тексты малолеток читать будешь?~");

    auto banter = co_await choose<Banter>(L, {
        { .text = "«а есть повод?»", .pick = BanterBack {} },
        { .text = "«просто читаю»", .pick = BanterWave {} },
        { .text = "«тебе спать пора»", .pick = BanterDad {} },
    });

    page();
    panel({ .rect = HIS, .bg = img::ch3::sofa_glance, .focus = { 0.75f, 0.5f } });
    co_await match(banter,
                   [](BanterBack) { return papik(Say { .text = "а есть повод?", .at = Point { 0.7f, 0.1f }, .width = 0.45f, .tailAt = Point { 0.6125f, 0.175f } }); },
                   [](BanterWave) { return papik(Say { .text = "просто читаю", .at = Point { 0.7f, 0.1f }, .width = 0.45f, .tailAt = Point { 0.6125f, 0.175f } }); },
                   [](BanterDad) { return papik(Say { .text = "тебе спать пора", .at = Point { 0.7f, 0.1f }, .width = 0.45f, .tailAt = Point { 0.6125f, 0.175f } }); });
    panel({ .rect = HERS, .bg = img::ch3::sofa_glance, .focus = { 0.5f, 0.5f } });
    co_await match(banter,
                   [](BanterBack) { return kuniTwo("был бы — ты бы первый узнал.", "а так — просто люблю, когда ты злишься, у тебя лицо смешное~"); },
                   [](BanterWave) { return kuniTwo("угу, «просто читаю».", "прямо как я «просто так» в твой телефон заглядываю. врунишка~"); },
                   [](BanterDad) { return kuniTwo("опять спать? ты бы ещё в семь отправил.", "ладно, уговорил. но я на тебя обиделась. минут на пять~"); });
    co_return banter;
}

}   // namespace story

KN_SANDBOX(ch2_banter) {
    story::Ledger L;
    co_await story::ch2Banter(L);
}

KN_SANDBOX(ch3_jealous) {
    story::Ledger L;
    co_await story::ch3Jealous(L);
}
