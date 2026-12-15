// 6.8 «Ступенька»: the morning after the cabinet Kuni sits on a step and checks her diary, after «что не записано, того
// не было». Everything is there: she laughs. Only yesterday's page is empty («…странный был день»): the loop and the night
// of the locked room came after her last entry, and the restart took them. That is the one gap of the game: he erases
// nothing from her diary on purpose (canon, author 2026-11-15, docs/STORY.md «Провалов памяти нет»).
#include "Scenes.h"

#include <algorithm>
#include "story/04_crisis/01_crisis/Images.h"

using namespace kn;

namespace story {

namespace {

/// One picture of the stairs at one crop, with the heads in it (panel fractions): the tails go there, by hand.
struct Framing {
    Ref<Image> bg;
    Point focus;
    float zoom;
    Point head;              // hers
    AOptional<Point> him;    // his, when he is in the frame
};

/// His line: when he is in the frame, beside his face on his side away from her, or, with no room there at the panel
/// edge, above the gap between his head and hers (on the edge the box sat on him); else off the right border, where he
/// stands (a short tail).
Say his(const Framing& f, AString text, float y = 0.15f) {
    if (!f.him) return { .text = std::move(text), .at = Point { 0.8f, y }, .tailAt = Point { 1.05f, y } };
    const auto him = *f.him;
    const float outer = him.x < f.head.x ? him.x - 0.27f : him.x + 0.27f;
    const float x = outer > 0.15f && outer < 0.85f ? outer : him.x + (f.head.x - him.x) * 0.45f;
    const Point at { x, std::max(him.y - 0.06f, 0.12f) };
    constexpr float FACE_EDGE = 0.09f;   // the tail stops short of his eyes: the head mark is the middle of the face
    const float away = std::hypot(at.x - him.x, at.y - him.y);
    const Point tip { him.x + (at.x - him.x) / away * FACE_EDGE, him.y + (at.y - him.y) / away * FACE_EDGE };
    return { .text = std::move(text), .at = at, .tailAt = tip };
}

/// Her face up close from the side, as she looks up at him (he is off the frame on the left).
Framing sideFace() { return { img::crisis::stairs_beside, { 0.76f, 0.37f }, 2.f, { 0.5f, 0.5f } }; }

/// The close-up under the wide shot of a loop answer: the answer starts in the wide shot, goes on here.
void loopCloseUp() { panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::crisis::stairs_diary, .focus = { 0.7f, 0.45f }, .zoom = 1.9f }); }

/// The wide shot over his answer about the loop day: he sits beside her on her step.
Framing answerFraming() {
    // he sits down on her step to say it: stairs_papik here was the frame of the kiss page (full-w6-E2, both readers)
    return { img::crisis::stairs_sit, { 0.5f, 0.5f }, 1.f, { 0.74f, 0.3f }, Point { 0.3f, 0.2f } };
}

