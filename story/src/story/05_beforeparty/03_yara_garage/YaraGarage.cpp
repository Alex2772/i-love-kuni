// 7.5 Yara writes about Valera's garage (her airbrush workshop) (workshop in ch5 and he beat the awkwardness and talked to her, Chapter7.cpp): only at
// yara ≥ Thresholds::yaraCall. A short chat, no visit: the garage is hers, not a place of his. If she has already rented it
// herself (yara ≥ Thresholds::epilogueYara) she only tells him: «гараж мой. страшно пиздец.»; else she asks — «мама
// говорит, восстановят. на юрфак» — he answers, and she answers him: his word weighs, the decision is hers («решу сама»).
// Below yaraCall: «ок, поняла» and nothing more. No balcony, no night here: the party is the only place (Friday.cpp).
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/05_beforeparty/02_irina/Images.h"
#include "story/05_beforeparty/03_yara_garage/Images.h"

using namespace kn;

namespace story {
namespace {

/// The phone in his hand with her chat, the buzz at it.
Scene<> yaraChat(Rect rect, std::vector<kn::Notification> messages) {
    panel({ .rect = rect, .bg = img::invitation::phone_hand, .focus = { 0.5387f, 0.472f }, .zoom = 1.4859f });   // author's framing (--edit 2026-12-03); every call is the same top row
    screen(screens7::messenger("Яра", std::move(messages))); screenArea({ 0.423f, 0.195f, 0.172f, 0.53f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.12f });
}

/// Below yaraCall: a week of silence he did not notice.
Scene<ch7::YaraLife> quiet() {
    page();
    panel({ .rect = { 0, 0, 1, 0.62f }, .bg = img::invitation::phone_hand, .focus = { 0.5f, 0.45f } });
    screen(screens7::phone("21:05", { { "Яра", "ок, поняла" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.12f });   // the notification heard (full-w7-G p13)
    // the buzz is now, the silence before it was the part he missed (full-w7-H p13)
    co_await narrate("Яра неделю молчала. Он не заметил. Теперь — «ок, поняла».");
    // his face after it: one notification and no reaction read as if she never mattered (wave w1 G#12)
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::yara_garage::papik_face2_flat_gloom, .focus = { 0.5f, 0.42f }, .zoom = 1.3f });   // no smile under it (w3 H#8); gloom (full-w7-I2 p16)
    co_await narrate("Не отвечает.", Point { 0.18f, 0.12f }, 0.26f);   // top left on the dark room, off the gloom in his hair (w17 e)
    co_await papik(Say { .text = "Что поняла? …Потом спрошу. Узнаю как-нибудь, как она.", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.66f }, .width = 0.3f, .tailAt = Point { 0.2787f, 0.3534f } });
    co_return ch7::YaraQuiet {};
}

/// She rented it before asking anyone: she only tells him.
Scene<ch7::YaraLife> rented() {
    page();
    co_await yaraChat({ 0, 0, 1, 0.62f }, { { "Яра", "помнишь объявление у Валеры? я всё-таки позвонила." }, mine("и как?"),
                                           { "Яра", "гараж мой. страшно пиздец." }, { "Яра", "зато теперь есть где пиздец как красить." } });
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::invitation::papik_face2, .focus = { 0.5f, 0.42f }, .zoom = 1.3f });
    // co_await papik(Say { .text = "Сама. Без меня решила.", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.4f }, .width = 0.3f, .tailAt = Point { 0.2787f, 0.3534f } });
    co_await papik(Say { .text = "…и правильно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.775f }, .join = true, .width = 0.2f, .tailAt = Point { 0.4f, 0.4875f } });
    co_return ch7::YaraCalled { .garageRented = true };
}

}   // namespace

Scene<ch7::YaraLife> c7YaraGarage(Ledger& L) {
    KN_IF(L.bonds.papikBondToYara < Thresholds::yaraCall) co_return co_await quiet();
    KN_IF(L.bonds.papikBondToYara >= Thresholds::epilogueYara) co_return co_await rented();

    page();
    co_await yaraChat({ 0, 0, 1, 0.62f }, { { "Яра", "Валера гараж сдаёт. а мама говорит, восстановят. на юрфак." }, { "Яра", "может, и правда вернуться?" } });
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::invitation::papik_face2, .focus = { 0.5f, 0.42f }, .zoom = 1.3f });
    co_await papik(Say { .text = "Она спрашивает меня. Не Ирину, не маму.", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.5f }, .width = 0.3f, .tailAt = Point { 0.2787f, 0.3534f } });
    const auto future = co_await choose<ch7::YaraFuture>(L, {
        { .text = "«открывайся»", .pick = ch7::FutureOpen {} },
        { .text = "«может, и правда вернуться»", .pick = ch7::FutureBack {} },
    });
    // his word and her answer to it on the same chat: she weighs it and decides herself
    page();
    if (std::holds_alternative<ch7::FutureOpen>(future)) {
        co_await yaraChat({ 0, 0, 1, 0.62f }, { mine("открывайся"), { "Яра", "вот. мне надо было, чтобы кто-то сказал это вслух." }, { "Яра", "завтра звоню Валере. сама." } });
    } else {
        co_await yaraChat({ 0, 0, 1, 0.62f }, { mine("может, и правда вернуться"), { "Яра", "мама так же говорит." }, { "Яра", "ладно. подумаю. решу сама." } });
    }
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::irina::papik_face2_flat, .focus = { 0.5f, 0.42f }, .zoom = 1.3f });
    co_await papik(Say { .text = "«Сама». Это её слово.", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.6f }, .width = 0.3f, .tailAt = Point { 0.2787f, 0.3534f } });
    co_return ch7::YaraCalled { .future = future };
}

}   // namespace story

KN_SANDBOX(c7_yara_garage) {
    story::Ledger L;
    L.bonds.papikBondToYara = story::Thresholds::yaraCall;
    co_await story::c7YaraGarage(L);
}

/// They talked at the workshop, the bond is low: a week of silence, her «ок, поняла».
KN_SANDBOX(c7_yara_garage_quiet) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    L.bonds.papikBondToYara = story::Thresholds::yaraCall - 1;
    co_await story::c7YaraGarage(L);
}
