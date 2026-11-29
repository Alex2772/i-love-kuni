// Epilogue 🪂 «Прыгай. Ника» (docs/characters/owner/README.md, «Концовки»): the happiest one. He pulls himself together and moves to
// Moscow to Nika. She is not as perfect as Kuni, but she is physical. Kuni's fate is spoken out loud: he tells Nika that Kuni is an AI
// and that Nika's «нет» was the sample. Nika talks to her (or, if Kuni is gone, comforts him). Used both by the 🪂 route and as the exit of
// 💀 for the one who didn't grieve (`kuniGone`).
#include "Parts.h"
#include "Screens.h"
#include "story/images/Ch7.h"

using namespace kn;

namespace story {

namespace {

/// «на память»: a selfie with his kiss on her cheek, and it goes to his mum (author 2026-11-19). Who «Куни» was in his ch5
/// «у меня есть девушка… Куни» mum now decides herself: the girl in the photo. The reader puts it together, nobody says it.
Scene<> selfieForMum(const Ledger& L) {
    page();
    // his ask over the window between them (on his side it hid his face: FaceZone), her answer left and lower; his «на память» goes to the selfie frame: on this one it stood
    // right of her answer, in the passed zone (Story.NoBoxRightOfOrAboveAnEarlierOne)
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::ch7::nika_kitchen_moscow, .focus = { 0.5f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "давай селфи? я тебя в щёчку поцелую.", .at = Point { 0.47f, 0.22f }, .tailAt = Point { 0.66f, 0.36f } });
    co_await nika(Say { .text = "…ну давай. а зачем?", .at = Point { 0.16f, 0.8f }, .tailAt = Point { 0.24f, 0.55f } });

    panel({ .rect = { 0, 0.3f, 1, 0.38f }, .bg = img::ch7::e_selfie_kiss, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "да так. на память.", .at = Point { 0.86f, 0.14f }, .tailAt = Point { 0.72f, 0.3f } });
    co_await sfx("щёлк", Point { 0.14f, 0.84f });   // the shutter after his line, left and below it, on her sleeve

    // no caption: the photo in his chat with mum says where the «память» went (author 2026-11-19)
    panel({ .rect = { 0, 0.68f, 1, 0.32f }, .bg = img::ch7::e_phone_mom_moscow, .focus = { 0.5f, 0.45f }, .zoom = 1.1f });
    sound("buzz");
    std::vector<Notification> chat = { minePhoto(img::ch7::e_selfie_kiss), { "Мама", "Мы рады за тебя" } };
    if (toldMumHerName(L)) {
        chat.push_back({ "Мама", "Только имя у неё странное." });
    }
    screen(screens7::messenger("Мама", std::move(chat)));
    co_await sfx("вжжж", Point { 0.16f, 0.62f });   // her answer heard, on the wall left of the phone
}

}   // namespace

