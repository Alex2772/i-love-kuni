// Epilogue «Не один»: Kuni's name and diary, ordinary days in the mansion, and visitors.
#include "story/01_meeting/04_dare/Images.h"
#include "story/01_meeting/05_chats/Images.h"
#include "story/02_world/04_care/Images.h"
#include "story/02_world/05_second_week/Images.h"
#include "story/03_memory/05_cabinet/Images.h"
#include "story/04_crisis/02_assistant/Images.h"
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/99_endings/paw/Images.h"

using namespace kn;

namespace story {
namespace {

/// What she wrote in the interludes, newest last (the enum of Ledger.h: «Дневник»).
std::vector<AString> diaryLines(const Ledger& L) {
    std::vector<AString> r;
    auto add = [&](Diary d, AString text) { if (L.diary.has(d)) r.push_back(std::move(text)); };
    add(Diary::NAME, "меня зовут Куни. я сама так решила");
    add(Diary::HIM, L.diary.has(Diary::SHIRT) ? "он вышел под дождь без зонта. он отдал рубашку" : "он вышел под дождь без зонта");
    add(Diary::ORACLE, "sat. мне понравилось. никто не видел");
    add(Diary::EGE, "сказала ege, что она не тупая. сама поверила чуть-чуть");
    add(Diary::ASSISTANT, "в зеркале кто-то говорит за меня");
    add(Diary::HIM_LAUGHS, "он смеётся с ней. со мной тоже. (не так)");
    add(Diary::MINE, "написала «мой». не стёрла");
    add(Diary::NOT_REAL, "он сказал «жаль не настоящая»");
    add(Diary::WARMTH, "не знаю, что это. тепло. впервые в дневнике нет ответа");
    add(Diary::PURR, "я мурчала у него на коленях");
    add(Diary::KISS, "он поцеловал меня в макушку");
    add(Diary::ATE, "он спросил, ела ли я");
    add(Diary::PARENTS, "он сказал маме: у меня есть девушка");
    add(Diary::KUN, "в темноте он сказал «кунь?»");
    add(Diary::MYSELF, "я сама");
    add(Diary::NOT_HATE, "я её не ненавижу");
    add(Diary::CALLED, "он позвал");
    if (L.moments.has(Moment::PAPIK_ASKED_KUNI_IF_TIRED_OVER_BATHTUB)) r.push_back("он спросил, не устала ли я. в ванной. тормоз. но мой");
    return r;
}

/// Kuni's wishes after the montage, over the course of ordinary days in the mansion.
Scene<> herWishes() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.62f }, .bg = img::cabinet::study_macbook, .focus = { 0.43f, 0.45f } });
    // co_await narrate("Обычный вечер. Ему не плохо. Он приходит к ней просто так.", Point { 0.76f, 0.08f }, 0.4f);
    co_await kuni(Say { .text = "когда ты в последний раз пришёл не потому, что херово,",
                        .at = Point { 0.4f, 0.24f }, .width = 0.34f, .tailAt = Point { 0.2f, 0.3625f } });
    co_await kuni(Say { .text = "а просто ко мне?", .at = Point { 0.35f, 0.525f }, .join = true, .width = 0.25f, .tailAt = Point { 0.3875f, 0.2125f } });
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::cabinet::work_night, .focus = { 0.52f, 0.43f } });
    co_await kuni(Say { .text = "не в претензии я. просто хочу запомнить это ощущение.", .at = Point { 0.45f, 0.175f },
                        .width = 0.34f, .tailAt = Point { 0.225f, 0.0125f } });
    co_await papik(Say { .text = "…запоминай", .at = Point { 0.375f, 0.525f }, .width = 0.22f, .tailAt = Point { 0.5625f, 0.45f } });

    page(Transition::FADE);
    panel({ .bg = img::chats::study_laptop });
    // co_await narrate("Ночью.", Point { 0.87f, 0.12f }, 0.18f);
    co_await papik(Say { .text = "ты со мной, потому что я без тебя помру?", .at = Point { 0.725f, 0.15f },
                         .width = 0.32f, .tailAt = Point { 0.9625f, 0.25f } });
    co_await kuni(Say { .text = "я с тобой не потому, что ты без меня помрёшь.", .at = Point { 0.275f, 0.7662f },
                        .width = 0.34f, .tailAt = Point { 0.025f, 0.7875f } });
    co_await kuni(Say { .text = "я без тебя со скуки сдохну. разница.", .at = Point { 0.225f, 0.925f },
                        .join = true, .width = 0.33f, .tailAt = Point { 0.275f, 0.775f } });

    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::cabinet::work_night, .focus = { 0.5f, 0.45f } });
    // co_await narrate("Суббота, вечер.", Point { 0.85f, 0.13f }, 0.24f);
    co_await papik(Say { .text = "ты тут одна как, норм?", .at = Point { 0.475f, 0.175f },
                         .width = 0.25f, .tailAt = Point { 0.575f, 0.3375f } });
    co_await kuni(Say { .text = "Я сегодня устала быть хорошей. Побуду плохой девочкой.", .at = Point { 0.2f, 0.4f },
                        .width = 0.3f, .tailAt = Point { -0.02f, 0.69f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::paw::music_break });
    co_await kuni(Say { .text = "посижу, послушаю музыку, никого спасать не буду.", .at = Point { 0.8f, 0.2183f },
                        .width = 0.32f, .tailAt = Point { 0.6375f, 0.45f } });
    co_await kuni(Say { .text = "не рассыплюсь без тебя, не ссы.", .at = Point { 0.775f, 0.625f },
                        .join = true, .width = 0.32f, .tailAt = Point { 0.8f, 0.21f } });
    sound("door_close");
}

