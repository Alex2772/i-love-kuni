// «Не на два дня» (TASK_side_cast_expansion.md «Календарь», week 2), no number; only back from Moscow and nika ≥
// Thresholds::nikaMoveTalk (Start.cpp):
//   чт вечер — Ника: «приезжай ещё. только не на два дня», он отвечает на месте: «дай мне подумать пару дней»
//   (боссы и билет — суббота после тусича, 06_finale/02_saturday/Saturday.cpp)
// Thursday, three days after Moscow, the evening (late autumn: dark by seven). First his side: the workday is over, the
// shirt from the trip hangs washed on the window handle, he does not put it away. Then hers in Moscow: mum on the phone
// (only her half is heard), two mugs on the table, hers and the one he drank from, nobody says a word about them; she calls
// «просто, как каждый вечер» and does not know what she wants until she hears herself say it (MoscowRelocation.cpp).
// The talk and his answer are MoscowRelocation.cpp. Barsuk learns of the move on that Saturday, by messenger (Saturday.cpp).
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/05_beforeparty/10_not_two_days/Images.h"

using namespace kn;

namespace story {
namespace {

/// His side before the phone rings: the end of a workday, the shirt from Moscow he keeps not putting away, Nika's «созвон?».
Scene<> hisEvening() {
    page(Transition::FADE);   // three days after the trip
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::not_two_days::desk_evening, .focus = { 0.5345f, 0.4712f }, .zoom = 1.1041f });
    screen({ .kind = ScreenKind::EDITOR, .title = "retry.cpp", .lines = { "if (error) goto naxyi;" }, .rows = 3 }); screenCorners(Quad { { 0.5246f, 0.3689f }, { 0.7483f, 0.3778f }, { 0.7543f, 0.5773f }, { 0.5246f, 0.5482f } });
    co_await papik(Say { .text = "ебать хуита", .kind = BubbleKind::THOUGHT, .at = Point { 0.7623f, 0.75f }, .width = 0.275f, .tailAt = Point { 0.2375f, 0.55f } });   // above his head: beside it the cloud lay on his face (the anchor sits on the face now: audit 2026-12-06)
    co_await papik(Say { .text = "хоть корутинами обмазал.", .kind = BubbleKind::THOUGHT, .at = Point { 0.5597f, 0.875f }, .join = true, .width = 0.325f, .noTail = true });   // above his head: beside it the cloud lay on his face (the anchor sits on the face now: audit 2026-12-06)
    co_await sfx("хрусь", Point { 0.187f, 0.825f });   // the stretch: on the empty desk edge, not on the monitor with the code (reader r1)
    // the shirt on the window handle, then he holds it
    panel({ .rect = { 0.45f, 0.55f, 0.55f, 0.45f }, .bg = img::not_two_days::desk_evening, .focus = { 0.15f, 0.45f }, .zoom = 2.f, .silent = true });
    panel({ .rect = { 0, 0.55f, 0.45f, 0.45f }, .bg = img::not_two_days::shirt_hold, .focus = { 0.26f, 0.35f }, .zoom = 1.3f });
    co_await papik(Say { .text = "…в шкаф бы убрать.", .kind = BubbleKind::THOUGHT, .at = Point { 0.305f, 0.125f }, .width = 0.55f, .tailAt = Point { 0.66f, 0.28f } });   // above his head: beside it the cloud lay on his face (the anchor sits on the face now: audit 2026-12-06)

    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::invitation::phone_hand, .focus = { 0.5349f, 0.307f }, .zoom = 1.8112f });
    screen(screens::invitation::phone("19:52", { { "Ника", "го созвон? ща с мамой договорю и наберу" } })); screenArea({ 0.42f, 0.217f, 0.172f, 0.521f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.12f });
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::not_two_days::shirt_hold, .focus = { 0.3f, 0.45f }, .zoom = 1.15f });
    co_await papik(Say { .text = "…потом уберу.", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.2f }, .width = 0.28f, .tailAt = Point { 0.55f, 0.2875f } });
}

/// Her side, Moscow, the same evening: her half of mum's call, the two mugs, «просто позвоню».
Scene<> herKitchen() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::not_two_days::nika_kitchen_mum, .focus = { 0.5f, 0.45f } });
    // only her half of the call: mum's questions are in her answers
    co_await nika(Say { .text = "да, мам. ем.", .at = Point { 0.62f, 0.14f }, .width = 0.2f, .tailAt = Point { 0.36f, 0.32f } });
    co_await nika(Say { .text = "нет, не приедет. он приезжал. в гости, мам.", .at = Point { 0.62f, 0.5f }, .join = true, .width = 0.3f, .tailAt = Point { 0.62f, 0.14f } });
    co_await nika(Say { .text = "какой ещё «твой».", .at = Point { 0.17f, 0.86f }, .width = 0.22f, .tailAt = Point { 0.27f, 0.6f } });
    // closer: her face and the two mugs, hers in her hand and his across the table; no word about them (TASK «Ника в неделю
    // после поездки»)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::not_two_days::nika_mugs, .focus = { 0.3714f, 0.4102f }, .zoom = 1.219f });
    // речь идёт о презертвативах. не говорю прямо: читатель и так поймёт.
    co_await nika(Say { .text = "…мам!.. купила их, пачку", .at = Point { 0.475f, 0.141f }, .width = 0.26f, .tailAt = Point { 0.275f, 0.15f } });
    co_await nika(Say { .text = "не переживай, без залётов.", .at = Point { 0.4344f, 0.45f }, .join = true, .width = 0.24f, .tailAt = Point { 0.5125f, 0.1375f } });
    co_await nika(Say { .text = "целую, мам. пока", .at = Point { 0.25f, 0.775f }, .width = 0.24f, .tailAt = Point { 0.0125f, 0.6875f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.62f }, .bg = img::not_two_days::nika_kitchen_laptop, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "…просто позвоню.", .kind = BubbleKind::THOUGHT, .at = Point { 0.62f, 0.12f }, .width = 0.24f, .tailAt = Point { 0.36f, 0.3f } });
    co_await nika(Say { .text = "как каждый вечер.", .kind = BubbleKind::THOUGHT, .at = Point { 0.61f, 0.3f }, .join = true, .width = 0.22f, .noTail = true });
    co_await sfx("тык", Point { 0.2f, 0.88f });   // the call button, by her hand on the laptop
    // his laptop rings under the shirt on the window: back to him
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::not_two_days::desk_evening, .focus = { 0.3f, 0.65f }, .zoom = 1.5f });
    sound("buzz");
    co_await sfx("дзынь", Point { 0.95f, 0.75f });   // at the closed laptop
}

}   // namespace

Scene<beforeparty::not_two_days::Move> chapterNotTwoDays(Ledger& L) {
    co_await chapter({ .title = "Не на два дня" });
    co_await hisEvening();
    co_await herKitchen();
    co_return co_await c7MoscowRelocation(L);
}

}   // namespace story

KN_SANDBOX(not_two_days) {
    story::Ledger L;
    L.bonds.papikBondToNika = story::Thresholds::nikaMoveTalk;
    co_await story::chapterNotTwoDays(L);
}