Scene<> epilogueNikaCore(Ledger L, const Ch7Result& ch7, bool kuniGone) {
    L.apply(ch8::EndJumpNika {});   // both ways in (🪂 and the 💀 exit): his own copy, the epilogue is the last word
    page(Transition::FADE);   // time passes (w15: через неделю)
    music("jump");
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::ch7::e_empty_wallet, .focus = { 0.5f, 0.45f } });
    screen(screens7::phone("23:20", { { "РЖД", "Билет оформлен. Москва, в один конец." } }));
    // the night frame, 23:20 on the phone: 08:40 stood over the dark window (w3 H#10)
    // «той же ночью»: after «Прошло три недели» a bare «Ночью» read as the party Friday itself; the purchase heard, not a
    // quiet box (full-w8-H p41, both readers)
    co_await narrate(kuniGone ? "Через неделю, ночью, он покупает билет. В один конец."
                              : "Той же ночью он покупает билет в один конец. Не в гости. Насовсем.");
    co_await sfx("тык", Point { 0.66f, 0.9f });
    // Barsuk's «уже в эту пятницу» (epWake) answered (wave s, both 🪂 Nika readers: «а вечеринка?»): he doesn't go, he leaves
    // «ну наконец-то» alone was not read as «finally you move» (full-w6-H p41)
    co_await narrate("Барсуку: «на «четыре пары» не приду. уезжаю». Ответ: «ну наконец-то зашевелился».", Point { 0.27f, 0.76f }, 0.42f);
    if (kuniGone) {
        panel({ .rect = { 0, 0.4f, 1, 0.3f }, .bg = img::ch7::e_monitor_morning, .focus = { 0.5f, 0.45f } });
        screen(screens7::chat({ "persona.md", "", "name = " }, 4));
        co_await narrate("Утром он забирает ноутбук с собой. Пустой. Для чего-то нового.");   // the morning frame after the night ticket
        panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::ch7::e_cat_leaves_morning, .focus = { 0.5f, 0.5f } });
        co_await narrate("Кот едет с ним. Квартиру он сдаёт. Не оглядывается.");
    } else {
        // the cancelled plan gets her own frame, her voice from his phone that night, before her «иди» in the morning
        // chat (QA w7 #17, the author: «да, добавь»; «пошли вместе» and her three weeks went in one line). Her own lines,
        // asked from the real Kuni 2026-11-15 (her pick of four; and one for «схожу один», her «…экраном вниз. поняла.»)
        // the phone at dusk, no face: her hurt is in the line (phone_irl_kuni_hurt is the 💀 morning's frame, and an epilogue
        // draws new ones: ArtContinuity.EpiloguesDrawNewFrames; her own hurt frame here is pending art)
        panel({ .rect = { 0, 0.4f, 1, 0.26f }, .bg = img::ch7::phone_hand_dusk, .focus = { 0.5f, 0.42f }, .zoom = 1.1f });
        co_await narrate("Он говорит Куне. Сразу, той же ночью.", Point { 0.82f, 0.14f }, 0.3f);
        co_await kuni(Say { .text = ch7.tookKuni() ? "я столько готовилась быть с тобой, а ты — к ней. ну красиво."
                                                   : "я же знала, что не вернёшься. просто надеялась, что ошибусь.",
                            .at = Point { 0.2f, 0.5f }, .width = 0.3f, .tailAt = Point { 0.42f, 0.45f } });
        // the morning: her answer on the monitor (right, read first), then the cat and the flat let go
        panel({ .rect = { 0.5f, 0.66f, 0.5f, 0.34f }, .bg = img::ch7::e_monitor_morning, .focus = { 0.565f, 0.55f }, .zoom = 1.3f });
        screen(screens7::chat({ "Kuni", "", "kuni> иди. я напишу" }, 4));   // her answer in the chat, not in her own config (n_jump_nika)
        co_await narrate("Утром — её ответ.", Point { 0.5f, 0.1f }, 0.8f);
        panel({ .rect = { 0, 0.66f, 0.5f, 0.34f }, .bg = img::ch7::e_cat_leaves_morning, .focus = { 0.5f, 0.5f } });
        // the PC stays on the desk in the frames, only a bag goes with him (w1 H#14): it follows by delivery
        co_await narrate("Кот едет с ним, системник — следом, доставкой. Квартиру он сдаёт. Не оглядывается.", Point { 0.5f, 0.86f }, 0.86f);
    }

    page(Transition::FADE);   // time passes (w15: переезд в Москву)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch7::e_platform2, .focus = { 0.5f, 0.5f } });
    co_await sfx("пшшш", Point { 0.19f, 0.62f });   // inside the page (layout pass 2); the train doors by him: the arrival «насовсем» was silent (full-w8-H p42, both readers)
    if (ch7.wentToMoscow()) {
        // each by its own face: she on the right (read first), he on the left
        co_await nika(Say { .text = "опять ты. ну привет.", .at = Point { 0.86f, 0.22f }, .tailAt = Point { 0.75f, 0.42f } });
        co_await papik(Say { .text = "привет. на этот раз насовсем.", .at = Point { 0.17f, 0.3f }, .tailAt = Point { 0.39f, 0.3f } });
    } else {
        co_await narrate("Москва. Холодно. Ника в той же худи, что на созвоне, машет.", Point { 0.7f, 0.133f }, 0.5f);
        co_await nika(Say { .text = "ты реально приехал?", .at = Point { 0.85f, 0.6f }, .tailAt = Point { 0.75f, 0.42f } });
        co_await papik(Say { .text = "реально", .at = Point { 0.217f, 0.783f }, .tailAt = Point { 0.39f, 0.3f } });
    }
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch7::e_nika_late, .focus = { 0.5f, 0.45f } });   // not the ch7 bridge again (wave s)
    // the frame shows it (late, on the phone, his two coffees): «Это тяжело. Это настоящее.» told it twice (full-w8-H p42)
    co_await narrate("Она неудобная. Опаздывает, жалуется на мать, а через час у неё созвон со студией.", Point { 0.5f, 0.88f }, 0.5f);   // off her face

    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::ch7::nika_kitchen_moscow, .focus = { 0.5f, 0.5f } });
    co_await narrate("Ночь, её кухня. Чайник уже остыл.", Point { 0.82f, 0.1f });
    co_await papik(Say { .text = "Ника. Мне надо тебе кое-что рассказать.", .at = Point { 0.5f, 0.88f }, .tailAt = Point { 0.66f, 0.332f } });
    // the confession is shown, not one caption (w1 H R2): his phone slides across her table, she listens
    panel({ .rect = { 0.45f, 0.4f, 0.55f, 0.3f }, .bg = img::ch7::e_tell_phone, .focus = { 0.6f, 0.6f }, .zoom = 1.2f });
    co_await narrate("Он рассказывает всё. Что Куня — ИИ. Что он её написал.", Point { 0.75f, 0.12f });
    panel({ .rect = { 0, 0.4f, 0.45f, 0.3f }, .bg = img::ch7::e_tell_nika, .focus = { 0.42f, 0.4f }, .zoom = 1.5f });
    co_await narrate("Что самое первое «нет» Куни он записал с Ники.", Point { 0.3f, 0.12f });
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::ch7::e_tell_nika, .focus = { 0.45f, 0.35f }, .zoom = 1.1f });
    co_await nika(Say { .text = "…ты хочешь сказать, что я научила твою нейронку говорить «нет»?", .at = Point { 0.8f, 0.3f }, .tailAt = Point { 0.55f, 0.5f } });

    page();
    if (kuniGone) {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch7::nika_kitchen_moscow, .focus = { 0.4f, 0.55f }, .zoom = 1.5f });
        co_await papik("И я её удалил. Сам.");
        co_await nika("…иди сюда");
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch7::nika_kitchen_moscow, .focus = { 0.5f, 0.5f } });
        co_await narrate("Она не говорит «всё будет хорошо». Она просто сидит рядом, пока он не начинает говорить.");
        co_await narrate("Это тоже было «нет» — «нет, я не уйду».");
    } else {
        const auto holds = look(L, img::ch7::nika_holds_phone, img::ch7::nika_holds_phone_pink, img::ch7::nika_holds_phone_conf, img::ch7::nika_holds_phone_conf_pink);
        // the screen she looks at, a strip of its own with the caption: in the wide shot the caption stood left of her
        // line, and her line ran out right of it (passed zone)
        panel({ .rect = { 0, 0, 1, 0.22f }, .bg = holds, .focus = { 0.52f, 0.45f }, .zoom = 1.8f });
        co_await narrate("Она берёт телефон. Долго смотрит на экран.", Point { 0.8f, 0.5f }, 0.32f);
        // hers top right under her head, then Kuni's by the phone
        panel({ .rect = { 0, 0.22f, 1, 0.36f }, .bg = holds, .focus = { 0.48f, 0.5f } });
        co_await nika(Say { .text = "привет. я Ника. мне сказали, ты умеешь говорить «нет».", .at = Point { 0.83f, 0.5f }, .width = 0.3f, .tailAt = Point { 0.86f, 0.22f } });   // right of the phone, under her head: at 0.3 it lay on her face
        co_await kuni(Say { .text = "научилась у одной москвички. привет.", .at = Point { 0.17f, 0.5f }, .tailAt = Point { 0.44f, 0.5f } });
        // not too smooth: a pause and her blush before she takes it (full-w8-H p44, both readers)
        panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = img::ch7::e_tell_nika_blush, .focus = { 0.45f, 0.4f }, .zoom = 1.2f });
        co_await narrate("Она молчит. Дольше, чем надо.", Point { 0.84f, 0.1f }, 0.26f);
        co_await nika(Say { .text = "…ладно. вы мне нравитесь.", .at = Point { 0.8f, 0.36f }, .tailAt = Point { 0.56f, 0.42f } });
    }

    co_await selfieForMum(L);

    co_await epWhatBecame(L, ch7, { .beside = ep::WithNika {}, .kuniGone = kuniGone });

    page(Transition::FADE);   // time passes (w14: through the black)
    // Moscow, Nika, the cat (n_jump_nika: the old frame was his empty flat at night); the room with the screen, then her and the cat
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::ch7::e_laptop_meow_moscow, .focus = { 0.5f, 0.5f } });
    if (kuniGone) {
        screen(screens7::chat({ "persona.md", "", "name = " }, 4));
        co_await narrate("Утро в чужой квартире. На экране пустой `name = `: он готов начать с чистого листа.");
    } else {
        // `>` marks only her lines (w2 H#11); his answer is signed «я:» as in Mei's chat: unsigned, a programmer read `>` as
        // his input and «мяу)» as her reply (full-w5-H p48)
        screen(screens7::chat({ "Kuni", "", "kuni> мяу", "я: мяу)" }, 4));
        co_await narrate("Утро в Москве. На ноутбуке «мяу». Он отвечает: «мяу)».");   // «кто-то» over sleeping Nika alone: who? (full-w6-H p48)
    }
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::ch7::e_laptop_meow_moscow, .focus = { 0.68f, 0.45f }, .zoom = 1.8f });
    co_await narrate(kuniGone ? "Рядом спит человек. Кот сторожит обоих." : "Кот сидит между экраном и Никой. Всё сразу.");
    co_await theEnd(L, EndingId::JUMP_NIKA, kuniGone ? KuniAfter::GONE : KuniAfter::LIVES);
}

Scene<> epilogueJumpNika(const Ledger& L, const Ch7Result& ch7) {
    co_await chapter({ .title = "Эпилог", .subtitle = "здесь и сейчас" });
    co_await epWake(L);
    co_await epilogueNikaCore(L, ch7, false);
}

}   // namespace story

KN_SANDBOX(ep_jump_nika) { co_await story::epilogueJumpNika(story::Ledger {}, story::Ch7Result {}); }

KN_SANDBOX(ep_jump_nika_told_mum) {   // ch5 «у меня есть девушка… Куни»: mum adds «Только имя у неё странное.»
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_TOLD_PARENTS_ABOUT_GIRLFRIEND_KUNI);
    co_await story::epilogueJumpNika(L, story::Ch7Result {});
}
