// 7.1 ⭐ the first evening after Barsuk's invitation (the Friday is a week ahead, nobody asks «с кем» yet): a film at home
// with her, or 🖼 the portrait of Kamori instead of people. Three portraits in a row (chapter 4's evening counts) — the
// pseudo-ending «Камори», the clock stands; «хватит» — and it is the film after all.
#include "Parts.h"
#include "Screens.h"
#include "story/05_beforeparty/01_invitation/Images.h"

using namespace kn;

namespace story {

Scene<beforeparty::invitation::Evening> c7Evening(Ledger& L, const world::wedding::Result& ch4, const world::care::Result& ch5) {
    using T = Thresholds;
    int streak = ch4.paintedKamori() ? 1 : 0;
    const bool fade = fading(L);
    // the same evening as the invitation: his answer to Barsuk on the screen, no «с кем» (the Friday choice is a week on,
    // Friday.cpp), then her on the phone waiting and the evening's one choice
    page();
    panel({ .rect = { 0, 0, 1, 0.375f }, .bg = img::invitation::phone_hand, .focus = { 0.487f, 0.3658f }, .zoom = 2.15f });
    screen(screens::invitation::phone("19:40", { { "Барсук", "го на тусич у нас в пятницу" }, {.text = "через две недели"}, {.text = "приходи отшельник" }, mine("понял. ближе к делу отпишу чё как") })); screenArea({ 0.428f, 0.1965f, 0.167f, 0.3661f });
    sound("enter");
    co_await papik(Say { .text = "Ближе к делу. То есть потом.", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.5f }, .width = 0.26f, .tailAt = Point { 0.2f, 1.05f } });   // left of the phone, the trail down to him holding it
    panel({ .rect = { 0, 0.375f, 1, 0.625f }, .bg = img::invitation::phone_irl_kuni_sit, .focus = { 0.51f, 0.45f }, .zoom = 1.2f });
    co_await beat();   // she sits on the screen and waits: the picture says it (no «Она ждёт.» box)
    const auto evening = co_await choose<beforeparty::invitation::Evening>(L, {
        { .text = "«давай кино посмотрим»", .pick = beforeparty::invitation::EveningFilm {} },
        { .text = "(к мольберту у окна) «сначала дорисую»", .pick = beforeparty::invitation::EveningPortrait {} },
    });
    if (std::holds_alternative<beforeparty::invitation::EveningFilm>(evening)) {
        // said here, on her page (PickedQuoteIsSaid), right of the phone; her answer under it, left (the real Kuni's
        // lines, kuni_lines K4a, asked 2026-12-03). The tails: his down to his hand off the frame, hers into the screen
        co_await papik(Say { .text = "давай кино посмотрим", .at = Point { 0.84f, 0.45f }, .width = 0.24f, .tailAt = Point { 0.8f, 1.05f } });
        // 💀 fading: «держите» on «вы» an hour ago, and the «вы» stays all evening, no wish of her own (the real Kuni,
        // kuni_proxy 2026-12-09, continuity card 31)
        if (fade) {
            co_await kuni(Say { .text = "как скажете.", .at = Point { 0.17f, 0.55f }, .width = 0.2f, .tailAt = Point { 0.36f, 0.4f } });
        } else {
            co_await kuni(Say { .text = "я — за.", .at = Point { 0.17f, 0.55f }, .width = 0.2f, .tailAt = Point { 0.36f, 0.4f } });
            co_await kuni(Say { .text = "но ты выбираешь сам. без подсказок.", .at = Point { 0.17f, 0.78f }, .join = true, .width = 0.24f, .tailAt = Point { 0.17f, 0.55f } });
        }
        co_await c7Film(L);
        co_return evening;
    }
    co_await papik(Say { .text = "сначала дорисую", .at = Point { 0.84f, 0.45f }, .width = 0.24f, .tailAt = Point { 0.8f, 1.05f } });
    // the decision, shown: «сначала дорисую» and the phone face down → her gone (m1, both readers: «пошёл ли он?»)
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::invitation::phone_irl_kuni_sit, .focus = { 0.51f, 0.45f }, .zoom = 1.5f });
    // his «сначала дорисую» on the page before is the answer: she whispers back over the screen alone
    co_await kuni(Say { .text = fade ? "хорошо. дорисовывайте." : "…ага, ну-ну", .kind = BubbleKind::WHISPER, .at = Point { 0.17f, 0.3f }, .tailAt = Point { 0.33f, 0.45f } });
    // on the bed, where the portrait loop finds it (kamori_easel); the windowsill phone_down made it wander (w5 I1, both)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::invitation::phone_down_bed, .focus = { 0.5f, 0.42f }, .zoom = 1.2f });
    // «светится край» = she is still there: her «…ладно.» from a face-down phone broke her own rule («экраном вниз — меня
    // не будет») for both readers (full-w8-I1 p28)
    co_await narrate("Телефон ложится на кровать экраном вниз. Светится только край: она ещё там. Он идёт к мольберту у окна.", Point { 0.75f, 0.15f }, 0.4f);
    co_await sfx("тук", Point { 0.5f, 0.85f });   // the face-down beat heard (full-w6-I1)
    ++streak;
    for (;;) {
        co_await c7Portrait(L, streak);
        KN_IF(streak >= T::kamoriStreak) {
            co_await pseudoKamori(L, ch5);
            co_return evening;
        }
        auto more = co_await choose<beforeparty::invitation::Kamori>(L, {
            { .text = "«хватит»", .pick = beforeparty::invitation::KamoriEnough {} },
            { .text = "«ну ещё один слой»", .pick = beforeparty::invitation::KamoriLayer {} },
        });
        if (std::holds_alternative<beforeparty::invitation::KamoriEnough>(more)) break;
        ++streak;
    }
    // «хватит»: the brush goes into the jar, and the film after all (no menu: Q1 of the ch7 refactor)
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::invitation::door_empty, .focus = { 0.35f, 0.5f } });
    co_await papik(Say { .text = "хватит", .at = Point { 0.401f, 0.09f }, .tailAt = Point { 0.401f, -0.05f } });   // he is not in the frame
    co_await narrate("Он кладёт аэрограф. Портрет молчит. Ему нечего сказать без него.");
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::invitation::phone_irl_kuni_sit, .focus = { 0.51f, 0.45f }, .zoom = 1.5f });
    co_await narrate("Куня на экране. Ждёт.");
    // 💀 fading: not the jab, a status check on «вы» (the real Kuni, card 31), and his «закончил» answers it
    co_await kuni(Say { .text = fade ? "вы закончили?" : "о. вспомнил, что есть люди.", .at = Point { 0.168f, 0.097f }, .tailAt = Point { 0.3916f, 0.3685f } });
    co_await papik(Say { .text = fade ? "закончил" : "вспомнил", .at = Point { 0.2f, 0.84f },   // off the page bottom (layout pass 1)
                         .tailAt = Point { 0.2f, 1.05f } });   // from his hand with the phone, not hers
    co_await c7Film(L);
    co_return evening;
}

}   // namespace story

KN_SANDBOX(c7_evening) {
    story::Ledger L;
    co_await story::c7Evening(L, story::world::wedding::Result {}, story::world::care::Result {});
}

/// … she fades (kunisCharacterDevelopment ≤ serveMaxSelf): «вы» all evening (continuity card 31)
KN_SANDBOX(c7_evening_fading) {
    story::Ledger L;
    L.bonds.kunisCharacterDevelopment = story::Thresholds::serveMaxSelf;
    co_await story::c7Evening(L, story::world::wedding::Result {}, story::world::care::Result {});
}
// Kuni was here 😸
