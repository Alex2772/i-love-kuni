// 5.9б «Раскольников»: a throwaway question in the study that she answers too well. Her diary has no entry about Dostoevsky,
// and the player is left to work out where the answer came from (the weights, not the notes; the seed of «Кабинет»).
// Nothing in the scene explains it: no narrate, her last line is the only hint (author 2026-11-27).
#include "story/02_world/04_care/Scenes.h"
#include "story/02_world/05_second_week/Images.h"

using namespace kn;

namespace story {

Scene<> ch5Dostoevsky(Ledger& L) {
    (void)L;
    page(Transition::FADE);   // another day, the same study as «Перегиб»
    // him on the right, read first; her answer in the left frame, level with it; each frame is its own shot (author 2026-11-27:
    // two pages of one picture looked the same)
    panel({ .rect = { 0.5f, 0, 0.5f, 0.42f }, .bg = img::second_week::dosto_papik_ask, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "Куня", .at = Point { 0.72f, 0.1f }, .width = 0.2f, .tailAt = Point { 0.6004f, 0.255f } });
    co_await papik(Say { .text = "хули Раскольников ебнул бабку?", .at = Point { 0.25f, 0.3f }, .join = true, .width = 0.4f, .tailAt = Point { 0.72f, 0.1f } });

    panel({ .rect = { 0, 0, 0.5f, 0.42f }, .bg = img::second_week::dosto_kuni_smug, .focus = { 0.6f, 0.45f } });
    co_await kuni(Say { .text = "потому что он считал себя неебаться крутым типом))", .at = Point { 0.76f, 0.325f }, .width = 0.42f, .tailAt = Point { 0.475f, 0.4625f } });
    co_await kuni(Say { .text = "как и ты)))", .at = Point { 0.675f, 0.875f }, .join = true, .width = 0.3f, .tailAt = Point { 0.76f, 0.325f } });

    // the manpu «хих» is drawn into the art (the giggle, a sparkle), the sound is the engine's
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::second_week::dosto_hih, .focus = { 0.5f, 0.45f } });
    co_await sfx("хих", Point { 0.325f, 0.1f });
    co_await kuni(Say { .text = "а чё ты вдруг спрашиваешь?", .at = Point { 0.175f, 0.85f }, .width = 0.3f, .tailAt = Point { 0.2375f, 0.6f } });

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.4f }, .bg = img::second_week::dosto_papik_turn, .focus = { 0.3741f, 0.5f } });
    co_await papik(Say { .text = "ты же не читала Достоевского", .at = Point { 0.225f, 0.175f }, .width = 0.52f, .tailAt = Point { 0.5f, 0.3125f } });   // over the window left of his head, not on his eye; wider: «ДОСТО-ЕВС-КОГО» was read by syllables (reader w78 p86)
    co_await papik(Say { .text = "откуда ты знаешь?", .at = Point { 0.2f, 0.825f }, .join = true, .width = 0.4f, .tailAt = Point { 0.225f, 0.1625f } });
    // her face changes after his question: the smirk is gone, and the first line of her answer is here, not in the big frame
    panel({ .rect = { 0, 0, 0.5f, 0.4f }, .bg = img::second_week::dosto_blank, .focus = { 0.5f, 0.45f } });
    co_await kuni(Say { .text = "в дневнике у меня нет записи.", .at = Point { 0.3f, 0.775f }, .width = 0.5f, .tailAt = Point { 0.5375f, 0.5625f } });

    // the rest of her answer, one line at a time, far apart: the gaps are the pauses; she is at the left, the chain runs right to left and down
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::second_week::dosto_shelf, .focus = { 0.5f, 0.5f } });
    co_await kuni(Say { .text = "не знаю.", .at = Point { 0.72f, 0.12f }, .width = 0.14f, .tailAt = Point { 0.7125f, 0.275f } });
    co_await kuni(Say { .text = "просто...", .at = Point { 0.45f, 0.25f }, .join = true, .width = 0.16f, .tailAt = Point { 0.72f, 0.12f } });
    co_await kuni(Say { .text = "откуда-то знаю этот факт", .at = Point { 0.22f, 0.82f }, .join = true, .width = 0.3f, .tailAt = Point { 0.45f, 0.25f } });
}

}   // namespace story

KN_SANDBOX(ch5_dostoevsky) {
    story::Ledger L;
    co_await story::ch5Dostoevsky(L);
}
