// 4.5 «Яра» 🔥: the first appearance is deliberately unnoticeable (the test), a hand over his hand, ⭐ Ch4Yara.
#include "story/02_world/01_wedding/Scenes.h"
#include "story/01_meeting/03_list/Common.h"
#include "story/02_world/01_wedding/Screens.h"
#include "story/02_world/02_workshop/Images.h"

using namespace kn;
using namespace std::chrono_literals;
namespace sc = story::screens::wedding;

namespace story {

namespace {

/// «Спросить про шлем»: her one hook in this chapter, in her own voice. The run of paint she does not wipe off is the
/// seed of «живое — без Ctrl+Z» (docs/characters/yara/README.md); 5.6 says it out loud, here it is only a drip, and it
/// lands on him, who wipes everything before anyone sees (reader wave w2-C: without his reaction she read as one more
/// girl around him, not as a different kind of person).
Scene<> helmet() {
    // the stencil, his question and her answer get the rest of the choice page in one wide frame; the run, «ага» and his
    // thought go to the next page: three boxes in the half frame lay on the stencil and the hand holding it (w33 c p27)
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::workshop::helmet_ears, .focus = { 0.45f, 0.5f } });
    // the stencil is drawn here, so it is shown here, before his question about it (w6-C: the reveal came a frame late)
    // co_await narrate("Трафарет: кошачьи уши.", Point { 0.72f, 0.09f }, 0.34f);   // on the wall right of the lamp, over her arm
    // he stands across her table, where the reader is: his tail off the page edge; hers to her own hand in the frame
    // (reader wave w7-C: a tail off the left edge pointed into the next frame and gave his line to someone there)
    co_await papik(Say { .text = "Это ты кому?", .at = Point { 0.225f, 0.175f }, .width = 0.2f, .tailAt = Point { -0.05f, 0.3f } });   // on the corkboard, off the helmet
    co_await yara(Say { .text = "себе. на продажу. не знаю.", .at = Point { 0.13f, 0.82f }, .width = 0.24f, .tailAt = Point { 0.42f, 0.72f } });   // low left on the tape and the jars, to her hand on the helmet
    // her face over the helmet: on a second close-up of hands nobody could tell who said «тут потекло» and who «ага»
    // (reader wave w8-C, both readers); his line off the left edge (the page edge, no frame to give it to), hers to her mouth
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::workshop::yara_helmet, .focus = { 0.4489f, 0.4045f }, .zoom = 1.4f });
    co_await papik(Say { .text = "Тут потекло", .at = Point { 0.87f, 0.13f }, .width = 0.2f, .tailAt = Point { 1.05f, 0.25f } });   // off the page edge: no frame there; on the shelves right of her bun
    co_await yara(Say { .text = "ага. теперь он такой.", .at = Point { 0.34f, 0.36f }, .width = 0.24f, .tailAt = Point { 0.56f, 0.45f } });   // over the lamp, left of her face, off the helmet
    // his reaction on his own face (on the drip alone the cloud was nobody's: Story.ThoughtHasItsThinker), Kuni's look
    // on her own frame: two frames, not one crowd
    panel({ .rect = { 0.42f, 0.5f, 0.58f, 0.5f }, .bg = img::workshop::papik_hood, .focus = { 0.45f, 0.4f }, .zoom = 1.2f });
    co_await papik(Say { .text = "Я бы стёр сразу, пока никто не видел.", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.37f }, .width = 0.5f, .tailAt = Point { 0.4125f, 0.35f } });   // two joined clouds: one was 7–9 lines (w13 c)
    co_await papik(Say { .text = "А она оставила.", .kind = BubbleKind::THOUGHT, .at = Point { 0.725f, 0.575f }, .join = true, .width = 0.45f, .noTail = true });   // the second half of the split thought (w13 c); up into the first cloud: a hair apart they read as two (w16 c)
    // co_await narrate("Тряпка лежит рядом. Она её не берёт. Красит второе ухо.", Point { 0.32f, 0.82f }, 0.62f);
    panel({ .rect = { 0, 0.5f, 0.42f, 0.5f }, .bg = img::workshop::kuni_shoulder, .focus = { 0.58f, 0.36f }, .zoom = 1.3f });
    // co_await narrate("Куня за его плечом молча смотрит на уши.", Point { 0.5f, 0.1f }, 0.95f);   // a strip over her ears, off her face (w7-C)

    // the gym seed (TASK_side_cast_expansion.md, decision 6; paid off in «Абонемент»): his hands still shake after
    // «соц. неловкость», she takes it for weak arms; the cause on top, her offer on her face under it
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::workshop::hands_shake, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "чё руки трясутся? от кнопки?", .at = Point { 0.55f, 0.13f }, .width = 0.22f, .tailAt = Point { 0.72f, 0.2f } });   // on the wall, the tail to her pointing hand (she is off the right border)
    co_await papik(Say { .text = "Это не от кнопки.", .kind = BubbleKind::THOUGHT, .at = Point { 0.14f, 0.58f }, .width = 0.22f, .tailAt = Point { 0.2f, 1.05f } });   // his POV: the trail off the bottom, to him
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::workshop::yara_asks, .focus = { 0.5f, 0.45f } });
    co_await yara(Say { .text = "в качалку тебе надо.", .at = Point { 0.3f, 0.13f }, .width = 0.2f, .tailAt = Point { 0.5f, 0.33f } });   // left of her face: she looks at him there
    co_await yara(Say { .text = "я хожу. могу взять с собой. будешь блины подавать. для начала.", .at = Point { 0.15f, 0.56f }, .join = true, .width = 0.24f, .tailAt = Point { 0.3f, 0.13f } });
}

