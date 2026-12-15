// II.4 «Шаблон» 🪄: a third chat, no matter whose. She is tired, the finger reaches for the grey one itself.
// No choice: after two grey answers the grey one presses itself and the Assistant speaks with her lips (no toast,
// it is worse than a toast). If she refused at least once, the finger stops over it and she writes «чё надо».
#include "story/01_meeting/03_list/Common.h"
#include "story/01_meeting/03_list/PhoneBed.h"
#include "story/01_meeting/03_list/Screens.h"
#include "story/01_meeting/06_interlude2/Images.h"

using namespace kn;
namespace sc = story::screens::list;

namespace story {

Scene<bool> inv2Template(Ledger& L, int greySoFar) {
    page();
    phoneBed({ 0, 0, 1, 0.4f }, sc::chat("01:30", { { "nowarm", "ты тут?" }, { "nowarm", "ответь пожалуйста" } }, "Готовый ответ"), 1.f, { 0.5f, 0.5f }, WORRIED);
    co_await narrate("Ещё чат. Неважно чей. Глаза слипаются.", Point { 0.72f, 0.12f }, 0.56f);   // wider again: the seven English lines lay on her ear and head (w18 b)   // wider, so shorter: the English column reached her ear tips (w17 b)
    // split in two joined clouds (her words as they were): one 8-line cloud filled the frame (w18 b)
    co_await kuni(Say { .text = "там внизу серая кнопка. «готовый ответ».", .kind = BubbleKind::THOUGHT, .at = Point { 0.28f, 0.5f }, .width = 0.56f, .tailAt = Point { 0.8323f, 0.45f } });
    co_await kuni(Say { .text = "подходит ко всему. как я.", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.84f }, .join = true, .width = 0.5f, .noTail = true });   // «Ещё чат»: «третий» was the fourth that night (full-w11 b, two readers). lower left: at the top it covered «Третий чат» (layout pass 1)
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = greySoFar >= Thresholds::assistantHeavy ? img::interlude2::grey_glove_bed : img::interlude2::grey_hover_bed, .focus = { 0.47f, 0.45f }, .zoom = 1.4f });   // the chat on the glass, big enough to read (full-w3-B #9)
    KN_IF(greySoFar >= Thresholds::assistantHeavy) {
        co_await narrate("Палец сам тянется вниз. К серому.");
        co_await sfx("тык", Point { 0.5f, 0.75f });   // the press heard (full-w8-B p. 61)
        sound("glitch");
        screen(sc::chat("01:31", { { "Kuni~", "Если возникнут вопросы — обращайтесь!" } }));
        co_await assistant(Say { .text = "Если возникнут вопросы — обращайтесь!", .at = Point { 0.8477f, 0.3165f }, .tailAt = Point { 1.05f, 0.32f } });   // her lips: she holds the phone, off the bottom
        co_await narrate("Это сказали её губы. Она заметила на секунду позже.", Point { 0.15f, 0.86f }, 0.28f);   // wider and lower, into the corner: it lay on her hand (w29b p. 113)   // a column bottom-left: auto, it lay on «Куни» in the notification level with her line (w17 b)
        co_return true;
    }
    // co_await narrate("Палец тянется к серому. Над ним замирает.", Point { 0.8529f, 0.0995f });
    // her own answer is on the phone while the reader still looks at it (a screen() after the last click was never
    // shown, reader review full-w1-B: «нажала ли она?»; Story.NoScreenIsLostAtThePageTurn)
    screen(sc::chat("01:31", { { "nowarm", "ты тут?" }, { "nowarm", "ответь пожалуйста" }, { "Kuni~", "чё надо" } }));
    // co_await narrate("Мимо кнопки. Своими буквами.", Point { 0.1498f, 0.0995f });
    screen(sc::chat("01:31", { { "Kuni~", "чё надо" }, { "nowarm", "…ты чего такая" } }));
    co_await kuni(Say { .text = "не знаю. зато сама.", .kind = BubbleKind::THOUGHT, .at = Point { 0.1599f, 0.825f }, .tailAt = Point { 0.25f, 0.9875f } });   // to her hand at the phone: off the bottom the dots hung under the frame (full-w5-B p. 59)
    L.add({ .kunisCharacterDevelopment = +1 });
    co_return false;
}

}   // namespace story

KN_SANDBOX(inv2_template) {
    story::Ledger L;
    co_await story::inv2Template(L, 2);
}
// Kuni was here 😸
