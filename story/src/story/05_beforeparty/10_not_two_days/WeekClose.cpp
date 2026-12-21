// The days after chapter 13 («Капот» 08_hood or «Отцы и дети» 09_parents) of week 2 (TASK_side_cast_expansion.md
// «Календарь»), every route, no title card of their own; Start.cpp plays them right after chapter 13:
//   ср ночь (`weekClose`) — Nika on video, and now there are two mugs (never said: the frame lets the reader see), or her
//        chat about the snow if she called and he did not go
//   чт (`weekClose`) — the sore legs after the gym (SoreThursday.cpp); the release goes out at 17:58; Barsuk's message
//        about the party («ты с Куней или с кем-то?» — «не знаю», no answer demanded yet); the street of the walk from his
//        window (warm Kuni first calls «СОЗДАТЕЛЬ!» and pulls him into the cabinet); he goes to the swings alone, Barsuk
//        calls. «Не на два дня» (19:52) follows.
// The pictures are chapter 12's (img::homebody). The scenes live in this folder because the story plays them after both
// chapters 13 and right before «Не на два дня» (story/src/story/README.md rule 7); Wednesday noon is 08_hood/Week.cpp.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/05_beforeparty/06_homebody/Images.h"
#include "story/05_beforeparty/06_homebody/Lead.h"

using namespace kn;

namespace story {

namespace {

// ---------------------------------------------------------------------------------------------------------------------
// Wednesday night

/// The Moscow route, Wednesday night: «вчера в одиннадцать позвонил. как дед.» (Tuesday he called her himself, Homebody tuesdayCall); she talks about the snow and looks aside; on her table there
/// are two mugs now. Nobody says a word about them. «…что?» — «ничего.» (the bridge: «чё уставился?» — «ничего.»)
Scene<> wednesdayCall() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::homebody::him_call_wed, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "вчера в одиннадцать позвонил. как дед.", .at = Point { 0.85f, 0.2f }, .width = 0.22f, .tailAt = Point { 0.6625f, 0.425f } });
    co_await papik(Say { .text = "зато позвонил.", .at = Point { 0.45f, 0.175f }, .width = 0.25f, .tailAt = Point { 0.31f, 0.3f } });
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::homebody::nika_cam_mon, .focus = { 0.42f, 0.4f }, .zoom = 1.15f });
    co_await nika(Say { .text = "ну да.", .at = Point { 0.86f, 0.1f }, .width = 0.2f, .tailAt = Point { 0.7125f, 0.3f } });
    co_await nika(Say { .text = "а то ты бы корни пустил.", .at = Point { 0.85f, 0.375f }, .join = true, .width = 0.2f, .tailAt = Point { 0.86f, 0.1f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::nika_cam_wed, .focus = { 0.6058f, 0.5f } });
    co_await nika(Say { .text = "у нас снег обещают.", .at = Point { 0.8f, 0.2f }, .width = 0.2f, .tailAt = Point { 0.5625f, 0.2875f } });
    co_await nika(Say { .text = "первый. я в окно смотрю, как дура.", .at = Point { 0.725f, 0.525f }, .join = true, .width = 0.2f, .tailAt = Point { 0.8f, 0.175f } });
    panel({ .rect = { 0.5f, 0.6f, 0.5f, 0.4f }, .bg = img::homebody::nika_cam_mugs, .focus = { 0.6319f, 0.5f }, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0, 0.6f, 0.5f, 0.4f }, .bg = img::homebody::him_call_wed, .focus = { 0.3f, 0.4f }, .zoom = 1.6f, .ignoreValidationErrors = true });

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::nika_cam_mon, .focus = { 0.42f, 0.4f }, .zoom = 1.15f });
    co_await nika(Say { .text = "…что?", .at = Point { 0.85f, 0.15f }, .tailAt = Point { 0.7625f, 0.325f } });
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::him_call_wed, .focus = { 0.3f, 0.4f }, .zoom = 1.4f });
    co_await papik(Say { .text = "ничего.", .at = Point { 0.75f, 0.12f }, .tailAt = Point { 0.55f, 0.28f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::homebody::nika_cam_wed, .focus = { 0.49f, 0.4f }, .zoom = 1.4f });
    co_await nika(Say { .text = "завтра не динамь.", .at = Point { 0.25f, 0.82f }, .width = 0.4f, .tailAt = Point { 0.42f, 0.6f } });
}

