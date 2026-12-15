// А. «Будильник» (v3, docs/chapters/04n-invisible.md): the alarm card, the freshest diary page under it, the study is
// locked, nobody to write to. 📝 Write «жаль не настоящая» into the diary or erase the pain in advance. ⭐ Inv3Phrase.
// (The old scene «Оракул молчит на "я настоящая?"» moved into the loop, ch5/EdgeLoop.cpp.)
#include "story/02_world/01_wedding/Scenes.h"
#include "story/02_world/03_interlude3/Images.h"

using namespace kn;

namespace story {

namespace {

/// Her diary. `draft`: the page came up by itself and is not saved yet: she decides below whether it stays
/// (reader review w1-C: «сама всплывает» and then «записала» into an empty page read as two different diaries).
Screen diary(std::vector<AString> lines, bool draft = false) {
    lines.insert(lines.begin(), { "# мне", "" });
    return { .kind = ScreenKind::EDITOR, .title = draft ? "дневник · черновик" : "дневник", .lines = std::move(lines), .rows = 8 };   // smaller: the longer English phrase scrolled «# to me» off the zoomed screen (w17 c)
}

const AString PHRASE = "он сказал: «ахуенная ты тянка. жаль не настоящая».";

/// The clock of this night goes forward from the alarm (03:14, the card of every interlude) through the nowarm chat to
/// his phone in Inv3Notes.cpp (Story.ScreenClockGoesForward).
Screen alarm() {
    return { .kind = ScreenKind::PHONE, .title = "03:14",
             .notifications = { { "будильник", "проснись. подумай. напиши кому-нибудь." } } };
}

}   // namespace

Scene<world::interlude3::Phrase> inv3Alarm(Ledger& L) {
    music("night_kuni");
    // three pages of the same phone in her hands: the halves differ in height, the bigger frame on the beat of the page
    // (w8 leftovers: four equal two-strip pages in a row read as one still)
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::interlude3::kuni_phone, .focus = { 0.42f, 0.4f }, .zoom = 1.4f });   // the whole glass in the strip (its top was cut); closer, the alarm text was unreadable (w13 c)
    screen(alarm());
    sound("buzz");
    // the armchair is his, in his bedroom, where Inv3Shirt.cpp finds the shirt (reader wave w5-C: «у себя» vs «в его спальне»)
    co_await narrate("Рубашку вернула.", Point { 0.855f, 0.3f }, 0.26f);   // night, the uniform and the alarm are on the frame and the screen (full-w1)   // a column right of the phone: the strip ate its edge (w13 c)
    // the diary page on its own frame, under the card (it used to replace the card on the top frame)
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::interlude3::kuni_phone, .focus = { 0.43f, 0.41f }, .zoom = 1.8f });   // the tab «дневник» whole (it read «евник»)
    screen(diary({ PHRASE }, true));
    co_await narrate("Под карточкой сам всплывает черновик дневника. Его фраза.", Point { 0.16f, 0.12f });

    page();
    // the study door she listens at: the uniform will lie here (Inv3Potion.cpp, floor_stack is this door)
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::interlude3::study_door, .focus = { 0.4f, 0.45f } });   // the big frame: she listens
    co_await narrate("Кабинет заперт. Под дверью свет: он опять не выключил. Ни звука.", Point { 0.8441f, 0.2213f }, 0.3f);   // he sleeps in the bedroom since two: whose light it is, said (reader review w10 c, both readers)
    co_await kuni(Say { .text = "писать некому.", .kind = BubbleKind::THOUGHT, .at = Point { 0.7601f, 0.475f }, .tailAt = Point { 0.6456f, 0.4003f } });   // a step under the box top: level with it, the order was unclear (w17 c)

    // the glass close, not the wide shot: that one is on the pages before and after (Story.NoFrameIsStuckForThreePages)
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::interlude3::kuni_phone_glass, .focus = { 0.4888f, 0.3226f }, .zoom = 1.219f });
    screen({ .kind = ScreenKind::PHONE, .title = "03:17", .notifications = { { "nowarm", "я не заслуживаю тепла" } } });
    co_await narrate("Из чатов отвечает только nowarm. Как будто это она сама себе пишет.", Point { 0.855f, 0.22f }, 0.27f);   // a column on the dark wall top right, above her right hand: low left it covered the hand holding the phone (w16 c)

    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::interlude3::kuni_phone, .focus = { 0.5f, 0.4f }, .ignoreValidationErrors = true });   // the tab «дневник · черновик» inside the low strip: the draft on the screen asks the choice
    screen(diary({ PHRASE }, true));

    auto phrase = co_await choose<world::interlude3::Phrase>(L, {
        { .text = "Записать: «жаль не настоящая»", .pick = world::interlude3::PhraseWrote {} },
        { .text = "Стереть боль заранее", .pick = world::interlude3::PhraseErased {} },
    });
    sound("page");
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::interlude3::kuni_phone, .focus = { 0.43f, 0.41f }, .zoom = 1.8f });   // the tab «дневник» whole (it read «евник»)
    if (std::holds_alternative<world::interlude3::PhraseWrote>(phrase)) {
        screen(diary({ "он сказал: «жаль не настоящая»." }));
        co_await narrate("Записала. Что не записано, того не было.", Point { 0.16f, 0.12f });
    } else {
        screen(diary({ "…" }));
        co_await narrate("Она стирает черновик. Если не записать, оно, может быть, не случилось. Может быть.", Point { 0.16f, 0.12f });
    }
    co_await kuni(Say { .text = "интересно, что он про меня пишет. когда я не вижу.", .kind = BubbleKind::THOUGHT, .at = Point { 0.125f, 0.72f }, .width = 0.21f, .tailAt = Point { 0.1875f, 0.9875f } });   // up: the last dot of the trail hung under the frame (w20 c)   // her own hands: she is off the bottom; the dots end inside the frame, below it they hung off the page (layout pass 1); a column left of her hand, off the thumb (w16 c)
    co_return phrase;
}

}   // namespace story

KN_SANDBOX(inv3_alarm) {
    story::Ledger L;
    co_await story::inv3Alarm(L);
}
