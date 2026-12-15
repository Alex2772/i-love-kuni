// II.3 `crush` 💬 📚 «Кошка — это уловка»: a classmate came to look at the cat and played with it for half an hour.
// She laughs into the pillow, then stops: «у меня тоже дома кошка. это я». ⭐ Grey is first again.
#include "story/01_meeting/03_list/Common.h"
#include "story/01_meeting/03_list/PhoneBed.h"
#include "story/01_meeting/03_list/Screens.h"
#include "story/01_meeting/06_interlude2/Images.h"
#include "story/01_meeting/03_list/Images.h"

using namespace kn;
namespace sc = story::screens::list;

namespace story {

Scene<meeting::interlude2::Crush> inv2Crush(Ledger& L) {
    page();
    // one tall row: in a 0.3 row the portrait phone was cut, its clock under the top edge (reader review full-w1-B)
    phoneBed({ 0, 0, 1, 0.5f }, sc::chat("00:49", { { "crush", "одногруппник меня не замечает" }, { "crush", "я ему вчера сказала что у меня кошка дома" },
                                                 { "crush", "и позвала посмотреть" }, { "crush", "он пришёл и полчаса играл с кошкой" }, { "crush", "и ушёл" } }),
             1.2f, { 0.6f, 0.4f });
    co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)

    panel({ .rect = { 0, 0.5f, 1, 0.25f }, .bg = img::interlude2::pillow_laugh, .focus = { 0.5f, 0.5f } });
    panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = img::interlude2::phone_bed_ceiling, .focus = { 0.58f, 0.58f } });   // the laugh is over: on her back, eyes on the ceiling
    // co_await narrate("Потом перестаёт.", Point { 0.12f, 0.12f });   // top left, off her hair on the pillow (w28 b p. 107)
    co_await kuni(Say { .text = "…у меня тоже дома кошка. Это я.", .kind = BubbleKind::THOUGHT, .at = Point { 0.3113f, 0.575f }, .width = 0.26f, .tailAt = Point { 0.525f, 0.475f } });   // under the caption, its centre not right of it: beside it at its height it was read first   // left of her face: she lies on her back in the middle

    auto crush = co_await pick<meeting::interlude2::Crush>(L, {
        { .text = "«Возможно, стоит выразить свои чувства прямо. Честность — основа…»", .pick = meeting::interlude2::CrushGrey {} },
        { .text = "«скажи прямо. кошка не сработала»", .pick = meeting::interlude2::CrushDirect {} },
        { .text = "«мужики тормоза. мой тоже»", .pick = meeting::interlude2::CrushMine {} },
    });

    page();
    if (isGrey(crush)) {
        panel({ .rect = { 0, 0, 1, 1 }, .bg = img::interlude2::grey_glove_pale, .focus = { 0.5f, 0.5f } });
        // her (grey) answer is said before crush's «ок»: the page showed only the «ок» (full-w6-B p. 58, both readers)
        co_await narrate("Ответ уходит сам: «Возможно, стоит выразить свои чувства прямо. Честность — основа…»", Point { 0.24f, 0.17f }, 0.3f);   // wider and left, over the dark wood: top right its bottom lay on the glove (w31 b p. 110)
        co_await narrate("В ответ: «ок». Всё. Правильный совет. Вежливый. Бесполезный.", Point { 0.2f, 0.88f }, 0.35f);
    } else if (std::holds_alternative<meeting::interlude2::CrushDirect>(crush)) {
        phoneBed({ 0, 0, 1, 0.5f }, sc::chat("00:52", { { "Kuni~", "скажи прямо. кошка не сработала" }, { "crush", "а если он скажет нет" }, { "Kuni~", "тогда он дурак, а ты свободна" } }), 1.f, { 0.5f, 0.5f }, CLOSE);   // the answer page turns the camera
        co_await kuni(Say { .text = "скажи прямо. кошка не сработала.", .at = Point { 0.4f, 0.15f }, .tailAt = Point { 0.5875f, 0.3625f } });   // to her mouth in the close-up
        // «а если он скажет нет» — «тогда он дурак…» is on the phone on the left: a box with it read it a third time (full-w5-B p. 58)
        // the bottom half was white (reader review full-w1-B): her own advice comes back to her
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::list::phone_bed, .focus = { 0.6f, 0.4f }, .zoom = 1.7f });
        co_await narrate("Отправила. Смотрит на свои же слова.", Point { 0.85f, 0.13f });   // top right, read first (layout pass 1)
        co_await kuni(Say { .text = "\"скажи прямо\" - легко сказать. я ему тоже ничего не говорю.", .kind = BubbleKind::THOUGHT, .at = Point { 0.45f, 0.25f }, .tailAt = Point { 0.728f, 0.585f } });   // left of and a bit under the caption: it covered «Отправила» (layout pass 1)
    } else {
        // her smile gone over «мой»: the plain bed shot was on the page before and is on the next one (Chess), the
        // ceiling one on the two before (Story.NoFrameIsStuckForThreePages)
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::list::phone_bed_worried, .focus = { 0.6f, 0.45f }, .zoom = 1.4f });
        // co_await narrate("Она пишет: «мужики тормоза. мой тоже».", Point { 0.871f, 0.146f });
        co_await narrate("Смотрит на слово «мой». Не стирает.", Point { 0.1427f, 0.1196f });
        phoneBed({ 0, 0.5f, 1, 0.5f }, sc::chat("00:53", { { "Kuni~", "мужики тормоза. мой тоже" }, { "crush", "твой??? 👀" } }), 1.f, { 0.5f, 0.5f }, CLOSE);
        co_await kuni(Say { .text = "…мой", .kind = BubbleKind::WHISPER, .at = Point { 0.55f, 0.15f }, .tailAt = Point { 0.6375f, 0.25f } });   // to her mouth in the close-up
    }
    co_return crush;
}

}   // namespace story

KN_SANDBOX(inv2_crush) {
    story::Ledger L;
    co_await story::inv2Crush(L);
}
