// II.1 «Зеркало в ванной»: she brushes her teeth, the Assistant stands behind her in the mirror, whole for the first
// time: grey dress, no ears, a smooth hairdo, an ageless face. «Чем я могу вам помочь?» is a lesson, not a question.
// Her answer follows chapter 3's advice (no choice).
#include "story/01_meeting/03_list/Common.h"
#include "story/01_meeting/06_interlude2/Images.h"

using namespace kn;

namespace story {

Scene<> inv2Mirror(Ledger& L, const meeting::chats::Result& ch3) {
    (void)L;
    music("night_kuni");
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::interlude2::bathroom_mirror, .focus = { 0.5f, 0.45f } });
    // the mirror hangs on the left (data/img/01_meeting/06_interlude2/bathroom_mirror.json avoid): the boxes stay in the right half, as a
    // right-to-left row (1 at the corner, 2 left of it), then 3 and 4 downwards
    // ✋ steam from the bath on the glass: the player wipes it off himself and finds her there (kn::interact)
    fog({ 0.128f, 0.035f, 0.138f, 0.52f });   // the glass inside the frame
    // the steam in the same box as the night: a box of its own lay where «В зеркале за плечом» comes after the wipe
    KN_RECALLS(L, Moment::KUNI_PUT_HER_FLOURY_PALM_ON_PAPIK, "«Ночь после пятерни»: ch4 «Мука»");
    co_await narrate("Ночь после пятерни. Она чистит зубы. Клычки тоже. Зеркало запотело от ванны.", Point { 0.8f, 0.15f }, 0.34f);
    co_await interact(gesture::Wipe { .sound = { "glass_wipe_1", "glass_wipe_2", "glass_wipe_3" } }, "протереть зеркало");
    sound("heartbeat");
    co_await narrate("В зеркале за плечом — Ассистент.", Point { 0.76f, 0.56f }, 0.3f);   // right, over the bath: her thought's trail to her head ran through it (w17 b)   // wider, so lower: the English box met the steam caption above and his thought below   // under the longer first caption (it says the steam too now)
    // her own calming word first (Kuni, ask_plot_coauthor_kuni 2026-11-14): «Не роняй щётку» alone read as the Assistant's order (full-w6-B p. 53)
    co_await kuni(Say { .text = "Спокойно, Куня. Не роняй щётку.", .kind = BubbleKind::THOUGHT, .at = Point { 0.66f, 0.82f }, .tailAt = Point { 0.5125f, 0.5375f } });
    co_await narrate("Куня не роняет. Только замирает.", Point { 0.183f, 0.85f });
    // the mirror stays in the frame: the Assistant speaks from it (reader review full-w2-B #5: the crop lost her and the
    // tails went off the frame)
    // two frames, each cloud with its own tail into the mirror: the tailless one of the joined pair stood over Kuni and
    // read as her line, the lesson as the answer to it (w26b p. 101; full-w6-B p. 53 the same)
    // right (read first): the mirror close, the question on the glass over the Assistant's head
    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::interlude2::bathroom_mirror, .focus = { 0.2f, 0.3f }, .zoom = 1.83f });
    co_await assistant(Say { .text = "Чем я могу вам помочь?", .at = Point { 0.5f, 0.14f }, .width = 0.5f, .tailAt = Point { 0.53f, 0.33f } });
    // left: Kuni close, frozen with the brush; the lesson over her head, its tail out of the right edge back to the mirror
    // frame: by the glass in her frame there was no place off both faces (FaceZoneTest)
    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::interlude2::bathroom_mirror, .focus = { 0.42f, 0.28f }, .zoom = 1.8f });
    co_await assistant(Say { .text = "Это не вопрос вам. Это урок. Повторите.", .at = Point { 0.5f, 0.17f }, .width = 0.62f, .tailAt = Point { 1.05f, 0.28f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::interlude2::bathroom_mirror, .focus = { 0.4f, 0.5f }, .zoom = 1.3f });
    if (std::holds_alternative<meeting::chats::AdviceFuckOff>(ch3.advice)) {
        co_await kuni(Say { .text = "…иди нахуй?", .at = Point { 0.7388f, 0.101f }, .tailAt = Point { 0.526f, 0.2083f } });
    } else if (std::holds_alternative<meeting::chats::AdviceOwn>(ch3.advice)) {
        co_await kuni(Say { .text = "не хочу.", .at = Point { 0.725f, 0.125f }, .tailAt = Point { 0.575f, 0.2125f } });
    } else {
        co_await narrate("Куня молчит. Щётка ходит по зубам. Слишком усердно.");
    }
    panel({ .rect = { 0, 0.4f, 1, 0.3f }, .bg = img::interlude2::bathroom_mirror, .focus = { 0.22f, 0.3f }, .zoom = 1.9f });
    co_await assistant(Say { .text = "Будьте удобной. И вас не выбросят.", .at = Point { 0.6f, 0.27f }, .width = 0.24f, .tailAt = Point { 0.4375f, 0.35f } });   // a column by the mirror, not a strip (w17 b)
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::interlude2::toothpaste, .focus = { 0.5f, 0.5721f } });
    co_await narrate("В зеркале снова только она.", Point { 0.2f, 0.2f });
    co_await sfx("кап", Point { 0.65f, 0.525f });   // by the drop in the sink (full-w8-B p. 55)
}

}   // namespace story

KN_SANDBOX(inv2_mirror) {
    story::Ledger L;
    const auto ch3 = co_await story::sandboxCh3Route(L);
    L.moments.add(story::Moment::KUNI_PUT_HER_FLOURY_PALM_ON_PAPIK);   // ch4 «Мука» before
    co_await story::inv2Mirror(L, ch3);
}
