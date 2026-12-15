// 5.5 «Мытьё головы» 🔥📚: he kneels at the bathtub, she washes his hair from behind. The camera stays on water,
// fingers, his closed eyes, her tail. ⭐ Ch5Hair: отступить / подразнить / остаться / тормоз («остаться» hidden at
// daughter ≥ stayBlockedDaughter).
#include "story/02_world/04_care/Scenes.h"
#include "story/Achievements.h"
#include "story/02_world/05_second_week/Images.h"

using namespace kn;

namespace story {

namespace {

/// The lower frame of the answer page: the towel on his head (the branch's last beat goes here, not into a crowd above).
/// The towel and his head are in the crop (wave 2 D: «прилетает ему на голову» stood on her and the jug, his head cut off);
/// `alone`: she has walked out, the crop leaves her out of it.
void towelFrame(bool alone = false) {
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::second_week::towel_head_bare, .focus = alone ? Point { 0.66f, 0.4f } : Point { 0.5f, 0.4f },
            .zoom = alone ? 1.9f : 1.15f });
}

Scene<> stepBack() {
    co_await papik(Say { .text = "Всё. Дальше я сам.", .at = Point { 0.8615f, 0.14f }, .tailAt = Point { 0.7683f, 0.416f } });
    // the frame above is bath_kneel: she stands apart with the jug (wave 2 D: «забирает кувшин» while the jug stayed in her hands)
    // the rinse is heard, her silence is the empty floor between his line and the throw (was «Смывает пену. Отходит. Молчит.», full-w1)
    co_await sfx("шшш", Point { 0.14f, 0.86f });
    // the throw itself, then where it landed (wave 3 D: on towel_head alone it lay on him already, she held the jug, nothing flew)
    panel({ .rect = { 0.4f, 0.5f, 0.6f, 0.5f }, .bg = img::second_week::towel_throw_bare, .focus = { 0.6241f, 0.4049f }, .zoom = 1.8112f });
    co_await sfx("шлёп", Point { 0.32f, 0.42f });   // up and left: the English «THWAP» lay on his brow (w34 c p82)   // between her hand and his head (wave 7 D: the throw had no sound)
    panel({ .rect = { 0, 0.5f, 0.4f, 0.5f }, .bg = img::second_week::towel_head_bare, .focus = { 0.7f, 0.4f } });
}

Scene<> tease() {
    co_await papik(Say { .text = "Ты специально?", .at = Point { 0.85f, 0.15f }, .tailAt = Point { 0.7683f, 0.416f } });
    co_await kuni(Say { .text = "что специально?", .at = Point { 0.575f, 0.225f }, .tailAt = Point { 0.35f, 0.2375f } });
    co_await papik(Say { .text = "…ничего", .at = Point { 0.475f, 0.425f }, .tailAt = Point { 0.6625f, 0.4125f } });
    co_await sfx("хи", Point { 0.325f, 0.525f });
    towelFrame();
    co_await kuni(Say { .text = "Специально.", .kind = BubbleKind::WHISPER, .at = Point { 0.113f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.3f, 0.2125f } });
}

Scene<> stay() {
    // his closed eyes are on the frame above; «дольше, чем нужно» is the candle burnt down on the sill under her hands
    // (were «Он ничего не говорит. Закрывает глаза.» and «Она моет дольше…», full-w1)
    panel({ .rect = { 0, 0.34f, 1, 0.3f }, .bg = img::second_week::bath_wash_long, .focus = { 0.47f, 0.3f }, .zoom = 1.8f, .ignoreValidationErrors = true });   // closer: the candle stub and her blush, not the frame above again
    co_await beat();
}

/// «тормоз» takes a lower first frame: the bottom row needs the room for «Он сам сушит голову…» (author 2026-12-02)
constexpr float BRAKE_TOP = 0.42f;

Scene<> brake() {
    co_await papik(Say { .text = "Ты не устала? Давай я сам, тебе ж тяжело.", .at = Point { 0.8466f, 0.1598f }, .tailAt = Point { 0.7683f, 0.416f } });
    co_await narrate("Её пальцы останавливаются.", Point { 0.14f, 0.3f }, 0.24f);   // on the wall left, clearly below his line: on the lower first frame at 0.56 it lay on her face
    // she pushes the jug into his hands and walks out: drawn, not told («Она молча отдаёт ему кувшин. Выходит.», full-w1);
    // her shout over her shoulder on the way out, over the window between them, the tail to her
    panel({ .rect = { 0, BRAKE_TOP, 1, 0.3f }, .bg = img::second_week::jug_handoff_bare, .focus = { 0.45f, 0.4f } });
    co_await kuni(Say { .text = "бля, ну ты и тормоз", .kind = BubbleKind::SHOUT, .at = Point { 0.42f, 0.27f }, .width = 0.25f, .tailAt = Point { 0.27f, 0.2f } });   // on the window between them, off his face: a narrow shout grew up into the frame above
    // the corridor she left by, empty: she is gone, the pause before he is alone (no «Это уже из коридора.»)
    panel({ .rect = { 0.4f, BRAKE_TOP + 0.3f, 0.6f, 1 - BRAKE_TOP - 0.3f }, .bg = img::second_week::corridor_empty, .focus = { 0.5f, 0.45f }, .ignoreValidationErrors = true });
    co_await beat();
    // he alone with the towel: she is gone, so she stays out of the crop (on the wide row she stood there with the jug)
    panel({ .rect = { 0, BRAKE_TOP + 0.3f, 0.4f, 1 - BRAKE_TOP - 0.3f }, .bg = img::second_week::towel_head_bare, .focus = { 0.72f, 0.42f }, .zoom = 2.2f });
}

}   // namespace

