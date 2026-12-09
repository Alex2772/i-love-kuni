// 7.1 «Четыре пары и он»: Barsuk's invitation (for the Friday a week ahead, the only party: Friday.cpp; nobody asks «с кем» yet), «вероятность положительного исхода — 0%», «в этот раз ты прыгаешь не
// один», «подержи это» (only hands on camera), the phone rule: she is seen only while the screen is on. The ■■■■ of
// the chapter is here.
#include "Parts.h"
#include "Screens.h"
#include "story/05_beforeparty/01_invitation/Images.h"

using namespace kn;

namespace story {

Scene<> c7FourCouples(Ledger& L) {
    // after ch9 «Ночь» her hickey stays on him in her world, silent; his real neck is clean (flat_neck under the switch)
    const auto hickey = KN_WHY(L.moments.has(Moment::KUNI_LEFT_A_HICKEY_ON_PAPIKS_NECK));
    const auto marked = [&](const kn::Image& clean, const kn::Image& withHickey) -> const kn::Image& { return hickey ? withHickey : clean; };
    const auto& face = marked(img::invitation::papik_face_home, img::invitation::papik_face_home_hickey);
    const auto& faceWhat = marked(img::invitation::papik_face_home_what, img::invitation::papik_face_home_what_hickey);
    const auto& faceShout = marked(img::invitation::papik_face_home_shout_vein, img::invitation::papik_face_home_shout_vein_hickey);
    music("daily");
    page(Transition::FADE);   // time passes (w14: through the black)
    // one invitation, its date said in the caption and readable on the phone: the speaking club of this Saturday under it
    // read as the same event (w3 G#7, H#5, I#1: 6/6 readers); the club is his past now, in his thought
    const auto invite = screens7::phone("19:12", { { "Барсук", "го на тусич у нас в пятницу" }, {.text = "через две недели"}, {.text = "приходи отшельник" } });   // evening: at 14:12 the room was dark with the fire lit (reader review w10 e)
    sound("buzz");
    co_await sfx("бзз", Point { 0.825f, 0.075f });
    // co_await narrate("Четверг. Барсук пишет первым — редкость.", Point { 0.2f, 0.16f }, 0.3f);   // no «Дождь»: the living room is sunny on all three pages (full-w5-G p2, both readers)

    // the phone close, right, read first: the message itself
    // taller and closer: the screen fills the frame so the message reads (w23 e, author: the text was too small)
    panel({ .rect = { 0.5f, 0, 0.5f, 0.7f }, .bg = img::invitation::phone_hand_home, .focus = { 0.492f, 0.41f }, .zoom = 2.3f });
    screen(invite); screenArea({ 0.4356f, 0.2916f, 0.1128f, 0.3166f });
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
    // «это он и есть» answers his «прыгнуть ещё раз»: on top, then the rest below it (j1: read alone, it hung)
    co_await kuni(Say { .text = "ну да. «прыгнуть ещё раз». это он и есть.", .at = Point { 0.8f, 0.3f }, .tailAt = Point { 0.625f, 0.4125f } });
    co_await kuni(Say { .text = "но в этот раз ты прыгаешь не один", .at = Point { 0.175f, 0.575f }, .tailAt = Point { 0.35f, 0.4875f } });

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
    AOptional<NameReaction> name;
    if (naming) {
        page();
        panel({ .rect = { 0, 0, 1, 0.42f }, .bg = door, .focus = { 0.5f, 0.25f } });
        co_await kuni(Say { .text = fading(L) ? "ну так что, ■■■■. прыгаем?" : "ну так что, ■■■■~ прыгаем?", .at = Point { 0.8f, 0.4f }, .tailAt = Point { 0.625f, 0.5125f } });   // no flirt when she fades
        name = co_await choose<NameReaction>(L, {
            { .text = "«НЕ НАЗЫВАЙ МЕНЯ ТАК»", .pick = NameExplode {} },
            { .text = "«прыгаем, кошатина»", .pick = NamePlay {} },
            { .text = "(промолчать)", .pick = NameSilent {} },
        });
        const bool shout = std::holds_alternative<NameExplode>(*name);
        // his whole face, the scream beside it with a tail to his mouth: in a 0.19 strip it lay on his face (w23 e)
        panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = shout ? faceShout : faceWhat, .focus = { 0.56f, 0.42f }, .zoom = 1.2f });   // his face a step left: the burst on the right lay on his ear and cheek (w28 e p36)   // _what, not his plain face: that one stood on three pages running (w23 e)
        co_await match(*name,
                       [&](NameExplode) { return papik(Say { .text = "НЕ НАЗЫВАЙ МЕНЯ ТАК", .kind = BubbleKind::SHOUT, .at = Point { 0.86f, 0.6f }, .width = 0.27f, .tailAt = Point { 0.6f, 0.675f } }); },   // right of his face, the tail to his mouth (w23 e); lower and narrower, off the anger vein (w26 e)
                       [&](NamePlay) { return papik(Say { .text = "прыгаем, кошатина", .at = Point { 0.84f, 0.28f }, .tailAt = Point { 0.7f, 0.3875f } }); },
                       [&](NameSilent) { return narrate("Он молчит.", Point { 0.84f, 0.28f }); });
    } else {
        panel({ .rect = { 0, 0.74f, 1, 0.26f }, .bg = door, .focus = { 0.5f, 0.32f }, .zoom = 1.4f });
        co_await kuni("ну так что. прыгаем?");
    }

    page();
    music("jump");
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::invitation::palms, .focus = { 0.5f, 0.5f } });
    // her own palms, seen through her eyes: her tails go down to her, off the frame
    const auto herHands = [&](AString text) { return kuni(Say { .text = std::move(text), .at = Point { 0.865f, 0.25f }, .width = 0.24f, .tailAt = Point { 1, 0.3f } }); };   // right of her right hand: on it it covered the fingertips (w34 e p38)   // layout pass 3: lower and a fixed width: the longer lines ran off the page top; the tail to the frame edge, not the page margin
    if (name) {
        co_await match(*name,
                       [&](NameExplode) { return herHands("о. живой. значит, прыгнет."); },
                       [&](NamePlay) { return herHands("кошатина прыгает выше тебя, учти"); },
                       [&](NameSilent) { return herHands("…даже не бесишься. совсем плохо дело."); });
    }
    // co_await narrate("Ладони вверх. Пустые.", Point { 0.83f, 0.62f }, 0.24f);   // right of her wrist on the dresser, under her line: level with «подержи это» and on the wrist (w17 e)
    L.apply(ch7::KuniAskedToHoldHerEmptyHands {});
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
    L.apply(story::ch6::KuniLeftHickey {});
    co_await story::c7FourCouples(L);
}
