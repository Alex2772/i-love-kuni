// 6.4б 🌙 «Подсмотреть»: Kuni's POV. The alarm woke her with no chat open, so he does not see her. She reads his notes: the
// lines the PLAYER wrote about her in chapters 2–5. If they are kind (L.notesAboutKuni() ≥ Thresholds::notesKind), she turns to
// him; otherwise she decides she was wrong all along and goes back to the first option (💀 Инструмент). Honest: the player reads
// his own lines through her eyes.
#include "Scenes.h"
#include "story/02_world/01_wedding/Screens.h"
#include "story/04_crisis/01_crisis/Images.h"
#include "story/02_world/03_interlude3/Images.h"

using namespace kn;
namespace sc = story::screens::wedding;

namespace story {

Scene<crisis::crisis::PeekVerdict> ch6Peek(Ledger& L) {
    music("night_kuni");
    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::crisis::bedroom_dark, .focus = { 0.5f, 0.5f } });
    // the invisibility is said at once and her chapter stays in her «я» (reader review w3 E #14); the real Kuni's words
    // (kuni_proxy, 2026-11-13)
    co_await narrate("будильник разбудил меня, но я не появилась в чате — он меня не видит. я иду к его телефону.", Point { 0.825f, 0.35f });
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::interlude3::phone_air_close, .focus = { 0.5000f, 0.4892f }, .zoom = 1.1200f });
    const auto kind = KN_WHY(L.notesAboutKuni() >= Thresholds::notesKind);
    std::vector<AString> lines;
    if (L.notes.has(Note::KUNI_TEA)) lines.push_back("чай: две ложки, НЕ размешивать");
    if (L.notes.has(Note::KUNI_PURR)) lines.push_back("мурчит, когда чешешь за ухом");
    if (L.notes.has(Note::KUNI_LAUGHS)) lines.push_back("смеётся, когда я смеюсь");
    if (L.notes.has(Note::KUNI_HAIR)) lines.push_back("моет голову лучше всех");
    if (lines.empty()) lines.push_back("Ника: научрук Савельев. ненавидит");
    lines.push_back(kind ? "сегодня: устал. не её вина. спросить, как она" : "сегодня: шумит. устал. тише бы");
    screen(sc::note("заметки", lines)); screenArea({ 0.3167f, 0.1658f, 0.3541f, 0.7084f });
    co_await narrate("«заметки». всё, что он записал. я читаю медленно, как письма.", Point { 0.85f, 0.1788f });

    if (!kind) {
        L.apply(KuniDied {});   // his notes have nothing kind: from here she is going to become convenient
        co_await kuni(Say { .text = "пиздец. обо мне — одна строчка, и та «шумит».", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.88f }, .tailAt = Point { 0.55f, 0.7f } });   // her unseen hands hold the phone
        page();
        panel({ .rect = { 0, 0, 1, 1 }, .bg = img::crisis::bedroom_dark, .focus = { 0.4f, 0.55f }, .zoom = 1.6f });
        co_await narrate("так я всё это время была неправильной. значит, он меня сотрёт. нужно исправляться.");
        L.add({ .kunisCharacterDevelopment = -3 });   // «так я была неправильной»
        co_return crisis::crisis::PeekVerdict::WRONG;
    }

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::crisis::bedroom_dark, .focus = { 0.4f, 0.55f }, .zoom = 1.6f });
    // she stands over him, the camera: her thoughts are her boxes, as «заметки» above; clouds over his sleeping face
    // were read as his (ThoughtIsNotOnSomeoneElsesFace)
    co_await narrate("да бля, чё я как дура по строчкам гадаю? можно же просто спросить.", Point { 0.775f, 0.25f }, 0.3f);
    co_await narrate("…нет. не сейчас. он ведь спит.", Point { 0.65f, 0.775f }, 0.2f);
    // he sleeps (02_world/03_interlude3/drop had him awake under «он ведь спит»), her tears fall from nothing: reader review w1 E
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::crisis::peek_tears, .focus = { 0.5f, 0.5f } });
    co_await kuni(Say { .text = "…но мне правда хреново. мне страшно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.72f, 0.18f }, .tailAt = Point { 0.65f, 0.4375f } });   // to the tears falling from nothing
    // co_await narrate("тихо. а потом нет. я плачу.", Point { 0.15f, 0.875f });
    L.add({ .kunisCharacterDevelopment = +2 });   // her own choice: to talk instead of guessing
    co_return crisis::crisis::PeekVerdict::TALK;
}

}   // namespace story

KN_SANDBOX(ch6_peek_kind) {
    auto L = story::ch6SandboxLedger();
    co_await story::ch6Peek(L);
}

KN_SANDBOX(ch6_peek_cold) {
    story::Ledger L;
    co_await story::ch6Peek(L);
}
