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

Scene<> skullMorning(const Ledger& L, SkullCause cause) {
    // 💀 «Инструмент» comes right after «Глава 11. Ассистентка» (chapters 11–14 of the finale never happen), SELF_LOW after
    // «Глава 14. Пятница» (w1 F#11; story/tests/ChapterNumbersTest.cpp)
    music("bad_end");   // docs/AUDIO.md: the 💀 morning is perfect and empty, not the warm `morning`
    co_await chapter({ .title = cause == SkullCause::INSTRUMENT ? "Глава 12. Утро" : "Глава 15. Утро" });
    if (cause == SkullCause::SELF_LOW) {   // for «Инструмент» the perfect tea was already in chapter 6
        page();
        panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::morning::m_dry_window, .focus = { 0.5f, 0.45f } , .ignoreValidationErrors = true });
        co_await narrate("Утро. Дождь кончился. Солнце. Сад. Тишина.");
        // she stands right of the middle with the tray, he sits on the bed left of her; the tails to the heads of the
        // redrawn m_skull_tea (full-w5-F), not to the curtains; him as her world draws him, the undercut and the black
        // shirt: in a grey t-shirt with a plain cut he read as a stranger (full-w6-I2 p26, both readers). Her «Пожалуйста»
        // and the box on a closer frame of their own: on one frame it stood right of his «…спасибо» and ran off the
        // page, the box under it right of «…спасибо» too (passed zone)
        panel({ .rect = { 0, 0.4f, 1, 0.32f }, .bg = img::skull::m_skull_tea_canon, .focus = { 0.45f, 0.45f } });
        co_await narrate("Чай. Размешан. Ровно в той температуре, которую он любит.", Point { 0.74f, 0.13f }, 0.44f);
        sound("dishes");
        co_await sfx("цок", Point { 0.66f, 0.86f });   // the cup on the saucer (full-w8-I2 p26); not «звяк»: bell words are hers (TextLint)
        co_await kuni(Say { .text = "Ваш чай, мой господин.", .at = Point { 0.78f, 0.42f }, .tailAt = Point { 0.6243f, 0.5518f } });
        co_await papik(Say { .text = "…спасибо", .at = Point { 0.2f, 0.5f }, .tailAt = Point { 0.2838f, 0.6431f } });   // left of his head: on it the bubble hid him (w2 I#10)
        panel({ .rect = { 0, 0.72f, 1, 0.28f }, .bg = img::skull::m_skull_tea_canon, .focus = { 0.68f, 0.45f }, .zoom = 1.6f });   // on her: he is left of this crop
        co_await kuni(Say { .text = "Пожалуйста.", .at = Point { 0.62f, 0.18f }, .tailAt = Point { 0.42f, 0.35f } });
        co_await narrate("Нет колокольчика. Нет хвоста-вопроса. Нет ■■■■.", Point { 0.62f, 0.76f }, 0.34f);   // under her line, right of her, on the window
    }

    page(Transition::FADE);   // time passes (w14: through the black)
    if (cause == SkullCause::SELF_LOW) {
        // her fading shown, not named: the last weeks again, in grey, each time a little less of her (j1, both readers:
        // «угасание заявлено, но не показано»). Each moment in its own small frame, in the order they happened: the
        // boxes over three equal strips read as a retelling (full-w7-I2 p27, muzhik30: «маленькие кадры тех моментов»)
        // only what chapter 10 showed: the party is no longer in it (it is in the epilogues), the call with Irina is (wave r)
        const auto& cold = img::invitation::kuni_cold;
        if (fading(L)) {
            // the frames of chapter 10 themselves: the cut-off «а можно я сама решу» (FourCouples.cpp) and the «господин»
            // (Chapter7.cpp selfWarning), side by side, right first
            panel({ .rect = { 0.5f, 0, 0.5f, 0.32f }, .bg = img::invitation::phone_down, .focus = { 0.5f, 0.45f }, .zoom = 1.3f, .tone = Tone::MONO });
            // quotes, not a retelling: the pages are twenty back and the boxes said them again (full-w8-I2 p27, both readers)
            co_await narrate("Вечер. «а можно я сама решу, когда мне—»", Point { 0.5f, 0.8f }, 0.86f);   // under the phone, on the dark sill
            panel({ .rect = { 0, 0, 0.5f, 0.32f }, .bg = cold, .focus = { 0.5f, 0.2f }, .zoom = 1.5f, .tone = Tone::MONO });
        } else {
            panel({ .rect = { 0, 0, 1, 0.32f }, .bg = cold, .focus = { 0.5f, 0.2f }, .zoom = 1.3f, .tone = Tone::MONO });
        }
        // he heard it then, he did not see what it meant: not «заметил» and «не заметил» side by side (w1 I#3)
        co_await narrate("«Всё хорошо, господин». Он кивнул.", Point { 0.5f, 0.14f }, fading(L) ? 0.86f : 0.42f);   // over her head: her face sits low in the frame, under it the box lay on her chin
        panel({ .rect = { 0, 0.32f, 1, 0.3f }, .bg = img::invitation::phone_irl_kuni_hurt, .focus = { 0.51f, 0.45f }, .zoom = 1.3f, .tone = Tone::MONO });
        co_await narrate("Звонок Ирины. Ни слова.", Point { 0.8f, 0.5f }, 0.3f);   // the art has no Irina window (w1 I#4)
        // what this route showed, not the joy of the other one: on SELF_LOW the chats were a report (w2 I#1)
        panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = fading(L) ? img::invitation::kuni_chats_flat : img::her_chats::kuni_chats, .focus = { 0.5f, 0.62f }, .zoom = 1.6f, .tone = Tone::MONO });
        co_await narrate(fading(L) ? "«да. сдала. на четыре.» Для себя — ничего."
                                   : "«Сама сдала!» За чужих. Для себя — ничего.", Point { 0.8f, 0.2f }, 0.32f);
        // his thought now, over the grey memory of her: the trail leaves the frame, it is not her cloud
        co_await papik(Say { .text = "Она сама стала тише. Шаг за шагом. А я не заметил, с какого.", .kind = BubbleKind::THOUGHT, .at = Point { 0.22f, 0.7f }, .width = 0.34f, .tailAt = Point { -0.05f, 0.78f } });
    } else {
        // not the chapter-6 curtsy again (k1: «экономия»): the tea she pours now. The whole room, so his thought is by his
        // head: on the full-page crop of her alone it floated at her legs and read as hers (w1 F#14)
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::skull::m_skull_tea_canon, .focus = { 0.5f, 0.45f } });
        co_await narrate("Неделя. Каждое утро одинаковое.", Point { 0.775f, 0.15f }, 0.36f);
        co_await papik(Say { .text = "Она делает всё, как я хочу. Именно так, как я хочу.", .kind = BubbleKind::THOUGHT, .at = Point { 0.22f, 0.2f }, .tailAt = Point { 0.31f, 0.44f } });   // m_skull_tea from the double-bed canon: he sits barefoot by the bed (full-w5-F)
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::assistant::spoon_stir, .focus = { 0.4f, 0.5f } , .ignoreValidationErrors = true });
        // co_await narrate("Чай размешан. Каждый раз.", Point { 0.8557f, 0.1196f });
    }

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
    co_await story::skullMorning(story::Ledger {}, story::SkullCause::INSTRUMENT);
    co_await story::skullMorning(story::Ledger {}, story::SkullCause::SELF_LOW);
}
