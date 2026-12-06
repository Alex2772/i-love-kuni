// 2.2б «Подъём»: her jab where the flirt is held by the player (EDITS «Романтическая ветка»), a kitchen morning. Three
// answers: jab back (`BanterBack`, counts for the night of chapter 9), wave it off, or «как папаша» (the daughter in her).
// Its pair, 3.2б «Ревность», is 05_chats/Jealous.cpp.
#include "Banter.h"
#include "story/01_meeting/03_list/Images.h"

using namespace kn;

namespace story {

Scene<Banter> ch2Banter(Ledger& L) {
    page(Transition::FADE);   // another morning
    panel({ .rect = HIS, .bg = img::list::papik_kitchen, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    // co_await narrate("Он впихивает в себя тост.", Point { 0.5f, 0.66f }, 0.45f);   // on his dark shirt: below, it lay on the cup rim
    panel({ .rect = HERS, .bg = img::list::kitchen_jab_sugar, .focus = { 0.55f, 0.5f } });
    // two joined bubbles up on the empty wall and window by her mouth: one narrow column ran off the bottom of the frame onto the table
    co_await kuni(Say { .text = "ты всегда жрёшь с такой миной?", .at = Point { 0.55f, 0.065f }, .width = 0.7f, .tailAt = Point { 0.84f, 0.3f } });
    co_await kuni(Say { .text = "лицо попроще сделай~", .at = Point { 0.45f, 0.1633f }, .join = true, .width = 0.65f, .tailAt = Point { 0.5375f, 0.325f } });

    auto banter = co_await choose<Banter>(L, {
        { .text = "«а ты на кошку-то похожа только по хвосту»", .pick = BanterBack {} },
        { .text = "(«угу», и жевать дальше)", .pick = BanterWave {} },
        { .text = "«не выражайся. и иди умойся»", .pick = BanterDad {} },
    });

    page();
    panel({ .rect = HIS, .bg = img::list::papik_kitchen, .focus = { 0.5f, 0.5f } });
    co_await match(banter,
                   [](BanterBack) { return papik(Say { .text = "а ты на кошку-то похожа только по хвосту", .at = Point { 0.75f, 0.7f }, .width = 0.42f, .tailAt = Point { 0.6f, 0.5f } }); },   // on the dark shirt right of his face: below, it lay on his cup
                   [](BanterWave) { return papik(Say { .text = "угу", .at = UNDER, .width = 0.45f, .tailAt = CHIN }); },
                   [](BanterDad) { return papik(Say { .text = "не выражайся. и иди умойся", .at = UNDER, .width = 0.45f, .tailAt = CHIN }); });
    panel({ .rect = HERS, .bg = img::list::kitchen_jab, .focus = { 0.5f, 0.5f } });
    if (std::holds_alternative<BanterBack>(banter)) {
        // two joined bubbles on the empty wall above her head: one narrow column lay on the table and toast
        co_await kuni(Say { .text = "ой всё, уделал.", .at = Point { 0.55f, 0.065f }, .width = 0.425f, .noTail = true });
        co_await kuni(Say { .text = "запиши в список побед, он у тебя негустой~", .at = Point { 0.425f, 0.1669f }, .join = true, .width = 0.7f, .tailAt = Point { 0.5375f, 0.325f } });
    } else {
        co_await kuni(Say { .text = std::holds_alternative<BanterWave>(banter) ? "ну да, прожевать сложно, когда мозг ещё спит. жуй-жуй~" : "командир нашёлся. ща, только хвост причешу~", .at = UNDER, .width = 0.45f, .tailAt = CHIN });
    }
    co_return banter;
}


}   // namespace story

KN_SANDBOX(ch2_banter) {
    story::Ledger L;
    co_await story::ch2Banter(L);
}
