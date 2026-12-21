// 5.1 «Утро после невидимки» (04n Б.7): his shirt is gone, the uniform and the choker on the study chest by the window, Kuni in his
// shirt in the kitchen. What she says depends on the night (story::world::interlude3::Result.freeze). ⭐ the choker; the ■■■■ beat.
#include "Scenes.h"
#include "story/02_world/04_care/Images.h"
#include "story/01_meeting/05_chats/Images.h"
#include "story/01_meeting/03_list/Images.h"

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
    // co_await narrate("Куня давится чаем. Кот на подоконнике медленно поворачивает голову. К ней.", Point { 0.85f, 0.73f }, 0.3f);   // wider: the English ran out of the panel bottom
}

Scene<> nightTouch() {
    // the box across the top first, his voice under it (wave 3 D fix: in the corner it lay on the box)
    co_await narrate("Он смотрит на свою ладонь. На ней красное пятнышко, как после горячей кружки.", Point { 0.8f, 0.15f }, 0.4f);
    co_await papik(Say { .text = "…мне ночью снилось, что ты была рядом", .at = Point { 0.825f, 0.425f }, .tailAt = Point { 1.05f, 0.4f } });
    co_await kuni(Say { .text = "тебе снилось.", .at = Point { 0.42f, 0.6f }, .tailAt = Point { 0.25f, 0.5f } });

    // the tail gives her away. Her own clothes have a slit for it, his shirt has none: it lifts the hem at the back. The box
    // tells it (back by the author 2026-11-25, was cut 2026-11-22); the front view, nothing shows. Low and wide: the
    // lifted hem at her hips is the point: centred on it, with the focus higher the panel bottom cut it
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::care::kitchen_shirt_tail, .focus = { 0.36f, 0.58f }, .zoom = 1.4f });
    // co_await narrate("Хвост из-под рубашки предательски встаёт трубой.", Point { 0.85f, 0.0486f });
    co_await papik(Say { .text = "Куня… жопу прикрой.", .at = Point { 0.825f, 0.375f }, .tailAt = Point { 1.05f, 0.12f } });

    // her thoughts: Kuni's own lines (ask_plot_coauthor_kuni, 2026-11-22)
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::care::kitchen_shirt_sweat, .focus = { 0.42f, 0.45f }, .zoom = 1.6f });
    co_await kuni(Say { .text = "бля.", .kind = BubbleKind::THOUGHT, .at = Point { 0.82f, 0.12f }, .tailAt = Point { 0.697f, 0.1727f } });
    co_await kuni(Say { .text = "я ж специально для хвоста прорезь делаю…", .kind = BubbleKind::THOUGHT, .at = Point { 0.76f, 0.42f }, .width = 0.3f, .tailAt = Point { 0.717f, 0.2198f } });
    co_await kuni(Say { .text = "а в его рубашке — нет.", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.75f }, .tailAt = Point { 0.6991f, 0.6058f } });
}

Scene<> nightServe() {
    co_await papik(Say { .text = "Слушай. Кто-то мне ночью зарядку в руку дал.", .at = Point { 0.85f, 0.183f }, .tailAt = OFF_RIGHT });
    co_await kuni(Say { .text = "тебе приснилось, господин~", .at = Point { 0.5f, 0.4f }, .tailAt = Point { 0.25f, 0.45f } });
    co_await narrate("Он кивает и тянется за хлебом.", Point { 0.517f, 0.633f });
    co_await narrate("«Господин». Не ■■■■. Он не замечает.", Point { 0.517f, 0.867f });
}

/// The night of «Невидимка» leaks into the breakfast talk.
Scene<> afterTheNight(const world::interlude3::Freeze& freeze) {
    return match(freeze,
                 [](world::interlude3::FreezeStill) { return nightStill(); },
                 [](world::interlude3::FreezeBlow) { return nightBlow(); },
                 [](world::interlude3::FreezeTouch) { return nightTouch(); },
                 [](world::interlude3::FreezeServe) { return nightServe(); });
}

}   // namespace

