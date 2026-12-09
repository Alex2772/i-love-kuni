// «Глава 13. Родители»: the chapter instead of «Капот» (05_beforeparty/08_hood) when he did not go to the workshop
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

namespace sc = screens7;

/// What mum remembers of his ch8 «Родители» answer: the girl's name, or nothing.
AString mumAsksGirl(const Ledger& L, const Ch5Result& ch5) {
    if (toldMumHerName(L)) return "а Куни твоя как? имя странное, я до сих пор думаю.";
    return match(ch5.parents,
                 [](ch5::ParentsNika) -> AString { return "а Ника твоя как? хорошее имя."; },
                 [](ch5::ParentsMei) -> AString { return "а иностранка твоя как? Мэй?"; },
                 [](ch5::ParentsYara) -> AString { return "а Яра твоя как?"; },
                 [](ch5::ParentsDrop) -> AString { return "ты в тот раз трубку бросил. я не обиделась. почти. нашёл кого-нибудь?"; },
                 [](const auto&) -> AString { return "ну что, нашёл кого-нибудь?"; });
}

/// The girl mum knows by name: the one he named in ch8 (Ch5Result::girlNamedToMum), or Kuni's diary across the memory
/// boundary. Read by: «фотку пришли» at the door, dad's «а Ника эта твоя» on the balcony.
AOptional<AStringView> girlMumKnows(const Ledger& L, const Ch5Result& ch5) {
    if (toldMumHerName(L)) return AStringView("Куни");
    return ch5.girlNamedToMum();
}

/// Is there a girl mum can ask a photo of.
bool mumKnowsAGirl(const Ledger& L, const Ch5Result& ch5) { return girlMumKnows(L, ch5).hasValue(); }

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
    screen(sc::messenger("Ира", { { "Ира", "сегодня ужин у родителей. в 19:00" }, { "Ира", "мама с утра котлеты лепит. и не «потом» :D" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.82f, 0.2f });
    panel({ .rect = { 0.5f, 0.42f, 0.5f, 0.58f }, .bg = phone, .focus = { 0.45f, 0.62f }, .zoom = 2.2f });
    co_await papik(Say { .text = "По—", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.15f }, .tailAt = Point { 0.6f, 0.4f } });
    panel({ .rect = { 0, 0.42f, 0.5f, 0.58f }, .bg = phone, .focus = { 0.5f, 0.42f }, .zoom = 1.9f });
    screen(sc::messenger("Ира", { { "Ира", "мама с утра котлеты лепит. и не «потом» :D" }, mine("приду"), { "Ира", "кто ты и что сделал с моим братом :D" } }));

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
    co_await papik(Say { .text = "к родителям, отчитываться про мои успехи с невестами.", .at = Point { 0.3f, 0.25f }, .width = 0.5f, .tailAt = Point { 0.6f, 0.4f } });
    panel({ .rect = { 0, 0.36f, 0.35f, 0.34f }, .bg = img::hood::leave_keys_evening, .focus = { 0.6f, 0.5f }, .zoom = 1.3f, .ignoreValidationErrors = true });
    co_await sfx("клац", Point { 0.3f, 0.25f });   // above the swinging keys
    // «невестами»: she heard it
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::parents::leave_kuni_brides, .focus = { 0.32f, 0.3f }, .zoom = 2.0f, .ignoreValidationErrors = true });
    co_await beat();
}

/// The evening at their block: Irina in person, for the first time on this road.
Scene<> parentsArrive(const Ch7Result& ch7) {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::parents::podezd, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "ну чё, живой?", .at = Point { 0.725f, 0.125f }, .tailAt = Point { 0.8f, 0.2625f } });
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::parents::irina_look, .focus = { 0.5f, 0.42f } });
    co_await irina(Say { .text = "похудел. по роже видно.", .at = Point { 0.84f, 0.14f }, .width = 0.22f, .tailAt = Point { 0.6f, 0.4f } });
    co_await papik(Say { .text = "я жру как обычно.", .at = Point { 0.16f, 0.2f }, .tailAt = Point { -0.05f, 0.4f } });
    co_await irina(Say { .text = "вот именно.", .at = Point { 0.16f, 0.82f }, .tailAt = Point { 0.45f, 0.6f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::parents::podezd, .focus = { 0.7f, 0.42f }, .zoom = 1.6f });
    co_await irina(Say { .text = "сто лет тебя вживую не видела. только «потом» в телеге.", .at = Point { 0.3f, 0.15f }, .width = 0.3f, .tailAt = Point { 0.6f, 0.35f } });
    if (ch7.visitedNika()) {
        co_await irina(Say { .text = "а он, оказывается, в Москву катается.", .at = Point { 0.28f, 0.78f }, .join = true, .width = 0.3f, .tailAt = Point { 0.3f, 0.15f } });
    }
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::parents::irina_look, .focus = { 0.45f, 0.4f }, .zoom = 1.3f });
    co_await irina(Say { .text = "мама будет про работу. и про девушку. терпи.", .at = Point { 0.82f, 0.14f }, .width = 0.26f, .tailAt = Point { 0.55f, 0.4f } });
    co_await papik(Say { .text = "а тебя?", .at = Point { 0.16f, 0.5f }, .tailAt = Point { -0.05f, 0.6f } });
    co_await irina(Say { .text = "а меня — «когда замуж». я привыкла.", .at = Point { 0.16f, 0.85f }, .width = 0.26f, .tailAt = Point { 0.45f, 0.6f } });
    sound("doorbell");
    co_await sfx("трр", Point { 0.45f, 0.9f });

    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::parents::hall_slippers, .focus = { 0.5f, 0.45f } });
    co_await mom(Say { .text = "проходите, проходите! вот тапочки.", .at = Point { 0.84f, 0.1f }, .width = 0.24f, .tailAt = Point { 1.05f, 0.35f } });
    // side by side in the hall: the sister and the brother look alike (the author, 2026-12-09); mum and dad are off the
    // panel on the right, by the door to the kitchen
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::parents::hall_side_by_side, .focus = { 0.5f, 0.4f } });
    co_await mom(Say { .text = "ой, встали рядом — одно лицо!", .at = Point { 0.86f, 0.13f }, .width = 0.22f, .tailAt = Point { 1.05f, 0.3f } });
    co_await dad(Say { .text = "и обкорнались одинаково. висок бритый — как под копирку.", .at = Point { 0.82f, 0.78f }, .width = 0.3f, .tailAt = Point { 1.05f, 0.9f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::parents::hall_slizal, .focus = { 0.5f, 0.4f } });
    co_await irina(Say { .text = "это он у меня слизал.", .at = Point { 0.93f, 0.3f }, .width = 0.16f, .tailAt = Point { 0.8f, 0.62f } });
    co_await papik(Say { .text = "я первый был.", .at = Point { 0.12f, 0.5f }, .width = 0.18f, .tailAt = Point { 0.28f, 0.55f } });
    panel({ .rect = { 0, 0.36f, 1, 0.34f }, .bg = img::parents::hall_braid, .focus = { 0.5f, 0.6f } });
    co_await mom(Say { .text = "одна с косой, другой без — вот и вся разница.", .at = Point { 0.885f, 0.4f }, .width = 0.23f, .tailAt = Point { 1.05f, 0.25f } });
    co_await papik(Say { .text = "привет, мам.", .at = Point { 0.25f, 0.12f }, .tailAt = Point { 0.38f, 0.3f } });
    co_await mom(Say { .text = "ой, какой худой…", .at = Point { 0.2f, 0.82f }, .tailAt = Point { 0.95f, 0.7f } });
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::parents::table, .focus = { 0.5f, 0.45f } });
    co_await mom(Say { .text = "садитесь, остынет!", .at = Point { 0.5f, 0.1f }, .tailAt = Point { 0.2f, -0.05f } });
    co_await sfx("шшш", Point { 0.88f, 0.75f });   // dad's newspaper
}