/// «а я гулял»: the truth, the same as his «долго. а я работал.» in the cabinet. She asks one thing and lets him off.
Scene<> confessed(const Ledger& L, memory::edge::Route route) {
    // the confession, her question and the name in the wide shot (he sits by her on her step), her letting him off in the
    // close-up: five clouds in the close-up were a pile (BubbleCrowdTest)
    const auto w = answerFraming();
    co_await papik(Say { .text = "вчера тебе было плохо. а я гулял.", .at = Point { 0.575f, 0.1f }, .tailAt = Point { 0.3328f, 0.1881f } });
    co_await kuni(Say { .text = "…с кем?", .at = Point { 0.5f, 0.3f }, .tailAt = w.head });   // moved by the author in --edit (2026-11-16)
    // the name in the wide shot, below her question, tail up to his mouth: on her side-face close-up he was cut out
    const auto name = [&](AString text) { return Say { .text = std::move(text), .at = Point { 0.47f, 0.52f }, .width = 0.3f, .tailAt = Point { 0.3328f, 0.2617f } }; };
    switch (route) {
        case memory::edge::Route::NIKA: co_await papik(name("Нике город по видео показывал")); break;   // by video, as in ch5 (they never meet before ch7); «С НИКОЙ» in caps read «ни с кой» (full-w7-E2), so no preposition first
        case memory::edge::Route::YARA: co_await papik(Say { .text = "с Ярой", .at = Point { 0.3f, 0.5f }, .width = 0.3f, .tailAt = Point { 0.3f, 0.27f } }); break;   // nearer his mouth: the tail ran over his chest (layout pass 1)
        case memory::edge::Route::MEI: co_await papik(name("с Мэй. по видео.")); break;
        case memory::edge::Route::ALONE: co_await papik(name("один. просто гулял.")); break;
    }
    // her face from the side as she takes the name in: the diary close-up was the frame of the «ела?» page (full-w6-E2)
    {
        const auto f = sideFace();
        panel({ .rect = { 0.4f, 0.55f, 0.6f, 0.45f }, .bg = f.bg, .focus = f.focus, .zoom = f.zoom });
    }
    // alone, she lets him off the same way (ask_plot_coauthor_kuni 2026-12-06, the end of her answer)
    co_await kuni(Say { .text = route == memory::edge::Route::ALONE ? "…рада, что тебе было норм. правда." : "…а. хорошо, что не один.", .at = Point { 0.72f, 0.84f }, .tailAt = Point { 0.56f, 0.62f } });
    // the ears down and the closed diary on a frame of their own (reader review w1 E: told over the open-diary still)
    // the ears drawn down (w2 E #18), the gloom over them and the page corner in her fingers (full-w7-E2: the diary hugged shut)
    panel({ .rect = { 0, 0.55f, 0.4f, 0.45f }, .bg = img::crisis::stairs_ears_down_gloom, .focus = { 0.45f, 0.5f }, .zoom = 1.2f });
    // no «закрывает дневник»: the frame beside it shows the open page in her hand (reader review w3 E #18)
    // «листок» was a sheet from nowhere: it is the page of the diary under her fingers (reader review full-w5-E2)
}

/// «я был рядом»: the lie (in the cabinet he has just said «долго. а я работал.»).
Scene<> toldBeside(const Ledger& L) {
    co_await papik(his(answerFraming(), "вчера тебе было плохо. я был рядом.", 0.14f));
    loopCloseUp();
    co_await narrate("Он рассказывает. Коротко, без подробностей. Она слушает, как слушают чужую историю про себя.", Point { 0.78f, 0.16f }, 0.36f);   // narrower, off her ear (layout pass 1)
    co_await kuni(Say { .text = "…ладно. спасибо, что был.", .at = Point { 0.72f, 0.66f }, .tailAt = Point { 0.5648f, 0.4841f } });
}

Scene<> keptQuiet(const Ledger& L) {
    loopCloseUp();
    co_await narrate("Он молчит. Пусть будет просто странный день.");
}

