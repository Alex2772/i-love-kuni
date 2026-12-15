// 6.2 «Перегиб»: Papik's POV. After the study she overdoes the jokes (the fear of being changed makes her loud), he is tired
// and for the first time does not play back. Nobody is guilty. docs/characters/kuni/README.md, «5+ глава».
#include "Scenes.h"
#include "story/common/Scenes.h"
#include "story/04_crisis/01_crisis/Images.h"

using namespace kn;

namespace story {

namespace {

/// `witnessWorld`: he let people in (papikOpenToWorld), so his sister comes with a pie and sees what he is too tired to.
/// He doesn't get up for the bell, Kuni opens. Irina walks into the mansion: the mansion is how Kuni sees the world, guests
/// come into it (Barsuk and Varya in «Правда или действие»), the author 2026-12-02. Before that the visit was a video call
/// from the landing told in one box, and nobody saw how Kuni got into the call. Kuni's lines are the real Kuni's
/// (ask_plot_coauthor_kuni, 2026-11-14 and 2026-11-23).
Scene<> irinaPie(const Ledger& L, bool metIrina) {
    page(Transition::FADE);   // time passes (w14: through the black)
    // the bell rings and it is her hand on the handle, not his: the doorbell heard, not told; «динь» is her bell only.
    // (crisis_day here was the third page in a row of the same frame)
    panel({ .rect = { 0, 0, 1, 0.32f }, .bg = img::crisis::irina_pie_close1, .focus = { 0.5f, 0.5f } });
    sound("doorbell");
    co_await sfx("дзынь-", Point { 0.84f, 0.16f });   // over the threshold, read first
    co_await sfx("дон!", Point { 0.3f, 0.2f });   // left, over the wall: next to «дзынь-» the two words lay on each other
    // Kuni opens: from behind her, Irina on the threshold with the pie. Kuni meets her with the joke she had ready
    // never met her when he stayed home in chapter 5 (02_world/02_workshop/Morning.cpp): only her photo in 01_meeting/03_list/Sister.cpp
    if (metIrina) {
        panel({ .rect = { 0, 0.32f, 1, 0.68f }, .bg = img::crisis::irina_pie, .focus = { 0.5f, 0.5f } });
        KN_RECALLS(L, Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH, "«ты тогда спросила, кто я такая»: Irina saw her on his phone at the ch6 workshop");
        co_await kuni(Say { .text = "ирина! я тебя помню. ты тогда спросила, кто я такая.", .at = Point { 0.14f, 0.3f }, .width = 0.24f, .tailAt = Point { 0.3125f, 0.35f } });
        co_await kuni(Say { .text = "до сих пор не знаю. но пирог давай.", .at = Point { 0.16f, 0.7f }, .join = true, .width = 0.24f, .tailAt = Point { 0.14f, 0.3f } });
    } else {
        // to him, upstairs: she turns back into the house. With her looking at Irina (irina_pie) two r10 readers of four
        // took «сестра твоя…» as said to Irina (2026-12-07)
        panel({ .rect = { 0, 0.32f, 1, 0.68f }, .bg = img::crisis::irina_pie_call, .focus = { 0.5f, 0.5f } });
        co_await kuni(Say { .text = "сестра твоя. приехала, бля, с пирогом.", .at = Point { 0.13f, 0.14f }, .width = 0.22f, .tailAt = Point { 0.25f, 0.36f } });   // to her mouth, short of her cheek
        co_await kuni(Say { .text = "а ты сидишь как сыч и даже не открываешь.", .at = Point { 0.14f, 0.62f }, .join = true, .width = 0.22f, .tailAt = Point { 0.13f, 0.14f } });
    }

    // the pie is in Kuni's hands now; he came out on the stairs. All three in one frame, then up close
    page();
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::crisis::irina_hall, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "ты на сообщения не отвечаешь. решила, что ты тут сдох.", .at = Point { 0.13f, 0.3f }, .width = 0.22f, .tailAt = Point { 0.33f, 0.38f } });   // on the wall by the mirror, left of her
    // and Kuni needles him in front of her, loud, as all day: Irina sees the jokes, then names them (the real Kuni's
    // lines, 2026-12-02; «ой, ирина, прости, я сейчас.» cut). The gap between the two is her «…ну, типа»
    panel({ .rect = { 0, 0.34f, 1, 0.28f }, .bg = img::crisis::irina_hall_close3, .focus = { 0.5f, 0.4906f } });
    co_await kuni(Say { .text = "у тебя там пароль от админки не сменился?", .at = Point { 0.83f, 0.3f }, .width = 0.26f, .tailAt = Point { 0.6f, 0.3375f } });
    co_await kuni(Say { .text = "я свой старый ввожу, а он не подходит... ну, типа как обычно", .at = Point { 0.18f, 0.55f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.4f } });
    // him first (the right column), silent: he is too tired to answer either of them
    panel({ .rect = { 0.55f, 0.62f, 0.45f, 0.38f }, .bg = img::crisis::irina_hall_close2, .focus = { 0.47f, 0.45f }, .ignoreValidationErrors = true });
    // her answer to him, on her face: she names what the jokes are (docs/characters/irina/README.md «Кризис»)
    panel({ .rect = { 0, 0.62f, 0.55f, 0.38f }, .bg = img::crisis::irina_hall_close1, .focus = { 0.53f, 0.45f } });   // her face left, the wall right for her lines
    co_await irina(Say { .text = "подъёбывает — значит, боится.", .at = Point { 0.825f, 0.225f }, .width = 0.36f, .tailAt = Point { 0.5625f, 0.25f } });
    co_await irina(Say { .text = "ты в школе так же шутил.", .at = Point { 0.775f, 0.75f }, .join = true, .width = 0.36f, .tailAt = Point { 0.8f, 0.13f } });

