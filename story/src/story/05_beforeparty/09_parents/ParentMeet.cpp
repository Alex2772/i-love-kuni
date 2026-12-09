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

/// Is there a girl mum can ask a photo of.
bool mumKnowsAGirl(const Ledger& L, const Ch5Result& ch5) {
    if (toldMumHerName(L)) return true;
    return std::holds_alternative<ch5::ParentsNika>(ch5.parents) || std::holds_alternative<ch5::ParentsMei>(ch5.parents) ||
           std::holds_alternative<ch5::ParentsYara>(ch5.parents);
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
    co_await papik(Say { .text = "привет, мам.", .at = Point { 0.25f, 0.12f }, .tailAt = Point { 0.38f, 0.3f } });
    co_await mom(Say { .text = "ой, какой худой…", .at = Point { 0.2f, 0.82f }, .tailAt = Point { 0.95f, 0.7f } });
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::parents::table, .focus = { 0.5f, 0.45f } });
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
    // the real Kuni's line (ask_plot_coauthor_kuni, 2026-12-05, her pick of three): on his phone, under the table
    screen(sc::messenger("Kuni~", { { "Kuni~", "маме скажи что у тебя есть куни. шучу-шучу... или нет?" } }));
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

/// The balcony with dad: few words, hands on the rail; mum holds the phone in the evenings and does not call.
Scene<> parentsBalcony() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.58f }, .bg = img::parents::balcony_dad, .focus = { 0.5f, 0.5f } });
    co_await dad(Say { .text = "не курю. постоять.", .at = Point { 0.84f, 0.12f }, .tailAt = Point { 0.74f, 0.3f } });
    co_await dad(Say { .text = "мать вечером телефон в руке держит.", .at = Point { 0.8f, 0.68f }, .join = true, .width = 0.26f, .tailAt = Point { 0.84f, 0.12f } });
    // his hand round the tea glass on the sill
    panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = img::parents::balcony_dad, .focus = { 0.8f, 0.62f }, .zoom = 1.8f });
    co_await dad(Say { .text = "не звонит. боится — ты занят.", .at = Point { 0.3f, 0.25f }, .width = 0.3f, .tailAt = Point { 0.42f, -0.05f } });

    page();
    // his tired profile; dad's back at the right edge
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::parents::balcony_dad, .focus = { 0.38f, 0.4f }, .zoom = 1.8f });
    co_await papik(Say { .text = "я правда был занят.", .at = Point { 0.84f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.68f, 0.32f } });
    co_await dad(Say { .text = "знаю. я тоже был. двадцать лет.", .at = Point { 0.84f, 0.78f }, .width = 0.24f, .tailAt = Point { 1.05f, 0.55f } });
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::parents::balcony_dad, .focus = { 0.55f, 0.5f }, .zoom = 1.3f });
    co_await dad(Say { .text = "позвони ей. сам. ей это… ну, ты понял.", .at = Point { 0.84f, 0.12f }, .width = 0.26f, .tailAt = Point { 0.75f, 0.3f } });
    co_await sfx("хлоп", Point { 0.62f, 0.55f });   // his hand on the son's shoulder: between them, off the son's face
    co_await papik(Say { .text = "понял.", .at = Point { 0.13f, 0.78f }, .tailAt = Point { 0.19f, 0.56f } });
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
    co_await parentsBalcony();
    co_await parentsLeave(L, ch5);
}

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
