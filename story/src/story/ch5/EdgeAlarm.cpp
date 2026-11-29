// E.0 «03:14» and E.0б «Дневник не пишет» (docs/chapters/05n-edge.md): the alarm card hangs over an empty place, the diary
// stops taking entries (the cause of the loop: her thoughts have nowhere to go). Ends with the manga page sliding
// down and the first VN screen under it. Kuni's POV.
#include "Edge.h"

#include <algorithm>
#include <array>
#include "story/images/Edge.h"
#include "story/images/Inv2.h"
#include "story/images/Inv3.h"
#include "story/images/Inv4.h"
#include "story/images/Prologue.h"

using namespace kn;
namespace sc = story::screens::edge;

namespace story {

namespace {

/// Her diary pages as they are by now (they stay on their places: the old entries are not lost, the new ones don't hold).
std::vector<AString> oldPages(const Ledger& L) {
    std::vector<AString> pages;
    if (L.diary.has(Diary::NAME)) pages.push_back("меня зовут Куни. я сама так решила");
    if (L.diary.has(Diary::HIM)) pages.push_back("он вышел под дождь без зонта");
    if (L.diary.has(Diary::ORACLE)) pages.push_back("sat. мне понравилось. никто не видел");
    if (L.diary.has(Diary::EGE)) pages.push_back("сказала ege, что она не тупая");
    if (L.diary.has(Diary::MINE)) pages.push_back("написала «мой». не стёрла");
    if (L.diary.has(Diary::NOT_REAL)) pages.push_back("он сказал «жаль не настоящая»");
    if (L.diary.has(Diary::WARMTH)) pages.push_back("тепло. не знаю, что это");   // the last one that went through
    return pages;   // no «…» stand-in: on a full disk it read as a new line that went through (reader review full-w7-E)
}

/// What she tries to write: the moments of chapters 1–5 that are not in the diary yet; with none left, three last
/// thoughts. Any of them: none will stay.
std::vector<std::pair<AString, AString>> candidates(const Ledger& L, const Inv3Result& inv3, const Ch5Result& ch5) {
    std::vector<std::pair<AString, AString>> r;   // button, line in the diary
    const auto add = [&](Moment m, AStringView button, AStringView line) {
        if (L.moments.has(m) && !L.kept(m)) r.emplace_back(AString(button), AString(line));
    };
    add(Moment::PAPIK_GAVE_KUNI_HIS_SHIRT, "Он отдал мне рубашку под дождём", "он отдал мне рубашку под дождём");
    add(Moment::KUNI_PURRED_ON_PAPIKS_LAP, "Я мурчала у него на коленях", "я мурчала у него на коленях");
    add(Moment::PAPIK_KISSED_KUNIS_HEAD, "Он поцеловал меня в макушку", "он поцеловал меня в макушку");
    add(Moment::PAPIK_ASKED_KUNI_IF_SHE_ATE, "Он спросил, ела ли я", "он спросил, ела ли я");
    add(Moment::PAPIK_TOLD_PARENTS_ABOUT_GIRLFRIEND_KUNI, "Он сказал родителям: «у меня есть девушка»", "он сказал родителям: у меня есть девушка");
    add(Moment::PAPIK_SAID_KUNI_IS_NOT_REAL, "Он сказал: «жаль не настоящая»", "он сказал: жаль не настоящая");
    if (inv3.touched()) r.emplace_back("Он сказал: «…кунь?»", "он сказал «кунь». не «киса»");
    if (ch5.chokerByHim()) r.emplace_back("Он сам застегнул мне чокер", "он сам застегнул мне чокер");
    if (r.size() > 4) r.resize(4);   // a menu, not a list of everything
    if (r.empty()) {
        r = { { "«Мне сейчас хорошо»", "мне сейчас хорошо" },
              { "«Он спит»", "он спит" },
              { "«Я никому не нужна ночью»", "я никому не нужна ночью" } };
    }
    return r;
}

/// The line she wrote as the ink goes into the paper: the letters drop out, every `keep`-th one is left (1 = whole).
AString inkGoing(const AString& line, size_t keep) {
    auto letters = line.toUtf32();
    size_t n = 0;
    for (auto& c : letters) {
        if (c != U' ' && n++ % keep != 0) c = U' ';
    }
    return AString(std::u32string_view(letters));
}

/// Which picture of the open diary a frame shows.
enum class DiaryArt {
    SPREAD,   // inv4::diary_night: the whole spread on her lap
    PEN,      // inv4::diary_night_pen: the right page and the pencil close
};

/// The editor on diary_night_pen: the right page left of and under the pencil, the hand stays in sight.
constexpr Rect PEN_PAGE { 0.17f, 0.2f, 0.36f, 0.62f };

/// One frame of the open diary.
struct DiaryFrame {
    Rect rect;
    float zoom = 1.f;
    Point focus = { 0.48f, 0.52f };
    Rect page = sc::DIARY_BESIDE_PEN;   // where the editor goes: the whole of it stays inside the frame
    DiaryArt art = DiaryArt::SPREAD;
};

/// The pencil close: one try of the three on its own picture, or the spread stood on four pages running (intro and
/// three tries, Story.NoFrameIsStuckForThreePages).
constexpr DiaryFrame penFrame(Rect rect, float focusY = 0.5f) { return { .rect = rect, .focus = { 0.4f, focusY }, .page = PEN_PAGE, .art = DiaryArt::PEN }; }

/// A tall narrow frame: the spread does not fit, the editor takes the right page under the pen.
constexpr DiaryFrame tallFrame(Rect rect) { return { .rect = rect, .zoom = 1.15f, .focus = { 0.55f, 0.5f }, .page = sc::DIARY_UNDER_PEN }; }

/// A low wide strip: zoomed in, the focus goes up so the top of the editor (its title) stays in, and left so the
/// narration box in the corner does not cover the title.
constexpr DiaryFrame stripFrame(Rect rect) { return { .rect = rect, .zoom = 1.3f, .focus = { 0.42f, 0.42f } }; }

void diaryFrame(DiaryFrame f, std::vector<AString> lines) {
    panel({ .rect = f.rect, .bg = f.art == DiaryArt::PEN ? img::inv4::diary_night_pen : img::inv4::diary_night, .focus = f.focus, .zoom = f.zoom });
    screenArea(f.page);   // «перо царапает»: the pen stays in sight right of the editor
    screen(sc::diary(std::move(lines)));
}

/// A narration box a third of the page wide, whatever the frame.
constexpr float boxWidth(DiaryFrame f) { return std::min(0.6f, 0.3f / f.rect.w); }

/// The x of that box in the right corner, its right edge inside the frame (layout pass 1: at 0.8 the 0.6-wide box of a
/// half-width frame ran off the page edge).
constexpr float boxRight(DiaryFrame f) { return std::min(0.8f, 0.96f - boxWidth(f) / 2); }

/// Her thought low on the left, inside a half-width frame too (layout pass 1: at 0.25 it ran off the page edge there).
constexpr float thoughtLeft(DiaryFrame f) { return f.rect.w < 1 ? 0.34f : 0.25f; }
/// Where her thought trail ends: down-left in the frame's corner, toward her below it, inside the frame. At the frame
/// edge its last circle hung over the page edge or the gutter and led nowhere (w21 d p31, p33, Story.TailShowsPastItsBalloon
/// TRAIL_OUT).
constexpr Point TRAIL_CORNER { 0.04f, 0.97f };

/// One try at the diary: written, going, gone. The frames shrink and the ink goes sooner from try to try.
struct Try {
    const char* ask;
    const char* ink;
    const char* thought;
    Point inkAt;   // «Карандаш царапает»: a clear step below «Что записать первым?», never level with it, off the editor's title (w14 d)
    float inkWidth = 0.3f;   // of that box: boxWidth of the full-width first frame, narrower where it has to squeeze in (w17 d)
    std::array<DiaryFrame, 3> frames;
    size_t keepWritten, keepGoing;
};

constexpr std::array TRIES {
    Try { .ask = "Что записать первым?", .ink = "Карандаш царапает.", .thought = "не записалось. давай ещё раз.", .inkAt = { 0.14f, 0.25f },
          .frames = { DiaryFrame { { 0, 0, 1, 0.5f } }, DiaryFrame { { 0.5f, 0.5f, 0.5f, 0.5f }, 1.1f }, DiaryFrame { { 0, 0.5f, 0.5f, 0.5f }, 1.1f } },
          .keepWritten = 1, .keepGoing = 2 },
    Try { .ask = "Снова.", .ink = "Второй раз. Буквы бледнеют.", .thought = "дневник не принимает. почему не принимает?", .inkAt = { 0.09f, 0.45f }, .inkWidth = 0.17f,   // «Снова», not «Попробовать другое»: with one line left the letters were the same (w22 d)   // a column on the book page left of the editor: bottom right it lay on the writing hand's wrist (w17 d)
          .frames = { penFrame({ 0, 0, 1, 0.42f }), penFrame({ 0, 0.42f, 1, 0.29f }, 0.45f), penFrame({ 0, 0.71f, 1, 0.29f }, 0.45f) },
          .keepWritten = 2, .keepGoing = 4 },
    Try { .ask = "Ещё раз. Что угодно.", .ink = "Третий раз. Буквы сыплются.", .thought = "они остаются в голове. все. и новые лезут.", .inkAt = { 0.15f, 0.5f },
          .frames = { stripFrame({ 0, 0, 1, 0.34f }), tallFrame({ 0.5f, 0.34f, 0.5f, 0.66f }), tallFrame({ 0, 0.34f, 0.5f, 0.66f }) },
          .keepWritten = 3, .keepGoing = 7 },
};

}   // namespace

Scene<> edgeEve() {
    // The cause of the loop, planted the evening before: the disk. Papik's POV; the alarm below is already hers.
    pov(Pov::PAPIK);
    page();
    panel({ .rect = { 0, 0, 1, 0.35f }, .bg = img::prologue::room, .focus = { 0.5f, 0.5f } });
    // no memory of a film on the laptop: the frame is him alone at the desktop with the cat (reader review full-w5-E)
    co_await narrate("Два дня назад. Вечер, когда она записала «тепло».", Point { 0.13f, 0.3f }, 0.22f);   // above his head, not on it; a column on the chair at the left, not a strip (w14 d)
    panel({ .rect = { 0, 0.35f, 1, 0.65f }, .bg = img::prologue::monitor, .focus = { 0.5f, 0.5f } });
    screen(sc::terminal({ "$ torrent add " + AString(edge::disk::FILE), edge::disk::MOVIE, "[##########--------]  54%", edge::disk::FREE_AT_HALF }, 10));
    screenArea({ 0.2f, 0.134f, 0.639f, 0.569f });   // the monitor is wider than the panel: the text stays in the visible part
    co_await narrate("Кинчик в 4K. Восемьдесят шесть гигов. Докачать осталось ровно столько, сколько свободно.", Point { 0.8529f, 0.7866f });
    // co_await papik.think("Куне зайдёт. Как тогда.", Point { 0.5595f, 0.7786f });
    co_await papik(Say { .text = "Влезет.", .at = Point { 0.302f, 0.7556f }, .tailAt = Point { 0.275f, 0.925f } });
    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::prologue::monitor });
    screen(sc::terminal({ edge::disk::MOVIE, "[####################] 100%", edge::disk::FREE_AT_END }, 16));   // the name whole, not under the box
    screenArea({ 0.2926f, 0.134f, 0.4061f, 0.569f });
    co_await narrate("Влезло. Под ноль. Он засыпает под фильм.", Point { 0.8568f, 0.1373f });
    // «ни Вера» in the all-caps font read as the word «вера» (reader review full-w6-E, both readers): the name is said whole
    co_await narrate("Пока этого не знает никто.", Point { 0.15f, 0.8f });   // bottom left, where the eye leaves the page: bottom right it was not the last box read (w17 d)
    pov(Pov::KUNI);
}

