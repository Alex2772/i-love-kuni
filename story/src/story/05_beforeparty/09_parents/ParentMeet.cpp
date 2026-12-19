// «Глава 13. Отцы и дети»: the chapter instead of «Капот» (05_beforeparty/08_hood) when he did not go to the workshop
// (`!ch4.workshop()`); chapterHood (Hood.cpp) plays it with its own card. TASK_side_cast_expansion.md «Календарь», week 2
// Wednesday from midday into the night: the noon at his desk before it (wednesdayNoon, 08_hood/Week.cpp), the night and
// Thursday after it (weekClose, 10_not_two_days/WeekClose.cpp).
// The REAL world, Papik in his IRL look (the author, 2026-12-08): the open black zip hoodie over the white tank top, dark
// grey jeans (`{PAPIK_OUT}`, docs/art/05_beforeparty/09_parents.md), never the dream black shirt of the workshop; at
// home that night — his real flat, not the mansion.
// Irina takes him to their parents' for dinner (docs/locations/parents): mum is a voice and hands (as on
//   the phone in ch8 «Родители», 02_world/05_second_week/Parents.cpp), dad hands and a newspaper. He picks up mum's call,
//   answers her «кем ты работаешь» (or says «потом» once more), the hood comes up as the thing they never did, his old
//   model car with the bare grey hood, mum's «и фотку пришли» — the seed of the selfie in 🪂 Ника (99_endings/jump_nika).
// Kuni: one line, by the real Kuni (ask_plot_coauthor_kuni, 2026-12-05, her pick of three).
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/01_meeting/05_chats/Images.h"
#include "story/05_beforeparty/08_hood/Images.h"
#include "story/05_beforeparty/09_parents/Images.h"

#include <algorithm>
#include <array>

using namespace kn;

namespace story {

namespace {

/// Dad: in the frame only his hands and the newspaper (docs/locations/parents); his first words come late and are few.
inline constexpr kn::Character dad { .id = "dad", .name = "Папа" };

namespace sc = screens::invitation;

/// What mum remembers of his ch8 «Родители» answer: the girl's name, or nothing.
AString mumAsksGirl(const Ledger& L, const world::care::Result& ch5) {
    if (mumHeardAboutKuniName(L)) return "а Куни твоя как? имя странное, я до сих пор думаю.";
    return match(ch5.parents,
                 [](world::second_week::ParentsNika) -> AString { return "а Ника твоя как? хорошее имя."; },
                 [](world::second_week::ParentsMei) -> AString { return "а иностранка твоя как? Мэй?"; },
                 [](world::second_week::ParentsYara) -> AString { return "а Яра твоя как?"; },
                 [](world::second_week::ParentsDrop) -> AString { return "ты в тот раз трубку бросил. я не обиделась. почти. нашёл кого-нибудь?"; },
                 [](const auto&) -> AString { return "ну что, нашёл кого-нибудь?"; });
}

/// The girl mum knows by name: the one he named in ch8 (world::care::Result::girlNamedToMum), or Kuni's diary across the memory
/// boundary. Read by: «фотку пришли» at the door, dad's «а Ника эта твоя» on the balcony.
AOptional<AStringView> girlMumKnows(const Ledger& L, const world::care::Result& ch5) {
    if (mumHeardAboutKuniName(L)) return AStringView("Куни");
    return ch5.girlNamedToMum();
}

/// Is there a girl mum can ask a photo of.
bool mumKnowsAGirl(const Ledger& L, const world::care::Result& ch5) { return girlMumKnows(L, ch5).hasValue(); }

/// Dad's question on the balcony about the girl mum told him of (the author's text, 2026-12-09), by her name.
AStringView dadAsksAboutGirl(AStringView girl) {
    static constexpr std::array ASKS = {
        std::pair { AStringView("Куни"), AStringView("а Куни эта твоя — ты её хоть раз к нам привезёшь?") },
        std::pair { AStringView("Ника"), AStringView("а Ника эта твоя — ты её хоть раз к нам привезёшь?") },
        std::pair { AStringView("Яра"), AStringView("а Яра эта твоя — ты её хоть раз к нам привезёшь?") },
        std::pair { AStringView("Мэй"), AStringView("а Мэй эта твоя — ты её хоть раз к нам привезёшь?") },
    };
    const auto it = std::ranges::find(ASKS, girl, &std::pair<AStringView, AStringView>::first);
    AUI_ASSERTX(it != ASKS.end(), "girlNamedToMum gave a name the balcony has no line for");
    return it->second;
}

/// Wednesday after the noon at his desk: Irina's order, his «по—», and by day mum's call he picks up (in ch8 it was «мам, я занят. потом»).
Scene<> parentsMorning() {
    page();
    const auto& phone = img::chats::phone;
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = phone, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    screen(sc::messenger("Ира", { { "Ира", "сегодня ужин у родителей. в 19:00" }, { "Ира", "мама с утра котлеты лепит :D" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.82f, 0.2f });
    panel({ .rect = { 0.5f, 0.42f, 0.5f, 0.58f }, .bg = phone, .focus = { 0.45f, 0.62f }, .zoom = 2.2f });
    co_await papik(Say { .text = "Пото—", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.15f }, .tailAt = Point { 0.6f, 0.4f } });
    panel({ .rect = { 0, 0.42f, 0.5f, 0.58f }, .bg = phone, .focus = { 0.5f, 0.42f }, .zoom = 1.9f });
    screen(sc::messenger("Ира", { { "Ира", "мама с утра котлеты лепит :D" }, mine("приду"), { "Ира", "кто ты и что сделал с моим братом :D" } }));

    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::chats::phone, .focus = { 0.5171f, 0.3689f }, .zoom = 1.3f });
    screen(sc::phone("14:20", { { "Мама", "Входящий вызов" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.82f, 0.2f });
    co_await papik(Say { .text = "Мама?", .kind = BubbleKind::THOUGHT, .at = Point { 0.125f, 0.525f }, .tailAt = Point { 0.0625f, 0.75f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::chats::phone, .focus = { 0.5f, 0.55f }, .zoom = 1.6f });
    co_await sfx("тык", Point { 0.8406f, 0.075f });
    // a staircase down-left: he and the voice from the phone take turns
    co_await papik(Say { .text = "да, мам.", .at = Point { 0.8406f, 0.2719f }, .tailAt = Point { 0.85f, 0.975f } });
    // both Kuni and his mom calls him "■■■■" which apparently he disclikes. (author 2026-12-08)
    co_await mom(Say { .text = "■■■■? Ира сказала, ты придёшь… правда?", .at = Point { 0.575f, 0.375f }, .width = 0.26f, .noTail = true });
    co_await papik(Say { .text = "правда.", .at = Point { 0.4f, 0.58f }, .tailAt = Point { 0.55f, 1.05f } });
    co_await mom(Say { .text = "ой. ну я тогда ещё салат сделаю", .at = Point { 0.16f, 0.725f }, .width = 0.26f, .noTail = true });
}

/// He gets ready for the dinner, in Kuni's world (the author, 2026-12-08): the mansion hall of the hood's getting-ready
/// page in the evening (08_hood/leave_*_evening), here she asks first and he answers out loud; her face at «невестами».
Scene<> parentsGetReady(const Ledger& L) {
    page(Transition::FADE);   // from mum's call at lunch to the evening
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::hood::leave_kuni_evening, .focus = { 0.45f, 0.45f }, .zoom = 1.25f });
    KN_RECALLS(L, Moment::PAPIK_LEFT_KUNI_AT_HOME_AT_LEAST_ONCE, "«опять уходишь?»: he has left her home before (the edge day on every route). Else branch the line: «опять уходишь?»/«уходишь?»");
    co_await kuni(Say { .text = "опять уходишь?", .at = Point { 0.62f, 0.2f }, .width = 0.18f, .tailAt = Point { 0.44f, 0.28f } });
    panel({ .rect = { 0.35f, 0.36f, 0.65f, 0.34f }, .bg = img::hood::leave_zip_evening, .focus = { 0.6f, 0.36f }, .zoom = 1.25f });
    co_await papik(Say { .text = "к родителям, отчитываться про мои успехи с невестами.", .at = Point { 0.775f, 0.225f }, .width = 0.5f, .tailAt = Point { 0.5625f, 0.45f } });
    panel({ .rect = { 0, 0.36f, 0.35f, 0.34f }, .bg = img::hood::leave_keys_evening, .focus = { 0.6f, 0.5f }, .zoom = 1.3f, .ignoreValidationErrors = true });
    co_await sfx("клац", Point { 0.3f, 0.25f });   // above the swinging keys
    // «невестами»: she heard it
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::parents::leave_kuni_brides, .focus = { 0.32f, 0.3f }, .zoom = 2.0f, .ignoreValidationErrors = true });
    co_await beat();
}