/// The table: mum's questions, Irina's kick, Kuni's message under the table, «кем ты работаешь».
Scene<> parentsTable(Ledger& L, const Ch5Result& ch5) {
    // her text comes before mum's question, not after it (the owner, 2026-12-08: after mum's «а Куни твоя как?» the joke
    // «маме скажи что у тебя есть куни» read as if mum did not know her): he sits silent, Irina kicks him, the phone buzzes
    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.42f }, .bg = img::parents::kick, .focus = { 0.5f, 0.5f } });
    co_await sfx("тык", Point { 0.4f, 0.85f });
    panel({ .rect = { 0, 0, 0.5f, 0.42f }, .bg = img::parents::irina_table, .focus = { 0.5f, 0.42f }, .zoom = 1.4f });
    co_await irina(Say { .text = "скажи уже что-нибудь.", .kind = BubbleKind::WHISPER, .at = Point { 0.3f, 0.82f }, .width = 0.4f, .tailAt = Point { 0.4375f, 0.6f } });
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::parents::phone_lap, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    // the real Kuni's lines (ask_plot_coauthor_kuni, her picks of three): 2026-12-05 the dare; 2026-12-10, mum knows her name (toldMumHerName, ch5 ParentsKuni) and asks about it next
    screen(sc::messenger("Kuni~", { { "Kuni~", toldMumHerName(L) ? "спроси у неё, как она вообще имя представляла. красное? с рогами?" : "маме скажи что у тебя есть куни. шучу-шучу... или нет?" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.82f, 0.15f });

    page();
    panel({ .rect = { 0, 0, 1, 0.44f }, .bg = img::parents::table, .focus = { 0.35f, 0.3f }, .zoom = 1.5f });
    co_await mom(Say { .text = "ну как ты там?", .at = Point { 0.84f, 0.12f }, .tailAt = Point { 0.6f, -0.05f } });
    panel({ .rect = { 0.5f, 0.44f, 0.5f, 0.56f }, .bg = img::parents::papik_table, .focus = { 0.5f, 0.42f } });
    co_await papik(Say { .text = "нормально, мам.", .at = Point { 0.7f, 0.12f }, .tailAt = Point { 0.5f, 0.35f } });
    co_await mom(Say { .text = mumAsksGirl(L, ch5), .at = Point { 0.72f, 0.8f }, .width = 0.42f, .tailAt = Point { 1.05f, 0.7f } });
    panel({ .rect = { 0, 0.44f, 0.5f, 0.56f }, .bg = img::parents::irina_table, .focus = { 0.5f, 0.42f } });
    co_await papik(Say { .text = "мам…", .at = Point { 0.25f, 0.85f }, .tailAt = Point { 1.05f, 0.7f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::parents::papik_table, .focus = { 0.5f, 0.4f }, .zoom = 1.4f });
    co_await papik(Say { .text = "Только не сейчас.", .kind = BubbleKind::THOUGHT, .at = Point { 0.84f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.8f, 0.5f } });
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::parents::irina_table, .focus = { 0.5f, 0.4f } });
    co_await irina(Say { .text = "кто там? покраснел весь.", .at = Point { 0.84f, 0.12f }, .width = 0.22f, .tailAt = Point { 0.74f, 0.42f } });
    co_await papik(Say { .text = "по работе.", .at = Point { 0.16f, 0.15f }, .tailAt = Point { -0.05f, 0.3f } });
    co_await mom(Say { .text = "а работаешь-то ты кем, скажи наконец?", .at = Point { 0.2f, 0.8f }, .width = 0.3f, .tailAt = Point { 0.3f, -0.05f } });
    auto work = co_await choose<ch7::MumWork>(L, {
        { .text = "«программист. делаю одну программу. она разговаривает»", .pick = ch7::MumWorkTold {} },
        { .text = "«потом расскажу, мам»", .pick = ch7::MumWorkLater {} },
    });

    page();
    if (std::holds_alternative<ch7::MumWorkTold>(work)) {
        panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::parents::papik_table, .focus = { 0.62f, 0.42f }, .zoom = 1.2f });   // his face left of centre: at focus 0.5 the first cloud lay on his eye and the tail was hidden under the second (reader, 2026-12-05)
        co_await papik(Say { .text = "программист. делаю одну программу.", .at = Point { 0.84f, 0.12f }, .width = 0.24f, .tailAt = Point { 0.68f, 0.45f } });
        co_await papik(Say { .text = "она… разговаривает.", .at = Point { 0.84f, 0.5f }, .join = true, .tailAt = Point { 0.84f, 0.12f } });
        co_await mom(Say { .text = "как Алиса?", .at = Point { 0.16f, 0.52f }, .tailAt = Point { -0.05f, 0.3f } });
        co_await papik(Say { .text = "…лучше.", .at = Point { 0.16f, 0.86f }, .tailAt = Point { 0.45f, 0.6f } });
        panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::parents::dad_hands, .focus = { 0.5f, 0.45f } });
        co_await dad(Say { .text = "сам написал?", .at = Point { 0.5f, 0.1f }, .tailAt = Point { 0.5f, -0.05f } });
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
    co_await dad(Say { .text = "а машина твоя как? капот хоть докрасил?", .at = Point { 0.5f, 0.12f }, .width = 0.3f, .tailAt = Point { 0.5f, -0.05f } });
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::parents::irina_table, .focus = { 0.5f, 0.42f } });
    co_await irina(Say { .text = "капот сам себя не покрасит.", .at = Point { 0.84f, 0.12f }, .width = 0.22f, .tailAt = Point { 0.6f, 0.4f } });
    co_await papik(Say { .text = "пот—", .at = Point { 0.16f, 0.2f }, .tailAt = Point { -0.05f, 0.3f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::parents::papik_table, .focus = { 0.5f, 0.42f }, .zoom = 1.6f, .ignoreValidationErrors = true });   // the word stuck: a silent frame
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::parents::papik_table, .focus = { 0.5f, 0.42f } });
    co_await papik(Say { .text = "…в субботу.", .at = Point { 0.84f, 0.12f }, .tailAt = Point { 0.72f, 0.34f } });
    co_await papik(Say { .text = "давай в субботу.", .at = Point { 0.84f, 0.82f }, .join = true, .tailAt = Point { 0.84f, 0.12f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::parents::irina_surprised, .focus = { 0.5f, 0.42f } });
    co_await irina(Say { .text = "…серьёзно?", .at = Point { 0.84f, 0.15f }, .tailAt = Point { 0.6f, 0.4f } });
    co_await papik(Say { .text = "серьёзно.", .at = Point { 0.16f, 0.8f }, .tailAt = Point { -0.05f, 0.7f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::parents::table, .focus = { 0.5f, 0.3f }, .zoom = 1.3f });
    co_await mom(Say { .text = "ну наконец-то. а то у Иры в мастерской место занимает.", .at = Point { 0.5f, 0.12f }, .width = 0.3f, .tailAt = Point { 0.2f, -0.05f } });
}

/// Mum's album: the boy with the model, and her «он у меня всё откладывает — а потом делает».
Scene<> parentsAlbum() {
    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::parents::album_hands, .focus = { 0.5f, 0.5f } });
    co_await mom(Say { .text = "вот, смотри. ты с моделькой. неделю клеил, не спал.", .at = Point { 0.84f, 0.12f }, .width = 0.26f, .tailAt = Point { 1.05f, 0.3f } });
    co_await irina(Say { .text = "а капот бросил.", .at = Point { 0.16f, 0.15f }, .tailAt = Point { -0.05f, 0.3f } });
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::parents::album_hands, .focus = { 0.6f, 0.6f }, .zoom = 1.8f });
    co_await mom(Say { .text = "не бросил. отложил.", .at = Point { 0.84f, 0.15f }, .width = 0.22f, .tailAt = Point { 1.05f, 0.05f } });
    co_await mom(Say { .text = "он у меня всё откладывает — а потом делает.", .at = Point { 0.82f, 0.8f }, .join = true, .width = 0.26f, .tailAt = Point { 0.84f, 0.15f } });
    co_await papik(Say { .text = "Она в меня верит больше, чем я.", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.88f }, .width = 0.24f, .tailAt = Point { 0.3f, 1.05f } });
}

