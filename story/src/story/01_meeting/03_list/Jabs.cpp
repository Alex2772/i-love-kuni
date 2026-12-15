// 2.2 «Подъёбы»: a quick round at breakfast. The player picks his jabs, her answers are fixed.
// No bonds change, but chapter 6 replays the jab and the Second answers «как скажете, господин».
#include "Common.h"
#include "story/Achievements.h"
#include "story/01_meeting/03_list/Images.h"

using namespace kn;

namespace story {

namespace {
/// The answer row under the slanted gutter of the second page: its top edge meets the question panel's bottom.
constexpr Quad SLANT_BOTTOM { { 0, 1 / 6.f }, { 1, 0 }, { 1, 1 }, { 0, 1 } };
}   // namespace

Scene<meeting::list::Jabs> ch2Jabs(Ledger& L) {
    meeting::list::Jabs jabs;
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::list::kitchen_jab_sugar, .focus = { 0.56f, 0.5f }, .zoom = 1.35f });   // the sugar bowl under her elbow tells the gag, no caption (author 2026-11-15)
    sound("dishes");
    co_await narrate("Она уже двадцать минут ищет сахарницу.", Point { 0.8568f, 0.2254f });
    co_await kuni(Say { .text = "я её сюда ставила. вот сюда. ровно.", .at = Point { 0.175f, 0.35f }, .tailAt = Point { 0.46f, 0.42f } });   // right and down to her mouth: aimed at her eyes it turned up into the wall (w29 b p. 6)

    // ✋ the sugar bowl is found by the player, on the art (the author, 2026-11-20): no hint where it is; the two
    // other jabs are buttons under the page
    jabs.first = co_await choice<meeting::list::Jab1>({
        { .text = "«чё-то память девичья, ты в курсе?»", .pick = meeting::list::Jab1::MEMORY },
        { .text = "«у тебя под локтем»", .pick = meeting::list::Jab1::ELBOW, .gesture = gesture::Find { .zone = { 0.55f, 0.57f, 0.065f, 0.1f }, .sound = "porcelain_lid", .firstTry = achievements::UNDER_ELBOW } },
        { .text = "«ты кошка. тебе нельзя на стол»", .pick = meeting::list::Jab1::TABLE },
    }, { .prompt = "Найдите сахарницу, либо выберите альтернативную реплику" });
    switch (jabs.first) {
        case meeting::list::Jab1::MEMORY:
            // three frames: the jab in his own on the right, read first; her answer on her; his thought on his face
            // again under it. The jab straddled the gutter of her frame and read as hers (author 2026-11-22, EDITS #41, w22 b)
            panel({ .rect = { 0.62f, 0.5f, 0.38f, 0.5f }, .bg = img::list::papik_kitchen, .focus = { 0.5f, 0.4f }, .zoom = 1.2f });
            co_await papik(Say { .text = "чё-то память девичья, ты в курсе?", .at = Point { 0.525f, 0.775f }, .width = 0.8f, .tailAt = Point { 0.55f, 0.525f } });   // on his chest, under his face (w22 b)
            panel({ .rect = { 0, 0.5f, 0.62f, 0.3f }, .bg = img::list::kitchen_jab, .focus = { 0.5f, 0.35f }, .zoom = 1.6f });
            co_await kuni(Say { .text = "у меня её вообще нет", .at = Point { 0.85f, 0.275f }, .width = 0.32f, .tailAt = Point { 0.56f, 0.3f } });   // right of her face over the stove, read first in her frame (w22 b)
            co_await kuni(Say { .text = "зато у тебя есть. и что толку.", .at = Point { 0.78f, 0.72f }, .join = true, .width = 0.32f, .noTail = true });   // under the first, on the stove: on the left it lay on her face (w22 b)
            panel({ .rect = { 0, 0.8f, 0.62f, 0.2f }, .bg = img::list::papik_kitchen, .focus = { 0.4f, 0.3f }, .zoom = 1.4f });
            co_await papik(Say { .text = "…справедливо, сука", .kind = BubbleKind::THOUGHT, .at = Point { 0.19f, 0.5f }, .width = 0.36f, .tailAt = Point { 0.5125f, 0.3875f } });   // left of his face in a strip of his own (w22 b)
            break;
        case meeting::list::Jab1::ELBOW:
            panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::list::kitchen_jab, .focus = { 0.5979f, 0.3687f }, .zoom = 1.6f });
            co_await papik(Say { .text = "у тебя под локтем", .at = Point { 0.8575f, 0.1f }, .width = 0.225f, .tailAt = Point { 1, 0.15f } });   // she looks at him: he is the camera, off the bottom
            co_await kuni(Say { .text = "спасибо, ■■■■~", .at = Point { 0.114f, 0.85f }, .width = 0.2f, .tailAt = Point { 0.25f, 0.575f } });
            break;
        case meeting::list::Jab1::TABLE:
            co_await papik(Say { .text = "ты кошка. тебе нельзя на стол.", .at = Point { 0.22f, 0.8f }, .tailAt = Point { 0.15f, 1.05f } });   // she looks at him: he is the camera, off the bottom
            panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::list::table_sit, .focus = { 0.5f, 0.45f } });
            // co_await narrate("Она садится на стол. Молча. Смотрит ему в глаза.", Point { 0.85f, 0.15f });
            co_await narrate("Медленно двигает пальцем его чашку к краю.", Point { 0.125f, 0.54f }, 0.225f);   // higher: the taller English box touched «…понял» below (layout pass 1)
            co_await papik(Say { .text = "…понял. можно.", .at = Point { 0.113f, 0.86f }, .tailAt = Point { 0.12f, 1.05f } });
            break;
    }

    page();
    // a slanted gutter: the second page of the jabs is not the first one again (full-w8 leftovers)
    panel({ .rect = { 0, 0, 1, 0.5f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 0.8f }, { 0, 1 } }, .bg = img::list::kitchen_jab, .focus = { 0.6f, 0.4f }, .zoom = 1.4f });
    co_await narrate("Её очередь.", Point { 0.8743f, 0.0743f });
    co_await kuni(Say { .text = "а это правда, что ты сам себя крутым челом назвал?)", .at = Point { 0.7241f, 0.3121f }, .tailAt = Point { 0.3594f, 0.29f } });
    co_await narrate("Она где-то это нашла. Он даже не хочет знать где.", Point { 0.1498f, 0.62f });   // under her question, not above it (full-w5-B p. 6)

    jabs.second = co_await choice<meeting::list::Jab2>({
        { .text = "«да»", .pick = meeting::list::Jab2::COOL },
        { .text = "«у тебя хвост в варенье»", .pick = meeting::list::Jab2::JAM },
        { .text = "(не отвечать, ржать)", .pick = meeting::list::Jab2::LAUGH },
    });
    switch (jabs.second) {
        case meeting::list::Jab2::COOL:
            // her own frame of the sip, not the fourth copy of kitchen_jab (reader review full-w2-B #10: «отпивает его
            // чай» over a teapot)
            panel({ .rect = { 0, 0.4f, 1, 0.6f }, .quad = SLANT_BOTTOM, .bg = img::list::kitchen_sip, .focus = { 0.5f, 0.45f } });
            co_await papik(Say { .text = "да", .at = Point { 0.9318f, 0.0731f }, .tailAt = Point { 1.05f, 0.07f } });   // she looks at him: he is the camera, off the bottom
            co_await kuni(Say { .text = "…смело~", .at = Point { 0.25f, 0.425f }, .width = 0.175f, .tailAt = Point { 0.45f, 0.3875f } });
            co_await narrate("Она уважительно кивает. И отпивает его чай.", Point { 0.1406f, 0.85f });
            break;
        case meeting::list::Jab2::JAM:
            panel({ .rect = { 0, 0.4f, 1, 0.6f }, .quad = SLANT_BOTTOM, .bg = img::list::jam_tail, .focus = { 0.5f, 0.5f } });
            co_await papik(Say { .text = "у тебя хвост в варенье", .at = Point { 0.8097f, 0.025f }, .tailAt = Point { 0.9875f, 0.0625f } });   // he stays at the table: off the bottom
            co_await kuni(Say { .text = "ха-ха. очень смешно. не ведусь~", .at = Point { 0.75f, 0.2392f }, .width = 0.375f, .tailAt = Point { 0.3f, 0.325f } });   // over her, walking away on the left
            // co_await narrate("У неё правда хвост в варенье. Малиновом.", Point { 0.475f, 0.5f }, 0.2f);   // a column under the end of her line, not right of it (Story.NoBoxRightOfOrAboveAnEarlierOne), off her face
            // co_await narrate("Пауза.", Point { 0.9205f, 0.5f });
            co_await narrate("Она встаёт и уходит. С достоинством. Хвост держит на весу, как шлейф.", Point { 0.353f, 0.825f });
            break;
        case meeting::list::Jab2::LAUGH:
            panel({ .rect = { 0, 0.4f, 1, 0.6f }, .quad = SLANT_BOTTOM, .bg = img::list::kitchen_jab, .focus = { 0.45f, 0.45f } });
            // one column down the right edge, then the punchline on the left (layout pass 1: the auto caption sat on the slanted
            // gutter at the left, almost level with «чё ржёшь?»)
            co_await narrate("Он ничего не отвечает. Он ржёт в чашку.", Point { 0.84f, 0.09f }, 0.3f);
            co_await kuni(Say { .text = "чё ржёшь?", .at = Point { 0.825f, 0.275f }, .tailAt = Point { 0.5616f, 0.25f } });
            co_await papik(Say { .text = "ничё", .at = Point { 0.8f, 0.4f }, .tailAt = Point { 1.05f, 0.385f } });   // both lower: the 4-line English caption above sat on «what're you laughing at?» (layout pass 2)   // she looks at him: he is the camera, off the bottom
            co_await narrate("Секунда. Она тоже ржёт. Сахарница падает.", Point { 0.175f, 0.8653f });
            break;
    }
    (void)L;
    co_return jabs;
}

}   // namespace story

KN_SANDBOX(ch2_jabs) {
    story::Ledger L;
    co_await story::ch2Jabs(L);
}
