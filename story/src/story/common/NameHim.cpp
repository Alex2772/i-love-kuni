// Interludes: Kuni writes ■■■■ into his notes at night. 13 times — the 🚫 «БАН» pseudo-ending.
// Closes the «БАН» hole of docs/chapters/README.md (docs/STORY_ARCH.md, «Дыры»).
#include "Scenes.h"
#include "story/Achievements.h"
#include "story/05_beforeparty/01_invitation/Scenes.h"
#include "story/02_world/03_interlude3/Images.h"

using namespace kn;

namespace story {

namespace {

/// A new note in his notes, the name she has typed into it so far, one per line.
Screen notes(int written) {
    std::vector<AString> lines = { "# новая заметка", "" };
    lines.insert(lines.end(), written, "■■■■");
    return { .kind = ScreenKind::EDITOR, .title = "заметки", .lines = std::move(lines), .rows = 9 };
}

}   // namespace

// What she writes is on the screen of his floating phone, in his dark bedroom: she is still invisible, the name piles up
// line by line, the frame changes every page (reader wave w6-C: a dressed Kuni in a bright corridor and a blank phone,
// the same frame twice, and nobody saw what she wrote).
Scene<> nameInHisNotes(Ledger& L) {
    screen(notes(0));   // the new note is open before she writes: a blank white phone said nothing (reader wave w7-C)
    // low on the dark wall left of the phone: auto-placed at the top it covered the «з» of «заметки» (reader review w10 c)
    co_await kuni(Say { .text = "…а если написать ему в заметки. одно слово.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.8f }, .width = 0.27f, .tailAt = Point { -0.05f, 0.92f } });   // wider: a narrow column of «НАПИ-САТЬ / ЗА-МЕТКИ» (w20 c reader)   // invisible: the trail leaves the frame
    for (int written = 1;; ++written) {
        auto n = co_await choose<NameHim>(L, {
            { .text = "«■■■■»", .pick = NameWrite {} },
            { .text = "(закрыть заметки)", .pick = NameLeave {} },
        });
        if (std::holds_alternative<NameLeave>(n)) co_return;
        if (L.name.count >= Thresholds::banNameCount) {
            L.name.count = Thresholds::banNameCount - 1;   // the counter drops back to 12 (docs/chapters/09-epilogues.md)
            achievement(achievements::THIRTEENTH_ITEM);
            co_await pseudoBan(L);
            co_return;
        }
        page();   // one beat per page: a long run of «хи. ещё?» must not pile boxes on a single panel
        const bool close = written % 2 == 1;
        panel({ .rect = { 0, 0, 1, 1 }, .bg = img::interlude3::phone_air, .focus = { 0.5f, close ? 0.4f : 0.5f }, .zoom = close ? 1.8f : 1.0f });
        screen(notes(written));
        co_await kuni(Say { .text = L.name.count >= Thresholds::banNameCount - 1 ? "…ещё одно. и всё. наверное." : "хи. ещё?",
                            .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.88f }, .tailAt = Point { 1.05f, 0.88f } });   // invisible: the trail leaves the frame
    }
}

}   // namespace story

/// 🚫 «БАН» is reachable: twelve uses so far, one more in his notes.
KN_SANDBOX(end_ban) {
    story::Ledger L;
    L.name.count = story::Thresholds::banNameCount - 1;
    kn::page();
    kn::panel({ .rect = { 0, 0, 1, 1 }, .bg = story::img::interlude3::phone_air, .focus = { 0.5f, 0.5f } });
    co_await story::nameInHisNotes(L);
    co_await kn::ending({ .title = "Заметки закрыты" });
}
// Kuni was here 😸
