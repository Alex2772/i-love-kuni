// 2.5 «Пятница»: Barsuk and Varya, pizza, image generation. Varya asks Kuni her name — the first one who does.
#include "story/01_meeting/03_list/Common.h"
#include "story/01_meeting/04_dare/Images.h"
#include "story/01_meeting/03_list/Images.h"

using namespace kn;

namespace story {

Scene<> ch2Friday(Ledger& L) {
    music("daily");
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::dare::friday_door, .focus = { 0.5f, 0.45f } });
    sound("doorbell");
    co_await narrate("Пятница. Домофон.", Point { 0.8837f, 0.0846f });
    co_await sfx("вжжж", Point { 0.3f, 0.12f });   // left over the wall: at 0.66 the letters lay on «Пятница. Домофон.» (layout pass 2)   // the intercom heard (full-w8-B p. 14)
    co_await barsuk(Say { .text = "открывай, отшельник. гуманитарка приехала.", .at = Point { 0.8598f, 0.3521f }, .tailAt = Point { 0.6375f, 0.375f } });   // on his side: he stands right of Varya (friday_door anchors were swapped)
    co_await narrate("Барсук и Варя. С пиццей.", Point { 0.1617f, 0.8073f });

    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::dare::friday_door_in, .focus = { 0.4f, 0.45f }, .zoom = 1.3f });
    // co_await narrate("Барсук видит Куню за его спиной. Секунда.", Point { 0.76f, -0.03f }, 0.49f);   // wider, three lines: its bottom lay on his hair (w29b p. 30)
    // tails to his head at (0.71, 0.38) of this crop (friday_door_in head marks fixed, full-w8-B)
    // both over his own head: left of it, tailless, the second line was read as Varya's (ch2_run2 p. 14)
    co_await barsuk(Say { .text = "О", .at = Point { 0.575f, 0.125f } });
    co_await barsuk(Say { .text = "служанку завёл", .at = Point { 0.4868f, 0.3f }, .join = true, .tailAt = Point { 0.5875f, 0.1375f } });   // a bit left and down: the English oval touched the corner of the caption (w30 a, ch2 p. 30)
    // co_await narrate("Хлоп по плечу. Больно, по-дружески.", Point { 0.15f, 0.875f });
    co_await sfx("хлоп", Point { 0.14f, 0.53f });   // narrower and left: the English «smack» lay on his hand on the shoulder (w28 b p. 30)   // left-down onto his back: the «!» lay on Kuni's hair peeking out (w18 b)   // lower: the English «smack» lay on «got yourself a maid» (layout pass 3); higher: it covered the top of «Хлоп по плечу» (layout pass 2)   // left, off Kuni's face peeking out (layout pass 1)   // by his shoulder (full-w8-B p. 14)   // later: on the art he still stands in the door (full-w6-B p. 14)

    page();
    // a tall column on the right over two rows (read first): his two joined ovals over and right of the couple. In the
    // half-width frame of one row the nine-line column stuck out over the page top (w24 b p. 48); re-cropped before
    // (author 2026-11-22: «перекадрировать»; a wide balloon over both heads was a strip, w22 b reader 02 p. 28)
    panel({ .rect = { 0.6f, 0, 0.4f, 0.55f }, .bg = img::dare::friday_door, .focus = { 0.5625f, 0.55f }, .zoom = 1.4859f });
    co_await barsuk(Say { .text = "ну наконец-то хоть кто-то тебя кормит.", .at = Point { 0.5f, 0.5f }, .width = 0.775f, .tailAt = Point { 0.5f, 0.2875f } });
    co_await barsuk(Say { .text = "ты в зеркало смотрелся вообще? суповой набор.", .at = Point { 0.4f, 0.825f }, .join = true, .width = 0.7f, .tailAt = Point { 0.4625f, 0.5f } });
    // his answer on his own back in the doorway: from the door frame its tail went off the top to nobody (full-w8-B p. 15)
    panel({ .rect = { 0, 0, 0.6f, 0.35f }, .bg = img::dare::friday_door_in, .focus = { 0.3133f, 0.3774f }, .zoom = 1.6f, .ignoreValidationErrors = true });   // the box over their faces: checked by the author (2026-11-30)
    co_await papik(Say { .text = "и тебе привет", .at = Point { 0.875f, 0.175f }, .width = 0.4f, .tailAt = Point { 0.4875f, 0.2375f } });   // his head at (0.48, 0.26) of this crop   // lower than Barsuk's column across the gutter (w22 b)
    // not a lie: Barsuk really loves driving, and he really loves these Fridays. He is not avoiding him, he is torn
    // between his wife and his friend (docs/CAST.md, Барсук)
    co_await papik(Say { .text = "вам не впадлу через весь город ко мне переться?", .at = Point { 0.725f, 0.675f }, .join = true, .width = 0.5f, .tailAt = Point { 0.8875f, 0.225f } });   // apart from «и тебе привет»: the two ovals touched (w28b2 p. 31)   // not joined to «и тебе привет»: brought up to it, the oval lay on his head (w18 b)   // on his back, left of Kuni peeking out; wider: the narrow column ran out of the frame onto the strip below (layout pass 1)
    // left under his frame, close on Barsuk: the strip was as wide as the page before his column took the right (w24 b p. 48)
    panel({ .rect = { 0, 0.35f, 0.6f, 0.2f }, .bg = img::dare::friday_door, .focus = { 0.5746f, 0.3994f }, .zoom = 2.2081f });   // on the couple: the empty door filled the strip (full-w8-B p. 15)
    co_await barsuk(Say { .text = "да не ссы, я просто люблю водить", .at = Point { 0.825f, 0.475f }, .width = 0.34f, .tailAt = Point { 0.575f, 0.45f } });   // over his head on the right: from the left its tail ran past Varya

    // her question and Kuni's name on the right, Varya's answer to it on the left, close on her face
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::dare::varya_asks, .focus = { 0.6f, 0.45f } });
    // co_await narrate("Варя не смотрит на него. Она смотрит на Куню.", Point { 0.75f, 0.08f });
    co_await varya(Say { .text = "а тебя как зовут?", .at = Point { 0.3f, 0.1f }, .tailAt = Point { 0.125f, 0.2375f } });   // the tail to her hair: it ended on her glasses (w28b2 p. 31)   // over her head, off her face
    co_await kuni(Say { .text = "…куни", .at = Point { 0.2331f, 0.8f }, .tailAt = Point { 0.55f, 0.6f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::dare::varya_asks, .focus = { 0.35f, 0.4f } });
    co_await narrate("Варя не смеётся.", Point { 0.72f, 0.13f });   // higher on her hair: at 0.22 the English box touched her brow and glasses (w27 b p. 31)   // lower than «а тебя как зовут?» across the gutter, on her hair (w18 b, reader)   // inside her frame: poking over its top it read before the right frame (layout pass 1)
    co_await varya(Say { .text = "красиво", .at = Point { 0.35f, 0.7f }, .tailAt = Point { 0.5f, 0.5f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.3695f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 0.7818f }, { 0, 1 } }, .bg = img::dare::varya_asks, .focus = { 0.5523f, 0.4741f }, .zoom = 1.3f });   // both faces: «Уши вперёд» is about Kuni, the close-up showed only Varya (full-w5-B p. 16)
    co_await narrate("Первый человек, кроме него, кто с ней заговорил.", Point { 0.15f, 0.725f });
    // co_await narrate("Уши вперёд. Оба.", Point { 0.1951f, 0.75f });

    // the laptop a row of its own under the hall, the picture he makes shown, not told (author 2026-12-02: «шесть пальцев» was
    // a caption with nothing to see); the six fingers end the page, she counts hers after the turn
    panel({ .rect = { 0, 0.2889f, 1, 0.33f }, .quad = { { 0, 0.2442f }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::dare::friday_laptop, .focus = { 0.5f, 0.35f } });
    co_await narrate("Потом Барсук генерит картинку: «кошкодевочка горничная».", Point { 0.82f, 0.2f }, 0.3f);
    // his picture whole on the right, then its hand up close on the left: the eye goes from the girl to the fingers
    panel({ .rect = { 0.5f, 0.6189f, 0.5f, 0.3811f }, .bg = img::dare::six_fingers, .focus = { 0.5f, 0.42f } });
    co_await barsuk(Say { .text = "смотри, смотри. похожа!", .at = Point { 0.15f, -0.1015f }, .width = 0.325f, .tailAt = Point { 0.2375f, 0.025f } });   // on the pink wall over her hand, a short tail up to him in the row above
    panel({ .rect = { 0, 0.6189f, 0.5f, 0.3811f }, .bg = img::dare::six_fingers, .focus = { 0.17f, 0.52f }, .zoom = 2.7f, .ignoreValidationErrors = true });
    fx(Fx::FOCUS);
    // co_await narrate("Шесть пальцев.", Point { 0.23f, 0.875f }, 0.4f);   // the close-up counts them

    page();
    // shown, not told (author 2026-12-02): her eyes on the screen, her fingers counted, the sigh; the three captions are gone
    panel({ .rect = { 0, 0, 1, 0.22f }, .bg = img::dare::palm_screen, .focus = { 0.5f, 0.4f }, .ignoreValidationErrors = true });
    // co_await narrate("Куня смотрит на экран. На свои руки. Считает. Пять.", Point { 0.85f, 0.12f }, 0.26f);
    panel({ .rect = { 0.4f, 0.22f, 0.6f, 0.3f }, .bg = img::dare::palm, .focus = { 0.4f, 0.5f }, .ignoreValidationErrors = true });
    panel({ .rect = { 0, 0.22f, 0.4f, 0.3f }, .bg = img::dare::palm_exhale, .focus = { 0.55f, 0.45f }, .ignoreValidationErrors = true });
    // co_await narrate("Выдыхает.", Point { 0.15f, 0.88f }, 0.2f);

    panel({ .rect = { 0, 0.52f, 1, 0.48f }, .bg = img::list::cs_corner, .focus = { 0.5f, 0.45f } });
    co_await narrate("Дальше Барсук весь вечер с Варей. Шепчутся, кормят друг друга корочками.", Point { 0.87f, 0.52f }, 0.25f);   // a narrow column at the right edge off his arm (w17 b)   // lower: with the panel at 0.69 it climbed onto «Шесть пальцев»; wider and lower again: the eight English lines climbed onto «смотри, смотри» (layout pass 1)
    co_await narrate("Папик в углу. Рядом вторая гарнитура. Барсука. Пылится.", Point { 0.165f, 0.58f }, 0.3f);   // narrower and up: its right edge lay on the laptop (w33b p. 32)   // lower than «Дальше Барсук»: level, it read first (w17 b)   // shorter: the page was a wall of boxes (full-w5-B p. 16, both readers)

    page();
    // not CS on his laptop: the exchange, red (author 2026-12-01: the seed of Mei's platform, he really trades shitcoins and
    // his friend knows it). The screen, then Barsuk across the room who sees it, then his answer on his own face: a page of
    // its own (the author: on one page with the thoughts the jab had no speaker)
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::dare::friday_chart, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    panel({ .rect = { 0, 0.4f, 1, 0.3f }, .bg = img::dare::barsuk_jab, .focus = { 0.5f, 0.38f } });
    co_await barsuk(Say { .text = "опять свои щиткоины гоняешь?", .at = Point { 0.575f, 0.025f }, .width = 0.22f, .tailAt = Point { 0.45f, 0.4875f } });
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::dare::cs_deadpan, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "не гоняю. держу.", .at = Point { 0.72f, 0.4f }, .width = 0.2f, .tailAt = Point { 0.5875f, 0.5375f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::list::cs_corner, .focus = { 0.5f, 0.4f }, .zoom = 1.5f });
    // four clouds left of his head (he sits right, at 0.74): right to left and down, the first one tails to him (FaceZoneTest)
    co_await papik(Say { .text = "Раньше Барсук приходил один. CS до утра, ор в микрофон.", .kind = BubbleKind::THOUGHT, .at = Point { 0.525f, 0.2f }, .width = 0.3f, .tailAt = Point { 0.7f, 0.4125f } });   // narrower (w17 b)   // inside the frame: at x 0.2 it ran off the page
    // a zigzag down: each next cloud clearly lower than the one before (layout pass 1: «Теперь» stood higher than «Раньше»
    // and was read first)
    co_await papik(Say { .text = "Теперь у него Варя. Это хорошо. Правда хорошо.", .kind = BubbleKind::THOUGHT, .at = Point { 0.225f, 0.3f }, .join = true, .width = 0.28f, .noTail = true });   // a bit higher, still under the top of «Раньше»: room for the joined column under it (w18 b)
    co_await papik(Say { .text = "Но я б его на бабу не променял. Кентов на сиськи не меняют.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.62f }, .join = true, .width = 0.36f, .noTail = true });   // a column joined under «Теперь»: one train of thought, two touching outlines were a strip (w18 b)   // narrower, under half the page (w17 b)   // wide under «Теперь», not right of it: the zigzag back right was read before it (Story.NoBoxRightOfOrAboveAnEarlierOne)
    co_await papik(Say { .text = "Ну и ладно. Ну и норм.", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.9f }, .join = true, .width = 0.3f, .noTail = true });   // joined: it touched the cloud above (w18 b)   // narrower (w17 b)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::dare::cs_lime_close, .focus = { 0.5327f, 0.5000f }, .zoom = 1.0705f });
    // the glass has its lime wedge in the art: she sees that it is the last one (reader review full-w3-B #4)
    co_await narrate("Куня замечает: лайм у него последний. И он один.", Point { 0.85f, 0.1725f });
    co_await narrate("Через минуту у стакана блюдце с лаймом.", Point { 0.54f, 0.21f }, 0.275f);   // higher, off his watch (w28b2 p. 33)
    co_await narrate("Она ничего не говорит. Уходит обратно к гостям.", Point { 0.47f, 0.75f }, 0.24f);   // lower right on his lap, off his fingers on the glass (w24 b p. 50)   // on his arm, off the glass with the lime (w17 b)
    co_await papik(Say { .text = "…спасибо", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.82f }, .tailAt = Point { -0.05f, 0.72f } });
    (void)L;
}

}   // namespace story

KN_SANDBOX(ch2_friday) {
    story::Ledger L;
    co_await story::ch2Friday(L);
}
