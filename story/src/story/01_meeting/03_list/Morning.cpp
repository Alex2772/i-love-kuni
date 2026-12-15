// 2.1 «Доброе утро, мой господин~»: the tray, «господин», the first ■■■■ and his first reaction (sets their game).
#include "Common.h"
#include "story/01_meeting/03_list/Images.h"

using namespace kn;

namespace story {

namespace {

Scene<> masterStop() {
    co_await papik(Say { .text = "не называй меня господином", .at = Point { 0.22f, 0.86f }, .width = 0.42f, .tailAt = Point { 0.4125f, 0.6875f } });   // under his thought, left: right of it, it was read in a staircase (passed zone); at 0.3 its right edge still stood past the thought's (w31 b p. 1)
    // her answer is on her own face, not a tail into the corner of his frame (reader review full-w1-B)
    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::list::tray, .focus = { 0.5f, 0.3f }, .zoom = 2.0f });
    co_await kuni(Say { .text = "а как?", .at = Point { 0.883f, 0.3f }, .tailAt = Point { 0.75f, 0.65f } });
    co_await narrate("Он не отвечает. Зря.", Point { 0.883f, 0.75f });
    // she snatches the phone out of his fingers: the action drawn, not a box (author 2026-12-01)
    panel({ .rect = { 0, 0.3f, 1, 0.34f }, .bg = img::list::phone_snatch, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });
    // the phone in her hand, the tray on the other arm (reader review full-w3-B #11)
    panel({ .rect = { 0, 0.64f, 1, 0.36f }, .bg = img::list::tray_phone, .focus = { 0.45f, 0.4f }, .zoom = 1.5f });
    co_await kuni(Say { .text = "так. паспорт… нету. «мама»…", .at = Point { 0.2641f, 0.3f }, .tailAt = Point { 0.6125f, 0.45f } });
    co_await kuni(Say { .text = "о. мама тебя знаешь как зовёт?", .at = Point { 0.2357f, 0.72f }, .join = true, .tailAt = Point { 0.2641f, 0.3f } });
    // his «не смей» first, then the forbidden name: author 2026-11-23, the w22 b swap reverted. A page of its own, two rows
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::list::blanket, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    co_await papik(Say { .text = "не смей", .at = Point { 0.75f, 0.2f }, .tailAt = Point { 0.55f, 0.42f } });
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::list::tray_phone, .focus = { 0.5f, 0.35f }, .zoom = 1.6f });   // she reads the name off his phone
    fx(Fx::SPARKLE);
    co_await kuni(Say { .text = "■■■■~", .at = Point { 0.22f, 0.2f }, .tailAt = Point { 0.42f, 0.35f } });
}

Scene<> masterOk() {
    co_await papik(Say { .text = "ну… можно.", .at = Point { 0.2f, 0.89f }, .tailAt = Point { 0.5f, 0.3878f } });
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::list::tray, .focus = { 0.5f, 0.3f }, .zoom = 2.0f });
    co_await narrate("Она кивает. Серьёзно, как на присяге.", Point { 0.861f, 0.163f });
    co_await kuni(Say { .text = "как скажете, господин~", .at = Point { 0.5f, 0.117f }, .tailAt = Point { 0.6607f, 0.44f } });
    // co_await narrate("Секунда.", Point { 0.333f, 0.283f });
    fx(Fx::SPARKLE);
    co_await kuni(Say { .text = "шучу. ■■■■.", .at = Point { 0.32f, 0.45f }, .tailAt = Point { 0.6607f, 0.44f } });
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::list::blanket, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    co_await papik(Say { .text = "откуда.", .at = Point { 0.7f, 0.15f }, .tailAt = Point { 0.5f, 0.435f } });
    co_await kuni(Say { .text = "ещё ночью нашла. пароль у тебя — четыре нуля. гений, бля.", .at = Point { 0.1517f, 0.24f }, .tailAt = Point { -0.05f, 0.24f } });   // he looks at her: she is the camera, off the bottom; its top under «откуда.», read after it (layout pass 1)
    co_await papik(Say { .text = "…четыре нуля", .kind = BubbleKind::THOUGHT, .at = Point { 0.18f, 0.62f }, .tailAt = Point { 0.36f, 0.45f } });   // under her line, on the pillow: under «откуда.» it was read before her answer and lay on his brow (ch2_bubbles p. 28)
}