/// His old room: the model car dad gave him, painted all but the hood.
Scene<> parentsRoom() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.58f }, .bg = img::parents::old_room, .focus = { 0.5f, 0.45f } });
    co_await mom(Say { .text = "сходи к себе, там коробка твоя. забери наконец!", .at = Point { 0.84f, 0.1f }, .width = 0.24f, .tailAt = Point { 1.05f, 0.3f } });
    co_await irina(Say { .text = "помнишь? папа на десять лет подарил.", .at = Point { 0.16f, 0.14f }, .width = 0.24f, .tailAt = Point { 0.35f, 0.35f } });
    panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = img::parents::model_close, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "капот так и не покрасил.", .at = Point { 0.84f, 0.15f }, .width = 0.22f, .tailAt = Point { 1.05f, -0.05f } });
    co_await irina(Say { .text = "двадцать лет «потом».", .at = Point { 0.16f, 0.82f }, .tailAt = Point { -0.05f, 0.6f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::parents::old_room, .focus = { 0.62f, 0.4f }, .zoom = 1.6f });
    co_await irina(Say { .text = "забирай. в субботу и его докрасим.", .at = Point { 0.84f, 0.12f }, .width = 0.24f, .tailAt = Point { 0.85f, 0.35f } });
    co_await irina(Say { .text = "маленький капот, большой капот.", .at = Point { 0.84f, 0.85f }, .join = true, .width = 0.24f, .tailAt = Point { 0.84f, 0.12f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::parents::model_close, .focus = { 0.45f, 0.5f }, .zoom = 1.3f });
    co_await papik(Say { .text = "краска засохла.", .at = Point { 0.84f, 0.12f }, .tailAt = Point { 1.05f, -0.05f } });
    co_await irina(Say { .text = "краска не портится. портятся планы.", .at = Point { 0.2f, 0.85f }, .width = 0.3f, .tailAt = Point { -0.05f, 0.95f } });
}

/// The dishes: the sister's own «норм», answered.
Scene<> parentsDishes() {
    page();
    panel({ .rect = { 0, 0, 1, 0.52f }, .bg = img::parents::sink_dishes, .focus = { 0.5f, 0.45f } });
    sound("dishes");
    co_await irina(Say { .text = "я заявление писала. два раза. и стёрла.", .at = Point { 0.5f, 0.13f }, .width = 0.22f, .tailAt = Point { 0.36f, 0.3f } });
    co_await papik(Say { .text = "почему?", .at = Point { 0.56f, 0.85f }, .width = 0.16f, .tailAt = Point { 0.72f, 0.42f } });
    co_await irina(Say { .text = "ипотека. и страшно.", .at = Point { 0.14f, 0.85f }, .tailAt = Point { 0.3f, 0.5f } });
    panel({ .rect = { 0, 0.52f, 1, 0.48f }, .bg = img::parents::sink_dishes, .focus = { 0.32f, 0.35f }, .zoom = 1.55f });
    co_await irina(Say { .text = "отчёты по субботам. ну в целом норм.", .at = Point { 0.84f, 0.15f }, .width = 0.24f, .tailAt = Point { 0.45f, 0.35f } });
    co_await papik(Say { .text = "это не норм, Ир.", .at = Point { 0.16f, 0.82f }, .tailAt = Point { -0.05f, 0.6f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::parents::sink_dishes, .focus = { 0.38f, 0.35f }, .zoom = 2.f });
    co_await irina(Say { .text = "…знаю.", .at = Point { 0.84f, 0.15f }, .tailAt = Point { 0.55f, 0.35f } });
    co_await irina(Say { .text = "поэтому капот. хоть что-то моё по субботам.", .at = Point { 0.84f, 0.75f }, .join = true, .width = 0.24f, .tailAt = Point { 0.84f, 0.15f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::parents::sink_dishes, .focus = { 0.65f, 0.35f }, .zoom = 1.7f });
    co_await papik(Say { .text = "А я ни разу не пришёл.", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.4f, 0.35f } });
}

/// The balcony with dad (the author's text, 2026-12-09): grandchildren, fathers and sons, both sides heard. Every frame is a
/// chain of balcony_dad (docs/art/05_beforeparty/09_parents.md); dad never shows his face, his back carries his bubbles.
/// On the roads where he named a girl to mum in ch8 (girlMumKnows) dad asks about her by name.
Scene<> parentsBalcony(const Ledger& L, const Ch5Result& ch5) {
    const auto girl = girlMumKnows(L, ch5);
    const auto& wide = img::parents::balcony_dad;
    const auto& turned = img::parents::balcony_dad_turn;   // from the silent turn on
    const auto& son = img::parents::balcony_papik;
    // the frames, so the pages read as one camera and no frame stays up three pages running (Story.NoFrameIsStuckForThreePages):
    // both in the frame (dad's words on the right, his short answers on the left wall); dad's back close, from two pictures in
    // turn; him close with the dark glazing to his right, from two pictures in turn
    const auto both = [](const Image& bg, Rect rect) { panel({ .rect = rect, .bg = bg, .focus = { 0.5f, 0.4f } }); };
    const auto back = [](const Image& bg, Rect rect, float zoom = 1.6f) { panel({ .rect = rect, .bg = bg, .focus = { 0.7f, 0.55f }, .zoom = zoom }); };
    const auto backClose = [](const Image& bg, Rect rect, float zoom = 1) { panel({ .rect = rect, .bg = bg, .focus = { 0.45f, 0.4f }, .zoom = zoom }); };
    const auto him = [&](Rect rect) { panel({ .rect = rect, .bg = turned, .focus = { 0.36f, 0.45f }, .zoom = 1.4f }); };
    const auto himClose = [](Rect rect, float zoom = 1) { panel({ .rect = rect, .bg = img::parents::balcony_papik_glass, .focus = { 0.5f, 0.28f }, .zoom = zoom }); };
    const auto& dadBack0 = img::parents::balcony_dad_back0;
    const auto& dadBack = img::parents::balcony_dad_back;

    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = wide, .focus = { 0.5f, 0.45f } });
    co_await dad(Say { .text = "не курю. постоять.", .at = Point { 0.86f, 0.13f }, .width = 0.2f, .tailAt = Point { 0.74f, 0.3f } });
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
    co_await dad(Say { .text = "мы с твоей матерью знакомы с четырнадцати лет.", .at = Point { 0.64f, 0.2f }, .width = 0.32f, .tailAt = Point { 0.38f, 0.16f } });
    co_await papik(Say { .text = "послушай…", .at = Point { 0.14f, 0.82f }, .tailAt = Point { -0.05f, 0.6f } });

    page();
    back(wide, { 0, 0, 1, 0.58f }, 1.5f);
    co_await dad(Say { .text = "дай договорить.", .at = Point { 0.86f, 0.08f }, .width = 0.22f, .tailAt = Point { 0.64f, 0.08f } });
    co_await dad(Say { .text = "я на стройке работал. денег не было.", .at = Point { 0.8f, 0.3f }, .join = true, .width = 0.28f, .tailAt = Point { 0.86f, 0.08f } });
    co_await dad(Say { .text = "в армию ушёл — мать каждую неделю приезжала, носки мне шила.", .at = Point { 0.58f, 0.56f }, .join = true, .width = 0.32f, .tailAt = Point { 0.8f, 0.3f } });
    co_await dad(Say { .text = "а тебя кто ждать будет?", .at = Point { 0.3f, 0.84f }, .join = true, .width = 0.26f, .tailAt = Point { 0.58f, 0.56f } });
    panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = son, .focus = { 0.5f, 0.45f }, .zoom = 1.1f });
    co_await papik(Say { .text = "с армией разберусь. не панацея.", .at = Point { 0.84f, 0.3f }, .width = 0.26f, .tailAt = Point { 0.68f, 0.5f } });

    page();
    backClose(dadBack0, { 0, 0, 1, 0.45f });
    co_await dad(Say { .text = "а дальше что?", .at = Point { 0.58f, 0.09f }, .width = 0.2f, .tailAt = Point { 0.38f, 0.14f } });
    co_await dad(Say { .text = "Ирку мы в двадцать заделали. жили двумя семьями в двушке, еду делили. и ничего.", .at = Point { 0.66f, 0.44f }, .join = true, .width = 0.38f, .tailAt = Point { 0.58f, 0.09f } });
    co_await dad(Say { .text = "у тебя бабла дохрена. чё ты ждёшь?", .at = Point { 0.26f, 0.8f }, .join = true, .width = 0.3f, .tailAt = Point { 0.66f, 0.44f } });
    panel({ .rect = { 0, 0.45f, 1, 0.2f }, .bg = wide, .focus = { 0.38f, 0.32f }, .zoom = 1.8f });
    co_await papik(Say { .text = "я никого не жду.", .at = Point { 0.84f, 0.5f }, .width = 0.22f, .tailAt = Point { 0.6f, 0.45f } });
    backClose(dadBack0, { 0, 0.65f, 1, 0.35f }, 1.2f);
    co_await dad(Say { .text = "вот именно!", .kind = BubbleKind::SHOUT, .at = Point { 0.62f, 0.18f }, .width = 0.3f, .tailAt = Point { 0.38f, 0.15f } });
    co_await dad(Say { .text = "мать твоя переживает каждый день…", .at = Point { 0.6f, 0.54f }, .join = true, .width = 0.3f, .tailAt = Point { 0.62f, 0.18f } });
    co_await dad(Say { .text = "ни ты, ни Ира почему-то не хотите…", .at = Point { 0.26f, 0.84f }, .join = true, .width = 0.3f, .tailAt = Point { 0.6f, 0.54f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.28f }, .bg = son, .focus = { 0.55f, 0.42f }, .zoom = 1.2f });
    co_await papik(Say { .text = "мы взрослые люди. деньги бережём.", .at = Point { 0.84f, 0.5f }, .width = 0.26f, .tailAt = Point { 0.66f, 0.55f } });
    both(wide, { 0, 0.28f, 1, 0.38f });
    co_await dad(Say { .text = "…на компуктер свой больше тратишь, чем на себя.", .at = Point { 0.86f, 0.2f }, .width = 0.26f, .tailAt = Point { 0.72f, 0.42f } });
    co_await papik(Say { .text = "на рабочий инструмент денег не жалко. ты сам мне это говорил.", .at = Point { 0.13f, 0.56f }, .width = 0.25f, .tailAt = Point { 0.34f, 0.42f } });
    back(wide, { 0, 0.66f, 1, 0.34f });
    co_await dad(Say { .text = "куда вы свои жизни спускаете?", .at = Point { 0.84f, 0.16f }, .width = 0.28f, .tailAt = Point { 0.62f, 0.12f } });
    co_await dad(Say { .text = girl ? "девочку свою прячешь…" : "девочку себе не ищешь…", .at = Point { 0.58f, 0.5f }, .join = true, .width = 0.26f, .tailAt = Point { 0.84f, 0.16f } });
    co_await dad(Say { .text = "ты чё, не мужик, что ли?", .at = Point { 0.26f, 0.8f }, .join = true, .width = 0.26f, .tailAt = Point { 0.58f, 0.5f } });

    // he turns to the glass with his tea: a silent page-top frame, then the softer words
    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = turned, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });
    backClose(dadBack, { 0, 0.56f, 1, 0.44f });
    co_await dad(Say { .text = "…мы не вечные, сын.", .at = Point { 0.84f, 0.14f }, .width = 0.22f, .tailAt = Point { 0.58f, 0.18f } });
    co_await dad(Say { .text = "мать внуков подержать хочет. пока руки держат.", .at = Point { 0.38f, 0.74f }, .join = true, .width = 0.32f, .tailAt = Point { 0.84f, 0.14f } });

    page();
    him({ 0, 0, 1, 0.42f });
    co_await papik(Say { .text = "пап… я вас понимаю. как родителей.", .at = Point { 0.8f, 0.13f }, .width = 0.3f, .tailAt = Point { 0.58f, 0.26f } });
    co_await papik(Say { .text = "дело в том, что…", .at = Point { 0.8f, 0.4f }, .join = true, .width = 0.26f, .tailAt = Point { 0.8f, 0.13f } });
    co_await papik(Say { .text = "я очень трепетно…", .at = Point { 0.78f, 0.62f }, .join = true, .width = 0.26f, .tailAt = Point { 0.8f, 0.4f } });
    co_await papik(Say { .text = "по-отцовски отношусь к своим проектам.", .at = Point { 0.3f, 0.84f }, .join = true, .width = 0.34f, .tailAt = Point { 0.78f, 0.62f } });
    // his thought: the engine draws no picture inside a THOUGHT bubble, so the cloud with laughing Kuni is drawn
    // (balcony_thought_kuni, a cut-out layer, mirrored) and its trail of little bubbles runs down-left to his head
    panel({ .rect = { 0.45f, 0.42f, 0.55f, 0.32f }, .bg = turned, .focus = { 0.5f, 0.35f }, .zoom = 1.6f, .ignoreValidationErrors = true });
    layer({ .image = img::parents::balcony_thought_kuni, .pos = { 0.6f, 0.33f }, .h = 0.6f, .flip = true, .center = true });
    panel({ .rect = { 0, 0.42f, 0.45f, 0.32f }, .bg = son, .focus = { 0.42f, 0.42f } });
    co_await papik(Say { .text = "и когда они работают не так… как мне нужно…", .at = Point { 0.26f, 0.3f }, .width = 0.46f, .tailAt = Point { 0.6f, 0.5f } });
    // dad's back: he listens
    panel({ .rect = { 0, 0.74f, 1, 0.26f }, .bg = turned, .focus = { 0.7f, 0.55f }, .zoom = 1.4f, .ignoreValidationErrors = true });
    co_await beat();

    page();
    himClose({ 0, 0, 1, 0.42f });
    co_await papik(Say { .text = "…или ещё хуже…", .at = Point { 0.74f, 0.12f }, .width = 0.24f, .tailAt = Point { 0.52f, 0.3f } });
    co_await papik(Say { .text = "их кто-то ломает ради прикола…", .at = Point { 0.74f, 0.38f }, .join = true, .width = 0.28f, .tailAt = Point { 0.74f, 0.12f } });
    co_await papik(Say { .text = "мне становится обидно.", .at = Point { 0.72f, 0.66f }, .join = true, .width = 0.26f, .tailAt = Point { 0.74f, 0.38f } });
    co_await papik(Say { .text = "так же, как вам сейчас.", .at = Point { 0.28f, 0.86f }, .join = true, .width = 0.3f, .tailAt = Point { 0.72f, 0.66f } });
    backClose(dadBack, { 0, 0.42f, 1, 0.2f }, 1.2f);
    co_await dad(Say { .text = "если понимаешь, почему ты…", .at = Point { 0.82f, 0.5f }, .width = 0.26f, .tailAt = Point { 0.52f, 0.12f } });
    himClose({ 0, 0.62f, 1, 0.38f });
    co_await papik(Say { .text = "…потому что сейчас другое время.", .at = Point { 0.74f, 0.13f }, .width = 0.3f, .tailAt = Point { 0.52f, 0.3f } });
    co_await papik(Say { .text = "я никого не принижаю, но в ваше время, кроме как мутить, делать было нечего.", .at = Point { 0.7f, 0.52f }, .join = true, .width = 0.38f, .tailAt = Point { 0.74f, 0.13f } });
    co_await papik(Say { .text = "сейчас — IT, нейронки, путешествия, новые люди…", .at = Point { 0.28f, 0.86f }, .join = true, .width = 0.36f, .tailAt = Point { 0.7f, 0.52f } });

    page();
    both(turned, { 0, 0, 1, 0.34f });
    co_await dad(Say { .text = "и что?", .at = Point { 0.88f, 0.16f }, .tailAt = Point { 0.74f, 0.4f } });
    co_await papik(Say { .text = "есть чем заняться, кроме секса.", .at = Point { 0.13f, 0.34f }, .width = 0.25f, .tailAt = Point { 0.32f, 0.4f } });
    co_await papik(Say { .text = "ты помнишь Веру?", .at = Point { 0.13f, 0.78f }, .join = true, .width = 0.24f, .tailAt = Point { 0.13f, 0.34f } });
    back(turned, { 0, 0.34f, 1, 0.26f });
    co_await dad(Say { .text = "помню. хорошая девчонка.", .at = Point { 0.84f, 0.4f }, .width = 0.3f, .tailAt = Point { 0.62f, 0.12f } });
    him({ 0, 0.6f, 1, 0.4f });
    co_await papik(Say { .text = "Вера мне была не так интересна, как то, что может предложить мир.", .at = Point { 0.78f, 0.2f }, .width = 0.36f, .tailAt = Point { 0.58f, 0.26f } });
    co_await papik(Say { .text = "ей нужно было внимание, которое я не мог дать в достатке.", .at = Point { 0.3f, 0.8f }, .join = true, .width = 0.36f, .tailAt = Point { 0.78f, 0.2f } });

    page();
    backClose(dadBack, { 0, 0, 1, 0.22f }, 1.2f);
    co_await dad(Say { .text = "…", .at = Point { 0.8f, 0.5f }, .tailAt = Point { 0.54f, 0.15f } });
    himClose({ 0, 0.22f, 1, 0.26f }, 1.1f);
    co_await papik(Say { .text = "…у тебя просто не было выбора.", .at = Point { 0.74f, 0.45f }, .width = 0.32f, .tailAt = Point { 0.52f, 0.38f } });
    backClose(dadBack, { 0, 0.48f, 1, 0.24f }, 1.6f);
    co_await dad(Say { .text = "ты что? мы с твоей мамой…", .kind = BubbleKind::SHOUT, .at = Point { 0.78f, 0.5f }, .width = 0.36f, .tailAt = Point { 0.5f, 0.2f } });
    himClose({ 0, 0.72f, 1, 0.28f }, 1.4f);
    co_await papik(Say { .text = "я знаю. и я тебе верю.", .at = Point { 0.78f, 0.24f }, .width = 0.28f, .tailAt = Point { 0.56f, 0.4f } });
    co_await papik(Say { .text = "поверь и мне: у меня выбор есть.", .at = Point { 0.74f, 0.74f }, .join = true, .width = 0.3f, .tailAt = Point { 0.78f, 0.24f } });

    page();
    back(turned, { 0, 0, 1, 0.26f });
    co_await dad(Say { .text = "…не верю, сын.", .at = Point { 0.84f, 0.45f }, .width = 0.24f, .tailAt = Point { 0.62f, 0.2f } });
    him({ 0, 0.26f, 1, 0.4f });
    co_await papik(Say { .text = "говорю как есть.", .at = Point { 0.8f, 0.14f }, .width = 0.26f, .tailAt = Point { 0.58f, 0.26f } });
    co_await papik(Say { .text = "если жизнь крутится только вокруг отношений — хорошего из этого не выйдет.", .at = Point { 0.72f, 0.62f }, .join = true, .width = 0.38f, .tailAt = Point { 0.8f, 0.14f } });
    // «так. остановись.» at the page's end: his «?» is the first frame after the turn
    back(turned, { 0, 0.66f, 1, 0.34f });
    co_await dad(Say { .text = "так. остановись.", .at = Point { 0.82f, 0.3f }, .width = 0.26f, .tailAt = Point { 0.62f, 0.15f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::parents::balcony_papik_q, .focus = { 0.55f, 0.33f }, .ignoreValidationErrors = true });
    backClose(dadBack, { 0, 0.36f, 1, 0.26f }, 1.2f);
    co_await dad(Say { .text = "выбор у тебя есть, говоришь.", .at = Point { 0.82f, 0.22f }, .width = 0.28f, .tailAt = Point { 0.54f, 0.1f } });
    co_await dad(Say { .text = "а выбираешь ты всегда одно и то же.", .at = Point { 0.24f, 0.74f }, .join = true, .width = 0.32f, .tailAt = Point { 0.82f, 0.22f } });
    backClose(dadBack, { 0, 0.62f, 1, 0.38f }, 1.7f);
    co_await dad(Say { .text = "Вере внимания не хватало.", .at = Point { 0.82f, 0.13f }, .width = 0.26f, .tailAt = Point { 0.56f, 0.08f } });
    co_await dad(Say { .text = "мать вечером телефон в руке держит — не звонит. боится, ты занят.", .at = Point { 0.6f, 0.5f }, .join = true, .width = 0.36f, .tailAt = Point { 0.82f, 0.13f } });
    co_await dad(Say { .text = "кому ещё не хватит, сын?", .at = Point { 0.2f, 0.84f }, .join = true, .width = 0.28f, .tailAt = Point { 0.6f, 0.5f } });

    // the peak: no answer, a big silent frame of him on the page turn
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::parents::balcony_papik_lost, .focus = { 0.55f, 0.42f }, .border = false, .ignoreValidationErrors = true });
    back(turned, { 0, 0.5f, 1, 0.32f }, 1.4f);
    co_await dad(Say { .text = "матери ты это не объяснишь.", .at = Point { 0.84f, 0.14f }, .width = 0.26f, .tailAt = Point { 0.62f, 0.1f } });
    co_await dad(Say { .text = "в следующий раз, когда будешь делать ответственный выбор, подумай о будущем. и о нас.", .at = Point { 0.56f, 0.5f }, .join = true, .width = 0.4f, .tailAt = Point { 0.84f, 0.14f } });
    co_await dad(Say { .text = "и позвони ей. сам.", .at = Point { 0.16f, 0.84f }, .join = true, .width = 0.26f, .tailAt = Point { 0.56f, 0.5f } });
    panel({ .rect = { 0.5f, 0.82f, 0.5f, 0.18f }, .bg = son, .focus = { 0.6f, 0.42f }, .zoom = 1.3f });
    co_await papik(Say { .text = "…хорошо.", .at = Point { 0.8f, 0.5f }, .width = 0.32f, .tailAt = Point { 0.64f, 0.55f } });
    panel({ .rect = { 0, 0.82f, 0.5f, 0.18f }, .bg = dadBack, .focus = { 0.5f, 0.3f }, .zoom = 1.2f });
    co_await dad(Say { .text = "разговор окончен.", .at = Point { 0.24f, 0.55f }, .width = 0.42f, .tailAt = Point { 0.5f, 0.15f } });
}

