// 1.5 «Имя». Tea by the fire. He asks her name; she thinks for a long time and says «Куни». He chokes, the cat
// leaves the room. ⭐ Choice 3: laugh / propose another / «красивое имя». Her first «нет» is the second option.
#include "Scenes.h"
#include "story/Achievements.h"
#include "story/01_meeting/01_rain/Images.h"

using namespace kn;

namespace story {

Scene<meeting::rain::Name> ch1Name(Ledger& L) {
    page();
    music("tender_fire");
    // ✋ first his tea, the player stirs it (kn::interact); then the question, and her long think right before «Куни»
    // (the author, 2026-11-20: with the think and the sugar between them «А имя у тебя есть?» got lost before its answer).
    // Right to left: the tea on the right is read first, her on the left second
    panel({ .rect = { 0.6f, 0, 0.4f, 0.45f }, .bg = img::rain::tea_stir, .focus = { 0.5f, 0.45f } });
    sound("dishes");
    // co_await narrate("Чай. Две чашки. Ему лень вставать за сахаром, ей всё равно.", Point { 0.854f, 0.1919f });
    co_await papik(Say { .text = "Положила две ложки, но не размешала. Пусть так и будет.", .kind = BubbleKind::THOUGHT, .at = Point { 0.45f, 0.15f }, .width = 0.98f, .tailAt = Point { 1, 0.1625f } });   // a column, still above the cup: 0.85 was a strip across the panel (w22 a)   // over the sofa, off the cup (the stir is on it); the trail out right to his hand with the spoon: under the cup it sat lower than «А имя у тебя есть?» read after it (w17 a)
    co_await interact(gesture::Stir { .zone = { 0.3f, 0.41f, 0.36f, 0.18f }, .turns = 3,
                                      // the tea swirls under the spoon as it goes round (the flat tea_stir is before the stir)
                                      .frames = { img::rain::tea_stir_n, img::rain::tea_stir_e, img::rain::tea_stir_w },
                                      .sound = { "spoon_clink_1", "spoon_clink_2", "spoon_clink_3", "spoon_clink_4", "spoon_clink_5" },   // never twice alike
                                      .overdo = gesture::Overdo { .at = 30, .achievement = achievements::SUGAR_DISSOLVED } },
                      "размешать чай");
    L.apply(meeting::rain::TeaTwoSpoonsUnstirred {});
    sound("spoon_done");   // the spoon knocked off on the rim: the author's own (tools/music/rec)

    panel({ .rect = { 0, 0, 0.6f, 0.45f }, .bg = img::rain::kuni_name, .focus = { 0.6f, 0.4f } });
    // his voice from off the frame (the art draws only her): the tail past the right border, to his tea (OffFrameVoiceTest)
    co_await papik(Say { .text = "А имя у тебя есть?", .at = Point { 0.81f, 0.275f }, .width = 0.32f, .tailAt = Point { 1.05f, 0.3f } });   // not above «Сахара нет…» read before it (w17 a)
    // co_await narrate("Она думает. Долго.", Point { 0.2f, 0.87f }, 0.4f);   // wider and a step up: the four English lines crossed the gutter into the coughing panel (w20 a)

    panel({ .rect = { 0.5f, 0.45f, 0.5f, 0.3f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0.15f, 1 } }, .bg = img::rain::kuni_name_sparkle, .focus = { 0.48f, 0.3f }, .zoom = 1.8f });
    // sparkles drawn into the art (openrouter manpu), not fx(Fx::SPARKLE)
    co_await kuni(Say { .text = "Куни", .at = Point { 0.3f, 0.25f }, .tailAt = Point { 0.625f, 0.4f } });

    panel({ .rect = { 0, 0.45f, 0.575f, 0.3f }, .quad = { { 0, 0 }, { 0.8696f, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::rain::tea_choke_sweat, .focus = { 0.5f, 0.4f } });
    sound("dishes");
    co_await sfx("кха-кха-кха", Point { 0.53f, 0.7f });   // x 0.53: at 0.45 it ran off the page edge on the left (layout pass 1); inside his panel: at 0.9 it slid over the border onto «Что смешного?» (w7a p49)
    // co_await narrate("Он давится чаем. Кот встаёт и молча уходит из комнаты.", Point { 0.875f, 0.75f });

    panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = img::rain::kuni_name, .focus = { 0.48f, 0.3f }, .zoom = 1.5f });
    // «Чё ржёшь-то, а?» moved into the laugh branch: before the choice it answered a laugh the player had not picked yet (the author, w22 a)
    co_await kuni(Say { .text = "Красиво же. Коротко. Как звук, когда колокольчик падает.", .at = Point { 0.25f, 0.45f }, .width = 0.36f, .tailAt = Point { 0.47f, 0.5f } });   // alone now, its own tail (w22 a)

