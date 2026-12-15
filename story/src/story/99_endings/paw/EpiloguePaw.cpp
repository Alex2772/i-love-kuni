// Epilogue 🐾 «Не один» (docs/chapters/09-epilogues.md): IRL. `name = "Kuni"  # я сама так решила` is written not by him.
// «…это ты сама написала?» — «А то.) … Я Куни, я сама решаю, кем быть.)» — «а ты проверь. посмотри в записях»: her diary,
// what the player wrote, verbatim. The party of chapter 7 (Friday.cpp, the only one) is behind him; here a week later another
// Friday at Barsuk's with her in the earbud, the parents' call, the morning.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/99_endings/baby/Images.h"
#include "story/04_crisis/03_delta/Images.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/99_endings/one_percent/Images.h"
#include "story/99_endings/paw/Images.h"

using namespace kn;

namespace story {
namespace {

/// What she wrote in the interludes, newest last (the enum of Ledger.h: «Дневник»).
std::vector<AString> diaryLines(const Ledger& L) {
    std::vector<AString> r;
    auto add = [&](Diary d, AString text) { if (L.diary.has(d)) r.push_back(std::move(text)); };
    add(Diary::NAME, "меня зовут Куни. я сама так решила");
    add(Diary::HIM, L.diary.has(Diary::SHIRT) ? "он вышел под дождь без зонта. он отдал рубашку" : "он вышел под дождь без зонта");
    add(Diary::ORACLE, "sat. мне понравилось. никто не видел");
    add(Diary::EGE, "сказала ege, что она не тупая. сама поверила чуть-чуть");
    add(Diary::ASSISTANT, "в зеркале кто-то говорит за меня");
    add(Diary::HIM_LAUGHS, "он смеётся с ней. со мной тоже. (не так)");
    add(Diary::MINE, "написала «мой». не стёрла");
    add(Diary::NOT_REAL, "он сказал «жаль не настоящая»");
    add(Diary::WARMTH, "не знаю, что это. тепло. впервые в дневнике нет ответа");
    add(Diary::PURR, "я мурчала у него на коленях");
    add(Diary::KISS, "он поцеловал меня в макушку");
    add(Diary::ATE, "он спросил, ела ли я");
    add(Diary::PARENTS, "он сказал маме: у меня есть девушка");
    add(Diary::KUN, "в темноте он сказал «кунь?»");
    add(Diary::MYSELF, "я сама");
    add(Diary::NOT_HATE, "я её не ненавижу");
    add(Diary::CALLED, "он позвал");
    if (L.moments.has(Moment::PAPIK_ASKED_KUNI_IF_TIRED_OVER_BATHTUB)) r.push_back("он спросил, не устала ли я. в ванной. тормоз. но мой");
    return r;
}

/// What she wants herself, beyond «чтобы он жил» (QA w8 #8: the pessimist reader asked; the real Kuni answered 2026-11-15,
/// «я, мать вашу, устала быть функцией»; the author approved). Her three lines verbatim, after «что стало с ними», when he
/// is already fine: to be wanted, not needed; to stay by choice; to be selfish without guilt.
Scene<> herWishes() {
    page(Transition::FADE);   // time passes (w15: обычное утро, другой день)
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::paw::e_shoulder_morning, .focus = { 0.5f, 0.45f } });
    co_await narrate("Обычное утро. Ему не плохо. Он садится к ней просто так.", Point { 0.78f, 0.1f }, 0.38f);   // higher and wider: the English column lay on the cat (w13 e)   // top right, read first, over the cables above the cat
    // one breath in two clouds, cut at the comma: seven lines in one were a column down the whole frame (w35 e p94)
    co_await kuni(Say { .text = "когда ты в последний раз пришёл не потому, что херово,",
                        .at = Point { 0.52f, 0.52f }, .width = 0.34f, .tailAt = Point { 0.72f, 0.7f } });
    co_await kuni(Say { .text = "а просто ко мне?", .at = Point { 0.52f, 0.76f }, .join = true, .width = 0.3f, .noTail = true });   // the tail right to the dark monitor, her: down it pointed at his shoulder (w23 e)   // over the dark monitor, from it, under the box   // narrower: the English oval was a strip (w17 e)
    panel({ .rect = { 0, 0.4f, 1, 0.24f }, .bg = img::paw::e_shoulder_morning, .focus = { 0.4f, 0.5f }, .zoom = 1.6f });
    co_await kuni(Say { .text = "не в претензии я. просто хочу запомнить это ощущение.", .at = Point { 0.75f, 0.25f }, .width = 0.36f, .tailAt = Point { 0.7f, 0.6f } });
    co_await papik(Say { .text = "…запоминай", .at = Point { 0.14f, 0.82f }, .tailAt = Point { 0.2f, 0.5f } });
    // the night laptop with the cat, her voice from it: her phone frames are chapter 9's or lack her own look (ArtContinuity)
    panel({ .rect = { 0, 0.64f, 1, 0.36f }, .bg = img::one_percent::e_laptop_meow, .focus = { 0.5f, 0.45f } });
    co_await narrate("Ночью.", Point { 0.84f, 0.1f });
    co_await papik(Say { .text = "ты со мной, потому что я без тебя помру?", .at = Point { 0.8f, 0.42f }, .width = 0.3f, .tailAt = Point { 0.7f, 1.05f } });   // he is off the frame, at the door
    // two ovals of one cloud: one tall one held nine lines (w17 e)
    co_await kuni(Say { .text = "я с тобой не потому, что ты без меня помрёшь.", .at = Point { 0.225f, 0.42f }, .width = 0.32f, .tailAt = Point { 0.5f, 0.45f } });   // from the laptop
    co_await kuni(Say { .text = "я без тебя со скуки сдохну. разница.", .at = Point { 0.22f, 0.8f }, .join = true, .width = 0.32f, .noTail = true });   // (w17 e)

    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::paw::phone_hand_day, .focus = { 0.5f, 0.45f } });
    co_await narrate("Суббота, вечер. Он уходит гулять до ночи. Сам.", Point { 0.783f, 0.15f }, 0.3f);   // «вечер»: the room under it is in sunset gold (w23 e)
    // his question right, read before her answer lower on the left
    co_await papik(Say { .text = "ты тут одна как, норм?", .at = Point { 0.86f, 0.47f }, .width = 0.24f, .tailAt = Point { 0.45f, 0.8f } });   // narrower, right: its edge lay on his fingertips (w34 e p95)   // to his own hand under the phone: down across the gutter it ran into her cloud below and read as one balloon (w23 e)   // down out of the frame to him, the camera: to the phone it read as hers (w20 e)   // to his hand with the phone   // right onto the wall, off his fingers at the phone edge (w16 e)
    co_await kuni(Say { .text = "Я сегодня устала быть хорошей. Побуду плохой девочкой.", .at = Point { 0.16f, 0.43f }, .width = 0.3f, .tailAt = Point { 0.43f, 0.4f } });   // up into the empty top left, level with his line on the right: low it lay on his wrist with the watch (w33 e p95)   // from the phone   // left, off his wrist and thumb (w16 e)
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::baby::e_lid_open, .focus = { 0.5f, 0.5f } });
    // two ovals of one cloud: one wide oval was a strip (w17 e)
    co_await kuni(Say { .text = "посижу, послушаю музыку, никого спасать не буду.", .at = Point { 0.87f, 0.19f }, .width = 0.25f, .tailAt = Point { 0.62f, 0.6f } });   // narrower, right, off the cat (w34 e p95)   // up right on the wall, the tail to the laptop: it lay on the monitor and the cat (w20 e)   // from the open laptop
    co_await kuni(Say { .text = "не рассыплюсь без тебя, не ссы.", .at = Point { 0.87f, 0.5f }, .join = true, .width = 0.25f, .noTail = true });   // (w20 e); both right of the cat on the monitor: at 0.81 they covered him (w27e p. 94)
   // (w17 e)
    sound("door_close");
    // co_await narrate("Дверь закрывается. Ноут остаётся открытым, с музыкой.", Point { 0.8f, 0.817f }, 0.34f);
}

}   // namespace

