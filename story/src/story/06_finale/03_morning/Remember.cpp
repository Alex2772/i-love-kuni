// 8.4 «Помнишь?»: a montage of what they carry. Only what happened is shown; she forgets none of it (docs/STORY.md
// «Провалов памяти нет»: the «а это было?» branch for erased moments went with story::crisis::crisis::Result::lost). The panels are faded (Tone::MONO).
// Every moment with a frame of its own comes back here, in story order, the ⭐ choices «against her» too, with her
// acceptance, not a reproach (EDITS.md «в 8й главе показываются кадры…»): the talked ones take half a page, the rest are
// album frames, three to a page, her one line each. At the end one frame of what did not happen, struck through.
// story/tests/mechanics/RememberTest.cpp checks that every remembered moment with a frame is in it.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/03_memory/05_cabinet/Images.h"
#include "story/02_world/04_care/Images.h"
#include "story/01_meeting/05_chats/Images.h"
#include "story/04_crisis/01_crisis/Images.h"
#include "story/01_meeting/04_dare/Images.h"
#include "story/03_memory/04_edge/Images.h"
#include "story/06_finale/01_friday/Images.h"
#include "story/02_world/03_interlude3/Images.h"
#include "story/01_meeting/03_list/Images.h"
#include "story/03_memory/02_locked/Images.h"
#include "story/06_finale/03_morning/Images.h"
#include "story/05_beforeparty/05_one_shirt/Images.h"
#include "story/01_meeting/01_rain/Images.h"
#include "story/02_world/05_second_week/Images.h"
#include "story/02_world/02_workshop/Images.h"
#include "story/05_beforeparty/06_homebody/Images.h"

#include <algorithm>
#include <array>

using namespace kn;

namespace story {
namespace {

struct Flash {
    Ref<Image> bg;
    AString her, his, herAnswer = {}, hisAnswer = {};
    AString herSfx = {};      // a sound instead of her line («динь»: the bell is not a line, reader review 2026-11-13)
    AString after = {};       // a caption after the pair
    AString lead = {};        // a caption before her line, naming her where no face of theirs is drawn (py_wrist)
    Point focus = { 0.5f, 0.5f };   // the full-page one is portrait: aim it at who speaks (the Moscow phone, o_nika)
    bool herLeft = false;           // she is on the left in the art: two frames of it, hers read first (playApart)
    float herX = 0.33f, hisX = 0.7f;   // herLeft: where in the art each of the two frames is centred
    AOptional<Point> herAt = {}, hisAt = {};   // a line elsewhere, when a head is where its column would put it (the Moscow phone; herLeft: in its own frame)
    AOptional<float> herWidthApart = {};       // herLeft: her box narrower, off the face of the art (the shirt: it lay on her cheek)
    AOptional<Point> hisAtFull = {};           // the full page crops the art otherwise: his head moves (the Moscow phone)
    AOptional<Point> herAnswerAt = {};
    AOptional<Point> hisTail = {};   // (herLeft: in his frame, herTail in hers) he is not drawn, only a part of him: the tail to it, not into the other face (py_wrist)
    AOptional<Point> herTail = {};   // she is not drawn (py_wrist): her lines from off the frame, not from Yara
    AOptional<Point> herAnswerTail = {};   // her answer's own tail, off the same edge level with it (py_wrist)
    AOptional<Screen> screen = {};         // a phone in the art is lit while she is on it (the Moscow call, docs/STORY.md «экран погас — меня нет»)
    AOptional<Ref<Image>> now = {};        // she was not in the remembered frame: the memory above, the two of them talking now below
    float zoom = 1.f;
    float herWidth = 0.3f;                 // an album frame: her box, in panel widths
    bool crossed = false;                  // what did not happen: the frame struck through (Fx::CROSSED)

