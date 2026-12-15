// 5.11б «Мэй: ты же трейдер» (chapter 8): by day she writes about her office gone mad over crypto and asks him, who trades
// shitcoins (he told her on the call), what to buy. Nothing is offered yet: the seed of ch7 «давай вместе вложим», and it
// flatters what he knows (author 2026-12-01). ⭐ Ch5MeiAsk: a real trader's advice (his own four messages, typos and all) / «Не лезь. Это казино».
#include "story/02_world/04_care/Scenes.h"
#include "story/02_world/01_wedding/Screens.h"
#include "story/01_meeting/05_chats/Images.h"
#include "story/02_world/05_second_week/Images.h"

using namespace kn;
namespace sc = story::screens::wedding;

namespace story {

namespace {

/// The screen of chats::phone, as 02_world/04_care/Burnout.cpp frames it.
constexpr Rect PHONE_SCREEN { 0.34f, 0.15f, 0.38f, 0.54f };

/// 13:20 his time is 18:20 in Singapore (Moscow+5): the end of her working day, the office she writes about.
constexpr auto ASKED = "13:20";
constexpr auto ANSWERED = "13:21";

const std::vector<Notification> QUESTION = {
    { "Мэй", "у нас в офисе все помешались на крипте. весь день графики эти)" },
    { "Мэй", "ты же у нас трейдер) подскажи, во что сотку вложить? чтоб не как дурочка" },
};

}   // namespace

Scene<world::second_week::MeiAsk> ch5MeiAsk(Ledger& L) {
    music("daily");
    page(Transition::FADE);   // another day, by day in the living room
    // the tall phone on the right is read first, her photo on the left after it: the question, then whom it is from
    sound("buzz");
    panel({ .rect = { 0.4f, 0, 0.6f, 1 }, .bg = img::chats::phone, .focus = { 0.53f, 0.42f }, .zoom = 1.4f });   // the phone big, the whole height: the chat must read (author 2026-12-01)
    screen(sc::chat(ASKED, QUESTION)); screenArea({ 0.34f, 0.1889f, 0.38f, 0.5011f });
    screenArea(PHONE_SCREEN);
    co_await sfx("вжжж", Point { 0.86f, 0.1f });   // top right by the phone, the first thing on the page (reader w78: on the seam under the phone it was read after his thought)
    panel({ .rect = { 0, 0, 0.4f, 1 }, .bg = img::second_week::mei_profile, .focus = { 0.53f, 0.4f }, .zoom = 1.5f });
    // a question like the weather: the reader hears what he does not (the tail off the right, to his hand with the phone)
    co_await papik(Say { .text = "Она запомнила, в чём я разбираюсь. Теперь просит совета.", .kind = BubbleKind::THOUGHT, .at = Point { 0.5f, 0.86f }, .width = 0.7f, .tailAt = Point { 0.9125f, 0.9625f } });

    auto ask = co_await choose<world::second_week::MeiAsk>(L, {
        { .text = "(дать совет)", .pick = world::second_week::MeiTips {} },
        { .text = "«Не лезь. Это казино»", .pick = world::second_week::MeiCasino {} },
    });
    const bool tips = std::holds_alternative<world::second_week::MeiTips>(ask);
    // his advice the way he types it, fast, typos and all (author 2026-12-01: keep them, and in English too)
    const auto mine = [](const char* text) { return Notification { .from = "→ Мэй", .text = text, .mine = true }; };

    // the bottom row: his message and her answer on the screen close (right; a bubble repeating his message read twice),
    // then her photo close, wordless: the smile over whatever he answered (left)
    // his answer on a page of its own, the phone big (author 2026-12-01: the text did not read)
    page();
    panel({ .rect = { 0.3f, 0, 0.7f, 1 }, .bg = img::chats::phone, .focus = { 0.53f, 0.42f }, .zoom = 1.3f });
    sound("buzz");
    screen(sc::chat(ANSWERED, tips ? std::vector<Notification> { mine("щиткоин щас перекуплен"),
                                                                 mine("ставь шорт сейчас"),
                                                                 mine("потому что уже беариш паттерн есть и rsi 50 низкий уже"),
                                                                 mine("не держи этот шорт больше 2х дней даже если будешь в минусн"),
                                                                 { "Мэй", "ты лучший) я бы без тебя потерялась" } }
                                   : std::vector<Notification> { mine("Не лезь. Это казино"),
                                                                 { "Мэй", "ой, какой серьёзный)" },
                                                                 { "Мэй", "ладно, не полезу. без тебя точно нет" } })); screenArea({ 0.34f, 0.1864f, 0.38f, 0.5036f });
    screenArea(PHONE_SCREEN);
    co_await beat();
    panel({ .rect = { 0, 0, 0.3f, 1 }, .bg = img::second_week::mei_profile, .focus = { 0.53f, 0.33f }, .zoom = 2.4f, .ignoreValidationErrors = true });
    co_await beat();
    co_return ask;
}

}   // namespace story

KN_SANDBOX(ch5_mei_ask) {
    story::Ledger L;
    co_await story::ch5MeiAsk(L);
}