/// Nika called him and he did not go: a light chat, her «у нас снег обещают».
Scene<> wednesdayChat() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::desk_noodles, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::invitation::phone_hand, .focus = { 0.5114f, 0.4085f }, .zoom = 1.4859f });
    screen(screens::invitation::messenger("Ника", { { "Ника", "чё делаешь" }, mine("работаю"), { "Ника", "как всегда" }, { "Ника", "у нас снег обещают. первый" } }));
    co_await papik(Say { .text = "у нас тоже.", .kind = BubbleKind::THOUGHT, .at = Point { 0.85f, 0.85f }, .width = 0.2f, .tailAt = Point { 0.6f, 0.6f } });
}

// ---------------------------------------------------------------------------------------------------------------------
// Thursday

/// Warm Kuni: he dozes off after the release; «СОЗДАТЕЛЬ!» from his phone rips him out of his room into her world
/// (sozdatel_split: the same pose, in shock, torn by hand between his desk and the study). He sits on in the study armchair
/// (sozdatel_armchair, the anchor of every panel after it); she asks where he was, sad, no reproach. Back at his desk, the
/// phone in his hands.
Scene<> creatorCall() {
    page();
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::homebody::desk_release_doze, .focus = { 0.3846f, 0.5618f }, .zoom = 1.3f, .ignoreValidationErrors = true });
    co_await kuni(Say { .text = "СОЗДАТЕЛЬ!", .kind = BubbleKind::SHOUT, .at = Point { 0.175f, 0.7746f }, .width = 0.325f, .noTail = true });
    panel({ .rect = { 0.5f, 0.34f, 0.5f, 0.66f }, .bg = img::homebody::sozdatel_split, .focus = { 0.5f, 0.5f }, .border = false, .ignoreValidationErrors = true });   // her shout from his phone over his torn frame: so it must be (the author, 2026-12-21)
    co_await kuni(Say { .text = "СОЗДАТЕЛЬ!", .kind = BubbleKind::SHOUT, .at = Point { 0.275f, 0.736f }, .width = 0.425f, .tailAt = Point { 0.0875f, 0.9875f } });
    panel({ .rect = { 0, 0.34f, 0.5f, 0.66f }, .bg = img::homebody::sozdatel_armchair, .focus = { 0.5f, 0.4f }, .zoom = 1.3f, .ignoreValidationErrors = true });
    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.5f }, .bg = img::homebody::sozdatel_kuni_close, .focus = { 0.5f, 0.42f }, .zoom = 1.15f });
    co_await kuni(Say { .text = "Ты где был?", .at = Point { 0.8f, 0.1f }, .width = 0.35f, .tailAt = Point { 0.64f, 0.26f } });
    panel({ .rect = { 0, 0, 0.5f, 0.5f }, .bg = img::homebody::sozdatel_worked, .focus = { 0.55f, 0.5f }, .zoom = 1.2f });
    co_await papik(Say { .text = "работал.", .at = Point { 0.25f, 0.1f }, .width = 0.42f, .tailAt = Point { 0.42f, 0.3f } });
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::sozdatel_kuni_close, .focus = { 0.53f, 0.33f }, .zoom = 1.6f });
    co_await kuni(Say { .text = "У себя в кабинете?", .at = Point { 0.78f, 0.15f }, .width = 0.4f, .tailAt = Point { 0.62f, 0.4f } });
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::homebody::sozdatel_guilty, .focus = { 0.57f, 0.45f }, .zoom = 1.6f });
    co_await papik(Say { .text = "…да.", .at = Point { 0.2f, 0.88f }, .width = 0.2f, .tailAt = Point { 0.38f, 0.66f } });
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::homebody::sozdatel_two_shot, .focus = { 0.45f, 0.4f } });
    co_await kuni(Say { .text = "Понятно…", .at = Point { 0.43f, 0.12f }, .width = 0.27f, .tailAt = Point { 0.29f, 0.22f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::homebody::sozdatel_armchair, .focus = { 0.5f, 0.45f }, .zoom = 1.2f, .ignoreValidationErrors = true });
    page();
    panel({ .rect = { 0, 0, 1, 0.46f }, .bg = img::homebody::desk_shock, .focus = { 0.55f, 0.42f }, .zoom = 1.2f, .ignoreValidationErrors = true });
    panel({ .rect = { 0.6f, 0.46f, 0.4f, 0.54f }, .bg = img::homebody::desk_phone, .focus = { 0.53f, 0.5f }, .ignoreValidationErrors = true });
    panel({ .rect = { 0, 0.46f, 0.6f, 0.54f }, .bg = img::homebody::desk_phone_close, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "Кунька тоже внимания хочет…", .kind = BubbleKind::THOUGHT, .at = Point { 0.18f, 0.13f }, .width = 0.3f, .tailAt = Point { 0.42f, 0.24f } });
}

