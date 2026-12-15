// Wednesday noon before chapter 13 (TASK_side_cast_expansion.md «Календарь», week 2), every route, no title card of its
// own: chapter 12 «Домосед» (06_homebody) ends on Tuesday night and the week goes on strictly forward (owner,
// 2026-12-06: no chapter jumps back to a day already played). Start.cpp plays:
//   ср полдень (`wednesdayNoon`, before the «Глава 13» card: the tail of ch12, or of «Абонемент» after Yara's gym) — the
//        lead about the night commit; Barsuk's «живой?» (after the gym: «в зал сходил»)
//   … chapter 13: «Капот» (Hood.cpp) or «Отцы и дети» (09_parents), into the night …
//   ср ночь, чт (`weekClose`, 10_not_two_days/WeekClose.cpp).
// The pictures are chapter 12's (img::homebody), his photo to Barsuk is img::hood::photo_bar. The scene lives in this folder because the story plays it after 07_gym
// and before chapter 13 (story/src/story/README.md rule 7).
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/05_beforeparty/06_homebody/Images.h"
#include "story/05_beforeparty/06_homebody/Lead.h"
#include "story/05_beforeparty/08_hood/Images.h"

using namespace kn;

namespace story {

namespace {

// ---------------------------------------------------------------------------------------------------------------------
// Wednesday

/// Noon: the lead saw the night commit. He has a small child and sits up at night too.
Scene<> wednesdayWork() {
    page(Transition::FADE);   // Wednesday noon: after his night at the migration (or after the gym at seven)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::desk_day_talk, .focus = { 0.5f, 0.5f } });
    co_await lead(Say { .text = "в три утра коммитить — это пиздец.", .at = Point { 0.83f, 0.15f }, .width = 0.28f, .tailAt = Point { 0.8f, 0.4f } });
    co_await papik(Say { .text = "зато всё зелёное.", .at = Point { 0.14f, 0.55f }, .tailAt = Point { 0.325f, 0.4875f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::desk_day_talk, .focus = { 0.38f, 0.42f }, .zoom = 1.25f });
    co_await lead(Say { .text = "у меня малой в три тоже орёт.", .at = Point { 0.825f, 0.125f }, .width = 0.24f, .tailAt = Point { 0.9625f, 0.375f } });
    co_await lead(Say { .text = "так что я видел. иди хоть днём поспи.", .at = Point { 0.575f, 0.2f }, .join = true, .width = 0.24f, .tailAt = Point { 0.85f, 0.12f } });
    co_await papik(Say { .text = "только после залива.", .at = Point { 0.275f, 0.75f }, .width = 0.2f, .tailAt = Point { 0.425f, 0.55f } });
}

/// Wednesday at lunch, every route: Barsuk checks that the walk was not for nothing. After Yara's gym in the morning the
/// answer is not «за чаем».
Scene<> wednesdayBarsuk(bool gym) {
    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::phone_wed, .focus = { 0.5139f, 0.4416f }, .zoom = 1.4859f, .ignoreValidationErrors = true });   // grey daylight, the monitors off: his lunch away from the desk
    sound("buzz");
    co_await sfx("вжж", Point { 0.82f, 0.2f });   // by the phone in his hand
    screen(screens::invitation::messenger("Барсук", { { "Барсук", "живой?" }, mine("живой") })); screenArea({ 0.4169f, 0.195f, 0.1781f, 0.53f });
    co_await beat();
    const AString answer = gym ? "в качалку сходил. в семь утра" : "за чаем";
    screen(screens::invitation::messenger("Барсук", { { "Барсук", "живой?" }, mine("живой"), { "Барсук", "из-за компа вставал?" }, mine(answer) }));
    co_await beat();
    if (gym) {
        screen(screens::invitation::messenger("Барсук", { { "Барсук", "че делаешь" }, mine(answer), { "Барсук", "пиздишь" }, minePhoto(img::hood::photo_bar), { "Барсук", "охуеть. прогресс" } }));
    } else {
        screen(screens::invitation::messenger("Барсук", { { "Барсук", "живой?" }, mine("живой"), { "Барсук", "из-за компа вставал?" }, mine(answer), { "Барсук", "прогресс" } }));
    }
    co_await beat();
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::homebody::desk_day, .focus = { 0.4521f, 0.4356f }, .zoom = 1.8841f });
    screen(screens::invitation::chat({ "$ make test", "412 passed" }, 6));
    co_await papik(Say { .text = "«Прогресс»", .kind = BubbleKind::THOUGHT, .at = Point { 0.82f, 0.2f }, .width = 0.26f, .tailAt = Point { 0.5125f, 0.4125f } });
    co_await papik(Say { .text = "От Барсука - это орден", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.65f }, .width = 0.26f });
}

}   // namespace

Scene<> wednesdayNoon(const Ledger& L) {
    music("daily");
    const auto gym = KN_WHY(gymWithYara(L));
    co_await wednesdayWork();
    co_await wednesdayBarsuk(gym);
}

}   // namespace story

namespace {

using namespace story;

}   // namespace

/// Wednesday noon after Yara's gym: the lead, Barsuk's «пиздишь» and the photo of the barbell.
KN_SANDBOX(wednesday_gym) {
    Ledger L;
    L.moments.add(Moment::PAPIK_SAID_YES_TO_YARAS_GYM);
    co_await wednesdayNoon(L);
}
