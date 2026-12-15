// 4.6б «Вечер»: closes the 🖼 «Камори» hole. After the workshop he can go paint the portrait instead of sitting by the
// fireplace; after a day at home he goes to the easel without a choice (author 2026-11-24). «Жаль не настоящая» (NotReal.cpp) happens either way. ⭐ Ch4Evening.
#include "story/02_world/01_wedding/Scenes.h"
#include "story/02_world/02_workshop/Images.h"

using namespace kn;

namespace story {

Scene<world::workshop::Evening> ch4Evening(Ledger& L, bool workshop) {
    music("tender_fire");
    page(Transition::FADE);   // time passes (w14: through the black)
    // the warm evening is the fire itself: the recap of the day the reader just read is gone (full-w1 p54)
    panel({ .rect = { 0.45f, 0, 0.55f, 0.4f }, .bg = img::workshop::fireplace_empty, .focus = { 0.4f, 0.5f }, .ignoreValidationErrors = true });
    co_await sfx("трр", Point { 0.5f, 0.85f });
    // the easel the choice names, in its own frame, and who Kamori is: her name came out of nowhere over the living room
    // (reader wave w6-C, both readers); the «созвон» was yesterday
    panel({ .rect = { 0, 0, 0.45f, 0.4f }, .bg = img::workshop::portrait_study_sketch, .focus = { 0.66f, 0.5f } });   // the canvas right, the window left for the caption (w13 c)
    co_await narrate("А в студии ждёт холст. Камори, его краш из шутера. Краска ещё не высохла.", Point { 0.28f, 0.28f }, 0.54f);   // a column top left, off the canvas, not a strip over it (w13 c)

    // the fireplace is a choice only after the workshop: a day at home ends at the easel either way (author 2026-11-24)
    world::workshop::Evening evening = world::workshop::EveningPortrait {};
    if (workshop) {
        evening = co_await choose<world::workshop::Evening>(L, {
            { .text = "К камину", .pick = world::workshop::EveningFireplace {} },
            { .text = "Дописывать портрет", .pick = world::workshop::EveningPortrait {} },
        });
    } else {
        L.apply(world::workshop::EveningPortrait {});
    }
    if (std::holds_alternative<world::workshop::EveningPortrait>(evening)) {
        // 4.6б rebuilt from scratch (author 2026-11-30: the canvas, a «кисть» for an airbrush, a pencil sketch and Kuni
        // did not add up). One line of cause and effect over two pages: he airbrushes Kamori for two hours; tired, he
        // reaches for the shut pocket sketchbook; at the page turn he roughs out Kuni in it (only a draft here: he
        // finishes it in bed in ch7, it is done by Yara's shop) under Kamori's eyes, and her «ты опять не про меня»
        // answers what the reader sees; her bell in the corridor, he is caught (sweat drop) clutching the book shut, and
        // only then she is at the door: she has not seen it, «никому не показывал» in 5.5 holds. The slam panel is gone
        // (author: it said nothing the startle frame does not)
        panel({ .rect = { 0, 0.4f, 1, 0.26f }, .bg = img::workshop::portrait_study_sketch, .focus = { 0.5f, 0.45f } });
        co_await narrate("Час. Второй.", Point { 0.88f, 0.12f }, 0.2f);
        sound("airbrush");
        co_await sfx("пшш", Point { 0.45f, 0.72f }, 0.14f);   // over the desk between him and the canvas, off both faces
        panel({ .rect = { 0, 0.66f, 1, 0.34f }, .bg = img::workshop::study_rest_glance, .focus = { 0.45f, 0.55f }, .ignoreValidationErrors = true });   // tired, his hand goes to the shut sketchbook: the page turn opens it
        co_await beat();

        page();
        sound("pencil_strike");
        panel({ .rect = { 0, 0, 1, 0.32f }, .bg = img::workshop::study_draw_kamori, .focus = { 0.5f, 0.4f } });
        sound("bell_collar");
        co_await sfx("тинь", Point { 0.175f, 1 });   // from the corridor off the left edge, where his head snaps
        panel({ .rect = { 0, 0.32f, 1, 0.28f }, .bg = img::workshop::study_startle, .focus = { 0.5f, 0.35f } });
        panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::workshop::kuni_wet_door, .focus = { 0.5f, 0.3f }, .ignoreValidationErrors = true });   // wet hair, his black shirt: the page's reveal
        co_await kuni("на хуй ты сюда припёрся?", Point { 0.1636f, 0.225f });
        co_await kuni(Say { .text = "пошли к камину, я замёрзла~", .at = Point { 0.15f, 0.8f }, .join = true, .tailAt = Point { 0.175f, 0.15f } });
    } else {
        music("tender_fire");
        // manga order: the right panel is read first. First he sits alone (the picture has no Kuni yet), then she walks in.
        panel({ .rect = { 0.325f, 0.4f, 0.675f, 0.6f }, .quad = { { 0.2593f, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::workshop::fireplace_papik, .focus = { 0.7059f, 0.46f }, .zoom = 1.3f });
        // down to the page bottom along the slant of the right frame: the box hung in a white corner under a shorter
        // frame (reader wave w7-C)
        panel({ .rect = { 0, 0.4f, 0.475f, 0.6f }, .quad = { { 0, 0 }, { 1, 0 }, { 0.63f, 1 }, { 0, 1 } }, .bg = img::workshop::fireplace, .focus = { 0.45f, 0.5f }, .zoom = 1.3f });
        // co_await narrate("Куня после душа. В его чёрной рубашке.", Point { 0.45f, 0.15f }, 0.5f);   // on the wall over her head, off the shirt it is about (w27 p31)
    }
    co_return evening;
}

}   // namespace story

KN_SANDBOX(ch4_evening) {
    story::Ledger L;
    co_await story::ch4Evening(L, true);
}
