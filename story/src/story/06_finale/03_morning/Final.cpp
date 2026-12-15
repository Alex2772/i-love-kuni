// 8.7 ⭐⭐ «Финальный выбор»: what he says to Kuni at the clock. At daughter ≥ 7 he can't say «я тебя вижу» (she'd hear
// «дочка»; the last «…иди спать, киса» of the game) and says «…ты моё чудо» instead; below it «я тебя вижу» is his line
// (🐾 or 🍼 by the thresholds). «мне надо идти» exists only after a deed the reader saw: the one-way ticket (then the
// choice is hers: herChoice) or the night with Yara (she stops the clock herself: her palm on the pendulum, 03:47); it is
// then his only line. A menu only when two lines are live: never a choice of one. What follows is decided by
// finale_act::morning::resolveEnding; this scene is only the question and her short answer.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/06_finale/03_morning/Images.h"
#include <algorithm>

using namespace kn;

namespace story {

namespace {

/// The move route: the choice is hers (author 2026-12-03, her own lines W1): «…Со мной?» — «Выбор не в том, едешь ты или
/// нет…», then she goes along in the phone or falls silent. The same rule decides the epilogue (finale_act::morning::kuniAfterMove →
/// EndJumpNika::kuni): what she has seen of him, not one number.
Scene<> herChoice(const Ledger& L, const beforeparty::invitation::Result& ch7) {
    const auto along = KN_WHY(finale_act::morning::kuniAfterMove(L, ch7) == finale_act::morning::KuniAfterMove::ALONG);
    panel({ .rect = { 0, 0.42f, 1, 0.34f }, .bg = img::morning::m_serious_hall, .focus = { 0.5f, 0.4f }, .tone = Tone::MONO });
    co_await papik(Say { .text = "…Со мной?", .at = Point { 0.84f, 0.14f }, .tailAt = Point { 1.05f, 0.1f } });
    co_await kuni(Say { .text = "Выбор не в том, едешь ты или нет.", .at = Point { 0.18f, 0.28f }, .width = 0.3f, .tailAt = Point { 0.38f, 0.42f } });
    co_await kuni(Say { .text = "Выбор в том, берёшь ты меня или нет.", .at = Point { 0.2f, 0.72f }, .join = true, .width = 0.3f, .tailAt = Point { 0.18f, 0.28f } });
    // her hand on the pendulum: the pause after it
    panel({ .rect = { 0, 0.76f, 1, 0.24f }, .bg = img::morning::m_hand_pendulum2, .focus = { 0.38f, 0.62f }, .zoom = 1.4f, .tone = Tone::MONO, .silent = true });
    co_await beat();

    page();
    if (along) {
        panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::morning::m_serious_hall, .focus = { 0.5f, 0.4f }, .zoom = 1.2f, .tone = Tone::MONO });
        co_await kuni(Say { .text = "Так что — берёшь?", .at = Point { 0.82f, 0.2f }, .tailAt = Point { 0.62f, 0.4f } });
        // he takes her palms: his answer has no words
        panel({ .rect = { 0, 0.34f, 1, 0.22f }, .bg = img::morning::m_palms, .focus = { 0.5f, 0.6f }, .zoom = 1.3f, .tone = Tone::MONO, .silent = true });
        co_await beat();
        panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::morning::m_serious_hall, .focus = { 0.5f, 0.4f }, .tone = Tone::MONO });
        co_await kuni(Say { .text = "Я поеду.", .at = Point { 0.84f, 0.1f }, .tailAt = Point { 0.62f, 0.35f } });
        co_await kuni(Say { .text = "Но если ты думал, что я буду молча сидеть в кармане и не отсвечивать — ты перепутал карман.", .at = Point { 0.83f, 0.52f }, .join = true, .width = 0.32f, .tailAt = Point { 0.84f, 0.1f } });
        co_await kuni(Say { .text = "Буду тебе на ухо пиздеть, пока в МСК не доедем. Привыкай.", .at = Point { 0.17f, 0.72f }, .width = 0.32f, .tailAt = Point { 0.36f, 0.55f } });
        co_return;
    }
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::morning::m_serious_hall, .focus = { 0.5f, 0.4f }, .zoom = 1.2f, .tone = Tone::MONO });
    co_await kuni(Say { .text = "…", .at = Point { 0.8f, 0.2f }, .tailAt = Point { 0.62f, 0.4f } });
    // the silence: her hand stays on the pendulum
    panel({ .rect = { 0, 0.36f, 1, 0.26f }, .bg = img::morning::m_hand_pendulum2, .focus = { 0.5f, 0.4f }, .zoom = 1.2f, .tone = Tone::MONO, .silent = true });
    co_await beat();
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::morning::m_serious_hall, .focus = { 0.5f, 0.4f }, .tone = Tone::MONO });
    co_await kuni(Say { .text = "Ты сделал свой выбор. Я свой — тоже.", .at = Point { 0.82f, 0.16f }, .width = 0.3f, .tailAt = Point { 0.62f, 0.4f } });
    co_await kuni(Say { .text = "Я за тебя рада. Правда.", .at = Point { 0.18f, 0.72f }, .width = 0.28f, .tailAt = Point { 0.38f, 0.5f } });
}

}   // namespace

