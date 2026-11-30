// 6.0 «Ещё одно утро»: the first scene of chapter 6 «Запертая комната». A few days after the care chapter, an ordinary
// breakfast: she dusts the second floor and keeps coming back to the one door he walks past faster. No choice, just a
// question that leads to the key (ch5Key). Papik's POV.
#include "Scenes.h"
#include "story/images/Ch1.h"
#include "story/images/Ch3.h"
#include "story/images/Ch5.h"

using namespace kn;

namespace story {

Scene<> ch5LockedMorning() {
    music("daily");
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::ch1::kitchen_maid, .focus = { 0.5f, 0.4f } });
    // layout pass 1: the box higher and her cloud lower and wider: her line stood higher and was read first, and in
    // English it ran off the page top
    co_await narrate("Ещё одно утро. Чай, тосты, её «доброе». Дом ожил.", Point { 0.85f, 0.36f });
    co_await kuni(Say { .text = "я вчера второй этаж протирала. везде. кроме одной двери.", .at = Point { 0.2f, 0.52f }, .width = 0.32f, .tailAt = Point { 0.5f, 0.4f } });

    // his answers on his own face at the kitchen island (wave 2 D: «Какой?», «Гостевая» stood in frames of her alone);
    // the right panel is read first
    panel({ .rect = { 0.5f, 0.3f, 0.5f, 0.27f }, .bg = img::ch3::papik_kitchen, .focus = { 0.5f, 0.3f }, .zoom = 1.8f });
    co_await papik(Say { .text = "Какой?", .at = Point { 0.2f, 0.15f }, .tailAt = Point { 0.2967f, 0.3493f } });
    // her face at the kitchen table: in the corridor frame she read as standing upstairs mid-breakfast (wave 7 D)
    panel({ .rect = { 0, 0.3f, 0.5f, 0.27f }, .bg = img::ch1::kitchen_maid, .focus = { 0.36f, 0.3f }, .zoom = 1.7f });
    co_await kuni(Say { .text = "первая справа. заперта. а что за запертая комната на втором этаже?", .at = Point { 0.33f, 0.48f }, .width = 0.7f, .tailAt = Point { 0.6f, 0.4f } });   // wider and shorter: «гостей не было…» below hid its last line (w14 d)

    panel({ .rect = { 0.6f, 0.57f, 0.4f, 0.25f }, .bg = img::ch3::papik_kitchen, .focus = { 0.3f, 0.35f } });   // he on the right, room for «Гостевая.» on the left
    co_await papik(Say { .text = "Гостевая.", .at = Point { 0.28f, 0.09f }, .width = 0.5f, .tailAt = Point { 0.56f, 0.3f } });   // higher: «гостей не было…» on the left, read after it, stood above it (w20 d)
    panel({ .rect = { 0, 0.57f, 0.6f, 0.25f }, .bg = img::ch1::kitchen_maid, .focus = { 0.42f, 0.35f }, .zoom = 1.6f });   // she on the right, the line left of her (FaceZoneTest)
    // two balloons of one breath, the tail on the first: one was a seven-line column (w20 d)
    co_await kuni(Say { .text = "гостей не было ни разу.", .at = Point { 0.25f, 0.29f }, .width = 0.5f, .tailAt = Point { 0.52f, 0.38f } });   // w20 d
    co_await kuni(Say { .text = "и ты мимо неё прям пролетаешь, а не ходишь.", .at = Point { 0.25f, 0.72f }, .join = true, .width = 0.5f, .noTail = true });   // w20 d
    panel({ .rect = { 0, 0.82f, 1, 0.18f }, .bg = img::ch5::key, .focus = { 0.5f, 0.5f }, .zoom = 1.2f });
    // the key is described on the next page (full-w8-D p. 51–52: twice), here only its sound
    co_await narrate("Он доедает тост. Долго. Потом достаёт из кармана ключ.", Point { 0.8f, 0.5f }, 0.34f);   // wider: in English it ran over the seam
    co_await sfx("бряк", Point { 0.25f, 0.5f });
}

}   // namespace story

KN_SANDBOX(ch5_locked_morning) {
    story::Ledger L;
    co_await story::ch5LockedMorning();
    co_await story::ch5Key(L);
}
