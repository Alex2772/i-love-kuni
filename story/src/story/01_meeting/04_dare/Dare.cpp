// 2.6 «Правда или действие» 🔥 🪄 📚: the deck from the drawer. The catch: the Truth card doesn't let the one who
// HOLDS it lie, not the one who is asked. His dare «поцелуй любого», then Kuni proposes with Varya's ring.
#include "story/01_meeting/03_list/Common.h"
#include "story/01_meeting/04_dare/Images.h"

using namespace kn;

namespace story {

namespace {

/// Round 3: Kuni's dare «сделай предложение любому». His answer is not a choice, it follows his dare.
Scene<> proposal(const meeting::dare::Dare& dare) {
    page();
    // her hand with the card: the deck still life was the frame of the two pages before
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::dare::card_kuni, .focus = { 0.5f, 0.35f } });   // higher: the card lower, the fire over it free for her lines (w28b2 p. 40)
    // co_await narrate("Куня тянет «Действие». Читает по слогам.", Point { 0.85f, 0.25f }, 0.3f);   // over her sleeve
    co_await kuni(Say { .text = "«сде-лай пред-ло-же-ние лю-бо-му»…", .at = Point { 0.525f, 0.275f }, .width = 0.3f, .tailAt = Point { 0.775f, 0.0875f } });   // over the card on the fire, the tail over its corner to her arm: lower left the oval and its tail lay on the card it reads (w28b2 p. 40)   // wider, 3 lines: the 4-line RU oval stood apart from its joined answer (w18 b)   // to her hand on the card: her face is off the top right
    co_await kuni(Say { .text = "а чё это вообще?", .at = Point { 0.225f, 0.7f }, .join = true, .width = 0.2f, .tailAt = Point { 0.45f, 0.275f } });   // joined under the first, left of the card (w28b2 p. 40); one tail, the first's: two read as two voices (w36 b p. 40)   // under the first, to her arm   // closer under the first: the join fell apart (w18 b)
    panel({ .rect = { 0, 0.3f, 1, 0.3f }, .bg = img::dare::group, .focus = { 0.598f, 0.3849f }, .zoom = 1.7496f });   // all four: Varya explains on her own face; wider and higher, room over the heads for two columns (w22 b)
    co_await varya(Say { .text = "ну это когда встаёшь на одно колено, даёшь кольцо", .at = Point { 0.79f, 0.11f }, .width = 0.4f, .tailAt = Point { 0.86f, 0.5f } });   // a column, not a flat strip (w22 b, reader 02 p. 34)   // over her own head (read first, right to left): one long box between the heads lay on Barsuk's eyes and its tail crossed his face (FaceZoneTest)
    co_await varya(Say { .text = "и спрашиваешь: «выйдешь за меня?»", .at = Point { 0.6f, 0.7f }, .join = true, .width = 0.3f, .target = "barsuk", .tailAt = Point { 0.7875f, 0.1125f } });   // both wider and higher, fewer lines: their bottoms lay on Barsuk's hair (w29b p. 40)   // a column between the heads (w22 b)
    co_await kuni(Say { .text = "а. поняла.", .at = Point { 0.0907f, 0.75f }, .width = 0.175f, .tailAt = Point { 0.225f, 0.7375f } });   // to her chin in the wider crop (w22 b)
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::dare::kneel_on_knee, .focus = { 0.5471f, 0.4033f }, .zoom = 1.1041f });
    co_await narrate("Снимает с Вари обручальное кольцо. Варя не успевает пикнуть.", Point { 0.834f, 0.2f }, 0.325f);
    // co_await narrate("Потом встаёт на одно колено. Перед ним.", Point { 0.11f, 0.2f }, 0.22f);   // top left, left of the first caption (read after it): on his body it hid the action of the frame (w28 b p. 40)

    // the key beat gets a page of its own: the whole room frozen, then his face, big and silent (full-w7-B p. 22, both
    // readers: on a third of a page his reaction was missed)
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::dare::group_silent, .focus = { 0.5f, 0.5f } });
    co_await kuni(Say { .text = "выйдешь за меня?", .at = Point { 0.75f, 0.1f }, .tailAt = Point { 0.6f, 0.2875f } });   // over her own head, not Barsuk's
    // co_await narrate("Все замолкают.", Point { 0.5f, 0.93f }, 0.45f);   // after her question, on the rug under them, off the faces
    co_await sfx("шлёп", Point { 0.7f, 0.9137f });   // in: the English «thwap» ran off the page right (layout pass 3); the slice off Barsuk's pizza: the only sound in the room
    // his answer is a drawn silence: focus lines, sweat, blush and a speechless «…» (full-w8-B pp. 22–23, both readers saw
    // no reaction from him to «выйдешь за меня?»)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::dare::proposal_face_shock, .focus = { 0.55f, 0.42f }, .zoom = 1.1f });
    co_await papik(Say { .text = "…", .at = Point { 0.1f, 0.175f }, .tailAt = Point { 0.2125f, 0.25f } });   // left of his face, on the focus lines

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::dare::kneel_on_knee, .focus = { 0.3988f, 0.4624f }, .zoom = 1.3f });
    // Papik speaks first from the left, so her lines go under his in the middle column, by her head: on her side at the
    // right they stood right of his and were read before them (Story.NoBoxRightOfOrAboveAnEarlierOne)
    // in this taller crop his head is at (0.12, 0.42), hers at (0.56, 0.38): tails to the heads
    constexpr Point HIS_HEAD { 0.12f, 0.42f };
    constexpr Point HER_HEAD { 0.56f, 0.38f };
    if (std::holds_alternative<meeting::dare::DareKuni>(dare)) {
        co_await papik(Say { .text = "…давай сначала доедим пиццу", .at = Point { 0.3f, 0.1f }, .width = 0.42f, .tailAt = HIS_HEAD });
        co_await kuni(Say { .text = "это не «нет»", .at = Point { 0.4f, 0.27f }, .width = 0.24f, .tailAt = HER_HEAD });
        co_await papik(Say { .text = "это «давай доедим пиццу»", .at = Point { 0.3f, 0.7f }, .tailAt = HIS_HEAD });
    } else if (std::holds_alternative<meeting::dare::DareVarya>(dare)) {
        // each line on its speaker's side: he is on the left, she on the right
        co_await papik(Say { .text = "ты чё. это ж Варино.", .at = Point { 0.32f, 0.11f }, .width = 0.3f, .tailAt = HIS_HEAD });   // a column, not a strip (w22 b, reader 02 p. 36)
        co_await kuni(Say { .text = "я знаю. я ж не дура. я на время.", .at = Point { 0.32f, 0.36f }, .width = 0.26f, .tailAt = HER_HEAD });   // under his and not right of his right edge: it stuck out past it, a staircase (w29b p. 42)   // apart from his: the two clouds overlapped (w17 b)
    } else if (std::holds_alternative<meeting::dare::DareRefuse>(dare)) {
        // co_await narrate("Он молчит. Долго.", Point { 0.733f, 0.083f });
        co_await kuni(Say { .text = "…шучу~", .at = Point { 0.5f, 0.1f }, .tailAt = HER_HEAD });   // on her side: he is on the left (FaceZoneTest SIDE)
        co_await kuni(Say { .text = "наверное.", .at = Point { 0.5f, 0.19f }, .join = true, .noTail = true });   // one breath with «…шучу~»: two tails from one mouth (layout pass 1)
    } else {
        co_await papik(Say { .text = "кот против", .at = Point { 0.28f, 0.12f }, .width = 0.3f, .tailAt = HIS_HEAD });
        co_await kuni(Say { .text = "кот не голосует~", .at = Point { 0.38f, 0.31f }, .width = 0.24f, .tailAt = HER_HEAD });
    }
    // the ring in her hand on the right, Varya herself on the left: on the ring frame her line sat on his body
    // (reader review full-w2-B #8)
    panel({ .rect = { 0.4f, 0.55f, 0.6f, 0.45f }, .bg = img::dare::kneel_on_knee, .focus = { 0.62f, 0.38f }, .zoom = 1.5f });
    co_await narrate("Кольцо она отдаёт не сразу.", Point { 0.25f, 0.85f }, 0.45f);   // under their faces (FaceZoneTest); a column in the corner, not a strip over half the page (layout pass 1)
    panel({ .rect = { 0, 0.55f, 0.4f, 0.45f }, .bg = img::dare::group_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f });
    co_await varya(Say { .text = "потом своё купишь. с него.", .at = Point { 0.5f, 0.89f }, .width = 0.72f, .tailAt = Point { 0.5f, 0.61f } });   // narrower: a strip across her frame (w22 b, reader 02 p. 36)
}

}   // namespace