Scene<> phone() {
    // the messages on her frame, the photo on its own: on one frame the photo line sat above the messages it follows
    panel({ .rect = { 0.5f, 0.45f, 0.5f, 0.4f }, .bg = img::workshop::yara_helmet, .focus = { 0.42f, 0.4f } });
    co_await narrate("Он решает написать Нике. Чтобы не стоять как дурак.", Point { 0.683f, 0 }, 0.6f);   // top left, over the lamp: off her face, and the messages below it (passed zone)
    co_await papik(Say { .text = "«я на кружке, тут воняет»", .at = Point { 0.6f, 0.833f }, .width = 0.55f, .tailAt = Point { 0.7f, 1.05f } });   // his phone in his hand, off the bottom
    sound("buzz");
    co_await nika(Say { .text = "фото!", .at = Point { 0.075f, 0.8942f }, .tailAt = Point { 0.24f, 1.05f } });   // her answer is his phone, off the bottom
    panel({ .rect = { 0, 0.45f, 0.5f, 0.4f }, .bg = img::workshop::yara_helmet, .focus = { 0.3f, 0.6f }, .zoom = 1.3f });
    co_await narrate("Он фоткает капот. Яра попадает в кадр: в углу, не в фокусе.", Point { 0.35f, 0.2f });
    panel({ .rect = { 0, 0.85f, 1, 0.15f }, .bg = img::workshop::kuni_apron_hands, .focus = { 0.5f, 0.5f } });
    // co_await narrate("Куня через плечо читает «фото!». Пальцы сжимаются на фартуке.", Point { 0.8f, 0.5f }, 0.38f);   // wider, so shorter: in the low strip it ran off the page bottom (layout pass 1)
}

