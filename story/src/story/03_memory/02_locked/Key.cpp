// 5.2 «Ключ»: the old copper key on his ring, the guest room he walks past faster. «а там что?» ⭐ the door.
#include "story/02_world/04_care/Scenes.h"
#include "story/03_memory/02_locked/Images.h"

using namespace kn;

namespace story {

namespace {

/// The head of the key in key_lock (image fractions): turned round its middle.
constexpr Rect KEY_HEAD { 0.46f, 0.41f, 0.16f, 0.16f };

/// «Не твоё дело»: she walks off, washes one cup all day; in the morning he finds her asleep at the door, covers her with
/// the plaid and takes out the key; the keys wake her. Three pages: it was one page with six captions (author 2026-12-01).
Scene<> notYourBusiness() {
    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::locked::door_hall_day, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "не твоё дело.", .at = Point { 0.83f, 0.15f }, .width = 0.26f, .tailAt = Point { 1, 0.15f } });   // he is the camera behind her: to the frame edge
    co_await kuni(Say { .text = "ок.", .at = Point { 0.45f, 0.675f }, .tailAt = Point { 0.625f, 0.4625f } });
    // she walks off: a click on her back, the sink is the next frame
    panel({ .rect = { 0.5f, 0.4f, 0.5f, 0.6f }, .bg = img::locked::kuni_walks_away, .focus = { 0.5f, 0.45f }, .zoom = 1.4f, .ignoreValidationErrors = true });
    co_await beat();
    panel({ .rect = { 0, 0.4f, 0.5f, 0.6f }, .bg = img::locked::kuni_wash_cup, .focus = { 0.45f, 0.45f } });
    sound("dishes");
    co_await sfx("шшш", Point { 0.2f, 0.42f });   // at the tap
    co_await narrate("Одну и ту же чашку. Очень долго.", Point { 0.25f, 0.85f }, 0.4f);

    page(Transition::FADE);   // the night passes
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::locked::kuni_at_door, .focus = { 0.5f, 0.5f } });
    fx(Fx::VIGNETTE);
    // co_await narrate("Утром она сидит у той двери. Спит.", Point { 0.2f, 0.15f }, 0.3f);
    panel({ .rect = { 0.5f, 0.4f, 0.5f, 0.3f }, .bg = img::locked::kuni_at_door, .focus = { 0.8f, 0.6f }, .zoom = 1.8f });   // on her: at 0.5 the frame was an empty corridor
    co_await papik(Say { .text = "Всю ночь, что ли", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.2f }, .width = 0.4f, .tailAt = Point { -0.05f, 0.1f } });   // he stands left of the frame
    // the mirror of her plaid on his door handle (ch3 Nika, ch5 Nika): now he covers her (EDITS «Романтическая ветка»: «зеркальные жесты»)
    panel({ .rect = { 0, 0.4f, 0.5f, 0.3f }, .bg = img::locked::plaid_cover, .focus = { 0.5f, 0.5f } });
    co_await narrate("Тот самый плед, с ручки.", Point { 0.35f, 0.88f }, 0.4f);
    // the ring out of his pocket, not the palm of the kitchen and of the question again (Story.NoFrameIsStuckForThreePages)
    panel({ .rect = { 0.5f, 0.7f, 0.5f, 0.3f }, .bg = img::locked::key_pocket, .focus = { 0.45f, 0.5f } });
    sound("keys");
    co_await sfx("клац", Point { 0.3f, 0.3f });
    panel({ .rect = { 0, 0.7f, 0.5f, 0.3f }, .bg = img::locked::kuni_at_door_wake, .focus = { 0.85f, 0.62f }, .zoom = 1.8f, .ignoreValidationErrors = true });
    co_await beat();
}

/// «Открыть молча»: he turns the key, opens the door and steps back to the wall, he does not look in.
Scene<> openAndStepAway() {
    page();
    // ✋ the player turns the key himself (kn::interact): half a turn, tight; the room is on the next frame
    panel({ .rect = { 0.6f, 0, 0.4f, 0.45f }, .bg = img::locked::key_lock_dark, .focus = { 0.5f, 0.5f } });
    co_await interact(gesture::Stir { .zone = KEY_HEAD, .turns = 0.5f, .frames = { img::locked::key_lock_turned_dark }, .sound = "key_turn" }, "провернуть ключ");
    panel({ .rect = { 0, 0, 0.6f, 0.45f }, .bg = img::locked::door_open, .focus = { 0.5f, 0.5f } });
    sound("door");
    co_await sfx("скр-р-р", Point { 0.6f, 0.85f });

    // he by the wall, she in the doorway (author 2026-12-01: «Он открывает дверь и отходит к стене» was a caption); her
    // question on her frame, his answer on his
    panel({ .rect = { 0.5f, 0.45f, 0.5f, 0.55f }, .bg = img::locked::papik_wall, .focus = { 0.8f, 0.5f }, .zoom = 1.8f });
    co_await kuni(Say { .text = "а ты?", .at = Point { 0.3f, 0.15f }, .tailAt = Point { 0.5f, 0.3f } });
    panel({ .rect = { 0, 0.45f, 0.5f, 0.55f }, .bg = img::locked::papik_wall, .focus = { 0.17f, 0.5f }, .zoom = 1.8f });
    co_await papik(Say { .text = "Иди. Я тут постою.", .at = Point { 0.45f, 0.6f }, .width = 0.6f, .tailAt = Point { 0.525f, 0.325f } });
}

