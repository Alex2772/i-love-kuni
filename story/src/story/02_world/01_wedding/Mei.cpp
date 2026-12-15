// 4.1 «Созвон с Мэй»: the daytime message in Russian, she insists on a call («хочу услышать твой голос»). On the call she is
// warm, funny and a little tired, remembers the cat, and asks nothing. ⭐ Ch4Mei: camera / voice only / later.
// Calm music throughout: nothing here may sound like a scam, that is the point of the route.
#include "Scenes.h"
#include "story/01_meeting/03_list/Common.h"
#include "Screens.h"
#include "story/01_meeting/05_chats/Images.h"
#include "story/02_world/01_wedding/Images.h"

using namespace kn;
namespace sc = story::screens::wedding;

namespace story {

namespace {

/// What he does besides the cat: the exchange she will ask him about in chapter 8 (the seed of «давай вместе вложим»,
/// author 2026-12-01: he really trades shitcoins, the platform must hit his hobby, not the void). `top`: the y of the
/// row on the page, `h`: the height of its two rows (the voice call has the page to itself).
Scene<> trader(bool video, float top, float h = 0.66f) {
    const float row1 = h * 0.545f, row2 = h - row1;
    // her question on her frame (right, read first), his answer on his (left)
    panel({ .rect = { 0.5f, top, 0.5f, row1 }, .bg = video ? farSide(img::wedding::mei_call_shy) : img::wedding::phone_close, .focus = video ? Point { 0.45f, 0.4f } : Point { 0.5f, 0.5f }, .zoom = video ? 1.2f : 1.1198f });
    co_await mei(Say { .text = "а ты чем живёшь? кроме кота)", .at = Point { 0.22f, 0.2f }, .width = 0.36f, .tailAt = video ? Point { 0.42f, 0.36f } : Point { 0.5f, -0.05f } });
    panel({ .rect = { 0, top, 0.5f, row1 }, .bg = img::wedding::face_flattered, .focus = { 0.42f, 0.42f }, .zoom = 1.3f });
    co_await papik(Say { .text = "код пишу. и щиткоины гоняю", .at = Point { 0.2f, 0.75f }, .width = 0.4f, .tailAt = Point { 0.4375f, 0.55f } });
    // her laugh, the whole width: she knows nothing about it, and he is the one who knows
    // the voice call: he laughs with the phone at his ear in the armchair, her voice from it
    panel({ .rect = { 0, top + row1, 1, row2 }, .bg = video ? farSide(img::wedding::mei_call_laugh) : img::wedding::smile_phone, .focus = video ? Point { 0.5f, 0.4f } : Point { 0.35f, 0.4f }, .zoom = 1.3f });
    if (video) {
        co_await mei(Say { .text = "щит… что? ахах", .at = Point { 0.82f, 0.25f }, .width = 0.24f, .tailAt = Point { 0.62f, 0.4f } });
        co_await mei(Say { .text = "научишь когда-нибудь?)", .at = Point { 0.8f, 0.72f }, .join = true, .width = 0.26f, .tailAt = Point { 0.82f, 0.25f } });
    } else {
        // her voice from the phone in his hand, on the wall by the fireplace: right of it was his cheek
        co_await mei(Say { .text = "щит… что? ахах", .at = Point { 0.2f, 0.22f }, .width = 0.24f, .tailAt = Point { 0.43f, 0.45f } });
        co_await mei(Say { .text = "научишь когда-нибудь?)", .at = Point { 0.18f, 0.7f }, .join = true, .width = 0.26f, .tailAt = Point { 0.2f, 0.22f } });
    }
}

/// The end of the call: a client comes in for a fitting and she hangs up first: she has her own life. No thought over it
/// (author 2026-12-01: «первая положила трубку» / «ей правда ничего не надо» tied to nothing around them).
/// `top`: where it starts on the page; 0 opens a page of its own.
Scene<> hangsUpFirst(bool video, float top = 0) {
    if (top == 0) page();
    const float row = (1 - top) / 2;
    panel({ .rect = { 0, top, 1, row }, .bg = video ? farSide(img::wedding::mei_call_busy) : img::wedding::mei_writes_first_gold, .focus = { 0.5f, 0.42f } });
    co_await mei(Say { .text = "ой. клиентка на примерку пришла", .at = Point { 0.15f, 0.2f }, .width = 0.26f, .tailAt = video ? Point { 0.4f, 0.32f } : Point { 0.49f, 0.5f } });   // into the phone in his hand
    co_await mei(Say { .text = "всё, бегу) не скучай", .at = Point { 0.14f, 0.775f }, .join = true, .width = 0.22f, .tailAt = Point { 0.15f, 0.2f } });
    // the call screen, then his face: the smile stays after the screen goes dark
    panel({ .rect = { 0.5f, top + row, 0.5f, row }, .bg = img::chats::phone, .focus = { 0.53f, 0.44f }, .zoom = 1.6f });   // phone_close crops its screen off the frame
    screen(sc::chat("14:17", { { "Мэй", video ? "видеозвонок завершён · 47 мин" : "звонок завершён · 47 мин" } }));
    co_await beat();
    panel({ .rect = { 0, top + row, 0.5f, row }, .bg = img::wedding::face_flattered_peek, .focus = { 0.62f, 0.42f }, .ignoreValidationErrors = true });   // Kuni at the door again: she was at the call (p1); his smile, wordless
}

Scene<> later() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::chats::phone, .focus = { 0.5f, 0.5f }, .zoom = 1.2f });
    co_await papik(Say { .text = "Давай потом. Сегодня никак.", .at = Point { 0.834f, 0.107f }, .tailAt = Point { 0.83f, -0.05f } });   // his phone: he holds it, off the bottom
    sound("buzz");
    co_await mei(Say { .text = "конечно) только не пропадай насовсем 🌸", .at = Point { 0.1479f, 0.2f }, .tailAt = Point { 0.33f, 0.3f } });   // her voice is the phone; a bit lower than his: its top sat above the question (layout pass 1)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::wedding::phone_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1198f });   // close-up: the page was short
    co_await narrate("Он закрывает чат. Через минуту открывает снова: проверить, не написала ли ещё.", Point { 0.1435f, 0.725f });
}

