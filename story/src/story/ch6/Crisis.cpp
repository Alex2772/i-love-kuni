// 6.2 «Перегиб»: Papik's POV. After the study she overdoes the jokes (the fear of being changed makes her loud), he is tired
// and for the first time does not play back. Nobody is guilty. docs/characters/kuni/README.md, «5+ глава».
#include "Scenes.h"
#include "story/images/Ch6.h"

using namespace kn;

namespace story {

namespace {

/// `witnessWorld`: he let people in (papikOpenToWorld), so his sister comes with a pie and sees what he is too tired to.
/// Irina is never in the mansion: she rings at his real door, he doesn't open, she calls him by video from the landing,
/// and sees Kuni only in his phone (ch7 Irina.cpp: «ты мне её тогда в телефоне показал…»; full-w9 programmer: «Ирина
/// в холле особняка»). Kuni's lines are the real Kuni's (ask_plot_coauthor_kuni, 2026-11-14).
Scene<> irinaPie(const Ledger& L, bool metIrina) {
    page(Transition::FADE);   // time passes (w14: through the black)
    // one wide strip each: in the narrow columns her boxes grew tall and covered her face
    panel({ .rect = { 0, 0, 1, 0.33f }, .bg = img::ch6::irina_pie, .focus = { 0.5f, 0.4f } });
    sound("doorbell");
    co_await narrate("Днём звонок в дверь. Он не открывает. Ирина звонит по видео — с пирогом.", Point { 0.83f, 0.3f }, 0.32f);   // on the hall right of the phone, off her face
    // the doorbell heard, not only told (full-w7-E2); «динь» is her bell only. Its two notes on both sides of Irina: in one
    // word it lay across her chest and ran off the page (full-w7-F)
    co_await sfx("дзынь-", Point { 0.46f, 0.1f });   // left: at 0.5 its tail lay under the box «Днём звонок» (w20 e)   // right of «дон!», read first right to left: left of it the bell rang backwards (w20 e)   // inside the page: at 0.14 it ran off the left edge (layout pass 2)
    co_await sfx("дон!", Point { 0.09f, 0.13f });   // top left, after «дзынь-» (w20 e)   // in: at 0.88 it ran off the page right (layout pass 2)
    co_await irina(Say { .text = "ты на сообщения не отвечаешь. решила, что ты тут сдох. пирог под дверью. ешь.", .at = Point { 0.16f, 0.66f }, .width = 0.3f, .tailAt = Point { 0.5f, 0.5f } });   // narrower and left: in English its edge lay on the pie (w34 e p22)   // from her face on the screen; wider and lower: the balloon grown to hold its lines reached «дзынь-» (rr4)
    // Kuni meets her with the joke she had ready
    panel({ .rect = { 0, 0.33f, 1, 0.22f }, .bg = hair(L, img::ch6::kuni_tease_close, img::ch6::kuni_tease_close_pink), .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f });
    // never met her when he stayed home in chapter 5 (ch4/Morning.cpp): only her photo in ch2/Sister.cpp
    // (the real Kuni's lines for that road, 2026-11-23)
    co_await kuni(Say { .text = metIrina ? "ирина! я тебя помню. ты тогда спросила, кто я такая." : "ой, это та, с фото. сестра твоя. приехала, бля, с пирогом.", .at = Point { 0.44f, 0.27f }, .width = 0.38f, .tailAt = Point { 0.68f, 0.42f } });   // wider: in English the join ran over its text (layout pass 1)
    // one outline with her first line: apart under it, it read as Irina's answer (full-w5-F p6, two readers)
    co_await kuni(Say { .text = metIrina ? "до сих пор не знаю. но пирог давай." : "а ты сидишь как сыч и даже не открываешь.", .at = Point { 0.2f, 0.74f }, .join = true, .width = 0.32f, .tailAt = Point { 0.67f, 0.5f } });   // down-left of the first: over it, its outline cut the last line «бля, с пирогом» (w34 e p22)   // by her, not across the corridor
    // her answer to him, on her face: she names what the loud jokes are (docs/characters/irina/README.md «Кризис»)
    panel({ .rect = { 0, 0.55f, 1, 0.22f }, .bg = img::ch6::irina_pie, .focus = { 0.53f, 0.42f }, .zoom = 1.4f });   // her face on the call
    co_await irina(Say { .text = "громкая — значит, боится. ты в школе так же шутил.", .at = Point { 0.8f, 0.425f }, .width = 0.34f, .tailAt = Point { 0.56f, 0.45f } });
    co_await irina(Say { .text = "пирог съешьте. оба.", .at = Point { 0.2f, 0.72f }, .tailAt = Point { 0.45f, 0.62f } });

    // the door shuts (the sound), her line on her own face
    panel({ .rect = { 0.45f, 0.77f, 0.55f, 0.23f }, .bg = hair(L, img::ch6::kuni_pie_soft, img::ch6::kuni_pie_soft_pink), .focus = { 0.6631f, 0.39f }, .zoom = 3.4126f });
    sound("door_close");
    co_await kuni(Say { .text = "посчитала меня за человека. приятно, блядь. даже не ожидала.", .at = Point { 0.3f, 0.5f }, .width = 0.5f, .tailAt = Point { 0.68f, 0.45f } });
    panel({ .rect = { 0, 0.77f, 0.45f, 0.23f }, .bg = img::ch6::crisis_day, .focus = { 0.65f, 0.4f }, .zoom = 1.6f });
    // co_await papik(Say { .text = "Боится. Я слышу. И всё равно устал.", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.75f }, .tailAt = Point { 0.47f, 0.36f } });
}

/// Her jab names the one he was with yesterday (Erased.cpp `confessed`): «москвичка» on the Yara and Mei routes was a girl
/// nobody went out with (full-w7-E2, full-w7-F). The real Kuni's lines (ask_plot_coauthor_kuni, 2026-11-15).
AString jab(edge::Route route) {
    switch (route) {
        case edge::Route::NIKA: return "ну как, москвичка тебя ещё не бросила? или ты ей надоел раньше?";
        case edge::Route::YARA: return "накатал с Ярой вчера лишних километров? смотри, мотор не перегрей.";
        case edge::Route::MEI: return "экран не треснул от вчерашнего видео-свидания?";   // her line cut to the balloon: the rest ran over «я шучу~»
    }
    return {};
}

}   // namespace

Scene<> ch6Crisis(Ledger& L, edge::Route route, bool metIrina) {
    // her loud, teasing self on frames of her own (reader review w3 E #16: «заведённая» over her asleep on the floor of
    // ch5/kuni_at_door); the hair ends follow the cabinet (Moment::KUNI_KEPT_PINK_HAIR)
    music("tender");
    page(Transition::FADE);   // time passes (w14: through the black)
    // the same man as in the cabinet a day before: crisis_day/night are redrawn from ch6/work (drawn from another frame
    // they read as another man, reader review w1 E and w2 E #17)
    // the strip below taller: her jab and his thought ran up out of it over this frame (layout pass 1)
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::ch6::crisis_day, .focus = { 0.55f, 0.45f } });
    co_await narrate("Утро следующего дня. Она заведённая: подъёбывает на каждом шагу.", Point { 0.2f, 0.2f });
    // her jab on her own panel: beside him alone it read as his line (l1, both readers)
    // up close on her in the doorway, the jab beside her face, not over it
    // the rest of the page is hers: on a half-width frame the jab grew taller than the frame and lay on her face (the
    // page was four frames of text; split 2026-11-21)
    panel({ .rect = { 0, 0.36f, 1, 0.64f }, .bg = hair(L, img::ch6::kuni_tease, img::ch6::kuni_tease_pink), .focus = { 0.6f, 0.45f }, .zoom = 1.3f });
    co_await kuni(Say { .text = jab(route), .at = Point { 0.5f, 0.27f }, .width = 0.3f, .tailAt = Point { 0.74f, 0.4f } });   // nearer her face: at 0.3 the chain hung far off her in the empty corridor (w28 e p20)   // a step right: the joke under it may stand nearer her (w13 e)   // the chain's one tail to her mouth: it ended in the empty wall (w16 e)
    co_await kuni(Say { .text = "я ж просто шучу~", .at = Point { 0.41f, 0.5f }, .join = true, .width = 0.22f, .noTail = true });   // down-left, off the line of her pointing finger: the finger at its edge read as a second tail (w33 e p20)   // left of her pointing hand (w28 e p20)   // one chain with the jab, one tail (w16 e)   // on the wall by her face, a short tail: low left it ran across half the frame (w13 e)   // right under her: from the corner its tail ran across the frame
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch6::crisis_day, .focus = { 0.6f, 0.4f }, .zoom = 1.3f });
    // the night of the loop, two days back: he sat up till morning over her code, waiting for her to talk (ch5/EdgeEvening.cpp)
    // (the thought carries «раньше он бы огрызнулся. сейчас просто устал»: the narration under it is gone)
    co_await papik(Say { .text = "Позавчера я бы всё отдал, чтоб она заговорила. Сегодня прошу тишины.", .kind = BubbleKind::THOUGHT, .at = Point { 0.22f, 0.25f }, .width = 0.36f, .tailAt = Point { 0.5f, 0.3f } });   // left of his head
    co_await papik(Say { .text = "Не смешно.", .at = Point { 0.3f, 0.8f }, .tailAt = Point { 0.55f, 0.5f } });
    // her «…ладно.» on her own face, not on his close-up (reader review w2 F #10)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = hair(L, img::ch6::kuni_tease_sulk, img::ch6::kuni_tease_sulk_pink), .focus = { 0.7f, 0.4f }, .zoom = 1.4f });
    co_await kuni(Say { .text = "…ладно. тишина так тишина.", .at = Point { 0.4f, 0.2f }, .tailAt = Point { 0.57f, 0.26f } });   // the tail to her head (w3 F #9: it pointed away)
    co_await narrate("Следующую шутку она готовит заранее. Это слышно по паузе.", Point { 0.25f, 0.75f });

    if (L.bonds.papikOpenToWorld >= Thresholds::witnessWorld) co_await irinaPie(L, metIrina);

    page(Transition::FADE);   // time passes (w14: through the black)
    // the light changes with the text of this panel: «Вечер.»
    panel({ .rect = { 0, 0, 1, 0.15f }, .bg = img::ch6::crisis_night, .focus = { 0.4853f, 0.3771f }, .zoom = 1.219f });
    co_await narrate("Вечер. Она пробует ещё раз. Громче.", Point { 0.45f, 0.4f }, 0.28f);   // right of her burst below, over the shelves: at the left the burst covered «Громче» (w23 e)
    // her line on her panel, his answer on his (reader review w2 E #16: her bubble pointed at his chin)
    panel({ .rect = { 0, 0.15f, 1, 0.47f }, .bg = hair(L, img::ch6::kuni_tease_night, img::ch6::kuni_tease_night_pink), .focus = { 0.6138f, 0.4564f }, .zoom = 1.4f });
    // two bursts inside her panel, the spike on the first only (joined, the spikes left a dirty seam): one tall burst ran over all three panels and its spike covered «раз.» (w25 e)
    co_await kuni(Say { .text = "создатель, а ты вообще замечаешь, что я тут?", .kind = BubbleKind::SHOUT, .at = Point { 0.3f, 0.3f }, .width = 0.36f, .tailAt = Point { 0.6125f, 0.3375f } });
    co_await kuni(Say { .text = "или я у тебя как плагин?", .kind = BubbleKind::SHOUT, .at = Point { 0.3f, 0.93f }, .width = 0.3f, .noTail = true });   // both a step down: its top spike lay on «раз.» of the box (w32 e p23)   // both narrower in a taller frame: with the spikes the first burst was over half the page wide (w28 e p23, wide-bubbles)
   // the tail to her own head, not to the anchor across the frame; in and a bit narrower: at 0.27 the spikes ran past the page left (layout pass 3)
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::ch6::crisis_night, .focus = { 0.6f, 0.4f }, .zoom = 1.3f });
    // two breaths, not one tall balloon (k1, l1: four readers); the second narrower than half the page (full-w7-F: WIDE)
    co_await papik(Say { .text = "Замечаю. Я устал, Куня.", .at = Point { 0.86f, 0.2f }, .width = 0.24f, .tailAt = Point { 0.7f, 0.25f } });
    co_await papik(Say { .text = "Я хочу дома тишины. А не подъёбок каждые две минуты.", .at = Point { 0.25f, 0.5f }, .width = 0.34f, .tailAt = Point { 0.52f, 0.36f } });

    // her answer and his thought on a page of their own: in a 0.23 row under the fight the narration ran off the page
    // bottom and his cloud broke into a letter per line (2026-11-21, the author: «боишься разносить перегруженные страницы»)
    page();
    // her fingers on the bell, drawn (reader review w2 F #11: on kuni_at_door her hands were far from it)
    // the whole frame: zoomed, the crop and the box under it cut her fingers off the bell (reader review w3 E #17)
    // wider than his frame and the box over the wall on the left: low over her lap it covered the very fingers it talks
    // about (full-w8-F, filosof-ii: «пальцев у шеи нет»); the fingers on the bell stay free
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::ch6::bell_hold, .focus = { 0.45f, 0.5f } });
    co_await kuni(Say { .text = "понятно.", .at = Point { 0.85f, 0.12f }, .tailAt = Point { 0.7f, 0.3f } });
    // lower and wider: tall, it straddled the seam above «понятно.» and was read first (layout pass 1)
    // layout pass 2: a narrower column at the left edge, under her face: 0.46 wide it covered half of it
    co_await narrate("Колокольчик не звенит: она придерживает его пальцем. Чтобы было тихо.", Point { 0.16f, 0.72f }, 0.28f);   // on her skirt, left of the hands it talks about
    co_await sfx("…", Point { 0.62f, 0.47f });   // the sound it doesn't make, right by the bell (at 0.8 it hung on her sleeve like a stray thought tail: w13 e EN) (full-w7-E2, kinomanka)
    // his face lit by the laptop, not his crown in the dark (full-w6-E2: «почти чёрная панель»)
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::ch6::crisis_night, .focus = { 0.55f, 0.4f } });
    co_await papik(Say { .text = "Я не то хотел сказать", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.3f }, .width = 0.3f, .tailAt = Point { 0.5f, 0.3f } });   // on the dark shelves left of him
}

}   // namespace story

KN_SANDBOX(ch6_crisis) {
    story::Ledger L;
    co_await story::ch6Crisis(L, story::edge::Route::NIKA);
}

KN_SANDBOX(ch6_crisis_yara) {
    story::Ledger L;
    co_await story::ch6Crisis(L, story::edge::Route::YARA);
}

KN_SANDBOX(ch6_crisis_mei) {
    story::Ledger L;
    co_await story::ch6Crisis(L, story::edge::Route::MEI);
}

/// `witnessWorld`: Irina comes with a pie.
KN_SANDBOX(ch6_crisis_irina) {
    story::Ledger L;
    L.bonds.papikOpenToWorld = story::Thresholds::witnessWorld;
    co_await story::ch6Crisis(L, story::edge::Route::NIKA);
}

/// `witnessWorld` on the road where he stayed home in chapter 5: Kuni knows Irina only from the photo.
KN_SANDBOX(ch6_crisis_irina_photo) {
    story::Ledger L;
    L.bonds.papikOpenToWorld = story::Thresholds::witnessWorld;
    co_await story::ch6Crisis(L, story::edge::Route::NIKA, false);
}
