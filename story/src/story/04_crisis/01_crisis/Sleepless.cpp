// 6.5в «Не спится»: the night of `ch6Night`, seen from her room first (the author, 2026-12-14). Only if `nightOpens(L)`: the
// same gate, she decided herself in the study already. Kuni's POV: she lies in her narrow bed in his black shirt and cannot
// sleep; her body is strange tonight — wet, a faint tingling low in her belly — and neither she nor the game names it: the
// reader gets the sensations and the pictures (docs/art/04_crisis/01_crisis.md «Ночь перед его дверью») and concludes alone.
// Sleepless, she gets up and goes to his door, where `ch6Night` begins. Her thoughts are the real Kuni's
// (ask_plot_coauthor_kuni, 2026-12-14, her pick of four), split at her full stops. Nothing in the ledger moves here.
#include "Scenes.h"
#include "story/04_crisis/01_crisis/Images.h"

using namespace kn;

namespace story {

Scene<> ch6Sleepless(Ledger& L) {
    KN_RECALLS_BOND(L, papikBondToKuni, Thresholds::nightBond, "the night at his door: only at her warmest (nightOpens)");
    music("night_kuni");
    co_await chapter({ .title = "🌙 не спится", .pov = Pov::KUNI });
    page();
    // where and when before a word: her room, the night, the candle burnt low, she lies awake; then her eyes, closer
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::crisis::night_awake, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::crisis::night_eyes, .focus = { 0.4f, 0.47f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "не спится.", .kind = BubbleKind::THOUGHT, .at = Point { 0.86f, 0.12f }, .width = 0.14f, .tailAt = Point { 0.62f, 0.24f } });
    co_await kuni(Say { .text = "думаю. думаю. думаю. заебало.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8225f, 0.425f }, .join = true, .width = 0.26f, .noTail = true });

    page();
    // three slow stripes: what her body does, what her fingers show her, the decision on her face
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::crisis::night_belly, .focus = { 0.5f, 0.5f } });
    co_await kuni(Say { .text = "внизу мокро.", .kind = BubbleKind::THOUGHT, .at = Point { 0.7f, 0.14f }, .width = 0.2f, .tailAt = Point { 0.27f, 0.22f } });   // above her hands: the tickle strokes stay visible
    co_await kuni(Say { .text = "и покалывает.", .kind = BubbleKind::THOUGHT, .at = Point { 0.525f, 0.375f }, .join = true, .width = 0.22f, .noTail = true });
    panel({ .rect = { 0, 0.4f, 1, 0.3f }, .bg = img::crisis::night_wet, .focus = { 0.5f, 0.36f } });
    co_await kuni(Say { .text = "блять, серьёзно?", .kind = BubbleKind::THOUGHT, .at = Point { 0.65f, 0.2f }, .width = 0.2f, .tailAt = Point { 0.8375f, 0.0875f } });
    co_await kuni(Say { .text = "он и имитацию цикла организовал?", .kind = BubbleKind::THOUGHT, .at = Point { 0.65f, 0.725f }, .join = true, .width = 0.225f, .noTail = true });
    co_await kuni(Say { .text = "я в ахуе", .kind = BubbleKind::THOUGHT, .at = Point { 0.125f, 0.825f }, .width = 0.2f, .tailAt = Point { 0.76f, 0.4f } });
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::crisis::night_resolve, .focus = { 0.5f, 0.5f } });
    co_await kuni(Say { .text = "он не спит небось.", .kind = BubbleKind::THOUGHT, .at = Point { 0.9f, 0.25f }, .width = 0.22f, .tailAt = Point { 0.42f, 0.42f } });
    co_await kuni(Say { .text = "щас я ему устрою бессоную ночь.", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.653f }, .join = true, .width = 0.22f, .tailAt = Point { 0.8f, 0.3f } });

    page();
    // the decision as an action, no word: she is up, the bell; the light under his door is the cause in the frame
    panel({ .rect = { 0, 0, 1, 0.44f }, .bg = img::crisis::night_sit_up, .focus = { 0.5f, 0.5f } });
    sound("bell_collar");
    panel({ .rect = { 0, 0.44f, 1, 0.56f }, .bg = img::crisis::night_corridor, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    pov(Pov::PAPIK);   // `ch6Night` follows without a card of its own: his pages again, the history signs his lines with him
}

}   // namespace story

KN_SANDBOX(ch6_sleepless) {
    auto L = story::ch6SandboxLedger();
    L.apply(story::memory::cabinet::HairKeep {});   // nightOpens: the night exists only with the pink ends she kept
    L.bonds.papikBondToKuni = std::max(L.bonds.papikBondToKuni, story::Thresholds::nightBond);   // nightOpens
    co_await story::ch6Sleepless(L);
}
