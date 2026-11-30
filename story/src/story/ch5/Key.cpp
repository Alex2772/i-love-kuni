// 5.2 «Ключ»: the old copper key on his ring, the guest room he walks past faster. «а там что?» ⭐ the door.
#include "Scenes.h"
#include "story/images/Ch5.h"

using namespace kn;

namespace story {

namespace {

/// The head of the key in key_lock (image fractions): turned round its middle.
constexpr Rect KEY_HEAD { 0.46f, 0.41f, 0.16f, 0.16f };

Scene<> notYourBusiness() {
    page();
    panel({ .rect = { 0, 0, 1, 0.35f }, .bg = img::ch5::door_hall, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "не твоё дело.", .at = Point { 0.83f, 0.15f }, .width = 0.26f, .tailAt = Point { 1.f, 0.15f } });   // to the frame edge, not the page margin (layout pass 3); layout pass 1: in English it ran off the page top   // he is the camera behind her: off the bottom
    co_await kuni(Say { .text = "ок.", .at = Point { 0.6069f, 0.1157f }, .tailAt = Point { 0.6528f, 0.2594f } });
    co_await narrate("Просто «ок». Она уходит на кухню. Он слышит, как она моет одну и ту же чашку очень долго.", Point { 0.3836f, 0.3237f });

    panel({ .rect = { 0, 0.35f, 1, 0.4f }, .bg = img::ch5::kuni_at_door, .focus = { 0.5f, 0.5f } });
    fx(Fx::VIGNETTE);
    co_await narrate("Утром он выходит в коридор.", Point { 0.8798f, 0.1525f });
    co_await narrate("Она сидит на полу у той двери. Спиной к ней. Колени к груди. Спит.", Point { 0.4119f, 0.2199f });

    // the mirror of her plaid on his door handle (ch3 Nika, ch5 Nika): now he covers her (EDITS «Романтическая ветка»: «зеркальные жесты»)
    co_await narrate("Он молча приносит плед. Тот самый, с ручки. Укрывает ей плечи. Она не просыпается.", Point { 0.2f, 0.75f }, 0.3f);

    panel({ .rect = { 0.5f, 0.75f, 0.5f, 0.25f }, .bg = img::ch5::kuni_at_door, .focus = { 0.5f, 0.4f }, .zoom = 1.8f });
    co_await papik(Say { .text = "Всю ночь, что ли", .kind = BubbleKind::THOUGHT, .at = Point { 0.731f, 0.1965f }, .tailAt = Point { 1.f, 0.2f } });

    // the ring out of his pocket, not the palm of the kitchen and of the question again (Story.NoFrameIsStuckForThreePages)
    panel({ .rect = { 0, 0.75f, 0.5f, 0.25f }, .bg = img::ch5::key_pocket, .focus = { 0.45f, 0.5f } });
    co_await narrate("Он ничего не говорит. Достаёт ключ.", Point { 0.22f, 0.65f });   // over the corridor, off his hand
}

Scene<> openAndStepAway() {
    page();
    // ✋ the player turns the key himself (kn::interact): half a turn, tight; the room is on the next frame
    panel({ .rect = { 0.6f, 0, 0.4f, 0.45f }, .bg = img::ch5::key_lock_dark, .focus = { 0.5f, 0.5f } });
    co_await narrate("Ключ проворачивается туго. Как будто тоже отвык.", Point { 0.5f, 0.1f }, 0.85f);
    co_await interact(gesture::Stir { .zone = KEY_HEAD, .turns = 0.5f, .frames = { img::ch5::key_lock_turned_dark }, .sound = "key_turn" }, "провернуть ключ");
    panel({ .rect = { 0, 0, 0.6f, 0.45f }, .bg = img::ch5::door_open, .focus = { 0.5f, 0.5f } });
    sound("door");
    co_await sfx("скр-р-р", Point { 0.6f, 0.85f });   // on the floor of the room: at 0.27 of this narrower frame it ran off its left edge
    co_await narrate("Он открывает дверь и отходит к стене. Внутрь не смотрит.", Point { 0.3f, 0.2f }, 0.5f);   // wide and low: narrow, it ran off the top

    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::ch5::door_hall, .focus = { 0.45f, 0.5f }, .zoom = 1.3f });
    // layout pass 1: «а ты?» ran off the page edge and into his bubble; his tail goes down out of the frame, not across her
    co_await kuni(Say { .text = "а ты?", .at = Point { 0.86f, 0.1f }, .tailAt = Point { 0.8326f, 0.264f } });
    // by the wall behind the camera; layout pass 2: at the bottom edge, so the tail out of the frame is short (from the top
    // it ran the whole frame)
    co_await papik(Say { .text = "Иди. Я тут постою.", .at = Point { 0.45f, 0.86f }, .tailAt = Point { 0.45f, 1.05f } });
}

}   // namespace