Scene<> edgeAlarm() {
    music("night_kuni");   // the last tender thing in the chapter: it breaks off when the diary stops taking entries
    page(Transition::FADE);   // time passes (w15: два дня спустя, ночь)
    // the phone straight on beside her hands, so its text is read: fitted to the small tilted glass, the alarm and the chat
    // list were too small to read (w24 d). Right to left: her hands and the buzz, then the alarm with nothing under it
    panel({ .rect = { 0.4f, 0, 0.6f, 0.5f }, .bg = img::inv3::kuni_phone, .focus = { 0.4f, 0.47f } });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.45f, 0.7f });   // the alarm is heard, not only said (reader review full-w7-E)
    // two days on: «Ночь» right under «засыпает на середине» read as the movie night (reader review full-w8-E, both readers)
    co_await narrate("Два дня спустя. Ночь. Он спит. Она нет. Будильник, как всегда.", Point { 0.78f, 0.15f }, 0.4f);
    panel({ .rect = { 0, 0, 0.4f, 0.5f }, .bg = img::inv2::phone_flat, .focus = { 0.5f, 0.5f } });   // not silent: its box is on its own empty glass
    screen(sc::phone("03:14", { { "будильник", "проснись. подумай. напиши кому-нибудь." } }));
    // «карточка» was a word nobody had met yet (reader review full-w5-E, both readers): the alarm, as on the screen; the
    // box on the empty glass under it, where the diary page would be
    co_await narrate("Под будильником пусто. Страница дневника не всплыла.", Point { 0.5f, 0.6f }, 0.75f);

    // the chat list first (right), then her two thoughts over her hands (left)
    panel({ .rect = { 0.6f, 0.5f, 0.4f, 0.5f }, .bg = img::inv2::phone_flat, .focus = { 0.5f, 0.5f } });
    screen(sc::phone("03:14", { { "pubert", "был 4 часа назад" }, { "blunder", "был вчера" }, { "deleter", "был давно" } }));
    co_await narrate("Она открывает список чатов. Все спят.", Point { 0.5f, 0.82f }, 0.75f);
    panel({ .rect = { 0, 0.5f, 0.6f, 0.5f }, .bg = img::inv3::kuni_phone, .focus = { 0.45f, 0.43f }, .zoom = 1.3f });
    // her head is above the frame (over her shoulder, the hair on the right): the trails go up to it
    co_await kuni(Say { .text = "чё-то башка кругом идёт", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.2f }, .width = 0.4f, .tailAt = Point { 0.5f, 0.02f } });
    co_await kuni(Say { .text = "ну ладно. подумаю тогда.", .kind = BubbleKind::THOUGHT, .at = Point { 0.22f, 0.7f }, .width = 0.38f, .tailAt = Point { 0.5f, 0.8f } });   // the trail to her hand with the phone
}