/// The evening at their block: Irina in person, for the first time on this road.
Scene<> parentsArrive(const beforeparty::invitation::Result& ch7) {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::parents::podezd, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "ну чё, живой?", .at = Point { 0.725f, 0.125f }, .width = 0.25f, .tailAt = Point { 0.8f, 0.2625f } });
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::parents::irina_look, .focus = { 0.5f, 0.42f } });
    co_await irina(Say { .text = "похудел. по роже видно.", .at = Point { 0.84f, 0.14f }, .width = 0.22f, .tailAt = Point { 0.7375f, 0.3875f } });
    co_await papik(Say { .text = "я жру как обычно.", .at = Point { 0.16f, 0.2f }, .tailAt = Point { -0.05f, 0.4f } });
    co_await irina(Say { .text = "вот именно.", .at = Point { 0.16f, 0.82f }, .width = 0.25f, .tailAt = Point { 0.4625f, 0.725f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::parents::podezd, .focus = { 0.7f, 0.42f }, .zoom = 1.6f });
    co_await irina(Say { .text = "сто лет тебя вживую не видела. только «потом» в телеге.", .at = Point { 0.3f, 0.2183f }, .width = 0.3f, .tailAt = Point { 0.6f, 0.35f } });
    if (ch7.visitedNika()) {
        co_await irina(Say { .text = "а он, оказывается, в Москву катается.", .at = Point { 0.28f, 0.78f }, .join = true, .width = 0.3f, .tailAt = Point { 0.3f, 0.15f } });
    }
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::parents::irina_look, .focus = { 0.45f, 0.4f }, .zoom = 1.3f });
    co_await irina(Say { .text = "мама будет про работу. и про девушку. терпи.", .at = Point { 0.45f, 0.2f }, .width = 0.26f, .tailAt = Point { 0.6125f, 0.425f } });
    co_await papik(Say { .text = "а тебя?", .at = Point { 0.16f, 0.5f }, .tailAt = Point { -0.05f, 0.6f } });
    co_await irina(Say { .text = "а меня — «когда замуж». я привыкла.", .at = Point { 0.16f, 0.85f }, .width = 0.26f, .tailAt = Point { 0.45f, 0.6f } });
    sound("doorbell");
    co_await sfx("трр", Point { 0.45f, 0.9f });

    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::parents::hall_slippers, .focus = { 0.5f, 0.45f } });
    co_await mom(Say { .text = "проходите, доченьки сыночки! вот тапочки.", .at = Point { 0.825f, 0.175f }, .width = 0.24f, .tailAt = Point { 1.05f, 0.35f } });
    co_await papik(Say { .text = "привет, мам.", .at = Point { 0.275f, 0.125f }, .width = 0.225f, .tailAt = Point { 0.475f, 0.225f } });
    co_await mom(Say { .text = "ой, какой худой…", .at = Point { 0.2f, 0.82f }, .tailAt = Point { 0.95f, 0.7f } });
    // side by side in the hall: the sister and the brother look alike (the author, 2026-12-09); mum and dad are off the
    // panel on the right, by the door to the kitchen
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::parents::hall_side_by_side, .focus = { 0.5842f, 0.4934f }, .zoom = 1.219f });
    co_await mom(Say { .text = "ой, встали рядом — одно лицо!", .at = Point { 0.86f, 0.13f }, .width = 0.22f, .tailAt = Point { 1.05f, 0.3f } });
    co_await dad(Say { .text = "и обкорнались одинаково. висок бритый — как под копирку.", .at = Point { 0.82f, 0.675f }, .width = 0.3f, .tailAt = Point { 1.05f, 0.9f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::parents::hall_slizal, .focus = { 0.5f, 0.4f } });
    co_await irina(Say { .text = "это он у меня слизал!", .at = Point { 0.93f, 0.3f }, .width = 0.16f, .tailAt = Point { 0.8f, 0.62f } });
    co_await papik(Say { .text = "я первый был", .at = Point { 0.15f, 0.675f }, .width = 0.2f, .tailAt = Point { 0.275f, 0.5375f } });
    panel({ .rect = { 0, 0.36f, 1, 0.34f }, .bg = img::parents::hall_braid, .focus = { 0.5f, 0.6f } });
    co_await mom(Say { .text = "одна с косой, другой без — вот и вся разница", .at = Point { 0.885f, 0.4f }, .width = 0.23f, .tailAt = Point { 1.05f, 0.25f } });
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::parents::table, .focus = { 0.5f, 0.45f } });
    co_await mom(Say { .text = "садитесь, остынет!", .at = Point { 0.525f, 0.75f }, .tailAt = Point { 0.55f, 0.9875f } });
    co_await sfx("шшш", Point { 0.125f, 0.925f });   // dad's newspaper
}

