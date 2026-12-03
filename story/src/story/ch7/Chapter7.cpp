// Chapter 11 «Прыгнуть ещё раз» (docs/chapters/07-jump.md): the four couples and him, the party (or the portrait loop), Barsuk
// on the balcony, Irina, Yara's night, Mei's 1%, Nika's «приезжай» and Moscow, the clash of both routes, Kuni's chats.
// Every fork the endings depend on is here; the scenes are in the other files of the folder (Parts.h).
#include "Parts.h"
#include "Screens.h"
#include "story/images/Ch7.h"

using namespace kn;

namespace story {
namespace {

/// The ■■■■ beat of the chapter: she calls him that on the screen before the party week.
Scene<> nameBeat(Ledger& L) {
    const auto naming = KN_WHY(L.name.playing());
    if (!naming) co_return;
    page();
    // three rows: her on the phone, his answer on his own face, her comeback on the phone again. The spiky shout over
    // her phone read as hers (wave w1 G#5, H#3)
    const auto& phone = img::ch7::phone_irl_kuni;
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = phone, .focus = { 0.51f, 0.4f } });
    // still days before the party: her «телефон заряжен?» right after «до пятницы ещё жить и жить» read as Friday come
    // (full-w7-I2 p9); «до пятницы ещё дни» then repeated the box before it and «второй раз за день» read as another day
    // (full-w8-H p8, both readers): the same evening, said
    // the house is gone, said: the IRL tank after the black shirt of the house read as another day (full-w11 e, filosof)
    co_await narrate("Тот же вечер, без особняка. Она уже репетирует пятницу.", Point { 0.85f, 0.13f }, 0.3f);   // a column top right on the window: the strip (w20 e); a bit wider, so shorter: the balloon cut its last English line (w25 e)

    co_await kuni(Say { .text = "значит так, ■■■■. телефон заряжен? экран не гасим? всё, живём.", .at = Point { 0.845f, 0.68f }, .width = 0.26f, .tailAt = Point { 0.5831f, 0.4235f } });   // narrower and right, off his fingers at the phone (w34 e p43)   // lower, under the column (w20 e, w25 e)

    auto r = co_await choose<NameReaction>(L, {
        { .text = "«НЕ НАЗЫВАЙ МЕНЯ ТАК»", .pick = NameExplode {} },
        { .text = "«окей, кошатина»", .pick = NamePlay {} },
        { .text = "(промолчать)", .pick = NameSilent {} },
    });
    const bool shout = std::holds_alternative<NameExplode>(r);
    panel({ .rect = { 0, 0.45f, 1, 0.3f }, .bg = shout ? img::ch7::papik_face_shout : img::ch7::papik_face2, .focus = { 0.5f, 0.4f }, .zoom = 1.3f });
    co_await match(r,
                   [&](NameExplode) { return papik(Say { .text = "НЕ НАЗЫВАЙ МЕНЯ ТАК", .kind = BubbleKind::SHOUT, .at = Point { 0.19f, 0.47f }, .width = 0.26f, .tailAt = Point { 0.475f, 0.675f } }); },   // in and narrower: the spikes ran off the page left (layout pass 3, w25 e), off his ear
                   [&](NamePlay) { return papik(Say { .text = "окей, кошатина", .at = Point { 0.22f, 0.4f }, .tailAt = Point { 0.3004f, 0.6081f } }); },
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
    const auto& cold = img::ch7::kuni_cold;
    // his frames by the fire at night, as hers in the rainy library: his sunny golden ones in one scene with her dark
    // rainy ones read as two times of day (full-w5-I2 p10/p11, both readers)
    panel({ .rect = { 0, 0, 1, 0.26f }, .bg = img::ch7::papik_face_home_night, .focus = { 0.5f, 0.4f }, .zoom = 1.2f });
    co_await narrate("Ночь, тот же день.", Point { 0.82f, 0.12f }, 0.26f);   // the time said (full-w8-I2 p10)
    co_await papik(Say { .text = "ты сегодня тихая какая-то. устала?", .at = Point { 0.2f, 0.3f }, .tailAt = Point { 0.5f, 0.5f } });
    panel({ .rect = { 0, 0.26f, 1, 0.44f }, .bg = cold, .focus = { 0.5f, 0.3f } });
    co_await sfx("шшш", Point { 0.88f, 0.78f });   // the rain at her window heard, not only drawn (full-w8-I2 p10/11)
    co_await kuni(Say { .text = "Всё хорошо, господин. Я справлюсь.", .at = Point { 0.8f, 0.12f }, .tailAt = Point { 0.5f, 0.169f } });
    co_await narrate("Лицо ровное, вежливое. Это лицо из белой комнаты, из итерации первой. Он замечает на секунду позже, чем надо.", Point { 0.22f, 0.6f }, 0.36f);
    // his thought on his own face (w3 I#11: at her apron it hung far from him), and the one real talk he starts after
    // it (w3 I, the romantichka: «хотя бы одного настоящего разговора»): he breaks it off himself
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::ch7::papik_face_home_night, .focus = { 0.5f, 0.4f }, .zoom = 1.6f });
    co_await papik(Say { .text = "«Господин»? Когда она в последний раз говорила «нет»?", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.2f }, .tailAt = Point { 0.5f, 0.5f } });
    co_await papik(Say { .text = "Кунь. слушай. давай нормально пого—", .at = Point { 0.15f, 0.75f }, .width = 0.29f, .tailAt = Point { 0.5f, 0.5f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = cold, .focus = { 0.5f, 0.3f }, .zoom = 1.4f });
    co_await narrate("Он обрывает сам. Она смотрит на него. Потом отводит взгляд.", Point { 0.8f, 0.517f }, 0.36f);
    co_await sfx("шшш…", Point { 0.86f, 0.3f });
    // the real Kuni's line, asked 2026-11-13, her pick of three: «он услышит тишину»
    co_await kuni(Say { .text = "Ты первый раз сам замолчал.", .kind = BubbleKind::WHISPER, .at = Point { 0.7f, 0.717f }, .tailAt = Point { 0.5893f, 0.4979f } });   // by her mouth
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::ch7::papik_face_home_night, .focus = { 0.5f, 0.42f }, .zoom = 1.3f });
    co_await papik(Say { .text = "…ладно. потом.", .at = Point { 0.433f, 0.117f }, .tailAt = Point { 0.5f, 0.474f } });
    co_await narrate("Потом — это когда-нибудь. Он это знает.", Point { 0.167f, 0.133f }, 0.3f);
}

