// 7.1 «Четыре пары и он»: Barsuk's invitation (for a Friday three weeks ahead: the party is in the epilogues, the only one), «вероятность положительного исхода — 0%», «в этот раз ты прыгаешь не
// один», «подержи это» (only hands on camera), the phone rule: she is seen only while the screen is on. The ■■■■ of
// the chapter is here.
#include "Parts.h"
#include "Screens.h"
#include "story/images/Ch7.h"

using namespace kn;

namespace story {

Scene<> c7FourCouples(Ledger& L) {
    music("daily");
    page(Transition::FADE);   // time passes (w14: through the black)
    // one invitation, its date said in the caption and readable on the phone: the speaking club of this Saturday under it
    // read as the same event (w3 G#7, H#5, I#1: 6/6 readers); the club is his past now, in his thought
    const auto invite = screens7::phone("19:12", { { "Барсук", "«четыре пары» у нас — в пятницу, через три недели. Лёха с Олей, Димас с Катей, Гоша с Леной, ну и мы. приходи" } });   // evening: at 14:12 the room was dark with the fire lit (reader review w10 e)
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::ch7::phone_hand_home, .focus = { 0.5f, 0.45f } });
    sound("buzz");
    screen(invite);
    co_await narrate("Четверг. Барсук пишет первым — редкость.", Point { 0.2f, 0.16f }, 0.3f);   // no «Дождь»: the living room is sunny on all three pages (full-w5-G p2, both readers)

    // the phone close, right, read first: the message itself
    panel({ .rect = { 0.5f, 0.36f, 0.5f, 0.32f }, .bg = img::ch7::phone_hand_home, .focus = { 0.495f, 0.42f }, .zoom = 2.6f });
    screen(invite);
    co_await narrate("«Четыре пары». Пятница, через три недели.", Point { 0.82f, 0.64f }, 0.32f);   // down-right of the phone: it cut the line ends of the message (w17 e)   // a column right of the phone, under its message: the strip lay over it (w13 e)   // on top: at the bottom it lay on his thought below

    panel({ .rect = { 0, 0.36f, 0.5f, 0.32f }, .bg = img::ch7::papik_face_home, .focus = { 0.7f, 0.4f } });   // his face left, the room right for the names (FaceZoneTest)
    co_await papik(Say { .text = "Лёха с Олей. Димас с Катей. Гоша с Леной. Барсук с Варей.", .kind = BubbleKind::THOUGHT, .at = Point { 0.73f, 0.4f }, .width = 0.56f, .tailAt = Point { 0.45f, 0.4f } });   // (layout pass 3: top right, off his face)   // wider: in English one word a line ran into the frames above and below (w16 e)   // in, wider: it ran off the page left (layout pass 2); four named: three and «ну и мы» read as «четыре?» (wave w1 H#13)
    co_await papik(Say { .text = "Четыре пары. И я.", .kind = BubbleKind::THOUGHT, .at = Point { 0.26f, 0.87f }, .width = 0.4f, .tailAt = Point { 0.3f, 0.6f } });   // in from the page edge (layout pass 2); below his cheek (full-w7-I1 p2)   // wider, so two lines: the three English ones reached his chin (w20 e)

    panel({ .rect = { 0, 0.68f, 1, 0.32f }, .bg = img::ch7::papik_face_home, .focus = { 0.5f, 0.45f } });
    // the sum of his tries on his face, then the line (right to left, top down)
    // co_await papik(Say { .text = "В разговорный клуб уже ходил. Вынес оттуда только людей-мудаков.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.2f }, .width = 0.38f, .tailAt = Point { 0.5f, 0.43f } });
    co_await papik(Say { .text = "Шанс, что выйдет хорошо, — ноль. Проверено. Дважды.",
                         .kind = BubbleKind::THOUGHT, .at = Point { 0.8116f, 0.38f }, .width = 0.3f, .tailAt = Point { 0.56f, 0.5f } });   // a column, higher: in English a strip level with his line (w17 e)   // wide and low, inside the frame: two narrow columns lay on each other; under the wider «клуб» one, not on «мудаков» (full-w7-I1 p2); a step above his line, read before it
    co_await papik(Say { .text = "ну и чё. прыгнуть и ещё раз получить в ебало.", .at = Point { 0.18f, 0.66f }, .tailAt = Point { 0.5f, 0.43f } });   // lower than the thought: the tall English bubble started above it (layout pass 1)

    page();
    panel({ .rect = { 0, 0, 1, 0.275f }, .bg = hair(L, img::ch7::kuni_door, img::ch7::kuni_door_pink), .focus = { 0.5f, 0.3f } });   // her face in the frame: at 0.4 only her apron was (her lines had no one to come from)
    sound("bell_collar");
    // «это он и есть» answers his «прыгнуть ещё раз»: on top, then the rest below it (j1: read alone, it hung)
    co_await kuni(Say { .text = "ну да. «прыгнуть ещё раз». это он и есть.", .at = Point { 0.8f, 0.3f }, .tailAt = Point { 0.5f, 0.1f } });
    co_await kuni(Say { .text = "но в этот раз ты прыгаешь не один", .at = Point { 0.22f, 0.6f }, .tailAt = Point { 0.5f, 0.1f } });

    panel({ .rect = { 0.5f, 0.275f, 0.5f, 0.365f }, .bg = img::ch7::papik_face_home, .focus = { 0.3f, 0.4f } });   // his face right, his line by it (FaceZoneTest)
    co_await papik(Say { .text = "…ты подслушивала", .at = Point { 0.32f, 0.2f }, .width = 0.4f, .tailAt = Point { 0.6f, 0.5f } });   // in and narrower: the English strip crossed the gutter into her frame (w20 e)

    panel({ .rect = { 0, 0.275f, 0.5f, 0.365f }, .bg = hair(L, img::ch7::kuni_door, img::ch7::kuni_door_pink), .focus = { 0.6f, 0.3f }, .zoom = 1.3f });   // her face left, the wall right for her lines (FaceZoneTest)
    // beside her face, not on her eye (w3 G#12)
    co_await kuni(Say { .text = "ты вслух сказал. в пустом доме. радио, бля.", .at = Point { 0.76f, 0.35f }, .width = 0.36f, .tailAt = Point { 0.5f, 0.42f } });   // narrower: the chain crossed the gutter onto his line (w20 e)   // lower: its top over «…ты подслушивала» it read first (w17 e)   // both by her mouth, the face on the left; a column inside her frame: it hung over his hair across the gutter (layout pass 1)
    co_await kuni(Say { .text = "это не подслушивать. это радио.", .at = Point { 0.62f, 0.92f }, .join = true,
 .width = 0.38f, .noTail = true });   // narrower with the chain (w20 e)   // one cloud with the line above, right, off her crossed arms (w17 e)   // off the page edge: the wide English «eavesdropping» bubble stuck out left (layout pass 1)

    // the question on her, his answer on his own face under it: the spiky shout on her close-up read as hers (wave w1
    // G#5, H#3), and in half a page width it covered his eyes (w2 G#1, H#7): two wide rows, the shout beside his face.
    // Her comeback opens the next page, over the hands she holds out
    const auto& door = hair(L, img::ch7::kuni_door, img::ch7::kuni_door_pink);
    AOptional<NameReaction> name;
    if (L.name.playing()) {
        panel({ .rect = { 0, 0.64f, 1, 0.17f }, .bg = door, .focus = { 0.5f, 0.175f } });
        co_await kuni(Say { .text = fading(L) ? "ну так что, ■■■■. прыгаем?" : "ну так что, ■■■■~ прыгаем?", .at = Point { 0.8f, 0.5f }, .tailAt = Point { 0.5f, 0.56f } });   // no flirt when she fades
        name = co_await choose<NameReaction>(L, {
            { .text = "«НЕ НАЗЫВАЙ МЕНЯ ТАК»", .pick = NameExplode {} },
            { .text = "«прыгаем, кошатина»", .pick = NamePlay {} },
            { .text = "(промолчать)", .pick = NameSilent {} },
        });
        const bool shout = std::holds_alternative<NameExplode>(*name);
        panel({ .rect = { 0, 0.81f, 1, 0.19f }, .bg = shout ? img::ch7::papik_face_home_shout_vein : img::ch7::papik_face_home, .focus = { 0.9f, 0.42f }, .zoom = 1.2f });   // his face left, the answer right of it (FaceZoneTest)   // further left: the English spikes lay on his anger vein (w17 e)
        co_await match(*name,
                       [&](NameExplode) { return papik(Say { .text = "НЕ НАЗЫВАЙ МЕНЯ ТАК", .kind = BubbleKind::SHOUT, .at = Point { 0.81f, 0.5f }, .width = 0.32f, .tailAt = Point { 0.5f, 0.75f } }); },   // right, off his anger vein in English (w20 e)   // in: the English spikes were cut by the page edge (w16 e)   // over the fireplace, off his face (reader review w10 e, both readers); in: at 0.83 the spikes ran off the page right (layout pass 2); wider, so two lines, not four: in the low frame the spikes ran off the page bottom and right (layout pass 3); from his open mouth, off his eye (full-w6 shared p3); on the empty window right, wider: the narrow left column ran off the page bottom (layout pass 1)
                       [&](NamePlay) { return papik(Say { .text = "прыгаем, кошатина", .at = Point { 0.8f, 0.5f }, .tailAt = Point { 0.5f, 0.6f } }); },
                       [&](NameSilent) { return narrate("Он молчит.", Point { 0.8f, 0.5f }); });
    } else {
        panel({ .rect = { 0, 0.64f, 1, 0.36f }, .bg = door, .focus = { 0.5f, 0.32f }, .zoom = 1.4f });
        co_await kuni("ну так что. прыгаем?");
    }

    page();
    music("jump");
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::ch7::palms, .focus = { 0.5f, 0.5f } });
    // her own palms, seen through her eyes: her tails go down to her, off the frame
    const auto herHands = [&](AString text) { return kuni(Say { .text = std::move(text), .at = Point { 0.8f, 0.22f }, .width = 0.3f, .tailAt = Point { 1.f, 0.24f } }); };   // layout pass 3: lower and a fixed width: the longer lines ran off the page top; the tail to the frame edge, not the page margin
    if (name) {
        co_await match(*name,
                       [&](NameExplode) { return herHands("о. живой. значит, прыгнет."); },
                       [&](NamePlay) { return herHands("кошатина прыгает выше тебя, учти"); },
                       [&](NameSilent) { return herHands("…даже не бесишься. совсем плохо дело."); });
    }
    co_await narrate("Ладони вверх. Пустые.", Point { 0.83f, 0.62f }, 0.24f);   // right of her wrist on the dresser, under her line: level with «подержи это» and on the wrist (w17 e)
    co_await kuni(Say { .text = "подержи это", .at = Point { 0.17f, 0.84f }, .tailAt = Point { 0.28f, 1.f } });   // lower-left on the carpet (w17 e)

    // baffled, not his thinking face: that one stood on both pages before (Story.NoFrameIsStuckForThreePages)
    panel({ .rect = { 0.5f, 0.38f, 0.5f, 0.3f }, .bg = img::ch7::papik_face_home_what, .focus = { 0.5f, 0.42f }, .zoom = 1.6f });
    co_await papik(Say { .text = "что?", .at = Point { 0.845f, 0.121f }, .tailAt = Point { 0.5f, 0.468f } });

    panel({ .rect = { 0, 0.38f, 0.5f, 0.3f }, .bg = img::ch7::fingers_reach, .focus = { 0.5f, 0.5f } });
    // over the hands it names, the tail up to her palms in the row above: on his face, its tail ran off into this panel
    // and read as nobody's (full-w5-I2 p4)
    co_await kuni(Say { .text = "это", .at = Point { 0.3f, 0.14f }, .tailAt = Point { 0.3f, -0.05f } });
    // ✋ he holds it (kn::interact): the player keeps his hand on hers, the fingers lace (fingers stays the frame)
    co_await interact(gesture::Hold { .zone = { 0.55f, 0.45f, 0.2f, 0.25f }, .seconds = 1.5f,
                                      .frames = { img::ch7::fingers_touch, img::ch7::fingers }, .sound = "heartbeat" },
                      "подержать её руку");

    // 💀 SELF_LOW: the same hands, done right and empty (wave w1 I#3). Her line on her collar with the bell, his thought
    // on his own face: both over the hands, 2/2 readers asked who says which (w3 I#3)
    const bool fades = fading(L);
    panel({ .rect = { 0.45f, 0.68f, 0.55f, 0.32f }, .bg = img::ch7::bell, .focus = { 0.5f, 0.5f } });
    if (fades) {
        co_await narrate("Колокольчик молчит. Ладони ровные, тёплые. Как надо.", Point { 0.467f, 0.18f }, 0.62f);   // wider, so short: at 0.16 it ran off the panel top (layout pass 2)
    } else {
        sound("bell_collar");
        co_await narrate("Колокольчик звенит сам. Она дрожит. Чуть-чуть.", Point { 0.8f, 0.17f }, 0.36f);   // a column top right over the bell: the strip (w20 e)
   // wider, so short: at 0.16 it ran off the panel top (layout pass 2); 0.2: off her taller English line (layout pass 3); wider, so shorter and up, off the bell (w17 e)
        co_await sfx("динь", Point { 0.2f, 0.76f });
    }
    co_await kuni(Say { .text = fades ? "вот. держите." : "вот. держишь. значит, не один, дурашка.", .at = Point { 0.73f, 0.77f }, .width = 0.48f, .tailAt = Point { 0.62f, 0.44f } });   // lower, under the taller column (w20 e)
   // a short tail (layout pass 3: up off the frame it ran 43% of the panel)   // up to her mouth; below the tall «молчит» caption, read after it; narrower and in: it ran off the page right (layout pass 1); lower: at 0.38 it stood level with the caption and was read first (layout pass 2)

    panel({ .rect = { 0, 0.68f, 0.45f, 0.32f }, .bg = img::ch7::papik_face_home, .focus = { 0.3f, 0.42f } });   // his face right, the thought left (FaceZoneTest); not the left-faced frame of the two pages before (Story.NoFrameIsStuckForThreePages)
    // 💀 he hears the «вы»: «вот. держите.» from her, who says «ты», read as a slip of the letterer (full-w6-I2 p4, both
    // readers); it is the first «господин» creeping in, and he notices it
    co_await papik(Say { .text = fades ? "…«держите». на «вы». как по инструкции." : "…она боится больше меня", .kind = BubbleKind::THOUGHT, .at = Point { 0.28f, 0.5f }, .width = 0.5f, .tailAt = Point { 0.6f, 0.45f } });   // inside his narrow frame: it stuck out past the left edge (layout pass 1)

    // the rule of the world outside (docs/chapters/07-jump.md «Магия главы»): she is on the screen, only for him
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = hair(L, img::ch7::phone_irl_kuni, img::ch7::phone_irl_kuni_pink), .focus = { 0.51f, 0.45f } });
    co_await narrate("Пока экран горит, она тут. Во весь рост, как в доме.");
    co_await kuni(Say { .text = "только пока горит. экраном вниз — и меня нет. так что не теряй.", .at = Point { 0.233f, 0.217f }, .tailAt = Point { 0.5f, 0.35f } });
    co_await papik(Say { .text = "а остальные?", .at = Point { 0.14f, 0.8f }, .tailAt = Point { 0.12f, 1.05f } });   // he holds the phone: from below

    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = hair(L, img::ch7::phone_irl_kuni, img::ch7::phone_irl_kuni_pink), .focus = { 0.51f, 0.45f }, .zoom = 1.6f });
    co_await kuni(Say { .text = "остальные увидят человека с телефоном. я не в обиде.", .at = Point { 0.814f, 0.207f }, .tailAt = Point { 0.5f, 0.34f } });
    co_await kuni(Say { .text = "колокольчик услышишь. как уведомление.", .at = Point { 0.189f, 0.42f }, .tailAt = Point { 0.5f, 0.34f } });   // below her first line: higher on the left it read before it (layout pass 1)
    if (fading(L)) {
        // 💀 SELF_LOW: the cause, shown (w2 I: «сама угасла или он заглушил?»): her «нет» starts, he puts her away without
        // asking, because it is easier for him. Her line is the real Kuni's (asked 2026-11-13, her pick of three).
        // Her hurt face beside the phone going down, read first: the calm one under all three lines read as nothing
        // happening to her (full-w8-I2 p5)
        page();
        panel({ .rect = { 0.55f, 0, 0.45f, 0.5f }, .bg = hair(L, img::ch7::phone_irl_kuni_hurt, img::ch7::phone_irl_kuni_hurt_pink), .focus = { 0.5f, 0.42f }, .zoom = 1.8f });
        co_await kuni(Say { .text = "а можно я сама решу, когда мне—", .at = Point { 0.5f, 0.86f }, .width = 0.8f, .tailAt = Point { 0.5f, 0.6f } });
        panel({ .rect = { 0, 0, 0.55f, 0.5f }, .bg = img::ch7::phone_down, .focus = { 0.5f, 0.42f }, .zoom = 1.2f });
        co_await narrate("Телефон ложится экраном вниз. Не дослушав. Не спросив.", Point { 0.7f, 0.15f }, 0.55f);
        co_await sfx("тук", Point { 0.5f, 0.85f });   // the face-down beat heard (full-w6-I2)
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch7::papik_face, .focus = { 0.5f, 0.4f }, .zoom = 1.2f });   // IRL, as the call (ArtContinuity.OnePageStaysInOneWorld)
        co_await papik(Say { .text = "Потом договорит. Так спокойнее.", .kind = BubbleKind::THOUGHT, .at = Point { 0.833f, 0.167f }, .tailAt = Point { 0.5f, 0.48f } });
        co_await narrate("Потом она не договорила.", Point { 0.533f, 0.15f }, 0.3f);
    }
}

}   // namespace story

KN_SANDBOX(c7_four_couples) {
    story::Ledger L;
    co_await story::c7FourCouples(L);
}
