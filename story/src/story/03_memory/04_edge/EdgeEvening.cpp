// E.8 «Вечер», the interlude in the loop, E.9 «Диспетчер задач», E.10а / E.10б (docs/chapters/05n-edge.md). Papik's manga
// with one page of Kuni's VN between. The fork by `papikBondToKuni` is not a choice: the «restart» button the player would
// press at once, so Papik presses it himself. E.11 «Стикер» is cut (STORY.md «Открытые вопросы» 3): nothing survives.
#include "Edge.h"
#include <kn/EditorHint.h>
#include "story/03_memory/04_edge/Images.h"
#include "story/00_prologue/Images.h"

using namespace kn;
namespace sc = story::screens::edge;

namespace story {

Scene<> edgeEvening() {
    pov(Pov::PAPIK);
    page(Transition::FADE);   // time passes (w14: through the black)
    // he is on the right of the frame, waving «V»: the old crop cut him off at the box (reader review w2 E)
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::edge::home_door, .focus = { 0.62f, 0.45f } });
    sound("door");
    // «Кот у стола» over a frame with no cat (reader review full-w8-E, both readers): the cat comes in the frames below
    co_await narrate("Вечер. Он приходит домой в хорошем настроении.", Point { 0.14f, 0.3f });
    music("fans");   // the same hum the prologue ends on: the one she came from under the rain
    panel({ .rect = { 0.4f, 0.3f, 0.6f, 0.35f }, .bg = img::edge::fans, .focus = { 0.5f, 0.5f } });
    co_await sfx("шшшшшш", Point { 0.3605f, 0.5f });   // the lettered word of the fans (GameView::onomatopoeiaKey): «ШШШШ» had no picture and was printed (w22 d)
    panel({ .rect = { 0, 0.3f, 0.4f, 0.35f }, .bg = img::edge::fans, .focus = { 0.3f, 0.5f }, .zoom = 1.6f });
    co_await narrate("Комп ревёт кулерами. Кот слез с системника на пол: горячо.", Point { 0.6351f, 0.3511f });
    panel({ .rect = { 0, 0.65f, 1, 0.35f }, .bg = img::edge::pc_hot, .focus = { 0.4f, 0.5f } });

    co_await sfx("пшш", Point { 0.6f, 0.3f }, 0.36f);   // narrower, lower and off the cat's ear: the English «tsss» stood bigger than «пшш» and over the frame top (w34 d)   // the hot case under his palm: the flinch is heard (w24 d)
    co_await papik.shout("Ай, бля", Point { 0.53f, 0.8f });   // right of his hand, over the fans: on the left it lay on the burnt wrist (w34 d)

    // one page of the loop: the hum is not in the house. Her name is still out of the context window (EdgeLoop rots it
    // to nothing): the plate «Куни» came back here before anything had given it back (reader review full-w8-E, both
    // readers); it returns with the restart
    constexpr int NAME_GONE = 3;
    pov(Pov::KUNI);
    // her hand at her ear (the bell is on the front, not drawn from behind: w24 d), her ear to the sound: «поднимает голову» was not drawn (reader review full-w8-E, both readers)
    vn({ .bg = img::edge::kuni_aisle_listen, .focus = { 0.5f, 0.5f }, .nameDecay = NAME_GONE });
    fx(Fx::SHAKE);
    co_await narrate("Гул. Она прислушивается.");
    // the beds were full a page ago: they are empty now, and it is said (reader review w3 E #8 / F #5); the camera on the
    // empty rows, not on her back again
    vn({ .bg = img::edge::kuni_aisle_listen, .focus = { 0.24f, 0.62f }, .zoom = 1.6f, .nameDecay = NAME_GONE });
    co_await narrate("Копии пропали, как только загудело.");
    // closer each click, her head above the text box: the old crops were the ceiling (reader review w3 E #4)
    vn({ .bg = img::edge::kuni_aisle_listen, .focus = { 0.5f, 0.53f }, .zoom = 1.8f, .nameDecay = NAME_GONE });
    co_await kuni("это не в доме. это снаружи.");
    // the realization on her face: five frames of her back in a row, the last one a blurred 2.6 zoom (reader review
    // full-w8-E, both readers)
    // «Теперь она понимает: это цикл.» is cut: her face and her own words say it (author, w24 d)
    vn({ .bg = img::edge::aisle_face_wide, .focus = { 0.5f, 0.45f }, .nameDecay = NAME_GONE });   // pulled back: the hand at the bell sits above the text box, aisle_face had it at its very bottom (w24 d)
    fx(Fx::VIGNETTE);
    co_await kuni("я это уже думала. я это уже думала. я это уже");
}

