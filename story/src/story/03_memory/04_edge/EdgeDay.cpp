// E.1 «Хорошее утро», E.3 «Свидание, часть 1», E.6 «Свидание, часть 2» (docs/art/03_memory/04_edge.md): Papik's good day,
// manga, IRL ONLY (author's rule: Kuni is in the loop and does not see him, so no mansion and no workshop here). Nika
// lives in Moscow: her best day is a walk through his city on a video call, they do not meet. Yara's day is the longest,
// in person, in her own outfit for the chapter (the black sports top, author 2026-12-01): the helmet flea market, «мне
// жарко», Irina's call («щас отмажу.» / «брат занят.»), the napkins, his height on the door of Valera's box. Mei promises to fly in
// «next month» (the hook for her project in chapter 8). The girl of his route (Nika / Yara / Mei) writes first. He looks into the chat with Kuni:
// «прочитано 08:40» (she read it at once: her log in E.9 says so), silence, and he decides «занята, наверное». His side is
// cut between her loops: the player sees both, the characters only their own (15:09: his erased draft beside her log).
#include "Edge.h"
#include "story/03_memory/04_edge/Images.h"
#include "story/00_prologue/Images.h"

using namespace kn;
namespace sc = story::screens::edge;

namespace story {

namespace {

/// E.3 Yara, page 1: the flea market, the heat, the zipper. The reveal waits for the page turn.
Scene<> yaraFlea(const Ledger& L) {
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::edge::yara_flea, .focus = { 0.5f, 0.4f } });
    KN_RECALLS(L, Moment::PAPIK_TOLD_YARA_HE_IS_A_CODER, "«ты ж кодер»: after «Ты правильно сделала» he told her at her table (Workshop.cpp aboutHim); her day needs that answer (Edge.h routeOf)");
    co_await yara(Say { .text = "держи. ты ж кодер, у тебя руки для красоты.", .at = Point { 0.2f, 0.14f }, .width = 0.3f, .tailAt = Point { 0.44f, 0.24f } });
    co_await papik(Say { .text = "…не тяжело", .at = Point { 0.2f, 0.55f }, .width = 0.2f, .tailAt = Point { 0.62f, 0.32f } });
    panel({ .rect = { 0, 0.4f, 1, 0.28f }, .bg = img::edge::yara_hot, .focus = { 0.5f, 0.4f } });
    co_await yara(Say { .text = "ой, чёт жарко.", .at = Point { 0.18f, 0.25f }, .width = 0.2f, .tailAt = Point { 0.4f, 0.35f } });
    panel({ .rect = { 0, 0.68f, 1, 0.32f }, .bg = img::edge::yara_unzip, .focus = { 0.5f, 0.5f } });
    co_await sfx("вжж", Point { 0.78f, 0.5f });
}

/// E.3 Yara, page 2: the reveal on the turn, his «…пресс.», the boxes slide off and land.
Scene<> yaraReveal() {
    page();
    panel({ .rect = { 0.45f, 0, 0.55f, 0.65f }, .bg = img::edge::yara_reveal, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });   // what he sees: no words
    panel({ .rect = { 0, 0, 0.45f, 0.325f }, .bg = img::edge::papik_red, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "…пресс.", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.15f }, .tailAt = Point { 0.4f, 0.32f } });
    panel({ .rect = { 0, 0.325f, 0.45f, 0.325f }, .bg = img::edge::boxes_slip, .focus = { 0.5f, 0.45f } });   // his fingers go slack: the boxes land with the sound
    sound("clicker_down");
    co_await sfx("бам", Point { 0.42f, 0.72f });
    panel({ .rect = { 0, 0.65f, 1, 0.35f }, .bg = img::edge::boxes_fallen, .focus = { 0.5f, 0.45f } });
    co_await yara(Say { .text = "чё завис? это топ, а не стриптиз.", .at = Point { 0.475f, 0.2f }, .width = 0.22f, .tailAt = Point { 0.325f, 0.2625f } });
    // the gym seed (TASK_side_cast_expansion.md, decision 6; paid off in «Абонемент»): on the empty floor between them, under her line
    co_await yara(Say { .text = "пресс — из качалки. пошли со мной.", .at = Point { 0.46f, 0.8f }, .join = true, .width = 0.28f, .tailAt = Point { 0.475f, 0.2f } });
}

