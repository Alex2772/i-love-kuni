// 2.7 «После» + 2.8 «Заметка» 📝: the guests are gone, the dishes, her tail like a pendulum; then his notes at night.
// «Записи о Куне» count in `L.notesAboutKuni()` (chapter 6 and interlude III read them).
#include "story/01_meeting/03_list/Common.h"
#include "story/01_meeting/03_list/Screens.h"
#include "story/01_meeting/04_dare/Images.h"

using namespace kn;
namespace sc = story::screens::list;

namespace story {

Scene<meeting::dare::NoteChoice> ch2After(Ledger& L, const meeting::list::Ear& ear) {
    music("tender");
    page(Transition::FADE);   // time passes (w15: гости ушли, вечеринка кончилась)
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::dare::dishes_tail, .focus = { 0.5f, 0.45f } });
    // co_await narrate("Гости ушли. Пицца, бутылки, кот спит в коробке из-под «Пепперони».", Point { 0.8452f, 0.2495f });
    // co_await narrate("Куня моет посуду. Он вытирает. Молча.");
    co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)
    panel({ .rect = { 0.5f, 0.4f, 0.5f, 0.3f }, .bg = img::dare::dishes_tail_close, .focus = { 0.5f, 0.5f } });
    co_await narrate("Её хвост касается его ноги. Каждые пару секунд. Как маятник.", Point { 0.79f, 0.25f });   // up on her skirt, off the tail at his leg: his cloud on the left can start under it (w17 b)
    panel({ .rect = { 0, 0.4f, 0.5f, 0.3f }, .bg = img::dare::dishes_tail, .focus = { 0.3f, 0.3f }, .zoom = 1.8f });   // the heads lower: room for his cloud over them (w17 b)
    co_await papik(Say { .text = "Часы в холле стоят. Зато маятник есть.", .kind = BubbleKind::THOUGHT, .at = Point { 0.72f, 0.3f }, .width = 0.6f, .tailAt = Point { 0.6f, 0.58f } });   // inside the frame, under «Её хвост»: from the top it dropped on his face (w17 b)   // over the window, narrow: wide, its bottom lay on his hair: low, the cloud sat on his face
    // the six lines were half outside the panel, on the empty paper, and read out of order (reader review 2026-11-13):
    // two panels now, top to bottom; her «а Барсук…» and «а ты его?» with his «…ага» on a page of their own: three
    // clouds crowded one frame, the last on her chin, and joined in the frame after it his «…ага» stood under her (w31 b p. 43)
    panel({ .rect = { 0.5f, 0.7f, 0.5f, 0.3f }, .bg = img::dare::dishes_tail, .focus = { 0.3f, 0.3f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "а Варя хорошая", .at = Point { 0.48f, 0.15f }, .width = 0.6f, .tailAt = Point { 0.33f, 0.5f } });   // over her head, left of his; inside its frame: at x 0.18 the English cloud crossed the gutter (layout pass 1)
    panel({ .rect = { 0, 0.7f, 0.5f, 0.3f }, .bg = img::dare::dishes_tail, .focus = { 0.3f, 0.4f }, .zoom = 1.8f });
    co_await papik(Say { .text = "хорошая", .at = Point { 0.62f, 0.15f }, .tailAt = Point { 0.6f, 0.4f } });   // over his own head (w31 b p. 43)

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::dare::dishes_tail, .focus = { 0.3f, 0.42f }, .zoom = 1.8f });
    // one «…ага» (to «а ты его?»): twice in a row it read as a tautology (author 2026-11-22, EDITS #42, w22 b)
    co_await kuni(Say { .text = "а Барсук тебя любит", .at = Point { 0.45f, 0.15f }, .width = 0.275f, .tailAt = Point { 0.35f, 0.3125f } });   // top right, over his shoulder: read first; one breath with «а ты его?», whose tail is the chain's
    co_await kuni(Say { .text = "а ты его?", .at = Point { 0.3612f, 0.3f }, .join = true, .width = 0.2f, .tailAt = Point { 0.35f, 0.475f } });   // beside it on the left, over her head
    // his answer on the pendulum of the page before: her tail at his leg (dishes_tail_close), he is above the frame
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::dare::dishes_tail_close, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "…ага", .at = Point { 0.25f, 0.12f }, .tailAt = Point { 0.3f, -0.05f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::dare::phone_his, .focus = { 0.5f, 0.5f } });
    // no-break spaces: the heading wrapped on the narrow glass and its «2» hung alone on a row (full-w8-B pp. 25, 51)
    screen(sc::note("про Куню\u00A0·\u00A02", {}));   // the glass of data/img/01_meeting/04_dare/phone_his.json: a wider area lay over his fingers (full-w3-B #9)
    // co_await narrate("Одна строчка. Про кого-нибудь. Что не записано, то забывается. Он пока не знает, насколько.", Point { 0.1856f, 0.2518f });

    auto note = co_await pick<meeting::dare::NoteChoice>(L, {
        { .text = "Про Куню: «чай: две ложки, не размешивать»", .pick = meeting::dare::NoteTea {} },
        { .text = "Про Куню: «мурчит, когда чешешь за ухом»", .pick = meeting::dare::NotePurr {},
          .visible = std::holds_alternative<meeting::list::EarScratch>(ear) },
        { .text = "Про Варю: «спросила её имя первой»", .pick = meeting::dare::NoteVarya {} },
        { .text = "Про Барсука: «скучает по пятницам»", .pick = meeting::dare::NoteBarsuk {} },
    });

    const AString line = match(
        note,
        [](meeting::dare::NoteTea) -> AString { return "чай: две ложки, НЕ размешивать. так она мне делает. так и надо"; },   // whose tea it is: his, the way she makes it (full-w7-B pp. 24/61, both readers)
        [](meeting::dare::NotePurr) -> AString { return "мурчит, когда чешешь за ухом"; },
        [](meeting::dare::NoteVarya) -> AString { return "Варя спросила её имя первой"; },
        [](meeting::dare::NoteBarsuk) -> AString { return "Барсук скучает по пятницам (карта не даёт врать)"; });
    sound("keys");   // the first frame keeps the blank note: written on both, «Записал.» added nothing (full-w6-B p. 24)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::dare::phone_his, .focus = { 0.5f, 0.45f }, .zoom = 1.5f });
    screen(sc::note("про Куню\u00A0·\u00A02", { line }));   // «Записал.» on the written note, not on a blank grey phone
    // co_await narrate("Записал.", Point { 0.9024f, 0.0667f });
    if (isAboutKuni(std::visit([](const auto& n) { return std::decay_t<decltype(n)>::note; }, note))) {
        // co_await narrate("Она тоже не спит.", Point { 0.1407f, 0.8137f });
        sound("bell_collar");   // her bell behind the wall: the «динь» is hers (TextLint.BellSoundWordOnlyWithHerBell)
        co_await sfx("динь", Point { 0.84f, 0.9f });   // the bell behind the wall heard, not only told (full-w7-B p. 24)
    } else {
        co_await narrate("За стеной тихо звякает колокольчик. Она тоже не спит. Но это уже не про записи.");
    }
    co_return note;
}

}   // namespace story

KN_SANDBOX(ch2_after) {
    story::Ledger L;
    co_await story::ch2After(L, story::meeting::list::EarScratch {});
}