Scene<world::care::Choker> ch5Morning(Ledger& L, const world::interlude3::Result& inv3) {
    music("daily");
    page(Transition::FADE);   // time passes (w14: through the black)
    // the pile lies where she undressed, at the study door (inv3 Potion), not inside: the study is empty (author 2026-11-15)
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::care::study_empty_morning, .focus = { 0.55f, 0.55f } });
    co_await narrate("Утро. Его рубашки нет на кресле.", Point { 0.8694f, 0.15f });

    panel({ .rect = { 0.5376f, 0.4f, 0.4624f, 0.3f }, .bg = img::care::door_stack_morning, .focus = { 0.38f, 0.72f }, .zoom = 1.3f });   // the pile low and right in the frame, the boxes over the wall (w25 c)
    // co_await narrate("А у двери кабинета — её форма.", Point { 0.7029f, 0.2011f });
    sound("bell_collar");
    co_await sfx("динь", Point { 0.7f, 0.6f });   // the same bell as on her neck later: one spelling (wave 7 D: «ДИН»/«ДИНЬ»); right, the caption beside it (w13 c)
    // co_await narrate("Колокольчик звякает на весь коридор.", Point { 0.225f, 0.625f }, 0.35f);   // inside its frame, left of «А у двери» and wholly under it: level with it, it was read first (w13 c, w25 c)

    panel({ .rect = { 0, 0.4f, 0.5376f, 0.3f }, .bg = img::care::study_empty_morning, .focus = { 0.35f, 0.5f }, .zoom = 1.4f, .ignoreValidationErrors = true });   // his thought, he is the camera: checked by the author (2026-11-30)
    // he stands in the empty study, the camera: the trails go down out of the frame
    co_await papik(Say { .text = "Сама сняла. Сама сложила. Аккуратно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.56f, 0.26f }, .noTail = true });   // inside its frame: above it, it was read before the door frame (w13 c)
    co_await papik(Say { .text = "…и где тогда она сама?", .kind = BubbleKind::THOUGHT, .at = Point { 0.525f, 0.725f }, .join = true, .width = 0.5f, .noTail = true });   // off the left edge like the first: down, its dots ran into the kitchen (full-w8-D p. 2)

    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::care::kitchen_shirt, .focus = { 0.5f, 0.45f } });
    sound("dishes");

    // her line, his question, her answer, his look at the dry uniform: one step a row, top to bottom (reader review
    // 2026-11-13: «постирала форму» stood on his side, «форма лежит сухая» came before his question). Two frames, not
    // a column of five clouds in one
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::care::kitchen_shirt, .focus = { 0.5f, 0.4f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "чё смотришь. постирала форму.", .at = Point { 0.6f, 0.22f }, .tailAt = Point { 0.4f, 0.42f } });   // down left by her head: from the top corner the tail ended far from her (w17 c)
    co_await papik(Say { .text = "а рубашку ты не стираешь, что ли?", .at = Point { 0.575f, 0.575f }, .tailAt = Point { 0.9875f, 0.6f } });
    co_await kuni(Say { .text = "стираю. и обратно надеваю.", .at = Point { 0.1393f, 0.8f }, .tailAt = Point { 0.2625f, 0.625f } });
    // his thought on the uniform it is about, his answer back in the kitchen (wave 1 D: on one kitchen frame the two
    // read as anybody's)
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::care::door_stack_morning_taken, .focus = { 0.42f, 0.78f }, .zoom = 1.6f, .ignoreValidationErrors = true });   // the choker is in his hand by now
    // a box, not his thought: the frame has no face for a cloud to come from (Story.ThoughtHasItsThinker)
    // co_await narrate("Форма лежит сухая и сложенная. У двери кабинета.", Point { 0.675f, 0.1823f });
    // caught: a sweat drop by her ear (wave 7 D: her face stayed calm under «Ага. Вижу.»)
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::care::kitchen_shirt_sweat, .focus = { 0.4131f, 0.5214f }, .zoom = 2 });
    // his voice from the right, the tail to the frame's right edge (wave 5 D: a tail off the bottom read as nobody's)
    co_await papik(Say { .text = "Ага. Вижу.", .at = Point { 0.75f, 0.325f }, .tailAt = Point { 0.925f, 0.45f } });

    page();
    // «Кот на подоконнике… поворачивает голову»: the cat is the punchline, so he is in the frame
    const bool cat = std::holds_alternative<world::interlude3::FreezeBlow>(inv3.freeze);
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = cat ? img::care::kitchen_shirt_cat : img::care::kitchen_shirt, .focus = { 0.55f, 0.42f },
            .zoom = cat ? 1.3f : 1.7f });
    co_await afterTheNight(inv3.freeze);

    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::care::kitchen_shirt, .focus = { 0.5f, 0.55f }, .zoom = 1.5f });
    co_await narrate("Без колокольчика её совсем не слышно.", Point { 0.82f, 0.3f });
    // what «это моё» is about: the choker was nowhere on the page, both readers asked (w13 c p48)
    co_await narrate("Он достаёт из кармана её чокер.", Point { 0.83f, 0.72f }, 0.27f);   // a column, not a strip (w17 c)
    co_await kuni(Say { .text = "…это моё", .at = Point { 0.15f, 0.775f }, .width = 0.175f, .tailAt = Point { 0.25f, 0.5125f } });

    auto choker = co_await choose<world::care::Choker>(L, {
        { .text = "Застегнуть ей самому", .pick = world::care::ChokerByHim {} },
        { .text = "Отдать в руки", .pick = world::care::ChokerToHer {} },
    });

    page();
    if (std::holds_alternative<world::care::ChokerByHim>(choker)) {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::care::choker_neck, .focus = { 0.5f, 0.5f } });
        music("tender");
        co_await papik(Say { .text = "Волосы подними", .at = Point { 0.825f, 0.15f }, .tailAt = Point { 0.95f, 0.2625f } });
        // co_await narrate("Она поднимает. Молча. Он возится с застёжкой дольше, чем нужно: пальцы не слушаются.", Point { 0.1537f, 0.2254f });
        sound("bell_collar");
        co_await sfx("динь", Point { 0.64f, 0.28f });   // up in her hair, off the buckle (w31 c p70)
        co_await kuni(Say { .text = "…щекотно", .kind = BubbleKind::WHISPER, .at = Point { 0.25f, 0.525f }, .tailAt = Point { 0.3875f, 0.3375f } });
        co_await papik(Say { .text = "Терпи", .at = Point { 0.175f, 0.8f }, .width = 0.2f, .tailAt = Point { 0.4125f, 0.9f } });
    } else {
        // her hands at her nape, his hand going back: the kitchen wide shot was on the two pages before (Story.NoFrameIsStuckForThreePages)
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::care::choker_self, .focus = { 0.5f, 0.45f } });
        co_await narrate("Он кладёт чокер ей в ладонь.", Point { 0.875f, 0.125f });
        co_await kuni(Say { .text = "сама", .at = Point { 0.2f, 0.225f }, .tailAt = Point { 0.375f, 0.325f } });
        sound("bell_collar");
        co_await narrate("Застёгивает с первого раза. Не глядя. Колокольчик на месте.", Point { 0.17f, 0.62f }, 0.28f);   // under «сама.», over the window and above his hand at the lower left (NoBoxRightOfOrAboveAnEarlierOne)
    }

    // her thanks wide under the choker: his reaction got a page of its own (w29 c p69: in the small frame beside hers the
    // shout lay on his chin and his whole figure, three shifts inside it did not help)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::care::kitchen_shirt_bell, .focus = { 0.5f, 0.4f }, .zoom = 1.2f });
    KN_IF(!L.name.playing()) {
        co_await kuni(Say { .text = "спасибо.", .at = Point { 0.58f, 0.3f }, .tailAt = Point { 0.4f, 0.42f } });
        co_await narrate("Просто «спасибо». Без его имени. Ни правильного, ни запретного.", Point { 0.8f, 0.85f });
        co_return choker;
    }
    co_await kuni(Say { .text = "спасибо, ■■■■~", .at = Point { 0.58f, 0.3f }, .tailAt = Point { 0.4f, 0.42f } });
    auto r = co_await choose<NameReaction>(L, {
        { .text = "«НЕ НАЗЫВАЙ МЕНЯ ТАК»", .pick = NameExplode {} },
        { .text = "«окей, кошатина. форму надень»", .pick = NamePlay {} },
        { .text = "(промолчать)", .pick = NameSilent {} },
    });

    page();
    // his reaction on his own face, wide: the shout over the window beside his head, not on it (Story.ShoutStandsOnItsSpeaker)
    const bool shout = std::holds_alternative<NameExplode>(r);
    panel({ .rect = { 0, 0, 1, 0.52f }, .bg = shout ? img::chats::papik_kitchen_shout : img::list::papik_kitchen, .focus = { 0.42f, 0.4f } });   // he right of the middle, the window on the left free for the shout
    co_await match(r,
                   [](NameExplode) { return papik(Say { .text = "НЕ НАЗЫВАЙ МЕНЯ ТАК", .kind = BubbleKind::SHOUT, .at = Point { 0.22f, 0.32f }, .width = 0.34f, .tailAt = Point { 0.511f, 0.4028f } }); },
                   [](NamePlay) { return papik(Say { .text = "окей, кошатина. форму надень.", .at = Point { 0.2f, 0.25f }, .tailAt = Point { 0.47f, 0.3f } }); },
                   [](NameSilent) { return narrate("Он молчит.", Point { 0.84f, 0.12f }); });
    // her face big, her answer right beside it (wave 6 D: small Kuni far off, the tail into the room read
    // «доброе утро, значит» as his)
    panel({ .rect = { 0, 0.52f, 1, 0.48f }, .bg = img::care::kitchen_shirt_bell, .focus = { 0.42f, 0.42f }, .zoom = 2.f });
    constexpr Point HER_FACE { 0.4875f, 0.45f };
    constexpr Point BESIDE_HER { 0.612f, 0.375f };
    co_await match(r,
                   [&](NameExplode) { return kuni(Say { .text = "доброе утро, значит", .at = BESIDE_HER, .tailAt = HER_FACE }); },
                   [&](NamePlay) { return kuni(Say { .text = "а мне и так норм", .at = BESIDE_HER, .tailAt = HER_FACE }); },
                   [&](NameSilent) { return kuni(Say { .text = "…ты чё, не бесишься? заболел?", .at = BESIDE_HER, .tailAt = HER_FACE }); });
    co_return choker;
}

}   // namespace story

KN_SANDBOX(ch5_morning) {
    story::Ledger L;
    co_await story::ch5Morning(L, story::world::interlude3::Result { .freeze = story::world::interlude3::FreezeTouch {} });
}

KN_SANDBOX(ch5_morning_serve) {
    story::Ledger L;
    co_await story::ch5Morning(L, story::world::interlude3::Result { .freeze = story::world::interlude3::FreezeServe {} });
}