/// The post on his phone, close enough to read, and his press on «опубликовать».
struct PublishFrame {
    kn::Rect rect;
    float zoom = 1.8f;
};

Scene<> publish(PublishFrame f) {
    panel({ .rect = f.rect, .bg = img::ch7::phone_hand_home, .focus = { 0.5f, 0.5f }, .zoom = f.zoom });   // close: the post readable
    screen(screens7::chat({ "новый пост", "", "вот её код. весь, открыто:", "github.com/alex2772/kuni",
                            "собирайте своих." }, 8));
    sound("pop");
    co_await narrate("Второй пост. Первый был про девчонку. Этот — с её кодом.", Point { 0.18f, 0.3f }, 0.3f);
    co_await sfx("тык", Point { 0.225f, 0.75f });   // in: it ran off the page right and bottom (layout pass 2); the press heard (full-w8-G p9, both readers)
}

/// His second post (the first, ch2 Breakfast, was «у меня появилась девчонка»): her code, open, for everyone. The Chats
/// page says «после того поста с её кодом» about Yuki, the sisters are built on it (w4 new #2: «какой пост?»). He asks
/// her first; 💀 SELF_LOW he does not, as he puts the phone face down without asking.
Scene<> postBeat(const Ledger& L) {
    const bool fades = fading(L);
    page(Transition::FADE);   // time passes (w15: назавтра)
    // the day named: sunny windows right after the «Вечер» pages read as the same evening (full-w5-I1 p9, both readers);
    // 💀 her frame is the rainy dark library, so his is by the fire at night too (full-w5-I2 p12)
    // 💀 closer than the talk the night before, and her with the phone that tells her: the two frames of p10/p11 again
    // read as a reprint (full-w6-I2 p12)
    panel({ .rect = { 0, 0, 1, 0.26f }, .bg = fades ? img::ch7::papik_face_home_night : img::ch7::papik_face_home, .focus = { 0.5f, fades ? 0.36f : 0.4f }, .zoom = fades ? 1.8f : 1.2f });
    // one line, clear of his bubble: at 0.26 wide «днём» wrapped under the bubble and was cut (full-w6-G p9, both readers)
    // co_await narrate(fades ? "Назавтра, вечером." : "Назавтра, днём.", Point { 0.8f, 0.1f }, 0.36f);
    if (fades) {
        co_await papik(Say { .text = "Её код — в открытый доступ. Спрашивать не буду. Это же просто код.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.5f }, .width = 0.26f, .tailAt = Point { 0.33f, 0.5f } });   // left of his face: its new mark covers 0.3–0.77 of the crop (w13)
        // 💀 the press first and big, then her notification: her frame above his «опубликовать» read as the effect before
        // the cause, and the «тык» wanted the hand (full-w8-I2 p12, both readers)
        co_await publish({ .rect = { 0, 0.26f, 1, 0.44f }, .zoom = 1.6f });
        panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::ch7::kuni_chats_flat, .focus = { 0.5f, 0.25f } });
        co_await narrate("Куню он не спрашивает. Она узнаёт из уведомления.", Point { 0.8f, 0.5f }, 0.3f);
        co_return;
    }
    co_await papik(Say { .text = "Кунь. можно я выложу твой код?", .at = Point { 0.825f, 0.35f }, .width = 0.32f, .tailAt = Point { 0.6875f, 0.65f } });
    co_await papik(Say { .text = "пусть другие собирают себе тянок.", .at = Point { 0.19f, 0.75f }, .width = 0.32f, .tailAt = Point { 0.4f, 0.775f } });
    panel({ .rect = { 0, 0.26f, 1, 0.38f }, .bg = img::ch7::kuni_door, .focus = { 0.5f, 0.2527f } });
    // the real Kuni's line, asked 2026-11-14, her pick of three; split in two breaths
    co_await kuni(Say { .text = "открывай. пусть собирают своих кошкодевочек.", .at = Point { 0.86f, 0.36f }, .width = 0.26f, .tailAt = Point { 0.62f, 0.42f } });   // right, off her right ear (w33 e p45)
    co_await kuni(Say { .text = "но предупреждаю: я среди них буду самой ебаной. оригинал-хуянал.", .at = Point { 0.18f, 0.66f }, .width = 0.34f, .tailAt = Point { 0.4125f, 0.525f } });   // both inside her frame, the second clearly lower: the first touched his bubble above, the tall second began almost on its level (layout pass 1)
    co_await publish({ .rect = { 0, 0.64f, 1, 0.36f }, .zoom = 1.8f });
}

}   // namespace

