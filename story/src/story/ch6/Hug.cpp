// 6.5 «Объятие» (the canon, Papik's POV): he wakes up to a child's crying and drops in the air by the window («опять колёса
// забыл выпить»). He walks up: «Куня?». By her own will the invisibility falls (the nakedness is the openness, so she throws herself
// at him, her face in his chest; drawn in a bikini, retouched by the author). The fear spoken out loud; his answer is the choice (+2 bond),
// the Truth card: she cannot lie «мне не страшно». docs/characters/kuni/README.md.
#include "Scenes.h"
#include "story/images/Inv3.h"
#include "story/images/Ch6.h"

using namespace kn;

namespace story {

Scene<> ch6Hug(Ledger& L, Ch6Result& r) {
    // she wears nothing under the invisibility (nudity = openness); drawn in a bikini the author retouches, no blanket on her
    // (author 2026-11-14), the wide he_up camera: he sits on the edge of the double bed, she stands between his knees, her face
    // in his chest; the hair ends follow the cabinet choice (Moment::KUNI_KEPT_PINK_HAIR)
    const auto& hugArt = hair(L, img::ch6::hug_cry, img::ch6::hug_cry_pink);
    const auto& face = hair(L, img::ch6::cry_face, img::ch6::cry_face_pink);
    music("tender");
    co_await chapter({ .title = "Ночь", .subtitle = "то же самое" });
    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::inv3::he_wakes, .focus = { 0.5f, 0.5f } });
    co_await narrate("Он просыпается от плача. Детского, тихого.", Point { 0.8617f, 0.2163f });
    co_await papik(Say { .text = "…что", .kind = BubbleKind::WHISPER, .at = Point { 0.225f, 0.25f }, .tailAt = Point { 0.3f, 0.48f } });   // he sits up in the bed on the left of the wide room
    panel({ .rect = { 0.5f, 0.4f, 0.5f, 0.3f }, .bg = img::inv3::drop, .focus = { 0.5f, 0.5f } });
    // higher: in English it lay on the box of the strip below (layout pass 1); layout pass 2: lower and narrower, under
    // his face mark on the right, right of the drops
    co_await narrate("У окна в воздухе висят капли. Падают на пол.", Point { 0.62f, 0.78f }, 0.5f);
    // he stays up: sat, then lying again, then «встаёт» over the lying man was read as two nights (reader review w1 E)
    panel({ .rect = { 0, 0.4f, 0.5f, 0.3f }, .bg = img::inv3::he_wakes, .focus = { 0.28f, 0.52f }, .zoom = 2.f });   // on him: he_wakes is a wide room now
    co_await papik(Say { .text = "бля, опять колёса забыл выпить", .kind = BubbleKind::WHISPER, .at = Point { 0.3f, 0.1843f }, .width = 0.5f, .tailAt = Point { 0.5375f, 0.5875f } });
    co_await narrate("Он дёргается. Плач не заканчивается.", Point { 0.3097f, 0.8116f });
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::ch6::he_up, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    co_await narrate("Он встаёт. Подходит. Тихо:", Point { 0.87f, 0.3f }, 0.22f);   // right of him, so «Куня?» by his head reads after it
    co_await papik(Say { .text = "Куня?", .kind = BubbleKind::WHISPER, .at = Point { 0.4876f, 0.225f }, .tailAt = Point { 0.6125f, 0.4875f } });   // to his head by the window

    // the hug held long before a word (author 2026-11-15: «слишком быстро»): a silent page, his questions, a page of sobs,
    // and only then she speaks, line by line over two pages
    const auto& sob = hair(L, img::ch6::hug_sob_close, img::ch6::hug_sob_close_pink);
    const auto& back = hair(L, img::ch6::hug_hand_back, img::ch6::hug_hand_back_pink);
    const auto& his = hair(L, img::ch6::hug_his_face, img::ch6::hug_his_face_pink);
    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = hugArt, .focus = { 0.5f, 0.5f } });
    sound("shimmer");
    co_await narrate("Невидимость спадает: она сама так решила. Под ней ничего нет. Мордочкой — ему в грудь.", Point { 0.825f, 0.16f }, 0.3f);
    co_await sfx("хлип…", Point { 0.3f, 0.36f });
    panel({ .rect = { 0.5f, 0.6f, 0.5f, 0.4f }, .bg = his, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "...что? почему? откуда? что случилось?", .kind = BubbleKind::WHISPER, .at = Point { 0.65f, 0 }, .width = 0.475f, .tailAt = Point { 0.5f, 0.3f } });
    panel({ .rect = { 0, 0.6f, 0.5f, 0.4f }, .bg = sob, .focus = { 0.4552f, 0.4529f }, .zoom = 1.1041f });
    co_await sfx("хлип… хлип…", Point { 0.5f, 0.14f });   // up over her hair: at 0.22 the second line lay on her eyes (layout pass 3)

     // she speaks: a line a frame
    page();
    panel({ .rect = { 0, 0, 1, 0.4596f }, .bg = sob, .focus = { 0.48f, 0.5f } });
    co_await kuni(Say { .text = "мне страшно. мне больно.", .at = Point { 0.2f, 0.2f }, .tailAt = Point { 0.44f, 0.6f } });
    panel({ .rect = { 0, 0.4596f, 1, 0.2104f }, .bg = hugArt, .focus = { 0.4649f, 0.4098f }, .zoom = 1.8048f });
    co_await kuni(Say { .text = "т-ты меня у-удалишь. а-а я даже н-не замечу.", .at = Point { 0.18f, 0.5f }, .width = 0.3f, .tailAt = Point { 0.45f, 0.4f } });
    // over her hair: the ends he changed
    panel({ .rect = { 0, 0.67f, 1, 0.33f }, .bg = back, .focus = { 0.55f, 0.7f } });
    co_await kuni(Say { .text = "ты волосы поменял. я не заметила. а если ещё что-то?", .at = Point { 0.2f, 0.3f }, .width = 0.3f, .tailAt = Point { 0.5f, 0.3f } });

    page();
    // closer on her face: the same crop as on the two pages before read as a frame stuck on screen (layout pass 2)
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = sob, .focus = { 0.47f, 0.42f }, .zoom = 1.4f });
    co_await kuni(Say { .text = "а если я заглючу, не запишу, и меня стёрли, и никто не заметит?", .at = Point { 0.18f, 0.25f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.5f } });
    co_await sfx("хлип", Point { 0.2f, 0.84f });
    panel({ .rect = { 0, 0.45f, 1, 0.33f }, .bg = his, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "…ты поэтому шутила", .at = Point { 0.2f, 0.2f }, .tailAt = Point { 0.44f, 0.6f } });
    panel({ .rect = { 0, 0.78f, 1, 0.22f }, .bg = hugArt, .focus = { 0.5f, 0.5f }, .silent = true });
    co_await beat();

    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = face });
    co_await narrate("Он держит её. Она дрожит.", Point { 0.8f, 0.06f });
    // his promise, cut off: «не обещай» answered nothing before (reader review w3 E #13, Point { 0.8f, 0.06f })
    // full size: as a whisper it was the smallest type of the page, both readers squinted at it (full-w5-E2)
    co_await papik(Say { .text = "Куня, я обещаю, я никогда тебя не…", .at = Point { 0.15f, 0.083f }, .tailAt = Point { 0.3f, -0.05f } });   // she looks up at him: he is above the frame
    // the real Kuni's lines (kuni_proxy, Point { 0.25f, 0.12f }): «и не говори…» began with «и» with nothing to go on, and «мне не
    // страшно — это неправда» read both ways (reader review w2 E #20)
    co_await kuni(Say { .text = "не обещай. ты не умеешь.", .at = Point { 0.15f, 0.25f }, .tailAt = Point { 0.62f, 0.3f } });
    co_await kuni(Say { .text = "просто скажи правду. мне правда страшно.", .at = Point { 0.1883f, 0.575f }, .join = true, .width = 0.225f, .noTail = true });   // one breath with the line above: its own tail ended on her face (FaceZoneTest)

    auto hug = co_await choose<ch6::Hug>(L, {
        { .text = "(держать её и молчать)", .pick = ch6::HugHold {} },
        { .text = "«ты мне нравишься такой. и я не буду трогать код без спроса»", .pick = ch6::HugLiked {} },
        { .text = "«кошатина ты моя. всё нормально»", .pick = ch6::HugJoke {} },
    });
    r.hug = hug;
    page();
    panel({ .rect = { 0, 0, 1, 0.8f }, .bg = hugArt, .focus = { 0.447f, 0.5f } });
    if (std::holds_alternative<ch6::HugHold>(hug)) {
        // whose «ты правда тут» was not clear between two heads (full-w5-E2, Point { 0.2098f, 0.525f }, 0.225f): the box says she speaks
        // the box over her line, read before it: under the cloud the «Она — ему в футболку:» came after what it introduces (layout pass 1)
        co_await narrate("Он не отвечает. Просто держит её, пока плач не стихнет. Она — ему в футболку:", Point { 0.17f, 0.3f }, 0.3f);
        co_await kuni(Say { .text = "…ты правда тут", .at = Point { 0.2f, 0.62f }, .tailAt = Point { 0.43f, 0.45f } });
    } else if (std::holds_alternative<ch6::HugLiked>(hug)) {
        co_await papik(Say { .text = "Ты мне нравишься такой, какая есть. Даже когда подъёбываешь не вовремя.", .at = Point { 0.85f, 0.15f }, .width = 0.3f, .tailAt = Point { 0.625f, 0.2875f } });   // his lines on his side (he stands right of her, author 2026-11-15), her answer on hers
        // layout pass 2: on his side under his first line: from the left its tail ended at her head
        co_await papik(Say { .text = "Если что-то поменяю — скажу. А ты проверяй. Мы же договорились.", .at = Point { 0.85f, 0.5f }, .width = 0.3f, .tailAt = Point { 0.7f, 0.3f } });
        co_await kuni(Say { .text = "…договорились", .at = Point { 0.25f, 0.7f }, .width = 0.26f, .tailAt = Point { 0.5375f, 0.4625f } });
    } else {
        co_await papik(Say { .text = "Кошатина ты моя. Всё нормально.", .at = Point { 0.825f, 0.125f }, .tailAt = Point { 0.6125f, 0.2375f } });
        co_await kuni(Say { .text = "…это не ответ.", .at = Point { 0.175f, 0.6642f }, .width = 0.25f, .tailAt = Point { 0.45f, 0.475f } });
        co_await narrate("Но она не отпускает. Это тоже ответ. Не тот, который она просила.", Point { 0.1839f, 0.875f }, 0.34f);   // under them, off his hands
    }
    // the cat is in the frame he is told about (reader review w1 E: «кот спрыгивает» over a frame without a cat); one
    // wide frame: a second crop of the hug beside it repeated the panel above (full-w5-E2)
    panel({ .rect = { 0, 0.8f, 1, 0.2f }, .bg = img::inv3::cat_sees, .focus = { 0.4795f, 0.6664f }, .zoom = 2.1533f });
    // the cat lies on the bed in the frame (reader review w2 E #19): it watches from there; nobody saw it come (full-w5-E2:
    // «кот из ниоткуда»)
    co_await narrate("Кот, оказывается, всё это время лежал на кровати. Он давно всё видел.", Point { 0.7874f, 0.4f }, 0.4f);
}

}   // namespace story

KN_SANDBOX(ch6_hug) {
    auto L = story::ch6SandboxLedger();
    story::Ch6Result r;
    co_await story::ch6Hug(L, r);
}