Scene<> voiceOnly() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::chats::phone, .focus = { 0.5f, 0.5f }, .zoom = 1.2f });
    // his voice from behind the phone (off the bottom), hers from the phone
    co_await papik(Say { .text = "Давай голосом. Камеру не буду.", .at = Point { 0.867f, 0.167f }, .tailAt = Point { 0.83f, -0.05f } });
    co_await mei(Say { .text = "хорошо) мне главное голос", .at = Point { 0.167f, 0.2f }, .tailAt = Point { 0.33f, 0.3f } });   // a bit lower than his: the reply's top sat above the question (layout pass 1)
    co_await narrate("Она говорит по-русски почти без акцента. Только «р» чуть мягче, чем у людей.", Point { 0.15f, 0.55f });
    // her «ой. ты смеёшься…» on the close-up, on the blank call screen: in the left column of the wide frame it lay on
    // the narration (passed zone, overlap)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::wedding::phone_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1198f });   // close-up: the page was short
    co_await mei(Say { .text = "ой. ты смеёшься как человек, который давно не смеялся.", .at = Point { 0.68f, 0.22f }, .width = 0.36f, .tailAt = Point { 0.62f, -0.04f } });
    co_await narrate("Он действительно давно не смеялся над чем-то, что сказали ему, а не показали.", Point { 0.36f, 0.72f }, 0.4f);
    page();
    co_await trader(false, 0, 1);
    co_await hangsUpFirst(false);
}

