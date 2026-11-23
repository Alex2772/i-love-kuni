// 3.1 «Дзынь-дзынь-дзынь»: her phone buzzes without a stop over breakfast, the cup creeps across the table.
// ⭐ «Через плечо»: ask / peek (she sees him in the spoon) / leave it. The ■■■■ beat of chapter 3 is here.
#include "Common.h"
#include "Screens.h"
#include "story/images/Ch2.h"
#include "story/images/Ch3.h"

using namespace kn;
namespace sc = story::screens::ch2;

namespace story {

Scene<ch3::Peek> ch3Breakfast(Ledger& L) {
    music("daily");
    page();
    // the buzzing phone and his two thoughts on a page of their own, her «потом» and the name beat on the next: in one
    // page the 8-line cloud fit his small frame only as a column of 1–2 words (author 2026-11-22, EDITS #7, #36, w22 b)
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::ch3::phone_buzz_grey, .focus = { 0.5f, 0.5f } });
    screen(sc::chat("08:41", { { "pubert", "ну кошечка" } })); screenArea({ 0.1579f, 0.5198f, 0.4312f, 0.3543f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.79f, 0.56f });   // right: its first letter lay on her fingertips (w18 b)   // right of the phone: the big English «bzzz» lay on its screen (layout pass 3)
    co_await narrate("Утро. Её телефон не затыкается.", Point { 0.8463f, 0.1919f });
    co_await narrate("Чашка ползёт к краю стола. Сама. От вибрации.", Point { 0.12f, 0.3f }, 0.22f);   // left of the cup, on one level with «Утро»: in the middle its top stood higher and it read first (layout pass 1)
    // his thoughts on his own face, a frame as wide as the page: on her frame, with tails off its edge, they read as hers (full-w8-B p. 28)
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::ch3::papik_kitchen, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "Одиннадцать сообщений", .kind = BubbleKind::THOUGHT, .at = Point { 0.83f, 0.25f }, .width = 0.28f, .tailAt = Point { 0.66f, 0.3f } });   // right of his face (w22 b)
    co_await papik(Say { .text = "У меня столько за месяц не набирается. И половина от банка.", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.42f }, .width = 0.3f, .tailAt = Point { 0.36f, 0.35f } });   // left of his face, lower than the first (w22 b)

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch3::breakfast, .focus = { 0.62f, 0.5f }, .zoom = 1.4f });
    co_await kuni(Say { .text = "потом", .at = Point { 0.25f, 0.14f }, .tailAt = Point { 0.46f, 0.24f } });   // left of her face, a short tail to her cheek (w22 b)
    co_await narrate("Одной рукой печатает. Другой мажет ему тост.", Point { 0.17f, 0.62f }, 0.28f);   // on the left, under «потом» (w22 b)

    if (L.name.playing()) {
        // his reaction on his own face: on her frame «НЕ НАЗЫВАЙ МЕНЯ ТАК» read as hers (Story.ShoutStandsOnItsSpeaker)
        panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::ch3::breakfast, .focus = { 0.5718f, 0.3973f }, .zoom = 1.3f });
        co_await nameBeat(L, "тост, мой ■■■■. с маслом. не благодари.",
                          { .her = Point { 0.25f, 0.2f }, .reply = Point { 0.33f, 0.4f },   // the burst lower than «тост» (its cause), off the page edge (w17 b); «тост» a bit lower, off the cloud over the gutter (w18 b)
                            .answer = Point { 0.6f, 0.84f }, .answerTail = Point { 1.05f, 0.84f },   // she is on the frame to the right: by its border, a short tail (full-w5-B p. 27)
                            .face = PanelArgs { .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::ch3::papik_kitchen, .focus = { 0.36f, 0.3f } },   // the taller frame of the new page: at 0.28 his head left the crop (w22 b)   // his face to the right of the burst: it lay on his forehead (full-w11 b)
                            .shout = img::ch3::papik_kitchen_shout });
    } else {
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch3::breakfast, .focus = { 0.5f, 0.5f } });
    }

    page();
    // three two-strip pages in a row read monotone (full-w8 leftovers): this one is cut by a slanted gutter
    panel({ .rect = { 0, 0, 1, 0.55f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 0.7273f }, { 0, 1 } }, .bg = img::ch3::breakfast, .focus = { 0.5f, 0.45f } });
    sound("buzz");
    co_await sfx("дзынь", Point { 0.42f, 0.42f });   // by the phone in her hand (full-w5-B p. 28, both readers)
    // the wince is drawn: on the smiling frame the text and the face disagreed (reader review full-w1-B)
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .quad = { { 0, 0.25f }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::ch3::breakfast_wince, .focus = { 0.6f, 0.4f }, .zoom = 1.5f });
    co_await narrate("Она морщится.", Point { 0.2f, 0.4f });

    // who are all these people: he made a post that he has a girl (docs/characters/owner: the real author's story, never named here)
    page();
    // the reverse shot over her shoulder: the question and his answer on one frame (ch3/breakfast was on the two pages before)
    panel({ .rect = { 0, 0, 1, 0.58f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 0.7759f } }, .bg = img::ch3::breakfast_reverse, .focus = { 0.5f, 0.45f } });   // the gutter slants the other way than on the page before
    co_await kuni(Say { .text = "слушай, а кто мне вообще пишет?", .at = Point { 0.62f, 0.12f }, .width = 0.3f, .tailAt = Point { 0.76f, 0.3f } });   // by the back of her head on the right
    // two joined balloons left of him in the top frame: one 16-line column («дев-чо-нка») crossed the slanted gutter (w18 b)
    co_await papik(Say { .text = "мм. скажем так.", .at = Point { 0.12f, 0.2f }, .width = 0.2f, .tailAt = Point { 0.27f, 0.28f } });
    co_await papik(Say { .text = "я сделал пост, что у меня появилась девчонка.", .at = Point { 0.1f, 0.5f }, .join = true, .width = 0.19f, .noTail = true });   // narrower, off his face (w18 b)   // a column under-left of his head, not a strip over it (w17 b)   // across the island, above his face (FaceZoneTest): wider and higher, level with her question and left of it, read after it (layout pass 2)
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .quad = { { 0, 0 }, { 1, 0.2364f }, { 1, 1 }, { 0, 1 } }, .bg = img::ch3::phone_buzz_grey, .focus = { 0.5f, 0.5f } });
    co_await narrate("Пост разлетелся. Ей начали писать.", Point { 0.8f, 0.4f });
    co_await kuni(Say { .text = "…ты рассказал про меня. всем.", .at = Point { 0.72f, 0.8f }, .tailAt = Point { 1.05f, 0.8f } });   // by her hand: she is off the right edge

    auto peek = co_await pick<ch3::Peek>(L, {
        { .text = "«покажи, что они пишут»", .pick = ch3::PeekAsk {} },
        { .text = "(заглянуть через плечо)", .pick = ch3::PeekSpy {} },
        { .text = "(не лезть, есть тост)", .pick = ch3::PeekLeave {} },
    });

    page();
    if (std::holds_alternative<ch3::PeekAsk>(peek)) {
        // his request on his own side of the island, her promise on her back there; then her frame: «покажи» on her
        // frame had a tail off the top and read as nobody's (full-w8-B p. 31, both readers). The promise before «читай»:
        // her line by Kuni, ask_plot_coauthor_kuni 2026-11-14
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch3::breakfast_reverse, .focus = { 0.55f, 0.45f }, .zoom = 1.2f });
        co_await papik(Say { .text = "покажи, что они пишут", .at = Point { 0.38f, 0.15f }, .width = 0.3f, .tailAt = Point { 0.3f, 0.32f } });   // left, over his own head: side by side with hers the speakers were unclear (w22 b, reader 02 p. 46)   // by his face across the island
        co_await kuni(Say { .text = "смотри давай. только без истерик.", .at = Point { 0.52f, 0.47f }, .width = 0.28f, .tailAt = Point { 0.775f, 0.5125f } });   // right, by her hair, under his (w22 b)   // up: its bottom lay on the phone in her hand (w18 b)   // by the back of her head on the right, clearly under his line; off his chin (layout pass 1)
        // the bottom row split: her «читай», then his face taking it in (full-w8 leftovers: the third two-strip page running)
        panel({ .rect = { 0.4f, 0.5f, 0.6f, 0.5f }, .bg = img::ch3::breakfast, .focus = { 0.62f, 0.45f }, .zoom = 1.4f });
        co_await kuni(Say { .text = "всё. читай.", .at = Point { 0.3f, 0.15f }, .tailAt = Point { 0.5375f, 0.25f } });
        panel({ .rect = { 0, 0.5f, 0.4f, 0.5f }, .bg = img::ch3::papik_kitchen, .focus = { 0.5f, 0.4f } });
    } else if (std::holds_alternative<ch3::PeekSpy>(peek)) {
        panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::ch3::breakfast, .focus = { 0.6f, 0.4f }, .zoom = 1.6f });
        co_await narrate("Он тянет шею. Как бы случайно. Как бы за солью.", Point { 0.2916f, 0.1832f });
        panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::ch3::spoon, .focus = { 0.5f, 0.5f } });
        co_await narrate("Она ставит чайную ложку вертикально. Он в ней вверх ногами. Заглядывает.", Point { 0.8507f, 0.1654f });
        co_await kuni(Say { .text = "интересно?", .at = Point { 0.5606f, 0.067f }, .tailAt = Point { 0.575f, 0 } });
        co_await papik(Say { .text = "…прости", .at = Point { 0.272f, 0.3f }, .tailAt = Point { 0.4375f, 0.35f } });
        co_await kuni(Say { .text = "ничего. мне просто тоже теперь интересно, как это выглядит со стороны.", .at = Point { 0.225f, 0.7f }, .tailAt = Point { 0.25f, 0.3f } });
    } else {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch3::breakfast, .focus = { 0.45f, 0.45f }, .zoom = 1.3f });
        co_await narrate("Он ест тост. Тост вкусный. Он ест его очень внимательно.");
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch3::phone_buzz_grey, .focus = { 0.5f, 0.5f }, .zoom = 1.2f });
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
