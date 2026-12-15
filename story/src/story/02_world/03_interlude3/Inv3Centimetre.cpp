// Б.5 «Где зарядка» 🔥 (the main one): he wakes, looks for the cable, walks straight at her. Each panel is one
// «breath». ⭐ Inv3Freeze (отпустить провод / дунуть / коснуться / «Чем я могу вам помочь?» at self ≤ −3). Her body is never
// in the frame: the cable, the hand, the drop.
#include "story/02_world/01_wedding/Scenes.h"
#include "story/02_world/03_interlude3/Images.h"

using namespace kn;

namespace story {

namespace {

// every answer starts on the page of the choice, under it: still(), blow() and serve() with the cable in his hand,
// touch() with the two hands
void cableInHand() { panel({ .rect = { 0, 0.3f, 1, 0.7f }, .bg = img::interlude3::cable_hand, .focus = { 0.5f, 0.5f } }); }

Scene<> still() {
    // the cable in his fist: cable_hand still has it hanging in the air over an empty hand (reader review w1-C)
    panel({ .rect = { 0, 0.3f, 1, 0.7f }, .bg = img::interlude3::cable_caught, .focus = { 0.5f, 0.5f } });
    // co_await narrate("Она отпускает провод. Он падает ему в руку.", Point { 0.8f, 0.125f });
    co_await he(Say { .text = "…а, вот", .at = Point { 0.167f, 0.283f }, .tailAt = Point { -0.05f, 0.3f } });   // his arm comes in from the left
    co_await narrate("Он втыкает телефон, ложится. Капля стекает вниз и исчезает.", Point { 0.15f, 0.467f });
    co_await kuni(Say { .text = "не видит меня. ну и чудненько — я ж это и проверяла.", .kind = BubbleKind::THOUGHT, .at = Point { 0.1694f, 0.8f }, .tailAt = Point { 0.7125f, 0.9f } });   // invisible: the trail goes down, never to his hand; it stops at the frame edge, below it it hung off the page (layout pass 1)
}

Scene<> blow() {
    // two breaths, two panels: the tease and the cat, then the cable under his hand
    panel({ .rect = { 0, 0.3f, 1, 0.35f }, .bg = img::interlude3::cable_hand, .focus = { 0.5f, 0.4f }, .zoom = 1.2f });
    co_await narrate("Она дует ему в ухо. Он вздрагивает. Оборачивается на кота.", Point { 0.85f, 0.225f });
    co_await he(Say { .text = "…ты, что ли", .at = Point { 0.4851f, 0.25f }, .tailAt = Point { 0.2625f, 0.1125f } });   // down to his wrist: to the left edge the tail ran into «мяу.» and read as one cloud (layout pass 2)   // his arm comes in from the left
    co_await cat(Say { .text = "мяу", .at = Point { 0.375f, 0.675f }, .tailAt = Point { 0.025f, 0.6875f } });   // the cat on the bed, off the frame
    panel({ .rect = { 0, 0.65f, 1, 0.35f }, .bg = img::interlude3::cable_hand, .focus = { 0.5f, 0.6f }, .zoom = 1.2f });
    co_await narrate("Кот сдаёт её этим. Папик не понимает. Пока он смотрит на кота, она быстро кладёт провод ему под руку.", Point { 0.775f, 0.375f }, 0.45f);
    co_await he(Say { .text = "…а, вот. Ты его, что ли, стащил.", .at = Point { 0.3366f, 0.375f }, .width = 0.4f, .tailAt = Point { 0.025f, 0.35f } });
    co_await narrate("Он втыкает телефон, ложится, ворча. Засыпает с улыбкой.", Point { 0.217f, 0.783f }, 0.4f);
}

Scene<> touch() {
    // the touch fills the page of the choice (it turned the page and left that one two thirds empty); the burn and his
    // «показалось» on the next page, on his face: the two hands under «отдёргивает руку» still touched
    panel({ .rect = { 0, 0.3f, 1, 0.7f }, .bg = img::interlude3::two_hands, .focus = { 0.5f, 0.5f } });
    co_await narrate("Один палец ложится на его костяшку. Он замирает тоже.", Point { 0.84f, 0.1f });
    // co_await narrate("Две руки. Одна видимая, одна нет. Он не отдёргивает.", Point { 0.225f, 0.3143f });
    co_await he(Say { .text = "…кунь?", .kind = BubbleKind::WHISPER, .at = Point { 0.175f, 0.825f }, .tailAt = Point { -0.05f, 0.62f } });   // his arm comes in from the left
    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::interlude3::cable_hand_close, .focus = { 0.5036f, 0.5000f }, .zoom = 1.1119f });
    co_await narrate("Она не отвечает. Не дышит. Его рука идёт по проводу выше, туда, где она прижала его к себе, и ложится ладонью на пустоту.", Point { 0.825f, 0.4026f }, 0.32f);
    // the burn: the first physical proof that she is there, and it hurts him. It is explained nowhere (the loop answers it later)
    sound("shimmer");
    co_await he(Say { .text = "…ай, бля", .at = Point { 0.2f, 0.7f }, .tailAt = Point { -0.05f, 0.62f } });   // his arm comes in from the left
    panel({ .rect = { 0, 0.42f, 1, 0.33f }, .bg = img::interlude3::he_wakes, .focus = { 0.55f, 0.4f }, .zoom = 1.2f });
    co_await narrate("Горячо. Он отдёргивает руку и смотрит на ладонь в темноте. Красная.", Point { 0.84f, 0.16f }, 0.3f);
    co_await he(Say { .text = "…показалось. Галлюцинации. Я без таблетосов совсем… надо всё-таки купить.", .kind = BubbleKind::WHISPER, .at = Point { 0.425f, 0.375f }, .tailAt = Point { 0.25f, 0.7f } });
    panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = img::interlude3::bedroom_dark_cat, .focus = { 0.5f, 0.62f } });
    co_await narrate("Он ложится, не взяв провод. Лицом к тому месту, где она стоит. Телефон так и остаётся разряженным.", Point { 0.83f, 0.45f }, 0.32f);   // off the cat
}

