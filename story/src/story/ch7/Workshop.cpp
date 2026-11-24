// 7.5 «Яра: шлем на балконе» ⭐⭐ (his apartment; only at yara ≥ Thresholds::yaraScene). Her message comes to the phone, so
// Kuni sees it first: «тебе Яра пишет. иди открывай, она с кейсом, тяжело же.» Why his balcony is Irina's message right before
// hers (author 2026-11-20: «внезапно прибегает»): Valera's box is hers only from Monday, the circle is shut, the helmet is due
// by morning, and Irina gave her his address. Her first helmet for sale, «страшно пиздец»,
// ⭐ «мама говорит, восстановят» — «открывайся» / «может, и правда вернуться» (her line in «что стало с ними»), «руки как у
// тех, кто красит», a stencil cat on his wrist. He himself lays the phone face down on the windowsill. Stay till the morning
// (→ 🪂 Яра) or «удачи». The wrist cat stays either way.
#include "Parts.h"
#include "Screens.h"
#include "story/images/Ch7.h"

using namespace kn;

namespace story {

Scene<ch7::YaraNight> c7Workshop(Ledger& L, const Ch4Result& ch4) {
    if (L.bonds.papikBondToYara < Thresholds::yaraScene) {
        page();
        panel({ .rect = { 0, 0, 1, 0.62f }, .bg = img::ch7::phone_hand, .focus = { 0.5f, 0.45f } });
        screen(screens7::phone("21:05", { { "Яра", "ок, поняла" } }));
        sound("buzz");
        co_await sfx("вжжж", Point { 0.85f, 0.12f });   // the notification heard (full-w7-G p13)
        // «он не заметил, когда» under a fresh 21:05 «бзз» was a contradiction (full-w7-H p13): the buzz is now, the silence
        // before it was the part he missed
        co_await narrate("Яра неделю молчала. Он не заметил. Теперь — «ок, поняла».");
        // his face after it: one notification and no reaction read as if she never mattered (wave w1 G#12); what became of
        // her he learns later, from the outside (epilogues «что стало с ними»)
        panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::ch7::papik_face2_flat_gloom, .focus = { 0.5f, 0.42f }, .zoom = 1.3f });   // no smile under it (w3 H#8); gloom (full-w7-I2 p16)
        co_await narrate("Не отвечает.", Point { 0.18f, 0.12f }, 0.26f);   // top left on the dark room, off the gloom in his hair (w17 e)
        co_await papik(Say { .text = "Что поняла? …Потом спрошу. Узнаю как-нибудь, как она.", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.66f }, .width = 0.3f, .tailAt = Point { 0.5f, 0.469f } });   // narrower and up: its edge lay on his fingers under the chin (w34 e p53)   // wider and up: it ran to the page bottom (w32 e p53)
        co_return ch7::YaraNight { .yara = ch7::YaraNotOffered {} };
    }

    music("jump");
    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::ch7::phone_hand, .focus = { 0.5f, 0.42f } });
    screen(screens7::phone("22:40", { { "Ирина", "Яра бокс у Валеры сняла, с понедельника. а шлем к утру, кружок закрыт. дала ей твой адрес, не убивай :D" },
                                      { "Яра", "я у подъезда. выручишь? шлем к утру" } }));
    sound("buzz");
    // the phone text is too small to read: the boxes say both messages, Irina's first right of the phone (read first),
    // Yara's a minute later low on the left (Story.BubblesAppearInMangaOrder: the other way round the left one went first)
    co_await narrate("22:40. Ирина: «Яра бокс у Валеры сняла, с понедельника. а шлем к утру, кружок закрыт. дала ей твой адрес, не убивай :D».", Point { 0.81f, 0.45f }, 0.34f);
    co_await narrate("Через минуту Яра: «я у подъезда. выручишь?»", Point { 0.19f, 0.72f }, 0.32f);
    // the message comes through the phone, so she reads it first (docs/STORY.md «Что Куня видит»)
    panel({ .rect = { 0, 0.3f, 1, 0.3f }, .bg = hair(L, img::ch7::phone_irl_kuni, img::ch7::phone_irl_kuni_pink), .focus = { 0.51f, 0.45f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "тебе Яра пишет. иди открывай, она с кейсом, тяжело же.", .at = Point { 0.784f, 0.45f }, .tailAt = Point { 0.5f, 0.3f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::ch7::yara_balcony_lamp, .focus = { 0.55f, 0.45f } });
    co_await narrate("Через пять минут — балкон, его стол, настольная лампа. Кейс аэрографа. Под лампой теплее.");

    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::ch7::yara_balcony_lamp, .focus = { 0.58f, 0.6f }, .zoom = 1.3f });
    co_await narrate(ch4.yaraHelmet() ? "Шлем. Синий металлик, кошачьи уши." : "Шлем. Синий металлик. Лак ещё пахнет.", Point { 0.833f, 0.217f });
    // her face is just above the crop (the helmet in her hands): the tails go up to her
    co_await yara(Say { .text = "первый. на продажу.", .at = Point { 0.5f, 0.167f }, .tailAt = Point { 0.6f, -0.05f } });
    // under the caption, on her jacket, a short tail up to her face (full-w5-H p53: from the top left it went off the frame
    // top and read as his)
    if (ch4.yaraHelmet()) co_await yara(Say { .text = "ты один спросил, кому шлем. помнишь? с ушами.", .at = Point { 0.55f, 0.65f }, .width = 0.26f, .tailAt = Point { 0.68f, 0.2f } });
    panel({ .rect = { 0, 0.3f, 1, 0.3f }, .bg = img::ch7::yara_balcony_lamp, .focus = { 0.7f, 0.4f }, .zoom = 1.8f });
    co_await yara(Say { .text = "Ира растрепала уже? ну да. всё-таки открываюсь. страшно пиздец.", .at = Point { 0.674f, 0.3f }, .tailAt = Point { 0.428f, 0.085f } });   // the fear right after the news, not on the next page before anything (i1)
    co_await yara(Say { .text = "бокс у Валеры. язычок всё-таки пригодился.", .at = Point { 0.17f, 0.66f }, .width = 0.32f, .tailAt = Point { 0.4f, 0.45f } });   // clearly under her first line, left of her face: higher on the left it was read first (layout pass 1)
    // the row: her question and his answer on the right (read first), her face and what she makes of it on the left. On
    // one frame her answer under her head on the right stood right of his, read before it (passed zone)
    panel({ .rect = { 0.4f, 0.6f, 0.6f, 0.4f }, .bg = img::ch7::yara_balcony_lamp, .focus = { 0.55f, 0.5f }, .zoom = 1.6f });
    // her head is on the top right of this crop: the tail to it, not up into the frame above (full-w6-H p53)
    co_await yara(Say { .text = "а мама говорит, восстановят. на юрфак. может, и правда вернуться?", .at = Point { 0.42f, 0.32f }, .width = 0.62f, .tailAt = Point { 0.72f, 0.2f } });
    auto future = co_await choose<ch7::YaraFuture>(L, {
        { .text = "«открывайся»", .pick = ch7::FutureOpen {} },
        { .text = "«может, и правда вернуться»", .pick = ch7::FutureBack {} },
    });
    const bool open = std::holds_alternative<ch7::FutureOpen>(future);
    // he sits across the table, the camera: from the left edge, under her question
    co_await papik(Say { .text = open ? "открывайся" : "может, и правда вернуться", .at = Point { 0.3f, 0.82f }, .width = 0.5f, .tailAt = Point { -0.05f, 0.84f } });
    panel({ .rect = { 0, 0.6f, 0.4f, 0.4f }, .bg = img::ch7::yara_balcony_lamp, .focus = { 0.66f, 0.35f }, .zoom = 1.2f });
    if (open) {
        co_await yara(Say { .text = "…ага. открываюсь.", .at = Point { 0.5f, 0.84f }, .width = 0.8f, .tailAt = Point { 0.56f, 0.55f } });   // under her chin, on her shoulder
    } else {
        co_await yara(Say { .text = "может", .at = Point { 0.72f, 0.12f }, .tailAt = Point { 0.62f, 0.4f } });   // over her head, the box under her
        co_await narrate("Она смотрит на шлем, как на чужой.", Point { 0.45f, 0.86f }, 0.84f);
    }

    page();
    // her look up, her line and his answer on the right, her close-up with «будешь» on the left: on one frame «будешь»
    // under her head stood right of his answer, read before it (passed zone)
    panel({ .rect = { 0.4f, 0, 0.6f, 0.55f }, .bg = img::ch7::yara_balcony_lamp, .focus = { 0.6f, 0.45f }, .zoom = 1.4f });   // closer than the frame two pages back (RepeatedFrameTest)
    co_await narrate("Она отрывается от шлема.", Point { 0.25f, 0.13f }, 0.42f);   // on the window: his hands are not in this frame, «смотрит на его руки» moved under, onto them (wave w1 H#10)
    co_await yara(Say { .text = "у тебя руки как у тех, кто красит", .at = Point { 0.25f, 0.37f }, .width = 0.44f, .tailAt = Point { 0.6f, 0.32f } });
    co_await papik(Say { .text = "я не крашу", .at = Point { 0.2f, 0.58f }, .tailAt = Point { -0.05f, 0.6f } });   // across the table, the camera
    panel({ .rect = { 0, 0, 0.4f, 0.55f }, .bg = img::ch7::yara_balcony_lamp, .focus = { 0.67f, 0.32f }, .zoom = 1.7f });
    co_await yara(Say { .text = "будешь", .at = Point { 0.5f, 0.86f }, .tailAt = Point { 0.5f, 0.62f } });   // under her chin

    // the row: the wrist on the right (read first), his blushing face on the left with «не дыши» (full-w8-H p54,
    // romantichka: the thought hung under her close-up with no face of his)
    panel({ .rect = { 0.36f, 0.55f, 0.64f, 0.45f }, .bg = img::ch7::yara_wrist_stencil, .focus = { 0.5f, 0.55f } });
    co_await narrate("Она берёт его руку — рукав закатан, как всегда. Кладёт трафарет на запястье. Ведёт аэрографом — коротко, точно.", Point { 0.24f, 0.16f }, 0.42f);   // over the lamp: two boxes auto-placed lay on each other
    // ✋ his part is to keep still (kn::interact): the player holds the wrist, the cat comes through the stencil
    co_await interact(gesture::Hold { .zone = { 0.42f, 0.64f, 0.14f, 0.14f }, .seconds = 2.f,
                                      .frames = { img::ch7::yara_wrist_mist, img::ch7::yara_wrist }, .sound = "airbrush" },
                      "не двигать рукой");
    co_await sfx("пшшш", Point { 0.68f, 0.62f });   // under and right of the caption: its «п» was under the box (sfxCoverError)   // the airbrush heard (full-w7-H p54); in: the English «PSSSHHH» was cut by the page right (layout pass 3)
    // her blowing on the skin over his face, the cause over the blush: on the wrist frame the box covered the cat
    panel({ .rect = { 0, 0.55f, 0.36f, 0.45f }, .bg = img::ch7::papik_wrist_blush, .focus = { 0.5f, 0.4f }, .zoom = 1.1f });
    co_await narrate("Маленькая кошка. Синяя. Она дует на кожу, чтобы краска быстрее высохла.", Point { 0.5f, 0.12f }, 0.86f);
    co_await papik(Say { .text = "…не дыши. Не дыши, блять.", .kind = BubbleKind::THOUGHT, .at = Point { 0.5f, 0.8f }, .width = 0.9f, .tailAt = Point { 0.5f, 0.62f } });   // up and wider: the English cloud ran off the page bottom (layout pass 1)

    page();
    panel({ .rect = { 0.4f, 0, 0.6f, 0.4f }, .bg = img::ch7::yara_wrist, .focus = { 0.45f, 0.6f }, .zoom = 1.8f });
    // his question, then her answer (wave o: her answer was read before his thought)
    // said aloud: her answer to a thought balloon read as mind-reading (full-w8-H p55)
    co_await papik(Say { .text = "кошка на руке. кошка в телефоне. ты это специально?", .at = Point { 0.58f, 0.25f }, .width = 0.6f, .tailAt = Point { 0.14f, 0.62f } });   // wide: the narrow column ran off the frame top; the dots to his own forearm, not up off the frame to nobody (full-w6-H p55)
    co_await yara(Say { .text = "чтоб не забыл, что ты не один дома сидишь", .at = Point { 0.62f, 0.73f }, .width = 0.5f, .tailAt = Point { 0.95f, 0.5f } });   // to her hand with the airbrush: her face is above the crop; wider and up: in English it hung into the frame below (layout pass 1)

    panel({ .rect = { 0, 0, 0.4f, 0.4f }, .bg = img::ch7::phone_down, .focus = { 0.5f, 0.5f }, .zoom = 1.6f });
    co_await narrate("Он сам кладёт телефон на подоконник. Экраном вниз. По краю — светящаяся щель.");
    co_await sfx("тук", Point { 0.5f, 0.85f });   // the face-down beat heard (full-w6-H)

    // she sits back with the sandpaper and looks at him: her bent over the helmet stood on the two pages before (Story.NoFrameIsStuckForThreePages)
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::ch7::yara_balcony_sandpaper, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    co_await yara(Say { .text = "ну. мне тут до утра. шкурка, грунт, лак. не обязан, если что.", .at = Point { 0.528f, 0.2f }, .tailAt = Point { 0.72f, 0.37f } });
    auto y = co_await choose<ch7::Yara>(L, {
        { .text = "«я останусь. давай шкурку»", .pick = ch7::YaraStay {} },
        { .text = "«удачи. ты сможешь»", .pick = ch7::YaraHome {} },
    });

    page();
    if (std::holds_alternative<ch7::YaraStay>(y)) {
        music("jump");
        // layout pass 3: taller (0.4 -> 0.48), so the box can stand clearly under his line and the thought under the box:
        // the box started higher than «я останусь» and the order was a guess
        panel({ .rect = { 0, 0, 1, 0.48f }, .bg = img::ch7::yara_balcony_lamp, .focus = { 0.58f, 0.6f }, .zoom = 1.4f });
        // he sits across the table, the camera. His line top right (read first), the box after it on the left: the box
        // on the right was read before «я останусь» (full-w8-H p56)
        co_await papik(Say { .text = "я останусь. давай шкурку.", .at = Point { 0.85f, 0.15f }, .tailAt = Point { 1.05f, 0.13f } });
        co_await narrate("До утра. Шкурка. Грунт. Лак. Она почти не говорит — показывает руками.", Point { 0.433f, 0.25f }, 0.4f);
        co_await sfx("шрх", Point { 0.84f, 0.8f });   // the sandpaper (full-w7-H p56)
        co_await papik(Say { .text = "Телефон лежит экраном вниз. Не о чем ни с кем переписываться в четыре утра. Яра тут.", .kind = BubbleKind::THOUGHT, .at = Point { 0.467f, 0.767f }, .width = 0.42f, .tailAt = Point { 0.3f, 1.05f } });   // wider and lower: off the border its trail stays in the frame, the tall cloud stepped up onto the box (w20 d); clearly under the box, read after it; a bit left: its centre stood right of the box (w14 debt)
        panel({ .rect = { 0, 0.48f, 1, 0.52f }, .bg = img::ch7::yara_sofa, .focus = { 0.5f, 0.5f } });
        co_await narrate("Под утро она засыпает на его диване. Посреди фразы.");
        co_await narrate("Он укрывает её курткой. Кошка на запястье чешется.");
    } else {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch7::yara_balcony_lamp, .focus = { 0.6f, 0.4f }, .zoom = 1.6f });
        co_await papik(Say { .text = "удачи. ты сможешь.", .at = Point { 0.333f, 0.133f }, .tailAt = Point { -0.05f, 0.13f } });
        // layout pass 3: «знаю» clearly under his line (on its level, right of it, it was read first), the rest under «знаю»
        co_await yara(Say { .text = "знаю.", .at = Point { 0.42f, 0.3f }, .tailAt = Point { 0.6f, 0.26f } });
        co_await yara(Say { .text = "просто хотела, чтоб кто-то сказал", .at = Point { 0.367f, 0.55f }, .tailAt = Point { 0.66f, 0.46f } });
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = hair(L, img::ch7::phone_irl_kuni_sit, img::ch7::phone_irl_kuni_sit_pink), .focus = { 0.51f, 0.45f }, .zoom = 1.3f });
        music("night_kuni");
        co_await narrate("Под утро шлем готов. Она уходит. Он переворачивает телефон. Куня на экране, сидит, поджав ноги.");
        co_await kuni(Say { .text = "а это чего у тебя на руке?", .at = Point { 0.186f, 0.107f }, .tailAt = Point { 0.5f, 0.5f } });
        co_await papik(Say { .text = "кошка", .at = Point { 0.2f, 0.29f }, .tailAt = Point { -0.05f, 0.29f } });
        co_await kuni(Say { .text = "…понятно. одной мало.", .at = Point { 0.203f, 0.467f }, .tailAt = Point { 0.5f, 0.5f } });
    }
    co_return ch7::YaraNight { .yara = y, .future = future };
}

}   // namespace story

KN_SANDBOX(c7_workshop) {
    story::Ledger L;
    L.bonds.papikBondToYara = 4;
    co_await story::c7Workshop(L, story::Ch4Result { .airbrush = story::ch4::AirbrushGo { .yara = story::ch4::YaraHelmet {} } });
}
