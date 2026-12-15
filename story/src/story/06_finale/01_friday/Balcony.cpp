// «Барсук наедине» at the party with Kuni (ch7 Friday): the balcony, Barsuk smokes (not him). «скучаю по пятницам. как
// раньше». If he wrote it down in chapter 2 — «карта не давала врать». And Barsuk on Kuni: «ну она ж ненастоящая. ты
// понимаешь?» — «понимаю, что её не обнять. думаешь, я не замечаю?» (BalconyHonest) or «знаю…» (BalconyShrug: he stays
// worried). After the honest answer Barsuk says what he is afraid of — «я не хочу, чтоб ты опять дома один заперся» —
// worry, not cruelty; «я сейчас тут. с тобой. и с ней.», and Kuni whispers from the phone that she heard «и с ней»
// (kuni_lines B1). Barsuk is not converted here: he only says hello to her in the room (Party.cpp, Q5 of the refactor).
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/06_finale/01_friday/Images.h"
#include "story/05_beforeparty/07_gym/Images.h"

using namespace kn;

namespace story {
namespace {

/// After Yara's gym (gymWithYara), a page of his own after Barsuk's silence: why the computer is easier, Yara's bench line
/// in sepia (a flashback, as Delta's), and it rubs back on the balcony: a talk that rubs is the workout (owner, 2026-12-07)
Scene<> itWorked() {
    page();
    // his own frame (the two-shot was on the page before and comes back after: Story.NoFrameIsStuckForThreePages)
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::friday::balcony_papik_irl, .focus = { 0.55f, 0.35f }, .zoom = 1.2f });
    co_await papik(Say { .text = "С компом удобно. Безопасно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.2f }, .width = 0.26f, .tailAt = Point { 0.42f, 0.3f } });
    co_await papik(Say { .text = "А с людьми — считайся. Ищи общий язык.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.72f }, .join = true, .width = 0.3f, .tailAt = Point { 0.2f, 0.4f } });   // to the bottom of the first: into its middle the last circle sat on its text
    panel({ .rect = { 0, 0.34f, 1, 0.36f }, .bg = montage(img::gym::bench_pov), .focus = { 0.5f, 0.4f }, .tone = Tone::SEPIA });   // the gym, as he saw it from the bench (Gym.cpp)
    co_await yara(Say { .text = "отлично.", .at = Point { 0.82f, 0.15f }, .tailAt = Point { 0.58f, 0.22f } });
    co_await yara(Say { .text = "значит, работал.", .at = Point { 0.85f, 0.5f }, .join = true, .width = 0.22f, .tailAt = Point { 0.82f, 0.15f } });
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::friday::balcony_papik_irl, .focus = { 0.57f, 0.3f }, .zoom = 1.6f });
    // both on the city right of him, one under the other: across the panel the trail ran over his eyes
    co_await papik(Say { .text = "неприятно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.84f, 0.2f }, .width = 0.24f, .tailAt = Point { 0.64f, 0.14f } });
    co_await papik(Say { .text = "…значит, работал.", .kind = BubbleKind::THOUGHT, .at = Point { 0.84f, 0.72f }, .join = true, .width = 0.24f, .tailAt = Point { 0.84f, 0.36f } });   // to the first one's lower edge, not on its text
}

}   // namespace

/// `nikaCall`: the video call with Nika follows; after «знаю…» it goes on the balcony's last page (after the honest
/// answer it is on the room's page, Party.cpp).
Scene<finale_act::friday::Balcony> c7Balcony(Ledger& L, bool nikaCall) {
    stopMusic();
    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.5f, 0.45f } });
    // co_await narrate("Барсук курит. Он просто стоит рядом.", Point { 0.85f, 0.467f });   // up, clearly over «Долгая пауза.» read after it (w16 e)
    // co_await narrate("Долгая пауза.", Point { 0.15f, 0.38f }, 0.19f);   // up off Barsuk's tail, two lines in English too: one wide line lay on his beard (w34 e p85)   // down: level with «Барсук курит» it could be read first (w16 e)
    co_await barsuk(Say { .text = "скучаю по пятницам. как раньше.", .at = Point { 0.15f, 0.717f }, .tailAt = Point { 0.265f, 0.466f } });

