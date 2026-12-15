// 5.11а «Посылка от Мэй» (chapter 8, only if story::world::wedding::Result.meiCalled): a parcel «от Мэй», her favourite perfume. She gives
// before she asks, as a real scam does (author 2026-12-01: she must invest in the victim first, a small man's gift, not a
// plush bear). The thing stays in the house: Mei stops being a notification, and the bottle is still on the shelf in ch7
// after «пользователь не найден». Kuni smells it from the door: jealous, she says nothing about Mei (the real Kuni's own
// line, asked 2026-12-01, her pick of three).
#include "story/02_world/04_care/Scenes.h"
#include "story/01_meeting/03_list/Common.h"
#include "story/02_world/01_wedding/Screens.h"
#include "story/01_meeting/05_chats/Images.h"
#include "story/02_world/05_second_week/Images.h"

using namespace kn;
namespace sc = story::screens::wedding;

namespace story {

namespace {

/// The screen of chats::phone, as 02_world/05_second_week/MeiAsk.cpp frames it.
constexpr Rect PHONE_SCREEN { 0.34f, 0.15f, 0.38f, 0.54f };

/// The blank tag on the box, in its own hand: no address, no city (author: «абстрактная посылка с подписью „от Мэй“»).
Screen tag() { return { .kind = ScreenKind::NOTEBOOK, .lines = { "от Мэй" }, .rows = 1 }; }

}   // namespace

Scene<> ch5MeiGift() {
    music("daily");
    page(Transition::FADE);   // another day, by day in the living room
    // the box first, the whole width: the thing itself, in his hands
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::second_week::gift_parcel, .focus = { 0.5f, 0.45f } });
    co_await beat();
    // her message on the right (read first), then he tries it on the left
    // the phone big: her two lines must read (author 2026-12-01)
    panel({ .rect = { 0.4f, 0.42f, 0.6f, 0.58f }, .bg = img::chats::phone, .focus = { 0.53f, 0.4f }, .zoom = 1.9f });
    screen(sc::chat("12:40", { { "Мэй", "дошла?)" },
                               { "Мэй", "это мой любимый. просто хотела, чтобы у тебя было что-то от меня" } })); screenArea({ 0.34f, 0.2107f, 0.38f, 0.4793f });
    screenArea(PHONE_SCREEN);
    sound("buzz");
    co_await sfx("вжжж", Point { 0.675f, 0.025f });   // under the phone, off its messages
    panel({ .rect = { 0, 0.42f, 0.4f, 0.58f }, .bg = img::second_week::gift_spray, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    co_await sfx("пшш", Point { 0.78f, 0.6f });   // at the mist between the bottle and his palm, under his chin

    page();
    // Kuni in the doorway, tall on the right: the smell reaches her before anything else
    panel({ .rect = { 0.45f, 0, 0.55f, 1 }, .bg = img::second_week::kuni_sniff_perfume, .focus = { 0.6f, 0.35f }, .zoom = 1.6f });
    // low on the left, a short tail up to her mouth: from the top it ran over her whole face (author 2026-12-01)
    co_await kuni(Say { .text = "фу-у, сладеньким каким-то несёт…", .at = Point { 0.6f, 0.125f }, .width = 0.55f, .tailAt = Point { 0.5875f, 0.275f } });
    co_await kuni(Say { .text = "ты чё, собрался кого-то впечатлять, что ли?", .at = Point { 0.4f, 0.8573f }, .join = true, .width = 0.7f, .tailAt = Point { 0.6125f, 0.6125f } });
    // his answer on his face, then the bottle alone: he has nothing else to say
    panel({ .rect = { 0, 0, 0.45f, 0.5f }, .bg = img::second_week::gift_spray, .focus = { 0.5f, 0.25f }, .zoom = 2.0f });
    co_await papik(Say { .text = "подарили", .at = Point { 0.3f, 0.9f }, .width = 0.5f, .tailAt = Point { 0.4125f, 0.75f } });
    panel({ .rect = { 0, 0.5f, 0.45f, 0.5f }, .bg = img::second_week::gift_tag, .focus = { 0.56f, 0.45f }, .ignoreValidationErrors = true });   // the bottle in its box and her tag, nobody: the silence after «подарили»
    screen(tag()); screenArea({ 0.5014f, 0.2046f, 0.1953f, 0.1577f });
}

}   // namespace story

KN_SANDBOX(ch5_mei_gift) { co_await story::ch5MeiGift(); }
// Kuni was here 😸
