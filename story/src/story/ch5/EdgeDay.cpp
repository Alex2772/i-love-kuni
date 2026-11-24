// E.1 «Хорошее утро», E.3 «Свидание, часть 1», E.6 «Свидание, часть 2» (docs/art/edge.md): Papik's good day,
// manga, IRL ONLY (author's rule: Kuni is in the loop and does not see him, so no mansion and no workshop here). Nika
// lives in Moscow: her best day is a walk through his city on a video call, they do not meet. Mei promises to fly in
// «next month» (the hook for her project in chapter 8). The girl of his route (Nika / Yara / Mei) writes first. He looks into the chat with Kuni:
// «прочитано 08:40» (she read it at once: her log in E.9 says so), silence, and he decides «занята, наверное». His side is
// cut between her loops: the player sees both, the characters only their own (15:09: his erased draft beside her log).
#include "Edge.h"
#include "story/images/Ch4.h"
#include "story/images/Edge.h"
#include "story/images/Prologue.h"

using namespace kn;
namespace sc = story::screens::edge;

namespace story {

Scene<> edgeMorning(edge::Route route) {
    pov(Pov::PAPIK);
    music("daily");
    page(Transition::FADE);   // time passes (w14: through the black)
    // closer on the phone: «прочитано 08:40», the finale rests on it, was too small to read (reader review w2 F)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::edge::phone_bed, .focus = { 0.47f, 0.45f }, .zoom = 1.5f });
    screen(sc::phone("08:40", { { .from = "→ кунь", .text = "доброе", .mine = true }, { "", edge::READ_AT_0840 } }));
    co_await narrate("Утро. Квартира. Выспался. Первый раз за неделю.", Point { 0.8518f, 0.1989f });
    sound("buzz");
    co_await papik(Say { .text = "О, прочитала. Щас ответит.", .at = Point { 0.72f, 0.8f }, .tailAt = Point { 0.6f, 0.68f } });   // his hand, his POV: the tail to his fingers on the phone: off the bottom it led to nobody (w20 d, both readers)

    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::edge::phone_bed, .focus = { 0.46f, 0.42f }, .zoom = 1.9f });   // close on the glass: at 1.2 her two messages were too small to read (w24 d)
    switch (route) {
        case edge::Route::NIKA:
            screen(sc::phone("08:52", { { "nika", "ты сегодня свободен?" }, { "nika", "покажи мне свой город. я ни разу не была" } }));
            co_await narrate("Ника пишет первой.", Point { 0.8782f, 0.0932f });
            break;
        case edge::Route::YARA:
            screen(sc::phone("08:52", { { "Яра", "мне на строительный за краской. поехали, донесёшь" } }));
            co_await narrate("Яра пишет первой. Она никогда никого не зовёт.", Point { 0.8699f, 0.1725f });
            break;
        case edge::Route::MEI:
            screen(sc::phone("08:52", { { "Мэй", "голосовое · 0:07" } }));
            co_await narrate("Мэй присылает голосовое. По-русски, с её мягким «р»: «у меня для тебя сюрприз)».", Point { 0.8496f, 0.2254f });
            break;
    }
    co_await papik(Say { .text = "Хороший день. Прямо хороший.", .kind = BubbleKind::THOUGHT, .at = Point { 0.81f, 0.62f }, .width = 0.3f, .tailAt = Point { 0.66f, 0.84f } });   // the trail to his hand: at the frame edge its dot hung in the page margin (w20 d)   // bottom left, after the message, a short trail out; to the frame edge, not the page margin (layout pass 3); lower and left, off the wrist of the hand with the phone (w17 d); right of his fingers on the monitors: low left it lay on his palm (w27 d + w28 d p. 42), up left on the phone clock
}

