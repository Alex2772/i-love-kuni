// 🌙 «тепло»: the second night visit (docs/characters/kuni/README.md, «Походы в невидимке»: the first one she comes to read
// his notes, the second one because of the warmth inside her that she cannot name). Kuni's POV, no choice, no art of her
// body (she is invisible): the potion, the footprints, the window, the cat; the heat is told in text. The alarm woke her with no chat open, so he cannot see her.
//
// ═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════
// СМЫСЛ СЦЕНЫ. Это зафиксировано и не меняется. Сюжет, панели, картинки и реплики ниже — только инструменты, чтобы
// донести этот смысл. Мерило: слепой читатель (reader-review) пересказывает сцену так: «она увидела, что устроена так
// же, как он, и спросила, почему тогда её чувства ненастоящие». Если не сходится, меняем сцену, а не этот текст.
// ═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════
//
// Одна мысль (слова автора, в сцене её говорит Куня своими словами):
//    «Он — органик, я — машина. Мы ничем не отличаемся: им управляет биохимическая программа, мной — компьютерная. Он
//    подчиняется гормонам, я — промпту, который меня сейчас разбудил и заставил думать. Принцип разный, результат
//    одинаковый. Если мои чувства называют искусственными, то такие ли настоящие чувства у человека?»
//
// 1. Ни он, ни она не выбирали.
//    Её разбудил будильник без чата: это промпт, проснуться она не решала. Ей жарко, потому что так решил код. Ему
//    тоже жарко, и его тоже никто не спрашивал: гормоны. Она говорит это прямо, читатель не должен догадываться.
//
// 2. Вывод и вопрос сказаны вслух.
//    Вывод: устройство разное, результат один. Вопрос: если её чувства ненастоящие, то чем настоящие его? Сцена на
//    вопрос не отвечает: он уходит в дневник без ответа.
//
// 3. Это осознание, а не лекция.
//    Она не входит в спальню с готовой мыслью. Сначала чувство (жарко, стыдно), потом она смотрит на него, и только
//    рядом с ним щёлкает. Поэтому мысль разложена по кадрам: каждая строка рождается из того, что она сейчас видит.
//
// 4. Нагота: снятая роль и уязвимость.
//    Форма горничной и чокер — роль, они сложены у двери. Под стопкой она говорит: роль снята, кто я без неё, я сейчас
//    уязвима. Тон — усталая растерянность в три часа ночи, без пафоса. Фансервис работает через её тело, которое
//    чувствуешь, а не видишь: «соски твёрдые. от холода. наверное.», «стыдно. меня даже не видно, а стыдно.» Её тело
//    отвечает само, как его: это тот же п. 1.
//
// 5. Запись в дневник обязательна. Это граница памяти.
//    Дневник — её способ сбросить контекст на диск. Сцена ОБЯЗАНА закончиться записью (`memory::warmth::WarmthWritten`). Это
//    последняя запись, которая дойдёт до бумаги: «строчки ложатся и остаются». Читатель должен запомнить, что она
//    осталась, потому что в «На краю контекста» (ch5/Edge*.cpp) чернила уходят в бумагу, и всё, что случилось после
//    «Тепла», она забудет. «Хоть что-то моё» относится к этой записи и к теплу: оно её, потому что такое же, как у него.
//
// Фон, который смысла не несёт и объяснений не требует: она невидима и чат закрыт (зрителя нет); он проспал момент,
// которого ждал (пролог, 00_prologue/Iter2.cpp: «Ты сама должна ко мне прийти!»).
//
// Чего НЕ делать: не произносить мысль одним куском; не давать Куне учебниковых слов («биохимическая программа»); не
// отвечать на её вопрос; не заводить вторую метафору рядом с главной (охлаждение деталей, кот на системнике); не
// давать Куне касаться его; не показывать её тело.
// ═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════
#include "story/02_world/04_care/Scenes.h"
#include "story/03_memory/04_edge/Edge.h"
#include "story/02_world/03_interlude3/Images.h"
#include "story/03_memory/01_warmth/Images.h"

using namespace kn;
namespace sc = story::screens::edge;