Scene<ch5::Door> ch5Key(Ledger& L) {
    page();
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::ch5::key, .focus = { 0.5f, 0.5f } });
    co_await narrate("Ключ он носит отдельно от остальных.", Point { 0.85f, 0.2f });   // layout pass 1: at 0.1 it ran off the page top
    co_await narrate("Носит. Но ни разу им не открыл.", Point { 0.19f, 0.26f });

    panel({ .rect = { 0, 0.34f, 1, 0.4f }, .bg = img::ch5::door_hall, .focus = { 0.5f, 0.45f } });
    // not her «ты мимо неё ходишь быстрее» of the breakfast again (wave 5 D): what the frame shows, her palm on the door
    co_await narrate("Куня уже ждёт.", Point { 0.4109f, 0.7127f });

    panel({ .rect = { 0.5f, 0.74f, 0.5f, 0.26f }, .bg = img::ch5::door_hall, .focus = { 0.8405f, 0.5674f }, .zoom = 2.6746f });
    // co_await kuni("а там что?");

    panel({ .rect = { 0, 0.74f, 0.5f, 0.26f }, .bg = img::ch5::key, .focus = { 0.45f, 0.44f }, .zoom = 1.8f });   // the key ring lower, off the English cloud's bottom (w20 d)
    co_await papik(Say { .text = "Комната Веры. Всё как при ней.", .kind = BubbleKind::THOUGHT, .at = Point { 0.4f, 0.24f }, .width = 0.7f, .tailAt = Point { 0.2f, 0.6f } });   // the trail to his palm: to the frame edge it led nowhere (w20 d)   // the key in his own palm; x 0.4: it ran off the page edge (layout pass 1); the trail ends at the frame edge: at -0.05 its dots stood in the page margin (layout pass 3)
    music("tension");

    auto door = co_await choose<ch5::Door>(L, {
        { .text = "Открыть и рассказать про Веру", .pick = ch5::DoorTold {} },
        { .text = "«Не твоё дело»", .pick = ch5::DoorNotYours {} },
        { .text = "Открыть молча, ничего не объясняя", .pick = ch5::DoorSilent {} },
    });

    if (std::holds_alternative<ch5::DoorNotYours>(door)) co_await notYourBusiness();
    if (std::holds_alternative<ch5::DoorSilent>(door)) {
        co_await openAndStepAway();
    } else {
        page();
        // the lock on the door first, then the room (full-w8-D p. 53: «скр-р-р» and the key stood on the room, no door in it)
        panel({ .rect = { 0, 0, 1, 0.24f }, .bg = img::ch5::key_lock_turned_dark, .focus = { 0.5f, 0.5f } });   // the key in the lock: door_hall_close showed only her palm under «Ключ идёт туго» (w14 d)
        sound("door");
        co_await sfx("скр-р-р", Point { 0.22f, 0.78f });   // on the door panels left of the lock, off the key and its tag (w14 d)
        co_await narrate("Ключ идёт туго.", Point { 0.17f, 0.27f }, 0.26f);   // on the door left of the lock, off the key and his hand (w14 d)
        panel({ .rect = { 0, 0.24f, 1, 0.76f }, .bg = img::ch5::door_open, .focus = { 0.5f, 0.5f } });
        if (std::holds_alternative<ch5::DoorTold>(door)) co_await papik(Say { .text = "Заходи. Только ничего не трогай. Пока.", .at = Point { 0.55f, 0.84f }, .width = 0.24f, .tailAt = Point { 0.55f, 1.05f } });   // on the parquet, off the lipstick cup by the bed (w20 d)   // layout pass 1: wider and higher, it ran out of the panel bottom; a column, not the wide English oval (w14 d)
        else co_await beat();   // the room alone, a click on it (Story.NoPanelIsLostAtThePageTurn)
    }
    co_return door;
}

}   // namespace story

KN_SANDBOX(ch5_key) {
    story::Ledger L;
    co_await story::ch5Key(L);
}
