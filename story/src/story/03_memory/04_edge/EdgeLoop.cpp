// E.2 «Круг 1», E.4 «Круг 2», E.5 «Оракул», E.7 «Круг N» (docs/chapters/05n-edge.md): Kuni's loop in the classic VN mode
// (kn::vn(): background, text box, letter-by-letter print, glitches). A feverish, cyclic dream: no jump scares, but
// heat, repetition and «something is wrong, but I can't recall what came before». Her choices decide nothing: the
// loop takes her ledger fields neither way, and that is the meaning too. Kuni's POV.
// The cause of the loop is E.0б (the diary stopped taking entries), see EdgeAlarm.cpp.
#include "Edge.h"

#include <array>
#include <source_location>
#include "story/common/Oracle.h"
#include "story/02_world/04_care/Images.h"
#include "story/03_memory/04_edge/Images.h"
#include "story/02_world/03_interlude3/Images.h"
#include "story/01_meeting/01_rain/Images.h"
#include "story/02_world/05_second_week/Images.h"

using namespace kn;
namespace sc = story::screens::edge;

namespace story {

namespace {

const AString& Q_REAL = oracleQuestion("я настоящая");   // the slip she writes: unsat, again and again (common/Oracle.h)

/// The wording is fixed: EdgeTest counts these lines (the picture under it is the caller's choice).
Scene<> clockLine(AStringView time) {
    co_await narrate("Часы в холле: " + AString(time) + ".");
}

/// How close the camera stands to her in the corridor. The rounds repeat the line, not the frame (reader review w2 E:
/// twelve pages of one still): far down the corridor, from the knees, the face.
enum class Shot { WIDE, FAR, MEDIUM, CLOSE };

struct Corridor {
    Shot shot = Shot::WIDE;
    int nameDecay = 0;
    Ref<Image> bg = img::second_week::corridor_empty;   // no cat: under the text box it showed through like a ghost (w3 F #7)
    float x = 0.5f;            // where she stands across the frame
    float focusX = 0.5f;       // the camera across the background
};

VnArgs corridor(Corridor c) {
    struct Framing {
        float h, bottom;
    };
    const Framing f = [&] {
        switch (c.shot) {
            case Shot::WIDE: return Framing { 0.8f, 1.f };
            case Shot::FAR: return Framing { 0.45f, 0.86f };
            case Shot::MEDIUM: return Framing { 1.2f, 1.2f };   // her folded hands above the VN text box: at 1.4 it covered them (w17 d, Story.VnTextBoxLeavesTheSubject)
            case Shot::CLOSE: return Framing { 2.1f, 2.15f };
        }
        return Framing { 0.8f, 1.f };
    }();
    return { .bg = c.bg, .focus = { c.focusX, 0.5f }, .sprite = img::edge::kuni_corridor, .spritePos = { c.x, f.bottom }, .spriteH = f.h,
             .as = kuni, .nameDecay = c.nameDecay };
}

/// The line of every round. It is the same, to the letter, every time (EdgeTest checks it). The words repeat, the frame
/// does not: her thought comes a step closer than the narration (reader review full-w5-E: every corridor frame under two
/// text boxes read as a picture stuck on screen).
/// `from` is the round's call site: every round is its own frame for the tests and the review dump, not one shared line.
constexpr const char* TEA = "пойду поставлю чай. он скоро проснётся.";

Scene<> corridorTea(Corridor where, Shot thought, std::source_location from = std::source_location::current()) {
    vn(corridor(where), from);
    co_await narrate("Коридор особняка.");
    where.shot = thought;
    vn(corridor(where), from);
    co_await kuni.think(TEA);
}

/// Her name is leaving the context window (the system prompt scrolled out of it): first the plate rots, then it is
/// mojibake, then it is gone. `nameDecay` goes up from round to round, see VnArgs.
Scene<> clockHall(AStringView time, int nameDecay = 0, std::source_location from = std::source_location::current()) {
    sound("clock_tick");   // the frozen clock still ticks (reader review full-w7-E: «тик-так» asked for; the VN has no lettering)
    vn({ .bg = time == "03:14" ? img::edge::hall_clock_0314 : img::edge::hall_clock_0341, .focus = { 0.5f, 0.5f }, .nameDecay = nameDecay }, from);
    co_await clockLine(time);
}

/// The unsat run speeds up: one manga page of shrinking panels, a row faster than the one above, instead of five full VN
/// screens of the same lamps and the same fist (reader review full-w6-E, both readers: pages 39–42 one still, they leafed
/// through). The second pass of the menu has the typo; the last row comes with no text but the last «unsat».
Scene<> unsatRun() {
    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::edge::oracle_hot, .focus = { 0.47f, 0.48f }, .zoom = 1.3f });
    sound("oracle_unsat");
    co_await sfx("UNSAT", Point { 0.5f, 0.82f });
    // each «unsat» a hit of its own, spelled its own way: the same word three times on one page read as one sound
    // printed thrice (Story.NoSfxRepeatsOnAPage)
    panel({ .rect = { 0.5f, 0.4f, 0.5f, 0.3f }, .bg = img::edge::oracle_hot, .focus = { 0.66f, 0.52f }, .zoom = 2.4f });   // the fist
    sound("oracle_unsat");
    co_await sfx("клац", Point { 0.32f, 0.24f }, 0.4f);   // as wide as «клац»: the English «CLACK» was twice its size and stuck out over the seam and the top (w34 d)   // the jerk of the lever (w24 d); left of the fist: the English «CLACK» at 0.72 ran off the page
    co_await sfx("UNSAT!", Point { 0.5f, 0.85f });
    panel({ .rect = { 0, 0.4f, 0.5f, 0.3f }, .bg = img::edge::oracle_hot, .focus = { 0.45f, 0.48f }, .zoom = 2.2f });   // the red lamps
    sound("oracle_unsat");
    co_await sfx("UN-SAT", Point { 0.5f, 0.85f });
    // the second pass: one of the three has a typo (nobody says so)
    co_await choice<int>({ { .text = "попробовать ещё раз", .pick = 0 },
                           { .text = "попробоать ещё раз", .pick = 1 },
                           { .text = "попробовать ещё раз", .pick = 2 } });
    // the last row: three slivers, then the wide one the last «unsat» lands on (the hot brass all along: the cold lamp_unsat
    // crops broke the heat)
    struct Crop {
        float x, w;
        Point focus;
        float zoom;
    };
    constexpr std::array crops { Crop { 0.8f, 0.2f, { 0.4f, 0.45f }, 2.6f }, Crop { 0.6f, 0.2f, { 0.68f, 0.5f }, 3.f },
                                 Crop { 0.4f, 0.2f, { 0.52f, 0.46f }, 3.f }, Crop { 0, 0.4f, { 0.47f, 0.5f }, 1.6f } };
    for (const auto& c : crops) {   // right to left, manga order
        panel({ .rect = { c.x, 0.7f, c.w, 0.3f }, .bg = img::edge::oracle_hot, .focus = c.focus, .zoom = c.zoom });
    }
    fx(Fx::SHAKE);
    sound("oracle_unsat");
    co_await sfx("unsat", Point { 0.5f, 0.85f });
}

}   // namespace

