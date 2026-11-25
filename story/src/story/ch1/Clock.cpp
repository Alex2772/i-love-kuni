// 1.8 «03:47». He crosses the hall, the clock still says 03:47 and the pendulum is still. «Они всегда стояли.» The last
// panel of the chapter: the cat on the clock looks straight at the reader.
#include "Scenes.h"
#include "story/Achievements.h"
#include "story/images/Ch1.h"

using namespace kn;

namespace story {

Scene<> ch1Clock(const ch1::Maid& maid) {
    page();
    // the hall as a strip, then his question and her answer each in its own close frame (the author, w22 a): on the one
    // wide frame the tail of «Они сломаны?» ended at the chandelier, far from him
    panel({ .rect = { 0, 0, 1, 0.2f }, .bg = img::ch1::hall_morning, .focus = { 0.5f, 0.55f } });
    music("mystery");
    // co_await narrate("Он проходит через холл. Часы: 03:47. Маятник неподвижен.", Point { 0.865f, 0.325f }, 0.25f);   // wide enough for «неподвижен» in one piece
    panel({ .rect = { 0.5f, 0.2f, 0.5f, 0.25f }, .bg = img::ch1::hall_morning, .focus = { 0.6753f, 0.6202f }, .zoom = 3.3645f });   // him left of the middle, she on the right under his line (w22 a)
    co_await papik(Say { .text = "Они сломаны?", .at = Point { 0.825f, 0.225f }, .width = 0.35f, .tailAt = Point { 0.3625f, 0.2625f } });   // top right over the stairs, above her head, a short tail left to his (w22 a)
    panel({ .rect = { 0, 0.2f, 0.5f, 0.25f }, .bg = img::ch1::hall_morning, .focus = { 0.3772f, 0.5242f }, .zoom = 3.0474f });   // her, a step behind him (w22 a)
    co_await kuni(Say { .text = "Они всегда стояли.", .at = Point { 0.35f, 0.65f }, .tailAt = Point { 0.8125f, 0.4625f } });   // by her head in her own frame (w22 a)
    if (std::holds_alternative<ch1::MaidOk>(maid)) {
        co_await narrate("Она говорит это слишком ровно. Как строчку из книги.", Point { 0.22f, 0.86f });   // under her line in her frame (w22 a)
    }

    // his face in the frame under the dial: a trail off the frame left readers asking whose thought it is (w1–w3)
    panel({ .rect = { 0.5f, 0.45f, 0.5f, 0.55f }, .bg = img::ch1::clock_dial_papik_gloom, .focus = { 0.43f, 0.5f } });   // the left edge of the case in the frame: the dark wood is the cloud's, the moon stays clear (w32 a p. 57)
    sound("clock_tick");
    co_await papik(Say { .text = "Утро. А на часах ночь. Как у меня.", .kind = BubbleKind::THOUGHT, .at = Point { 0.65f, 0.2f }, .width = 0.375f, .tailAt = Point { 0.4f, 0.5f } });   // left of the moon dial: on it, the cloud hid the «night on the clock» (w32 a p. 57)   // into the top left corner of the case, a column: in the middle it hid the moon-phase dial, the «night on the clock» itself (w22 a); before: up on the dial over the hands, the trail down to his hair (a long one to his face was TAIL), clearly above «А если толкнуть?» across the gutter: at the bottom it was lower than «А если толкнуть?» read after it (w17 a)

    // ✋ the whole clock, the pendulum in the frame: the player tries it himself (kn::interact); it stands. Chapter 8 starts it
    panel({ .rect = { 0, 0.45f, 0.5f, 0.55f }, .bg = img::ch1::clock_cat, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "А если толкнуть?", .kind = BubbleKind::THOUGHT, .at = Point { 0.87f, 0.36f }, .width = 0.24f, .tailAt = Point { 1.05f, 0.76f } });   // on the wall right of the case, a column: it lay on the clock (w32 a p. 57)   // the whole cloud in its panel, above «тук»: under it, across the gutter, it was level with «Утро. А на часах ночь…» (w16 a)   // right of the pendulum: the tap and its hint (left of it) stay clear
    co_await interact(gesture::Tap { .zone = { 0.47f, 0.5f, 0.14f, 0.17f },
                                            // one swing, out and back, and it stops: «качнулся раз — и встал»
                                            .frames = { img::ch1::clock_cat_swing_r, img::ch1::clock_cat, img::ch1::clock_cat_swing_l,
                                                        img::ch1::clock_cat, img::ch1::clock_cat_swing_r, img::ch1::clock_cat },
                                            .sound = "pendulum_nudge",
                                            .overdo = gesture::Overdo { .at = 10, .achievement = achievements::FOUCAULT } }, "толкнуть маятник");   // a tick and a tock, and it stands
    co_await sfx("тук", Point { 0.75f, 0.55f });
    co_await narrate("Маятник качнулся раз — и встал. Кот смотрит.", Point { 0.25f, 0.88f }, 0.46f);   // left of his thought: wider, the English box ran under it
    // «на тебя» in the 3rd-person narration read as «кто ты?» (w7a p55, both readers): the reader is named
    // no Fx::DARK: the clock_cat art is the grey morning, darkened it read as night (w6a)
    // co_await narrate("И кот сидит на часах. Смотрит не на них — прямо на читателя.", Point { 0.35f, 0.85f });
}

}   // namespace story

KN_SANDBOX(ch1_clock) { co_await story::ch1Clock(story::ch1::MaidFree {}); }