/// E.3 Yara, page 3: Irina asks him where Yara is (Saturday: the workshop) and calls, Yara takes the phone, the wink: «щас отмажу.»
/// announces the cover-up to him and to the reader.
Scene<> yaraCall() {
    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.35f }, .bg = img::edge::phone_street, .focus = { 0.48f, 0.36f }, .zoom = 2.6f });   // «ты не знаешь, где Яра?» must be read: at 1.9 it was too small
    screen(sc::phone("11:12", { { "Ирина", "ты не знаешь, где Яра?" }, { "Ирина", "видеозвонок" } }));   // why she calls: Yara skipped the workshop (author 2026-12-02)
    sound("buzz");
    co_await sfx("бжжж", Point { 0.8f, 0.86f });
    panel({ .rect = { 0, 0, 0.5f, 0.35f }, .bg = img::edge::yara_snatch, .focus = { 0.4f, 0.4f }, .zoom = 1.3f });
    co_await yara(Say { .text = "дай.", .at = Point { 0.42f, 0.1f }, .tailAt = Point { 0.28f, 0.2f } });
    panel({ .rect = { 0, 0.35f, 1, 0.65f }, .bg = img::edge::yara_wink, .focus = { 0.5f, 0.45f } });
    co_await yara(Say { .text = "щас отмажу.", .kind = BubbleKind::WHISPER, .at = Point { 0.15f, 0.12f }, .width = 0.2f, .tailAt = Point { 0.33f, 0.25f } });
}

/// E.3 Yara, page 4: on the turn she pulls him into the selfie and covers for him: «брат занят.» (no moan, author
/// 2026-12-02); the frame says with whom. Irina's face; next page they laugh together like friends. The answer to «ты не знаешь, где Яра?»: with him. The
/// chat with Kuni is the caller's panel, the bottom half of that page.
Scene<> yaraCover() {
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::edge::yara_cheek, .focus = { 0.5f, 0.4f } });
    co_await yara(Say { .text = "привет, ир. брат занят.", .at = Point { 0.43f, 0.1f }, .width = 0.2f, .tailAt = Point { 0.56f, 0.28f } });   // on the sky between the phone and her bun: on the right its tail crossed his face
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::edge::irina_shock, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });   // her face says it
    page();   // the prank and its aftermath on two pages: on one the page was crowded (author 2026-12-02)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::edge::yara_far, .focus = { 0.5f, 0.45f } });
    co_await yara(Say { .text = "теперь она думает, что мы встречаемся.", .at = Point { 0.475f, 0.825f }, .width = 0.26f, .tailAt = Point { 0.375f, 0.5f } });   // left of her, on the market: between the two it was a tall column on them
}

/// E.6 Yara, page 5: they draw each other on napkins (what they have in common).
Scene<> yaraNapkins() {
    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::edge::shawarma_napkins, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "рисуешь меня. я — тебя.", .at = Point { 0.475f, 0.225f }, .width = 0.22f, .tailAt = Point { 0.3375f, 0.3125f } });
    panel({ .rect = { 0.5f, 0.36f, 0.5f, 0.26f }, .bg = img::edge::yara_draws, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });
    panel({ .rect = { 0, 0.36f, 0.5f, 0.26f }, .bg = img::edge::papik_draws, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });
    panel({ .rect = { 0.4f, 0.62f, 0.6f, 0.38f }, .bg = img::edge::napkins_close, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "пузо-то чё так старательно?", .at = Point { 0.5f, 0.1f }, .width = 0.25f, .tailAt = Point { 0.95f, -0.05f } });
    co_await papik(Say { .text = "…анатомия.", .at = Point { 0.15f, 0.85f }, .width = 0.375f, .tailAt = Point { 0.05f, 1.05f } });
    panel({ .rect = { 0, 0.62f, 0.4f, 0.38f }, .bg = img::edge::napkin_pocket, .focus = { 0.35f, 0.45f }, .ignoreValidationErrors = true });   // she keeps his
}

/// E.6 Yara, page 6: Valera's box for rent (the tab from its notice is in her pocket since 02_world/05_second_week/Workshop.cpp, she rents it
/// in ch7/Workshop.cpp), «стой ровно», the marker over his head: the first thing of hers on that door is his stripe.
Scene<> yaraGarage() {
    page();
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::edge::garage_wide, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });   // a new place: seen whole, the notice says whose (author: no bubble)
    panel({ .rect = { 0.45f, 0.34f, 0.55f, 0.36f }, .bg = img::edge::garage_push, .focus = { 0.5f, 0.45f } });
    co_await yara(Say { .text = "стой ровно.", .at = Point { 0.17f, 0.1f }, .width = 0.3f, .tailAt = Point { 0.33f, 0.22f } });
    panel({ .rect = { 0, 0.34f, 0.45f, 0.36f }, .bg = img::edge::garage_mark, .focus = { 0.58f, 0.42f }, .zoom = 1.3f, .ignoreValidationErrors = true });   // close: no words
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::edge::garage_stripe, .focus = { 0.48f, 0.3f }, .zoom = 1.2f });   // the stripe over his head in the frame
    co_await yara(Say { .text = "твоя полоска.", .at = Point { 0.2f, 0.22f }, .width = 0.2f, .tailAt = Point { 0.4f, 0.38f } });   // on the left doors: she stands left of him, the stripe over his head stays free
    co_await yara(Say { .text = "маркер по металлу. не сотрёшь.", .at = Point { 0.17f, 0.7f }, .join = true, .width = 0.26f, .tailAt = Point { 0.2f, 0.22f } });
}

