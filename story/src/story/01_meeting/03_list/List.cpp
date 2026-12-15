// 2.3 «Тринадцать пунктов»: she found the list in his notes and reads it aloud like a dating-show host.
#include "Common.h"
#include "Screens.h"
#include "story/01_meeting/03_list/Images.h"

using namespace kn;
namespace sc = story::screens::list;

namespace story {

namespace {

/// His phone in her hand on list_offer (image fractions): the player takes it towards his hand, bottom right.
constexpr Rect OFFERED_PHONE { 0.62f, 0.53f, 0.1f, 0.15f };

/// A whole page of the orbit: no frame, the picture is the white paper itself.
void orbitPage(const Image& art) {
    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = art, .focus = { 0.5f, 0.5f }, .border = false });
}

/// After «защита» and «а тебе всё сразу расскажи»: she gives the phone back and snatches it away early, the player's
/// hand on it (the surprise is the point); two blank pages of him stuck; then she gives it for real (the author, 2026-11-22).
Scene<> listTease() {
    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::list::list_offer, .focus = { 0.6116f, 0.5f } });
    // true before the gesture (she holds it out) and after it (list_offer_hug stays: she hugs it, his fingers on air)
    co_await narrate("Телефон — вот он. Только руку протяни.", Point { 0.8323f, 0.075f });
    co_await interact(gesture::Drag { .zone = OFFERED_PHONE, .along = { 0.14f, 0.24f }, .frames = { img::list::list_offer_hug },
                                      .sound = "bell_collar", .snatchAt = 0.2f },
                      "взять телефон");
    co_await papik(Say { .text = "Отдай!", .at = Point { 0.1192f, 0.9405f }, .tailAt = Point { 0.95f, 1.05f } });   // he is behind the camera: off the bottom right, over his own sleeve

    // she runs around him with his phone, `assertive` circling the listener: frameless pages on white paper, the motion
    // drawn with speed lines and her fading afterimages (the author, 2026-11-22)
    orbitPage(img::list::list_orbit_dizzy);
    co_await kuni(Say { .text = "мррр~", .at = Point { 0.7f, 0.25f }, .tailAt = Point { 0.675f, 0.1625f } });   // right of her on top of the ring
    orbitPage(img::list::list_orbit_back);
    co_await kuni(Say { .text = "ты прям как школьник, у которого мамка отобрала телефон))", .at = Point { 0.79f, 0.31f }, .width = 0.26f, .tailAt = Point { 0.675f, 0.4125f } });   // above her, back to back with him; at x 0.84 the cloud ran off the page
    orbitPage(img::list::list_orbit_ring);
    co_await kuni(Say { .text = "…", .at = Point { 0.1f, 0.2644f }, .tailAt = Point { 0.1125f, 0.3125f } });   // the winking one on the left, silent
    orbitPage(img::list::list_orbit_land);
    co_await beat();

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::list::list_toss, .focus = { 0.5f, 0.4f } });
    co_await kuni(Say { .text = "забирай телефон, ловкач", .at = Point { 0.8f, 0.15f }, .tailAt = Point { 0.6f, 0.25f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::list::list_leaves_proud, .focus = { 0.6f, 0.45f } });
    sound("bell_collar");
    co_await narrate("Уходит. Довольная. Колокольчик звенит в такт.", Point { 0.22f, 0.15f }, 0.35f);

    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::list::list_his_phone, .focus = { 0.49f, 0.47f }, .zoom = 1.4f });   // closer: her item 14 reads
    screen(sc::listWithHers());   // what she typed while running: the cause of «египетская сила…»
    co_await beat();   // he looks at the phone
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::list::list_papik_stunned, .focus = { 0.4915f, 0.5f } });
    co_await papik(Say { .text = "египетская сила…", .at = Point { 0.575f, 0.15f }, .tailAt = Point { 0.475f, 0.25f } });   // a short tail towards his mouth, stops by his cheek: it ended on his face (the face mark was off his head) (w14 debt)
    co_await papik(Say { .text = "от такого ахуя я аж баян вспомнил", .at = Point { 0.175f, 0.7f }, .width = 0.27f, .tailAt = Point { 0.25f, 0.5f } });   // on his shoulder by his jaw: on his chest the short tail stopped far under his mouth (w27 b p. 21)
}

}   // namespace