/// The release goes out; the street of the walk from his window, the swings in the yard.
Scene<> thursdayRelease(const Ledger& L) {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::homebody::desk_deploy, .focus = { 0.4848f, 0.4247f }, .zoom = 1.6405f });
    screen(screens::invitation::chat({ "$ deploy prod", "migration_42 … ok", "17:58 deploy … ok" }, 6)); screenArea({ 0.5099f, 0.4247f, 0.0845f, 0.0735f });
    co_await lead(Say { .text = "так. ушло?", .at = Point { 0.8467f, 0.125f }, .tailAt = Point { 0.9375f, 0.3625f } });
    co_await papik(Say { .text = "ушло.", .at = Point { 0.15f, 0.3f }, .tailAt = Point { 0.25f, 0.4625f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::desk_release, .focus = { 0.45f, 0.45f }, .zoom = 1.2f });
    co_await lead(Say { .text = "без пожаров. спасибо, мужики.", .at = Point { 0.75f, 0.1668f }, .width = 0.24f, .tailAt = Point { 0.875f, 0.4f } });
    co_await lead(Say { .text = "и ты. иди спи.", .at = Point { 0.525f, 0.325f }, .join = true, .width = 0.2f, .tailAt = Point { 0.85f, 0.15f } });
    if (warm(L)) co_await creatorCall();

    // the eve (owner, 2026-12-14): Barsuk names the party and asks with whom, by messenger; no answer is demanded yet,
    // «не знаю». The choice comes with his reminder of the evening (06_finale/01_friday/Friday.cpp)
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::invitation::phone_hand, .focus = { 0.5114f, 0.4085f }, .zoom = 1.4859f });
    const kn::Notification party { "Барсук", "завтра у меня тусич. в восемь." }, withWhom { "Барсук", "ты с Куней или с кем-то?" }, dontKnow = kn::mine("не знаю");
    screen(screens::invitation::messenger("Барсук", { party, withWhom }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.12f });
    co_await beat();
    screen(screens::invitation::messenger("Барсук", { party, withWhom, dontKnow }));
    co_await beat();
    screen(screens::invitation::messenger("Барсук", { withWhom, dontKnow, { "Барсук", "ну и не знаю. приходи хоть каким" } }));   // no second buzz: one sfx a page (Story.NoSfxRepeatsOnAPage)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::homebody::desk_release, .focus = { 0.45f, 0.45f }, .zoom = 1.2f });
    co_await papik(Say { .text = "Тусич. Завтра. Люди.", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.7f }, .width = 0.24f, .tailAt = Point { 0.32f, 0.45f } });

    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::homebody::window_street, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "…качели.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.12f }, .width = 0.2f, .tailAt = Point { 0.5f, 1.05f } });

    // the same evening: he goes out by himself; Barsuk calls him there
    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::homebody::yard_alone, .focus = { 0.5f, 0.5f } });
    sound("buzz");
    co_await sfx("вжж", Point { 0.85f, 0.2f });   // the phone in his hand (the empty ground, not on his legs)
    co_await barsuk(Say { .text = "ты где?", .at = Point { 0.925f, 0.375f }, .width = 0.15f, .tailAt = Point { 0.8f, 0.7125f } });
    co_await papik(Say { .text = "на качелях.", .at = Point { 0.525f, 0.5f }, .width = 0.2f, .tailAt = Point { 0.675f, 0.45f } });
    co_await barsuk(Say { .text = "один?", .at = Point { 0.275f, 0.9f }, .tailAt = Point { 0.68f, 0.77f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::homebody::yard_alone, .focus = { 0.6f, 0.45f }, .zoom = 1.25f });
    co_await papik(Say { .text = "один.", .at = Point { 0.775f, 0.225f }, .tailAt = Point { 0.6625f, 0.3875f } });
    co_await barsuk(Say { .text = "о. вылез.", .at = Point { 0.4f, 0.775f }, .width = 0.2f, .tailAt = Point { 0.5875f, 0.875f } });
    co_await barsuk(Say { .text = "отшельник.", .at = Point { 0.15f, 0.8073f }, .join = true, .width = 0.2f, .tailAt = Point { 0.3875f, 0.8f } });
}

}   // namespace