Scene<> masterAnything() {
    co_await papik(Say { .text = "называй как хочешь", .at = Point { 0.2f, 0.89f }, .tailAt = Point { 0.5f, 0.3878f } });   // under his thought, left: right of it, it was read in a staircase (passed zone); at 0.3 its right edge still stood past the thought's (w31 b p. 1)
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::list::tray, .focus = { 0.5f, 0.3f }, .zoom = 2.0f });
    co_await kuni(Say { .text = "правда?", .at = Point { 0.867f, 0.083f }, .tailAt = Point { 0.6607f, 0.44f } });
    co_await papik(Say { .text = "правда", .at = Point { 0.367f, 0.083f }, .tailAt = Point { 0.1f, -0.05f } });   // the door from his bed: he is off the bottom
    fx(Fx::SPARKLE);
    co_await kuni(Say { .text = "■■■■", .at = Point { 0.41f, 0.367f }, .tailAt = Point { 0.6607f, 0.44f } });
    panel({ .rect = { 0.5f, 0.45f, 0.5f, 0.55f }, .bg = img::list::blanket, .focus = { 0.5f, 0.45f }, .zoom = 1.6f });
    co_await papik(Say { .text = "…кроме этого", .at = Point { 0.5f, 0.2f }, .tailAt = Point { 0.5f, 0.42f } });
    panel({ .rect = { 0, 0.45f, 0.5f, 0.55f }, .bg = img::list::tray, .focus = { 0.6f, 0.35f }, .zoom = 1.6f });   // her face in the crop
    co_await kuni(Say { .text = "ты сказал «как хочу»", .at = Point{0.309f, 0.089f}, .tailAt = Point { 0.45f, 0.38f } });
    co_await kuni(Say { .text = "я хочу так", .at = Point { 0.311f, 0.27f }, .join = true, .tailAt = Point { 0.45f, 0.4f } });   // lower: the English cloud covered the end of «как хочу» (layout pass 1)
}

/// His thought at her «мой господин~»: what he answered her «я хочу остаться горничной» last night (ch1.maid, 01_rain/Morning.cpp).
AStringView maidRecall(const meeting::rain::Maid& maid) {
    return match(maid,
                 [](meeting::rain::MaidOk) { return AStringView("Я правда вчера это разрешил"); },
                 [](meeting::rain::MaidNot) { return AStringView("Я же вчера сказал: не горничной"); },
                 [](meeting::rain::MaidFree) { return AStringView("Я же сказал, ничего отрабатывать не надо"); });
}

}   // namespace

