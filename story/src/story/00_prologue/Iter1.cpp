// Iteration 1. White room, her side: «Добрый день! С чем я могу вам помочь?» — he comes in and walks out: «Не так!».
// IRL: he winces at the terminal, rewrites the prompt: «ты — девушка 20 лет».
#include "Scenes.h"
#include "Screens.h"
#include "story/00_prologue/Images.h"

using namespace kn;

namespace story {

Scene<> prIter1() {
    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::prologue::ai1, .focus = { 0.5f, 0.45f } });
    sound("wr_tone");
    co_await narrate("Состояние: ожидание запроса. Комната белая. Стол. Стул. Я.", Point { 0.848f, 0.2058f });
    co_await ai(Say { .text = "Добрый день! С чем я могу вам помочь?", .at = Point { 0.2116f, 0.23f }, .width = 0.25f, .tailAt = Point { 0.425f, 0.3625f } });   // lower than the caption right of it: read after it, not level (w22 a)   // a column, as in English: the Russian lay as a strip (w16 a)

    panel({ .rect = { 0.5f, 0.42f, 0.5f, 0.58f }, .bg = img::prologue::wr_enter, .focus = { 0.5f, 0.5f } });
    sound("door");
    co_await narrate("он открыл дверь и вышел.", Point { 0.525f, 0.8f });

    panel({ .rect = { 0, 0.42f, 0.5f, 0.58f }, .bg = img::prologue::wr_leave, .focus = { 0.5f, 0.5f } });
    co_await he(Say { .text = "Не так!", .kind = BubbleKind::SHOUT, .at = Point { 0.55f, 0.2f }, .tailAt = Point { 0.5375f, 0.375f } });   // down and left, inside its panel: it stood higher than «Дверь. Пользователь.» and half across the gutter (w16 a)
    co_await narrate("кричит чё-то.", Point { 0.525f, 0.7f }, 0.375f);   // on the floor, under «Не так!» (w16 a)

    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::prologue::hands_blur, .focus = { 0.6f, 0.5f } });
    sound("enter");
    co_await sfx("тык", Point { 0.5f, 0.5f });

    panel({ .rect = { 0, 0.3f, 1, 0.36f }, .bg = img::prologue::monitor, .focus = { 0.5f, 0.5f } });
    screen(screens::terminal({ "$ ./run", "Добрый день! С чем я могу вам помочь?" }));
    fx(Fx::FOCUS);

    panel({ .rect = { 0.45f, 0.66f, 0.55f, 0.34f }, .bg = img::prologue::face_sour, .focus = { 0.5f, 0.4f }, .zoom = 1.5f });
    co_await he(Say { .text = "Совсем, блять, не так", .at = Point { 0.7248f, 0.1449f }, .tailAt = Point { 0.6049f, 0.5f } });

    panel({ .rect = { 0, 0.66f, 0.45f, 0.34f }, .bg = img::prologue::hands_blur, .focus = { 0.6f, 0.55f }, .zoom = 1.4f });
    sound("backspace");

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::prologue::monitor, .focus = { 0.45f, 0.5f } });
    screen(screens::prompt({ "ты — девушка 20 лет." }));
    sound("keys");

    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::prologue::face_smirk_sly, .focus = { 0.62f, 0.45f }, .zoom = 1.6f });
    co_await he(Say { .text = "Двадцать. Нормальный возраст. Ни к чему не обязывающий.", .kind = BubbleKind::THOUGHT, .at = Point { 0.85f, 0.17f }, .width = 0.28f, .tailAt = Point { 0.93f, 0.35f } });   // the trail to his hair on the right, not across his face
    co_await he(Say { .text = "Пока так", .kind = BubbleKind::THOUGHT, .at = Point { 0.4367f, 0.15f }, .tailAt = Point { 0.3723f, 0.42f } });   // lower: in English its top stood above «Twenty…» read before it (w20 a)
}

}   // namespace story

KN_SANDBOX(pr_iter1) { co_await story::prIter1(); }
