// 6.6 «Ночь»: the night she comes to his door herself (EDITS «Романтическая ветка», step 7). Only if `nightOpens(L)`: she decided
// herself in the study (the pink ends), he is close to her, does not see a daughter in her, and played back often enough.
// Expanded by the author (2026-12-14), mostly from his eyes: he works in bed at night; she comes in his black shirt (hers
// since ch2, at night she is always in it), asks to be scratched like a cat, climbs onto his bed and purrs under his right
// hand (the gold bracelet), then opens her eyes and looks at him. This part is chaste, MECHANICS §7 holds: no erotica in
// the frame. The page with her palm on his shirt and her choker is gone (author 2026-12-14: not needed), its frames wait.
// The morning is `c8Quiet`: the tea with two spoons.
#include "Scenes.h"
#include "kn/Page.h"
#include "story/04_crisis/01_crisis/Images.h"

using namespace kn;

namespace story {

Scene<> ch6Night(Ledger& L) {
    KN_RECALLS_BOND(L, papikBondToKuni, Thresholds::nightBond, "the night at his door: only at her warmest (nightOpens)");
    L.apply(crisis::crisis::KuniCameToDoorAtNight {});
    music("tender");
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::crisis::night_door_close, .focus = { 0.5f, 0.5f } });
    co_await kuni(Say { .text = "почеши меня", .at = Point { 0.56f, 0.14f }, .width = 0.16f, .tailAt = Point { 0.73f, 0.3f } });
    co_await papik(Say { .text = "Бля, Куня, я работаю.", .at = Point { 0.16f, 0.78f }, .width = 0.2f, .tailAt = Point { 0.16f, 1.05f } });   // he is the camera, his eyes still on the laptop
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::crisis::night_door_beg, .focus = { 0.5519f, 0.5f } });
    co_await kuni(Say { .text = "я серьёзно. работа подождёт", .at = Point { 0.86f, 0.14f }, .width = 0.2f, .tailAt = Point { 0.6875f, 0.25f } });
    co_await papik(Say { .text = "Ладно.", .at = Point { 0.14f, 0.84f }, .tailAt = Point { 0.14f, 1.05f } });

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 1 }, .bg = img::crisis::night_climb, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });   // she climbs onto his bed
    panel({ .rect = { 0, 0, 0.5f, 0.5f }, .bg = img::crisis::night_neck, .focus = { 0.5f, 0.5f } });   // and offers her neck
    sound("bell_collar");
    co_await sfx("динь", Point { 0.74f, 0.46f });   // the bell on her choker as she settles
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::crisis::night_scratch, .focus = { 0.5f, 0.5f } });   // his right hand, fingers up under her chin

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::crisis::night_purr, .focus = { 0.5f, 0.36f }, .ignoreValidationErrors = true });   // she leans into the hand
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::crisis::night_purr_close, .focus = { 0.5f, 0.5f } });
    co_await sfx("мрррр", Point { 0.8f, 0.125f });

    page();
    panel({ .rect = { 0.45f, 0, 0.55f, 0.5f }, .bg = img::crisis::night_look_away, .focus = { 0.4181f, 0.5898f }, .zoom = 1.219f });   // she opens her eyes: heavy lids, looking nowhere, lips parted
    co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)
    panel({ .rect = { 0, 0, 0.45f, 0.5f }, .bg = img::crisis::night_look_him, .focus = { 0.427f, 0.5898f }, .zoom = 1.219f });   // the same, straight at him
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::crisis::night_waterfall, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });

    page();
    panel({ .rect = { 0, 0, 1, 0.35f }, .bg = img::crisis::night_push, .focus = { 0.5f, 0.601f }, .ignoreValidationErrors = true });   // Kuni pushes him back; the action lines are drawn in the art
    panel({ .rect = { 0, 0.35f, 1, 0.325f }, .bg = img::crisis::night_hover, .ignoreValidationErrors = true });   // his view from the pillow as she leans over him
    panel({ .rect = { 0, 0.675f, 1, 0.325f }, .bg = img::crisis::night_kiss, .focus = { 0.4977f, 0.5f }, .ignoreValidationErrors = true });   // she leans in to kiss him
    co_await kuni(Say { .text = "почеши по спинке", .kind = BubbleKind::WHISPER, .at = Point { 0.2f, 0.8f }, .width = 0.2f, .tailAt = Point { 0.425f, 0.85f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::crisis::night_before_hickey, .focus = { 0.4191f, 0.5f }, .ignoreValidationErrors = true });   // Kuni leans towards him, POV
    co_await kuni(Say { .text = "ты будешь только моим.", .kind = BubbleKind::WHISPER, .at = Point { 0.65f, 0.45f }, .width = 0.2f, .tailAt = Point { 0.525f, 0.6375f } });

    L.apply(crisis::crisis::KuniLeftHickey {});   // the author's night text must show it (the hickey on his neck; chapter 11 draws it, docs/STORY.md)
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::crisis::night_giving_hickey, .focus = { 0.5f, 0.5644f }, .ignoreValidationErrors = true }); // topdown view: Kuni bites his neck
    co_await papik(Say { .text = "чёрт.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.25f }, .width = 0.2f, .tailAt = Point { 0.3375f, 0.05f } });
    co_await papik(Say { .text = "больно кусает.", .kind = BubbleKind::THOUGHT, .at = Point { 0.175f, 0.45f }, .join = true, .width = 0.2f, .tailAt = Point { 0.425f, 0.85f } });
    co_await papik(Say { .text = "неопытная.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.775f }, .join = true, .width = 0.2f, .tailAt = Point { 0.425f, 0.85f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::crisis::night_door_shut, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    sound("door_close");
    // co_await narrate("Дверь закрывается. Свет под ней гаснет.", Point { 0.85f, 0.975f }, 0.3f);
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::crisis::night_door_shut_dark, .focus = { 0.372f, 0.5f } });
    // co_await sfx("мрррр", Point { 0.25f, 0.22f });   // from behind his door on the left: she is a cat
    co_await narrate("Кот смотрит на дверь ещё минуту. Потом уходит. Он всё понял и не хочет это обсуждать.", Point { 0.85f, 0.325f }, 0.28f);
}

}   // namespace story

KN_SANDBOX(ch6_night) {
    auto L = story::ch6SandboxLedger();
    L.apply(story::memory::cabinet::HairKeep {});   // nightOpens: the night exists only with the pink ends she kept
    L.bonds.papikBondToKuni = std::max(L.bonds.papikBondToKuni, story::Thresholds::nightBond);   // nightOpens
    co_await story::ch6Night(L);
}