Scene<> serve() {
    cableInHand();
    co_await assistant(Say { .text = "Чем я могу вам помочь?", .at = Point { 0.847f, 0.086f }, .tailAt = Point { 1.05f, 0.086f } });   // in her mouth: she is invisible, off the frame
    co_await narrate("Голос Ассистента у неё во рту. Она сама подаёт ему провод в руку, как прислуга.", Point{0.133f, 0.198f});
    co_await he(Say { .text = "…спасибо", .at = Point { 0.131f, 0.457f }, .tailAt = Point { -0.05f, 0.457f } });   // his arm comes in from the left
    co_await narrate("Сонно. Не понимает, кто дал. Укладывается. Удобно, быстро, никто ничего не заметил.", Point{0.149f, 0.802f});
}

}   // namespace

Scene<world::interlude3::Freeze> inv3Centimetre(Ledger& L) {
    music("tension");
    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::interlude3::he_wakes, .focus = { 0.5f, 0.5f } });
    co_await narrate("Шорох. Он просыпается. Садится. Тянется за телефоном: телефона нет. Провода тоже нет.", Point { 0.85f, 0.4123f });
    co_await he(Say { .text = "…куда я зарядку дел", .at = Point { 0.535f, 0.6104f }, .width = 0.25f, .tailAt = Point { 0.33f, 0.55f } });   // he sits up in the double bed on the left: the box on the blanket right of him, after the caption
    panel({ .rect = { 0, 0.3f, 1, 0.7f }, .bg = img::interlude3::cable_air, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });   // her thought over his face: checked by the author (2026-11-30)
    co_await narrate("Провод у неё в руке. Телефон в другой. Оба видимые. Она успевает только одно: телефон на стол, экраном вниз.", Point { 0.8398f, 0.15f });
    co_await narrate("Провод так и висит в воздухе. Папик встаёт с кровати. Идёт прямо на неё.", Point { 0.483f, 0.167f }, 0.3f);
    co_await kuni(Say { .text = "не дышать. не дышать. я горничная, я умею не существовать.", .kind = BubbleKind::THOUGHT, .at = Point { 0.275f, 0.825f }, .width = 0.3f, .tailAt = Point { 0.475f, 0.6125f } });   // invisible: the trail leaves the frame by the right edge, away from his back; by his head it read as his (ThoughtOwnerTest, layout pass 2)

    // her thoughts are invisible like her: a cloud with no tail at the edge of the frame, never next to the cat or his
    // face (reader review w1-C: «только попробуй» with a tail to the cat read as the cat's, «что делать?» as his)
    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::interlude3::cat_sees, .focus = { 0.4439f, 0.6794f }, .zoom = 2.4376f, .ignoreValidationErrors = true });   // the zoom: checked by the author (2026-11-30)
    sound("clock_tick");
    // co_await narrate("Кот на кровати поднимает голову. Смотрит прямо на неё. Не мимо: на неё.", Point { 0.8294f, 0.45f });
    // her threat to the cat on the next frame, and it names the cat: next to the cat it read as the cat's (w1-C, w2-C)
    panel({ .rect = { 0, 0.36f, 1, 0.3f }, .bg = img::interlude3::cable_hand, .focus = { 0.6154f, 0.5128f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "только попробуй мяукнуть", .kind = BubbleKind::THOUGHT, .at = Point { 0.825f, -0.0513f }, .tailAt = Point { 1.05f, 0.2f } });   // the trail leaves the frame: no cat, no hand
    co_await narrate("Его рука идёт по столу. Нащупывает конец провода и ведёт вдоль него. Вверх. К ней.", Point { 0.225f, 0.2f }, 0.45f);   // in the dark band over the hand, left of her thought   // its top under the thought's: on the border it sat higher and was read first (layout pass 1)
    co_await narrate("Его костяшки в сантиметре. Дыхание кончается.", Point { 0.16f, 0.82f }, 0.28f);   // bottom left, where the eye leaves the frame (passed zone)
    // the drop is introduced before anyone looks at «эту каплю» (the intro line was commented out: Story.NoLineLeansOnACutOne)
    panel({ .rect = { 0, 0.66f, 1, 0.34f }, .bg = img::interlude3::drop, .focus = { 0.5898f, 0.5061f }, .zoom = 1.219f, .ignoreValidationErrors = true });   // the caption over his face: checked by the author (2026-11-30)
    sound("shimmer");
    co_await narrate("Капля из открытого окна падает ей на плечо и проступает: тонкая водяная линия в воздухе. Подвох третий.", Point { 0.825f, 0.475f }, 0.325f);   // under his face, wider so shorter: at the top right it lay on it (FaceZoneTest, layout pass 2)
    co_await narrate("Он смотрит прямо на эту каплю. Щурится.", Point { 0.1543f, 0.375f });

    page();
    // the drop by the window, without his face: the drop is the only «her» in the frame, her trail goes to it (reader
    // wave w3-C, п. 4: the cloud on his close-up read as his; Story.ThoughtIsNotOnSomeoneElsesFace)
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::interlude3::drop, .focus = { 0.25f, 0.55f }, .zoom = 2.0f });
    co_await kuni(Say { .text = "секунда. что делать?", .kind = BubbleKind::THOUGHT, .at = Point { 0.26f, 0.3f }, .tailAt = Point { 0.68f, 0.78f } });
    auto freeze = co_await choose<world::interlude3::Freeze>(L, {
        { .text = "Отпустить провод", .pick = world::interlude3::FreezeStill {} },
        { .text = "Подразнить: дунуть ему в ухо", .pick = world::interlude3::FreezeBlow {} },
        { .text = "Остаться: коснуться пальцем его руки", .pick = world::interlude3::FreezeTouch {} },
        { .text = "«Чем я могу вам помочь?»", .pick = world::interlude3::FreezeServe {}, .visible = L.bonds.kunisCharacterDevelopment <= Thresholds::serveMaxSelf },
    });
    co_await match(freeze,
                   [](world::interlude3::FreezeStill) { return still(); },
                   [](world::interlude3::FreezeBlow) { return blow(); },
                   [](world::interlude3::FreezeTouch) { return touch(); },
                   [](world::interlude3::FreezeServe) { return serve(); });
    co_return freeze;
}

}   // namespace story

KN_SANDBOX(inv3_centimetre) {
    story::Ledger L;
    co_await story::inv3Centimetre(L);
}

KN_SANDBOX(inv3_centimetre_serve) {
    story::Ledger L;
    L.bonds.kunisCharacterDevelopment = -4;
    co_await story::inv3Centimetre(L);
}
// Kuni was here 😸