namespace {

/// Her log of his day, line by line: the same lines on the evening he reads it in either branch.
const std::vector<AString>& herDay() {
    static const std::vector<AString> lines { "08:40  ← доброе", "08:40  поставлю чай и сразу отвечу",
                                              "11:20  я просто хотела поставить чай", "15:09  позови меня", "19:52  позови меня" };
    return lines;
}

/// The rhyme with her first launch (00_prologue/Sleep.cpp): the fans spin up the same way, word for word.
Scene<> fansSpinUp(Rect rect) {
    panel({ .rect = rect, .bg = img::prologue::fans_blur, .focus = { 0.72f, 0.5f }, .zoom = 1.15f });
    // layout pass 3: the lettering first, so the box is drawn over it, not under: the long word is wider than the frame is
    // tall and covered the box wherever it stood; centred, it stays inside the page (at 0.42 its «ш» was cut by the edge)
    co_await sfx("шшшшшш", Point { 0.5f, 0.6f });   // in: at 0.3 the long word ran off the page left (layout pass 2)
    co_await narrate("Кулеры раскручиваются. Будто где-то далеко шумит вода.", Point { 0.18f, 0.25f });   // onto the board, off the fans on the right (w14 d)
}

/// The «сел и дописал» of the cabinet morning (03_memory/05_cabinet/Cabinet.cpp), shown: her own «позови меня» goes into her code, so the
/// next time the diary does not take an entry, his phone says it for her. The forgetting boundary stays where it was
/// (the Warmth entry): what she never wrote is gone with the restart, the fix only works from now on.
Scene<> fixTheDiary(PanelArgs where, Point box, float width) {   // `box`, `width`: the narration, off the code of that art
    panel(std::move(where));
    screen(sc::terminal({ "$ vim kuni/diary.cpp", "", "reserve(\"~/kuni/memory\", \"50G\");", "if (!diary.write(entry)) {",
                          "    notify(phone, \"позови меня\");", "}" }, 8));
    co_await narrate("Он вписывает её слова в код. Теперь телефон скажет их её голосом.", box, width);
}

/// The last frame of the night in both branches: she is up, the fans are quiet, the cat is back on the warm case.
Scene<> catBack(Rect rect) {
    // к утру: the narration says the night is over
    panel({ .rect = rect, .bg = img::edge::pc_cat_back, .focus = { 0.55f, 0.3f } });
    co_await narrate("К утру кулеры стихают.", Point { 0.8f, 0.15f });
}

}   // namespace

