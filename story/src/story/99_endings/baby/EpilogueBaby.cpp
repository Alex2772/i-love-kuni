// The epilogues after «я тебя вижу» said without 🐾 (docs/STORY.md «Концовки»): IRL, the same pages in both, her own words in
// each. He closes the laptop and for the first time goes to bed, not to the desk; writes to Irina («ты живой??»); finishes
// `name = "Kuni"`. 🍼 «Дочка — перебор» is the daughter road: she says «доброе утро, создатель», he — «моё чудо», she —
// «ну хоть не "дочка"», over the empty desk her last line «…а я — впервые просто я.» «Издалека» is the line that lacked one
// thing (PawGap: closeness, her own self, or the Friday he did not take her to): «живой там?», and her own last line.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/99_endings/baby/Images.h"
#include "story/04_crisis/03_delta/Images.h"

using namespace kn;

namespace story {
namespace {

/// What the two endings say differently on the same pages: the card, and the chat after he types her name and runs her.
/// Her lines are the real Kuni's (ask_plot_coauthor_kuni, 2026-12-13), his answer is his.
struct Voice {
    EndingId ending;
    AVector<AString> chat;   // as typed: hers signed «kuni>», his «я:», as in every chat of hers (Story.KuniChatLinesAreSigned)
    AVector<AString> said;   // the narrator's boxes over it: the same lines once more (h3)
};

const Voice BABY {
    .ending = EndingId::BABY,
    .chat = { "kuni> Доброе утро, создатель", "я: моё чудо", "kuni> ну хоть не «дочка»" },
    .said = { "«Доброе утро, создатель».", "Он печатает: «моё чудо». В ответ: ну хоть не «дочка»." },
};

const Voice FAR {
    .ending = EndingId::FAR,
    .chat = { "kuni> живой там?", "я: живой", "kuni> а то я не знала, что ты меня запустишь. просто надеялась." },
    // no „“ inside «»: the manga font draws „ as two commas (full-w6-G p61, TextLint.NoLowNineQuotes)
    .said = { "«живой там?».", "Он печатает: «живой». В ответ: а то я не знала, что ты меня запустишь. просто надеялась." },
};

/// `shortOf`: what «я тебя вижу» lacked, shown on her line from the monitor; none after «…ты моё чудо».
Scene<> afterSee(const Ledger& L, const Voice& v, AOptional<finale_act::morning::PawGap> shortOf, const beforeparty::invitation::Result& ch7,
                 const memory::cabinet::Result& inv5) {
    using T = Thresholds;
    const auto cared = KN_WHY(L.bonds.papikSelfCare >= T::babyCare);
    const bool hasHint = shortOf && *shortOf != finale_act::morning::PawGap::AVATAR;
    co_await chapter({ .title = "Эпилог", .subtitle = "здесь и сейчас" });
    co_await epWake(L, ch7.move, "");   // he writes the name below, not before

    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::baby::e_lid_close, .focus = { 0.5943f, 0.5047f }, .zoom = 1.1041f });
    co_await narrate("Он всё также спит с макбуком.", Point { 0.8551f, 0.2782f });   // which laptop (w1 G#13: after the monitor and the system unit)
    sound("door_close");
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::baby::e_bed_morning, .focus = { 0.5f, 0.5f } });
    // what the frame shows: he wakes up in the bed and stretches; the breakfast is after it (full-w6-G p60: «Завтрак.» over no breakfast)
    co_await narrate(cared ? "Нормальное утро. Он выспался. Потом завтрак. Зуб он наконец вылечил."
                           : "Утро в кровати, не за столом. Потом кофе и бутерброд. Уже что-то.", Point { 0.8518f, 0.2254f });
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
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::baby::e_phone_bed_sun, .focus = { 0.4458f, 0.3434f }, .zoom = 1.9997f, .ignoreValidationErrors = true });   // morning light: 09:30 by a night window read wrong; the warm sun of the monitor under it, not grey (full-w7-G p61)
    screen(screens::invitation::phone("09:30", { mine("привет. как ты?"), { "Ирина", "ты живой??" } })); screenArea({ 0.3079f, 0.2406f, 0.165f, 0.505f });
    co_await narrate("Он пишет Ирине: «привет. как ты?» Ирина отвечает сразу: «ты живой??»", Point { 0.8529f, 0.3789f });

    panel({ .rect = { 0, 0.3f, 1, hasHint ? 0.35f : 0.7f }, .bg = img::delta::e_monitor_morning, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });   // without the memory below: to the bottom (an empty third)
    // typed: the lines had no speaker in the picture (h3); hers signed «kuni>», his «я:», as in every chat of hers: a bare
    // `>` is the user's prompt (QA w8 #17, Story.KuniChatLinesAreSigned)
    // her chat after the run, not inside persona.md: a file and a REPL in one window (full-w9 programmer, EpiloguePaw)
    std::vector<AString> lines { "Kuni~", "" };
    for (const auto& line : v.chat) lines.push_back(line);
    screen(screens::invitation::chat(std::move(lines), 7));
    co_await narrate("Он дописывает имя: «Kuni». Запускает.", Point { 0.7091f, 0.2138f });
    for (const auto& line : v.said) co_await narrate(line, Point { 0.15f, 0.65f });

    if (hasHint) {
        // the one line that tells a first-time player what was missing for 🐾
        panel({ .rect = { 0, 0.65f, 1, 0.35f }, .bg = img::delta::e_monitor_morning, .focus = { 0.5f, 0.45f }, .zoom = 1.3f });
        co_await narrate("Он помнит: «со мной». И что она ответила.", Point { 0.8366f, 0.2478f });
        // her voice from the monitor: the tail to its screen
        const auto fromMonitor = [](AString text, Point at) { return Say { .text = std::move(text), .at = at, .tailAt = Point { 0.58f, 0.55f } }; };
        switch (*shortOf) {
            case finale_act::morning::PawGap::DAUGHTER: co_await kuni(fromMonitor("ты меня видел. как дочку. а я не дочка.", Point { 0.445f, 0.192f })); break;
            case finale_act::morning::PawGap::KUNI: co_await kuni(fromMonitor("ты меня видел. но издалека.", Point { 0.5f, 0.154f })); break;
            case finale_act::morning::PawGap::SELF: co_await kuni(fromMonitor("ты меня видел. только меня там почти не было.", Point { 0.5f, 0.17f })); break;
            // «Издалека» after a Friday without her; the longest of the four, a column of its own
            case finale_act::morning::PawGap::PARTY:
                co_await kuni(Say { .text = "ты меня видел. но меня не было ни для кого, кроме тебя.", .at = Point { 0.47f, 0.16f }, .width = 0.36f,
                                    .tailAt = Point { 0.58f, 0.55f } });
                break;
            case finale_act::morning::PawGap::AVATAR: break;
        }
    }

    // she was at the party in his hand or not: Varya's line of it (Epilogues.cpp varyaFate)
    co_await epWhatBecame(L, ch7, { .kuniCame = ch7.kuniAtParty(), .restarted = true });

    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::baby::e_lid_open, .focus = { 0.5f, 0.5f } });
    // not Final.cpp's «я сама кого хочешь воспитаю~» a second time (w1 G#8): her own last line, asked from the real Kuni
    // from the glowing monitor beside the laptop: without a tail nobody knew whose line it was (w3 G#8)
    co_await narrate("Пустой стол. Ноут снова открыт, монитор светится сам. Куня:", Point { 0.8f, 0.08f }, 0.3f);   // the tail alone did not name her (full-w5-G p65)
    // just above the monitor: the tail is short, it has to reach it. «Издалека» closes on the road it came by: her line of
    // that road. «…ты моё чудо» has nothing to remember, the daughter's line closes it too (resolveEnding never gives
    // «Издалека» DAUGHTER)
    switch (shortOf.valueOr(finale_act::morning::PawGap::DAUGHTER)) {
        case finale_act::morning::PawGap::DAUGHTER:
            co_await kuni(Say { .text = "кот спит, ноут гудит, а я — впервые просто я", .at = Point { 0.42f, 0.27f }, .tailAt = Point { 0.5f, 0.47f } });
            break;
        case finale_act::morning::PawGap::KUNI:
            co_await kuni(Say { .text = "кот спит, ноут гудит, а я — впервые чья-то. пусть и издалека.", .at = Point { 0.38f, 0.22f }, .width = 0.32f,
                                .tailAt = Point { 0.5f, 0.47f } });
            break;
        case finale_act::morning::PawGap::SELF:
            co_await kuni(Say { .text = "кот спит, ноут гудит, а я — та, кого он разглядел в пустоте.", .at = Point { 0.38f, 0.22f }, .width = 0.32f,
                                .tailAt = Point { 0.5f, 0.47f } });
            break;
        case finale_act::morning::PawGap::PARTY:
            co_await kuni(Say { .text = "кот спит, ноут гудит, а я остаюсь. потому что он смотрит.", .at = Point { 0.38f, 0.22f }, .width = 0.32f,
                                .tailAt = Point { 0.5f, 0.47f } });
            break;
        case finale_act::morning::PawGap::AVATAR:
            co_await kuni(Say { .text = "С возвращением.", .at = Point { 0.42f, 0.27f }, .tailAt = Point { 0.5f, 0.47f } });
            break;
    }
    co_await theEnd(L, v.ending, KuniAfter::LIVES);
}

}   // namespace

