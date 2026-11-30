// 7.8 «Москва» (after MoscowBuy): the metro charger («девушка, можно вам куда-нибудь вставить?»), the bridge in the
// evening, her hair in his face, and «мяу» on his phone — «кто это?». He is alive: cold, hungry, laughing.
#include "Parts.h"
#include "Screens.h"
#include "story/images/Ch7.h"

using namespace kn;

namespace story {

Scene<ch7::Meow> c7Moscow(Ledger& L) {
    music("jump");
    page(Transition::FADE);   // time passes (w15: дорога в Москву)
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::ch7::metro_before_shirt, .focus = { 0.5f, 0.45f } });   // before the joke: nobody laughs yet (w3 H#9)
    co_await narrate("Вокзал. Метро. Телефон садится на третьей станции.");
    // he asks the socket, not her: «девушка» to the Nika he came to see read as odd (full-w8-H p18, both readers). They
    // only ever met on calls; he looks up after the joke
    co_await narrate("Розетка USB — только у одного места. Он смотрит на розетку, не на ту, кто там стоит.");

    panel({ .rect = { 0.6f, 0.4f, 0.4f, 0.6f }, .bg = img::ch7::metro_irl_shirt, .focus = { 0.35f, 0.4f }, .zoom = 1.8f });
    co_await papik(Say { .text = "девушка, можно вам куда-нибудь вставить?", .at = Point { 0.5f, 0.133f }, .tailAt = Point { 0.934f, 0.266f } });
    co_await sfx("тишина");

    // the laugh and the back-and-forth in two frames, one under another: five clouds on one were a pile (BubbleCrowdTest)
    co_await narrate("Вагон ржёт. Громче всех — Ника. Он узнаёт её только теперь.", Point { 0.467f, 0.817f }, 0.9f);   // under the silence in his column: on the laugh frame, with three clouds, it lay on her face
    panel({ .rect = { 0, 0.4f, 0.6f, 0.3f }, .bg = img::ch7::metro_irl_sweat_shirt, .focus = { 0.6f, 0.4f }, .zoom = 1.6f });   // his blush and sweat drawn (manpu by openrouter)
    co_await sfx("ха-ха!", Point { 0.46f, 0.93f });   // left of «ты специально?»: its right end was under the balloon (sfxCoverError)   // off his «нет!!» (layout pass 2); the carriage laughs out loud, not only in the caption (full-w6-H)
    // Nika on her side, his «нет!!» on his (wave w1 H#1: both tails pointed at her)
    co_await nika(Say { .text = "ты специально?", .at = Point { 0.86f, 0.64f }, .width = 0.26f, .tailAt = Point { 0.7f, 0.6f } });   // lower: the English caption above touched it (layout pass 1)
    co_await papik(Say { .text = "нет!!", .at = Point { 0.2f, 0.7f }, .tailAt = Point { 0.16f, 0.3f } });
    // both of them: his thought by his own face, not on Nika (wave w1 H#1; cut off at the left edge he was nobody)
    panel({ .rect = { 0, 0.7f, 0.6f, 0.3f }, .bg = img::ch7::metro_irl_shirt, .focus = { 0.58f, 0.3f }, .zoom = 1.5f });
    co_await nika(Say { .text = "так ещё смешнее", .at = Point { 0.85f, 0.3f }, .tailAt = Point { 0.58f, 0.56f } });
    co_await papik(Say { .text = "Куда я зарядку дел — тогда, дома… Не важно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.22f, 0.86f }, .tailAt = Point { 0.25f, 0.55f } });   // lower: it touched the bottom of his new face mark (w13)   // up: the English cloud touched the page bottom (layout pass 1)

    page(Transition::FADE);   // time passes (w15: вечер, мост)
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::ch7::bridge_irl2_shirt, .focus = { 0.5f, 0.45f } });
    co_await narrate("Мост. Вечер. Она смешная и уставшая. Она не подаёт чай — она жалуется на ноги.", Point { 0.844f, 0.283f });
    co_await nika(Say { .text = "я больше не иду. я стою и буду жить на мосту.", .at = Point { 0.47f, 0.22f }, .width = 0.3f, .tailAt = Point { 0.43f, 0.6f } });   // over her head, so his thought can stand by his face below   // beside her: from the top corner the short tail ended in the sky

    // both on the wide frame with her question, his answer on his own face beside it (on her close-up he was cut out)
    panel({ .rect = { 0.4f, 0.4f, 0.6f, 0.6f }, .bg = img::ch7::wind_hair_irl_shirt, .focus = { 0.5f, 0.45f } });   // full height: the bottom right was empty
    co_await narrate("Ветер. Её волосы — ему в лицо. Она не извиняется. Он не убирает.", Point { 0.683f, 0.133f }, 0.6f);
    co_await nika(Say { .text = "чё стоишь, глаза закрыл?", .at = Point { 0.767f, 0.867f }, .tailAt = Point { 0.91f, 0.45f } });
    panel({ .rect = { 0, 0.4f, 0.4f, 0.6f }, .bg = img::ch7::wind_hair_irl_shirt, .focus = { 0.27f, 0.5f } });   // his whole face: room for his thought under the chin
    co_await papik(Say { .text = "ничего.", .at = Point { 0.583f, 0.117f }, .tailAt = Point { 0.5431f, 0.3009f } });
    // after «ничего.», on his own frame: on the bridge strip it had no room under the caption and her line and lay on
    // her face (2026-11-21)
    co_await papik(Say { .text = "Мне холодно. Я голоден. Я смеюсь. Я… живой, что ли?", .kind = BubbleKind::THOUGHT, .at = Point { 0.45f, 0.833f }, .width = 0.85f, .tailAt = Point { 0.5f, 0.765f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::ch7::phone_bridge_irl2_shirt, .focus = { 0.5f, 0.45f } });
    screen(screens7::phone("21:17", { { "Куни", "мяу" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.58f, 0.82f });   // in: it ran off the page top right (layout pass 2); the phone, not her bell (wave s); on his shirt by the phone hand: at the top it lay on his face (layout pass 3)
    // the box and his «мяу.» in one column left of his face, the box on top: the box in the far left corner was read after
    // his answer on the right (full-w8-H p20, romantichka)
    co_await narrate("Телефон. «мяу».", Point { 0.42f, 0.1f }, 0.2f);
    screen(screens7::phone("21:17", { { "Куни", "мяу" }, mine("мяу") }));
    co_await papik(Say { .text = "мяу", .at = Point { 0.44f, 0.36f }, .tailAt = Point { 0.64f, 0.24f } });
    panel({ .rect = { 0, 0.4f, 1, 0.16f }, .bg = img::ch7::bridge_irl2_shirt, .focus = { 0.45f, 0.64f }, .zoom = 1.5f });   // the strip low enough for her face
    co_await nika(Say { .text = "кто это?", .at = Point { 0.215f, 0.3f }, .tailAt = Point { 0.44f, 0.5f } });

    auto meow = co_await choose<ch7::Meow>(L, {
        { .text = "«Куни. горничная»", .pick = ch7::MeowKuni {} },
        { .text = "«никто»", .pick = ch7::MeowNobody {} },
    });
    if (std::holds_alternative<ch7::MeowKuni>(meow)) {
        panel({ .rect = { 0, 0.56f, 1, 0.34f }, .bg = img::ch7::bridge_irl2_shirt, .focus = { 0.6f, 0.45f }, .zoom = 1.6f });
        // a ladder: his on the right (he is right), hers on the left (she is left), top to bottom (wave s, both 🪂 Nika
        // readers: «да.» and «мило.» were read before her question)
        co_await papik(Say { .text = "Куни. горничная.", .at = Point { 0.8f, 0.283f }, .tailAt = Point { 0.5f, 0.5f } });
        co_await nika(Say { .text = "а, горничная. она тебе пишет «мяу»?", .at = Point { 0.233f, 0.233f }, .width = 0.36f, .tailAt = Point { 0.18f, 0.5f } });   // above her face; wider and higher, so shorter: its bottom lay on her face (layout pass 2)
        co_await papik(Say { .text = "да", .at = Point { 0.4f, 0.583f }, .tailAt = Point { 0.5f, 0.5f } });
        co_await nika(Say { .text = "мило", .at = Point { 0.25f, 0.583f }, .tailAt = Point { 0.18f, 0.5f } });
    } else {
        // the row: the two of them on the right (read first), then his face with her look and his thought: four boxes on
        // one frame stood right of the ones read before them (passed zone)
        panel({ .rect = { 0.5f, 0.56f, 0.5f, 0.34f }, .bg = img::ch7::bridge_irl2_shirt, .focus = { 0.55f, 0.5f }, .zoom = 1.6f });
        co_await papik(Say { .text = "никто.", .at = Point { 0.8f, 0.12f }, .tailAt = Point { 0.7f, 0.36f } });   // each on its speaker's side: she is left, he is right (FaceZoneTest SIDE)
        co_await nika(Say { .text = "«никто» пишет «мяу» в девять вечера?", .at = Point { 0.3f, 0.26f }, .width = 0.56f, .tailAt = Point { 0.22f, 0.5f } });
        panel({ .rect = { 0, 0.56f, 0.5f, 0.34f }, .bg = img::ch7::bridge_irl2_shirt, .focus = { 0.64f, 0.45f }, .zoom = 2.2f });
        co_await narrate("Она не давит. Она просто смотрит на него секунду дольше.", Point { 0.66f, 0.21f }, 0.64f);
        co_await papik(Say { .text = "Никто. Я сказал — «никто».", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.87f }, .width = 0.48f, .tailAt = Point { 0.42f, 0.66f } });
    }
    // home before the chats: «Вечером Куня даёт ему свой телефон» by the fire came right after this bridge at 21:17 and read
    // as the same evening (full-w6-H p21, both readers). A strip of the night city of its own: in the frame above it was a
    // fifth cloud (BubbleCrowdTest)
    panel({ .rect = { 0, 0.9f, 1, 0.1f }, .bg = img::ch7::bridge_irl2_shirt_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f });
    co_await narrate("Ночным — обратно. Назавтра он уже дома.", Point { 0.3f, 0.5f }, 0.45f);
    co_return meow;
}

}   // namespace story

KN_SANDBOX(c7_moscow) {
    story::Ledger L;
    co_await story::c7Moscow(L);
}
// Kuni was here 😸
