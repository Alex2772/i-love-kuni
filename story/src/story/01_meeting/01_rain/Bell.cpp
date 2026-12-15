// 1.2 «Динь». A bell through the downpour, the fence, the girl under it. ⭐ Choice 1: how to approach her.
// Only the shirt is canon; «ты кто?» gets the shirt after a talk. Two options, no police.
#include "Scenes.h"
#include "story/00_prologue/Images.h"
#include "story/01_meeting/01_rain/Images.h"

using namespace kn;

namespace story {

namespace {

/// The shirt goes over her: the same panels for the silent and the talkative branch. He unbuttons it on the run
/// (a buttoned shirt cannot cover her chest and hips in one throw, an open one can).
Scene<> shirtOn() {
    page();
    panel({ .rect = { 0.3f, 0, 0.7f, 0.55f }, .bg = img::rain::shirt_run, .focus = { 0.5f, 0.35f } });
    fx(Fx::RAIN);
    co_await sfx("шлёп-шлёп", Point { 0.42f, 0.9f });   // down at his feet in the puddles, where the steps sound: at y 0.5 it lay across his torso and arm (w20 a)
    co_await papik(Say { .text = "Холодно. Ну конечно холодно. Дождь.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.3f }, .tailAt = Point { 0.425f, 0.275f } });   // inside his panel, not over the empty gate (w2a, item 5)

    panel({ .rect = { 0, 0, 0.3f, 0.55f }, .bg = img::rain::fence, .focus = { 0.37f, 0.55f }, .zoom = 1.2f });   // she waits, shivering, while he runs (w7a p41: the bare gatepost read as an empty panel)
    fx(Fx::RAIN);
    co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)

    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::rain::shirt_cover, .focus = { 0.4f, 0.45f } });
    fx(Fx::RAIN);
    sound("bell_collar");
    // co_await narrate("Накинул и сразу отошёл.", Point { 0.15f, 0.2246f });   // seated: no length here, «едва до бёдер» standing in the hall (w8a p41/p43, both readers)
    co_await sfx("шшш", Point { 0.5f, 0.12f });   // the rain at the gate is heard too (w8a p41)

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::rain::shirt_on, .focus = { 0.46f, 0.42f } });
    co_await sfx("нюх-нюх", Point { 0.25f, 0.16f });   // up-left over the roofs by her ear: at 0.68/0.6 it lay across the sleeve, the gesture itself (w20 a); x 0.68: at 0.75 «SNIFF-SNIFF» ran off the page edge (layout pass 1); beside the sleeve at her nose, off her face (w8a p42)
    // the close-up of the same shot: the page is filled to the bottom
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::rain::shirt_on_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1197f });
    co_await narrate("Как кошка. Как будто проверяет, чьё это.", Point { 0.2f, 0.15f }, 0.27f);   // a column in both languages
}

}   // namespace