Scene<meeting::list::List> ch2List(Ledger& L) {
    music("assertive");   // her cheeky one (tools/music/aggro.py), from «В руках его телефон. Опять.» to the end of the list; ch2Sister stops it before «Вечер. Диван…» (author 2026-11-23)
    page(Transition::FADE);   // time passes (w15: вечер после утренней кухни)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::list::list_upside, .focus = { 0.5f, 0.45f } });
    // co_await narrate("Вечер. Она лежит на диване вверх ногами. Ноги на спинке, уши почти на полу.");
    co_await narrate("В руках его телефон. Опять.", Point { 0.1599f, 0.1196f });
    co_await kuni(Say { .text = "а это чё за список?", .at = Point { 0.1907f, 0.5f }, .tailAt = Point { 0.425f, 0.5375f } });
    // one breath with the question, on her side: on the phone frame it stuck out right of the question and its tail ran up through the frame (w29 b p. 10)
    co_await kuni(Say { .text = "итак! участник номер один! требования к невесте!", .at = Point { 0.1599f, 0.725f }, .join = true, .noTail = true });
    panel({ .rect = { 0.45f, 0.5f, 0.55f, 0.5f }, .bg = img::list::phone_kuni, .focus = { 0.5096f, 0.3716f }, .zoom = 1.4859f });
    screen(sc::list13(2, 0));

    panel({ .rect = { 0, 0.5f, 0.45f, 0.5f }, .bg = img::list::list_upside, .focus = { 0.3572f, 0.4989f }, .zoom = 1.6f });
    co_await kuni(Say { .text = "пункт первый. «не курит».", .at = Point { 0.38f, 0.1405f }, .width = 0.6f, .tailAt = Point { 0.825f, 0.35f } });
    co_await kuni(Say { .text = "я не курю. плюс.", .at = Point { 0.275f, 0.3f }, .join = true, .noTail = true });
    // under her lines, read after them: at the bottom of the phone frame it was read before «пункт первый» (w17b letterer p. 6)
    co_await papik(Say { .text = "положи", .at = Point { 0.38f, 0.88f }, .tailAt = Point { 0.5f, 1.05f } });   // he is off the frame, below

    // two pages, cut after «а что такое «си»?»: on one page the nine boxes lay on the gutters and over the list (w17b letterer p. 7)
    page();
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::list::phone_kuni, .focus = { 0.5f, 0.45f } });
    screen(sc::list13(6, 1));
    // he speaks from off the frame: the box says whose voice it is, her rhyme answers him (reader review full-w1-B)
    // her «плюс плюс» first, top right; his «си» answers it (C++ → C), so his box and «си» go left and lower: with them
    // on the right on top his answer was read before her joke (w36 b p. 11)
    co_await kuni(Say { .text = "«живёт в моём городе». я живу в твоём доме. плюс плюс~", .at = Point { 0.8f, 0.225f }, .width = 0.26f, .tailAt = Point { 0.8625f, 0.7f } });   // to her hands
    co_await narrate("Он, не поднимая глаз:", Point { 0.17f, 0.5f }, 0.24f);
    co_await papik(Say { .text = "си", .at = Point { 0.15f, 0.7f }, .tailAt = Point { -0.05f, 0.85f } });   // off the left edge: he is not in the frame
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::list::list_upside_close, .focus = { 0.5f, 0.54f } });
    co_await kuni(Say { .text = "хуй соси! а что такое «си»?", .at = Point { 0.13f, 0.28f }, .width = 0.18f, .tailAt = Point { 0.3375f, 0.325f } });   // high on her hair, level with her (upside-down) grin: lower down the short tail pointed up the frame edge (w27 b p. 11)

    // two pages: on one the six clouds lay around the phone and «хм» on his fingertips (w26b letterer p. 12); his line
    // goes on her upside down on the sofa with the phone up, her reading on the phone, the answer about Izya on the next
    // page
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::list::cs_lime, .focus = { 0.514f, 0.3535f }, .zoom = 1.8284f });
    // the same tag as on the page before, right then left: nothing of hers follows in this frame
    co_await narrate("Он, не поднимая глаз:", Point { 0.83f, 0.1f }, 0.24f);
    co_await papik(Say { .text = "губой тряси! язык. у него тоже есть плюсы.", .at = Point { 0.17f, 0.45f }, .width = 0.26f, .tailAt = Point { 0.525f, 0.5375f } });   // off the left edge, as «си» on the page before
    // the phone at the crop of the page before (a third page of it would be a stuck frame: RepeatedFrameTest)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::list::phone_kuni, .focus = { 0.5f, 0.45f } });
    screen(sc::list13(9, 7));
    co_await kuni(Say { .text = "хм", .at = Point { 0.86f, 0.08f }, .noTail = true });
    co_await kuni(Say { .text = "«не ебёт мозг». ну… плюс. на сегодня.", .at = Point { 0.84f, 0.27f }, .join = true, .width = 0.28f, .tailAt = Point { 0.9f, 0.6625f } });   // above his fingers, to her hands
    screen(sc::list13(13, 12));
    co_await kuni(Say { .text = "«смотрит еврея Изю»", .at = Point { 0.15f, 0.42f }, .width = 0.24f, .noTail = true });   // under the height of «не ебёт мозг» (read after it), left of the phone, off line 13 it reads (w17b letterer); one cloud with «это кто?», its tail is there
    co_await kuni(Say { .text = "это кто?", .at = Point { 0.125f, 0.6f }, .join = true, .width = 0.18f, .tailAt = Point { 0.225f, 0.8f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::list::list_upside, .focus = { 0.594f, 0.5f } });
    co_await papik(Say { .text = "блогер. чтоб было о чём поговорить.", .at = Point { 0.84f, 0.17f }, .width = 0.28f, .tailAt = Point { 1.05f, 0.25f } });   // he is off the right edge (the page edge), the tail out of it (author 2026-11-23: it reads as his line)
    co_await kuni(Say { .text = "это вообще требование или фетиш?", .at = Point { 0.15f, 0.413f }, .width = 0.26f, .tailAt = Point { 0.3375f, 0.4875f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::list::list_upside, .focus = { 0.5f, 0.55f }, .zoom = 1.8f });
    co_await kuni(Say { .text = "о. а «настоящая» нету.", .at = Point { 0.85f, 0.2f }, .width = 0.22f, .noTail = true });
    co_await kuni(Say { .text = "значит, подхожу~", .at = Point { 0.84f, 0.46f }, .join = true, .width = 0.2f, .tailAt = Point { 0.66f, 0.62f } });
    // the one honest beat: why she cannot be «the one» on his list (reader review full-w3-B, reader 03); the thought
    // trails off the frame to him on the right
    // co_await papik(Say { .text = "Пункт ноль не записывают. Он и так понятен: настоящая.", .kind = BubbleKind::THOUGHT, .at = Point { 0.6f, 0.74f }, .width = 0.7f, .tailAt = Point { 0.9f, 1.05f } });   // wide and higher: the narrow cloud ran off the page; its dots go off the bottom: to the right they ran into «фетиш?» of the next frame (full-w5-B p. 8)

    auto list = co_await pick<meeting::list::List>(L, {
        { .text = "«да хуйня это всё. защита»", .pick = meeting::list::ListAdmitted {} },
        { .text = "«отдай телефон»", .pick = meeting::list::ListSnap {} },
        { .text = "«а тебе всё сразу расскажи»", .pick = meeting::list::ListScore9 {} },
    });

    page();
    if (std::holds_alternative<meeting::list::ListAdmitted>(list)) {
        // he is off the frame on the right: his tails go out of the right edge, hers to her (reader review full-w3-B #13)
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::list::list_upside, .focus = { 0.4f, 0.45f }, .zoom = 1.3f });
        co_await papik(Say { .text = "да хуйня это всё", .at = Point { 0.875f, 0.4f }, .width = 0.2f, .tailAt = Point { 1.05f, 0.7f } });   // off her eye (layout pass 1)
        co_await papik(Say { .text = "защита.", .at = Point { 0.8625f, 0.625f }, .join = true, .width = 0.175f, .noTail = true });
        co_await narrate("Она замолкает. Смотрит на него по-другому.", Point { 0.1379f, 0.825f });
        // two exchanges, two frames of her face (right one first): in one wide frame her lines sat far from her mouth
        panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::list::list_upside, .focus = { 0.5f, 0.5f }, .zoom = 1.6f });
        co_await kuni(Say { .text = "защита от чего?", .at = Point { 0.72f, 0.2f }, .width = 0.4f, .tailAt = Point { 0.62f, 0.42f } });   // above her (upside-down) chin: at 0.75 it lay on her mouth (FaceZoneTest)
        co_await papik(Say { .text = "от всего", .at = Point { 0.75f, 0.917f }, .tailAt = Point { 0.85f, 1 } });
        panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::list::list_upside_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1204f });
        co_await kuni(Say { .text = "…и от Изи?", .at = Point { 0.5f, 0.12f }, .tailAt = Point { 0.5f, 0.38f } });
        co_await papik(Say { .text = "особенно от Изи", .at = Point { 0.25f, 0.875f }, .tailAt = Point { 0.7f, 1.05f } });   // he is off the frame, below
        co_await listTease();
    } else if (std::holds_alternative<meeting::list::ListSnap>(list)) {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::list::list_gives, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
        co_await papik(Say { .text = "отдай телефон.", .at = Point { 0.8116f, 0.1386f }, .tailAt = Point { 1.05f, 0.7f } });   // off the frame on the right
        co_await narrate("Она отдаёт сразу. Слишком быстро.", Point { 0.1643f, 0.725f });
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::list::list_leaves, .focus = { 0.65f, 0.55f }, .zoom = 1.5f });
        co_await kuni(Say { .text = "да пожалуйста.", .at = Point { 0.875f, 0.15f }, .width = 0.225f, .tailAt = Point { 0.725f, 0.2125f } });   // to her head: she walks away on the right
        co_await narrate("Уходит на кухню. Хвост ровный, как линейка. Обычно он так не умеет.", Point { 0.2802f, 0.575f }, 0.3f);   // left, off her and her straight tail
        co_await papik(Say { .text = "…ну и иди.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.85f }, .width = 0.225f, .tailAt = Point { 0.3f, 1 } });   // he stays behind the camera: off the bottom; the dots stop at the frame edge, below it they hung off the page (layout pass 1); exactly on the edge = off the frame, not Kuni's (ThoughtOwnerTest, layout pass 2)
    } else {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::list::list_upside, .focus = { 0.4f, 0.45f }, .zoom = 1.3f });
        co_await papik(Say { .text = "а тебе всё сразу расскажи", .at = Point { 0.4f, 0.175f }, .tailAt = Point { 0.22f, -0.05f } });   // she looks at him: off the bottom
        co_await kuni(Say { .text = "ну да. я ж тут живу.", .at = Point { 0.35f, 0.475f }, .tailAt = Point { 0.5375f, 0.5625f } });
        // she turns the phone to him, upside down on the sofa: phone_kuni was the frame of the two pages before
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::list::list_show, .focus = { 0.5511f, 0.7236f }, .zoom = 2.6912f, .ignoreValidationErrors = true });   // the zoom and the screen past the top: checked by the author (2026-11-30)
        screen(sc::list13(13, 10));
        co_await kuni(Say { .text = "так. не курю, живу тут, дома сижу, аниме — я сама аниме.", .at = Point { 0.85f, 0.235f }, .tailAt = Point { 0.625f, 0.375f } });   // to her upside-down face under the phone
        co_await kuni(Say { .text = "готовлю, чистая, мозг не ебу, про деньги не спрашиваю. и первая сказала тебе «доброе утро».", .at = Point { 0.7883f, 0.625f }, .join = true, .width = 0.42f });   // wider, so shorter: the narrow cloud climbed over «я сама аниме» (layout pass 1)
        co_await kuni(Say { .text = "девять из тринадцати~", .at = Point { 0.78f, 0.9f }, .join = true, .noTail = true });
        co_await listTease();   // she gives the phone back there: «забирай телефон, ловкач», and goes off proud
    }
    co_return list;
}

}   // namespace story

KN_SANDBOX(ch2_list) {
    story::Ledger L;
    co_await story::ch2List(L);
}

KN_SANDBOX(ch2_list_tease) {
    kn::music("assertive");
    co_await story::listTease();
}
// Kuni was here 😸
