// 4.7 «Жаль не настоящая» ⭐: not a choice, the text appears by itself. The toast «Куни это запомнит.» is always there.
// Then ⭐ Ch4NotReal («что дальше»).
#include "story/02_world/01_wedding/Scenes.h"
#include "story/01_meeting/03_list/Common.h"
#include "story/02_world/02_workshop/Images.h"

using namespace kn;

namespace story {

namespace {

Scene<> noticed() {
    page();
    panel({ .rect = { 0, 0, 1, 0.35f }, .bg = img::workshop::door_knock_sweat, .focus = { 0.5f, 0.3f } });   // his face in the strip
    co_await papik(Say { .text = "…бля", .kind = BubbleKind::THOUGHT, .at = Point { 0.875f, 0.1154f }, .tailAt = Point { 0.7125f, 0.2125f } });
    // co_await narrate("Он идёт к её двери. Стучит. Она не отвечает.", Point { 0.8672f, 0.45f });
    sound("door");
    // two knocks down the dark wall by the door: the one wide «тук. тук.» (EN «KNOCK. KNOCK.») ran onto his face (w12 c EN)
    co_await sfx("тук.", Point { 0.16f, 0.24f });
    co_await sfx("тук!", Point { 0.24f, 0.5f });   // spelled differently: the second knock, not the first again (RepeatedSfxTest)
    co_await papik(Say { .text = "Кунь. Я хуйню сказал.", .at = Point { 0.8f, 0.6f }, .width = 0.28f, .tailAt = Point { 0.56f, 0.45f } });   // wider and higher: the four English lines ran out of the strip bottom (layout pass 2); right of his head on his back, off his knocking fist, short tail to his mouth (w13 c)
    // the art has her at the open door: «из комнаты» read as through a closed one (reader wave w5-C, both readers)
    // co_await narrate("Тишина. Потом дверь приоткрывается. Тихо:", Point { 0.1897f, 1.3487f }, 0.225f);
    panel({ .rect = { 0, 0.35f, 1, 0.65f }, .bg = img::workshop::kuni_wet_room, .focus = { 0.5f, 0.45f } });
    co_await kuni(Say { .text = "ты правду сказал.", .at = Point { 0.17f, 0.2f }, .tailAt = Point { 0.3338f, 0.229f } });   // up to her mouth, on the window: at her chest it was far from her (w17 c)   // by her face on the window: from the bottom corner the tail ran across the frame (layout pass 2)
}

Scene<> notNoticed(const Ledger& L) {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::workshop::cat_mantel, .focus = { 0.5f, 0.5f } });
    // Nika is in his phone by now on every road (Barsuk forwards her when he never wrote, NikaCall.cpp); Mei only if he
    // answered her in ch4 (MeiSilence clamps her bond to 0)
    KN_IF(L.bonds.papikBondToMei >= Thresholds::meiWrites) {
        co_await narrate("Он допивает чай. Открывает телефон: Мэй, Ника. Пишет что-то смешное.", Point { 0.8469f, 0.2254f });
    } else {
        co_await narrate("Он допивает чай. Открывает телефон: Ника. Пишет что-то смешное.", Point { 0.8469f, 0.2254f });
    }
    co_await narrate("В заметках, под списком из тринадцати пунктов, он дописывает. Не думая.", Point { 0.15f, 0.75f });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::workshop::cat_mantel, .focus = { 0.5f, 0.5f }, .zoom = 1.8f });   // close-up: the page was short
    co_await sfx("14. настоящая", Point { 0.4375f, 0.8234f });
}

}   // namespace

