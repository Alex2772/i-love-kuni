// Epilogue 🪂 «Прыгай. Яра» (docs/characters/owner/README.md «Концовки»: the same rake as with Vera): IRL. In the evening he goes
// to «четыре пары» NOT alone (if he told Barsuk «не смогу» in 7.1, Yara makes him change it): Yara comes straight from the
// workshop, hands in paint. The faded stencil cat on his wrist: «смывается. нарисовать заново?» — «нарисуй». Everyone is
// glad; he holds his face: she is far from his ideal (the ideal stayed home, on the monitor), his thought «Первая, кто
// согласилась. Я боялся, что ничего получше в моей жизни не будет.» (the author, QA.md w1 №5). Irina is there as her brother's guest,
// without a pair (our decision: the docs don't say how she got there). Then three nights he builds her workshop site, «ебашит
// как лошадь», she sleeps on the sofa in her coveralls: «как с Верой» (ch5/Vera.cpp: «она существовала, а я ебашил как
// лошадь», «я был не тут»). At home: «мяу» on the monitor, nobody answers.
#include "Parts.h"
#include "Screens.h"
#include "story/images/Ch7.h"

using namespace kn;

namespace story {

Scene<> epilogueJumpYara(const Ledger& L, const Ch7Result& ch7) {
    co_await chapter({ .title = "Эпилог", .subtitle = "здесь и сейчас" });
    co_await epWake(L);

    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::ch7::e_monitor_morning, .focus = { 0.5f, 0.45f } });
    // her reply in her own chat, not inside her config (w2 H#11, as EpilogueJumpNika); `>` marks only her lines
    screen(screens7::chat({ "Kuni", "", "kuni> иди. я напишу" }, 4));
    // 7.1 «не смогу» was his answer three weeks ago; with Yara he goes anyway, and the text says why
    if (std::holds_alternative<ch7::PartySkip>(ch7.party)) {
        co_await narrate("Барсуку он тогда ответил «не смогу». Яра: «а я хочу посмотреть на твоих».", Point { 0.86f, 0.45f }, 0.24f);
        co_await narrate("Он пишет: «передумал. нас двое». Монитор горит: «иди. я напишу».", Point { 0.14f, 0.55f }, 0.24f);
    } else {
        co_await narrate("Утром монитор горит. На нём её «иди. я напишу». Вечером он едет на «четыре пары» не один.");   // the morning monitor: «вечером» stood over sunlight
    }   // the art is the desktop, on (wave o)
    music("jump");
    panel({ .rect = { 0, 0.3f, 1, 0.3f }, .bg = img::ch7::ep_party_yara_out, .focus = { 0.2f, 0.55f }, .zoom = 1.5f });
    co_await narrate("Яра приезжает прямо из мастерской. Руки в краске, как всегда.");   // one version: from the workshop (wave r)
    // only hands in these two frames: every tail to its own hand (full-w6-H p62: four tails off the edges, whose?), Yara's
    // are the paint-stained ones from below, his comes from the black sleeve on the right
    panel({ .rect = { 0.5f, 0.6f, 0.5f, 0.4f }, .bg = img::ch7::e_stencil_fade, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "не переоделась. некогда было.", .at = Point { 0.617f, 0.333f }, .tailAt = Point { 0.38f, 0.66f } });
    co_await papik(Say { .text = "…и хорошо", .at = Point { 0.7f, 0.6f }, .tailAt = Point { 0.84f, 0.36f } });
    panel({ .rect = { 0, 0.6f, 0.5f, 0.4f }, .bg = img::ch7::e_stencil_fade, .focus = { 0.6f, 0.45f }, .zoom = 1.5f });
    co_await yara(Say { .text = "смывается. нарисовать заново?", .at = Point { 0.633f, 0.4f }, .tailAt = Point { 0.4f, 0.75f } });
    co_await papik(Say { .text = "нарисуй", .at = Point { 0.75f, 0.633f }, .tailAt = Point { 0.8f, 0.36f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch7::ep_party_yara_out, .focus = { 0.5f, 0.45f } });
    // what they cheer at first, then the cheers (full-w6-H p63: the shouts were read before the box); the box across the top,
    // off his face, the shouts under the heads
    co_await narrate("Все радуются, что у него появилась тянка. Девчонки забирают Яру на кухню, пацаны хлопают его по плечу.", Point { 0.583f, 0.167f }, 0.5f);
    co_await sfx("хлоп", Point { 0.8f, 0.4f });   // the slap on his shoulder (full-w7-H p63)
    co_await barsuk(Say { .text = "наконец-то", .at = Point { 0.183f, 0.233f }, .tailAt = Point { 0.5f, 0.36f } });
    co_await varya(Say { .text = "ты нам не говорил!", .at = Point { 0.2f, 0.483f }, .tailAt = Point { 0.07f, 0.42f } });   // layout pass 3: higher, level with Barsuk's (his on the right is read first)
    // Irina is her brother's guest without a pair (our decision, see the header)
    // she is in this frame (wave o); layout pass 3: lower and wider: in English the tall column rose to Varya's level
    // and was read before her
    co_await narrate("Ирина, его сестра, тоже тут: Варя позвала и её, без пары. В дверях, с кофе.", Point { 0.2f, 0.8f }, 0.34f);
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch7::alone_drink_irl2, .focus = { 0.5f, 0.45f } });
    // a beat of her between «Яра приезжает» and «не его идеал» (w2 H#13: the verdict had nothing to stand on)
    co_await narrate("С кухни слышно Яру: грунт, компрессор, какой-то заказчик-мудак. Громко, весело, про своё.", Point { 0.783f, 0.233f }, 0.4f);
    co_await narrate("Он улыбается и держит лицо. Внутри: она далеко не его идеал. Идеал остался дома, на мониторе.", Point { 0.767f, 0.8f }, 0.42f);

    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::ch7::alone_drink_irl2, .focus = { 0.3f, 0.5f }, .zoom = 1.4f });
    co_await narrate("Пара на диване смеётся над чем-то своим. Он на краю. Смеётся вместе со всеми — на секунду позже.", Point { 0.233f, 0.2f }, 0.42f);   // lower: at 0.12 it ran off the page top (layout pass 2)
    // why he is with her anyway, in his words about Vera (ch5/Vera.cpp «Первая, кто согласилась.»), the author's wording
    // (QA.md w1 №5): both rakes, «вторая, кто согласилась» here (Vera was the first, author 2026-11-21) and «ебашит как
    // лошадь» below
    co_await papik(Say { .text = "Вторая, кто согласилась. Я боялся, что ничего получше в моей жизни не будет.", .kind = BubbleKind::THOUGHT, .at = Point { 0.29f, 0.72f }, .width = 0.38f, .tailAt = Point { 0.7f, 0.421f } });
    // the rake of chapter 6, in its own words: «она как бы существовала. а я ебашил как лошадь», «я был не тут»
    panel({ .rect = { 0, 0.4f, 1, 0.42f }, .bg = img::ch7::e_yara_site, .focus = { 0.5f, 0.5f } });
    // the list in its <ul> (w3 H#12); the line number says «три ночи» (full-w5-H p64: five lines read as an evening's work)
    screen(screens7::chat({ "index.html:1184", "", "<h1>Яра</h1>", "<ul class=\"works\">", "<li>шлемы", "<li>мотоциклы", "<li>аэрография", "</ul>" }, 8));
    // placed by hand: the auto thought sat by Yara and its dots ran over «шлемы» on the screen (w1 H#7)
    co_await narrate("Потом он три ночи верстает ей сайт мастерской. Ебашит как лошадь.", Point { 0.8f, 0.1f }, 0.34f);
    co_await sfx("тук-тук", Point { 0.74f, 0.8f });   // in from the page edge (layout pass 3)   // the keys at night (full-w7-H p64)
    co_await narrate("Яра спит на диване, в комбинезоне. Ждала, когда он закончит.", Point { 0.18f, 0.16f }, 0.32f);
    // his face in the monitor light, a strip of its own: in the wide shot the thought stood right of «Яра спит…», read
    // before it (passed zone)
    panel({ .rect = { 0, 0.82f, 1, 0.18f }, .bg = img::ch7::e_yara_site, .focus = { 0.8f, 0.5f }, .zoom = 1.9f });
    co_await papik(Say { .text = "Как с Верой, бывшей. Она тут. А я опять не тут.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.5f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.55f } });

    co_await epWhatBecame(L, ch7, { .beside = ep::WithYara {} });

    page(Transition::FADE);   // time passes (w14: through the black)
    // the old frame repeated her asleep at dawn (wave o): one evening, two people, each alone
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::ch7::e_yara_evening, .focus = { 0.5f, 0.5f } });
    // «в телефоне» read as «with someone» (w1 H#6): he scrolls nothing, the rhyme of Vera is that he is with nobody
    co_await narrate("Вечер дома. Он за столом, листает ленту — ни с кем. Яра рядом красит шлем одна. Две чашки давно остыли.");
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::ch7::e_yara_evening_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1199f });
    screen(screens7::chat({ "Kuni", "", "kuni> мяу" }, 4));
    // layout pass 3: by hand, off his face on the right and off the screen: the auto box sat on his face
    co_await narrate("На мониторе «мяу». Он не отвечает. Не видит.", Point { 0.62f, 0.16f }, 0.36f);   // over the screen, under the seam
    co_await narrate("Через год они спокойно разойдутся. Двое хороших людей. Те же грабли, что с Верой: он опять был не тут. Ни с кем.", Point { 0.19f, 0.68f }, 0.36f);   // left of the screen, read after the box above it
    co_await theEnd(L, EndingId::JUMP_YARA, KuniAfter::LIVES);
}

}   // namespace story

KN_SANDBOX(ep_jump_yara) { co_await story::epilogueJumpYara(story::Ledger {}, story::Ch7Result {}); }
KN_SANDBOX(ep_jump_yara_skip) { co_await story::epilogueJumpYara(story::Ledger {}, story::Ch7Result { .party = story::ch7::PartySkip {} }); }
