// 7.9 «Не на два дня», the first evening (only back from Moscow, nika ≥ Thresholds::nikaMoveTalk; Thursday of week 2): «приезжай
// ещё. только не на два дня» — and he answers on the spot (owner, 2026-12-14: silence is «не по-взрослому»): the surprise,
// what he would leave, the struggle with himself, each on panels of its own, then «дай мне подумать пару дней». No boss
// tonight: they wait for the Saturday after the party (06_finale/02_saturday/Saturday.cpp, MoveFight.cpp).
// «не сейчас»: «ладно.» «извини, я действительно чёт поторопилась.» — she takes it back (nikaNotNow).
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/05_beforeparty/02_irina/Images.h"
#include "story/05_beforeparty/10_not_two_days/Images.h"
#include "story/05_beforeparty/05_one_shirt/Images.h"
#include "story/05_beforeparty/03_yara_garage/Images.h"
#include "story/05_beforeparty/06_homebody/Images.h"

using namespace kn;

namespace story {
namespace {

/// What goes through him before the answer (the owner, 2026-12-14: surprise, what he would leave, the struggle with
/// himself): his thoughts alone, nobody else is in the flat. Existing frames only. → what he answers her.
Scene<beforeparty::not_two_days::MoveTalk> theOffer(Ledger& L) {
    page();
    // what he would leave: the street from his window, the home, then the yard with the swings he has only just come back to
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::homebody::window_street, .focus = { 0.5f, 0.5f }, .tone = Tone::MONO });
    // both trails down off the frame: he stands at the window, under the camera (Story.ThoughtHasItsThinker)
    co_await papik(Say { .text = "А тут что останется?", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.35f }, .width = 0.3f, .tailAt = Point { 0.84f, 1.05f } });
    co_await papik(Say { .text = "Дом, из которого я только начал выходить.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.675f }, .width = 0.34f, .tailAt = Point { 0.24f, 1.05f } });
    panel({ .rect = { 0, 0.34f, 1, 0.66f }, .bg = img::homebody::yard_swings, .focus = { 0.45f, 0.5f }, .tone = Tone::MONO });
    co_await papik(Say { .text = "Качели. Барсук. Пятницы.", .kind = BubbleKind::THOUGHT, .at = Point { 0.625f, 0.1136f }, .width = 0.275f, .noTail = true });

    // the struggle: Moscow is nobody he knows, and her on the laptop waiting for a word
    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::yara_garage::papik_face2_flat_gloom, .focus = { 0.5f, 0.55f } });
    co_await papik(Say { .text = "Москва. Чужой город. Никого, кроме неё.", .kind = BubbleKind::THOUGHT, .at = Point { 0.22f, 0.2f }, .width = 0.34f, .tailAt = Point { 0.4f, 0.5f } });
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::one_shirt::nika_call_flat_serious_close, .focus = { 0.5f, 0.5f } });
    co_await nika(Say { .text = "ну?", .at = Point { 0.2f, 0.2f }, .width = 0.2f, .tailAt = Point { 0.3375f, 0.2875f } });   // her voice from the laptop: the tail to it
    // said at once: two days to think, or not now
    co_return co_await choose<beforeparty::not_two_days::MoveTalk>(L, {
        { .text = "«слушай. дай мне подумать пару дней»", .pick = beforeparty::not_two_days::MoveThink {} },
        { .text = "«не сейчас»", .pick = beforeparty::not_two_days::MoveNotNow {} },
    });
}

/// «дай мне подумать»: she gives him the two days, and alone in her kitchen counts them: this is not a «нет».
Scene<> nikaWaits() {
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::not_two_days::nika_kitchen_said, .focus = { 0.4f, 0.45f }, .zoom = 1.3f });
    co_await nika(Say { .text = "…два дня.", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.2f }, .width = 0.26f, .tailAt = Point { 0.45f, 0.35f } });
    co_await nika(Say { .text = "Это не «нет».", .kind = BubbleKind::THOUGHT, .at = Point { 0.725f, 0.45f }, .join = true, .width = 0.22f, .noTail = true });
    // and the two days hold the party: his desk again, the shirt still not put away
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::not_two_days::desk_evening, .focus = { 0.5345f, 0.4712f }, .zoom = 1.1041f });
    co_await papik(Say { .text = "Два дня. И тусич у Барсука — посередине.", .kind = BubbleKind::THOUGHT, .at = Point { 0.74f, 0.72f }, .width = 0.3f, .tailAt = Point { 0.2375f, 0.55f } });
}

/// «не сейчас» (the author, 2026-12-12): as her «ну да.» to his «посмотрим» (05_one_shirt/Nika.cpp), plain: she takes her «только не
/// на два дня» back, and alone in her kitchen knows she said it out loud for nothing.
Scene<> nikaNotNow() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::one_shirt::nika_call_flat_sad, .focus = { 0.4f, 0.45f } });
    co_await nika(Say { .text = "ладно.", .at = Point { 0.825f, 0.45f }, .tailAt = Point { 0.7375f, 0.5f } });
    co_await nika(Say { .text = "извини, я действительно чёт поторопилась.", .at = Point { 0.82f, 0.78f }, .join = true, .width = 0.24f, .tailAt = Point { 0.817f, 0.467f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::not_two_days::nika_kitchen_never, .focus = { 0.4f, 0.48f }, .zoom = 1.3f });
    co_await nika(Say { .text = "…то есть «никогда».", .kind = BubbleKind::THOUGHT, .at = Point { 0.65f, 0.25f }, .width = 0.2f, .tailAt = Point { 0.45f, 0.35f } });
}

}   // namespace