    /// An album frame: her one line, no talk (a quarter of a page, more when the page has room); the talked ones take half of it.
    [[nodiscard]] bool album() const noexcept { return his.empty(); }
    [[nodiscard]] float height() const noexcept { return album() ? 0.25f : 0.5f; }
};

/// Where a flash goes: its strip of the page.
struct Slot {
    float y = 0, h = 0.5f;
};

/// The flashes laid out top-down, a page after a page; a page that is not full gives the room left to its album frames
/// (or to its last flash, when it has none): no empty bottom.
std::vector<Slot> layout(const std::vector<Flash>& fs) {
    std::vector<Slot> slots;
    size_t pageStart = 0;
    float used = 0;
    auto closePage = [&](size_t end) {
        const float left = 1.f - used;
        if (left <= 1e-3f || pageStart == end) return;
        const auto albums = std::count_if(fs.begin() + pageStart, fs.begin() + end, [](const Flash& f) { return f.album(); });
        float shift = 0;
        for (size_t i = pageStart; i < end; ++i) {
            slots[i].y += shift;
            const bool grows = albums > 0 ? fs[i].album() : i == end - 1;
            if (!grows) continue;
            const float extra = albums > 0 ? left / float(albums) : left;
            slots[i].h += extra;
            shift += extra;
        }
    };
    for (size_t i = 0; i < fs.size(); ++i) {
        if (used + fs[i].height() > 1.f + 1e-3f) {
            closePage(i);
            pageStart = i;
            used = 0;
        }
        slots.push_back({ .y = used, .h = fs[i].height() });
        used += fs[i].height();
    }
    closePage(fs.size());
    return slots;
}

/// A memory she was not in (py_wrist): the remembered night as a grey frame with the caption, their talk about it under
/// it on the porch, the tails to their heads. From off the frame her lines had nobody to come from (full-w7-H p60, both
/// readers: «Кунь в кадре нет, хвосты уходят за левый край»)
Scene<> playNow(const Flash& f, float y, float h, bool first, const AString& intro) {
    const float split = h * 0.42f;
    panel({ .rect = { 0, y, 1, split }, .bg = f.bg, .focus = f.focus, .tone = Tone::MONO });
    if (first) co_await narrate(intro, Point { 0.5f, 0.14f }, 0.3f);   // a narrow column: the wide row read as a strip (w23 e)
    co_await narrate(f.lead, Point { 0.2f, first ? 0.75f : 0.5f }, 0.36f);   // a column on the left, off the cat on his wrist in the middle
    panel({ .rect = { 0, y + split, 1, h - split }, .bg = *f.now, .focus = { 0.5f, 0.45f } });
    // her head at about (0.33, 0.48) of the frame, his at (0.66, 0.36): her lines left, his right
    co_await kuni(Say { .text = f.her, .at = Point { 0.47f, 0.1f }, .tailAt = Point { 0.33f, 0.44f } });
    co_await papik(Say { .text = f.his, .at = Point { 0.55f, 0.62f }, .tailAt = Point { 0.7f, 0.42f } });   // by his shoulder, under her first line and clearly above her answer (w15)
    if (!f.herAnswer.empty()) co_await kuni(Say { .text = f.herAnswer, .at = Point { 0.18f, 0.88f }, .tailAt = Point { 0.34f, 0.52f } });
}

/// She sits left of him in the art and speaks first: in one frame his answer stood right of her line, a staircase read
/// backwards (w28 e p68/p69, passed zone; docs/STORY_API.md «Пройденная зона»). The picture in two frames side by side:
/// the right one, read first, cropped on her with her line, the left one cropped on him with his (and her answer to it,
/// from past the right edge, where her frame is). The tails go to the heads of the art.
Scene<> playApart(const Flash& f, float y, float h, bool first, const AString& intro) {
    panel({ .rect = { 0.5f, y, 0.5f, h }, .bg = f.bg, .focus = { f.herX, f.focus.y }, .tone = Tone::MONO });
    if (first) co_await narrate(intro, Point { 0.5f, 0.08f }, 0.8f);   // the top of the first frame, read first
    co_await kuni(Say { .text = f.her, .at = f.herAt, .width = f.herWidthApart, .tailAt = f.herTail });
    panel({ .rect = { 0, y, 0.5f, h }, .bg = f.bg, .focus = { f.hisX, f.focus.y }, .tone = Tone::MONO });
    co_await papik(Say { .text = f.his, .at = f.hisAt, .tailAt = f.hisTail });
    if (!f.herAnswer.empty()) {
        co_await kuni(Say { .text = f.herAnswer, .at = f.herAnswerAt, .tailAt = f.herAnswerTail.valueOr(Point { 1.05f, 0.7f }) });
    }
}

/// An album frame: her one line, the tail to her in the art (or to her hand, her reflection, the edge she is off).
/// The first frame of the montage carries the intro in its top right corner, her line is set apart from it.
Scene<> playAlbum(const Flash& f, Slot s, bool first, const AString& intro) {
    panel({ .rect = { 0, s.y, 1, s.h }, .bg = f.bg, .focus = f.focus, .zoom = f.zoom, .tone = Tone::MONO });
    if (f.crossed) fx(Fx::CROSSED);
    if (first) co_await narrate(intro, Point { 0.84f, 0.14f }, 0.28f);
    if (!f.lead.empty()) co_await narrate(f.lead, Point { 0.84f, 0.14f }, 0.26f);
    co_await kuni(Say { .text = f.her, .at = f.herAt, .width = f.herWidth, .tailAt = f.herTail });
}

/// One talked flashback per half page, the lines hand-placed top-down, her right, him left (readers took his left line
/// before her right one, reader review 2026-11-13). Alone on its page it gets the whole page: no empty bottom.
Scene<> play(const Flash& f, Slot s, bool first, const AString& intro) {
    if (s.y < 1e-3f) page();
    if (f.album()) {
        co_await playAlbum(f, s, first, intro);
        co_return;
    }
    const bool full = s.h > 0.99f;
    const float y = s.y;
    if (f.now) {
        co_await playNow(f, y, s.h, first, intro);
        co_return;
    }
    if (f.herLeft) {
        co_await playApart(f, y, s.h, first, intro);
        co_return;
    }
    panel({ .rect = { 0, y, 1, s.h }, .bg = f.bg, .focus = f.focus, .tone = Tone::MONO });
    if (f.screen) screen(*f.screen);
    // the intro is a row of its own across the top: on the left beside her right line, it was not clear which came first
    if (first) co_await narrate(intro, Point { 0.7f, 0.08f }, 0.36f);   // a narrow box in the top right corner, read first, off her line under it on the left: the wide row read as a strip (w23 e)
    const float top = first ? 0.31f : 0.14f;   // below the intro on the first one (0.34 put her line on her face in shirt_cover, w23 e)
    constexpr float her = 0.78f, him = 0.25f;
    if (!f.lead.empty()) co_await narrate(f.lead, Point { 0.73f, top + 0.04f }, 0.4f);   // her line set below it (herAt)
    const Point herAt = f.herAt.valueOr(Point { her, top });
    if (!f.herSfx.empty()) co_await sfx(f.herSfx, Point { 0.78f, top });
    else co_await kuni(Say { .text = f.her, .at = herAt, .tailAt = f.herTail });
    const Point hisAt = full && f.hisAtFull ? *f.hisAtFull : f.hisAt.valueOr(Point { him, 0.4f });
    co_await papik(Say { .text = f.his, .at = hisAt, .tailAt = f.hisTail });
    if (!f.herAnswer.empty()) co_await kuni(Say { .text = f.herAnswer, .at = f.herAnswerAt.valueOr(Point { her, 0.64f }), .tailAt = f.herAnswerTail ? f.herAnswerTail : f.herTail });
    if (!f.hisAnswer.empty()) co_await papik(Say { .text = f.hisAnswer, .at = Point { him, 0.86f }, .tailAt = f.hisTail });
    if (!f.after.empty()) co_await narrate(f.after, Point { 0.22f, 0.88f }, 0.36f);   // bottom left, under the last line: on the right it stood right of his line read before it (w34 e, Story.NoBoxRightOfOrAboveAnEarlierOne)
}

}   // namespace

Scene<> c8Remember(const Ledger& L, const world::care::Result& ch5, const crisis::crisis::Result& ch6) {
    music("tender");
    auto has = [&](Moment m) { return L.moments.has(m); };

    // the frames that can also come back struck through, as what did not happen
    const Flash ear { .bg = montage(img::list::ear_scratch), .her = "мм... за ушком — и я твоя~", .focus = { 0.5f, 0.5f },
                      .herAt = Point { 0.17f, 0.3f }, .herTail = Point { 0.463f, 0.5841f } };
    const Flash kiss { .bg = montage(img::dare::kiss_head), .her = "в макушку. так и не сказал, чей это поцелуй~", .focus = { 0.5f, 0.4f },
                       .herAt = Point { 0.15f, 0.32f }, .herTail = Point { 0.43f, 0.56f } };
    const Flash bowl { .bg = montage(img::care::one_bowl), .her = "одна миска. две ложки. накормила.", .focus = { 0.5f, 0.5f },   // two hands, hers on the right
                       .herAt = Point { 0.62f, 0.18f }, .herTail = Point { 0.8f, 0.32f } };

    std::vector<Flash> fs;
    if (has(Moment::PAPIK_GAVE_KUNI_HIS_SHIRT))
        fs.push_back({ .bg = montage(img::rain::shirt_cover), .her = "ты мне рубашку отдал. под дождём. сам мокрый.",
                       .his = "ты в ней до сих пор спишь", .herLeft = true, .herX = 0.36f, .hisX = 0.8f,   // she sits on the left at the gate (w2 G#4)
                       .herAt = Point { 0.2f, 0.58f }, .hisAt = Point { 0.3f, 0.82f }, .herWidthApart = 0.3f,   // her question top right, his answer clearly lower left (reader review w15: the answer read before the question)
                       .hisTail = Point { 0.6f, 0.6f }, .herTail = Point { 0.42f, 0.56f } });   // g6e: at 0.55, 0.52 the tip lay in her eye; now on her knees   // the art marks no head of his: the tail to it by hand; hers left of her on the fence, off the shirt she wears: the tail to her face (w35 e p68)
    if (has(Moment::KUNI_PURRED_ON_PAPIKS_LAP))
        // off his head, on the sofa arm (w2 G#4); hers level with her, left: from the top corner its tail ended in his head
        fs.push_back({ .bg = montage(img::rain::lap), .her = "помнишь, когда я первый раз…", .his = "мурчала. у меня на коленях.", .herLeft = true,
                       .herX = 0.6f, .hisX = 0.72f,   // her frame on her head in his lap, his on his head
                       // her head is right under his: her line low left on the sofa, the tail up to her, not into his face
                       // his answer stays at the top of his frame, by his head: low by hers its tail ran 40% of the frame
                       // and ended nearer her (w36 e p68 tried it); the right frame, hers, is read first anyway
                       .herAt = Point { 0.3f, 0.12f }, .hisAt = Point { 0.7f, 0.82f }, .hisTail = Point { 0.5f, 0.5f }, .herTail = Point { 0.48f, 0.68f } });   // w15: her question top, his answer low left, both readers read his first when it stood at the top   // the tip under her head, on her shoulder (g6e: at 0.6, 0.58 it lay on her face)
    // the album frames: her lines are the real Kuni's (asked 2026-11-23), on the ones «against her» she takes it, not blames
    if (has(Moment::KUNI_STAYED_THE_MAID))   // the dress in the mirror is her: the tail to it
        fs.push_back({ .bg = montage(img::rain::mirror_grey), .her = "и я осталась. серое платье — тоже моё.", .focus = { 0.5f, 0.5f },
                       .herAt = Point { 0.17f, 0.3f }, .herTail = Point { 0.44f, 0.45f } });
    if (has(Moment::PAPIK_SNAPPED_GIVE_ME_THE_PHONE))
        fs.push_back({ .bg = montage(img::list::list_gives), .her = "отдала. ушла. «пожалуйста» и не смягчилось.", .focus = { 0.5f, 0.45f },
                       .herAt = Point { 0.17f, 0.3f }, .herTail = Point { 0.3979f, 0.537f } });
    if (has(Moment::PAPIK_SCRATCHED_KUNIS_EAR)) fs.push_back(ear);
    if (has(Moment::PAPIK_KISSED_KUNIS_HEAD)) fs.push_back(kiss);
    if (has(Moment::PAPIK_PEEKED_OVER_KUNIS_SHOULDER))   // her hands hold the spoon: the tail down to them
        fs.push_back({ .bg = montage(img::chats::spoon), .her = "в ложке — я. интересно? было.", .focus = { 0.5f, 0.45f },
                       .herAt = Point { 0.8f, 0.55f }, .herTail = Point { 0.6f, 0.95f } });
    if (has(Moment::PAPIK_EXCUSED_THE_EAR_PHOTO))   // the grey dress in the spoon is her
        fs.push_back({ .bg = montage(img::chats::spoon_grey), .her = "уши и уши. не спорю. и это — тоже моё.", .focus = { 0.5f, 0.4f },
                       .herAt = Point { 0.2f, 0.3f }, .herTail = Point { 0.52f, 0.3f } });
    if (has(Moment::PAPIK_AND_KUNI_LAUGHED_TOGETHER))
        // his line right of his shoulder, under his head: in his column it lay over his face (full-w5 leftovers). «тогда»
        // (ch2 Gallery) and «теперь» (Chats: «НЕТ. ГОРДО ОЧЕНЬ»): the bare quote read against the Chats page, where Kuni
        // writes it (full-w6-G p29, both readers)
        // «опять сдал» against the Chats page «ферзя не сдал!!!», and «он тогда» against «я: глупо очень…» there (full-w7-G
        // p18/p29, both readers): the memory is the ch2 night, said as the past; the Chats line is her quoting him
        fs.push_back({ .bg = montage(img::morning::laugh_together), .her = "blunder ферзя сдавал, помнишь? дважды.", .his = "и писал «глупо очень, но ладно». а теперь — «гордо очень».", .herLeft = true,
                       .herX = 0.42f, .hisX = 0.72f,   // she sits on the left in the art (wave w1 G#2)
                       .herAt = Point { 0.4f, 0.15f }, .hisAt = Point { 0.55f, 0.8f }, .hisTail = Point { 0.62f, 0.55f }, .herTail = Point { 0.62f, 0.38f } });   // w15: her question top, his answer low
    if (has(Moment::PAPIK_SAID_KUNI_IS_NOT_REAL))   // always: «жаль не настоящая»
        fs.push_back({ .bg = montage(img::workshop::towel_freeze_gloom), .her = "ахуенная, да. и «не настоящая» — тоже моё.", .focus = { 0.5f, 0.4f },
                       .herAt = Point { 0.85f, 0.3f }, .herTail = Point { 0.6563f, 0.4264f } });
    if (has(Moment::KUNI_TOUCHED_PAPIK_IN_THE_DARK))
        // the hands only: his tail to his hand (left), hers to her see-through one (top middle)
        fs.push_back({ .bg = montage(img::interlude3::two_hands), .her = "а ты тогда в темноте сказал «кунь?»",
                       .his = "…это была ты?", .herAnswer = "а ты как думал",
                       .herAnswerAt = Point { 0.2f, 0.86f }, .hisTail = Point { 0.22f, 0.55f }, .herTail = Point { 0.6f, 0.4f },
                       .herAnswerTail = Point { 0.42f, 0.62f } });   // her answer down left on the bed under his line and his watch, the tail up to her see-through hand: on the right it went back up the page (w34 e)
    if (has(Moment::PAPIK_FASTENED_KUNIS_CHOKER) || ch5.chokerByHim())
        fs.push_back({ .bg = montage(img::care::choker_neck), .his = "я его застёгивал", .herSfx = "динь", .hisAt = Point { 0.19f, 0.36f }, .hisTail = Point { 0.2f, 1.f } });   // left, off the buckle and her fingertips (w16 e)
    if (has(Moment::KUNI_SAT_AT_PAPIKS_DOOR))
        fs.push_back({ .bg = montage(img::locked::kuni_at_door), .her = "«не твоё дело» — а я всю ночь сидела. и ни капли не стыдно.", .focus = { 0.6f, 0.5f },
                       .herAt = Point { 0.25f, 0.45f }, .herTail = Point { 0.55f, 0.5f }, .herWidth = 0.4f });   // left in the hall, the tail to her side, not into her face
    if (has(Moment::PAPIK_ASKED_KUNI_IF_SHE_ATE)) fs.push_back(bowl);
    if (has(Moment::KUNI_DRIED_PAPIKS_HAIR))
        fs.push_back({ .bg = montage(img::second_week::towel_reverse_bare), .her = "не дёргайся", .his = "сам не дёргайся", .herLeft = true,
                       .herX = 0.36f, .hisX = 0.66f,   // she stands left; he is shirtless, as in the ch5 wash (2f0fbed)
                       .herAt = Point { 0.7f, 0.1f }, .hisAt = Point { 0.5f, 0.78f }, .hisTail = Point { 0.55f, 0.45f }, .herTail = Point { 0.55f, 0.3f } });   // w15: his answer clearly under her order
    if (has(Moment::PAPIK_ASKED_KUNI_IF_TIRED_OVER_BATHTUB))
        fs.push_back({ .bg = montage(img::second_week::bath_kneel_bare), .her = "а помнишь, в ванной. ты спросил, не устала ли я.", .his = "…бля. я тормоз.",
                       .herAnswer = "ты тормоз", .herLeft = true,   // she stands left, he kneels right
                       // her line over the bath left of her head (auto-placed it lay on her face); his frame wider, on both of them:
                       // her answer comes from her, not from off a frame that cut her out
                       .herX = 0.28f, .hisX = 0.55f, .herAt = Point { 0.3f, 0.08f }, .hisAt = Point { 0.55f, 0.58f },   // w15: his answer below her question, her «ты тормоз» below his
                       .herAnswerAt = Point { 0.25f, 0.9f }, .hisTail = Point { 0.82f, 0.45f }, .herTail = Point { 0.62f, 0.22f },
                       .herAnswerTail = Point { 0.1f, 0.45f } });
    if (has(Moment::PAPIK_TOLD_PARENTS_ABOUT_GIRLFRIEND_KUNI) || ch5.toldParents())
        // the phone alone: she by it on the right, he on the left, both off the frame (ch5 «Родители»)
        fs.push_back({ .bg = montage(img::second_week::phone_speaker), .her = "маме сказал. про меня.", .his = "ага.",
                       .herAnswer = "я всё слышала", .hisAnswer = "я знаю",
                       // a stair down to the left over the counter: her answer on the right went back up the page (w34 e)
                       .hisAt = Point { 0.25f, 0.33f }, .herAnswerAt = Point { 0.25f, 0.55f }, .hisTail = Point { -0.05f, 0.4f }, .herTail = Point { 1.05f, 0.3f },
                       .herAnswerTail = Point { 0.45f, 0.6f } });   // her answer from the phone on the counter, a short tail
    // «Край»: the day she does not remember, he does
    if (has(Moment::PAPIK_HELD_KUNI_AFTER_LOOP_LOG))
        fs.push_back({ .bg = montage(img::edge::hug_tea_laugh), .her = "помнишь за меня. и этого — достаточно.", .focus = { 0.5f, 0.35f },
                       .herAt = Point { 0.16f, 0.3f }, .herTail = Point { 0.35f, 0.4583f } });
    if (has(Moment::KUNI_KEPT_PINK_HAIR))
        fs.push_back({ .bg = montage(img::cabinet::mirror_hair), .her = "розовые кончики. оставляю. моё решение.", .focus = { 0.5f, 0.4f },
                       .herAt = Point { 0.15f, 0.25f }, .herTail = Point { 0.38f, 0.36f } });
    // the night of the hug (6.5): every road to the porch went through it; his answer comes back as it was (author
    // 2026-12-03), the real Kuni's lines (asked 2026-12-03)
    if (ch6.hug) std::visit(kn::Overloaded {
                   [&](crisis::crisis::HugHold) {   // his hand on her back: he said nothing
                       fs.push_back({ .bg = montage(img::crisis::hug_hand_back), .her = "ты просто стоял и держал. ни слова. а это было громче любых обещаний.",
                                      .his = "я и сейчас тут.",
                                      // her back to us: her tail to her head; his face is out of the frame: his tail to his hand on her back
                                      .herAt = Point { 0.82f, 0.32f }, .hisAt = Point { 0.17f, 0.45f }, .hisTail = Point { 0.38f, 0.66f }, .herTail = Point { 0.55f, 0.22f } });
                   },
                   [&](crisis::crisis::HugLiked) {   // her face up to him: «а если соврёшь?»
                       fs.push_back({ .bg = montage(img::crisis::cry_face), .her = "ты сказал «спроси» — и я поверила.", .his = "не совру. проверяй.",
                                      .herAnswer = "хотя до сих пор не верю, что ты не соврёшь.",
                                      // he is the camera: his line left, the tail off the left edge (off the bottom it hid under her answer), not into her face
                                      .hisAt = Point { 0.19f, 0.42f }, .herAnswerAt = Point { 0.17f, 0.82f }, .hisTail = Point { -0.05f, 0.5f },
                                      .herAnswerTail = Point { 0.42f, 0.66f } });
                   },
                   [&](crisis::crisis::HugJoke) {   // his face: «останешься собой»
                       fs.push_back({ .bg = montage(img::crisis::hug_his_face), .her = "я заставила тебя сказать это. «останешься собой». детский сад, но без этого я бы не уснула.",
                                      .his = "иногда детский сад — это и есть взрослость.",
                                      // his face fills the middle: his line low left by his mouth, hers right, the tail down to her head at the bottom
                                      .herAt = Point { 0.85f, 0.42f }, .hisAt = Point { 0.14f, 0.68f }, .hisTail = Point { 0.4f, 0.6f }, .herTail = Point { 0.62f, 0.85f } });
                   },
               },
               *ch6.hug);
    if (has(Moment::YARA_PAINTED_CAT_ON_PAPIKS_WRIST))
        // Yara's face is on the right: her question there read as Yara's (wave r), his answer there tailed to Yara's lips (w3 H#2):
        // both on the left, his tail to his own arm, her answer under Yara's hands
        // nobody's face of theirs in it (full-w5-H p60: «кто Куня, кто он — угадывать»): a caption names her, both her lines
        // come from off the left edge, his tail goes down to his own arm, the camera's
        // «почти смылась» over Yara still spraying it read as a contradiction (full-w6-H p60): the caption says the frame is
        // the night at the lamp, remembered; their lines are about now
        // the remembered frame is the night at the lamp, their talk is now, on the porch (full-w7-H p60): she could not have
        // seen that night (the phone lay face down), she saw the cat on his wrist the morning after
        // the cat is drawn at Yara's party now (PartyYara.cpp): the remembered frame is that balcony, not a lamp at home
        fs.push_back({ .bg = montage(img::friday::py_wrist), .her = "кошка Яры. до сих пор на запястье?", .his = "почти смылась", .herAnswer = "красиво. жалко, что смылась.",
                       .lead = "Тот вечер Куня не видела. Кошку — увидела утром.", .focus = { 0.5f, 0.6f },
                       .now = img::morning::m_porch_fence });
    // every remembered frame is montage(): its light is the day it was, the scene's own time is only the porch (ArtContinuity)
    if (has(Moment::PAPIK_VISITED_NIKA))
        // her voice from the phone on the right, her lines right of it and below his head (in the top corner they read as his)
        fs.push_back({ .bg = montage(img::one_shirt::phone_bridge_irl2_shirt), .her = "как Москва-то?", .his = "холодно. смешно. я живой.", .herAnswer = "я рада",
                       .after = "Она спрашивала по телефону. Она не врёт. Это слышно.", .focus = { 0.85f, 0.42f }, .herAt = Point { 0.9f, 0.32f },
                       .hisAt = Point { 0.25f, 0.35f }, .hisAtFull = Point { 0.2f, 0.47f },   // clearly under her question (layout pass 1), left of his face
                       .herAnswerAt = Point { 0.26f, 0.64f },   // down left of his line, the tail to the phone: right of it, it went back up the page (w34 e)
                       .herTail = Point { 0.75f, 0.55f }, .herAnswerTail = Point { 0.66f, 0.6f },   // a short tail to the phone
                       // her voice from a dark screen broke «экран погас — меня нет» (full-w6-H p34, the burned-out reader)
                       .screen = screens::invitation::phone("21:40", { { "Kuni~", "звонок · 02:14" } }) });   // his line by his face: top right on a half page, mid-left on the full portrait one
    // the IRL week, from her side (the real Kuni's lines and picks, asked 2026-12-09): two album frames at most, so a full
    // route stays a quarter page longer, not a chapter. The night at Nika's first (his choice about her, both answers),
    // then the honest Tuesday. The parents' dinner is not here: its frame is only his phone, and her Friday line already
    // recalls it (Friday.cpp parentsRecall). The hickey of ch9 «Ночь» is not here either: it is the epilogue's question
    // (docs/STORY.md), a memory frame of it now would answer it before it is asked
    if (has(Moment::PAPIK_ANSWERED_KUNIS_NIGHT_TEXT_AT_NIKAS))   // «…не сплю.»: the screen lit, her smile in the pillow
        fs.push_back({ .bg = montage(img::one_shirt::k_alone_night_glow), .her = "ты ответил. дурак. я улыбаюсь.", .focus = { 0.4f, 0.5f },
                       .herAt = Point { 0.17f, 0.3f }, .herTail = Point { 0.36f, 0.5f } });
    if (has(Moment::PAPIK_IGNORED_KUNIS_NIGHT_TEXT_AT_NIKAS))   // by the dark screen, eyes open: she takes it, no reproach
        fs.push_back({ .bg = montage(img::one_shirt::k_alone_night_wait), .her = "тишина — это тоже ответ. я приняла.", .focus = { 0.4f, 0.5f },
                       .herAt = Point { 0.17f, 0.3f }, .herTail = Point { 0.36f, 0.5f } });
    if (has(Moment::PAPIK_TOLD_KUNI_HE_WALKED_WITH_BARSUK))   // «споки» at his door that night (Homebody.cpp goodNight)
        fs.push_back({ .bg = montage(img::homebody::gn_door), .her = "барсук — плохое влияние. споки.", .focus = { 0.45f, 0.6f },
                       .herAt = Point { 0.17f, 0.3f }, .herTail = Point { 0.38f, 0.35f } });

    // the last frame: one of what he did not choose, struck through, as a locked option (docs/MECHANICS.md §2): she
    // remembers what did not happen too
    const std::array<std::pair<Moment, const Flash*>, 3> unchosen { { { Moment::PAPIK_KISSED_KUNIS_HEAD, &kiss }, { Moment::PAPIK_ASKED_KUNI_IF_SHE_ATE, &bowl },
                                                                     { Moment::PAPIK_SCRATCHED_KUNIS_EAR, &ear } } };
    const bool anyRemembered = !fs.empty();
    const auto missed = std::ranges::find_if(unchosen, [&](const auto& u) { return !has(u.first); });
    if (anyRemembered && missed != unchosen.end()) {
        Flash f = *missed->second;
        f.her = "не случилось. но всё равно могло бы быть моим.";
        f.lead = "Этого не было.";
        f.crossed = true;
        if (f.herAt) f.herAt = Point { f.herAt->x, f.herAt->y + 0.22f };   // well below «Этого не было.»: her line is the answer to it (w15)
        fs.push_back(std::move(f));
    }

    const auto slots = layout(fs);
    const AString intro = fs.size() > 1 ? "Они сидят и вспоминают. По очереди." : "Они сидят и вспоминают. Вспоминается немного.";
    for (size_t i = 0; i < fs.size(); ++i) {
        if (!fs[i].herSfx.empty()) sound("bell_collar");
        co_await play(fs[i], slots[i], i == 0, intro);
    }
    if (fs.empty()) {
        co_await narrate("Они сидят и вспоминают. По очереди.");
        co_await kuni("помнишь… ладно. неважно. главное — вот.");
    }
}

}   // namespace story

