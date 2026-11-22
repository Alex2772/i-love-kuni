// «Барсук наедине» at the 🐾 party (was 7.3; the party is only in the epilogues now): the balcony, Barsuk smokes (not him).
// «скучаю по пятницам. как раньше». If he wrote it down in chapter 2 — «карта не давала врать». And Barsuk on Kuni: «ну она
// ж ненастоящая. ты понимаешь?» — by kuni: «ей не нужно тело, чтобы я её любил» / «знаю…»; then «она
// нормальная» (accepts) or «она тебя хотя бы кормит».
#include "Parts.h"
#include "story/images/Ch7.h"

using namespace kn;

namespace story {

/// `below` panels follow on the last page (the room, the call with Nika): the balcony takes the rest of it.
Scene<> epBalcony(const Ledger& L, bool accepts, int below) {
    stopMusic();
    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::ch7::balcony_barsuk_irl_onecig, .focus = { 0.5f, 0.45f } });
    co_await narrate("Барсук курит. Он просто стоит рядом.", Point { 0.85f, 0.4f });   // up, clearly over «Долгая пауза.» read after it (w16 e)
    co_await narrate("Долгая пауза.", Point { 0.1f, 0.47f });   // down: level with «Барсук курит» it could be read first (w16 e)
    co_await barsuk(Say { .text = "скучаю по пятницам. как раньше.", .at = Point { 0.15f, 0.717f }, .tailAt = Point { 0.309f, 0.37f } });

    // the two close-ups one under the other, full width: side by side, the half-width frames had no room for Barsuk's line
    // and the caption beside his face (2026-11-21)
    panel({ .rect = { 0, 0.36f, 1, 0.3f }, .bg = img::ch7::balcony_barsuk_irl_onecig, .focus = { 0.66f, 0.3f }, .zoom = 1.4f });
    // his line on his close-up, Barsuk's answer on Barsuk's (reader review 2026-11-13: «мне норм. и скучаю» hung over
    // him alone, read as his)
    co_await papik(Say { .text = L.notes.has(Note::BARSUK_FRIDAYS) ? "я знаю. карта не давала врать." : "…я думал, тебе норм", .at = Point { 0.83f, 0.35f }, .width = 0.28f, .tailAt = Point { 0.62f, 0.35f } });   // right of his face

    // Barsuk from the face down to the cigarette: the ash and the one-armed hug are in his hand (full-w8-G p43: the crop cut
    // the cigarette the box talks about)
    panel({ .rect = { 0, 0.66f, 1, 0.34f }, .bg = img::ch7::balcony_barsuk_irl_onecig, .focus = { 0.35f, 0.6f }, .zoom = 1.2f });   // Barsuk down to the cigarette; the strip with both of them went to the next page
    co_await barsuk(Say { .text = L.notes.has(Note::BARSUK_FRIDAYS) ? "ты это запомнил?! ебать." : "мне норм. и скучаю. одно другому не мешает.", .at = Point { 0.61f, 0.28f }, .width = 0.3f, .tailAt = Point { 0.44f, 0.25f } });   // right of his face   // wider: in English the narrow column ran up into the frame above, over «like before» (reader review w10 e); off his face, over the window (FaceZoneTest after full-w8-G)
    if (L.notes.has(Note::BARSUK_FRIDAYS)) {
        co_await narrate("Барсук обнимает его. Одной рукой, с сигаретой на отлёте. Неловко. Крепко.", Point { 0.64f, 0.76f }, 0.4f);   // right of the cigarette   // right of the cigarette, not on it (full-w8-G p43)   // the note about Barsuk's Fridays pays off
    } else {
        co_await narrate("Барсук стряхивает пепел. Долго, тщательно, как будто это важно.", Point { 0.64f, 0.76f }, 0.4f);   // right of the cigarette   // right of the cigarette, not on it (full-w8-G p43); a bit lower, off his taller English line (layout pass 3)
    }

    page();
    panel({ .rect = { 0, 0, 1, 0.28f }, .bg = img::ch7::balcony_barsuk_irl_onecig, .focus = { 0.4f, 0.32f }, .zoom = 1.3f });   // both heads in the strip (the redrawn balcony: his face is high)
    co_await barsuk(Say { .text = "жена — это не значит, что ты всё.", .at = Point { 0.6f, 0.28f }, .width = 0.34f, .tailAt = Point { 0.43f, 0.5f } });   // over the gap between the heads, off his face on the right   // between the two heads: above his head it lay on his eyes (FaceZoneTest)   // above his head, not on it   // a chain of two: in English the seven-line oval was cut by the page top (w16 e)
    co_await barsuk(Say { .text = "ну ты понял.", .at = Point { 0.63f, 0.57f }, .join = true, .width = 0.3f, .noTail = true });   // (w16 e)   // up onto the first oval: in Russian a gap drew two outlines (w17 e)
    co_await papik(Say { .text = "понял.", .at = Point { 0.74f, 0.91f }, .tailAt = Point { 0.84f, 0.56f } });   // the tail right, away from the chain's end: the two met in one point (w20 e)
   // under Barsuk's line: above it, it was read first (passed zone)   // lower right, off the chain's end (w16 e)

    // the imbalance of priorities, said out loud once: he would put Barsuk first even with a wife; Barsuk can't,
    // and he knows it. Not a fight: Barsuk is a hostage of the situation, not a bad friend.
    panel({ .rect = { 0, 0.28f, 1, 0.34f }, .bg = img::ch7::balcony_barsuk_irl_onecig, .focus = { 0.5f, 0.4f }, .zoom = 1.f });
    co_await papik(Say { .text = "я б тебя на сиськи не променял", .at = Point { 0.9f, 0.2f }, .tailAt = Point { 0.679f, 0.18f } });
    co_await barsuk(Say { .text = "знаю.", .at = Point { 0.12f, 0.64f }, .tailAt = Point { 0.288f, 0.37f } });   // beside his face: the redrawn Barsuk stands further left (w3 G#2)
    // the two answers on the two faces, Barsuk's read first on the right (full-w8-G p43–46, both readers: four pages of the
    // same two-shot). Each line tailed into its own face: with him cut off from a shared frame «лучшим другом» read as
    // Barsuk's (j1)
    panel({ .rect = { 0.5f, 0.62f, 0.5f, 0.38f }, .bg = img::ch7::balcony_barsuk_irl_onecig, .focus = { 0.3f, 0.42f }, .zoom = 1.7f });
    co_await barsuk(Say { .text = "а я так не могу. у меня жена. Варя.", .at = Point { 0.64f, 0.1f }, .width = 0.6f, .tailAt = Point { 0.56f, 0.3f } });   // narrower, three lines over his head: the strip across the frame (w13 e)
    panel({ .rect = { 0, 0.62f, 0.5f, 0.38f }, .bg = img::ch7::balcony_barsuk_irl_onecig, .focus = { 0.66f, 0.32f }, .zoom = 1.7f });
    co_await papik(Say { .text = "ты всё равно остаёшься моим лучшим другом", .at = Point { 0.32f, 0.73f }, .width = 0.55f, .tailAt = Point { 0.45f, 0.47f } });   // a column bottom left: the strip (w13 e)   // under his chin: from the bottom the tail ran half the frame (TAIL)

    page();
    // with his turn (wave w1 G#10) his thought and answer get a row of his own face: five clouds crowded the balcony
    const bool bold = L.bonds.papikBondToKuni >= Thresholds::pawBoldKuni;
    // the confession is the biggest frame of the page (full-w8-G p45: it was squeezed under the phone and the balcony)
    // «знаю…» and her whisper get a frame of his own below either way: on the two-shot his reply on his side (the right)
    // was read before Barsuk's lines on the left
    const float phoneH = bold ? 0.3f : 0.4f, balconyH = bold ? 0.3f : 0.35f;
    panel({ .rect = { 0, 0, 1, phoneH }, .bg = look(L, img::ch7::phone_balcony_wave, img::ch7::phone_balcony_wave_pink, img::ch7::phone_balcony_wave_conf, img::ch7::phone_balcony_wave_conf_pink), .focus = { 0.51f, 0.45f }, .zoom = 1.2f });
    // her wave first, top right by her paw, then Barsuk not looking, lower left: the other way round the wave was read
    // after it (w16 e)
    co_await narrate("Она ему машет. Пальцами, как кошка лапой.", Point { 0.87f, 0.2f });   // (w16 e)
    co_await narrate("Барсук на экран не смотрит.", Point { 0.2f, 0.5f });   // not «видит только он»: in the room Barsuk greets her on it (w2 G#14)   // (w16 e)   // clearly lower than «Барсук…»: level with it, it was read first (w13 e)   // she waves, on the screen (w12 e EN: «машет» read as Barsuk)   // the art is frontal: «снизу вверх» was not drawn (full-w6-G p44)
    // he looks into the phone, Barsuk at him: the plain two-shot stood on both pages before (Story.NoFrameIsStuckForThreePages)
    panel({ .rect = { 0, phoneH, 1, balconyH }, .bg = img::ch7::balcony_barsuk_phone_irl, .focus = { 0.5f, 0.4f }, .zoom = bold ? 1.f : 1.3f });   // the two at the edges, his lines between them (they covered his face)
    // wide boxes: four narrow ones stacked into each other and hid their ends (j1)
    // between the heads and on his shirt: both on his face in w12 e (both readers; the avoid was one torso box)
    // Barsuk's lines on Barsuk's side, the left (w2 G#8: on the right its tail went to him), off his face
    // three ovals of one chain: one tall one held eight lines in English (w20 e)
    co_await barsuk(Say { .text = "она там, да?", .at = Point { 0.465f, 0.08f }, .width = 0.28f, .tailAt = Point { 0.3f, 0.3875f } });   // between the heads   // wider and lower, under the phone frame: one word a line (w16 e)   // right, off his cheek (w20 e)
    co_await barsuk(Say { .text = "ты в экран смотришь, как дебил.", .at = Point { 0.475f, 0.45f }, .join = true, .width = 0.23f, .noTail = true });   // wider: at 0.2 «дебил» ran under the next cloud (w20 e)
    co_await barsuk(Say { .text = "ну она ж ненастоящая. ты понимаешь?", .at = Point { 0.38f, 0.89f }, .join = true, .width = 0.36f, .noTail = true });   // one chain with the line above, one tail (w16 e)   // left, off his hand with the phone (w20 e)
    if (bold) {
        // the turn shown as his own (wave w1 G#10): Barsuk's word against the pinky all night. Not «утром сам ей сказал:
        // жаль, не настоящая»: that line is gone from the morning (QA w7 #14)
        panel({ .rect = { 0, phoneH + balconyH, 1, 1 - phoneH - balconyH }, .bg = img::ch7::balcony_papik_irl, .focus = { 0.55f, 0.35f }, .zoom = 1.2f });
        co_await papik(Say { .text = "«Ненастоящая». А палец у её ладони весь вечер держу.", .kind = BubbleKind::THOUGHT, .at = Point { 0.325f, 0.25f }, .width = 0.34f, .tailAt = Point { 0.56f, 0.286f } });   // inside the frame top
        co_await papik(Say { .text = "ей не нужно тело, чтобы я её любил.", .at = Point { 0.24f, 0.635f }, .width = 0.32f,   // a column: the strip (w13 e)
                             .tailAt = Point { 0.5f, 0.5f } });   // under the thought on his hoodie: it covered his mouth (reader review w10 e)
        co_await narrate("Барсук молчит.", Point { 0.36f, 0.91f });
    } else {
        panel({ .rect = { 0, phoneH + balconyH, 1, 1 - phoneH - balconyH }, .bg = img::ch7::balcony_papik_irl, .focus = { 0.55f, 0.35f }, .zoom = 1.2f });
        co_await papik(Say { .text = "знаю…", .at = Point { 0.3f, 0.35f }, .tailAt = Point { 0.5f, 0.45f } });
        // from the phone in his pocket, under the frame below him
        co_await kuni(Say { .text = "я всё слышала", .kind = BubbleKind::WHISPER, .at = Point { 0.2f, 0.8f }, .width = 0.225f, .tailAt = Point { 0.72f, 1.05f } });
    }

    page();
    // Barsuk's lines left of his head, off the grey strand (full-w8-G p46)
    // with nothing below, the page is two frames: on Barsuk alone, then the two of them. One full-page close-up of Barsuk
    // had his «я знаю» tailed to Barsuk's face
    const bool split = below == 0;
    const float h = split ? 0.5f : 1.f / (1 + below);
    panel({ .rect = { 0, 0, 1, h }, .bg = img::ch7::balcony_barsuk_irl_onecig, .focus = { 0.3f, 0.4f }, .zoom = 1.5f });
    auto both = [&] {
        if (split) panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch7::balcony_barsuk_irl_onecig, .focus = { 0.5f, 0.35f }, .zoom = 1.35f });
    };
    if (accepts) {
        // he judges by his face: he cannot see her (i1)
        // no second «нормальная.» right before «я за тебя рад»: the pessimist turned in one breath (QA w8 #7)
        // two ovals of one chain down the empty city: one held seven lines in English (w20 e)
        co_await barsuk(Say { .text = "…слушай. по тебе видно.", .at = Point { 0.2f, 0.13f }, .width = 0.32f, .tailAt = Point { 0.42f, 0.3f } });   // (w20 e)
        co_await barsuk(Say { .text = "она нормальная. в смысле, не «служанку завёл».", .at = Point { 0.22f, 0.4f }, .join = true, .width = 0.36f, .noTail = true });   // (w20 e)

        both();
        co_await papik(Say { .text = "я знаю", .at = Point { 0.75f, split ? 0.1f : 0.5f }, .tailAt = Point { 0.741f, 0.243f } });
        co_await barsuk(Say { .text = "я за тебя рад, отшельник. честно.", .at = Point { 0.22f, 0.86f }, .width = 0.32f, .tailAt = Point { 0.213f, 0.499f } });
    } else {
        co_await barsuk(Say { .text = "ну. она тебя хотя бы кормит.", .at = Point { 0.18f, 0.2f }, .tailAt = Point { 0.5f, 0.55f } });
        both();
        co_await papik(Say { .text = "Хотя бы", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.75f }, .tailAt = Point { 0.741f, 0.243f } });
    }
}

}   // namespace story

KN_SANDBOX(ep_balcony) {
    story::Ledger L;
    L.notes.add(story::Note::BARSUK_FRIDAYS);
    co_await story::epBalcony(L, true, 0);
}
