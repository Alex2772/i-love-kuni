// I.5 «Рассвет». She returns to the living room: he sleeps with his mouth open and the phone on his chest, `0 новых`.
// She sits on the floor by the sofa, her head by his hand. The morning (ch2): his hand is in her hair.
#include "story/01_meeting/01_rain/Scenes.h"
#include "story/01_meeting/02_interlude1/Images.h"

using namespace kn;

namespace story {

Scene<> inv1Dawn(const meeting::interlude1::Pubert& pubert) {
    page();
    // he alone: she sits down only in the next panel (w2a, item 13; floor_sleep `- needs: floor_sleep_empty`)
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::interlude1::floor_sleep_empty, .focus = { 0.55f, 0.35f } });
    music("night_kuni");
    co_await narrate("Телефон у него на груди. «3 непрочитанных».", Point { 0.78f, 0.0846f }, 0.3f);   // not «На экране»: the phone lies face down, small, the screen is not seen (w20 a)   // the right box first: nothing after it to its right or above (Story.NoBoxRightOfOrAboveAnEarlierOne)

    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::interlude1::floor_sleep, .focus = { 0.45f, 0.6f }, .zoom = 1.8f });
    fx(Fx::VIGNETTE);
    if (std::holds_alternative<meeting::interlude1::PubertGaveIn>(pubert)) {
        co_await kuni(Say { .text = "Он никому не отвечает. А мне — десятки. И от этого не лучше.", .kind = BubbleKind::THOUGHT, .at = Point { 0.87f, 0.17f }, .width = 0.28f, .tailAt = Point { 0.86f, 0.42f } });   // up and right onto the curtains, off the phone on his chest (w22 a); in her panel, as below
    } else {
        co_await kuni(Say { .text = "Он никому не отвечает. Мне, наверное, тоже лучше никому.", .kind = BubbleKind::THOUGHT, .at = Point { 0.87f, 0.17f }, .width = 0.28f, .tailAt = Point { 0.86f, 0.42f } });   // up and right onto the curtains, off the phone on his chest (w22 a); in her own panel over her head, the trail down to her: in his panel with the trail off the edge it was read as nobody's (w20 a)
    }
    // the hand hangs at the left, her head lies by his hip (w3a, item 2); her whisper by her own head
    co_await kuni(Say { .text = "Тёплый", .kind = BubbleKind::WHISPER, .at = Point { 0.6597f, 0.65f }, .tailAt = Point { 0.8125f, 0.575f } });
    co_await narrate("Первый тёплый стул в доме.", Point { 0.1825f, 0.8633f });
}

}   // namespace story

KN_SANDBOX(inv1_dawn) { co_await story::inv1Dawn(story::meeting::interlude1::PubertNo {}); }
