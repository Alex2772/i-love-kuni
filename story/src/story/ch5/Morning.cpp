// 5.1 «Утро после невидимки» (04n Б.7): his shirt is gone, the uniform and the choker on the study chest by the window, Kuni in his
// shirt in the kitchen. What she says depends on the night (Inv3Result.freeze). ⭐ the choker; the ■■■■ beat.
#include "Scenes.h"
#include "story/images/Ch3.h"
#include "story/images/Ch5.h"
#include "story/images/Inv3.h"

using namespace kn;

namespace story {

namespace {

/// His lines on the kitchen frames, which draw only her: in the top right corner with the tail out of the right border,
/// a voice from off the frame (wave 3 D: «Кот мне в ухо дул» and «Ага. Вижу.» in her frame read as hers)
constexpr Point OFF_RIGHT_AT { 0.8f, 0.12f };
constexpr Point OFF_RIGHT { 1.05f, 0.12f };

Scene<> nightStill() {
    co_await papik(Say { .text = "Ты чего такая довольная?", .at = OFF_RIGHT_AT, .tailAt = OFF_RIGHT });
    co_await kuni(Say { .text = "выспалась. впервые за неделю.", .at = Point { 0.5f, 0.425f }, .tailAt = Point { 0.25f, 0.45f } });
}

Scene<> nightBlow() {
    // lower than the corner: the five-line English ran off the page top (layout pass 1)
    co_await papik(Say { .text = "Кот мне в ухо дул всю ночь. Прям вот дул.", .at = Point { 0.8f, 0.24f }, .tailAt = Point { 1.f, 0.24f } });   // lower: the taller English bubble was cut by the page top; the tail to the frame edge, not the page margin (layout pass 3)
    sound("dishes");
    // over her own head, not by the window (wave 7 D: in the middle of the frame it stood over the cat and read as his cough)
    co_await sfx("кхх-кха", Point { 0.28f, 0.3f });
    co_await narrate("Куня давится чаем. Кот на подоконнике медленно поворачивает голову. К ней.", Point { 0.85f, 0.73f }, 0.3f);   // wider: the English ran out of the panel bottom
}

Scene<> nightTouch() {
    // the box across the top first, his voice under it (wave 3 D fix: in the corner it lay on the box)
    co_await narrate("Он смотрит на свою ладонь. На ней красное пятнышко, как после горячей кружки.", Point { 0.8f, 0.15f }, 0.4f);
    co_await papik(Say { .text = "…мне ночью снилось, что ты была рядом", .at = Point { 0.825f, 0.425f }, .tailAt = Point { 1.05f, 0.4f } });
    co_await kuni(Say { .text = "тебе снилось.", .at = Point { 0.42f, 0.6f }, .tailAt = Point { 0.25f, 0.5f } });

    // the tail gives her away. Her own clothes have a slit for it, his shirt has none: it lifts the hem at the back. Told
    // by lines and the drawn «!» only, no box (author 2026-11-22); the front view, nothing shows. Low and wide: the
    // lifted hem at her hips is the point: centred on it, with the focus higher the panel bottom cut it
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::ch5::kitchen_shirt_tail, .focus = { 0.36f, 0.58f }, .zoom = 1.4f });
    co_await papik(Say { .text = "Куня… жопу прикрой.", .at = OFF_RIGHT_AT, .tailAt = OFF_RIGHT });