Scene<world::second_week::Hair> ch5HairWash(Ledger& L) {
    music("tender");
    page(Transition::FADE);   // time passes (w15: третий день)
    // she alone with the jug: the order comes before he is on his knees (wave 2 D: he knelt before «на колени», his «Чё?»
    // had its tail on her); his answer is that he obeys, in the next frame
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::second_week::bath_kneel_bare, .focus = { 0.3f, 0.22f }, .zoom = 2.f });   // her face in the frame: the order is hers
    // co_await narrate("Третий день он не моется. Сам этого не замечает. Замечает она.", Point { 0.84f, 0.3f }, 0.32f);   // wider: the narrow column ran off the page top (layout pass 1)
    // she orders only someone close (Thresholds::bathOrderBond); a near stranger she offers it, and his kneeling in the next
    // frame is his own yes (the real Kuni's cool line, 2026-12-08)
    KN_IF(L.bonds.papikBondToKuni >= Thresholds::bathOrderBond) {
        co_await kuni(Say { .text = "на колени. к ванной.", .at = Point { 0.375f, 0.375f }, .tailAt = Point { 0.56f, 0.42f } });
        co_await kuni(Say { .text = "голову мыть будем", .at = Point { 0.325f, 0.8263f }, .join = true, .tailAt = Point { 0.3875f, 0.4625f } });   // deeper into the first: touching at one point the chain read as two outlines (w31 c p78)
    } else {
        co_await kuni(Say { .text = "помыться не хочешь?", .at = Point { 0.375f, 0.375f }, .tailAt = Point { 0.56f, 0.42f } });
        co_await kuni(Say { .text = "я помогу, если надо. но решай сам.", .at = Point { 0.325f, 0.8263f }, .join = true, .tailAt = Point { 0.3875f, 0.4625f } });
    }

    panel({ .rect = { 0, 0.3f, 1, 0.42f }, .bg = img::second_week::bath_kneel_bare, .focus = { 0.5f, 0.5f } });
    fx(Fx::DOTS);
    co_await sfx("шшш", Point { 0.86f, 0.1f });   // the warm water is heard, not told (w1c, mangaka §1); top right, before his obeying
    // he kneels: the frame shows it, the water is heard (was «Он почему-то слушается.», full-w1)

    // her fingers in his hair are the whole frame: the massage is seen, a silent beat (w1c, mangaka §1)
    panel({ .rect = { 0, 0.72f, 1, 0.28f }, .bg = img::second_week::fingers_hair, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    co_await beat();

    page();
    // she is right behind him now (wave 2 D: on bath_kneel she stood apart while the text said she massages)
    panel({ .rect = { 0.45f, 0, 0.55f, 0.36f }, .bg = img::second_week::bath_wash_lean_close, .focus = { 0.5007f, 0.6392f }, .zoom = 1.7567f });   // close-up of its own (ArtDensityTest): the piece is wider than the panel, gemini refused the torso alone
    // her apron against his bare back stays in the crop (the author: «в картинке не видно»); both boxes on the floor,
    // right then left, off the two of them
    // his thought, not the narrator (was «Что-то мягкое касается его спины. Слегка.», full-w1)
    co_await papik(Say { .text = "…мягкое?", .kind = BubbleKind::THOUGHT, .at = Point { 0.6f, 0.7f }, .width = 0.2f, .tailAt = Point { 0.9625f, 0.6125f } });
    // co_await narrate("Она не замечает. Или замечает.", Point { 0.22f, 0.88f }, 0.4f);

    panel({ .rect = { 0, 0, 0.45f, 0.36f }, .bg = img::second_week::tail_sway_bare, .focus = { 0.5f, 0.5f } });

    panel({ .rect = { 0, 0.36f, 1, 0.34f }, .bg = img::second_week::fingers_hair, .focus = { 0.45f, 0.5f }, .zoom = 1.6f });
    fx(Fx::FOCUS);
    co_await papik(Say { .text = "Держи лицо", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.12f }, .width = 0.14f, .tailAt = Point { 0.29f, 0.5f } });   // by his own face, in front of it (her hands are on the right)   // a column, not a strip (w20 c)
    co_await papik(Say { .text = "Держи лицо. Держи лицо.", .kind = BubbleKind::THOUGHT, .at = Point { 0.1f, 0.3f }, .join = true, .width = 0.18f, .noTail = true });   // one cloud with the first: 10 px apart they were two outlines (w20 c letterer)   // under the first, over his brow: at 0.78 it lay on his nose (reader review w11 c, both)

    // her hands in his hair while she asks (wave 2 D: on bath_kneel she stood at the basin with the jug): her fingers closer
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::second_week::bath_wash_lean, .focus = { 0.62f, 0.28f }, .zoom = 1.7f });   // her sly smile over his foam
    co_await kuni(Say { .text = "чё напрягся-то?", .at = Point { 0.775f, 0.1741f }, .tailAt = Point { 0.4875f, 0.35f } });   // left of her face, away from his

    const auto stayAllowed = KN_WHY(L.bonds.papikPerceivesKuniAsDaughter < Thresholds::stayBlockedDaughter);
    // by his foamy head, lower than her question: read after it
    if (!stayAllowed) co_await papik(Say { .text = "…иди спать, киса. Это ж ребёнок. Почти.", .kind = BubbleKind::THOUGHT, .at = Point { 0.85f, 0.6f }, .width = 0.28f, .tailAt = Point { 0.76f, 0.7f } });

    auto hair = co_await choose<world::second_week::Hair>(L, {
        { .text = "Отступить", .pick = world::second_week::HairBack {} },
        { .text = "Подразнить", .pick = world::second_week::HairTease {} },
        { .text = "Остаться", .pick = world::second_week::HairStay {}, .visible = stayAllowed, .crossedOut = true },   // blocked: struck through (docs/MECHANICS.md §2)
        { .text = "«Ты не устала? Давай я сам, тебе ж тяжело»", .pick = world::second_week::HairBrake {} },
    });
    // backed off in every scene on the edge before, and now this
    if (std::holds_alternative<world::second_week::HairBrake>(hair) && !L.broken.has(Habit::DENSE)) achievement(achievements::DENSE);

    page();
    // «она моет дольше» on her hands in his hair; the other answers have her step back from him (bath_kneel)
    const bool stays = std::holds_alternative<world::second_week::HairStay>(hair);
    // «тормоз»: her fingers are still in his hair when he says «давай я сам» (they stop on this frame); the jug comes after
    const bool brakes = std::holds_alternative<world::second_week::HairBrake>(hair);
    panel({ .rect = { 0, 0, 1, brakes ? BRAKE_TOP : stays ? 0.34f : 0.5f }, .bg = stays || brakes ? img::second_week::bath_wash_lean : img::second_week::bath_kneel_bare, .focus = { 0.5f, 0.45f }, .zoom = stays ? 1.f : 1.2f });
    co_await match(hair,
                   [](world::second_week::HairStay) { return stay(); },
                   [](world::second_week::HairTease) { return tease(); },
                   [](world::second_week::HairBack) { return stepBack(); },
                   [](world::second_week::HairBrake) { return brake(); });

    if (stays) {
        panel({ .rect = { 0, 0.64f, 1, 0.36f }, .bg = img::second_week::towel_reverse_bare, .focus = { 0.5f, 0.45f } });   // three rows: wash, much later, the towel
        co_await narrate("Потом она сушит ему волосы полотенцем. Как он ей — в первую ночь, у камина.", Point { 0.867f, 0.317f }, 0.225f);
        // each tail on its own speaker: she stands on the left, he sits under the towel in the middle (layout pass 1: the
        // two tails were crossed, hers on his head and his on her); hers over both heads, his under it on his chest: the
        // passed zone
        co_await kuni(Say { .text = "не дёргайся", .at = Point { 0.5f, 0.1f }, .width = 0.225f, .tailAt = Point { 0.4392f, 0.2577f } });
        co_await papik(Say { .text = "Сам не дёргайся", .at = Point { 0.5f, 0.63f }, .tailAt = Point { 0.558f, 0.484f } });
    } else if (!std::holds_alternative<world::second_week::HairTease>(hair)) {   // tease: towelFrame() shows the towel on his head itself   // the narrow frame of him with the towel: wide and low on the floor, off his bare back (w31 c p81)
        // the towel on his head and the water on his back are drawn (towel_head_bare): a click to look, no caption
        if (std::holds_alternative<world::second_week::HairBrake>(hair)) co_await narrate("Он сам сушит голову. Неловко, полотенце всё время сползает.", Point { 0.5f, 0.87f }, 0.9f);
        else co_await beat();
    }
    co_return hair;
}

}   // namespace story

KN_SANDBOX(ch5_hair) {
    story::Ledger L;
    co_await story::ch5HairWash(L);
}
// Kuni was here 😸

// she is close to him (papikBondToKuni ≥ bathOrderBond): «на колени. к ванной.»
KN_SANDBOX(ch5_hair_close) {
    story::Ledger L;
    L.bonds.papikBondToKuni = story::Thresholds::bathOrderBond;
    co_await story::ch5HairWash(L);
}