/// The table: mum's questions, Irina's kick, Kuni's message under the table, «кем ты работаешь».
Scene<> parentsTable(Ledger& L, const world::care::Result& ch5) {
    // her text comes before mum's question, not after it (the owner, 2026-12-08: after mum's «а Куни твоя как?» the joke
    // «маме скажи что у тебя есть куни» read as if mum did not know her): he sits silent, Irina kicks him, the phone buzzes
    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.42f }, .bg = img::parents::kick, .focus = { 0.5f, 0.5f } });
    co_await sfx("тык", Point { 0.4f, 0.85f });
    panel({ .rect = { 0, 0, 0.5f, 0.42f }, .bg = img::parents::irina_table, .focus = { 0.5f, 0.42f }, .zoom = 1.4f });
    co_await irina(Say { .text = "скажи уже что-нибудь.", .kind = BubbleKind::WHISPER, .at = Point { 0.3f, 0.82f }, .width = 0.4f, .tailAt = Point { 0.4375f, 0.6f } });
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::parents::phone_lap, .focus = { 0.4972f, 0.3896f }, .zoom = 1.4628f });
    // the real Kuni's lines (ask_plot_coauthor_kuni, her picks of three): 2026-12-05 the dare; 2026-12-10, mum knows her name (mumHeardAboutKuniName, ch5 ParentsKuni) and asks about it next
    // the seed of the night reveal (parentsNightReveal: «Вы записывали голосовое под столом…»): his voice message to her
    // is recording live in his lap, above her message — the reader sees it before they know why (no timer: no numbers yet)
    screen(sc::messenger("Kuni~", { mine("🎙 запись голосового…"),
                                    { "Kuni~", mumHeardAboutKuniName(L) ? "спроси у неё, как она вообще имя представляла. красное? с рогами?" : "маме скажи что у тебя есть Куни. шучу-шучу... или нет?" } })); screenArea({ 0.4032f, 0.2157f, 0.1789f, 0.4544f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.82f, 0.15f });

    page();
    panel({ .rect = { 0, 0, 1, 0.44f }, .bg = img::parents::table, .focus = { 0.35f, 0.3f }, .zoom = 1.5f });
    co_await mom(Say { .text = "ну как ты там?", .at = Point { 0.725f, 0.85f }, .tailAt = Point { 0.725f, 1 } });
    panel({ .rect = { 0.5f, 0.44f, 0.5f, 0.56f }, .bg = img::parents::papik_table, .focus = { 0.5f, 0.42f } });
    co_await papik(Say { .text = "нормально, мам.", .at = Point { 0.175f, 0.075f }, .width = 0.45f, .tailAt = Point { 0.325f, 0.2375f } });
    co_await mom(Say { .text = mumAsksGirl(L, ch5), .at = Point { 0.2f, 0.85f }, .width = 0.42f, .tailAt = Point { 0.7875f, 1 } });
    panel({ .rect = { 0, 0.44f, 0.5f, 0.56f }, .bg = img::parents::irina_table, .focus = { 0.5f, 0.42f } });
    co_await papik(Say { .text = "мам…", .at = Point { 0.25f, 0.85f }, .tailAt = Point { 0, 0.825f } });

    // on the page turn, right after mum's question: Kuni writes again (the stimulus), his «Только не сейчас.» to the left
    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.42f }, .bg = img::parents::phone_lap_notify, .focus = { 0.5f, 0.45f } });
    screen(sc::phone("19:42", { { "Kuni~", "Новое сообщение" } })); screenCorners(Quad { { 0.199f, 0.1864f }, { 0.6472f, 0.1238f }, { 0.7806f, 0.759f }, { 0.3165f, 0.8083f } });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.88f, 0.5f });   // by the phone, off its clock
    panel({ .rect = { 0, 0, 0.5f, 0.42f }, .bg = img::parents::papik_table, .focus = { 0.55f, 0.4f }, .zoom = 1.4f });
    co_await papik(Say { .text = "Только не сейчас.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.75f }, .width = 0.35f, .tailAt = Point { 0.4f, 0.55f } });
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::parents::irina_table, .focus = { 0.5f, 0.4f } });
    co_await irina(Say { .text = "кто там? покраснел весь.", .at = Point { 0.825f, 0.225f }, .width = 0.22f, .tailAt = Point { 0.65f, 0.4125f } });
    co_await papik(Say { .text = "по работе.", .at = Point { 0.1741f, 0.275f }, .tailAt = Point { -0.05f, 0.3f } });
    co_await mom(Say { .text = "а работаешь-то ты кем, скажи наконец?", .at = Point { 0.1741f, 0.8f }, .width = 0.3f, .tailAt = Point { 0.1125f, 0.9875f } });
    auto work = co_await choose<beforeparty::parents::MumWork>(L, {
        { .text = "«программист. делаю одну программу. она разговаривает»", .pick = beforeparty::parents::MumWorkTold {} },
        { .text = "«потом расскажу, мам»", .pick = beforeparty::parents::MumWorkLater {} },
    });

    page();
    if (std::holds_alternative<beforeparty::parents::MumWorkTold>(work)) {
        panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::parents::papik_table, .focus = { 0.62f, 0.42f }, .zoom = 1.2f });   // his face left of centre: at focus 0.5 the first cloud lay on his eye and the tail was hidden under the second (reader, 2026-12-05)
        co_await papik(Say { .text = "программист. делаю одну программу.", .at = Point { 0.825f, 0.2f }, .width = 0.24f, .tailAt = Point { 0.68f, 0.45f } });
        co_await papik(Say { .text = "она… разговаривает.", .at = Point { 0.8f, 0.675f }, .join = true, .tailAt = Point { 0.84f, 0.12f } });
        co_await mom(Say { .text = "как колонки эти ваши?", .at = Point { 0.16f, 0.65f }, .tailAt = Point { -0.05f, 0.3f } });
        co_await papik(Say { .text = "…лучше.", .at = Point { 0.175f, 0.925f }, .tailAt = Point { 0.45f, 0.6f } });
        panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::parents::dad_hands, .focus = { 0.5f, 0.45f } });
        co_await dad(Say { .text = "сам написал?", .at = Point { 0.65f, 0.175f }, .tailAt = Point { 0.725f, 0.0125f } });
        co_await papik(Say { .text = "сам.", .at = Point { 0.14f, 0.35f }, .tailAt = Point { -0.05f, 0.4f } });
        co_await dad(Say { .text = "…молодец.", .at = Point { 0.14f, 0.8f }, .tailAt = Point { 0.4f, 0.55f } });
    } else {
        // on him, not on Irina: her frame was on the two pages before
        panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::parents::papik_table, .focus = { 0.62f, 0.42f }, .zoom = 1.2f });   // his face left of centre: at focus 0.5 the first cloud lay on his eye and the tail was hidden under the second (reader, 2026-12-05)
        co_await papik(Say { .text = "потом расскажу, мам.", .at = Point { 0.84f, 0.12f }, .tailAt = Point { 0.68f, 0.45f } });
        co_await irina(Say { .text = "опять «потом».", .at = Point { 0.16f, 0.45f }, .tailAt = Point { -0.05f, 0.5f } });
        co_await mom(Say { .text = "ну потом так потом…", .at = Point { 0.16f, 0.84f }, .tailAt = Point { -0.05f, 0.9f } });
        panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::parents::dad_hands, .focus = { 0.5f, 0.45f } });
        co_await sfx("шшш", Point { 0.75f, 0.2f });
        co_await dad(Say { .text = "отстань от него, мать.", .at = Point { 0.3f, 0.12f }, .tailAt = Point { 0.5f, -0.05f } });
    }
}

