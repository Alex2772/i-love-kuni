// 7.5 Yara writes about Valera's garage (her airbrush workshop) (workshop in ch5 and he beat the awkwardness and talked to her, Chapter7.cpp): only at
// yara ≥ Thresholds::yaraCall. A short chat, no visit: the garage is hers, not a place of his. If she has already rented it
// herself (yara ≥ Thresholds::epilogueYara) she only tells him: «гараж мой. страшно пиздец.»; else she asks — «мама
// говорит, восстановят. на юрфак» — he answers, and she answers him: his word weighs, the decision is hers («решу сама»).
// Below yaraCall (!yaraCalls, a cold Yara): no page at all, she has no reason to write and he none to write to her (owner,
// 2026-12-06); from here on she is out of his story (story/tests/story/SideCastDropTest.cpp). No balcony, no night here: the
// party is the only place (Friday.cpp).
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
    screen(screens::invitation::messenger("Яра", std::move(messages))); screenArea({ 0.423f, 0.195f, 0.172f, 0.53f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.12f });
}

/// She rented it before asking anyone: she only tells him.
Scene<beforeparty::yara_garage::YaraLife> rented(const Ledger& L) {
    page();
    KN_RECALLS(L, Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA, "«помнишь объявление у Валеры?»: he saw her tear off the tab at the paint shop (ch7 Saturday, only after he talked to her)");
    co_await yaraChat({ 0, 0, 1, 0.62f }, { { "Яра", "помнишь объявление у Валеры? я всё-таки позвонила." }, mine("и как?"),
                                           { "Яра", "гараж мой. страшно пиздец." }, { "Яра", "зато теперь есть где пиздец как красить." } });
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::invitation::papik_face2, .focus = { 0.5f, 0.42f }, .zoom = 1.3f });
    // co_await papik(Say { .text = "Сама. Без меня решила.", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.4f }, .width = 0.3f, .tailAt = Point { 0.2787f, 0.3534f } });
    co_await papik(Say { .text = "…и правильно.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.775f }, .join = true, .width = 0.2f, .tailAt = Point { 0.4f, 0.4875f } });
    co_return beforeparty::yara_garage::YaraCalled { .garageRented = true };
}

}   // namespace

Scene<beforeparty::yara_garage::YaraLife> c7YaraGarage(Ledger& L) {
    KN_IF(!yaraCalls(L)) co_return beforeparty::yara_garage::YaraQuiet {};
    KN_IF(L.bonds.papikBondToYara >= Thresholds::epilogueYara) co_return co_await rented(L);

    page();
    co_await yaraChat({ 0, 0, 1, 0.62f }, { { "Яра", "Валера гараж сдаёт. а мама говорит, восстановят. на юрфак." }, { "Яра", "может, и правда вернуться?" } });
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::invitation::papik_face2, .focus = { 0.5f, 0.42f }, .zoom = 1.3f });
    co_await papik(Say { .text = "Она спрашивает меня. Не Ирину, не маму.", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.5f }, .width = 0.3f, .tailAt = Point { 0.2787f, 0.3534f } });
    const auto future = co_await choose<beforeparty::yara_garage::YaraFuture>(L, {
        { .text = "«открывайся»", .pick = beforeparty::yara_garage::FutureOpen {} },
        { .text = "«может, и правда вернуться»", .pick = beforeparty::yara_garage::FutureBack {} },
    });
    // his word and her answer to it on the same chat: she weighs it and decides herself
    page();
    if (std::holds_alternative<beforeparty::yara_garage::FutureOpen>(future)) {
        co_await yaraChat({ 0, 0, 1, 0.62f }, { mine("открывайся"), { "Яра", "вот. мне надо было, чтобы кто-то сказал это вслух." }, { "Яра", "завтра звоню Валере. сама." } });
    } else {
        co_await yaraChat({ 0, 0, 1, 0.62f }, { mine("может, и правда вернуться"), { "Яра", "мама так же говорит." }, { "Яра", "ладно. подумаю. решу сама." } });
    }
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::irina::papik_face2_flat, .focus = { 0.5f, 0.42f }, .zoom = 1.3f });
    co_await papik(Say { .text = "«Сама». Это её слово.", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.6f }, .width = 0.3f, .tailAt = Point { 0.2787f, 0.3534f } });
    co_return beforeparty::yara_garage::YaraCalled { .future = future };
}

}   // namespace story

KN_SANDBOX(c7_yara_garage) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    L.bonds.papikBondToYara = story::Thresholds::yaraCall;
    co_await story::c7YaraGarage(L);
}
