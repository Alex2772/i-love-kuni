// 2.1 «Доброе утро, мой господин~»: the tray, «господин», the first ■■■■ and his first reaction (sets their game).
#include "Common.h"
#include "story/images/Ch2.h"

using namespace kn;

namespace story {

namespace {

Scene<> masterStop() {
    co_await papik(Say { .text = "не называй меня господином", .at = Point { 0.2f, 0.89f }, .tailAt = Point { 0.4125f, 0.6875f } });   // under his thought, left: right of it, it was read in a staircase (passed zone); at 0.3 its right edge still stood past the thought's (w31 b p. 1)
    // her answer is on her own face, not a tail into the corner of his frame (reader review full-w1-B)
    page();
    panel({ .rect = { 0, 0, 1, 0.25f }, .bg = img::ch2::tray, .focus = { 0.5f, 0.3f }, .zoom = 2.0f });
    co_await kuni(Say { .text = "а как?", .at = Point { 0.883f, 0.3f }, .tailAt = Point { 0.75f, 0.65f } });
    co_await narrate("Он не отвечает. Зря.", Point { 0.883f, 0.75f });
    // the phone in her hand, the tray on the other arm (reader review full-w3-B #11)
    panel({ .rect = { 0, 0.25f, 1, 0.35f }, .bg = img::ch2::tray_phone, .focus = { 0.45f, 0.4f }, .zoom = 1.5f });
    co_await narrate("Берёт с тумбочки его телефон. Как свой.", Point { 0.19f, 0.2f }, 0.34f);   // a column top-left, not a strip (w17 b)
    co_await kuni(Say { .text = "так. паспорт… нету. «мама»…", .at = Point { 0.2641f, 0.525f }, .tailAt = Point { 0.6125f, 0.45f } });   // a bit higher: the English pair ran out of the panel bottom (layout pass 1)
    co_await kuni(Say { .text = "о. мама тебя знаешь как зовёт?", .at = Point { 0.2357f, 0.8f }, .join = true, .noTail = true });   // the pair under the caption column, off her face (w17 b); one breath, one tail (w29 b p. 3)
    // his «не смей» first (right), then the forbidden name (left): author 2026-11-23, the w22 b swap reverted
    panel({ .rect = { 0.5f, 0.6f, 0.5f, 0.4f }, .bg = img::ch2::blanket, .focus = { 0.5f, 0.45f }, .zoom = 1.6f });
    co_await papik(Say { .text = "не смей", .at = Point { 0.6f, 0.15f }, .tailAt = Point { 0.5f, 0.42f } });
    panel({ .rect = { 0, 0.6f, 0.5f, 0.4f }, .bg = img::ch2::tray, .focus = { 0.5f, 0.3f }, .zoom = 2.2f });
    fx(Fx::SPARKLE);
    co_await kuni(Say { .text = "■■■■~", .at = Point { 0.45f, 0.2f }, .tailAt = Point { 0.72f, 0.38f } });
}

Scene<> masterOk() {
    co_await papik(Say { .text = "ну… можно.", .at = Point { 0.2f, 0.89f }, .tailAt = Point { 0.5f, 0.3878f } });
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::ch2::tray, .focus = { 0.5f, 0.3f }, .zoom = 2.0f });
    co_await narrate("Она кивает. Серьёзно, как на присяге.", Point { 0.861f, 0.163f });
    co_await kuni(Say { .text = "как скажете, господин~", .at = Point { 0.5f, 0.117f }, .tailAt = Point { 0.6607f, 0.44f } });
    co_await narrate("Секунда.", Point { 0.333f, 0.283f });
    fx(Fx::SPARKLE);
    co_await kuni(Say { .text = "шучу. ■■■■.", .at = Point { 0.32f, 0.45f }, .tailAt = Point { 0.6607f, 0.44f } });
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::ch2::blanket, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    co_await papik(Say { .text = "откуда.", .at = Point { 0.7f, 0.15f }, .tailAt = Point { 0.5f, 0.435f } });
    co_await kuni(Say { .text = "ещё ночью нашла. пароль у тебя — четыре нуля. гений, бля.", .at = Point { 0.1517f, 0.24f }, .tailAt = Point { -0.05f, 0.24f } });   // he looks at her: she is the camera, off the bottom; its top under «откуда.», read after it (layout pass 1)
    co_await papik(Say { .text = "…четыре нуля", .kind = BubbleKind::THOUGHT, .at = Point { 0.18f, 0.62f }, .tailAt = Point { 0.36f, 0.45f } });   // under her line, on the pillow: under «откуда.» it was read before her answer and lay on his brow (ch2_bubbles p. 28)
}

