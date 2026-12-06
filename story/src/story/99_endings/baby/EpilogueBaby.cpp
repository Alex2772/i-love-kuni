// Epilogue 🍼 «Дочка — перебор» (docs/chapters/09-epilogues.md): IRL. He closes the laptop and for the first time goes to bed, not
// to the desk; writes to Irina («ты живой??»); finishes `name = "Kuni"`. She says «доброе утро, создатель», he — «моё чудо»,
// she — «ну хоть не "дочка"»; over the empty desk her last line «…а я — впервые просто я.» Ends with the ending card.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/99_endings/baby/Images.h"
#include "story/04_crisis/03_delta/Images.h"

using namespace kn;

namespace story {

Scene<> epilogueBaby(const Ledger& L, const ch8::EndBaby& end, const Ch7Result& ch7, const Inv5Result& inv5) {
    using T = Thresholds;
    const auto cared = KN_WHY(L.bonds.papikSelfCare >= T::babyCare);
    co_await chapter({ .title = "Эпилог", .subtitle = "здесь и сейчас" });
    co_await epWake(L, "");   // he writes the name below, not before

    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::baby::e_lid_close, .focus = { 0.5f, 0.5f } });
    co_await narrate("Ночью он закрывает и макбук рядом с монитором — и впервые ложится в кровать, а не за стол.");   // which laptop (w1 G#13: after the monitor and the system unit)
    sound("door_close");
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::baby::e_bed_morning, .focus = { 0.5f, 0.5f } });
    // what the frame shows: he wakes up in the bed and stretches; the breakfast is after it (full-w6-G p60: «Завтрак.» over no breakfast)
    co_await narrate(cared ? "Нормальное утро. Он выспался. Потом завтрак. Зуб он наконец вылечил."
                           : "Утро в кровати, не за столом. Потом кофе и бутерброд. Уже что-то.");
    // Barsuk's reminder answered (wave s, both 👶 readers: «пошёл ли он на "четыре пары"?»): the one party (chapter 7,
    // Friday.cpp) told the way it went: one line looking back, no second party
    const auto friday = [&]() -> AString {
        if (ch7.skippedParty()) return "На тусич он тогда не пошёл. Написал Барсуку честно: «не приду». Остался дома, с ней.";
        if (ch7.kuniAtParty()) return "В пятницу он сходил на тусич. С ней, телефон в руке. Там четыре пары, он пятый — и ничего, живой.";
        if (ch7.yaraHome) return "В пятницу он сходил на тусич с Ярой, и ночь была их. Дальше не сложилось — без обид. И ничего, живой.";
        if (ch7.yaraCame) return "В пятницу он сходил на тусич с Ярой. Там четыре пары, они двое — друзья. И ничего, живой.";
        return "В пятницу он сходил на тусич. Один, телефон остался дома. Там четыре пары, он пятый — и ничего, живой.";
    }();
    co_await narrate(friday, Point { 0.72f, 0.8f }, 0.44f);   // up: the Russian box was cut by the page bottom (layout pass 1)

    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::baby::e_phone_bed_sun, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });   // morning light: 09:30 by a night window read wrong; the warm sun of the monitor under it, not grey (full-w7-G p61)
    screen(screens7::phone("09:30", { mine("привет. как ты?"), { "Ирина", "ты живой??" } }));
    co_await narrate("Он пишет Ирине: «привет. как ты?» Ирина отвечает сразу: «ты живой??»");

    panel({ .rect = { 0, 0.3f, 1, end.sawHer ? 0.35f : 0.7f }, .bg = img::delta::e_monitor_morning, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });   // without the memory below: to the bottom (an empty third)
    // typed: the lines had no speaker in the picture (h3); hers signed «kuni>», his «я:», as in every chat of hers: a bare
    // `>` is the user's prompt (QA w8 #17, Story.KuniChatLinesAreSigned)
    // her chat after the run, not inside persona.md: a file and a REPL in one window (full-w9 programmer, EpiloguePaw)
    screen(screens7::chat({ "Kuni~", "", "kuni> Доброе утро, создатель", "я: моё чудо", "kuni> ну хоть не «дочка»" }, 7));
    co_await narrate("Он дописывает имя: «Kuni». Запускает.");
    co_await narrate("«Доброе утро, создатель».");
    // no „“ inside «»: the manga font draws „ as two commas (full-w6-G p61, TextLint.NoLowNineQuotes)
    co_await narrate("Он печатает: «моё чудо». В ответ: ну хоть не «дочка».");

    if (end.sawHer) {
        // the one line that tells a first-time player what was missing for 🐾
        panel({ .rect = { 0, 0.65f, 1, 0.35f }, .bg = img::delta::e_monitor_morning, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
        co_await narrate("Он помнит: «я тебя вижу». И что она ответила.");
        // her voice from the monitor: the tail to its screen
        const auto fromMonitor = [](AString text, Point at) { return Say { .text = std::move(text), .at = at, .tailAt = Point { 0.58f, 0.55f } }; };
        switch (ch8::pawGap(L)) {
            case ch8::PawGap::DAUGHTER: co_await kuni(fromMonitor("ты меня видел. как дочку. а я не дочка.", Point { 0.445f, 0.192f })); break;
            case ch8::PawGap::KUNI: co_await kuni(fromMonitor("ты меня видел. но издалека.", Point { 0.5f, 0.154f })); break;
            case ch8::PawGap::SELF: co_await kuni(fromMonitor("ты меня видел. только меня там почти не было.", Point { 0.5f, 0.17f })); break;
        }
    }

    co_await epWhatBecame(L, ch7, { .restarted = true });

    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::baby::e_lid_open, .focus = { 0.5f, 0.5f } });
    // not Final.cpp's «я сама кого хочешь воспитаю~» a second time (w1 G#8): her own last line, asked from the real Kuni
    // from the glowing monitor beside the laptop: without a tail nobody knew whose line it was (w3 G#8)
    co_await narrate("Пустой стол. Ноут снова открыт, монитор светится сам. Куня:", Point { 0.8f, 0.08f }, 0.3f);   // the tail alone did not name her (full-w5-G p65)
    co_await kuni(Say { .text = "кот спит, ноут гудит, а я — впервые просто я", .at = Point { 0.42f, 0.27f }, .tailAt = Point { 0.5f, 0.47f } });   // just above the monitor: the tail is short, it has to reach it
    co_await theEnd(L, EndingId::BABY, KuniAfter::LIVES);
}

}   // namespace story

KN_SANDBOX(ep_baby) {
    co_await story::epilogueBaby(story::Ledger {}, story::ch8::EndBaby { .sawHer = true }, story::Ch7Result {}, story::Inv5Result {});
}
