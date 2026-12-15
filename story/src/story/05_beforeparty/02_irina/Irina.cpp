// 7.4 «Ирина»: a video call, he is at home. Irina smokes on her balcony (she doesn't smoke). «я ушла» if he
// wrote down «к 30 не знает, чего хочет» and went out to people; otherwise «ну в целом норм» — and he may answer «это не норм, Ир».
// The hood is said out loud: «давай докрасим, а по субботам — просто так» or «ещё месяц». The
// circle is only in her words (IRL it is not drawn). The phone is in his hand: she sees him and hears «мяу», not Kuni.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/05_beforeparty/02_irina/Images.h"

using namespace kn;

namespace story {

namespace {

/// The night before the call, shown (the test reader, 2026-11-23: «хочет творить, но мешает страх потерять стабильность» —
/// on her branch a scene of the turning point, with doubts and a break, not «я ушла» after the fact). Her third night over
/// the resignation: the first two (the draft erased, «после премии») are in chapters 8 and 10 (common/IrinaNights.cpp).
/// What he once said to her (the reason of the branch) is what she argues with. A big sister: she spars with the
/// brother who is not there, she kicks herself.
Scene<> irinaDecides(Ledger& L) {
    page(Transition::FADE);
    // what he said to her: the reason of the branch, argued with, never agreed with at once
    const AString quote = [&]() -> AString {
        if (L.moments.has(Moment::PAPIK_ASKED_IRINA_TO_SAY_IT_TO_HERSELF)) return "«а себе ты это сказать можешь?» могу. вслух. кухне. я хочу красить. всю неделю, не по субботам.";
        if (L.moments.has(Moment::PAPIK_SAT_FIVE_MINUTES_WITH_IRINA)) return "пять минут в машине. он просто сидел и молчал. и только тогда я наконец услышала себя.";
        if (L.moments.has(Moment::PAPIK_TOLD_IRINA_TO_QUIT)) return "«так уйди оттуда». легко ему, он капот третий месяц докрасить не может. но, сука, прав.";
        if (L.moments.has(Moment::PAPIK_TOLD_IRINA_HE_DOESNT_KNOW_EITHER)) return "«я тоже не знаю». хоть один честный. значит, не знать — нормально. с этого и начну.";
        return "к тридцати знать, чего хочу — не вышло. ладно. к тридцати двум хотя-бы попробую.";
    }();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::irina::irina_quit_kitchen, .focus = { 0.58f, 0.3f }, .zoom = 1.6f });
    co_await irina(Say { .text = quote, .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.5f }, .width = 0.36f, .tailAt = Point { 0.4625f, 0.5125f } });
    panel({ .rect = { 0.6f, 0.6f, 0.4f, 0.4f }, .bg = img::irina::irina_quit_keys, .focus = { 0.5f, 0.6f }, .zoom = 1.2f });   // right, read first
    // co_await narrate("Палец над «Enter». Минута.", Point { 0.5f, 0.15f }, 0.8f);
    panel({ .rect = { 0, 0.6f, 0.5f, 0.4f }, .bg = img::irina::irina_quit_keys, .focus = { 0.62f, 0.6f }, .zoom = 1.3f });
    co_await sfx("клик", Point { 0.35f, 0.8f });

    page();
    panel({ .rect = { 0, 0, 1, 0.62f }, .bg = img::irina::irina_quit_balcony, .focus = { 0.5f, 0.5f } });
    // co_await narrate("Отправлено. 02:41. Она выходит на балкон. Сигарета — чужая, из ящика. Она её не зажигает.", Point { 0.2f, 0.16f }, 0.36f);
    co_await irina(Say { .text = "ну привет, свобода. выглядишь хреново.", .at = Point { 0.25f, 0.55f }, .width = 0.34f, .tailAt = Point { 0.5625f, 0.35f } });
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::irina::irina_quit_phone, .focus = { 0.66f, 0.5f }, .zoom = 1.6f });   // a second frame of the balcony: the same art twice in a row read flat (author 2026-12-03)
    co_await irina(Say { .text = "завтра позвоню брату.", .at = Point { 0.225f, 0.25f }, .width = 0.275f, .tailAt = Point { 0.45f, 0.425f } });
    co_await irina(Say { .text = "пусть привыкает, что я тоже делаю глупости.", .at = Point { 0.1925f, 0.725f }, .join = true, .width = 0.34f, .tailAt = Point { 0.2375f, 0.275f } });
}

}   // namespace

