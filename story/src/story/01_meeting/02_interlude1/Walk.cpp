// I.1 «Обход». She does not sleep, she walks the house barefoot and touches things; every panel is one object and one
// thought. The mirror: the reflected ear twitches half a second LATER (she does not notice, the player may).
#include "story/01_meeting/01_rain/Scenes.h"
#include "story/01_meeting/02_interlude1/Images.h"

using namespace kn;

namespace story {

Scene<> inv1Walk() {
    page(Transition::FADE);   // the next night: «Ночь.» opens the page now, the jump goes through the black (w22 a, Story.TimeJumpsFadeToBlack)
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::interlude1::chairs, .focus = { 0.5f, 0.45f } });
    // the night after ch1's morning: she wears the uniform she found that morning (w6a: «какая это ночь?»)
    // co_await narrate("Следующая ночь. Луна в окнах. Дом спит. Она — нет.", Point { 0.8864f, 0.15f });
    // co_await narrate("Ночь. В окнах луна.", Point { 0.88f, 0.14f }, 0.2f);   // the scene first, in the first corner: bottom left it was read after her thought (w22 a); the light on the table is the moon: after the night title both readers took it for a sunny day (w20 a)
    co_await kuni(Say { .text = "Большая. Зачем одному человеку столько места?", .kind = BubbleKind::THOUGHT, .at = Point { 0.475f, 0.325f }, .width = 0.28f, .tailAt = Point { 0.6375f, 0.5375f } });   // a step left and down: under and left of the caption (w22 a); on the wall over her head: top left its trail stopped far from her (w17 a)

    panel({ .rect = { 0.4f, 0.4f, 0.6f, 0.3f }, .bg = img::interlude1::chairs, .focus = { 0.48f, 0.5f }, .zoom = 1.8f });
    // co_await narrate("Двенадцать стульев. Она садится на каждый по очереди.", Point { 0.775f, 0 });
    co_await kuni(Say { .text = "Раз. Два. Три…", .kind = BubbleKind::THOUGHT, .at = Point { 0.55f, 0.775f }, .tailAt = Point { 0.825f, 0.5875f } });

    panel({ .rect = { 0, 0.4f, 0.4f, 0.3f }, .bg = img::interlude1::chairs_gloom_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f });   // the gloom over her head in the frame (w8a p57)
    co_await kuni(Say { .text = "…двенадцать. Ни один, блядь, не тёплый.", .kind = BubbleKind::THOUGHT, .at = Point { 0.35f, 0.87f }, .tailAt = Point { 0.5f, 0.55f } });   // below her face, off the hatching above it

    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::interlude1::trash, .focus = { 0.5471f, 0.492f }, .zoom = 1.1041f });
    // co_await narrate("На кухне в мусорке — пакет из доставки. Пустой контейнер, вилка.", Point { 0.8754f, 0.3789f });
    co_await sfx("клац", Point { 0.6f, 0.15f });   // the bin lid (full-w8 leftovers), over the lid in her hand
    co_await kuni(Say { .text = "Он это жрал? Бедолага.", .kind = BubbleKind::THOUGHT, .at = Point { 0.76f, 0.6f }, .width = 0.2f, .tailAt = Point { 0.9f, 0.3f } });   // at her arm at the lid (right edge): an off-frame trail spilled past the page (w5a); right by her arm, not across the frame from the left (layout pass 2)

    page();
    // The mirror across the top, then the bottom row right to left: she turns round, then the object of attention (his
    // door, which she saw behind her), with focus lines drawn into the picture; «Хм» is her reaction, after the door in the
    // reading path (docs/STORY_API.md «Панель с объектом внимания»). The door was a full-height column on the left and was read
    // second, «Хм» before she turned (w7a p58).
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::interlude1::mirror_late, .focus = { 0.6f, 0.4f } });
    co_await narrate("Трогает ухо. В отражении ухо дёргается. Чуть позже.", Point { 0.18f, 0.76f }, 0.3f);   // wider: the English box ran down over the panel below (layout pass 1)

    panel({ .rect = { 0.4f, 0.5f, 0.6f, 0.5f }, .bg = img::interlude1::mirror_turn, .focus = { 0.5f, 0.55f } });
    co_await kuni(Say { .text = "Мм. Это я?", .kind = BubbleKind::THOUGHT, .at = Point { 0.825f, -0.0115f }, .width = 0.325f, .tailAt = Point { 0.7625f, 0.1875f } });
    co_await narrate("Что-то за спиной. Она оборачивается.", Point { 0.3104f, 0.875f });

    panel({ .rect = { 0, 0.5f, 0.4f, 0.5f }, .bg = img::interlude1::mirror_door, .focus = { 0.48f, 0.6f } });
    fx(Fx::FOCUS);
    co_await kuni(Say { .text = "Хм", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.92f }, .tailAt = Point { 1.05f, 0.92f } });   // she looks at the door from the panel on the right: by its border, a short trail
}

}   // namespace story

KN_SANDBOX(inv1_walk) { co_await story::inv1Walk(); }
// Kuni was here 😸
