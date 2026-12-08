// 5.7б «Перегиб»: the jab that goes one too far. She jokes about the girls, about the cold shower, about his loneliness; he is
// tired and it shows. Nobody quarrels. It is the first time he does not play back (the seed of the crisis: she will push,
// he will tire, and she will not know why). docs/characters/kuni/README.md, «5+ глава».
#include "story/02_world/04_care/Scenes.h"
#include "story/03_memory/04_edge/Edge.h"
#include "story/02_world/05_second_week/Images.h"

using namespace kn;

namespace story {

Scene<> ch5Overdo(Ledger& L) {
    page(Transition::FADE);   // time passes (w15: другой день, после субботы)
    // all in the study by day, she at his shoulder (wave 1 D: the door and the floor of Vera's room, not open yet, and a
    // black-haired him); «с Никой» — the reader has four women by now and needs the name
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::second_week::overdo_study, .focus = { 0.5208f, 0.4032f }, .zoom = 1.1041f });
    co_await narrate("Третий час подряд за ноутом.", Point { 0.85f, 0.1522f }, 0.3f);   // «подряд»: «третий час» read as 3 a.m. by a light window; a column, not a strip (w20 c reader)
    // her jab clearly under the box: at 0.325 its top stood above it and it was read first (layout pass 1)
    // layout pass 2: on her side, under the box: from the left its tail ended in his head
    // split in two (reader review w11 c, both: eight lines in one cloud by her cheek)
    // her flirt with «~» only when she is close to him (Thresholds::loveSlipBond); cool, she oversteps in her own words,
    // without the flirt (the real Kuni, 2026-12-08)
    const bool flirt = KN_WHY(L.bonds.papikBondToKuni >= Thresholds::loveSlipBond);
    co_await kuni(Say { .text = flirt ? "снова с Никой переписываешься?" : "с Никой переписываешься?", .at = Point { 0.325f, 0.2f }, .width = 0.27f, .tailAt = Point { 0.6375f, 0.3375f } });   // off her cheek (w12 f)
    co_await kuni(Say { .text = flirt ? "сам придумал, сам представил, сам возбудился?" : "ты вообще когда-нибудь спишь или только выдумываешь себе проблемы?", .at = Point { 0.1925f, 0.7f }, .join = true, .width = 0.325f, .tailAt = Point { 0.3125f, 0.225f } });   // wider, so short: at 0.28 the Russian column (a syllable a line) rose over the box and ran down over the seam (layout pass 3); a bit narrower, it read as a strip (w13 c); up into the first one, no tail of its own: in English they stood apart with two tails (w16 c); lower: its first Russian line sat on the joint (w17 c)

    panel({ .rect = { 0.5f, 0.4f, 0.5f, 0.3f }, .bg = img::second_week::overdo_study, .focus = { 0.58f, 0.22f }, .zoom = 2.f });
    if (flirt) co_await kuni(Say { .text = "иди холодный душ прими~", .at = Point { 0.575f, 0.175f }, .tailAt = Point { 0.8125f, 0.475f } });   // over her, away from his head
    else co_await beat();   // she only looks over his shoulder
    // over his shoulder: it is Nika indeed. The seed of the full disk (E.9 `history | grep kinchik`, «это я ей место
    // забил. «влезет»»): read here as a chat, not as a clue (author 2026-12-02)
    panel({ .rect = { 0, 0.4f, 0.5f, 0.3f }, .bg = img::second_week::overdo_laptop, .focus = { 0.55f, 0.5f } });
    screen({ .kind = ScreenKind::CHAT, .title = "Ника", .notifications = {
        { .from = "Ника", .text = "вторая часть вышла. качай в 4к, ремукс", .time = "13:02" },
        { .from = "Ника", .text = "там 86 гигов, но оно того стоит" },
        mine("влезет") } }); screenArea({ 0.36f, 0.24f, 0.5f, 0.5938f });
    screenArea({ 0.36f, 0.24f, 0.5f, 0.6f });   // the part of the screen the half-width panel shows
    co_await papik(Say { .text = "Куня", .at = Point { 0.2f, 0.12f }, .tailAt = Point { 0.125f, 0.3f } });   // clearly lower than her line across the gutter: level, «Куня» read first (w16 c)
    // co_await narrate("Не «НЕ НАЗЫВАЙ». Просто «Куня». Ровно.", Point { 0.325f, 0.75f });

    // her smirk freezes, a sweat drop (full-w8-D p. 30: «это страшнее» over two calm faces)
    panel({ .rect = { 0.4f, 0.7f, 0.6f, 0.3f }, .bg = img::second_week::overdo_study_frozen, .focus = { 0.66f, 0.35f }, .zoom = 1.8f });
    co_await kuni(Say { .text = "что? я же шучу.", .at = Point { 0.86f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.7f, 0.33f } });
    // he has switched the chat away: the torrent under it, silent (the seed of the full disk; its numbers add up with
    // E.9 in edge::disk, EdgeTest.TheDiskNumbersAddUp)
    panel({ .rect = { 0, 0.7f, 0.4f, 0.3f }, .bg = img::second_week::overdo_laptop, .focus = { 0.4774f, 0.4694f }, .zoom = 1.1041f });
    screen(screens::edge::terminal({ "$ torrent add " + AString(edge::disk::FILE), edge::disk::MOVIE, edge::disk::PROGRESS_AT_SEED, edge::disk::FREE_AT_SEED }, 13)); screenArea({ 0.36f, 0.24f, 0.36f, 0.6f });   // the rows on top, his line under them on the black
    screenArea({ 0.36f, 0.24f, 0.36f, 0.6f });
    co_await papik(Say { .text = "Я знаю. Просто я устал.", .at = Point { 0.375f, 0.8f }, .width = 0.6f, .tailAt = Point { 0.12f, 0.6f } });   // to his own head, not across to her
    // co_await narrate("Она ждёт, что он огрызнётся. Он не огрызается. Это страшнее.", Point { 0.475f, 0.75f }, 0.5f);
}

}   // namespace

KN_SANDBOX(ch5_overdo) {
    story::Ledger L;
    co_await story::ch5Overdo(L);
}

// she is close to him (papikBondToKuni ≥ loveSlipBond): her flirt, «иди холодный душ прими~»
KN_SANDBOX(ch5_overdo_close) {
    story::Ledger L;
    L.bonds.papikBondToKuni = story::Thresholds::loveSlipBond;
    co_await story::ch5Overdo(L);
}