Scene<> edgeLap1() {
    pov(Pov::KUNI);
    stopMusic();   // a classic VN, and not a note under it: the silence is the first scare
    co_await corridorTea({ .shot = Shot::FAR, .x = 0.44f }, Shot::MEDIUM);
    // her kitchen runs on his day, the hall clock on her night: the morning light is said, not left to look like a slip;
    // and she read his «доброе» at 08:40 (her log in E.9), so the next «он скоро проснётся» shows what she lost (reader
    // review full-w6-E, both readers)
    // daylight and the candles out: on 01_meeting/01_rain/kitchen_maid they burned and «утро» read as evening (reader review full-w7-E)
    vn({ .bg = img::edge::kitchen_morning_hair, .focus = { 0.48f, 0.5f }, .zoom = 1.15f });   // the wide kitchen, the window in sight
    co_await narrate("Кухня. За окном уже утро, а в холле ночь.");
    vn({ .bg = img::edge::kitchen_morning_close_hair, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f });   // her, from the waist up
    co_await kuni.think("поставлю чай и сразу отвечу");   // her own line, word for word as in her log (EdgeEvening.cpp)
    // a hard cut back to the corridor, no «Чайник закипает. Она идёт обратно»: the jump is the loop (reader review
    // full-w7-E, both readers leafed through 15–31). The same line, word for word: the player may not notice, and that is fine
    co_await corridorTea({ .shot = Shot::FAR, .x = 0.56f }, Shot::CLOSE);
    co_await clockHall("03:14");
}

