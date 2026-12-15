// 1.4 «Камин» 🔥 📚 (from the story «у тебя там так горячо»). He dries her hair by the fire, asks «а почему ты тут
// сидела?», she lies down on his lap and says it is hot there (she means his legs). ⭐ Choice 2: back / tease / stay.
#include "Scenes.h"
#include "story/01_meeting/01_rain/Images.h"

using namespace kn;

namespace story {

Scene<meeting::rain::Lap> ch1Fireplace(Ledger& L) {
    page();
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::rain::towel, .focus = { 0.55f, 0.45f } });
    music("tender_fire");
    // co_await narrate("Гостиная. Камин. Он сушит ей волосы полотенцем.", Point { 0.23f, 0.1f }, 0.42f);   // wide and low: the ears line fits under it, above his line
    co_await narrate("Уши дёргаются под тканью.", Point { 0.86f, 0.1f }, 0.22f);   // the right box first: nothing after it to its right or above (Story.NoBoxRightOfOrAboveAnEarlierOne)
    co_await papik(Say { .text = "Не дёргайся", .at = Point { 0.88f, 0.55f }, .width = 0.16f, .tailAt = Point { 0.7375f, 0.425f } });   // a column: one line was a strip over the sofa (w20 a)   // right of him, a row under the ears line: the tail ends at his head, not at hers
    co_await kuni(Say { .text = "Сам не дёргайся~", .at = Point { 0.2168f, 0.8826f }, .tailAt = Point { 0.45f, 0.7125f } });

    panel({ .rect = { 0, 0.38f, 1, 0.32f }, .bg = img::rain::towel, .focus = { 0.655f, 0.4256f }, .zoom = 1.6f });   // tall enough for his thought, his line and the box
    co_await papik(Say { .text = "Она не знает, кто она. Спрашивать «кто ты» — глупо.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.22f }, .tailAt = Point { 0.56f, 0.22f } });
    co_await papik(Say { .text = "А почему ты тут сидела?", .at = Point { 0.7f, 0.725f }, .width = 0.28f, .tailAt = Point { 0.54f, 0.29f } });   // wider and lower, a gap under his thought: they touched, a thought and a line read as one (w32 a p. 45)   // the tail up to his mouth: at (0.58, 0.38) it ended on his shoulder (w30 a p. 45)   // right over the sofa: at 0.68 it lay on his arm and the hand with the towel (w20 a)   // under his thought, on his side: her face is low on the left; a step lower, the four-line English thought touched it (layout pass 3)
    
    // комментарий автора (Alex2772)
    // добавил, чтобы пояснить: папик УЖЕ знает, кто такая Куня (ИИ-тянка, которую он написал и запустил в прологе).
    // ему просто интересно, что она ответит.

    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::rain::towel, .focus = { 0.486f, 0.42f }, .zoom = 1.5f });   // his head and her whole face: in a strip 0.23 high the bottom cut her under the eyes (rr2, rr3 p46), and zoomed out three lines had no room off their faces
    // her answer high in the middle, his «Кого?» under it and not to its right (a staircase to the right was read
    // «Кого?» first: the author's «грубая ошибка», Story.NoBoxRightOfOrAboveAnEarlierOne)
    co_await kuni(Say { .text = "Не знаю. Ждала, наверное.", .at = Point { 0.35f, 0.05f }, .width = 0.24f, .tailAt = Point { 0.25f, 0 } });   // the tail down its left side to her head, «Кого?» right of it with the tail up to his: both tails met in one point over her ear (w32 a p. 45)
    co_await papik(Say { .text = "Кого?", .at = Point { 0.3f, 0.4f }, .tailAt = Point { 0.6125f, 0.2875f } });   // w22 a: under her line, not right of it (a ladder to the right); over the tip of her ear, off her face   // w20 a: her line a column (0.36 was a strip), «Кого?» a step left with it: its EN right edge was on his jaw   // on his chest, off her head (three readers: it hid her face). rr4en: touches her ear; right/lower breaks the order or the tail (Story.NoBoxRightOfOrAboveAnEarlierOne, TailEndsNearestItsSpeaker)
    co_await kuni(Say { .text = "Того, кто выйдет", .at = Point { 0.2134f, 0.8f }, .tailAt = Point { 0.4125f, 0.875f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::rain::lap, .focus = { 0.45f, 0.5f } });
    // she gets up from the rug onto the sofa: the art has her lying there (w3a, item 3)
    co_await kuni(Say { .text = "У тебя тут горячо~ и я не про камин", .at = Point { 0.3161f, 0.85f }, .tailAt = Point { 0.7f, 0.58f } });   // the tail at her face: at 0.62/0.64 it ended at her legs (w20 a); on the rug under her head: a short tail

    panel({ .rect = { 0.4083f, 0.5f, 0.5917f, 0.5f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0.155f, 1 } }, .bg = img::rain::face_stoic, .focus = { 0.5f, 0.45f } });
    co_await narrate("Она про ноги. От камина. Конечно про ноги.", Point { 0.83f, 0.75f }, 0.32f);   // a column at the right edge, on his neck under the jaw: wide over his hair it was a strip (w32 a p. 46)   // wide over his hair: the English column lay on his left eye (w30 a p. 46)   // wholly in his panel, top right: half over the panel above it read with her line there (w17 a)
    co_await papik(Say { .text = "Спокойно. Это просто колени. Это просто кошка.", .kind = BubbleKind::THOUGHT, .at = Point { 0.325f, 0.8f }, .tailAt = Point { 0.475f, 0.6f } });

    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .quad = { { 0, 0 }, { 0.8f, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::rain::cat_paw, .focus = { 0.5f, 0.4f }, .ignoreValidationErrors = true });
    // the setup of the choice is the picture itself: the cat covers its eyes with a paw, and the text only said so
    // (it was redundant, so it is cut); the check wants a text box here, the author says the art is enough
    // co_await narrate("Кот на каминной полке закрывает глаза лапой.", Point { 0.7525f, 0.1625f });
    co_await beat();   // a click on the cat before the options cover it

    auto lap = co_await choose<meeting::rain::Lap>(L, {
        { .text = "«Эм. Давай ты сядешь.»", .pick = meeting::rain::LapBack {} },
        { .text = "«Это камин. Не обольщайся.»", .pick = meeting::rain::LapTease {} },
        { .text = "(молча сушить дальше)", .pick = meeting::rain::LapStay {} },
    });

    page();
    co_await match(lap,
        [](meeting::rain::LapBack) -> Scene<> {
            // a closer look than the first lap panel (it repeated the previous page): her head on his knees
            panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::rain::lap_em, .focus = { 0.64f, 0.45f }, .zoom = 1.7f });   // both heads: his line is here; his awkward «Эм.» face with a big sweat drop (full-w8 leftovers)
            co_await papik(Say { .text = "Эм. Давай ты сядешь.", .at = Point { 0.3f, 0.12f }, .width = 0.24f, .tailAt = Point { 0.576f, 0.228f } });   // a column, not a strip (w20 a)
            // her own frame: leaning on his knee, the towel on her shoulders (the 4th `towel` read as the drying again, w2a item 10);
            // she sits down on this frame, not on the one where she still lies (w3a, item 3)
            panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::rain::towel_lean, .focus = { 0.6f, 0.55f }, .zoom = 1.3f });
            co_await kuni(Say { .text = "Как скажешь~", .at = Point { 0.3f, 0.2f }, .tailAt = Point { 0.3837f, 0.461f } });
            co_await narrate("Она не спорит. Так тоже тепло.", Point { 0.16f, 0.85f }, 0.3f);   // left: the English box lay on her knees (w20 a)
        },
        [](meeting::rain::LapTease) -> Scene<> {
            panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::rain::lap, .focus = { 0.45f, 0.5f } });
            co_await papik(Say { .text = "Это камин. Не обольщайся.", .at = Point { 0.425f, 0.1174f }, .tailAt = Point { 0.675f, 0.2625f } });
            co_await kuni(Say { .text = "И не обольщалась. А вот ты вроде как да.", .at = Point { 0.275f, 0.5f }, .tailAt = Point { 0.525f, 0.55f } });
            fx(Fx::DOTS);
            co_await kuni(Say { .text = "А ты?", .at = Point { 0.2348f, 0.74f }, .join = true, .tailAt = Point { 0.2625f, 0.6125f } });   // lower: at 0.625 its text sat on «…как да.» of the cloud above (layout pass 1)
            panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::rain::face_red, .focus = { 0.5f, 0.45f }, .zoom = 1.4f });
            co_await papik(Say { .text = "Ноль. Ноль-ноль. Ходов.", .kind = BubbleKind::THOUGHT, .at = Point { 0.12f, 0.7f }, .width = 0.2f, .tailAt = Point { 0.5f, 0.5f } });   // left of his chin, a column: its trail, visible now, ended on his face (w17 a)
        },
        [](meeting::rain::LapStay) -> Scene<> {
            panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::rain::lap, .focus = { 0.45f, 0.5f } });
            co_await narrate("Он ничего не говорит. Просто продолжает сушить волосы. Осторожно, прядь за прядью.", Point { 0.1649f, 0.2782f });
            panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::rain::purr, .focus = { 0.48f, 0.45f } });
            soundLoop("kuni_nya", "kuni_purr_loop");
            co_await sfx("мррр…", Point { 0.7976f, 0.3391f });
            // co_await narrate("И она начинает мурчать. Тихо, сама не замечая.", Point { 0.8342f, 0.0107f });
            co_await papik(Say { .text = "Ладно. Ладно. Я не двигаюсь. Никто не двигается.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.85f }, .tailAt = Point { -0.05f, 0.85f } });   // he is off the frame (only his hand at the top left)
        });
    co_return lap;
}

}   // namespace story

KN_SANDBOX(ch1_fireplace) {
    story::Ledger L;
    co_await story::ch1Fireplace(L);
}
// Kuni was here 😸