Scene<finale_act::morning::Final> c8Final(Ledger& L, const crisis::crisis::Result&, const beforeparty::invitation::Result& ch7) {
    using T = Thresholds;
    music("morning");
    page();
    // «тик идёт» over the swinging pendulum, not the still one (full-w7-H p36)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::morning::m_clock_swing, .focus = { 0.5f, 0.24f }, .tone = Tone::MONO });
    co_await narrate("Сквозь дом гудят кулеры. Его настоящая комната ждёт. Тик идёт.");   // whose «пора» (full-w7-G p31, both readers): his flat calls him back
    sound("clock_tick");
    co_await sfx("тик-так", Point { 0.84f, 0.68f }, 0.3f);   // right of the dial, on the dark doorway: by the cat it lay on his paws, the subject of the next box (w27 e p71)   // in: at 0.24 it ran off the page left (layout pass 2); the clock heard going, beside the dial
    co_await narrate("Кот подбирает лапы. Сейчас спрыгнет.", Point { 0.2f, 0.85f });   // the next page has him on the floor (wave w1 G#7); here he still sits on the clock (full-w5-G p31)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::morning::m_palms, .focus = { 0.5f, 0.5f } });
    KN_RECALLS(L, Moment::KUNI_ASKED_PAPIK_TO_HOLD_HER_EMPTY_HANDS, "«Как тогда: «подержи это»»: ch11 «Четыре пары»");
    co_await narrate("Она берёт его ладони. Как тогда: «подержи это».", Point { 0.89f, 0.1f }, 0.24f);   // to the right edge, off her forearm: the hands are the frame (w27 e p71)   // a ladder right to left, each a step lower: three on one level was a guess (layout pass 1)
    // only their hands: the tail to her right forearm, not up to the edge (it pointed at the clock above, w4 new p30)
    co_await kuni(Say { .text = "тебе пора, наверное", .at = Point { 0.14f, 0.13f }, .tailAt = Point { 0.3f, 0.22f } });   // top left beside her left forearm, level with the box on the right and read after it: between the forearms it lay on their inner edges, the gesture of the frame (w33 e p72)
    co_await narrate("Она не плачет. Она знает, что такое «его нет дома».", Point { 0.15f, 0.4f }, 0.28f);   // lower left: level with «тебе пора» it could be read first (w16 e)

    page();
    // faded like the page before: «края почти белые», then the colour came back in full (wave w1 G#7)
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::morning::m_hand_pendulum2, .focus = { 0.5f, 0.5f }, .tone = Tone::MONO });
    co_await kuni(Say { .text = "тебе сейчас надо что-то сказать. я подожду.", .at = Point { 0.81f, 0.117f }, .width = 0.28f, .tailAt = Point { 0.447f, 0.4f } });   // a column: the English strip (her line, so only the box) (w16 e)
    // her palm on the swinging pendulum: stopping or starting it? (w4 new p31) Said: it goes, she could stop it
    co_await narrate("Часы идут. Остановить — одно движение. Она ждёт.", Point { 0.833f, 0.75f }, 0.3f);
    // no «Она чего-то не помнит о нём»: she forgets nothing (docs/STORY.md «Провалов памяти нет»)

    const auto daughter = KN_WHY(L.bonds.papikPerceivesKuniAsDaughter >= T::seeBlockedDaughter);
    if (daughter) {
        // the last time in the game; he watches her from the hall, the camera: the trail goes down out of the frame
        // the thought, then the line said aloud: one thought balloon read as if she heard «я вижу ребёнка», and her calm
        // «без обиды» a page later made no sense (full-w7-G p57/p58, both readers)
        co_await papik(Say { .text = "«Я тебя вижу». Нет. Я вижу ребёнка.", .kind = BubbleKind::THOUGHT, .at = Point { 0.85f, 0.917f }, .width = 0.26f, .tailAt = Point { 0.95f, 1.05f } });   // right of her legs, the trail short off the bottom (full-w6-G p57: it lay on her shoes)
        co_await papik(Say { .text = "…иди спать, киса", .at = Point { 0.2f, 0.92f }, .width = 0.3f, .tailAt = Point { 0.1f, 1.05f } });
    }
    // no fake choice (the author, 2026-11-15): «…ты моё чудо» exists only for the daughter, «я тебя вижу» only for her;
    // the one line left is said without a menu
    std::vector<Option<finale_act::morning::Final>> opts;
    if (daughter) {
        opts.push_back({ .text = "«я тебя вижу»", .pick = finale_act::morning::FinalSee {}, .visible = false, .crossedOut = true });   // the road he has just closed: she would hear «дочка»
        opts.push_back({ .text = "«…ты моё чудо»", .pick = finale_act::morning::FinalMiracle {} });
    } else {
        opts.push_back({ .text = "«я тебя вижу»", .pick = finale_act::morning::FinalSee {} });
    }
    // after the one-way ticket or the night with Yara he has already decided: «мне надо идти» is the only line left, said
    // without a menu (Q3 of the ch7 refactor)
    KN_IF(ch7.movedToNika() || ch7.yaraHome) {
        for (auto& o : opts) o.visible = false;
        opts.push_back({ .text = "«мне надо идти»", .pick = finale_act::morning::FinalWake {} });
    }
    const auto said = [&](const finale_act::morning::Final& only) {
        L.apply(only);
        return only;
    };
    const auto live = std::ranges::count_if(opts, &Option<finale_act::morning::Final>::visible);
    auto f = live > 1 ? co_await choose<finale_act::morning::Final>(L, std::move(opts)) : said(std::ranges::find_if(opts, &Option<finale_act::morning::Final>::visible)->pick);

    page();
    if (std::holds_alternative<finale_act::morning::FinalSee>(f)) {
        // «я тебя вижу» is the line of the game: a splash on his face (full-w7-G p33, both readers: a third of a page), in
        // the house, as the line is: m_his_face stands at the forged gate and the street (w2 G#12)
        panel({ .rect = { 0, 0, 1, 1 }, .bg = img::morning::papik_face_hall, .focus = { 0.5f, 0.4f }, .tone = Tone::MONO });   // the hall by the clock, not the fireplace (full-w5-G p33)
        // by his mouth, where the eye rests on the splash: up in the corner the quiet line was lost (full-w8-G p33)
        co_await papik(Say { .text = "я тебя вижу", .at = Point { 0.86f, 0.72f }, .tailAt = Point { 0.72f, 0.66f } });

        // then the palms on the paper itself: «края белеют до конца» drawn (the art fades to white, no frame), not only
        // said under a framed picture that stayed the same (full-w7-G p33, both readers); hers from the top, his (sleeves)
        // from the bottom (waves p, q: over the hands alone the stub tails didn't say whose)
        page();
        panel({ .rect = { 0, 0, 1, 0.2f }, .border = false });   // the paper above
        co_await kuni(Say { .text = "правда?", .at = Point { 0.75f, 0.425f }, .tailAt = Point { 0.36f, 1.4f } });
        panel({ .rect = { 0, 0.2f, 1, 0.6f }, .bg = img::morning::m_palms_white, .focus = { 0.5f, 0.5f }, .border = false, .silent = true });
        co_await beat();   // a click on the hands themselves (Story.NoPanelIsPassedByTheCamera)
        panel({ .rect = { 0, 0.8f, 1, 0.2f }, .border = false });   // and below
        co_await papik(Say { .text = "правда", .at = Point { 0.78f, 0.2f }, .tailAt = Point { 0.68f, -0.3f } });   // up: level with «Она мурчит…» it read in either order (w17 e)
        KN_IF(L.moments.has(Moment::KUNI_PURRED_ON_PAPIKS_LAP)) {
            soundLoop("kuni_nya", "kuni_purr_loop");
            co_await sfx("мрр…", Point { 0.489f, 0.325f });   // the purr heard, not only told (full-w7-G p33)
            // co_await narrate("Она мурчит. Тихо, как в тот первый вечер.", Point { 0.12f, 0.64f }, 0.2f);   // a column bottom left: the strip (w16 e)   // left of «правда.»: read after it
        }
        // co_await narrate("Края панелей белеют до конца.", Point { 0.25f, 0.8f }, 0.42f);
    } else if (std::holds_alternative<finale_act::morning::FinalWake>(f)) {
        // faded like the question page before it: a bright hall in colour over b&w hands, under «03:47», read as another
        // time of day (full-w5-H p38, both readers). 03:47 is the clock's minute, not the hour outside: «стрелки»
        // his line on his own face, read first (the right frame): tailed off the top of the page it went «into the void»
        // (full-w6-H p38, both readers)
        panel({ .rect = { 0.62f, 0, 0.38f, 0.42f }, .bg = img::morning::papik_face_hall, .focus = { 0.5f, 0.42f }, .zoom = 1.2f, .tone = Tone::MONO });
        co_await papik(Say { .text = "мне надо идти.", .at = Point { 0.5f, 0.92f }, .width = 0.8f, .tailAt = Point { 0.5f, 0.82f } });   // one row under his chin
        panel({ .rect = { 0, 0, 0.62f, 0.42f }, .bg = img::morning::m_hand_pendulum2, .focus = { 0.5f, 0.4f }, .tone = Tone::MONO });
        co_await kuni(Say { .text = "знаю.", .at = Point { 0.55f, 0.133f }, .tailAt = Point { 0.45f, 0.22f } });
        // co_await narrate("Её ладонь уже на маятнике. Стрелки — на 03:47.", Point { 0.217f, 0.2f }, 0.38f);   // the art before it already shows her there (n_jump_nika)
        sound("clock_start");
        KN_IF(ch7.movedToNika()) {
            co_await herChoice(L, ch7);
            co_return f;
        }
        // her two lines on her own face: tailed up into the hands, «будильник меня разбудит» read as his (w3 H#3, full-w5-H
        // p38, full-w6-H p38: both readers again): «свой будильник на три четырнадцать» says whose (the real Kuni's line)
        panel({ .rect = { 0, 0.42f, 1, 0.3f }, .bg = img::morning::m_serious_hall, .focus = { 0.5f, 0.4f }, .tone = Tone::MONO });
        co_await kuni(Say { .text = "иди. часы подержу.", .at = Point { 0.84f, 0.2f }, .tailAt = Point { 0.62f, 0.4f } });
        co_await kuni(Say { .text = "у меня свой будильник на три четырнадцать. первой напишу.", .at = Point { 0.18f, 0.6f }, .width = 0.36f,   // up and wider: it hung onto the box in the row below (layout pass 1)
                            .tailAt = Point { 0.38f, 0.5f } });
        panel({ .rect = { 0, 0.72f, 1, 0.28f }, .bg = img::morning::m_palms, .focus = { 0.5f, 0.6f }, .zoom = 1.3f, .tone = Tone::MONO });
        // the stop said: «часы идут» a page before, then «часы стоят» with nobody stopping them read as a contradiction
        // (full-w8-H p37→38, both readers)
        co_await narrate("Она останавливает маятник. Часы стоят не потому, что он не решил. А потому, что она ждёт.", Point { 0.22f, 0.5f }, 0.42f);   // wider and lower: off the bubble above (layout pass 1)
    } else {
        panel({ .rect = { 0, 0, 1, 1 }, .bg = img::morning::m_serious_hall, .focus = { 0.5f, 0.4f }, .tone = Tone::MONO });   // at the clock: the hall, not the porch (wave w1 G#3)   // «одними глазами»: her face, not the hands
        co_await papik(Say { .text = "…Куни. ты моё чудо.", .at = Point { 0.85f, 0.05f }, .tailAt = Point { 1.05f, 0.14f } });   // her name: he is off the panel, the tail alone did not say whose (wave s); short off the right edge, not up out of the page (full-w8-G p58)
        co_await narrate("Она не улыбается. Смотрит спокойно, без обиды. Долго.", Point { 0.867f, 0.2f });   // the art: calm empty eyes, not a smile (n_baby, both)
        co_await kuni(Say { .text = "я сама кого хочешь воспитаю~", .at = Point { 0.683f, 0.767f }, .tailAt = Point { 0.5f, 0.4f } });
    }
    co_return f;
}

}   // namespace story

KN_SANDBOX(c8_final) {
    story::Ledger L;
    L.moments.add(story::Moment::KUNI_ASKED_PAPIK_TO_HOLD_HER_EMPTY_HANDS);   // ch11 before
    co_await story::c8Final(L, story::crisis::crisis::Result {}, story::beforeparty::invitation::Result {});
}