/// «Открыть и рассказать» / «Не твоё дело»: the key turned by the player, the door, him on the threshold.
Scene<> openFromThreshold(bool told) {
    page();
    panel({ .rect = { 0.6f, 0, 0.4f, 0.4f }, .bg = img::locked::key_lock_dark, .focus = { 0.5f, 0.5f } });
    co_await interact(gesture::Stir { .zone = KEY_HEAD, .turns = 0.5f, .frames = { img::locked::key_lock_turned_dark }, .sound = "key_turn" }, "провернуть ключ");
    panel({ .rect = { 0, 0, 0.6f, 0.4f }, .bg = img::locked::door_open, .focus = { 0.5f, 0.5f } });
    sound("door");
    co_await sfx("скр-р-р", Point { 0.6f, 0.85f });
    // he stays on the corridor side of the threshold: the room is hers today
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::locked::papik_threshold, .focus = { 0.5f, 0.45f } });
    if (told) co_await papik(Say { .text = "Заходи. Только ничего не трогай. Пока.", .at = Point { 0.55f, 0.2f }, .width = 0.22f, .tailAt = Point { 0.7f, 0.2875f } });   // on the white door, beside his head
    else co_await beat();
}

}   // namespace

Scene<memory::locked::Door> ch5Key(Ledger& L) {
    // the mekuri-goma: the key on the table is his answer (author 2026-12-01: it was a caption over the key)
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::locked::key_table, .focus = { 0.5f, 0.5f } });
    co_await sfx("бряк", Point { 0.3f, 0.6f });
    co_await narrate("Ключ он носит отдельно от остальных.", Point { 0.85f, 0.15f }, 0.26f);
    co_await narrate("Носит. Но ни разу им не открыл.", Point { 0.15f, 0.2f }, 0.26f);
    // the way up, not a cut from the breakfast to her at the door: she runs ahead, he drags behind
    panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::locked::stairs_up, .focus = { 0.5f, 0.5f } });
    co_await sfx("топ-топ", Point { 0.75f, 0.2f });

    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::locked::door_hall_day, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });
    co_await beat();   // she at the door first, her palm on it
    panel({ .rect = { 0.5f, 0.45f, 0.5f, 0.55f }, .bg = img::locked::door_hall_day, .focus = { 0.8405f, 0.5674f }, .zoom = 2.6746f, .ignoreValidationErrors = true });
    co_await beat();
    // co_await kuni("а там что?");
    panel({ .rect = { 0, 0.45f, 0.5f, 0.55f }, .bg = img::locked::key, .focus = { 0.45f, 0.44f }, .zoom = 1.8f });
    co_await papik(Say { .text = "Комната Веры. Всё как при ней.", .kind = BubbleKind::THOUGHT, .at = Point { 0.4f, 0.2f }, .width = 0.6f, .tailAt = Point { 0.2f, 0.6f } });
    music("tension");

    // later lines read this choice via world::care::Result::toldAboutVera()
    auto door = co_await choose<memory::locked::Door>(L, {
        { .text = "Открыть и рассказать про Веру", .pick = memory::locked::DoorTold {} },
        { .text = "«Не твоё дело»", .pick = memory::locked::DoorNotYours {} },
        { .text = "Открыть молча, ничего не объясняя", .pick = memory::locked::DoorSilent {} },
    });

    if (std::holds_alternative<memory::locked::DoorNotYours>(door)) co_await notYourBusiness();
    if (std::holds_alternative<memory::locked::DoorSilent>(door)) co_await openAndStepAway();
    else co_await openFromThreshold(std::holds_alternative<memory::locked::DoorTold>(door));
    co_return door;
}

}   // namespace story

KN_SANDBOX(ch5_key) {
    story::Ledger L;
    co_await story::ch5Key(L);
}