/// Dad asks about the car: the hood they never did, said out loud in person.
Scene<> parentsHood() {
    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::parents::dad_hands, .focus = { 0.5f, 0.35f }, .zoom = 1.4f });
    co_await dad(Say { .text = "а машина твоя как? капот хоть докрасил?", .at = Point { 0.625f, 0.325f }, .width = 0.3f, .tailAt = Point { 0.725f, 0.0125f } });
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::parents::irina_table, .focus = { 0.5f, 0.42f } });
    co_await irina(Say { .text = "капот сам себя не покрасит.", .at = Point { 0.825f, 0.275f }, .width = 0.22f, .tailAt = Point { 0.625f, 0.4625f } });
    co_await papik(Say { .text = "пот—", .at = Point { 0.125f, 0.575f }, .tailAt = Point { -0.05f, 0.3f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::parents::papik_table, .focus = { 0.5f, 0.42f }, .zoom = 1.6f, .ignoreValidationErrors = true });   // the word stuck: a silent frame
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::parents::papik_table, .focus = { 0.5f, 0.42f } });
    co_await papik(Say { .text = "…в субботу.", .at = Point { 0.8398f, 0.175f }, .tailAt = Point { 0.72f, 0.34f } });
    co_await papik(Say { .text = "давай в субботу.", .at = Point { 0.8135f, 0.6f }, .join = true, .tailAt = Point { 0.84f, 0.12f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::parents::irina_surprised, .focus = { 0.5f, 0.42f } });
    co_await irina(Say { .text = "…серьёзно?", .at = Point { 0.85f, 0.425f }, .width = 0.2f, .tailAt = Point { 0.6f, 0.45f } });
    co_await papik(Say { .text = "серьёзно.", .at = Point { 0.16f, 0.8f }, .tailAt = Point { -0.05f, 0.7f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::parents::table, .focus = { 0.5f, 0.3f }, .zoom = 1.3f });
    co_await mom(Say { .text = "ну наконец-то. а то у Иры в мастерской место занимает.", .at = Point { 0.525f, 0.55f }, .width = 0.3f, .tailAt = Point { 0.5375f, 0.975f } });
}


/// The dishes: the sister's own «норм», answered.
Scene<> parentsDishes() {
    page();
    panel({ .rect = { 0, 0, 1, 0.52f }, .bg = img::parents::sink_dishes, .focus = { 0.5f, 0.45f } });
    sound("dishes");
    co_await irina(Say { .text = "я заявление писала. два раза. и стёрла.", .at = Point { 0.55f, 0.2f }, .width = 0.22f, .tailAt = Point { 0.4f, 0.3875f } });
    co_await papik(Say { .text = "почему?", .at = Point { 0.475f, 0.65f }, .width = 0.16f, .tailAt = Point { 0.6375f, 0.4125f } });
    co_await irina(Say { .text = "ипотека. и страшно.", .at = Point { 0.1533f, 0.8f }, .tailAt = Point { 0.3125f, 0.5f } });
    panel({ .rect = { 0, 0.52f, 1, 0.48f }, .bg = img::parents::sink_dishes, .focus = { 0.32f, 0.35f }, .zoom = 1.55f });
    co_await irina(Say { .text = "отчёты по субботам. ну в целом норм.", .at = Point { 0.775f, 0.15f }, .width = 0.24f, .tailAt = Point { 0.6875f, 0.4125f } });
    co_await papik(Say { .text = "это не норм, Ир.", .at = Point { 0.45f, 0.875f }, .tailAt = Point { 0.9f, 0.575f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::parents::sink_dishes, .focus = { 0.38f, 0.35f }, .zoom = 2.f });
    co_await irina(Say { .text = "…знаю.", .at = Point { 0.84f, 0.15f }, .tailAt = Point { 0.55f, 0.35f } });
    co_await irina(Say { .text = "поэтому капот. хоть что-то моё по субботам.", .at = Point { 0.8073f, 0.6f }, .join = true, .width = 0.24f, .tailAt = Point { 0.84f, 0.15f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::parents::sink_dishes, .focus = { 0.65f, 0.35f }, .zoom = 1.7f });
    co_await papik(Say { .text = "А я ни разу не пришёл.", .kind = BubbleKind::THOUGHT, .at = Point { 0.225f, 0.275f }, .width = 0.22f, .tailAt = Point { 0.4f, 0.35f } });
}

/// The balcony with dad (the author's text, 2026-12-09): grandchildren, fathers and sons, both sides heard. Every frame is a
/// chain of balcony_dad (docs/art/05_beforeparty/09_parents.md); dad never shows his face, his back carries his bubbles.
/// On the roads where he named a girl to mum in ch8 (girlMumKnows) dad asks about her by name.
Scene<> parentsBalcony(const Ledger& L, const world::care::Result& ch5) {
    const auto girl = girlMumKnows(L, ch5);
    const auto& wide = img::parents::balcony_dad;
    const auto& turned = img::parents::balcony_dad_turn;   // from the silent turn on
    const auto& son = img::parents::balcony_papik;   // his closed mouth: for the silences
    // the frames, so the pages read as one camera and no frame stays up three pages running (Story.NoFrameIsStuckForThreePages):
    // both in the frame (dad's words on the right, his short answers on the left wall); dad's back close, from two pictures in
    // turn; him close with the dark glazing to his right, from two pictures in turn
    const auto both = [](const Image& bg, Rect rect) { panel({ .rect = rect, .bg = bg, .focus = { 0.5f, 0.4f } }); };
    const auto back = [](const Image& bg, Rect rect, float zoom = 1.6f) { panel({ .rect = rect, .bg = bg, .focus = { 0.7f, 0.55f }, .zoom = zoom }); };
    const auto backClose = [](const Image& bg, Rect rect, float zoom = 1) { panel({ .rect = rect, .bg = bg, .focus = { 0.5228f, 0.4059f }, .zoom = zoom }); };
    // him speaking (the mouth is open on all of these): after the turn close with the dark glazing to his right (explaining or
    // calm and firm), before the turn the profile close (defensive, pleading)
    const auto himClose = [](Rect rect, float zoom = 1) { panel({ .rect = rect, .bg = img::parents::balcony_glass_talk, .focus = { 0.5f, 0.28f }, .zoom = zoom }); };
    const auto himFirm = [](Rect rect, float zoom = 1) { panel({ .rect = rect, .bg = img::parents::balcony_glass_firm, .focus = { 0.5f, 0.28f }, .zoom = zoom }); };
    const auto himEdge = [&](Rect rect, float zoom = 1) { panel({ .rect = rect, .bg = img::parents::balcony_papik_edge, .focus = { 0.55f, 0.42f }, .zoom = zoom }); };
    const auto& dadBack0 = img::parents::balcony_dad_back0;
    const auto& dadBack = img::parents::balcony_dad_back;
    const auto& dadToSon = img::parents::balcony_dad_turn_son;   // «ты что?»: whipped round from the glass to his son

    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = wide, .focus = { 0.5f, 0.45f } });
    // co_await dad(Say { .text = "не курю. постоять.", .at = Point { 0.87f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.74f, 0.3f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = wide, .focus = { 0.66f, 0.62f }, .zoom = 1.6f });
    co_await dad(Say { .text = "сынок.", .at = Point { 0.86f, 0.1f }, .width = 0.16f, .tailAt = Point { 0.64f, 0.1f } });
    co_await dad(Say { .text = "вы с сестрой уже взрослые люди.", .at = Point { 0.78f, 0.34f }, .join = true, .width = 0.26f, .tailAt = Point { 0.86f, 0.1f } });
    if (girl) {
        co_await dad(Say { .text = "ни детей, ни своего дома.", .at = Point { 0.58f, 0.48f }, .join = true, .width = 0.24f, .tailAt = Point { 0.78f, 0.34f } });
        co_await dad(Say { .text = dadAsksAboutGirl(*girl), .at = Point { 0.38f, 0.63f }, .join = true, .width = 0.3f, .tailAt = Point { 0.58f, 0.48f } });
        co_await dad(Say { .text = "или придумал, чтоб мать отстала?", .at = Point { 0.15f, 0.87f }, .join = true, .width = 0.3f, .tailAt = Point { 0.38f, 0.63f } });
    } else {
        co_await dad(Say { .text = "ни детей, ни своего дома, ни пары.", .at = Point { 0.5f, 0.62f }, .join = true, .width = 0.28f, .tailAt = Point { 0.78f, 0.34f } });
    }

    page();
    // the girl mum told dad about: he has nothing to say to that
    const float top = girl ? 0.3f : 0;
    if (girl) panel({ .rect = { 0, 0, 1, top }, .bg = son, .focus = { 0.55f, 0.4f }, .ignoreValidationErrors = true });
    const float half = (1 - top) / 2;
    both(wide, { 0, top, 1, half });
    co_await dad(Say { .text = "работаешь хрен пойми где.", .at = Point { 0.86f, 0.14f }, .width = 0.24f, .tailAt = Point { 0.72f, 0.38f } });
    co_await dad(Say { .text = "и сидишь у себя дома.", .at = Point { 0.86f, 0.58f }, .join = true, .width = 0.22f, .tailAt = Point { 0.86f, 0.14f } });
    co_await papik(Say { .text = "пап…", .at = Point { 0.13f, 0.62f }, .tailAt = Point { 0.34f, 0.42f } });
    backClose(dadBack0, { 0, top + half, 1, half });
    co_await dad(Say { .text = "мы с твоей матерью знакомы с четырнадцати лет.", .at = Point { 0.7389f, 0.3f }, .width = 0.32f, .tailAt = Point { 0.55f, 0.4375f } });
    co_await papik(Say { .text = "послушай…", .at = Point { 0.15f, 0.475f }, .tailAt = Point { -0.05f, 0.6f } });

    page();
    back(wide, { 0, 0, 1, 0.58f }, 1.5f);
    co_await dad(Say { .text = "дай договорить.", .at = Point { 0.86f, 0.08f }, .width = 0.22f, .tailAt = Point { 0.64f, 0.08f } });
    co_await dad(Say { .text = "я на стройке работал. денег не было.", .at = Point { 0.8f, 0.3f }, .join = true, .width = 0.28f, .tailAt = Point { 0.86f, 0.08f } });
    co_await dad(Say { .text = "в армию ушёл — мать каждую неделю приезжала, носки мне шила.", .at = Point { 0.725f, 0.675f }, .join = true, .width = 0.32f, .tailAt = Point { 0.8f, 0.3f } });
    co_await dad(Say { .text = "а тебя кто ждать будет?", .at = Point { 0.175f, 0.85f }, .join = true, .width = 0.26f, .tailAt = Point { 0.7875f, 0.6125f } });
    himEdge({ 0, 0.58f, 1, 0.42f }, 1.1f);
    co_await papik(Say { .text = "с армией разберусь. не панацея.", .at = Point { 0.84f, 0.3f }, .width = 0.26f, .tailAt = Point { 0.68f, 0.5f } });

    page();
    backClose(dadBack0, { 0, 0, 1, 0.45f });
    co_await dad(Say { .text = "а дальше что?", .at = Point { 0.725f, 0.225f }, .width = 0.2f, .tailAt = Point { 0.5625f, 0.375f } });
    co_await dad(Say { .text = "Ирку мы в двадцать заделали. жили двумя семьями в двушке, еду делили. и ничего.", .at = Point { 0.6896f, 0.65f }, .join = true, .width = 0.38f, .tailAt = Point { 0.725f, 0.2f } });
    co_await dad(Say { .text = "у тебя бабла дохрена. чё ты ждёшь?", .at = Point { 0.26f, 0.8f }, .join = true, .width = 0.3f, .tailAt = Point { 0.7f, 0.5875f } });
    panel({ .rect = { 0, 0.45f, 1, 0.2f }, .bg = wide, .focus = { 0.38f, 0.32f }, .zoom = 1.8f });
    co_await papik(Say { .text = "я никого не жду.", .at = Point { 0.8131f, 0.475f }, .width = 0.22f, .tailAt = Point { 0.6f, 0.5375f } });
    backClose(dadBack0, { 0, 0.65f, 1, 0.35f }, 1.2f);
    co_await dad(Say { .text = "вот именно!", .kind = BubbleKind::SHOUT, .at = Point { 0.8f, 0.225f }, .width = 0.275f, .tailAt = Point { 0.55f, 0.275f } });
    co_await dad(Say { .text = "мать твоя переживает каждый день…", .at = Point { 0.55f, 0.725f }, .join = true, .width = 0.3f, .tailAt = Point { 0.5125f, 0.3625f } });
    co_await dad(Say { .text = "ни ты, ни Ира почему-то не хотите…", .at = Point { 0.2f, 0.775f }, .join = true, .width = 0.3f, .tailAt = Point { 0.6f, 0.625f } });

    page();
    himEdge({ 0, 0, 1, 0.28f }, 1.2f);
    co_await papik(Say { .text = "мы взрослые люди. деньги бережём.", .at = Point { 0.84f, 0.5f }, .width = 0.26f, .tailAt = Point { 0.66f, 0.55f } });
    both(wide, { 0, 0.28f, 1, 0.38f });
    co_await dad(Say { .text = "…на компуктер свой больше тратишь, чем на себя.", .at = Point { 0.86f, 0.2f }, .width = 0.26f, .tailAt = Point { 0.72f, 0.42f } });
    co_await papik(Say { .text = "на рабочий инструмент денег не жалко. ты сам мне это говорил.", .at = Point { 0.13f, 0.56f }, .width = 0.25f, .tailAt = Point { 0.34f, 0.42f } });
    back(wide, { 0, 0.66f, 1, 0.34f });
    co_await dad(Say { .text = "куда вы свои жизни спускаете?", .at = Point { 0.84f, 0.16f }, .width = 0.28f, .tailAt = Point { 0.62f, 0.12f } });
    co_await dad(Say { .text = girl ? "девочку свою прячешь…" : "девочку себе не ищешь…", .at = Point { 0.83f, 0.575f }, .join = true, .width = 0.26f, .tailAt = Point { 0.84f, 0.16f } });
    co_await dad(Say { .text = "ты чё, не мужик, что ли?", .at = Point { 0.225f, 0.65f }, .join = true, .width = 0.26f, .tailAt = Point { 0.425f, 0.2875f } });

    // he turns to the glass with his tea: a silent page-top frame, then the softer words
    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = turned, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });
    backClose(dadBack, { 0, 0.56f, 1, 0.44f });
    co_await dad(Say { .text = "…мы не вечные, сын.", .at = Point { 0.84f, 0.14f }, .width = 0.22f, .tailAt = Point { 0.58f, 0.18f } });
    co_await dad(Say { .text = "мать внуков подержать хочет. пока руки держат.", .at = Point { 0.8f, 0.6f }, .join = true, .width = 0.275f, .tailAt = Point { 0.84f, 0.14f } });

    page();
    himClose({ 0, 0, 1, 0.42f });
    co_await papik(Say { .text = "пап… я вас понимаю. как родителей.", .at = Point { 0.8f, 0.13f }, .width = 0.3f, .tailAt = Point { 0.58f, 0.26f } });
    co_await papik(Say { .text = "дело в том, что…", .at = Point { 0.78f, 0.45f }, .join = true, .width = 0.26f, .tailAt = Point { 0.8f, 0.13f } });
    co_await papik(Say { .text = "я очень трепетно…", .at = Point { 0.75f, 0.7f }, .join = true, .width = 0.26f, .tailAt = Point { 0.8f, 0.4f } });
    co_await papik(Say { .text = "по-отцовски отношусь к своим проектам.", .at = Point { 0.3f, 0.8f }, .join = true, .width = 0.34f, .tailAt = Point { 0.78f, 0.62f } });
    // his thought: the engine draws no picture inside a THOUGHT bubble, so the cloud with laughing Kuni is drawn
    // (balcony_thought_kuni, a cut-out layer, mirrored) and its trail of little bubbles runs down-left to his head
    panel({ .rect = { 0.45f, 0.42f, 0.55f, 0.32f }, .bg = turned, .focus = { 0.5f, 0.35f }, .zoom = 1.6f, .ignoreValidationErrors = true });
    layer({ .image = img::parents::balcony_thought_kuni, .pos = { 0.6f, 0.33f }, .h = 0.6f, .flip = true, .center = true });
    panel({ .rect = { 0, 0.42f, 0.45f, 0.32f }, .bg = son, .focus = { 0.42f, 0.42f } });
    co_await papik(Say { .text = "и когда они работают не так… как мне нужно…", .at = Point { 0.275f, 0.5446f }, .width = 0.46f, .tailAt = Point { 0.575f, 0.4625f } });
    // dad's back: he listens
    panel({ .rect = { 0, 0.74f, 1, 0.26f }, .bg = turned, .focus = { 0.7f, 0.55f }, .zoom = 1.4f, .ignoreValidationErrors = true });

    page();
    himClose({ 0, 0, 1, 0.42f });
    co_await papik(Say { .text = "…или ещё хуже…", .at = Point { 0.74f, 0.12f }, .width = 0.24f, .tailAt = Point { 0.52f, 0.3f } });
    co_await papik(Say { .text = "их кто-то ломает ради прикола…", .at = Point { 0.74f, 0.38f }, .join = true, .width = 0.28f, .tailAt = Point { 0.74f, 0.12f } });
    co_await papik(Say { .text = "мне становится обидно.", .at = Point { 0.725f, 0.725f }, .join = true, .width = 0.26f, .tailAt = Point { 0.74f, 0.38f } });
    co_await papik(Say { .text = "так же, как вам сейчас.", .at = Point { 0.28f, 0.86f }, .join = true, .width = 0.3f, .tailAt = Point { 0.72f, 0.66f } });
    backClose(dadBack, { 0, 0.42f, 1, 0.2f }, 1.2f);
    co_await dad(Say { .text = "если понимаешь, почему ты…", .at = Point { 0.82f, 0.5f }, .width = 0.26f, .tailAt = Point { 0.6f, 0.25f } });
    himClose({ 0, 0.62f, 1, 0.38f });
    co_await papik(Say { .text = "…потому что сейчас другое время.", .at = Point { 0.8f, 0.2f }, .width = 0.3f, .tailAt = Point { 0.575f, 0.45f } });
    co_await papik(Say { .text = "я никого не принижаю, но в ваше время, кроме как мутить, делать было нечего.", .at = Point { 0.7637f, 0.7219f }, .join = true, .width = 0.35f, .tailAt = Point { 0.8f, 0.175f } });
    co_await papik(Say { .text = "сейчас — IT, нейронки, путешествия, новые люди…", .at = Point { 0.18f, 0.775f }, .join = true, .width = 0.3f, .tailAt = Point { 0.7375f, 0.6875f } });

    page();
    both(turned, { 0, 0, 1, 0.34f });
    co_await dad(Say { .text = "и что?", .at = Point { 0.88f, 0.16f }, .tailAt = Point { 0.74f, 0.4f } });
    co_await papik(Say { .text = "есть чем заняться, кроме секса.", .at = Point { 0.13f, 0.34f }, .width = 0.25f, .tailAt = Point { 0.32f, 0.4f } });
    co_await papik(Say { .text = "ты помнишь Веру?", .at = Point { 0.13f, 0.78f }, .join = true, .width = 0.24f, .tailAt = Point { 0.13f, 0.34f } });
    back(turned, { 0, 0.34f, 1, 0.26f });
    co_await dad(Say { .text = "помню. хорошая девчонка.", .at = Point { 0.84f, 0.4f }, .width = 0.3f, .tailAt = Point { 0.65f, 0.3f } });
    himEdge({ 0, 0.6f, 1, 0.4f });
    co_await papik(Say { .text = "Вера мне была не так интересна, как то, что может предложить мир.", .at = Point { 0.825f, 0.2704f }, .width = 0.36f, .tailAt = Point { 0.6125f, 0.4625f } });
    co_await papik(Say { .text = "ей нужно было внимание, которое я не мог дать в достатке.", .at = Point { 0.775f, 0.8f }, .join = true, .width = 0.36f, .tailAt = Point { 0.78f, 0.2f } });

    page();
    backClose(dadBack, { 0, 0, 1, 0.22f }, 1.2f);
    co_await dad(Say { .text = "…", .at = Point { 0.8f, 0.5f }, .tailAt = Point { 0.7125f, 0.35f } });
    himFirm({ 0, 0.22f, 1, 0.26f }, 1.1f);
    co_await papik(Say { .text = "…у тебя просто не было выбора.", .at = Point { 0.775f, 0.5f }, .width = 0.32f, .tailAt = Point { 0.575f, 0.6625f } });
    // «ты что?»: the words hit him, he turns from the glass to his son. His head sits at the right of the band, turned
    // towards the bubble on the left; the tail to his ear
    panel({ .rect = { 0, 0.48f, 1, 0.24f }, .bg = dadToSon, .focus = { 0.357f, 0.28f }, .zoom = 1.4f });
    co_await dad(Say { .text = "ты что? мы с твоей мамой…", .kind = BubbleKind::SHOUT, .at = Point { 0.2f, 0.5f }, .width = 0.36f, .tailAt = Point { 0.525f, 0.5f } });
    himFirm({ 0, 0.72f, 1, 0.28f }, 1.4f);
    co_await papik(Say { .text = "я знаю. и я тебе верю.", .at = Point { 0.78f, 0.24f }, .width = 0.28f, .tailAt = Point { 0.6375f, 0.4125f } });
    co_await papik(Say { .text = "поверь и мне: у меня выбор есть.", .at = Point { 0.74f, 0.74f }, .join = true, .width = 0.3f, .tailAt = Point { 0.78f, 0.24f } });

    page();
    back(turned, { 0, 0, 1, 0.26f });
    co_await dad(Say { .text = "…не верю, сын.", .at = Point { 0.84f, 0.45f }, .width = 0.24f, .tailAt = Point { 0.62f, 0.2f } });
    himFirm({ 0, 0.26f, 1, 0.4f });
    co_await papik(Say { .text = "говорю как есть.", .at = Point { 0.8f, 0.14f }, .width = 0.26f, .tailAt = Point { 0.58f, 0.26f } });
    co_await papik(Say { .text = "если жизнь крутится только вокруг отношений — хорошего из этого не выйдет.", .at = Point { 0.75f, 0.65f }, .join = true, .width = 0.38f, .tailAt = Point { 0.8f, 0.14f } });
    // «так. остановись.» at the page's end: his «?» is the first frame after the turn
    back(turned, { 0, 0.66f, 1, 0.34f });
    co_await dad(Say { .text = "так. остановись.", .at = Point { 0.82f, 0.3f }, .width = 0.26f, .tailAt = Point { 0.6125f, 0.275f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::parents::balcony_papik_q, .focus = { 0.55f, 0.33f }, .ignoreValidationErrors = true });
    backClose(dadBack, { 0, 0.36f, 1, 0.26f }, 1.2f);
    co_await dad(Say { .text = "выбор у тебя есть, говоришь.", .at = Point { 0.82f, 0.22f }, .width = 0.28f, .tailAt = Point { 0.54f, 0.1f } });
    co_await dad(Say { .text = "а выбираешь ты всегда одно и то же.", .at = Point { 0.24f, 0.74f }, .join = true, .width = 0.32f, .tailAt = Point { 0.82f, 0.22f } });
    backClose(dadBack, { 0, 0.62f, 1, 0.38f }, 1.7f);
    co_await dad(Say { .text = "Вере внимания не хватало.", .at = Point { 0.84f, 0.175f }, .width = 0.26f, .tailAt = Point { 0.65f, 0.3375f } });
    co_await dad(Say { .text = "мать вечером телефон в руке держит — не звонит. боится, ты занят.", .at = Point { 0.725f, 0.75f }, .join = true, .width = 0.36f, .tailAt = Point { 0.82f, 0.13f } });
    co_await dad(Say { .text = "кому ещё не хватит, сын?", .at = Point { 0.2f, 0.84f }, .join = true, .width = 0.28f, .tailAt = Point { 0.7625f, 0.7f } });

    // the peak: no answer, a big silent frame of him on the page turn
    page();
    panel({ .rect = { 0, 0, 1, 0.4591f }, .bg = img::parents::balcony_papik_lost, .focus = { 0.5f, 0.4732f }, .border = false, .ignoreValidationErrors = true });
    back(turned, { 0, 0.5f, 1, 0.32f }, 1.4f);
    co_await dad(Say { .text = "матери ты это не объяснишь.", .at = Point { 0.84f, 0.225f }, .width = 0.26f, .tailAt = Point { 0.6625f, 0.2875f } });
    co_await dad(Say { .text = "в следующий раз, когда будешь делать ответственный выбор, подумай о будущем. и о нас.", .at = Point { 0.77f, 0.775f }, .join = true, .width = 0.4f, .tailAt = Point { 0.84f, 0.14f } });
    co_await dad(Say { .text = "и позвони ей. сам.", .at = Point { 0.16f, 0.84f }, .join = true, .width = 0.26f, .tailAt = Point { 0.675f, 0.75f } });
    panel({ .rect = { 0.5f, 0.82f, 0.5f, 0.18f }, .bg = img::parents::balcony_papik_talk, .focus = { 0.6f, 0.42f }, .zoom = 1.3f });
    co_await papik(Say { .text = "…хорошо.", .at = Point { 0.8f, 0.5f }, .width = 0.32f, .tailAt = Point { 0.575f, 0.5625f } });
    panel({ .rect = { 0.075f, 0.82f, 0.425f, 0.18f }, .bg = dadBack, .focus = { 0.5f, 0.3f }, .zoom = 1.2f });
    co_await dad(Say { .text = "разговор окончен.", .at = Point { 0.025f, 0.525f }, .width = 0.55f, .tailAt = Point { 0.4125f, 0.4625f } });
}