/// Thursday evening: Nika asks «только не на два дня», he answers on the spot. The bosses and the ticket are the Saturday
/// after the party (06_finale/02_saturday/Saturday.cpp), so she waits: Move::WAITING.
Scene<beforeparty::not_two_days::Move> c7MoscowRelocation(Ledger& L) {
    music("nika_call");
    // the call right after her «тык» (NotTwoDays.cpp): she asks first, then hears what she has asked
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::one_shirt::nika_call_flat_smile_close, .focus = { 0.5f, 0.3f }, .zoom = 1.f });
    co_await nika(Say { .text = "приезжай ещё.", .at = Point { 0.8f, 0.2f }, .tailAt = Point { 0.6625f, 0.3625f } });
    co_await nika(Say { .text = "только не на два дня.", .at = Point { 0.78f, 0.62f }, .join = true, .width = 0.26f, .tailAt = Point { 0.8f, 0.2f } });
    // her side: she did not know she wanted it until she said it (docs/characters/nika «две чашки»)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::not_two_days::nika_kitchen_said, .focus = { 0.4f, 0.45f }, .zoom = 1.3f });
    co_await nika(Say { .text = "…я это вслух сказала?", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.2f }, .width = 0.26f, .tailAt = Point { 0.45f, 0.35f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::irina::papik_face2_flat, .focus = { 0.6f, 0.4f }, .zoom = 1.2f });
    co_await papik(Say { .text = "ты сейчас про переезд?", .at = Point { 0.17f, 0.55f }, .width = 0.26f, .tailAt = Point { 0.4f, 0.75f } });
    panel({ .rect = { 0.45f, 0.36f, 0.55f, 0.64f }, .bg = img::one_shirt::nika_call_flat_serious_close, .focus = { 0.5f, 0.5f }, .zoom = 1.3f });
    co_await nika(Say { .text = "ага. страшно?", .at = Point { 0.725f, 0.5f }, .tailAt = Point { 0.55f, 0.35f } });
    panel({ .rect = { 0, 0.36f, 0.45f, 0.64f }, .bg = img::yara_garage::papik_face2_flat_gloom, .focus = { 0.6f, 0.4f }, .zoom = 1.5f });
    co_await papik(Say { .text = "пиздец.", .at = Point { 0.28f, 0.1f }, .tailAt = Point { 0.38f, 0.25f } });

    const auto talk = co_await theOffer(L);
    // what he picked, said to her face
    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::irina::papik_face2_flat, .focus = { 0.5f, 0.42f } });
    if (std::holds_alternative<beforeparty::not_two_days::MoveNotNow>(talk)) {
        co_await papik(Say { .text = "не сейчас", .at = Point { 0.925f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.8f, 0.35f } });
        panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::one_shirt::nika_call_flat_serious_close, .focus = { 0.5f, 0.5f }, .zoom = 1.3f, .silent = true });
        co_await beat();
        co_await nikaNotNow();
        co_return beforeparty::not_two_days::Move::NOT_NOW;
    }
    co_await papik(Say { .text = "слушай. дай мне подумать пару дней.", .at = Point { 0.81f, 0.27f }, .width = 0.3f, .tailAt = Point { 0.56f, 0.54f } });
    co_await papik(Say { .text = "и я тебе скажу.", .at = Point { 0.764f, 0.775f }, .join = true, .width = 0.26f, .tailAt = Point { 0.8125f, 0.2625f } });
    panel({ .rect = { 0.45f, 0.42f, 0.55f, 0.58f }, .bg = img::one_shirt::nika_call_flat_serious_close, .focus = { 0.5f, 0.5f }, .zoom = 1.3f });
    co_await nika(Say { .text = "ок. два дня.", .at = Point { 0.725f, 0.5f }, .width = 0.425f, .tailAt = Point { 0.55f, 0.35f } });
    co_await nika(Say { .text = "не больше.", .at = Point { 0.6f, 0.8f }, .join = true, .width = 0.42f, .tailAt = Point { 0.725f, 0.5f } });
    panel({ .rect = { 0, 0.42f, 0.45f, 0.58f }, .bg = img::irina::papik_face2_flat, .focus = { 0.6f, 0.4f }, .zoom = 1.5f, .silent = true });
    co_await beat();
    co_await nikaWaits();
    co_return beforeparty::not_two_days::Move::WAITING;
}

}   // namespace story

/// Thursday of «Не на два дня»: her question, his answer on the spot (no boss tonight).
KN_SANDBOX(c7_nika_move) {
    story::Ledger L;
    L.bonds.papikBondToNika = 6;
    co_await story::c7MoscowRelocation(L);
}