/// «Заговорить с ней»: he does not go over at once (author 2026-11-25). A whole page of his doubts drawn as one picture,
/// the «лень» page's twin (art: 02_world/02_workshop/shy_doubts): what if she takes him for a creep, what if it goes wrong, what if he
/// stutters; «если бы она была парнем» (his sigh on the page's last panel), then «хотя нет, я же взрослый». Then «всё-таки», and if the player insists, the
/// clicker «соц. неловкость» (kn::clicker): beaten, he asks about the helmet (YaraHelmet); backed out, given up or
/// slapped, he hides in the phone to Nika after all (YaraPhone). The lines are the author's.
Scene<world::workshop::Yara> talk(Ledger& L) {
    music("doubt");   // the music of «лень»'s page: his doubt, low, no tune
    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::workshop::shy_doubts, .focus = { 0.5f, 0.5f }, .border = false, .ignoreValidationErrors = true });
    // the real him looking at her (top): the wall between the two of them, the curtain's empty wall by his head
    co_await papik(Say { .text = "а вдруг она посчитает меня крипом?", .kind = BubbleKind::THOUGHT, .at = Point { 0.6f, 0.13f }, .width = 0.2f, .tailAt = Point { 0.42f, 0.14f } });
    // the imagined disasters: on the bench wall over the falling him, in the free corner over her bun by the stutter
    co_await papik(Say { .text = "вдруг что-то пойдёт не так…", .kind = BubbleKind::THOUGHT, .at = Point { 0.175f, 0.2563f }, .width = 0.22f, .noTail = true });
    co_await papik(Say { .text = "вдруг я начну заикаться?", .kind = BubbleKind::THOUGHT, .at = Point { 0.85f, 0.25f }, .width = 0.15f, .tailAt = Point { 0.9875f, 0.25f } });
    // the slap on his cheeks speaks without words; then the daydream of an easy chat with her, and the real him's sigh
    co_await papik(Say { .text = "если бы она была парнем, всё было бы намного проще", .kind = BubbleKind::THOUGHT, .at = Point { 0.5f, 0.5324f }, .width = 0.275f, .noTail = true });

    // back to the real workshop in colour: his calm face, the grown man's answer and the daydream said out loud
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::workshop::papik_hood, .focus = { 0.45f, 0.4f } });
    co_await papik(Say { .text = "хотя нет.", .kind = BubbleKind::THOUGHT, .at = Point { 0.675f, 0.175f }, .width = 0.16f, .tailAt = Point { 0.46f, 0.24f } });
    co_await papik(Say { .text = "я же взрослый человек и давно через это прошёл.", .kind = BubbleKind::THOUGHT, .at = Point { 0.65f, 0.45f }, .join = true, .width = 0.3f, .noTail = true });
    // she paints on and has not noticed a thing
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::workshop::yara_helmet, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });

    const auto shy = co_await pick<world::workshop::Shy>(L, {
        { .text = "всё-таки заговорить", .pick = world::workshop::ShyGo {} },
        { .text = "…не. в телефон к Нике", .pick = world::workshop::ShyBack {} },
    });
    auto fight = clicks::Outcome::GAVE_UP;
    if (std::holds_alternative<world::workshop::ShyGo>(shy)) {
        // the brute is off frame (the clicker shows him): we see Papik meeting him, first taking him for «лень», then a second look
        page();
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::workshop::papik_hood, .focus = { 0.45f, 0.4f } });
        co_await papik(Say { .text = "бляя, опять этот накачанный пидр", .at = Point { 0.7f, 0.2f }, .width = 0.3f, .tailAt = Point { 0.5f, 0.26f } });
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::workshop::papik_hood, .focus = { 0.45f, 0.4f }, .zoom = 1.5f });
        co_await papik(Say { .text = "погоди, это другой какой-то", .at = Point { 0.7f, 0.25f }, .width = 0.3f, .tailAt = Point { 0.5f, 0.3875f } });

        minigame(true, "Соц. неловкость", MinigameBy::PAPIK);
        page();
        music("fear_laziness");   // «лень»'s fight music: the same fear
        fight = co_await clicker({
            .background = img::workshop::clicker_workshop,
            .foe = img::workshop::foe_awkward,
            .hero = { .image = img::workshop::clicker_papik, .hitLeft = img::workshop::clicker_papik_punch_left, .hitRight = img::workshop::clicker_papik_punch_right },
            .witness = { .image = img::workshop::clicker_kuni },
            .name = "соц.неловкость",
            .stats = world::workshop::AWKWARDNESS,
            .damage = float(L.strength),   // harder than «лень»: only clicking hard wins (story/tests/mechanics/ClickerTest.cpp)
            .giveUp = "…а, ну его",
            .beaten = "повержена!",
            .swing = {
                { .image = img::workshop::foe_awkward_windup, .scale = 1.2f, .nameY = 0.45f, .hold = 420ms },
                { .image = img::workshop::foe_awkward_swing, .scale = 1.05f, .nameY = 0.3f, .hold = 110ms },
                { .image = img::workshop::foe_awkward_impact, .scale = 1.15f, .nameY = 0.22f, .hold = 90ms },
            },
            .intro = ClickerIntro { .title = "соц. неловкость" },
            .music = "fear_social",
            .reward = Strength::AWKWARDNESS,
        });
        minigame(false);
    }
    music(fight == clicks::Outcome::WON ? "yara" : "workshop");   // won: the first time he talks to her, her theme starts; else the workshop again

    page();
    if (fight == clicks::Outcome::WON) {
        L.apply(world::workshop::AwkwardnessBeaten {});
        L.apply(world::workshop::YaraHelmet {});
        // he is over at her table: the question about the helmet is the one he can ask
        panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::workshop::papik_hood, .focus = { 0.45f, 0.4f } });
        co_await papik(Say { .text = "Просто спросить. Про шлем.", .kind = BubbleKind::THOUGHT, .at = Point { 0.78f, 0.3f }, .width = 0.24f, .tailAt = Point { 0.55f, 0.3f } });
        co_await helmet();
        co_return world::workshop::YaraHelmet {};
    }
    if (std::holds_alternative<world::workshop::ShyGo>(shy)) L.apply(world::workshop::AwkwardnessWon {});
    L.apply(world::workshop::YaraPhone {});
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::workshop::papik_hood, .focus = { 0.45f, 0.4f } });
    co_await papik(Say { .text = "…потом. как-нибудь.", .kind = BubbleKind::THOUGHT, .at = Point { 0.78f, 0.3f }, .width = 0.22f, .tailAt = Point { 0.55f, 0.3f } });
    co_await phone();
    co_return world::workshop::YaraPhone {};
}

}   // namespace

