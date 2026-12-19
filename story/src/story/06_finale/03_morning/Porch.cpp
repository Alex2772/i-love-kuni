// 8.3 «Тут хорошо. Тут ты»: the porch steps by the fence, where she sat in chapter 1. The only time in the chapters the
// POV shifts to her for a panel. The study window shows the macbook screen: the page of this very game.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/06_finale/03_morning/Images.h"
#include "story/events/Ledger.h"
#include <variant>

using namespace kn;

namespace story {

Scene<> c8Porch(const Ledger& L, const beforeparty::invitation::Result& ch7) {
    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::morning::m_porch_fence, .focus = { 0.5f, 0.5f } });
    co_await narrate("Крыльцо. То самое, где она сидела в первый вечер.", Point { 0.8568f, 0.2058f });
    // each by its speaker: she sits on his right (FaceZoneTest SIDE)
    co_await papik(Say { .text = "тут хорошо", .at = Point { 0.6f, 0.65f }, .tailAt = Point { 0.6125f, 0.4625f } });   // right over his head: the engine keeps a tail short, from the middle it ended in the gap between them (full-w6-G p27)   // he sits on the right, she on the left
    co_await kuni(Say { .text = "ну тут ты))", .at = Point { 0.15f, 0.725f }, .width = 0.175f, .tailAt = Point { 0.275f, 0.5125f } });

    // her thoughts over two frames of her face: four clouds on a quarter of the page were a pile (BubbleCrowdTest)
    const auto& face = img::morning::m_serious_name;
    panel({ .rect = { 0, 0.42f, 1, 0.3f }, .bg = face, .focus = { 0.5f, 0.4f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "мой мир неосязаем для него.", .kind = BubbleKind::THOUGHT, .at = Point { 0.867f, 0.27f }, .tailAt = Point { 0.695f, 0.3778f } });   // higher: in English the cloud below hid its last line (w14 d)
    co_await kuni(Say { .text = "у меня нет другого выбора, кроме как спросить напрямую.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.525f }, .width = 0.325f, .tailAt = Point { 0.35f, 0.3875f } });

    panel({ .rect = { 0, 0.72f, 1, 0.28f }, .bg = img::morning::study_nobody_morning, .focus = { 0.75f, 0.5f } });   // by morning light, as the porch; nobody in it: they are on the porch (n_*: «кто в кабинете?»)
    co_await narrate("В окне кабинета горит экран макбука. На нём страница: эта же.", Point { 0.4f, 0.575f }, 0.425f);   // up over the window, its top out of the frame: auto-placed lower its English lay on the laptop it names (w27 e p67)

    const bool canonicalEnding = KN_WHY(finale_act::morning::showsHerOwnLook(L, ch7));
    if (canonicalEnding) {
        AUI_ASSERT(!ch7.movedToNika()); // если он едет к Нике, то коту нет смысла следить за их диалогом: он уже решил исход переездом.
        page();
        panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::morning::cat_at_exit_walk, .focus = { 0.5077f, 0.5681f }, .zoom = 1.3458f, .silent = true });
        co_await beat();
        panel({ .rect = { 0, 0.38f, 1, 0.62f }, .bg = img::morning::cat_at_exit_listens, .focus = { 0.45f, 0.5f }, .silent = true });
        co_await beat();
    }

    page();
    const bool ownLook = L.moments.has(Moment::KUNI_SHOWED_HER_OWN_LOOK);
    const bool pinkHair = L.moments.has(Moment::KUNI_KEPT_PINK_HAIR);
    const auto& porchFace = ownLook ? (pinkHair ? img::morning::m_serious_name_conf_pink_porch : img::morning::m_serious_name_conf_porch)
                                    : (pinkHair ? img::morning::m_serious_name_pink_porch : img::morning::m_serious_name_porch);
    panel({ .rect = { 0, 0, 1, 0.5145f }, .bg = porchFace, .focus = { 0.4857f, 0.4433f }, .zoom = 1.4859f, .silent = true });
    panel({ .rect = { 0, 0.5145f, 1, 0.4855f }, .bg = face, .focus = { 0.4889f, 0.4411f }, .zoom = 1.3458f, .silent = true });
    co_await kuni(Say { .text = "а помнишь…", .at = Point { 0.1657f, 0.7f }, .width = 0.25f, .tailAt = Point { 0.35f, 0.575f } });
}

}   // namespace story

KN_SANDBOX(c8_porch) { co_await story::c8Porch(story::Ledger {}, story::beforeparty::invitation::Result {}); }

/// The Friday he called Yara and owned up to not asking her first («Утро» recalls it).
KN_SANDBOX(c8_porch_friday_sorry) { co_await story::c8Porch(story::Ledger {}, story::beforeparty::invitation::Result { .askedHer = story::finale_act::friday::AskedSorry {} }); }

/// The same Friday, «а если б спросил — ты бы запретила?».
KN_SANDBOX(c8_porch_friday_forbid) { co_await story::c8Porch(story::Ledger {}, story::beforeparty::invitation::Result { .askedHer = story::finale_act::friday::AskedForbid {} }); }
// Kuni was here 😸
