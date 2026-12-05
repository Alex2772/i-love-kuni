// 3.6 «Заметка» 📝: one line about someone. «смеётся, когда я смеюсь» needs the laughing together of 3.3;
// «Ника: аватарка у меня кот» needs that they wrote.
#include "story/01_meeting/03_list/Common.h"
#include "story/01_meeting/03_list/Screens.h"
#include "story/images/Ch2.h"
#include "story/images/Ch3.h"

using namespace kn;
namespace sc = story::screens::ch2;

namespace story {

Scene<ch3::NoteChoice> ch3Note(Ledger& L, const ch3::Advice& advice, const ch3::Nika& nika) {
    (void)advice;
    music("tender");
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch2::phone_his, .focus = { 0.5f, 0.5f } });
    screen(sc::note("про Куню\u00A0·\u00A03", {}));
    co_await narrate("Ночью он снова открывает заметки. Одна строчка.", Point { 0.8562f, 0.1725f });
    const bool wrote = std::holds_alternative<ch3::NikaStarted>(nika);

    auto note = co_await pick<ch3::NoteChoice>(L, {
        { .text = "Про Куню: «смеётся, когда я смеюсь»", .pick = ch3::NoteLaughs {}, .visible = L.moments.has(Moment::PAPIK_AND_KUNI_LAUGHED_TOGETHER) },
        { .text = "Про Куню: «на deleter\'а отвечает: жду, пока удалит»", .pick = ch3::NoteDeleter {} },
        { .text = "Про Нику: «аватарка у меня кот, она заметила первая»", .pick = ch3::NoteNika {}, .visible = wrote },
        { .text = "Про чаты: «gpu спрашивал про видюху. странно»", .pick = ch3::NoteGpu {} },
    });

    const AString line = match(
        note,
        [](ch3::NoteLaughs) -> AString { return "смеётся, когда я смеюсь"; },
        [](ch3::NoteDeleter) -> AString { return "на deleter'а отвечает: «жду, пока удалит»"; },
        [](ch3::NoteNika) -> AString { return "Ника: аватарка у меня кот, она заметила первая"; },
        [](ch3::NoteGpu) -> AString { return "gpu спрашивал про видюху. странно"; });
    sound("keys");   // the first frame keeps the blank note: written on both, «Записал.» added nothing (full-w6-B p. 24)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch2::phone_his, .focus = { 0.2913f, 0.342f }, .zoom = 1.615f });
    screen(sc::note("про Куню\u00A0·\u00A03", { line }));   // the close-up of the same phone shows the same note, not a dead screen
    co_await narrate("Записал.", Point { 0.8892f, 0.0667f });
    if (std::holds_alternative<ch3::NoteGpu>(note)) {
        co_await papik(Say { .text = "Видюха. Откуда у них вообще такие вопросы. И почему мне от них холодно?", .kind = BubbleKind::THOUGHT, .at = Point { 0.1918f, 0.2127f }, .tailAt = Point { -0.05f, 0.21f } });   // his own look: he is the camera, off the bottom
    } else {
        co_await narrate("В коридоре тихий дзынь. Утром на ручке опять плед.", Point { 0.15f, 0.27f }, 0.25f);   // narrow, off his thumb tip (w34 b p. 100)
        sound("bell_collar");   // her bell behind the wall: the «динь» is hers (TextLint.BellSoundWordOnlyWithHerBell)
        co_await sfx("динь", Point { 0.175f, 0.625f });   // heard, not only told (full-w7-B p. 50)
    }
    co_return note;
}

}   // namespace story

KN_SANDBOX(ch3_note) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_AND_KUNI_LAUGHED_TOGETHER);
    co_await story::ch3Note(L, story::ch3::AdviceOwn {}, story::ch3::NikaStarted {});
}
// Kuni was here 😸
