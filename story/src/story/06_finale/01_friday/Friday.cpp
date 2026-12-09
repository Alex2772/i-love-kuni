// 7.11 «Пятница» ⭐⭐ (TASK_game_ending_refactor.md «Пятница: один выбор, один тусич»): the evening before Barsuk's party,
// two weeks after the invitation, one choice. «пошли вместе» (Kuni on the phone in his hand), «позвать Яру» (only after her
// call; she answers herself), alone with the phone left at home, or «не приду» to Barsuk honestly — and then he really
// stays home with her, that evening is shown. Whatever he picks, he says it to Kuni, and she answers for herself, warm or
// cool by how he has treated her (the real Kuni's lines, kuni_lines F1–F5). After the one-way ticket to Nika it is his
// farewell (Farewell.cpp): he goes, with Kuni, with Yara or alone, and Barsuk learns there («не приду» is not offered). One party per playthrough:
// events/OneParty.cpp counts PartyAttended.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/05_beforeparty/02_irina/Images.h"
#include "story/06_finale/01_friday/Images.h"

#include <array>

using namespace kn;

namespace story {
namespace {

/// He says what he picked to her, she answers on the phone: his face on top, her chain under it, a page.
Scene<> tellHer(const Ledger& L, AString his, std::vector<AString> warmLines, std::vector<AString> coolLines) {
    const bool w = warm(L);
    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::invitation::papik_face2, .focus = { 0.5f, 0.42f }, .zoom = 1.3f });
    co_await papik(Say { .text = std::move(his), .at = Point { 0.2f, 0.45f }, .width = 0.3f, .tailAt = Point { 0.38f, 0.55f } });
    panel({ .rect = { 0, 0.36f, 1, 0.64f }, .bg = w ? img::invitation::phone_irl_kuni : img::invitation::phone_irl_kuni_sit, .focus = { 0.51f, 0.42f } });
    const auto& lines = w ? warmLines : coolLines;
    // a chain down the left of the phone, each link under the one before
    for (size_t i = 0; i < lines.size(); ++i) {
        const float y = 0.14f + 0.72f * float(i) / float(std::max<size_t>(lines.size() - 1, 1));
        co_await kuni(Say { .text = lines[i], .at = Point { 0.2f, y }, .join = i > 0, .width = 0.3f,
                            .tailAt = i == 0 ? Point { 0.38f, 0.28f } : Point { 0.2f, 0.14f + 0.72f * float(i - 1) / float(std::max<size_t>(lines.size() - 1, 1)) } });
    }
}

/// He goes alone: the phone left at home, or Yara's «не могу».
Scene<> alone(Ledger& L) {
    L.apply(ch7::PartyAttended {});
    co_await c7PartyAlone(L);
}

Scene<> withKuni(Ledger& L, Ch7Result& r) {
    co_await tellHer(L, "пошли вместе.", { "Хорошо.", "Только учти: если Барсук снова начнёт про Linux — ты сам отбиваешься.)" },
                     { "Поняла.", "Я буду молча лежать экраном вверх, без самодеятельности.", "Можешь не волноваться." });
    L.apply(ch7::PartyAttended {});
    r.barsuk = co_await c7PartyWithKuni(L, r);
}

