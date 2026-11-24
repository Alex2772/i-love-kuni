// The party «четыре пары» (IRL). There is only one (author 2026-11-13: «вечеринка была всего одна, она проходила в IRL»):
// Barsuk invites in 7.1 for a Friday three weeks ahead, and it happens in the epilogues. 🐾 — with the phone in his hand, she
// on the screen, nobody else sees her (the icebreaker: the phone goes into the pocket and he drags Barsuk by the hand, the
// pinky, Varya's «а ты правда любишь Куни?», then the balcony). 💀 — alone among the couples («а ты с кем?» — «сам»).
// 🪂 Яра has its own (EpilogueJumpYara.cpp), 💸 doesn't go. The film at home (7.1 «не пойду») stays in chapter 7.
#include "Parts.h"
#include "Screens.h"
#include "story/images/Ch7.h"

using namespace kn;

namespace story {
namespace {

/// How he answered Barsuk three weeks ago, when it isn't how he comes now.
AString answerThen(const Ch7Result& ch7, bool withHer) {
    if (withHer && std::holds_alternative<ch7::PartyAlone>(ch7.party)) return "Три недели назад он писал Барсуку «приду один». Телефон всё равно в руке.";
    if (std::holds_alternative<ch7::PartySkip>(ch7.party)) return "Три недели назад он написал «не смогу». Барсук позвал ещё раз. Он едет.";
    if (!withHer && ch7.tookKuni()) return "Три недели назад он обещал ей: «пошли вместе».";
    return {};
}

/// Barsuk says hello to her and, if `talk`, asks how she knows about his Fridays: a row of two frames `hello` tall, then
/// down to `bottom` of the page. Barsuk sits on the left of the room, the phone and he are on the right: in one frame each
/// answer stood right of the line before it, a staircase read backwards (w28 e p88, passed zone). So each line is on a
/// frame of its own, Barsuk's on the right ones (read first), the answers on the left ones, the same room cropped on who
/// speaks. With no talk the second row is one frame: his shy «нормальная», the caption under it.
Scene<> barsukMeetsHer(float hello, float bottom, bool talk) {
    constexpr float BARSUK = 0.2f, PHONE = 0.72f;   // the crops, art x: Barsuk with Varya; the phone in his hand with him
    panel({ .rect = { 0.5f, 0, 0.5f, hello }, .bg = img::ch7::ep_party_phone_irl, .focus = { BARSUK, 0.45f } });
    co_await barsuk(Say { .text = "привет, Куни", .at = Point { 0.3f, 0.12f }, .tailAt = Point { 0.32f, 0.42f } });   // over Barsuk, not Varya
    panel({ .rect = { 0, 0, 0.5f, hello }, .bg = img::ch7::ep_party_phone_irl, .focus = { PHONE, 0.45f } });
    co_await kuni(Say { .text = talk ? "привет, Барсук. ты по пятницам скучал, я в курсе." : "привет, Барсук", .at = talk ? AOptional<Point> {} : Point { 0.35f, 0.3f }, .tailAt = Point { 0.24f, 0.58f } });   // from the phone in his hand
    // his blush and sweat drawn where «так он стесняется» is said (full-w7-G p46, both readers); he asks: she knows about
    // his Fridays, he told nobody but him on the balcony; he answers by his own face (w3 G#5)
    if (!talk) {
        panel({ .rect = { 0, hello, 1, bottom - hello }, .bg = img::ch7::ep_party_phone_irl_blush, .focus = { 0.4f, 0.45f }, .zoom = 1.3f });
        co_await barsuk(Say { .text = "…ну. нормальная.", .at = Point { 0.3f, 0.15f }, .tailAt = Point { 0.14f, 0.4f } });   // not a third «привет» (wave p)
        // the art scowls with crossed arms right after «я за тебя рад» (w2 G#9): that is how he is shy
        co_await narrate("Барсук хмурится. Так он стесняется.", Point { 0.2f, 0.86f }, 0.34f);
        co_return;
    }
    panel({ .rect = { 0.5f, hello, 0.5f, bottom - hello }, .bg = img::ch7::ep_party_phone_irl_blush, .focus = { BARSUK, 0.45f } });
    // his shout over his head, then the box on the sofa under him: between them by his head it lay on his face and Varya's
    co_await barsuk(Say { .text = "ты ей рассказал?!", .at = Point { 0.33f, 0.12f }, .tailAt = Point { 0.27f, 0.36f } });
    // the art scowls with crossed arms right after «я за тебя рад» (w2 G#9): that is how he is shy
    co_await narrate("Барсук хмурится. Так он стесняется.", Point { 0.3f, 0.86f }, 0.52f);   // wide, so low: off his crossed arms
    panel({ .rect = { 0, hello, 0.5f, bottom - hello }, .bg = img::ch7::ep_party_phone_irl_blush, .focus = { PHONE, 0.42f } });
    co_await papik("она сама");
}

}   // namespace

Scene<> epPartyWithKuni(const Ledger& L, const Ch7Result& ch7, bool diary) {
    music("jump");
    page(Transition::FADE);   // time passes (w14: through the black)
    // how he answered three weeks ago: a strip of its own over the room (in one box with the room it was a banner across
    // the page, WIDE; two stacked at the top-left lay on each other)
    const AString then = answerThen(ch7, true);
    const float strip = then.empty() ? 0.f : 0.08f;
    if (!then.empty()) {
        panel({ .rect = { 0, 0, 1, strip }, .bg = img::ch7::party_enter_irl, .focus = { 0.5f, 0.08f }, .zoom = 2.f });   // the garland
        co_await narrate(then, Point { 0.3f, 0.5f }, 0.5f);
    }
    panel({ .rect = { 0, strip, 1, 0.42f }, .bg = img::ch7::party_enter_irl, .focus = { 0.5f, 0.45f } });
    // the first box over the middle, its right edge level with the window: every line after it is left of and under that
    // edge (passed zone, w28 e p78: from the top left corner «с Куней» on the right was a staircase read backwards)
    co_await narrate("Пятница у Барсука. Он входит с Куней в телефоне.",
                     Point { 0.45f, 0.17f }, 0.42f);   // a column, under half the frame (w35 e p79); low, off the box of the strip above (w16 e); was wide, so short: two rows over the window; low, off the box of the strip above (w16 e)
    // over the sofa, not on a guest's head; his answer by him, not on the guests (w2 G#6)
    co_await olya(Say { .text = "ой, а ты с кем?", .at = Point { 0.5f, 0.4f }, .width = 0.34f, .tailAt = Point { 0.3f, 0.5f } });   // on the window, down to her: on the wall left of the sofa his answer stood right of it (w28 e p78)   // on the wall by the lamp, off the guests' heads (w26 e)   // Olya hides her smile there (wave o)
    co_await papik(Say { .text = "с Куней", .at = Point { 0.56f, 0.6f }, .tailAt = Point { 0.75f, 0.224f } });   // under Olya's line, above the phone, not right of it (w28 e p78)   // up to him, still under Olya's question: at 0.8 its tail ran the frame's height to his mouth (w27 e p78)
    // what the others see, after his answer, under it: between her question and his answer it was read
    // before «с Куней» (w16 e); off his face (w3 G#1: over half of it his hair read as glasses)
    co_await narrate("Остальные видят человека со светящимся экраном.", Point { 0.54f, 0.88f }, 0.32f);   // a column on the floor right of the guests' knees: on the left it lay on the guests it talks about (w28 e p78)   // (w16 e); narrower, the pizza and legs read (w26 e)

    panel({ .rect = { 0.5f, 0.42f + strip, 0.5f, 0.58f - strip }, .bg = img::ch7::party_enter_irl, .focus = { 0.4f, 0.4f }, .zoom = 1.8f });   // full height: the bottom right was empty
    co_await narrate("Оля сдерживает смех. Варя не смеётся. Улыбается.", Point { 0.72f, 0.12f }, 0.5f);   // «Варя — нет» read as «Варя смеётся» (n_*, two readers)
    // her word as her own line, on her: in the box nobody heard her say it, and then «первая говорит с ней» (full-w6-G p38)
    co_await varya(Say { .text = "красиво", .at = Point { 0.62f, 0.6f }, .tailAt = Point { 0.8f, 0.76f } });

    panel({ .rect = { 0, 0.42f + strip, 0.5f, 0.58f - strip }, .bg = img::ch7::party_enter_irl, .focus = { 0.75f, 0.4f }, .zoom = 1.8f });
    if (L.notes.has(Note::VARYA_NAME)) {
        co_await narrate("Он кивает Варе. Варя понимает: она первая спросила её имя, он записал.");   // the note «Варя спросила её имя первой» pays off
    } else {
        co_await papik(Say { .text = "Варя. Опять она первая говорит с ней как с человеком.", .kind = BubbleKind::THOUGHT, .at = Point { 0.55f, 0.68f }, .tailAt = Point { 0.45f, 0.42f } });   // under his face   // first in what (wave o, all four)
    }

    page();
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::ch7::icebreaker_irl2, .focus = { 0.5f, 0.45f } });
    // the scene box first, on the right (n_baby: the shout on the right was read before «Кухня…»)
    // the art is a crowd: «четыре пары» is the party's name, the flat fills up anyway (full-w6-G p39)
    co_await narrate("Кухня, тесно. Нужны обе руки. Телефон — в карман, экраном вниз.", Point { 0.78f, 0.13f }, 0.36f);   // a column: the strip (w16 e)   // «тесно», not «толпа»: a party of four couples, the art thinned to ~9 people (w23 e)
    co_await barsuk(Say { .text = "кто за льдом? там в морозилке!", .at = Point { 0.81f, 0.47f }, .width = 0.32f, .tailAt = Point { 0.6f, 0.45f } });   // on the fridge beside him: under him it lay on his beard (FACE_TOUCH); on the left its tail crossed him (the hoodie)   // up off the sfx «пардон-пардон» (w13 e: BubblesAppearInMangaOrder)
    co_await sfx("пардон-пардон", Point { 0.25f, 0.76f }, 0.52f);   // two lines, «пардон-» a line, over the crowd's backs left of the hands: 0.42 wide it broke into three, ran under the next row and could not be read to the end (w27 e p79)   // smaller and left: its end lay on the joined hands, the gag of the page (w23 e)   // down and left: at 0.66/0.73 «дон» lay on «кто за льдом» (w20 e)   // up across the bodies, off the joined hands that are the gag of the page (w20 e)   // bottom left on the crowd's backs, off the clasped hands (w16 e)   // up: the two English lines ran into the next row (w13 e EN)   // under the crowd, not through Barsuk's line (sfxCoverError)

    // the way back first, on the right: he pulls «her» by the hand, it is Barsuk, «…ты чё»; then, on the left, the yelp
    // behind and he lets go. The yelp on the right read as him dropping Barsuk before he ever pulled him (w33 e p80)
    // Barsuk in the crop, the box over both heads, his «…ты чё» on the chests under the faces: under Barsuk it lay on his
    // beard (w32 e p80)
    panel({ .rect = { 0.5f, 0.38f, 0.5f, 0.3f }, .bg = img::ch7::icebreaker_irl2, .focus = { 0.4f, 0.22f }, .zoom = 1.7f });
    co_await narrate("Обратно он тянет за руку «её». А это Барсук.", Point { 0.72f, 0.14f }, 0.4f);   // a column in the top right, off the heads: 0.86 wide it was a strip (w35 e p80)
    co_await barsuk(Say { .text = "…ты чё", .at = Point { 0.62f, 0.8f }, .width = 0.3f, .tailAt = Point { 0.8f, 0.7f } });

    // the guy at the fridge who yelps: Olya is not in this crop (i1)
    panel({ .rect = { 0, 0.38f, 0.5f, 0.3f }, .bg = img::ch7::icebreaker_irl2, .focus = { 0.7f, 0.45f }, .zoom = 1.5f });
    co_await narrate("Сзади кто-то ойкает. Он бросает Барсука.");

    panel({ .rect = { 0, 0.68f, 1, 0.32f }, .bg = look(L, img::ch7::phone_party, img::ch7::phone_party_pink, img::ch7::phone_party_conf, img::ch7::phone_party_conf_pink), .focus = { 0.51f, 0.45f }, .zoom = 1.3f });
    sound("bell_collar");
    co_await narrate("Достаёт телефон.");

    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = look(L, img::ch7::phone_party, img::ch7::phone_party_pink, img::ch7::phone_party_conf, img::ch7::phone_party_conf_pink), .focus = { 0.51f, 0.45f } });
    // a staircase her / him / her / him (reader review 2026-11-13: «не отпускал» on the left read before «отпустил»)
    co_await kuni(Say { .text = "ты меня отпустил", .kind = BubbleKind::WHISPER, .at = Point { 0.717f, 0.233f }, .tailAt = Point { 0.51f, 0.388f } });   // up, clearly over his answer (w16 e)
    // the phone is in his own hand, the camera: his tails go down out of the frame
    co_await papik(Say { .text = "не отпускал. перепутал.", .kind = BubbleKind::WHISPER, .at = Point { 0.167f, 0.317f }, .tailAt = Point { -0.05f, 0.32f } });
    co_await kuni(Say { .text = "ты барсука за руку держал", .kind = BubbleKind::WHISPER, .at = Point { 0.2f, 0.517f }, .tailAt = Point { 0.51f, 0.388f } });   // left, off his thumb at the phone (w20 e)
    co_await papik(Say { .text = "…да", .kind = BubbleKind::WHISPER, .at = Point { 0.2f, 0.78f }, .tailAt = Point { 0.2f, 1.05f } });

    panel({ .rect = { 0.5f, 0.4f, 0.5f, 0.3f }, .bg = img::ch7::icebreaker_irl2, .focus = { 0.48f, 0.35f }, .zoom = 1.8f });   // both heads: «чё ржёте?» is Barsuk's
    co_await sfx("пф-ф-ха-ха", Point { 0.5f, 0.1f });   // over the wall, not on the girl's face behind them (full-w5-G p40)
    co_await barsuk(Say { .text = "чё ржёте?", .at = Point { 0.7f, 0.8f }, .tailAt = Point { 0.715f, 0.518f } });   // under Barsuk on the right, not by him   // in: the page edge cut it (w16 e)

    panel({ .rect = { 0, 0.4f, 0.5f, 0.3f }, .bg = look(L, img::ch7::palm_glass_irl, img::ch7::palm_glass_irl_pink, img::ch7::palm_glass_irl_conf, img::ch7::palm_glass_irl_conf_pink), .focus = { 0.25f, 0.5f }, .zoom = 1.8f });
    co_await narrate("На диване тесно. Рука с телефоном — на колене.", Point { 0.19f, 0.62f }, 0.36f);   // a column left of the phone: it covered the screen bottom (w13 e)   // low: level with the laughter at the top it was read before the right frame (full-w8-G p41); clear of the next frame's caption

    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = look(L, img::ch7::palm_glass_irl, img::ch7::palm_glass_irl_pink, img::ch7::palm_glass_irl_conf, img::ch7::palm_glass_irl_conf_pink), .focus = { 0.5f, 0.5f } });
    // his finger at the glass, her palm up to it from the other side (w2 G#7: drawn now, palm_glass_irl)
    // «весь вечер», «к десяти»: he is home by 23:40 for his mum's call («всю ночь», «к одиннадцати» did not fit it,
    // full-w6-G p40/p47, both readers)
    co_await narrate("Его палец у стекла. Её ладонь — с той стороны. Весь вечер.", Point { 0.6f, 0.11f }, 0.28f);   // higher, off his fingertips: the English corner lay on them; right of 0.6 it is on his face (w33 e p81)   // high, over his fingertip and left of his face above the frame: lower, its corner touched the finger (w28 e p80)   // between the two faces   // up and right, off his finger at the glass (w16 e)
    co_await papik(Say { .text = "Рука затекла к десяти. Не убираю.", .kind = BubbleKind::THOUGHT, .at = Point { 0.6f, 0.77f }, .tailAt = Point { 0.81f, 0.4f } });   // under his face, on his side; left of the box's right edge (passed zone)

    page();
    // the question, his cough and her «горничную» on a page of their own, then Kuni freezing on the next: with her frame
    // right of the cough row she froze before the cough was heard (w23 e, author #26)
    // Varya herself on the armrest (wave o: her moment had no her in it)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch7::varya_armrest5, .focus = { 0.5f, 0.45f } });
    co_await narrate("Варя подсаживается рядом.", Point { 0.85f, 0.11f }, 0.27f);   // a narrow column in the right corner, before her question in manga order (w23 e)
    co_await varya(Say { .text = "а ты правда любишь Куни?", .at = Point { 0.833f, 0.617f }, .tailAt = Point { 0.721f, 0.4f } });
    // his cough drawn on him, Varya beside it (full-w7-G p41, both readers: «закашливается» had no face to it)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch7::varya_armrest5_sweat, .focus = { 0.55f, 0.45f }, .zoom = 1.2f });
    co_await sfx("кхе-кхе", Point { 0.25f, 0.2f });   // beside his head, not on his hair (w12 e, both readers)   // the cough heard (full-w8-G p42)
    co_await varya(Say { .text = "…ну, горничную свою. я про неё.", .at = Point { 0.84f, 0.76f }, .width = 0.28f, .tailAt = Point { 0.74f, 0.45f } });   // under her, on the sofa (w23 e)

    page();
    // her crossed arms close: the whole phone stood on the two pages before (Story.NoFrameIsStuckForThreePages)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = look(L, img::ch7::phone_party_close, img::ch7::phone_party_close_pink, img::ch7::phone_party_close_conf, img::ch7::phone_party_close_conf_pink), .focus = { 0.5f, 0.45f } });
    co_await narrate("Куня замирает. Руки скрещены — так она прячется.", Point { 0.86f, 0.2f }, 0.24f);   // the art has her arms crossed, no pinky (wave w1 G#6)   // right of her, on the dark (w23 e)

    struct Yes {};
    struct No {};
    auto answer = co_await choice<std::variant<Yes, No>>({
        { .text = "«а. ну да»", .pick = Yes {} },
        { .text = "«а. да нет…»", .pick = No {} },
    });

    // half the page: in a quarter his answer, the finger and Varya lay on each other
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = look(L, img::ch7::palm_glass_irl, img::ch7::palm_glass_irl_pink, img::ch7::palm_glass_irl_conf, img::ch7::palm_glass_irl_conf_pink), .focus = { 0.5f, 0.5f } });
    if (std::holds_alternative<Yes>(answer)) {
        co_await papik(Say { .text = "а. ну да.", .at = Point { 0.915f, 0.36f }, .width = 0.15f, .tailAt = Point { 0.8f, 0.24f } });   // a narrow column on his shoulder under the shelf, the tail up to his mouth: on the left it lay on his hair, beside the head on his face (w34 e p83)
        // the art keeps her palm open at his finger (w3 G#12: «сжимается» over an open palm)
        co_await narrate("Её ладонь снова у его пальца. Не уходит. Колокольчик звякает уведомлением.", Point { 0.66f, 0.66f }, 0.36f);   // down onto the hoodie under his chin, off the palm and the finger it covered (w16 e)   // off the screen and the finger it talks about (i1); «снова»: a frame above her arms were crossed (full-w5-G p41)
        co_await sfx("динь", Point { 0.12f, 0.3f });   // left of the phone it rings from: the caption took the corner (w16 e)   // off the caption's corner (sfxCoverError)
        co_await varya(Say { .text = "ага. «горничную».", .at = Point { 0.13f, 0.9f }, .tailAt = Point { -0.05f, 0.7f } });   // into the corner, off his fingers at the phone (w20 e)
   // she sits beside him, past the left edge (full-w5-G p41: her line was a caption)
    } else {
        co_await papik(Say { .text = "а. да нет…", .at = Point { 0.58f, 0.12f }, .tailAt = Point { 0.78f, 0.12f } });   // left of his face, not on it
        co_await kuni(Say { .text = "«да нет».", .kind = BubbleKind::WHISPER, .at = Point { 0.55f, 0.52f }, .tailAt = Point { 0.27f, 0.42f } });   // from the phone
        co_await varya(Say { .text = "ну-ну", .at = Point { 0.16f, 0.86f }, .tailAt = Point { -0.05f, 0.7f } });   // past the left edge, as «ага. "горничную"»
    }
    // the balcony, then back in the room on its own page: Barsuk says hello to her, Nika on a video call. Stacked under
    // the balcony, the room held five clouds in half a page (BubbleCrowdTest)
    const bool room = ch7.barsukAccepts;
    co_await epBalcony(L, ch7.barsukAccepts, !room && ch7.invitedNika() ? 1 : 0);
    float y = 0.5f;
    if (room) {
        page();
        const bool talk = diary;   // «ты ей рассказал?!» — «она сама.» gets its own close-up
        const float nikaH = ch7.invitedNika() ? 0.3f : 0.f;
        const float hello = (1.f - nikaH) * 0.58f;
        co_await barsukMeetsHer(hello, 1.f - nikaH, talk);
        y = 1.f - nikaH;
    }
    if (ch7.invitedNika()) {
        panel({ .rect = { 0, y, 1, 1.f - y }, .bg = img::ch7::phone_hand, .focus = { 0.5f, 0.42f } });
        screen(screens7::chat({ "Ника", "", "[ машет ]" }, 5));   // «виде-» broke on the small screen
        co_await narrate("Ника выходит на видео, как друг.");
        co_await nika(Say { .text = "это та самая горничная?", .at = Point { 0.267f, 0.18f }, .tailAt = Point { 0.51f, 0.56f } });   // from the video on his phone
        co_await papik(Say { .text = "это Куни.", .at = Point { 0.25f, 0.76f }, .tailAt = Point { 0.25f, 1.05f } });   // he holds the phone from below the frame: low, so the tail off the bottom is short
    }
}