/// E.3 Nika, page 1: the yard, «мне жарко», the camera on the ceiling, he looks away anyway.
Scene<> nikaHot() {
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::edge::walk_call_nika, .focus = { 0.5f, 0.4f } });
    // co_await narrate("Он показывает Нике свой двор.", Point { 0.85f, 0.175f });
    co_await nika(Say { .text = "это что, ваш главный небоскрёб? пять этажей?", .at = Point { 0.17f, 0.275f }, .width = 0.24f, .tailAt = Point { 0.325f, 0.35f } });   // left of his face, from the phone
    co_await papik(Say { .text = "девять. не позорь меня перед городом.", .at = Point { 0.16f, 0.775f }, .join = true, .width = 0.26f, .tailAt = Point { 0.1875f, 0.3625f } });
    panel({ .rect = { 0.5f, 0.4f, 0.5f, 0.3f }, .bg = img::edge::nika_hot_screen, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "всё, мне жарко.", .at = Point { 0.2f, 0.12f }, .tailAt = Point { 0.38f, 0.3f } });
    panel({ .rect = { 0, 0.4f, 0.5f, 0.3f }, .bg = img::edge::nika_ceiling, .focus = { 0.4169f, 0.5f } });
    co_await nika(Say { .text = "не смотри.", .at = Point { 0.225f, 0.175f }, .width = 0.425f, .tailAt = Point { 0.45f, 0.2875f } });
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::edge::papik_look_away, .focus = { 0.5f, 0.398f } });
    co_await papik(Say { .text = "я и не смотрю!", .kind = BubbleKind::SHOUT, .at = Point { 0.225f, 0.275f }, .tailAt = Point { 0.5f, 0.2875f } });
}

/// E.3 Nika, page 2: on the turn the hoodie hangs on the lamp (the bra strap says the rest), she is back, he walks into
/// a pole. The chat with Kuni is the caller's panel, bottom left.
Scene<> nikaLamp() {
    page();
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::edge::nika_lamp, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "…лампа одета.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.8f }, .tailAt = Point { 0.1f, 1.05f } });
    panel({ .rect = { 0.5f, 0.38f, 0.5f, 0.3f }, .bg = img::edge::nika_back, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "вот. лучше.", .at = Point { 0.2f, 0.12f }, .tailAt = Point { 0.38f, 0.3f } });
    panel({ .rect = { 0, 0.38f, 0.5f, 0.3f }, .bg = img::edge::pole_bonk, .focus = { 0.5f, 0.4f } });
    sound("clicker_down");
    co_await sfx("бум", Point { 0.74f, 0.1f });   // over the top border, off his cheek and ear (w2d, both readers)
    panel({ .rect = { 0.45f, 0.68f, 0.55f, 0.32f }, .bg = img::edge::pole_after, .focus = { 0.5f, 0.4f } });   // the phone's back to us: her laugh comes out of it
    co_await nika(Say { .text = "смотри под ноги, гид.", .at = Point { 0.8f, 0.15f }, .width = 0.26f, .tailAt = Point { 0.62f, 0.62f } });
}

/// E.6 Nika, page 3: the camera passes a lingerie window.
Scene<> nikaWindow() {
    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::edge::vitrina_walk, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });   // what her camera sees
    panel({ .rect = { 0.5f, 0.36f, 0.5f, 0.32f }, .bg = img::edge::vitrina_screen, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "о. зайдём?", .at = Point { 0.2f, 0.12f }, .tailAt = Point { 0.38f, 0.3f } });
    panel({ .rect = { 0, 0.36f, 0.5f, 0.32f }, .bg = img::edge::papik_swing, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "зачем?!", .kind = BubbleKind::SHOUT, .at = Point { 0.375f, 1 }, .width = 0.56f, .tailAt = Point { 0.7125f, 0.525f } });
    panel({ .rect = { 0, 0.68f, 1, 0.32f }, .bg = img::edge::nika_chin, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "чёрное мне бы пошло.", .at = Point { 0.175f, 0.7f }, .width = 0.2f, .tailAt = Point { 0.3625f, 0.4875f } });
}

