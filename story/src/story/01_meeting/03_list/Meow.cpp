// 2.4 «Мяу» 🔥: the rituals («мяу» — «мяу», «кс кс кс» — «мяу?)») and movie night, her ear under his hand.
// «мяу» and «кс кс кс» work from now on, always: chapter 6 checks them on the Second.
#include "Common.h"
#include "story/Achievements.h"
#include "story/01_meeting/03_list/Images.h"

using namespace kn;

namespace story {

Scene<meeting::list::Ear> ch2Meow(Ledger& L, const meeting::rain::Result& ch1) {
    music("tender");
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0.4f, 0, 0.6f, 0.34f }, .bg = img::list::cs_corner, .focus = { 0.5f, 0.4f }, .zoom = 1.3f });
    co_await narrate("Ночью он работает. Глаз от ноутбука не поднимает:", Point { 0.325f, 0.2f });
    co_await papik(Say { .text = "мяу", .at = Point { 0.2f, 0.725f }, .tailAt = Point { 0.4625f, 0.575f } });   // a bit lower: it touched the caption (layout pass 2)
    // the whole kitchen, she small in it: at zoom 1.7 the burst under her face lay on all of her below the chin (w26b p. 24)
    panel({ .rect = { 0, 0, 0.4f, 0.34f }, .bg = img::list::kitchen_jab_night, .focus = { 0.5f, 0.4f } });
    co_await kuni({ .text = "мяу", .kind = BubbleKind::SHOUT, .at = Point { 0.5f, 0.8f }, .width = 0.5f, .tailAt = Point { 0.4875f, 0.5125f } });   // below her, on the counter: under her face its tail crossed the frame from the corner
    co_await narrate("Из кухни. Сразу.", Point { 0.3f, 1.07f });   // inside the page, under the burst: at x 0.15 it was cut by the page edge and lay on the English burst (layout pass 1)

    panel({ .rect = { 0, 0.34f, 1, 0.3f }, .bg = img::list::cs_corner, .focus = { 0.5f, 0.45f } });
    co_await narrate("Через час. Через три. Каждый раз она отвечает.", Point { 0.8573f, 0.251f });
    co_await papik(Say { .text = "Проверка связи. Связь есть.", .kind = BubbleKind::THOUGHT, .at = Point { 0.3092f, 0.65f }, .tailAt = Point { 0.5125f, 0.5375f } });

    panel({ .rect = { 0.5f, 0.64f, 0.5f, 0.36f }, .bg = img::list::cs_corner, .focus = { 0.5f, 0.4f }, .zoom = 1.5f });
    co_await papik(Say { .text = "кс кс кс", .at = Point { 0.6f, 0.12f }, .tailAt = Point { 0.75f, 0.3125f } });
    panel({ .rect = { 0.05f, 0.64f, 0.45f, 0.36f }, .bg = img::list::name_run_night, .focus = { 0.5f, 0.45f }, .zoom = 1.5f });
    co_await kuni(Say { .text = "мяу?)", .at = Point { 0.675f, 0.15f }, .tailAt = Point { 0.5375f, 0.4125f } });
    co_await narrate("И приходит. Даже когда злится. Особенно когда злится.", Point { 0.1f, 0.6456f }, 0.525f);   // at the bottom, clearly under «мяу?)»: the tall column beside it was level with it and lay on her face (layout pass 2)

    page(Transition::FADE);   // time passes (w15: назавтра вечером кино)
    panel({ .rect = { 0, 0, 0.825f, 0.55f }, .bg = img::list::ear_scratch, .focus = { 0.5f, 0.45f } });
    co_await narrate("Назавтра вечером кино. С ноутбука.", Point { 1.0748f, 0.11f });
    co_await narrate("Тот самый «прикольный» кинчик Ники. Ноут урчит почти как Куня.", Point { 1.073f, 0.495f }, 0.3f);
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::list::ear_scratch_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1196f });
    co_await narrate("Тёплое. Чуть дрожит, когда на экране кто-то кричит.", Point { 0.85f, 0.267f }, 0.25f);
    co_await papik(Say { .text = "…так. И чё мне с этим делать.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.55f }, .width = 0.225f, .tailAt = Point { 0.42f, 0.42f } });   // on the empty wall left of him: at the bottom right it lay on his shoulder (w18 b)

    auto ear = co_await pick<meeting::list::Ear>(L, {
        { .text = "(убрать руку на подлокотник)", .pick = meeting::list::EarBack {} },
        { .text = "(щёлкнуть по уху)", .pick = meeting::list::EarTease {} },
        { .text = "(почесать за ушком)", .pick = meeting::list::EarScratch {} },
    });

    page();
    if (std::holds_alternative<meeting::list::EarBack>(ear)) {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::list::ear_turned, .focus = { 0.5f, 0.4f }, .zoom = 1.4f, .ignoreValidationErrors = true });
        // co_await narrate("Он убирает руку на подлокотник.");
        // co_await narrate("Ухо поворачивается следом. Как локатор.");
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::list::ear_turned, .focus = { 0.4f, 0.5f }, .zoom = 1.6f });
        co_await kuni(Say { .text = "…", .at = Point { 0.6f, 0.35f }, .tailAt = Point { 0.66f, 0.55f } });   // above her, off his face
        co_await narrate("Так и досматривает фильм. Ухом к нему.", Point { 0.18f, 0.42f });
    } else if (std::holds_alternative<meeting::list::EarTease>(ear)) {
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::list::ear_flick, .focus = { 0.55f, 0.43f }, .zoom = 1.8f });   // lower than ear_scratch: her open mouth in the frame
        co_await sfx("щёлк", Point { 0.5f, 0.3f });
        co_await kuni(Say { .text = "ай!", .at = Point { 0.15f, 0.875f }, .tailAt = Point { 0.35f, 0.8125f } });   // low by her, off his face
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::list::ear_bite_close, .focus = { 0.5f, 0.5f } });   // both faces and the finger in her teeth: on the zoomed ear_bite his head was off the frame (author, 2026-11-30)
        // co_await narrate("Она ловит его палец зубами. Не больно. Клык, след.", Point { 0.27f, 0.1f }, 0.48f);
        // the empty wall left of him holds all three: his line by his face, her two answers lower down to her head
        co_await papik(Say { .text = "ты меня укусила", .at = Point { 0.5f, 0.13f }, .width = 0.24f, .tailAt = Point { 0.6f, 0.36f } });
        co_await kuni(Say { .text = "грызанула. теперь квиты~", .at = Point { 0.25f, 0.33f }, .width = 0.25f, .tailAt = Point { 0.31f, 0.7f } });
        co_await kuni(Say { .text = "а ты щёлкнул. я в своём праве.", .at = Point { 0.12f, 0.58f }, .join = true, .width = 0.22f, .tailAt = Point { 0.25f, 0.33f } });
    } else {
        panel({ .rect = { 0, 0, 1, 0.5f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 0.9295f } }, .bg = img::list::ear_scratch, .focus = { 0.55f, 0.35f }, .zoom = 1.8f });
        // co_await narrate("Пальцы за ухом. Медленно.", Point { 0.2194f, 0.15f });
        // ✋ the player scratches (kn::interact): she gives in to the hand, then melts; the panel stays on her shut eyes
        // (ear_scratch_bliss), ear_hearts goes on from them
        co_await interact(gesture::Rub { .zone = { 0.5f, 0.39f, 0.11f, 0.12f }, .strokes = 6,
                                         .frames = { img::list::ear_scratch_lean, img::list::ear_scratch_bliss }, .sound = "fur_rub",
                                         .overdo = gesture::Overdo { .at = 30, .achievement = achievements::OVERHEAT } },
                          "почесать за ушком");
        // co_await narrate("Она замирает.", Point { 0.1872f, 0.75f });
        panel({ .rect = { 0, 0.4647f, 1, 0.5353f }, .quad = { { 0, 0 }, { 1, 0.0659f }, { 1, 1 }, { 0, 1 } }, .bg = img::list::ear_hearts, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
        soundLoop("kuni_nya", "kuni_purr_loop");
        co_await sfx("мрррр", Point { 0.2352f, 0 });
        if (ch1.firstPurr()) {
            KN_RECALLS(L, Moment::KUNI_PURRED_ON_PAPIKS_LAP, "«опять»: she purred on his lap in ch1");
            co_await papik(Say { .text = "опять", .at = Point { 0.88f, 0.32f }, .tailAt = Point { 0.7875f, 0.2f } });
            co_await narrate("Он улыбается. Не замечает, что улыбается.", Point { 0.86f, 0.6f }, 0.24f);   // (layout pass 3: lower, it lay on «опять.») under «опять.» on his side, level with the leg caption and right of it: on the left it lay on it (layout pass 2)
        } else {
            co_await papik(Say { .text = "…она мурчит. Она правда мурчит.", .kind = BubbleKind::THOUGHT, .at = Point { 0.86f, 0.36f }, .tailAt = Point { 0.78f, 0.2f } });   // by him, like «опять.»
        }
        co_await narrate("Нога у неё дёргается. Как у кота, когда чешешь правильно.", Point { 0.1779f, 0.575f });
        co_await kuni(Say { .text = "не смей останавливаться, я сказала. фильм душный~", .kind = BubbleKind::WHISPER, .at = Point { 0.1504f, 0.875f }, .width = 0.3f, .tailAt = Point { 0.5875f, 0.55f } });   // wider, so shorter: the five-line Russian cloud rose onto the leg caption (layout pass 3)
    }
    co_return ear;
}

}   // namespace story

KN_SANDBOX(ch2_meow) {
    story::Ledger L;
    L.moments.add(story::Moment::KUNI_PURRED_ON_PAPIKS_LAP);   // story::meeting::rain::Result {}: LapStay, the first purr
    co_await story::ch2Meow(L, story::meeting::rain::Result {});
}
