// 8.4 «Помнишь?»: a montage of what they carry. Only what happened is shown; she forgets none of it (docs/STORY.md
// «Провалов памяти нет»: the «а это было?» branch for erased moments went with Ch6Result::lost). The panels are faded (Tone::MONO).
#include "Parts.h"
#include "Screens.h"
#include "story/images/Ch1.h"
#include "story/images/Ch3.h"
#include "story/images/Ch5.h"
#include "story/images/Ch6.h"
#include "story/images/Inv3.h"
#include "story/images/Ch7.h"

using namespace kn;

namespace story {
namespace {

struct Flash {
    Ref<Image> bg;
    AString her, his, herAnswer = {}, hisAnswer = {};
    AString herSfx = {};      // a sound instead of her line («динь»: the bell is not a line, reader review 2026-11-13)
    AString after = {};       // a caption after the pair
    AString lead = {};        // a caption before her line, naming her where no face of theirs is drawn (yara_wrist)
    Point focus = { 0.5f, 0.5f };   // the full-page one is portrait: aim it at who speaks (the Moscow phone, o_nika)
    bool herLeft = false;           // she is on the left in the art: her lines go left, his right (ch1/lap, wave o)
    AOptional<Point> herAt = {}, hisAt = {};   // a line elsewhere, when a head is where its column would put it (ch1/lap)
    AOptional<Point> hisAtFull = {};           // the full page crops the art otherwise: his head moves (the Moscow phone)
    AOptional<Point> herAnswerAt = {};
    AOptional<Point> hisTail = {};   // he is not drawn, only a part of him: the tail to it, not into the other face (yara_wrist)
    AOptional<Point> herTail = {};   // she is not drawn (yara_wrist): her lines from off the frame, not from Yara
    AOptional<Point> herAnswerTail = {};   // her answer's own tail, off the same edge level with it (yara_wrist)
    AOptional<Screen> screen = {};         // a phone in the art is lit while she is on it (the Moscow call, docs/STORY.md «экран погас — меня нет»)
    AOptional<Ref<Image>> now = {};        // she was not in the remembered frame: the memory above, the two of them talking now below
};

/// A memory she was not in (yara_wrist): the remembered night as a grey frame with the caption, their talk about it under
/// it on the porch, the tails to their heads. From off the frame her lines had nobody to come from (full-w7-H p60, both
/// readers: «Кунь в кадре нет, хвосты уходят за левый край»)
Scene<> playNow(const Flash& f, float y, float h, bool first, const AString& intro) {
    const float split = h * 0.42f;
    panel({ .rect = { 0, y, 1, split }, .bg = f.bg, .focus = f.focus, .tone = Tone::MONO });
    if (first) co_await narrate(intro, Point { 0.5f, 0.14f }, 0.3f);   // a narrow column: the wide row read as a strip (w23 e)
    co_await narrate(f.lead, Point { 0.3f, first ? 0.75f : 0.5f }, 0.5f);   // left, off Yara's face top right
    panel({ .rect = { 0, y + split, 1, h - split }, .bg = *f.now, .focus = { 0.5f, 0.45f } });
    // her head at about (0.33, 0.48) of the frame, his at (0.66, 0.36): her lines left, his right
    co_await kuni(Say { .text = f.her, .at = Point { 0.2f, 0.2f }, .tailAt = Point { 0.33f, 0.44f } });
    co_await papik(Say { .text = f.his, .at = Point { 0.84f, 0.56f }, .tailAt = Point { 0.7f, 0.42f } });   // by his shoulder, under her first line: read after it
    if (!f.herAnswer.empty()) co_await kuni(Say { .text = f.herAnswer, .at = Point { 0.18f, 0.78f }, .tailAt = Point { 0.34f, 0.52f } });
}

/// One flashback per half page, the lines hand-placed top-down, her right, him left (readers took his left line before
/// her right one, reader review 2026-11-13). An odd last one gets the whole page: no empty bottom.
Scene<> play(const Flash& f, int index, int total, const AString& intro) {
    const bool full = index == total - 1 && index % 2 == 0;
    if (index % 2 == 0) page();
    const float y = (index % 2) * 0.5f;
    if (f.now) {
        co_await playNow(f, y, full ? 1.f : 0.5f, index == 0, intro);
        co_return;
    }
    panel({ .rect = { 0, y, 1, full ? 1.f : 0.5f }, .bg = f.bg, .focus = f.focus, .tone = Tone::MONO });
    if (f.screen) screen(*f.screen);
    // the intro is a row of its own across the top: on the left beside her right line, it was not clear which came first
    if (index == 0) co_await narrate(intro, Point { 0.7f, 0.08f }, 0.36f);   // a narrow box in the top right corner, read first, off her line under it on the left: the wide row read as a strip (w23 e)
    const float top = index == 0 ? 0.31f : 0.14f;   // below the intro on the first one (0.34 put her line on her face in shirt_cover, w23 e)
    const float her = f.herLeft ? 0.25f : 0.78f, him = f.herLeft ? 0.75f : 0.25f;
    if (!f.lead.empty()) co_await narrate(f.lead, Point { f.herLeft ? 0.27f : 0.73f, top + 0.04f }, 0.4f);   // her line set below it (herAt)
    if (!f.herSfx.empty()) co_await sfx(f.herSfx, Point { 0.78f, top });
    else co_await kuni(Say { .text = f.her, .at = f.herAt.valueOr(Point { her, top }), .tailAt = f.herTail });
    const Point hisAt = full && f.hisAtFull ? *f.hisAtFull : f.hisAt.valueOr(Point { him, 0.4f });
    co_await papik(Say { .text = f.his, .at = hisAt, .tailAt = f.hisTail });
    if (!f.herAnswer.empty()) co_await kuni(Say { .text = f.herAnswer, .at = f.herAnswerAt.valueOr(Point { her, 0.64f }), .tailAt = f.herAnswerTail ? f.herAnswerTail : f.herTail });
    if (!f.hisAnswer.empty()) co_await papik(Say { .text = f.hisAnswer, .at = Point { him, 0.86f }, .tailAt = f.hisTail });
    if (!f.after.empty()) co_await narrate(f.after, Point { 0.72f, 0.88f }, 0.38f);   // wide, so short: tall, its top met her last line (layout pass 2)
}

}   // namespace

Scene<> c8Remember(const Ledger& L, const Ch5Result& ch5, const Ch6Result&) {
    music("tender");
    auto has = [&](Moment m) { return L.moments.has(m); };

    std::vector<Flash> fs;
    if (has(Moment::SHIRT))
        fs.push_back({ .bg = img::ch1::shirt_cover, .her = "ты мне рубашку отдал. под дождём. сам мокрый.",
                       .his = "ты в ней до сих пор спишь", .herLeft = true,
                       .hisAt = Point { 0.75f, 0.5f },   // clearly under her tall line: at 0.4 it sat in its span and the right one was read first (layout pass 3)
                       .hisTail = Point { 1.f, 0.5f }, .herTail = Point { 0.37f, 0.52f } });   // he is not at the gate: from off the frame, not from her   // she sits on the left at the gate (w2 G#4)
    if (has(Moment::FIRST_PURR))
        // off his head, on the sofa arm (w2 G#4); hers level with her, left: from the top corner its tail ended in his head
        fs.push_back({ .bg = img::ch1::lap, .her = "помнишь, когда я первый раз…", .his = "мурчала. у меня на коленях.", .herLeft = true,
                       .herAt = Point { 0.3f, 0.36f }, .hisAt = Point { 0.86f, 0.6f }, .hisTail = Point { 0.7f, 0.29f }, .herTail = Point { 0.55f, 0.64f } });   // her tail to her head on his lap, not his thigh (full-w7-G p28)
    if (has(Moment::LAUGHED_TOGETHER))
        // his line right of his shoulder, under his head: in his column it lay over his face (full-w5 leftovers). «тогда»
        // (ch2 Gallery) and «теперь» (Chats: «НЕТ. ГОРДО ОЧЕНЬ»): the bare quote read against the Chats page, where Kuni
        // writes it (full-w6-G p29, both readers)
        // «опять сдал» against the Chats page «ферзя не сдал!!!», and «он тогда» against «я: глупо очень…» there (full-w7-G
        // p18/p29, both readers): the memory is the ch2 night, said as the past; the Chats line is her quoting him
        fs.push_back({ .bg = img::ch3::laugh_together, .her = "blunder ферзя сдавал, помнишь? дважды.", .his = "и писал «глупо очень, но ладно». а теперь — «гордо очень».", .herLeft = true, .herAt = Point { 0.3f, 0.2f },
                       .hisAt = Point { 0.86f, 0.56f }, .hisTail = Point { 0.73f, 0.3f }, .herTail = Point { 0.52f, 0.42f } });   // she sits on the left in the art (wave w1 G#2); the tail to her head, not the fireplace (full-w7-G p29)
    if (has(Moment::KUN_IN_DARK))
        // the hands only: his tail to his hand (left), hers to her see-through one (top middle)
        fs.push_back({ .bg = img::inv3::two_hands, .her = "а ты тогда в темноте сказал «кунь?»",
                       .his = "…это была ты?", .herAnswer = "а ты как думал", .hisTail = Point { 0.22f, 0.55f }, .herTail = Point { 0.6f, 0.4f } });
    if (has(Moment::CHOKER_BY_HIM) || ch5.chokerByHim())
        fs.push_back({ .bg = img::ch5::choker_neck, .his = "я его застёгивал", .herSfx = "динь", .hisAt = Point { 0.19f, 0.36f }, .hisTail = Point { 0.2f, 1.f } });   // left, off the buckle and her fingertips (w16 e)
    if (has(Moment::HAIR_MIRROR))
        fs.push_back({ .bg = img::ch5::towel_reverse_bare, .her = "не дёргайся", .his = "сам не дёргайся", .herLeft = true,
                       .hisAt = Point { 0.8f, 0.42f }, .hisTail = Point { 0.64f, 0.45f }, .herTail = Point { 0.39f, 0.4f } });   // she stands left; he is shirtless, as in the ch5 wash (2f0fbed)
    if (has(Moment::TOLD_PARENTS) || ch5.toldParents())
        // the phone alone: she by it on the right, he on the left, both off the frame (ch5 «Родители»)
        fs.push_back({ .bg = img::ch5::phone_speaker, .her = "маме сказал. про меня.", .his = "ага.",
                       .herAnswer = "я всё слышала", .hisAnswer = "я знаю", .hisTail = Point { -0.05f, 0.4f }, .herTail = Point { 1.05f, 0.3f } });
    if (has(Moment::BRAKE))
        fs.push_back({ .bg = img::ch5::bath_kneel_bare, .her = "а помнишь, в ванной. ты спросил, не устала ли я.", .his = "…бля. я тормоз.",
                       .herAnswer = "ты тормоз", .herLeft = true,   // she stands left, he kneels right
                       .herAt = Point { 0.14f, 0.36f }, .hisAt = Point { 0.87f, 0.5f }, .hisTail = Point { 0.765f, 0.42f }, .herTail = Point { 0.36f, 0.13f } });   // her head is at the top, his at mid-right (FaceZoneTest)
    if (has(Moment::CAT_STENCIL))
        // Yara's face is on the right: her question there read as Yara's (wave r), his answer there tailed to Yara's lips (w3 H#2):
        // both on the left, his tail to his own arm, her answer under Yara's hands
        // nobody's face of theirs in it (full-w5-H p60: «кто Куня, кто он — угадывать»): a caption names her, both her lines
        // come from off the left edge, his tail goes down to his own arm, the camera's
        // «почти смылась» over Yara still spraying it read as a contradiction (full-w6-H p60): the caption says the frame is
        // the night at the lamp, remembered; their lines are about now
        // the remembered frame is the night at the lamp, their talk is now, on the porch (full-w7-H p60): she could not have
        // seen that night (the phone lay face down), she saw the cat on his wrist the morning after
        fs.push_back({ .bg = img::ch7::yara_wrist, .her = "кошка Яры. до сих пор на запястье?", .his = "почти смылась", .herAnswer = "красиво. жалко, что смылась.",
                       .lead = "Ту ночь у лампы Куня не видела: телефон лежал экраном вниз. Кошку на запястье она увидела утром.", .focus = { 0.44f, 0.5f },
                       .now = look(L, img::ch7::m_porch_fence, img::ch7::m_porch_fence_pink, img::ch7::m_porch_fence_conf, img::ch7::m_porch_fence_conf_pink) });
    // the Moscow call is an evening remembered («вечер» in Moscow), the porch of the Yara memory above is this morning (ArtContinuity)
    if (has(Moment::MOSCOW))
        // her voice from the phone on the right, her lines right of it and below his head (in the top corner they read as his)
        fs.push_back({ .bg = img::ch7::phone_bridge_irl2_shirt, .her = "как Москва-то?", .his = "холодно. смешно. я живой.", .herAnswer = "я рада",
                       .after = "Она спрашивала по телефону. Она не врёт. Это слышно.", .focus = { 0.85f, 0.42f }, .herAt = Point { 0.9f, 0.32f },
                       .hisAt = Point { 0.45f, 0.42f }, .hisAtFull = Point { 0.2f, 0.47f },   // clearly under her question (layout pass 1)
                       .herAnswerAt = Point { 0.86f, 0.68f },
                       .herTail = Point { 0.75f, 0.55f },
                       // her voice from a dark screen broke «экран погас — меня нет» (full-w6-H p34, the burned-out reader)
                       .screen = screens7::phone("21:40", { { "Куни", "звонок · 02:14" } }) });   // his line by his face: top right on a half page, mid-left on the full portrait one

    for (int i = 0; i < int(fs.size()); ++i) {
        if (!fs[i].herSfx.empty()) sound("bell_collar");
        co_await play(fs[i], i, int(fs.size()), fs.size() > 1 ? "Они сидят и вспоминают. По очереди."
                                                             : "Они сидят и вспоминают. Вспоминается немного.");
    }
    if (fs.empty()) {
        co_await narrate("Они сидят и вспоминают. По очереди.");
        co_await kuni("помнишь… ладно. неважно. главное — вот.");
    }
}

}   // namespace story

KN_SANDBOX(c8_remember) {
    story::Ledger L;
    for (auto m : { story::Moment::SHIRT, story::Moment::FIRST_PURR, story::Moment::LAUGHED_TOGETHER,
                    story::Moment::KUN_IN_DARK, story::Moment::CHOKER_BY_HIM, story::Moment::HAIR_MIRROR,
                    story::Moment::TOLD_PARENTS, story::Moment::BRAKE, story::Moment::CAT_STENCIL,
                    story::Moment::MOSCOW }) {
        L.moments.add(m);
    }
    co_await story::c8Remember(L, story::Ch5Result {}, story::Ch6Result {});
}