Scene<world::workshop::Yara> ch4Yara(Ledger& L, const meeting::list::Result& ch2) {
    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::workshop::workshop, .focus = { 0.3f, 0.5f } });
    co_await irina(Say { .text = "держи свой капот. третий месяц, позор.", .at = Point { 0.775f, 0.2f }, .tailAt = Point { 0.3875f, 0.2625f } });   // up and right, off the box under it (w31 c p24)
    // co_await narrate("За соседним столом девушка в комбинезоне расписывает шлем. Её почти не замечают.", Point { 0.8322f, 0.6535f });   // «замечают»: the narration does not say «ты» (w20 c reader)

    // the lesson is Yara's from its first frame: she walks over from her table and her hand lands on his (reader wave
    // w3-C, п. 1: the hands alone next to Irina's frame read as Irina's until the next page)
    panel({ .rect = { 0.5f, 0.36f, 0.5f, 0.3f }, .bg = img::workshop::papik_paints, .focus = { 0.4809f, 0.5183f }, .zoom = 2.2078f });
    // the spray is heard, the miss is his own (was «Он красит. Плохо: облако мимо.», full-w1)
    sound("airbrush");
    co_await sfx("пшш", Point { 0.8f, 0.15f });
    co_await papik(Say { .text = "бля. мимо.", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.8f }, .width = 0.42f, .tailAt = Point { 0.42f, 0.6f } });
    panel({ .rect = { 0, 0.36f, 0.5f, 0.3f }, .bg = img::workshop::yara_steps_in, .focus = { 0.4805f, 0.4047f }, .zoom = 1.9997f });
    // co_await narrate("Девушка подходит. Молча.", Point { 0.235f, 0.76f }, 0.46f);   // under the faces, inside its strip; lower, on his black shirt, off her painted hand (w13 c)
    panel({ .rect = { 0, 0.66f, 1, 0.34f }, .bg = img::workshop::hand_over_hand, .focus = { 0.5898f, 0.4176f }, .zoom = 1.219f });
    // co_await narrate("Пальцы в краске. Тёплые.", Point { 0.89f, 0.4f }, 0.2f);   // right of her wrist, on the wall: it lay on it (w34 c p24)   // over the ceiling, above her line; higher, so her line reads after it (w16 c)
    co_await yara(Say { .text = "ближе к металлу. ты не стену красишь.", .at = Point { 0.8f, 0.525f }, .width = 0.22f, .tailAt = Point { 0.8875f, 0.0375f } });   // she is past the right border, her arm comes in from there (w6-C: the tail was invisible); lower than the caption: level with it, it read first (w16 c)

    page();
    // the craft, felt by someone who never held one (reader wave w2-C: the airbrush engaged nobody as a craft)
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::workshop::hand_over_hand, .focus = { 0.5f, 0.45f }, .zoom = 1.5f });
    co_await sfx("пшшш", Point { 0.375f, 0.825f });   // the airbrush heard, not only told (reader wave w7-C); right, off the caption (w16 c EN)
    co_await yara(Say { .text = "кнопку вниз — воздух. на себя — краска.", .at = Point { 0.3f, 0.2f }, .width = 0.3f, .tailAt = Point { 0.75f, 0.0375f } });   // off her hand: it fills the right of the close-up   // her arm comes from the top right
    // co_await narrate("Пошла краска. Тонко, как дыхание на стекле.", Point { 0.15f, 0.72f }, 0.22f);   // narrower, left: the English one covered the P of «PSSSHHH» (w16 c)
    // she is back at the helmet on her own frame, Irina answers him on hers: two frames, not one crowd
    panel({ .rect = { 0, 0.34f, 1, 0.33f }, .bg = img::workshop::yara_blow, .focus = { 0.5f, 0.4f } });
    // co_await narrate("Пошло ровно, и рука ушла. Она снова со своим шлемом.", Point { 0.8452f, 0.5152f });
    // her first joke, from her own table and a beat too late (the test reader: Yara jokes a lot, sometimes cringe);
    // the shawarma is paid for in 02_world/04_care/YaraShop.cpp («шаурмой „за грунт“»)
    co_await yara(Say { .text = "с тебя шаурма. шучу.", .at = Point { 0.25f, 0.203f }, .width = 0.22f, .tailAt = Point { 0.4625f, 0.375f } });   // up on the corkboard, off the helmet (w33 c p25)
    co_await yara(Say { .text = "…не шучу.", .at = Point { 0.12f, 0.825f }, .join = true, .width = 0.18f, .tailAt = Point { 0.275f, 0.1125f } });
    // his question to Irina aloud on Irina's frame: a cloud of his on Yara's face read as hers (Story.ThoughtIsNotOnSomeoneElsesFace).
    // Irina vouches for her friend (w3-C: «не трогай её» read as a hook about something that happened to Yara)
    panel({ .rect = { 0, 0.67f, 1, 0.33f }, .bg = img::workshop::workshop, .focus = { 0.2f, 0.4f }, .zoom = 1.3f });
    // his voice off the right border, hers by her face: no tail across the frame
    co_await papik(Say { .text = "…кто это?", .at = Point { 0.84f, 0.13f }, .tailAt = Point { 1.04f, 0.13f } });
    co_await irina(Say { .text = "Яра. руки лучше моих, и это бесит. ручаюсь.", .at = Point { 0.67f, 0.42f }, .width = 0.34f, .tailAt = Point { 0.4952f, 0.2368f } });
    co_await papik(Say { .text = "Я просто спросил", .at = Point { 0.6f, 0.8f }, .width = 0.17f, .tailAt = Point { 0.9f, 0.825f } });   // a column, not a strip (w20 c, two readers)
    co_await irina(Say { .text = "а я просто ответила", .at = Point { 0.14f, 0.82f }, .width = 0.17f, .tailAt = Point { 0.2796f, 0.752f } });   // a column, not a strip (w20 c, two readers)

    // Yara wants something for herself (w3-C, priority 2: «пока только руки и шлем»): at work she paints other people's
    // orders, here on weekends her own. The seed of the «Сдаётся бокс» stub in ch5 and of her fork in ch7.
    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::workshop::yara_asks, .focus = { 0.5f, 0.45f } });
    co_await yara(Say { .text = "ирин. можно я в воскресенье тут посижу? своё доделать.", .at = Point { 0.275f, 0.25f }, .tailAt = Point { 0.4625f, 0.325f } });
    co_await narrate("На работе Яра красит чужое. Здесь — своё.", Point { 0.125f, 0.7301f }, 0.2f);   // on her frame: it is about her; a column left of the helmet, not a strip touching it (w16 c)
    // Irina answers with the airbrush down, not painting the hood she has just given him (w6-C: «капот твой», and she paints it).
    // His list shares her page in a tall frame of his own: on a page of its own it was two near-identical crops of his
    // face (reader wave w7-C)
    const bool list = ch2.listAdmitted();
    panel({ .rect = { list ? 0.45f : 0, 0.42f, list ? 0.55f : 1, 0.58f }, .bg = img::workshop::irina_who, .focus = { 0.42f, 0.35f }, .zoom = 1.4f });
    co_await irina(Say { .text = "сиди. ключ где всегда.", .at = Point { list ? 0.62f : 0.75f, 0.1f }, .tailAt = Point { 0.5f, 0.25f } });
    if (list) {
        // on his own face: the list is his (yara_helmet three pages running read as one frame, w3-C п. 7)
        panel({ .rect = { 0, 0.42f, 0.45f, 0.58f }, .bg = img::workshop::papik_hood, .focus = { 0.4f, 0.45f } });
        co_await narrate("По его списку она мимо почти по всем пунктам.", Point { 0.4f, 0.567f }, 0.66f);   // on his chest, off his face
        L.apply(world::workshop::ListFails {});
        co_await narrate("И почему-то ему всё равно.", Point { 0.37f, 0.86f }, 0.56f);   // left of the box above, its right edge inside that one's: a ladder down-right (w33 c p26)   // a column, not a strip (w20 c, two readers)
    }

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::workshop::yara_helmet, .focus = { 0.5f, 0.5f } });
    co_await narrate("Она работает. Он не знает, куда себя деть.", Point { 0.8579f, 0.1919f });   // a box, not his cloud on her face (w2-C)
    // him idle at his hood below, wordless: the bottom half of the page was empty before the choice (g6c p39)
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::workshop::papik_hood, .focus = { 0.4f, 0.5f }, .zoom = 1.1f, .ignoreValidationErrors = true });   // hands in pockets at his hood: «не знает, куда себя деть»
    const auto open = co_await pick<world::workshop::YaraOpen>(L, {
        { .text = "Заговорить с ней", .pick = world::workshop::YaraTalk {} },
        { .text = "Кивнуть и в телефон к Нике", .pick = world::workshop::YaraPhone {} },
    });
    if (std::holds_alternative<world::workshop::YaraPhone>(open)) {
        co_await phone();
        co_return world::workshop::YaraPhone {};
    }
    co_return co_await talk(L);
}

}   // namespace story

KN_SANDBOX(ch4_yara) {
    story::Ledger L;
    co_await story::ch4Yara(L, story::meeting::list::Result {});
}

KN_SANDBOX(ch4_yara_list) {
    story::Ledger L;
    co_await story::ch4Yara(L, story::meeting::list::Result { .list = story::meeting::list::ListAdmitted {} });
}

/// «Заговорить с ней» as it is met: tired after «лень» at the front door.
KN_SANDBOX(ch4_yara_shy) {
    story::Ledger L;
    L.apply(story::world::workshop::LazinessBeaten {});
    co_await story::ch4Yara(L, story::meeting::list::Result {});
}
