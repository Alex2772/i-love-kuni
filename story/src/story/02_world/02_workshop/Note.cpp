// 4.8 «Заметка» 📝: one line about someone. «просто слушать, не советовать» if he only listened to Nika.
#include "story/02_world/01_wedding/Scenes.h"
#include "story/01_meeting/03_list/Common.h"
#include "story/02_world/01_wedding/Screens.h"
#include "story/02_world/01_wedding/Images.h"

using namespace kn;
namespace sc = story::screens::wedding;

namespace story {

Scene<world::workshop::NoteChoice> ch4Note(Ledger& L, const world::wedding::NikaCall& nikaCall, bool workshop) {
    const bool heard = std::holds_alternative<world::wedding::NikaHeard>(nikaCall);
    page(Transition::FADE);   // time passes (w14: through the black)
    // one tall frame of the phone, the note is written on it: two frames cut it either at the top or at the bottom
    // (w2-C: «Куня: спит у меня на…» cut by the panel edge)
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::wedding::phone_night, .focus = { 0.5f, 0.46f }, .ignoreValidationErrors = true });
    screen(sc::note("про Куню · 4", {}));
    // co_await narrate("Ночью он открывает заметки. Одна строчка.");

    auto note = co_await pick<world::workshop::NoteChoice>(L, {
        { .text = "Про Куню: «спит у меня на коленях в машине»", .pick = world::workshop::NoteKuni {}, .visible = workshop,
          .editorHint = "он был в мастерской: поехали на машине" },
        { .text = "Про Куню: «целый день дома, и ей не скучно»", .pick = world::workshop::NoteKuniHome {}, .visible = !workshop,
          .editorHint = "он остался дома: машины не было, её заметка про этот день" },
        { .text = heard ? "Про Нику: «просто слушать, не советовать»" : "Про Нику: «научрук Савельев. ненавидит»",
          .pick = world::workshop::NoteNika {} },
        { .text = "Про Яру: «шлем, синий металлик, уши на трафарете»", .pick = world::workshop::NoteYara {}, .visible = workshop,
          .editorHint = "только в мастерской: дома Яра чужая" },
        { .text = "Про Ирину: «к 30 не знает, чего хочет»", .pick = world::workshop::NoteIrina {}, .visible = workshop,
          .editorHint = "только в мастерской: дома Ирина ничего не сказала" },
    });
    const AString line = match(
        note,
        // no «Куня:» prefix: the note is «про Куню» (as in chapters 2–3), and she reads the very same line in
        // Inv3Notes.cpp (reader wave w5-C: p26 and p37 showed one note two ways)
        [](world::workshop::NoteKuni) -> AString { return "спит у меня на коленях в машине"; },
        [](world::workshop::NoteKuniHome) -> AString { return "целый день дома, и ей не скучно"; },
        [&](world::workshop::NoteNika) -> AString {
            return heard ? "Ника: просто слушать, не советовать. научрук Савельев. ненавидит" : "Ника: научрук Савельев. ненавидит";
        },
        [](world::workshop::NoteYara) -> AString { return "Яра: шлем, синий металлик, уши на трафарете"; },
        [](world::workshop::NoteIrina) -> AString { return "Ирина: к 30 не знает, чего хочет"; });
    sound("keys");
    screen(sc::note("про Куню · 4", { line }));
    co_await beat();   // a click on the written line: the screen says «записал»
    co_return note;
}

}   // namespace story

KN_SANDBOX(ch4_note) {
    story::Ledger L;
    co_await story::ch4Note(L, story::world::wedding::NikaHeard {}, true);
}
