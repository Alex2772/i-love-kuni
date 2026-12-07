// The days around chapter 13 «Капот» (TASK_side_cast_expansion.md «Календарь», week 2), every route, no title card of
// their own: chapter 12 «Домосед» (06_homebody) ends on Tuesday night and the week goes on strictly forward (owner,
// 2026-12-06: no chapter jumps back to a day already played). Start.cpp plays them in this order:
//   ср полдень (`wednesdayNoon`, before the «Глава 13» card: the tail of ch12, or of «Абонемент» after Yara's gym) — the
//        lead about the night commit; Barsuk's «живой?» (after the gym: «в зал сходил»)
//   … chapter 13 «Капот» (Hood.cpp): Irina's hood or the parents, into the night …
//   ср ночь (`weekClose`) — Nika on video, and now there are two mugs (never said: the frame lets the reader see), or her
//        chat about the snow if she called and he did not go
//   чт (`weekClose`) — the sore legs after the gym (SoreThursday.cpp); the release goes out at 17:58; the street of
//        the walk from his window; he goes to the swings alone, Barsuk calls. «Не на два дня» (19:52) follows.
// The pictures are chapter 12's (img::homebody). The scenes live in this folder because the story plays them after 07_gym
// and the hood (story/src/story/README.md rule 7).
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/05_beforeparty/06_homebody/Images.h"
#include "story/05_beforeparty/06_homebody/Lead.h"

using namespace kn;

namespace story {

namespace {

// ---------------------------------------------------------------------------------------------------------------------
// Wednesday

/// Noon: the lead saw the night commit. He has a small child and sits up at night too.
Scene<> wednesdayWork() {
    page(Transition::FADE);   // Wednesday noon: after his night at the migration (or after the gym at seven)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::desk_day_talk, .focus = { 0.5f, 0.5f } });
    co_await lead(Say { .text = "в три утра коммитить — это пиздец.", .at = Point { 0.85f, 0.1f }, .width = 0.28f, .tailAt = Point { 0.56f, 0.45f } });
    co_await papik(Say { .text = "зато зелёное.", .at = Point { 0.14f, 0.55f }, .tailAt = Point { 0.38f, 0.6f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::desk_day_talk, .focus = { 0.38f, 0.42f }, .zoom = 1.25f });
    co_await lead(Say { .text = "у меня малой в три тоже орёт.", .at = Point { 0.85f, 0.12f }, .width = 0.24f, .tailAt = Point { 1.05f, 0.3f } });
    co_await lead(Say { .text = "так что я видел. иди хоть днём поспи.", .at = Point { 0.85f, 0.45f }, .join = true, .width = 0.24f, .tailAt = Point { 0.85f, 0.12f } });
    co_await papik(Say { .text = "после релиза.", .at = Point { 0.15f, 0.82f }, .width = 0.2f, .tailAt = Point { 0.35f, 0.55f } });
}

/// Wednesday at lunch, every route: Barsuk checks that the walk was not for nothing. After Yara's gym in the morning the
/// answer is not «за чаем».
Scene<> wednesdayBarsuk(bool gym) {
    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::phone_wed, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });   // grey daylight, the monitors off: his lunch away from the desk
    sound("buzz");
    co_await sfx("вжж", Point { 0.82f, 0.2f });   // by the phone in his hand
    screen(screens7::messenger("Барсук", { { "Барсук", "живой?" }, mine("живой") }));
    co_await beat();
    const AString answer = gym ? "в качалку сходил. в семь утра" : "за чаем";
    screen(screens7::messenger("Барсук", { { "Барсук", "живой?" }, mine("живой"), { "Барсук", "из-за компа вставал?" }, mine(answer) }));
    co_await beat();
    if (gym) {
        screen(screens7::messenger("Барсук", { { "Барсук", "из-за компа вставал?" }, mine(answer), { "Барсук", "пиздишь" }, mine("[фото: гриф]"), { "Барсук", "охуеть. прогресс" } }));
    } else {
        screen(screens7::messenger("Барсук", { { "Барсук", "живой?" }, mine("живой"), { "Барсук", "из-за компа вставал?" }, mine(answer), { "Барсук", "прогресс" } }));
    }
    co_await beat();
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::homebody::desk_day, .focus = { 0.4319f, 0.4382f }, .zoom = 1.4f });
    screen(screens7::chat({ "$ make test", "412 passed" }, 6));
    co_await papik(Say { .text = "«Прогресс»", .kind = BubbleKind::THOUGHT, .at = Point { 0.82f, 0.2f }, .width = 0.26f, .tailAt = Point { 0.6f, 0.4f } });
    co_await papik(Say { .text = "От Барсука - это орден", .kind = BubbleKind::THOUGHT, .at = Point { 0.5f, 0.6f }, .join = true, .width = 0.26f, .tailAt = Point { 0.82f, 0.2f } });
}