Scene<> video() {
    page();
    panel({ .rect = { 0, 0, 1, 0.4949f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 0.9093f } }, .bg = farSide(img::wedding::mei_call), .focus = { 0.5f, 0.45f } });   // her evening in Singapore, his day: two lights on one call («уже вечер» in her chat)
    // co_await narrate("Мэй на связи.", Point { 0.8f, 0.083f }, 0.36f);
    // her first reaction to his face opens the call (right after the box, left of it), then the day she sewed; «уже вечер» is in
    // her chat a page ago (reader wave w6-C: both read «ой» after the long line, and the evening twice)
    co_await mei(Say { .text = "ой. ты настоящий.", .at = Point { 0.8f, 0.3f }, .tailAt = Point { 0.6125f, 0.375f } });
    co_await mei(Say { .text = "я шила весь день. но сначала хотела увидеть тебя.", .at = Point { 0.775f, 0.625f }, .join = true, .tailAt = Point { 0.8375f, 0.3125f } });   // joined under «ой»: two tails side by side read as two takes (w27 p3)

    // his answer on his own face: in her laptop frame its tail ran into her (reader wave w2-C)
    panel({ .rect = { 0, 0.45f, 1, 0.25f }, .quad = { { 0, 0 }, { 1, 0.1795f }, { 1, 1 }, { 0, 1 } }, .bg = img::wedding::face_flattered_peek, .focus = { 0.4862f, 0.3875f }, .zoom = 1.1041f });   // Kuni peeks in from the door at the right edge: later she quotes «ой. ты настоящий», a call she was not at (w20 c, author)
    co_await papik(Say { .text = "Ты тоже… ничего себе.", .at = Point { 0.775f, 0.5f }, .width = 0.2f, .tailAt = Point { 0.5625f, 0.5875f } });   // on the window, off Kuni at the door (w20 c)
    co_await papik(Say { .text = "Не просит. Не льстит. Ей правда интересно?", .kind = BubbleKind::THOUGHT,
                         .at = Point { 0.1866f, 0.55f }, .tailAt = Point { 0.3625f, 0.4625f } });
    panel({ .rect = { 0.5f, 0.7f, 0.5f, 0.3f }, .bg = farSide(img::wedding::mei_call), .focus = { 0.45f, 0.4f } });   // not zoomed: room beside her face for her line
    co_await mei(Say { .text = "покажи кота?", .at = Point { 0.2f, 0.22f }, .width = 0.38f, .tailAt = Point { 0.44f, 0.42f } });   // over the mannequin, left of her face
    // the cat is in his camera, not in her frame (ArtContinuity.CaptionNamesWhatThePictureShows)
    panel({ .rect = { 0, 0.7f, 0.5f, 0.3f }, .bg = img::wedding::mei_cat, .focus = { 0.5f, 0.5f }, .zoom = 1.1f });
    co_await narrate("Он разворачивает камеру. Кот открывает глаз. Оценивает. Закрывает.", Point { 0.4f, 0.18f }, 0.75f);   // wider, so shorter: its bottom lay on the cat (w31 c p3)   // a column on the dark window, off the cat's head it is about (w27 p3)   // narrower: at 0.9 of the half-row it was ~45% of the page (layout pass 1)   // up on the dark window, shorter: it covered half the cat (w20 c)

    page();
    // her laugh at the cat, then what he does: three frames of one pose with the hand at her cheek (p3–4) read as a
    // still picture (reader wave w8-C, both readers)
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = farSide(img::wedding::mei_call_laugh), .focus = { 0.5f, 0.4f }, .zoom = 1.3f });
    co_await mei(Say { .text = "ахаха! он тоже уставший. вы с ним похожи.", .at = Point { 0.83f, 0.31f }, .tailAt = Point { 0.6625f, 0.4f } });
    co_await trader(true, 0.34f);

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = farSide(img::wedding::mei_call_shy), .focus = { 0.5f, 0.45f } });
    co_await mei(Say { .text = "можно глупость?", .at = Point { 0.82f, 0.24f }, .width = 0.26f, .tailAt = Point { 0.58f, 0.32f } });   // two joined bubbles: the English column was 9 lines (w13 c)
    co_await mei(Say { .text = "я давно ни с кем так не болтала. просто так.", .at = Point { 0.8f, 0.775f }, .join = true, .width = 0.34f, .tailAt = Point { 0.85f, 0.15f } });   // the second half of the split line, joined under «можно глупость?» (w13 c)
    // his answer on his own face, hers on hers: his tail out of the laptop down to the next frame passed by her
    // «тогда звони мне…» and gave it to him (reader wave w3-C, п. 5)
    panel({ .rect = { 0.58f, 0.45f, 0.42f, 0.55f }, .bg = img::wedding::face_flattered, .focus = { 0.38f, 0.4f } });
    co_await papik(Say { .text = "Это не глупость", .at = Point { 0.2f, 0.22f }, .width = 0.4f, .tailAt = Point { 0.425f, 0.4375f } });   // on the mirror left of his face, high: the right panel is read first, low it came after her «тогда звони» (w16 c)   // «ГЛУПОС-ТЬ» was the engine: no vowelless part of a word now (Wrap.NoVowellessPartsNorClusterBreaks); wider it lay on his face (w20 c, all three)
    panel({ .rect = { 0, 0.45f, 0.58f, 0.55f }, .bg = farSide(img::wedding::mei_call), .focus = { 0.4054f, 0.3968f }, .zoom = 1.3f });
    co_await mei(Say { .text = "тогда звони. когда захочется, а не когда надо. ладно?", .at = Point { 0.325f, 0.775f }, .width = 0.675f, .tailAt = Point { 0.6375f, 0.6375f } });   // left of her hand at the chin: the English column lay on it (w27 p4)
    // «Ладно» and the end of the call on the next page (author 2026-12-01: the page was crammed)
    page();
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::wedding::face_flattered, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "Ладно", .at = Point { 0.8f, 0.15f }, .tailAt = Point { 0.6625f, 0.275f } });
    co_await hangsUpFirst(true, 0.34f);
}

}   // namespace

