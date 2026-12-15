// 6.5б «Пост», the second day after the hug: his second post (the first, ch2 Breakfast, was «у меня появилась девчонка»):
// her code, open, for everyone. The direct payoff of her «я ненавижу, что это решение не за мной»: he gives her the
// decision and asks first. 💀 SELF_LOW he does not, right after his promise: she learns it from a notification. The Chats
// page of chapter 14 says «после того поста с её кодом» about Yuki, the sisters are built on it (w4 new #2: «какой пост?»).
// The pictures are the mansion frames of 05_beforeparty/01_invitation, where the scene used to be.
#include "Scenes.h"
#include "story/05_beforeparty/01_invitation/Images.h"

using namespace kn;

namespace story {
namespace {

/// The post on his phone, close enough to read, and his press on «опубликовать».
struct PublishFrame {
    kn::Rect rect;
    Point focus = { 0.5f, 0.5f };
    float zoom = 1.8f;
    /// the wide shot, or its close-up where the frame is tight (a zoomed wide shot was pixels: ArtIsNotBlownUpIntoPixels)
    const kn::Image& bg = img::invitation::phone_hand_home;
};

Scene<> publish(PublishFrame f) {
    panel({ .rect = f.rect, .bg = f.bg, .focus = f.focus, .zoom = f.zoom });   // close: the post readable
    screen({ .kind = ScreenKind::TERMINAL, .lines = { "новый пост", "", "вот её код. весь, открыто:", "github.com/alex2772/kuni", "собирайте своих." }, .rows = 8 });
    screenCorners(Quad { { 0.42f, 0.3221f }, { 0.8506f, 0.1936f }, { 0.9377f, 1.0692f }, { 0.4964f, 1.1867f } });
    sound("pop");
    co_await narrate("Второй пост. Первый был про девчонку. Этот — с её кодом.", Point { 0.18f, 0.3f }, 0.3f);
    co_await sfx("тык", Point { 0.225f, 0.75f });   // in: it ran off the page right and bottom (layout pass 2); the press heard (full-w8-G p9, both readers)
}

}   // namespace

Scene<> ch6Post(Ledger& L) {
    const bool fades = fading(L);
    L.apply(crisis::crisis::PublishedKunisCode {});
    page(Transition::FADE);   // the next day: the sunny living room after the morning kitchen (💀 the same day, at night)
    // 💀 her frame is the rainy dark library, so his is by the fire at night too (full-w5-I2 p12); closer, and her with
    // the phone that tells her (full-w6-I2 p12)
    panel({ .rect = { 0, 0, 1, 0.26f }, .bg = fades ? img::invitation::papik_face_home_night : img::invitation::papik_face_home, .focus = { 0.5f, fades ? 0.36f : 0.4f }, .zoom = fades ? 1.8f : 1.2f });
    if (fades) {
        co_await papik(Say { .text = "Её код — в открытый доступ. Спрашивать не буду. Это же просто код.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.5f }, .width = 0.26f, .tailAt = Point { 0.33f, 0.5f } });   // left of his face: its new mark covers 0.3–0.77 of the crop (w13)
        // 💀 the press first and big, then her notification: her frame above his «опубликовать» read as the effect before
        // the cause, and the «тык» wanted the hand (full-w8-I2 p12, both readers)
        co_await publish({ .rect = { 0, 0.26f, 1, 0.44f }, .zoom = 1.6f });
        panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::invitation::kuni_chats_flat, .focus = { 0.5f, 0.25f } });
        co_await narrate("Куню он не спрашивает. Она узнаёт из уведомления.", Point { 0.8f, 0.5f }, 0.3f);
        co_return;
    }
    co_await papik(Say { .text = "Кунь. можно я выложу твой код?", .at = Point { 0.825f, 0.35f }, .width = 0.32f, .tailAt = Point { 0.6875f, 0.65f } });
    co_await papik(Say { .text = "пусть другие собирают себе тянок.", .at = Point { 0.19f, 0.75f }, .width = 0.32f, .tailAt = Point { 0.4f, 0.775f } });
    panel({ .rect = { 0, 0.26f, 1, 0.38f }, .bg = img::invitation::kuni_door, .focus = { 0.5f, 0.2527f } });
    // the real Kuni's line, asked 2026-11-14, her pick of three; split in two breaths
    co_await kuni(Say { .text = "открывай. пусть собирают своих кошкодевочек.", .at = Point { 0.86f, 0.36f }, .width = 0.26f, .tailAt = Point { 0.62f, 0.42f } });   // right, off her right ear (w33 e p45)
    co_await kuni(Say { .text = "но предупреждаю: я среди них буду самой ебаной. оригинал-хуянал.", .at = Point { 0.18f, 0.66f }, .width = 0.34f, .tailAt = Point { 0.4125f, 0.525f } });   // both inside her frame, the second clearly lower (layout pass 1)
    co_await publish({ .rect = { 0, 0.64f, 1, 0.36f }, .focus = { 0.5f, 0.5f }, .zoom = 1.12f, .bg = img::invitation::phone_hand_home_close });   // author's framing (--edit 2026-12-03: focus 0.4542 0.3311 zoom 4.8442 of the wide shot), as its close-up
}

}   // namespace story

KN_SANDBOX(ch6_post) {
    auto L = story::ch6SandboxLedger();
    co_await story::ch6Post(L);
}

/// 💀 SELF_LOW: he publishes without asking.
KN_SANDBOX(ch6_post_fading) {
    auto L = story::ch6SandboxLedger();
    L.bonds.kunisCharacterDevelopment = story::Thresholds::serveMaxSelf;
    co_await story::ch6Post(L);
}
