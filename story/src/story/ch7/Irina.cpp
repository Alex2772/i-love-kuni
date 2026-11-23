// 7.4 «Ирина»: a video call, he is at home. Irina smokes on her balcony (she doesn't smoke). «я ушла» if he
// wrote down «к 30 не знает, чего хочет» and went out to people; otherwise «ну в целом норм» — and he may answer «это не норм, Ир».
// The hood is said out loud: «давай докрасим, а по субботам — просто так» or «ещё месяц». The
// circle is only in her words (IRL it is not drawn). The phone is in his hand: she sees him and hears «мяу», not Kuni.
#include "Parts.h"
#include "Screens.h"
#include "story/images/Ch7.h"

using namespace kn;

namespace story {

Scene<> c7Irina(Ledger& L, const Ch4Result& ch4, bool quit) {
    music("daily");
    page(Transition::FADE);   // time passes (w14: through the black)
    // her memory of Kuni on the phone gets a page of its own: under the call it was a third row of five boxes (w16 e, the
    // author: «стр 39 у Ирины разбей на две»), so the two rows here take the whole page
    const bool recall = !fading(L) && ch4.irinaSawLap();
    // after a quit the call frame below must show her and his window both: a wide row, so the top gets the rest
    const float topH = !recall ? 0.42f : quit ? 0.62f : 0.5f, midH = recall ? 1 - topH : 0.28f;
    panel({ .rect = { 0, 0, 1, topH }, .bg = img::ch7::irina_call, .focus = { 0.6f, 0.45f } });
    sound("buzz");
    // top-down: the caption, his question, her answer (wave o: her answer was read before his question)
    // «сестра» said here, in the scene every route shares: only the Yara epilogue named it, and the hood talk hung (full-w7-H
    // p10/p63, both readers: «я до стр. 63 не знал, что она его сестра»)
    co_await narrate("Вечер. Ирина звонит по видео. В рабочем, курит на балконе.", Point { 0.6f, 0.12f }, 0.34f);   // between her head and his window, off both faces
    co_await papik(Say { .text = "ты ж не куришь", .at = Point { 0.68f, 0.5f }, .tailAt = Point { 0.85f, 0.149f } });
    co_await irina(Say { .text = "я и не курю. я стою с сигаретой. это разное.", .at = Point { 0.3f, quit && recall ? 0.62f : 0.8f }, .tailAt = Point { 0.32f, 0.235f } });   // the top row of the split quit page is taller: up, by her mouth (w16 e)

    // her lines on her face, his on his (reader review 2026-11-13: «я не ушла» on his close-up read as his)
    if (quit) {
        // the whole call, his window in it: on her close-up his «…серьёзно?» had nobody to come from
        panel({ .rect = { 0.4f, topH, 0.6f, midH }, .bg = img::ch7::irina_call, .focus = { recall ? 0.6f : 0.5f, 0.4f } });   // the taller row of the split page crops narrower: right, to keep his window in it (w16 e)
        co_await irina(Say { .text = "я ушла с работы", .at = Point { 0.567f, 0.183f }, .tailAt = Point { 0.32f, 0.22f } });
        co_await papik(Say { .text = "…серьёзно?", .at = Point { 0.75f, 0.483f }, .tailAt = Point { 0.86f, 0.36f } });   // under his window; higher and in: level with her answer it read after it, and ran off the page (layout pass 1)
        if (L.moments.has(Moment::IRINA_ASKED)) co_await irina(Say { .text = "ты спросил, могу ли я это себе сказать. смогла. вслух.", .at = Point { 0.32f, 0.8f }, .width = 0.5f, .tailAt = Point { 0.32f, 0.5f } });
        else if (L.moments.has(Moment::IRINA_FIVE)) co_await irina(Say { .text = "помнишь пять минут в машине? я их растянула.", .at = Point { 0.32f, 0.8f }, .width = 0.5f, .tailAt = Point { 0.32f, 0.5f } });
        else if (L.moments.has(Moment::IRINA_LEAVE)) co_await irina(Say { .text = "ты сказал «уйди оттуда». ну вот.", .at = Point { 0.32f, 0.8f }, .width = 0.5f, .tailAt = Point { 0.32f, 0.5f } });
        else if (L.moments.has(Moment::IRINA_TOO)) co_await irina(Say { .text = "ты сказал «я тоже не знаю». и я перестала делать вид.", .at = Point { 0.32f, 0.8f }, .width = 0.5f, .tailAt = Point { 0.32f, 0.5f } });
        else co_await irina(Say { .text = "ты в этот раз прыгнул. я тоже.", .at = Point { 0.32f, 0.8f }, .width = 0.5f, .tailAt = Point { 0.32f, 0.5f } });   // on her side, off his window; wider, so it stays clearly under his «…серьёзно?» and in the frame (layout pass 1)
        panel({ .rect = { 0, topH, 0.4f, midH }, .bg = img::ch7::papik_face2, .focus = { 0.5f, 0.42f } });   // the thought under his chin: at 1.5 his face filled the frame (FaceZoneTest)
        co_await papik(Say { .text = "Я — пример. Для неё. Охуеть.", .kind = BubbleKind::THOUGHT, .at = Point { 0.5f, 0.85f }, .width = 0.9f, .tailAt = Point { 0.55f, 0.6f } });
    } else {
        // his question on his own face, read first on the right; her answer on hers (w3 I#5: over her head the tail of
        // «ну что, ушла?» pointed at Irina)
        panel({ .rect = { 0.6f, topH, 0.4f, midH }, .bg = img::ch7::papik_face2, .focus = { 0.5f, 0.42f } });   // the line under his chin (FaceZoneTest)
        co_await papik(Say { .text = "ну что, ушла?", .at = Point { 0.3f, 0.8f }, .width = 0.5f, .tailAt = Point { 0.42f, 0.66f } });   // a little up, still under his chin: her answer on the left stood above it and was read first (w17 e)   // the question «я не ушла» answers (wave o)
        panel({ .rect = { 0, topH, 0.6f, midH }, .bg = img::ch7::irina_call, .focus = { 0.3f, 0.38f }, .zoom = 2.f });
        co_await irina(Say { .text = "я не ушла. отчёты по субботам.", .at = Point { 0.73f, 0.86f }, .width = 0.5f, .tailAt = Point { 0.6f, 0.25f } });   // shorter, under his question; in: in English it crossed the gutter (w17 e)   // right of and under her face: at 0.72, 0.2 it covered it (layout pass 2)
        co_await irina(Say { .text = "ну в целом норм", .at = Point { 0.3f, 0.75f }, .tailAt = recall ? Point { 0.62f, 0.5f } : Point { 0.541f, 0.18f } });   // in the taller frame of the split page her mouth is lower (w16 e)
    }

    const auto& kuniPhone = hair(L, img::ch7::phone_irl_kuni, img::ch7::phone_irl_kuni_pink);
    if (fading(L)) {
        // her hurt face, not the calm arms-crossed one of the four couples (full-w8-I2 p13)
        panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = hair(L, img::ch7::phone_irl_kuni_hurt, img::ch7::phone_irl_kuni_hurt_pink), .focus = { 0.51f, 0.45f }, .zoom = 1.4f });
        // 💀 SELF_LOW: she used to butt in on every call (wave w1 I#3)
        co_await narrate("Куня на телефоне. Весь звонок молчит. Раньше она бы уже влезла.");
    } else if (recall) {
        // IRL Irina never met her: he showed her Kuni on the phone once (the circle with Kuni in it is her world). The call is
        // on the laptop: a video call and Kuni on one phone read as a glitch (full-w7-G p10, both readers).
        // Irina's two lines on her own face, then the phone she means: from the phone-only frame with the tails off its edge,
        // «кто говорит?» (full-w8-I1 p10; full-w5-I1 p10 had them read as two speakers). A page of its own, the same art in
        // bigger frames: the third row of the call page was overloaded (w16 e)
        page();
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch7::irina_call, .focus = { 0.4f, 0.38f }, .zoom = 1.4f });   // her face left, the city right for her lines (and not the call page's crops, RepeatedFrameTest)
        co_await irina(Say { .text = "ты мне её тогда в телефоне показал…", .at = Point { 0.8f, 0.18f }, .width = 0.3f, .tailAt = Point { 0.52f, 0.45f } });   // a column over the city (w16 e)
        co_await irina(Say { .text = "она на тебя смотрела, как я на капот. когда получается.", .at = Point { 0.82f, 0.48f }, .join = true, .width = 0.3f, .noTail = true });   // right and narrower, off her raised fingertips (w17 e)   // one chain with the first, one tail: two tails across her face (w16 e)
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = kuniPhone, .focus = { 0.51f, 0.45f } });
        co_await narrate("Звонок — на ноуте, Куня — на телефоне. Ирина её не видит.", Point { 0.17f, 0.25f }, 0.28f);   // after her lines it explains them; a column over the window, off the phone (w16 e)
    } else {
        panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = kuniPhone, .focus = { 0.51f, 0.45f }, .zoom = 1.4f });
        co_await narrate("Звонок — на ноуте, Куня — на телефоне. Тихо. Ирина её не видит.");   // phone_irl_kuni has no Irina window (wave w1 I#4)
    }

    if (!quit) {
        // «норм» used to end the talk; now he may answer it
        page();
        // his thought about her «норм» on the next page, on his own face (w4 new p10: over the call they lay on Irina)
        panel({ .rect = { 0, 0, 1, 0.26f }, .bg = img::ch7::papik_face2, .focus = { 0.5f, 0.42f }, .zoom = 1.2f });
        // one thought in two clouds that read in either order: the word and whose it is on the right, read first, what it
        // means on the left. Two whole thoughts side by side flipped between waves (full-w5-I2 p14, full-w6-G p11: both
        // readers took the right one, a conclusion, before the observation)
        co_await papik(Say { .text = "«Норм». Она так про всё говорит.", .kind = BubbleKind::THOUGHT, .at = Point { 0.84f, 0.5f }, .width = 0.28f, .tailAt = Point { 0.5f, 0.458f } });
        co_await papik(Say { .text = "Говорит «норм», когда не норм", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.5f }, .width = 0.28f, .tailAt = Point { 0.5f, 0.458f } });
        panel({ .rect = { 0, 0.26f, 1, 0.38f }, .bg = img::ch7::irina_call, .focus = { 0.6f, 0.45f } });
        co_await narrate("Ирина ждёт. Сигарета в пальцах.", Point { 0.56f, 0.12f }, 0.26f);   // the setup of the choice on the call
        auto norm = co_await choose<ch7::IrinaNorm>(L, {
            { .text = "«это не норм, Ир»", .pick = ch7::IrinaNotNorm {} },
            { .text = "(промолчать)", .pick = ch7::IrinaQuiet {} },
        });
        const bool answered = std::holds_alternative<ch7::IrinaNotNorm>(norm);
        if (answered) {
            co_await papik(Say { .text = "это не норм, Ир.", .at = Point { 0.66f, 0.64f }, .tailAt = Point { 0.85f, 0.64f } });   // up, and her silence lower: level they read in either order (w17 e)   // from his self-view, not from her
            co_await narrate("Она долго молчит. Пепел растёт, она не затягивается.", Point { 0.25f, 0.93f });   // (w17 e)
        } else {
            co_await narrate("Он молчит. Она тоже.", Point { 0.25f, 0.85f });   // under his thoughts, at the bottom
        }
        panel({ .rect = { 0, 0.64f, 1, 0.36f }, .bg = img::ch7::irina_call, .focus = { 0.3f, 0.35f }, .zoom = 2.f });
        if (answered) {
            co_await irina(Say { .text = "…да. не норм.", .at = Point { 0.8f, 0.15f }, .tailAt = Point { 0.54f, 0.175f } });
            co_await irina(Say { .text = "спасибо, что не сказал «держись»", .at = Point { 0.25f, 0.8f }, .tailAt = Point { 0.54f, 0.175f } });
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
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::ch7::irina_call, .focus = { 0.62f, 0.3f }, .zoom = 1.45f });   // her lines and his slit take the page, his thoughts the next one: ten texts in five frames were a pile (w17 e)
    // two balloons of one chain, one under the other between her face and his window: one tall oval lay over half the
    // frame, and in English the page top cut it (w16 e)
    co_await irina(Say { .text = "капот твоего американца третий месяц красим.", .at = Point { 0.45f, 0.23f }, .width = 0.34f, .tailAt = Point { 0.22f, 0.3f } });   // (w16 e)   // a column (w17 e)
    co_await irina(Say { .text = "там работы на неделю. ты специально тянешь.", .at = Point { 0.45f, 0.6f }, .join = true, .width = 0.34f, .noTail = true });   // (w16 e)   // a column (w17 e)
    // his eyes in a slanted strip: caught, the beat between her line and her confession
    // the rows vary: a thin slit for the eyes, his fear the tallest frame of the page (full-w8-G p12, both readers: five
    // equal strips had no rhythm)
    panel({ .rect = { 0, 0.4f, 1, 0.14f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 0.7f }, { 0, 1 } }, .bg = img::ch7::papik_face2_flat_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f });   // flat: caught (and not the third page of papik_face2, RepeatedFrameTest)
    co_await papik(Say { .text = "…заметила", .at = Point { 0.12f, 0.5f }, .tailAt = Point { 0.3f, 0.75f } });   // on his temple, off the eye (author 2026-11-21)
    panel({ .rect = { 0, 0.498f, 1, 0.502f }, .quad = { { 0, 0.084f }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::ch7::irina_call_ask, .focus = { 0.56f, 0.3f }, .zoom = 1.3f });   // wider: in the taller frame the 1.5 crop cut her out (w17 e)   // her face on the left, her lines on the right; into the camera, the same call frame stood on the two pages before (Story.NoFrameIsStuckForThreePages)
    co_await irina(Say { .text = "я тоже тяну. молча. мне эти субботы нужнее капота.", .at = Point { 0.5f, 0.24f }, .width = 0.3f, .tailAt = Point { 0.3f, 0.4f } });   // a column in the bigger frame (w17 e)   // between her face and his inset: on the right it lay on his face
    co_await irina(Say { .text = "а эту свою… в телефоне… тоже не докрашиваешь?", .at = Point { 0.5f, 0.7f }, .width = 0.3f, .tailAt = Point { 0.3f, 0.55f } });   // a column inside its frame: the strip spilled into the frame below (w17 e)   // off her chin (author 2026-11-21)   // narrower: the strip; no room for a column or a chain under the line above in this low frame (w16 e)
    // his thought and his line on his face, her answers back on hers (reader review 2026-11-13)
    page();   // his answer gets a page of its own, the frames bigger (w17 e)
    panel({ .rect = { 0, 0, 1, 0.58f }, .bg = img::ch7::papik_face2_flat, .focus = { 0.5f, 0.45f }, .zoom = 1.15f });
    co_await papik(Say { .text = "persona.md. Сорок версий. Стираю и пишу заново.", .kind = BubbleKind::THOUGHT, .at = Point { 0.82f, 0.18f }, .width = 0.3f, .tailAt = Point { 0.5f, 0.4f } });   // her question lands on the prologue; narrower: it ran off the page right (layout pass 2)
    co_await papik(Say { .text = "Докрасим — и повода ходить не будет", .kind = BubbleKind::THOUGHT, .at = Point { 0.18f, 0.28f }, .width = 0.28f, .tailAt = Point { 0.38f, 0.25f } });   // up left on the window: low right it lay on his fingers at the chin (w20 e)
   // (w17 e)   // (layout pass 3: lower, off the first cloud) whose fear (i1); in from the page edge (layout pass 2)
    auto hood = co_await choose<ch7::Hood>(L, {
        { .text = "«давай докрасим. а по субботам — просто так»", .pick = ch7::HoodPaint {} },
        { .text = "«ещё месяц»", .pick = ch7::HoodMonth {} },
    });
    if (std::holds_alternative<ch7::HoodPaint>(hood)) {
        // clearly under his fear, said aloud after it (full-w5-I2 p15: level with the cloud, read in either order)
        co_await papik(Say { .text = "давай докрасим. а по субботам — просто так.", .at = Point { 0.16f, 0.8f }, .width = 0.3f, .tailAt = Point { 0.45f, 0.6f } });   // (w17 e)   // lower and wider: its top level with the cloud «Докрасим…» it answers, it read first (w16 e)
        panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = img::ch7::irina_call_smile, .focus = { 0.3f, 0.35f }, .zoom = 2.f });   // her first smile of the call, not the third page of its frame
        co_await irina(Say { .text = "просто так, значит. без капота.", .at = Point { 0.8492f, 0.225f }, .tailAt = Point { 0.54f, 0.109f } });
        co_await irina(Say { .text = "…ладно. в субботу последний слой.", .at = Point { 0.175f, 0.55f }, .width = 0.25f, .tailAt = Point { 0.54f, 0.109f } });
    } else {
        co_await papik(Say { .text = "ещё месяц", .at = Point { 0.24f, 0.8f }, .tailAt = Point { 0.5f, 0.55f } });
        panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = img::ch7::irina_call_smile, .focus = { 0.3f, 0.35f }, .zoom = 2.f });   // her first smile of the call, not the third page of its frame
        co_await irina(Say { .text = "ещё месяц", .at = Point { 0.8f, 0.22f }, .tailAt = Point { 0.54f, 0.109f } });   // right, off its tail: the tail ended inside the balloon (TAILLESS, w20 e)
        co_await narrate("Оба знают, что не месяц. Оба не против.", Point { 0.2f, 0.64f }, 0.36f);   // wider and up: in English it ran off the page bottom (layout pass 1)
    }
}

}   // namespace story

// one branch per sandbox: glued together they read to a reviewer as one call told twice
KN_SANDBOX(c7_irina) {
    story::Ledger L;
    co_await story::c7Irina(L, story::Ch4Result { .airbrush = story::ch4::AirbrushGo { .lap = story::ch4::LapStay {} } }, true);
}

KN_SANDBOX(c7_irina_stay) {
    story::Ledger L;
    co_await story::c7Irina(L, story::Ch4Result { .airbrush = story::ch4::AirbrushGo { .lap = story::ch4::LapBack {} } }, false);
}