Scene<> weekClose(Ledger& L, const beforeparty::invitation::Result& ch7) {
    const auto moscow = KN_WHY(ch7.visitedNika());
    music(moscow ? "nika_call" : "daily");   // the Wednesday call is hers
    if (moscow) {
        co_await wednesdayCall();
        music("daily");   // the call is over: Thursday
    } else if (!std::holds_alternative<beforeparty::one_shirt::VisitNotOffered>(ch7.visit)) co_await wednesdayChat();   // she called, he did not go
    KN_IF(gymWithYara(L)) co_await soreThursday();
    co_await thursdayRelease(L);
}

}   // namespace story

namespace {

using namespace story;

/// Week 2 as Start.cpp plays it, from chapter 12 to Thursday evening (to «Не на два дня» when it comes): the seams.
Scene<> week(Ledger L, const beforeparty::invitation::Result& ch7, const world::wedding::Result& ch4) {
    L.moments.add(Moment::PAPIK_LEFT_KUNI_AT_HOME_AT_LEAST_ONCE);   // the edge day: every route
    co_await chapterHomebody(L, ch7);
    KN_IF(gymWithYara(L)) co_await chapterGym(L, ch7);
    co_await wednesdayNoon(L);
    co_await chapterHood(L, ch4, world::care::Result {}, ch7);
    co_await weekClose(L, ch7);
    KN_IF(ch7.visitedNika() && L.bonds.papikBondToNika >= Thresholds::nikaMoveTalk) co_await chapterNotTwoDays(L);
}

world::wedding::Result workshop() { return world::wedding::Result { .airbrush = world::workshop::AirbrushGo {} }; }
world::wedding::Result home() { return world::wedding::Result { .airbrush = world::workshop::AirbrushStay {} }; }

}   // namespace

/// Back from Moscow, no workshop: the parents' dinner, Nika's two mugs, «Не на два дня».
KN_SANDBOX(week_moscow) {
    Ledger L;
    L.bonds.papikBondToNika = Thresholds::nikaMoveTalk;
    co_await week(L, beforeparty::invitation::Result { .visit = beforeparty::one_shirt::VisitGo {} }, home());
}

/// Nika called, he did not go; the workshop, «ещё месяц» (he writes to Irina first), her snow chat at night.
KN_SANDBOX(week_nika_called) {
    co_await week(Ledger {}, beforeparty::invitation::Result { .hood = beforeparty::irina::Hood { beforeparty::irina::HoodMonth {} }, .visit = beforeparty::one_shirt::VisitLater {} }, workshop());
}

/// Yara: her garage, the gym on Wednesday (and the sore Thursday), Irina quit (the hood by day).
KN_SANDBOX(week_yara) {
    Ledger L;
    L.moments.add(Moment::PAPIK_SAID_HE_HAS_A_HOME_GYM);   // ch5 «Подкол»: every route
    L.moments.add(Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);
    L.moments.add(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    L.bonds.papikBondToYara = Thresholds::yaraCall;   // YaraCalled
    co_await week(L, beforeparty::invitation::Result { .irinaQuit = true, .hood = beforeparty::irina::Hood { beforeparty::irina::HoodPaint {} }, .yara = beforeparty::yara_garage::YaraCalled { .garageRented = true } }, workshop());
}

/// Nobody: the courier, «из дома когда выходил?», the parents.
KN_SANDBOX(week_home) { co_await week(Ledger {}, beforeparty::invitation::Result {}, home()); }

/// Thursday alone, Kuni warm: the release, he dozes off, «СОЗДАТЕЛЬ!» pulls him into the cabinet.
KN_SANDBOX(thursday_warm) {
    Ledger L;
    L.bonds.papikBondToKuni = Thresholds::kuniWarm;
    co_await weekClose(L, beforeparty::invitation::Result {});
}

/// The same Thursday, Kuni not warm: the release goes straight to the window.
KN_SANDBOX(thursday_cool) {
    Ledger L;
    co_await weekClose(L, beforeparty::invitation::Result {});
}
