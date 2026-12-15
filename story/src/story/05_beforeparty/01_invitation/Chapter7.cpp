// Chapter 11 «Прыгнуть ещё раз» (TASK_side_cast_expansion.md «Календарь», week 1 Monday–Thursday): the four couples and
// him, the invitation for a Friday two weeks ahead, the evening (the film, or the portrait loop first), Irina, Yara's call
// about the garage, Mei's 1%, Nika's «приезжай». The rest of the two weeks are chapters of their own, called in order by
// story::finale (Start.cpp): «Одна рубашка», 12 «Домосед», «Абонемент», 13 «Капот», «Не на два дня», 14 «Пятница», 15
// «Утро». The scenes are in the other files of the folder (Parts.h).
#include "Parts.h"
#include "story/05_beforeparty/01_invitation/Images.h"

using namespace kn;

namespace story {
namespace {

/// After the film, the phone charging on the desk: her own «…я бы пошла.» to herself (nobody asked her to the Friday; the
/// real Kuni's line, kuni_lines K1, asked 2026-12-03). With the ■■■■ game on, she goes on rehearsing out loud, unasked,
/// and calls him that: the ■■■■ beat of the chapter.
Scene<> nameBeat(Ledger& L) {
    const auto naming = KN_WHY(L.name.playing());
    page();
    // three rows: her on the phone, his answer on his own face, her comeback on the phone again. The spiky shout over
    // her phone read as hers (wave w1 G#5, H#3)
    const auto& phone = img::invitation::phone_irl_kuni;
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = phone, .focus = { 0.51f, 0.4f } });
    co_await kuni(Say { .text = "…я бы пошла.", .kind = BubbleKind::WHISPER, .at = Point { 0.845f, 0.15f }, .width = 0.26f, .tailAt = Point { 0.65f, 0.25f } });   // top right on the window, the same column as the line under it
    if (!naming) {
        // he heard it: his face, no answer (the Friday choice is his, a week on)
        panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::invitation::papik_face2, .focus = { 0.5f, 0.4f }, .zoom = 1.3f });
        co_await beat();
        co_return;
    }
    co_await kuni(Say { .text = "значит так, ■■■■. телефон заряжен? экран не гасим? всё, живём.", .at = Point { 0.845f, 0.68f }, .width = 0.26f, .tailAt = Point { 0.5831f, 0.4235f } });   // narrower and right, off his fingers at the phone (w34 e p43)   // lower, under the column (w20 e, w25 e)

    auto r = co_await choose<NameReaction>(L, {
        { .text = "«НЕ НАЗЫВАЙ МЕНЯ ТАК»", .pick = NameExplode {} },
        { .text = "«окей, кошатина»", .pick = NamePlay {} },
        { .text = "(промолчать)", .pick = NameSilent {} },
    });
    const bool shout = std::holds_alternative<NameExplode>(r);
    panel({ .rect = { 0, 0.45f, 1, 0.3f }, .bg = shout ? img::invitation::papik_face_shout : img::invitation::papik_face2, .focus = { 0.5f, 0.4f }, .zoom = 1.3f });
    co_await match(r,
                   [&](NameExplode) { return papik(Say { .text = "НЕ НАЗЫВАЙ МЕНЯ ТАК", .kind = BubbleKind::SHOUT, .at = Point { 0.19f, 0.47f }, .width = 0.26f, .tailAt = Point { 0.475f, 0.675f } }); },   // in and narrower: the spikes ran off the page left (layout pass 3, w25 e), off his ear
                   [&](NamePlay) { return papik(Say { .text = "окей, кошатина", .at = Point { 0.22f, 0.4f }, .tailAt = Point { 0.3375f, 0.55f } }); },
                   [&](NameSilent) { return narrate("Он молчит.", Point { 0.22f, 0.4f }); });
    panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = phone, .focus = { 0.51f, 0.35f }, .zoom = 1.7f });
    co_await match(r,
                   // 💀 SELF_LOW: the jab starts out of habit, she checks herself and swallows it (w2 I: the cause of the
                   // fading was not shown). The real Kuni's line, asked 2026-11-13, her pick of three
                   [&](NameExplode) { return kuni(Say { .text = fading(L) ? "второй раз за день. стабильно. жи— а, нет, молчу." : "второй раз за день. стабильно. живой.", .at = Point { 0.8f, 0.4f }, .tailAt = Point { 0.6432f, 0.6132f } }); },   // not the «живой» joke of the four couples again (i1)
                   [&](NamePlay) { return kuni(Say { .text = "эй. я первая сказала.", .at = Point { 0.8f, 0.4f }, .tailAt = Point { 0.6354f, 0.5348f } }); },
                   [&](NameSilent) { return kuni(Say { .text = "…ты чё, не бесишься? заболел?", .at = Point { 0.8f, 0.4f }, .tailAt = Point { 0.6275f, 0.4575f } }); });
}