Scene<> edgeDate1(edge::Route route) {
    pov(Pov::PAPIK);
    music("daily");
    page();
    switch (route) {
        case edge::Route::NIKA:
            panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::edge::walk_call_nika, .focus = { 0.5f, 0.4f } });
            co_await narrate("Он показывает Нике свой двор.", Point { 0.85f, 0.1866f });
            co_await nika(Say { .text = "это что, ваш главный небоскрёб? пять этажей?", .at = Point { 0.3f, 0.13f }, .width = 0.24f, .tailAt = Point { 0.18f, 0.2f } });   // between the phone and his face, not on it (reader review w10 d, both readers)
            co_await papik(Say { .text = "девять. не позорь меня перед городом.", .at = Point { 0.29f, 0.47f }, .width = 0.28f, .tailAt = Point { 0.49f, 0.3f } });
            break;
        case edge::Route::YARA:
            panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::edge::market_yara, .focus = { 0.5f, 0.4f } });
            co_await narrate("Строительный рынок. Яра ставит ему на руки банку за банкой и молча ждёт, когда он скажет «тяжело».", Point { 0.833f, 0.6f }, 0.3f);   // on the shelves right of his head
            co_await yara(Say { .text = "держи. ты ж кодер, у тебя руки для красоты.", .at = Point { 0.283f, 0.417f }, .width = 0.42f, .tailAt = Point { 0.3f, 0.25f } });
            co_await papik(Say { .text = "…не тяжело", .at = Point { 0.433f, 0.617f }, .width = 0.24f, .tailAt = Point { 0.62f, 0.42f } });   // under hers: from the right it stood right of it (Story.NoBoxRightOfOrAboveAnEarlierOne)   // below her taller EN bubble, read after it (layout pass 3)
            break;
        case edge::Route::MEI:
            panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::edge::mei_call_irl, .focus = { 0.5f, 0.4f } });
            co_await narrate("Созвон с Мэй. Она показывает жакет, который дошила.", Point { 0.8732f, 0.1806f });
            co_await mei(Say { .text = "это для тебя. чтобы ты видел, чем я занимаюсь.", .at = Point { 0.17f, 0.72f }, .tailAt = Point { 0.15f, 0.4f } });
            break;
    }
    // his thumb on «прочитано 08:40»: he saw that she read it, and decided for her
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::edge::phone_thumb, .focus = { 0.5f, 0.46f }, .zoom = 1.5f });
    screen(sc::phone("11:20", { { .from = "→ кунь", .text = "доброе", .mine = true }, { "", edge::READ_AT_0840 } }));
    co_await narrate("Чат с Куней. Прочитано с утра. И ничего.", Point { 0.85f, 0.15f });
    co_await papik(Say { .text = "занята, наверное", .kind = BubbleKind::THOUGHT, .at = Point { 0.125f, 0.775f }, .tailAt = Point { 0.33f, 0.86f } });   // the trail to his hand: at the frame edge its dot hung in the page margin (w20 d)   // to the frame edge: at 1.05 the dots hung under the page (layout pass 3)
}

