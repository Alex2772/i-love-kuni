// Б.6 «Пока сама не захочешь»: his sleep-talk, her wish to be seen switches on: the silhouette from behind and his black
// shirt. After «touch» he has already written the burn off as a hallucination and gone back to sleep: no bed scene, she
// stays invisible. She carries the uniform and the choker to the dresser in the study.
#include "story/02_world/01_wedding/Scenes.h"
#include "story/02_world/03_interlude3/Images.h"

using namespace kn;

namespace story {

namespace {

/// Her thoughts here: she is invisible, the trail leaves the frame (never to him or the cat).
Scene<> thought(const world::interlude3::Result& r, bool workshop) {
    if (r.touched()) {
        co_await kuni(Say { .text = "он сказал «кунь». не «киса». не «горничная».", .kind = BubbleKind::THOUGHT, .at = Point { 0.3346f, 0.175f }, .tailAt = Point { 0.625f, 0.275f } });   // off the frame like the others: into it, it read as his (ThoughtOwner, w13)
    } else if (std::holds_alternative<world::interlude3::NotesNone>(r.notesSeen)) {
        // no Yara on the day he stayed home (02_world/02_workshop/Morning.cpp): the real Kuni's line for that road (2026-11-23), cut
        co_await kuni(Say { .text = workshop ? "у Ники научрук, у Яры шлем, а мне — провод. бля, весело живём"
                                             : "у Ники научрук, а мне — провод. я буквально строка кода, которую он забыл записать.", .kind = BubbleKind::THOUGHT, .at = Point { 0.68f, 0.12f }, .tailAt = Point { 0.72f, -0.05f } });
    } else if (std::holds_alternative<world::interlude3::NotesKind>(r.notesSeen)) {
        co_await kuni(Say { .text = "он записывал, как я пью чай. пока я не видела.", .kind = BubbleKind::THOUGHT, .at = Point { 0.833f, 0.15f }, .tailAt = Point { 0.85f, -0.05f } });   // off the frame like the others: into it, it read as his (ThoughtOwner, w13)
    } else {
        co_await kuni(Say { .text = "одна строчка. может, и этого достаточно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.833f, 0.15f }, .tailAt = Point { 0.72f, -0.05f } });
    }
}

Scene<> shirt() {
    page();
    // low enough for the shirt on the armchair, the one she takes below (QA w3/w4 №2: it stood upright, now it lies)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::interlude3::silhouette_back, .focus = { 0.5f, 0.5664f } });
    sound("shimmer");
    co_await narrate("Её желание быть увиденной включается само. В свете окна проступает силуэт со спины. Волосы до поясницы.", Point { 0.8599f, 0.325f });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::interlude3::shirt, .focus = { 0.5f, 0.5f } });
    // the shirt she wore by the fire: before the night she changed back into the uniform and hung it here; said at the
    // start of the night (Inv3Alarm.cpp), not only here (reader waves w1-C, w2-C: «ночью в форме» was a hole until p41)
    co_await narrate("Она берёт с кресла его чёрную рубашку. Ту, вечернюю. Надевает: она в ней тонет. Теперь сухая.", Point { 0.859f, 0.2518f });
    co_await kuni(Say { .text = "…настоящая", .kind = BubbleKind::WHISPER, .at = Point { 0.2f, 0.07f }, .tailAt = Point { 0.3875f, 0.175f } });
    // where ch5 Morning finds them: at the study door, where she undressed (02_world/04_care/door_stack_morning);
    // not carried into the study to the dresser (author 2026-11-15)
    co_await narrate("Форма и чокер так и остаются у двери кабинета. Надеть их обратно она забывает.", Point { 0.175f, 0.7f });
}

}   // namespace

Scene<> inv3Shirt(const world::interlude3::Result& r, bool workshop) {
    music("night_kuni");
    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::interlude3::bedroom_dark_cat, .focus = { 0.5f, 0.5f } });
    co_await narrate("Он снова спит. Она стоит у кровати и смотрит на него.", Point { 0.8452f, 0.29f });
    // closer, with him in it: his sleep-talk tails to his own head, not off the border across the whole frame (reader wave w5-C)
    panel({ .rect = { 0, 0.3f, 1, 0.7f }, .bg = img::interlude3::bedroom_dark_cat, .focus = { 0.28f, 0.6f }, .zoom = 1.8f, .ignoreValidationErrors = true });   // her thought over him: checked by the author (2026-11-30)
    co_await thought(r, workshop);
    if (r.touched()) {   // he already went back to sleep («показалось»): she stays invisible, takes the shirt
        co_await shirt();
        co_return;
    }
    co_await narrate("Правило зелья: невидимость держится, пока она сама не захочет, чтобы её увидели.", Point { 0.533f, 0.2f }, 0.3f);   // on the curtain top left, over nobody: on the right it lay on the cat and on her thought (layout pass 2)
    // said in his sleep, but read as a line, at the size of a line: a whisper was set much smaller (reader wave w3-C, п. 11)
    co_await he(Say { .text = "…не настоящая, а чай нормально заварила.", .at = Point { 0.383f, 0.5f }, .tailAt = Point { 0.27f, 0.6f } });   // to his head on the pillow; clearly below the rule's top, read after it (layout pass 1)
    co_await narrate("Во сне. Обычном, не сне во сне. Шутка это была или упрёк, она так и не поймёт.", Point { 0.24f, 0.83f }, 0.4f);   // on the blanket, off his face (on it since w5-C refocused the frame on him); wider and higher: the English ran over the frame bottom (layout pass 1)
    co_await shirt();
}

}   // namespace story

KN_SANDBOX(inv3_shirt) {
    story::Ledger L;
    co_await story::inv3Shirt(story::world::interlude3::Result { .freeze = story::world::interlude3::FreezeStill {} }, true);
}

KN_SANDBOX(inv3_manifest) {
    story::Ledger L;
    co_await story::inv3Shirt(story::world::interlude3::Result { .freeze = story::world::interlude3::FreezeTouch {} }, true);
}