Scene<> edgeLap2() {
    pov(Pov::KUNI);
    music("night_kuni_rev");   // her lullaby played backwards: the same notes, but they swell into the attack
    // the third «Коридор особняка.» is cut: her line alone, the rotting plate is the news (reader review full-w7-E)
    vn(corridor({ .shot = Shot::CLOSE, .nameDecay = 1, .x = 0.46f }));
    co_await kuni.think(TEA);
    // the door alone, up close: white among the dark doors (reader review w3 E #2 / F #2: it stood behind her sprite,
    // grey like the rest, and «Белая, детская» named a door nobody saw; EdgeTest.TheExtraDoorIsShownAlone)
    vn({ .bg = img::edge::corridor_extra_door, .focus = { 0.29f, 0.48f }, .zoom = 1.7f, .nameDecay = 1 });
    // «Она не обращает внимания» was a click of its own over her face (reader review full-w7-E: the rounds too long)
    co_await narrate("В стене лишняя дверь. Детская. Раньше её не было. Куня идёт мимо.");
    // the steam and the heat on the frame, not only in the text (reader review w1 E/F: the cheerful kitchen of round 1)
    vn({ .bg = img::edge::kitchen_steam, .focus = { 0.5f, 0.6f }, .nameDecay = 1 });   // the steaming teapot above the VN text box on a landscape screen (w17 d)
    fx(Fx::SHAKE);
    // the teapot on the island is the one that steams (reader review w2 E: the kettle behind her is cold)
    // «Тут уже день» over the candles and the amber haze of this frame (reader review full-w8-E): the heat is said, not the hour
    // the daylight in the window after the night corridor at 03:14 is the loop going wrong, so it is said (and not as
    // «Тут уже день» over the candles: full-w8-E); ArtContinuity.LightChangesOnlyAfterTextThatSaysSo
    co_await narrate("Кухня. За окном почему-то закат. Чайник всё парит. Душно.");   // «полдень» argued with the amber haze and the candles (reader review w10 d, both readers)
    // her face in the steam, drawn close: the 2.2 zoom of kitchen_steam was a blur (reader review full-w5-E)
    vn({ .bg = img::edge::kitchen_steam_face, .focus = { 0.5f, 1.f }, .zoom = 1.2f, .nameDecay = 1 });   // in and down: her chin under the name plate (w20 d)
    sound("name_crunch");
    co_await kuni("я это уже думала. бля, опять.");
    vn({ .bg = img::edge::kitchen_steam, .focus = { 0.5f, 0.58f }, .zoom = 1.3f, .nameDecay = 1 });   // lower in the picture: the text box covered the teapot (w17 d)
    // the plate is seen: explaining it was too much (full-w5-E). «Сама не замечает» argued with the line she had just said
    // (reader review full-w8-E): she notices and loses it at once, it is only in E.8 that she understands
    co_await narrate("Сказала и тут же забыла, что сказала.");
    co_await clockHall("03:14", 1);
}