/// Every moment of the montage (KUNI_DRIED_PAPIKS_HAIR and PAPIK_ASKED_KUNI_IF_TIRED_OVER_BATHTUB are one choice, both here only to see them).
KN_SANDBOX(c8_remember) {
    using story::Moment;
    story::Ledger L;
    for (auto m : { Moment::PAPIK_GAVE_KUNI_HIS_SHIRT, Moment::KUNI_PURRED_ON_PAPIKS_LAP, Moment::KUNI_STAYED_THE_MAID, Moment::PAPIK_SNAPPED_GIVE_ME_THE_PHONE, Moment::PAPIK_SCRATCHED_KUNIS_EAR, Moment::PAPIK_KISSED_KUNIS_HEAD,
                    Moment::PAPIK_PEEKED_OVER_KUNIS_SHOULDER, Moment::PAPIK_EXCUSED_THE_EAR_PHOTO, Moment::PAPIK_AND_KUNI_LAUGHED_TOGETHER, Moment::PAPIK_SAID_KUNI_IS_NOT_REAL, Moment::KUNI_TOUCHED_PAPIK_IN_THE_DARK,
                    Moment::PAPIK_FASTENED_KUNIS_CHOKER, Moment::KUNI_SAT_AT_PAPIKS_DOOR, Moment::PAPIK_ASKED_KUNI_IF_SHE_ATE, Moment::KUNI_DRIED_PAPIKS_HAIR, Moment::PAPIK_ASKED_KUNI_IF_TIRED_OVER_BATHTUB,
                    Moment::PAPIK_TOLD_PARENTS_ABOUT_GIRLFRIEND_KUNI, Moment::PAPIK_HELD_KUNI_AFTER_LOOP_LOG, Moment::YARA_PAINTED_CAT_ON_PAPIKS_WRIST, Moment::PAPIK_VISITED_NIKA,
                    Moment::PAPIK_ANSWERED_KUNIS_NIGHT_TEXT_AT_NIKAS, Moment::PAPIK_TOLD_KUNI_HE_WALKED_WITH_BARSUK }) {
        L.moments.add(m);
    }
    L.apply(story::memory::cabinet::HairKeep {});   // the pink ends: through the cabinet's event, so her pictures follow (events/KuniLook.cpp)
    story::crisis::crisis::Result ch6;
    ch6.hug = story::crisis::crisis::HugLiked {};   // each hug answer has its own frame: the joke in c8_remember_unchosen
    co_await story::c8Remember(L, story::world::care::Result {}, ch6);
}

/// A shorter playthrough: the album frames among the talked ones and the kiss he did not choose, struck through.
KN_SANDBOX(c8_remember_unchosen) {
    using story::Moment;
    story::Ledger L;
    for (auto m : { Moment::PAPIK_GAVE_KUNI_HIS_SHIRT, Moment::KUNI_STAYED_THE_MAID, Moment::PAPIK_AND_KUNI_LAUGHED_TOGETHER, Moment::PAPIK_SAID_KUNI_IS_NOT_REAL, Moment::KUNI_SAT_AT_PAPIKS_DOOR,
                    Moment::PAPIK_ASKED_KUNI_IF_SHE_ATE, Moment::PAPIK_TOLD_PARENTS_ABOUT_GIRLFRIEND_KUNI, Moment::PAPIK_IGNORED_KUNIS_NIGHT_TEXT_AT_NIKAS }) {
        L.moments.add(m);
    }
    story::crisis::crisis::Result ch6;
    ch6.hug = story::crisis::crisis::HugJoke {};   // the joke's frame here, «нравишься» in c8_remember, the main story holds her
    co_await story::c8Remember(L, story::world::care::Result {}, ch6);
}
