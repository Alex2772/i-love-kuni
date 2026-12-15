// 6.6 «Ночь»: the night she comes to his door herself (EDITS «Романтическая ветка», step 7). Only if `nightOpens(L)`: she decided
// herself in the study (the pink ends), he is close to her, does not see a daughter in her, and played back often enough.
// Expanded by the author (2026-12-14), mostly from his eyes: he works in bed at night; she comes in his black shirt (hers
// since ch2, at night she is always in it), asks to be scratched like a cat, climbs onto his bed and purrs under his right
// hand (the gold bracelet), then opens her eyes and looks at him. This part is chaste, MECHANICS §7 holds: no erotica in
// the frame. The page with her palm on his shirt and her choker is gone (author 2026-12-14: not needed), its frames wait.
// The morning is `c8Quiet`: the tea with two spoons.
#include "Scenes.h"
#include "story/04_crisis/01_crisis/Images.h"

using namespace kn;

namespace story {

Scene<> ch6Night(Ledger& L) {
    KN_RECALLS_BOND(L, papikBondToKuni, Thresholds::nightBond, "the night at his door: only at her warmest (nightOpens)");
    L.apply(crisis::crisis::KuniCameToDoorAtNight {});
    L.apply(crisis::crisis::KuniLeftHickey {});   // the author's night text must show it (the hickey on his neck; chapter 11 draws it, docs/STORY.md)
    music("tender");
    page(Transition::FADE);   // a few days after the hug
    panel({ .rect = { 0, 0, 1, 0.28f }, .bg = img::crisis::night_laptop, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });   // night: he works in bed, alone
    panel({ .rect = { 0, 0.28f, 1, 0.36f }, .bg = img::crisis::night_door, .focus = { 0.5f, 0.5f } });
    // co_await narrate("Через три дня. Ночь.", Point { 0.87f, 0.07f }, 0.22f);   // the days are shown now (Morning.cpp, Post.cpp): the dark door says the night
    co_await kuni(Say { .text = "звонка не было, так что я пришла сама~", .at = Point { 0.56f, 0.36f }, .width = 0.26f, .tailAt = Point { 0.79f, 0.40f } });
    co_await papik(Say { .text = "Ты точно сама?", .at = Point { 0.14f, 0.76f }, .tailAt = Point { -0.05f, 0.76f } });   // he is on the bed, off the left edge
    panel({ .rect = { 0, 0.64f, 1, 0.36f }, .bg = img::crisis::night_door, .focus = { 0.85f, 0.4f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "если бы я не была сама, меня бы здесь не было. я не прихожу, пока не решу~", .at = Point { 0.47f, 0.52f }, .width = 0.26f, .tailAt = Point { 0.73f, 0.70f } });

    page();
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
    panel({ .rect = { 0.1667f, 0, 0.6666f, 1 }, .bg = img::crisis::night_push, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });   // Kuni pushes him back; the action lines are drawn in the art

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
    L.bonds.papikBondToKuni = std::max(L.bonds.papikBondToKuni, story::Thresholds::nightBond);   // nightOpens
    co_await story::ch6Night(L);
}