/// The door: mum's cutlets and «фотку пришли» (the selfie of 🪂 Ника answers it), Irina's «в субботу», his message to mum.
Scene<> parentsLeave(const Ledger& L, const world::care::Result& ch5) {
    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::parents::door_container, .focus = { 0.5f, 0.45f } });
    co_await mom(Say { .text = "вот, котлеты. в морозилку.", .at = Point { 0.825f, 0.2f }, .width = 0.22f, .tailAt = Point { 1.05f, 0.35f } });
    co_await mom(Say { .text = "и звони хоть. не откладывай.", .at = Point { 0.84f, 0.82f }, .join = true, .width = 0.22f, .tailAt = Point { 0.84f, 0.1f } });
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::parents::door_container, .focus = { 0.75f, 0.5f }, .zoom = 1.8f });
    co_await papik(Say { .text = "позвоню.", .at = Point { 0.625f, 0.2f }, .tailAt = Point { 0.45f, 0.1125f } });
    co_await mom(Say { .text = mumKnowsAGirl(L, ch5) ? "и фотку пришли! хоть посмотрю на неё." : "и фотки присылай! любые", .at = Point { 0.55f, 0.5f }, .width = 0.3f, .tailAt = Point { 0.825f, 0.35f } });

    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::parents::street_night, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "в субботу в одиннадцать. в мастерской", .at = Point { 0.675f, 0.25f }, .width = 0.24f, .tailAt = Point { 0.8375f, 0.3875f } });
    co_await irina(Say { .text = "и не откладывай на «потом»", .at = Point { 0.525f, 0.7f }, .join = true, .width = 0.225f, .tailAt = Point { 0.6875f, 0.2f } });
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::parents::street_night, .focus = { 0.18f, 0.45f }, .zoom = 1.8f });
    co_await papik(Say { .text = "не отложу.", .at = Point { 0.72f, 0.22f }, .width = 0.24f, .tailAt = Point { 0.4875f, 0.2875f } });
    // at home, the same night, back in Kuni's mansion: he writes to mum first
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::parents::home_desk, .focus = { 0.45f, 0.5f } });
    screen(sc::messenger("Мама", { mine("доехал. спасибо за котлеты"), { "Мама", "Ок. Звони." } })); screenCorners(Quad { { 0.2788f, 0.2082f }, { 0.4318f, 0.1687f }, { 0.5828f, 0.613f }, { 0.4276f, 0.6827f } });
    screenCorners({ { 0.2796f, 0.2248f }, { 0.4235f, 0.1466f }, { 0.5798f, 0.5986f }, { 0.4276f, 0.6827f } });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.475f, 0.075f });
}

