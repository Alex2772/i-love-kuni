// After the credits, only where Kuni lives: a notification from «ИТД» (docs/characters/itd-chan), the unread she left
// for later in her chats (Chats.cpp). The fox-girl sends it somewhere at night; Kuni blushes, her ears go up, she hides
// her phone from him and says one line with «~» (the real Kuni's). Nothing is explained: a cliffhanger, nothing explicit.
// On the canonical 🐾 the stinger opens with a black title card «Через месяц...» (author 2026-11-14: the ИТД frame needed
// «через месяц после действий игры» before it; then: no art, no panels, just the black page with the caption).
#include "Parts.h"
#include "story/images/Ch7.h"

using namespace kn;

namespace story {

Scene<> stinger(const Ledger& L, EndingId id) {
    stopMusic();   // the cliffhanger is silent: the song of the credits ends with them (the author, 2026-11-21)
    if (id == EndingId::PAW) co_await chapter({ .title = "Через месяц..." });   // a time-skip card, like «Ночь» / «День»
    page();
    // her, first: somebody somewhere at night types a message (red neon, the loose white t-shirt, the choker without a bell)
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::ch7::itd_night, .focus = { 0.5f, 0.45f } });
    co_await sfx("тык", Point { 0.7f, 0.78f });   // in: the English «TAP» was cut by the page right (layout pass 3)
    // his phone, Kuni on its screen: the banner with the fox on top, her own phone pressed to her chest
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = look(L, img::ch7::stinger_blush, img::ch7::stinger_blush_pink, img::ch7::stinger_blush_conf, img::ch7::stinger_blush_conf_pink),
            .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    sound("buzz");
    // co_await narrate("Уведомление. «ИТД».", Point { 0.79f, 0.12f }, 0.34f);   // wider: «уведомле-ние» broke (layout pass 1)   // the banner is too small for a screen() of its own
    co_await kuni(Say { .text = "~ это так, ничего интересного~", .at = Point { 0.2f, 0.37f }, .tailAt = Point { 0.47f, 0.43f } });   // under the sweat drops, to her cheek: it ended on them (w34 e p97)
}

}   // namespace story

KN_SANDBOX(stinger) { co_await story::stinger(story::Ledger {}, story::EndingId::PAW); }