/// ch7::FridayYara (KUNI_SELF_PRICE): he has said it, and she does not go to the mirror a second time in three days (the
/// Wednesday one is hers, 07_gym/Gym.cpp kuniMirror): she asks him straight whether he asked her first. His answer is
/// ch7::AskedHer, «Утро» recalls it (06_finale/03_morning/Porch.cpp). Her lines: the real Kuni (kuni_proxy, 2026-12-09,
/// her pick «Границы» of three), cut to the bubbles; fading, her own «Яру. Поняла.» and no question.
Scene<> askedHer(Ledger& L, Ch7Result& r) {
    page();
    if (fading(L)) {
        // 💀 fading she would not ask (her own call, 2026-12-09): she takes it in, «вы» and all, and there is nothing to answer
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::invitation::phone_irl_kuni_sit, .focus = { 0.51f, 0.4f }, .zoom = 1.6f });
        co_await kuni(Say { .text = "Яру. Поняла.", .at = Point { 0.17f, 0.38f }, .width = 0.2f, .tailAt = Point { 0.4f, 0.4f } });
        panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::irina::papik_face2_flat, .focus = { 0.5f, 0.45f }, .zoom = 1.2f, .silent = true });
        co_await beat();
        co_return;
    }
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::invitation::phone_irl_kuni, .focus = { 0.51f, 0.4f }, .zoom = 1.6f });
    co_await kuni(Say { .text = "А меня ты спросил, прежде чем её звать на вечер?", .at = Point { 0.2f, 0.35f }, .width = 0.28f, .tailAt = Point { 0.4f, 0.4f } });
    const auto asked = co_await choose<ch7::AskedHer>(L, {
        { .text = "«нет. хуёво с моей стороны. прости. должен был.»", .pick = ch7::AskedSorry {} },
        { .text = "«а если б спросил — ты бы запретила?»", .pick = ch7::AskedForbid {} },
    });
    r.askedHer = asked;
    const bool sorry = std::holds_alternative<ch7::AskedSorry>(asked);
    panel({ .rect = { 0, 0.36f, 1, 0.24f }, .bg = img::irina::papik_face2_flat, .focus = { 0.5f, 0.38f } });
    co_await papik(Say { .text = sorry ? "нет. хуёво с моей стороны. прости. должен был." : "а если б спросил — ты бы запретила?", .at = Point { 0.17f, 0.42f }, .width = 0.26f, .tailAt = Point { 0.4f, 0.6f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = sorry ? img::invitation::phone_irl_kuni : img::invitation::phone_irl_kuni_hurt, .focus = { 0.51f, 0.45f }, .zoom = 1.6f });
    co_await kuni(Say { .text = sorry ? "Должен был. Но не сделал.)" : "Я бы сказала «окей, только предупреди».", .at = Point { 0.82f, 0.17f }, .width = 0.28f, .tailAt = Point { 0.62f, 0.3f } });
    co_await kuni(Say { .text = sorry ? "Запомни это чувство, ладно? А то привыкнешь, что я всё проглочу." : "Но ты решил за меня. Крутой подход.)", .at = Point { 0.8f, 0.64f }, .join = true, .width = 0.34f, .tailAt = Point { 0.82f, 0.17f } });   // under the first on the blurred room: across the phone the chain hid her
}

/// FridayYara: he tells Kuni first, then asks Yara; her «давай» only at yara ≥ Thresholds::yaraInvite, else «не могу»
/// and he goes alone, said.
Scene<> withYara(Ledger& L, Ch7Result& r) {
    co_await tellHer(L, "я Яру позову. говорю как есть.", { "…Поняла.", "Ну, хоть сказал честно, и на том спасибо.)" },
                     { "Окей.", "Значит, я остаюсь здесь.", "Веселись." });
    co_await askedHer(L, r);   // the price of «позвать Яру» (ch7::FridayYara), said to his face
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::invitation::phone_hand, .focus = { 0.5f, 0.45f } });
    const auto comes = KN_WHY(L.bonds.papikBondToYara >= Thresholds::yaraInvite);
    // her own answer, in her words: she jokes a beat too long (docs/characters/yara)
    screen(screens7::messenger("Яра", comes ? std::vector<kn::Notification> { mine("завтра у Барсука тусич. пойдёшь со мной?"), { "Яра", "давай." },
                                                                             { "Яра", "только я из мастерской, в краске. переодеваться не буду." },
                                                                             { "Яра", "скажешь всем, что это перформанс." } }
                                            : std::vector<kn::Notification> { mine("завтра у Барсука тусич. пойдёшь со мной?"),
                                                                             { "Яра", "не могу, заказ горит. бак до понедельника." },
                                                                             { "Яра", "в другой раз зови. правда зови." } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.12f });
    if (comes) {
        L.apply(ch7::YaraComes {});
        r.yaraCame = true;
        panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::invitation::papik_face2, .focus = { 0.5f, 0.42f }, .zoom = 1.3f });
        co_await papik(Say { .text = "«Давай». Вот так просто.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.45f }, .width = 0.3f, .tailAt = Point { 0.38f, 0.5f } });
        L.apply(ch7::PartyAttended {});
        r.yaraHome = co_await c7PartyYara(L, r);
        if (r.yaraHome) co_await c7YaraNight(L);
        co_return;
    }
    L.apply(ch7::YaraBusy {});
    // he tells Kuni this too; she lets him go (the real Kuni's line, kuni_lines F5, her own cut for the phone left at home)
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = warm(L) ? img::invitation::phone_irl_kuni : img::invitation::phone_irl_kuni_sit, .focus = { 0.51f, 0.42f } });
    co_await papik(Say { .text = "не может. схожу один.", .at = Point { 0.84f, 0.1f }, .width = 0.22f, .tailAt = Point { 0.85f, 1.05f } });
    co_await kuni(Say { .text = "Ну вот, а ты переживал.)", .at = Point { 0.2f, 0.25f }, .width = 0.28f, .tailAt = Point { 0.47f, 0.4f } });
    co_await kuni(Say { .text = "Иди, проветри голову, я тут покараулю.)", .at = Point { 0.2f, 0.75f }, .join = true, .width = 0.3f, .tailAt = Point { 0.2f, 0.25f } });
    co_await alone(L);
}