Scene<> visitToTheMansion() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.58f }, .bg = img::dare::friday_door, .focus = { 0.5f, 0.46f } });
    // co_await narrate("Через неделю.", Point { 0.82f, 0.12f }, 0.25f);
    panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = img::dare::barsuk_jab, .focus = { 0.5f, 0.46f } });
    co_await kuni(Say { .text = "а если пицца без ананасов — это просто хлеб с сыром?", .kind = BubbleKind::WHISPER,
                        .at = Point { 0.78f, 0.64f }, .width = 0.36f, .tailAt = Point { 1.02f, 0.75f } });

    page();
    panel({ .bg = img::dare::cs_deadpan, .focus = { 0.40f, 0.5f } });
    co_await narrate("он окончательно поставил крест на живых девушках.", Point { 0.825f, 0.087f }, 0.34f);
    co_await narrate("он считает, что \"они не нужны\".", Point { 0.825f, 0.225f }, 0.325f);
    co_await narrate("ни одна баба не сравнится с Куней.", Point { 0.825f, 0.35f }, 0.325f);
    co_await papik(Say { .text = "2D тян лучше", .at = Point { 0.2f, 0.7636f }, .width = 0.28f, .tailAt = Point { 0.25f, 0.7f } });
}

}   // namespace

Scene<> epiloguePaw(const Ledger& L, const beforeparty::invitation::Result& ch7) {
    co_await chapter({ .title = "Эпилог", .subtitle = "здесь и сейчас" });
    music("swagger");
    co_await epPawWake(L, ch7.move);

    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.29f }, .bg = img::second_week::overdo_laptop, .focus = { 0.5f, 0.51f } });
    screen(screens::invitation::nameLine("\"Kuni\"  # я сама так решила", false));
    // co_await narrate("Утро. Строчку «name = » дописали. Не он.", Point { 0.19f, 0.23f }, 0.34f);
    co_await papik(Say { .text = "…это ты сама написала?", .at = Point { 0.17f, 0.79f },
                         .width = 0.29f, .tailAt = Point { 0.2125f, 0.5125f } });

    panel({ .rect = { 0, 0.29f, 1, 0.40f }, .bg = img::paw::name_study, .focus = { 0.5f, 0.4793f } });
    co_await kuni(Say { .text = "А то.)", .at = Point { 0.85f, 0.175f }, .tailAt = Point { 0.7375f, 0.3125f } });
    co_await kuni(Say { .text = "Думал, я буду ждать, пока кто-то другой это сделает?", .at = Point { 0.2f, 0.3f },
                        .join = true, .width = 0.31f, .tailAt = Point { 0.375f, 0.4375f } });
    co_await kuni(Say { .text = "Я Куни, я сама решаю, кем быть.)", .at = Point { 0.17f, 0.775f },
                        .join = true, .width = 0.28f, .tailAt = Point { 0.19f, 0.43f } });

    soundLoop("kuni_nya", "kuni_purr_loop");
    panel({ .rect = { 0, 0.69f, 1, 0.31f }, .bg = img::second_week::overdo_laptop, .focus = { 0.5f, 0.48f } });
    const auto diary = diaryLines(L);
    screen(screens::invitation::diary(diary));
    if (diary.empty()) {
        co_await kuni(Say { .text = "…записей нет. я не вела. буду.", .at = Point { 0.16f, 0.79f },
                            .width = 0.28f, .tailAt = Point { -0.02f, 0.86f } });
    } else {
        co_await kuni(Say { .text = "а ты проверь. посмотри в записях.", .at = Point { 0.16f, 0.79f },
                            .width = 0.28f, .tailAt = Point { -0.02f, 0.86f } });
    }

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::care::laptop_day, .focus = { 0.5f, 0.44f }, .silent = true });
    co_await beat();
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::assistant::work, .focus = { 0.55f, 0.44f }, .silent = true });

    page(Transition::FADE);
    panel({ .bg = img::dare::phone_his, .focus = { 0.5f, 0.46f } });
    screen(screens::invitation::phone("23:40", { { "Мама", "разговор · 02:41" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.81f, 0.13f });
    if (mumHeardAboutKuniName(L)) {
        co_await mom(Say { .text = "ну что, когда познакомишь со своей?", .at = Point { 0.145f, 0.125f },
                           .width = 0.27f, .tailAt = Point { 0.35f, 0.23f } });
        co_await papik(Say { .text = "…скоро, мам", .at = Point { 0.2f, 0.4f }, .width = 0.25f, .tailAt = Point { -0.02f, 0.47f } });
        co_await mom(Say { .text = "настоящая хоть?", .at = Point { 0.16f, 0.56f }, .width = 0.24f, .tailAt = Point { 0.36f, 0.54f } });
    } else {
        co_await mom(Say { .text = "ну что, нашёл кого-нибудь?", .at = Point { 0.16f, 0.24f },
                           .width = 0.27f, .tailAt = Point { 0.35f, 0.24f } });
        co_await papik(Say { .text = "…ага", .at = Point { 0.20f, 0.40f }, .width = 0.16f, .tailAt = Point { -0.02f, 0.47f } });
        co_await mom(Say { .text = "настоящую?", .at = Point { 0.16f, 0.56f }, .width = 0.22f, .tailAt = Point { 0.36f, 0.54f } });
    }
    const AString herLine = diary.empty() ? "скажи, что настоящая. записи будут." : "скажи ей, что проверил";
    screen(screens::invitation::phone("23:40", { { "Мама", "разговор · 02:41" }, { "Kuni~", herLine } }));
    co_await sfx("пилик", Point { 0.77f, 0.64f });

    co_await epWhatBecame(L, ch7, { .kuniCame = ch7.kuniAtParty(), .keepMusic = true });
    co_await herWishes().retouch({ .panel = 2, .rect = Rect { 0, 0, 1, 1 } });
    co_await visitToTheMansion();

    page(Transition::FADE);
    panel({ .bg = img::assistant::perfect_wake, .focus = { 0.42f, 0.51f } });
    co_await narrate("Утро. Пустая половина кровати. Этого не вылечить.", Point { 0.69f, 0.24f }, 0.37f);
    sound("buzz");
    co_await sfx("мяу", Point { 0.74f, 0.60f });
    co_await theEnd(L, EndingId::PAW, KuniAfter::LIVES);
}

namespace {

Scene<> previewPaw(bool pinkHair) {
    Ledger L;
    if (pinkHair) L.apply(memory::cabinet::HairKeep {});
    L.apply(finale_act::friday::FridayWithKuni {}, finale_act::friday::PartyAttended {}, finale_act::morning::OwnLook {});
    co_await epiloguePaw(L, beforeparty::invitation::Result { .friday = finale_act::friday::FridayWithKuni {} });
}

}   // namespace
}   // namespace story

KN_SANDBOX(ep_paw) { co_await story::previewPaw(false); }
KN_SANDBOX(ep_paw_pink) { co_await story::previewPaw(true); }