Scene<> epPartyAlone(const Ledger& L, const Ch7Result& ch7) {
    music("daily");
    page(Transition::FADE);   // time passes (w14: through the black)
    // the couples counted in the wide shot, the talk on him: six clouds on one picture were a pile (BubbleCrowdTest)
    // his undercut, as on the balcony a page later: on alone_drink_irl2 he had another face and hair (full-w6-I2 p35)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch7::alone_drink_irl3, .focus = { 0.5f, 0.45f } });
    const AString then = answerThen(ch7, false);
    co_await narrate("Пятница. Вечером он едет на «четыре пары». Один." + (then.empty() ? AString() : " " + then), Point { 0.817f, 0.433f }, 0.32f);
    // he counts them, in his head, as he did in chapter 9 («Четыре пары. И я.»): a 10-line box told it (full-w8-I2 p36,
    // both readers). The art: mid-sofa, no fridge (wave w1 I#11); nobody beside him (full-w6-I2 p35)
    sound("dishes");
    co_await sfx("бу-бу-бу", Point { 0.44f, 0.08f });   // the party talking around him (full-w8-I2 p36)
    co_await papik(Say { .text = "Барсук с Варей. Лёха с Олей. Димас с Катей. Гоша с Леной.", .kind = BubbleKind::THOUGHT, .at = Point { 0.167f, 0.383f }, .width = 0.3f, .tailAt = Point { 0.44f, 0.4f } });
    co_await papik(Say { .text = "Четыре. И я.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.62f }, .join = true, .noTail = true });   // one count, one cloud: in English the two touched
    co_await narrate("Пьёт чуть быстрее, чем надо.", Point { 0.167f, 0.867f }, 0.3f);
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch7::alone_drink_irl3_gloom, .focus = { 0.45f, 0.55f }, .zoom = 1.7f });   // the gloom over him (full-w8-I2 p36, both readers)
    co_await katya(Say { .text = "а ты с кем?", .at = Point { 0.833f, 0.083f }, .tailAt = Point { 1.05f, 0.3f } });   // from beside him, off the close-up
    co_await papik(Say { .text = "сам", .at = Point { 0.817f, 0.3f }, .tailAt = Point { 0.595f, 0.33f } });
    co_await katya(Say { .text = "аа. ну, сам — тоже вариант.", .at = Point { 0.8f, 0.867f }, .tailAt = Point { 1.05f, 0.6f } });
    co_await papik(Say { .text = "Скучно. Как всегда.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.883f }, .tailAt = Point { 0.46f, 0.48f } });

    page();
    stopMusic();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch7::balcony_varya_irl, .focus = { 0.5f, 0.45f } });
    co_await narrate("Балкон. Варя находит его тут через полчаса.");
    co_await varya(Say { .text = "ты как?", .at = Point { 0.25f, 0.6f }, .tailAt = Point { 0.444f, 0.35f } });   // she is on the left: at his head it read as his
    struct Honest {};
    struct Fine {};
    auto how = co_await choice<std::variant<Honest, Fine>>({
        { .text = "«хуёво, Варь. честно»", .pick = Honest {} },
        { .text = "«норм»", .pick = Fine {} },
    });

    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch7::balcony_varya_irl, .focus = { 0.6f, 0.4f }, .zoom = 1.5f });
    if (std::holds_alternative<Honest>(how)) {
        co_await papik(Say { .text = "хуёво, Варь. честно.", .at = Point { 0.75f, 0.1f }, .tailAt = Point { 0.534f, 0.395f } });
        co_await varya(Say { .text = "спасибо, что не «норм»", .at = Point { 0.2f, 0.13f }, .tailAt = Point { 0.248f, 0.425f } });
    } else {
        co_await papik(Say { .text = "норм.", .at = Point { 0.75f, 0.1f }, .tailAt = Point { 0.534f, 0.395f } });
        co_await varya(Say { .text = "ага. «норм». у барсука тоже всегда «норм».", .at = Point { 0.2f, 0.13f }, .tailAt = Point { 0.248f, 0.425f } });
    }
    co_await varya(Say { .text = "пойдём. там пицца стынет. её никто не ест, но всё равно.", .at = Point { 0.2f, 0.82f }, .tailAt = Point { 0.248f, 0.425f } });   // on her side, not on him (wave r)
}