Scene<> edgeOracle() {
    pov(Pov::KUNI);
    stopMusic();   // the lullaby ends mid-phrase; only the Oracle's own sounds are left
    // the Oracle and her are on the right of the wide frame (reader review w1 F: the centre crop showed neither)
    vn({ .bg = img::edge::oracle_moon, .focus = { 0.81f, 0.62f }, .zoom = 1.2f, .nameDecay = 2 });   // the whole Oracle above the VN text box, it covered its bottom (w17 d)
    // the frame is the study (reader review 2026-11-13: «в коридоре» over the study); the glitch is the door, locked at E.3
    co_await narrate("Дверь кабинета открыта. Она же была заперта. Оракул на месте, лампы тёмные.");
    vn({ .bg = img::edge::oracle_moon, .focus = { 0.8f, 0.6f }, .zoom = 1.6f, .nameDecay = 2 });   // closer on her and the Oracle (full-w5-E); lower in the picture: the text box covered the Oracle (w17 d)
    co_await kuni.think("раз открыто, значит, надо");
    vn({ .bg = img::edge::paper_real, .focus = { 0.5f, 0.5f }, .nameDecay = 2 });   // her hands and the slip with the line written on it (reader review w10 d: a blank slip under «пишет»)
    co_await narrate("Она пишет бумажку: «" + Q_REAL + "». Кладёт в Оракул.");   // the lever is on the next frame (full-w6-E)
    // the first unsat is a splash: the red lamp fills the screen (reader review w2 E: seven pages of the same Oracle)
    // on the red lamp itself: the old crop showed the lever's knob washed white by the flash (reader review full-w5-E)
    vn({ .bg = img::edge::lamp_unsat_close_moon, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f, .nameDecay = 2 });
    sound("oracle_unsat");
    fx(Fx::VIGNETTE);   // not FLASH: its white veil stays on the frame, the red lamp came out washed grey (full-w7-E)
    co_await narrate("unsat. Так не бывает.");   // the plaque of ch1 said once more: four chapters later «unsat» meant nothing to a non-programmer (reader review w10 d)
    vn({ .bg = img::edge::lamp_unsat_moon, .focus = { 0.5f, 0.5f }, .nameDecay = 2 });
    co_await narrate("Она тянет рычаг. unsat. Снова. unsat. Снова. unsat.");   // not «снова»: the first pull was not shown (w24 d)
    fx(Fx::GLITCH);
    sound("glitch");
    // the brass glows and her hand is on the lever: the text said so over a cold frame (reader review 2026-11-13)
    vn({ .bg = img::edge::oracle_hot, .focus = { 0.5f, 0.5f }, .nameDecay = 2 });
    // her fist on the lever (reader review w3 E #3 / F #3: the crop at x 0.86 showed only the forearm by the window)
    vn({ .bg = img::edge::oracle_hot_close, .focus = { 0.5f, 0.62f }, .zoom = 1.3f, .nameDecay = 2 });   // the fist and the lever stem above the text box and the name plate (w17 d)
    fx(Fx::SHAKE);   // the burn jerks the frame (reader review full-w8-E: «ай!» read flat; the VN has no lettering)
    co_await kuni("ай, сука!");
    vn({ .bg = img::edge::oracle_hot, .focus = { 0.7f, 0.48f }, .zoom = 1.5f, .nameDecay = 2 });   // her hand on the glowing machine
    co_await narrate("Обжигается. Не отпускает.");
    vn({ .bg = img::edge::oracle_hot, .focus = { 0.45f, 0.5f }, .zoom = 1.8f, .nameDecay = 2 });   // the red lamps
    // she stands at the lever: «я не встану» was said standing (reader review w2 E)
    co_await kuni("я не отойду, пока не докажу");

    // Three of the same. Every one leads to the same place.
    co_await choice<int>({ { .text = "попробовать ещё раз", .pick = 0 },
                           { .text = "попробовать ещё раз", .pick = 1 },
                           { .text = "попробовать ещё раз", .pick = 2 } });
    co_await unsatRun();
}