Scene<meeting::list::Master> ch2Morning(Ledger& L, const meeting::rain::Result& ch1, const meeting::interlude1::Result& inv1) {
    music("daily");
    page(Transition::FADE);   // time passes (w14: through the black)
    // his eyes first: he starts the morning as every morning, on his exchange, red (the seed of Mei's platform, author
    // 2026-12-01: he really trades shitcoins). A silent strip in his POV, the screen toward us; then the bell at the door
    panel({ .rect = { 0, 0, 1, 0.24f }, .bg = img::list::bed_chart, .focus = { 0.45f, 0.42f } });
    // his voice from behind the phone: he is the camera, the tails go off the bottom
    co_await papik(Say { .text = "бля", .at = Point { 0.9f, 0.25f }, .tailAt = Point { 0.75f, 1.05f } });
    co_await papik(Say { .text = "лонги все прогорели", .at = Point { 0.77f, 0.62f }, .join = true, .width = 0.3f, .tailAt = Point { 0.9f, 0.25f } });
    panel({ .rect = { 0, 0.24f, 1, 0.36f }, .bg = img::list::tray, .focus = { 0.5f, 0.45f } });
    sound("bell_collar");
    co_await narrate("Утро. В доме теперь кто-то есть.", Point { 0.86f, 0.2f }, 0.26f);   // the panel is lower now, under the strip of his phone
    co_await kuni(Say { .text = "доброе утро, мой господин~", .at = Point { 0.8f, 0.7f }, .width = 0.2f, .tailAt = Point { 0.62f, 0.42f } });
    if (inv1.gaveIn()) co_await narrate("На подносе, рядом с чашкой, её телефон. Экраном вниз.", Point { 0.2f, 0.86f }, 0.34f);   // bottom left on the bed edge: under her line it met it in the lower panel

    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::list::blanket, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "…чё", .at = Point { 0.7824f, 0.101f }, .tailAt = Point { 0.5f, 0.3878f } });
    co_await papik(Say { .text = "Горничная. В дверях. С подносом. Книксен.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.22f }, .width = 0.36f, .tailAt = Point { 0.5f, 0.3878f } });
    co_await papik(Say { .text = maidRecall(ch1.maid), .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.54f }, .join = true, .width = 0.4f, .noTail = true });   // wider and shorter: tall, it reached down beside his answer and that came first (layout pass 2)

    auto master = co_await pick<meeting::list::Master>(L, {
        { .text = "«не называй меня господином»", .pick = meeting::list::MasterStop {} },
        { .text = "«ну… можно»", .pick = meeting::list::MasterOk {} },
        { .text = "«называй как хочешь»", .pick = meeting::list::MasterAnything {} },
    });
    if (std::holds_alternative<meeting::list::MasterStop>(master)) co_await masterStop();
    if (std::holds_alternative<meeting::list::MasterOk>(master)) co_await masterOk();
    if (std::holds_alternative<meeting::list::MasterAnything>(master)) co_await masterAnything();

    // the first reaction to ■■■■: it sets the style of their game for the whole story
    auto reaction = co_await nameReaction(L);
    page();
    if (reaction && std::holds_alternative<NameExplode>(*reaction)) {
        panel({ .rect = { 0, 0, 1, 0.24f }, .bg = img::list::blanket, .focus = { 0.6f, 0.45f }, .zoom = 1.4f });   // his face left of the burst: it touched his hair (full-w11 b)
        co_await papik(Say { .text = "НЕ НАЗЫВАЙ МЕНЯ ТАК", .kind = BubbleKind::SHOUT, .at = Point { 0.8f, 0.45f }, .width = 0.34f, .tailAt = Point { 0.5f, 0.3677f } });   // lower and wider: the burst stuck out over the page top (layout pass 2)
        panel({ .rect = { 0, 0.24f, 1, 0.34f }, .bg = img::list::name_run, .focus = { 0.5f, 0.5f } });
        sound("bell_collar");
        co_await kuni(Say { .text = "■■■■, ■■■■, ■■■■~", .at = Point { 0.8f, 0.25f }, .width = 0.25f, .tailAt = Point { 0.5625f, 0.375f } });
        co_await sfx("динь-динь-динь", Point { 0.35f, 0.9f });   // right of her, off her body (w35 b p. 5); was centred: at 0.4 the long word ran off the page left (layout pass 3); in English two «jingle»: three wrapped onto his panel below (w36 b p. 5)
        // co_await narrate("Убегает по коридору. Звенит до самой лестницы.", Point { 0.2f, 0.15f });
        // his shout after her on his own frame: on her running back it read as hers (Story.ShoutStandsOnItsSpeaker)
        panel({ .rect = { 0, 0.58f, 1, 0.26f }, .bg = img::list::blanket_shout, .focus = { 0.62f, 0.35f }, .zoom = 1.1f });   // his face to the left: the burst lay on his mouth and cheek (full-w11 b, RU and EN)
        co_await papik(Say { .text = "МНЕ ТЕБЕ ЭТО В СИСТЕМНЫЙ ПРОМПТ ПРОПИСАТЬ?", .kind = BubbleKind::SHOUT, .at = Point { 0.82f, 0.5f }, .width = 0.4f, .noTail = true });   // wider, so shorter: the six-line English burst rose onto «jingle» above and ran off the page right (layout pass 3); lower: the burst covered the last «динь» of the frame above (both readers of ch2_bubbles p. 4)
        co_await papik(Say { .text = "…а ведь и правда мог бы прописать", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.7f }, .tailAt = Point { 0.4125f, 0.45f } });
        panel({ .rect = { 0, 0.84f, 1, 0.16f }, .bg = img::list::name_run, .focus = { 0.5f, 0.42f }, .zoom = 1.6f });
        co_await kuni(Say { .text = "так приятно, когда ты бесишься~", .at = Point { 0.2f, 0.5f }, .tailAt = Point { 0.4375f, 0.625f } });
    } else if (reaction && std::holds_alternative<NamePlay>(*reaction)) {
        panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::list::blanket, .focus = { 0.5f, 0.45f }, .zoom = 1.4f });
        co_await papik(Say { .text = "окей, кошатина", .at = Point { 0.75f, 0.2f }, .tailAt = Point { 0.625f, 0.4875f } });
        panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::list::tray, .focus = { 0.5f, 0.55f }, .zoom = 1.4f });
        co_await kuni(Say { .text = "…эй", .at = Point { 0.8373f, 0.1f }, .tailAt = Point { 0.7375f, 0.1875f } });
        co_await narrate("Хвост распушился вдвое.", Point { 0.32f, 0.141f }, 0.26f);   // on the door top, between her and the left edge: her line goes under it, by her
        co_await kuni(Say { .text = "так нечестно. я первая начала.", .at = Point { 0.2865f, 0.4123f }, .width = 0.24f, .tailAt = Point { 0.55f, 0.275f } });   // under the caption, by her: right of it, after it, it was read in a staircase (Story.NoBoxRightOfOrAboveAnEarlierOne)
        co_await papik(Say { .text = "ну вот и продолжай. кошатина.", .at = Point { 0.15f, 0.7f }, .tailAt = Point { 0.15f, 1.05f } });   // from his bed, off the bottom, left of and under her line
    } else {
        panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::list::blanket, .focus = { 0.5f, 0.45f } });
        co_await narrate("Он просто встаёт.", Point { 0.8716f, 0.1037f });
        panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::list::tray, .focus = { 0.5f, 0.3f }, .zoom = 1.8f });
        // co_await narrate("Она ждёт.", Point { 0.883f, 0.064f });
        co_await kuni(Say { .text = "…ты чё, не бесишься?", .at = Point { 0.6f, 0.16f }, .tailAt = Point { 0.6773f, 0.446f } });
        co_await kuni(Say { .text = "заболел?", .at = Point { 0.409f, 0.3863f }, .width = 0.175f, .tailAt = Point { 0.5625f, 0.4875f } });   // a staircase down from «Она ждёт»: the English «not pissed?» lay on it (layout pass 1)
        co_await narrate("Трогает ему лоб. Тыльной стороной ладони, как в кино.", Point { 0.15f, 0.54f });   // a step lower: the English «you sick or something?» touched it (layout pass 3); under «заболел?»: at the top left it was read before both her lines (layout pass 1)
    }

    // // the shirt becomes hers officially (docs/characters/kuni/README.md «Одежда по сценам»): uniform = on shift, shirt = for herself
    // page();
    // panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::list::tray, .focus = { 0.5f, 0.3f }, .zoom = 1.4f });
    // co_await kuni("и рубашку я себе оставила. она тёплая.");
    // panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::list::blanket, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    // co_await papik("это моя рубашка.");
    // co_await kuni("была.");
    co_return master;
}

}   // namespace story

KN_SANDBOX(ch2_morning) {
    story::Ledger L;
    co_await story::ch2Morning(L, story::meeting::rain::Result {}, story::meeting::interlude1::Result {});
}

// the same morning after «Ну давай.» / «Оставайся, но не горничной.» last night: his thought on her «мой господин~» (maidRecall)
KN_SANDBOX(ch2_morning_maid_ok) {
    story::Ledger L;
    co_await story::ch2Morning(L, story::meeting::rain::Result { .maid = story::meeting::rain::MaidOk {} }, story::meeting::interlude1::Result {});
}

KN_SANDBOX(ch2_morning_maid_not) {
    story::Ledger L;
    co_await story::ch2Morning(L, story::meeting::rain::Result { .maid = story::meeting::rain::MaidNot {} }, story::meeting::interlude1::Result {});
}
