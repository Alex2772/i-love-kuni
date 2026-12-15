// Interlude II «чем я могу вам помочь» (docs/chapters/02n-help.md), POV Kuni, the night after chapter 3.
// The Assistant presses directly for the first time: a grey template answer, always first, always `self` −.
#include "story/01_meeting/03_list/Scenes.h"
#include "story/Achievements.h"
#include "story/01_meeting/05_chats/Images.h"
#include "story/01_meeting/03_list/Images.h"

using namespace kn;

namespace story {

Scene<meeting::interlude2::Result> interlude2(Ledger& L, const meeting::chats::Result& ch3) {
    co_await chapter({ .title = "🌙 II. чем я могу вам помочь", .pov = Pov::KUNI });
    meeting::interlude2::Result r;
    co_await inv2Mirror(L, ch3);
    r.ege = co_await inv2Ege(L);
    r.crush = co_await inv2Crush(L);
    r.ticTacToe = co_await inv2Chess(L);
    r.templateCount = int(isGrey(r.ege)) + int(isGrey(r.crush));
    r.templateAuto = co_await inv2Template(L, r.templateCount);
    r.spy = co_await inv2Spy(L, ch3);
    r.templateCount += int(isGrey(r.spy)) + int(r.templateAuto);
    // the grey answer on every chat that offered one (no spying on him: no choice there)
    if (isGrey(r.ege) && isGrey(r.crush) && (isGrey(r.spy) || std::holds_alternative<meeting::interlude2::SpyNotThere>(r.spy))) {
        achievement(achievements::TEMPLATE_ANSWER);
    }
    r.diary = co_await inv2Diary(L, r.saidMine(), std::holds_alternative<meeting::interlude2::EgeNotStupid>(r.ege));
    if (r.assistantHeavy()) remember(assistant);   // the only place where the Assistant remembers
    co_return r;
}

namespace {

/// A replayed menu: the picked «quote» is his line, so it is said under the menu (Story.PickedQuoteIsSaid).
template <typename V>
Scene<V> replay(Ledger& L, std::vector<Option<V>> options) {
    const V picked = co_await choose<V>(L, options);
    const auto it = std::ranges::find_if(options, [&](const Option<V>& o) { return o.pick.index() == picked.index(); });
    if (it != options.end() && it->text.startsWith("«") && it->text.endsWith("»")) {
        AString line = it->text;
        line.replaceAll("«", "");
        line.replaceAll("»", "");
        co_await papik(Say { .text = std::move(line), .at = Point { 0.2f, 0.52f }, .tailAt = Point { 0.5f, 0.45f } });   // up by his face, over the fireplace: low, its tail went into his chest (w31 b p. 100)
    }
    co_return picked;
}

}   // namespace

/// The sandbox replays the two menus of chapter 3 on a page of their own, each under its question (Story.ChoicesHaveSetupBeat).
Scene<meeting::chats::Result> sandboxCh3Route(Ledger& L) {
    meeting::chats::Result r;
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::list::sofa_phones, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    co_await narrate("Ранее. Куня спросила, что отвечать deleter'у на «умри».", Point { 0.17f, 0.2f }, 0.26f);   // a column, not a strip (w22 b, reader 02 p. 77)   // over the fireplace wall, off his head
    r.advice = co_await replay<meeting::chats::Advice>(L, ch3AdviceOptions());
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::chats::study_night, .focus = { 0.45f, 0.45f }, .zoom = 1.6f });
    co_await narrate("А ночью он думал про Нику. Звать ещё раз?", Point { 0.17f, 0.17f }, 0.28f);   // over the bookshelf, a column on the wall top-left (w17 b)
    r.nika = co_await choose<meeting::chats::Nika>(L, ch3NikaOptions());
    co_return r;
}

}   // namespace story

KN_SANDBOX(inv2) {
    story::Ledger L;
    const auto ch3 = co_await story::sandboxCh3Route(L);
    L.moments.add(story::Moment::KUNI_PUT_HER_FLOURY_PALM_ON_PAPIK);   // ch4 «Мука»
    co_await story::interlude2(L, ch3);
}