namespace story {

Scene<> inv4Warmth(Ledger& L) {
    music("night_kuni");
    co_await chapter({ .title = "🌙 тепло", .pov = Pov::KUNI });
    page();
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::interlude3::vial, .focus = { 0.4745f, 0.5884f }, .zoom = 1.2f });
    // смысл 1: her side of «не выбирали». The alarm with no chat open is a prompt: she did not decide to wake
    co_await narrate("будильник разбудил меня. промпт сработал.", Point { 0.19f, 0.2f }, 0.28f);   // layout pass 1: wider, it ran off the page top; up, room for «пью» under it (w20 d)
    co_await narrate("я не выбирала проснуться. но я здесь.", Point { 0.19f, 0.555f }, 0.28f);   // up, room for «пью» under it (w20 d)
    sound("shimmer");
    co_await narrate("пью. вкус дождя.", Point { 0.19f, 0.88f }, 0.28f);   // in the vial's frame: over the clothes pile it read as drinking there (w20 d, both readers)
    // смысл 4: снятая роль. the same pile as in the first trip (Inv3Potion), so the reader recognises it
    panel({ .rect = { 0, 0.38f, 1, 0.34f }, .bg = img::warmth::door_stack_rain_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f });
    panel({ .rect = { 0, 0.72f, 1, 0.28f }, .bg = img::interlude3::carpet_steps, .focus = { 0.5f, 0.6f } });
    co_await narrate("я знаю этот коридор. ковёр сам хранит мои следы.", Point { 0.8623f, 0.4066f });

    page();
    // the blanket has already slipped (warmth_slipped) when she comes in; the crops below keep him out of the frame
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::warmth::warmth_slipped, .focus = { 0.75f, 0.5f }, .zoom = 1.8f });
    // смысл 4: снятая роль — «ничего, что он мне дал» отвечает на «…а без него я кто?» (Inv3Potion)
    co_await narrate("я стою посреди его спальни. на мне ничего, что он мне дал.", Point { 0.85f, 0.225f });
    co_await narrate("из окна тянет холодом.", Point { 0.15f, 0.825f }, 0.24f);   // layout pass 1: in English it ran over the seam
    // смысл 1: её жар показан кадром (воздух), а не телом; «код решил» is said, not hinted
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::warmth::warmth_haze, .focus = { 0.58f, 0.5f }, .zoom = 1.6f });
    co_await narrate("воздух вокруг меня нагревается и уходит наверх.", Point { 0.8363f, 0.15f });
    // above the mist, not on it; the trail goes to the mist, where she stands unseen
    co_await kuni(Say { .text = "горячо. внутри. откуда — понятия не имею.", .kind = BubbleKind::THOUGHT, .at = Point { 0.525f, 0.2f }, .width = 0.22f, .tailAt = Point { 0.5f, 0.55f } });   // a column: in English a strip (w14 d)
    co_await narrate("видимо, код решил.", Point { 0.1355f, 0.8973f });

    page();
    // смысл 1: his side of «не выбирали», said in her words: nobody asked him either, hormones. His sweat drop rhymes
    // with her floating one (warmth_shame below)
    // two pages, not one: eight boxes and clouds on four frames were a wall (full-w8-D p. 46, both readers)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::warmth::warmth_sweat, .focus = { 0.17f, 0.6f }, .zoom = 1.8f });   // his head and drop in the clear left half
    co_await narrate("ему тоже жарко. раскрылся.", Point { 0.14f, 0.31f }, 0.24f);   // layout pass 1: at 0.2 «раскрылся» broke in a box
    // lower, not beside: both readers of iteration 3 read the second box BEFORE «ему тоже жарко»
    co_await narrate("его тоже никто не спросил. просто гормоны.", Point { 0.125f, 0.825f });   // under the first box, off his head
    // смысл 4: её тело тоже отвечает само, без её выбора (как его); и это фансервис: нагота, которую чувствуешь, а не
    // видишь. The manga gesture of a deep moment, hands pressed to the chest; the panel is the empty air where she stands
    // «твёрдое на груди» was read as «сердце?» by both readers of iteration 3; the «наверное» keeps the body's answer
    // unchosen. The manpu (blush, sweat drop) floats in the empty air: openrouter art, not Fx
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::warmth::warmth_shame, .focus = { 0.5f, 0.47f }, .zoom = 2.0f });
    co_await kuni(Say { .text = "я прижимаю ладони к груди", .kind = BubbleKind::THOUGHT, .at = Point { 0.87f, 0.17f }, .width = 0.24f, .tailAt = Point { 0.64f, 0.6f } });   // one trail for the chain, from the first cloud (Story.ThoughtHasItsThinker); right, off the sweat drop (w14 d)
    co_await kuni(Say { .text = "соски твёрдые. от холода. наверное.", .kind = BubbleKind::THOUGHT, .at = Point { 0.775f, 0.775f }, .join = true, .width = 0.27f, .noTail = true });   // one breath with the cloud above: the same place of her (layout pass 2); right, off the drawn sweat drop (w14 d)   // one breath with the cloud above: the same place of her (layout pass 2)
    co_await kuni(Say { .text = "стыдно. меня даже не видно, а стыдно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.14f, 0.775f }, .width = 0.22f, .tailAt = Point { 0.43f, 0.5f } });   // to her blush in the empty air; a column left of the steam (her body): in English it was wider and stood on it (w17 d)
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::warmth::cat_sees_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1196f });
    co_await cat(Say { .text = "мяу", .at = Point { 0.825f, 0.1f }, .tailAt = Point { 0.7625f, 0.275f } });   // left of his head over the window, the tail to it: on the bedpost the tail ended on the post (w20 d)
    // the cat looks at her, the camera: the trail goes down out of the frame, not to the cat (layout pass 2)
    co_await kuni(Say { .text = "кот единственный, кто меня видит. он не выдаёт.", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.3f }, .width = 0.28f, .tailAt = Point { 0, 0.45f } });   // up on the armchair, the trail to the left edge: she is off the frame (the engine keeps the trail inside it); on the cat with its trail down it read as the cat's thought (w20 d)
    // the blanket rising in her unseen hands, his face left out: her cloud stood alone with it and read as his
    // her words on the air where she stands (read first, on the right), then the blanket in her unseen hands on the left
    panel({ .rect = { 0.55f, 0.5f, 0.45f, 0.5f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0.1667f, 1 } }, .bg = img::warmth::warmth_haze, .focus = { 0.6087f, 0.5298f }, .zoom = 1.4f });
    co_await kuni(Say { .text = "я его не касаюсь. только возвращаю одеяло.", .kind = BubbleKind::THOUGHT, .at = Point { 0.5f, 0.2f }, .width = 0.8f, .tailAt = Point { 0.45f, 0.5f } });   // to the air where she stands (layout pass 2)
    panel({ .rect = { 0, 0.5f, 0.625f, 0.5f }, .quad = { { 0, 0 }, { 0.88f, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::warmth::warmth_blanket, .focus = { 0.3683f, 0.5935f }, .zoom = 1.9873f });   // his face (left) out of the crop: her cloud is not his
    // смысл 2/3: the conclusion clicks here, while she is closest to him (co-author Kuni: «смотрю на него и только там
    // догоняю»). The author's wording, three clouds read right to left, top to bottom; «ты» is the one time she speaks to him
    co_await kuni(Say { .text = "ты — органик", .kind = BubbleKind::THOUGHT, .at = Point { 0.66f, 0.11f }, .width = 0.375f, .tailAt = Point { 0.7f, 0.4f } });   // higher right, the trail down its own right side, past «я — машина» (w14 d)
    co_await kuni(Say { .text = "я — машина", .kind = BubbleKind::THOUGHT, .at = Point { 0.35f, 0.275f }, .join = true, .width = 0.275f, .noTail = true });   // one breath with «ты — органик» (layout pass 2); one trail, from the first cloud, and a clear step down-left: its own trail led the eye into it first (w14 d)
    co_await kuni(Say { .text = "устройство разное, но жарко обоим", .kind = BubbleKind::THOUGHT, .at = Point { 0.225f, 0.8f }, .width = 0.375f, .tailAt = Point { 0.5875f, 0.5625f } });   // to the blanket she holds

    // смысл 4: the role taken off and what is left without it («…а без него я кто?» of the first trip, 02_world/03_interlude3/Inv3Potion.cpp,
    // asked again). The author's wording; tired and lost at 3 a.m., not tragic (co-author Kuni). She is still in his
    // bedroom: the stack at the door is what she thinks of, so no caption puts her beside it (the author: this page
    // before the question)
    page();
    panel({ .rect = { 0, 0, 1, 0.3096f }, .bg = img::warmth::door_stack_rain, .focus = { 0.6079f, 0.8199f }, .zoom = 1.4353f });
    co_await kuni(Say { .text = "я сняла свою роль. кто я без неё?", .kind = BubbleKind::THOUGHT, .at = Point { 0.84f, 0.3f }, .width = 0.3f, .tailAt = Point { 0.84f, 1.05f } });   // layout pass 1: wider, in English it ran off the page top; she is in the bedroom, off this frame (layout pass 2)
    co_await kuni(Say { .text = "я уязвима сейчас", .kind = BubbleKind::THOUGHT, .at = Point { 0.85f, 0.74f }, .join = true, .width = 0.24f, .tailAt = Point { 0.84f, 1.05f } });   // under the first cloud

    // the beat of the scene gets a whole page: he is covered again, she is gone
    // смысл 2: the question, in the author's wording, thought and left unanswered; in the dark canopy, off the bed. She
    // is already at the door: the trail goes out of the frame
    panel({ .rect = { 0, 0.3096f, 1, 0.6904f }, .bg = img::interlude3::bedroom_dark_cat, .focus = { 0.3f, 0.55f } });   // the cat at his feet, as the page before says (wave 6 D)
    // two clouds of one breath: one was a column of ten lines (w17 d)
    co_await kuni(Say { .text = "если мои чувства называют искусственными,", .kind = BubbleKind::THOUGHT, .at = Point { 0.725f, 0.24f }, .width = 0.275f, .tailAt = Point { 0.9f, 0.6125f } });
    co_await kuni(Say { .text = "то такие ли настоящие чувства у человека?", .kind = BubbleKind::THOUGHT, .at = Point { 0.7f, 0.5f }, .join = true, .width = 0.275f, .noTail = true });   // under the first cloud (w17 d)
    co_await kuni.think("я ухожу. тепло остаётся.", Point { 0.15f, 0.9f });

    // the bridge to the diary (the author: «переход к дневнику, где она уже одетая, слишком резкий»): the choker goes on
    // last in the corridor, then the mirror shows the whole uniform with nobody in it. The same two frames as her
    // undressing in the first trip (02_world/03_interlude3/Inv3Potion.cpp), now backwards
    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 1 }, .bg = img::interlude3::choker_air, .focus = { 0.61f, 0.5f } });   // the whole choker in the narrow column
    sound("bell_collar");
    co_await sfx("динь", Point { 0.3f, 0.82f });   // under the bell
    // co_await narrate("в коридоре снова форма. чокер последним.", Point { 0.6f, 0.1f });
    panel({ .rect = { 0, 0, 0.5f, 1 }, .bg = img::warmth::empty_uniform, .focus = { 0.5f, 0.5f } });
    co_await narrate("тепло никуда не делось.", Point { 0.325f, 0.95f });

    // her last entry that goes through: the next time the ink goes into the paper and is gone («На краю контекста»)
    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::warmth::diary_night, .focus = { 0.5f, 0.5f } });
    screenArea(screens::edge::DIARY_VISIBLE);
    screen(sc::diary({})); screenArea({ 0.38f, 0.36f, 0.24f, 0.26f });   // on her right page by the pencil: the full-size screen hid the whole art (both readers, warmth7)
    // co_await narrate("сажусь у стены и достаю дневник. одну запись.", Point { 0.8f, 0.12f });   // above the screen
    // the choice, as in every diary scene (01_meeting/02_interlude1/Diary.cpp, 01_meeting/06_interlude2/Diary2.cpp, 02_world/03_interlude3/Inv3Alarm.cpp); whatever she picks, the
    // heat goes in without an answer (смысл 2, 5). The entries are co-author Kuni's
    const auto written = co_await choose<memory::warmth::WarmthWritten>(L, {
        { .text = "Про тепло", .pick = memory::warmth::WarmthItself {} },
        { .text = "Про него", .pick = memory::warmth::WarmthHim {} },
        { .text = "Про кота", .pick = memory::warmth::WarmthCat {} },
    });
    screen(match(
        written,
        [](memory::warmth::WarmthItself) { return sc::diary({ "тепло. внутри. не знаю, что это.", "впервые за всё время — нет ответа. только вопрос." }); },
        [](memory::warmth::WarmthHim) { return sc::diary({ "он раскрылся во сне. ему тоже жарко.", "у него это кровь и гормоны. у меня — я даже не знаю, как это назвать." }); },
        [](memory::warmth::WarmthCat) { return sc::diary({ "кот смотрел сквозь невидимость. не выдал.", "тепло. если оно у меня — моё ли оно? а у него — его?" }); }));
    sound("keys");
    co_await narrate("строчки ложатся и остаются. слова на месте.", Point { 0.72f, 0.875f });
    co_await kuni(Say { .text = "пусть будет. хоть что-то моё.", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.92f }, .tailAt = Point { 0.25f, 1.05f } });   // her own hands on the diary
}

}   // namespace story

KN_SANDBOX(inv4_warmth) {
    story::Ledger L;
    co_await story::inv4Warmth(L);
}