Scene<> ch2DareProposal(const meeting::dare::Dare& dare) { return proposal(dare); }

std::vector<Option<meeting::dare::Dare>> ch2DareOptions() {
    return {
        { .text = "Варю. В щёку", .pick = meeting::dare::DareVarya {} },
        { .text = "Куню. В макушку", .pick = meeting::dare::DareKuni {} },
        { .text = "Кота", .pick = meeting::dare::DareCat {} },
        { .text = "(отказаться)", .pick = meeting::dare::DareRefuse {} },
    };
}

Scene<meeting::dare::Dare> ch2Dare(Ledger& L) {
    music("daily");
    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.5f }, .bg = img::dare::deck, .focus = { 0.5f, 0.5f } });
    co_await narrate("Варя ищет штопор. Находит колоду.", Point { 1.0563f, 0.1559f });
    co_await narrate("«Правда или действие». Старинная, золотой обрез. Видимо, всегда тут лежала.", Point { 0.525f, 0.85f }, 0.95f);   // off «играем» under the seam (layout pass 2)
    panel({ .rect = { 0, 0, 0.5f, 0.5f }, .bg = img::dare::deck, .focus = { 0.6389f, 0.5f } });   // the deck lower: room over it for the caption about its back (w28b2 p. 34)   // as tall as the deck frame: its two long captions did not fit in 0.25 (w17 b)
    co_await narrate("На обороте мелко, золотом: «Держащий Правду не лжёт». Никто не читает.", Point { 0.7f, 0.2f }, 0.7f);   // a strip over the deck: on it the box covered the deck it is about (w28b2 p. 34)   // inside its frame, under «Правда или действие»: over the top it read before «Варя ищет штопор» (w17 b)
    // we laugh at our own plot first: a human reader stumbles over an antique deck for a party game (author)
    co_await narrate("И никого не смутила игра «Правда или действие» на старинных картах в золоте.", Point { 0.7f, 0.595f }, 0.65f);   // a column left of and under «На обороте», not a strip over the deck (w17 b)

    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::dare::group, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });   // the box order here: checked by the author (2026-11-30)   // flush under the deck row: a gap left a white strip (full-w7-B p. 18)
    music("fireplace");
    // co_await narrate("Ковёр у камина. Коробки из-под пиццы. Кот на каминной полке, как судья.", Point { 0.875f, 0.125f });
    // «играем» and the question on Varya's own head: off the deck frame the voice was nobody's, and the question's tail
    // ended between her and Barsuk (full-w6-B p. 18, both readers)
    // she calls the game before he draws: with the caption first, four readers of four read the draw before «играем»
    co_await varya(Say { .text = "о-о-о. играем.", .at = Point { 0.4f, -0.0753f }, .width = 0.175f, .tailAt = Point { 0.825f, 0.325f } });   // a tail down to her head right of the caption: tailless it belonged to nobody (w28 b p. 34)
    co_await narrate("Барсук тянет «Правду».", Point { 0.83f, 0.1015f }, 0.28f);   // under «играем», above the question: a column on the right (passed zone)
    // both readers gave the question to Barsuk (full-w7-B p. 18): its own cloud right over Varya, the tail down to her
    co_await varya(Say { .text = "ты скучал по пятницам?", .at = Point { 0.83f, 0.775f }, .width = 0.2f, .tailAt = Point { 0.875f, 0.5f } });   // on her chest under her face: his answer goes up by his beard without crossing it (w17 b)   // wider and shorter: clearly under the caption, off her head (layout pass 2)
    // the tail goes up to his own beard, not to the couple on the left (reader review full-w2-B #6)
    co_await barsuk(Say { .text = "не-е. вообще нет. я…", .at = Point { 0.475f, 0.85f }, .width = 0.2f, .tailAt = Point { 0.65f, 0.4875f } });   // near his mouth, a short tail (w17 b)

    page();
    // the truth round on a page of its own, the dare on the next (author 2026-11-22, EDITS #6: «разбей»): on one page
    // «поцелуй любого» could only be a strip between the faces
    // Barsuk's frame: «…да, бля» over his head, the caption left of it; «я не это хотел сказать» gets a close frame of
    // its own on the left: under the caption in one frame it stood right of it and read first (EDITS #39, w22 b)
    // group_grenade: the card the caption talks about is in his raised hand, over the caption (w27 b p. 35: on `group` he had none)
    panel({ .rect = { 0.42f, 0, 0.58f, 0.36f }, .bg = img::dare::group_grenade, .focus = { 0.72f, 0.4f }, .zoom = 1.65f });   // art density (w22 b)
    co_await barsuk(Say { .text = "…да, бля", .at = Point { 0.7f, 0.12f }, .tailAt = Point { 0.4875f, 0.375f } });   // right over his own head, read first (layout pass 2)
    // co_await narrate("Все ржут. Барсук смотрит на карту в руке как на гранату.", Point { 0.32f, 0.8f }, 0.6f);   // at the bottom on his knees, left of and under «…да, бля»: up top it lay on his face (w22 b)
    panel({ .rect = { 0, 0, 0.42f, 0.36f }, .bg = img::dare::group_grenade, .focus = { 0.67f, 0.45f }, .zoom = 2.2f });   // art density (w22 b)
    co_await barsuk(Say { .text = "я не это хотел сказать", .at = Point { 0.3f, 0.82f }, .width = 0.5f, .tailAt = Point { 0.4625f, 0.5f } });   // under his beard in his close frame (w22 b)
    // his thought on his own face, a strip of the room: on Barsuk's frame its circles led to Kuni (reader review full-w2-B #7)
    panel({ .rect = { 0, 0.36f, 1, 0.28f }, .bg = img::dare::group, .focus = { 0.3f, 0.42f }, .zoom = 1.9f });   // art density (w22 b)
    co_await papik(Say { .text = "…а сказал это", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.3f }, .width = 0.24f, .tailAt = Point { 0.44f, 0.4f } });   // on the mantel, left of his face (w22 b)

    // he values this friendship and says so to both of them: the payoff is on the balcony in ch7 (Balcony.cpp)
    panel({ .rect = { 0, 0.64f, 1, 0.36f }, .bg = img::dare::group_hug, .focus = { 0.5f, 0.38f } });   // headroom over the three heads for his two lines (w27 b)
    // the two lines side by side under him, off Varya's face (FaceZoneTest): joined and stacked, the second was written on
    // the first (reader review full-w3-B #1, Story.BubblesReadableOrListed «in one cloud»)
    // both lines are his, each with its own short tail to his mouth from either side of his head: joined under him, the
    // tailless left one read as Papik's and touched the right one (w27 b p. 35)
    co_await barsuk(Say { .text = "ой, ребята, мне так с вами хорошо", .at = Point { 0.786f, 0.175f }, .width = 0.22f, .tailAt = Point { 0.56f, 0.38f } });
    co_await barsuk(Say { .text = "я вас очень люблю", .at = Point { 0.2906f, 0.1883f }, .width = 0.2f, .tailAt = Point { 0.49f, 0.38f } });   // right up by his hair: further left its tip was nearer papik (TailEndsNearestItsSpeaker)

    page();
    // his hand draws the card on the rug: the deck in the drawer was before the game began (full-w7-B p. 19)
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::dare::card_his, .focus = { 0.45f, 0.55f } });
    co_await narrate("Его очередь. «Действие».", Point { 0.82f, 0.15f }, 0.28f);   // top right, read first (w22 b)
    // the two speakers get a frame of their own: with both off the card frame, the tails ran off opposite edges and
    // nobody could tell who reads the card and who answers (ch2_run2 p. 19)
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::dare::group, .focus = { 0.7185f, 0.414f }, .zoom = 1.6f });   // the couple big: a page of its own (EDITS #6, w22 b)
    co_await varya(Say { .text = "«поцелуй любого в этой комнате». о-о-о.", .at = Point { 0.82f, 0.12f }, .width = 0.28f, .tailAt = Point { 0.7625f, 0.3625f } });   // a column over her own head (w22 b, reader 02 p. 32)
    co_await barsuk(Say { .text = "меня не надо. я женат.", .at = Point { 0.4606f, 0.12f }, .width = 0.26f, .tailAt = Point { 0.425f, 0.2875f } });   // over his own head, left of and under hers (w22 b)

    auto dare = co_await pick<meeting::dare::Dare>(L, ch2DareOptions());

    page();
    if (std::holds_alternative<meeting::dare::DareKuni>(dare)) {
        music("tender");
        panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::dare::kiss_head, .focus = { 0.5f, 0.4f }, .ignoreValidationErrors = true });
        // co_await narrate("Он чмокает её в макушку. Между ушами.", Point { 0.8617f, 0.1919f });
        panel({ .rect = { 0.66f, 0.45f, 0.34f, 0.3f }, .bg = img::dare::kiss_head, .focus = { 0.45f, 0.55f }, .zoom = 2.2f });
        co_await narrate("Куня зависает.", Point { 0.5f, 0.9f }, 0.8f);   // on her apron: at the top it lay on her eyes (FaceZoneTest)
        panel({ .rect = { 0.33f, 0.45f, 0.33f, 0.3f }, .bg = img::dare::kiss_head, .focus = { 0.45f, 0.55f }, .zoom = 2.2f });
        co_await narrate("Совсем.", Point { 0.5f, 0.9f });
        panel({ .rect = { 0, 0.45f, 0.33f, 0.3f }, .bg = img::dare::kiss_head, .focus = { 0.36f, 0.36f }, .zoom = 2.4f });   // on her ear: between the two faces the caption lay on both
        co_await narrate("Уши медленно краснеют изнутри.", Point { 0.5f, 0.12f }, 0.9f);   // under his face, by her ears (FaceZoneTest)
        panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = img::dare::group, .focus = { 0.6f, 0.4f }, .zoom = 1.5f });
        co_await barsuk(Say { .text = "о-о-о", .at = Point { 0.5f, 0.1f }, .tailAt = Point { 0.5625f, 0.3125f } });   // above his own head, not Varya's (FaceZoneTest SIDE)
        co_await kuni(Say { .text = "…ок", .kind = BubbleKind::WHISPER, .at = Point { 0.27f, 0.15f }, .tailAt = Point { 0.3f, 0.375f } });
    } else if (std::holds_alternative<meeting::dare::DareVarya>(dare)) {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::dare::kiss_close, .focus = { 0.5f, 0.5f } });
        co_await narrate("В щёку. Быстро, как в детском саду.", Point { 0.89f, 0.1f }, 0.2f);   // top right, read first: «дуэль» answers the kiss (both readers of ch2_bubbles p. 20)
        co_await barsuk(Say { .text = "ну всё. дуэль. на рассвете. на пиццерезах.", .at = Point { 0.175f, 0.525f }, .width = 0.3f, .tailAt = Point { 0.6375f, 0.25f } });   // left of his head, over papik: after the caption
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::dare::group_quiet, .focus = { 0.6f, 0.62f }, .zoom = 1.45f });   // she has gone quiet: on `group` she laughed under «ты чего притихла?»; wide and low enough for the card on the box edge
        co_await narrate("Одна карта медленно съезжает к краю.", Point { 0.825f, 0 }, 0.325f);   // a wide strip on the gutter over Kuni, off his head, read first: its right edge lets his line stand on his chest (w27 b)   // a column on the top edge, not a strip (w22 b, reader 02 p. 33)   // on the top edge, over nobody's face: read first; left, over Kuni's ears and the card: on the right the three English lines lay on Barsuk's brow (layout pass 1)
        co_await barsuk(Say { .text = "Кунь, ты чего притихла? иди к нам, тут теплее.", .at = Point { 0.575f, 0.6f }, .width = 0.24f, .tailAt = Point { 0.5875f, 0.2625f } });   // on his chest under his beard, under the card caption: low on the rug its tail stopped at his hand and it lay on the sliding card (w27 b p. 38)
        co_await kuni(Say { .text = "всё нормально. мне и тут норм.", .at = Point { 0.13f, 0.8f }, .width = 0.22f, .tailAt = Point { 0.2625f, 0.3875f } });
    } else if (std::holds_alternative<meeting::dare::DareCat>(dare)) {
        panel({ .rect = { 0, 0, 1, 0.4343f }, .bg = img::dare::group, .focus = { 0.5f, 0.25f }, .zoom = 1.8f });
        co_await narrate("Он снимает кота с полки и целует в лоб.", Point { 0.8409f, 0.15f });
        co_await narrate("Кот терпит.", Point { 0.5621f, 0.0667f });
        co_await narrate("Кот уходит.", Point { 0.3139f, 0.0667f });
        // the cat's exit splits in two: the couple who know the cat on the right, then Kuni and him on the left
        panel({ .rect = { 0.5f, 0.4417f, 0.5f, 0.5583f }, .bg = img::dare::group_nocat, .focus = { 0.75f, 0.45f }, .zoom = 1.2f });
        co_await varya(Say { .text = "он обиделся", .at = Point { 0.7325f, 0.1882f }, .width = 0.475f, .tailAt = Point { 0.7754f, 0.56f } });
        co_await barsuk(Say { .text = "он до конца недели обиделся. я этого кота знаю.", .at = Point { 0.325f, 0.8f }, .tailAt = Point { 0.25f, 0.575f } });
        panel({ .rect = { 0, 0.4417f, 0.5f, 0.5583f }, .bg = img::dare::group_nocat, .focus = { 0.38f, 0.45f }, .zoom = 1.2f });
        co_await kuni(Say { .text = "трус~", .at = Point { 0.72f, 0.24f }, .tailAt = Point { 0.7448f, 0.56f } });
        co_await papik(Say { .text = "кот?", .at = Point { 0.425f, 0.37f }, .tailAt = Point { 0.2552f, 0.56f } });   // a staircase with «трус~» above it: the English «a cat?» lay over «coward~» (layout pass 1)
        co_await kuni(Say { .text = "ты", .at = Point { 0.4f, 0.69f }, .tailAt = Point { 0.7f, 0.525f } });
    } else {
        panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::dare::card_his, .focus = { 0.45f, 0.4f }, .zoom = 1.4f });   // closer on his hand: the dare frame before the menu is the same picture
        co_await papik(Say { .text = "пас", .at = Point { 0.85f, 0.1f }, .tailAt = Point { 0.6f, -0.05f } });   // his hand in the frame, his face above it; top centre-right, read first: at the top left it came after Varya's reply (layout pass 1)
        co_await varya(Say { .text = "тогда штраф. тяни «Правду».", .at = Point { 0.85f, 0.38f }, .width = 0.2f, .tailAt = Point { 1.05f, 0.5f } });   // a column under «пас», its right edge not past it (Story.NoBoxRightOfOrAboveAnEarlierOne)
        // co_await narrate("Он тянет. Держит карту в руке.", Point { 0.2f, 0.32f });   // on the dresser, level with Varya's line and left of it (layout pass 1)
        panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::dare::group, .focus = { 0.57f, 0.45f }, .zoom = 1.2f });   // Varya in the crop: her question and her hand on his shoulder
        co_await varya(Say { .text = "ты одинок?", .at = Point { 0.875f, 0.1219f }, .width = 0.2f, .tailAt = Point { 0.8875f, 0.35f } });
        co_await papik(Say { .text = "…", .at = Point { 0.26f, 0.33f }, .tailAt = Point { 0.1375f, 0.3875f } });   // to his cheek, under Varya's question
        co_await papik(Say { .text = "да", .at = Point { 0.225f, 0.5f }, .join = true, .tailAt = Point { 0.2625f, 0.325f } });
        co_await narrate("Тишина. Даже камин тише.", Point { 0.16f, 0.635f }, 0.3f);   // two rows under his face, ending above Varya's caption (layout pass 3)   // clearly above Varya's caption: level with it the right one came first (layout pass 2)
        co_await narrate("Варя кладёт руку ему на плечо. Ничего не говорит. Барсук смотрит в пол.", Point { 0.17f, 0.87f }, 0.32f);   // under «Тишина», not right of it (Story.NoBoxRightOfOrAboveAnEarlierOne) (layout pass 3: lower, so «Тишина» ends above its top)   // last, at the bottom; higher and wider: it ran off the page bottom (layout pass 1)
    }

    co_await proposal(dare);

    if (std::holds_alternative<meeting::dare::DareRefuse>(dare)) {
        page();
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::dare::deck, .focus = { 0.5f, 0.5f }, .zoom = 1.6f });
        co_await narrate("Потом, когда все уже собирают коробки, Куня берёт из колоды «Правду».");
        co_await narrate("Держит её в лапе. Ничего не говорит. Просто держит.");
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::dare::kneel_ring, .focus = { 0.5f, 0.35f }, .zoom = 1.6f });
        co_await narrate("Как будто ждёт вопроса, на который нельзя соврать. Вопроса никто не задаёт.");
    }
    co_return dare;
}

}   // namespace story

KN_SANDBOX(ch2_dare) {
    story::Ledger L;
    co_await story::ch2Dare(L);
}

// just the proposal page (merged balloons): quick to look at
KN_SANDBOX(ch2_dare_proposal) { co_await story::ch2DareProposal(story::meeting::dare::DareKuni {}); }
