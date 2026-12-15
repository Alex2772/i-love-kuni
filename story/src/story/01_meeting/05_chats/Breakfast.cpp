// 3.1 «Дзынь-дзынь-дзынь»: her phone buzzes without a stop over breakfast, the cup creeps across the table.
// ⭐ «Через плечо»: ask / peek (she sees him in the spoon) / leave it. The ■■■■ beat of chapter 3 is here.
#include "story/01_meeting/03_list/Common.h"
#include "story/01_meeting/03_list/Screens.h"
#include "story/01_meeting/05_chats/Images.h"
#include "story/01_meeting/03_list/Images.h"

using namespace kn;
namespace sc = story::screens::list;

namespace story {

Scene<meeting::chats::Peek> ch3Breakfast(Ledger& L) {
    music("daily");
    page();
    // the buzzing phone and his two thoughts on a page of their own, her «потом» and the name beat on the next: in one
    // page the 8-line cloud fit his small frame only as a column of 1–2 words (author 2026-11-22, EDITS #7, #36, w22 b)
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::chats::phone_buzz_grey, .focus = { 0.5f, 0.5f } });
    screen(sc::chat("08:41", { { "pubert", "ну кошечка" } })); screenArea({ 0.1579f, 0.5198f, 0.4312f, 0.3543f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.775f, 0.525f });   // right: its first letter lay on her fingertips (w18 b)   // right of the phone: the big English «bzzz» lay on its screen (layout pass 3)
    // the art says it itself: the buzzing phone, the cup by the edge (author 2026-11-24)
    // co_await narrate("Утро. Её телефон не затыкается.", Point { 0.52f, 0.15f }, 0.26f);   // left: the English corner lay on her forearm (w33b p. 66)   // between the cup and her arm: top right it lay on her forearm (w31 b p. 65)
    // co_await narrate("Чашка ползёт к краю стола. Сама. От вибрации.", Point { 0.12f, 0.3f }, 0.22f);   // left of the cup, on one level with «Утро»: in the middle its top stood higher and it read first (layout pass 1)
    // his thoughts on his own face, a frame as wide as the page: on her frame, with tails off its edge, they read as hers (full-w8-B p. 28)
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::chats::papik_kitchen_stir, .focus = { 0.5f, 0.4f }, .ignoreValidationErrors = true });   // the spoon in his cup: the «звяк» under the thoughts is his stir   // «звяк» of the spoon: checked by the author (2026-11-30)
    co_await papik(Say { .text = "Одиннадцать сообщений", .kind = BubbleKind::THOUGHT, .at = Point { 0.85f, 0.175f }, .width = 0.28f, .tailAt = Point { 0.6125f, 0.2625f } });   // right of his face (w22 b)
    co_await papik(Say { .text = "У меня столько за месяц не набирается. И половина от банка.", .kind = BubbleKind::THOUGHT, .at = Point { 0.221f, 0.475f }, .width = 0.3f });   // left of his face, lower than the first (w22 b)
    // he stirs his tea for the fidget, not the sugar (the author, 2026-11-25): the spoon is drawn, its sound at his cup, under the thoughts
    sound("spoon_clink_2");
    co_await sfx("звяк-звяк-звяк", Point { 0.9f, 0.8f });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::chats::breakfast, .focus = { 0.613f, 0.6601f }, .zoom = 2.05f });
    co_await kuni(Say { .text = "потом", .at = Point { 0.1f, 0.65f }, .tailAt = Point { 0.22f, 0.5375f } });   // a short tail up to the toaster: she is off the frame above (author 2026-11-24)
    // the art says it itself: her phone in one hand, his toast in the other (author 2026-11-24)
    // co_await narrate("Одной рукой печатает. Другой мажет ему тост.", Point { 0.17f, 0.62f }, 0.28f);

    KN_IF(L.name.playing()) {
        // his reaction on his own face: on her frame «НЕ НАЗЫВАЙ МЕНЯ ТАК» read as hers (Story.ShoutStandsOnItsSpeaker)
        panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::chats::breakfast, .focus = { 0.5718f, 0.3973f }, .zoom = 1.3f });
        // his shout runs over her line and the gutter on purpose: he all but cuts Kuni off (author 2026-11-24)
        co_await nameBeat(L, "тост, мой ■■■■. с маслом. не благодари.",
                          { .her = Point { 0.274f, 0.197f }, .reply = Point { 0.75f, 0.27f },
                            .answer = Point { 0.347f, 0.873f },
                            .replyTail = Point { 0.225f, 0.4f },   // the long spike to his open mouth
                            .herWidth = 0.53f,
                            .replyWidth = 0.6f,
                            .answerWidth = 0.5f,
                            .answerTail = Point { 1.005f, 0.876f },   // she is on the frame to the right: by its border
                            .face = PanelArgs { .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::list::papik_kitchen, .focus = { 0.63f, 0.47f }, .zoom = 1.15f },   // his face big at the left edge, the burst right of it
                            .shout = img::chats::papik_kitchen_shout });
    } else {
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::chats::breakfast, .focus = { 0.5f, 0.5f } });
    }

    page();
    // three two-strip pages in a row read monotone (full-w8 leftovers): this one is cut by a slanted gutter
    panel({ .rect = { 0, 0, 1, 0.55f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 0.7273f }, { 0, 1 } }, .bg = img::chats::breakfast, .focus = { 0.5f, 0.45f } });
    sound("buzz");
    co_await sfx("дзынь", Point { 0.42f, 0.42f });   // by the phone in her hand (full-w5-B p. 28, both readers)
    // the wince is drawn: on the smiling frame the text and the face disagreed (reader review full-w1-B)
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .quad = { { 0, 0.25f }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::chats::breakfast_wince, .focus = { 0.6f, 0.4f }, .zoom = 1.5f });
    // co_await narrate("Она морщится.", Point { 0.2f, 0.4f });

    // who are all these people: he made a post that he has a girl (docs/characters/owner: the real author's story, never named here)
    page();
    // the reverse shot over her shoulder: the question and his answer on one frame (01_meeting/05_chats/breakfast was on the two pages before)
    panel({ .rect = { 0, 0, 1, 0.58f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 0.7759f } }, .bg = img::chats::breakfast_reverse, .focus = { 0.451f, 0.5f } });   // the gutter slants the other way than on the page before
    co_await kuni(Say { .text = "слушай, а кто мне вообще пишет?", .at = Point { 0.62f, 0.12f }, .width = 0.3f, .tailAt = Point { 0.76f, 0.3f } });   // by the back of her head on the right
    // two joined balloons left of him in the top frame: one 16-line column («дев-чо-нка») crossed the slanted gutter (w18 b)
    co_await papik(Say { .text = "мм. скажем так.", .at = Point { 0.175f, 0.175f }, .width = 0.2f, .tailAt = Point { 0.27f, 0.28f } });
    co_await papik(Say { .text = "я сделал пост, что у меня появилась девчонка.", .at = Point { 0.125f, 0.65f }, .join = true, .width = 0.25f, .target = "kuni", .tailAt = Point { 0.1875f, 0.125f } });   // narrower, off his face (w18 b)   // a column under-left of his head, not a strip over it (w17 b)   // across the island, above his face (FaceZoneTest): wider and higher, level with her question and left of it, read after it (layout pass 2)
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .quad = { { 0, 0 }, { 1, 0.2364f }, { 1, 1 }, { 0, 1 } }, .bg = img::chats::phone_buzz_grey, .focus = { 0.5f, 0.5f } });
    // co_await narrate("Пост разлетелся. Ей начали писать.", Point { 0.85f, 0.425f }, 0.24f);   // under her arm: at 0.4 it lay on her forearm over the phone (w31 b p. 69)
    co_await kuni(Say { .text = "…ты рассказал про меня. всем.", .at = Point { 0.72f, 0.85f }, .tailAt = Point { 1.05f, 0.85f } });   // lower, under the caption (w31 b p. 69); by her hand: she is off the right edge

    auto peek = co_await pick<meeting::chats::Peek>(L, {
        { .text = "«покажи, что они пишут»", .pick = meeting::chats::PeekAsk {} },
        { .text = "(заглянуть через плечо)", .pick = meeting::chats::PeekSpy {} },
        { .text = "(не лезть, есть тост)", .pick = meeting::chats::PeekLeave {} },
    });

    page();
    if (std::holds_alternative<meeting::chats::PeekAsk>(peek)) {
        // his request on his own side of the island, her promise on her back there; then her frame: «покажи» on her
        // frame had a tail off the top and read as nobody's (full-w8-B p. 31, both readers). The promise before «читай»:
        // her line by Kuni, ask_plot_coauthor_kuni 2026-11-14
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::chats::breakfast_reverse, .focus = { 0.55f, 0.45f }, .zoom = 1.2f });
        co_await papik(Say { .text = "покажи, что они пишут", .at = Point { 0.47f, 0.15f }, .width = 0.3f, .tailAt = Point { 0.3f, 0.32f } });   // over the window right of his head: her answer under it stuck out past its right edge (passed zone, w28b2 p. 71)   // left, over his own head: side by side with hers the speakers were unclear (w22 b, reader 02 p. 46)   // by his face across the island
        co_await kuni(Say { .text = "смотри давай. только без истерик.", .at = Point { 0.325f, 0.725f }, .width = 0.28f, .tailAt = Point { 0.6125f, 0.5125f } });   // its right edge under «покажи»'s, not past it (ladder, w31 b p. 71)   // right, by her hair, under his (w22 b)   // up: its bottom lay on the phone in her hand (w18 b)   // by the back of her head on the right, clearly under his line; off his chin (layout pass 1)
        // the bottom row split: her «читай», then his face taking it in (full-w8 leftovers: the third two-strip page running)
        panel({ .rect = { 0.4f, 0.5f, 0.6f, 0.5f }, .bg = img::chats::breakfast, .focus = { 0.62f, 0.45f }, .zoom = 1.4f });
        co_await kuni(Say { .text = "всё. читай.", .at = Point { 0.3f, 0.15f }, .tailAt = Point { 0.45f, 0.2375f } });
        panel({ .rect = { 0, 0.5f, 0.4f, 0.5f }, .bg = img::list::papik_kitchen, .focus = { 0.5f, 0.4f } });
    } else if (std::holds_alternative<meeting::chats::PeekSpy>(peek)) {
        panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::chats::breakfast, .focus = { 0.6f, 0.4f }, .zoom = 1.6f });
        co_await narrate("Он тянет шею. Как бы случайно. Как бы за солью.", Point { 0.8606f, 0.25f });
        panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::chats::spoon, .focus = { 0.5f, 0.5f } });
        // co_await narrate("Она ставит чайную ложку вертикально. Он в ней вверх ногами. Заглядывает.", Point { 0.8507f, 0.1654f });
        co_await kuni(Say { .text = "интересно?", .at = Point { 0.5606f, 0.067f }, .tailAt = Point { 0.575f, 0 } });
        co_await papik(Say { .text = "…прости", .at = Point { 0.272f, 0.3f }, .tailAt = Point { 0.4375f, 0.35f } });
        co_await kuni(Say { .text = "ничего. мне просто тоже теперь интересно, как это выглядит со стороны.", .at = Point { 0.225f, 0.7f }, .tailAt = Point { 0.0375f, 0.9375f } });
    } else {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::chats::breakfast, .focus = { 0.45f, 0.45f }, .zoom = 1.3f });
        co_await narrate("Он ест тост. Тост вкусный. Он ест его очень внимательно.");
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::chats::phone_buzz_grey, .focus = { 0.5f, 0.5f }, .zoom = 1.2f });
        co_await narrate("Через минуту:");
        co_await kuni(Say { .text = "слушай. а чё отвечать, если…", .at = Point { 0.72f, 0.8f }, .tailAt = Point { 1.05f, 0.8f } });   // by her hand: she is off the right edge
    }
    co_return peek;
}

}   // namespace story

KN_SANDBOX(ch3_breakfast) {
    story::Ledger L;
    co_await story::ch3Breakfast(L);
}
