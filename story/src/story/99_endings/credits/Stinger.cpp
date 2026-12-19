// After the credits, only where Kuni lives: a notification from «ИТД» (docs/characters/itd-chan), the unread she left
// for later in her chats (Chats.cpp). The fox-girl sends it somewhere at night; Kuni blushes, her ears go up, she hides
// her phone from him and says one line with «~» (the real Kuni's). Nothing is explained: a cliffhanger, nothing explicit.
// On 🐾 the stinger opens with «Через месяц...» and follows the notification inside the mansion.
#include "story/01_meeting/03_list/Images.h"
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/06_finale/03_morning/Images.h"
#include "story/99_endings/credits/Images.h"

using namespace kn;

namespace story {

namespace {

Scene<> pawStinger() {
    co_await chapter({ .title = "Через месяц..." });
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::list::phone_flat, .focus = { 0.5f, 0.25f } });
    screen(screens::invitation::phone({}, { { "ИТД", {} } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.81f, 0.2f });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::morning::m_hand_smile, .focus = { 0.48f, 0.43f } });
    co_await kuni(Say { .text = "~ это так, ничего интересного~", .at = Point { 0.81f, 0.3f }, .width = 0.25f,
                        .tailAt = Point { 0.65f, 0.4f } });
}

}   // namespace

Scene<> stinger(const Ledger& L, EndingId id) {
    stopMusic();   // the cliffhanger is silent: the song of the credits ends with them (the author, 2026-11-21)
    if (id == EndingId::PAW) {
        co_await pawStinger();
        co_return;
    }
    page();
    // her, first: somebody somewhere at night types a message (red neon, the loose white t-shirt, the choker without a bell)
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::credits::itd_night, .focus = { 0.5f, 0.45f } });
    co_await sfx("тык", Point { 0.7f, 0.78f });   // in: the English «TAP» was cut by the page right (layout pass 3)
    // his phone, Kuni on its screen: the banner with the fox on top, her own phone pressed to her chest
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::credits::stinger_blush,
            .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    sound("buzz");
    // co_await narrate("Уведомление. «ИТД».", Point { 0.79f, 0.12f }, 0.34f);   // wider: «уведомле-ние» broke (layout pass 1)   // the banner is too small for a screen() of its own
    co_await kuni(Say { .text = "~ это так, ничего интересного~", .at = Point { 0.2f, 0.37f }, .tailAt = Point { 0.3724f, 0.4451f } });   // under the sweat drops, to her cheek: it ended on them (w34 e p97)
}

}   // namespace story

KN_SANDBOX(stinger) { co_await story::stinger(story::Ledger {}, story::EndingId::PAW); }