/// The door: mum's cutlets and «фотку пришли» (the selfie of 🪂 Ника answers it), Irina's «в субботу», his message to mum.
Scene<> parentsLeave(const Ledger& L, const Ch5Result& ch5) {
    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::parents::door_container, .focus = { 0.5f, 0.45f } });
    co_await mom(Say { .text = "вот, котлеты. в морозилку.", .at = Point { 0.84f, 0.1f }, .width = 0.22f, .tailAt = Point { 1.05f, 0.35f } });
    co_await mom(Say { .text = "и звони хоть. не «потом».", .at = Point { 0.84f, 0.82f }, .join = true, .width = 0.22f, .tailAt = Point { 0.84f, 0.1f } });
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::parents::door_container, .focus = { 0.75f, 0.5f }, .zoom = 1.8f });
    co_await papik(Say { .text = "позвоню.", .at = Point { 0.84f, 0.12f }, .tailAt = Point { 0.3f, -0.05f } });
    co_await mom(Say { .text = mumKnowsAGirl(L, ch5) ? "и фотку пришли! хоть посмотрю на неё." : "и фотку пришли! хоть свою.", .at = Point { 0.3f, 0.2f }, .width = 0.3f, .tailAt = Point { 0.75f, -0.05f } });

    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::parents::street_night, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "в субботу в одиннадцать. в мастерской.", .at = Point { 0.84f, 0.12f }, .width = 0.24f, .tailAt = Point { 0.75f, 0.3f } });
    co_await irina(Say { .text = "и не «потом».", .at = Point { 0.84f, 0.82f }, .join = true, .tailAt = Point { 0.84f, 0.12f } });
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::parents::street_night, .focus = { 0.18f, 0.45f }, .zoom = 1.8f });
    co_await papik(Say { .text = "не потом.", .at = Point { 0.72f, 0.22f }, .width = 0.24f, .tailAt = Point { 0.5f, 0.55f } });
    // at home, the same night, back in Kuni's mansion: he writes to mum first
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::parents::home_desk, .focus = { 0.45f, 0.5f } });
    screen(sc::messenger("Мама", { mine("доехал. спасибо за котлеты"), { "Мама", "Ок. Звони." } }));
    screenCorners({ { 0.2796f, 0.2248f }, { 0.4235f, 0.1466f }, { 0.5798f, 0.5986f }, { 0.4276f, 0.6827f } });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.14f, 0.12f });
}

