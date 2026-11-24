// II.5 «Он и Ника»: she walks past the study; he is awake, his face in the phone light, he LAUGHS, quietly, into a fist.
// Without Nika (ch3: none) he watches Izya and doesn't laugh: shorter, no choice. ⭐ «Подсмотреть» / tea / grey.
#include "Common.h"
#include "Screens.h"
#include "story/images/Inv2.h"

using namespace kn;
namespace sc = story::screens::ch2;

namespace story {

Scene<inv2::Spy> inv2Spy(Ledger& L, const Ch3Result& ch3) {
    music("night_kuni");
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::inv2::hall_tail, .focus = { 0.5f, 0.5f } });
    co_await narrate("За дверью кабинета свет. Он не спит.");
    if (ch3.noNika()) {
        co_await narrate("Он смотрит Изю. На лице синий свет экрана. Не смеётся.");
        co_await kuni(Say { .text = "Не смеётся. Просто смотрит. Один.", .kind = BubbleKind::THOUGHT, .at = Point { 0.4f, 0.55f }, .tailAt = Point { 0.7347f, 0.4f } });
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::inv2::hall_tail_gloom, .focus = { 0.5f, 0.7f }, .zoom = 1.8f });
        co_await narrate("Она стоит в коридоре. Хвост вниз. Но не входит.");
        inv2::Spy s = inv2::SpyNotThere {};
        L.apply(s);
        co_return s;
    }
    co_await narrate("Он смеётся. Тихо. В кулак.", Point { 0.58f, 0.26f });   // left and lower: side by side the two boxes read as one (w28b2 p. 114)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::inv2::hall_tail_gloom, .focus = { 0.5f, 0.7f }, .zoom = 1.8f });   // gloom over her on «Хвост вниз» (full-w8 leftovers)
    co_await kuni(Say { .text = "Со мной ржал громче. А с ней — иначе.", .kind = BubbleKind::THOUGHT, .at = Point { 0.55f, 0.5f }, .tailAt = Point { 0.88f, 0.18f } });   // left: the English cloud lay on the gloom scribbles at her leg (w17 b)   // by her at the right edge, under the caption

    auto spy = co_await pick<inv2::Spy>(L, {
        { .text = "(постучать) «Господину что-нибудь нужно?»", .pick = inv2::SpyGrey {} },
        { .text = "(подойти и подсмотреть через плечо)", .pick = inv2::SpySaw {} },
        { .text = "(пойти на кухню, поставить чайник)", .pick = inv2::SpyTea {} },
    });

    page();
    if (std::holds_alternative<inv2::SpySaw>(spy)) {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::inv2::over_shoulder, .focus = { 0.5f, 0.5f } });
        screen(sc::chat("02:14", { { "nika_msk", "ахаха ты дебил" }, { "Вы", "сама такая" } }));
        // co_await narrate("Через его плечо. Она тихая, он не замечает.", Point { 0.8699f, 0.146f });
        // co_await narrate("«ахаха ты дебил». Его ответ: «сама такая».");
        co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::inv2::hall_tail, .focus = { 0.5f, 0.7f }, .zoom = 1.5f });
        co_await kuni(Say { .text = "Он так со мной разговаривает. То есть… так же.", .kind = BubbleKind::THOUGHT, .at = Point { 0.5278f, 0.1863f }, .tailAt = Point { 0.8521f, 0.1f } });
        co_await narrate("Она уходит. Босиком по мрамору, неслышно. Он не оборачивается.", Point { 0.175f, 0.6892f });   // its top under the thought's: on the border it sat higher and was read first (layout pass 1)
    } else if (std::holds_alternative<inv2::SpyTea>(spy)) {
        panel({ .rect = { 0, 0.15f, 1, 0.85f }, .bg = img::inv2::tea_left, .focus = { 0.5f, 0.5f } });
        co_await narrate("Она идёт на кухню. Ставит чайник. Две ложки, не размешивать.", Point { 0.85f, -0.0791f });
        co_await narrate("Ставит чашку ему под локоть. Не глядя в экран. Уходит.", Point { 0.5667f, -0.0791f });
        co_await papik(Say { .text = "спасибо!", .at = Point { 0.475f, 0.1668f }, .width = 0.175f, .tailAt = Point { 0.95f, 0.2125f } });   // his arm comes in from the bottom right
        co_await narrate("Она не отвечает. Но уши, в темноте коридора, тёплые.", Point { 0.1411f, 0.875f });
    } else {
        // three beats, one per frame: the knock and her formula; the cup «как положено» big, the key blow; his «не, всё ок»
        // beside her empty tray. On one frame «тук-тук» was read last, after she was already in, and his tail crossed
        // a box (full-w8-B p. 62, both readers)
        panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::inv2::tray_formula, .focus = { 0.3f, 0.4f }, .zoom = 1.3f });
        co_await narrate("Уже в форме. С подносом.", Point { 0.863f, 0.15f }, 0.24f);   // under the knock and right of her line: the stacked English knock took its place (w22 b)   // lower and left: room for the knock over it, off his face at the edge (w18 b)   // under the knock's end (w17 b)
        co_await sfx("тук-тук", Point { 0.68f, 0.1f });   // one English word «knock»: «knock-knock» broke in two and its 2nd line came out dark over the bookcase (w24 b p. 114)   // in half the frame over the bookcase: the English «KNOCK KNOCK» stacks in two words instead of spanning onto her ears (author 2026-11-22, EDITS #8, w22 b)   // right, over the bookcase: on the left it lay on her ears and head in both languages (w18 b, reader + QA #8)   // left: the English «knock-knock» lay on «Already in uniform» (w17 b)   // a step down: the box holds the turned word now and its top was off the page (sfxCoverError pass)   // further left: the English «knock-knock» ran into «Уже в форме» (layout pass 1)   // right under «Стучит», before she speaks: at the bottom it was read last
        co_await kuni(Say { .text = "Господину что-нибудь нужно?", .at = Point { 0.525f, 0.7f }, .width = 0.24f, .tailAt = Point { 0.36f, 0.4f } });
        panel({ .rect = { 0, 0.36f, 1, 0.34f }, .bg = img::inv2::tea_left, .focus = { 0.4167f, 0.5374f }, .zoom = 1.2f });
        co_await narrate("Чай у его локтя: одна ложка, размешан. Как положено.", Point { 0.84f, 0.14f }, 0.3f);
        co_await narrate("Он пьёт две ложки и не мешает. Молчит.", Point { 0.15f, 0.7f }, 0.25f);   // «не его чай» named a taste never shown (full-w6-B p. 61)
        panel({ .rect = { 0.5f, 0.7f, 0.5f, 0.3f }, .bg = img::inv2::tray_formula, .focus = { 0.8f, 0.35f }, .zoom = 1.8f });
        co_await papik(Say { .text = "не, всё ок", .at = Point { 0.75f, 0.125f }, .width = 0.45f, .tailAt = Point { 0.55f, 0.3f } });
        panel({ .rect = { 0, 0.7f, 0.5f, 0.3f }, .bg = img::inv2::tray_formula, .focus = { 0.2649f, 0.4014f }, .zoom = 1.6f });   // a step back: the box stood right on her face and tray (w29b p. 116)
        co_await narrate("Она знает, как он пьёт. Но принесла как положено.", Point { 0.78f, 0.48f }, 0.42f);   // a hair right, off the tray rim; higher is not free: «не, всё ок» must start higher across the gutter (w18 b)   // narrower and higher, off the tray and her chin; «не, всё ок» up so it still starts lower (w17 b)   // over the shelves right of her, off her face and tray
    }
    co_return spy;
}

}   // namespace story

KN_SANDBOX(inv2_spy) {
    story::Ledger L;
    co_await story::inv2Spy(L, story::Ch3Result { .nika = story::ch3::NikaStarted {} });
}
