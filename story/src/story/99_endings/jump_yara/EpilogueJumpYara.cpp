// Epilogue 🪂 «Прыгай. Яра» (docs/characters/owner/README.md «Концовки»: the same rake as with Vera): IRL. The party with Yara
// and the night after it are in chapter 7 (PartyYara.cpp, YaraNight.cpp); here the drift, step by step: a later Friday at
// Barsuk's, a month on, where the cat on his wrist has washed off («перерисую в субботу. приходи.»), the Saturday he does
// not come because he codes her workshop site three nights in a row, «ебашит как лошадь», «компик опять интереснее» (03_memory/02_locked/Vera.cpp),
// an evening of two cold mugs and «мяу» unanswered, and a year on a calm parting at her garage: two good people, nobody to
// blame.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/99_endings/jump_yara/Images.h"

using namespace kn;

namespace story {

Scene<> epilogueJumpYara(const Ledger& L, const beforeparty::invitation::Result& ch7) {
    co_await chapter({ .title = "Эпилог", .subtitle = "здесь и сейчас" });
    co_await epWake(L, ch7.move);

    // a later Friday at Barsuk's, clearly another evening (a month on, the string lights): the cat has washed off
    page(Transition::FADE);   // time passes (w14: through the black)
    music("jump");
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::jump_yara::e_stencil_fade, .focus = { 0.5f, 0.5f } });
    co_await narrate("Месяц спустя. Пятница у Барсука, уже другая.", Point { 0.8f, 0.1f }, 0.3f);
    KN_RECALLS(L, Moment::YARA_PAINTED_CAT_ON_PAPIKS_WRIST, "«почти смылась»: the cat she painted on his wrist at the party");
    co_await yara(Say { .text = "почти смылась.", .at = Point { 0.25f, 0.2f }, .tailAt = Point { 0.05f, 0.275f } });
    co_await yara(Say { .text = "перерисую в субботу. приходи.", .at = Point { 0.225f, 0.4f }, .join = true, .width = 0.26f, .tailAt = Point { 0.2375f, 0.1875f } });
    co_await papik(Say { .text = "приду.", .at = Point { 0.32f, 0.9f }, .tailAt = Point { 0.55f, 0.78f } });   // only his hand is drawn: the tail to it   // left of «перерисую…»'s right edge: the passed zone (layout pass fx4)
    // the Saturday: her text, his answer from the keyboard
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::invitation::phone_hand, .focus = { 0.517f, 0.3735f }, .zoom = 1.4859f });
    screen(screens::invitation::messenger("Яра", { { "Яра", "ты где? маркер сохнет" }, mine("сайт тебе доверстаю. в следующую субботу, ок?"), { "Яра", "ок." } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.12f });

    // the Saturdays he does not come: the rake of chapter 6, in its own words: «она как бы существовала. а я ебашил как
    // лошадь», «за компом было интереснее»
    page();
    panel({ .rect = { 0, 0, 1, 0.7f }, .bg = img::jump_yara::e_yara_site, .focus = { 0.5f, 0.5f } });
    // the list in its <ul> (w3 H#12); the line number says «три ночи» (full-w5-H p64: five lines read as an evening's work)
    screen(screens::invitation::chat({ "index.html:1184", "", "<h1>Яра</h1>", "<ul class=\"works\">", "<li>шлемы", "<li>мотоциклы", "<li>аэрография", "</ul>" }, 8));
    // placed by hand: the auto thought sat by Yara and its dots ran over «шлемы» on the screen (w1 H#7)
    co_await narrate("Три ночи подряд он верстает ей сайт мастерской. Ебашит как лошадь.", Point { 0.8f, 0.1f }, 0.34f);
    co_await sfx("тук-тук", Point { 0.74f, 0.8f });   // in from the page edge (layout pass 3)   // the keys at night (full-w7-H p64)
    co_await narrate("Яра спит на диване, в комбинезоне. Ждала, когда он закончит.", Point { 0.18f, 0.16f }, 0.32f);
    // his face in the monitor light, a strip of its own: in the wide shot the thought stood right of «Яра спит…», read
    // before it (passed zone)
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::jump_yara::e_yara_site, .focus = { 0.8f, 0.5f }, .zoom = 1.9f });
    co_await papik(Say { .text = "Как с Верой, бывшей. Компик опять интереснее.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.5f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.55f } });

    co_await epWhatBecame(L, ch7, { .beside = ep::WithYara {} });

    page(Transition::FADE);   // time passes (w14: through the black)
    // the old frame repeated her asleep at dawn (wave o): one evening, two people, each alone
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::jump_yara::e_yara_evening, .focus = { 0.5f, 0.5f } , .ignoreValidationErrors = true });
    // «в телефоне» read as «with someone» (w1 H#6): he scrolls nothing, the rhyme of Vera is that he is with nobody
    // co_await narrate("Вечер дома. Он за столом, листает ленту — ни с кем. Яра рядом красит шлем одна. Две чашки давно остыли.");
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::jump_yara::e_yara_evening_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1199f });
    screen(screens::invitation::chat({ "Kuni~", "", "kuni> мяу" }, 4));
    // layout pass 3: by hand, off his face on the right and off the screen: the auto box sat on his face
    co_await narrate("На мониторе «мяу». Он не отвечает. Не видит.", Point { 0.62f, 0.16f }, 0.36f);   // over the screen, under the seam

    // a year on: the calm parting at her garage, her words, a joke a beat too long (docs/characters/yara)
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.62f }, .bg = img::jump_yara::e_yara_part, .focus = { 0.45f, 0.45f } });
    co_await narrate("Через год. Днём, у её гаража.", Point { 0.83f, 0.08f }, 0.26f);
    // her face on the left of the hug: her line beside it, his answer and her joke on the close-up under it
    co_await yara(Say { .text = "ты хороший. просто за комп ты переживаешь больше, чем за меня.", .at = Point { 0.15f, 0.375f }, .width = 0.25f, .tailAt = Point { 0.3f, 0.3125f } });
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::jump_yara::e_yara_part, .focus = { 0.42f, 0.3f }, .zoom = 2.f });
    co_await papik(Say { .text = "я знаю.", .at = Point { 0.82f, 0.15f }, .tailAt = Point { 0.6f, 0.25f } });
    co_await yara(Say { .text = "лучший человек, с которым я встречалась.", .at = Point { 0.15f, 0.3f }, .width = 0.24f, .tailAt = Point { 0.325f, 0.3625f } });
    // co_await narrate("Двое хороших людей. Те же грабли, что с Верой.", Point { 0.15f, 0.775f }, 0.28f);   // under her joke, not right of it: the passed zone (its right edge = hers)
    co_await theEnd(L, EndingId::JUMP_YARA, KuniAfter::LIVES);
}

}   // namespace story

// the 🪂 route's ledger: the party with her and the night after it (events/OneParty.cpp checks both at the end)
KN_SANDBOX(ep_jump_yara) {
    story::Ledger L;
    L.apply(story::finale_act::friday::PartyAttended {}, story::finale_act::friday::YaraHome {});
    L.moments.add(story::Moment::YARA_PAINTED_CAT_ON_PAPIKS_WRIST);   // the balcony
    co_await story::epilogueJumpYara(L, story::beforeparty::invitation::Result { .yaraCame = true, .yaraHome = true });
}
