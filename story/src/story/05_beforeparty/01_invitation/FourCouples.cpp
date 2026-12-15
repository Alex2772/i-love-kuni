// 7.1 «Четыре пары и он»: Barsuk's invitation (for the Friday a week ahead, the only party: Friday.cpp; nobody asks «с кем» yet), «вероятность положительного исхода — 0%», «подержи это»
// (only hands on camera), the phone rule: she is seen only while the screen is on. The ■■■■ of the chapter is here.
// Kuni helps him face the invitation. He replies to Barsuk after the switch to his flat (Evening.cpp).
#include "Parts.h"
#include "Screens.h"
#include "story/05_beforeparty/01_invitation/Images.h"

using namespace kn;

namespace story {

namespace {


/// Her answer over the palms she holds out (the real Kuni, 2026-12-14), two breaths: the first right of her right hand,
/// the second under it, then «подержи это» lower left (mangaka §4: right to left, top to bottom).
Scene<> herAnswer(AString first, AString second) {
    co_await kuni(Say { .text = std::move(first), .at = Point { 0.865f, 0.26f }, .width = 0.24f, .tailAt = Point { 1, 0.3f } });
    co_await kuni(Say { .text = std::move(second), .at = Point { 0.84f, 0.74f }, .join = true, .width = 0.26f, .tailAt = Point { 0.865f, 0.26f } });
}

}   // namespace

Scene<> c7FourCouples(Ledger& L) {
    // after ch9 «Ночь» her hickey stays on him in her world, silent; his real neck is clean (flat_neck under the switch)
    const auto hickey = KN_WHY(L.moments.has(Moment::KUNI_LEFT_A_HICKEY_ON_PAPIKS_NECK));
    const auto marked = [&](const kn::Image& clean, const kn::Image& withHickey) -> const kn::Image& { return hickey ? withHickey : clean; };
    const auto& face = marked(img::invitation::papik_face_home, img::invitation::papik_face_home_hickey);
    const auto& faceWhat = marked(img::invitation::papik_face_home_what, img::invitation::papik_face_home_what_hickey);
    const auto& faceShout = marked(img::invitation::papik_face_home_shout_vein, img::invitation::papik_face_home_shout_vein_hickey);
    music("daily");
    page(Transition::FADE);   // time passes (w14: through the black)
    // one invitation, its date said in the caption and readable on the phone
    const auto invite = screens::invitation::phone("19:12", { { "Барсук", "го на тусич у нас в пятницу" }, {.text = "через две недели"}, {.text = "приходи отшельник" } });   // evening: at 14:12 the room was dark with the fire lit (reader review w10 e)
    sound("buzz");
    co_await sfx("бзз", Point { 0.825f, 0.075f });
    // co_await narrate("Четверг. Барсук пишет первым — редкость.", Point { 0.2f, 0.16f }, 0.3f);   // no «Дождь»: the living room is sunny on all three pages (full-w5-G p2, both readers)

    // the phone close, right, read first: the message itself
    // taller and closer: the screen fills the frame so the message reads (w23 e, author: the text was too small)
    panel({ .rect = { 0.5f, 0, 0.5f, 0.7f }, .bg = img::invitation::phone_hand_home, .focus = { 0.492f, 0.41f }, .zoom = 2.3f });
    screen(invite); screenCorners(Quad { { 0.433f, 0.2903f }, { 0.5346f, 0.2721f }, { 0.5614f, 0.5437f }, { 0.4631f, 0.5666f } });
    // co_await narrate("Тусич. Пятница, через две недели.", Point { 0.81f, 0.3f }, 0.32f);   // upper right over the wall, phone and fingers free (w36 e p34)   // on the empty bottom of the screen, under the message: at 0.84 it lay on his fingers, at 0.64 on the message (w34 e p34)   // on the empty bottom of the screen, under the message (w23 e)   // down-right of the phone: it cut the line ends of the message (w17 e)   // a column right of the phone, under its message: the strip lay over it (w13 e)   // on top: at the bottom it lay on his thought below

    panel({ .rect = { 0, 0, 0.5f, 0.7f }, .bg = face, .focus = { 0.7f, 0.4f } });   // his face left, the room right for his thought (FaceZoneTest)
    // no couples counted here: that they are four couples is the surprise at the door (Party.cpp), not in the invitation
    co_await papik(Say { .text = "снова выход из зоны комфорта.", .kind = BubbleKind::THOUGHT, .at = Point { 0.745f, 0.4f }, .width = 0.45f, .tailAt = Point { 0.45f, 0.4f } });

    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = face, .focus = { 0.5f, 0.45f } });
    // the line on his face, after the sum of his tries in the frame above
    // co_await papik(Say { .text = "В разговорный клуб уже ходил. Вынес оттуда только людей-мудаков.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.2f }, .width = 0.38f, .tailAt = Point { 0.5f, 0.43f } });
    co_await papik(Say { .text = "ну и чё. прыгнуть и ещё раз получить в ебало.", .at = Point { 0.19f, 0.7f }, .width = 0.34f, .tailAt = Point { 0.4f, 0.6625f } });   // lower than the thought: the tall English bubble started above it (layout pass 1)

    page();
    // her two lines, his «подслушивала» and her «радио» chain on a page of their own, the name and his scream on the next:
    // in one page the chain could not be glued in both languages and the scream lay on his face with no tail (w23 e)
    const auto naming = KN_WHY(L.name.playing());
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::invitation::kuni_door, .focus = { 0.5f, 0.3f } });   // her face in the frame: at 0.4 only her apron was (her lines had no one to come from)
    sound("bell_collar");
    // her first line from the door (the real Kuni, 2026-12-14): the jab on top, the rest of it under it in two breaths; then
    // he notices her. As the author laid this strip: the left ones are a chain of their own, tailed to her — chained to the
    // jab, the tail ran across her face
    co_await kuni(Say { .text = "Ну и?", .at = Point { 0.8f, 0.3f }, .tailAt = Point { 0.625f, 0.4125f } });
    co_await kuni(Say { .text = "Долго ты собираешься стоять", .at = Point { 0.175f, 0.32f }, .width = 0.28f, .tailAt = Point { 0.35f, 0.4875f } });
    co_await kuni(Say { .text = "и ментально дрочить на одну и ту же мысль?", .at = Point { 0.175f, 0.78f }, .join = true, .width = 0.28f,
                    .tailAt = Point { 0.175f, 0.32f } });

    const float rowH = naming ? 0.62f : 0.36f;
    panel({ .rect = { 0.625f, 0.38f, 0.375f, rowH }, .bg = face, .focus = { naming ? 0.45f : 0.3f, 0.4f } });   // his face right, his line by it (FaceZoneTest)
    co_await papik(Say { .text = "…ты подслушивала", .at = Point { 0.33f, 0.8367f }, .width = 0.55f, .tailAt = Point { 0.4875f, 0.65f } });   // in and narrower: the English strip crossed the gutter into her frame (w20 e)

    panel({ .rect = { 0, 0.38f, 0.55f, rowH }, .bg = img::invitation::kuni_door, .focus = { naming ? 0.45f : 0.6f, 0.35f }, .zoom = 1.3f });   // her face, her arms under it for the chain (w23 e)
    // the chain under her face, over her crossed arms: one cloud, glued in both languages (w23 e)
    co_await kuni(Say { .text = "ты вслух сказал. в пустом доме.", .at = naming ? Point { 0.975f, 0.325f } : Point { 0.76f, 0.35f }, .width = naming ? 0.46f : 0.36f, .tailAt = naming ? Point { 0.675f, 0.35f } : Point { 0.5f, 0.42f } });   // (w23 e)
    co_await kuni(Say { .text = "это не подслушивать. это радио, бля.", .at = naming ? Point { 0.275f, 0.8186f } : Point { 0.62f, 0.92f }, .join = true, .width = naming ? 0.42f : 0.38f, .noTail = !naming, .tailAt = naming ? AOptional<Point>(Point { 0.425f, 0.575f }) : std::nullopt });   // (w35 e: naming, the chain low right under her face, off it)

    // the question on her, his answer on his own face under it: the spiky shout on her close-up read as hers (wave w1
    // G#5, H#3). Her comeback opens the next page, over the hands she holds out
    const auto& door = img::invitation::kuni_door;

    // she talks him into it (the real Kuni, 2026-12-14): what is in the way is the crowd, and the last time it ended badly.
    // Nothing is named: he would not tell it (the owner cut the speaking club on purpose). His lines are short and plain.
    // The crops differ from the page before and from each other: one frame on three pages reads as stuck (RepeatedFrameTest)
    page();
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = door, .focus = { 0.5f, 0.27f }, .zoom = 1.4f });
    co_await kuni(Say { .text = "Или уже напиши ему, а то Барсук тебя в списке контактов", .at = Point { 0.8f, 0.3f }, .width = 0.34f,
                    .tailAt = Point { 0.675f, 0.486f } });   // the tail points: the same spots of her face as on the page before, in this crop
    co_await kuni(Say { .text = "раньше похоронит, чем ты решишься.", .at = Point { 0.16f, 0.62f }, .width = 0.3f, .tailAt = Point { 0.29f, 0.59f } });
    panel({ .rect = { 0.625f, 0.38f, 0.375f, 0.62f }, .bg = faceWhat, .focus = { 0.45f, 0.4f } });   // his face right, his line by it
    co_await papik(Say { .text = "там же куча народу.", .at = Point { 0.33f, 0.8367f }, .width = 0.55f, .tailAt = Point { 0.4875f, 0.65f } });
    panel({ .rect = { 0, 0.38f, 0.55f, 0.62f }, .bg = door, .focus = { 0.6f, 0.35f }, .zoom = 1.8f });   // her face, her arms under it for the chain
    co_await kuni(Say { .text = "Да чего ты боишься-то? Что они укусят?", .at = Point { 0.975f, 0.325f }, .width = 0.46f, .tailAt = Point { 0.675f, 0.35f } });
    co_await kuni(Say { .text = "Ну укусят — я тебе хоть заживлять буду)", .at = Point { 0.275f, 0.8186f }, .join = true, .width = 0.42f, .tailAt = Point { 0.425f, 0.575f } });

    // his real reason, said only now; she does not dig: he survived it once
    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = face, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "…в прошлый раз хреново кончилось.", .at = Point { 0.19f, 0.7f }, .width = 0.34f, .tailAt = Point { 0.4f, 0.6625f } });
    panel({ .rect = { 0, 0.3f, 1, 0.7f }, .bg = door, .focus = { 0.5f, 0.38f } });   // her to the crossed arms: the wall right of her head holds both lines
    co_await kuni(Say { .text = "Ты уже разок пережил, что как-то хреново кончилось.", .at = Point { 0.855f, 0.2f }, .width = 0.28f });
    co_await kuni(Say { .text = "Переживёшь и ещё раз.", .at = Point { 0.85f, 0.5f }, .join = true, .width = 0.26f, .tailAt = Point { 0.855f, 0.2f } });

    // her last word, then the pause and the question (the real Kuni, 2026-12-14): with the name game, a flirt, and the
    // pause is the distance between the name and the question
    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = door, .focus = { 0.5f, 0.25f } });
    co_await kuni(Say { .text = "Второй раз точно не будет так же — или я ничего не понимаю в вероятностях.", .at = Point { 0.78f, 0.2f }, .width = 0.34f,
                    .tailAt = Point { 0.625f, 0.45f } });
    AOptional<NameReaction> name;
    if (naming) {
        co_await kuni(Say { .text = fading(L) ? "■■■■." : "■■■■~", .at = Point { 0.17f, 0.25f }, .join = true, .width = 0.2f,   // no flirt when she fades
                        .tailAt = Point { 0.78f, 0.2f } });
        name = co_await choose<NameReaction>(L, {
            { .text = "«НЕ НАЗЫВАЙ МЕНЯ ТАК»", .pick = NameExplode {} },
            { .text = "«пишу, кошатина»", .pick = NamePlay {} },
            { .text = "(промолчать)", .pick = NameSilent {} },
        });
        const bool shout = std::holds_alternative<NameExplode>(*name);
        // his whole face, the scream beside it with a tail to his mouth: in a 0.19 strip it lay on his face (w23 e)
        panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = shout ? faceShout : faceWhat, .focus = { 0.56f, 0.42f }, .zoom = 1.2f });   // his face a step left: the burst on the right lay on his ear and cheek (w28 e p36)   // _what, not his plain face: that one stood on three pages running (w23 e)
        co_await match(*name,
                       [&](NameExplode) { return papik(Say { .text = "НЕ НАЗЫВАЙ МЕНЯ ТАК", .kind = BubbleKind::SHOUT, .at = Point { 0.86f, 0.6f }, .width = 0.27f, .tailAt = Point { 0.6f, 0.675f } }); },   // right of his face, the tail to his mouth (w23 e); lower and narrower, off the anger vein (w26 e)
                       [&](NamePlay) { return papik(Say { .text = "пишу, кошатина", .at = Point { 0.84f, 0.28f }, .tailAt = Point { 0.7f, 0.3875f } }); },
                       [&](NameSilent) { return narrate("Он молчит.", Point { 0.84f, 0.28f }); });
    } else {
        panel({ .rect = { 0, 0.74f, 1, 0.26f }, .bg = door, .focus = { 0.5f, 0.32f }, .zoom = 1.4f });
        co_await kuni("Ну?");
    }
    co_await kuni(Say { .text = "Так пиши?)", .at = Point { 0.18f, 0.78f }, .join = true, .width = 0.2f, .tailAt = Point { naming ? 0.17f : 0.78f, naming ? 0.25f : 0.2f } });

    page();
    music("jump");
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::invitation::palms, .focus = { 0.5f, 0.5f } });
    // her own palms, seen through her eyes: her tails go down to her, off the frame
    // her answer over the palms she holds out: herAnswer (two breaths)   // right of her right hand: on it it covered the fingertips (w34 e p38)   // layout pass 3: lower and a fixed width: the longer lines ran off the page top; the tail to the frame edge, not the page margin
    // her answer to how he took the name (the real Kuni, 2026-12-14); without the name game he only kept silent
    if (name && std::holds_alternative<NameExplode>(*name)) {
        co_await herAnswer("Фух, а то я уж думала, ты сломался.", "Живой, злой — норм.");
    } else if (name && std::holds_alternative<NamePlay>(*name)) {
        co_await herAnswer("О, даже огрызается.", "Ну раз шутишь — значит не страшно. Тогда нажимай)");
    } else {
        co_await herAnswer("Молчишь — значит согласен.", "Всё, я записала тебя, отмена не принимается)");
    }
    // co_await narrate("Ладони вверх. Пустые.", Point { 0.83f, 0.62f }, 0.24f);   // right of her wrist on the dresser, under her line: level with «подержи это» and on the wrist (w17 e)
    L.apply(beforeparty::invitation::KuniAskedToHoldHerEmptyHands {});
    co_await kuni(Say { .text = "подержи это", .at = Point { 0.17f, 0.84f }, .width = 0.225f, .tailAt = Point { 0.28f, 1 } });   // lower-left on the carpet (w17 e)

    // baffled, not his thinking face: that one stood on both pages before (Story.NoFrameIsStuckForThreePages)
    panel({ .rect = { 0.5f, 0.38f, 0.5f, 0.3f }, .bg = faceWhat, .focus = { 0.5f, 0.42f }, .zoom = 1.6f });
    co_await papik(Say { .text = "что?", .at = Point { 0.845f, 0.121f }, .tailAt = Point { 0.725f, 0.3125f } });

    panel({ .rect = { 0, 0.38f, 0.5f, 0.3f }, .bg = img::invitation::fingers_reach, .focus = { 0.5f, 0.5f } });
    // over the hands it names, the tail up to her palms in the row above: on his face, its tail ran off into this panel
    // and read as nobody's (full-w5-I2 p4)
    // its tail to her own arm coming in at the top right: up into the row above it met the tail of «подержи это» and the two
    // read as one balloon torn by «что?» (w27 e p38)
    co_await kuni(Say { .text = "это", .at = Point { 0.6f, 0.225f }, .tailAt = Point { 0.825f, 0.075f } });
    // ✋ he holds it (kn::interact): the player keeps his hand on hers, the fingers lace (fingers stays the frame)
    co_await interact(gesture::Hold { .zone = { 0.55f, 0.45f, 0.2f, 0.25f }, .seconds = 1.5f,
                                      .frames = { img::invitation::fingers_touch, img::invitation::fingers }, .sound = "heartbeat" },
                      "подержать её руку");

    // 💀 SELF_LOW: the same hands, done right and empty (wave w1 I#3). Her line on her collar with the bell, his thought
    // on his own face: both over the hands, 2/2 readers asked who says which (w3 I#3)
    const bool fades = fading(L);
    panel({ .rect = { 0.45f, 0.68f, 0.55f, 0.32f }, .bg = img::invitation::bell, .focus = { 0.5036f, 0.5f } });
    if (fades) {
        co_await narrate("Колокольчик молчит. Ладони ровные, тёплые. Как надо.", Point { 0.467f, 0.18f }, 0.62f);   // wider, so short: at 0.16 it ran off the panel top (layout pass 2)
    } else {
        sound("bell_collar");
        // the caption right of the bell, read first, her line lower on the left, the «динь» top left: the column top
        // right stood on the bell and on her balloon (w25 e)
        co_await narrate("Колокольчик звенит сам. Она дрожит. Чуть-чуть.", Point { 0.8f, 0.125f }, 0.36f);   // narrower, off the bell (w33 e p38)
        co_await sfx("динь", Point { 0.24f, 0.12f });
    }
    co_await kuni(Say { .text = fades ? "вот. держите." : "вот. держишь. значит, не один, дурашка.", .at = Point { 0.175f, 0.725f }, .width = 0.5f, .tailAt = Point { 0.3125f, 0.3375f } });   // narrower and left, off the bell: the English lay on it (w33 e p38)   // bottom left on the dress, the tail up her neck, off the bell (w25 e)
   // a short tail (layout pass 3: up off the frame it ran 43% of the panel)   // up to her mouth; below the tall «молчит» caption, read after it; narrower and in: it ran off the page right (layout pass 1); lower: at 0.38 it stood level with the caption and was read first (layout pass 2)

    panel({ .rect = { 0, 0.68f, 0.45f, 0.32f }, .bg = face, .focus = { 0.3f, 0.42f } });   // his face right, the thought left (FaceZoneTest); not the left-faced frame of the two pages before (Story.NoFrameIsStuckForThreePages)
    // 💀 he hears the «вы»: «вот. держите.» from her, who says «ты», read as a slip of the letterer (full-w6-I2 p4, both
    // readers); it is the first «господин» creeping in, and he notices it
    co_await papik(Say { .text = fades ? "…«держите». на «вы». как по инструкции." : "…она боится больше меня", .kind = BubbleKind::THOUGHT, .at = Point { 0.28f, 0.5f }, .width = 0.5f, .tailAt = Point { 0.6f, 0.45f } });   // inside his narrow frame: it stuck out past the left edge (layout pass 1)

    // the world switch is an event, not a cut (author 2026-12-09): one silent page. The dream tears off his hand with the
    // phone (the mansion on the right, read first; his real flat on the left), then the anchor: the IRL Papik in his
    // one-room flat with the phone she lives in now. Her rule of the screen is the next page
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = marked(img::invitation::switch_tear, img::invitation::switch_tear_hickey), .focus = { 0.5f, 0.5f }, .border = false, .ignoreValidationErrors = true });
    co_await beat();
    if (!hickey) {
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::invitation::flat_phone, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
        co_await beat();
    } else {
        // the dream half keeps her hickey, here the same neck is clean: a silent close-up, the reader compares
        panel({ .rect = { 0.4f, 0.5f, 0.6f, 0.5f }, .bg = img::invitation::flat_phone, .focus = { 0.68f, 0.5f }, .ignoreValidationErrors = true });
        co_await beat();
        panel({ .rect = { 0, 0.5f, 0.4f, 0.5f }, .bg = img::invitation::flat_neck, .focus = { 0.6f, 0.6f }, .ignoreValidationErrors = true });
        co_await beat();
    }

    // the rule of the world outside (docs/chapters/07-jump.md «Магия главы»): she is on the screen, only for him
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::invitation::phone_irl_kuni, .focus = { 0.51f, 0.45f } });
    co_await narrate("Пока экран горит, она тут. Во весь рост, как в доме.", Point { 0.8579f, 0.1566f });
    co_await kuni(Say { .text = "только пока горит. экраном вниз — и меня нет. так что не теряй.", .at = Point { 0.1824f, 0.2045f }, .tailAt = Point { 0.3875f, 0.3125f } });
    co_await papik(Say { .text = "а остальные?", .at = Point { 0.14f, 0.8f }, .width = 0.25f, .tailAt = Point { 0.12f, 1.05f } });   // he holds the phone: from below

    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::invitation::phone_irl_kuni, .focus = { 0.51f, 0.45f }, .zoom = 1.6f });
    co_await kuni(Say { .text = "остальные увидят человека с телефоном. я не в обиде.", .at = Point { 0.814f, 0.207f }, .tailAt = Point { 0.6206f, 0.2889f } });
    co_await kuni(Say { .text = "колокольчик услышишь. как уведомление.", .at = Point { 0.189f, 0.42f }, .tailAt = Point { 0.3715f, 0.3232f } });   // below her first line: higher on the left it read before it (layout pass 1)
    if (fading(L)) {
        // 💀 SELF_LOW: the cause, shown (w2 I: «сама угасла или он заглушил?»): her «нет» starts, he puts her away without
        // asking, because it is easier for him. Her line is the real Kuni's (asked 2026-11-13, her pick of three).
        // Her hurt face beside the phone going down, read first: the calm one under all three lines read as nothing
        // happening to her (full-w8-I2 p5)
        page();
        panel({ .rect = { 0.55f, 0, 0.45f, 0.5f }, .bg = img::invitation::phone_irl_kuni_hurt, .focus = { 0.5f, 0.42f }, .zoom = 1.8f });
        co_await kuni(Say { .text = "а можно я сама решу, когда мне—", .at = Point { 0.5f, 0.86f }, .width = 0.8f, .tailAt = Point { 0.5f, 0.6f } });
        panel({ .rect = { 0, 0, 0.55f, 0.5f }, .bg = img::invitation::phone_down, .focus = { 0.5f, 0.42f }, .zoom = 1.2f });
        co_await narrate("Телефон ложится экраном вниз. Не дослушав. Не спросив.", Point { 0.7f, 0.15f }, 0.55f);
        co_await sfx("тук", Point { 0.5f, 0.85f });   // the face-down beat heard (full-w6-I2)
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::invitation::papik_face, .focus = { 0.5f, 0.4f }, .zoom = 1.2f });   // IRL, as the call (ArtContinuity.OnePageStaysInOneWorld)
        co_await papik(Say { .text = "Потом договорит. Так спокойнее.", .kind = BubbleKind::THOUGHT, .at = Point { 0.833f, 0.167f }, .tailAt = Point { 0.6739f, 0.2672f } });
        co_await narrate("Потом она не договорила.", Point { 0.533f, 0.15f }, 0.3f);
    }
}

}   // namespace story

KN_SANDBOX(c7_four_couples) {
    story::Ledger L;
    co_await story::c7FourCouples(L);
}

// after ch9 «Ночь»: the hickey on dream Papik, the clean IRL neck under the switch
KN_SANDBOX(c7_four_couples_hickey) {
    story::Ledger L;
    L.apply(story::crisis::crisis::KuniLeftHickey {});
    co_await story::c7FourCouples(L);
}