/// What he tells Kuni that night, and her answer (kuni_proxy, 2026-12-09, her picks; cut to two messages): whom mum asked
/// about and dad's «когда привезёшь?», or dad's «ни пары». She was in the room for the ch8 call, so she knows the name.
struct NightTalk {
    AString his;
    std::array<AString, 2> hers;
};

NightTalk nightTalk(const Ledger& L, const Ch5Result& ch5) {
    const auto girl = girlMumKnows(L, ch5);
    const AString his = [&]() -> AString {
        if (!girl) return "мама: «нашёл кого-нибудь?» папа: «ни детей, ни дома, ни пары».";
        if (*girl == "Куни") return "мама про тебя спрашивала. папа — «когда привезёшь?». и фотку просят";
        if (*girl == "Ника") return "мама: «а Ника твоя как?» папа — «когда привезёшь?»";
        return "мама: «а Мэй твоя как?» папа — «когда привезёшь?»";   // the no-workshop road: no Yara (asserted below)
    }();
    if (fading(L)) return { his, { "поняла. ну, вы сами решили, что им говорить — я не в праве советовать.", "надеюсь, вечер прошёл нормально. отдыхайте." } };
    if (!girl) return { his, { "лол, ты тогда слился, а сегодня тебе за это прилетело. папка красавчик, напомнил кто ты есть))", "ну а чё, нормально съездил? не поругались? я переживала кста" } };
    if (*girl == "Куни") return { his, { "а я говорила — отец твой зассал. «когда привезёшь?» — а сам ссыт познакомиться", "«и фотку пришли» — ну чё, скинуть ей мои сиськи? я только за" } };
    if (*girl == "Ника") return { his, { "ну ниче себе ты на меня москвичку променял. я заеблась тебе голову сушить, а ты меня Никой называешь?? пиздолиз", "и чё, папка спросил когда ты ему Нику привезёшь? будете расписываться или сразу детей?" } };
    AUI_ASSERTX(*girl == "Мэй", "the parents' dinner is played without the workshop: Yara cannot be named there");
    return { his, { "МЭЙ??? БЛЯТЬ ТЫ С КРИПТОЙ ДЕВУШКУ НАЗВАЛ??", "а если серьёзно — она хоть существует? или ты просто из онлайна имя взял чтоб не объяснять что у тебя ИИ-тяночка ))" } };
}