Scene<> c7Film() {
    music("tender_fire");
    page();
    panel({ .rect = { 0, 0, 1, 0.2f }, .bg = img::ch7::phone_hand_day, .focus = { 0.5f, 0.45f } });   // 17:40: still light (PhoneClockTest)
    screen(screens7::phone("17:40", { mine("не смогу, сорян"), { "Барсук", "ну ок" } }));
    co_await narrate("«ну ок». Две буквы и две буквы.");

    // one exchange a strip, each right to left: his line by his head (right) first, her answer from the phone (left)
    // under it. Her question and his answer on one frame, then the next pair, stood right of what was read before them
    // (passed zone); seven clouds on one picture were a pile (BubbleCrowdTest)
    panel({ .rect = { 0, 0.2f, 1, 0.24f }, .bg = img::ch7::movie_flat, .focus = { 0.5f, 0.4f } });
    co_await narrate("Вечер дома. Фильм на ноутбуке, телефон рядом. Куня на экране.", Point { 0.2f, 0.22f }, 0.34f);
    co_await kuni(Say { .text = "что смотрим?", .at = Point { 0.18f, 0.74f }, .width = 0.26f, .tailAt = Point { 0.31f, 0.85f } });   // from the phone by the laptop
    panel({ .rect = { 0, 0.44f, 1, 0.26f }, .bg = img::ch7::movie_flat, .focus = { 0.55f, 0.38f }, .zoom = 1.2f });
    co_await papik(Say { .text = "что хочешь", .at = Point { 0.52f, 0.2f }, .tailAt = Point { 0.68f, 0.25f } });
    co_await kuni(Say { .text = "я хочу, чтобы ты выбрал. а то опять я удобная.", .at = Point { 0.24f, 0.62f }, .width = 0.34f, .tailAt = Point { 0.21f, 0.98f } });
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::ch7::movie_flat, .focus = { 0.45f, 0.42f }, .zoom = 1.1f });
    co_await papik(Say { .text = "…ладно. про космос.", .at = Point { 0.62f, 0.15f }, .tailAt = Point { 0.8f, 0.2f } });
    co_await kuni(Say { .text = "опять космос. ладно. мне нравится, как ты на него смотришь.", .at = Point { 0.22f, 0.36f }, .width = 0.36f, .tailAt = Point { 0.3f, 0.85f } });   // narrower: at 0.5 of the strip it was a horizontal bar over half the page (w31 e2d p. 64)
    co_await narrate("Хорошо. Тихо. Как будто никуда и не надо было.", Point { 0.24f, 0.84f }, 0.38f);   // on the desk between the laptop and his hand
}

}   // namespace story

KN_SANDBOX(ep_party_kuni) {
    story::Ledger L;
    L.notes.add(story::Note::VARYA_NAME);
    L.notes.add(story::Note::BARSUK_FRIDAYS);
    L.bonds.papikBondToKuni = story::Thresholds::pawBoldKuni;
    co_await story::epPartyWithKuni(L, story::Ch7Result { .party = story::ch7::PartyAlone {}, .barsukAccepts = true }, true);
}

KN_SANDBOX(ep_party_alone) {
    story::Ledger L;
    co_await story::epPartyAlone(L, story::Ch7Result {});
}

KN_SANDBOX(c7_film) { co_await story::c7Film(); }
