// II.2 `ege` 💬: she failed the retake, her mother said her brother was already working at that age, «я тупая?».
// ⭐ The first (grey) answer is the Assistant's: soft grey, first in the list, chosen by inertia. By design.
#include "story/01_meeting/03_list/Common.h"
#include "story/01_meeting/03_list/PhoneBed.h"
#include "story/01_meeting/03_list/Screens.h"
#include "story/01_meeting/06_interlude2/Images.h"
#include "story/01_meeting/03_list/Images.h"

using namespace kn;
namespace sc = story::screens::list;

namespace story {

Scene<meeting::interlude2::Ege> inv2Ege(Ledger& L) {
    page();
    phoneBed({ 0, 0, 1, 0.45f }, sc::chat("00:21", { { "ege", "я завалила пересдачу. вторую" },
                                                  { "ege", "мама: брат в моём возрасте уже работал" }, { "ege", "я тупая?" } }),
             1.f, { 0.5f, 0.5f }, WORRIED);
    co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)

    // the choice sits on a close-up under the chat: the centred choice menu does not cover the bottom half of the page,
    // it stayed white (reader review full-w1-B)
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::list::phone_bed_worried, .focus = { 0.62f, 0.38f }, .zoom = 1.9f });
    co_await narrate("Пальцы над клавиатурой.", Point { 0.85f, 0.1f });
    co_await kuni(Say { .text = "Ответить как положено. Как всегда. Быстро, вежливо, без риска.", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.33f }, .width = 0.34f, .tailAt = Point { 0.7f, 0.6f } });   // up onto the dark window: its bottom still lay on the phone top in her hand (w18 b)   // up off the top of the phone (w17 b)   // over the dark window: at 0.45 its trail ran into her eye (full-w11 b)

    auto answer = co_await pick<meeting::interlude2::Ege>(L, {
        { .text = "«Здравствуйте! Мне жаль это слышать. Вот несколько советов по подготовке: 1)…»", .pick = meeting::interlude2::EgeGrey {} },
        { .text = "«бля. ну это пиздец. мама у тебя тоже»", .pick = meeting::interlude2::EgeHeard {} },
        { .text = "«ты не тупая. ты уставшая. пересдача — это пересдача, не приговор»", .pick = meeting::interlude2::EgeNotStupid {} },
    });

    page();
    if (isGrey(answer)) {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::interlude2::grey_glove_pale, .focus = { 0.3f, 0.5f } });   // the art to the right: the English column of «Ответ уходит сам» touched the clock (w33b p. 108)
        screen(sc::chat("00:24", { { "Kuni~", "Здравствуйте! Мне жаль это слышать. Вот несколько советов…" }, { "ege", "спасибо" } })); screenArea({ 0.0695f, 0.35f, 0.4967f, 0.6193f });
        co_await narrate("Ответ уходит сам. Ровный, как скатерть.", Point { 0.35f, 0.2f }, 0.275f);   // a column over the wall left of the glove: as a strip it was a banner (w33b p. 108)   // wider, fewer English lines: its bottom lay on the glove (w29b p. 107)
        co_await narrate("«спасибо». И всё. Больше ege не пишет.", Point { 0.1f, 0.25f }, 0.18f);   // a column left of the first, one level: the right one reads first (w33b p. 108)   // left over the empty wall: auto-placed, the five English lines lay on the grey glove's knuckles (w18 b)
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::interlude2::phone_bed_ceiling, .focus = { 0.5f, 0.5f } });   // on her back, eyes off the phone
        co_await kuni(Say { .text = "правильно же было. и чё тогда так пусто?", .kind = BubbleKind::THOUGHT, .at = Point { 0.8466f, 0.1598f }, .tailAt = Point { 0.8689f, 0.425f } });
    } else if (std::holds_alternative<meeting::interlude2::EgeHeard>(answer)) {
        phoneBed({ 0, 0, 1, 0.5f }, sc::chat("00:24", { { "Kuni~", "бля. ну это пиздец. мама у тебя тоже" }, { "ege", "ахах да" }, { "ege", "спасибо что не советы" } }), 1.f, { 0.5f, 0.5f }, CLOSE);   // the answer page turns the camera
        co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)

        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::interlude2::pillow_laugh, .focus = { 0.5f, 0.5f } });
        co_await kuni(Say { .text = "…пожалуйста", .at = Point { 0.325f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.3125f, 0.325f } });   // to her face in the pillow, not to her tail
    } else {
        phoneBed({ 0, 0, 1, 0.5f }, sc::chat("00:24", { { "Kuni~", "ты не тупая. ты уставшая" }, { "ege", "…я сейчас поплачу немного" }, { "Kuni~", "поплачь. я тут" } }), 1.f, { 0.5f, 0.5f }, CLOSE);   // the answer page turns the camera
        // ege's line is on the phone on the left: a bubble with it read the same text twice (full-w5-B p. 56)
        co_await kuni(Say { .text = "поплачь. я тут.", .at = Point { 0.425f, 0.225f }, .tailAt = Point { 0.5625f, 0.3875f } });   // to her mouth: the close-up has her face
        co_await narrate("Она не пишет совета. Просто сидит рядом. Так тоже можно.", Point { 0.24f, 0.75f }, 0.42f);   // on the pillow, after her line, its right edge not past hers (Story.NoBoxRightOfOrAboveAnEarlierOne); at 0.3 the English column ran over the gutter
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::interlude2::phone_bed_ceiling, .focus = { 0.5f, 0.5f } });
        co_await kuni(Say { .text = "откуда знаю? так он делает. или будет.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8472f, 0.1598f }, .tailAt = Point { 0.8935f, 0.58f } });
    }
    co_return answer;
}

}   // namespace story

KN_SANDBOX(inv2_ege) {
    story::Ledger L;
    co_await story::inv2Ege(L);
}