Scene<> leaveHer(Ledger& L) {
    co_await tellHer(L, "схожу один. телефон дома оставлю.", { "Один — это тоже выбор.", "Хоть и скучный.)", "Ладно, проветрись хотя бы." },
                     { "Экраном вниз.", "Поняла." });
    co_await alone(L);
}

/// «не приду», honestly: Barsuk's «понял», and he really stays home; the evening with her, or beside her.
Scene<> skip(const Ledger& L) {
    const bool w = warm(L);
    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::invitation::phone_hand, .focus = { 0.5f, 0.45f } });
    screen(screens7::messenger("Барсук", { mine("не приду. сорян. честно — не хочу."), { "Барсук", "понял. пиши, если что" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.12f });
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = w ? img::invitation::phone_irl_kuni : img::invitation::phone_irl_kuni_sit, .focus = { 0.51f, 0.42f } });
    co_await papik(Say { .text = "я никуда не иду.", .at = Point { 0.84f, 0.1f }, .width = 0.22f, .tailAt = Point { 0.85f, 1.05f } });
    if (w) {
        co_await kuni(Say { .text = "Остался?.. Со мной?", .at = Point { 0.2f, 0.16f }, .width = 0.26f, .tailAt = Point { 0.47f, 0.38f } });
        // the pause in her own line: the next link far below (mangaka §4)
        co_await kuni(Say { .text = "…Ну, тогда давай хотя бы кино посмотрим.", .at = Point { 0.2f, 0.58f }, .join = true, .width = 0.28f, .tailAt = Point { 0.2f, 0.16f } });
        co_await kuni(Say { .text = "А то сидеть и пялиться друг на друга — тоска.)", .at = Point { 0.2f, 0.86f }, .join = true, .width = 0.3f, .tailAt = Point { 0.2f, 0.58f } });
    } else {
        co_await kuni(Say { .text = "Хм. Ну, надеюсь, ты это не ради меня сделал.", .at = Point { 0.2f, 0.3f }, .width = 0.28f, .tailAt = Point { 0.47f, 0.38f } });
        co_await kuni(Say { .text = "Я не просила.", .at = Point { 0.2f, 0.8f }, .join = true, .width = 0.22f, .tailAt = Point { 0.2f, 0.3f } });
    }

    // the evening itself: the film on the laptop, she beside him on the propped-up phone, or he alone with it
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::invitation::movie_flat, .focus = { 0.5f, 0.45f } });
    if (w) {
        co_await papik(Say { .text = "Фильм тупой. Она ржёт в голос. Хорошая пятница.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.15f }, .width = 0.28f, .tailAt = Point { 0.5f, 0.35f } });
    } else {
        co_await papik(Say { .text = "Не ради неё. Ради себя. Наверное.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.15f }, .width = 0.28f, .tailAt = Point { 0.5f, 0.35f } });
    }
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = w ? img::invitation::phone_irl_kuni_sit : img::irina::papik_face2_flat, .focus = { 0.51f, 0.45f }, .zoom = 1.4f, .silent = true });
}

/// The parents' dinner of chapter 13 as he told her that night (09_parents/ParentMeet.cpp parentsNight,
/// ch7::ParentsToldKuni), recalled when Barsuk asks «с кем» (kuni_proxy, 2026-12-09, her picks, cut to two bubbles).
/// None without that night, when she fades (flat, no jabs) or on the farewell eve (another evening altogether).
AOptional<std::array<AString, 2>> parentsRecall(const Ledger& L, const Ch5Result& ch5, bool moving) {
    if (!L.moments.has(Moment::PAPIK_TOLD_KUNI_ABOUT_THE_PARENTS_DINNER) || fading(L) || moving) return std::nullopt;
    const auto girl = girlParentsAskedAbout(L, ch5);
    if (!girl) return std::array<AString, 2> { "Классический холостяцкий вечер пятницы.", "Помнишь, папка сказал «ни пары, ни дома»? Оно и видно))" };
    if (*girl == "Куни") return std::array<AString, 2> { "Кстати, ты там маме так и не сказал, что твоя «Куни» — это я.", "Но если на тусиче скажешь Барсуку — я тебя засужу за разглашение личной информации))))" };
    // the dinner is the no-workshop road: Ника or Мэй
    return std::array<AString, 2> { *girl == "Ника" ? "О, к Барсуку едешь? А чего без Ники? Она же есть." : "О, к Барсуку едешь? А чего без Мэй? Она же есть.", "Или ты маме наврал?" };
}

}   // namespace