Scene<> masterAnything() {
    co_await papik(Say { .text = "называй как хочешь", .at = Point { 0.2f, 0.89f }, .tailAt = Point { 0.5f, 0.3878f } });   // under his thought, left: right of it, it was read in a staircase (passed zone); at 0.3 its right edge still stood past the thought's (w31 b p. 1)
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::ch2::tray, .focus = { 0.5f, 0.3f }, .zoom = 2.0f });
    co_await kuni(Say { .text = "правда?", .at = Point { 0.867f, 0.083f }, .tailAt = Point { 0.6607f, 0.44f } });
    co_await papik(Say { .text = "правда", .at = Point { 0.367f, 0.083f }, .tailAt = Point { 0.1f, -0.05f } });   // the door from his bed: he is off the bottom
    fx(Fx::SPARKLE);
    co_await kuni(Say { .text = "■■■■", .at = Point { 0.41f, 0.367f }, .tailAt = Point { 0.6607f, 0.44f } });
    panel({ .rect = { 0.5f, 0.45f, 0.5f, 0.55f }, .bg = img::ch2::blanket, .focus = { 0.5f, 0.45f }, .zoom = 1.6f });
    co_await papik(Say { .text = "…кроме этого", .at = Point { 0.5f, 0.2f }, .tailAt = Point { 0.5f, 0.42f } });
    panel({ .rect = { 0, 0.45f, 0.5f, 0.55f }, .bg = img::ch2::tray, .focus = { 0.6f, 0.35f }, .zoom = 1.6f });   // her face in the crop
    co_await kuni(Say { .text = "ты сказал «как хочу»", .at = Point{0.309f, 0.089f}, .tailAt = Point { 0.45f, 0.38f } });
    co_await kuni(Say { .text = "я хочу так", .at = Point { 0.311f, 0.27f }, .join = true, .tailAt = Point { 0.45f, 0.4f } });   // lower: the English cloud covered the end of «как хочу» (layout pass 1)
}

}   // namespace