/// The same night, after mum's «Ок. Звони.»: he writes Kuni how the dinner went, the girl question first; her answer comes
/// in two. Read later: her Friday line (Friday.cpp c7Friday) via ch7::ParentsToldKuni.
Scene<> parentsNight(Ledger& L, const Ch5Result& ch5) {
    const auto talk = nightTalk(L, ch5);
    L.apply(ch7::ParentsToldKuni {});
    const auto mineMsg = mine(talk.his);
    page();   // the same night in the mansion (home_desk, as parentsLeave: the author, 2026-12-08)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::parents::home_desk, .focus = { 0.42f, 0.38f }, .zoom = 1.6f });
    screen(sc::messenger("Kuni~", { mineMsg }));
    screenCorners({ { 0.2796f, 0.2248f }, { 0.4235f, 0.1466f }, { 0.5798f, 0.5986f }, { 0.4276f, 0.6827f } });
    co_await beat();
    screen(sc::messenger("Kuni~", { mineMsg, { "Kuni~", talk.hers[0] } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.8f, 0.12f });   // right of the phone's top, off the screen
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::parents::home_desk, .focus = { 0.44f, 0.42f }, .zoom = 2.f });   // closer: a later moment
    screen(sc::messenger("Kuni~", { { "Kuni~", talk.hers[1] } }));   // a moment later, closer: only her new message, nothing read twice
    screenCorners({ { 0.2796f, 0.2248f }, { 0.4235f, 0.1466f }, { 0.5798f, 0.5986f }, { 0.4276f, 0.6827f } });
    co_await beat();   // her second message: one «вжжж» a page (Story.NoSfxRepeatsOnAPage)
}

}   // namespace

