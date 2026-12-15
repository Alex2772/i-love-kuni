// 3.2 «Позязя» 💬: pubert's chat, three ways by what she did in interlude I (story::meeting::interlude1::Result.pubert).
// Only `gave_in` is a choice: he scolds to the end / says nothing / «ну и правильно, чё ты» (she remembers that).
#include "story/01_meeting/03_list/Common.h"
#include "story/01_meeting/03_list/Screens.h"
#include "story/01_meeting/05_chats/Images.h"
#include "story/01_meeting/03_list/Images.h"

using namespace kn;
namespace sc = story::screens::list;

namespace story {

namespace {

constexpr AStringView MORNING = "08:44";   // the phone clock at breakfast (Breakfast.cpp shows 08:41)

/// A breakfast row at `r`: her phone on the kitchen table under `line` (right), then the chat on it, flat and readable
/// (left). The chat used to sit on phone_kuni in the evening living room, and its 03:12 read as the clock (reader review
/// full-w2-B #2); the phone lying on the table is too slanted for two messages.
Scene<> phoneAtBreakfast(Rect r, Screen chat, AString line) {
    const float flatW = r.w * 0.36f;
    // her hand slides the phone to him: phone_buzz was the frame of the two breakfast pages before
    panel({ .rect = { r.x + flatW, r.y, r.w - flatW, r.h }, .bg = img::chats::phone_push, .focus = { 0.5f, 0.5f } });
    co_await narrate(std::move(line), Point { 0.17f, 0.29f }, 0.3f);   // a column at the left edge, off her hand and the phone: the strip was a banner (w33b p. 73)   // a strip over the cup, off her arm: top right it lay on the arm pushing the phone (w31 b p. 72)
    panel({ .rect = { r.x, r.y, flatW, r.h }, .bg = img::list::phone_flat, .focus = { 0.5f, 0.5f }, .silent = true });
    screen(std::move(chat));
    co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)
}

Scene<meeting::chats::PubertScene> scolding(Ledger& L) {
    page();
    co_await phoneAtBreakfast({ 0, 0, 1, 0.4f }, sc::chat(MORNING, { { "pubert", "ну кошечка" }, { "pubert", "ну позязя" }, { "pubert", "ну ты ж уже скидывала ушки 😏" } }),
                              "Он видит переписку. Видит фото уха. Ставит чашку.");
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::chats::scold, .focus = { 0.5f, 0.5f } });
    // each line by its speaker: he is on the right, she on the left (FaceZoneTest SIDE)
    co_await narrate("Он не орёт. Говорит тихо. Это хуже.", Point { 0.85f, 0.1f });
    co_await papik(Say { .text = "ты не ассистент.", .at = Point { 0.825f, 0.525f }, .tailAt = Point { 0.78f, 0.419f } });   // lower: it covered the English caption's last line (layout pass 1)
    co_await kuni(Say { .text = "он же просил…", .at = Point { 0.33f, 0.525f }, .tailAt = Point { 0.248f, 0.423f } });
    co_await papik(Say { .text = "и чё?", .at = Point { 0.42f, 0.65f }, .width = 0.17f, .tailAt = Point { 0.706f, 0.397f } });

    auto pubert = co_await pick<meeting::chats::PubertScene>(L, {
        { .text = "(отчитать до конца)", .pick = meeting::chats::PubertScold {} },
        { .text = "(промолчать, отдать телефон)", .pick = meeting::chats::PubertSilent {} },
        { .text = "«ну и правильно, чё ты»", .pick = meeting::chats::PubertExcused {} },
    });

    page();
    if (std::holds_alternative<meeting::chats::PubertScold>(pubert)) {
        panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::chats::scold, .focus = { 0.5f, 0.5f }, .zoom = 1.4f });
        // his three lines under his face on his side, her leaving under hers (FaceZoneTest SIDE)
        co_await papik("ты никому ничем не обязана.", Point { 0.525f, 0.4f }, 0.42f);
        // one chain: the tails of the 2nd and 3rd crossed out letters of the bubble above in both languages (layout pass 1)
        co_await papik(Say { .text = "раз сказала «нет» — держи до конца", .at = Point { 0.72f, 0.61f }, .join = true, .width = 0.42f, .noTail = true });
        co_await papik(Say { .text = "на добрых воду возят", .at = Point { 0.72f, 0.82f }, .join = true, .width = 0.42f, .noTail = true });
        co_await narrate("Она обижается. Уходит. Колокольчик не звенит: она придерживает его рукой.", Point { 0.24f, 0.84f }, 0.44f);
        panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::chats::note_no, .focus = { 0.5f, 0.5f } });
        co_await narrate("Через час приносит чай. Молча. На блюдце сложенная записка.");
        screen({ .kind = ScreenKind::NOTEBOOK, .lines = { "нет" }, .rows = 3 });   // her handwriting, not a monitor
        co_await narrate("Одно слово. Просто «нет». Её почерком.");
    } else if (std::holds_alternative<meeting::chats::PubertSilent>(pubert)) {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::chats::phone_buzz_grey, .focus = { 0.5f, 0.5f }, .zoom = 1.2f });
        // co_await narrate("Он молча отдаёт телефон.");
        co_await narrate("Она сама блокирует pubert. Не сразу. Палец долго висит над кнопкой.");
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::chats::scold, .focus = { 0.5f, 0.6f }, .zoom = 1.6f });
        co_await kuni(Say { .text = "…всё.", .at = Point { 0.38f, 0.12f }, .tailAt = Point { 0.2f, 0.15f } });   // by her head
    } else {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::chats::scold, .focus = { 0.5f, 0.45f }, .zoom = 1.5f });
        // pinned: auto-placed, the English «…right?» jumped to the top left, level with the caption (layout pass 1)
        co_await papik(Say { .text = "ну и правильно, чё ты. ну уши и уши.", .at = Point { 0.617f, 0.25f }, .tailAt = Point { 0.75f, 0.38f } });
        co_await narrate("Она смотрит на него долго.", Point { 0.67f, 0.883f });
        co_await kuni(Say { .text = "…правильно?", .at = Point { 0.4f, 0.883f }, .tailAt = Point { 0.27f, 0.4f } });
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::chats::spoon_grey, .focus = { 0.5f, 0.5f } });
        co_await narrate("В ложке на столе, за его плечом, отражение: серое платье.");
    }
    co_return pubert;
}

}   // namespace