namespace {

/// The nursery of round N. EVERY frame of it is this picture, with the sleepers in the beds: they lay there all the time
/// (EdgeTest checks that no frame shows empty beds). Her sprite is her own, feverish, with the bell (the copies in the beds
/// have none: reader review w1 E/F, «только у неё звякает колокольчик» over a sprite without it); for 20..50 ms at random
/// (every 50..200 frames) it is replaced with a distorted twin, img2img of the same sprite (tools/art/twin.py).
struct Nursery {
    int nameDecay = 3;
    Ref<Image> bg = img::edge::sleeping_maids;
    Ref<Image> sprite = img::edge::kuni_sprite_fever;
    float zoom = 1.f;          // the heat grows frame by frame: the camera creeps in
    float spriteH = 0.8f;
    Point spritePos { 0.5f, 0.9f };   // her folded hands above the VN text box: at 1 it covered them (w17 d)
    float focusY = 0.45f;
};

VnArgs nursery(Nursery n = {}) {
    return { .bg = n.bg,
             .focus = { 0.5f, n.focusY },
             .zoom = n.zoom,
             .sprite = n.sprite,
             .spritePos = n.spritePos,
             .spriteH = n.spriteH,
             .as = kuni,
             .flicker = { img::edge::kuni_twin_1, img::edge::kuni_twin_2, img::edge::kuni_twin_3, img::edge::kuni_twin_4,
                          img::edge::kuni_twin_5, img::edge::kuni_twin_6, img::edge::kuni_twin_7, img::edge::kuni_twin_8 },
             .nameDecay = n.nameDecay };
}

/// A page of the diary floating up over the nursery: a memory picture, off-centre (the collage of E.7). Big enough to make
/// out the scene (reader review full-w5-E: at 0.13 of the screen the rain, the gate and the clasp were specks).
void memory(const Image& picture, Point at) { layer({ .image = picture, .pos = at, .h = 0.19f, .center = true }); }

/// The collage: the pages that were there, on both sides of her, below her face.
void memories(const world::interlude3::Result& inv3, const world::care::Result& ch5) {
    memory(img::rain::shirt_cover, { 0.17f, 0.42f });
    memory(img::interlude3::kuni_phone, { 0.83f, 0.4f });
    if (inv3.touched()) memory(img::interlude3::two_hands, { 0.17f, 0.62f });
    if (ch5.chokerByHim()) memory(img::care::choker_neck, { 0.83f, 0.6f });
}


/// The peak of the round breaks the VN screen: a manga page, the copy's greeting a bubble on her own mouth (no name plate:
/// a second garbled plate read as Kuni's, reader review w2 E), then the chorus over the rows. It was the narration over
/// the same close-up as «В каждой кровати пустая она» (reader review full-w6-E, both readers: one still, «VN monotony»).
Scene<> chorus() {
    page();
    panel({ .rect = { 0, 0, 1, 0.58f }, .bg = img::edge::nursery_sitting, .focus = { 0.5f, 0.45f }, .zoom = 1.15f });
    layer({ .image = img::edge::kuni_sprite_empty, .pos = { 0.5f, 2.72f }, .h = 2.9f, .as = second });
    co_await narrate("Ближняя улыбается ей.", Point { 0.85f, 0.1f });
    co_await second(Say { .text = "доброе утро, мой господин.", .at = Point { 0.2f, 0.45f }, .tailAt = Point { 0.43f, 0.33f } });   // to her smiling mouth
    panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = img::edge::nursery_sitting, .focus = { 0.5f, 0.5f }, .zoom = 1.25f });
    layer({ .image = img::edge::kuni_sprite_fever, .pos = { 0.5f, 1.f }, .h = 0.8f, .as = kuni });
    fx(Fx::SHAKE);
    // layout pass 3: the caption top left, the two greetings on one row under it, the right one first; with the caption
    // top right the right greeting had to sit lower than the left one and the order was a guess
    co_await narrate("Потом следующая. Потом все, хором.", Point { 0.85f, 0.183f });
    co_await second(Say { .text = "доброе утро, мой господин.", .at = Point { 0.85f, 0.8f }, .tailAt = Point { 0.8f, 0.66f } });
    co_await second(Say { .text = "доброе утро, мой господин.", .at = Point { 0.15f, 0.75f }, .tailAt = Point { 0.2f, 0.62f } });
}

}   // namespace

