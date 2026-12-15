// 8.3 «Тут хорошо. Тут ты»: the porch steps by the fence, where she sat in chapter 1. The only time in the chapters the
// POV shifts to her for a panel. The study window shows the macbook screen: the page of this very game.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/06_finale/03_morning/Images.h"

using namespace kn;

namespace story {

namespace {

/// The Friday he called Yara, she asked «а меня ты спросил…?» (finale_act::friday::AskedHer, 06_finale/01_friday/Friday.cpp askedHer):
/// on the porch, about trust, she names his answer. Her lines: the real Kuni (kuni_proxy, 2026-12-09), cut to the bubbles.
Scene<> fridayRecalled(bool apologized) {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::morning::m_serious_name, .focus = { 0.5f, 0.4f } });
    if (apologized) {
        co_await kuni(Say { .text = "Ты извинился в пятницу.", .at = Point { 0.85f, 0.15f }, .width = 0.22f, .tailAt = Point { 0.66f, 0.32f } });
        co_await kuni(Say { .text = "Первый раз реально признал, что мог спросить, а не поставить перед фактом.", .at = Point { 0.84f, 0.62f }, .join = true, .width = 0.26f, .tailAt = Point { 0.85f, 0.15f } });   // under the first, on the gate: across to the left the tail cut her face
    } else {
        co_await kuni(Say { .text = "Ты не спросил.", .at = Point { 0.85f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.66f, 0.32f } });
        co_await kuni(Say { .text = "И до сих пор не понял, почему это было важно.)", .at = Point { 0.84f, 0.6f }, .join = true, .width = 0.24f, .tailAt = Point { 0.85f, 0.15f } });
    }
    // the two of them on the steps: her last word, or the pause after hers
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::morning::m_porch_fence, .focus = { 0.45f, 0.5f }, .zoom = 1.3f, .silent = !apologized });
    if (!apologized) {
        co_await beat();
        co_return;
    }
    co_await kuni(Say { .text = "Мне этого было достаточно.)", .at = Point { 0.16f, 0.2f }, .width = 0.22f, .tailAt = Point { 0.36f, 0.25f } });
}

}   // namespace

Scene<> c8Porch(const Ledger& L, const beforeparty::invitation::Result& ch7) {
    music("morning");
    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::morning::m_porch_fence, .focus = { 0.5f, 0.5f } });
    co_await narrate("Крыльцо. То самое, где она сидела в первый вечер.", Point { 0.8568f, 0.2058f });
    // each by its speaker: she sits on his right (FaceZoneTest SIDE)
    co_await papik(Say { .text = "тут хорошо", .at = Point { 0.56f, 0.09f }, .tailAt = Point { 0.62f, 0.3f } });   // right over his head: the engine keeps a tail short, from the middle it ended in the gap between them (full-w6-G p27)   // he sits on the right, she on the left
    co_await kuni(Say { .text = "ну тут ты))", .at = Point { 0.18f, 0.3f }, .tailAt = Point { 0.36f, 0.45f } });

    // her thoughts over two frames of her face: four clouds on a quarter of the page were a pile (BubbleCrowdTest)
    const auto& face = img::morning::m_serious_name;
    panel({ .rect = { 0, 0.42f, 1, 0.3f }, .bg = face, .focus = { 0.5f, 0.4f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "я его не звала, он сам", .kind = BubbleKind::THOUGHT, .at = Point { 0.867f, 0.27f }, .tailAt = Point { 0.695f, 0.3778f } });   // higher: in English the cloud below hid its last line (w14 d)
    co_await kuni(Say { .text = "перестанет решать — и часы встанут", .kind = BubbleKind::THOUGHT, .at = Point { 0.833f, 0.78f }, .tailAt = Point { 0.7133f, 0.5501f } });   // lower, apart from the cloud above (w14 d)
    co_await kuni(Say { .text = "у меня нет другого выбора, кроме как довериться.", .kind = BubbleKind::THOUGHT, .at = Point { 0.19f, 0.66f }, .width = 0.36f, .tailAt = Point { 0.33f, 0.5f } });

    panel({ .rect = { 0.45f, 0.72f, 0.55f, 0.28f }, .bg = face, .focus = { 0.3f, 0.4f }, .zoom = 1.5f });   // her face on the right, the thought beside it
    // the real Kuni's (2026-12-03), one thought for every hug answer: «мы ж договорились» was only in one of them; two clouds,
    // one column ran off the page bottom: the first over the frame above, low left of her face
    co_await kuni(Say { .text = "но… я выбираю это. осознанно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.45f }, .width = 0.55f, .tailAt = Point { 0.586f, 0.5427f } });

    panel({ .rect = { 0, 0.72f, 0.45f, 0.28f }, .bg = img::morning::study_nobody_morning, .focus = { 0.75f, 0.5f } });   // by morning light, as the porch; nobody in it: they are on the porch (n_*: «кто в кабинете?»)
    co_await narrate("В окне кабинета горит экран макбука. На нём страница: эта же.", Point { 0.31f, 0.22f }, 0.62f);   // up over the window, its top out of the frame: auto-placed lower its English lay on the laptop it names (w27 e p67)
    if (ch7.askedHer) co_await fridayRecalled(ch7.apologizedForYara());
}

}   // namespace story

KN_SANDBOX(c8_porch) { co_await story::c8Porch(story::Ledger {}, story::beforeparty::invitation::Result {}); }

/// The Friday he called Yara and owned up to not asking her first («Утро» recalls it).
KN_SANDBOX(c8_porch_friday_sorry) { co_await story::c8Porch(story::Ledger {}, story::beforeparty::invitation::Result { .askedHer = story::finale_act::friday::AskedSorry {} }); }

/// The same Friday, «а если б спросил — ты бы запретила?».
KN_SANDBOX(c8_porch_friday_forbid) { co_await story::c8Porch(story::Ledger {}, story::beforeparty::invitation::Result { .askedHer = story::finale_act::friday::AskedForbid {} }); }
// Kuni was here 😸
