// A quiet morning: the rain stops, Kuni brings tea, and they take a moment together before the porch.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/06_finale/03_morning/Images.h"

using namespace kn;

namespace story {

Scene<> c8Quiet(Ledger& L, const beforeparty::invitation::Result& ch7) {
    // Her own look and the track for this scene mark that 🐾 is available: the numbers and Friday together (2026-12-13).
    const auto own = KN_WHY(finale_act::morning::showsHerOwnLook(L, ch7));
    if (own) L.apply(finale_act::morning::OwnLook {});
    music(own ? "swagger" : "morning");
    sound("rain_to_fans");
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::morning::m_dry_window, .focus = { 0.5f, 0.45f } });
    co_await narrate("Утро. Тихо.", Point { 0.88f, 0.1f }, 0.14f);   // a narrow column: one line across read as a strip (w23 e)
    co_await narrate("Дождя нет. Будто и не было никогда.", Point { 0.158f, 0.163f });   // not «мокрый»: a wet garden after «его нет» (wave w1 H#5)
    co_await papik(Say { .text = "Гул. Под полом. Как кулер.", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.78f }, .tailAt = Point { 0.2f, 0.95f } });   // the trail to the bed he wakes in: down it hung in the gutter (w20 e)   // he wakes in the bed, the camera   // left of «Дождя нет…»'s right edge: the passed zone (layout pass fx4)

    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::morning::m_tea_two_spoons, .focus = { 0.35f, 0.45f } });
    const auto night = KN_WHY(L.moments.has(Moment::KUNI_CAME_TO_PAPIKS_DOOR_AT_NIGHT));   // ch6 «Ночь»; the two unstirred spoons are hers since ch1 «Имя»
    co_await narrate(own ? "Не в форме. Чай на столе. Две ложки. Не размешано."
                         : night ? "Чай на столе. Две ложки. Не размешано. На второй подушке ещё тепло."
                                 : "Чай на столе. Две ложки. Не размешано.", Point { 0.825f, 0.05f }, 0.325f);
    // her two lines tailed to her at the window, his «ага.» from the doorway off the frame (wave w1 G#4, H#4: the tails
    // went into the empty kitchen); all three above the table: «он всегда шёл» lay on the cup and spoons (w4 new p22)
    co_await kuni(Say { .text = "дождь кончился", .at = Point { 0.517f, 0.217f }, .tailAt = Point { 0.62f, 0.32f } });
    co_await papik(Say { .text = "ага.", .at = Point { 0.233f, 0.417f }, .tailAt = Point { -0.05f, 0.6f } });   // right, over her line beside her (w16 e)
    co_await kuni(Say { .text = "он всегда шёл", .at = Point { 0.233f, 0.583f }, .tailAt = Point { 0.5f, 0.4875f } });   // next to her, a short tail: from the far left it ran across a third of the frame (w16 e)   // clearly under «ага.»: almost level with it, the right one was read first (layout pass 3)
    if (!own) co_return;

    // «В одно из утр Куня демонстрирует новый образ папику, спрашивает как тебе, ему нравится (выбор не даётся).»
    page();
    const auto& her = img::morning::conf_kitchen;
    // on the outfit it names, not on her face (BubbleCrowdTest FACE): the box over her shoulder
    panel({ .rect = { 0.65f, 0, 0.35f, 0.35f }, .bg = her, .focus = { 0.499f, 0.2291f }, .zoom = 3.2689f , .ignoreValidationErrors = true });
    // co_await narrate("Колокольчик на месте.", Point { 0.5f, 0.82f });
    // the skirt and the stockings it names, off her face (BubbleCrowdTest FACE)
    panel({ .rect = { 0.65f, 0.35f, 0.35f, 0.35f }, .bg = her, .focus = { 0.4853f, 0.6981f }, .zoom = 1.9f });
    panel({ .rect = { 0, 0, 0.65f, 0.7f }, .bg = her, .focus = { 0.5f, 0.42f } });
    fx(Fx::FOCUS);
    // co_await narrate("Она оборачивается.", Point { 0.83f, 0.12f });   // up on the herbs: level with her face it touched her cheek (w34 e p64)
    co_await kuni(Say { .text = "ну? как я тебе?", .at = Point { 0.17f, 0.3f }, .width = 0.28f, .tailAt = Point { 0.3748f, 0.24f } });   // in the empty kitchen left of her, off the outfit (w35 e p64); lower: in English it touched «She turns around.»
    co_await narrate("Этого нет в persona.md. Это она выбрала сама.", Point { 0.21f, 0.85f }, 0.28f);   // a narrow column at the left: its right edge passed «ну? как я тебе?» (layout pass fx4)
    // his answer on his own face, hers on hers: on her close-up «…мне нравится» lay on her torso (w4 new p23)
    panel({ .rect = { 0.5f, 0.7f, 0.5f, 0.3f }, .bg = img::invitation::papik_face_home, .focus = { 0.4028f, 0.3812f }, .zoom = 1.4f });
    co_await papik(Say { .text = "…мне нравится. очень.", .at = Point { 0.2f, 0.275f }, .width = 0.4f, .tailAt = Point { 0.45f, 0.55f } });   // left of his face, not on his cheek (FaceZoneTest)
    panel({ .rect = { 0, 0.7f, 0.5f, 0.3f }, .bg = her, .focus = { 0.4841f, 0.224f }, .zoom = 1.9319f });
    co_await kuni(Say { .text = "я знаю~", .at = Point { 0.2f, 0.9f }, .tailAt = Point { 0.35f, 0.7f } });
}