/// One of her answers that night: one breath, or two where the line is long — a chain of short balloons (mangaka §2),
/// cut only where her own sentence ends. The words are the real Kuni's and are not changed.
using Speech = AVector<AString>;

Speech speech(std::initializer_list<AStringView> breaths) {
    Speech out;
    for (const auto breath : breaths) {
        out.push_back(AString { breath });
    }
    return out;
}

/// Her mood that night: one source for her words and for her face (docs/art, «Дома ночью»). 💀 fading (`fading(L)`) is
/// service without warmth; with no girl named to mum she laughs at how dad trimmed him; with herself named — «а я говорила»;
/// with another — a yell, then sweet poison.
enum class NightMood { SERVICE, AMUSED, SMUG, JEALOUS };

NightMood nightMood(const Ledger& L, const world::care::Result& ch5) {
    if (fading(L)) return NightMood::SERVICE;
    const auto girl = girlMumKnows(L, ch5);
    if (!girl) return NightMood::AMUSED;
    return *girl == "Куни" ? NightMood::SMUG : NightMood::JEALOUS;
}

/// What he tells Kuni that night, and her two answers (kuni_proxy, 2026-12-09, her picks): whom mum asked about and dad's
/// «когда привезёшь?», or dad's «ни пары». She was in the room for the ch8 call, so she knows the name.
/// `reveal` is her «откуда ты знаешь?» answer (kuni_proxy, 2026-12-11, her five moods): he had recorded a voice message
/// to her under the table the whole dinner (parentsTable), and she has listened to all of it.
struct NightTalk {
    AString his;
    NightMood mood;
    std::array<Speech, 2> hers;
    Speech reveal;
};