    auto name = co_await choose<meeting::rain::Name>(L, {
        { .text = "(заржать)", .pick = meeting::rain::NameLaugh {} },
        { .text = "«Может, Кира? Кинни? Кнопка?»", .pick = meeting::rain::NameOther {} },
        { .text = "«Красивое имя.»", .pick = meeting::rain::NamePretty {} },
    });

    page();
    co_await match(name,
        [](meeting::rain::NameLaugh) -> Scene<> {
            panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::rain::tea_choke, .focus = { 0.5f, 0.4f } });
            co_await sfx("ха-ха-ха", Point { 0.7f, 0.62f });   // x 0.7: at 0.82 it ran off the page edge (layout pass 1); beside his head, off his eyes (w3a, item 10)
            // co_await narrate("Ржёт до слёз. Из-за имени.", Point { 0.14f, 0.2f }, 0.22f);   // a column, as in English: two long Russian lines were a strip (w22 a)
            // the pout gets its own small panel (full-w8 leftovers): a box said it, the picture only smiled
            panel({ .rect = { 0, 0.42f, 1, 0.2f }, .bg = img::rain::kuni_name_pout, .focus = { 0.48f, 0.3f }, .zoom = 1.9f });
            co_await kuni(Say { .text = "Чё ржёшь-то, а?", .at = Point { 0.9f, 0.4f }, .width = 0.2f, .tailAt = Point { 0.75f, 0.6375f } });   // after his laugh, not before the choice (the author, w22 a)
            // co_await narrate("Она обижается на полсекунды.", Point { 0.15f, 0.7f });   // lower, under her line read first (w22 a)
            panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::rain::kuni_name, .focus = { 0.48f, 0.35f } });
            co_await narrate("Потом улыбается тоже. Сама не знает чему.", Point { 0.85f, 0.23f }, 0.27f);   // lower and wider: at 0.14 its top crossed the gutter into the pout panel (w20 a)   // the right box first: nothing after it to its right or above (Story.NoBoxRightOfOrAboveAnEarlierOne)
            co_await kuni(Say { .text = "Ты странный~", .at = Point { 0.33f, 0.47f }, .width = 0.21f, .tailAt = Point { 0.525f, 0.425f } });   // beside her face: low by the fire the tail ran half the panel
        },
        [](meeting::rain::NameOther) -> Scene<> {
            panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::rain::tea_choke, .focus = { 0.5f, 0.4f } });
            co_await papik(Say { .text = "Может, Кира? Кинни? Кнопка?", .at = Point { 0.225f, 0.175f }, .tailAt = Point { 0.6f, 0.3125f } });
            panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::rain::kuni_name, .focus = { 0.48f, 0.3f }, .zoom = 1.4f });
            fx(Fx::FOCUS);
            co_await kuni(Say { .text = "Нет.", .at = Point { 0.45f, 0.1064f }, .tailAt = Point { 0.6625f, 0.4125f } });
            co_await kuni(Say { .text = "Куни. Повторю, раз туповато.", .at = Point { 0.4f, 0.225f }, .join = true, .noTail = true });
            co_await narrate("Первое «нет» в этом доме. Она сама удивлена, как оно получилось.", Point { 0.15f, 0.7452f });
        },
        [](meeting::rain::NamePretty) -> Scene<> {
            panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::rain::tea_choke, .focus = { 0.5f, 0.4f } });
            co_await papik(Say { .text = "Красивое имя", .at = Point { 0.2872f, 0.175f }, .width = 0.225f, .tailAt = Point { 0.525f, 0.2625f } });
            // co_await narrate("Лицо каменное. Ни одной мышцы не дрогнуло.", Point { 0.1449f, 0.2935f });
            panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::rain::kuni_name_sparkle, .focus = { 0.48f, 0.3f } });
            co_await beat();
            // co_await narrate("Она светится. Хвост трубой.", Point { 0.1482f, 0.0932f });
        });
    co_return name;
}

}   // namespace story

KN_SANDBOX(ch1_name) {
    story::Ledger L;
    co_await story::ch1Name(L);
}