/// E.6 Nika, page 4: he leads her away from the window; she teases him about sizes and offers to whisper it.
Scene<> nikaSize(Ledger& L) {
    page();
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::edge::papik_walk_off, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "никуда мы не заходим.", .at = Point { 0.82f, 0.2f }, .width = 0.24f, .tailAt = Point { 0.62f, 0.28f } });
    panel({ .rect = { 0.5f, 0.34f, 0.5f, 0.33f }, .bg = img::edge::nika_tease, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "а чего так?", .at = Point { 0.2f, 0.1f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.25f } });
    co_await nika(Say { .text = "боишься, размер спросят?", .at = Point { 0.2f, 0.78f }, .join = true, .width = 0.425f, .tailAt = Point { 0.22f, 0.08f } });
    panel({ .rect = { 0, 0.34f, 0.5f, 0.33f }, .bg = img::edge::papik_size, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "я и размера-то не знаю!", .kind = BubbleKind::SHOUT, .at = Point { 0.375f, 0.875f }, .width = 0.62f, .tailAt = Point { 0.45f, 0.5f } });
    panel({ .rect = { 0, 0.67f, 1, 0.33f }, .bg = img::edge::nika_secret, .focus = { 0.5f, 0.45f } });
    L.apply(memory::edge::NikaSizeOffer {});   // → MoscowVisit.cpp metroFlirt: «а кто мне размер на ушко обещал?»
    co_await nika(Say { .text = "могу сказать.", .at = Point { 0.175f, 0.525f }, .width = 0.22f, .tailAt = Point { 0.3875f, 0.45f } });
    co_await nika(Say { .text = "на ушко.", .kind = BubbleKind::WHISPER, .at = Point { 0.175f, 0.875f }, .join = true, .tailAt = Point { 0.175f, 0.4375f } });
}

/// E.6 Nika, page 5: she leans to the camera with her lips pursed, the call freezes on it; he believes it and kisses the
/// phone in the middle of the street; the call comes back.
Scene<> nikaFrozen() {
    page();
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::edge::nika_lean, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "ну-ка ближе.", .kind = BubbleKind::WHISPER, .at = Point { 0.15f, 0.2f }, .tailAt = Point { 0.33f, 0.35f } });
    panel({ .rect = { 0.5f, 0.34f, 0.5f, 0.3f }, .bg = img::edge::nika_frozen, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "…зависла?", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.85f }, .tailAt = Point { 0.1f, 1.05f } });
    panel({ .rect = { 0, 0.34f, 0.5f, 0.3f }, .bg = img::edge::papik_kiss, .focus = { 0.5f, 0.4f }, .ignoreValidationErrors = true });   // he leans in anyway
    panel({ .rect = { 0, 0.64f, 1, 0.36f }, .bg = img::edge::nika_normal, .focus = { 0.5f, 0.45f } });
    co_await nika(Say { .text = "я вообще-то пошутила.", .at = Point { 0.84f, 0.15f }, .width = 0.26f, .tailAt = Point { 0.68f, 0.3f } });
    co_await papik(Say { .text = "я вообще-то тоже.", .at = Point { 0.15f, 0.8f }, .width = 0.26f, .tailAt = Point { 0.1f, 1.05f } });
}

/// E.3 Mei, page 1: the call; she shows him the jacket she sewed for him and tries it on herself.
Scene<> meiGift() {
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::edge::papik_bed_call, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "ну, показывай.", .at = Point { 0.2f, 0.2f }, .tailAt = Point { 0.38f, 0.3f } });
    panel({ .rect = { 0, 0.3f, 1, 0.42f }, .bg = img::edge::mei_jacket_show, .focus = { 0.5f, 0.45f } });   // her whole, as he sees her
    co_await mei(Say { .text = "это тебе.", .at = Point { 0.85f, 0.15f }, .tailAt = Point { 0.65f, 0.25f } });
    co_await mei(Say { .text = "сама сшила.", .at = Point { 0.85f, 0.4f }, .join = true, .tailAt = Point { 0.85f, 0.15f } });
    panel({ .rect = { 0.5f, 0.72f, 0.5f, 0.28f }, .bg = img::edge::papik_me, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "мне?..", .at = Point { 0.2f, 0.2f }, .tailAt = Point { 0.38f, 0.3f } });
    panel({ .rect = { 0, 0.72f, 0.5f, 0.28f }, .bg = img::edge::mei_tryon, .focus = { 0.5f, 0.45f } });
    co_await mei(Say { .text = "примерю.", .at = Point { 0.82f, 0.1f }, .tailAt = Point { 0.6f, 0.25f } });
}

/// E.3 Mei, page 2: «пока пахнет мной», he does not cope, she sees it. The chat with Kuni is the caller's bottom row.
Scene<> meiSmell() {
    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::edge::mei_shoulder, .focus = { 0.5f, 0.45f } });
    co_await mei(Say { .text = "пока пахнет мной.", .kind = BubbleKind::WHISPER, .at = Point { 0.2f, 0.12f }, .width = 0.3f, .tailAt = Point { 0.35f, 0.3f } });
    panel({ .rect = { 0.5f, 0.4f, 0.5f, 0.3f }, .bg = img::edge::papik_pillow, .focus = { 0.5f, 0.4f }, .ignoreValidationErrors = true });   // he did not cope
    panel({ .rect = { 0, 0.4f, 0.5f, 0.3f }, .bg = img::edge::mei_tease, .focus = { 0.5f, 0.45f } });
    co_await mei(Say { .text = "ты покраснел.", .at = Point { 0.2f, 0.12f }, .tailAt = Point { 0.38f, 0.3f } });
}