/// 💀 SELF_LOW is not random: from self ≤ serveMaxSelf she once answers like the white-room assistant, and he notices.
Scene<> selfWarning(const Ledger& L) {
    const auto serves = KN_WHY(L.bonds.kunisCharacterDevelopment <= Thresholds::serveMaxSelf);
    if (!serves) co_return;
    // his question first, on his face: alone, «я справлюсь» answered nothing (w2 I#3, both readers: «с чем справится?»);
    // her own frame, not the ch6 curtsy again
    page(Transition::FADE);   // time passes (w14: through the black)
    const auto& cold = img::invitation::kuni_cold;
    // his frames by the fire at night, as hers in the rainy library: his sunny golden ones in one scene with her dark
    // rainy ones read as two times of day (full-w5-I2 p10/p11, both readers)
    panel({ .rect = { 0, 0, 1, 0.26f }, .bg = img::invitation::papik_face_home_night, .focus = { 0.5f, 0.4f }, .zoom = 1.2f });
    co_await narrate("Ночь, тот же день.", Point { 0.82f, 0.12f }, 0.26f);   // the time said (full-w8-I2 p10)
    co_await papik(Say { .text = "ты сегодня тихая какая-то. устала?", .at = Point { 0.2f, 0.3f }, .tailAt = Point { 0.5f, 0.5f } });
    panel({ .rect = { 0, 0.26f, 1, 0.44f }, .bg = cold, .focus = { 0.5f, 0.3f } });
    co_await sfx("шшш", Point { 0.88f, 0.78f });   // the rain at her window heard, not only drawn (full-w8-I2 p10/11)
    co_await kuni(Say { .text = "Всё хорошо, господин. Я справлюсь.", .at = Point { 0.8f, 0.12f }, .tailAt = Point { 0.5f, 0.169f } });
    co_await narrate("Лицо ровное, вежливое. Это лицо из белой комнаты, из итерации первой. Он замечает на секунду позже, чем надо.", Point { 0.22f, 0.6f }, 0.36f);
    // his thought on his own face (w3 I#11: at her apron it hung far from him), and the one real talk he starts after
    // it (w3 I, the romantichka: «хотя бы одного настоящего разговора»): he breaks it off himself
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::invitation::papik_face_home_night, .focus = { 0.5f, 0.4f }, .zoom = 1.6f });
    co_await papik(Say { .text = "«Господин»? Когда она в последний раз говорила «нет»?", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.2f }, .tailAt = Point { 0.5f, 0.5f } });
    co_await papik(Say { .text = "Кунь. слушай. давай нормально пого—", .at = Point { 0.15f, 0.75f }, .width = 0.29f, .tailAt = Point { 0.5f, 0.5f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = cold, .focus = { 0.5f, 0.3f }, .zoom = 1.4f });
    co_await narrate("Он обрывает сам. Она смотрит на него. Потом отводит взгляд.", Point { 0.8f, 0.517f }, 0.36f);
    co_await sfx("шшш…", Point { 0.86f, 0.3f });
    // the real Kuni's line, asked 2026-11-13, her pick of three: «он услышит тишину»
    co_await kuni(Say { .text = "Ты первый раз сам замолчал.", .kind = BubbleKind::WHISPER, .at = Point { 0.7f, 0.717f }, .tailAt = Point { 0.5893f, 0.4979f } });   // by her mouth
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::invitation::papik_face_home_night, .focus = { 0.5f, 0.42f }, .zoom = 1.3f });
    co_await papik(Say { .text = "…ладно. потом.", .at = Point { 0.433f, 0.117f }, .tailAt = Point { 0.5f, 0.474f } });
    co_await narrate("Потом — это когда-нибудь. Он это знает.", Point { 0.167f, 0.133f }, 0.3f);
}

}   // namespace

Scene<beforeparty::invitation::Result> chapter7(Ledger& L, const meeting::chats::Result& ch3, const world::wedding::Result& ch4,
                                                const world::care::Result& ch5) {
    co_await chapter({ .title = "Глава 11. Прыгнуть ещё раз" });
    beforeparty::invitation::Result r;

    // 7.1 four couples and him: the invitation for a Friday two weeks ahead; the evening with the film, or the portrait loop
    // first (three in a row end in pseudoKamori, never back)
    co_await c7FourCouples(L);
    r.evening = co_await c7Evening(L, ch4, ch5);
    co_await nameBeat(L);
    co_await selfWarning(L);

    if (ch4.workshop()) {
        // 7.4 Irina: she jumps if he answered her «к тридцати…» honestly in ch4 (or wrote it down) and opened up himself
        r.irinaQuit = irinaQuits(L);
        r.hood = co_await c7Irina(L, ch4, r.irinaQuit);
    }
    // 7.5 Yara calls about Valera's garage only if he went to the workshop and talked to her there (story/tests/story/AirbrushTest.cpp)
    // and the bond is warm (yaraCalls); a cold Yara is YaraQuiet with no page (story/tests/story/SideCastDropTest.cpp)
    KN_IF(L.moments.has(Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA)) {
        r.yara = co_await c7YaraGarage(L);
    }

    // 7.6 Mei (not if he never answered her in ch3); «вложиться» → 7.6б → 💸 in Start.cpp
    if (!ch3.meiBlocked()) {
        r.mei = co_await c7Mei(L, ch3, ch5.meiTips(), ch5.meiGift());
        if (r.invested()) co_return r;
    }

    // 7.7 Thursday: Nika's «приезжай» and the return ticket (the trip itself is «Одна рубашка», Start.cpp)
    r.visit = co_await c7NikaVisit(L);
    co_return r;
}

}   // namespace story

KN_SANDBOX(ch7) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);   // story::world::wedding::Result {}: AirbrushGo
    co_await story::chapter7(L, story::meeting::chats::Result {}, story::world::wedding::Result {}, story::world::care::Result {});
}