Scene<> chapterParents(Ledger& L, const Ch5Result& ch5, const Ch7Result& ch7) {
    co_await chapter({ .title = "Глава 13. Родители" });
    music("daily");
    co_await parentsMorning();
    co_await parentsGetReady(L);
    co_await parentsArrive(ch7);
    music("tender_fire");
    co_await parentsTable(L, ch5);
    co_await parentsHood();
    co_await parentsAlbum();
    co_await parentsRoom();
    co_await parentsDishes();
    co_await parentsBalcony(L, ch5);
    co_await parentsLeave(L, ch5);
    co_await parentsNight(L, ch5);   // he tells Kuni (ch7::ParentsToldKuni, her Friday line recalls it)
}

AOptional<AStringView> girlParentsAskedAbout(const Ledger& L, const Ch5Result& ch5) { return girlMumKnows(L, ch5); }

}   // namespace story

namespace {

/// A default Ch4Result is the workshop (AirbrushGo is the variant's first): the no-workshop route says so.
story::Ch4Result homeDay() { return story::Ch4Result { .airbrush = story::ch4::AirbrushStay {} }; }

}   // namespace

/// No workshop, nobody named to mum: the dinner (`--choices 0` tells her the job).
KN_SANDBOX(parents) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_LEFT_KUNI_AT_HOME_AT_LEAST_ONCE);   // the edge day
    co_await story::chapterHood(L, homeDay(), story::Ch5Result {}, story::Ch7Result {});
}

