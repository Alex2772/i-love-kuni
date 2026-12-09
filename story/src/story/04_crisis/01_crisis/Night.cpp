// 6.6 «Ночь»: the night she comes to his door herself (EDITS «Романтическая ветка», step 7). Only if `nightOpens(L)`: she decided
// herself in the study (the pink ends), he is close to her, does not see a daughter in her, and played back often enough.
// MECHANICS §7: no erotica in the frame. A door, her hand on his black shirt (the one from the first day), the bell that
// rings and falls silent, because she unclasps the choker herself: nobody undoes her clasp for her (he fastened it once, ch7).
// The morning is `c8Quiet`: the tea with two spoons.
#include "Scenes.h"
#include "story/04_crisis/01_crisis/Images.h"

using namespace kn;

namespace story {

Scene<> ch6Night(Ledger& L) {
    KN_RECALLS_BOND(L, papikBondToKuni, Thresholds::nightBond, "the night at his door: only at her warmest (nightOpens)");
    L.apply(ch6::KuniCameToDoorAtNight {});
    L.apply(ch6::KuniLeftHickey {});   // the author's night text must show it (the hickey on his neck; chapter 11 draws it, docs/STORY.md)
    music("tender");
    page(Transition::FADE);   // a few days after the hug
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::crisis::night_door, .focus = { 0.5f, 0.5f } });
    // co_await narrate("Через три дня. Ночь.", Point { 0.87f, 0.07f }, 0.22f);   // the days are shown now (Morning.cpp, Post.cpp): the dark door says the night
    co_await kuni(Say { .text = "звонка не было, так что я пришла сама~", .at = Point { 0.575f, 0.35f }, .width = 0.26f, .tailAt = Point { 0.8f, 0.4375f } });
    co_await papik(Say { .text = "Ты точно сама?", .at = Point { 0.14f, 0.55f }, .tailAt = Point { -0.05f, 0.55f } });   // he is on the bed, off the left edge
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::crisis::night_door, .focus = { 0.85f, 0.4f } });
    co_await kuni(Say { .text = "если бы я не была сама, меня бы здесь не было. я не прихожу, пока не решу~", .at = Point { 0.62f, 0.45f }, .width = 0.26f, .tailAt = Point { 0.78f, 0.7f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::crisis::night_hand, .focus = { 0.5f, 0.5f } });
    co_await sfx("мрррр", Point { 0.675f, 0.25f });
    co_await narrate("Её ладонь ложится ему на рубашку. На ту самую, чёрную.", Point { 0.18f, 0.175f }, 0.3f);
    co_await kuni(Say { .text = "ткань та же. а мы уже другие~", .at = Point { 0.18f, 0.72f }, .width = 0.26f, .tailAt = Point { 0.4f, 0.55f } });   // under the box, not right of it (NoBoxRightOfOrAboveAnEarlierOne)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::crisis::night_bell, .focus = { 0.5f, 0.45f } });
    sound("bell_collar");
    co_await sfx("динь", Point { 0.5f, 0.78f });
    co_await narrate("Колокольчик звякает. Она сама расстёгивает чокер. Он не помогает: это её застёжка.", Point { 0.85f, 0.12f }, 0.3f);
    // no second «мрррр» on this page: it read as her purring again (NoSfxRepeatsOnAPage)
    // co_await narrate("Колокольчик замолкает.", Point { 0.15f, 0.9f }, 0.3f);

    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::crisis::night_door_shut, .focus = { 0.5f, 0.5f }, .ignoreValidationErrors = true });
    sound("door_close");
    // co_await narrate("Дверь закрывается. Свет под ней гаснет.", Point { 0.85f, 0.975f }, 0.3f);
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::crisis::night_door_shut_dark, .focus = { 0.372f, 0.5f } });
    // co_await sfx("мрррр", Point { 0.25f, 0.22f });   // from behind his door on the left: she is a cat
    co_await narrate("Кот смотрит на дверь ещё минуту. Потом уходит. Он всё понял и не хочет это обсуждать.", Point { 0.85f, 0.325f }, 0.28f);

    // да, братан, это вся постельная сцена. а ты хотел больше?
    // сисек не будет. хочешь сиськи — смотри Delta.cpp. там есть сиськи. и не только сиськи.
    // только это на твоей совести.
    //
    // РУКИ НА СТОЛ
}

}   // namespace story

KN_SANDBOX(ch6_night) {
    auto L = story::ch6SandboxLedger();
    L.bonds.papikBondToKuni = std::max(L.bonds.papikBondToKuni, story::Thresholds::nightBond);   // nightOpens
    co_await story::ch6Night(L);
}
