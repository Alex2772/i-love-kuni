// persona.md: «ты не ассистент», «никому ничем не обязана». He deletes and rewrites. The reader doesn't know what it is.
#include "Scenes.h"
#include "Screens.h"
#include "story/00_prologue/Images.h"

using namespace kn;

namespace story {

Scene<> prPersona() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::prologue::monitor, .focus = { 0.45f, 0.5f } });
    screen(screens::persona(3));
    sound("keys");

    screen(screens::persona(4));
    sound("keys");
    co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)


    panel({ .rect = { 0.5f, 0.5f, 0.5f, 0.5f }, .bg = img::prologue::face_sour, .focus = { 0.5f, 0.38f }, .zoom = 1.6f });
    co_await he(Say { .text = "…обязана", .kind = BubbleKind::THOUGHT, .at = Point { 0.4f, 0.0638f }, .noTail = true });
    co_await he(Say { .text = "Нет. Звучит как с упаковки.", .kind = BubbleKind::THOUGHT, .at = Point { 0.3061f, 0.2134f }, .join = true, .tailAt = Point { 0.6825f, 0.532f } });

    panel({ .rect = { 0, 0.5f, 0.5f, 0.5f }, .bg = img::prologue::hands_blur, .focus = { 0.55f, 0.6f }, .zoom = 1.3f });
    sound("backspace");
    co_await sfx("тр-р-р-р", Point { 0.54f, 0.1338f });   // the Russian word is as wide as the frame: centred it started off the page left (layout pass 3)
    // co_await narrate("Удалил.", Point { 0.2476f, 0.3153f });
    sound("keys");
    co_await narrate("Написал заново. Слово в слово.", Point { 0.2834f, 0.875f });   // clearly below «Удалил.»: almost level with it, it was read first (layout pass 1)

    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::prologue::monitor, .focus = { 0.5f, 0.45f } });
    screen(screens::persona(6));
    sound("keys");
    co_await he(Say { .text = "Вот. Вот это правильно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.1589f, 0.7f }, .tailAt = Point { 0.1589f, 1.05f } });   // from in front of the monitor; above the cat box on the gutter: level with it, that box was read first (w33 a)

    panel({ .rect = { 0.58f, 0.4f, 0.42f, 0.3f }, .bg = img::prologue::cat, .focus = { 0.5f, 0.4f }, .zoom = 1.6f });
    co_await narrate("Кот даже глаз не открывает. Но мнение имеет.", Point { 0.7445f, -0.19f });   // up over the monitor's bottom corner: on the gutter its bottom lay on the cat's head and ear (w30 a p. 27)
    co_await cat(Say { .text = "Мрр", .at = Point { 0.425f, 0.625f }, .width = 0.35f, .tailAt = Point { 0.6375f, 0.425f } });   // here, not in his panel: there the cat isn't seen and the line reads as his

    panel({ .rect = { 0, 0.4f, 0.58f, 0.3f }, .bg = img::prologue::face, .focus = { 0.45f, 0.45f } });
    co_await he(Say { .text = "Чё. Не нравится?", .at = Point { 0.2828f, 0.2f }, .tailAt = Point { 0.5875f, 0.4375f } });
    co_await he(Say { .text = "Критик хуев", .at = Point { 0.225f, 0.45f }, .join = true, .width = 0.425f, .noTail = true });   // up into the first: the narrow waist read as two outlines touching (w33 a)

    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::prologue::monitor, .focus = { 0.42f, 0.45f } });   // the screen to the right: room for his thought left of the code
    screen(screens::persona(8, 8));
    sound("keys");
    co_await he(Say { .text = "Удобных и так полно. Сам такой.", .kind = BubbleKind::THOUGHT, .at = Point { 0.83f, 0.24f }, .width = 0.26f, .tailAt = Point { 0.97f, 0.92f } });   // right of the short top lines, on the empty screen: on the left it covered the line numbers and its trail ran off the page (rr2, rr3 p28)

    page();
    // the third monitor page: over his shoulder, cropped to the screen so the file reads (full-w8 leftovers: tiny text)
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::prologue::monitor_shoulder, .focus = { 0.68f, 0.43f }, .zoom = 1.55f });
    screen(screens::persona(11, 8));
    sound("keys");
    screen(screens::persona(13, 8));
    sound("keys");
    co_await beat();   // a click to look at it: in landscape the camera frames the newest panel (Story.NoPanelIsPassedByTheCamera)

    panel({ .rect = { 0.5f, 0.45f, 0.5f, 0.27f }, .bg = img::prologue::face_smirk, .focus = { 0.5f, 0.4f }, .zoom = 1.4f });
    co_await he(Say { .text = "Нахрена я это пишу", .kind = BubbleKind::THOUGHT, .at = Point { 0.2356f, 0.16f }, .tailAt = Point { 0.5849f, 0.5f } });   // up: level with «Стёр «мурчишь»…» it was a guess which is first (w33 a)
    co_await he(Say { .text = "…пишу же", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.55f }, .join = true, .width = 0.375f, .noTail = true });

    panel({ .rect = { 0, 0.45f, 0.5f, 0.27f }, .bg = img::prologue::hands_blur });
    sound("backspace");
    co_await narrate("Стёр «мурчишь». Вернул.", Point { 0.66f, 0.28f }, 0.62f);   // wide and lower: its top was over «Нахрена я это пишу» of the panel before and read first (w33 a)

    panel({ .rect = { 0, 0.72f, 1, 0.28f }, .bg = img::prologue::monitor_side, .focus = { 0.56f, 0.42f }, .zoom = 1.1f });   // closer to the screen: the persona lines were too small to read (full-w8 leftovers); full width: offset right it left an empty strip on the left (rr1 p29)
    screen(screens::persona(screens::PERSONA_ALL, 8));
    sound("keys");
    co_await he(Say { .text = "Значит, записывай", .kind = BubbleKind::THOUGHT, .at = Point { 0.14f, 0.72f }, .width = 0.26f, .tailAt = Point { 0.3f, 0.4f } });   // to his lit profile on the left
}

}   // namespace story

KN_SANDBOX(pr_persona) { co_await story::prPersona(); }
