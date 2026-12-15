// 3.5 «Мучная пятерня» 🔥 📚: she bakes, hugs him from behind «просто так» (she is short, so she hugs low): one hand on
// his belt, the other goes round his hip and lands flat on his backside; a
// courier at the door sees a white handprint on the black trousers. ⭐ «Пятерня»: step back / tease / stay.
// Chaste camera: the hug is shot from the front (no prints in the picture), the print is seen in the mirror.
#include "story/01_meeting/03_list/Common.h"
#include "story/01_meeting/05_chats/Images.h"

using namespace kn;

namespace story {

Scene<meeting::chats::Flour> ch3Flour(Ledger& L, const meeting::list::Result& ch2) {
    music("daily");
    page(Transition::FADE);   // time passes (w15: другой день)
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::chats::flour_kitchen, .focus = { 0.5f, 0.45f } });
    // co_await narrate("День. Куня печёт. Всё в муке.", Point { 0.833f, 0.167f }, 0.3f);
    if (ch2.kissedKuni()) co_await narrate("Макушка между ушами, куда он её целовал, белая. Она трогает её чаще обычного.", Point { 0.8f, 0.717f }, 0.34f);
    co_await narrate("Он заходит за водой. Она молча обнимает его сзади.", Point { 0.167f, 0.75f }, 0.3f);
    // the hug, the palm, and then their two lines on a frame with both of them: on the kitchen frame without him his
    // «…воды хотел» was read before the hug (reader review full-w3-B #5)
    panel({ .rect = { 0, 0.34f, 1, 0.25f }, .bg = img::chats::flour_hug, .focus = { 0.55f, 0.3f }, .zoom = 1.3f });
    // co_await narrate("Она ему по грудь. Обнимает пониже.", Point { 0.833f, 0.283f }, 0.28f);
    co_await kuni(Say { .text = "просто так", .at = Point { 0.85f, 0.25f }, .width = 0.25f, .tailAt = Point { 0.7f, 0.5125f } });
    // the palm is where the text says, behind him (reader review full-w1-B: in the front shot it was at his groin)
    panel({ .rect = { 0.45f, 0.59f, 0.55f, 0.41f }, .bg = img::chats::flour_hug_back, .focus = { 0.5f, 0.72f }, .zoom = 1.5f });
    L.apply(meeting::chats::FlouryPalm {});
    co_await narrate("Ладонь на поясе. Вторая за боком. Ниже. Ещё ниже.", Point { 0.5f, 0.225f }, 0.475f);   // wider, shorter: the long English box ran down onto «Вся пятерня» (w28b2 p. 92)
    // co_await narrate("Вся пятерня.", Point { 0.175f, 0.85f }, 0.36f);   // up and left: its corner touched the floury fingers (w33b p. 93)   // up on his trousers: lower it lay on the fingertips of the print it talks about (w28b2 p. 92)   // on his trousers left of the palm: on the right it lay on her glove (w26b p. 90)
    // their two lines on the frame of their faces, then «Она не замечает. Он тоже.» as the last beat on his chest: three boxes round
    // the palm crowded it, in English they touched (w26b p. 90); over their heads there is room for one box only
    // the whole height of the art: at zoom 1.9 her face filled the panel and no spot by it was free (w27b p. 91); here the
    // ceiling over them takes his line, her shoulder under her face takes hers, left of the first one's right edge
    panel({ .rect = { 0, 0.59f, 0.45f, 0.41f }, .bg = img::chats::flour_hug, .focus = { 0.62f, 0.5f } });
    co_await papik(Say { .text = "…воды хотел", .at = Point { 0.725f, 0.1f }, .width = 0.44f, .tailAt = Point { 0.3125f, 0.2125f } });   // under the beams, right of his head
    co_await kuni(Say { .text = "стакан там", .at = Point { 0.7175f, 0.65f }, .width = 0.425f, .tailAt = Point { 0.64f, 0.45f } });   // under her chin, left of the right edge of his line: on her shoulder at 0.78 it stuck out past it (passed zone, w28b2 p. 92)
    co_await narrate("Она не замечает. Он тоже.", Point { 0.225f, 0.875f }, 0.44f);   // on his chest, the last box: the eye leaves at the bottom left

    page();
    sound("doorbell");
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::chats::courier_flour, .focus = { 0.5f, 0.45f } });
    co_await sfx("дзынь-дон!", Point { 0.5f, 0.15f });
    co_await narrate("Курьер. Он идёт открывать. В чёрных брюках.", Point { 0.85f, 0.4f });
    // the courier's glance goes with the close-up of the trousers, so it is read after the doorbell, not beside it
    // he is in the frame with the parcel (reader review full-w3-B #6: he was never drawn), his own frame without the
    // courier: on the three-person handoff the courier stood on the stairs, not in the doorway (author 2026-11-14)
    panel({ .rect = { 0, 0.4f, 1, 0.3f }, .bg = img::chats::parcel_turn, .focus = { 0.5f, 0.35f } });
    // co_await narrate("Он берёт посылку, разворачивается поставить её на тумбу.", Point { 0.15f, 0.22f }, 0.28f);
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::chats::courier_empty, .focus = { 0.5f, 0.4f }, .zoom = 1.5f });   // the courier, his hands empty now, and Kuni behind
    // co_await narrate("Курьер, совсем молодой парень, смотрит ему на брюки. Потом на него. Потом за его плечо, на Куню у него за спиной. Вся в муке. Невинное лицо.", Point { 0.78f, 0.45f }, 0.4f);
    co_await courier(Say { .text = "…хорошего дня", .at = Point { 0.66f, 0.4f }, .width = 0.2f, .tailAt = Point { 0.52f, 0.6f } });   // right of him over the doorway, the tail left-down to him: above Kuni it read as hers (w18 b, both readers)   // low by him, after the box about his look (full-w7-B p. 46)

    page();
    sound("door_close");
    // a grid, not two strips (full-w8 leftovers): the mirror, the print close, his anger, her «?»
    panel({ .rect = { 0.45f, 0, 0.55f, 0.5f }, .bg = img::chats::mirror_butt, .focus = { 0.5f, 0.5f } });
    panel({ .rect = { 0, 0, 0.45f, 0.5f }, .bg = img::chats::mirror_butt_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f });
    panel({ .rect = { 0.45f, 0.5f, 0.55f, 0.5f }, .bg = img::chats::mirror_butt_vein, .focus = { 0.5f, 0.35f }, .zoom = 1.6f });   // the anger vein at his head (full-w8 leftovers)
    co_await papik(Say { .text = "Куня", .kind = BubbleKind::SHOUT, .at = Point { 0.33f, 0.3f }, .width = 0.3f, .tailAt = Point { 0.4375f, 0.4875f } });   // smaller, up-left: the huge burst filled his back, the anger vein stays clear (w22 b, reader 02 p. 70)   // to him in the mirror: up to his head off the top; its tail went left, to Kuni's frame (w18 b)
    panel({ .rect = { 0, 0.5f, 0.45f, 0.5f }, .bg = img::chats::flour_kitchen, .focus = { 0.57f, 0.4f } });
    co_await kuni(Say { .text = "?", .at = Point { 0.85f, 0.06f }, .tailAt = Point { 0.6f, 0.2f } });   // over her head
    // her answer to his jealousy of the chats (ch3Jealous): the palm was a mark (the ladder, step 3: «метка»); cut to fit the narrow strip, «чисто территориальное» stays in her diary
    co_await kuni(Say { .text = "чтобы курьеры не пялились. я тебя пометила~", .at = Point { 0.225f, 0.7139f }, .width = 0.5f, .tailAt = Point { 0.4375f, 0.4625f } });

    const auto blocked = KN_WHY(L.bonds.papikPerceivesKuniAsDaughter >= Thresholds::stayBlockedDaughter);
    if (blocked) {
        co_await papik.think("Спросить про вторую руку? Да ну. Я до сих пор вижу в ней ребёнка. …иди спать, киса.");
    }
    auto flour = co_await pick<meeting::chats::Flour>(L, {
        { .text = "«…иди стирай»", .pick = meeting::chats::FlourBack {} },
        { .text = "(взять щепоть муки, поставить ей точку на нос)", .pick = meeting::chats::FlourTease {} },
        { .text = "«а вторая рука где была?»", .pick = meeting::chats::FlourStay {}, .visible = !blocked, .crossedOut = true },   // blocked: struck through, the road he closed (docs/MECHANICS.md §2)
    });

    page();
    if (std::holds_alternative<meeting::chats::FlourBack>(flour)) {
        // two tall columns, not the two strips of the page before (full-w8 leftovers)
        panel({ .rect = { 0.45f, 0, 0.55f, 1 }, .bg = img::chats::mirror_butt, .focus = { 0.5f, 0.5f } });
        co_await papik(Say { .text = "…иди стирай", .at = Point { 0.5f, 0.06f }, .tailAt = Point { 0.5f, 0.2f } });   // over his head in the mirror
        // her answer on her own face in the kitchen: off the mirror frame both tails went out of it (full-w6-B p. 48)
        panel({ .rect = { 0, 0, 0.45f, 1 }, .bg = img::chats::flour_kitchen, .focus = { 0.57f, 0.5f } });
        co_await kuni(Say { .text = "так это ты будешь стирать", .at = Point { 0.5f, 0.12f }, .width = 0.7f, .tailAt = Point { 0.55f, 0.3f } });
        co_await narrate("Он идёт стирать.", Point { 0.5f, 0.92f });
    } else if (std::holds_alternative<meeting::chats::FlourTease>(flour)) {
        // the dot and the palm before the war: the first panel was already the war (reader review full-w2-B #3)
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::chats::flour_dot, .focus = { 0.5f, 0.45f } });
        // co_await narrate("Он берёт щепоть муки и ставит ей точку на нос.", Point { 0.8579f, 0.146f });
        co_await narrate("Она, не моргнув, прикладывает ему всю ладонь к щеке.", Point { 0.15f, 0.85f });
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::chats::flour_war, .focus = { 0.5f, 0.5f }, .zoom = 1.1f });
        co_await sfx("ПУФ", Point { 0.375f, 0.425f });
        co_await narrate("Мучная война. Кот эвакуируется под стол. Потом из дома.", Point { 0.859f, 0.8011f });
        co_await narrate("Он смеётся. Давно так не смеялся.", Point { 0.15f, 0.725f });
    } else {
        panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::chats::flour_kitchen, .focus = { 0.5f, 0.5f }, .zoom = 1.3f });
        co_await papik(Say { .text = "а вторая рука где была?", .at = Point { 0.8401f, 0.1341f }, .tailAt = Point { 0.84f, -0.05f } });   // she looks at him: off the bottom
        panel({ .rect = { 0, 0.4f, 1, 0.3f }, .bg = img::chats::blush_day, .focus = { 0.5f, 0.6f } });
        co_await narrate("Куня смотрит на свои ладони. Сначала на левую. Потом на правую.", Point { 0.854f, 0.3419f });
        co_await narrate("Краснеет. Впервые за всё время сознательно.", Point { 0.1366f, 0.251f });
        panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::chats::blush_day, .focus = { 0.4928f, 0.2763f }, .zoom = 1.8f });
        co_await kuni(Say { .text = "…на спине", .at = Point { 0.5924f, 0.1354f }, .tailAt = Point { 0.513f, 0.5642f } });
        co_await narrate("Уши прижаты. Хвост спрятан за ноги.", Point { 0.15f, 0.8f });
    }
    co_return flour;
}

}   // namespace story

KN_SANDBOX(ch3_flour) {
    story::Ledger L;
    const auto ch2 = co_await story::sandboxCh2Route(L);
    co_await story::ch3Flour(L, ch2);
}
// Kuni was here 😸
