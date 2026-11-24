// 4.5 «Яра» 🔥: the first appearance is deliberately unnoticeable (the test), a hand over his hand, ⭐ Ch4Yara.
#include "Scenes.h"
#include "../ch2/Common.h"
#include "Screens.h"
#include "story/images/Ch4.h"

using namespace kn;
namespace sc = story::screens::ch4;

namespace story {

namespace {

/// «Спросить про шлем»: her one hook in this chapter, in her own voice. The run of paint she does not wipe off is the
/// seed of «живое — без Ctrl+Z» (docs/characters/yara/README.md); 5.6 says it out loud, here it is only a drip, and it
/// lands on him, who wipes everything before anyone sees (reader wave w2-C: without his reaction she read as one more
/// girl around him, not as a different kind of person).
Scene<> helmet() {
    // the stencil, his question and her answer get the rest of the choice page in one wide frame; the run, «ага» and his
    // thought go to the next page: three boxes in the half frame lay on the stencil and the hand holding it (w33 c p27)
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::ch4::helmet_ears, .focus = { 0.45f, 0.5f } });
    // the stencil is drawn here, so it is shown here, before his question about it (w6-C: the reveal came a frame late)
    co_await narrate("Трафарет: кошачьи уши.", Point { 0.72f, 0.09f }, 0.34f);   // on the wall right of the lamp, over her arm
    // he stands across her table, where the reader is: his tail off the page edge; hers to her own hand in the frame
    // (reader wave w7-C: a tail off the left edge pointed into the next frame and gave his line to someone there)
    co_await papik(Say { .text = "Это ты кому?", .at = Point { 0.12f, 0.2f }, .width = 0.2f, .tailAt = Point { -0.05f, 0.3f } });   // on the corkboard, off the helmet
    co_await yara(Say { .text = "себе. на продажу. не знаю.", .at = Point { 0.13f, 0.82f }, .width = 0.24f, .tailAt = Point { 0.42f, 0.72f } });   // low left on the tape and the jars, to her hand on the helmet
    // her face over the helmet: on a second close-up of hands nobody could tell who said «тут потекло» and who «ага»
    // (reader wave w8-C, both readers); his line off the left edge (the page edge, no frame to give it to), hers to her mouth
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch4::yara_helmet, .focus = { 0.4489f, 0.4045f }, .zoom = 1.4f });
    co_await papik(Say { .text = "Тут потекло", .at = Point { 0.87f, 0.13f }, .width = 0.2f, .tailAt = Point { 1.05f, 0.25f } });   // off the page edge: no frame there; on the shelves right of her bun
    co_await yara(Say { .text = "ага. теперь он такой.", .at = Point { 0.34f, 0.36f }, .width = 0.24f, .tailAt = Point { 0.56f, 0.45f } });   // over the lamp, left of her face, off the helmet
    // his reaction on his own face (on the drip alone the cloud was nobody's: Story.ThoughtHasItsThinker), Kuni's look
    // on her own frame: two frames, not one crowd
    panel({ .rect = { 0.42f, 0.5f, 0.58f, 0.5f }, .bg = img::ch4::papik_hood, .focus = { 0.45f, 0.4f }, .zoom = 1.2f });
    co_await papik(Say { .text = "Я бы стёр сразу, пока никто не видел.", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.37f }, .width = 0.5f, .tailAt = Point { 0.4125f, 0.35f } });   // two joined clouds: one was 7–9 lines (w13 c)
    co_await papik(Say { .text = "А она оставила.", .kind = BubbleKind::THOUGHT, .at = Point { 0.77f, 0.56f }, .join = true, .width = 0.45f, .noTail = true });   // the second half of the split thought (w13 c); up into the first cloud: a hair apart they read as two (w16 c)
    // co_await narrate("Тряпка лежит рядом. Она её не берёт. Красит второе ухо.", Point { 0.32f, 0.82f }, 0.62f);
    panel({ .rect = { 0, 0.5f, 0.42f, 0.5f }, .bg = img::ch4::kuni_shoulder, .focus = { 0.58f, 0.36f }, .zoom = 1.3f });
    // co_await narrate("Куня за его плечом молча смотрит на уши.", Point { 0.5f, 0.1f }, 0.95f);   // a strip over her ears, off her face (w7-C)
}