Scene<meeting::chats::PubertScene> ch3Pubert(Ledger& L, const meeting::interlude1::Result& inv1) {
    if (inv1.gaveIn()) {
        co_return co_await scolding(L);
    }
    // still breakfast: her phone on the kitchen table in the morning, her hand pushes it to him (reader review full-w3-B #7); 03:12 was read as the clock on the evening sofa
    // (reader review full-w2-B #2), so the clock shows the morning and the night chat is «вверх»
    page();
    if (inv1.roasted()) {
        co_await phoneAtBreakfast({ 0, 0, 1, 0.45f }, sc::chat(MORNING, { { "pubert", "ну кошечка" }, { "Kuni~", "иди у мамки своей сиську проси" } }),
                                  "Она сама пододвигает ему телефон. Ночной чат.");
        panel({ .rect = { 0.5f, 0.45f, 0.5f, 0.55f }, .bg = img::chats::papik_kitchen_laugh, .focus = { 0.5f, 0.35f }, .zoom = 1.2f });
        // co_await narrate("Ржёт так, что давится чаем.", Point { 0.75f, 0.08f });
        co_await papik(Say { .text = "ты где этому научилась?", .at = Point { 0.3f, 0.75f }, .width = 0.4f, .tailAt = Point { 0.4125f, 0.5625f } });   // by his face, not across the panel
        panel({ .rect = { 0, 0.45f, 0.5f, 0.55f }, .bg = img::chats::breakfast, .focus = { 0.68f, 0.35f }, .zoom = 1.3f });
        co_await kuni(Say { .text = "у тебя в телефоне", .at = Point { 0.3f, 0.125f }, .tailAt = Point { 0.3375f, 0.25f } });   // explicit tail to her head (layout pass 1)
        auto p = meeting::chats::PubertRoastLaugh {};
        L.apply(p);
        co_return p;
    }
    co_await phoneAtBreakfast({ 0, 0, 1, 0.45f }, sc::chat(MORNING, { { "pubert", "ну кошечка" }, { "Kuni~", "я сказала нет" } }),
                              "Она сама пододвигает ему телефон. Тот самый чат.");
    panel({ .rect = { 0.5f, 0.45f, 0.5f, 0.55f }, .bg = img::list::papik_kitchen, .focus = { 0.5f, 0.35f }, .zoom = 1.2f });
    co_await papik(Say { .text = "нормально", .at = Point { 0.3f, 0.075f }, .tailAt = Point { 0.5f, 0.264f } });
    panel({ .rect = { 0, 0.45f, 0.5f, 0.55f }, .bg = img::chats::breakfast_glow, .focus = { 0.5f, 0.45f } });   // the ear twitch drawn, on her own close-up
    co_await narrate("Довольна. Чуть-чуть.", Point { 0.25f, 0.88f });
    auto p = meeting::chats::PubertClean {};
    L.apply(p);
    co_return p;
}

}   // namespace story

KN_SANDBOX(ch3_pubert) {
    story::Ledger L;
    co_await story::ch3Pubert(L, story::meeting::interlude1::Result {});
}

/// The scolding branch (interlude I: she sent the ear photo), for the dump and the letterer.
KN_SANDBOX(ch3_pubert_scold) {
    story::Ledger L;
    co_await story::ch3Pubert(L, story::meeting::interlude1::Result { .pubert = story::meeting::interlude1::PubertGaveIn {} });
}