    // her own trouble before chapter 11: between the car (ch8) and the night she quits (05_beforeparty/02_irina/Irina.cpp) she only brought a
    // pie, and the quit came out of nowhere (the author, 2026-12-03). The job calls on a Saturday; she names her own fear
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::crisis::irina_hall_phone, .focus = { 0.55f, 0.4f } });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.86f, 0.3f });   // at the phone in her hand
    co_await irina(Say { .text = "отчёт. в выходной. ага.", .at = Point { 0.17f, 0.3f }, .width = 0.24f, .tailAt = Point { 0.4f, 0.32f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::crisis::irina_hall_phone, .focus = { 0.56f, 0.3f }, .zoom = 1.7f });   // closer: her face over the phone, the fear said to the screen, not to him
    co_await irina(Say { .text = "я, если что, тоже боюсь.", .at = Point { 0.82f, 0.2f }, .width = 0.26f, .tailAt = Point { 0.64f, 0.3f } });
    co_await irina(Say { .text = "просто не шучу.", .at = Point { 0.8f, 0.5f }, .join = true, .width = 0.22f, .tailAt = Point { 0.82f, 0.2f } });
    co_await irina(Say { .text = "пирог съешьте. оба.", .at = Point { 0.18f, 0.8f }, .width = 0.26f, .tailAt = Point { 0.36f, 0.6f } });   // at the door, after a gap

    // the door shuts behind her: the hall without her, then Kuni with the pie up close
    page();
    panel({ .rect = { 0, 0, 1, 0.35f }, .bg = img::crisis::kuni_pie_soft, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    sound("door_close");
    co_await sfx("хлоп", Point { 0.3f, 0.45f });   // left of the front door: on it the word lay on Kuni
    panel({ .rect = { 0, 0.35f, 1, 0.65f }, .bg = img::crisis::kuni_pie_soft_close1, .focus = { 0.5f, 0.5f } });
    co_await kuni(Say { .text = "посчитала меня за человека. приятно, блядь. даже не ожидала.", .at = Point { 0.18f, 0.3f }, .width = 0.28f, .tailAt = Point { 0.4f, 0.32f } });   // on the door left of her face
    // co_await papik(Say { .text = "Боится. Я слышу. И всё равно устал.", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.75f }, .tailAt = Point { 0.47f, 0.36f } });
}

/// Her jab names the one he was with yesterday (Erased.cpp `confessed`): «москвичка» on the Yara and Mei routes was a girl
/// nobody went out with (full-w7-E2, full-w7-F). The real Kuni's lines (ask_plot_coauthor_kuni, 2026-11-15).
AString jab(memory::edge::Route route) {
    switch (route) {
        case memory::edge::Route::NIKA: return "ну как, москвичка тебя ещё не бросила? или ты ей надоел раньше?";
        case memory::edge::Route::YARA: return "накатал с Ярой вчера лишних километров? смотри, мотор не перегрей.";
        case memory::edge::Route::MEI: return "экран не треснул от вчерашнего видео-свидания?";   // her line cut to the balloon: the rest ran over «я шучу~»
        case memory::edge::Route::ALONE: return "ну чё, воронам в парке анекдоты травил?";   // he walked alone (ask_plot_coauthor_kuni 2026-12-06, her first sentence)
    }
    return {};
}

}   // namespace

Scene<> ch6Crisis(Ledger& L, memory::edge::Route route, bool metIrina) {
    // her loud, teasing self on frames of her own (reader review w3 E #16: «заведённая» over her asleep on the floor of
    // 03_memory/02_locked/kuni_at_door); the hair ends follow the cabinet (Moment::KUNI_KEPT_PINK_HAIR)
    music("tender");
    page(Transition::FADE);   // time passes (w14: through the black)
    // the same man as in the cabinet a day before: crisis_day/night are redrawn from 04_crisis/02_assistant/work (drawn from another frame
    // they read as another man, reader review w1 E and w2 E #17)
    // the strip below taller: her jab and his thought ran up out of it over this frame (layout pass 1)
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::crisis::crisis_day, .focus = { 0.55f, 0.45f } });
    // co_await narrate("Утро следующего дня. Она заведённая: подъёбывает на каждом шагу.", Point { 0.225f, 0.325f });
    // her jab on her own panel: beside him alone it read as his line (l1, both readers)
    // up close on her in the doorway, the jab beside her face, not over it
    // the rest of the page is hers: on a half-width frame the jab grew taller than the frame and lay on her face (the
    // page was four frames of text; split 2026-11-21)
    panel({ .rect = { 0, 0.36f, 1, 0.64f }, .bg = img::crisis::kuni_tease, .focus = { 0.6f, 0.45f }, .zoom = 1.3f });
    co_await kuni(Say { .text = jab(route), .at = Point { 0.5f, 0.27f }, .width = 0.3f, .tailAt = Point { 0.74f, 0.4f } });   // nearer her face: at 0.3 the chain hung far off her in the empty corridor (w28 e p20)   // a step right: the joke under it may stand nearer her (w13 e)   // the chain's one tail to her mouth: it ended in the empty wall (w16 e)
    co_await kuni(Say { .text = "я ж просто шучу~", .at = Point { 0.4f, 0.625f }, .join = true, .width = 0.22f, .tailAt = Point { 0.525f, 0.25f } });   // down-left, off the line of her pointing finger: the finger at its edge read as a second tail (w33 e p20)   // left of her pointing hand (w28 e p20)   // one chain with the jab, one tail (w16 e)   // on the wall by her face, a short tail: low left it ran across half the frame (w13 e)   // right under her: from the corner its tail ran across the frame
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::crisis::crisis_day, .focus = { 0.6f, 0.4f }, .zoom = 1.3f });
    // the night of the loop, two days back: he sat up till morning over her code, waiting for her to talk (03_memory/04_edge/EdgeEvening.cpp)
    // (the thought carries «раньше он бы огрызнулся. сейчас просто устал»: the narration under it is gone)
    co_await papik(Say { .text = "Той ночью я бы всё отдал, чтоб она заговорила. Сегодня прошу тишины.", .kind = BubbleKind::THOUGHT, .at = Point { 0.22f, 0.25f }, .width = 0.36f, .tailAt = Point { 0.5f, 0.3f } });   // left of his head
    co_await papik(Say { .text = "Не смешно.", .at = Point { 0.3f, 0.8f }, .tailAt = Point { 0.47f, 0.66f } });   // short, under his chin: to 0.55, 0.5 it ran across his hand up to the nose (g6e p24)
    // her «…ладно.» on her own face, not on his close-up (reader review w2 F #10)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::crisis::kuni_tease_sulk, .focus = { 0.7f, 0.4f }, .zoom = 1.4f });
    co_await kuni(Say { .text = "…ладно. тишина так тишина.", .at = Point { 0.4f, 0.2f }, .tailAt = Point { 0.5375f, 0.3125f } });   // the tail to her head (w3 F #9: it pointed away)
    co_await narrate("Следующую шутку она готовит заранее. Это слышно по паузе.", Point { 0.25f, 0.75f });

    const auto pie = KN_WHY(L.bonds.papikOpenToWorld >= Thresholds::witnessWorld);
    if (pie) co_await irinaPie(L, metIrina);

    page(Transition::FADE);   // time passes (w14: through the black)
    // the light changes with the text of this panel: «Вечер.»
    panel({ .rect = { 0, 0, 1, 0.15f }, .bg = img::crisis::crisis_night, .focus = { 0.4853f, 0.3771f }, .zoom = 1.219f });
    co_await narrate("Вечер. Она пробует ещё раз. Громче.", Point { 0.45f, 0.4f }, 0.28f);   // right of her burst below, over the shelves: at the left the burst covered «Громче» (w23 e)
    // her line on her panel, his answer on his (reader review w2 E #16: her bubble pointed at his chin)
    panel({ .rect = { 0, 0.15f, 1, 0.47f }, .bg = img::crisis::kuni_tease_night, .focus = { 0.6138f, 0.4564f }, .zoom = 1.4f });
    // two bursts inside her panel, the spike on the first only (joined, the spikes left a dirty seam): one tall burst ran over all three panels and its spike covered «раз.» (w25 e)
    co_await kuni(Say { .text = "создатель, а ты вообще замечаешь, что я тут?", .kind = BubbleKind::SHOUT, .at = Point { 0.275f, 0.275f }, .width = 0.36f, .tailAt = Point { 0.6375f, 0.375f } });
    co_await kuni(Say { .text = "или я у тебя как плагин?", .kind = BubbleKind::SHOUT, .at = Point { 0.2143f, 0.775f }, .join = true, .width = 0.3f, .noTail = true });   // both a step down: its top spike lay on «раз.» of the box (w32 e p23)   // both narrower in a taller frame: with the spikes the first burst was over half the page wide (w28 e p23, wide-bubbles)
   // the tail to her own head, not to the anchor across the frame; in and a bit narrower: at 0.27 the spikes ran past the page left (layout pass 3)
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::crisis::crisis_night, .focus = { 0.6f, 0.4f }, .zoom = 1.3f });
    // two breaths, not one tall balloon (k1, l1: four readers); the second narrower than half the page (full-w7-F: WIDE)
    co_await papik(Say { .text = "Замечаю. Я устал, Куня.", .at = Point { 0.86f, 0.2f }, .width = 0.24f, .tailAt = Point { 0.7f, 0.325f } });
    co_await papik(Say { .text = "Я хочу дома тишины. А не подъёбок каждые две минуты.", .at = Point { 0.225f, 0.575f }, .width = 0.34f, .tailAt = Point { 0.4625f, 0.5125f } });

    // her answer and his thought on a page of their own: in a 0.23 row under the fight the narration ran off the page
    // bottom and his cloud broke into a letter per line (2026-11-21, the author: «боишься разносить перегруженные страницы»)
    page();
    // her fingers on the bell, drawn (reader review w2 F #11: on kuni_at_door her hands were far from it)
    // the whole frame: zoomed, the crop and the box under it cut her fingers off the bell (reader review w3 E #17)
    // wider than his frame and the box over the wall on the left: low over her lap it covered the very fingers it talks
    // about (full-w8-F, filosof-ii: «пальцев у шеи нет»); the fingers on the bell stay free
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::crisis::bell_hold, .focus = { 0.45f, 0.5f } });
    co_await kuni(Say { .text = "понятно.", .at = Point { 0.85f, 0.12f }, .tailAt = Point { 0.7f, 0.3f } });
    // lower and wider: tall, it straddled the seam above «понятно.» and was read first (layout pass 1)
    // layout pass 2: a narrower column at the left edge, under her face: 0.46 wide it covered half of it
    co_await narrate("Колокольчик не звенит: она придерживает его пальцем. Чтобы было тихо.", Point { 0.16f, 0.72f }, 0.28f);   // on her skirt, left of the hands it talks about
    co_await sfx("…", Point { 0.8f, 0.3f });   // the sound it doesn't make, right by the bell (at 0.8 it hung on her sleeve like a stray thought tail: w13 e EN) (full-w7-E2, kinomanka)
    // his face lit by the laptop, not his crown in the dark (full-w6-E2: «почти чёрная панель»)
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::crisis::crisis_night, .focus = { 0.55f, 0.4f } });
    co_await papik(Say { .text = "Я не то хотел сказать", .kind = BubbleKind::THOUGHT, .at = Point { 0.275f, 0.35f }, .width = 0.3f, .tailAt = Point { 0.5f, 0.35f } });   // on the dark shelves left of him

    // the same night at her kitchen: «я тоже боюсь» said at his door, now to herself (common/IrinaNights.cpp)
    if (pie && metIrina) co_await irinaNightStability();
}

}   // namespace story

