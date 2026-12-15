// I.3 «Дневник» 📝 (tutorial). A leather notebook in the desk drawer; on the first page, in someone else's even
// handwriting: «Записывай только то, что важно хозяину». She crosses out «хозяину» and writes «мне» (NOTEBOOK screens,
// `~~` strikes a word through).
// 📝 Choice: the first entry. The entry text is written on the notebook page by the engine (NOTEBOOK screen).
#include "story/01_meeting/01_rain/Scenes.h"
#include "story/01_meeting/02_interlude1/Images.h"

using namespace kn;

namespace story {

namespace {

/// one sentence a row, in her hand on the paper page like Diary2's: no editor plate over the notebook
Screen entry(std::vector<AString> lines) {
    lines.insert(lines.begin(), "мне:");
    return { .kind = ScreenKind::NOTEBOOK, .lines = std::move(lines), .rows = 5 };
}

/// the other hand's line on the first page: written by the engine on the blank page of the art, so it is translated
Screen handLine(std::vector<AString> lines) { return { .kind = ScreenKind::NOTEBOOK, .lines = std::move(lines), .rows = 3 }; }

/// Where «хозяину» is written on diary_written_close (image fractions): the stroke starts on its first letter.
constexpr Rect HOZYAINU { 0.475f, 0.528f, 0.04f, 0.05f };   // (the English «the owner» ends the line too)

}   // namespace

Scene<meeting::interlude1::Entry> inv1Diary(Ledger& L, const meeting::rain::Result& ch1) {
    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.6f }, .bg = img::interlude1::diary, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    music("night_kuni");
    sound("door");
    // co_await narrate("В ящике стола тетрадь в кожаной обложке. Пустая.", Point { 0.775f, 0.2f }, 0.475f);
    // the question over the line still whole, the strike-through only with «зачёркивает» (w2a, item 14); the handwriting
    // box is on the panel that shows it, the line itself is the art (w6a: the box stood over the blank spread)
    panel({ .rect = { 0, 0, 0.5f, 0.6f }, .bg = img::interlude1::diary_line, .focus = { 0.42f, 0.6f }, .zoom = 2.f });   // the page and its line big: the engine writes it
    screen(handLine({ "Записывай только то,", "что важно хозяину" }));
    sound("page");
    co_await narrate("Только на первой странице — чужой ровный почерк.", Point { 0.53f, 0.24f }, 0.45f);   // a column at the top, lower than «В ящике стола…» read before it, not a strip (w16 a)
    co_await kuni(Say { .text = "Хозяину? Это кто тут хозяин-то нашёлся?", .at = Point { 0.46f, 0.79f }, .width = 0.5f, .tailAt = Point { 1.f, 0.62f } });   // under the line, to her hand off the right edge; a column under «Только на первой странице…», not sticking out right of it (passed zone, 2026-11-23)
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::interlude1::diary_written_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1199f });   // the line and its «мне» whole (w3a, item 5)
    // ✋ she strikes the word through herself (kn::interact): a stroke along «хозяину», then her «мне» after it
    screen(handLine({ "Записывай только то,", "что важно хозяину" }));
    co_await interact(gesture::Drag { .zone = HOZYAINU, .along = { 0.085f, -0.035f }, .sound = "pencil_strike" }, "зачеркнуть «хозяину»");
    screen(handLine({ "Записывай только то,", "что важно ~~хозяину~~ мне" }));
    co_await sfx("шкряб", Point { 0.42f, 0.3f });   // the strike-through heard (full-w8 leftovers), above the crossed-out word
    co_await kuni(Say { .text = "Записать надо. А то забуду — я уже всё однажды забыла.", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.66f }, .width = 0.31f, .tailAt = Point { 0.4f, 0.7f } });   // a bit wider: the eight-line English column rose onto the written line (layout pass 3); under the line, off «что важно»; higher and wider: the English cloud ran off the page bottom (layout pass 1); the trail towards her hand with the pencil: with no tail the cloud had no thinker (w14 debt)

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::interlude1::diary, .focus = { 0.5f, 0.5f }, .zoom = 1.2f });
    co_await narrate("Одну вещь. Какую?", Point { 0.1218f, 0.0932f });

    auto diary = co_await choose<meeting::interlude1::Entry>(L, {
        { .text = "Про имя", .pick = meeting::interlude1::DiaryName {} },
        { .text = "Про него", .pick = meeting::interlude1::DiaryHim {} },
        { .text = "Про Оракула", .pick = meeting::interlude1::DiaryOracle {} },
    });

    sound("page");
    // the page itself, close: her entry has to be read, and on the zoomed desk it was small (QA w3/w4 №3)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::interlude1::diary_page, .focus = { 0.42f, 0.45f } });
    co_await match(diary,
        [&](meeting::interlude1::DiaryName) -> Scene<> {
            if (ch1.proposedOtherName()) {
                screen(entry({ "меня зовут Куни.", "я сама так решила.", "он хотел Кнопку. ха." }));
            } else {
                screen(entry({ "меня зовут Куни.", "я сама так решила." })); screenArea({ 0.2f, 0.16f, 0.6315f, 0.603f });
            }
            co_return;
        },
        [&](meeting::interlude1::DiaryHim) -> Scene<> {
            if (std::holds_alternative<meeting::rain::ApproachShirt>(ch1.approach)) {
                screen(entry({ "он вышел под дождь без зонта.", "он отдал рубашку.", "он странный." }));
            } else {
                screen(entry({ "он вышел под дождь без зонта.", "он странный." }));
            }
            co_return;
        },
        [&](meeting::interlude1::DiaryOracle) -> Scene<> {
            screen(entry({ "sat.", "мне понравилось.", "никто не видел." }));
            co_return;
        });
    co_await narrate("Незаписанное — не было. Она этого пока не знает.", Point { 0.3f, 0.84f });   // under the entry, off her fingers
    co_return diary;
}

}   // namespace story

KN_SANDBOX(inv1_diary) {
    story::Ledger L;
    co_await story::inv1Diary(L, story::meeting::rain::Result {});
}
