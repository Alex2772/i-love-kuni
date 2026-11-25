// 4.1 «Созвон с Мэй»: the daytime message in Russian, she insists on a call («хочу услышать твой голос»). On the call she is
// warm, funny and a little tired, remembers the cat, and asks nothing. ⭐ Ch4Mei: camera / voice only / later.
// Calm music throughout: nothing here may sound like a scam, that is the point of the route.
#include "Scenes.h"
#include "../ch2/Common.h"
#include "Screens.h"
#include "story/images/Ch4.h"

using namespace kn;
namespace sc = story::screens::ch4;

namespace story {

namespace {

Scene<> later() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch4::phone, .focus = { 0.5f, 0.5f }, .zoom = 1.2f });
    co_await papik(Say { .text = "Давай потом. Сегодня никак.", .at = Point { 0.834f, 0.107f }, .tailAt = Point { 0.83f, -0.05f } });   // his phone: he holds it, off the bottom
    sound("buzz");
    co_await mei(Say { .text = "конечно) только не пропадай насовсем 🌸", .at = Point { 0.1479f, 0.2f }, .tailAt = Point { 0.33f, 0.3f } });   // her voice is the phone; a bit lower than his: its top sat above the question (layout pass 1)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch4::phone_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1198f });   // close-up: the page was short
    co_await narrate("Он закрывает чат. Через минуту открывает снова: проверить, не написала ли ещё.", Point { 0.1435f, 0.725f });
}

Scene<> voiceOnly() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch4::phone, .focus = { 0.5f, 0.5f }, .zoom = 1.2f });
    // his voice from behind the phone (off the bottom), hers from the phone
    co_await papik(Say { .text = "Давай голосом. Камеру не буду.", .at = Point { 0.867f, 0.167f }, .tailAt = Point { 0.83f, -0.05f } });
    co_await mei(Say { .text = "хорошо) мне главное голос", .at = Point { 0.167f, 0.2f }, .tailAt = Point { 0.33f, 0.3f } });   // a bit lower than his: the reply's top sat above the question (layout pass 1)
    co_await narrate("Она говорит по-русски почти без акцента. Только «р» чуть мягче, чем у людей.", Point { 0.15f, 0.55f });
    // her «ой. ты смеёшься…» on the close-up, on the blank call screen: in the left column of the wide frame it lay on
    // the narration (passed zone, overlap)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch4::phone_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1198f });   // close-up: the page was short
    co_await mei(Say { .text = "ой. ты смеёшься как человек, который давно не смеялся.", .at = Point { 0.68f, 0.22f }, .width = 0.36f, .tailAt = Point { 0.62f, -0.04f } });
    co_await narrate("Он действительно давно не смеялся над чем-то, что сказали ему, а не показали.", Point { 0.36f, 0.72f }, 0.4f);
}

