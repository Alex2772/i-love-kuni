// 4.6 «Ухабы» 🔥: the way back, Irina drives. Kuni falls onto his lap on a pothole. ⭐ Ch4Lap (отступить / подразнить /
// остаться; «остаться» is blocked at daughter ≥ 6).
#include "story/02_world/01_wedding/Scenes.h"
#include "story/01_meeting/03_list/Common.h"
#include "story/02_world/02_workshop/Images.h"

using namespace kn;

namespace story {

namespace {

/// The answer page: the back seat, then the rear-view mirror (Irina sees everything) or a close-up of the lap.
void seat() { panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::workshop::car_lap, .focus = { 0.5743f, 0.6845f }, .zoom = 1.5847f, .ignoreValidationErrors = true }); }   // his lines over her: checked by the author (2026-11-30)
void mirror() { panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::workshop::mirror_brow, .focus = { 0.5f, 0.5f } }); }
void lapCloseUp() { panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::workshop::car_lap, .focus = { 0.48f, 0.45f }, .zoom = 1.6f }); }   // his head stays in: his lines are here too

Scene<> back() {
    // still on his lap, then sitting up beside him (the lap frame under «сажает обратно» showed her lying on him, reader
    // review w1-C), then the beat itself: her face, sulking with gloom lines (w8 leftovers: three equal strips and no
    // face for how it lands), beside Irina's mirror (right first, manga order)
    panel({ .rect = { 0, 0, 1, 0.28f }, .bg = img::workshop::car_lap, .focus = { 0.5f, 0.42f }, .zoom = 1.2f });   // his face and her head both in the low strip
    co_await papik(Say { .text = "Давай. Сядь нормально.", .at = Point { 0.8f, 0.42f }, .width = 0.2f, .tailAt = Point { 0.52f, 0.2f } });   // a column, not a strip (w20 c, two readers)
    panel({ .rect = { 0, 0.28f, 1, 0.36f }, .bg = img::workshop::car_back, .focus = { 0.6f, 0.45f }, .zoom = 1.2f });
    panel({ .rect = { 0.45f, 0.64f, 0.55f, 0.36f }, .bg = img::workshop::car_back_gloom, .focus = { 0.8f, 0.32f }, .zoom = 2.4f });
    co_await beat();   // a click to look at her face: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)
    // the brow comes down, disappointed: drawn, no narration («В зеркале бровь Ирины опускается. Разочарованно.» is cut)
    panel({ .rect = { 0, 0.64f, 0.45f, 0.36f }, .bg = img::workshop::mirror_brow_down, .focus = { 0.55f, 0.4f }, .zoom = 1.4f, .ignoreValidationErrors = true });
}

Scene<> tease() {
    seat();
    co_await papik(Say { .text = "Тяжёлая", .at = Point { 0.75f, 0.08f }, .tailAt = Point { 0.575f, 0.1f } });
    co_await kuni(Say { .text = "ты сам тяжёлый", .at = Point { 0.2f, 0.85f }, .tailAt = Point { 0.375f, 0.725f } });   // to her face on his lap, under his hand
    lapCloseUp();
    co_await papik(Say { .text = "Я сижу", .at = Point { 0.82f, 0.1f }, .tailAt = Point { 0.65f, 0.125f } });
    co_await kuni(Say { .text = "ну и сиди~", .at = Point { 0.2f, 0.875f }, .tailAt = Point { 0.3875f, 0.875f } });   // low by her face: from the top the tail ended by his
}

Scene<> stay() {
    seat();
    co_await narrate("Его рука ложится ей на волосы. Он сам не заметил, как.", Point { 0.8436f, 0.1725f });
    soundLoop("kuni_nya", "kuni_purr_loop");
    mirror();
    co_await narrate("Ирина молча включает музыку погромче. Делает вид, что ничего не видит.", Point { 0.8491f, 0.7746f });
}

Scene<> tooMuch() {
    seat();
    co_await papik(Say { .text = "…иди спать, киса", .at = Point { 0.77f, 0.11f }, .tailAt = Point { 0.52f, 0.1f } });
    co_await kuni(Say { .text = "ладно.", .kind = BubbleKind::WHISPER, .at = Point { 0.8f, 0.8f }, .tailAt = Point { 0.58f, 0.6f } });   // low by her face on his lap
    mirror();
    co_await narrate("В зеркале заднего вида Ирина прищуривается.");
}

}   // namespace

