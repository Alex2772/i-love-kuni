// Irina's nights over the resignation, spread over the story (the author, 2026-12-03): before, all of her kitchen was
// one block of pages in chapter 11 right before the call, and after chapters of Kuni the story suddenly gave ten pages
// to Irina alone. Now she tries three times, each night a short cut to her kitchen, like a sitcom gives every character
// a few seconds of its own: chapter 8 after «Пять минут» (types, erases, the report wins), chapter 10 after the pie
// (stability against Saturdays, «после премии»), chapter 11 the night she sends it (05_beforeparty/02_irina/Irina.cpp `irinaDecides`).
#include "Scenes.h"
#include "story/05_beforeparty/02_irina/Images.h"

using namespace kn;

namespace story {

Scene<> irinaNightDraft() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::irina::irina_quit_kitchen, .focus = { 0.5f, 0.5f } });
    co_await irina(Say { .text = "«Прошу уволить по собственному желанию». ну да. желания у меня, конечно, вагон.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.625f }, .width = 0.32f, .tailAt = Point { 0.5125f, 0.425f } });
    // her hand over the keys (right, read first), then the phone beside it (left)
    panel({ .rect = { 0.4f, 0.5f, 0.6f, 0.5f }, .bg = img::irina::irina_quit_keys, .focus = { 0.5f, 0.55f } });
    co_await sfx("тык-тык", Point { 0.525f, 0.3f });
    co_await narrate("Набирает. Стирает всё. Набирает снова.", Point { 0.5f, 0.88f }, 0.8f);
    panel({ .rect = { 0, 0.5f, 0.4f, 0.5f }, .bg = img::irina::irina_quit_keys, .focus = { 0.9128f, 0.6593f }, .zoom = 2 });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.5f, 0.1f });
    co_await irina(Say { .text = "отчёт до утра. в два ночи. ага. щас всё брошу.", .at = Point { 0.525f, 0.575f }, .width = 0.9f, .tailAt = Point { 0.975f, 0.3375f } });
}

Scene<> irinaNightStability() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::irina::irina_quit_kitchen, .focus = { 0.58f, 0.3f }, .zoom = 1.7f });   // her face, the lines left of it on the dark
    co_await irina(Say { .text = "зарплата пятнадцатого, премия, отпуск. стабильность. а плачу за неё — всеми субботами.", .at = Point { 0.2f, 0.5f }, .width = 0.34f, .tailAt = Point { 0.45f, 0.55f } });
    // the doubts: she gives in, shuts the lid, opens it again (the break, not a decision made in one breath)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::irina::irina_quit_kitchen, .focus = { 0.5f, 0.5f } });
    co_await narrate("Она закрывает крышку. Открывает. Закрывает.", Point { 0.2f, 0.16f }, 0.34f);
    co_await irina(Say { .text = "…ладно. отчёт доделаю, а заявление — после отпуска. или после премии.", .at = Point { 0.2f, 0.62f }, .width = 0.36f, .tailAt = Point { 0.6f, 0.42f } });
}

}   // namespace story

KN_SANDBOX(irina_nights) {
    co_await story::irinaNightDraft();
    co_await story::irinaNightStability();
}
