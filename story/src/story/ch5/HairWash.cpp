// 5.5 «Мытьё головы» 🔥📚: he kneels at the bathtub, she washes his hair from behind. The camera stays on water,
// fingers, his closed eyes, her tail. ⭐ Ch5Hair: отступить / подразнить / остаться / тормоз («остаться» hidden at
// daughter ≥ stayBlockedDaughter).
#include "Scenes.h"
#include "story/Achievements.h"
#include "story/images/Ch5.h"
#include "story/images/Edge.h"

using namespace kn;

namespace story {

namespace {

/// The lower frame of the answer page: the towel on his head (the branch's last beat goes here, not into a crowd above).
/// The towel and his head are in the crop (wave 2 D: «прилетает ему на голову» stood on her and the jug, his head cut off);
/// `alone`: she has walked out, the crop leaves her out of it.
void towelFrame(bool alone = false) {
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch5::towel_head_bare, .focus = alone ? Point { 0.66f, 0.4f } : Point { 0.5f, 0.4f },
            .zoom = alone ? 1.9f : 1.15f });
}

Scene<> stepBack() {
    co_await papik(Say { .text = "Всё. Дальше я сам.", .at = Point { 0.8615f, 0.14f }, .tailAt = Point { 0.7683f, 0.416f } });
    // the frame above is bath_kneel: she stands apart with the jug (wave 2 D: «забирает кувшин» while the jug stayed in her hands)
    co_await narrate("Смывает пену. Отходит. Молчит.", Point { 0.15f, 0.875f });
    // the throw itself, then where it landed (wave 3 D: on towel_head alone it lay on him already, she held the jug, nothing flew)
    panel({ .rect = { 0.4f, 0.5f, 0.6f, 0.5f }, .bg = img::ch5::towel_throw_bare, .focus = { 0.6241f, 0.4049f }, .zoom = 1.8112f });
    co_await sfx("шлёп", Point { 0.32f, 0.42f });   // up and left: the English «THWAP» lay on his brow (w34 c p82)   // between her hand and his head (wave 7 D: the throw had no sound)
    panel({ .rect = { 0, 0.5f, 0.4f, 0.5f }, .bg = img::ch5::towel_head_bare, .focus = { 0.7f, 0.4f } });
}

Scene<> tease() {
    co_await papik(Say { .text = "Ты специально?", .at = Point { 0.85f, 0.15f }, .tailAt = Point { 0.7683f, 0.416f } });
    co_await kuni(Say { .text = "что специально?", .at = Point { 0.575f, 0.225f }, .tailAt = Point { 0.35f, 0.2375f } });
    co_await papik(Say { .text = "…ничего", .at = Point { 0.475f, 0.425f }, .tailAt = Point { 0.6625f, 0.4125f } });
    co_await sfx("хи", Point { 0.325f, 0.525f });
    towelFrame();
    co_await kuni(Say { .text = "Специально.", .kind = BubbleKind::THOUGHT, .at = Point { 0.55f, 0.15f }, .width = 0.2f, .tailAt = Point { 0.375f, 0.1875f } });
}

Scene<> stay() {
    co_await narrate("Он ничего не говорит. Закрывает глаза.", Point { 0.8699f, 0.146f });
    co_await narrate("Она моет дольше, чем нужно. Намного дольше.", Point { 0.1251f, 0.1725f });
}

Scene<> brake() {
    co_await papik(Say { .text = "Ты не устала? Давай я сам, тебе ж тяжело.", .at = Point { 0.8466f, 0.1598f }, .tailAt = Point { 0.7683f, 0.416f } });
    co_await narrate("Пауза. Её пальцы останавливаются.", Point { 0.5602f, 0.146f });
    co_await narrate("Она молча отдаёт ему кувшин. Выходит.", Point { 0.1218f, 0.146f });
    // her shout on the corridor she left by, not on his frame without her (she stood cut out of towel_head)
    panel({ .rect = { 0.4f, 0.5f, 0.6f, 0.5f }, .bg = img::edge::corridor_empty, .focus = { 0.5f, 0.45f } });
    co_await kuni(Say { .text = "бля, ну ты и тормоз", .kind = BubbleKind::SHOUT, .at = Point { 0.5f, 0.2f }, .tailAt = Point { 0.5f, 0.42f } });   // from down the corridor
    co_await narrate("Это уже из коридора.", Point { 0.5f, 0.88f });
    panel({ .rect = { 0, 0.5f, 0.4f, 0.5f }, .bg = img::ch5::towel_head_bare, .focus = { 0.7f, 0.4f } });   // he alone with the towel: the next line is his
}

}   // namespace

