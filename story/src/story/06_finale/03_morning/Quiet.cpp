// 8.1 «Тихо», 8.2 «03:47». First time in the game: no rain. The hum under the floor like a cooler. Kuni in the kitchen,
// the tea with two spoons, not stirred. The cat on the clock in the hall: the pendulum stands at 03:47 until he decides
// «ты есть» (his line, not a question); then 03:48 — he doesn't notice — and 03:49.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/06_finale/03_morning/Images.h"

using namespace kn;

namespace story {

Scene<> c8Quiet(Ledger& L, const beforeparty::invitation::Result& ch7) {
    // her own look (QA.md #6), the latest morning of her world, so that it costs the fewest pictures: it changes her
    // pictures and the chapter's music from here on (events/KuniLook.cpp). Only on the road to 🐾 — the numbers and the
    // Friday he took her to — so that it is the marker that he is doing everything right (the author, 2026-12-13)
    const auto own = KN_WHY(finale_act::morning::showsHerOwnLook(L, ch7));
    if (own) L.apply(finale_act::morning::OwnLook {});
    music("morning");
    sound("rain_to_fans");
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::morning::m_dry_window, .focus = { 0.5f, 0.45f } });
    co_await narrate("Утро. Тихо.", Point { 0.88f, 0.1f }, 0.14f);   // a narrow column: one line across read as a strip (w23 e)
    co_await narrate("Дождя нет. Будто и не было никогда.", Point { 0.158f, 0.163f });   // not «мокрый»: a wet garden after «его нет» (wave w1 H#5)
    co_await papik(Say { .text = "Гул. Под полом. Как кулер.", .kind = BubbleKind::THOUGHT, .at = Point { 0.225f, 0.75f }, .tailAt = Point { 0.33f, 0.68f } });   // the trail to the bed he wakes in: down it hung in the gutter (w20 e)   // he wakes in the bed, the camera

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
    co_await narrate("Этого нет в persona.md. Это она выбрала сама.", Point { 0.225f, 0.8848f });
    // his answer on his own face, hers on hers: on her close-up «…мне нравится» lay on her torso (w4 new p23)
    panel({ .rect = { 0.5f, 0.7f, 0.5f, 0.3f }, .bg = img::invitation::papik_face_home, .focus = { 0.4028f, 0.3812f }, .zoom = 1.4f });
    co_await papik(Say { .text = "…мне нравится. очень.", .at = Point { 0.2f, 0.275f }, .width = 0.4f, .tailAt = Point { 0.45f, 0.55f } });   // left of his face, not on his cheek (FaceZoneTest)
    panel({ .rect = { 0, 0.7f, 0.5f, 0.3f }, .bg = her, .focus = { 0.4841f, 0.224f }, .zoom = 1.9319f });
    co_await kuni(Say { .text = "я знаю~", .at = Point { 0.2f, 0.9f }, .tailAt = Point { 0.3263f, 0.6637f } });
}

