// Interlude III «жаль» + «Невидимка» (docs/chapters/04n-invisible.md, parts А and Б.1–Б.6, v3), POV Kuni.
// Scenes: Inv3Alarm, Inv3Potion, Inv3Notes, Inv3Centimetre, Inv3Shirt. Б.7 (the morning, the choker) is chapter 5.
#include "story/02_world/01_wedding/Scenes.h"
#include "story/common/Scenes.h"
#include "story/02_world/03_interlude3/Images.h"

using namespace kn;

namespace story {

Scene<world::interlude3::Result> interlude3(Ledger& L, const meeting::rain::Result& ch1, const world::wedding::Result& ch4) {
    (void)ch1;
    co_await chapter({ .title = "🌙 III. жаль", .pov = Pov::KUNI });
    world::interlude3::Result r;
    r.phrase = co_await inv3Alarm(L);
    co_await inv3Potion();
    r.readNika = co_await inv3Notes(L, ch4, r.notesSeen);
    page();
    // him asleep over the empty new note: the phone alone on the page was the fourth near-same frame in a row (reader
    // wave w8-C, both readers; w7-C: the same wide frame two pages apart)
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::interlude3::bedroom_dark_cat_close, .focus = { 0.4717f, 0.5000f }, .zoom = 1.0600f });   // closer than p37: his sleeping face
    co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)
    panel({ .rect = { 0, 0.3f, 1, 0.7f }, .bg = img::interlude3::phone_air_close, .focus = { 0.4851f, 0.5140f }, .zoom = 1.2272f });   // tighter than the close-ups around it (Story.NoFrameIsStuckForThreePages)
    co_await nameInHisNotes(L);   // 🚫 «БАН» hook: the only place she can write ■■■■ into his notes
    r.freeze = co_await inv3Centimetre(L);
    // (the page above is one full panel: the notes screen)
    co_await inv3Shirt(r, ch4.workshop());
    co_return r;
}

}   // namespace story

// seeded like the ch4 route it follows in a dump (`dump.sh … ch4 inv3`, choice 0 everywhere: the note «спит у меня на
// коленях в машине»): a fresh Ledger showed «О ней ничего» right after p23 «# про Куню» (reader waves w2-C, w3-C).
// The empty notes are `inv3_notes_none`.
// The ■■■■ said aloud before this night count too: four on the ch4 page («■■■■, ты у нас…», «всё-всё. ■■■■. ■■■■.
// ■■■■~»), so the note fills to 13 with them, not 13 on its own (reader wave w8-C: 12 lines + 4 aloud = «тринадцатый»?).
KN_SANDBOX(inv3) {
    story::Ledger L;
    L.notes.add(story::Note::KUNI_CAR_LAP);
    L.said(4);
    co_await story::interlude3(L, story::meeting::rain::Result {}, story::world::wedding::Result {});
}

/// He stayed home in chapter 5 (02_world/02_workshop/Morning.cpp): no car, no Yara in his notes.
KN_SANDBOX(inv3_home) {
    story::Ledger L;
    L.notes.add(story::Note::KUNI_HOME_DAY);
    L.said(4);
    co_await story::interlude3(L, story::meeting::rain::Result {},
                               story::world::wedding::Result { .airbrush = story::world::workshop::AirbrushStay {} });
}
