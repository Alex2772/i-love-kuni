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
    co_await papik(Say { .text = "А с людьми — считайся. Ищи общий язык.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.72f }, .join = true, .width = 0.3f, .noTail = true });   // to the bottom of the first: into its middle the last circle sat on its text
    panel({ .rect = { 0, 0.34f, 1, 0.36f }, .bg = montage(img::gym::bench_pov), .focus = { 0.5f, 0.4f }, .tone = Tone::SEPIA });   // the gym, as he saw it from the bench (Gym.cpp)
    co_await yara(Say { .text = "отлично.", .at = Point { 0.8638f, 0.15f }, .tailAt = Point { 0.58f, 0.22f } });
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
    co_await barsuk(Say { .text = L.notes.has(Note::BARSUK_FRIDAYS) ? "ты это запомнил?! ебать." : "мне норм. и скучаю. одно другому не мешает.", .at = Point { 0.61f, 0.28f }, .width = 0.3f, .tailAt = Point { 0.4125f, 0.25f } });   // right of his face   // wider: in English the narrow column ran up into the frame above, over «like before» (reader review w10 e); off his face, over the window (FaceZoneTest after full-w8-G)
    KN_IF(L.notes.has(Note::BARSUK_FRIDAYS)) {
        co_await narrate("Барсук обнимает его. Одной рукой, с сигаретой на отлёте. Неловко. Крепко.", Point { 0.217f, 0.733f }, 0.4f);   // right of the cigarette   // right of the cigarette, not on it (full-w8-G p43)   // the note about Barsuk's Fridays pays off
    } else {
        co_await narrate("Барсук стряхивает пепел. Долго, тщательно, как будто это важно.", Point { 0.14f, 0.55f }, 0.24f);   // a column on the city left of the smoke: the wide box right of the cigarette was a strip over his arm and the rail (w28 e p84)   // right of the cigarette   // right of the cigarette, not on it (full-w8-G p43); a bit lower, off his taller English line (layout pass 3)
    }

    page();
    panel({ .rect = { 0, 0, 1, 0.48f }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.53f, 0.42f } });
    co_await papik(Say { .text = "я б тебя на сиськи не променял", .at = Point { 0.85f, 0.23f },
                         .width = 0.28f, .tailAt = Point { 0.71f, 0.32f } });
    co_await barsuk(Say { .text = "знаю.", .at = Point { 0.14f, 0.61f }, .tailAt = Point { 0.2125f, 0.5f } });

    panel({ .rect = { 0, 0.48f, 1, 0.52f }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.37f, 0.39f }, .zoom = 1.3f });
    co_await barsuk(Say { .text = "а я так не могу. у меня жена. Варя.", .at = Point { 0.66f, 0.21f },
                          .width = 0.33f, .tailAt = Point { 0.5f, 0.3625f } });

    page();
    // the peak of the talk, a close-up of each (the wide two-shot was on this page and the two before it:
    // Story.NoFrameIsStuckForThreePages): his words on his face right, the answer on his own frame left
    panel({ .rect = { 0.5f, 0, 0.5f, 0.52f }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.33f, 0.36f }, .zoom = 1.9f });
    co_await barsuk(Say { .text = "жена — это не значит, что ты всё.", .at = Point { 0.55f, 0.12f },
                          .width = 0.7f, .tailAt = Point { 0.45f, 0.36f } });
    co_await barsuk(Say { .text = "ну ты понял.", .at = Point { 0.23f, 0.8881f }, .join = true,
                          .width = 0.4f, .tailAt = Point { 0.2875f, 0.7625f } });
    panel({ .rect = { 0, 0, 0.5f, 0.52f }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.63f, 0.3f }, .zoom = 1.9f });
    co_await papik(Say { .text = "понял.", .at = Point { 0.3f, 0.62f }, .tailAt = Point { 0.4875f, 0.5125f } });

    panel({ .rect = { 0.5f, 0.52f, 0.5f, 0.48f }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.66f, 0.32f }, .zoom = 1.7f });
    co_await papik(Say { .text = "ты всё равно остаёшься моим лучшим другом", .at = Point { 0.3f, 0.78f },
                         .width = 0.55f, .tailAt = Point { 0.425f, 0.5125f } });
    panel({ .rect = { 0, 0.52f, 0.5f, 0.48f }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.3f, 0.42f }, .zoom = 1.7f, .silent = true });
    KN_IF(gymWithYara(L)) co_await itWorked();

    page();
    panel({ .rect = { 0, 0, 1, 0.48f }, .bg = img::friday::phone_balcony_wave, .focus = { 0.51f, 0.45f } });
    co_await narrate("Барсук на экран не смотрит.", Point { 0.2f, 0.5f });

    panel({ .rect = { 0, 0.48f, 1, 0.52f }, .bg = img::friday::balcony_barsuk_phone_irl, .focus = { 0.5f, 0.4f } });
    co_await barsuk(Say { .text = "она там, да?", .at = Point { 0.275f, 0.625f },
                          .width = 0.26f, .tailAt = Point { 0.2875f, 0.5125f } });
    co_await barsuk(Say { .text = "ты в экран смотришь, как дебил.", .at = Point { 0.2f, 0.8633f },
                          .join = true, .width = 0.33f, .target = "papik", .tailAt = Point { 0.3f, 0.575f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.48f }, .bg = img::friday::balcony_barsuk_phone_irl, .focus = { 0.33f, 0.34f }, .zoom = 1.45f });
    co_await barsuk(Say { .text = "ну она ж ненастоящая. ты понимаешь?", .at = Point { 0.67f, 0.25f },
                          .width = 0.35f, .tailAt = Point { 0.46f, 0.43f } });
    const auto answer = co_await choose<finale_act::friday::Balcony>(L, {
        { .text = "«понимаю, что её не обнять. думаешь, я не замечаю?»", .pick = finale_act::friday::BalconyHonest {} },
        { .text = "«знаю…»", .pick = finale_act::friday::BalconyShrug {} },
    });
    const bool honest = std::holds_alternative<finale_act::friday::BalconyHonest>(answer);
    panel({ .rect = { 0, 0.48f, 1, 0.52f }, .bg = img::friday::balcony_papik_irl, .focus = { 0.55f, 0.35f }, .zoom = 1.2f });
    if (honest) {
        // the turn shown as his own (wave w1 G#10): Barsuk's word against the pinky all night. Not «ей не нужно тело»:
        // her missing body stays his pain (TASK_game_ending_refactor.md «Ветка Куни»)
        co_await papik(Say { .text = "«Ненастоящая». А палец у её ладони весь вечер держу.", .kind = BubbleKind::THOUGHT, .at = Point { 0.22f, 0.18f }, .width = 0.31f, .tailAt = Point { 0.45f, 0.2f } });   // inside the frame top
        co_await papik(Say { .text = "понимаю, что её не обнять. думаешь, я не замечаю?", .at = Point { 0.24f, 0.635f }, .width = 0.32f,   // a column: the strip (w13 e)
                             .tailAt = Point { 0.5f, 0.5f } });   // under the thought on his hoodie: it covered his mouth (reader review w10 e)
        // co_await narrate("Барсук молчит.", Point { 0.36f, 0.91f });
    } else {
        co_await papik(Say { .text = "знаю…", .at = Point { 0.3f, 0.35f }, .tailAt = Point { 0.45f, 0.4375f } });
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
    panel({ .rect = halves ? Rect { 0.5f, 0, 0.5f, h } : honest ? Rect { 0, 0, 1, 0.5f } : Rect { 0, 0, 1, h }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.3f, 0.4f }, .zoom = 1.5f });
    auto both = [&] {
        if (split) panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.5f, 0.35f }, .zoom = 1.35f });
        if (halves) panel({ .rect = { 0, 0, 0.5f, h }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.66f, 0.32f }, .zoom = 1.7f });
    };
    if (honest) {
        // worry, not cruelty (TASK_game_ending_refactor.md «Ветка Куни»): what he is afraid of, said; then his answer, and
        // her whisper on a frame of the phone, read last. No «она нормальная», no «я за тебя рад»: Barsuk is not converted,
        // he says hello to her himself in the room (Party.cpp)
        co_await barsuk(Say { .text = "я не хочу, чтоб ты опять дома один заперся.", .at = Point { 0.2f, 0.2f }, .width = 0.32f, .tailAt = Point { 0.42f, 0.3f } });
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::friday::balcony_barsuk_irl_onecig, .focus = { 0.75f, 0.3f }, .zoom = 1.7f });   // on him: his face whole
        co_await papik(Say { .text = "я сейчас тут. с тобой. и с ней.", .at = Point { 0.625f, 0.25f }, .width = 0.25f, .tailAt = Point { 0.4875f, 0.4125f } });
        // her paw at the glass again, closer: she heard it (the real Kuni's lines, kuni_lines B1)
        page();
        panel({ .rect = { 0, 0, 1, 1 }, .bg = img::friday::phone_balcony_wave, .focus = { 0.51f, 0.5f } });
        co_await kuni(Say { .text = "он не сказал «несмотря на».", .kind = BubbleKind::WHISPER, .at = Point { 0.8f, 0.2099f }, .width = 0.225f, .tailAt = Point { 0.6f, 0.3f } });
        co_await kuni(Say { .text = "он сказал «и с ней».", .kind = BubbleKind::WHISPER, .at = Point { 0.7875f, 0.3622f }, .join = true, .width = 0.2f, .tailAt = Point { 0.8f, 0.2f } });
        co_await kuni(Say { .text = "я запомнила.", .kind = BubbleKind::WHISPER, .at = Point { 0.2f, 0.8f }, .join = true, .width = 0.2f, .tailAt = Point { 0.275f, 0.7125f } });
    } else {
        co_await barsuk(halves
            ? Say { .text = "ну. она тебя хотя бы кормит.", .at = Point { 0.75f, 0.14f }, .width = 0.4f, .tailAt = Point { 0.5f, 0.4f } }
            : Say { .text = "ну. она тебя хотя бы кормит.", .at = Point { 0.225f, 0.325f }, .tailAt = Point { 0.4f, 0.5f } });
        both();
        co_await papik(halves
            ? Say { .text = "Хотя бы", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.8f }, .tailAt = Point { 0.52f, 0.45f } }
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