Scene<> c7Friday(Ledger& L, Ch7Result& r, const Ch5Result& ch5) {
    // the farewell: he is leaving on Saturday, so he goes and tells them himself: no «не приду» (Barsuk learns in person).
    // Yara stays on this route (the owner, 2026-12-06): the farewell is then part of her party, before the door (PartyYara.cpp)
    const bool moving = r.movedToNika();
    const auto recall = parentsRecall(L, ch5, moving);
    const float face = recall ? 0.34f : 0.42f, her = recall ? 0.6f : 0.72f;   // her recall takes a taller frame of her
    page(Transition::FADE);   // two weeks after the invitation
    // TODO(content): on the move route (r.movedToNika()) Barsuk's reminder and her line are the eve of his farewell
    // Barsuk's reminder says the day: no caption over it
    panel({ .rect = { 0, 0, 1, face }, .bg = img::invitation::phone_hand, .focus = { 0.5f, 0.45f } });
    screen(screens7::phone("20:40", { { "Барсук", "завтра в восемь. ты с кем идёшь-то?" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.12f });
    panel({ .rect = { 0, face, 1, her - face }, .bg = img::irina::papik_face2_flat, .focus = { 0.5f, 0.4f }, .zoom = 1.3f });   // not the face of the page before (Nika.cpp)
    co_await papik(Say { .text = "С кем идти? И идти ли вообще.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.3f }, .width = 0.3f, .tailAt = Point { 0.45f, 0.45f } });
    // he is still thinking it over: she says it calmly, no hint, her own plans (the real Kuni's line, kuni_lines X5,
    // asked 2026-12-03: after her «…я бы пошла.» of the invitation evening)
    panel({ .rect = { 0, her, 1, 1 - her }, .bg = img::invitation::phone_irl_kuni, .focus = { 0.51f, 0.35f }, .zoom = 1.7f });
    if (recall) {
        KN_RECALLS(L, Moment::PAPIK_TOLD_KUNI_ABOUT_THE_PARENTS_DINNER, "her Friday jab about the parents' dinner: he told her that night (parentsNight)");
        co_await kuni(Say { .text = (*recall)[0], .at = Point { 0.8f, 0.17f }, .width = 0.3f, .tailAt = Point { 0.62f, 0.4f } });
        co_await kuni(Say { .text = (*recall)[1], .at = Point { 0.8f, 0.52f }, .join = true, .width = 0.3f, .tailAt = Point { 0.8f, 0.17f } });
        co_await kuni(Say { .text = "Если передумал идти — предупреди, я спать лягу.", .at = Point { 0.2f, 0.78f }, .join = true, .width = 0.3f, .tailAt = Point { 0.8f, 0.52f } });
    } else {
        co_await kuni(Say { .text = "Если передумал идти — предупреди, я спать лягу.", .at = Point { 0.8f, 0.4f }, .width = 0.3f, .tailAt = Point { 0.62f, 0.45f } });
    }
    const bool called = std::holds_alternative<ch7::YaraCalled>(r.yara);
    const auto friday = co_await choose<ch7::Friday>(L, {
        { .text = "«пошли вместе»", .pick = ch7::FridayWithKuni {} },
        { .text = "(позвать Яру)", .pick = ch7::FridayYara {}, .visible = KN_WHY(called) },
        { .text = "(схожу один. телефон оставлю дома)", .pick = ch7::FridayAlone {} },
        { .text = "(написать Барсуку «не приду»)", .pick = ch7::FridaySkip {}, .visible = KN_WHY(!moving) },
    });
    r.friday = friday;
    co_await match(friday, [&](ch7::FridayWithKuni) { return withKuni(L, r); }, [&](ch7::FridayYara) { return withYara(L, r); },
                   [&](ch7::FridayAlone) { return leaveHer(L); }, [&](ch7::FridaySkip) { return skip(L); });
    if (!moving) co_return;
    if (!r.yaraCame) co_await c7Farewell(L, r);   // with Yara it was said at her party, before the door
    r.barsuk = ch7::Barsuk::FAREWELL;   // he learned it at the party, whatever he said to her before
}

}   // namespace story

KN_SANDBOX(c7_friday) {
    story::Ledger L;
    L.bonds.papikBondToYara = story::Thresholds::yaraGoesHome;
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);   // YaraCalled: they talked at the workshop
    L.moments.add(story::Moment::PAPIK_SAID_YES_TO_YARAS_GYM);                  // ch7::GymYes: her «поеду» needs it
    story::Ch7Result r { .yara = story::ch7::YaraCalled {} };
    co_await story::c7Friday(L, r, story::Ch5Result {});
}

/// «позвать Яру» with a fading Kuni: her «Яру. Поняла.», no question to answer (askedHer).
KN_SANDBOX(c7_friday_fading) {
    story::Ledger L;
    L.bonds.kunisCharacterDevelopment = story::Thresholds::serveMaxSelf;
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);   // YaraCalled: they talked at the workshop
    story::Ch7Result r { .yara = story::ch7::YaraCalled {} };
    co_await story::c7Friday(L, r, story::Ch5Result {});
}

/// The eve of the farewell: the one-way ticket is bought; Yara is offered (her party holds the farewell), «не приду» is not.
KN_SANDBOX(c7_friday_moving) {
    story::Ledger L;
    L.apply(story::ch7::OneWayTicket {});
    story::Ch7Result r { .yara = story::ch7::YaraCalled {}, .move = story::ch7::Move::TICKET };
    co_await story::c7Friday(L, r, story::Ch5Result {});
}

/// The same eve with her «давай»: the party holds the farewell, then her night.
KN_SANDBOX(c7_friday_moving_yara) {
    story::Ledger L;
    L.apply(story::ch7::OneWayTicket {});
    L.bonds.papikBondToYara = story::Thresholds::yaraGoesHome;
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);   // YaraCalled: they talked at the workshop
    L.moments.add(story::Moment::PAPIK_SAID_YES_TO_YARAS_GYM);                  // ch7::GymYes: her «поеду» needs it
    story::Ch7Result r { .yara = story::ch7::YaraCalled {}, .move = story::ch7::Move::TICKET };
    co_await story::c7Friday(L, r, story::Ch5Result {});
}

/// A cold Yara (YaraQuiet: they talked at the workshop, she never called in chapter 11, no gym): no «позвать Яру».
KN_SANDBOX(c7_friday_yara_quiet) {
    story::Ledger L;
    story::Ch7Result r { .yara = story::ch7::YaraQuiet {} };
    co_await story::c7Friday(L, r, story::Ch5Result {});
}

/// After «Родители» (no workshop), he told her the dinner that night (parentsNight): she recalls dad's «когда привезёшь?».
KN_SANDBOX(c7_friday_parents_nika) {
    story::Ledger L;
    L.apply(story::ch7::ParentsToldKuni {});
    story::Ch7Result r { .yara = story::ch7::YaraNeverMet {} };
    co_await story::c7Friday(L, r, story::Ch5Result { .parents = story::ch5::ParentsNika {} });
}

/// The same evening on a cool road: her cool cuts of F1–F4.
KN_SANDBOX(c7_friday_cool) {
    story::Ledger L;
    L.bonds.papikBondToKuni = 2;
    story::Ch7Result r { .yara = story::ch7::YaraCalled {} };
    co_await story::c7Friday(L, r, story::Ch5Result {});
}
