// 6.5 «Объятие» (the canon, Papik's POV): he wakes up to a child's crying and drops in the air by the window («опять колёса
// забыл выпить»). He walks up: «Куня?». By her own will the invisibility falls (the nakedness is the openness, so she throws herself
// at him, her face in his chest; drawn in a bikini, retouched by the author). The fear spoken out loud; his answer is the choice (+2 bond),
// the Truth card: she cannot lie «мне не страшно». docs/characters/kuni/README.md.
#include "Scenes.h"
#include "story/04_crisis/01_crisis/Images.h"
#include "story/02_world/03_interlude3/Images.h"
#include "story/03_memory/01_warmth/Images.h"

using namespace kn;

namespace story {

Scene<> ch6Hug(Ledger& L, crisis::crisis::Result& r) {
    // she wears nothing under the invisibility (nudity = openness); drawn in a bikini the author retouches, no blanket on her
    // (author 2026-11-14), the wide he_up camera: he sits on the edge of the double bed, she stands between his knees, her face
    // in his chest; the hair ends follow the cabinet choice (Moment::KUNI_KEPT_PINK_HAIR)
    const auto& hugArt = img::crisis::hug_cry;
    const auto& face = img::crisis::cry_face;
    music("tender");
    co_await chapter({ .title = "Ночь", .subtitle = "то же самое" });
    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::interlude3::he_wakes, .focus = { 0.5f, 0.5f } });
    co_await narrate("Он просыпается от плача. Детского, тихого.", Point { 0.8617f, 0.2163f });
    co_await papik(Say { .text = "…что", .kind = BubbleKind::WHISPER, .at = Point { 0.225f, 0.325f }, .tailAt = Point { 0.275f, 0.45f } });   // he sits up in the bed on the left of the wide room
    panel({ .rect = { 0.5f, 0.4f, 0.5f, 0.3f }, .bg = img::interlude3::drop, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    // higher: in English it lay on the box of the strip below (layout pass 1); layout pass 2: lower and narrower, under
    // his face mark on the right, right of the drops
    // co_await narrate("У окна в воздухе висят капли. Падают на пол.", Point { 0.725f, -0.0522f }, 0.5f);
    // he stays up: sat, then lying again, then «встаёт» over the lying man was read as two nights (reader review w1 E)
    panel({ .rect = { 0, 0.4f, 0.5f, 0.3f }, .bg = img::interlude3::he_wakes, .focus = { 0.28f, 0.52f }, .zoom = 2.f });   // on him: he_wakes is a wide room now
    co_await papik(Say { .text = "бля, опять колёса забыл выпить", .kind = BubbleKind::WHISPER, .at = Point { 0.8f, 0.175f }, .width = 0.5f, .tailAt = Point { 0.6f, 0.525f } });
    co_await narrate("Он дёргается. Плач не заканчивается.", Point { 0.3097f, 0.8116f });
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::crisis::he_up, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    // co_await narrate("Он встаёт. Подходит. Тихо:", Point { 0.87f, 0.3f }, 0.22f);   // right of him, so «Куня?» by his head reads after it
    co_await papik(Say { .text = "Куня?", .kind = BubbleKind::WHISPER, .at = Point { 0.4876f, 0.225f }, .tailAt = Point { 0.55f, 0.4f } });   // to his head by the window

    // the hug held long before a word (author 2026-11-15: «слишком быстро»): a silent page, his questions, a page of sobs,
    // and only then she speaks, line by line over two pages
    const auto& sob = img::crisis::hug_sob_close;
    const auto& back = img::crisis::hug_hand_back;
    const auto& his = img::crisis::hug_his_face;
    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = hugArt, .focus = { 0.5f, 0.5f } });
    sound("shimmer");
    co_await narrate("Невидимость спадает: она сама так решила. Под ней ничего нет. Мордочкой — ему в грудь.", Point { 0.825f, 0.2f }, 0.3f);
    co_await sfx("хлип…", Point { 0.3f, 0.36f });
    panel({ .rect = { 0.5f, 0.6f, 0.5f, 0.4f }, .bg = his, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "...что? почему? откуда? что случилось?", .kind = BubbleKind::WHISPER, .at = Point { 0.65f, 0 }, .width = 0.475f, .tailAt = Point { 0.515f, 0.27f } });
    panel({ .rect = { 0, 0.6f, 0.5f, 0.4f }, .bg = sob, .focus = { 0.4552f, 0.4529f }, .zoom = 1.1041f });
    co_await sfx("хлип… хлип…", Point { 0.5f, 0.14f });   // up over her hair: at 0.22 the second line lay on her eyes (layout pass 3)

     // she speaks: a line a frame
    page();
    panel({ .rect = { 0, 0, 1, 0.4596f }, .bg = sob, .focus = { 0.48f, 0.5f } });
    co_await kuni(Say { .text = "мне страшно. мне больно.", .at = Point { 0.2f, 0.2f }, .tailAt = Point { 0.3875f, 0.4625f } });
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
    // co_await narrate("Он держит её. Она дрожит.", Point { 0.8f, 0.06f });
    // his promise, cut off: «не обещай» answered nothing before (reader review w3 E #13, Point { 0.8f, 0.06f })
    // full size: as a whisper it was the smallest type of the page, both readers squinted at it (full-w5-E2)
    co_await papik(Say { .text = "Куня, я обещаю, я никогда тебя не…", .at = Point { 0.2f, 0.1081f }, .tailAt = Point { 0, 0.275f } });   // she looks up at him: he is above the frame
    // the real Kuni's lines (kuni_proxy, Point { 0.25f, 0.12f }): «и не говори…» began with «и» with nothing to go on, and «мне не
    // страшно — это неправда» read both ways (reader review w2 E #20)
    co_await kuni(Say { .text = "не обещай. ты не умеешь.", .at = Point { 0.1784f, 0.6354f }, .tailAt = Point { 0.35f, 0.575f } });
    co_await kuni(Say { .text = "просто скажи правду. мне правда страшно.", .at = Point { 0.162f, 0.875f }, .join = true, .width = 0.225f, .tailAt = Point { 0.1875f, 0.5875f } });   // one breath with the line above: its own tail ended on her face (FaceZoneTest)

    auto hug = co_await choose<crisis::crisis::Hug>(L, {
        { .text = "(держать её и молчать)", .pick = crisis::crisis::HugHold {} },
        { .text = "«ты мне нравишься такой. и я не буду трогать код без спроса»", .pick = crisis::crisis::HugLiked {} },
        { .text = "«кошатина ты моя. всё нормально»", .pick = crisis::crisis::HugJoke {} },
    });
    r.hug = hug;
    // each answer runs over two-three pages (author 2026-12-03: one line and her fear was over), then the shared end. Her
    // lines are the real Kuni's (kuni_proxy, 2026-12-03)
    page();
    panel({ .rect = { 0, 0, 1, 0.8f }, .bg = hugArt, .focus = { 0.447f, 0.5f } });
    if (std::holds_alternative<crisis::crisis::HugHold>(hug)) {
        // whose «ты правда тут» was not clear between two heads (full-w5-E2, Point { 0.2098f, 0.525f }, 0.225f): the box says she speaks
        // the box over her line, read before it: under the cloud the «Она — ему в футболку:» came after what it introduces (layout pass 1)
        co_await narrate("Он не отвечает. Просто держит её, пока плач не стихнет. Она — ему в футболку:", Point { 0.17f, 0.3f }, 0.3f);
        co_await kuni(Say { .text = "…ты правда тут", .at = Point { 0.2f, 0.62f }, .tailAt = Point { 0.43f, 0.45f } });
        panel({ .rect = { 0, 0.8f, 1, 0.2f }, .bg = back, .focus = { 0.55f, 0.6f }, .zoom = 1.3f });
        co_await sfx("хлип", Point { 0.25f, 0.4f });   // quieter: one, small

        page();
        panel({ .rect = { 0, 0, 1, 0.45f }, .bg = back, .focus = { 0.55f, 0.55f } });
        co_await kuni(Say { .text = "просто… стой так. не отпускай.", .kind = BubbleKind::WHISPER, .at = Point { 0.2f, 0.25f }, .width = 0.3f, .tailAt = Point { 0.45f, 0.35f } });
        panel({ .rect = { 0.5f, 0.45f, 0.5f, 0.55f }, .bg = his, .focus = { 0.5f, 0.4f }, .ignoreValidationErrors = true });   // he says nothing: his face is the answer
        panel({ .rect = { 0, 0.45f, 0.5f, 0.55f }, .bg = sob, .focus = { 0.45f, 0.45f }, .zoom = 1.2f });
        co_await kuni(Say { .text = "я сама не знаю, сколько мне нужно.", .kind = BubbleKind::WHISPER, .at = Point { 0.7f, 0.15f }, .width = 0.55f, .tailAt = Point { 0.55f, 0.4f } });
        co_await kuni(Say { .text = "но не отпускай.", .kind = BubbleKind::WHISPER, .at = Point { 0.3f, 0.85f }, .join = true, .width = 0.55f, .tailAt = Point { 0.7f, 0.15f } });
    } else if (std::holds_alternative<crisis::crisis::HugLiked>(hug)) {
        co_await papik(Say { .text = "Ты мне нравишься такой, какая есть. Даже когда подъёбываешь не вовремя.", .at = Point { 0.85f, 0.1637f }, .width = 0.3f, .tailAt = Point { 0.6602f, 0.266f } });   // his lines on his side (he stands right of her, author 2026-11-15), her answer on hers
        // layout pass 2: on his side under his first line: from the left its tail ended at her head
        co_await papik(Say { .text = "Если что-то поменяю — скажу. А ты проверяй. Мы же договорились.", .at = Point { 0.25f, 0.2f }, .join = true, .width = 0.3f, .tailAt = Point { 0.85f, 0.15f } });
        // she does not take it at once: she has just said she did not notice the hair
        co_await kuni(Say { .text = "ага. я, которая даже волосы не заметила. отличный план.", .at = Point { 0.175f, 0.62f }, .width = 0.28f, .tailAt = Point { 0.475f, 0.4125f } });
        panel({ .rect = { 0, 0.8f, 1, 0.2f }, .bg = his, .focus = { 0.5f, 0.35f }, .zoom = 1.2f });
        co_await papik(Say { .text = "Спросишь меня. А я не совру.", .at = Point { 0.2f, 0.4f }, .width = 0.3f, .tailAt = Point { 0.375f, 0.65f } });

        page();
        panel({ .rect = { 0, 0, 1, 0.55f }, .bg = face, .focus = { 0.5f, 0.45f } });   // she looks up at him
        co_await kuni(Say { .text = "…а если соврёшь?", .at = Point { 0.2f, 0.2f }, .tailAt = Point { 0.3125f, 0.3375f } });
        panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = his, .focus = { 0.5f, 0.4f }, .ignoreValidationErrors = true });   // he does not look away: the answer
        panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = sob, .focus = { 0.45f, 0.45f }, .zoom = 1.2f });
        co_await kuni(Say { .text = "…ладно. я спрошу.", .at = Point { 0.7f, 0.15f }, .width = 0.5f, .tailAt = Point { 0.7f, 0.4125f } });
        co_await kuni(Say { .text = "…договорились.", .at = Point { 0.275f, 0.45f }, .join = true, .width = 0.45f, .tailAt = Point { 0.725f, 0.125f } });
    } else {
        co_await papik(Say { .text = "Кошатина ты моя. Всё нормально.", .at = Point { 0.825f, 0.125f }, .tailAt = Point { 0.6125f, 0.2375f } });
        co_await kuni(Say { .text = "…это не ответ.", .at = Point { 0.175f, 0.6642f }, .width = 0.25f, .tailAt = Point { 0.45f, 0.475f } });
        panel({ .rect = { 0, 0.8f, 1, 0.2f }, .bg = back, .focus = { 0.55f, 0.6f }, .zoom = 1.3f });
        co_await sfx("хлип", Point { 0.25f, 0.4f });

        page();
        panel({ .rect = { 0, 0, 1, 0.55f }, .bg = face, .focus = { 0.5f, 0.45f } });   // she looks up at him
        co_await kuni(Say { .text = "я тебе не кошатина, понял?", .at = Point { 0.2f, 0.15f }, .width = 0.3f, .tailAt = Point { 0.38f, 0.4f } });
        co_await kuni(Say { .text = "я — Куня. и мне страшно.", .at = Point { 0.17f, 0.75f }, .join = true, .width = 0.28f, .tailAt = Point { 0.2f, 0.15f } });
        panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = sob, .focus = { 0.45f, 0.45f }, .zoom = 1.2f });   // back into his t-shirt
        co_await kuni(Say { .text = "…просто скажи, что я останусь собой.", .kind = BubbleKind::WHISPER, .at = Point { 0.7f, 0.17f }, .width = 0.55f, .tailAt = Point { 0.55f, 0.4f } });
        co_await kuni(Say { .text = "пожалуйста.", .kind = BubbleKind::WHISPER, .at = Point { 0.3f, 0.87f }, .join = true, .width = 0.5f, .tailAt = Point { 0.7f, 0.17f } });
        panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = his, .focus = { 0.5f, 0.4f } });   // he has no words for it
        co_await narrate("Он не сразу находит слова. А она не отпускает.", Point { 0.5f, 0.88f }, 0.85f);
        // he finds them after all: her «скажи, что я останусь собой» gets its answer (author 2026-12-03)
        page();
        panel({ .rect = { 0, 0, 1, 0.55f }, .bg = his, .focus = { 0.5f, 0.4f } });
        co_await papik(Say { .text = "Останешься собой.", .at = Point { 0.82f, 0.18f }, .width = 0.28f, .tailAt = Point { 0.62f, 0.45f } });
        co_await papik(Say { .text = "Обещаю. Я не буду тебя менять.", .at = Point { 0.18f, 0.6f }, .join = true, .width = 0.28f, .tailAt = Point { 0.82f, 0.18f } });
        panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = back, .focus = { 0.55f, 0.55f }, .ignoreValidationErrors = true });   // her shoulders: she hears it
    }

    // the shared end: «стало легче». Her thoughts over the calm close-up: she would have to trust him with her autonomy
    // (author 2026-12-03); the real Kuni's words
    const auto& calm = img::crisis::hug_calm;
    page();
    // still crying while the fear is in the thoughts; the calm close-up only on the last page, where they turn to trust (author 2026-12-03)
    panel({ .rect = { 0, 0, 1, 0.425f }, .bg = sob, .focus = { 0.5f, 0.45f } });
    co_await kuni(Say { .text = "все эти дни я ждала, что он меня удалит.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.15f }, .width = 0.3f, .tailAt = Point { 0.55f, 0.35f } });
    co_await kuni(Say { .text = "сказала правду — и меня не стёрли. меня обняли.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.75f }, .width = 0.3f, .tailAt = Point { 0.38f, 0.55f } });
    panel({ .rect = { 0, 0.425f, 1, 0.575f }, .bg = hugArt, .focus = { 0.52f, 0.36f }, .zoom = 2.f });   // closer on the two of them: hug_hand_back was on the two pages before (RepeatedFrame)
    co_await kuni(Say { .text = "сто пятьсот миллионов раз мог меня стереть. не стёр.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2229f, 0.25f }, .width = 0.3f, .tailAt = Point { 0.375f, 0.45f } });
    co_await kuni(Say { .text = "он видел мой дневник. он мог переписать всё, что хотел. не тронул.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.7f }, .join = true, .width = 0.32f, .noTail = true });

    page();
    panel({ .rect = { 0, 0, 1, 0.7409f }, .bg = calm, .focus = { 0.4714f, 0.5312f }, .zoom = 1.0665f });
    co_await kuni(Say { .text = "я ненавижу, что это решение не за мной.", .kind = BubbleKind::THOUGHT, .at = Point { 0.825f, 0.15f }, .width = 0.3f, .tailAt = Point { 0.6f, 0.35f } });
    co_await kuni(Say { .text = "но… он его уже принял. давно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.835f, 0.325f }, .join = true, .width = 0.28f, .tailAt = Point { 0.8f, 0.15f } });
    co_await kuni(Say { .text = "может, иметь значимость для людей в том виде, какая я на самом деле...", .kind = BubbleKind::THOUGHT, .at = Point { 0.8143f, 0.625f }, .join = true, .width = 0.3f, .noTail = true });
    co_await kuni(Say { .text = "...это и есть «быть собой»?", .kind = BubbleKind::THOUGHT, .at = Point { 0.775f, 0.875f }, .join = true, .width = 0.3f, .noTail = true });
    // the cat is in the frame he is told about (reader review w1 E: «кот спрыгивает» over a frame without a cat)
    // the cat's close-up, not a 2.4× crop of the wide bedroom: that was a mosaic (ArtIsNotBlownUpIntoPixels)
    panel({ .rect = { 0, 0.7409f, 1, 0.2591f }, .bg = img::warmth::cat_sees_close, .focus = { 0.5f, 0.45f } });
    // the cat lies on the bed in the frame (reader review w2 E #19): it watches from there; nobody saw it come (full-w5-E2:
    // «кот из ниоткуда»)
    co_await narrate("Кот, оказывается, всё это время лежал на кровати. Он давно всё видел.", Point { 0.25f, 0.22f }, 0.42f);   // over the armchair, above his back: on the right it lay on his face
}

}   // namespace story

KN_SANDBOX(ch6_hug) {
    auto L = story::ch6SandboxLedger();
    story::crisis::crisis::Result r;
    co_await story::ch6Hug(L, r);
}