Scene<ch5::Hair> ch5HairWash(Ledger& L) {
    music("tender");
    page(Transition::FADE);   // time passes (w15: третий день)
    // she alone with the jug: the order comes before he is on his knees (wave 2 D: he knelt before «на колени», his «Чё?»
    // had its tail on her); his answer is that he obeys, in the next frame
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::ch5::bath_kneel_bare, .focus = { 0.3f, 0.22f }, .zoom = 2.f });   // her face in the frame: the order is hers
    co_await narrate("Третий день он не моется. Сам этого не замечает. Замечает она.", Point { 0.84f, 0.3f }, 0.32f);   // wider: the narrow column ran off the page top (layout pass 1)
    co_await kuni(Say { .text = "на колени. к ванной.", .at = Point { 0.375f, 0.375f }, .tailAt = Point { 0.56f, 0.42f } });
    co_await kuni(Say { .text = "голову мыть будем", .at = Point { 0.325f, 0.8263f }, .join = true, .tailAt = Point { 0.3875f, 0.4625f } });   // deeper into the first: touching at one point the chain read as two outlines (w31 c p78)

    panel({ .rect = { 0, 0.3f, 1, 0.42f }, .bg = img::ch5::bath_kneel_bare, .focus = { 0.5f, 0.5f } });
    fx(Fx::DOTS);
    co_await narrate("Тёплая вода.", Point { 0.86f, 0.1f });   // the water first (top right), his obeying after (low left): level, the right one was read first (w27 p76)
    co_await narrate("Он почему-то слушается.", Point { 0.58f, 0.24f });

    panel({ .rect = { 0, 0.72f, 1, 0.28f }, .bg = img::ch5::fingers_hair, .focus = { 0.5f, 0.5f } });
    co_await narrate("Она не моет. Она массирует. Медленно.", Point { 0.8474f, 0.4543f });

    page();
    // she is right behind him now (wave 2 D: on bath_kneel she stood apart while the text said she massages)
    panel({ .rect = { 0.45f, 0, 0.55f, 0.36f }, .bg = img::ch5::bath_wash_lean_close, .focus = { 0.5007f, 0.6392f }, .zoom = 1.7567f });   // close-up of its own (ArtDensityTest): the piece is wider than the panel, gemini refused the torso alone
    // her apron against his bare back stays in the crop (the author: «в картинке не видно»); both boxes on the floor,
    // right then left, off the two of them
    co_await narrate("Что-то мягкое касается его спины. Слегка.", Point { 0.725f, 0.775f }, 0.44f);
    // co_await narrate("Она не замечает. Или замечает.", Point { 0.22f, 0.88f }, 0.4f);

    panel({ .rect = { 0, 0, 0.45f, 0.36f }, .bg = img::ch5::tail_sway_bare, .focus = { 0.5f, 0.5f } });

    panel({ .rect = { 0, 0.36f, 1, 0.34f }, .bg = img::ch5::fingers_hair, .focus = { 0.45f, 0.5f }, .zoom = 1.6f });
    fx(Fx::FOCUS);
    co_await papik(Say { .text = "Держи лицо", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.12f }, .width = 0.14f, .tailAt = Point { 0.29f, 0.5f } });   // by his own face, in front of it (her hands are on the right)   // a column, not a strip (w20 c)
    co_await papik(Say { .text = "Держи лицо. Держи лицо.", .kind = BubbleKind::THOUGHT, .at = Point { 0.1f, 0.3f }, .join = true, .width = 0.18f, .noTail = true });   // one cloud with the first: 10 px apart they were two outlines (w20 c letterer)   // under the first, over his brow: at 0.78 it lay on his nose (reader review w11 c, both)

    // her hands in his hair while she asks (wave 2 D: on bath_kneel she stood at the basin with the jug): her fingers closer
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::ch5::bath_wash_lean, .focus = { 0.62f, 0.28f }, .zoom = 1.7f });   // her sly smile over his foam
    co_await kuni(Say { .text = "чё напрягся-то?", .at = Point { 0.775f, 0.1741f }, .tailAt = Point { 0.4875f, 0.35f } });   // left of her face, away from his

    const bool stayAllowed = L.bonds.papikPerceivesKuniAsDaughter < Thresholds::stayBlockedDaughter;
    // by his foamy head, lower than her question: read after it
    if (!stayAllowed) co_await papik(Say { .text = "…иди спать, киса. Это ж ребёнок. Почти.", .kind = BubbleKind::THOUGHT, .at = Point { 0.85f, 0.6f }, .width = 0.28f, .tailAt = Point { 0.76f, 0.7f } });

    auto hair = co_await choose<ch5::Hair>(L, {
        { .text = "Отступить", .pick = ch5::HairBack {} },
        { .text = "Подразнить", .pick = ch5::HairTease {} },
        { .text = "Остаться", .pick = ch5::HairStay {}, .visible = stayAllowed, .crossedOut = true },   // blocked: struck through (docs/MECHANICS.md §2)
        { .text = "«Ты не устала? Давай я сам, тебе ж тяжело»", .pick = ch5::HairBrake {} },
    });
    // backed off in every scene on the edge before, and now this
    if (std::holds_alternative<ch5::HairBrake>(hair) && !L.broken.has(Habit::DENSE)) achievement(achievements::DENSE);

    page();
    // «она моет дольше» on her hands in his hair; the other answers have her step back from him (bath_kneel)
    const bool stays = std::holds_alternative<ch5::HairStay>(hair);
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = stays ? img::ch5::bath_wash_lean : img::ch5::bath_kneel_bare, .focus = { 0.5f, 0.45f }, .zoom = stays ? 1.f : 1.2f });
    co_await match(hair,
                   [](ch5::HairStay) { return stay(); },
                   [](ch5::HairTease) { return tease(); },
                   [](ch5::HairBack) { return stepBack(); },
                   [](ch5::HairBrake) { return brake(); });

    if (stays) {
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch5::towel_reverse_bare, .focus = { 0.5f, 0.45f } });
        co_await narrate("Потом она сушит ему волосы полотенцем. Как он ей — в первую ночь, у камина.", Point { 0.867f, 0.317f }, 0.225f);
        // each tail on its own speaker: she stands on the left, he sits under the towel in the middle (layout pass 1: the
        // two tails were crossed, hers on his head and his on her); hers over both heads, his under it on his chest: the
        // passed zone
        co_await kuni(Say { .text = "не дёргайся", .at = Point { 0.5f, 0.1f }, .width = 0.225f, .tailAt = Point { 0.4392f, 0.2577f } });
        co_await papik(Say { .text = "Сам не дёргайся", .at = Point { 0.5f, 0.63f }, .tailAt = Point { 0.558f, 0.484f } });
    } else if (std::holds_alternative<ch5::HairTease>(hair)) {   // towelFrame(), the whole row: left of and under «Специально»
        co_await narrate("Полотенце на голове. Вода капает по голой спине.", Point { 0.3615f, 0.78f });
    } else {   // the narrow frame of him with the towel: wide and low on the floor, off his bare back (w31 c p81)
        co_await narrate(std::holds_alternative<ch5::HairBrake>(hair)
                             ? "Он сам сушит голову. Неловко, полотенце всё время сползает."
                             : "Полотенце на голове. Вода капает по голой спине.", Point { 0.5f, 0.87f }, 0.9f);
    }
    co_return hair;
}

}   // namespace story

KN_SANDBOX(ch5_hair) {
    story::Ledger L;
    co_await story::ch5HairWash(L);
}
// Kuni was here 😸