/// E.6 Mei, page 3: the staring contest; she wins with a whisper. The eye strips are crops of the close-ups below them.
Scene<> meiStare() {
    page();
    panel({ .rect = { 0, 0, 1, 0.32f }, .bg = img::edge::mei_rules, .focus = { 0.5f, 0.45f } });
    co_await mei(Say { .text = "гляделки.", .at = Point { 0.85f, 0.12f }, .tailAt = Point { 0.65f, 0.3f } });
    co_await mei(Say { .text = "проиграешь — желание.", .at = Point { 0.15f, 0.25f }, .join = true, .width = 0.26f, .tailAt = Point { 0.85f, 0.12f } });
    panel({ .rect = { 0.5f, 0.32f, 0.5f, 0.14f }, .bg = img::edge::mei_close, .focus = { 0.5f, 0.4f }, .zoom = 2.2f, .ignoreValidationErrors = true });
    panel({ .rect = { 0, 0.32f, 0.5f, 0.14f }, .bg = img::edge::papik_stare, .focus = { 0.5f, 0.3f }, .zoom = 2.2f, .ignoreValidationErrors = true });
    panel({ .rect = { 0.5f, 0.46f, 0.5f, 0.27f }, .bg = img::edge::mei_close, .focus = { 0.5f, 0.45f } });
    co_await mei(Say { .text = "ты красивый.", .kind = BubbleKind::WHISPER, .at = Point { 0.2f, 0.12f }, .tailAt = Point { 0.38f, 0.3f } });
    panel({ .rect = { 0, 0.46f, 0.5f, 0.27f }, .bg = img::edge::papik_blink, .focus = { 0.5f, 0.4f }, .ignoreValidationErrors = true });   // he blinked
    panel({ .rect = { 0, 0.73f, 1, 0.27f }, .bg = img::edge::mei_win, .focus = { 0.5f, 0.45f } });
    co_await mei(Say { .text = "моргнул!", .at = Point { 0.15f, 0.2f }, .tailAt = Point { 0.33f, 0.35f } });
    co_await mei(Say { .text = "с тебя желание.", .at = Point { 0.14f, 0.7f }, .join = true, .tailAt = Point { 0.15f, 0.2f } });
}

/// E.6 Mei, page 4: the wish: when she flies over, she takes his measurements. All of them.
Scene<> meiWish() {
    page();
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::edge::mei_wish, .focus = { 0.5f, 0.45f } });
    co_await mei(Say { .text = "желание:", .at = Point { 0.85f, 0.12f }, .tailAt = Point { 0.65f, 0.3f } });
    co_await mei(Say { .text = "когда прилечу — сниму с тебя мерки.", .at = Point { 0.17f, 0.3f }, .join = true, .width = 0.32f, .tailAt = Point { 0.85f, 0.12f } });
    panel({ .rect = { 0.5f, 0.34f, 0.5f, 0.33f }, .bg = img::edge::papik_gulp, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "к-какие мерки?", .at = Point { 0.225f, 0.075f }, .tailAt = Point { 0.4625f, 0.25f } });
    panel({ .rect = { 0, 0.34f, 0.5f, 0.33f }, .bg = img::edge::mei_wink, .focus = { 0.5f, 0.45f } });
    co_await mei(Say { .text = "все.", .kind = BubbleKind::WHISPER, .at = Point { 0.2f, 0.12f }, .tailAt = Point { 0.38f, 0.3f } });
    panel({ .rect = { 0, 0.67f, 1, 0.33f }, .bg = img::edge::papik_fall, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });   // he did not cope again, happily
}

/// E.3 alone, page 1: nobody wrote first, and he goes out anyway: the yard, the sun, a coffee from the kiosk. Not a
/// sad day: for once he went out by himself and it was okay (owner 2026-12-06).
Scene<> aloneOut() {
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::edge::alone_out, .focus = { 0.5f, 0.4f } });
    // his thought in the sky over him first, then the door he left shuts behind him (left and lower: read after)
    co_await papik(Say { .text = "когда я последний раз просто так выходил?", .kind = BubbleKind::THOUGHT, .at = Point { 0.86f, 0.2f }, .width = 0.24f, .tailAt = Point { 0.74f, 0.3f } });
    sound("door_close");
    co_await sfx("хлоп", Point { 0.4f, 0.55f });   // at the door swinging shut
    panel({ .rect = { 0, 0.42f, 1, 0.28f }, .bg = img::edge::alone_coffee, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "…а вкусный.", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.25f }, .width = 0.26f, .tailAt = Point { 0.35f, 0.35f } });
}

/// E.6 alone, page 2: the birch alley with the cup, the leaves falling: his good day needs nobody to say it.
Scene<> aloneBirches() {
    page();
    panel({ .rect = { 0, 0, 1, 0.62f }, .bg = img::edge::alone_birches, .focus = { 0.5f, 0.45f } });
    co_await sfx("шшш", Point { 0.8f, 0.15f });   // the leaves overhead
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::edge::alone_birches, .focus = { 0.68f, 0.42f }, .zoom = 1.8f });   // close on his face turned up to the leaves
    co_await papik(Say { .text = "…хорошо.", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.3f }, .width = 0.24f, .tailAt = Point { 0.45f, 0.35f } });
}

}   // namespace