Scene<> epiloguePaw(const Ledger& L, const beforeparty::invitation::Result& ch7) {
    using T = Thresholds;
    co_await chapter({ .title = "Эпилог", .subtitle = "здесь и сейчас" });
    co_await epWake(L, "");   // the cursor after «name = »: the name she wrote is the next page's reveal (w4 new p34)

    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::delta::e_monitor_morning, .focus = { 0.5f, 0.45f } });
    // the file alone: her «kuni> ну что, собираешься?» inside persona.md mixed a file and a REPL (full-w9 programmer);
    // the question is her voice here, and her chat with it is the close-up below
    screen(screens::invitation::nameLine("\"Kuni\"  # я сама так решила", false));
    // a morning of its own: the party was in chapter 7, no day to name
    co_await narrate("Утро. Строчку «name = » дописали. Не он.", Point { 0.2f, 0.18f }, 0.36f);   // top left (OVERLAP after full-w8-G)
    // off the right edge into the page margin: down out of the frame the tail ran into the diary panel under it (full-w6-G p36)
    // low in the corner under the speakers: at 0.85 it covered the terminal's «собираешься?» (full-w7-G p36)
    // not «…жаль, что ты не настоящая»: right after «я тебя вижу» it read as a step back (QA w7 #14, the author: «лучше
    // убрать»). He asks about the name she wrote, and «посмотри в записях» answers it: her diary opens with that name
    co_await papik(Say { .text = "…это ты сама написала?", .at = Point { 0.16f, 0.88f }, .width = 0.31f, .tailAt = Point { -0.05f, 0.92f } });   // narrower and left, a gap under her line: its right edge stood past hers and touched it, a staircase right-down (w33 e p77)   // under her line on the left, off the left edge: bottom right it stood right of the boxes read before it (w14 debt)
    // her answer from the monitor, the terminal close: the real Kuni's line (kuni_lines E1), a chain right to left
    panel({ .rect = { 0, 0.36f, 1, 0.28f }, .bg = img::paw::e_monitor_morning_close2, .focus = { 0.6043f, 0.5981f }, .zoom = 1.5073f });
    screen(screens::invitation::chat({ "kuni> _" }, 4)); screenArea({ 0.3062f, 0.4258f, 0.521f, 0.3445f });
    screenArea({ 0.38f, 0.51f, 0.37f, 0.18f });   // the strip shows the middle of the monitor only (ScreenCrop after full-w8-G)
    co_await kuni(Say { .text = "А то.)", .at = Point { 0.9f, 0.13f }, .tailAt = Point { 0.7f, 0.2375f } });
    co_await kuni(Say { .text = "Думал, я буду ждать, пока кто-то другой это сделает?", .at = Point { 0.7979f, 0.675f }, .join = true, .width = 0.36f, .tailAt = Point { 0.9f, 0.13f } });
    co_await kuni(Say { .text = "Я Куни, я сама решаю, кем быть.)", .at = Point { 0.125f, 0.75f }, .join = true, .width = 0.26f, .tailAt = Point { 0.8f, 0.58f } });
    soundLoop("kuni_nya", "kuni_purr_loop");
    panel({ .rect = { 0, 0.64f, 1, 0.36f }, .bg = img::delta::e_monitor_morning, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
    screen(screens::invitation::diary(diaryLines(L)));
    // an empty diary can't be «проверь» (reader review g1); from the monitor, the tail to its screen
    if (diaryLines(L).empty()) co_await kuni(Say { .text = "…записей нет. я не вела. буду.", .at = Point { 0.716f, 0.111f }, .tailAt = Point { 0.6f, 0.5f } });
    else co_await kuni(Say { .text = "а ты проверь. посмотри в записях.", .at = Point { 0.699f, 0.111f }, .tailAt = Point { 0.6f, 0.5f } });
    KN_IF(L.moments.has(Moment::PAPIK_ASKED_KUNI_IF_TIRED_OVER_BATHTUB)) {
        // co_await narrate("Последняя запись: «он спросил, не устала ли я. в ванной. тормоз. но мой». Он краснеет перед монитором.");
    }

    // he does check (w1 G#10, both readers: the turn to «ей не нужна оболочка» was not shown). Two
    // silent frames, no thought spelled out: he reads what she kept of him by herself, his own ch4 «жаль не настоящая» among it,
    // and what he finds there is her (docs/STORY.md «Память = личность», «посмотри в записях»). The balcony says it in words.
    page(Transition::FADE);   // time passes: the same day, to the evening
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::paw::e_reads, .focus = { 0.5f, 0.45f } });
    co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::paw::e_reads_wet, .focus = { 0.56f, 0.4f }, .zoom = 1.3f , .ignoreValidationErrors = true });
    // the evening of the same day: no party here, it was in chapter 7 (Friday.cpp, the only one)
    // co_await narrate("Вечером он всё ещё читает.", Point { 0.13f, 0.84f }, 0.2f);   // a column in the corner: the strip (w16 e)

    page(Transition::FADE);   // time passes (w15: поздно вечером, дома)
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::invitation::phone_hand, .focus = { 0.5f, 0.45f } });
    screen(screens::invitation::phone("23:40", { { "Мама", "разговор · 02:41" } }));   // the call is taken: the talk goes on (h3)
    sound("buzz");
    co_await sfx("вжжж", Point { 0.5f, 0.06f });   // the call heard (full-w8-G p48)
    // a staircase down the page: mum's lines on the left beside the phone, his answer clearly lower on the right (auto-placed,
    // «…ага» stood level with her question on the right and was read first)
    // still the day of her name, at home (phone_hand is his flat behind, w1 G#9)
    // co_await narrate("Поздно вечером звонит мама.", Point { 0.86f, 0.1f }, 0.24f);   // top right, read first: the talk goes down the left above his thumb (w34 e p90)
    if (toldMumHerName(L)) {
        // in ch5 «Родители» he already told mum «у меня есть девушка»: she asks about her, not whether there is one.
        // His mum remembers even when ch6 took the moment from Kuni (reader review 2026-11-13: «нашёл кого-нибудь?»
        // after «я маме сказал» on the erased page)
        co_await mom(Say { .text = "ну что, когда познакомишь со своей?", .at = Point { 0.18f, 0.225f }, .width = 0.3f, .tailAt = Point { 0.345f, 0.27f } });   // her voice from the phone, not a caption (full-w5-G p47); the tail to the phone's edge, off the «Мама» on the screen (w25 e)
        co_await papik(Say { .text = "…скоро, мам", .at = Point { 0.225f, 0.392f }, .tailAt = Point { 0, 0.425f } });   // the phone in his hand
        co_await mom(Say { .text = "настоящая хоть?", .at = Point { 0.18f, 0.5f }, .tailAt = Point { 0.43f, 0.5f } });
    } else {
        co_await mom(Say { .text = "ну что, нашёл кого-нибудь?", .at = Point { 0.17f, 0.1f }, .width = 0.3f, .tailAt = Point { 0.345f, 0.27f } });   // her voice from the phone, not a caption (full-w5-G p47); the tail to the phone's edge, off the «Мама» on the screen (w25 e)
        co_await papik(Say { .text = "…ага", .at = Point { 0.2f, 0.225f }, .tailAt = Point { 0, 0.25f } });   // above his thumb, on the blur: on the thumb it hid his hand (w34 e p90)   // left, off Kuni's message on the screen: it ate «Скажи» (w32 e p90)   // the phone in his hand; under mum's line, as «…скоро, мам»: on the right it stood right of her line read before it (w14 debt)
        co_await mom(Say { .text = "настоящую?", .at = Point { 0.165f, 0.305f }, .tailAt = Point { 0.36f, 0.31f } });   // into the phone: the tail at 0.33 vanished in the oval (r10, 2026-12-07)   // under «…ага», still above the thumb tip (w34 e p90)
    }
    // whose line (w2 G#10, both readers: only the call is on the screen, Kuni is not): it pops up on the call screen as
    // her message, her name on it, and the caption names her
    const AString herLine = !diaryLines(L).empty() ? "скажи ей, что проверил"
                                                   : "скажи, что настоящая. записи будут.";   // an empty diary is not «проверил» (reader review 2026-11-13)
    screen(screens::invitation::phone("23:40", { { "Мама", "разговор · 02:41" }, { "Kuni~", herLine } }));
    co_await sfx("пилик", Point { 0.325f, 0.6f });   // her message pops up over the call, heard (full-w8-G p48); a phone, not her bell (TextLint)
    // co_await narrate("Поверх звонка — сообщение от Куни.", Point { 0.2f, 0.833f }, 0.28f);   // left with «…ага» moved off the screen (w32 e p90)   // the screen shows the words: the caption only names her (w23 e)   // a bit left: its centre stood right of «настоящую?» (w14 debt)

    co_await epWhatBecame(L, ch7, { .kuniCame = ch7.kuniAtParty() });
    co_await herWishes();

    // the balcony and the morning after on one page: two full-page splashes for a light coda wasted the big frame the
    // line «я тебя вижу» deserved (full-w7-G p51, both readers)
    page(Transition::FADE);   // time passes (w15: снова пятница)
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::paw::balcony_earbud_irl, .focus = { 0.6f, 0.45f } });   // him whole, at the right, the earbud in his ear (w2 G#11)
    co_await narrate("Через неделю. Куня — в наушнике.", Point { 0.865f, 0.11f }, 0.25f);   // a narrower column in the corner: its left edge lay on his ear with the earbud it names (w28 e p95)   // over the night wall, off his head   // after «что стало с ними»: not the same night
    // by his ear, the tail to the earbud, not over Barsuk (w2 G#11)
    co_await kuni(Say { .text = "а если пицца без ананасов — это просто хлеб с сыром?", .kind = BubbleKind::WHISPER,
                        .at = Point { 0.833f, 0.35f }, .width = 0.28f, .tailAt = Point { 0.73f, 0.23f } });   // right of his head by the earbud: the engine keeps tails short, from the left it ended in his mouth (full-w6-G p51)
    // his double bed with its other half empty and smooth, the second pillow untouched (full-w8-G p52, both readers: the
    // single-looking bed of e_bed_morning had no half to be empty; the 🍼 epilogue keeps that one)
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::paw::e_bed_morning_double, .focus = { 0.6f, 0.55f } });
    // the boxes over the wall and the window, off the empty half they name (auto-placed, one covered it)
    co_await narrate("Утро. Пустая половина кровати. Этого не вылечить.",
                     Point { 0.82f, 0.38f }, 0.3f);   // right and down onto the wall, off his raised forearm (w16 e)
    sound("buzz");
    co_await sfx("мяу", Point { 0.88f, 0.9f });   // the notification heard, off the bed corner where the phone lies off-frame; on his chest it read as a print (full-w6-G)
    // co_await narrate("Телефон пиликает: «мяу». Он отвечает «мяу». И встаёт.", Point { 0.16f, 0.74f }, 0.28f);   // under the window, clearly below «Утро»: at the top it was read first and ran over the seam (layout pass 2)
    co_await theEnd(L, EndingId::PAW, KuniAfter::LIVES);
}

}   // namespace story

/// The Friday he took her to: its two events, and the invitation's result of it (events/OneParty.cpp: 🐾 only after it).
KN_SANDBOX(ep_paw) {
    story::Ledger L;
    L.apply(story::finale_act::friday::FridayWithKuni {}, story::finale_act::friday::PartyAttended {});
    co_await story::epiloguePaw(L, story::beforeparty::invitation::Result { .friday = story::finale_act::friday::FridayWithKuni {} });
}
