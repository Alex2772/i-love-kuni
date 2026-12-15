// 1.6 «Рубашка на ночь». She sleeps in the armchair in his shirt, he covers her with a plaid. The hand above her head:
// to stroke or not is not a choice, the panel breaks off. He falls asleep on the sofa, not at the laptop.
#include "Scenes.h"
#include "story/01_meeting/01_rain/Images.h"

using namespace kn;

namespace story {

Scene<> ch1Night(const meeting::rain::Lap& lap) {
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::rain::armchair, .focus = { 0.5f, 0.45f } });
    music("tender");
    if (std::holds_alternative<meeting::rain::LapStay>(lap)) {
        co_await narrate("Она засыпает на его коленях. Он ещё долго боится пошевелиться.", Point { 0.19f, 0.19f }, 0.36f);   // wider, so the three boxes of the column no longer overlap (layout pass 1, 2)
        co_await narrate("Потом всё-таки перекладывает её в кресло. Она не просыпается.", Point { 0.19f, 0.585f }, 0.36f);   // lower: it touched the caption above (layout pass 2)
    } else {
        // co_await narrate("Засыпает в кресле. В его рубашке.", Point { 0.1689f, 0.2213f });
    }
    // co_await narrate("Уши подрагивают во сне.", Point { 0.1636f, 0.95f });
    co_await sfx("дёрг", Point { 0.72f, 0.1f });   // by her ears (w8a p51)

    panel({ .rect = { 0.35f, 0.45f, 0.65f, 0.3f }, .bg = img::rain::hand_hover, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "Погладить?", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.36f }, .width = 0.4f, .tailAt = Point { 0.25f, -0.05f } });   // a step left and down, off his reaching forearm (w20 a)   // by his hand, the trail up to him off the top (w5a: off the left it read as hers)
    fx(Fx::DOTS);

    panel({ .rect = { 0, 0.45f, 0.35f, 0.3f }, .bg = img::rain::hand_hover, .focus = { 0.5f, 0.7f }, .zoom = 2.f });
    co_await papik(Say { .text = "…", .kind = BubbleKind::THOUGHT, .at = Point { 0.5f, 0.3f }, .tailAt = Point { 0.5f, -0.05f } });

    panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = img::rain::sofa_sleep, .focus = { 0.68f, 0.45f }, .zoom = 1.3f });
    fx(Fx::DARK);
    co_await narrate("Впервые за долгое время он засыпает не за ноутбуком.", Point { 0.8529f, 0.5102f });
    co_await sfx("хррр…", Point { 0.42f, 0.42f });   // he is asleep, heard (full-w8 leftovers): over his open mouth, off his face
    // co_await narrate("На диване напротив. Сидя. С открытым ртом.", Point { 0.1483f, 0.3495f });
}

}   // namespace story

KN_SANDBOX(ch1_night) { co_await story::ch1Night(story::meeting::rain::LapStay {}); }
// Kuni was here 😸