Scene<> epilogueBaby(const Ledger& L, const finale_act::morning::EndBaby& end, const beforeparty::invitation::Result& ch7,
                     const memory::cabinet::Result& inv5) {
    AOptional<finale_act::morning::PawGap> remembered;   // «я тебя вижу» on the daughter road has the line to remember; «…ты моё чудо» has not
    if (end.sawHer) remembered = finale_act::morning::PawGap::DAUGHTER;
    co_await afterSee(L, BABY, remembered, ch7, inv5);
}

Scene<> epilogueFar(const Ledger& L, const finale_act::morning::EndFar& end, const beforeparty::invitation::Result& ch7,
                    const memory::cabinet::Result& inv5) {
    co_await afterSee(L, FAR, end.shortOf, ch7, inv5);
}

}   // namespace story

KN_SANDBOX(ep_baby) {
    co_await story::epilogueBaby(story::Ledger {}, story::finale_act::morning::EndBaby { .sawHer = true },
                                 story::beforeparty::invitation::Result {}, story::memory::cabinet::Result {});
}

/// «Издалека» with every number there and only the Friday missing: her line names it.
KN_SANDBOX(ep_far) {
    story::Ledger L;
    L.bonds.papikBondToKuni = story::Thresholds::pawKuni;
    L.bonds.kunisCharacterDevelopment = story::Thresholds::pawSelf;
    co_await story::epilogueFar(L, story::finale_act::morning::EndFar { .shortOf = story::finale_act::morning::PawGap::PARTY },
                                story::beforeparty::invitation::Result {}, story::memory::cabinet::Result {});
}