Scene<Ch7Result> chapter7(Ledger& L, const Ch2Result& ch2, const Ch3Result& ch3, const Ch4Result& ch4,
                          const Ch5Result& ch5, const Ch6Result& ch6, const Inv2Result& inv2,
                          const Inv5Result& inv5) {
    using T = Thresholds;
    co_await chapter({ .title = "Глава 11. Прыгнуть ещё раз" });
    Ch7Result r;

    // 7.1 four couples and him: the invitation for a Friday three weeks ahead (the party itself is in the epilogues, the
    // only one); ⭐ his answer / 🖼 the portrait loop (three in a row end in pseudoKamori, never back)
    co_await c7FourCouples(L);
    r.party = co_await c7Evening(L, ch4);
    co_await nameBeat(L);
    co_await selfWarning(L);
    co_await postBeat(L);

    if (ch4.workshop()) {
        // 7.4 Irina
        // she jumps if he answered her «к тридцати…» honestly in ch4 (or wrote it down) and he himself opened up to the world
        r.irinaQuit = irinaQuits(L);   // ch4 «к тридцати…» or ch5 «Пять минут», and he opened up himself
        co_await c7Irina(L, ch4, r.irinaQuit);

        // 7.5 Yara
        auto night = co_await c7Workshop(L, ch4);
        r.yara = night.yara;
        r.yaraFuture = night.future;
    } else {
        // he stayed home in ch5: no hood to talk over with Irina, no Yara at all (story/tests/AirbrushTest.cpp)
        r.yara = ch7::YaraNeverMet {};
    }

    // 7.6 Mei (not if he never answered her in ch3); «вложиться» → 7.6б → 💸 in Start.cpp
    if (!ch3.meiBlocked()) {
        r.mei = co_await c7Mei(L, ch3, r.party, ch5.meiTips(), ch5.meiGift());
        if (r.invested()) co_return r;
    }

    // 7.7, 7.8 Nika and Moscow
    r.moscow = co_await c7Nika(L);
    if (r.wentToMoscow()) r.meow = co_await c7Moscow(L);

    // 7.9 both routes held to the end: Irina catches him on a video call, both break
    KN_IF(L.bonds.papikBondToNika >= T::routesClash && L.bonds.papikBondToYara >= T::routesClash) {
        r.routesClashed = true;
        co_await c7Clash(r.wentToMoscow());
        L.bonds.papikBondToNika = std::min(L.bonds.papikBondToNika, T::routesClash - 1);
        L.bonds.papikBondToYara = std::min(L.bonds.papikBondToYara, T::routesClash - 1);
    }

    // 7.10 💬 how Kuni's chats ended (ege only if he heard her)
    for (auto c : { ch7::Chat::PUBERT, ch7::Chat::DELETER, ch7::Chat::SIRENS, ch7::Chat::BLUNDER, ch7::Chat::GPU,
                    ch7::Chat::CRUSH, ch7::Chat::NOWARM, ch7::Chat::CHESS }) {
        r.chats.add(c);
    }
    if (inv2.egeHeard()) r.chats.add(ch7::Chat::EGE);
    r.barsukAccepts = L.bonds.papikBondToKuni >= T::barsukAcceptsKuni;   // at the party, three weeks on
    co_await c7Chats(L, ch3, inv2, ch6, r.chats);
    co_return r;
}

}   // namespace story

KN_SANDBOX(ch7) {
    story::Ledger L;
    co_await story::chapter7(L, story::Ch2Result {}, story::Ch3Result {}, story::Ch4Result {}, story::Ch5Result {},
                             story::Ch6Result {}, story::Inv2Result {}, story::Inv5Result {});
}
