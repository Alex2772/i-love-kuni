// 7.1 ⭐ his answer to Barsuk (the party is three weeks ahead, in the epilogues: the only one): «пошли вместе» (the phone in
// his hand, she's on the screen), «схожу один» (the phone face down at home), or «не смогу» and a film at home tonight. And 🖼:
// the portrait of Kamori instead of people. Three portraits in a row (chapter 4's evening counts) — the pseudo-ending «Камори», the clock stands.
#include "Parts.h"
#include "Screens.h"
#include "story/images/Ch7.h"

using namespace kn;

namespace story {

Scene<ch7::Party> c7Evening(Ledger& L, const Ch4Result& ch4) {
    using T = Thresholds;
    int streak = ch4.paintedKamori() ? 1 : 0;
    bool portrait = true;
    for (;;) {
        page(Transition::FADE);   // time passes (w14: through the black)
        panel({ .rect = { 0, 0, 1, 1 }, .bg = hair(L, img::ch7::phone_irl_kuni_sit, img::ch7::phone_irl_kuni_sit_pink), .focus = { 0.51f, 0.45f }, .zoom = 1.2f });
        co_await narrate(portrait ? "Вечер. Барсук ждёт ответа про пятницу. Она тоже ждёт."
                                   : "Аэрограф на крючке. Телефон всё ещё горит. Барсук всё ещё ждёт ответа.");
        auto evening = co_await choose<ch7::Evening>(L, {
            { .text = "«пошли вместе» (телефон в руке)", .pick = ch7::PartyWithKuni {} },
            { .text = "«схожу один. телефон оставлю дома»", .pick = ch7::PartyAlone {} },
            { .text = "«не пойду. давай кино посмотрим»", .pick = ch7::PartySkip {} },
            { .text = "(к мольберту у окна) «сначала дорисую»", .pick = ch7::EveningPortrait {}, .visible = portrait },
        });
        if (!std::holds_alternative<ch7::EveningPortrait>(evening)) {
            // said here, on her page: the ■■■■ beat comes between this choice and the party (PickedQuoteIsSaid); the tail to his
            // hand at the bottom: he holds the phone, he is not in the picture
            co_await std::visit(Overloaded {
                                    [](ch7::PartyWithKuni) { return papik(Say { .text = "пошли вместе", .at = Point { 0.25f, 0.85f }, .tailAt = Point { 0.3f, 1.05f } }); },   // down out of the frame: he holds the phone, the viewer is him (full-w6 shared p6: off the left edge nobody spoke)   // by his hand, not into the phone (n_*: «кто говорит?»)
                                    [](ch7::PartyAlone) { return papik(Say { .text = "схожу один. телефон оставлю дома.", .at = Point { 0.22f, 0.86f }, .tailAt = Point { 0.2f, 1.05f } }); },
                                    [](ch7::PartySkip) { return papik(Say { .text = "не пойду. давай кино посмотрим.", .at = Point { 0.22f, 0.86f }, .tailAt = Point { 0.2f, 1.05f } }); },
                                    [](ch7::EveningPortrait) { return papik(Say { .text = "сначала дорисую", .at = Point { 0.22f, 0.86f }, .tailAt = Point { 0.2f, 1.05f } }); },
                                },
                                evening);
            // what he writes to Barsuk, and her answer (the party itself is in the epilogues)
            if (std::holds_alternative<ch7::PartySkip>(evening)) {
                co_await c7Film();
            } else {
                // two tall frames side by side, his message on the right (read first), her answer on the left: between the phone splash before and the three
                // strips after, two equal strips of a phone in hand made a monotone run (full-w7-G pp5–8, both readers)
                page();
                panel({ .rect = { 0.5f, 0, 0.5f, 1 }, .bg = img::ch7::phone_hand, .focus = { 0.5f, 0.45f } });
                screen(screens7::phone("19:24", { { "Барсук", "через три недели, пятница. придёшь? с кем?" }, mine("приду") }));
                co_await narrate("Про «с кем» — ни слова.", Point { 0.62f, 0.08f }, 0.55f);   // a column: the English strip (w17 e)
                // «пошли вместе» lifts her off her knees: the playful line stood on the same sad sitting frame (w2 H#9)
                const bool with = std::holds_alternative<ch7::PartyWithKuni>(evening);
                const auto& her = with && !fading(L) ? hair(L, img::ch7::phone_irl_kuni, img::ch7::phone_irl_kuni_pink)
                                                     : hair(L, img::ch7::phone_irl_kuni_sit, img::ch7::phone_irl_kuni_sit_pink);
                panel({ .rect = { 0, 0, 0.5f, 1 }, .bg = her, .focus = { 0.51f, 0.45f } });
                if (with) {
                    // 💀 SELF_LOW: no flirt, as on the hands page
                    co_await kuni(Say { .text = fading(L) ? "три недели. хорошо. буду на экране." : "три недели? успею придумать, как посимпатичнее отображаться на экране~", .at = Point { 0.5f, 0.15f }, .width = 0.8f, .tailAt = Point { 0.45f, 0.25f } });   // wide and low over her head: the tall oval lay on her ears (w16 e)
                    co_await narrate("До пятницы ещё жить и жить.", Point { 0.5f, 0.92f }, 0.6f);
                } else {
                    co_await kuni(Say { .text = "…экраном вниз. поняла.", .kind = BubbleKind::WHISPER, .at = Point { 0.567f, 0.1f }, .width = 0.6f, .tailAt = Point { 0.5f, 0.22f } });   // a column: at 0.85 the one-line whisper was a banner (layout pass 1)
                    co_await narrate("До пятницы ещё три недели. Она уже считает.", Point { 0.5f, 0.93f }, 0.85f);
                }
            }
            co_return std::visit(Overloaded {
                                     [](ch7::EveningPortrait) -> ch7::Party { return {}; },
                                     [](const auto& p) -> ch7::Party { return p; },
                                 },
                                 evening);
        }
        // the decision, shown: «сначала дорисую» and the phone face down → her gone (m1, both readers: «пошёл ли он?»)
        page();
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = hair(L, img::ch7::phone_irl_kuni_sit, img::ch7::phone_irl_kuni_sit_pink), .focus = { 0.51f, 0.45f }, .zoom = 1.5f });
        co_await papik(Say { .text = "сначала портрет дорисую. потом Барсуку отвечу.", .at = Point { 0.167f, 0.383f }, .width = 0.3f, .tailAt = Point { -0.05f, 0.55f } });   // left of the phone, off her head on the screen
        co_await kuni(Say { .text = "…ага, ну-ну", .kind = BubbleKind::WHISPER, .at = Point { 0.217f, 0.65f }, .tailAt = Point { 0.462f, 0.561f } });
        // on the bed, where the portrait loop finds it (kamori_easel); the windowsill phone_down made it wander (w5 I1, both)
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch7::phone_down_bed, .focus = { 0.5f, 0.42f }, .zoom = 1.2f });
        // «её больше нет» came a page before her «…ладно.» from this phone (full-w6-I1 p26→p27, both readers): only the edge
        // glows now, she is gone when it goes out (Portrait.cpp)
        // «светится край» = she is still there: her «…ладно.» from a face-down phone broke her own rule («экраном вниз — меня
        // не будет») for both readers (full-w8-I1 p28); Barsuk unanswered is on the 03:12 phone later
        co_await narrate("Телефон ложится на кровать экраном вниз. Светится только край: она ещё там. Он идёт к мольберту у окна.", Point { 0.75f, 0.15f }, 0.4f);
        co_await sfx("тук", Point { 0.5f, 0.85f });   // the face-down beat heard (full-w6-I1)
        ++streak;
        for (;;) {
            co_await c7Portrait(L, streak);
            if (streak >= T::kamoriStreak) {
                co_await pseudoKamori(L, ch4.workshop() && L.moments.has(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA));
                co_return ch7::Party {};
            }
            auto more = co_await choose<ch7::Kamori>(L, {
                { .text = "«хватит»", .pick = ch7::KamoriEnough {} },
                { .text = "«ну ещё один слой»", .pick = ch7::KamoriLayer {} },
            });
            if (std::holds_alternative<ch7::KamoriEnough>(more)) break;
            ++streak;
        }
        // «хватит»: the brush goes into the jar, the portrait is not offered again
        page();
        panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::ch7::door_empty, .focus = { 0.35f, 0.5f } });
        co_await papik(Say { .text = "хватит", .at = Point { 0.401f, 0.09f }, .tailAt = Point { 0.401f, -0.05f } });   // he is not in the frame
        co_await narrate("Он кладёт аэрограф. Портрет молчит. Ему нечего сказать без него.");
        panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = hair(L, img::ch7::phone_irl_kuni_sit, img::ch7::phone_irl_kuni_sit_pink), .focus = { 0.51f, 0.45f }, .zoom = 1.5f });
        co_await narrate("Куня на экране. Ждёт.");
        co_await kuni(Say { .text = "о. вспомнил, что есть люди.", .at = Point { 0.168f, 0.097f }, .tailAt = Point { 0.5f, 0.5f } });
        co_await papik(Say { .text = "вспомнил", .at = Point { 0.2f, 0.84f },   // off the page bottom (layout pass 1)
                             .tailAt = Point { 0.2f, 1.05f } });   // from his hand with the phone, not hers
        portrait = false;
    }
}

}   // namespace story

KN_SANDBOX(c7_evening) {
    story::Ledger L;
    co_await story::c7Evening(L, story::Ch4Result {});
}
// Kuni was here 😸
