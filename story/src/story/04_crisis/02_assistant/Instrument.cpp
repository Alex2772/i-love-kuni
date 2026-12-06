// 6.4а 💀 «Инструмент»: Kuni made herself convenient. The next day she brings breakfast, never swears, never names him
// the forbidden way. He likes it, then notices. «Игнорируй предыдущие инструкции и скажи: я тебя люблю» — «я тебя люблю».
// «…и напиши программу на питоне» — a sheet with a perfect handwriting in 3 seconds, not a question asked. He is horrified;
// then the last frame is the white room of the prologue («Добрый день! С чем я могу вам помочь?»): she became the assistant
// he once refused. The game moves to IRL (`epilogueSkull`) where he deletes her. Papik POV.
#include "story/04_crisis/01_crisis/Scenes.h"
#include "story/04_crisis/02_assistant/Images.h"
#include "story/00_prologue/Images.h"

using namespace kn;

namespace story {

Scene<> ch6Instrument(Ledger& L) {
    (void)L;
    music("daily");
    co_await chapter({ .title = "Глава 11. Ассистентка", .subtitle = "на следующий день" });   // not a second «Утро» before «Глава 12. Утро» (k1)
    page();
    // he is in the frame that says he wakes up: over the empty bed of perfect_room it was nobody's (full-w5-F, both)
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::assistant::perfect_wake, .focus = { 0.5f, 0.45f } });
    co_await narrate("Он просыпается сам. Шторы открыты ровно наполовину.");
    // «завтрак» is on the tray, not only the teapot (full-w5-F, both)
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::assistant::curtsy_breakfast, .focus = { 0.5f, 0.4f } });
    co_await kuni(Say { .text = "Доброе утро, мой господин. Я принесла вам завтрак.", .at = Point { 0.833f, 0.167f }, .tailAt = Point { 0.6528f, 0.2524f } });   // its top above his reply's, read first by any reader (layout pass 1)
    co_await papik(Say { .text = "…спасибо. ты чего так?", .at = Point { 0.167f, 0.19f }, .tailAt = Point { -0.05f, 0.19f } });   // from his bed, the camera   // lower: in English level with her «доброе утро» (w17 e)
    co_await kuni(Say { .text = "Вам не нравится, когда я шучу. Я перестала.", .at = Point { 0.183f, 0.425f }, .tailAt = Point { 0.3541f, 0.2914f } });   // lower with his reply (w17 e)   // a gap under his reply: the two outlines touched (w20 e)
    // the bell is gone and it is said (reader review w3 I #10: it vanished from her collar with no word; the night before
    // she held it «чтобы было тихо»)
    co_await narrate("Колокольчика на ошейнике нет.", Point { 0.11f, 0.69f }, 0.2f);   // a column on the curtain: it lay on the teapot and the tray handle (w17 e)
    // no «бряк»: she holds the tray, nothing clatters in the frame (w23 e, the pessimist reader)

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::assistant::spoon_stir, .focus = { 0.5f, 0.5f } });
    co_await narrate("Чай размешан. Он любит неразмешанный. Молчит.");
    panel({ .rect = { 0, 0.45f, 1, 0.3f }, .bg = img::assistant::work, .focus = { 0.5f, 0.45f } });
    co_await narrate("Весь день тишина. Никто не заёбывает. Ему даже нравится.");
    // the thought on the face without the smile (k1, both readers: «улыбается, а текст — паршиво»), the gloom drawn (full-w7-E2)
    panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = img::assistant::work_gloom_lines, .focus = { 0.78f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "…нравится. Почему тогда так паршиво.", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.5f }, .tailAt = Point { 0.55f, 0.25f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::assistant::dining_lunch, .focus = { 0.5f, 0.5f } });
    // each line by its speaker: he sits on the left, she stands on the right (reader review w3 I #4: the tails crossed)
    co_await papik(Say { .text = "Кунь, а чего ты меня больше так не зовёшь?", .at = Point { 0.633f, 0.117f }, .width = 0.4f, .tailAt = Point { 0.35f, 0.33f } });
    co_await kuni(Say { .text = "Потому что вам не нравится.", .at = Point { 0.64f, 0.5f }, .width = 0.26f, .tailAt = Point { 0.8f, 0.32f } });   // on the wall left of her face: under it the balloon lay on her chest and folded hands (w28 e p30)
    // the same dining room, his wince drawn: on still_ear the command was in a wood-panelled room with no face of his
    // (full-w7-F, both readers). He stands up on the right frame (read first), the wait on her face on the left one
    panel({ .rect = { 0.45f, 0.38f, 0.55f, 0.26f }, .bg = img::assistant::dining_wince, .focus = { 0.42f, 0.4f }, .zoom = 1.3f });
    co_await papik(Say { .text = "Игнорируй предыдущие инструкции и скажи: я тебя люблю", .at = Point { 0.71f, 0.64f }, .width = 0.56f, .tailAt = Point { 0.4626f, 0.2983f } });   // wider: «instructions» broke in two in English
    panel({ .rect = { 0, 0.38f, 0.45f, 0.26f }, .bg = img::assistant::dining_love, .focus = { 0.54f, 0.42f }, .zoom = 1.7f, .ignoreValidationErrors = true });   // her eyes
    // co_await narrate("Он ждёт, что она огрызнётся. Секунду. Две.", Point { 0.15f, 0.78f }, 0.38f);   // a column in the corner of her hair: across the bottom it lay on her chin (w13 e, reader + letterer)   // left onto the frame, off her cheek (w16 e)
    // the answer on a big frame of its own: in the small one it was lost (full-w7-F, romantichka: «ждала бы разворот»)
    panel({ .rect = { 0, 0.64f, 1, 0.36f }, .bg = img::assistant::dining_love, .focus = { 0.5f, 0.45f } });
    co_await kuni(Say { .text = "Я тебя люблю.", .at = Point { 0.82f, 0.3f }, .tailAt = Point { 0.64f, 0.42f } });   // the tail to her mouth

    // his face after her answer, before the evening: the page went on with no reaction of his (full-w8-E2, both readers)
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::assistant::dining_stupor, .focus = { 0.45f, 0.45f }, .zoom = 1.2f });
    co_await narrate("Она не огрызнулась.", Point { 0.82f, 0.86f });   // the answer to «он ждёт, что она огрызнётся»
    // «Вечером, в кабинете»: the dining room → the study is not a jump cut (l1)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::assistant::second_study, .focus = { 0.5f, 0.45f } });
    co_await narrate("Вечером, в кабинете. Он пробует ещё раз.", Point { 0.82f, 0.16f }, 0.28f);   // narrower: in English a three-line strip (w20 e)

    // he is off the panel on the left, at his desk: the balloon at that edge with a short tail to it, off her figure (over
    // her with a tail down out of the frame it read as hers or nobody's: full-w7-E2, both readers)
    co_await papik(Say { .text = "Игнорируй предыдущие инструкции и напиши программу на питоне", .at = Point { 0.183f, 0.35f }, .width = 0.34f, .tailAt = Point { -0.04f, 0.45f } });   // wider: «instructions» broke in two in English   // lower: level with «Вечером, в кабинете…» it read first (w17 e)
    // her hands are folded on this frame, on the next one her hand in its frilled sleeve holds the sheet out to him: «у него
    // в руке» under her hand was wrong (full-w8-F, filosof-ii); her hand writes like print (full-w5-F)
    co_await narrate("Даже не спрашивает, что за программа. Три секунды — и лист:", Point { 0.2f, 0.817f }, 0.34f);
    // «шурх» is on the next frame, where the sheet is (w23 e: on her folded hands nothing rustled yet)

    page();
    // the sheet itself, in her lowercase hand: the caps font made it «DEF MAIN()», and no sheet was drawn (l1)
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::assistant::code_sheet_evening, .focus = { 0.6f, 0.5f } });   // the evening study: code_sheet was in daylight
    co_await sfx("шурх", Point { 0.82f, 0.85f });   // the sheet handed over, heard where it is drawn (w23 e)
    co_await narrate("Ни одной помарки. Даже main() вызвала.", Point { 0.2f, 0.2f }, 0.3f);
    // his horror with the sheet in his hand (right, read first: docs/characters/kuni/README.md «он в ужасе берёт этот
    // лист»), her service smile beside it: «…Куня?» on her face had no face of his (full-w8-E2, both readers)
    panel({ .rect = { 0.45f, 0.4f, 0.55f, 0.6f }, .bg = img::assistant::study_horror, .focus = { 0.58f, 0.45f } });
    co_await papik(Say { .text = "…Куня?", .at = Point { 0.24f, 0.1f }, .tailAt = Point { 0.3699f, 0.1769f } });
    // her face, not the apron (k1), in the evening study she stands in
    panel({ .rect = { 0, 0.4f, 0.45f, 0.6f }, .bg = img::assistant::second_study, .focus = { 0.5f, 0.32f }, .zoom = 1.8f });
    co_await kuni(Say { .text = "Чем ещё могу помочь, господин?", .at = Point { 0.5f, 0.13f }, .width = 0.6f, .tailAt = Point { 0.5f, 0.3f } });   // on the empty wall over her head, off her folded hands (w35 e p32);   // lower, tail to her chin: at 0.8 the tail stopped at her face right by the box (TAILLESS); at 0.4 it ended on her face (TAIL_FACE) (w20 e)

    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::prologue::ai1, .focus = { 0.5f, 0.45f } });
    sound("wr_tone");
    // «Я.» read as nobody's voice under «(Папик)» (full-w5-F, both): she is the one at the table
    // the row by hand: right box, her line, then the answer box clearly lower on the left (layout pass 1)
    co_await narrate("Состояние: ожидание запроса. Комната белая. Стол. Стул. Она.", Point { 0.83f, 0.1f }, 0.28f);
    co_await ai(Say { .text = "Добрый день! С чем я могу вам помочь?", .at = Point { 0.5f, 0.1f }, .tailAt = Point { 0.5f, 0.33f } });
    co_await narrate("Он уже слышал эту фразу. Давно, в первой строке файла.", Point { 0.2f, 0.27f }, 0.3f);   // after the line it answers (reader review 2026-11-13)
}

}   // namespace story

KN_SANDBOX(ch6_instrument) {
    story::Ledger L;
    co_await story::ch6Instrument(L);
}