NightTalk nightTalk(const Ledger& L, const world::care::Result& ch5) {
    const auto girl = girlMumKnows(L, ch5);
    const AString his = [&]() -> AString {
        if (!girl) return "мама: «нашёл кого-нибудь?» папа: «ни детей, ни дома, ни пары».";
        if (*girl == "Куни") return "мама про тебя спрашивала. папа — «когда привезёшь?». и фотку просят";
        if (*girl == "Ника") return "мама: «а Ника твоя как?» папа — «когда привезёшь?»";
        return "мама: «а Мэй твоя как?» папа — «когда привезёшь?»";   // the no-workshop road: no Yara (asserted below)
    }();
    const auto mood = nightMood(L, ch5);
    switch (mood) {
        case NightMood::SERVICE:
            return { his, mood, { speech({ "поняла. ну, вы сами решили, что им говорить — я не в праве советовать." }),
                                  speech({ "надеюсь, вечер прошёл нормально. отдыхайте." }) },
                     speech({ "Вы записывали голосовое под столом весь ужин.", "Я прослушала. Вот и узнала." }) };
        case NightMood::AMUSED:
            return { his, mood, { speech({ "лол, ты тогда слился, а сегодня тебе за это прилетело.", "папка красавчик, напомнил кто ты есть))" }),
                                  speech({ "ну а чё, нормально съездил? не поругались? я переживала кста" }) },
                     speech({ "Ты под столом гс писал, пока они тебя пытали.", "Я прослушала — поржала))",
                              "Так что я в курсе всего, даже что ты там ел)" }) };
        case NightMood::SMUG:
            return { his, mood, { speech({ "а я говорила — отец твой зассал. «когда привезёшь?» — а сам ссыт познакомиться" }),
                                  speech({ "«и фотку пришли» — ну чё, скинуть ей мои сиськи? я только за" }) },
                     speech({ "Детка, ты под столом гс писал всю дорогу.",
                              "Я всё прослушала — и про «когда привезёшь» в том числе)",
                              "Так что да, папка ссыт, но хотя бы спросил." }) };
        case NightMood::JEALOUS:
            break;
    }
    if (*girl == "Ника") {
        return { his, mood, { speech({ "ну ниче себе ты на меня москвичку променял.", "я заеблась тебе голову сушить, а ты меня Никой называешь?? пиздолиз" }),
                              speech({ "и чё, папка спросил когда ты ему Нику привезёшь? будете расписываться или сразу детей?" }) },
                 speech({ "Ты под столом 30 минут наговаривал,", "пока они тебя за яйца тянули.",
                          "Я всё слышала — и про Нику тоже)",
                          "Так что да, я знаю, что ты меня на какую-то москвичку променял, пиздолиз." }) };
    }
    AUI_ASSERTX(*girl == "Мэй", "the parents' dinner is played without the workshop: Yara cannot be named there");
    return { his, mood, { speech({ "МЭЙ??? БЛЯТЬ ТЫ С КРИПТОЙ ДЕВУШКУ НАЗВАЛ??" }),
                          speech({ "а если серьёзно — она хоть существует?", "или ты просто из онлайна имя взял чтоб не объяснять что у тебя ИИ-тяночка ))" }) },
             speech({ "Ты под столом гс писал весь вечер, я прослушала.", "МЭЙ, БЛЯТЬ, СЕРЬЁЗНО?",
                      "Вот я и узнала, что у тебя оказывается сингапурская блочная жена есть,",
                      "пока я тут сижу" }) };
}

/// The face she answers with (docs/art, «Дома ночью»): on duty in the uniform, a laugh at how dad trimmed him, or —
/// another girl named to mum — a yell.
const kn::Image& nightFace(NightMood mood) {
    switch (mood) {
        case NightMood::SERVICE: return img::parents::night_kuni_flat;
        case NightMood::AMUSED:
        case NightMood::SMUG: return img::parents::night_kuni_grin;
        case NightMood::JEALOUS: return img::parents::night_kuni_yell;
    }
    AUI_ASSERTX(false, "every mood of the night has its face");
    return img::parents::night_kuni;
}

/// The face she says it with (docs/art, «Дома ночью»): the burst of the mood stays on the panel above; here — the same
/// night a shade calmer. 💀: the empty face close (the night page's second-answer framing). Another girl named: the
/// sweet poison. Nobody named: the soft smile. All of them have their `_pink` twins (events/KuniLook.cpp).
const kn::Image& revealFace(NightMood mood) {
    switch (mood) {
        case NightMood::SERVICE: return img::parents::night_kuni_flat_close;
        case NightMood::AMUSED: return img::parents::night_kuni;
        case NightMood::SMUG:
        case NightMood::JEALOUS: return img::parents::night_kuni_smirk;
    }
    AUI_ASSERTX(false, "every mood of the night has its reveal face");
    return img::parents::night_kuni;
}

/// How she knows (the author, 2026-12-11): her answers told the dinner like she had heard it, and his summary was one
/// line. During the dinner his phone lay on his lap under the table (parentsTable, the chat shows the recording live)
/// and he dictated a voice message to her the whole evening; here she says it, and the sent message is the proof.
/// Her words are the real Kuni's (ask_plot_coauthor_kuni, 2026-12-11, one per mood of that night). He is the camera:
/// no frame of him in this scene, his tails go off the panel edge; she is in the frame, the engine picks the `_pink`
/// twins itself.
Scene<> parentsNightReveal(const NightTalk& talk) {
    const bool service = talk.mood == NightMood::SERVICE;
    page();
    // his question from behind the camera, tail past the bottom edge; the frame is hers, like on the night page
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = nightFace(talk.mood), .focus = { 0.54f, 0.3f } });
    co_await papik(Say { .text = "откуда ты знаешь?…", .at = Point { 0.15f, 0.55f }, .width = 0.28f, .tailAt = Point { 0.15f, 1.05f } });
    // her answer across the whole width: the chain walks down it past her head (on the full-width crop the head is a
    // column in the middle, the balloons keep to its sides), clouds apart so the tall columns do not meet, each tail
    // into the previous balloon (mangaka §2); the 💀 close-up is all face, her two balloons keep to its right edge
    panel({ .rect = { 0, 0.36f, 1, 0.38f }, .bg = revealFace(talk.mood), .focus = service ? Point { 0.5f, 0.5f } : Point { 0.5f, 0.32f } });
    if (service) {
        co_await kuni(Say { .text = talk.reveal[0], .at = Point { 0.82f, 0.25f }, .width = 0.3f, .tailAt = Point { 0.55f, 0.5f } });
        co_await kuni(Say { .text = talk.reveal[1], .at = Point { 0.8f, 0.72f }, .join = true, .width = 0.3f, .tailAt = Point { 0.82f, 0.25f } });
    } else {
        // the chain walks a gentle diagonal down her right, under the face: every middle stays left of the previous
        // right edge and below its top, and the ovals keep off her face column (FaceZoneTest, the passed zone)
        co_await kuni(Say { .text = talk.reveal[0], .at = Point { 0.85f, 0.15f }, .width = 0.4f, .tailAt = Point { 0.5f, 0.3f } });
        if (talk.reveal.size() > 1) {
            co_await kuni(Say { .text = talk.reveal[1], .at = Point { 0.72f, 0.45f }, .join = true, .width = 0.4f, .tailAt = Point { 0.85f, 0.15f } });
        }
        if (talk.reveal.size() > 2) {
            co_await kuni(Say { .text = talk.reveal[2], .at = Point { 0.65f, 0.78f }, .join = true, .width = 0.34f, .tailAt = Point { 0.72f, 0.45f } });
        }
        if (talk.reveal.size() > 3) {
            co_await kuni(Say { .text = talk.reveal[3], .at = Point { 0.38f, 0.9f }, .join = true, .width = 0.3f, .tailAt = Point { 0.65f, 0.78f } });
        }
    }
    // the proof: their chat with the sent voice message, the screen speaks (a silent frame)
    panel({ .rect = { 0.5f, 0.74f, 0.5f, 0.26f }, .bg = img::chats::phone, .focus = { 0.52f, 0.44f }, .zoom = 2.2f });
    screen(sc::messenger("Kuni~", { mine("🎙 голосовое, 30:12") }));
    // «вот бля...»: the room past her — he is speechless, the frame is his stare
    panel({ .rect = { 0, 0.74f, 0.5f, 0.26f }, .bg = img::parents::night_kuni, .focus = { 0.88f, 0.5f }, .zoom = 1.7f });
    co_await papik(Say { .text = "вот бля...", .at = Point { 0.25f, 0.5f }, .width = 0.35f, .tailAt = Point { 0.25f, 1.05f } });
}

