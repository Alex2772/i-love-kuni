// 4.6б «Вечер»: closes the 🖼 «Камори» hole. After the workshop he can go paint the portrait instead of sitting by the
// fireplace; after a day at home he goes to the easel without a choice (author 2026-11-24). «Жаль не настоящая» (NotReal.cpp) happens either way. ⭐ Ch4Evening.
#include "Scenes.h"
#include "story/images/Ch4.h"

using namespace kn;

namespace story {

Scene<ch4::Evening> ch4Evening(Ledger& L, bool workshop) {
    music("tender_fire");
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0.45f, 0, 0.55f, 0.4f }, .bg = img::ch4::fireplace_empty, .focus = { 0.4f, 0.5f } });
    co_await narrate(workshop ? "Вечер. Дом тёплый. Кружок аэрографии, сестра, колени. День удался."
                              : "Вечер. Дом тёплый. Весь день никуда не выходили. День удался.", Point { 0.75f, 0.3f }, 0.45f);   // which «кружок»: told only on p. 57 (reader review w10 c, both readers)
    // the easel the choice names, in its own frame, and who Kamori is: her name came out of nowhere over the living room
    // (reader wave w6-C, both readers); the «созвон» was yesterday
    panel({ .rect = { 0, 0, 0.45f, 0.4f }, .bg = img::ch4::portrait_study, .focus = { 0.66f, 0.5f } });   // the canvas right, the window left for the caption (w13 c)
    co_await narrate("А в студии ждёт холст. Камори, его краш из шутера. Краска ещё не высохла.", Point { 0.28f, 0.28f }, 0.54f);   // a column top left, off the canvas, not a strip over it (w13 c)

    // the fireplace is a choice only after the workshop: a day at home ends at the easel either way (author 2026-11-24)
    ch4::Evening evening = ch4::EveningPortrait {};
    if (workshop) {
        evening = co_await choose<ch4::Evening>(L, {
            { .text = "К камину", .pick = ch4::EveningFireplace {} },
            { .text = "Дописывать портрет", .pick = ch4::EveningPortrait {} },
        });
    } else {
        L.apply(ch4::EveningPortrait {});
    }
    if (std::holds_alternative<ch4::EveningPortrait>(evening)) {
        // the caption off both faces (his, and Kamori's on the canvas), read first; the canvas voice tails to the canvas
        panel({ .rect = { 0, 0.4f, 1, 0.34f }, .bg = img::ch4::portrait_study, .focus = { 0.55f, 0.4f } });
        // two boxes: as one it grew taller than the strip onto the canvas face (2026-11-21)
        co_await narrate("Он берёт кисть. Час, второй.", Point { 0.85f, 0.12f }, 0.28f);
        // co_await narrate("Лицо на холсте не похоже ни на кого. Это и хорошо.", Point { 0.56f, 0.24f }, 0.24f);   // between the two faces
        co_await kamori(Say { .text = "ты опять не про меня", .at = Point { 0.533f, 0.817f }, .tailAt = Point { 0.74f, 0.66f } });
        co_await papik(Say { .text = "Молчи, дорисую", .at = Point { 0.2f, 0.86f }, .tailAt = Point { 0.33f, 0.5f } });
        // two boxes off her face: as one it ran off the strip and the page
        panel({ .rect = { 0, 0.74f, 1, 0.26f }, .bg = img::ch4::kuni_wet_door_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f });
        // co_await narrate("В дверях Куня. Волосы мокрые. На ней его чёрная рубашка.", Point { 0.84f, 0.5f }, 0.3f);
        // co_await narrate("Кисть в банку, и оба идут к камину.", Point { 0.16f, 0.58f }, 0.3f);   // a bit lower than «В дверях Куня», read after it (layout pass 1)
    } else {
        music("tender_fire");
        // manga order: the right panel is read first. First he sits alone (the picture has no Kuni yet), then she walks in.
        panel({ .rect = { 0.325f, 0.4f, 0.675f, 0.6f }, .quad = { { 0.2593f, 0 }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::ch4::fireplace_papik, .focus = { 0.7059f, 0.46f }, .zoom = 1.3f });
        // down to the page bottom along the slant of the right frame: the box hung in a white corner under a shorter
        // frame (reader wave w7-C)
        panel({ .rect = { 0, 0.4f, 0.475f, 0.6f }, .quad = { { 0, 0 }, { 1, 0 }, { 0.63f, 1 }, { 0, 1 } }, .bg = img::ch4::fireplace, .focus = { 0.45f, 0.5f }, .zoom = 1.3f });
        // co_await narrate("Куня после душа. В его чёрной рубашке.", Point { 0.45f, 0.15f }, 0.5f);   // on the wall over her head, off the shirt it is about (w27 p31)
    }
    co_return evening;
}

}   // namespace story

KN_SANDBOX(ch4_evening) {
    story::Ledger L;
    co_await story::ch4Evening(L, true);
}