/// The street day's music: Yara's and Nika's (the live call) are their own, the others' is the calm one.
static const char* dayTheme(memory::edge::Route route) {
    switch (route) {
        case memory::edge::Route::YARA: return "yara";
        case memory::edge::Route::NIKA: return "nika_call";
        case memory::edge::Route::MEI:
        case memory::edge::Route::ALONE: break;
    }
    return "daily";
}

Scene<> edgeMorning(memory::edge::Route route, bool sister) {
    pov(Pov::PAPIK);
    music("daily");
    page(Transition::FADE);   // time passes (w14: through the black)
    // closer on the phone: «прочитано 08:40», the finale rests on it, was too small to read (reader review w2 F)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::edge::phone_bed, .focus = { 0.318f, 0.4113f }, .zoom = 2.1f });
    screen(sc::phone("08:40", sc::kuniChat())); screenArea({ 0.3178f, 0.2082f, 0.157f, 0.49f });
    // co_await narrate("Утро. Квартира. Выспался. Первый раз за неделю.", Point { 0.8518f, 0.1989f });
    sound("buzz");
    co_await papik(Say { .text = "О, прочитала. Щас ответит.", .at = Point { 0.225f, 0.725f }, .tailAt = Point { 0.3125f, 0.55f } });   // his hand, his POV: the tail to his fingers on the phone: off the bottom it led to nobody (w20 d, both readers)

    // Irina's night messages, a panel of their own, then a page with him flicking them away and the girl's: about herself,
    // unanswered (in chapter 10 she comes: «ты на сообщения не отвечаешь»). Her own trouble had to show before the night she
    // quits in chapter 11 (the author, 2026-12-03: one panel for hers and the girl's was too crammed)
    Rect girl { 0, 0.5f, 1, 0.5f };
    if (sister) {
        const std::vector<kn::Notification> night { { .from = "Ирина", .text = "опять отчёт до ночи", .time = "01:58" },
                                                    { .from = "Ирина", .text = "а ты когда понял, что хочешь кодить, а не вот это всё?", .time = "02:03" },
                                                    { .from = "Ирина", .text = "ладно, забей", .time = "02:20" } };
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::edge::phone_bed, .focus = { 0.46f, 0.42f }, .zoom = 1.9f });
        screen(sc::phone("08:41", night));
        co_await papik(Say { .text = "кажется, старшую нужно поддержать.", .kind = BubbleKind::THOUGHT, .at = Point { 0.81f, 0.62f }, .width = 0.3f, .tailAt = Point { 0.66f, 0.84f } });
        page();
        // the flick up, the motion lines say it; the girl's message comes in under it
        panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::edge::phone_bed_swipe, .focus = { 0.42f, 0.45f }, .zoom = 1.3f, .ignoreValidationErrors = true });
        screen(sc::phone("08:41", { night.back() }));
        girl = { 0, 0.42f, 1, 0.58f };
    }
    panel({ .rect = girl, .bg = img::edge::phone_bed, .focus = { 0.46f, 0.42f }, .zoom = 1.9f });   // close on the glass: at 1.2 her two messages were too small to read (w24 d)
    switch (route) {
        case memory::edge::Route::NIKA:
            screen(sc::phone("08:52", { { "nika", "ты сегодня свободен?" }, { "nika", "покажи мне свой город. я ни разу не была" } }));
            co_await narrate("Ника пишет первой.", Point { 0.8782f, 0.0932f });
            break;
        case memory::edge::Route::YARA:
            // changed "поехали на барахолку за шлемами. донесёшь" to "го погуляем". "донесёшь" too abusive/might have been interpreted as a red flag/friendzone-ish move
            screen(sc::phone("08:52", { { "Яра", "го погуляем" } }));
            co_await narrate("Яра пишет первой. Она никогда никого не зовёт.", Point { 0.8699f, 0.1725f });
            break;
        case memory::edge::Route::MEI:
            screen(sc::phone("08:52", { { "Мэй", "голосовое · 0:07" } }));
            co_await narrate("Мэй присылает голосовое. По-русски, с её мягким «р»: «у меня для тебя сюрприз)».", Point { 0.8496f, 0.2254f });
            break;
        case memory::edge::Route::ALONE:
            // nobody writes first: only the weather, and that is reason enough («о, кайф» below)
            screen(sc::phone("08:52", { { "Погода", "весь день +17 и солнце" } }));
            break;
    }
    co_await papik(Say { .text = "о, кайф", .kind = BubbleKind::THOUGHT, .at = Point { 0.81f, 0.62f }, .width = 0.3f, .tailAt = Point { 0.66f, 0.84f } });   // the trail to his hand: at the frame edge its dot hung in the page margin (w20 d)   // bottom left, after the message, a short trail out; to the frame edge, not the page margin (layout pass 3); lower and left, off the wrist of the hand with the phone (w17 d); right of his fingers on the monitors: low left it lay on his palm (w27 d + w28 d p. 42), up left on the phone clock
}

