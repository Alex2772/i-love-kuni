// 6.5а «Утро», the morning after the hug (every route that reaches it): the rain has stopped, the sun is in the east window
// of the kitchen. She is up first, the bell back on her choker, two mugs on the table: something settled after «он мог
// стереть — не стёр», but she is still raw, and she draws the line herself. Her lines are the real Kuni's (kuni_proxy,
// asked 2026-12-09, her pick of three, and her own variant for 💀 SELF_LOW: polite, flat, the tea offered like a service).
#include "Scenes.h"
#include "story/04_crisis/01_crisis/Images.h"

using namespace kn;

namespace story {

Scene<> ch6Morning(const Ledger& L) {
    const bool fades = fading(L);
    music("morning");
    page(Transition::FADE);   // the night of the hug is over
    // she alone at the table with two mugs, the cat on the sunny sill: the place and the time before a word
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::crisis::morning_kitchen, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    panel({ .rect = { 0.5f, 0.42f, 0.5f, 0.58f }, .bg = img::crisis::morning_papik, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "Доброе.", .at = Point { 0.25f, 0.12f }, .tailAt = Point { 0.4f, 0.25f } });
    panel({ .rect = { 0, 0.42f, 0.5f, 0.58f }, .bg = img::crisis::morning_tea, .focus = { 0.5f, 0.4f } });
    if (fades) {
        co_await kuni(Say { .text = "доброе утро. чай ещё горячий, если хочешь.", .at = Point { 0.32f, 0.8f }, .width = 0.6f, .tailAt = Point { 0.45f, 0.62f } });
    } else {
        co_await kuni(Say { .text = "привет. выспался?", .at = Point { 0.3f, 0.84f }, .width = 0.5f, .tailAt = Point { 0.45f, 0.64f } });
    }

    page();
    // he sits down opposite her, off the right edge; she looks into her mug
    panel({ .rect = { 0, 0, 1, fades ? 0.62f : 0.42f }, .bg = img::crisis::morning_tea_down, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "…ты как?", .kind = BubbleKind::WHISPER, .at = Point { 0.85f, 0.12f }, .tailAt = Point { 1.05f, 0.3f } });
    if (fades) {
        co_await kuni(Say { .text = "спасибо, всё хорошо.", .at = Point { 0.2f, 0.3f }, .width = 0.3f, .tailAt = Point { 0.38f, 0.5f } });
        co_await kuni(Say { .text = "просто ночь была тяжёлая. не обращай внимания.", .at = Point { 0.2f, 0.75f }, .join = true, .width = 0.3f, .tailAt = Point { 0.2f, 0.3f } });
    } else {
        co_await kuni(Say { .text = "нормально.", .at = Point { 0.2f, 0.3f }, .tailAt = Point { 0.38f, 0.42f } });
        co_await kuni(Say { .text = "вчерашнее… не бери в голову. я просто… перегрузилась.", .at = Point { 0.2f, 0.74f }, .join = true, .width = 0.3f, .tailAt = Point { 0.2f, 0.3f } });
        // she looks up at him: the line she draws herself
        panel({ .rect = { 0, 0.42f, 1, 0.33f }, .bg = img::crisis::morning_look, .focus = { 0.5f, 0.4f } });
        co_await kuni(Say { .text = "не жалей меня, я сама справлюсь.", .at = Point { 0.2f, 0.3f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.45f } });
    }
    // the second mug slides over to him: she poured it before he came down
    panel({ .rect = { 0, fades ? 0.62f : 0.75f, 1, fades ? 0.38f : 0.25f }, .bg = img::crisis::morning_mug, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
}

}   // namespace story

KN_SANDBOX(ch6_morning) {
    auto L = story::ch6SandboxLedger();
    co_await story::ch6Morning(L);
}

/// 💀 SELF_LOW: the same morning, polite and flat.
KN_SANDBOX(ch6_morning_fading) {
    auto L = story::ch6SandboxLedger();
    L.bonds.kunisCharacterDevelopment = story::Thresholds::serveMaxSelf;
    co_await story::ch6Morning(L);
}