Scene<> c8Clock(const Ledger& L) {
    page();
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::morning::m_clock_cat, .focus = { 0.5f, 0.24f } });   // the cat on top in the frame (wave s)
    // co_await narrate("Стрелки стоят.", Point { 0.8f, 0.22f }, 0.2f);   // no «Как всегда»: his line under it says that (w23 e, the pessimist reader)
    co_await papik(Say { .text = "они же всегда стоят", .at = Point { 0.22f, 0.65f }, .tailAt = Point { -0.05f, 0.75f } });   // the tail off his left edge, as «что решу?»: down it ran into her frame (w16 e)   // he looks up at the clock, the camera
    // her lines on her face: on the clock panel «они стоят, пока ты не решишь» had nobody to come from (h3). The
    // question in one panel, his look and the answer in a closer one: five clouds on one face were a pile (BubbleCrowdTest)
    const auto& face = img::morning::m_serious_hall;   // the hall behind her, not the porch gate (wave w1 G#3)
    panel({ .rect = { 0, 0.38f, 1, 0.3f }, .bg = face, .focus = { 0.5f, 0.4f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "они стоят, пока ты не решишь", .at = Point { 0.84f, 0.22f }, .width = 0.26f,   // lower: the English bubble stuck out over the panel top (layout pass 1)
                         .tailAt = Point { 0.5f, 0.5f } });
    co_await papik(Say { .text = "что решу?", .at = Point { 0.22f, 0.24f }, .tailAt = Point { -0.05f, 0.24f } });   // above the wall clock: it lay on the stopped hands (w17 e)
    // under his question, not beside it: «она молчит» was read before «что решу?» (wave s, nika 01)
    co_await narrate("Она молчит. Смотрит.", Point { 0.19f, 0.82f }, 0.3f);   // under «что решу?», left of her face (full-w10 check)
    // «ты есть» on his own face in the hall: on her close-up with the tail off the bottom, both readers asked whose line it was
    // and what it meant (full-w5-G p25)
    panel({ .rect = { 0, 0.68f, 1, 0.32f }, .bg = img::morning::papik_face_hall, .focus = { 0.5f, 0.38f }, .zoom = 1.3f });
    co_await narrate("Он смотрит не на часы, а на неё. Без подъёбов.", Point { 0.82f, 0.2f }, 0.3f);
    co_await papik(Say { .text = "ты есть", .at = Point { 0.2f, 0.6f }, .tailAt = Point { 0.3352f, 0.6594f } });

    page();
    // the right panel is read first: the still pendulum and the hand that trembles, then the left one where it has swung
    // (n_baby, n_jump_nika: «Маятник качнулся» on the still pendulum, before the hand — the build-up read backwards)
    // the two clocks above, her «пошли» on her own face in a row under them: at the seam of the two tall panels with a tail
    // off the edge nobody could say whose it was (full-w5-G p26)
    // the clock to the left of the frame, the caption over the stairs right of the cat, out of the frame top: on the rod it
    // covered the pendulum it talks about (w25 e); higher than its twin on the left, so read first
    panel({ .rect = { 0.5f, 0, 0.5f, 0.74f }, .bg = img::morning::m_clock_cat, .focus = { 0.6f, 0.36f } , .ignoreValidationErrors = true });
    // the cause first (wave s, three readers: «стрелка дрогнула» read before «маятник качнулся»): the swing on the still
    // clock that starts it, then the hand on the clock that goes
    // the right one draws the pendulum still: the first «тик» there, the swing on the left where it is drawn swung (w3 G#10:
    // «Маятник качнулся» stood on the pendulum hanging still)
    // co_await narrate("Маятник ещё висит. Тихо.", Point { 0.77f, 0.07f }, 0.42f);   // up and narrower: the longer twin on the left, read after it, stood higher (w16 e)   // wide and low on the rod, off the dial (full-w7-G p26)   // column like its twin «Маятник качнулся» (w13 e)
    // the first «тик» on the left, where the pendulum has swung: on the still one it said the opposite of «Тихо» (w4 new p25)
    // the swing drawn, with its arc: m_clock_0349 hung its pendulum exactly as the «ещё висит» one beside it (full-w7-H p30,
    // both readers); the hand trembles at 3:47, the time Final.cpp reads off the dial
    // a little left, so the wall by the case takes the caption: on the case it covered the swung pendulum (w25 e)
    panel({ .rect = { 0, 0, 0.5f, 0.74f }, .bg = img::morning::m_clock_swing, .focus = { 0.43f, 0.36f } });   // the clock further right: the caption column lay on the dial edge at 9–10, on the minute hand it names (w32 e p66)
    sound("clock_start");
    co_await sfx("тик", Point { 0.79f, 0.16f });   // right of the cat: on the left it lay on him (w20 e)
   // in: at 0.22 it ran off the page left (layout pass 2); beside the cat, off the caption under the dial
    sound("clock_tick");
    co_await sfx("так", Point { 0.66f, 0.95f });   // by the pendulum at the end of its arc
    co_await narrate("Маятник качнулся. Минутная стрелка дрогнула. Он не заметил.", Point { 0.155f, 0.36f }, 0.3f);   // a column on the wall left of the dial, lower than its twin; low by the case it stood on the swung pendulum or the hand (w25 e)   // down (w16 e)   // a column on the clock case: the full-width row (w13 e)   // a wide row on the pendulum rod: under the dial it covered the hand it talks about (w2 H#12, full-w7-G p26)
    // her «пошли» on her face, read first; his thought on his own face beside it (full-w8-G p26: on her close-up with the
    // trail off the frame it read as hers)
    panel({ .rect = { 0.5f, 0.74f, 0.5f, 0.26f }, .bg = face, .focus = { 0.5f, 0.45f }, .zoom = 1.5f });
    co_await kuni(Say { .text = "пошли", .at = Point { 0.8f, 0.3f }, .tailAt = Point { 0.6384f, 0.502f } });
    panel({ .rect = { 0, 0.74f, 0.5f, 0.26f }, .bg = img::morning::papik_face_hall, .focus = { 0.6446f, 0.4268f }, .zoom = 1.2f });   // his face up the frame, the cloud under his chin (full-w11 e: it lay on his mouth)
    co_await papik(Say { .text = "Не «пойдём». «Пошли». Про часы, что ли.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.55f }, .width = 0.45f, .tailAt = Point { 0.4125f, 0.5625f } });   // on the stairs right of him: under his chin it still lay on his mouth; the clock on the left stays in sight   // up: the cloud was cut by the page bottom (layout pass 1)
}

}   // namespace story

/// Her own look: every number of 🐾 and the Friday he took her to (events/Ch7.h showsHerOwnLook).
KN_SANDBOX(c8_quiet) {
    story::Ledger L;
    L.bonds.papikBondToKuni = story::Thresholds::pawKuni;
    L.bonds.papikPerceivesKuniAsDaughter = story::Thresholds::pawDaughterMax;
    L.bonds.kunisCharacterDevelopment = story::Thresholds::pawSelf;
    story::beforeparty::invitation::Result ch7 { .friday = story::finale_act::friday::FridayWithKuni {} };
    co_await story::c8Quiet(L, ch7);
    co_await story::c8Clock(L);
}