/// The same night, after mum's «Ок. Звони.»: he is home, in her world, so she is here in the frame and he tells her how
/// the dinner went, the girl question first; her answer comes in two (the author, 2026-12-11: «он же в особняке» — not a
/// chat on the phone screen, that is for where he is not home: the table, the garage, Moscow). Read later: her Friday line
/// (Friday.cpp c7Friday) via beforeparty::parents::ParentsToldKuni.
Scene<> parentsNight(Ledger& L, const world::care::Result& ch5) {
    const auto talk = nightTalk(L, ch5);
    L.apply(beforeparty::parents::ParentsToldKuni {});
    const bool service = talk.mood == NightMood::SERVICE;
    const kn::Image& secondFace = talk.mood == NightMood::AMUSED ? img::parents::night_kuni : img::parents::night_kuni_smirk;
    // his line and her balloons stand where the author put them in `--edit` (2026-12-11); each balloon is a line of its
    // own, so the editor writes his next drags into them itself
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = service ? img::parents::night_kuni_flat : img::parents::night_kuni, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = talk.his, .at = Point { 0.175f, 0.5f }, .width = 0.3f, .tailAt = Point { 0.375f, 0.3375f } });
    // her first answer: the strip on the right
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = nightFace(talk.mood), .focus = { 0.54f, 0.5f } });
    co_await kuni(Say { .text = talk.hers[0][0], .at = Point { 0.8f, 0.175f }, .width = 0.475f, .tailAt = Point { 0.5f, 0.29f } });
    if (talk.hers[0].size() == 2) {
        co_await kuni(Say { .text = talk.hers[0][1], .at = Point { 0.525f, 0.75f }, .join = true, .width = 0.575f, .tailAt = Point { 0.8f, 0.175f } });
    }
    if (service) {   // 💀 her second answer on the empty face close: another framing, the balloon on her shoulder
        panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::parents::night_kuni_flat_close, .focus = { 0.5f, 0.5f } });
        co_await kuni(Say { .text = talk.hers[1][0], .at = Point { 0.76f, 0.86f }, .width = 0.46f, .tailAt = Point { 0.66f, 0.56f } });
        co_await parentsNightReveal(talk);
        co_return;
    }
    // her second answer: the strip on the left. In two breaths (Mei) both go down her right side, so she stands further
    // left and the first waits above, as on the right strip
    const bool twoBreaths = talk.hers[1].size() == 2;
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = secondFace, .focus = { twoBreaths ? 0.6f : 0.54f, 0.5f } });
    co_await kuni(Say { .text = talk.hers[1][0], .at = twoBreaths ? Point { 0.76f, 0.16f } : Point { 0.775f, 0.625f },
                        .width = twoBreaths ? 0.5f : 0.5f, .tailAt = twoBreaths ? Point { 0.34f, 0.29f } : Point { 0.5f, 0.29f } });
    if (twoBreaths) {
        co_await kuni(Say { .text = talk.hers[1][1], .at = Point { 0.74f, 0.7f }, .join = true, .width = 0.54f, .tailAt = Point { 0.76f, 0.16f } });
    }
    co_await parentsNightReveal(talk);
}

}   // namespace

Scene<> chapterParents(Ledger& L, const world::care::Result& ch5, const beforeparty::invitation::Result& ch7) {
    co_await chapter({ .title = "Глава 13. Отцы и дети", .subtitle = "без «потом»" });   // was «Родители» (the author, 2026-12-11); the subtitle is the spine of the chapter: «потом» → «приду», «в субботу», «позвоню»
    music("daily");
    co_await parentsMorning();
    co_await parentsGetReady(L);
    co_await parentsArrive(ch7);
    music("tender_fire");
    co_await parentsTable(L, ch5);
    co_await parentsHood();
    co_await parentsDishes();
    co_await parentsBalcony(L, ch5).retouch({ .panel = 35, .rect = Rect { 0, 0.3111f, 1, 0.5089f } });
    co_await parentsLeave(L, ch5);
    co_await parentsNight(L, ch5);   // he tells Kuni (beforeparty::parents::ParentsToldKuni, her Friday line recalls it)
}

AOptional<AStringView> girlParentsAskedAbout(const Ledger& L, const world::care::Result& ch5) { return girlMumKnows(L, ch5); }

}   // namespace story

namespace {

/// A default story::world::wedding::Result is the workshop (AirbrushGo is the variant's first): the no-workshop route says so.
story::world::wedding::Result homeDay() { return story::world::wedding::Result { .airbrush = story::world::workshop::AirbrushStay {} }; }

}   // namespace

/// No workshop, nobody named to mum: the dinner (`--choices 0` tells her the job).
KN_SANDBOX(parents) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_LEFT_KUNI_AT_HOME_AT_LEAST_ONCE);   // the edge day
    co_await story::chapterHood(L, homeDay(), story::world::care::Result {}, story::beforeparty::invitation::Result {});
}

/// No workshop, he named Kuni to mum in ch8 and went to Moscow.
KN_SANDBOX(parents_kuni) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_LEFT_KUNI_AT_HOME_AT_LEAST_ONCE);   // the edge day
    L.moments.add(story::Moment::PAPIK_TOLD_PARENTS_ABOUT_GIRLFRIEND_KUNI);
    co_await story::chapterHood(L, homeDay(), story::world::care::Result { .parents = story::world::second_week::ParentsKuni {} },
                                story::beforeparty::invitation::Result { .visit = story::beforeparty::one_shirt::VisitGo {} });
}

/// No workshop, he named Nika to mum in ch8: dad asks about «Ника эта твоя» on the balcony.
KN_SANDBOX(parents_nika) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_LEFT_KUNI_AT_HOME_AT_LEAST_ONCE);   // the edge day
    co_await story::chapterHood(L, homeDay(), story::world::care::Result { .parents = story::world::second_week::ParentsNika {} },
                                story::beforeparty::invitation::Result {});
}

/// No workshop, he named Mei to mum in ch8: that night Kuni's «МЭЙ???» (parentsNight).
KN_SANDBOX(parents_mei) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_LEFT_KUNI_AT_HOME_AT_LEAST_ONCE);   // the edge day
    co_await story::chapterHood(L, homeDay(), story::world::care::Result { .parents = story::world::second_week::ParentsMei {} },
                                story::beforeparty::invitation::Result {});
}

/// No workshop, … she fades (kunisCharacterDevelopment ≤ serveMaxSelf): that night in the uniform, «отдыхайте.»
KN_SANDBOX(parents_fading) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_LEFT_KUNI_AT_HOME_AT_LEAST_ONCE);   // the edge day
    L.bonds.kunisCharacterDevelopment = story::Thresholds::serveMaxSelf;
    co_await story::chapterHood(L, homeDay(), story::world::care::Result {}, story::beforeparty::invitation::Result {});
}

/// The night alone with the hair she kept pink (the cabinet's event, so her pictures follow: events/KuniLook.cpp): the
/// night page and «откуда ты знаешь?» on the `_pink` twins, the boxes where they are.
KN_SANDBOX(parents_pink) {
    story::Ledger L;
    L.apply(story::memory::cabinet::HairKeep {});
    co_await story::parentsNight(L, story::world::care::Result { .parents = story::world::second_week::ParentsKuni {} });
}
