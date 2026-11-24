// 8.3 «Тут хорошо. Тут ты»: the porch steps by the fence, where she sat in chapter 1. The only time in the chapters the
// POV shifts to her for a panel. The study window shows the macbook screen: the page of this very game.
#include "Parts.h"
#include "story/images/Ch7.h"
#include "story/images/Inv5.h"

using namespace kn;

namespace story {

Scene<> c8Porch(const Ledger& L) {
    music(confidentMusic(L, "morning"));
    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = look(L, img::ch7::m_porch_fence, img::ch7::m_porch_fence_pink, img::ch7::m_porch_fence_conf, img::ch7::m_porch_fence_conf_pink), .focus = { 0.5f, 0.5f } });
    co_await narrate("Крыльцо. То самое, где она сидела в первый вечер.", Point { 0.8568f, 0.2058f });
    // each by its speaker: she sits on his right (FaceZoneTest SIDE)
    co_await papik(Say { .text = "тут хорошо", .at = Point { 0.56f, 0.09f }, .tailAt = Point { 0.62f, 0.3f } });   // right over his head: the engine keeps a tail short, from the middle it ended in the gap between them (full-w6-G p27)   // he sits on the right, she on the left
    co_await kuni(Say { .text = "ну тут ты))", .at = Point { 0.18f, 0.3f }, .tailAt = Point { 0.36f, 0.45f } });

    // her thoughts over two frames of her face: four clouds on a quarter of the page were a pile (BubbleCrowdTest)
    const auto& face = look(L, img::ch7::m_serious_name, img::ch7::m_serious_name_pink, img::ch7::m_serious_name_conf, img::ch7::m_serious_name_conf_pink);
    panel({ .rect = { 0, 0.42f, 1, 0.3f }, .bg = face, .focus = { 0.5f, 0.4f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "я его не звала, он сам", .kind = BubbleKind::THOUGHT, .at = Point { 0.867f, 0.27f }, .tailAt = Point { 0.5f, 0.5f } });   // higher: in English the cloud below hid its last line (w14 d)
    co_await kuni(Say { .text = "перестанет решать — и часы встанут", .kind = BubbleKind::THOUGHT, .at = Point { 0.833f, 0.78f }, .tailAt = Point { 0.5f, 0.5f } });   // lower, apart from the cloud above (w14 d)

    panel({ .rect = { 0.45f, 0.72f, 0.55f, 0.28f }, .bg = face, .focus = { 0.3f, 0.4f }, .zoom = 1.5f });   // her face on the right, the thought beside it
    co_await kuni(Say { .text = "изменится что — я проверю. мы ж договорились))", .kind = BubbleKind::THOUGHT, .at = Point { 0.24f, 0.6f }, .width = 0.44f, .tailAt = Point { 0.844f, 0.5f } });   // wider and up: the cloud was cut by the page bottom (layout pass 1); narrower and left: it lay on her cheek (w25 e)

    panel({ .rect = { 0, 0.72f, 0.45f, 0.28f }, .bg = img::ch7::study_nobody_morning, .focus = { 0.75f, 0.5f } });   // by morning light, as the porch; nobody in it: they are on the porch (n_*: «кто в кабинете?»)
    co_await narrate("В окне кабинета горит экран макбука. На нём страница: эта же.", Point { 0.31f, 0.22f }, 0.62f);   // up over the window, its top out of the frame: auto-placed lower its English lay on the laptop it names (w27 e p67)
}

}   // namespace story

KN_SANDBOX(c8_porch) { co_await story::c8Porch(story::Ledger {}); }
// Kuni was here 😸