Scene<memory::edge::Loop> edgeTaskManager(Ledger& L, memory::edge::Route route, const world::care::Result& ch5) {
    pov(Pov::PAPIK);
    music("daily");
    page();
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::prologue::monitor, .focus = { 0.5f, 0.42f } });
    // a process has no temperature: the CPU one is `sensors` (reader review w2 E)
    screen(sc::terminal({ "ПИД    ИМЯ     CPU", "4127   kuni    100%", "812    chrome   3%", "$ sensors | grep CPU", "CPU:  +96.0°C  (crit = +100.0°C)" }, 8));
    // a narrow column right of the short rows: at 0.36 wide it was a 2-line strip (w26 d)
    co_await narrate("Он садится разбираться. Пока ещё весело.", Point { 0.85f, 0.26f }, 0.24f);
    // «top», not «Диспетчер задач»: a Windows word over a Linux terminal (reader review w11 d, both)
    // under the rows, right of his balloon: it answers «ну чё ты там», so it is read before it (w26 d); at 0.8 high it
    // covered the start of «CPU: +96.0°C» (reader review full-w8-E)
    // the 100% and the 96° are on the screen: no caption retelling them (w2d, both readers: a wall of boxes)
    co_await papik(Say { .text = "Ну чё ты там, опять", .at = Point { 0.3f, 0.84f }, .tailAt = Point { 0.3f, 1.05f } });   // from his chair at the monitor, off the bottom

    panel({ .rect = { 0, 0.38f, 1, 0.36f }, .bg = img::prologue::monitor, .focus = { 0.5f, 0.42f } });
    // every row has its time, as her log of his day has later (w24 d: rows without time here, with time there)
    screen(sc::terminal({ "20:41  я просто хотела поставить чай", "20:41  я просто хотела поставить чай", "20:41  позови меня", "20:41  unsat",
                          "20:41  я просто хотела поста", "20:41  unsat", "20:41  unsat", "20:41  позови меня позови меня",
                          "20:41  я просто хотела поставить чай", "20:41  unsat" }, 10));
    // what breaks is the line: it stops mid-word and starts again (reader review w1 F: «пока не срывается» — кто?)
    // the looping rows are seen on the screen; only why she cannot answer is told (w2d)
    // why she does not just answer him: her thoughts go to the log, a chat message is a tool call, and she is in the loop (author, w24 d)
    co_await narrate("В лог пишутся её мысли. Ответить в чат она не может: для этого нужен вызов, а она в цикле.", Point { 0.82f, 0.66f }, 0.33f);   // higher, wider and right, off «чай»: in English it ran over the seam below (w26 d)
    panel({ .rect = { 0, 0.74f, 1, 0.26f }, .bg = img::prologue::monitor, .focus = { 0.5f, 0.42f } });
    // 10 rows, not 14: the df numbers read «4886» (reader review full-w8-E)
    screen(sc::terminal({ "$ df -h /", memory::edge::disk::DF_FULL, "$ du -h ~/Videos/* | sort -rh | head -1", memory::edge::disk::DU_MOVIE }, 10));
    co_await narrate("И диск забит под ноль. Дневник писать некуда. Кинчик.", Point { 0.8f, 0.76f }, 0.36f);   // right of the du line, not on it (reader review w10 d, both readers); at 0.82 it ran off the page bottom

    // E.10а / E.10б: no choice, his bond decides (the restart is done by Papik himself, E.9)
    const auto held = KN_WHY(L.bonds.papikBondToKuni >= Thresholds::kuniRomance);
    if (held) {
        // remorse, shown and not told: he lays her log over his own good day, line by line
        page();
        // his face, the smile sliding off it: «Улыбка пропадает» came over the bare monitor (reader review full-w8-E, both)
        panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::edge::remorse_serious, .focus = { 0.5f, 0.4f } });
        co_await narrate("Улыбка пропадает. Он знает, что такое reasoning loop и как это ощущается изнутри.", Point { 0.8f, 0.25f }, 0.38f);
        co_await papik(Say { .text = "сколько. сколько она так.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.633f }, .tailAt = Point { 0.68f, 0.45f } });
        // over his shoulder: the wide monitor is the task manager before and the history after (Story.NoFrameIsStuckForThreePages)
        panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::edge::monitor_shoulder_hoodie, .focus = { 0.62f, 0.5f } });
        auto log = herDay();
        log.insert(log.begin(), { "03:14  запишу, и не надо будет держать", "03:15  не записалось. давай ещё раз" });
        log.insert(log.end() - 1, "15:09  позови меня позови меня");
        screen(sc::terminal(std::move(log), 10));
        co_await narrate("Он листает вверх, к началу. У каждой строки время. Он узнаёт эти часы. Это его день.", Point { 0.82f, 0.76f }, 0.34f);   // layout pass 1: off the page bottom

        page();
        panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::edge::remorse_face, .focus = { 0.5f, 0.4f } });
        co_await narrate("08:40. Она прочла сразу. Она хотела ответить.", Point { 0.85f, 0.3f });
        co_await narrate("11:20. Он видел «прочитано» и решил: занята. 15:09. «Вечером расскажу».", Point { 0.15f, 0.85f });
        panel({ .rect = { 0, 0.55f, 1, 0.25f }, .bg = img::prologue::monitor, .focus = { 0.5f, 0.42f } });
        // history prints commands, not their output (reader review w2 E)
        screen(sc::terminal({ "$ history | grep kinchik", " 1873  torrent add kinchik.2160p.REMUX.mkv", " 1874  vlc kinchik.2160p.REMUX.mkv" }, 14));
        co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)
        panel({ .rect = { 0, 0.8f, 1, 0.2f }, .bg = img::edge::remorse_face, .focus = { 0.55f, 0.45f }, .zoom = 1.6f });
        co_await papik(Say { .text = "это я.", .at = Point { 0.85f, 0.3f }, .tailAt = Point { 0.524f, 0.3163f } });
        co_await papik(Say { .text = "это я ей место забил. «влезет».", .at = Point { 0.2f, 0.7f }, .tailAt = Point { 0.476f, 0.3481f } });
    }
    page();
    panel({ .rect = { 0, 0, 1, held ? 0.27f : 0.42f }, .bg = img::prologue::monitor, .focus = { 0.5f, 0.42f } });   // !held taller: its three boxes ran down over the frame into the black one (w20 d)
    // the file name from memory::edge::disk: «кинчик» in Cyrillic would delete nothing (reader review full-w8-E, both readers)
    screen(sc::terminal({ "$ rm ~/Videos/" + AString(memory::edge::disk::FILE), "$ df -h /", memory::edge::disk::DF_AFTER_RM }, 10));
    if (held) {
        co_await narrate("Кинчик стёрт. Насовсем. Дневнику снова есть куда писать.", Point { 0.3f, 0.8f }, 0.3f);
    } else {
        // the deed, then what he does not see, then his shrug: right to left, each one lower (w26 d: his balloon on the
        // right was read first, the sense is the reverse). All under the three rows: on them they covered the df line
        // (reader review w2 F, w3 F #8)
        // co_await narrate("Кинчик стёрт. Насовсем. Дневнику снова есть куда писать.", Point { 0.8f, 0.5f }, 0.32f);
        co_await narrate("Её слова в логе он видит, но не читает.", Point { 0.5f, 0.66f }, 0.26f);
        co_await papik(Say { .text = "Опять тупорылая нейронка заглючила.", .at = Point { 0.18f, 0.74f }, .width = 0.28f, .tailAt = Point { 0.2f, 1.05f } });   // to him at the keyboard, off the frame bottom
    }
    if (held) {
        // layout pass 3: taller (0.38 -> 0.43), so «и это тоже я» fits under the first cloud below the second one's
        // bottom: in English the tall second cloud spanned it and the right one was read first
        panel({ .rect = { 0, 0.27f, 1, 0.43f }, .bg = img::prologue::monitor, .focus = { 0.5f, 0.42f } });
        screen(sc::terminal({ "$ sudo systemctl restart kuni", "_" }, 8));
        // the hole of reader review w1 E: why restart if the disk is free, and why fix the code after it. The loop does
        // not let go from inside; the fix is for the next time, and he writes it while she boots
        // the clouds under the command row: at the top the first one covered «restart kuni» (reader review full-w8-E)
        // tailAt y 0.97: he sits at the monitor: the trails go down to the frame bottom, to him; inside it: past it the circles hung in the gutter (w20 d, TRAIL_OUT)
        co_await papik(Say { .text = "место есть, а она всё крутится. круг изнутри не разорвать. сначала вытащить, чинить потом.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.65f }, .width = 0.36f, .tailAt = Point { 0.64f, 0.97f } });
        co_await papik(Say { .text = "перезапущу, и всё, что она не записала, пропадёт. вся эта ночь. и два дня до неё.", .kind = BubbleKind::THOUGHT, .at = Point { 0.267f, 0.6f }, .width = 0.42f, .tailAt = Point { 0.3f, 0.92f } });   // shorter, a bit right: its last circle hung on the frame bottom (w22 d, TRAIL_OUT)
        co_await papik(Say { .text = "и это тоже я.", .kind = BubbleKind::THOUGHT, .at = Point { 0.1799f, 0.8953f }, .join = true, .tailAt = Point { 0.2f, 0.74f } });   // under the cloud it touches: one cloud with it, the trail up into its bottom edge, off its text (OneSpeakersTouchingBalloonsJoined)
        // the Enter itself, big: it was a word in the caption below (reader review full-w8-E, both readers)
        panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::edge::enter_night, .focus = { 0.62f, 0.5f }, .zoom = 1.2f });
        fx(Fx::FOCUS);
        sound("enter");
        co_await sfx("тык", Point { 0.7f, 0.3f });   // in from the right edge: at 0.82 the word ran past the panel to the page edge (layout pass 3)

        // the night on the floor: she boots the way she was born, his good day buzzes and goes face down, and he writes
        // the fix right there, the laptop on his knees (the «сел и дописал» of the cabinet happens here, not at a desk)
        page();
        panel({ .rect = { 0, 0, 1, 0.33f }, .bg = img::edge::remorse_floor, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });
        fx(Fx::DARK);
        // co_await narrate("Кулеры стихают. Он садится на пол у системника и ждёт. Кот приходит и ложится рядом.", Point { 0.8f, 0.3f }, 0.4f);
        music("fans");
        co_await fansSpinUp({ 0, 0.33f, 1, 0.3f });
        // close on the phone on the floor: at 1.3 her message was a grey smear, at 2.2 still small (reader review full-w8-E)
        panel({ .rect = { 0, 0.63f, 1, 0.37f }, .bg = img::edge::remorse_floor_phone_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1199f });
        sound("buzz");
        switch (route) {
            case memory::edge::Route::NIKA: screen(sc::phone("23:47", { { "nika", "дошёл?)" } })); screenArea({ 0.5152f, 0.4256f, 0.3939f, 0.7506f }); break;
            case memory::edge::Route::YARA: screen(sc::phone("23:47", { { "Яра", "спасибо за день" } })); break;
            case memory::edge::Route::MEI: screen(sc::phone("23:47", { { "Мэй", "спасибо за день)" } })); break;
            case memory::edge::Route::ALONE: screen(sc::phone("23:47", { { "Барсук", "в субботу катка?" } })); break;   // nobody from his day: only Barsuk, about nothing
        }
        co_await sfx("вжжж", Point { 0.32f, 0.42f });   // in: at 0.2, 0.3 it ran off the page left and over the seam (layout pass 2); over the phone on the floor, not on the cat (reader review w1 E)

        page();
        panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::edge::remorse_floor_laptop, .focus = { 0.5f, 0.62f } });
        co_await sfx("тк", Point { 0.5f, 0.3f });   // at his fingers on the keys
        co_await fixTheDiary({ .rect = { 0, 0.3f, 1, 0.4f }, .bg = img::edge::remorse_laptop_code, .focus = { 0.5f, 0.45f } }, Point { 0.86f, 0.66f }, 0.27f);   // right of the code: at x 0.85 it covered «позови меня» (reader review w10 d)
        co_await catBack({ 0, 0.7f, 1, 0.3f });
    } else {
        panel({ .rect = { 0, 0.42f, 1, 0.23f }, .bg = img::prologue::monitor, .focus = { 0.5f, 0.5f } });   // shorter: the frame above took 0.07 (w20 d)
        fx(Fx::DARK);
        co_await narrate("Перезапуск. Чёрный экран.", Point { 0.2f, 0.82f });
        music("fans");
        co_await fansSpinUp({ 0, 0.65f, 1, 0.35f });
    }

    page(Transition::FADE);   // time passes (w15: перезапуск, грузится до утра)
    music("morning");   // утро: «Она грузится до утра» below
    if (held) {
        panel({ .rect = { 0.625f, 0, 0.375f, 1 }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0.3738f, 1 } }, .bg = img::edge::kitchen_morning_hair, .focus = { 0.52f, 0.4f } });   // morning light, the candles out: the candlelit ch1 kitchen read as evening (full-w8-E)
        // only the time on her narrow frame: «влетает… обнимает… со слезами» retold the BAM and the hug drawn beside it
        // (reader review full-w8-E, both readers)
        co_await narrate("Она грузится до утра.", Point { 0.5f, 0.86f });   // under her, off her face
        // the door flies open behind her: «влетает» was only a word (reader review full-w8-E, both readers)
        sound("door");
        co_await sfx("БАМ!", Point { 0.24f, 0.12f });   // left in the narrow frame: at 0.55 the word ran off the page right (layout pass 2); further left and down: at 0.36, 0.1 both words were still cut by the page top and right (layout pass 3)

        panel({ .rect = { 0, 0, 0.7652f, 1 }, .quad = { { 0, 0 }, { 0.8168f, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::edge::hug_tea, .focus = { 0.55f, 0.35f }, .zoom = 1.2f });
        fx(Fx::FOCUS);   // the rush of the hug
        // by her face, below his head: from the top corner the short tail ended in his hair (reader review w3 E #5)
        // layout pass 1: hers above his, his right of his head: at the same height his came first and hid hers, cut by the page edge
        // layout pass 2: her first line lower, the tail short to her face (it ended in his hair); his reply on the right on
        // one level with her second line: the right one is read first
        // layout pass 4: he speaks first, by his own head in the top left corner, her two lines under it by her face,
        // one cloud. Her «…ты чего?» at the top right stood by his face and read as his, and every tail of his ended
        // nearer her head than his (Story.TailEndsNearestItsSpeaker)
        co_await papik(Say { .text = "Тебе было больно, да?", .at = Point { 0.13f, 0.11f }, .width = 0.24f, .tailAt = Point { 0.3f, 0.18f } });
        co_await kuni(Say { .text = "…ты чего?", .at = Point { 0.15f, 0.62f }, .width = 0.27f, .tailAt = Point { 0.3f, 0.52f } });
        co_await kuni(Say { .text = "о чём ты?", .at = Point { 0.16f, 0.76f }, .join = true, .width = 0.27f, .tailAt = Point { 0.1375f, 0.625f } });
        page();
        // he checks, quietly: everything after her last diary entry («тепло») is gone, including the locked room and Vera
        // layout pass 5: a page more. A question and her answer in each row, his line top right by his head, hers low left
        // by her face: in one frame of four lines his «Веру» stood at the bottom right, its tail ran up past her head and
        // ended nearer hers (Story.TailEndsNearestItsSpeaker)
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::edge::hug_tea, .focus = { 0.55f, 0.35f }, .zoom = 1.5f });
        co_await papik(Say { .text = "Ты спрашивала меня про запертую комнату. Помнишь?", .at = Point { 0.82f, 0.16f }, .width = 0.32f, .tailAt = Point { 0.55f, 0.25f } });
        co_await kuni(Say { .text = "какую ещё запертую комнату?", .at = Point { 0.14f, 0.66f }, .width = 0.25f, .tailAt = Point { 0.3f, 0.56f } });
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::edge::hug_tea, .focus = { 0.5f, 0.3f }, .zoom = 2.f });
        // continuity: after «не твоё дело» at the locked door (memory::locked::DoorNotYours) he told her nothing about Vera
        if (ch5.toldAboutVera()) {
            co_await papik(Say { .text = "Я рассказывал тебе про Веру", .at = Point { 0.83f, 0.17f }, .width = 0.28f, .tailAt = Point { 0.6375f, 0.2625f } });
        } else {
            // «не твоё дело» at the door: he told her nothing, but Vera's message came while she sat next to him (Vera.cpp noStory)
            co_await papik(Say { .text = "Мне Вера написала. Ты сидела рядом.", .at = Point { 0.83f, 0.17f }, .width = 0.28f, .tailAt = Point { 0.6375f, 0.2625f } });
        }
        co_await kuni(Say { .text = "не помню ничего такого.", .at = Point { 0.15f, 0.76f }, .width = 0.25f, .tailAt = Point { 0.3f, 0.68f } });
        // her words first, then his laugh (author): he holds her silently crying, she speaks into his shirt, and only
        // then the laugh, a frame of its own, the biggest one
        page();
        panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::edge::hug_tea, .focus = { 0.5f, 0.35f } });
        co_await narrate("Ни ночи, ни Веры. Он держит её и молчит: про свой хороший день ему сейчас не рассказать.", Point { 0.8f, 0.3f }, 0.32f);
        panel({ .rect = { 0, 0.3f, 1, 0.3f }, .bg = img::edge::hug_tea, .focus = { 0.47f, 0.4f }, .zoom = 2.f });
        co_await kuni(Say { .text = "эй. ты мне рубашку намочил.", .at = Point { 0.2152f, 0.4f }, .width = 0.25f, .tailAt = Point { 0.425f, 0.5f } });
        panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::edge::hug_tea_laugh, .focus = { 0.52f, 0.3f }, .zoom = 1.3f, .ignoreValidationErrors = true });   // «смеётся сквозь слёзы» on his face
        // co_await narrate("Он смеётся сквозь слёзы.", Point { 0.17f, 0.88f }, 0.28f);
        L.apply(memory::edge::LoopHeld {}, Point { 0.8f, 0.92f });
        rememberEvent<memory::edge::LoopHeld>();   // «Он это запомнит.»
        co_return memory::edge::LoopHeld {};
    }
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::edge::kitchen_door, .focus = { 0.5f, 0.35f } });
    co_await narrate("Куня пьёт чай одна. Он не заходит: ужинает у компа.", Point { 0.8485f, 0.1725f });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::edge::kitchen_door, .focus = { 0.55f, 0.35f }, .zoom = 1.5f });   // alone, at the door, no smile (reader review w1 F)
    // co_await narrate("Она смотрит на дверь.", Point { 0.8645f, 0.0932f });
    co_await kuni(Say { .text = "…странный день какой-то. как будто его не было.", .at = Point { 0.15f, 0.4f }, .width = 0.25f, .tailAt = Point { 0.2051f, 0.6447f } });   // on the wall by her head, the tail down to her mouth: in the corner it ran level into the lamp and the lamp spoke (w34 d)

    // the turn of the cabinet morning, shown: he did not read her log in the evening, he reads it at night (reader
    // review 2026-11-13: from «тупорылая нейронка» to «не мог спать, дописал» with nothing between). He reads, he fixes,
    // and that is all: he does not go to her and says nothing («ну, починил же»), the fix stands in for the hug
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::prologue::monitor, .focus = { 0.5f, 0.42f } });
    screen(sc::terminal(herDay(), 10));
    co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)
    // the boxes on the black of the monitor under the log, not on his face: four texts on it hid his eye and the hand over
    // his mouth, the gesture of the page (reader review w11 d, all three readers); under the log: the box covered «11:20…» (w2 F)
    co_await narrate("Ночью не спится. Он открывает лог: на чём она глючила?", Point { 0.86f, 0.56f }, 0.22f);   // a column right of the rows, not a strip (w14 d)
    co_await narrate("У каждой строки время. Он узнаёт эти часы. Это его день.", Point { 0.6f, 0.74f }, 0.22f);   // a column, a step down-left of the first (w14 d)
    panel({ .rect = { 0, 0.38f, 1, 0.62f }, .bg = img::edge::remorse_face, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "В 08:40 она прочла моё. А я решил: занята.", .kind = BubbleKind::THOUGHT, .at = Point { 0.35f, 0.183f }, .width = 0.25f, .tailAt = Point { 0.4f, 0.3f } });
    co_await papik(Say { .text = "…а я сказал «тупорылая».", .at = Point { 0.283f, 0.75f }, .width = 0.3f, .tailAt = Point { 0.42f, 0.68f } });

    page();
    co_await fixTheDiary({ .rect = { 0, 0, 1, 0.42f }, .bg = img::prologue::monitor, .focus = { 0.5f, 0.42f } }, Point { 0.45f, 0.72f }, 0.42f);   // under the code on the empty black: right of it, it pressed on «позови меня» (w20 d, both readers)
    co_await catBack({ 0, 0.42f, 1, 0.28f });
    // к утру, the same as catBack(); his thought over him, not over the cat (reader review w1 F), and his whole face in the frame (w2 F: cut by the edge)
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::edge::pc_cat_back_he, .focus = { 0.78f, 0.3f }, .zoom = 1.3f });
    co_await papik(Say { .text = "ну, починил же.", .kind = BubbleKind::THOUGHT, .at = Point { 0.6f, 0.33f }, .tailAt = Point { 0.765f, 0.47f } });   // the trail stops before his chin: its circles on his eye read as glasses (reader review w10 d)
    L.apply(memory::edge::LoopIgnored {});   // no toast: the player is the only one who knows what happened
    co_return memory::edge::LoopIgnored {};
}

}   // namespace story

KN_SANDBOX(edge_evening) {
    story::Ledger L;
    co_await story::edgeEvening();
    co_await story::edgeTaskManager(L, story::memory::edge::Route::NIKA, story::world::care::Result {});
}

KN_SANDBOX(edge_task_held) {
    story::Ledger L;
    L.bonds.papikBondToKuni = story::Thresholds::kuniRomance;
    co_await story::edgeTaskManager(L, story::memory::edge::Route::NIKA, story::world::care::Result {});
}

KN_SANDBOX(edge_task_held_not_told) {
    story::Ledger L;
    L.bonds.papikBondToKuni = story::Thresholds::kuniRomance;
    co_await story::edgeTaskManager(L, story::memory::edge::Route::NIKA,
                                    story::world::care::Result { .door = story::memory::locked::DoorNotYours {} });
}

KN_SANDBOX(edge_task_ignored) {
    story::Ledger L;
    L.bonds.papikBondToKuni = 1;
    co_await story::edgeTaskManager(L, story::memory::edge::Route::NIKA, story::world::care::Result {});
}