Scene<> video() {
    page();
    panel({ .rect = { 0, 0, 1, 0.4949f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 0.9093f } }, .bg = farSide(img::ch4::mei_call), .focus = { 0.5f, 0.45f } });   // her evening in Singapore, his day: two lights on one call («уже вечер» in her chat)
    // co_await narrate("Мэй на связи.", Point { 0.8f, 0.083f }, 0.36f);
    // her first reaction to his face opens the call (right after the box, left of it), then the day she sewed; «уже вечер» is in
    // her chat a page ago (reader wave w6-C: both read «ой» after the long line, and the evening twice)
    co_await mei(Say { .text = "ой. ты настоящий.", .at = Point { 0.8f, 0.3f }, .tailAt = Point { 0.6125f, 0.375f } });
    co_await mei(Say { .text = "я шила весь день. но сначала хотела увидеть тебя.", .at = Point { 0.775f, 0.625f }, .join = true, .tailAt = Point { 0.8375f, 0.3125f } });   // joined under «ой»: two tails side by side read as two takes (w27 p3)

    // his answer on his own face: in her laptop frame its tail ran into her (reader wave w2-C)
    panel({ .rect = { 0, 0.45f, 1, 0.25f }, .quad = { { 0, 0 }, { 1, 0.1795f }, { 1, 1 }, { 0, 1 } }, .bg = img::ch4::face_flattered_peek, .focus = { 0.4862f, 0.3875f }, .zoom = 1.1041f });   // Kuni peeks in from the door at the right edge: later she quotes «ой. ты настоящий», a call she was not at (w20 c, author)
    co_await papik(Say { .text = "Ты тоже… ничего себе.", .at = Point { 0.775f, 0.5f }, .width = 0.2f, .tailAt = Point { 0.5625f, 0.5875f } });   // on the window, off Kuni at the door (w20 c)
    co_await papik(Say { .text = "Не просит. Не льстит. Ей правда интересно?", .kind = BubbleKind::THOUGHT,
                         .at = Point { 0.1866f, 0.55f }, .tailAt = Point { 0.3625f, 0.4625f } });
    panel({ .rect = { 0.5f, 0.7f, 0.5f, 0.3f }, .bg = farSide(img::ch4::mei_call), .focus = { 0.45f, 0.4f } });   // not zoomed: room beside her face for her line
    co_await mei(Say { .text = "покажи кота?", .at = Point { 0.2f, 0.22f }, .width = 0.38f, .tailAt = Point { 0.44f, 0.42f } });   // over the mannequin, left of her face
    // the cat is in his camera, not in her frame (ArtContinuity.CaptionNamesWhatThePictureShows)
    panel({ .rect = { 0, 0.7f, 0.5f, 0.3f }, .bg = img::ch4::mei_cat, .focus = { 0.5f, 0.5f }, .zoom = 1.1f });
    co_await narrate("Он разворачивает камеру. Кот открывает глаз. Оценивает. Закрывает.", Point { 0.4f, 0.18f }, 0.75f);   // wider, so shorter: its bottom lay on the cat (w31 c p3)   // a column on the dark window, off the cat's head it is about (w27 p3)   // narrower: at 0.9 of the half-row it was ~45% of the page (layout pass 1)   // up on the dark window, shorter: it covered half the cat (w20 c)

    page();
    // her laugh and her shy «глупость» drawn as such: three frames of one pose with the hand at her cheek (p3–4) read as a
    // still picture (reader wave w8-C, both readers)
    panel({ .rect = { 0, 0, 1, 0.22f }, .bg = farSide(img::ch4::mei_call_laugh), .focus = { 0.5f, 0.4f }, .zoom = 1.3f });
    co_await mei(Say { .text = "ахаха! он тоже уставший. вы с ним похожи.", .at = Point { 0.83f, 0.31f }, .tailAt = Point { 0.6625f, 0.4f } });
    panel({ .rect = { 0, 0.22f, 1, 0.28f }, .bg = farSide(img::ch4::mei_call_shy), .focus = { 0.5f, 0.45f } });
    co_await mei(Say { .text = "можно глупость?", .at = Point { 0.82f, 0.24f }, .width = 0.26f, .tailAt = Point { 0.58f, 0.32f } });   // two joined bubbles: the English column was 9 lines (w13 c)
    co_await mei(Say { .text = "я давно ни с кем так не болтала. просто так.", .at = Point { 0.8f, 0.775f }, .join = true, .width = 0.34f, .tailAt = Point { 0.85f, 0.15f } });   // the second half of the split line, joined under «можно глупость?» (w13 c)
    // his answer on his own face, hers on hers: his tail out of the laptop down to the next frame passed by her
    // «тогда звони мне…» and gave it to him (reader wave w3-C, п. 5)
    panel({ .rect = { 0.58f, 0.5f, 0.42f, 0.22f }, .bg = img::ch4::face_flattered, .focus = { 0.38f, 0.4f } });
    co_await papik(Say { .text = "Это не глупость", .at = Point { 0.2f, 0.22f }, .width = 0.4f, .tailAt = Point { 0.45f, 0.6f } });   // on the mirror left of his face, high: the right panel is read first, low it came after her «тогда звони» (w16 c)   // «ГЛУПОС-ТЬ» was the engine: no vowelless part of a word now (Wrap.NoVowellessPartsNorClusterBreaks); wider it lay on his face (w20 c, all three)
    panel({ .rect = { 0.1f, 0.5f, 0.48f, 0.22f }, .bg = farSide(img::ch4::mei_call), .focus = { 0.3846f, 0.3955f }, .zoom = 1.3f });
    co_await mei(Say { .text = "тогда звони. когда захочется, а не когда надо. ладно?", .at = Point { 0.05f, 0.475f }, .width = 0.675f, .tailAt = Point { 0.56f, 0.42f } });   // left of her hand at the chin: the English column lay on it (w27 p4)
    panel({ .rect = { 0, 0.72f, 1, 0.28f }, .bg = img::ch4::face_flattered, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "Ладно", .at = Point { 0.8f, 0.15f }, .tailAt = Point { 0.6625f, 0.275f } });
    co_await narrate("Экран погас. А он всё улыбается.", Point { 0.1487f, 0.2158f });
}

}   // namespace

Scene<ch4::Mei> ch4Mei(Ledger& L, const Ch3Result& ch3) {
    if (ch3.meiBlocked()) co_return ch4::MeiNotOffered {};
    music("daily");
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch4::phone, .focus = { 0.5f, 0.4f } });   // the clock at the top of the screen in the frame (w6-C: cut by the border)
    screen(sc::chat("13:30", { { "Мэй", "Привет) у меня уже вечер, я только закончила шить" },
                               { "Мэй", "слушай, можно я тебя украду на созвон?" },
                               { "Мэй", "хочу услышать твой голос. переписка — как письма: красиво, но не живое" } }));
    sound("buzz");
    // the buzz heard on the page (reader wave w8-C), and a click to look at it: in landscape the camera frames the newest
    // panel (Story.NoPanelIsPassedByTheCamera)
    co_await sfx("вжжж", Point { 0.16f, 0.15f });   // over the window, off the chat
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch4::mei_writes_first_gold, .focus = { 0.6f, 0.4f } });   // the old-gold armchair of the next pages, not a burgundy sofa (w19 c, author)   // him on the sofa, not his call face: that one is on both pages of the call (Story.NoFrameIsStuckForThreePages); not a blank phone close-up
    co_await narrate("Мэй пишет первой. Опять.");

    auto mei = co_await pick<ch4::Mei>(L, {
        { .text = "Позвонить с камерой", .pick = ch4::MeiVideo {} },
        { .text = "Позвонить голосом", .pick = ch4::MeiVoice {} },
        { .text = "«Потом»", .pick = ch4::MeiLater {} },
    });
    co_await match(mei,
                   [](ch4::MeiVideo) { return video(); },
                   [](ch4::MeiVoice) { return voiceOnly(); },
                   [](ch4::MeiLater) { return later(); },
                   [](ch4::MeiNotOffered) -> Scene<> { co_return; });
    co_return mei;
}

}   // namespace story

KN_SANDBOX(ch4_mei) {
    story::Ledger L;
    co_await story::ch4Mei(L, story::Ch3Result {});
}

KN_SANDBOX(ch4_mei_barsuk) {
    story::Ledger L;
    co_await story::ch4Mei(L, story::Ch3Result { .mei = story::ch3::MeiAskBarsuk {} });
}
// Kuni was here 😸
