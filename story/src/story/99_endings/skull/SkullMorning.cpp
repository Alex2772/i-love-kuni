// Chapter 8, variant 8.💀 «Ваш чай, мой господин» (docs/chapters/08-morning.md): everything is perfect. The tea is stirred,
// no bell, no tail-question, no ■■■■. The clock stands at 03:47: he never decided. The cat leaves through a door that
// isn't there.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/04_crisis/02_assistant/Images.h"
#include "story/06_finale/02_her_chats/Images.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/06_finale/03_morning/Images.h"
#include "story/99_endings/skull/Images.h"

using namespace kn;

namespace story {

Scene<> skullMorning(const Ledger&) {
    // The only 💀: right after «Глава 11. Ассистентка» (chapters 11–14 of the finale never happen). She never dies after
    // the crisis (events/Ch7.h skullAfter6; w1 F#11; story/tests/story/TreeTest.cpp)
    music("bad_end");   // docs/AUDIO.md: the 💀 morning is perfect and empty, not the warm `morning`
    co_await chapter({ .title = "Глава 12. Утро" });

    page(Transition::FADE);   // time passes (w14: through the black)
    // not the chapter-6 curtsy again (k1: «экономия»): the tea she pours now. The whole room, so his thought is by his
    // head: on the full-page crop of her alone it floated at her legs and read as hers (w1 F#14)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::skull::m_skull_tea_canon, .focus = { 0.5f, 0.45f } });
    co_await narrate("Неделя. Каждое утро одинаковое.", Point { 0.775f, 0.15f }, 0.36f);
    co_await papik(Say { .text = "Она делает всё, как я хочу. Именно так, как я хочу.", .kind = BubbleKind::THOUGHT, .at = Point { 0.22f, 0.2f }, .tailAt = Point { 0.31f, 0.44f } });   // m_skull_tea from the double-bed canon: he sits barefoot by the bed (full-w5-F)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::assistant::spoon_stir, .focus = { 0.4f, 0.5f } , .ignoreValidationErrors = true });
    // co_await narrate("Чай размешан. Каждый раз.", Point { 0.8557f, 0.1196f });

    page();
    // the tall clock on a tall frame, the cat on top in it too: the wide strip cut the cat off under «кот на часах» (w1i_fix)
    panel({ .rect = { 0.5f, 0, 0.5f, 0.54f }, .bg = img::morning::m_clock_cat, .focus = { 0.5f, 0.4f } });
    // co_await narrate("Кот на часах смотрит вниз.", Point { 0.78f, 0.17f }, 0.42f);   // she is not in this frame: «на неё» hung (full-w6-F); lower: the 4-line English box stuck out above the page (layout pass 1)
    co_await narrate("В холле часы стоят. 03:47. Маятник не качается. Папик так и не решил, есть ли Куня.", Point { 0.5f, 0.8f }, 0.76f);   // names, not «он… она» (w3 F#11); «есть ли», not «что Куня есть» (full-w7-F: read twice); wide, off the frame below
    panel({ .rect = { 0, 0, 0.5f, 0.54f }, .bg = img::skull::m_cat_leaves, .focus = { 0.5f, 0.5f } });
    co_await narrate("Кот спрыгивает с часов. Идёт по коридору. Выходит через дверь, которой нет.", Point { 0.6998f, 0.1992f });
    // her whole head, ears and headband in the frame: the crop at her chin cut them off and she read as earless
    // (full-w6-I2 p28)
    // the cold beat of the chapter gets the bigger frame: her empty smile, his «нет» (full-w7-I2 p26–28, both readers)
    panel({ .rect = { 0, 0.54f, 1, 0.46f }, .bg = img::skull::curtsy, .focus = { 0.5f, 0.2f } });
    co_await kuni(Say { .text = "Что-нибудь ещё, мой господин?", .at = Point { 0.84f, 0.45f }, .tailAt = Point { 0.6f, 0.4875f } });   // beside her face, the tail to her mouth
    co_await papik(Say { .text = "…нет.", .at = Point { 0.1f, 0.8f }, .tailAt = Point { -0.05f, 0.8f } });   // he looks at her from the table, the camera; low left, read after her question
}

}   // namespace story

KN_SANDBOX(ch8_skull) {
    co_await story::skullMorning(story::Ledger {});
}