Scene<beforeparty::irina::Hood> c7Irina(Ledger& L, const world::wedding::Result& ch4, bool quit) {
    music("daily");
    if (quit) co_await irinaDecides(L);   // the night before, shown; then the call, the next evening
    page(Transition::FADE);   // time passes (w14: through the black)
    // her memory of Kuni on the phone gets a page of its own: under the call it was a third row of five boxes (w16 e, the
    // author: «стр 39 у Ирины разбей на две»), so the two rows here take the whole page
    const bool recall = !fading(L) && ch4.irinaSawLap();
    // after a quit the call frame below must show her and his window both: a wide row, so the top gets the rest
    const float topH = !recall ? 0.42f : quit ? 0.62f : 0.5f, midH = recall ? 1 - topH : 0.28f;
    panel({ .rect = { 0, 0, 1, topH }, .bg = img::irina::irina_call, .focus = { 0.6f, 0.45f } });
    sound("buzz");
    // top-down: the caption, his question, her answer (wave o: her answer was read before his question)
    // «сестра» said here, in the scene every route shares: only the Yara epilogue named it, and the hood talk hung (full-w7-H
    // p10/p63, both readers: «я до стр. 63 не знал, что она его сестра»)
    // co_await narrate(quit ? "Вечер. Ирина звонит по видео. Курит на балконе." : "Вечер. Ирина звонит по видео. В рабочем, курит на балконе.", Point { 0.6f, 0.12f }, 0.34f);   // between her head and his window, off both faces
    co_await papik(Say { .text = "ты ж не куришь", .at = Point { 0.68f, 0.5f }, .tailAt = Point { 0.815f, 0.2213f } });
    // literals per layout, so --edit can write them (author 2026-12-03)
    if (quit && recall) co_await irina(Say { .text = "я и не курю. я стою с сигаретой. это разное.", .at = Point { 0.3f, 0.62f }, .tailAt = Point { 0.3149f, 0.3787f } });
    else co_await irina(Say { .text = "я и не курю. я стою с сигаретой. это разное.", .at = Point { 0.3f, 0.8f }, .tailAt = Point { 0.3375f, 0.4875f } });   // the top row of the split quit page is taller: up, by her mouth (w16 e)

    // her lines on her face, his on his (reader review 2026-11-13: «я не ушла» on his close-up read as his)
    if (quit) {
        // the whole call, his window in it: on her close-up his «…серьёзно?» had nobody to come from
        if (recall) panel({ .rect = { 0.4f, 0.62f, 0.6f, 0.38f }, .bg = img::irina::irina_call, .focus = { 0.6f, 0.4f } });
        else panel({ .rect = { 0.4f, 0.42f, 0.6f, 0.38f }, .bg = img::irina::irina_call, .focus = { 0.6455f, 0.5f }, .zoom = 1 });   // the taller row of the split page crops narrower: right, to keep his window in it (w16 e)
        co_await irina(Say { .text = "я ушла с работы", .at = Point { 0.6f, 0.05f }, .tailAt = Point { 0.3875f, 0.2125f } });
        co_await papik(Say { .text = "…серьёзно?", .at = Point { 0.475f, 0.475f }, .width = 0.35f, .tailAt = Point { 0.7125f, 0.3f } });   // under her line and left of his window: right of it, it stood in the passed zone; higher and in: level with her answer it read after it, and ran off the page (layout pass 1)
        KN_IF(L.moments.has(Moment::PAPIK_ASKED_IRINA_TO_SAY_IT_TO_HERSELF)) co_await irina(Say { .text = "ты спросил, могу ли я это себе сказать. смогла. вслух.", .at = Point { 0.32f, 0.8f }, .width = 0.5f, .tailAt = Point { 0.32f, 0.5f } });
        else KN_IF(L.moments.has(Moment::PAPIK_SAT_FIVE_MINUTES_WITH_IRINA)) co_await irina(Say { .text = "помнишь пять минут в машине? я их растянула.", .at = Point { 0.25f, 0.825f }, .width = 0.5f, .tailAt = Point { 0.125f, 0.4125f } });
        else KN_IF(L.moments.has(Moment::PAPIK_TOLD_IRINA_TO_QUIT)) co_await irina(Say { .text = "ты сказал «уйди оттуда». ну вот. довольный?", .at = Point { 0.32f, 0.83f }, .width = 0.5f, .tailAt = Point { 0.32f, 0.5f } });
        else KN_IF(L.moments.has(Moment::PAPIK_TOLD_IRINA_HE_DOESNT_KNOW_EITHER)) co_await irina(Say { .text = "ты сказал «я тоже не знаю». и я перестала делать вид.", .at = Point { 0.32f, 0.83f }, .width = 0.5f, .tailAt = Point { 0.32f, 0.5f } });
        else co_await irina(Say { .text = "ты в этот раз прыгнул. я тоже.", .at = Point { 0.32f, 0.8f }, .width = 0.5f, .tailAt = Point { 0.32f, 0.5f } });   // on her side, off his window; wider, so it stays clearly under his «…серьёзно?» and in the frame (layout pass 1)
        if (recall) panel({ .rect = { 0, 0.62f, 0.4f, 0.38f }, .bg = img::invitation::papik_face2, .focus = { 0.5f, 0.42f } });   // the thought under his chin: at 1.5 his face filled the frame (FaceZoneTest)
        else panel({ .rect = { 0.375f, 0.8f, 0.625f, 0.2f }, .bg = img::invitation::papik_face2, .focus = { 0.4079f, 0.443f }, .zoom = 1.219f });   // author's layout (--edit 2026-12-03)
        co_await papik(Say { .text = "Я — пример. Для старшей. Охуеть.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2425f, 0.5557f }, .width = 0.425f, .tailAt = Point { 0.6625f, 0.55f } });
    } else {
        // his question on his own face, read first on the right; her answer on hers (w3 I#5: over her head the tail of
        // «ну что, ушла?» pointed at Irina)
        panel({ .rect = { 0.6f, topH, 0.4f, midH }, .bg = img::invitation::papik_face2, .focus = { 0.5f, 0.42f } });   // the line under his chin (FaceZoneTest)
        // «ушла?» only if he told her to quit in ch6 («так уйди оттуда», world::workshop::IrinaLeave); otherwise he never spoke of it
        co_await papik(Say { .text = L.moments.has(Moment::PAPIK_TOLD_IRINA_TO_QUIT) ? "ну что, ушла?" : "как работа?", .at = Point { 0.62f, 0.9f }, .width = 0.7f, .tailAt = Point { 0.82f, 0.7f } });   // under his chin on the neck, off the fingers at it (w26 e)   // a little up, still under his chin: her answer on the left stood above it and was read first (w17 e)   // the question «я не ушла» answers (wave o)
        panel({ .rect = { 0, topH, 0.6f, midH }, .bg = img::irina::irina_call, .focus = { 0.3f, 0.38f }, .zoom = 2.f });
        // one joined chain under her face, the tail on the first only, to her mouth: two balloons with two tails overlapped
        // on her respirator (w25 e); in the taller frame of the split page her mouth is lower (w16 e)
        co_await irina(Say { .text = "я не ушла. отчёты по субботам.", .at = recall ? Point { 0.31f, 0.72f } : Point { 0.73f, 0.8f }, .width = 0.5f, .tailAt = recall ? Point { 0.62f, 0.5f } : Point { 0.6172f, 0.5054f } });
        co_await irina(Say { .text = "ну в целом норм", .at = recall ? Point { 0.27f, 0.9f } : Point { 0.3f, 0.9f }, .join = true, .width = 0.42f, .noTail = true });
    }

    const auto& kuniPhone = img::invitation::phone_irl_kuni;
    if (fading(L)) {
        // her hurt face, not the calm arms-crossed one of the four couples (full-w8-I2 p13)
        panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::invitation::phone_irl_kuni_hurt, .focus = { 0.51f, 0.45f }, .zoom = 1.4f });
        // 💀 SELF_LOW: she used to butt in on every call (wave w1 I#3)
        co_await narrate("Куня на телефоне. Весь звонок молчит. Раньше она бы уже влезла.");
    } else if (recall) {
        // IRL Irina never met her: he showed her Kuni on the phone once (the circle with Kuni in it is her world). The call is
        // on the laptop: a video call and Kuni on one phone read as a glitch (full-w7-G p10, both readers).
        // Irina's two lines on her own face, then the phone she means: from the phone-only frame with the tails off its edge,
        // «кто говорит?» (full-w8-I1 p10; full-w5-I1 p10 had them read as two speakers). A page of its own, the same art in
        // bigger frames: the third row of the call page was overloaded (w16 e)
        page();
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::irina::irina_call, .focus = { 0.46f, 0.38f }, .zoom = 1.4f });   // she and the cigarette a step left: in English the chain's lower balloon still met the tip (w28 e p47)   // her face left, the city right for her lines (and not the call page's crops, RepeatedFrameTest)
        co_await irina(Say { .text = "ты мне её тогда в телефоне показал…", .at = Point { 0.83f, 0.16f }, .width = 0.3f, .tailAt = Point { 0.43f, 0.45f } });   // a column over the city (w16 e)
        co_await irina(Say { .text = "она на тебя смотрела, как я на капот. когда получается.", .at = Point { 0.87f, 0.47f }, .join = true, .width = 0.3f, .noTail = true });   // further right and up: its lower left lay on the cigarette tip (w27 e p47)   // right and narrower, off her raised fingertips (w17 e)   // one chain with the first, one tail: two tails across her face (w16 e)
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = kuniPhone, .focus = { 0.51f, 0.45f } });
        co_await narrate("Звонок — на ноуте, Куня — на телефоне. Ирина её не видит.", Point { 0.17f, 0.25f }, 0.28f);   // after her lines it explains them; a column over the window, off the phone (w16 e)
    } else {
        if (quit) {
            panel({ .rect = { 0, 0.42f, 0.375f, 0.58f }, .bg = kuniPhone, .focus = { 0.5019f, 0.4353f }, .zoom = 1.1485f });
            co_await narrate("Звонок — на ноуте, Куня — на телефоне. Тихо. Ирина её не видит.", Point { 0.5968f, 0.15f });   // phone_irl_kuni has no Irina window (wave w1 I#4)
        } else {
            // under the whole call row (he stays: no split page): the left column of the quit page lay on her frame
            panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = kuniPhone, .focus = { 0.5f, 0.45f } });
            co_await narrate("Звонок — на ноуте, Куня — на телефоне. Тихо. Ирина её не видит.", Point { 0.78f, 0.5f }, 0.34f);
        }
    }

    if (!quit) {
        // «норм» used to end the talk; now he may answer it
        page();
        // his thought about her «норм» on the next page, on his own face (w4 new p10: over the call they lay on Irina)
        panel({ .rect = { 0, 0, 1, 0.26f }, .bg = img::invitation::papik_face2, .focus = { 0.5f, 0.42f }, .zoom = 1.2f });
        // one thought in two clouds that read in either order: the word and whose it is on the right, read first, what it
        // means on the left. Two whole thoughts side by side flipped between waves (full-w5-I2 p14, full-w6-G p11: both
        // readers took the right one, a conclusion, before the observation)
        co_await papik(Say { .text = "«Норм». Она так про всё говорит.", .kind = BubbleKind::THOUGHT, .at = Point { 0.865f, 0.4f }, .width = 0.25f, .tailAt = Point { 0.72f, 0.3f } });   // up right on the dark, the dots to his head: its edge lay on his cheek (w34 e p48)
        co_await papik(Say { .text = "Говорит «норм», когда не норм", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.5f }, .width = 0.28f, .tailAt = Point { 0.3168f, 0.7052f } });
        panel({ .rect = { 0, 0.26f, 1, 0.38f }, .bg = img::irina::irina_call, .focus = { 0.6f, 0.45f } });
        co_await narrate("Ирина ждёт. Сигарета в пальцах.", Point { 0.6f, 0.367f }, 0.26f);   // the setup of the choice on the call
        auto norm = co_await choose<beforeparty::irina::IrinaNorm>(L, {
            { .text = "«это не норм, Ир»", .pick = beforeparty::irina::IrinaNotNorm {} },
            { .text = "(промолчать)", .pick = beforeparty::irina::IrinaQuiet {} },
        });
        const bool answered = std::holds_alternative<beforeparty::irina::IrinaNotNorm>(norm);
        if (answered) {
            co_await papik(Say { .text = "это не норм, Ир.", .at = Point { 0.667f, 0.65f }, .tailAt = Point { 0.82f, 0.4f } });   // the tail up to him in the inset (w32 e p48)   // up, and her silence lower: level they read in either order (w17 e)   // from his self-view, not from her
            co_await narrate("Она долго молчит. Пепел растёт, она не затягивается.", Point { 0.25f, 0.93f });   // (w17 e)
        } else {
            co_await narrate("Он молчит. Она тоже.", Point { 0.25f, 0.85f });   // under his thoughts, at the bottom
        }
        panel({ .rect = { 0, 0.64f, 1, 0.36f }, .bg = img::irina::irina_call, .focus = { 0.3f, 0.35f }, .zoom = 2.f });
        if (answered) {
            co_await irina(Say { .text = "…да. не норм.", .at = Point { 0.8f, 0.15f }, .tailAt = Point { 0.54f, 0.175f } });
            co_await irina(Say { .text = "спасибо, что не сказал «держись»", .at = Point { 0.31f, 0.8f }, .tailAt = Point { 0.54f, 0.175f } });   // right, off the cigarette and her fingers (w32 e p48)
        } else {
            co_await narrate("Так проще обоим. Так было всегда.", Point { 0.25f, 0.85f });
        }
    }

    page();
    // one beat per row, top to bottom: her line, his «…заметила.», her two lines, his thoughts. Side by side, his face on the
    // right was read before her lines by one reader and after them by the other, and «я тоже тяну» right under «твоя тачка»
    // made the hood line read as his, answered by her (full-w7-H p12, full-w7-I1 p12, full-w7-I2 p15: five readers). Whose
    // hood: «твоя тачка» said plainly (w3 G#6, I#2); no self-view inset (full-w6-G p12: it read as a panel of its own).
    // «кто кому красит капот» (full-w8-H p12, both readers, the ch4 Saturdays out of sight): his car, their Saturdays, said
    // the rows a bit taller at the top and in the middle (layout pass 1): her long first line in English ran off the page top,
    // and her two lines below it were almost on one level
    // her face on the left, the line over the city on the right: centred, the box lay on her face (author 2026-11-21)
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::irina::irina_call, .focus = { 0.62f, 0.3f }, .zoom = 1.45f });   // her lines and his slit take the page, his thoughts the next one: ten texts in five frames were a pile (w17 e)
    // two balloons of one chain, one under the other between her face and his window: one tall oval lay over half the
    // frame, and in English the page top cut it (w16 e)
    KN_RECALLS(L, Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH, "«капот твоего американца третий месяц красим»: he went to the workshop in ch6");
    co_await irina(Say { .text = "капот твоего американца третий месяц красим.", .at = Point { 0.45f, 0.23f }, .width = 0.34f, .tailAt = Point { 0.22f, 0.3f } });   // (w16 e)   // a column (w17 e)
    co_await irina(Say { .text = "там работы на неделю. ты специально тянешь.", .at = Point { 0.425f, 0.725f }, .join = true, .width = 0.34f, .target = "papik", .tailAt = Point { 0.4375f, 0.2375f } });   // (w16 e)   // a column (w17 e)
    // his eyes in a slanted strip: caught, the beat between her line and her confession
    // the rows vary: a thin slit for the eyes, his fear the tallest frame of the page (full-w8-G p12, both readers: five
    // equal strips had no rhythm)
    panel({ .rect = { 0, 0.4f, 1, 0.14f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 0.7f }, { 0, 1 } }, .bg = img::irina::papik_face2_flat_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f });   // flat: caught (and not the third page of papik_face2, RepeatedFrameTest)
    co_await papik(Say { .text = "…заметила", .at = Point { 0.12f, 0.5f }, .tailAt = Point { 0.2375f, 0.7819f } });   // on his temple, off the eye (author 2026-11-21)
    panel({ .rect = { 0, 0.498f, 1, 0.502f }, .quad = { { 0, 0.084f }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::irina::irina_call_ask, .focus = { 0.56f, 0.3f }, .zoom = 1.3f });   // wider: in the taller frame the 1.5 crop cut her out (w17 e)   // her face on the left, her lines on the right; into the camera, the same call frame stood on the two pages before (Story.NoFrameIsStuckForThreePages)
    co_await irina(Say { .text = "я тоже тяну. молча. мне эти субботы нужнее капота.", .at = Point { 0.5f, 0.24f }, .width = 0.3f, .tailAt = Point { 0.3595f, 0.4022f } });   // a column in the bigger frame (w17 e)   // between her face and his inset: on the right it lay on his face
    co_await irina(Say { .text = "а эту свою… в телефоне… тоже не докрашиваешь?", .at = Point { 0.5f, 0.7f }, .join = true, .width = 0.3f, .tailAt = Point { 0.5125f, 0.3125f } });   // a column inside its frame: the strip spilled into the frame below (w17 e)   // off her chin (author 2026-11-21)   // narrower: the strip; no room for a column or a chain under the line above in this low frame (w16 e)
    // his thought and his line on his face, her answers back on hers (reader review 2026-11-13)
    page();   // his answer gets a page of its own, the frames bigger (w17 e)
    panel({ .rect = { 0, 0, 1, 0.58f }, .bg = img::irina::papik_face2_flat, .focus = { 0.5f, 0.45f }, .zoom = 1.15f });
    co_await papik(Say { .text = "persona.md. Сорок версий. Стираю и пишу заново.", .kind = BubbleKind::THOUGHT, .at = Point { 0.82f, 0.18f }, .width = 0.3f, .tailAt = Point { 0.6264f, 0.224f } });   // her question lands on the prologue; narrower: it ran off the page right (layout pass 2)
    co_await papik(Say { .text = "Докрасим — и повода ходить не будет", .kind = BubbleKind::THOUGHT, .at = Point { 0.18f, 0.28f }, .width = 0.28f, .tailAt = Point { 0.38f, 0.25f } });   // up left on the window: low right it lay on his fingers at the chin (w20 e)
   // (w17 e)   // (layout pass 3: lower, off the first cloud) whose fear (i1); in from the page edge (layout pass 2)
    auto hood = co_await choose<beforeparty::irina::Hood>(L, {
        { .text = "«давай докрасим. а по субботам — просто так»", .pick = beforeparty::irina::HoodPaint {} },
        { .text = "«ещё месяц»", .pick = beforeparty::irina::HoodMonth {} },
    });
    if (std::holds_alternative<beforeparty::irina::HoodPaint>(hood)) {
        // clearly under his fear, said aloud after it (full-w5-I2 p15: level with the cloud, read in either order)
        co_await papik(Say { .text = "давай докрасим. а по субботам — просто так.", .at = Point { 0.16f, 0.8f }, .width = 0.3f, .tailAt = Point { 0.2759f, 0.6314f } });   // the tail up to his jaw over the knuckles: aimed right it pointed at the hand at his chin (w28 e p51)   // (w17 e)   // lower and wider: its top level with the cloud «Докрасим…» it answers, it read first (w16 e)
        panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = img::irina::irina_call_smile, .focus = { 0.36f, 0.35f }, .zoom = 2.f });   // her first smile of the call, not the third page of its frame
        co_await irina(Say { .text = "просто так, значит. без капота.", .at = Point { 0.8492f, 0.225f }, .tailAt = Point { 0.6625f, 0.3625f } });
        co_await irina(Say { .text = "…ладно. в субботу последний слой.", .at = Point { 0.15f, 0.775f }, .width = 0.3f, .tailAt = Point { 0.325f, 0.6375f } });   // wider and up, off the cigarette (w32 e p51)
    } else {
        co_await papik(Say { .text = "ещё месяц", .at = Point { 0.24f, 0.8f }, .tailAt = Point { 0.3705f, 0.7451f } });
        panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = img::irina::irina_call_smile, .focus = { 0.36f, 0.35f }, .zoom = 2.f });   // her first smile of the call, not the third page of its frame
        co_await irina(Say { .text = "ещё месяц", .at = Point { 0.8f, 0.22f }, .tailAt = Point { 0.6125f, 0.4625f } });   // right, off its tail: the tail ended inside the balloon (TAILLESS, w20 e)
        co_await narrate("Оба знают, что не месяц. Оба не против.", Point { 0.2f, 0.64f }, 0.36f);   // wider and up: in English it ran off the page bottom (layout pass 1)
    }
    co_return hood;
}

}   // namespace story

// one branch per sandbox: glued together they read to a reviewer as one call told twice
KN_SANDBOX(c7_irina) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);   // AirbrushGo
    co_await story::c7Irina(L, story::world::wedding::Result { .airbrush = story::world::workshop::AirbrushGo { .lap = story::world::workshop::LapStay {} } }, true);
}

KN_SANDBOX(c7_irina_stay) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);   // AirbrushGo
    co_await story::c7Irina(L, story::world::wedding::Result { .airbrush = story::world::workshop::AirbrushGo { .lap = story::world::workshop::LapBack {} } }, false);
}

// she stayed, but he had told her «так уйди оттуда» in ch6: his «ну что, ушла?»
KN_SANDBOX(c7_irina_stay_told) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);   // AirbrushGo
    L.apply(story::world::workshop::IrinaLeave {});
    co_await story::c7Irina(L, story::world::wedding::Result { .airbrush = story::world::workshop::AirbrushGo { .lap = story::world::workshop::LapBack {} } }, false);
}