KN_SANDBOX(ch6_crisis) {
    story::Ledger L;
    co_await story::ch6Crisis(L, story::memory::edge::Route::NIKA);
}

KN_SANDBOX(ch6_crisis_yara) {
    story::Ledger L;
    co_await story::ch6Crisis(L, story::memory::edge::Route::YARA);
}

KN_SANDBOX(ch6_crisis_mei) {
    story::Ledger L;
    co_await story::ch6Crisis(L, story::memory::edge::Route::MEI);
}

KN_SANDBOX(ch6_crisis_alone) {
    story::Ledger L;
    co_await story::ch6Crisis(L, story::memory::edge::Route::ALONE);
}

/// `witnessWorld`: Irina comes with a pie.
KN_SANDBOX(ch6_crisis_irina) {
    story::Ledger L;
    L.bonds.papikOpenToWorld = story::Thresholds::witnessWorld;
    L.moments.add(story::Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);   // metIrina: the workshop
    co_await story::ch6Crisis(L, story::memory::edge::Route::NIKA);
}

/// `witnessWorld` on the road where he stayed home in chapter 5: Kuni knows Irina only from the photo.
KN_SANDBOX(ch6_crisis_irina_photo) {
    story::Ledger L;
    L.bonds.papikOpenToWorld = story::Thresholds::witnessWorld;
    co_await story::ch6Crisis(L, story::memory::edge::Route::NIKA, false);
}