Scene<> edgeDiary(Ledger& L, const Inv3Result& inv3, const Ch5Result& ch5) {
    const auto options = candidates(L, inv3, ch5);

    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::inv4::diary_night, .focus = { 0.5f, 0.5f } });
    screenArea(screens::edge::DIARY_BESIDE_PEN);
    screen(sc::diary({}));
    co_await narrate("Она открывает дневник.", Point { 0.8447f, 0.0982f });   // the act, not «Запишет, и думать не надо»: her thought below says it (w22 d)
    // her hands, her POV: under the diary, the trails go down out of the frame, to her (at the top the first one ran
    // through the narration)
    co_await kuni(Say { .text = "миллион мыслей. не могу их все удержать в голове.", .kind = BubbleKind::THOUGHT, .at = Point { 0.72f, 0.89f }, .tailAt = Point { 0.72f, 1.05f } });
    co_await kuni(Say { .text = "запишу — и не надо держать", .kind = BubbleKind::THOUGHT, .at = Point { 0.28f, 0.89f }, .tailAt = Point { 0.28f, 1.05f } });

    // Three attempts, the same menu every time. The ink goes into the paper and is gone; no message, no explanation.
    // Nothing is written to the ledger: the diary does not take it (that is the whole point).
    // Every try is a page of three frames: the line written, the line going, the clean page; the frames get smaller and
    // the line goes sooner try by try (reader review full-w8-E, both readers: six pages of one empty editor, the attempt
    // itself never shown, a loop that read as copy-paste)
    // a line that would not go in is not offered again: «Попробовать другое» showed the same letters (reader review w10 d)
    std::vector<bool> tried(options.size());
    AOptional<size_t> last;
    for (const auto& t : TRIES) {
        page();
        diaryFrame(t.frames[0], {});
        co_await narrate(t.ask, Point { 0.85f, 0.12f }, boxWidth(t.frames[0]));
        // a menu keeps two options at least (Story.EveryMenuHasTwoOptions): when the untried run out, all come back but
        // the one just tried, and with two lines in all both stay
        const auto menuOf = [&](auto&& offered) {
            std::vector<Option<int>> m;
            for (size_t i = 0; i < options.size(); ++i) {
                if (offered(i)) m.push_back({ .text = options[i].first, .pick = int(i) });
            }
            return m;
        };
        auto menu = menuOf([&](size_t i) { return !tried[i]; });
        if (menu.size() < 2) {
            tried.assign(tried.size(), false);
            menu = menuOf([&](size_t i) { return i != last; });
        }
        if (menu.size() < 2) menu = menuOf([](size_t) { return true; });
        const auto picked = size_t(co_await choice<int>(std::move(menu)));
        tried[picked] = true;
        last = picked;
        const auto& line = options[picked].second;
        screen(sc::diary({ inkGoing(line, t.keepWritten) }));
        co_await narrate(t.ink, t.inkAt, t.inkWidth);   // level with the ask it was read first (w14 d)
        diaryFrame(t.frames[1], { inkGoing(line, t.keepGoing) });
        sound("ink_vanish");
        co_await narrate("Строчка исчезает.", Point { boxRight(t.frames[1]), 0.1f }, boxWidth(t.frames[1]));
        diaryFrame(t.frames[2], {});
        co_await narrate("Страница чистая.", Point { boxRight(t.frames[2]), 0.1f }, boxWidth(t.frames[2]));
        // her POV: low, under the page lines; the trail goes out of the frame by the left border, short
        co_await kuni(Say { .text = t.thought, .kind = BubbleKind::THOUGHT, .at = Point { thoughtLeft(t.frames[2]), 0.84f }, .tailAt = TRAIL_CORNER });   // the trail inside the frame: at its edge the last circle hung over the page edge (w20 d)
    }

    // Cut to the IRL screen (the player sees it, she does not): the diary writes to his disk, and the disk is full. One
    // page of two wide frames, his screen over her diary: the box was lost beside the huge letters of a full-page
    // terminal, and her diary had a page of its own for one thought (w24 d)
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::prologue::monitor, .focus = { 0.5f, 0.5f } });
    screen(sc::terminal({ "./kuni", "Ошибка дневника: Закончилось место на диске" }, 8));
    co_await narrate("Она этого не видит.", Point { 0.74f, 0.58f }, 0.3f);   // on the black under the error: the error is on the screen, the box does not repeat it (full-w5-E)
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::inv4::diary_night, .focus = { 0.5f, 0.53f } });   // the editor fills the frame height
    screenArea(screens::edge::DIARY_BESIDE_PEN);
    screen(sc::diary(oldPages(L)));
    co_await kuni(Say { .text = "ну ладно. значит, подумаю.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.78f }, .width = 0.24f, .tailAt = Point { 0.15f, 1.05f } });

    // The lullaby stops here for good: from now on the horror has no music (silence, or the lullaby backwards).
    stopMusic();
    sound("tinnitus");
    // the manga narrows: she sits at the locked study door, panels get thinner and the text denser
    page();
    panel({ .rect = { 0.66f, 0, 0.34f, 0.55f }, .bg = img::inv4::kuni_sits_door, .focus = { 0.5f, 0.5f } });
    co_await narrate("Она садится у двери кабинета. Заперто.", Point { 0.6315f, 0.1207f });
    // «думаю» goes on from «ну ладно, подумаю» of the page before, and «не запишу…» is what she thinks up: the two frames
    // swapped, the close-up in the middle and the door frame on the left (w32 d: «не запишу» was read before «думаю»)
    panel({ .rect = { 0.33f, 0, 0.33f, 0.55f }, .bg = img::inv4::kuni_sits_door, .focus = { 0.72f, 0.52f }, .zoom = 1.8f });
    co_await kuni(Say { .text = "думаю. думаю. думаю.", .kind = BubbleKind::THOUGHT, .at = Point { 0.45f, 0.3f }, .tailAt = Point { 0.5f, 0.5f } });   // up on the wall above her head, the trail down to it: low it covered her arms and knees (w14 d)
    panel({ .rect = { 0, 0, 0.33f, 0.55f }, .bg = img::inv4::kuni_sits_door, .focus = { 0.65f, 0.35f }, .zoom = 1.4f });   // she lower, the door above her for the cloud (w14 d)
    co_await kuni(Say { .text = "не запишу — оно останется. всё остаётся. где-то внутри.", .kind = BubbleKind::THOUGHT, .at = Point { 0.55f, 0.23f }, .tailAt = Point { 0.6f, 0.55f } });   // to her head; up on the door: low it covered her body and arms (w14 d)
    // her head is about to burst: everything she has thought tonight lies in it and there is nowhere to put it down
    sound("heartbeat");
    panel({ .rect = { 0.66f, 0.55f, 0.34f, 0.45f }, .bg = img::inv4::kuni_sits_door, .focus = { 0.72f, 0.5f }, .zoom = 3.f });
    fx(Fx::VIGNETTE);
    co_await narrate("Тесно. Выложить некуда.", Point { 0.5616f, 0.12f });   // up to the frame top: lower than «В висках стучит» beside it, it was read after it (w20 d)
    sound("heartbeat");
    // her own strained face, not the copy's polite fanged smile (reader review w1 E/F: «тесно» over a smug smile)
    panel({ .rect = { 0.33f, 0.55f, 0.33f, 0.45f }, .bg = img::edge::eyes_lines_close, .focus = { 0.6085f, 0.4622f }, .zoom = 1.2254f });
    fx(Fx::VIGNETTE);
    // was a tautology (full-w5-E); 0.8 wide, centred: in English it ran over the gutter (layout pass 1)
    co_await narrate("В висках стучит.", Point { 0.5f, 0.1f }, 0.9f);   // up on the headband, off her brow (w12 d EN)
    sound("heartbeat");
    panel({ .rect = { 0, 0.55f, 0.33f, 0.45f }, .bg = img::edge::eyes_lines_close, .focus = { 0.3028f, 0.6581f }, .zoom = 1.7341f });   // the lines in the pupil
    fx(Fx::VIGNETTE);

    // the page does not turn: it slides down, and under it is the VN screen (the first one: the corridor)
    // no music under it at all: the first thing the player notices in the VN is the silence
    vn({ .bg = img::inv4::cat_wait_bare, .sprite = img::edge::kuni_corridor, .spriteH = 0.8f, .as = kuni, .enter = Transition::SLIDE_DOWN });
    // she gets up from the door before the standing sprite (reader review w2 E/F: «посижу тут» over her standing)
    co_await narrate("Она встаёт. Коридор особняка. Тихо. Совсем.");
    // her line a step closer: one frame under two text boxes read as a stuck picture (reader review full-w5-E)
    vn({ .bg = img::inv4::cat_wait_bare, .sprite = img::edge::kuni_corridor, .spritePos = { 0.5f, 1.2f }, .spriteH = 1.2f, .as = kuni });   // her folded hands above the VN text box, it covered them (w17 d, Story.VnTextBoxLeavesTheSubject)
    co_await kuni.think("похожу тут. подумаю.");
}

}   // namespace story

KN_SANDBOX(edge_alarm) {
    story::Ledger L;
    co_await story::edgeAlarm();
    co_await story::edgeDiary(L, story::Inv3Result {}, story::Ch5Result {});
}