Scene<meeting::rain::Approach> ch1Bell(Ledger& L) {
    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::prologue::dining, .focus = { 0.5f, 0.45f }, .zoom = 2.f });   // indoors: the rain is the sound, no rain strokes over the room (w6a)
    co_await sfx("шшшшшш", Point { 0.6f, 0.25f });   // in a bit: the long rotated word ran off the page top and right (layout pass 3)
    sound("bell");
    co_await sfx("динь", Point { 0.17f, 0.72f });   // lower left, off the rain word moved in (layout pass 3)

    panel({ .rect = { 0.5f, 0.3f, 0.5f, 0.325f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 0.9231f }, { 0, 1 } }, .bg = img::rain::eat, .focus = { 0.4738f, 0.6846f }, .zoom = 2.1326f });
    // co_await narrate("Он замирает с вилкой.", Point { 0.252f, 0.1429f });
    co_await papik(Say { .text = "Показалось", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.575f }, .width = 0.35f, .tailAt = Point { 0.4125f, 0.1875f } });   // closer to his arm: from the bottom the trail ran across the whole panel (layout pass 1)
    sound("bell");
    co_await sfx("динь-динь", Point { 0.7462f, 0.1727f });   // the bell keeps ringing: each ring spelled louder, not the same word thrice (RepeatedSfxTest)

    panel({ .rect = { 0, 0.3f, 0.5f, 0.35f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 0.9286f }, { 0, 1 } }, .bg = img::rain::eat, .focus = { 0.5f, 0.3f }, .zoom = 2.2f });
    fx(Fx::DOTS);
    sound("bell");
    co_await sfx("дииинь", Point { 0.66f, 0.1f });   // up over the painting: at y 0.175 it sat on his hair (w20 a); the third ring, drawn out: SFX are lettered in capitals, so «ДИНЬ» read as the first «динь» again

    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .quad = { { 0, 0.125f }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::rain::porch, .focus = { 0.4f, 0.5f } });
    fx(Fx::RAIN);
    // co_await narrate("Он выходит на крыльцо. Без зонта, в чёрной рубашке с закатанными рукавами.", Point { 0.875f, 0.25f });
    // co_await narrate("Фонарь над воротами горит жёлтым. Всё остальное — вода.", Point { 0.1703f, 0.7793f });

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::rain::fence, .focus = { 0.5938f, 0.5f } });   // the first sight of her: bigger in the frame
    fx(Fx::RAIN);
    // co_await narrate("У ограды, под железными прутьями, сидит девчонка.", Point { 0.875f, 0.1522f }, 0.275f);
    // the picture shows her: the boxes say only what it can't (w5a: four boxes retold the art; the shiver read as fear)
    // co_await narrate("Дрожит. От холода. Из одежды — только чокер с колокольчиком.", Point { 0.2f, 0.14f }, 0.3f);   // over the sky top-left, off her face

    panel({ .rect = { 0.45f, 0.55f, 0.55f, 0.45f }, .bg = img::rain::kuni_look, .focus = { 0.5f, 0.46f } });
    fx(Fx::FOCUS);
    co_await narrate("Смотрит по-кошачьи. Оценивает.", Point { 0.475f, 0.09f }, 0.62f);   // wide between her ears, on the crown: top left it lay on her left ear (w30 a p. 38)   // in her close-up, where she looks: hung over the panel above, it lay on her curled up, face in her knees (rr2, rr3 p40)
    co_await narrate("Не боится. Ни капли.", Point { 0.22f, 0.87f }, 0.4f);   // left of the bell: the English box lay on it (w32 a p. 38)

    panel({ .rect = { 0, 0.55f, 0.45f, 0.45f }, .bg = img::rain::porch_alert, .focus = { 0.45f, 0.5f } });   // attention lines, not gloom: «Проверим» is interest (w8a p40); his head in the frame: the trail ends on him, not by her in the panel above
    co_await papik(Say { .text = "Так. Так. Так.", .kind = BubbleKind::THOUGHT, .at = Point { 0.64f, 0.3f }, .width = 0.5f, .tailAt = Point { 0.4f, 0.2f } });   // right of his head over the gate, inside the panel: «Не боится» next door stays readable
    co_await papik(Say { .text = "Либо это пранк, либо я окончательно ебанулся.", .kind = BubbleKind::THOUGHT, .at = Point { 0.5f, 0.8f }, .join = true, .width = 0.66f, .noTail = true });   // across his legs, a column, not a strip over the panel

    auto approach = co_await choose<meeting::rain::Approach>(L, {
        { .text = "(снять рубашку и укрыть девушку... молча)", .pick = meeting::rain::ApproachShirt {} },
        { .text = "«Ты кто?»", .pick = meeting::rain::ApproachAsk {} },
    });

    co_await match(approach,
        [&](meeting::rain::ApproachShirt) { return shirtOn(); },
        [](meeting::rain::ApproachAsk) -> Scene<> {
            page();
            panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::rain::kuni_look, .focus = { 0.5f, 0.46f } });
            // his voice from off the frame (the art draws only her): the tail past the right border (OffFrameVoiceTest), in
            // the first corner: her answer below it, not right of it
            co_await papik(Say { .text = "Ты кто?", .at = Point { 0.85f, 0.12f }, .tailAt = Point { 1.05f, 0.12f } });
            co_await kuni(Say { .text = "А ты кто?", .at = Point { 0.8f, 0.36f }, .tailAt = Point { 0.5f, 0.46f } });
            panel({ .rect = { 0.4f, 0.45f, 0.6f, 0.2f }, .bg = img::rain::porch, .focus = { 0.4f, 0.3f }, .zoom = 2.f });   // his head in the crop: the line has its tail
            co_await papik(Say { .text = "Я тут живу", .at = Point { 0.78f, 0.35f }, .tailAt = Point { 0.5f, 0.25f } });   // beside his head, off his face
            panel({ .rect = { 0, 0.45f, 0.4f, 0.2f }, .bg = img::rain::kuni_look, .focus = { 0.5f, 0.55f } });   // not zoomed: room over her head for a line wider than two letters
            co_await kuni(Say { .text = "А я тут сижу", .at = Point { 0.5f, 0.12f }, .width = 0.9f, .tailAt = Point { 0.6f, 0.4f } });   // one line over her head: a 0.3 column spelled it letter by letter (NARROW)
            fx(Fx::DOTS);
            panel({ .rect = { 0, 0.65f, 1, 0.35f }, .bg = img::rain::fence, .focus = { 0.56f, 0.45f }, .zoom = 1.5f });
            fx(Fx::RAIN);
            co_await papik(Say { .text = "…логично", .at = Point { 0.15f, 0.15f }, .tailAt = Point { -0.05f, 0.15f } });   // off the frame, as above
            co_await narrate("Крыть нечем. Он всё равно расстёгивает рубашку. Но теперь это разговор, а не спасение.", Point { 0.1735f, 0.5588f });
            co_await shirtOn();
        });
    co_return approach;
}

}   // namespace story

KN_SANDBOX(ch1_bell) {
    story::Ledger L;
    co_await story::ch1Bell(L);
}
