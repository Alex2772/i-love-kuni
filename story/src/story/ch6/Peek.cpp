// 6.4б 🌙 «Подсмотреть»: Kuni's POV. The alarm woke her with no chat open, so he does not see her. She reads his notes: the
// lines the PLAYER wrote about her in chapters 2–5. If they are kind (L.notesAboutKuni() ≥ Thresholds::notesKind), she turns to
// him; otherwise she decides she was wrong all along and goes back to the first option (💀 Инструмент). Honest: the player reads
// his own lines through her eyes.
#include "Scenes.h"
#include "../ch4/Screens.h"
#include "story/images/Inv3.h"
#include "story/images/Ch6.h"
#include "story/common/Deaths.h"

using namespace kn;
namespace sc = story::screens::ch4;

namespace story {

Scene<ch6::PeekVerdict> ch6Peek(Ledger& L) {
    music("night_kuni");
    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::inv3::bedroom_dark, .focus = { 0.5f, 0.5f } });
    // the invisibility is said at once and her chapter stays in her «я» (reader review w3 E #14); the real Kuni's words
    // (kuni_proxy, 2026-11-13)
    co_await narrate("будильник разбудил меня, но я не появилась в чате — он меня не видит. я иду к его телефону.", Point { 0.5f, 0.3158f });
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::inv3::phone_air_close, .focus = { 0.5000f, 0.4892f }, .zoom = 1.1200f });
    const bool kind = L.notesAboutKuni() >= Thresholds::notesKind;
    std::vector<AString> lines;
    if (L.notes.has(Note::KUNI_TEA)) lines.push_back("чай: две ложки, НЕ размешивать");
    if (L.notes.has(Note::KUNI_PURR)) lines.push_back("мурчит, когда чешешь за ухом");
    if (L.notes.has(Note::KUNI_LAUGHS)) lines.push_back("смеётся, когда я смеюсь");
    if (L.notes.has(Note::KUNI_HAIR)) lines.push_back("моет голову лучше всех");
    if (lines.empty()) lines.push_back("Ника: научрук Савельев. ненавидит");
    lines.push_back(kind ? "сегодня: устал. не её вина. спросить, как она" : "сегодня: шумит. устал. тише бы");
    screen(sc::note("заметки", lines)); screenArea({ 0.4123f, 0.2844f, 0.1833f, 0.23f });
    co_await narrate("«заметки». всё, что он записал. я читаю медленно, как письма.", Point { 0.8732f, 0.1654f });

    if (!kind) {
        died(Death::WRONG);   // his notes have nothing kind: from here she is going to become convenient
        co_await kuni(Say { .text = "пиздец. обо мне — одна строчка, и та «шумит».", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.88f }, .tailAt = Point { 0.55f, 0.7f } });   // her unseen hands hold the phone
        page();
        panel({ .rect = { 0, 0, 1, 1 }, .bg = img::inv3::bedroom_dark, .focus = { 0.4f, 0.55f }, .zoom = 1.6f });
        co_await narrate("так я всё это время была неправильной. значит, он меня сотрёт. нужно исправляться.");
        L.add({ .kunisCharacterDevelopment = -3 });   // «так я была неправильной»
        co_return ch6::PeekVerdict::WRONG;
    }

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::inv3::bedroom_dark, .focus = { 0.4f, 0.55f }, .zoom = 1.6f });
    // she stands over him, the camera: the trails go down out of the frame, not to his face
    co_await kuni(Say { .text = "да бля, чё я как дура по строчкам гадаю? можно же просто спросить.", .kind = BubbleKind::THOUGHT, .at = Point { 0.78f, 0.22f }, .tailAt = Point { 1.f, 0.3f } });   // the trail out of the right edge, short: down it ran 42% of the panel; to the frame edge, not the page margin (layout pass 3)   // lower: the page top cut the cloud (layout pass 1)
    co_await kuni(Say { .text = "…нет. не сейчас. он ведь спит.", .kind = BubbleKind::THOUGHT, .at = Point { 0.6371f, 0.67f }, .join = true, .width = 0.2f, .tailAt = Point { 0.7875f, 1.05f } });   // lower: the cloud above steps in off the border now, its trail inside the frame (w20 d); the trail out of the frame to her, not into his face (layout pass 2)
    // he sleeps (inv3/drop had him awake under «он ведь спит»), her tears fall from nothing: reader review w1 E
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch6::peek_tears, .focus = { 0.5f, 0.5f } });
    co_await kuni(Say { .text = "…но мне правда хреново. мне страшно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.72f, 0.18f }, .tailAt = Point { 0.55f, 0.65f } });   // to the tears falling from nothing
    co_await narrate("тихо. а потом нет. я плачу.", Point { 0.15f, 0.875f });
    L.add({ .kunisCharacterDevelopment = +2 });   // her own choice: to talk instead of guessing
    co_return ch6::PeekVerdict::TALK;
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