Scene<> edgeDate2(edge::Route route) {
    pov(Pov::PAPIK);
    music("daily");
    page();
    const auto street = route == edge::Route::NIKA   ? img::edge::date_nika_street
                        : route == edge::Route::YARA ? img::edge::date_yara_cafe
                                                     : img::edge::date_mei_arrivals;
    // the happiest frame of his story, then the message, then Kuni's chat: typed, erased
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = street, .focus = { 0.5f, 0.4f } });
    switch (route) {
        case edge::Route::NIKA: co_await narrate("Ника кладёт трубку первой: у неё пара. Пишет следом.", Point { 0.85f, 0.3f }); break;
        // between the two of them, off his face: in the corner it covered it (layout pass 1)
        // layout pass 2: top left over the blocks, above her waving hand: in the middle it sat on the art's face mark
        case edge::Route::YARA: co_await narrate("Яра зовёт поесть. Сама. Не в его доставку, а в шаурмичную у рынка.", Point { 0.17f, 0.21f }, 0.34f); break;   // wider: at 0.28 the English column stood above the page top (layout pass 3)
        case edge::Route::MEI: co_await narrate("Мэй пишет, что прилетит. В следующем месяце. Если «с одной штукой» всё получится.", Point { 0.85f, 0.3f }); break;
    }
    // closer, on the top of the screen where her message is: at 1.8 it was too small to read (reader review full-w5-E)
    panel({ .rect = { 0.5f, 0.4f, 0.5f, 0.3f }, .bg = img::edge::phone_street, .focus = { 0.49f, 0.33f }, .zoom = 3.4f });   // 3.4: at 2.5 still too small (w24 d)
    switch (route) {
        case edge::Route::NIKA: screen(sc::phone("15:05", { { "nika", "спасибо за прогулку. я как будто правда там была" } })); break;
        case edge::Route::YARA: screen(sc::phone("15:05", { { "Яра", "ну ты донёс. с меня шаурма" } })); break;
        case edge::Route::MEI: screen(sc::phone("15:05", { { "Мэй", "в следующем месяце прилечу к тебе. если с одной штукой всё получится)" } })); break;
    }
    // the draft is in the input line at the bottom of the screen: the close-up is on it
    panel({ .rect = { 0, 0.4f, 0.5f, 0.3f }, .bg = img::edge::phone_street, .focus = { 0.4744f, 0.6554f }, .zoom = 3.2689f });
    screen(sc::draft("15:09", "кунь, прикинь"));
    // the time said: the close-up crops the clock, and «В ту же минуту» below was measured against Mei's 15:05 (full-w7-E)
    // 15:09 split in two: he erases the draft (right, read first), and at that minute her log says it at home (left).
    // The monitor on the right was read before the erase (reader review w1 F), so the gesture fell apart
    panel({ .rect = { 0.5f, 0.7f, 0.5f, 0.3f }, .bg = img::edge::phone_street, .focus = { 0.5964f, 0.4973f }, .zoom = 1.9926f });   // the phone further left: the clouds on the right hid «→ кунь доброе» and «прочитано 08:40» (w34 d)
    screen(sc::draft("15:09", "⌫")); screenArea({ 0.4138f, 0.2177f, 0.151f, 0.485f });
    co_await papik(Say { .text = "неудобно как-то. про другую.", .kind = BubbleKind::THOUGHT, .at = Point { 0.77f, 0.28f }, .width = 0.42f, .tailAt = Point { 0.9f, 0.55f } });   // layout pass 1: at 0.15 it ran over the seam; the trail down to his fingers on the right, inside the frame: on its edge the dot hung in the page margin (w20 d)
    co_await papik(Say { .text = "вечером расскажу", .kind = BubbleKind::THOUGHT, .at = Point { 0.77f, 0.8f }, .join = true, .width = 0.42f, .noTail = true });   // one chain with the cloud above, one trail: in English the two touched like a misjoin (w17 d)
    panel({ .rect = { 0, 0.7f, 0.5f, 0.3f }, .bg = img::prologue::monitor, .focus = { 0.5f, 0.42f } });
    screen(sc::terminal({ "15:09  позови меня" }, 6)); screenArea({ 0.2f, 0.134f, 0.6f, 0.569f });
    screenArea({ 0.2f, 0.134f, 0.6f, 0.569f });   // the monitor is wider than the half panel: the line stays in the visible part
    co_await narrate("Тем временем дома.", Point { 0.32f, 0.84f }, 0.56f);   // layout pass 1: it ran out of the page bottom
}

}   // namespace story

KN_SANDBOX(edge_day_nika) {
    co_await story::edgeMorning(story::edge::Route::NIKA);
    co_await story::edgeDate1(story::edge::Route::NIKA);
    co_await story::edgeDate2(story::edge::Route::NIKA);
}

KN_SANDBOX(edge_day_yara) {
    co_await story::edgeMorning(story::edge::Route::YARA);
    co_await story::edgeDate1(story::edge::Route::YARA);
    co_await story::edgeDate2(story::edge::Route::YARA);
}

KN_SANDBOX(edge_day_mei) {
    co_await story::edgeMorning(story::edge::Route::MEI);
    co_await story::edgeDate1(story::edge::Route::MEI);
    co_await story::edgeDate2(story::edge::Route::MEI);
}