Scene<world::workshop::Lap> ch4Bumps(Ledger& L) {
    music("car");
    page(Transition::FADE);   // time passes (w15: обратно, после кружка)
    // the rects are literals in each branch (no `purr ? a : b`): the editor hardcodes only literals
    const auto purr = KN_WHY(L.moments.has(Moment::KUNI_PURRED_ON_PAPIKS_LAP));
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::workshop::car_lap, .focus = { 0.5f, 0.5f } });
    // co_await narrate("Обратно. Ирина гонит по просёлку.", Point { 0.87f, 0.28f }, 0.22f);   // a column, not a strip (w20 c reader)
    // the pothole, then her soft landing on his lap: one hard «БАМ» for a head on knees read too rough (reader wave w8-C)
    co_await sfx("трях!", Point { 0.814f, 0.1677f });   // over the window: the car jolts
    co_await sfx("плюх", Point { 0.475f, 0.825f });   // by her, on his lap
    // co_await narrate("Ухаб. Куня у него на коленях. Как у камина в первый вечер. И не встаёт.", Point { 0.14f, 0.68f }, 0.26f);

    // the dialogue first (right), Irina's brow after it (left): the other way round the reaction was read before what it
    // reacts to (reader wave w7-C, both readers)
    // no sound here: a second «БАМ» under «тсс. я сплю.» read as a second pothole mid-talk (reader wave w8-C, both readers)
    // Irina's brow (left) has no narration: «В зеркале заднего вида Ирина поднимает бровь.» is cut
    if (purr) {
        panel({ .rect = { 0.5f, 0.42f, 0.5f, 0.33f }, .bg = img::workshop::car_lap, .focus = { 0.47f, 0.42f }, .zoom = 1.6f });
        // her tails go down to her head on his lap, not to his head (reader waves w2-C, w3-C, п. 3); his line beside his head
        co_await kuni(Say { .text = "я сплю", .at = Point { 0.8f, 0.175f }, .width = 0.4f, .tailAt = Point { 0.63f, 0.72f } });   // lower, by his arm over her: from the top corner the tail ran through his face down to her (layout pass 2)
        co_await papik(Say { .text = "Ты не спишь", .at = Point { 0.275f, 0.525f }, .width = 0.36f, .tailAt = Point { 0.4125f, 0.3375f } });   // clearly under her line, left of his face; wider: «СПИ-ШЬ» broke (layout pass 2)
        co_await kuni(Say { .text = "тсс. я сплю.", .kind = BubbleKind::WHISPER, .at = Point { 0.075f, 0.8f }, .width = 0.3f, .tailAt = Point { 0.55f, 0.85f } });
        panel({ .rect = { 0, 0.42f, 0.5f, 0.33f }, .bg = img::workshop::mirror_brow, .focus = { 0.5f, 0.5f } });
        panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = img::workshop::car_lap, .focus = { 0.3944f, 0.6358f }, .zoom = 1.6f, .ignoreValidationErrors = true });
        soundLoop("kuni_nya", "kuni_purr_loop");
        // co_await narrate("Она мурчит. Тихо, под шум мотора. Слышит только он. И Ирина.", Point { 0.16f, 0.6f }, 0.28f);   // wider, so shorter: the English column ran off the page bottom (layout pass 1)
    } else {
        // without the purr there is no bottom strip: the middle row takes the rest of the page
        panel({ .rect = { 0.5f, 0.42f, 0.5f, 0.58f }, .bg = img::workshop::car_lap, .focus = { 0.47f, 0.42f }, .zoom = 1.1f });
        // her tail at her head low in the frame, not his (w2-C)
        // his line up by his head, hers down by her head on his lap (w3-C: at the top both her tails went to his head)
        co_await papik(Say { .text = "Ты не спишь", .at = Point { 0.683f, 0.067f }, .tailAt = Point { 0.44f, 0.22f } });
        co_await kuni(Say { .text = "я сплю", .at = Point { 0.84f, 0.87f }, .width = 0.3f, .tailAt = Point { 0.619f, 0.8144f } });   // clearly higher and right: level with the whisper the order was a guess (w20 c, letterer and reader)
        co_await kuni(Say { .text = "тсс. я сплю.", .kind = BubbleKind::WHISPER, .at = Point { 0.22f, 0.93f }, .width = 0.42f, .tailAt = Point { 0.5169f, 0.8063f } });   // a clear gap from «я сплю»: a hair apart they read as one broken balloon (w16 c)   // half a bubble lower than «я сплю» (w20 c)
        panel({ .rect = { 0, 0.42f, 0.5f, 0.58f }, .bg = img::workshop::mirror_brow, .focus = { 0.5f, 0.5f } });
    }

    const auto blocked = KN_WHY(L.bonds.papikPerceivesKuniAsDaughter >= Thresholds::stayBlockedDaughter);
    auto lap = co_await pick<world::workshop::Lap>(L, {
        { .text = "Отступить", .pick = world::workshop::LapBack {} },
        { .text = "Подразнить", .pick = world::workshop::LapTease {} },
        { .text = "Остаться", .pick = world::workshop::LapStay {}, .visible = !blocked, .crossedOut = true },   // blocked: struck through (docs/MECHANICS.md §2)
    });
    page();
    co_await match(lap,
                   [&](world::workshop::LapBack) { return blocked ? tooMuch() : back(); },
                   [](world::workshop::LapTease) { return tease(); },
                   [](world::workshop::LapStay) { return stay(); });
    co_return lap;
}

}   // namespace story

KN_SANDBOX(ch4_bumps) {
    story::Ledger L;
    co_await story::ch4Bumps(L);
}

KN_SANDBOX(ch4_bumps_blocked) {
    story::Ledger L;
    L.bonds.papikPerceivesKuniAsDaughter = 7;
    co_await story::ch4Bumps(L);
}

KN_SANDBOX(ch4_bumps_purr) {   // she purred in chapter 1: the dialogue row, Irina's brow beside it, the purr strip below
    story::Ledger L;
    L.moments.add(story::Moment::KUNI_PURRED_ON_PAPIKS_LAP);
    co_await story::ch4Bumps(L);
}