Scene<> edgeDate1(const Ledger& L, memory::edge::Route route) {
    pov(Pov::PAPIK);
    music(dayTheme(route));   // each girl's day is hers
    page();
    Rect phone { 0, 0.55f, 1, 0.45f };   // the chat with Kuni at 11:20
    auto phoneArt = img::edge::phone_thumb;   // out in the street
    Rect glass { 0.405f, 0.2329f, 0.161f, 0.3291f };   // the screen on phoneArt
    Point thought { 0.2f, 0.84f };   // «занята, наверное»: under the chat, off «прочитано 08:40»
    switch (route) {
        case memory::edge::Route::NIKA:
            co_await nikaHot();
            co_await nikaLamp();
            phone = { 0, 0.68f, 0.45f, 0.32f };   // under the pole: he checks Kuni's chat
            break;
        case memory::edge::Route::YARA:
            co_await yaraFlea(L);
            co_await yaraReveal();
            co_await yaraCall();
            co_await yaraCover();
            phone = { 0, 0.5f, 1, 0.5f };   // under her laugh: he looks at the phone after the call
            break;
        case memory::edge::Route::MEI:
            co_await meiGift();
            co_await meiSmell();
            phone = { 0, 0.7f, 1, 0.3f };   // under her «ты покраснел»: he checks Kuni's chat
            phoneArt = img::edge::phone_bed;   // he is at home on his bed
            glass = { 0.3148f, 0.2591f, 0.161f, 0.3842f };
            thought = { 0.1f, 0.6f };   // left of the phone
            break;
        case memory::edge::Route::ALONE:
            co_await aloneOut();
            phone = { 0, 0.7f, 1, 0.3f };   // under the coffee: he checks Kuni's chat
            break;
    }
    // «прочитано 08:40» under his thumb (at home: the phone in his hand on the bed): he saw that she read it, and decided for her
    panel({ .rect = phone, .bg = phoneArt, .focus = { 0.5f, 0.46f }, .zoom = 1.5f });
    screen(sc::phone("11:20", sc::kuniChat())); screenArea({ 0.405f, 0.2329f, 0.161f, 0.3291f });
    // the screen says «Kuni~ доброй ночи ❤ · вы доброе · прочитано 08:40»: the caption «Чат с Куней…» only repeated it
    co_await papik(Say { .text = "занята, наверное", .kind = BubbleKind::THOUGHT, .at = thought, .width = 0.18f, .tailAt = Point { thought.x + 0.05f, 0.97f } });   // the trail to his hand: at the frame edge its dot hung in the page margin (w20 d)   // to the frame edge: at 1.05 the dots hung under the page (layout pass 3)
}