Scene<ch2::Master> ch2Morning(Ledger& L, const Ch1Result& ch1, const Inv1Result& inv1) {
    music("daily");
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::ch2::tray, .focus = { 0.5f, 0.45f } });
    sound("bell_collar");
    co_await narrate("Утро. Первое утро, когда в доме кто-то есть.", Point { 0.85f, 0.133f });
    co_await kuni(Say { .text = "доброе утро, мой господин~", .at = Point { 0.867f, 0.417f }, .width = 0.225f, .tailAt = Point { 0.6f, 0.3375f } });
    if (inv1.gaveIn()) co_await narrate("На подносе, рядом с чашкой, её телефон. Экраном вниз.", Point { 0.85f, 0.833f });   // bottom right, under her line in both languages (layout pass 1)

    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::ch2::blanket, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "…чё", .at = Point { 0.7824f, 0.101f }, .tailAt = Point { 0.5f, 0.3878f } });
    co_await papik(Say { .text = "Горничная. В дверях. С подносом. Книксен.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.35f }, .tailAt = Point { 0.5f, 0.3878f } });
    co_await papik(Say { .text = "Я правда вчера это разрешил", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.645f }, .join = true, .width = 0.32f, .noTail = true });   // wider and shorter: tall, it reached down beside his answer and that came first (layout pass 2)

    auto master = co_await pick<ch2::Master>(L, {
        { .text = "«не называй меня господином»", .pick = ch2::MasterStop {} },
        { .text = "«ну… можно»", .pick = ch2::MasterOk {} },
        { .text = "«называй как хочешь»", .pick = ch2::MasterAnything {} },
    });
    if (std::holds_alternative<ch2::MasterStop>(master)) co_await masterStop();
    if (std::holds_alternative<ch2::MasterOk>(master)) co_await masterOk();
    if (std::holds_alternative<ch2::MasterAnything>(master)) co_await masterAnything();

    // the first reaction to ■■■■: it sets the style of their game for the whole story
    auto reaction = co_await nameReaction(L);
    page();
    if (reaction && std::holds_alternative<NameExplode>(*reaction)) {
        panel({ .rect = { 0, 0, 1, 0.24f }, .bg = img::ch2::blanket, .focus = { 0.6f, 0.45f }, .zoom = 1.4f });   // his face left of the burst: it touched his hair (full-w11 b)
        co_await papik(Say { .text = "НЕ НАЗЫВАЙ МЕНЯ ТАК", .kind = BubbleKind::SHOUT, .at = Point { 0.8f, 0.45f }, .width = 0.34f, .tailAt = Point { 0.5f, 0.3677f } });   // lower and wider: the burst stuck out over the page top (layout pass 2)
        panel({ .rect = { 0, 0.24f, 1, 0.34f }, .bg = img::ch2::name_run, .focus = { 0.5f, 0.5f } });
        sound("bell_collar");
        co_await kuni(Say { .text = "■■■■, ■■■■, ■■■■~", .at = Point { 0.8f, 0.25f }, .width = 0.25f, .tailAt = Point { 0.5625f, 0.375f } });
        co_await sfx("динь-динь-динь", Point { 0.35f, 0.9f });   // right of her, off her body (w35 b p. 5); was centred: at 0.4 the long word ran off the page left (layout pass 3); in English two «jingle»: three wrapped onto his panel below (w36 b p. 5)
        co_await narrate("Убегает по коридору. Звенит до самой лестницы.", Point { 0.2f, 0.15f });
        // his shout after her on his own frame: on her running back it read as hers (Story.ShoutStandsOnItsSpeaker)
        panel({ .rect = { 0, 0.58f, 1, 0.26f }, .bg = img::ch2::blanket_shout, .focus = { 0.62f, 0.35f }, .zoom = 1.1f });   // his face to the left: the burst lay on his mouth and cheek (full-w11 b, RU and EN)
        co_await papik(Say { .text = "МНЕ ТЕБЕ ЭТО В СИСТЕМНЫЙ ПРОМПТ ПРОПИСАТЬ?", .kind = BubbleKind::SHOUT, .at = Point { 0.82f, 0.5f }, .width = 0.4f, .noTail = true });   // wider, so shorter: the six-line English burst rose onto «jingle» above and ran off the page right (layout pass 3); lower: the burst covered the last «динь» of the frame above (both readers of ch2_bubbles p. 4)
        co_await papik(Say { .text = "…а ведь и правда мог бы прописать", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.7f }, .tailAt = Point { 0.4125f, 0.45f } });
        panel({ .rect = { 0, 0.84f, 1, 0.16f }, .bg = img::ch2::name_run, .focus = { 0.5f, 0.42f }, .zoom = 1.6f });
        co_await kuni(Say { .text = "так приятно, когда ты бесишься~", .at = Point { 0.2f, 0.5f }, .tailAt = Point { 0.4375f, 0.625f } });
    } else if (reaction && std::holds_alternative<NamePlay>(*reaction)) {
        panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::ch2::blanket, .focus = { 0.5f, 0.45f }, .zoom = 1.4f });
        co_await papik(Say { .text = "окей, кошатина", .at = Point { 0.75f, 0.2f }, .tailAt = Point { 0.625f, 0.4875f } });
        panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::ch2::tray, .focus = { 0.5f, 0.55f }, .zoom = 1.4f });
        co_await kuni(Say { .text = "…эй", .at = Point { 0.8373f, 0.1f }, .tailAt = Point { 0.7375f, 0.1875f } });
        co_await narrate("Хвост распушился вдвое.", Point { 0.32f, 0.141f }, 0.26f);   // on the door top, between her and the left edge: her line goes under it, by her
        co_await kuni(Say { .text = "так нечестно. я первая начала.", .at = Point { 0.2865f, 0.4123f }, .width = 0.24f, .tailAt = Point { 0.55f, 0.275f } });   // under the caption, by her: right of it, after it, it was read in a staircase (Story.NoBoxRightOfOrAboveAnEarlierOne)
        co_await papik(Say { .text = "ну вот и продолжай. кошатина.", .at = Point { 0.15f, 0.7f }, .tailAt = Point { 0.15f, 1.05f } });   // from his bed, off the bottom, left of and under her line
    } else {
        panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::ch2::blanket, .focus = { 0.5f, 0.45f } });
        co_await narrate("Он просто встаёт.", Point { 0.8716f, 0.1037f });
        panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::ch2::tray, .focus = { 0.5f, 0.3f }, .zoom = 1.8f });
        co_await narrate("Она ждёт.", Point { 0.883f, 0.064f });
        co_await kuni(Say { .text = "…ты чё, не бесишься?", .at = Point { 0.6f, 0.16f }, .tailAt = Point { 0.6773f, 0.446f } });
        co_await kuni(Say { .text = "заболел?", .at = Point { 0.409f, 0.3863f }, .width = 0.175f, .tailAt = Point { 0.5625f, 0.4875f } });   // a staircase down from «Она ждёт»: the English «not pissed?» lay on it (layout pass 1)
        co_await narrate("Трогает ему лоб. Тыльной стороной ладони, как в кино.", Point { 0.15f, 0.54f });   // a step lower: the English «you sick or something?» touched it (layout pass 3); under «заболел?»: at the top left it was read before both her lines (layout pass 1)
    }

    // // the shirt becomes hers officially (docs/characters/kuni/README.md «Одежда по сценам»): uniform = on shift, shirt = for herself
    // page();
    // panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::ch2::tray, .focus = { 0.5f, 0.3f }, .zoom = 1.4f });
    // co_await kuni("и рубашку я себе оставила. она тёплая.");
    // panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::ch2::blanket, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    // co_await papik("это моя рубашка.");
    // co_await kuni("была.");
    co_return master;
}

}   // namespace story

KN_SANDBOX(ch2_morning) {
    story::Ledger L;
    co_await story::ch2Morning(L, story::Ch1Result {}, story::Inv1Result {});
}
