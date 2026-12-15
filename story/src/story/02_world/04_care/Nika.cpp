// 5.9 «Ника: проверка» 🔍: «как зовут моего научрука?» — the exact answer only with the ch4 note. If Kuni read Nika's
// message in «Невидимка» (story::world::interlude3::Result.readNikaMessage): «ты в ту ночь прочитал и не ответил» — he covers her or not.
// Ends with the canon «приезжай как-нибудь» — «посмотрим».
#include "Scenes.h"
#include "story/Achievements.h"
#include "story/02_world/04_care/Images.h"

using namespace kn;

namespace story {

namespace {

/// The bottom row of the check: his answer on his face (right), her reaction on hers (left) (wave 3 D: «Савельев. Который
/// правит…» stood tailless on Nika's face, read as hers).
/// The bottom row is taller than the thought strip above it (layout pass 1: in 0.28 of the page the bluff's box ran over
/// both seams).
void hisCheckFrame() {
    panel({ .rect = { 0.55f, 0.64f, 0.45f, 0.36f }, .bg = img::care::laptop_night_tee, .focus = { 0.5631f, 0.6285f }, .zoom = 1.3458f });   // his head right, the room left and below it: at 1.3 his head filled the frame (FaceZoneTest)
}

/// Her face follows her answer (the author: «на созвонах у Ники одно выражение»).
void herCheckFrame(const Image& face) {
    panel({ .rect = { 0, 0.64f, 0.55f, 0.36f }, .bg = face, .focus = { 0.5f, 0.45f } });   // her lines under her chin: at 1.5 her face filled the frame (FaceZoneTest)
}

Scene<> exact() {
    hisCheckFrame();
    co_await papik(Say { .text = "Савельев. Который правит одно и то же по третьему кругу.", .at = Point { 0.525f, 0.7f }, .width = 0.775f, .tailAt = Point { 0.5375f, 0.3375f } });
    herCheckFrame(img::care::nika_call_soft);
    co_await narrate("Ника замирает.", Point { 0.8f, 0.08f });   // inside her frame: in English it ran over the gutter onto his line
    co_await nika(Say { .text = "…ты запомнил", .at = Point { 0.3f, 0.86f }, .tailAt = Point { 0.5f, 0.6f } });
}

Scene<> honest() {
    hisCheckFrame();
    co_await papik(Say { .text = "Не помню. Прости.", .at = Point { 0.55f, 0.725f }, .width = 0.44f, .tailAt = Point { 0.6f, 0.4f } });
    herCheckFrame(img::care::nika_call_skeptic);
    // two clouds by her hair, not a column on her cheek (reader review w11 c, both)
    co_await nika(Say { .text = "ну хоть честно. Савельев.", .at = Point { 0.73f, 0.87f }, .width = 0.44f, .tailAt = Point { 0.55f, 0.62f } });
    co_await nika(Say { .text = "запиши уже где-нибудь", .at = Point { 0.3f, 0.93f }, .join = true, .width = 0.52f, .noTail = true });   // higher, over her hair at the edge: at 0.45 it lay on her mouth (full-w10 c, 2 readers); touching «ну хоть честно», one tail (w13 c); the pair lower, off her fist under her chin (w16 c); wider, so shorter and its top under the first one: in Russian it stood higher and was read first (w17 c)
}

Scene<> bluff(AStringView name) {
    hisCheckFrame();
    co_await papik(Say { .text = AString(name) + ".", .at = Point { 0.83f, 0.675f }, .width = 0.4f, .tailAt = Point { 0.6f, 0.4f } });
    // the silence after his name, on the shelves beside him: on her frame every place of the box covered her face
    // layout pass 3: wider and higher: at 0.52 the English column grew up into his name and down off the page
    co_await narrate("Секунда тишины. Ника смотрит в камеру поверх очков, которых у неё нет.", Point { 0.133f, 0.767f }, 0.88f);
    herCheckFrame(img::care::nika_call_skeptic);
    co_await nika(Say { .text = "…Савельев", .at = Point { 0.3f, 0.86f }, .tailAt = Point { 0.5f, 0.6f } });
}

/// His answer on his own face at the laptop (right), hers on her face (middle) (wave 3 D: «Да. Извини. Уснул.» stood in
/// Nika's frame with its tail to her). Kuni's breath is the third frame, on the left.
/// The answer row closes the page under Kuni in the doorway: two halves (author 2026-11-30: the page had too many
/// panels, it is two pages now; Kuni's relief and the invitation open the next one).
void hisAnswerFrame() {
    panel({ .rect = { 0.5f, 0.64f, 0.5f, 0.36f }, .bg = img::care::laptop_night_tee, .focus = { 0.55f, 0.4f } });   // his line under his face: at 2.2 the head filled the frame (FaceZoneTest)
}

void herAnswerFrame(const Image& face) {
    panel({ .rect = { 0, 0.64f, 0.5f, 0.36f }, .bg = face, .focus = { 0.5f, 0.55f }, .zoom = 1.25f });   // her face high: the line goes under her chin
}

Scene<> coverHer() {
    hisAnswerFrame();
    co_await papik(Say { .text = "Да. Извини. Уснул.", .at = Point { 0.45f, 0.775f }, .width = 0.425f, .tailAt = Point { 0.575f, 0.5375f } });
    herAnswerFrame(img::care::nika_call_laugh);
    co_await nika(Say { .text = "ну ты и чёрт", .at = Point { 0.5f, 0.8f }, .width = 0.45f, .tailAt = Point { 0.5f, 0.62f } });
}

Scene<> notMe() {
    hisAnswerFrame();
    co_await papik(Say { .text = "Это не я", .at = Point { 0.45f, 0.82f }, .width = 0.375f, .tailAt = Point { 0.55f, 0.55f } });
    herAnswerFrame(img::care::nika_call_skeptic);
    co_await nika(Say { .text = "а кто, кот?", .at = Point { 0.5f, 0.8f }, .width = 0.45f, .tailAt = Point { 0.5f, 0.62f } });
}

}   // namespace

Scene<world::care::NikaCheck> ch5Nika(Ledger& L, const world::wedding::Result& ch4, const world::interlude3::Result& inv3,
                                      AOptional<world::care::Cover>& cover) {
    music("daily");
    // «Не спится» as its own page (author 2026-11-30: one panel with the sketch was shoved in, the night was crumpled):
    // long strips, the night drags: he tries to sleep, tries again, gives up with his eyes open. The sketch is not here:
    // this night comes after Yara's shop, he finishes it the night before the shop (YaraShop.cpp, nightBefore)
    page();
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::care::night_eyes_closed, .focus = { 0.4f, 0.5f }, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0, 0.34f, 1, 0.33f }, .bg = img::care::night_toss, .focus = { 0.4f, 0.5f }, .ignoreValidationErrors = true });   // the second try
    co_await beat();
    panel({ .rect = { 0, 0.67f, 1, 0.33f }, .bg = img::care::night_eyes_open, .focus = { 0.35f, 0.45f }, .zoom = 1.2f, .ignoreValidationErrors = true });   // gave up: eyes open
    co_await beat();

    page();
    music("nika_call");   // the call: the laptop rings
    // the call: the laptop rings, he picks up with the first words, her opener answers them
    panel({ .rect = { 0, 0, 1, 0.17f }, .bg = img::care::laptop_night_tee, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    co_await sfx("динь", Point { 0.9f, 0.25f });   // over the glowing laptop at the right: the call
    co_await papik(Say { .text = "мне тоже не спится.", .at = Point { 0.236f, 0.475f }, .width = 0.14f, .tailAt = Point { 0.4375f, 0.3375f } });   // on the bookcase behind him, a short tail to his mouth
    panel({ .rect = { 0, 0.17f, 1, 0.29f }, .bg = img::care::nika_dorm, .focus = { 0.5f, 0.42f } });
    if (ch4.nikaHeard()) co_await nika(Say { .text = "вот и у меня. с прошлого раза ничего не поменялось, научрук — ад.", .at = Point { 0.85f, 0.4586f }, .width = 0.3f, .tailAt = Point { 0.6625f, 0.3875f } });
    else co_await nika(Say { .text = "ага, у меня тоже. диплом стоит, научрук — ад.", .at = Point { 0.8417f, 0.35f }, .width = 0.3f, .tailAt = Point { 0.6739f, 0.6007f } });
    co_await nika(Say { .text = "слушай. я тебе про него рассказывала. как его зовут?", .at = Point { 0.2f, 0.6f }, .join = true, .width = 0.3f, .tailAt = Point { 0.475f, 0.45f } });

    panel({ .rect = { 0, 0.46f, 1, 0.18f }, .bg = img::care::laptop_night_tee, .focus = { 0.5f, 0.4f }, .zoom = 1.6f });
    co_await papik(Say { .text = "Проверка. Она меня проверяет. Как я — её.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.5f }, .width = 0.26f, .tailAt = Point { 0.55f, 0.4f } });   // a column, not a strip (w13 c)

    // without the note the right name hides among look-alikes, all said «уверенно» (players: «невозможно выбрать
    // правильный вариант» when only «Сергеев» was offered); with the note it stands bare, written down
    const auto noted = KN_WHY(L.notes.has(Note::NIKA_SAVELIEV));
    auto check = co_await choose<world::care::NikaCheck>(L, {
        { .text = "«Савельев»", .pick = world::care::CheckExact {}, .visible = noted },
        { .text = "«Не помню, прости»", .pick = world::care::CheckHonest {} },
        { .text = "Уверенно: «Сергеев»", .pick = world::care::CheckBluff { .name = "Сергеев" } },
        { .text = "Уверенно: «Соловьёв»", .pick = world::care::CheckBluff { .name = "Соловьёв" } },
        { .text = "Уверенно: «Савельев»", .pick = world::care::CheckExact {}, .visible = !noted },
        { .text = "Уверенно: «Селиванов»", .pick = world::care::CheckBluff { .name = "Селиванов" } },
    });

    if (std::holds_alternative<world::care::CheckExact>(check) && noted) achievement(achievements::LISTENED);
    if (std::holds_alternative<world::care::CheckBluff>(check)) achievement(achievements::CONFIDENT);   // she corrects him right away
    co_await match(check,
                   [](world::care::CheckExact) { return exact(); },
                   [](world::care::CheckHonest) { return honest(); },
                   [](const world::care::CheckBluff& b) { return bluff(b.name); });

    // the seed of «ютуб на двоих» (chapter 8, NikaWatch): her taste said a week ahead, on every route (author 2026-11-30):
    // the fails and the let's play bring them closer there, the bunker eating she only sits through
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::care::nika_dorm, .focus = { 0.5f, 0.45f } });   // her room wide, not the laugh close: nika_call_laugh stood on three pages (RepeatedFrameTest)
    // she asks him over only when she is warm to him (Thresholds::nikaWatch, the same gate as «ютуб на двоих»); a cold Nika
    // only shares her sleeping trick
    const bool warmNika = KN_WHY(L.bonds.papikBondToNika >= Thresholds::nikaWatch);
    co_await nika(Say { .text = warmNika ? "го видосы как-нибудь посмотрим" : "не спится — включи видосы. мне помогает.", .at = Point { 0.84f, 0.2f }, .width = 0.3f, .tailAt = Point { 0.65f, 0.3f } });   // on the window right of her head
    panel({ .rect = { 0.55f, 0.45f, 0.45f, 0.55f }, .bg = img::care::laptop_night_tee_lean, .focus = { 0.6f, 0.45f }, .zoom = 1.2f });   // another angle: laptop_night_tee stood on three pages (RepeatedFrameTest)
    if (warmNika) {
        co_await papik(Say { .text = "Го.", .at = Point { 0.86f, 0.14f }, .tailAt = Point { 0.65f, 0.3f } });
        co_await papik(Say { .text = "Какие?", .at = Point { 0.8075f, 0.6f }, .join = true, .width = 0.325f, .tailAt = Point { 0.86f, 0.14f } });   // over the bookcase left of his head
    } else {
        co_await papik(Say { .text = "Какие?", .at = Point { 0.75f, 0.3f }, .width = 0.45f, .tailAt = Point { 0.6f, 0.4f } });   // one line: at 0.325 alone it broke «Ка-кие?»
    }
    panel({ .rect = { 0, 0.45f, 0.55f, 0.55f }, .bg = img::care::nika_call_soft, .focus = { 0.5f, 0.45f } });   // the whole call window: room for her boxes over the shelf and the hoodie
    co_await nika(Say { .text = "ну, я смешнявки люблю и летсплеи.", .at = Point { 0.525f, 0.1377f }, .width = 0.575f, .tailAt = Point { 0.5f, 0.3f } });
    co_await nika(Say { .text = "там, где жрут, я засыпаю", .at = Point { 0.425f, 0.825f }, .join = true, .width = 0.55f, .tailAt = Point { 0.4875f, 0.65f } });   // the chain over her hair: down at the bottom its tail crossed her face

    page();
    if (inv3.readNikaMessage()) {
        // her question on her, his thought on him at the laptop (wave 2 D: «Не читал» stood on Nika's face)
        panel({ .rect = { 0.4f, 0, 0.6f, 0.3f }, .bg = img::care::nika_call, .focus = { 0.62f, 0.45f }, .zoom = 1.3f });   // she on the left, her question beside her face (the full-width box lay on her mouth: FaceZoneTest)
        co_await nika(Say { .text = "и ещё. ты в ту ночь прочитал и не ответил. «спишь? я тоже нет». помнишь?", .at = Point { 0.75f, 0.5f }, .width = 0.45f, .tailAt = Point { 0.4375f, 0.55f } });
        panel({ .rect = { 0, 0, 0.4f, 0.3f }, .bg = img::care::laptop_night_tee, .focus = { 0.58f, 0.4f } });   // the thought under his head: at 2 the head filled the frame (FaceZoneTest)
        co_await papik(Say { .text = "Не читал. Не помню, чтобы читал.", .kind = BubbleKind::THOUGHT, .at = Point { 0.45f, 0.82f }, .width = 0.8f, .tailAt = Point { 0.4625f, 0.5f } });
        // she is in the doorway, drawn: the scene stands on her (wave 1 D: it was only said)
        // her frozen face, close, with focus lines: the beat of the page (full-w8-D p. 34: she was tiny in the doorway)
        panel({ .rect = { 0, 0.3f, 1, 0.34f }, .bg = img::care::kuni_plaid_door_close, .focus = { 0.5f, 0.45f } });
        fx(Fx::FOCUS);
        // co_await narrate("Куня в дверях с пледом в руках. Замерла.", Point { 0.85f, 0.4f }, 0.28f);   // the art says it (author 2026-11-30)
        auto c = co_await choose<world::care::Cover>(L, {
            { .text = "«Да, извини. Уснул»", .pick = world::care::CoverHer {} },
            { .text = "«Это не я»", .pick = world::care::CoverNotMe {} },
        });
        co_await match(c, [](world::care::CoverHer) { return coverHer(); }, [](world::care::CoverNotMe) { return notMe(); });
        page();   // the page turn after his answer: what it did to her
        if (std::holds_alternative<world::care::CoverHer>(c)) {
            // her relief drawn, not told (author 2026-11-30): two fingers hold the bell still, a silent exhale
            panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::care::kuni_plaid_exhale, .focus = { 0.53f, 0.45f }, .zoom = 1.2f, .ignoreValidationErrors = true });
            // co_await narrate("Куня выдыхает. Беззвучно. Колокольчик — тоже.", Point { 0.42f, 0.74f }, 0.72f);
        } else {
            // her eyes go down to the plaid: drawn, no box (author 2026-11-30)
            panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::care::kuni_plaid_look_down, .focus = { 0.53f, 0.45f }, .zoom = 1.2f, .ignoreValidationErrors = true });
        }
        cover = c;
    } else {
        panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::care::nika_call_laugh, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
        co_await narrate("Ещё час ни о чём. Она ржёт над его котом, он — над её научруком.", Point { 0.8606f, 0.1874f });
    }

    // her invitation on her, his «Посмотрим» on him (wave 2 D: it stood on her face with its tail to her)
    const float lastY = inv3.readNikaMessage() ? 0.4f : 0.6f;
    panel({ .rect = { 0.45f, lastY, 0.55f, 1 - lastY }, .bg = img::care::nika_call_soft, .focus = { 0.5f, 0.34f }, .zoom = inv3.readNikaMessage() ? 1.f : 1.6f });   // a tall frame on its own page needs no zoom (2026-11-30)   // her face lower: the cloud lay on her fringe (reader review w11 c)
    // the cold one keeps her «как-нибудь» too: her ch11 «я устала писать «как-нибудь»» quotes it (05_one_shirt/Nika.cpp)
    co_await nika(Say { .text = warmNika ? "приезжай как-нибудь" : "будешь в Москве как-нибудь — пиши. может, отвечу.", .at = Point { 0.27f, 0.12f }, .tailAt = inv3.readNikaMessage() ? Point { 0.4f, 0.3f } : Point { 0.5f, 0.468f } });
    panel({ .rect = { 0, lastY, 0.45f, 1 - lastY }, .bg = img::care::laptop_night_tee, .focus = { 0.58f, 0.4f } });   // both boxes under his head (FaceZoneTest)
    // the first time he is offered the move (the author 2026-11-22): the button runs away from the cursor, he breaks himself
    // to press it; the real move is ch7, after the guest trip («Переехать» runs away again, then both bosses)
    auto move = co_await chooseRunaway<world::care::NikaMove>(L, {
        { .text = "«Посмотрим.»", .pick = world::care::MoveLater {} },
        { .text = "«А если я перееду к тебе?»", .pick = world::care::MoveYes {} },
    }, { .text = "«А если я перееду к тебе?»", .dodges = 2 });
    if (std::holds_alternative<world::care::MoveLater>(move)) {
        // world::care::MoveLater raised Moment::PAPIK_TOLD_NIKA_LETS_SEE → 05_one_shirt/Nika.cpp: «только не говори опять «посмотрим»»
        co_await papik(Say { .text = "Посмотрим.", .at = Point { 0.6f, 0.125f }, .width = 0.575f, .tailAt = Point { 0.6125f, 0.2875f } });   // on the window over his head, off his face: beside it the short frame made it a letter column (NARROW)
        co_await narrate("Она отключается первой.", Point { 0.5f, 0.92f }, 0.9f);   // wide on the desk edge: the narrow one broke «отключа-ется» and lay on his arm (w31 c p116)   // one line along the bottom: in the short frame (she read his message) the narrow box ran up onto «Посмотрим.» in English and off the bottom; bottom-left on his sleeve, off his hands (w13 c)
        co_return check;
    }
    co_await papik(Say { .text = "А если я перееду к тебе?", .at = Point { 0.825f, 0.175f }, .width = 0.45f, .tailAt = Point { 0.6625f, 0.375f } });
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::care::nika_call_laugh, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    co_await nika(Say { .text = "ха. ты сейчас серьёзно? или после двух часов ни о чём?", .at = Point { 0.18f, 0.275f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.5f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::care::laptop_night_tee, .focus = { 0.58f, 0.4f }, .ignoreValidationErrors = true });   // the frame over three pages: checked by the author (2026-11-30)
    co_await papik(Say { .text = "Херовая идея. Куда я, с котом, с Куней, с этим всем. Ломаю себя об колено.", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.3f }, .width = 0.4f, .tailAt = Point { 0.5f, 0.45f } });
    co_await narrate("Она отключается первой. Не сказав «да». Но и «нет» тоже.", Point { 0.26f, 0.88f }, 0.44f);
    co_return check;
}

}   // namespace story

KN_SANDBOX(ch5_nika) {
    story::Ledger L;
    L.notes.add(story::Note::NIKA_SAVELIEV);
    AOptional<story::world::care::Cover> cover;
    co_await story::ch5Nika(L, story::world::wedding::Result {},
                            story::world::interlude3::Result { .readNika = story::world::interlude3::NikaRead {} }, cover);
}

// a warm Nika (papikBondToNika ≥ nikaWatch): «го видосы как-нибудь посмотрим», «приезжай как-нибудь»
KN_SANDBOX(ch5_nika_warm) {
    story::Ledger L;
    L.notes.add(story::Note::NIKA_SAVELIEV);
    L.bonds.papikBondToNika = story::Thresholds::nikaWatch;
    AOptional<story::world::care::Cover> cover;
    co_await story::ch5Nika(L, story::world::wedding::Result {},
                            story::world::interlude3::Result { .readNika = story::world::interlude3::NikaRead {} }, cover);
}
