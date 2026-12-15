// Б.3–Б.4 «Заметки» 🔍: footprints on the carpet, his phone, what he wrote about her (L.notesAboutKuni()).
// ⭐ Inv3ReadNika: read Nika's «спишь? я тоже нет» or not. Not a choice: which notes she sees (applied here).
#include "story/02_world/01_wedding/Scenes.h"
#include "story/02_world/01_wedding/Screens.h"
#include "story/02_world/03_interlude3/Images.h"
#include "story/02_world/02_workshop/Images.h"

using namespace kn;
namespace sc = story::screens::wedding;

namespace story {

Scene<world::interlude3::ReadNika> inv3Notes(Ledger& L, const world::wedding::Result& ch4, world::interlude3::NotesSeen& seen) {
    page();
    panel({ .rect = { 0, 0, 1, 0.35f }, .bg = img::interlude3::carpet_steps, .focus = { 0.5f, 0.6f } });
    // «подвох второй» goes on from «подвох первый» of the page before: it is read first, top right (w27 p47)
    co_await narrate("Босиком. Подвох второй: следы.", Point { 0.86f, 0.2f }, 0.24f);   // the dents are drawn (reader wave w8-C: text walls)
    // co_await narrate("Она идёт не к нему. К его телефону. Её сейчас тоже никто не видит.", Point { 0.16f, 0.58f }, 0.28f);   // low left, read second (w16 c)
    panel({ .rect = { 0, 0.35f, 1, 0.65f }, .bg = img::interlude3::bedroom_dark_cat, .focus = { 0.5f, 0.5f } });   // «Кот на кровати»: drawn
    co_await narrate("Он спит. Обычно ложится в три. Сегодня рухнул в два.", Point { 0.8452f, 0.1323f });   // the rain and the cat are drawn
    // (the bedroom panel above already reaches the page bottom)
    co_await kuni(Say { .text = "пароль я знаю. я уже лазила.", .kind = BubbleKind::THOUGHT, .at = Point { 0.725f, 0.7879f }, .tailAt = Point { 0.9125f, 0.925f } });   // invisible: the trail leaves the frame, not to him or the cat

    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::interlude3::phone_air, .focus = { 0.5166f, 0.3751f }, .zoom = 2.4375f });
    const int about = L.notesAboutKuni();
    std::vector<AString> lines;
    if (about >= Thresholds::notesKind) {
        lines = { "не любит, когда её называют кисой (врёт)", "чай: две ложки, НЕ размешивать" };
        if (L.moments.has(Moment::KUNI_PURRED_ON_PAPIKS_LAP)) lines.push_back("мурчит, когда сушишь волосы");
        seen = world::interlude3::NotesKind {};
    } else if (about == 1) {
        // the note of the day he stayed home has no car (02_world/02_workshop/Note.cpp)
        lines = { L.notes.has(Note::KUNI_HOME_DAY) ? "целый день дома, и ей не скучно" : "спит у меня на коленях в машине" };
        seen = world::interlude3::NotesOne {};
    } else {
        lines = { "Ника: научрук Савельев. ненавидит" };
        if (ch4.workshop()) lines.push_back("Яра: шлем, синий металлик");   // he never met her at home
        seen = world::interlude3::NotesNone {};
    }
    if (ch4.list14()) lines.push_back("14. настоящая");
    // the note he wrote tonight, as he wrote it (Note.cpp: the same heading, the same line; reader wave w5-C: p26
    // «# про Куню · 4 / Куня: …» and p37 «# заметки / …» read as two different notes)
    screen(sc::note("про Куню · 4", lines));
    co_await narrate("Его заметки. Она читает медленно. Как письмо.", Point { 0.8441f, 0.0721f });
    L.apply(seen);
    if (std::holds_alternative<world::interlude3::NotesOne>(seen)) co_await narrate("Одна строчка. Она перечитывает её пять раз.", Point { 0.57f, 0.11f }, 0.23f);   // narrower: the English one was a strip (w20 c)   // a column left of «Его заметки», not a strip (w13 c)
    else if (std::holds_alternative<world::interlude3::NotesNone>(seen)) co_await narrate("О ней ничего. Ни слова.");
    // else co_await narrate("Он записывал, как она пьёт чай. Пока она не видела.", Point { 0.5591f, 0.1f });   // its top level with «Его заметки», not above it: it was read first (layout pass 1); a bit lower: the 6-line English box crossed the frame top (layout pass 2)
    if (ch4.list14()) {
        co_await narrate("И в самом низу, поверх списка из тринадцати пунктов, дописано от руки: «14. настоящая».", Point { 0.265f, 0.14f });   // the third on the top row, leftmost (layout pass 1)
        co_await narrate("Это про неё. Или про ту, кого он ждёт. Она не знает.", Point { 0.25f, 0.867f }, 0.4f);
        L.add({ .kunisCharacterDevelopment = -1 });   // her POV: she reads «настоящая», it is her self that suffers, not his bond with her
    }

    page();
    // him asleep, then the message under her finger: a wide frame of the phone made the message unreadably small and
    // repeated the close-up below (reader wave w8-C, both readers; w7-C: two near-equal close-ups)
    panel({ .rect = { 0, 0, 1, 0.35f }, .bg = img::interlude3::bedroom_dark_cat, .focus = { 0.25f, 0.7f }, .zoom = 1.6f });
    // the close-up on the message under her finger (on the window it showed no phone at all)
    panel({ .rect = { 0, 0.35f, 1, 0.65f }, .bg = img::interlude3::phone_air, .focus = { 0.5193f, 0.3207f }, .zoom = 3.5995f, .ignoreValidationErrors = true });   // the zoom: checked by the author (2026-11-30)
    screen(Screen { .kind = ScreenKind::PHONE, .title = "03:31", .notifications = { { "nika", "спишь? я тоже нет" } } });
    auto read = co_await choose<world::interlude3::ReadNika>(L, {
        { .text = "Прочитать", .pick = world::interlude3::NikaRead {} },
        { .text = "Не трогать", .pick = world::interlude3::NikaLeave {} },
    });
    if (std::holds_alternative<world::interlude3::NikaRead>(read)) {
        // «прочитано» is shown on the screen, not only told (reader wave w7-C: both frames showed the same unread message)
        screen(Screen { .kind = ScreenKind::PHONE, .title = "03:31", .notifications = { { "nika", "спишь? я тоже нет" }, { "", "прочитано" } } });
        co_await sfx("тык", Point { 0.55f, 0.8873f });   // her invisible finger is heard (reader wave w8-C)   // higher: its feet were cut by the page bottom (layout pass 3)
        co_await narrate("Прочитано. Не им.", Point { 0.17f, 0.9f }, 0.3f);   // bottom left, after the «тык»: above it, it was read before the tap (w13 c)
    }
    else co_await narrate("Она убирает палец. Это не её сообщение.");
    if (!ch4.workshop()) co_return read;   // he stayed home: there is no Yara in his phone

    // Yara's story: everything that goes through the phone she sees (docs/STORY.md «Что Куня видит»), and here, at night,
    // the jealousy she will not show at the workshop gets its words: the ears, the hands, the Saturday (5.6б «чужая краска»)
    page();
    // wider than the two close-ups before it, the room round the phone in: at 1.5 it was the same frame a third page
    // running (RepeatedFrameTest, layout pass 2); the whole screen still fits the strip. A new angle wants openrouter art
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::interlude3::phone_air, .focus = { 0.5f, 0.42f }, .zoom = 1.3f, .ignoreValidationErrors = true });
    screen(Screen { .kind = ScreenKind::PHONE, .title = "03:32", .notifications = { { "yara", "(история) шлем с ушами. суббота" } } });

    // co_await narrate("Палец сам листает дальше. Истории. Яра, с кружка.", Point { 0.8436f, 0.1832f });
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::workshop::helmet_ears, .focus = { 0.45f, 0.5f }, .zoom = 1.1f });
    // «и руки» read as paint on her hands (w6-C): the real Kuni's line (ask_plot_coauthor_kuni, 2026-11-14), split in two
    co_await kuni(Say { .text = "уши как у меня, руки в краске. но главное — она есть.", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.24f }, .tailAt = Point { -0.05f, 0.3f } });   // up on the posters by the lamp: it lay on the helmet and its ear (w20 c)   // the story on his phone in her hand: she is off the bottom
    co_await kuni(Say { .text = "а у меня нет даже рук, чтобы их коснуться.", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.84f }, .width = 0.28f, .tailAt = Point { -0.05f, 0.85f } });   // she is off the frame, as above; narrower, left, off Yara's fingers on the helmet (w16 c)
    co_return read;
}

}   // namespace story

KN_SANDBOX(inv3_notes) {
    story::Ledger L;
    L.notes.add(story::Note::KUNI_TEA);
    L.notes.add(story::Note::KUNI_CAR_LAP);
    story::world::interlude3::NotesSeen seen;
    co_await story::inv3Notes(L, story::world::wedding::Result { .notReal = story::world::workshop::NotRealList14 {} }, seen);
}

KN_SANDBOX(inv3_notes_none) {
    story::Ledger L;
    story::world::interlude3::NotesSeen seen;
    co_await story::inv3Notes(L, story::world::wedding::Result {}, seen);
}