/// The Moscow route, Wednesday night: «вчера в одиннадцать позвонил. как дед.» (Tuesday he called her himself, Homebody tuesdayCall); she talks about the snow and looks aside; on her table there
/// are two mugs now. Nobody says a word about them. «…что?» — «ничего.» (the bridge: «чё уставился?» — «ничего.»)
Scene<> wednesdayCall() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::homebody::him_call_wed, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "вчера в одиннадцать позвонил. как дед.", .at = Point { 0.85f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.62f, 0.45f } });
    co_await papik(Say { .text = "зато позвонил.", .at = Point { 0.45f, 0.14f }, .width = 0.25f, .tailAt = Point { 0.31f, 0.3f } });
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::homebody::nika_cam_mon, .focus = { 0.42f, 0.4f }, .zoom = 1.15f });
    co_await nika(Say { .text = "ну да.", .at = Point { 0.86f, 0.1f }, .width = 0.2f, .tailAt = Point { 0.62f, 0.3f } });
    co_await nika(Say { .text = "а то ты бы корни пустил.", .at = Point { 0.86f, 0.36f }, .join = true, .width = 0.2f, .tailAt = Point { 0.86f, 0.1f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::nika_cam_wed, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "у нас снег обещают.", .at = Point { 0.12f, 0.12f }, .width = 0.2f, .tailAt = Point { 0.3f, 0.3f } });
    co_await nika(Say { .text = "первый. я в окно смотрю, как дура.", .at = Point { 0.12f, 0.75f }, .join = true, .width = 0.2f, .tailAt = Point { 0.12f, 0.12f } });
    panel({ .rect = { 0.5f, 0.6f, 0.5f, 0.4f }, .bg = img::homebody::nika_cam_mugs, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0, 0.6f, 0.5f, 0.4f }, .bg = img::homebody::him_call_wed, .focus = { 0.3f, 0.4f }, .zoom = 1.6f, .ignoreValidationErrors = true });
    co_await beat();

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::nika_cam_mon, .focus = { 0.42f, 0.4f }, .zoom = 1.15f });
    co_await nika(Say { .text = "…что?", .at = Point { 0.85f, 0.15f }, .tailAt = Point { 0.6f, 0.3f } });
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::him_call_wed, .focus = { 0.3f, 0.4f }, .zoom = 1.4f });
    co_await papik(Say { .text = "ничего.", .at = Point { 0.75f, 0.12f }, .tailAt = Point { 0.55f, 0.28f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::nika_cam_wed, .focus = { 0.49f, 0.4f }, .zoom = 1.4f });
    co_await nika(Say { .text = "завтра не динамь.", .at = Point { 0.25f, 0.82f }, .width = 0.4f, .tailAt = Point { 0.42f, 0.6f } });
}

/// Nika called him and he did not go: a light chat, her «у нас снег обещают».
Scene<> wednesdayChat() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::desk_noodles, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::invitation::phone_hand, .focus = { 0.5f, 0.5f } });
    screen(screens7::messenger("Ника", { { "Ника", "чё делаешь" }, mine("работаю"), { "Ника", "как всегда" }, { "Ника", "у нас снег обещают. первый" } }));
    co_await papik(Say { .text = "у нас тоже.", .kind = BubbleKind::THOUGHT, .at = Point { 0.85f, 0.85f }, .width = 0.2f, .tailAt = Point { 0.6f, 0.6f } });
}

// ---------------------------------------------------------------------------------------------------------------------
// Thursday

