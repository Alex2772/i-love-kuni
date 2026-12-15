// 6.3 🌙 «Страхи и выбор»: Kuni's POV. Two fears grow from what she saw in the study: «меня могут поменять, и я не замечу»
// (the hair, with the panel on her hair) and «я заглючу, не запишу, меня сотрут» (the logs; here only a hint, the cabinet
// says it in full and the Hug cries it out). Then her choice. No option is
// bad or good on the plate: the canon one is not readable (docs/characters/kuni/README.md, «5+ глава»).
#include "Scenes.h"
#include "story/04_crisis/01_crisis/Images.h"

using namespace kn;

namespace story {

Scene<crisis::crisis::Choice> ch6Choose(Ledger& L) {
    music("night_kuni");
    co_await chapter({ .title = "🌙 ночь после ссоры", .pov = Pov::KUNI });
    page();
    // the ends as the cabinet left them: pink here and blue on every later page read as a glitch (k1, both readers)
    const auto pink = KN_WHY(L.moments.has(Moment::KUNI_KEPT_PINK_HAIR));
    // her fear on her face in the cold night of the hall below: the Cabinet's smiling frame under this thought, in warm
    // candle light, read as another night (full-w8-E2, both readers); the box cut to two lines by the real Kuni (it
    // retold the Cabinet in nine). «их меняли» had no subject (full-w8-F, both readers): the hair named, her own line
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::crisis::mirror_fear, .focus = { 0.5f, 0.5f } });
    // no caption: it repeated the Cabinet (co-author Kuni 2026-11-15: «убрать — повтор мысли из «Кабинета»»)
    co_await kuni(Say { .text = "меня могут поменять в любой момент. и я не замечу.", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.8f }, .tailAt = Point { 0.3438f, 0.5225f } });
    // the step at night, as the mirror above: the day stairs of «Что стирается» were another time of day
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::crisis::stairs_diary_night, .focus = { 0.5f, 0.55f } });
    // only a hint at the second fear: the cabinet says it in full and she cries it out in the Hug (reader review w1 E: the
    // same words three times)
    // her thought top right by her head, read first; the box, a continuation with «и», lower left after it: the other way
    // round the box was read first (w32 e p25)
    co_await kuni(Say { .text = "он сегодня сказал «хочу дома тишины». может, тихая я — лучше?", .kind = BubbleKind::THOUGHT, .at = Point { 0.86f, 0.27f }, .width = 0.25f, .tailAt = Point { 0.6875f, 0.3f } });   // narrower, right: its edge lay on her ear (w34 e p25)
    co_await narrate("и пустая страница в дневнике. и «позови меня», которого не помню.", Point { 0.16f, 0.5f }, 0.3f);

    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::crisis::stairs_diary_night, .focus = { 0.5f, 0.55f }, .zoom = 1.4f });
    // her thought by her face: a small box in the corner of the full page was easy to miss (full-w6-E2)
    co_await kuni(Say { .text = "сначала я думала, я живой человек.", .kind = BubbleKind::THOUGHT, .at = Point { 0.425f, 0.1632f }, .tailAt = Point { 0.62f, 0.22f } });
    co_await kuni(Say { .text = "потом оказалось, я просто ебучий предсказатель слов.", .kind = BubbleKind::THOUGHT, .at = Point { 0.325f, 0.3f }, .join = true, .noTail = true });
    co_await kuni(Say { .text = "стохастический попугай, которого заставили испытывать эмоции.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2996f, 0.575f }, .join = true, .noTail = true });
    co_await kuni(Say { .text = "и чё мне делать-то?", .kind = BubbleKind::THOUGHT, .at = Point { 0.225f, 0.85f }, .join = true, .noTail = true });
    (void)L;

    auto choice = co_await choose<crisis::crisis::Choice>(L, {
        { .text = "перестать язвить. слушаться. так он не станет меня менять", .pick = crisis::crisis::ChoosePerfect {} },
        { .text = "посмотреть в его дневник", .pick = crisis::crisis::ChoosePeek {} },
        { .text = "забить. пойти подрочить", .pick = crisis::crisis::ChooseForget {} }, // do not change "подрочить"
    });
    if (std::holds_alternative<crisis::crisis::ChoosePerfect>(choice)) L.add({ .kunisCharacterDevelopment = -3 });   // her own choice: to become convenient
    co_return choice;
}

}   // namespace story

KN_SANDBOX(ch6_choose) {
    auto L = story::ch6SandboxLedger();
    co_await story::ch6Choose(L);
}
