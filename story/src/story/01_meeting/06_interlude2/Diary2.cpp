// II.6 📝 «Дневник»: one entry, written at night. «Ассистент это запомнит.» — the only place where she remembers.
#include "story/01_meeting/03_list/Common.h"
#include "story/01_meeting/03_list/Screens.h"
#include "story/01_meeting/06_interlude2/Images.h"

using namespace kn;

namespace story {

namespace {

/// one sentence a row, in her hand on the paper page: no editor plate over the notebook (reader review full-w3-B #3)
Screen entry(std::vector<AString> lines) {
    lines.insert(lines.begin(), "мне:");
    return { .kind = ScreenKind::NOTEBOOK, .lines = std::move(lines), .rows = 3 };
}

}   // namespace

Scene<meeting::interlude2::Entry> inv2Diary(Ledger& L, bool saidMine, bool saidNotStupid) {
    // the diary is the paper notebook of interlude I, not the phone (reader review full-w2-B #4: a phone with a
    // «дневник» app under «достаёт тетрадь»); the entry is written on its page
    page(Transition::FADE);   // time passes (w15: под утро, часы спустя)
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::interlude2::notebook_bed, .focus = { 0.5f, 0.45f } });
    co_await narrate("Под утро она берёт тетрадь. Что записать?", Point { 0.18f, 0.22f }, 0.28f);   // wider and lower: the narrow English box ran off the page top (layout pass 1)

    auto diary = co_await choose<meeting::interlude2::Entry>(L, {
        // only if she really wrote it: after the grey template the entry was a lie nobody meant (full-w6-B p. 62, both readers)
        { .text = "Про ege: «сказала ege, что она не тупая»", .pick = meeting::interlude2::DiaryEge {}, .visible = saidNotStupid },
        { .text = "Про шаблон: «в зеркале кто-то говорит за меня»", .pick = meeting::interlude2::DiaryAssistant {} },
        { .text = "Про него: «он смеётся с ней. со мной тоже»", .pick = meeting::interlude2::DiaryHim {} },
        { .text = "Про «мой»: «написала мой. не стёрла»", .pick = meeting::interlude2::DiaryMine {}, .visible = saidMine },
    });

    auto lines = match(
        diary,
        [](meeting::interlude2::DiaryEge) -> std::vector<AString> { return { "сказала ege, что она не тупая.", "сама поверила чуть-чуть" }; },
        [](meeting::interlude2::DiaryAssistant) -> std::vector<AString> { return { "в зеркале кто-то", "говорит за меня" }; },
        [](meeting::interlude2::DiaryHim) -> std::vector<AString> { return { "он смеётся с ней.", "со мной тоже. (не так)" }; },
        [](meeting::interlude2::DiaryMine) -> std::vector<AString> { return { "написала «мой».", "не стёрла" }; });
    sound("page");
    // the pen at dawn, then the page itself, close: on the pen panel her entry was readable but small (QA w3/w4 №3)
    panel({ .rect = { 0, 0.36f, 1, 0.2f }, .bg = img::interlude2::notebook_dawn, .focus = { 0.55f, 0.6f }, .zoom = 1.3f, .ignoreValidationErrors = true });
    // co_await narrate("Записала.", Point { 0.15f, 0.25f });
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::interlude2::notebook_page, .focus = { 0.42f, 0.45f } });
    screen(entry(std::move(lines)));
    co_await narrate("Что не записано — не было. Это она уже знает.", Point { 0.82f, 0.22f }, 0.28f);   // on the blank right page over the pen: at the bottom left the English box lay on the entry and ran off the frame (w22 b, reader 02 p. 91)   // wider: the English column ran off the frame bottom (layout pass 1)
    co_return diary;
}

}   // namespace story

KN_SANDBOX(inv2_diary) {
    story::Ledger L;
    co_await story::inv2Diary(L, true, true);
}
