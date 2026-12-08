// «Не на два дня» (TASK_side_cast_expansion.md «Календарь», week 2), no number; only back from Moscow and nika ≥
// Thresholds::nikaMoveTalk (Start.cpp):
//   чт вечер — Ника: «приезжай ещё. только не на два дня», боссы, билет на субботу, он говорит Куне
// Thursday, three days after Moscow, the evening (late autumn: dark by seven). First his side: the workday is over, the
// shirt from the trip hangs washed on the window handle, he does not put it away. Then hers in Moscow: mum on the phone
// (only her half is heard), two mugs on the table, hers and the one he drank from, nobody says a word about them; she calls
// «просто, как каждый вечер» and does not know what she wants until she hears herself say it (MoscowRelocation.cpp).
// The talk, the bosses, the ticket, the reaction and telling Kuni are MoscowRelocation.cpp. Barsuk learns it at the
// Friday, live (06_finale/01_friday/Farewell.cpp).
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
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::not_two_days::desk_evening, .focus = { 0.5f, 0.45f } });
    screen({ .kind = ScreenKind::EDITOR, .title = "retry.cpp", .lines = { "if (attempt < 3) {", "    co_await sleep(backoff);", "}" }, .rows = 3 });
    co_await sfx("хрусь", Point { 0.16f, 0.85f });   // the stretch: on the empty desk edge, not on the monitor with the code (reader r1)
    // the shirt on the window handle, then he holds it
    panel({ .rect = { 0.45f, 0.55f, 0.55f, 0.45f }, .bg = img::not_two_days::desk_evening, .focus = { 0.15f, 0.45f }, .zoom = 2.f, .silent = true });
    panel({ .rect = { 0, 0.55f, 0.45f, 0.45f }, .bg = img::not_two_days::shirt_hold, .focus = { 0.26f, 0.35f }, .zoom = 1.3f });
    co_await papik(Say { .text = "…в шкаф бы убрать.", .kind = BubbleKind::THOUGHT, .at = Point { 0.6f, 0.09f }, .width = 0.55f, .tailAt = Point { 0.66f, 0.28f } });   // above his head: beside it the cloud lay on his face (the anchor sits on the face now: audit 2026-12-06)

    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::invitation::phone_hand, .focus = { 0.5f, 0.45f } });
    screen(screens7::phone("19:52", { { "Ника", "созвон? с мамой договорю и наберу" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.12f });
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::not_two_days::shirt_hold, .focus = { 0.3f, 0.45f }, .zoom = 1.15f });
    co_await papik(Say { .text = "…потом уберу.", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.2f }, .width = 0.28f, .tailAt = Point { 0.45f, 0.1f } });
}

/// Her side, Moscow, the same evening: her half of mum's call, the two mugs, «просто позвоню».
Scene<> herKitchen() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::not_two_days::nika_kitchen_mum, .focus = { 0.5f, 0.45f } });
    // only her half of the call: mum's questions are in her answers
    co_await nika(Say { .text = "да, мам. ем.", .at = Point { 0.62f, 0.14f }, .width = 0.2f, .tailAt = Point { 0.36f, 0.32f } });
    co_await nika(Say { .text = "нет, не приедет. он приезжал. в гости, мам. в гости.", .at = Point { 0.66f, 0.5f }, .join = true, .width = 0.3f, .tailAt = Point { 0.62f, 0.14f } });
    co_await nika(Say { .text = "какой ещё «твой».", .at = Point { 0.17f, 0.86f }, .width = 0.22f, .tailAt = Point { 0.27f, 0.6f } });
    // closer: her face and the two mugs, hers in her hand and his across the table; no word about them (TASK «Ника в неделю
    // после поездки»)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::not_two_days::nika_mugs, .focus = { 0.6f, 0.5f } });
    co_await nika(Say { .text = "…нормальный у меня голос.", .at = Point { 0.55f, 0.12f }, .width = 0.26f, .tailAt = Point { 0.3f, 0.2f } });
    co_await nika(Say { .text = "всё, мам. у меня диплом. целую.", .at = Point { 0.14f, 0.82f }, .width = 0.24f, .tailAt = Point { 0.2f, 0.45f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.62f }, .bg = img::not_two_days::nika_kitchen_laptop, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "…просто позвоню.", .kind = BubbleKind::THOUGHT, .at = Point { 0.62f, 0.12f }, .width = 0.24f, .tailAt = Point { 0.36f, 0.3f } });
    co_await nika(Say { .text = "как каждый вечер.", .kind = BubbleKind::THOUGHT, .at = Point { 0.56f, 0.32f }, .join = true, .width = 0.22f, .tailAt = Point { 0.62f, 0.12f } });
    co_await sfx("тык", Point { 0.2f, 0.88f });   // the call button, by her hand on the laptop
    // his laptop rings under the shirt on the window: back to him
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::not_two_days::desk_evening, .focus = { 0.3f, 0.65f }, .zoom = 1.5f });
    sound("buzz");
    co_await sfx("дзынь", Point { 0.3f, 0.35f });   // at the closed laptop
}

}   // namespace

Scene<ch7::Move> chapterNotTwoDays(Ledger& L) {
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