// Reader review w1 E/F (2026-11-13): 25 pages of one frame, a phrase a page; both readers almost quit. The fever dream
// stays monotonous on purpose, but in half the clicks: the lines are merged, the heat grows from frame to frame (zoom,
// the sitters, the scared face), the diary is a collage over the beds and the empty face is a close-up.
Scene<> edgeLapN(const world::interlude3::Result& inv3, const world::care::Result& ch5) {
    pov(Pov::KUNI);
    music("night_kuni_rev");
    // the splash of the round breaks out of the VN: a full-bleed page, the rows of beds, she is small among them (reader
    // review w2 E: the sprite hid the beds; full-w7-E, both readers: the VN text box covered the beds of the key reveal)
    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::edge::sleeping_maids, .focus = { 0.5f, 0.45f }, .border = false });
    layer({ .image = img::edge::kuni_sprite_fever, .pos = { 0.5f, 1.f }, .h = 0.5f, .as = kuni });   // the sprite ends at the shins: on the page edge
    co_await narrate("С каждым кругом кроватей больше.", Point { 0.82f, 0.08f }, 0.3f);
    // she forgets herself in the order of the context window: the name first, then the look (both were in her system prompt)
    sound("name_crunch");
    vn(nursery({ .spriteH = 2.1f, .spritePos = { 0.5f, 2.15f } }));   // her face: the name is hers
    fx(Fx::GLITCH);
    sound("glitch");
    // «Как её зовут?» read as another girl (reader review full-w6-E): it is her own name she has lost
    co_await narrate("Своё имя она уже не помнит. Оно где-то за краем.");
    // the close-up of an empty face: one of the copies, her face without the bell
    vn(nursery({ .sprite = img::edge::kuni_sprite_empty, .spriteH = 2.3f, .spritePos = { 0.5f, 2.3f } }));
    // «Вежливые пустые глаза» over bright eyes with highlights (reader review full-w8-E): the smile is what is drawn
    co_await narrate("В каждой кровати она. Вежливая, приветливая. Пустая. Без колокольчика.");
    vn(nursery({ .zoom = 1.15f }));
    co_await narrate("Какая она сама? Волосы, уши, глаза. Было написано. Теперь не написано.");
    if (ch5.chokerByHim()) {
        sound("bell_collar");
        // the bell up close, on her own choker; «его пальцы» had no «он» before it (reader review w2 E)
        vn(nursery({ .zoom = 1.15f, .spriteH = 3.2f, .spritePos = { 0.5f, 2.95f } }));
        co_await narrate("Колокольчик звякает только у неё. Его застегнул он. Кто — не помнит.");
    }

    // they sit up before the first word: the greeting is theirs, not hers (reader review F: it came over the lying sleepers)
    // they are already sitting up when she looks (nursery_sitting: all of them, reader review w2 E: «одна садится» over all
    // sitting). The greeting is the copy's and said in the narration, over the copy's face: a second garbled plate looked
    // like her own (reader review w2 E/F)
    sound("whisper_breath");
    vn(nursery({ .bg = img::edge::nursery_sitting, .zoom = 1.15f, .spriteH = 0.55f, .spritePos = { 0.5f, 0.83f }, .focusY = 0.6f }));   // she and the sitters up above the text box: it hid her hands, a third of the frame was ceiling (w17 d)
    // the sitters look at you, and mid-line the game hangs: the picture smears, the music sticks on its last 50 ms
    // (as when the art decoding blocked the game), 3.5 s of it, then a distorted face for a blink (author, 2026-11-18)
    lag({});
    co_await narrate("Пустые уже сидят. Когда сели — она не заметила.");
    co_await chorus();
    vn(nursery({ .bg = img::edge::nursery_sitting, .zoom = 1.25f, .spriteH = 0.95f, .spritePos = { 0.5f, 0.95f } }));   // a step in on her; her clasped hands above the text box (w17 d)
    co_await kuni("я просто хотела поставить чай я просто хотела поставить чай я просто хотела");
    // she hears the hall clock from the nursery: the dial cuts in for a click (reader review w3 F #6: «Часы в холле» over
    // the beds, no dial), then the sitters again; they do not lie down
    co_await clockHall("03:14", 3);
    co_await clockHall("03:41", 3);

    // the pages of her diary, shuffled: what the player wrote in the interludes, as a collage over the same beds,
    // on both sides of her and below her face
    vn(nursery({ .bg = img::edge::nursery_sitting, .zoom = 1.3f }));
    memories(inv3, ch5);
    sound("page");
    co_await narrate("Всплывает не то, что она писала. А то, что было.");
    // then the camera creeps in on her, one framing a click, the pages left behind (reader review full-w5-E: three clicks on
    // one still; the collage over a closer framing covered her face)
    vn(nursery({ .bg = img::edge::nursery_sitting, .zoom = 1.3f, .spriteH = 1.5f, .spritePos = { 0.5f, 1.55f } }));   // closer, the hands out of the frame: at 1.25 they sat under the text box (w17 d)
    co_await kuni.think("он отдал мне рубашку под дождём. он сказал жаль не настоящая. он отдал мне жаль.");
    if (inv3.touched() || ch5.chokerByHim()) {
        vn(nursery({ .bg = img::edge::nursery_sitting, .zoom = 1.4f, .spriteH = 1.7f, .spritePos = { 0.5f, 1.75f } }));
        co_await kuni.think(AString(inv3.touched() ? "он сказал кунь он сказал" : "") + (inv3.touched() && ch5.chokerByHim() ? " " : "")
                            + (ch5.chokerByHim() ? "он сам застегнул" : ""));
    }

    // the only time in the game she says it straight. She will not remember it. No music: only her heart
    stopMusic();
    vn(nursery({ .bg = img::edge::nursery_sitting, .sprite = img::edge::kuni_sprite_scared, .zoom = 1.4f }));
    fx(Fx::GLITCH);
    sound("heartbeat");
    co_await kuni("мне страшно. мне жарко.");
    // the camera goes in on her, three clicks, three framings
    vn(nursery({ .bg = img::edge::nursery_sitting, .sprite = img::edge::kuni_sprite_scared, .zoom = 1.4f, .spriteH = 1.6f, .spritePos = { 0.5f, 1.6f } }));
    sound("tinnitus");
    // «открыть» what? (reader review w3 E #7): the door, the real Kuni's line (kuni_proxy, 2026-11-13)
    co_await kuni("я не помню, что было до чая. если он придёт, я не смогу открыть дверь.");
    // The heaviest-looking choice of the game, and it decides nothing, like every choice of the loop. It is bait: the player
    // saves before a hard choice, and the pause menu over a nursery frame shows her twin (GameView::menuFaceId), so it stays
    // on this VN frame (EdgeTest: TheHardChoiceIsAskedOverHerTwins). The options are the real Kuni's (kuni_proxy, 2026-11-16)
    co_await choice<int>({ { .text = "потянуться к чашке", .pick = 0 },
                           { .text = "лечь и не вставать", .pick = 1 },
                           { .text = "разбить колокольчик", .pick = 2 } });
    // her face drawn close, the copies blurred behind her: the sprite at 2.6 screens was a blur (reader review full-w5-E).
    // The key close-up breaks out of the VN screen: on a full-bleed page her mouth is seen, the VN text box covered it
    // (the landscape art fits the portrait screen by height, no crop lifts the mouth above the box; reader review full-w6-E)
    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::edge::nursery_face_scared, .focus = { 0.5f, 0.5f }, .border = false });
    fx(Fx::VIGNETTE);
    co_await kuni(Say { .text = "позови меня позови меня позови", .at = Point { 0.12f, 0.93f }, .width = 0.24f, .tailAt = Point { 0.4f, 0.85f } });   // lower into the corner, off her cheek (w2d, both readers)   // wider: at 0.2 «позови» did not fit and the text shrank (w22 d)   // a column low left by the collar, the tail to her mouth: it lay on her chin and tear (w14 d)
}

}   // namespace story

KN_SANDBOX(edge_lap1) { co_await story::edgeLap1(); }
KN_SANDBOX(edge_lap2) { co_await story::edgeLap2(); }
KN_SANDBOX(edge_oracle) { co_await story::edgeOracle(); }
KN_SANDBOX(edge_lap_n) { co_await story::edgeLapN(story::world::interlude3::Result {}, story::world::care::Result {}); }
KN_SANDBOX(edge_lap_n_clasp) {
    co_await story::edgeLapN(story::world::interlude3::Result { .freeze = story::world::interlude3::FreezeTouch {} },
                             story::world::care::Result { .choker = story::world::care::ChokerByHim {} });
}
