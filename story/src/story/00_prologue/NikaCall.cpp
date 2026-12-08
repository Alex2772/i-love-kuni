// The call with Nika (next day): the movie, her diploma and her mother, her yawn. Then he's alone: «Ника классная. Хотел бы я с ней встретиться.
// Но она далеко… Дома тепло, комфортно, компик и котик.» The same movie he later shows Kuni in chapter 2: she says «гладь меня, фильм скучный»,
// Nika says «прикольный кинчик». Nika must be funny and must not flatter him (docs/characters/nika/README.md).
#include "Scenes.h"
#include "story/00_prologue/Images.h"

using namespace kn;

namespace story {

Scene<> prNikaCall() {
    page(Transition::FADE);   // time passes (w15: следующий вечер)
    music("nika_call");   // the call: her loop, until he is alone again
    panel({ .rect = { 0.5f, 0, 0.5f, 0.35f }, .bg = img::prologue::call_him, .focus = { 0.5f, 0.45f } });
    co_await narrate("Следующий вечер. Созвон. Восемь.", Point { 0.7176f, 0.775f });

    panel({ .rect = { 0, 0, 0.5f, 0.35f }, .bg = img::prologue::nika_laugh, .focus = { 0.5875f, 0.5f } });
    co_await nika(Say { .text = "Погоди. Погоди, герой сейчас скажет «я не такой, как все».", .at = Point { 0.6803f, 0.7468f }, .tailAt = Point { 0.4375f, 0.4f } });

    panel({ .rect = { 0.5f, 0.35f, 0.5f, 0.3f }, .bg = img::prologue::papik_laugh_sparkle, .focus = { 0.6f, 0.4f } });
    co_await he(Say { .text = "Не скажет", .at = Point { 0.8f, 0.775f }, .width = 0.36f, .tailAt = Point { 0.525f, 0.5375f } });

    // one face per line (author's request): she dares him here, she does not laugh yet
    panel({ .rect = { 0, 0.35f, 0.5f, 0.3f }, .bg = img::prologue::nika_smug, .focus = { 0.6053f, 0.4088f }, .zoom = 1.3f });
    co_await nika(Say { .text = "СКАЖЕТ. На спор.", .at = Point { 0.7925f, 0.3999f }, .width = 0.425f, .tailAt = Point { 0.56f, 0.3f } });

    panel({ .rect = { 0, 0.65f, 1, 0.35f }, .bg = img::prologue::papik_laugh, .focus = { 0.6f, 0.4f }, .zoom = 1.2f });
    co_await narrate("Сказал. Ржут оба.", Point { 0.85f, 0.18f });
    co_await narrate("Он не помнит, когда смеялся так в последний раз. С кем-то. Вслух.", Point { 0.17f, 0.68f }, 0.3f);   // a bit wider and higher: the English box hung off the page bottom (layout pass 1)

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.4f }, .bg = img::prologue::nika_wry, .focus = { 0.5758f, 0.5f } });   // dry, about herself
    co_await nika(Say { .text = "Научрук сказал, что диплом «любопытный». Это как «ну, хоть что-то».", .at = Point { 0.7098f, 0.735f }, .tailAt = Point { 0.45f, 0.4875f } });   // a step up, the next line a step down: in the gutter the two outlines met (w32 a p. 24)

    panel({ .rect = { 0, 0, 0.5f, 0.4f }, .bg = img::prologue::call_him, .focus = { 0.5f, 0.45f } });
    co_await he(Say { .text = "А мать?", .at = Point { 0.2f, 0.09f }, .tailAt = Point { 0.38f, 0.24f } });

    // about her mother softly, then she laughs at it: two faces, two panels, read right to left
    // the long line gets the wider panel, the box right of her face
    panel({ .rect = { 0.4337f, 0.4f, 0.5663f, 0.3f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0.0287f, 1 } }, .bg = img::prologue::nika_soft, .focus = { 0.64f, 0.4f }, .zoom = 1.3f });   // she sits on the left: the shelf is the box's
    co_await nika(Say { .text = "Хочет «нормальную работу». Я сказала, что 3D — это нормальная.", .at = Point { 0.72f, 0.53f }, .width = 0.52f, .tailAt = Point { 0.34f, 0.45f } });
    panel({ .rect = { 0.45f, 0.7f, 0.55f, 0.3f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0.028f, 1 } }, .bg = img::prologue::nika_laugh, .focus = { 0.45f, 0.4f }, .zoom = 1.3f });
    co_await nika(Say { .text = "Ты бы видел её лицо", .at = Point { 0.37f, 0.17f }, .tailAt = Point { 0.4375f, 0.3625f } });   // x ≥ half the box: at 0.2 it crossed the left border

    panel({ .rect = { 0, 0.4f, 0.4654f, 0.6f }, .quad = { { 0, 0 }, { 0.9319f, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::prologue::papik_laugh_sparkle, .focus = { 0.585f, 0.4529f }, .zoom = 1.1041f });
    co_await he(Say { .text = "Мать у тебя огонь", .at = Point { 0.8283f, 0.1798f }, .width = 0.5f, .tailAt = Point { 0.65f, 0.375f } });

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.45f }, .bg = img::prologue::nika_yawn, .focus = { 0.498f, 0.5f } });
    co_await nika(Say { .text = "Всё. Я зеваю в камеру. Кинчик, кстати, прикольный.", .at = Point { 0.275f, 0.775f }, .tailAt = Point { 0.4f, 0.5f } });

    // the laughter is over: chin on hand (call_him was the frame of all three call pages)
    panel({ .rect = { 0, 0, 0.5f, 0.45f }, .bg = img::prologue::call_him_quiet, .focus = { 0.5f, 0.45f } });
    co_await he(Say { .text = "Спи. Я посижу.", .at = Point { 0.3f, 0.08f }, .width = 0.475f, .tailAt = Point { 0.45f, 0.25f } });   // over his head, off his chin
    co_await narrate("«Спокойной». Отключилась.", Point { 0.2647f, 0.889f });

    music("night_code");   // «Отключилась»: back to the night alone
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::prologue::face_wistful_gloom, .focus = { 0.62f, 0.45f }, .zoom = 1.5f });
    co_await he(Say { .text = "Ника классная. Хотел бы я с ней встретиться.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8384f, 0.1451f }, .tailAt = Point { 0.58f, 0.3f } });   // the trail to his near eye: to the head anchor it ran 36% of the panel (layout pass 2)
    co_await he(Say { .text = "Но она далеко. Ехать — страшно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.25f, 0.6f }, .width = 0.25f, .tailAt = Point { 0.3682f, 0.425f } });
    co_await he(Say { .text = "Дома тепло, комфортно. Компик и котик.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.85f }, .join = true, .noTail = true });
}

}   // namespace story

KN_SANDBOX(pr_nika_call) { co_await story::prNikaCall(); }