/// The other two answers: her at work, and Kuni's hands on the apron under it.
void atWork() { panel({ .rect = { 0, 0.45f, 1, 0.4f }, .bg = img::ch4::yara_helmet, .focus = { 0.5f, 0.5f } }); }

Scene<> phone() {
    // the messages on her frame, the photo on its own: on one frame the photo line sat above the messages it follows
    panel({ .rect = { 0.5f, 0.45f, 0.5f, 0.4f }, .bg = img::ch4::yara_helmet, .focus = { 0.42f, 0.4f } });
    co_await narrate("Он решает написать Нике. Чтобы не стоять как дурак.", Point { 0.683f, 0 }, 0.6f);   // top left, over the lamp: off her face, and the messages below it (passed zone)
    co_await papik(Say { .text = "«я на кружке, тут воняет»", .at = Point { 0.6f, 0.833f }, .width = 0.55f, .tailAt = Point { 0.7f, 1.05f } });   // his phone in his hand, off the bottom
    sound("buzz");
    co_await nika(Say { .text = "фото!", .at = Point { 0.2f, 0.9f }, .tailAt = Point { 0.24f, 1.05f } });   // her answer is his phone, off the bottom
    panel({ .rect = { 0, 0.45f, 0.5f, 0.4f }, .bg = img::ch4::yara_helmet, .focus = { 0.3f, 0.6f }, .zoom = 1.3f });
    co_await narrate("Он фоткает капот. Яра попадает в кадр: в углу, не в фокусе.", Point { 0.5f, 0.15f });
    panel({ .rect = { 0, 0.85f, 1, 0.15f }, .bg = img::ch4::kuni_apron_hands, .focus = { 0.5f, 0.5f } });
    co_await narrate("Куня через плечо читает «фото!». Пальцы сжимаются на фартуке.", Point { 0.8f, 0.5f }, 0.38f);   // wider, so shorter: in the low strip it ran off the page bottom (layout pass 1)
}

Scene<> watch() {
    atWork();
    co_await narrate("Он молчит минуту. Смотрит на её руки.", Point { 0.817f, 0.2f });
    co_await yara(Say { .text = "чего?", .at = Point { 0.217f, 0.15f }, .tailAt = Point { 0.47f, 0.24f } });
    co_await papik(Say { .text = "Ничего. Красиво.", .at = Point { 0.183f, 0.45f }, .tailAt = Point { -0.05f, 0.5f } });   // he watches from his table, off the frame
    co_await yara(Say { .text = "это шлем", .at = Point { 0.233f, 0.667f }, .tailAt = Point { 0.6f, 0.36f } });
    panel({ .rect = { 0, 0.85f, 1, 0.15f }, .bg = img::ch4::kuni_apron_hands, .focus = { 0.5f, 0.5f } });
    co_await narrate("За его спиной у Куни пальцы сжимаются на фартуке. Он не видит.", Point { 0.82f, 0.5f }, 0.36f);   // wider, so shorter: in the low strip it ran off the page bottom (layout pass 1)
}

}   // namespace