Scene<> edgeDate2(Ledger& L, memory::edge::Route route) {
    pov(Pov::PAPIK);
    music(dayTheme(route));
    switch (route) {
        case memory::edge::Route::NIKA:
            co_await nikaWindow();
            co_await nikaSize(L);
            co_await nikaFrozen();
            break;
        case memory::edge::Route::YARA:
            co_await yaraNapkins();
            co_await yaraGarage();
            break;
        case memory::edge::Route::MEI:
            co_await meiStare();
            co_await meiWish();
            break;
        case memory::edge::Route::ALONE:
            co_await aloneBirches();
            break;
    }
    page();
    const auto street = [&] {
        switch (route) {
            case memory::edge::Route::NIKA: return img::edge::date_nika_street;
            case memory::edge::Route::YARA: return img::edge::walk_home_yara;
            case memory::edge::Route::MEI: return img::edge::date_mei_arrivals;
            case memory::edge::Route::ALONE: return img::edge::alone_bench;
        }
        return img::edge::date_nika_street;
    }();
    // the happiest frame of his story, then the message, then Kuni's chat: typed, erased
    // Mei's and Yara's days have no caption over the street: the message on the next panel says it, so the frame is
    // lower (author 2026-12-01)
    const bool captioned = route == memory::edge::Route::NIKA;
    const float top = captioned ? 0.4f : 0.3f;
    const float row = (1 - top) / 2;
    panel({ .rect = { 0, 0, 1, top }, .bg = street, .focus = { 0.5f, 0.4f }, .ignoreValidationErrors = !captioned });
    switch (route) {
        case memory::edge::Route::NIKA: co_await narrate("Ника кладёт трубку первой: у неё пара. Пишет следом.", Point { 0.85f, 0.3f }); break;
        // between the two of them, off his face: in the corner it covered it (layout pass 1)
        // layout pass 2: top left over the blocks, above her waving hand: in the middle it sat on the art's face mark
        case memory::edge::Route::YARA: break;   // the garage page said it all: the street alone
        case memory::edge::Route::MEI: break;   // «Мэй пишет, что прилетит…» repeated her message below (author 2026-12-01)
        case memory::edge::Route::ALONE: break;   // his smile at his own photo says it
    }
    // closer, on the top of the screen where her message is: at 1.8 it was too small to read (reader review full-w5-E)
    panel({ .rect = { 0.5f, top, 0.5f, row }, .bg = img::edge::phone_street, .focus = { 0.49f, 0.33f }, .zoom = 3.4f });   // 3.4: at 2.5 still too small (w24 d)
    switch (route) {
        case memory::edge::Route::NIKA: screen(sc::phone("15:05", { { "nika", "спасибо за прогулку. я как будто правда там была" } })); break;
        case memory::edge::Route::YARA: screen(sc::phone("15:05", { { "Яра", "руки у тебя не для красоты" } })); break;
        case memory::edge::Route::MEI: screen(sc::phone("15:05", { { "Мэй", "в следующем месяце прилечу к тебе. если с одной штукой всё получится)" } })); break;
        case memory::edge::Route::ALONE: screen(sc::phone("15:05", sc::kuniChat())); break;   // nobody wrote: he opens hers to share the day
    }
    // the draft is in the input line at the bottom of the screen: the close-up is on it
    panel({ .rect = { 0, top, 0.5f, row }, .bg = img::edge::phone_street, .focus = { 0.4744f, 0.6554f }, .zoom = 3.2689f * 0.3f / row });
    screen(sc::draft("15:09", "кунь, прикинь"));
    // the time said: the close-up crops the clock, and «В ту же минуту» below was measured against Mei's 15:05 (full-w7-E)
    // 15:09 split in two: he erases the draft (right, read first), and at that minute her log says it at home (left).
    // The monitor on the right was read before the erase (reader review w1 F), so the gesture fell apart
    panel({ .rect = { 0.5f, top + row, 0.5f, row }, .bg = img::edge::phone_street, .focus = { captioned ? 0.5964f : 0.57f, 0.4973f }, .zoom = 1.9926f });   // the phone further left: the clouds on the right hid his «доброе» and «прочитано 08:40» (w34 d)
    screen(sc::draft("15:09", "⌫")); screenArea({ 0.4138f, 0.2177f, 0.151f, 0.485f });
    const bool alone = route == memory::edge::Route::ALONE;
    co_await papik(Say { .text = alone ? "с утра молчит. не буду дёргать." : "неудобно как-то. про другую.", .kind = BubbleKind::THOUGHT, .at = Point { 0.77f, 0.28f }, .width = 0.42f, .tailAt = Point { 0.9f, 0.55f } });   // layout pass 1: at 0.15 it ran over the seam; the trail down to his fingers on the right, inside the frame: on its edge the dot hung in the page margin (w20 d)
    co_await papik(Say { .text = "вечером расскажу", .kind = BubbleKind::THOUGHT, .at = Point { 0.7f, 0.8f }, .join = true, .width = 0.42f, .noTail = true });   // one chain with the cloud above, one trail: in English the two touched like a misjoin (w17 d)
    panel({ .rect = { 0, top + row, 0.5f, row }, .bg = img::prologue::monitor, .focus = { 0.5f, 0.42f } });
    screen(sc::terminal({ "15:09  позови меня" }, 6)); screenArea({ 0.2f, 0.134f, 0.6f, 0.569f });
    screenArea({ 0.2f, 0.134f, 0.6f, 0.569f });   // the monitor is wider than the half panel: the line stays in the visible part
    co_await narrate("Тем временем дома.", Point { 0.32f, 0.84f }, 0.56f);   // layout pass 1: it ran out of the page bottom
}

}   // namespace story

KN_SANDBOX(edge_day_nika) {
    story::Ledger L;
    co_await story::edgeMorning(story::memory::edge::Route::NIKA, true);
    co_await story::edgeDate1(L, story::memory::edge::Route::NIKA);
    co_await story::edgeDate2(L, story::memory::edge::Route::NIKA);
}

KN_SANDBOX(edge_day_yara) {
    story::Ledger L;
    L.apply(story::world::second_week::CoderToldYara {});   // ch8 after «Ты правильно сделала»: «я точно не программист.»
    co_await story::edgeMorning(story::memory::edge::Route::YARA, true);
    co_await story::edgeDate1(L, story::memory::edge::Route::YARA);
    co_await story::edgeDate2(L, story::memory::edge::Route::YARA);
}

KN_SANDBOX(edge_day_alone) {
    story::Ledger L;
    co_await story::edgeMorning(story::memory::edge::Route::ALONE, false);
    co_await story::edgeDate1(L, story::memory::edge::Route::ALONE);
    co_await story::edgeDate2(L, story::memory::edge::Route::ALONE);
}

KN_SANDBOX(edge_day_mei) {
    story::Ledger L;
    co_await story::edgeMorning(story::memory::edge::Route::MEI, true);
    co_await story::edgeDate1(L, story::memory::edge::Route::MEI);
    co_await story::edgeDate2(L, story::memory::edge::Route::MEI);
}