Scene<world::workshop::NotReal> ch4NotReal(Ledger& L) {
    // the almost-kiss (EDITS «Романтическая ветка», step 4): she on the rug with the towel, he leans in, and then the phrase breaks out.
    // So it is not a drunk stupidity but the brake he puts on himself, and it hurts twice as much
    page();
    panel({ .rect = { 0, 0, 1, 0.62f }, .bg = img::workshop::fireplace_lean, .focus = { 0.5f, 0.5f } });
    // co_await narrate("Она сидит на ковре, полотенце на мокрых волосах. Он наклоняется к ней. Ближе, чем надо.", Point { 0.85f, 0.12f }, 0.3f);
    co_await kuni(Say { .text = "я жду~", .at = Point { 0.2f, 0.8f }, .tailAt = Point { 0.3f, 0.65f } });
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::workshop::fireplace_lean, .focus = { 0.17f, 0.5f } });
    co_await narrate("И тут он говорит. Не то.", Point { 0.2f, 0.8f }, 0.3f);

    page();
    // his line on his own frame, alone in the wide strip: on her close-up with the tail off the border it read as hers
    // (reader wave w5-C, both readers: «первую секунду кажется, что это говорит она»)
    // the line on a wide strip, the blow on her: a full-width close-up of the frozen towel with focus lines, the biggest
    // frame of the page (reader wave w8-C: the line itself was big, but nothing hit; w7-C: it was a small strip)
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::workshop::fireplace_papik, .focus = { 0.6879f, 0.395f }, .zoom = 2.3546f, .ignoreValidationErrors = true });   // the zoom: checked by the author (2026-11-30)
    // закомментил - итак понятно по арту
    // co_await narrate("Он смотрит на неё. Ему хорошо. Говорит сам, без выбора, как будто так и надо:", Point { 0.8000f, 0.2185f });
    co_await papik(Say { .text = "Ахуенная ты тянка. Жаль не настоящая.", .at = Point { 0.3f, 0.4f }, .tailAt = Point { 0.55f, 0.35f } });   // nearer him: off at the fireplace its tail stopped short (w27 p33)
    music("fireplace");
    panel({ .rect = { 0, 0.34f, 1, 0.4f }, .bg = img::workshop::towel_freeze_gloom, .focus = { 0.47f, 0.4124f }, .zoom = 1.5847f });
    fx(Fx::FOCUS);
    // co_await narrate("Полотенце в её руках замирает.", Point { 0.88f, 0.11f }, 0.22f);   // right, off her fingertips on the towel (w16 c EN)
    // the cat first (right), her answer after it (left)
    panel({ .rect = { 0.5f, 0.74f, 0.5f, 0.26f }, .bg = img::workshop::cat_mantel, .focus = { 0.5011f, 0.4529f }, .zoom = 1.1041f });
    // co_await narrate("Кот на каминной полке открывает глаза.", Point { 0.7715f, 0.14f });
    remember(kuni, "Куни это запомнит.");   // always: the one toast on a line the player didn't pick
    // her answer on her own frame, not in the cat's (reader review w1-C: «…ага.» under the cat read as the cat's line),
    // and the smile is drawn: it doesn't reach the eyes
    panel({ .rect = { 0, 0.74f, 0.5f, 0.26f }, .bg = img::workshop::towel_smile, .focus = { 0.4642f, 0.4959f }, .zoom = 1.4628f });
    // her tail to her own mouth, short: from the far right it pointed at him in the armchair behind (w3-C, п. 6); right of
    // her chin, the caption under it on the left (passed zone)
    co_await kuni(Say { .text = "…ага", .at = Point { 0.85f, 0.85f }, .tailAt = Point { 0.6625f, 0.6f } });
    // co_await narrate("Улыбается. Уходит спать. Рано.", Point { 0.3f, 0.8f }, 0.56f);   // under her chin (w12 c EN)

    auto r = co_await pick<world::workshop::NotReal>(L, {
        { .text = "Заметить, что сказал", .pick = world::workshop::NotRealNoticed {} },
        { .text = "(не заметить; вписать в список: «14. настоящая»)", .pick = world::workshop::NotRealList14 {} },   // what he does, not «(не заметить)» alone (reports/choices_audit.md #35)
    });
    co_await match(r,
                   [](world::workshop::NotRealNoticed) { return noticed(); },
                   [&](world::workshop::NotRealList14) { return notNoticed(L); });
    co_return r;
}

}   // namespace story

KN_SANDBOX(ch4_not_real) {
    story::Ledger L;
    co_await story::ch4NotReal(L);
}

// he answered Mei in ch4: she is in his phone next to Nika
KN_SANDBOX(ch4_not_real_mei) {
    story::Ledger L;
    L.bonds.papikBondToMei = 2;
    co_await story::ch4NotReal(L);
}