Scene<ch4::Yara> ch4Yara(Ledger& L, const Ch2Result& ch2) {
    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::ch4::workshop, .focus = { 0.3f, 0.5f } });
    co_await irina(Say { .text = "держи свой капот. третий месяц, позор.", .at = Point { 0.6f, 0.12f }, .tailAt = Point { 0.33f, 0.2f } });   // up and right, off the box under it (w31 c p24)
    co_await narrate("За соседним столом девушка в комбинезоне расписывает шлем. Её почти не замечают.", Point { 0.5578f, 0.61f });   // «замечают»: the narration does not say «ты» (w20 c reader)

    // the lesson is Yara's from its first frame: she walks over from her table and her hand lands on his (reader wave
    // w3-C, п. 1: the hands alone next to Irina's frame read as Irina's until the next page)
    panel({ .rect = { 0.5f, 0.36f, 0.5f, 0.3f }, .bg = img::ch4::papik_paints, .focus = { 0.4809f, 0.5183f }, .zoom = 2.2078f });
    co_await narrate("Он красит. Плохо: облако мимо.", Point { 0.275f, 0.6691f });
    panel({ .rect = { 0, 0.36f, 0.5f, 0.3f }, .bg = img::ch4::yara_steps_in, .focus = { 0.4805f, 0.4047f }, .zoom = 1.9997f });
    co_await narrate("Девушка подходит. Молча.", Point { 0.235f, 0.76f }, 0.46f);   // under the faces, inside its strip; lower, on his black shirt, off her painted hand (w13 c)
    panel({ .rect = { 0, 0.66f, 1, 0.34f }, .bg = img::ch4::hand_over_hand, .focus = { 0.5898f, 0.4212f }, .zoom = 1.219f });
    co_await narrate("Пальцы в краске. Тёплые.", Point { 0.89f, 0.4f }, 0.2f);   // right of her wrist, on the wall: it lay on it (w34 c p24)   // over the ceiling, above her line; higher, so her line reads after it (w16 c)
    co_await yara(Say { .text = "ближе к металлу. ты не стену красишь.", .at = Point { 0.225f, 0.56f }, .width = 0.22f, .tailAt = Point { 0.4875f, 0.05f } });   // she is past the right border, her arm comes in from there (w6-C: the tail was invisible); lower than the caption: level with it, it read first (w16 c)

    page();
    // the craft, felt by someone who never held one (reader wave w2-C: the airbrush engaged nobody as a craft)
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::ch4::hand_over_hand, .focus = { 0.5f, 0.45f }, .zoom = 1.5f });
    co_await sfx("пшшш", Point { 0.54f, 0.85f });   // the airbrush heard, not only told (reader wave w7-C); right, off the caption (w16 c EN)
    co_await yara(Say { .text = "кнопку вниз — воздух. на себя — краска.", .at = Point { 0.37f, 0.19f }, .width = 0.3f, .tailAt = Point { 0.6375f, 0.0125f } });   // off her hand: it fills the right of the close-up   // her arm comes from the top right
    co_await narrate("Пошла краска. Тонко, как дыхание на стекле.", Point { 0.15f, 0.72f }, 0.22f);   // narrower, left: the English one covered the P of «PSSSHHH» (w16 c)
    // she is back at the helmet on her own frame, Irina answers him on hers: two frames, not one crowd
    panel({ .rect = { 0, 0.34f, 1, 0.33f }, .bg = img::ch4::yara_blow, .focus = { 0.5f, 0.4f } });
    co_await narrate("Пошло ровно, и рука ушла. Она снова со своим шлемом.", Point { 0.8452f, 0.5152f });
    // her first joke, from her own table and a beat too late (the test reader: Yara jokes a lot, sometimes cringe);
    // the shawarma is paid for in ch5/YaraShop.cpp («шаурмой „за грунт“»)
    co_await yara(Say { .text = "с тебя шаурма. шучу.", .at = Point { 0.15f, 0.44f }, .width = 0.22f, .tailAt = Point { 0.55f, 0.42f } });   // up on the corkboard, off the helmet (w33 c p25)
    co_await yara(Say { .text = "…не шучу.", .at = Point { 0.12f, 0.675f }, .join = true, .width = 0.18f, .noTail = true });
    // his question to Irina aloud on Irina's frame: a cloud of his on Yara's face read as hers (Story.ThoughtIsNotOnSomeoneElsesFace).
    // Irina vouches for her friend (w3-C: «не трогай её» read as a hook about something that happened to Yara)
    panel({ .rect = { 0, 0.67f, 1, 0.33f }, .bg = img::ch4::workshop, .focus = { 0.2f, 0.4f }, .zoom = 1.3f });
    // his voice off the right border, hers by her face: no tail across the frame
    co_await papik(Say { .text = "…кто это?", .at = Point { 0.84f, 0.13f }, .tailAt = Point { 1.04f, 0.13f } });
    co_await irina(Say { .text = "Яра. руки лучше моих, и это бесит. ручаюсь.", .at = Point { 0.67f, 0.42f }, .width = 0.34f, .tailAt = Point { 0.32f, 0.33f } });
    co_await papik(Say { .text = "Я просто спросил", .at = Point { 0.62f, 0.84f }, .width = 0.17f, .tailAt = Point { 0.9625f, 0.6625f } });   // a column, not a strip (w20 c, two readers)
    co_await irina(Say { .text = "а я просто ответила", .at = Point { 0.14f, 0.82f }, .width = 0.17f, .tailAt = Point { 0.3f, 0.5f } });   // a column, not a strip (w20 c, two readers)

    // Yara wants something for herself (w3-C, priority 2: «пока только руки и шлем»): at work she paints other people's
    // orders, here on weekends her own. The seed of the «Сдаётся бокс» stub in ch5 and of her fork in ch7.
    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::ch4::yara_asks, .focus = { 0.5f, 0.45f } });
    co_await yara(Say { .text = "ирин. можно я в воскресенье тут посижу? своё доделать.", .at = Point { 0.28f, 0.18f }, .tailAt = Point { 0.5f, 0.3f } });
    co_await narrate("На работе Яра красит чужое. Здесь — своё.", Point { 0.115f, 0.7f }, 0.2f);   // on her frame: it is about her; a column left of the helmet, not a strip touching it (w16 c)
    // Irina answers with the airbrush down, not painting the hood she has just given him (w6-C: «капот твой», and she paints it).
    // His list shares her page in a tall frame of his own: on a page of its own it was two near-identical crops of his
    // face (reader wave w7-C)
    const bool list = ch2.listAdmitted();
    panel({ .rect = { list ? 0.45f : 0, 0.42f, list ? 0.55f : 1, 0.58f }, .bg = img::ch4::irina_who, .focus = { 0.42f, 0.35f }, .zoom = 1.4f });
    co_await irina(Say { .text = "сиди. ключ где всегда.", .at = Point { list ? 0.62f : 0.75f, 0.1f }, .tailAt = Point { 0.5f, 0.25f } });
    if (list) {
        // on his own face: the list is his (yara_helmet three pages running read as one frame, w3-C п. 7)
        panel({ .rect = { 0, 0.42f, 0.45f, 0.58f }, .bg = img::ch4::papik_hood, .focus = { 0.4f, 0.45f } });
        co_await narrate("По его списку она мимо почти по всем пунктам.", Point { 0.4f, 0.567f }, 0.66f);   // on his chest, off his face
        L.apply(ch4::ListFails {});
        co_await narrate("И почему-то ему всё равно.", Point { 0.37f, 0.86f }, 0.56f);   // left of the box above, its right edge inside that one's: a ladder down-right (w33 c p26)   // a column, not a strip (w20 c, two readers)
    }

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::ch4::yara_helmet, .focus = { 0.5f, 0.5f } });
    co_await narrate("Она работает. Он не знает, куда себя деть.", Point { 0.8579f, 0.1919f });   // a box, not his cloud on her face (w2-C)
    auto yaraChoice = co_await pick<ch4::Yara>(L, {
        { .text = "Спросить про шлем", .pick = ch4::YaraHelmet {} },
        { .text = "Кивнуть и в телефон к Нике", .pick = ch4::YaraPhone {} },
        { .text = "Смотреть, как она работает", .pick = ch4::YaraWatch {} },
    });
    co_await match(yaraChoice,
                   [](ch4::YaraHelmet) { return helmet(); },
                   [](ch4::YaraPhone) { return phone(); },
                   [](ch4::YaraWatch) { return watch(); });
    co_return yaraChoice;
}

}   // namespace story

KN_SANDBOX(ch4_yara) {
    story::Ledger L;
    co_await story::ch4Yara(L, story::Ch2Result {});
}

KN_SANDBOX(ch4_yara_list) {
    story::Ledger L;
    co_await story::ch4Yara(L, story::Ch2Result { .list = story::ch2::ListAdmitted {} });
}