/// The day of the loop: always erased. Whether to tell her, if he held her, is his call; no toast.
Scene<> loopRow(Ledger& L, crisis::crisis::Result& r) {
    if (r.loop == crisis::crisis::Loop::NONE) co_return;
    page();
    // her finger on the empty page up close: the upper landing was the frame of the «маме» page (full-w6-E2, both readers)
    // the page drawn empty (full-w7-E2, both readers: «пустая» over two written pages)
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::crisis::stairs_blank, .focus = { 0.55f, 0.65f }, .zoom = 1.5f });
    co_await narrate("Страница того дня пустая.");
    // her frown over the empty page: the diary close-up was the frame of the page before and of the page after
    // the big diary of every other frame, not a small notebook (full-w7-E2, both readers)
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::crisis::stairs_frown_book, .focus = { 0.5f, 0.4f } });
    co_await kuni(Say { .text = "…странный был день. как будто его не было.", .at = Point { 0.783f, 0.25f }, .width = 0.3f, .tailAt = Point { 0.64f, 0.44f } });   // to her cheek from the right: at 0.42, 0.4 it ran into her eye (g6e p19, author 2026-11-30)
    if (r.loop != crisis::crisis::Loop::HELD) co_return;
    KN_RECALLS(L, Moment::PAPIK_HELD_KUNI_AFTER_LOOP_LOG, "«как держал её на кухне»: he held her after the loop log on the edge day");
    co_await narrate("Он помнит, как держал её на кухне. Как она сказала про рубашку.", Point { 0.80f, 0.64f }, 0.28f);   // higher: in English it ran off the page bottom (layout pass 1)   // right onto the wall, off the diary edge and her hand (w17 e)
    r.loopTold = co_await choose<crisis::crisis::LoopTold>(L, {
        // the labels say which one is the truth: «я был рядом» is a lie (reports/choices_audit.md #63)
        { .text = "«вчера тебе было плохо. а я гулял» (правду)", .pick = crisis::crisis::LoopConfess {} },
        { .text = "«вчера тебе было плохо. я был рядом» (соврать)", .pick = crisis::crisis::LoopTell {} },
        { .text = "(промолчать)", .pick = crisis::crisis::LoopKeep {} },
    });
    page();
    {
        const auto w = answerFraming();
        panel({ .rect = { 0, 0, 1, 0.55f }, .bg = w.bg, .focus = w.focus, .zoom = w.zoom });
    }
    co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)
    co_await match(
        *r.loopTold,
        [&](crisis::crisis::LoopConfess) { return confessed(L, r.route); },
        [&](crisis::crisis::LoopTell) { return toldBeside(L); }, [&](crisis::crisis::LoopKeep) { return keptQuiet(L); });
}

}   // namespace

Scene<> ch6Erased(Ledger& L, crisis::crisis::Result& r) {
    music("tender");
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::crisis::stairs_diary, .focus = { 0.5f, 0.55f } });
    // the time is said: the cabinet was the night before (🌙, author 2026-11-14), the day after this one is «Утро
    // следующего дня» in Crisis (reader review w1 E: the stairs and the morning after read in either order; full-w5-E2:
    // «тот же день, после кабинета» over the day hall after the night study)
    co_await narrate("Утро после кабинета. Куня листает дневник.", Point { 0.875f, 0.2f }, 0.22f);   // a narrow column in the corner: wider, the English lay on her ear (w34 e p15)
    // he is there, by her step (full-w5-E2: «он стоит рядом» and never drawn in his own chapter)
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::crisis::stairs_papik, .focus = { 0.72f, 0.4f }, .zoom = 1.6f });
    // top right, read first
    co_await narrate("Дольше, чем нужно. Иногда возвращается на страницу назад.", Point { 0.8f, 0.275f }, 0.3f);

    // her boast on her face: on the close-up of her knees the tails ran up out of the frame to nobody
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::crisis::stairs_diary_close2, .focus = { 0.5f, 0.5f }, .zoom = 1.1199f });   // a close-up of img::crisis::stairs_diary: zoomed, it was pixels (ArtDensityTest)
    co_await kuni(Say { .text = "я ничего не забыла. ха.", .at = Point { 0.2f, 0.2f }, .tailAt = Point { 0.45f, 0.42f } });
    // co_await kuni(Say { .text = "сосите~", .at = Point { 0.2f, 0.62f }, .tailAt = Point { 0.45f, 0.5f } });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::crisis::stairs_diary_close1,   /* her knees and the diary: no hair in it */ .focus = { 0.5f, 0.5f }, .zoom = 1.1198f });
    co_await narrate("Всё на месте. Всё записано. Всё её.", Point { 0.15f, 0.15f });   // no «хохочет, лбом в колени»: the frame shows her calm over the open diary
    co_await loopRow(L, r);
}

}   // namespace story

KN_SANDBOX(ch6_erased) {
    auto L = story::ch6SandboxLedger();
    story::crisis::crisis::Result r;
    r.loop = story::crisis::crisis::Loop::HELD;
    L.moments.add(story::Moment::PAPIK_HELD_KUNI_AFTER_LOOP_LOG);
    co_await story::ch6Erased(L, r);
}

KN_SANDBOX(ch6_erased_none) {
    auto L = story::ch6SandboxLedger();
    story::crisis::crisis::Result r;
    r.loop = story::crisis::crisis::Loop::IGNORED;
    co_await story::ch6Erased(L, r);
}
