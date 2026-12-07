// The phone: parents, Barsuk, a dating app. He doesn't answer. «Сил нет, потому что ничего не делаю…»
#include "Scenes.h"
#include "story/00_prologue/Images.h"

using namespace kn;

namespace story {

Scene<> prLoop() {
    // newest on top
    const Screen phone { .kind = ScreenKind::PHONE, .title = "01:12", .date = "четверг, 9 октября", .notifications = {   // the date: the 💀 ending shows this screen a year later (EpilogueSkull.cpp)
        { "Знакомства", "У вас новая симпатия! Посмотрите, кто это" },
        { "Барсук", "в пятницу не смогу, мы с женой…" },
        { "Мама", "ну как, нашёл кого-нибудь?" },
    } };
    page();
    // tall enough for the watch on his left wrist (bottom of the art): it's on him in every shot
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::prologue::room, .focus = { 0.5f, 0.58f } });
    co_await narrate("Что он пишет? Письмо? Конфиг? Объяснительную самому себе?", Point { 0.2224f, 0.3146f });

    panel({ .rect = { 0.45f, 0.36f, 0.55f, 0.38f }, .bg = img::prologue::phone_lock, .focus = { 0.45f, 0.47f } });
    screen(phone); screenArea({ 0.2846f, 0.2262f, 0.2828f, 0.4817f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.45f, 0.04f });   // left: the wider English «bzzz» ran off the page right (layout pass 3)


    panel({ .rect = { 0, 0.36f, 0.45f, 0.38f }, .bg = img::prologue::face_wistful, .focus = { 0.4f, 0.45f }, .zoom = 1.5f });
    co_await he(Say { .text = "Не сейчас", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.2f }, .tailAt = Point { 0.9336f, 0.425f } });   // «Нашёл. Кота.» is cut; the face carries the reason he doesn't open them

    panel({ .rect = { 0, 0.74f, 1, 0.26f }, .bg = img::prologue::phone_lock, .focus = { 0.407f, 0.4256f }, .zoom = 1.45f });
    screen(phone); screenArea({ 0.3084f, 0.3072f, 0.1973f, 0.2367f });
    co_await narrate("Три непрочитанных. Он знает, что в них. Поэтому не открывает.", Point { 0.8f, 0.5f });

    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.35f }, .bg = img::prologue::phone_lock, .focus = { 0.45f, 0.47f }, .zoom = 1.6f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.5f, 0.2f });   // centred: off the page right in both languages (layout pass 3); one more message: the art has the screen dark, so the box says who darkened it (w6a: «шорх» had no visible cause)
    // co_await narrate("Ещё одно. Он гасит экран.", Point { 0.3f, 0.85f });

    panel({ .rect = { 0, 0, 0.5f, 0.35f }, .bg = img::prologue::desk, .focus = { 0.6f, 0.5f }, .zoom = 1.3f });
    co_await he(Say { .text = "Утром отвечу", .kind = BubbleKind::THOUGHT, .at = Point { 0.45f, 0.1f }, .tailAt = Point { -0.05f, 0.1f } });   // from his chair off the frame: the trail leaves by the left edge, as the next one; room for it inside the frame (w5a: clipped by the page edge)
    co_await he(Say { .text = "Утром сил будет больше", .kind = BubbleKind::THOUGHT, .at = Point { 0.4015f, 0.35f }, .join = true, .noTail = true });   // joined to the first: one thought, one trail (w22 a: two trails side by side); before, its own trail off the left edge: a floating cloud on the desk was nobody's (ThoughtOwnerTest, layout pass 2)

    panel({ .rect = { 0, 0.35f, 1, 0.65f }, .bg = img::prologue::face_gloom, .focus = { 0.5f, 0.42f } });
    fx(Fx::VIGNETTE);   // the hatching over the face is drawn in face_gloom
    co_await he(Say { .text = "Сил нет, потому что ничего не делаю.", .kind = BubbleKind::THOUGHT, .at = Point { 0.375f, 0.07f }, .tailAt = Point { 0.525f, 0.325f } });
    co_await he(Say { .text = "Ничего не делаю, потому что сил нет.", .kind = BubbleKind::THOUGHT, .at = Point { 0.365f, 0.285f }, .join = true });
    co_await he(Say { .text = "Охуенная схема. while (true) без break.", .kind = BubbleKind::THOUGHT, .at = Point { 0.3384f, 0.465f }, .join = true });   // the chain a step higher: the English «Fingers on the keyboard…» touched its last cloud (2026-11-23)
    co_await narrate("Он знает эту петлю наизусть.", Point { 0.38f, 0.74f }, 0.18f);   // on his chest under the clouds, its right edge not past theirs: further right it stood right of «Охуенная схема» read before it (passed zone, 2026-11-23)   // under his jaw, on the hand: at 0.71 its top lay on his chin (w33 a); still above the next box and right of it: read first (w22 a)
    sound("keys");
    co_await narrate("Пальцы снова на клавиатуре. Начинать без сил он умеет. С «хватит» у него хуже.", Point { 0.15f, 0.86f }, 0.28f);   // bottom left, left of «Он знает…» (passed zone)   // lower than «Он знает…», wider so the English still ends above the page bottom (w22 a)   // wider and higher: the English box ran into the page bottom; top level with the previous box, left of it (layout pass 1)
}

}   // namespace story

KN_SANDBOX(pr_loop) { co_await story::prLoop(); }
