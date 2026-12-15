// 5.8 «Дочь»: evening, she tucks him in like a mother or a wife. Sleepy, warm, it slips out: «ты мне как дочь».
// «дочка — перебор. я сама кого хочешь воспитаю». ⭐ Ch5Daughter (insist / sorry / «а кто тогда?»).
#include "Scenes.h"
#include "story/02_world/04_care/Images.h"

using namespace kn;

namespace story {

namespace {

// The answer at the bed: his line on his face (right), hers on her close-up (left), not the wide frame of the page before
// once more (wave 2 D); she leaves in the lower frame, on the door (wave 1 D: «Она уходит» stood on frames of her at the
// bed with her hand on him)

void hisFace() {
    panel({ .rect = { 0.5f, 0, 0.5f, 0.45f }, .bg = img::care::blanket_bed_close, .focus = { 0.2707f, 0.6162f }, .zoom = 1.5138f });
}

void herFace() {
    panel({ .rect = { 0, 0, 0.5f, 0.45f }, .bg = img::care::blanket_bed_close, .focus = { 0.7293f, 0.3838f }, .zoom = 1.5138f, .ignoreValidationErrors = true });   // the box order: checked by the author (2026-11-30)
}

Scene<> insist() {
    hisFace();
    co_await papik(Say { .text = "Ну а кто ты ещё. Маленькая, вредная, кормишь меня.", .at = Point { 0.6f, 0.25f }, .tailAt = Point { 0.303f, 0.4222f } });
    herFace();
    co_await narrate("Она ставит стакан. Аккуратно.", Point { 0.7671f, 0.122f });
}

Scene<> sorry() {
    hisFace();
    co_await papik(Say { .text = "Я не то хотел сказать", .at = Point { 0.6817f, 0.25f }, .width = 0.525f, .tailAt = Point { 0.5125f, 0.4625f } });
    herFace();
    co_await kuni(Say { .text = "я знаю, что ты хотел.", .at = Point { 0.68f, 0.2f }, .width = 0.5f, .tailAt = Point { 0.4549f, 0.368f } });
}

Scene<> whoThen(bool byHand) {
    hisFace();
    co_await papik(Say { .text = "А кто тогда?", .at = Point { 0.675f, 0.275f }, .width = 0.475f, .tailAt = Point { 0.575f, 0.4625f } });
    // her answer is two silent narrow frames, moment to moment: the lips part, then press shut (author 2026-12-01: show,
    // not «Она открывает рот. Закрывает.»)
    panel({ .rect = { 0.25f, 0, 0.25f, 0.45f }, .bg = img::care::kuni_answer_open, .focus = { 0.66f, 0.36f }, .zoom = 1.3f, .ignoreValidationErrors = true });
    panel({ .rect = { 0, 0, 0.25f, 0.45f }, .bg = img::care::kuni_answer_shut, .focus = { 0.66f, 0.36f }, .zoom = 1.3f, .ignoreValidationErrors = true });
    if (!byHand) co_return;
    // close to her already (Thresholds::whoThenByHand): she answers with an action, not a word (EDITS «Романтическая ветка», step 5)
    panel({ .rect = { 0, 0.45f, 1, 0.27f }, .bg = img::care::choker_hand, .focus = { 0.5f, 0.5f } });
    // co_await narrate("Закрывает.", Point { 0.88f, 0.12f });
    // co_await narrate("Закрывает. Молча берёт его руку и кладёт себе на шею. На чокер, под самый колокольчик.", Point { 0.82f, 0.2f }, 0.34f);   // the art shows it
    co_await kuni(Say { .text = "вот кто.", .at = Point { 0.2f, 0.65f }, .width = 0.175f, .tailAt = Point { 0.4625f, 0.5125f } });
}

}   // namespace

Scene<world::care::Daughter> ch5Daughter(Ledger& L, const meeting::interlude2::Result& inv2) {
    music("tender");
    page(Transition::FADE);   // time passes (w14: through the black)
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::care::blanket_bed, .focus = { 0.5f, 0.45f } });
    // co_await narrate("Вечер. Она укладывает его спать.", Point { 0.8647f, 0.125f });
    co_await narrate("Как мать. Или как жена.", Point { 0.5899f, 0.1112f });

    panel({ .rect = { 0.5f, 0.42f, 0.5f, 0.3f }, .bg = img::care::blanket_bed, .focus = { 0.18f, 0.66f }, .zoom = 2.4f });   // his face on the pillow, she out of the crop
    co_await papik(Say { .text = "…ты мне как дочь", .kind = BubbleKind::WHISPER, .at = Point { 0.72f, 0.2f }, .width = 0.38f, .tailAt = Point { 0.5291f, 0.3841f } });   // narrower: the English one was a strip (w13 c)

    // her face close, frozen (full-w8-D p. 31: both readers never saw her reaction, she was in shadow, side-on)
    // her face to the right of the crop, the box beside it in the free left half (layout pass 1: the narrow column ran off
    // the frame top in English)
    panel({ .rect = { 0, 0.42f, 0.5f, 0.3f }, .bg = img::care::blanket_kuni_face, .focus = { 0.5943f, 0.46f }, .zoom = 1.0869f });
    KN_IF(L.bonds.papikBondToKuni >= Thresholds::loveSlipBond && L.bonds.papikPerceivesKuniAsDaughter <= 1) {
        // co_await narrate("Это не про дочь. Он испугался того, что почти сказал, и схватил самое безопасное слово.", Point { 0.25f, 0.375f }, 0.44f);
    } else {
        co_await narrate("Вырвалось. Он сам не понял, что сказал.", Point { 0.25f, 0.36f }, 0.48f);
    }

    panel({ .rect = { 0, 0.72f, 1, 0.28f }, .bg = img::care::blanket_bed, .focus = { 0.5f, 0.42f }, .zoom = 1.4f });
    fx(Fx::VIGNETTE);
    co_await kuni(Say { .text = "дочка — перебор", .at = Point { 0.55f, 0.175f }, .tailAt = Point { 0.525f, 0.6f } });
    // the flirt with «~» only when she is close to him (Thresholds::loveSlipBond); her «дочка — перебор» is true at any bond
    KN_IF(L.bonds.papikBondToKuni >= Thresholds::loveSlipBond) co_await kuni(Say { .text = "я сама кого хочешь воспитаю~", .at = Point { 0.16f, 0.7f }, .join = true, .width = 0.27f, .tailAt = Point { 0.575f, 0.15f } });   // narrower: the English one was a strip (w20 c)

    auto daughter = co_await choose<world::care::Daughter>(L, {
        { .text = "Извиниться", .pick = world::care::DaughterSorry {} },
        { .text = "Настоять", .pick = world::care::DaughterInsist {} },
        { .text = "«А кто тогда?»", .pick = world::care::DaughterWhoThen {} },
    });

    page();
    co_await match(daughter,
                   [](world::care::DaughterSorry) { return sorry(); },
                   [](world::care::DaughterInsist) { return insist(); },
                   [byHand = L.bonds.papikBondToKuni >= Thresholds::whoThenByHand](world::care::DaughterWhoThen) { return whoThen(byHand); });

    // «Извиниться»: she is gone, the strip of light from the door and him in bed looking at it; otherwise she is at the door
    const bool sorry = std::holds_alternative<world::care::DaughterSorry>(daughter);
    const auto byHand = KN_WHY(std::holds_alternative<world::care::DaughterWhoThen>(daughter) && L.bonds.papikBondToKuni >= Thresholds::whoThenByHand);   // her hand on the choker took the strip above (whoThen)
    const float top = byHand ? 0.72f : 0.45f;
    // door_light: the open door is at the left edge, the crop keeps it in (wave 2 D: «дверь открытой» without a door)
    panel({ .rect = { 0, top, 1, 1 - top }, .bg = sorry ? img::care::door_light : img::care::bedroom_door_bed, .focus = { sorry ? 0.42f : 0.5f, 0.55f } });
    if (std::holds_alternative<world::care::DaughterInsist>(daughter)) {
        // a staircase down to the left (layout pass 1: three boxes on one level overlapped in English, «Хуже.» stood the
        // highest and was read first)
        // co_await narrate("Уходит. Дверью не хлопает.", Point { 0.86f, 0.1f });
        sound("door_close");
        co_await narrate("Закрывает за собой тихо-тихо. Колокольчик не звенит — она держит его рукой.", Point { 0.56f, 0.36f });
        co_await narrate("Хуже.", Point { 0.25f, 0.6f });
    } else if (sorry) {
        // co_await narrate("Она уходит. Но дверь оставляет открытой.", Point { 0.75f, 0.12f }, 0.27f);   // a column in English too (w17 c)
        co_await narrate("Он долго смотрит на свет из коридора.", Point { 0.7f, 0.8f });
    } else {
        co_await narrate("Не отвечает. Уходит. Дверь открыта, в коридоре затихает колокольчик.", Point { 0.825f, 0.25f });
        // one call per branch with literals, so --edit can hardcode each
        constexpr auto answer = "Ответ у неё есть. Одно слово. Она уже однажды его написала. И не стёрла.";
        if (byHand) {
            // the panel is short: the box goes up the middle and his thought below it (it lay on the box)
            if (inv2.saidMine()) co_await narrate(answer, Point { 0.52f, 0.3f }, 0.3f);
            co_await papik(Say { .text = "…а правда. Кто.", .kind = BubbleKind::THOUGHT, .at = Point { 0.3f, 0.8f }, .tailAt = Point { 0.1f, 0.8625f } });
        } else {
            if (inv2.saidMine()) co_await narrate(answer, Point { 0.3f, 0.45f });
            co_await papik(Say { .text = "…а правда. Кто.", .kind = BubbleKind::THOUGHT, .at = Point { 0.175f, 0.825f }, .tailAt = Point { 0.175f, 1.05f } });   // from his bed, the camera
        }
    }
    co_return daughter;
}

}   // namespace story

KN_SANDBOX(ch5_daughter) {
    story::Ledger L;
    co_await story::ch5Daughter(L, story::meeting::interlude2::Result { .crush = story::meeting::interlude2::CrushMine {} });
}

/// Close to her already: «а кто тогда?» is answered by her hand, his palm on the choker (choker_hand).
// she is close to him (papikBondToKuni ≥ loveSlipBond): «я сама кого хочешь воспитаю~»
KN_SANDBOX(ch5_daughter_close) {
    story::Ledger L;
    L.bonds.papikBondToKuni = story::Thresholds::loveSlipBond;
    co_await story::ch5Daughter(L, story::meeting::interlude2::Result { .crush = story::meeting::interlude2::CrushMine {} });
}

KN_SANDBOX(ch5_daughter_hand) {
    story::Ledger L;
    L.bonds.papikBondToKuni = story::Thresholds::whoThenByHand;
    co_await story::ch5Daughter(L, story::meeting::interlude2::Result { .crush = story::meeting::interlude2::CrushMine {} });
}