Scene<> c8HoldHands(const Ledger& L) {
    music("finale");   // its `choice` layer comes up with the buttons (askAboutAvatar, .musicLayers)
    page();
    panel({ .rect = { 0, 0, 1, 0.46f }, .bg = img::morning::papik_face_hall, .focus = { 0.57f, 0.4f }, .zoom = 1.9f });
    co_await papik(Say { .text = "можно твою руку?", .at = Point { 0.75f, 0.4f }, .width = 0.28f,
                         .tailAt = Point { 0.5875f, 0.5625f } });

    panel({ .rect = { 0, 0.46f, 1, 0.54f }, .bg = img::morning::m_hand_smile, .focus = { 0.5f, 0.4f },
            .zoom = 1.9f, .silent = true });
    co_await beat();

    page();
    panel({ .rect = { 0, 0, 1, 0.65f }, .bg = img::morning::m_palms, .focus = { 0.5f, 0.55f } });
    const bool own = L.moments.has(Moment::KUNI_SHOWED_HER_OWN_LOOK);
    // The real Kuni's lines for the two looks.
    co_await kuni(Say { .text = own ? "...Так и будешь стоять?" : "Держи. Чтоб не упал по дороге.",
                        .at = Point { 0.175f, 0.875f }, .width = 0.28f, .tailAt = Point { 0.1875f, 0.7f } });

    panel({ .rect = { 0, 0.65f, 1, 0.35f }, .bg = img::morning::papik_face_hall, .focus = { 0.57f, 0.48f }, .zoom = 1.95f });
    co_await papik(Say { .text = "постой так со мной ещё чуть-чуть.", .at = Point { 0.825f, 0.325f }, .width = 0.29f,
                         .tailAt = Point { 0.6f, 0.63f } });
}

namespace {

Scene<> quietPreview(bool ownLook, bool pink) {
    Ledger L;
    if (pink) L.apply(memory::cabinet::HairKeep {});
    beforeparty::invitation::Result ch7;
    if (ownLook) {
        L.bonds.papikBondToKuni = Thresholds::pawKuni;
        L.bonds.papikPerceivesKuniAsDaughter = Thresholds::pawDaughterMax;
        L.bonds.kunisCharacterDevelopment = Thresholds::pawSelf;
        ch7.friday = finale_act::friday::FridayWithKuni {};
    }
    co_await c8Quiet(L, ch7);
    co_await c8HoldHands(L);
}

}   // namespace

}   // namespace story

KN_SANDBOX(c8_quiet) { co_await story::quietPreview(true, false); }
KN_SANDBOX(c8_quiet_pink) { co_await story::quietPreview(false, true); }
KN_SANDBOX(c8_quiet_uniform) { co_await story::quietPreview(false, false); }
KN_SANDBOX(c8_quiet_own_pink) { co_await story::quietPreview(true, true); }