    // her thoughts: Kuni's own lines (ask_plot_coauthor_kuni, 2026-11-22)
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::ch5::kitchen_shirt_sweat, .focus = { 0.42f, 0.45f }, .zoom = 1.6f });
    constexpr Point HER_HEAD { 0.4f, 0.3f };
    co_await kuni(Say { .text = "бля.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.12f }, .tailAt = HER_HEAD });
    co_await kuni(Say { .text = "я ж специально для хвоста прорезь делаю…", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.42f }, .width = 0.3f, .tailAt = HER_HEAD });
    co_await kuni(Say { .text = "а в его рубашке — нет.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.75f }, .tailAt = HER_HEAD });
}

Scene<> nightServe() {
    co_await papik(Say { .text = "Слушай. Кто-то мне ночью зарядку в руку дал.", .at = Point { 0.85f, 0.183f }, .tailAt = OFF_RIGHT });
    co_await kuni(Say { .text = "тебе приснилось, господин~", .at = Point { 0.5f, 0.4f }, .tailAt = Point { 0.25f, 0.45f } });
    co_await narrate("Он кивает и тянется за хлебом.", Point { 0.517f, 0.633f });
    co_await narrate("«Господин». Не ■■■■. Он не замечает.", Point { 0.517f, 0.867f });
}

/// The night of «Невидимка» leaks into the breakfast talk.
Scene<> afterTheNight(const inv3::Freeze& freeze) {
    return match(freeze,
                 [](inv3::FreezeStill) { return nightStill(); },
                 [](inv3::FreezeBlow) { return nightBlow(); },
                 [](inv3::FreezeTouch) { return nightTouch(); },
                 [](inv3::FreezeServe) { return nightServe(); });
}

}   // namespace

Scene<ch5::Choker> ch5Morning(Ledger& L, const Inv3Result& inv3) {
    music("daily");
    page(Transition::FADE);   // time passes (w14: through the black)
    // the pile lies where she undressed, at the study door (inv3 Potion), not inside: the study is empty (author 2026-11-15)
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::ch5::study_empty_morning, .focus = { 0.55f, 0.55f } });
    co_await narrate("Утро. Его рубашки нет на кресле.", Point { 0.8694f, 0.15f });

    panel({ .rect = { 0.4f, 0.4f, 0.6f, 0.3f }, .bg = img::inv3::door_stack_morning, .focus = { 0.45f, 0.72f }, .zoom = 1.3f });   // the pile low in the frame, the boxes over the wall
    co_await narrate("А у двери кабинета — её форма.", Point { 0.84f, 0.2f });
    sound("bell_collar");
    co_await sfx("динь", Point { 0.74f, 0.6f });   // the same bell as on her neck later: one spelling (wave 7 D: «ДИН»/«ДИНЬ»); right, the caption beside it (w13 c)
    co_await narrate("Колокольчик звякает на весь коридор.", Point { 0.24f, 0.42f }, 0.46f);   // inside its frame, under «А у двери»: on the gutter it stood level with it (w13 c)

    panel({ .rect = { 0, 0.4f, 0.4f, 0.3f }, .bg = img::ch5::study_empty_morning, .focus = { 0.35f, 0.5f }, .zoom = 1.4f });
    // he stands in the empty study, the camera: the trails go down out of the frame
    co_await papik(Say { .text = "Сама сняла. Сама сложила. Аккуратно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.56f, 0.26f }, .tailAt = Point { 0.25f, 0.58f } });   // inside its frame: above it, it was read before the door frame (w13 c)
    co_await papik(Say { .text = "…и где тогда она сама?", .kind = BubbleKind::THOUGHT, .at = Point { 0.3536f, 0.835f }, .tailAt = Point { -0.05f, 0.85f } });   // off the left edge like the first: down, its dots ran into the kitchen (full-w8-D p. 2)

    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::ch5::kitchen_shirt, .focus = { 0.5f, 0.45f } });
    sound("dishes");

    // her line, his question, her answer, his look at the dry uniform: one step a row, top to bottom (reader review
    // 2026-11-13: «постирала форму» stood on his side, «форма лежит сухая» came before his question). Two frames, not
    // a column of five clouds in one
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch5::kitchen_shirt, .focus = { 0.5f, 0.4f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "чё смотришь. постирала форму.", .at = Point { 0.6f, 0.22f }, .tailAt = Point { 0.4f, 0.42f } });   // down left by her head: from the top corner the tail ended far from her (w17 c)
    co_await papik(Say { .text = "а рубашку ты не стираешь, что ли?", .at = Point { 0.1393f, 0.475f }, .tailAt = Point { -0.05f, 0.42f } });
    co_await kuni(Say { .text = "стираю. и обратно надеваю.", .at = Point { 0.1393f, 0.8f }, .tailAt = Point { 0.42f, 0.55f } });
    // his thought on the uniform it is about, his answer back in the kitchen (wave 1 D: on one kitchen frame the two
    // read as anybody's)
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::inv3::door_stack_morning_taken, .focus = { 0.42f, 0.78f }, .zoom = 1.6f });   // the choker is in his hand by now
    // a box, not his thought: the frame has no face for a cloud to come from (Story.ThoughtHasItsThinker)
    co_await narrate("Форма лежит сухая и сложенная. У двери кабинета.", Point { 0.5f, 0.2f });
    // caught: a sweat drop by her ear (wave 7 D: her face stayed calm under «Ага. Вижу.»)
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::ch5::kitchen_shirt_sweat, .focus = { 0.4f, 0.48f }, .zoom = 2.f });
    // his voice off the right border like every line of his on her kitchen frames (wave 5 D: a tail off the bottom read as nobody's)
    co_await papik(Say { .text = "Ага. Вижу.", .at = OFF_RIGHT_AT, .tailAt = OFF_RIGHT });

    page();
    // «Кот на подоконнике… поворачивает голову»: the cat is the punchline, so he is in the frame
    const bool cat = std::holds_alternative<inv3::FreezeBlow>(inv3.freeze);
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = cat ? img::ch5::kitchen_shirt_cat : img::ch5::kitchen_shirt, .focus = { 0.55f, 0.42f },
            .zoom = cat ? 1.3f : 1.7f });
    co_await afterTheNight(inv3.freeze);

    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::ch5::kitchen_shirt, .focus = { 0.5f, 0.55f }, .zoom = 1.5f });
    co_await narrate("Без колокольчика её совсем не слышно.", Point { 0.82f, 0.3f });
    // what «это моё» is about: the choker was nowhere on the page, both readers asked (w13 c p48)
    co_await narrate("Он достаёт из кармана её чокер.", Point { 0.83f, 0.72f }, 0.27f);   // a column, not a strip (w17 c)
    co_await kuni(Say { .text = "…это моё", .at = Point { 0.18f, 0.72f }, .tailAt = Point { 0.35f, 0.4f } });

    auto choker = co_await choose<ch5::Choker>(L, {
        { .text = "Застегнуть ей самому", .pick = ch5::ChokerByHim {} },
        { .text = "Отдать в руки", .pick = ch5::ChokerToHer {} },
    });

    page();
    if (std::holds_alternative<ch5::ChokerByHim>(choker)) {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch5::choker_neck, .focus = { 0.5f, 0.5f } });
        music("tender");
        co_await papik(Say { .text = "Волосы подними", .at = Point { 0.825f, 0.15f }, .tailAt = Point { 0.95f, 0.2625f } });
        // co_await narrate("Она поднимает. Молча. Он возится с застёжкой дольше, чем нужно: пальцы не слушаются.", Point { 0.1537f, 0.2254f });
        sound("bell_collar");
        co_await sfx("динь", Point { 0.675f, 0.325f });
        co_await kuni(Say { .text = "…щекотно", .kind = BubbleKind::WHISPER, .at = Point { 0.25f, 0.525f }, .tailAt = Point { 0.4375f, 0.2875f } });
        co_await papik(Say { .text = "Терпи", .at = Point { 0.175f, 0.8f }, .width = 0.2f, .tailAt = Point { 0.5f, 0.8f } });
    } else {
        // her hands at her nape, his hand going back: the kitchen wide shot was on the two pages before (Story.NoFrameIsStuckForThreePages)
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch5::choker_self, .focus = { 0.5f, 0.45f } });
        co_await narrate("Он кладёт чокер ей в ладонь.", Point { 0.875f, 0.125f });
        co_await kuni(Say { .text = "сама", .at = Point { 0.2f, 0.225f }, .tailAt = Point { 0.44f, 0.38f } });
        sound("bell_collar");
        co_await narrate("Застёгивает с первого раза. Не глядя. Колокольчик на месте.", Point { 0.17f, 0.62f }, 0.28f);   // under «сама.», over the window and above his hand at the lower left (NoBoxRightOfOrAboveAnEarlierOne)
    }

    if (L.name.playing()) {
        // her «спасибо» tall on the right, then his reaction on his face and her answer on hers, top to bottom on the left
        // (wave 2 D: «доброе утро, значит» stood in his frame)
        panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::ch5::kitchen_shirt_bell, .focus = { 0.45f, 0.42f }, .zoom = 1.6f });
        co_await kuni(Say { .text = "спасибо, ■■■■~", .at = Point { 0.55f, 0.175f }, .tailAt = Point { 0.3375f, 0.4625f } });
        auto r = co_await choose<NameReaction>(L, {
            { .text = "«НЕ НАЗЫВАЙ МЕНЯ ТАК»", .pick = NameExplode {} },
            { .text = "«окей, кошатина. форму надень»", .pick = NamePlay {} },
            { .text = "(промолчать)", .pick = NameSilent {} },
        });
        // his reaction on his own face: on her frame the shout read as hers (Story.ShoutStandsOnItsSpeaker)
        // the shout a bit right: at 0.4 its spikes ran off the page edge (layout pass 1)
        const bool shout = std::holds_alternative<NameExplode>(r);
        panel({ .rect = { 0, 0.5f, 0.5f, 0.27f }, .bg = shout ? img::ch3::papik_kitchen_shout : img::ch3::papik_kitchen, .focus = { 0.2f, 0.4167f }, .zoom = 1.2f });   // more of the room on his left: the shout moved in off the page margin, his face moved right with the art (w20 c)   // he further right: the shout lay on his mouth (reader review w11 c, both)
        co_await match(r,
                       [](NameExplode) { return papik(Say { .text = "НЕ НАЗЫВАЙ МЕНЯ ТАК", .kind = BubbleKind::SHOUT, .at = Point { 0.43f, 0.74f }, .width = 0.56f, .tailAt = Point { 0.6f, 0.5f } }); },   // further right: at 0.44 the spikes still ran off the page left (layout pass 3)   // narrower and in: its rays still left the page, they stay inside its margin (w20 c, author)
                       [](NamePlay) { return papik(Say { .text = "окей, кошатина. форму надень.", .at = Point { 0.28f, 0.66f }, .tailAt = Point { 0.5f, 0.45f } }); },
                       [](NameSilent) { return narrate("Он молчит.", Point { 0.2f, 0.12f }); });
        // her face big on the left, her answer right beside it (wave 6 D: small Kuni far off, the tail into the room read
        // «доброе утро, значит» as his)
        panel({ .rect = { 0, 0.77f, 0.5f, 0.23f }, .bg = img::ch5::kitchen_shirt_bell, .focus = { 0.45f, 0.42f }, .zoom = 2.6f });
        constexpr Point HER_FACE { 0.33f, 0.36f };
        // lower than her face: the big shout above spills over the seam and touched it (layout pass 1)
        constexpr Point BESIDE_HER { 0.72f, 0.58f };
        co_await match(r,
                       [&](NameExplode) { return kuni(Say { .text = "доброе утро, значит", .at = BESIDE_HER, .tailAt = HER_FACE }); },
                       [&](NamePlay) { return kuni(Say { .text = "а мне и так норм", .at = BESIDE_HER, .tailAt = HER_FACE }); },
                       [&](NameSilent) { return kuni(Say { .text = "…ты чё, не бесишься? заболел?", .at = BESIDE_HER, .tailAt = HER_FACE }); });
    } else {
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch5::kitchen_shirt_bell, .focus = { 0.5f, 0.4f }, .zoom = 1.2f });
        co_await kuni(Say { .text = "спасибо.", .at = Point { 0.58f, 0.3f }, .tailAt = Point { 0.4f, 0.42f } });
        co_await narrate("Просто «спасибо». Без его имени. Ни правильного, ни запретного.", Point { 0.8f, 0.85f });
    }
    co_return choker;
}

}   // namespace story

KN_SANDBOX(ch5_morning) {
    story::Ledger L;
    co_await story::ch5Morning(L, story::Inv3Result { .freeze = story::inv3::FreezeTouch {} });
}

KN_SANDBOX(ch5_morning_serve) {
    story::Ledger L;
    co_await story::ch5Morning(L, story::Inv3Result { .freeze = story::inv3::FreezeServe {} });
}