Scene<world::wedding::Mei> ch4Mei(Ledger& L, const meeting::chats::Result& ch3) {
    if (ch3.meiBlocked()) co_return world::wedding::MeiNotOffered {};
    music("daily");
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::chats::phone, .focus = { 0.5f, 0.4f } });   // the clock at the top of the screen in the frame (w6-C: cut by the border)
    screen(sc::chat("13:30", { { "Мэй", "Привет) у меня уже вечер, я только закончила шить" },
                               { "Мэй", "слушай, можно я тебя украду на созвон?" },
                               { "Мэй", "хочу услышать твой голос. переписка — как письма: красиво, но не живое" } }));
    sound("buzz");
    // the buzz heard on the page (reader wave w8-C), and a click to look at it: in landscape the camera frames the newest
    // panel (Story.NoPanelIsPassedByTheCamera)
    co_await sfx("вжжж", Point { 0.16f, 0.15f });   // over the window, off the chat
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::wedding::mei_writes_first_gold, .focus = { 0.6f, 0.4f } });   // the old-gold armchair of the next pages, not a burgundy sofa (w19 c, author)   // him on the sofa, not his call face: that one is on both pages of the call (Story.NoFrameIsStuckForThreePages); not a blank phone close-up
    co_await narrate("Мэй пишет первой. Опять.");

    auto mei = co_await pick<world::wedding::Mei>(L, {
        { .text = "Позвонить с камерой", .pick = world::wedding::MeiVideo {} },
        { .text = "Позвонить голосом", .pick = world::wedding::MeiVoice {} },
        { .text = "«Потом»", .pick = world::wedding::MeiLater {} },
    });
    co_await match(mei,
                   [](world::wedding::MeiVideo) { return video(); },
                   [](world::wedding::MeiVoice) { return voiceOnly(); },
                   [](world::wedding::MeiLater) { return later(); },
                   [](world::wedding::MeiNotOffered) -> Scene<> { co_return; });
    co_return mei;
}

}   // namespace story

KN_SANDBOX(ch4_mei) {
    story::Ledger L;
    co_await story::ch4Mei(L, story::meeting::chats::Result {});
}

// Kuni was here 😸