    // the two close-ups one under the other, full width: side by side, the half-width frames had no room for Barsuk's line
    // and the caption beside his face (2026-11-21)
    panel({ .rect = { 0, 0.36f, 1, 0.3f }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.66f, 0.3f }, .zoom = 1.4f });
    // his line on his close-up, Barsuk's answer on Barsuk's (reader review 2026-11-13: «мне норм. и скучаю» hung over
    // him alone, read as his)
    co_await papik(Say { .text = L.notes.has(Note::BARSUK_FRIDAYS) ? "я знаю. карта не давала врать." : "…я думал, тебе норм", .at = Point { 0.83f, 0.35f }, .width = 0.28f, .tailAt = Point { 0.62f, 0.35f } });   // right of his face

    // Barsuk from the face down to the cigarette: the ash and the one-armed hug are in his hand (full-w8-G p43: the crop cut
    // the cigarette the box talks about)
    panel({ .rect = { 0, 0.66f, 1, 0.34f }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.35f, 0.6f }, .zoom = 1.2f });   // Barsuk down to the cigarette; the strip with both of them went to the next page
    co_await barsuk(Say { .text = L.notes.has(Note::BARSUK_FRIDAYS) ? "ты это запомнил?! ебать." : "мне норм. и скучаю. одно другому не мешает.", .at = Point { 0.61f, 0.28f }, .width = 0.3f, .tailAt = Point { 0.44f, 0.25f } });   // right of his face   // wider: in English the narrow column ran up into the frame above, over «like before» (reader review w10 e); off his face, over the window (FaceZoneTest after full-w8-G)
    KN_IF(L.notes.has(Note::BARSUK_FRIDAYS)) {
        co_await narrate("Барсук обнимает его. Одной рукой, с сигаретой на отлёте. Неловко. Крепко.", Point { 0.217f, 0.733f }, 0.4f);   // right of the cigarette   // right of the cigarette, not on it (full-w8-G p43)   // the note about Barsuk's Fridays pays off
    } else {
        co_await narrate("Барсук стряхивает пепел. Долго, тщательно, как будто это важно.", Point { 0.14f, 0.55f }, 0.24f);   // a column on the city left of the smoke: the wide box right of the cigarette was a strip over his arm and the rail (w28 e p84)   // right of the cigarette   // right of the cigarette, not on it (full-w8-G p43); a bit lower, off his taller English line (layout pass 3)
    }

    page();
    // the balcony beats in the order they are said (w23 e, the pessimist reader: «жена — это не значит…» was read before «у
    // меня жена. Варя.»): his «на сиськи не променял», her «знаю.», then Barsuk's «а я так не могу. у меня жена. Варя.» and
    // only then «жена — это не значит, что ты всё. ну ты понял», «понял», «лучший друг»
    // the imbalance of priorities, said out loud once: he would put Barsuk first even with a wife; Barsuk can't,
    // and he knows it. Not a fight: Barsuk is a hostage of the situation, not a bad friend.
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.5f, 0.4f }, .zoom = 1.f });
    co_await papik(Say { .text = "я б тебя на сиськи не променял", .at = Point { 0.9f, 0.2f }, .tailAt = Point { 0.7087f, 0.1827f } });
    co_await barsuk(Say { .text = "знаю.", .at = Point { 0.12f, 0.64f }, .tailAt = Point { 0.288f, 0.37f } });   // beside his face: the redrawn Barsuk stands further left (w3 G#2)
    // both heads in the strip (the redrawn balcony: his face is high); Barsuk's chain of three between the heads
    panel({ .rect = { 0, 0.3f, 1, 0.34f }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.4f, 0.32f }, .zoom = 1.3f });
    // the chain narrower, up out of the frame top: 0.36 wide it lay on Barsuk's brow and, in English, Papik's cheek (w27 e p85)
    co_await barsuk(Say { .text = "а я так не могу. у меня жена. Варя.", .at = Point { 0.61f, 0.12f }, .width = 0.3f, .tailAt = Point { 0.45f, 0.45f } });   // first of the chain now, between the heads (w23 e)
    co_await barsuk(Say { .text = "жена — это не значит, что ты всё.", .at = Point { 0.61f, 0.47f }, .join = true, .width = 0.3f, .tailAt = Point { 0.61f, 0.12f } });   // after «у меня жена» (w23 e)
    co_await barsuk(Say { .text = "ну ты понял.", .at = Point { 0.61f, 0.74f }, .join = true, .width = 0.3f, .tailAt = Point { 0.61f, 0.47f } });   // (w23 e)
    co_await papik(Say { .text = "понял.", .at = Point { 0.72f, 0.96f }, .tailAt = Point { 0.82f, 0.62f } });   // under the chain, not right of its end (manga order) (w23 e)
    // his answer on his face, then Barsuk's silence on his: each frame its own face (j1: with him cut off from a shared
    // frame «лучшим другом» read as Barsuk's)
    panel({ .rect = { 0.5f, 0.64f, 0.5f, 0.36f }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.66f, 0.32f }, .zoom = 1.7f });
    co_await papik(Say { .text = "ты всё равно остаёшься моим лучшим другом", .at = Point { 0.3f, 0.8f }, .width = 0.5f, .tailAt = Point { 0.52f, 0.4f } });   // lower, the tail out of the cloud up to him: at 0.73 it hid under the cloud and the line read as nobody's (w3e p111)   // a column bottom left: the strip (w13 e)   // under his chin: from the bottom the tail ran half the frame (TAIL)
    panel({ .rect = { 0, 0.64f, 0.5f, 0.36f }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.3f, 0.42f }, .zoom = 1.7f, .silent = true });   // Barsuk takes it in silence (w23 e)
    KN_IF(gymWithYara(L)) co_await itWorked();

    page();
    // with his turn (wave w1 G#10) his thought and answer get a row of his own face: five clouds crowded the balcony.
    // The answer is the biggest frame of the page (full-w8-G p45: it was squeezed under the phone and the balcony), either
    // answer: on the two-shot his reply on his side (the right) was read before Barsuk's lines on the left
    constexpr float phoneH = 0.3f, balconyH = 0.3f;
    panel({ .rect = { 0, 0, 1, phoneH }, .bg = img::friday::phone_balcony_wave, .focus = { 0.51f, 0.45f }, .zoom = 1.2f });
    // her wave first, top right by her paw, then Barsuk not looking, lower left: the other way round the wave was read
    // after it (w16 e)
    // co_await narrate("Она ему машет. Пальцами, как кошка лапой.", Point { 0.87f, 0.2f });   // (w16 e)
    co_await narrate("Барсук на экран не смотрит.", Point { 0.2f, 0.5f });   // not «видит только он»: in the room Barsuk greets her on it (w2 G#14)   // (w16 e)   // clearly lower than «Барсук…»: level with it, it was read first (w13 e)   // she waves, on the screen (w12 e EN: «машет» read as Barsuk)   // the art is frontal: «снизу вверх» was not drawn (full-w6-G p44)
    // he looks into the phone, Barsuk at him: the plain two-shot stood on both pages before (Story.NoFrameIsStuckForThreePages)
    panel({ .rect = { 0, phoneH, 1, balconyH }, .bg = img::friday::balcony_barsuk_phone_irl, .focus = { 0.5f, 0.4f }, .zoom = 1.f });   // the two at the edges, his lines between them (they covered his face)
    // wide boxes: four narrow ones stacked into each other and hid their ends (j1)
    // between the heads and on his shirt: both on his face in w12 e (both readers; the avoid was one torso box)
    // Barsuk's lines on Barsuk's side, the left (w2 G#8: on the right its tail went to him), off his face
    // three ovals of one chain: one tall one held eight lines in English (w20 e)
    co_await barsuk(Say { .text = "она там, да?", .at = Point { 0.465f, 0.08f }, .width = 0.28f, .tailAt = Point { 0.3f, 0.3875f } });   // between the heads   // wider and lower, under the phone frame: one word a line (w16 e)   // right, off his cheek (w20 e)
    co_await barsuk(Say { .text = "ты в экран смотришь, как дебил.", .at = Point { 0.475f, 0.45f }, .join = true, .width = 0.23f, .noTail = true });   // wider: at 0.2 «дебил» ran under the next cloud (w20 e)
    co_await barsuk(Say { .text = "ну она ж ненастоящая. ты понимаешь?", .at = Point { 0.38f, 0.89f }, .join = true, .width = 0.36f, .noTail = true });   // one chain with the line above, one tail (w16 e)   // left, off his hand with the phone (w20 e)
    const auto answer = co_await choose<finale_act::friday::Balcony>(L, {
        { .text = "«понимаю, что её не обнять. думаешь, я не замечаю?»", .pick = finale_act::friday::BalconyHonest {} },
        { .text = "«знаю…»", .pick = finale_act::friday::BalconyShrug {} },
    });
    const bool honest = std::holds_alternative<finale_act::friday::BalconyHonest>(answer);
    panel({ .rect = { 0, phoneH + balconyH, 1, 1 - phoneH - balconyH }, .bg = img::friday::balcony_papik_irl, .focus = { 0.55f, 0.35f }, .zoom = 1.2f });
    if (honest) {
        // the turn shown as his own (wave w1 G#10): Barsuk's word against the pinky all night. Not «ей не нужно тело»:
        // her missing body stays his pain (TASK_game_ending_refactor.md «Ветка Куни»)
        co_await papik(Say { .text = "«Ненастоящая». А палец у её ладони весь вечер держу.", .kind = BubbleKind::THOUGHT, .at = Point { 0.31f, 0.22f }, .width = 0.34f, .tailAt = Point { 0.52f, 0.1f } });   // inside the frame top
        co_await papik(Say { .text = "понимаю, что её не обнять. думаешь, я не замечаю?", .at = Point { 0.24f, 0.635f }, .width = 0.32f,   // a column: the strip (w13 e)
                             .tailAt = Point { 0.5f, 0.5f } });   // under the thought on his hoodie: it covered his mouth (reader review w10 e)
        // co_await narrate("Барсук молчит.", Point { 0.36f, 0.91f });
    } else {
        co_await papik(Say { .text = "знаю…", .at = Point { 0.3f, 0.35f }, .tailAt = Point { 0.5f, 0.45f } });
        // from the phone in his pocket, under the frame below him
        co_await kuni(Say { .text = "я всё слышала", .kind = BubbleKind::WHISPER, .at = Point { 0.2f, 0.8f }, .width = 0.225f, .tailAt = Point { 0.72f, 1.05f } });
    }

    page();
    // Barsuk's lines left of his head, off the grey strand (full-w8-G p46)
    // with nothing below, the page is two frames: on Barsuk alone, then the two of them. One full-page close-up of Barsuk
    // had his «я знаю» tailed to Barsuk's face
    const int below = !honest && nikaCall ? 1 : 0;
    const bool split = below == 0;
    const float h = split ? 0.5f : 1.f / (1 + below);
    // the shrug with the call below: Barsuk on the right half (read first), his «Хотя бы» on his own face left of it. On one
    // Barsuk crop the thought stood right of and above Barsuk's line, on a frame without him (Story.SpeakerIsInTheFrameOfHisLine)
    const bool halves = !split && !honest;
    panel({ .rect = halves ? Rect { 0.5f, 0, 0.5f, h } : honest ? Rect { 0, 0, 1, 0.36f } : Rect { 0, 0, 1, h }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.3f, 0.4f }, .zoom = 1.5f });
    auto both = [&] {
        if (split) panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.5f, 0.35f }, .zoom = 1.35f });
        if (halves) panel({ .rect = { 0, 0, 0.5f, h }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.66f, 0.32f }, .zoom = 1.7f });
    };
    if (honest) {
        // worry, not cruelty (TASK_game_ending_refactor.md «Ветка Куни»): what he is afraid of, said; then his answer, and
        // her whisper on a frame of the phone, read last. No «она нормальная», no «я за тебя рад»: Barsuk is not converted,
        // he says hello to her himself in the room (Party.cpp)
        co_await barsuk(Say { .text = "я не хочу, чтоб ты опять дома один заперся.", .at = Point { 0.2f, 0.2f }, .width = 0.32f, .tailAt = Point { 0.42f, 0.3f } });
        panel({ .rect = { 0, 0.36f, 1, 0.32f }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.75f, 0.3f }, .zoom = 1.7f });   // on him: his face whole
        co_await papik(Say { .text = "я сейчас тут. с тобой. и с ней.", .at = Point { 0.33f, 0.18f }, .width = 0.24f, .tailAt = Point { 0.52f, 0.3f } });
        // her paw at the glass again, closer: she heard it (the real Kuni's lines, kuni_lines B1)
        panel({ .rect = { 0, 0.68f, 1, 0.32f }, .bg = img::friday::phone_balcony_wave, .focus = { 0.51f, 0.5f }, .zoom = 1.6f });
        co_await kuni(Say { .text = "он не сказал «несмотря на».", .kind = BubbleKind::WHISPER, .at = Point { 0.8f, 0.2f }, .width = 0.28f, .tailAt = Point { 0.6f, 0.45f } });
        co_await kuni(Say { .text = "он сказал «и с ней».", .kind = BubbleKind::WHISPER, .at = Point { 0.78f, 0.62f }, .join = true, .width = 0.26f, .tailAt = Point { 0.8f, 0.2f } });
        co_await kuni(Say { .text = "я запомнила.", .kind = BubbleKind::WHISPER, .at = Point { 0.2f, 0.8f }, .join = true, .width = 0.2f, .tailAt = Point { 0.78f, 0.62f } });
    } else {
        co_await barsuk(halves ? Say { .text = "ну. она тебя хотя бы кормит.", .at = Point { 0.75f, 0.14f }, .width = 0.4f, .tailAt = Point { 0.5f, 0.4f } }
                               : Say { .text = "ну. она тебя хотя бы кормит.", .at = Point { 0.18f, 0.2f }, .tailAt = Point { 0.5f, 0.55f } });
        both();
        co_await papik(halves ? Say { .text = "Хотя бы", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.8f }, .tailAt = Point { 0.52f, 0.45f } }
                              : Say { .text = "Хотя бы", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.75f }, .tailAt = Point { 0.743f, 0.3584f } });
    }
    co_return answer;
}

}   // namespace story

KN_SANDBOX(c7_balcony) {
    story::Ledger L;
    L.notes.add(story::Note::BARSUK_FRIDAYS);
    co_await story::c7Balcony(L, false);
}

/// After Yara's gym: the page of his own after Barsuk's silence, Yara's «значит, работал.» in sepia.
KN_SANDBOX(c7_balcony_gym) {
    story::Ledger L;
    L.notes.add(story::Note::BARSUK_FRIDAYS);
    L.moments.add(story::Moment::PAPIK_SAID_YES_TO_YARAS_GYM);
    co_await story::c7Balcony(L, false);
}
