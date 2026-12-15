// 3.4 «Ника» ⭐⭐: night in the study. He is already on a call with Nika (they met in the prologue, `00_prologue/NikaMeet.cpp`).
// She stands in the door with a plaid; he doesn't see. ⭐⭐ The follow-up: call again / don't write: the Nika route opens here.
#include "story/01_meeting/03_list/Common.h"
#include "story/01_meeting/03_list/Screens.h"
#include "story/01_meeting/05_chats/Images.h"

using namespace kn;
namespace sc = story::screens::list;

namespace story {

std::vector<Option<meeting::chats::Nika>> ch3NikaOptions() {
    return {
        { .text = "(позвать Нику на созвон ещё раз)", .pick = meeting::chats::NikaStarted {} },
        { .text = "(не писать Нике)", .pick = meeting::chats::NikaNone {} },
    };
}

Scene<meeting::chats::Nika> ch3Nika(Ledger& L, const meeting::list::Result& ch2) {
    music("nika_call");   // the night call in the headset
    // the screen is drawn by the engine, so the laptop must be big in the frame: a wide shot first, then the close-up
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::chats::study_night_call, .focus = { 0.5f, 0.5f } });   // the headset on during the call: readers saw no voice chat («в войсе»)
    // co_await narrate("Ночь. Кабинет. В углу Оракул. Он на него не смотрит.", Point { 0.8447f, 0.2495f });
    // bottom left of the wide shot, over the armchair: on the close-up's top right corner it lay on his head, where the
    // dots of «Ещё пять минут» go (w28 b p. 83)
    // co_await narrate("Второй час в войсе с Никой. Про ролик Изи давно забыли.", Point { 0.15f, 0.75f });
    panel({ .rect = { 0.15f, 0.4f, 0.85f, 0.6f }, .bg = img::chats::study_laptop_call, .focus = { 0.4714f, 0.4508f }, .zoom = 1.219f });
    screen(sc::comments({ "nika_msk: а я говорила, что он всё перепутает", "ты: ладно. ты была права" }));
    co_await papik(Say { .text = "Ещё пять минут. Ещё пять.", .kind = BubbleKind::THOUGHT, .at = Point { 0.675f, 0.1371f }, .tailAt = Point { 0.95f, 0.2375f } });   // over the dark wall: on the screen it hid the first comment (full-w6-B p. 39)
    screen(sc::comments({ "nika_msk: а я говорила, что он всё перепутает", "ты: ладно. ты была права",
                          "nika_msk: запиши это. дата, время", "ты: записал. 03:41" }));
    co_await narrate("С ней есть о чём поговорить. Пункт тринадцатый.", Point { -0.0524f, 0.7852f });

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.45f }, .bg = img::chats::study_night_call, .focus = { 0.4f, 0.55f }, .zoom = 1.8f });
    co_await narrate("Шутят уже без счёта. Всё злее.", Point { 0.3f, 0.225f });
    panel({ .rect = { 0, 0, 0.5f, 0.45f }, .bg = img::chats::study_night_call, .focus = { 0.6f, 0.5f }, .zoom = 1.8f });
    co_await papik(Say { .text = "Она из Москвы. Мимо.", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.325f }, .tailAt = Point { 0.4625f, 0.5625f } });
    co_await papik(Say { .text = "…но смешная", .kind = BubbleKind::THOUGHT, .at = Point { 0.675f, 0.825f }, .join = true, .width = 0.425f, .noTail = true });   // the pair further apart: the English second cloud covered «strike.» (layout pass 1)
    // the laugh is drawn: the box was over the same wide shot that opened the scene
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::chats::study_night_laugh, .focus = { 0.5f, 0.4f }, .ignoreValidationErrors = true });
    // co_await narrate("Он смеётся. Негромко.", Point { 0.8452f, 0.1566f });

    page();
    music("night_code");   // the call is over: the study at night, the plaid at the door
    panel({ .rect = { 0, 0, 1, 0.2889f }, .bg = img::chats::plaid_door, .focus = { 0.5f, 0.5f } });
    // co_await narrate("В дверях кабинета Куня с пледом. Стоит. Смотрит на его спину.", Point { 0.875f, 0.1639f });
    co_await narrate("Он не видит.", Point { 0.0898f, 0.775f }, 0.15f);
    // manga reads right to left: she is on the right, the plaid she leaves is the left half after her
    panel({ .rect = { 0.5f, 0.2889f, 0.5f, 0.4611f }, .bg = img::chats::plaid_door, .focus = { 0.2922f, 0.45f }, .zoom = 1.6f });
    co_await narrate("Созвон кончился. Он так и сидит.", Point { 0.75f, 0.08f });
    // she leaves before the menu, in both branches; the plaid on the handle and her finger on the bell are drawn
    panel({ .rect = { 0, 0.2889f, 0.5f, 0.4611f }, .bg = img::chats::plaid_door_hanging, .focus = { 0.17f, 0.5f }, .zoom = 1.6f, .ignoreValidationErrors = true });
    // co_await narrate("Плед на ручку. Колокольчик она держит пальцем, чтоб не звякнул.", Point { 0.7245f, 0.2463f });
    // his thought on his own frame, not on hers (reader review full-w1-B)
    panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = img::chats::study_night, .focus = { 0.45f, 0.45f }, .zoom = 1.6f });
    // only the question: its two answers are the menu right under it, the thought listing them read as a menu item
    // itself (full-w8-B p. 42)
    co_await papik(Say { .text = "Ника. Что с Никой?", .kind = BubbleKind::THOUGHT, .at = Point { 0.42f, 0.45f }, .tailAt = Point { 0.66f, 0.62f } });   // left of him: on the right it sat on his head

    auto nika = co_await pick<meeting::chats::Nika>(L, ch3NikaOptions());

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::chats::study_laptop, .focus = { 0.5677f, 0.5898f }, .zoom = 1.219f });
    if (std::holds_alternative<meeting::chats::NikaStarted>(nika)) {
        // the boxes quote what the screen shows, his question too (reader review full-w3-B #15)
        co_await papik(Say { .text = "«Выбираю я». Конечно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.85f, 0.675f }, .width = 0.2f, .tailAt = Point { 0.8875f, 0.425f } });   // on his back, under his head: it lay on his ear and cheek (full-w6-B p. 42)
        // the chat stays on his laptop: plaid_door has no screen to draw it on
        screen(sc::chat("04:10", { { "Вы", "завтра ещё созвон?" }, { "nika_msk", "давай. фильм выбираю я. без права вето. ты тоже не спишь, да?" } }));   // her answer one card: three ran off the laptop screen
        // co_await narrate("Четыре утра. Она тоже не спит.", Point { 0.125f, 0.86f }, 0.22f);   // into the bottom left corner, under the candle: it lay on the keyboard and his left hand (w29b p. 88)   // a fixed width: the narrow English box ran out of the frame bottom (layout pass 1)
        // the wide shot, his back and the plaid behind it: the plaid alone was already shown before the menu
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::chats::plaid_door_hung, .focus = { 0.3011f, 0.5648f }, .zoom = 1.4859f });
        // co_await narrate("Плед на ручке. Он так и не обернулся.", Point { 0.325f, 0.175f });   // he never got up: whose warmth it is (full-w7-B p. 42)
    } else {
        // ✋ the player shuts the lid himself (kn::interact): the top edge of the screen down to the keyboard
        co_await interact(gesture::Drag { .zone = { 0.36f, 0.22f, 0.22f, 0.09f }, .along = { 0, 0.42f },
                                          .frames = { img::chats::study_laptop_half, img::chats::study_laptop_shut },
                                          .sound = "laptop_shut" },
                          "закрыть ноутбук");
        // co_await narrate("Он закрывает ноутбук. Не пишет.", Point { 0.6489f, 0.1196f });
        // he got up and takes her plaid off the handle: drawn, only the warmth is told
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::chats::plaid_door_take, .focus = { 0.3f, 0.5f }, .zoom = 1.2f });
        co_await papik(Say { .text = "Москва. Мимо. Дома лучше.", .kind = BubbleKind::THOUGHT, .at = Point { 0.6f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.36f, 0.2f } });
        co_await narrate("Тёплый ещё.", Point { 0.2f, 0.85f });
    }
    (void)ch2;
    co_return nika;
}

}   // namespace story

KN_SANDBOX(ch3_nika) {
    story::Ledger L;
    co_await story::ch3Nika(L, story::meeting::list::Result {});
}