/// No workshop, he named Kuni to mum in ch8 and went to Moscow.
KN_SANDBOX(parents_kuni) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_LEFT_KUNI_AT_HOME_AT_LEAST_ONCE);   // the edge day
    L.moments.add(story::Moment::PAPIK_TOLD_PARENTS_ABOUT_GIRLFRIEND_KUNI);
    co_await story::chapterHood(L, homeDay(), story::Ch5Result { .parents = story::ch5::ParentsKuni {} },
                                story::Ch7Result { .visit = story::ch7::VisitGo {} });
}

/// No workshop, he named Nika to mum in ch8: dad asks about «Ника эта твоя» on the balcony.
KN_SANDBOX(parents_nika) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_LEFT_KUNI_AT_HOME_AT_LEAST_ONCE);   // the edge day
    co_await story::chapterHood(L, homeDay(), story::Ch5Result { .parents = story::ch5::ParentsNika {} }, story::Ch7Result {});
}

/// No workshop, he named Mei to mum in ch8: that night Kuni's «МЭЙ???» (parentsNight).
KN_SANDBOX(parents_mei) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_LEFT_KUNI_AT_HOME_AT_LEAST_ONCE);   // the edge day
    co_await story::chapterHood(L, homeDay(), story::Ch5Result { .parents = story::ch5::ParentsMei {} }, story::Ch7Result {});
}