/// The release goes out; the street of the walk from his window, the swings in the yard.
Scene<> thursdayRelease() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::desk_deploy, .focus = { 0.5f, 0.5f } });
    screen(screens7::chat({ "$ deploy prod", "migration_42 … ok", "17:58 deploy … ok" }, 6));
    co_await lead(Say { .text = "так. ушло?", .at = Point { 0.85f, 0.12f }, .tailAt = Point { 0.56f, 0.45f } });
    co_await papik(Say { .text = "ушло.", .at = Point { 0.14f, 0.36f }, .tailAt = Point { 0.31f, 0.5f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::desk_release, .focus = { 0.45f, 0.45f }, .zoom = 1.2f });
    co_await lead(Say { .text = "без пожаров. спасибо, мужики.", .at = Point { 0.85f, 0.15f }, .width = 0.24f, .tailAt = Point { 1.05f, 0.3f } });
    co_await lead(Say { .text = "и ты. иди спи.", .at = Point { 0.85f, 0.5f }, .join = true, .width = 0.2f, .tailAt = Point { 0.85f, 0.15f } });

    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::homebody::window_street, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "…качели.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.12f }, .width = 0.2f, .tailAt = Point { 0.5f, 1.05f } });

    // the same evening: he goes out by himself; Barsuk calls him there
    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::yard_alone, .focus = { 0.5f, 0.5f } });
    sound("buzz");
    co_await sfx("вжж", Point { 0.2f, 0.78f });   // the phone in his hand (the empty ground, not on his legs)
    co_await barsuk(Say { .text = "ты где?", .at = Point { 0.92f, 0.12f }, .tailAt = Point { 0.82f, 0.77f } });
    co_await papik(Say { .text = "на качелях.", .at = Point { 0.6f, 0.24f }, .width = 0.2f, .tailAt = Point { 0.7f, 0.38f } });
    co_await barsuk(Say { .text = "один?", .at = Point { 0.38f, 0.42f }, .tailAt = Point { 0.68f, 0.77f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::homebody::yard_alone, .focus = { 0.6f, 0.45f }, .zoom = 1.25f });
    co_await papik(Say { .text = "один.", .at = Point { 0.82f, 0.15f }, .tailAt = Point { 0.62f, 0.35f } });
    co_await barsuk(Say { .text = "о. вылез.", .at = Point { 0.38f, 0.45f }, .tailAt = Point { 0.6f, 0.72f } });
    co_await barsuk(Say { .text = "отшельник.", .at = Point { 0.2f, 0.8f }, .join = true, .tailAt = Point { 0.38f, 0.45f } });
}

}   // namespace

Scene<> wednesdayNoon(const Ledger& L) {
    music("daily");
    const auto gym = KN_WHY(gymWithYara(L));
    co_await wednesdayWork();
    co_await wednesdayBarsuk(gym);
}

Scene<> weekClose(Ledger& L, const Ch7Result& ch7) {
    music("daily");
    const auto moscow = KN_WHY(ch7.visitedNika());
    if (moscow) co_await wednesdayCall();
    else if (!std::holds_alternative<ch7::VisitNotOffered>(ch7.visit)) co_await wednesdayChat();   // she called, he did not go
    KN_IF(gymWithYara(L)) co_await soreThursday();
    co_await thursdayRelease();
}

}   // namespace story

namespace {

using namespace story;

/// Week 2 as Start.cpp plays it, from chapter 12 to Thursday evening (to «Не на два дня» when it comes): the seams.
Scene<> week(Ledger L, const Ch7Result& ch7, const Ch4Result& ch4) {
    co_await chapterHomebody(L, ch7);
    KN_IF(gymWithYara(L)) co_await chapterGym(L, ch7);
    co_await wednesdayNoon(L);
    co_await chapterHood(L, ch4, Ch5Result {}, ch7);
    co_await weekClose(L, ch7);
    KN_IF(ch7.visitedNika() && L.bonds.papikBondToNika >= Thresholds::nikaMoveTalk) co_await chapterNotTwoDays(L);
}

Ch4Result workshop() { return Ch4Result { .airbrush = ch4::AirbrushGo {} }; }
Ch4Result home() { return Ch4Result { .airbrush = ch4::AirbrushStay {} }; }

}   // namespace

/// Back from Moscow, no workshop: the parents' dinner, Nika's two mugs, «Не на два дня».
KN_SANDBOX(week_moscow) {
    Ledger L;
    L.bonds.papikBondToNika = Thresholds::nikaMoveTalk;
    co_await week(L, Ch7Result { .visit = ch7::VisitGo {} }, home());
}

/// Nika called, he did not go; the workshop, «ещё месяц» (he writes to Irina first), her snow chat at night.
KN_SANDBOX(week_nika_called) {
    co_await week(Ledger {}, Ch7Result { .hood = ch7::Hood { ch7::HoodMonth {} }, .visit = ch7::VisitLater {} }, workshop());
}

/// Yara: her garage, the gym on Wednesday (and the sore Thursday), Irina quit (the hood by day).
KN_SANDBOX(week_yara) {
    Ledger L;
    L.moments.add(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);
    L.moments.add(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    co_await week(L, Ch7Result { .irinaQuit = true, .hood = ch7::Hood { ch7::HoodPaint {} }, .yara = ch7::YaraCalled { .garageRented = true } }, workshop());
}

/// Nobody: the courier, «из дома когда выходил?», the parents.
KN_SANDBOX(week_home) { co_await week(Ledger {}, Ch7Result {}, home()); }
