// I.2 «Оракул» 🪄. A brass automaton with two lamps, `sat` and `unsat`. The tutorial mini-game «Докажи»: three slips of
// paper in any order (nothing to lose, only silly things to ask), then the slip that is not a game, then the long
// formula about the cat and the closed rooms. The lamp captions are drawn by the engine.
#include "story/01_meeting/01_rain/Scenes.h"
#include "story/01_meeting/02_interlude1/Images.h"
#include "story/common/Oracle.h"

#include <array>
#include <optional>

using namespace kn;

namespace story {

namespace {

struct PaperPlace {};   // «в доме 12 стульев и 1 человек, и всем хватает места» — sat
struct PaperWarm {};    // «существует стул, на котором тепло» — unsat
struct PaperLucky {};   // «я тут случайно» — both lamps flicker and go out
using Paper = std::variant<PaperPlace, PaperWarm, PaperLucky>;

// The slips themselves: affirmative, the lamp must read one way (common/Oracle.h)
const AString& Q_PLACE = oracleQuestion("В доме 12 стульев и 1 человек, и всем хватает места");
const AString& Q_WARM = oracleQuestion("Существует стул, на котором тепло");
const AString& Q_LUCKY = oracleQuestion("Я тут случайно");
// unsat: «оставят и без пользы». She can't tell if that is good news (her usefulness is all she has)
const AString& Q_USEFUL = oracleQuestion("Меня оставят, только если я буду полезной");

/// One round of the game on its own page. Each round has its own grid and its own crops: the same three full-width rows
/// three times running read as one page repeated (reader review w2a, item 7). Rows are read right to left, so a tall
/// column is the first panel only on the right.
struct Round {
    Rect ask;              // she takes a slip and thinks
    Point askFocus;
    float askZoom = 1.f;
    Rect paper;            // the slip
    float paperZoom = 1.f;
    Rect lamp;             // the answer
    Quad paperQuad {};     // a slanted gutter for the last, silliest round
    bool slot = false;     // the slip goes into the slot, not the writing hand again (full-w8 leftovers: the same art each round)
    std::optional<Point> slipAt;   // where the slip's caption goes in this round's paper panel, if not where each slip has it (w22 a: Point {} is the centre, not «unset»; std: AOptional's ctor isn't constexpr)
};

constexpr std::array ROUNDS = {
    Round { .ask = { 0, 0, 1, 0.33f }, .askFocus = { 0.45f, 0.4f }, .paper = { 0, 0.33f, 1, 0.34f }, .lamp = { 0, 0.67f, 1, 0.33f } },
    Round { .ask = { 0.6f, 0, 0.4f, 1 }, .askFocus = { 0.63f, 0.45f },
            .paper = { 0, 0, 0.6f, 0.45f }, .paperZoom = 1.12f, .lamp = { 0, 0.45f, 0.6f, 0.55f }, .slot = true },
    Round { .ask = { 0.45f, 0, 0.55f, 0.4f }, .askFocus = { 0.58f, 0.35f }, .askZoom = 1.4f,
            .paper = { 0, 0, 0.45f, 0.4f }, .paperZoom = 1.8f, .lamp = { 0, 0.4f, 1, 0.6f },
            .paperQuad = { { 0, 0 }, { 1, 0 }, { 0.82f, 1 }, { 0, 1 } },
            .slipAt = Point { 0.5f, 0.68f } },   // under the top of her low cloud across the gutter, read before it: at the top the caption was read first, out of turn (w22 a p59)
};

/// The left `share` of `r` and the rest on the right.
constexpr Rect leftPart(Rect r, float share) { return { r.x, r.y, r.w * share, r.h }; }
constexpr Rect rightPart(Rect r, float share) { return { r.x + r.w * share, r.y, r.w * (1 - share), r.h }; }

/// Her line over the lamp: she stands at the machine off the frame. Under a full-width row she is off the bottom; beside a
/// row cut short by her tall column (the slot round) she is right of it, so the tail goes there, not out of the page.
constexpr Point lineAt(Rect lamp, float y) { return lamp.w < 1 ? Point { 0.72f, y } : Point { 0.2f, y }; }
constexpr Point tailTo(Rect lamp, float y) { return lamp.w < 1 ? Point { 1.05f, y } : Point { 0.2f, 1.05f }; }

/// The slip's caption: where this round puts it, or where the slip has it.
constexpr Point slipAt(const Round& round, Point own) { return round.slipAt.value_or(own); }

/// The slip is her thought (all four alike, the author w22 a): the trail goes to her across the gutter, out of the right
/// border when her frame is right of the slip, else up into the frame above.
constexpr Point slipTail(const Round& round, Point at) { return round.ask.x > round.paper.x ? Point { 1.05f, at.y } : Point { at.x, -0.05f }; }

// The lever on `oracle_close` and the way it goes down, in fractions of the picture
constexpr Rect LEVER { 0.6f, 0.47f, 0.08f, 0.13f };
constexpr Point LEVER_PULL { 0.01f, 0.18f };

/// ✋ She pulls the lever herself, every slip (kn::interact): the lamp comes with the lever down, and its last frame
/// stays the panel's art. The author: four slips in the story and one pull in the hand was odd (2026-11-20).
Scene<> pull(PanelArgs p, Ref<Image> result, gesture::Sound sound, std::source_location where = std::source_location::current()) {
    p.bg = img::interlude1::oracle_close;
    panel(std::move(p), where);   // where the round asks for it: the editor finds the panel by its line
    co_await interact(gesture::Drag { .zone = LEVER, .along = LEVER_PULL, .frames = { img::interlude1::oracle_lever_mid, result },
                                      .sound = std::move(sound) },   // the lever and the lamp, as the lever comes down
                      "потянуть рычаг");
}

// The answers are coroutines of their own with the lamp row by value: a capturing coroutine lambda in `match` would
// outlive its captures (the overload set lives only inside `match`)
Scene<> answer(PaperPlace, const Round& round) {
    const Rect lamp = round.lamp;
    const Point place = slipAt(round, Point { 0.7024f, 0.27f });
    co_await kuni(Say { .text = "«" + Q_PLACE + ".»", .kind = BubbleKind::THOUGHT, .at = place, .width = 0.36f, .tailAt = slipTail(round, place) });   // her thought, as the fourth slip (w22 a); lower: its top met the English «Right. What could I check» cloud above (layout pass 2)
    co_await pull({ .rect = lamp, .focus = { 0.55f, 0.55f } }, img::interlude1::oracle_lever_sat, "oracle_sat");
    // co_await narrate("Левая лампа: sat.", Point { 0.8853f, 0.0775f });
    co_await kuni(Say { .text = "Ну да. Места всем хватает. Людей нет.", .at = lamp.w < 1 ? lineAt(lamp, 0.62f) : Point { 0.15f, 0.62f }, .width = lamp.w < 1 ? 0.5f : 0.3f, .tailAt = tailTo(lamp, 0.86f) });   // left of lineAt's 0.2 under the full-width row: the English oval touched the lit left lamp, the answer itself (w33 a p61)   // narrower: the Russian was a low oval; at 0.28 the English ran off the page bottom (w17 a)   // wider and up: the tall English cloud ran out of the panel bottom (w16 a)   // higher: the 5-line English cloud ran off the page bottom under the short lamp row (layout pass 1); she stands at the machine, off the bottom: a short tail down, not up across the slip (w7a p61)
}

Scene<> answer(PaperWarm, const Round& round) {
    const Rect lamp = round.lamp;
    const Point warmAt = slipAt(round, Point { 0.8f, 0.76f });
    co_await kuni(Say { .text = "«" + Q_WARM + ".»", .kind = BubbleKind::THOUGHT, .at = warmAt, .width = round.paper.w < 1 ? 0.5f : 0.33f, .tailAt = slipTail(round, warmAt) });   // her thought, as the fourth slip; wider in a part-width slip panel: a cloud is narrower inside than a box, 0.33 was a syllable column (w22 a); down onto the brass body and the gears: at 0.5 it hid the right lamp, the one that lights unsat (w22 a); lower, under the lamps: at the top it was read before «Ещё одну. Что теперь?» in the tall column; a column, not an English strip (w16 a)
    co_await pull({ .rect = lamp, .focus = { 0.55f, 0.55f } }, img::interlude1::oracle_lever_unsat, "oracle_unsat");
    // co_await narrate("Правая лампа: unsat.", Point { 0.775f, 0.1375f });
    co_await kuni(Say { .text = "Я проверяла", .at = lineAt(lamp, 0.88f), .width = 0.44f, .tailAt = tailTo(lamp, 0.88f) });   // two lines, not a one-line strip (w20 a)
}

Scene<> answer(PaperLucky, const Round& round) {
    const Rect lamp = round.lamp;
    const Point luckyAt = slipAt(round, Point { 0.8848f, 0.1406f });
    co_await kuni(Say { .text = "«" + Q_LUCKY + ".»", .kind = BubbleKind::THOUGHT, .at = luckyAt, .width = round.paper.w < 0.5f ? 0.6f : 0.3f, .tailAt = slipTail(round, luckyAt) });   // her thought, as the fourth slip; wider in the narrow slanted slip of the third round: 0.3 broke «случайно» letter by letter (w22 a)
    co_await pull({ .rect = rightPart(lamp, 0.45f), .focus = { 0.55f, 0.55f } }, img::interlude1::oracle_lever_dark, "glitch");
    fx(Fx::DARK);
    // co_await narrate("Обе лампочки мигают. И гаснут.", Point { 0.75f, 0.18f });
    co_await sfx("миг-миг", Point { 0.45f, 0.7f });   // down onto the machine's body, under the lamps and gears the caption is about (w26 a p65; narrowed to the shelves it broke «МИ-Г-МИГ»)   // lower again: the right end of the turned word went under the caption (sfxCoverError)   // lower: it still lay on «гаснут.», the last Russian line (layout pass 3); under the caption, not over its last line (layout pass 1); over the lamps, before the «щёлк» (w8a p62)
    co_await sfx("щёлк", Point { 0.5f, 0.87f });   // on the base at the bottom edge: it covered the machine (w26 a p65)   // a step right: it crossed the gutter onto her frame (layout pass 3); higher, with «миг-миг» over it: the big letters ran off the page bottom (layout pass 2)   // the lamps go out with a sound (w7a p62, SFX asked by readers)
    // her face on the beat, not the machine alone (reader review w1a, item 1)
    panel({ .rect = leftPart(lamp, 0.45f), .bg = img::interlude1::oracle_unfair, .focus = { 0.6f, 0.32f }, .zoom = 1.6f });
    co_await kuni(Say { .text = "…так нечестно", .at = lamp.w < 1 ? Point { 0.33f, 0.79f } : Point { 0.275f, 0.85f }, .width = lamp.w < 1 ? 0.8f : 0.425f, .tailAt = lamp.w < 1 ? Point { 0.5f, 0.45f } : Point { 0.3625f, 0.65f } });   // the full-width lamp rows: lower-left, the tail short to her chin (the author, editor 2026-11-25)   // a bit higher, under her chin: from the corner its tail ran over a third of the frame (layout pass 2)   // the slot round's face panel is a narrow strip: 0.425 broke the word letter by letter off the page (layout pass 1)
}

Scene<> ask(const Paper& paper, const Round& round) {
    if (round.slot) {
        panel({ .rect = round.paper, .bg = img::interlude1::oracle_close_close, .focus = { 0.5f, 0.5f }, .zoom = round.paperZoom });   // the slot close: a close-up of its own (ArtDensityTest)
    } else {
        panel({ .rect = round.paper, .quad = round.paperQuad, .bg = img::interlude1::paper, .focus = { 0.5f, 0.5f }, .zoom = round.paperZoom });
    }
    sound("page");
    co_await std::visit([&round](auto p) { return answer(p, round); }, paper);
}

}   // namespace

Scene<> inv1Oracle() {
    page();
    music("mystery");
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::interlude1::oracle, .focus = { 0.6f, 0.4f } });
    sound("door");
    // a strip over her head and the plate on the left: the tall box sat on her face (FaceZoneTest)
    // two plates, the room and then the machine above it, not one banner across the frame (WIDE, the author 2026-11-15)
    // co_await narrate("Кабинет. Пыль, книги, глобус.", Point { 0.8f, 0.08f }, 0.36f);   // right to left: the room first
    // co_await narrate("На тумбе латунный автомат: шестерёнки наружу, две лампочки.", Point { 0.22f, 0.1f }, 0.36f);
    co_await narrate("Табличка: «Оракул. Спрашивай только то, что можно проверить. sat — так бывает. unsat — так не бывает».", Point { 0.22f, 0.37f }, 0.3f);   // narrower: in English four long lines (w16 a)   // the lamps explained once (w5a: «SAT/UNSAT мне ни о чём не говорит»)
    co_await kuni(Say { .text = "Ну давай поиграем", .kind = BubbleKind::THOUGHT, .at = Point { 0.2834f, 0.83f }, .tailAt = Point { 0.55f, 0.6625f } });   // lower, under the taller sign column (w16 a)

    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::interlude1::oracle_close, .focus = { 0.5f, 0.5f } });

    bool placed = false, warm = false, lucky = false;
    for (size_t round = 0; round < std::size(ROUNDS); ++round) {
        page();
        // the setup beat before the choice (Story.ChoicesHaveSetupBeat): she takes a slip and thinks what to ask
        const Round& layout = ROUNDS[round];
        panel({ .rect = layout.ask, .bg = img::interlude1::ask, .focus = layout.askFocus, .zoom = layout.askZoom });
        // the third is not «последняя»: the fourth slip and the formula still come (reader review w1a, item 4)
        static constexpr std::array THINK = { "Так. Что бы у него проверить?", "Ещё одну. Что теперь?", "И ещё одну глупую" };
        static_assert(std::size(THINK) == std::size(ROUNDS));
        const bool shortRight = layout.ask.h <= 0.5f && layout.ask.w < 1;   // the third round's short right frame
        co_await kuni(Say { .text = THINK[round], .kind = BubbleKind::THOUGHT, .at = layout.ask.h > 0.5f ? Point { 0.5f, 0.12f } : shortRight ? Point { 0.2f, 0.5f } : Point { 0.86f, 0.32f },
                            .width = shortRight ? AOptional<float>(0.36f) : layout.ask.h > 0.5f ? AOptional<float>() : AOptional<float>(0.26f), .tailAt = Point { 0.6f, 0.309f } });   // the first round: on the bookshelf right of her head, the first corner: under her chin the trail lay on the hand with the pencil and the English cloud crossed into the slip panel (w22 a)   // the short right frame: up and left onto the window, it lay on her hands with the pencil (w16 a)   // the short right frame of the third round: by her face, not at the bottom with a trail across the frame (layout pass 2)   // in the tall right column (read first) the cloud goes over her head, not at the page bottom after the slip (layout pass 1)
        auto paper = co_await choice<Paper>({
            { .text = "«" + Q_PLACE + "»", .pick = PaperPlace {}, .visible = !placed },
            { .text = "«" + Q_WARM + "»", .pick = PaperWarm {}, .visible = !warm },
            { .text = "«" + Q_LUCKY + "»", .pick = PaperLucky {}, .visible = !lucky },
        });
        std::visit([&](auto p) {
            if constexpr (std::is_same_v<decltype(p), PaperPlace>) placed = true;
            if constexpr (std::is_same_v<decltype(p), PaperWarm>) warm = true;
            if constexpr (std::is_same_v<decltype(p), PaperLucky>) lucky = true;
        }, paper);
        co_await ask(paper, layout);
    }

    // the slip that is not a game: the slip and the lamp in the right column, her face down the whole left one (the
    // rounds were rows of the same three frames, full-w8 leftovers)
    page();
    panel({ .rect = { 0.42f, 0, 0.58f, 0.55f }, .bg = img::interlude1::paper, .focus = { 0.55f, 0.5f }, .zoom = 1.3f });
    co_await narrate("Четвёртую она пишет всерьёз. Долго. Стирает, пишет снова.", Point { 0.76f, 0.26f }, 0.44f);   // up with the slip cloud left of it: its top stays above that one, read first (w33 a p67); low enough to stay inside the frame
    co_await sfx("шкряб", Point { 0.55f, 0.75f });   // the eraser on the slip (w8a p63)
    co_await kuni(Say { .text = "«" + Q_USEFUL + ".»", .kind = BubbleKind::THOUGHT, .at = Point { 0.275f, 0.27f }, .width = 0.46f, .tailAt = Point { -0.05f, 0.27f } });   // out of the left border to her frame, level and short: down to her sleeve the trail lay on the writing hand (w33 a p67); to her sleeve at the left edge; up and right: its bottom was on her writing hand (w17 a)
    // the serious slip: the red lamp comes with the lever down, as in the game rounds
    co_await pull({ .rect = { 0.42f, 0.55f, 0.58f, 0.45f }, .focus = { 0.5f, 0.5f }, .zoom = 1.2f }, img::interlude1::oracle_lever_unsat, "oracle_unsat");
    // co_await narrate("Unsat.", Point { 0.82f, 0.1f });   // up by the window: at the bottom it was read after her lines across the gutter (w22 a)
    // her face rereading the slip: the emotion of the beat is hers, not the lamp's (reader review w1a, item 1)
    panel({ .rect = { 0, 0, 0.42f, 1 }, .bg = img::interlude1::oracle_unsure, .focus = { 0.6f, 0.4f }, .zoom = 1.2f });
    co_await kuni(Say { .text = "Значит, оставят и без пользы?", .kind = BubbleKind::THOUGHT, .at = Point { 0.65f, 0.1136f }, .width = 0.4f, .tailAt = Point { 0.5375f, 0.3375f } });   // right, over her sleeve: the tail of «…мм» to her mouth passes left of it (w32 a p. 67)   // a step right: the tail of «…мм» up to her face runs left of it, not through it (w22 a); under her chin: at the top of the tall column it was level with the slip and read before «Рычаг. Unsat.» (layout pass 2)
    co_await kuni(Say { .text = "…мм. Радоваться или беситься — хз.", .at = Point { 0.33f, 0.91f }, .tailAt = Point { 0.4125f, 0.625f } });   // on the apron under her arms, the tail to her mouth: up her cheek it read as a tail to «Значит…», and it lay on her crossed arms (w32 a p. 67)   // the tail up her left cheek, past the cloud: to her mouth it ran into «Значит…» (w22 a); below «Значит…», the tail to her mouth (layout pass 2)
    // co_await narrate("Не понимает, радоваться или нет.", Point { 0.425f, 0.9f });

    // the formula is the picture: a huge scribbled sheet spilling off the cabinet, not a box retelling it over the floor
    // (full-w8 leftovers); the moon strip says time passes (w6a)
    page();
    panel({ .rect = { 0, 0, 1, 0.25f }, .bg = img::interlude1::moon, .focus = { 0.5f, 0.5f } });
    co_await narrate("Напоследок, просто так: формула, как кот попадает в закрытые комнаты.", Point { 0.8f, 0.47f }, 0.3f);   // narrower: in English five wide lines (w16 a)
    panel({ .rect = { 0, 0.25f, 1, 0.75f }, .bg = img::interlude1::formula_sheet, .focus = { 0.5f, 0.5f } });
    co_await sfx("шур-шур", Point { 0.3f, 0.17f });   // on the desk, off the hand with the pencil at the top (w17 a); left of the edge: SCRATCH-SCRATCH ran off the page (layout pass 1)
    // co_await narrate("Луна ползёт по паркету. Формула всё длиннее.", Point { 0.18f, 0.92f });

    page();
    sound("oracle_sat");
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::interlude1::lamp_sat, .focus = { 0.5f, 0.5f } });
    // co_await narrate("Sat. Тихий звон лампочки.", Point { 0.8436f, 0.1168f });
    co_await sfx("пинь", Point { 0.2f, 0.45f });   // the «звон» heard, not only told (w7a p64): a glass ping, not a bell word (TextLint.BellSoundWordOnlyWithHerBell)

    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::interlude1::purr, .focus = { 0.5f, 0.45f } });
    soundLoop("kuni_nya", "kuni_purr_loop");
    co_await sfx("мррр…", Point { 0.1881f, 0.0919f });
    co_await kuni(Say { .text = "Доказала. Никто не видел, а мне всё равно зашло.", .kind = BubbleKind::THOUGHT, .at = Point { 0.86f, 0.45f }, .width = 0.24f, .tailAt = Point { 0.62f, 0.42f } });   // down onto the dark room, off her right ear (w26 a p69)   // left to right on the taller panel
    co_await kuni(Say { .text = "Странно. Ну и пусть.", .kind = BubbleKind::THOUGHT, .at = Point { 0.86f, 0.7f }, .join = true, .width = 0.175f, .noTail = true });
}

}   // namespace story

KN_SANDBOX(inv1_oracle) { co_await story::inv1Oracle(); }
