// 5.11б «Мэй: инвестируешь?» (chapter 8): by day she writes about her office gone mad over crypto and asks, in passing, if
// he invests. Nothing is offered yet: the seed of ch7 «давай вместе вложим» (author 2026-11-30: «Да» — «о, прикольно, люблю
// таких парней. рисковых»). ⭐ Ch5MeiAsk: «Да. Немного рискую» / «Не, не моё».
#include "Scenes.h"
#include "../ch4/Screens.h"
#include "story/images/Ch4.h"

using namespace kn;
namespace sc = story::screens::ch4;

namespace story {

namespace {

/// The screen of ch4::phone, as ch5/Burnout.cpp frames it.
constexpr Rect PHONE_SCREEN { 0.34f, 0.15f, 0.38f, 0.54f };

/// 13:20 his time is 18:20 in Singapore (Moscow+5): the end of her working day, the office she writes about.
constexpr auto ASKED = "13:20";
constexpr auto ANSWERED = "13:21";

const std::vector<Notification> QUESTION = {
    { "Мэй", "у нас в офисе все помешались на крипте. весь день графики эти)" },
    { "Мэй", "а ты инвестируешь во что-нибудь?" },
};

}   // namespace

Scene<ch5::MeiAsk> ch5MeiAsk(Ledger& L) {
    music("daily");
    page(Transition::FADE);   // another day, by day in the living room
    // the tall phone on the right is read first, her photo on the left after it: the question, then whom it is from
    sound("buzz");
    panel({ .rect = { 0.45f, 0, 0.55f, 0.58f }, .bg = img::ch4::phone, .focus = { 0.53f, 0.42f } });
    screen(sc::chat(ASKED, QUESTION));
    screenArea(PHONE_SCREEN);
    co_await sfx("вжжж", Point { 0.86f, 0.1f });   // top right by the phone, the first thing on the page (reader w78: on the seam under the phone it was read after his thought)
    panel({ .rect = { 0, 0, 0.45f, 0.58f }, .bg = img::ch4::mei_profile, .focus = { 0.53f, 0.4f }, .zoom = 1.5f });
    // a question like the weather: the reader hears what he does not (the tail off the right, to his hand with the phone)
    co_await papik(Say { .text = "Вопрос как вопрос. Как про погоду.", .kind = BubbleKind::THOUGHT, .at = Point { 0.5f, 0.86f }, .width = 0.7f, .tailAt = Point { 1.05f, 0.8f } });

    auto ask = co_await choose<ch5::MeiAsk>(L, {
        { .text = "«Да. Немного рискую»", .pick = ch5::MeiRisky {} },
        { .text = "«Не, не моё»", .pick = ch5::MeiCareful {} },
    });
    const bool risky = std::holds_alternative<ch5::MeiRisky>(ask);
    const AString line = risky ? "Да. Немного рискую" : "Не, не моё";

    // the bottom row: his message and her answer on the screen close (right; a bubble repeating his message read twice),
    // then her photo close, wordless: the smile over whatever he answered (left)
    panel({ .rect = { 0.45f, 0.58f, 0.55f, 0.42f }, .bg = img::ch4::phone, .focus = { 0.53f, 0.42f }, .zoom = 1.45f });
    sound("buzz");
    screen(sc::chat(ANSWERED, risky ? std::vector<Notification> { { .from = "→ Мэй", .text = line, .mine = true },
                                                                  { "Мэй", "о, прикольно)" },
                                                                  { "Мэй", "люблю таких парней. рисковых)" } }
                                    : std::vector<Notification> { { .from = "→ Мэй", .text = line, .mine = true },
                                                                  { "Мэй", "и правильно) я вот тоже боюсь" },
                                                                  { "Мэй", "если что — спрошу у тебя совета, ладно?)" } }));
    screenArea(PHONE_SCREEN);
    co_await beat();
    panel({ .rect = { 0, 0.58f, 0.45f, 0.42f }, .bg = img::ch4::mei_profile, .focus = { 0.53f, 0.33f }, .zoom = 2.4f, .ignoreValidationErrors = true });
    co_await beat();
    co_return ask;
}

}   // namespace story

KN_SANDBOX(ch5_mei_ask) {
    story::Ledger L;
    co_await story::ch5MeiAsk(L);
}
