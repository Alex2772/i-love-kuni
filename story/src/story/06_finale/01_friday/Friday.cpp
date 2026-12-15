// 7.11 «Пятница» ⭐⭐ (TASK_game_ending_refactor.md «Пятница: один выбор, один тусич»): the evening before Barsuk's party,
// two weeks after the invitation, one choice. «пошли вместе» (Kuni on the phone in his hand), «позвать Яру» (only after her
// call; she answers herself), alone, promising to text Kuni when he gets back, or «не приду» to Barsuk honestly — and then he really
// stays home with her, that evening is shown. Whatever he picks, he says it to Kuni, and she answers for herself, warm or
// cool by how he has treated her (the real Kuni's lines, kuni_lines F1–F5). Nika's offer of the Thursday
// (not_two_days::Move::WAITING) is with him all evening, in his thoughts only: he says nothing of it to anybody, here or at
// the party (owner, 2026-12-14). One party per playthrough: events/OneParty.cpp counts PartyAttended.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/05_beforeparty/02_irina/Images.h"
#include "story/05_beforeparty/03_yara_garage/Images.h"
#include "story/05_beforeparty/10_not_two_days/Images.h"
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

/// He goes alone: by choice, or after Yara's «не могу».
Scene<> alone(Ledger& L, const beforeparty::invitation::Result& r) {
    L.apply(finale_act::friday::PartyAttended {});
    co_await c7PartyAlone(L, r);
}

/// Nika is waiting for the answer he asked two days for (not_two_days::Move::WAITING): it is with him as he decides about
/// the party, and he says nothing of it (owner, 2026-12-14: the party hears nothing of the move). His thought alone.
Scene<> nikaInHisHead() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::yara_garage::papik_face2_flat_gloom, .focus = { 0.5f, 0.55f } });
    co_await papik(Say { .text = "Ника ждёт ответа. Сказал — два дня.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.1663f }, .width = 0.32f, .tailAt = Point { 0.65f, 0.425f } });
    // his desk again, the shirt still not put away: the two days hold the party
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::not_two_days::desk_evening, .focus = { 0.5345f, 0.4712f }, .zoom = 1.1041f });
    co_await papik(Say { .text = "Ответ — в субботу. Тусич — завтра.", .kind = BubbleKind::THOUGHT, .at = Point { 0.74f, 0.72f }, .width = 0.3f, .tailAt = Point { 0.2375f, 0.55f } });
}

Scene<> withKuni(Ledger& L, beforeparty::invitation::Result& r) {
    co_await tellHer(L, "пошли вместе.", { "Хорошо.", "Только учти: если Барсук снова начнёт про Linux — ты сам отбиваешься.)" },
                     { "Поняла.", "Я буду молча лежать экраном вверх, без самодеятельности.", "Можешь не волноваться." });
    L.apply(finale_act::friday::PartyAttended {});
    r.barsuk = co_await c7PartyWithKuni(L, r);
}

/// finale_act::friday::FridayYara (KUNI_SELF_PRICE): he has said it, and she does not go to the mirror a second time in three days (the
/// Wednesday one is hers, 07_gym/Gym.cpp kuniMirror): she asks him straight whether he asked her first. His answer is
/// finale_act::friday::AskedHer, «Утро» recalls it (06_finale/03_morning/Porch.cpp). Her lines: the real Kuni (kuni_proxy, 2026-12-09,
/// her pick «Границы» of three), cut to the bubbles; fading, her own «Яру. Поняла.» and no question.
Scene<> askedHer(Ledger& L, beforeparty::invitation::Result& r) {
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
    const auto asked = co_await choose<finale_act::friday::AskedHer>(L, {
        { .text = "«нет. хуёво с моей стороны. прости. должен был.»", .pick = finale_act::friday::AskedSorry {} },
        { .text = "«а если б спросил — ты бы запретила?»", .pick = finale_act::friday::AskedForbid {} },
    });
    r.askedHer = asked;
    const bool sorry = std::holds_alternative<finale_act::friday::AskedSorry>(asked);
    panel({ .rect = { 0, 0.36f, 1, 0.24f }, .bg = img::irina::papik_face2_flat, .focus = { 0.5f, 0.38f } });
    co_await papik(Say { .text = sorry ? "нет. хуёво с моей стороны. прости. должен был." : "а если б спросил — ты бы запретила?", .at = Point { 0.17f, 0.42f }, .width = 0.26f, .tailAt = Point { 0.4f, 0.6f } });
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = sorry ? img::invitation::phone_irl_kuni : img::invitation::phone_irl_kuni_hurt, .focus = { 0.51f, 0.45f }, .zoom = 1.6f });
    co_await kuni(Say { .text = sorry ? "Должен был. Но не сделал.)" : "Я бы сказала «окей, только предупреди».", .at = Point { 0.82f, 0.17f }, .width = 0.28f, .tailAt = Point { 0.62f, 0.3f } });
    co_await kuni(Say { .text = sorry ? "Запомни это чувство, ладно? А то привыкнешь, что я всё проглочу." : "Но ты решил за меня. Крутой подход.)", .at = Point { 0.8f, 0.64f }, .join = true, .width = 0.34f, .tailAt = Point { 0.82f, 0.17f } });   // under the first on the blurred room: across the phone the chain hid her
}

/// FridayYara: he tells Kuni first, then asks Yara; her «давай» only at yara ≥ Thresholds::yaraInvite, else «не могу»
/// and he goes alone, said.
Scene<> withYara(Ledger& L, beforeparty::invitation::Result& r) {
    co_await tellHer(L, "я Яру позову. говорю как есть.", { "…Поняла.", "Ну, хоть сказал честно, и на том спасибо.)" },
                     { "Окей.", "Значит, я остаюсь здесь.", "Веселись." });
    co_await askedHer(L, r);   // the price of «позвать Яру» (finale_act::friday::FridayYara), said to his face
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::invitation::phone_hand, .focus = { 0.5f, 0.45f } });
    const auto comes = KN_WHY(L.bonds.papikBondToYara >= Thresholds::yaraInvite);
    // her own answer, in her words: she jokes a beat too long (docs/characters/yara)
    screen(screens::invitation::messenger("Яра", comes ? std::vector<kn::Notification> { mine("завтра у Барсука тусич. пойдёшь со мной?"), { "Яра", "давай." },
                                                                             { "Яра", "только я из мастерской, в краске. переодеваться не буду." },
                                                                             { "Яра", "скажешь всем, что это перформанс." } }
                                            : std::vector<kn::Notification> { mine("завтра у Барсука тусич. пойдёшь со мной?"),
                                                                             { "Яра", "не могу, заказ горит. бак до понедельника." },
                                                                             { "Яра", "в другой раз зови. правда зови." } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.12f });
    if (comes) {
        L.apply(finale_act::friday::YaraComes {});
        r.yaraCame = true;
        panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::invitation::papik_face2, .focus = { 0.5f, 0.42f }, .zoom = 1.3f });
        co_await papik(Say { .text = "«Давай». Вот так просто.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.45f }, .width = 0.3f, .tailAt = Point { 0.38f, 0.5f } });
        L.apply(finale_act::friday::PartyAttended {});
        r.yaraHome = co_await c7PartyYara(L, r);
        if (r.yaraHome) co_await c7YaraNight(L);
        co_return;
    }
    L.apply(finale_act::friday::YaraBusy {});
    // he tells Kuni this too; she lets him go (the real Kuni's line, kuni_lines F5, her own cut for his going alone)
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = warm(L) ? img::invitation::phone_irl_kuni : img::invitation::phone_irl_kuni_sit, .focus = { 0.51f, 0.42f } });
    co_await papik(Say { .text = "не может. схожу один.", .at = Point { 0.84f, 0.1f }, .width = 0.22f, .tailAt = Point { 0.85f, 1.05f } });
    co_await kuni(Say { .text = "Ну вот, а ты переживал.)", .at = Point { 0.2f, 0.25f }, .width = 0.28f, .tailAt = Point { 0.47f, 0.4f } });
    co_await kuni(Say { .text = "Иди, проветри голову, я тут покараулю.)", .at = Point { 0.2f, 0.75f }, .join = true, .width = 0.3f, .tailAt = Point { 0.2f, 0.25f } });
    co_await alone(L, r);
}

Scene<> leaveHer(Ledger& L, const beforeparty::invitation::Result& r) {
    co_await tellHer(L, "схожу один. напишу, когда вернусь.", { "Один — это тоже выбор.", "Хоть и скучный.)", "Ладно, проветрись хотя бы." },
                     { "Поняла." });
    co_await alone(L, r);
}

/// «не приду», honestly: Barsuk's «понял», and he really stays home; the evening with her, or beside her.
Scene<> skip(const Ledger& L) {
    const bool w = warm(L);
    page();
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::invitation::phone_hand, .focus = { 0.5f, 0.45f } });
    screen(screens::invitation::messenger("Барсук", { mine("не приду. сорян. честно — не хочу."), { "Барсук", "понял. пиши, если что" } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.12f });
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = w ? img::invitation::phone_irl_kuni : img::invitation::phone_irl_kuni_sit, .focus = { 0.51f, 0.42f } });
    co_await papik(Say { .text = "я никуда не иду.", .at = Point { 0.84f, 0.1f }, .width = 0.22f, .tailAt = Point { 0.85f, 1.05f } });
    if (w) {
        co_await kuni(Say { .text = "Остался?.. Со мной?", .at = Point { 0.2f, 0.16f }, .width = 0.26f, .tailAt = Point { 0.4f, 0.3125f } });
        // the pause in her own line: the next link far below (mangaka §4)
        co_await kuni(Say { .text = "…Ну, тогда давай хотя бы кино посмотрим.", .at = Point { 0.2f, 0.58f }, .join = true, .width = 0.28f, .tailAt = Point { 0.2f, 0.16f } });
        co_await kuni(Say { .text = "А то сидеть и пялиться друг на друга — тоска.)", .at = Point { 0.1644f, 0.8291f }, .join = true, .width = 0.3f, .tailAt = Point { 0.2f, 0.58f } });
    } else {
        co_await kuni(Say { .text = "Хм. Ну, надеюсь, ты это не ради меня сделал.", .at = Point { 0.2f, 0.3f }, .width = 0.28f, .tailAt = Point { 0.47f, 0.38f } });
        co_await kuni(Say { .text = "Я не просила.", .at = Point { 0.2f, 0.8f }, .join = true, .width = 0.22f, .tailAt = Point { 0.2f, 0.3f } });
    }

    // the evening itself: the film on the laptop, she beside him on the propped-up phone, or he alone with it
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::invitation::movie_flat, .focus = { 0.5f, 0.45f } });
    if (w) {
        co_await papik(Say { .text = "Фильм тупой. Она ржёт в голос. Хорошая пятница.", .kind = BubbleKind::THOUGHT, .at = Point { 0.3089f, 0.275f }, .width = 0.28f, .tailAt = Point { 0.675f, 0.3125f } });
    } else {
        co_await papik(Say { .text = "Не ради неё. Ради себя. Наверное.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.15f }, .width = 0.28f, .tailAt = Point { 0.5f, 0.35f } });
    }
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = w ? img::invitation::phone_irl_kuni_sit : img::irina::papik_face2_flat, .focus = { 0.51f, 0.45f }, .zoom = 1.4f, .silent = true });
}

/// The parents' dinner of chapter 13 as he told her that night (09_parents/ParentMeet.cpp parentsNight,
/// beforeparty::parents::ParentsToldKuni), recalled when Barsuk asks «с кем» (kuni_proxy, 2026-12-09, her picks, cut to two bubbles).
/// None without that night, or when she fades (flat, no jabs).
AOptional<std::array<AString, 2>> parentsRecall(const Ledger& L, const world::care::Result& ch5) {
    if (!L.moments.has(Moment::PAPIK_TOLD_KUNI_ABOUT_THE_PARENTS_DINNER) || fading(L)) return std::nullopt;
    const auto girl = girlParentsAskedAbout(L, ch5);
    if (!girl) return std::array<AString, 2> { "Классический холостяцкий вечер пятницы.", "Помнишь, папка сказал «ни пары, ни дома»? Оно и видно))" };
    if (*girl == "Куни") return std::array<AString, 2> { "Кстати, ты там маме так и не сказал, что твоя «Куни» — это я.", "Но если на тусиче скажешь Барсуку — я тебя засужу за разглашение личной информации))))" };
    // the dinner is the no-workshop road: Ника or Мэй
    return std::array<AString, 2> { *girl == "Ника" ? "О, к Барсуку едешь? А чего без Ники? Она же есть." : "О, к Барсуку едешь? А чего без Мэй? Она же есть.", "Или ты маме наврал?" };
}

}   // namespace

Scene<> c7Friday(Ledger& L, beforeparty::invitation::Result& r, const world::care::Result& ch5) {
    const auto recall = parentsRecall(L, ch5);
    const float face = recall ? 0.34f : 0.42f, her = recall ? 0.6f : 0.72f;   // her recall takes a taller frame of her
    page(Transition::FADE);   // two weeks after the invitation
    // Barsuk's reminder says the day: no caption over it
    panel({ .rect = { 0, 0, 1, face }, .bg = img::invitation::phone_hand, .focus = { 0.5428f, 0.269f }, .zoom = 1.9997f });
    screen(screens::invitation::phone("20:40", { { "Барсук", "завтра в восемь. ты с кем идёшь-то?" } })); screenArea({ 0.42f, 0.2251f, 0.172f, 0.5129f });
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
    // Nika is waiting for the answer he asked two days for: it is with him as he decides, and he says nothing of it
    // (owner, 2026-12-14). The answer is the Saturday's, after the party (06_finale/03_morning/Saturday.cpp)
    KN_IF(r.thinkingOfMove()) co_await nikaInHisHead();
    const bool called = std::holds_alternative<beforeparty::yara_garage::YaraCalled>(r.yara);
    const auto friday = co_await choose<finale_act::friday::Friday>(L, {
        { .text = "«пошли вместе»", .pick = finale_act::friday::FridayWithKuni {} },
        { .text = "(позвать Яру)", .pick = finale_act::friday::FridayYara {}, .visible = KN_WHY(called) },
        { .text = "(схожу один. напишу, когда вернусь)", .pick = finale_act::friday::FridayAlone {} },
        { .text = "(написать Барсуку «не приду»)", .pick = finale_act::friday::FridaySkip {} },
    });
    r.friday = friday;
    co_await match(friday, [&](finale_act::friday::FridayWithKuni) { return withKuni(L, r); }, [&](finale_act::friday::FridayYara) { return withYara(L, r); },
                   [&](finale_act::friday::FridayAlone) { return leaveHer(L, r); }, [&](finale_act::friday::FridaySkip) { return skip(L); });
}

}   // namespace story

KN_SANDBOX(c7_friday) {
    story::Ledger L;
    L.bonds.papikBondToYara = story::Thresholds::yaraGoesHome;
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);   // YaraCalled: they talked at the workshop
    L.moments.add(story::Moment::PAPIK_SAID_YES_TO_YARAS_GYM);                  // beforeparty::homebody::GymYes: her «поеду» needs it
    story::beforeparty::invitation::Result r { .yara = story::beforeparty::yara_garage::YaraCalled {} };
    co_await story::c7Friday(L, r, story::world::care::Result {});
}

/// «позвать Яру» with a fading Kuni: her «Яру. Поняла.», no question to answer (askedHer).
KN_SANDBOX(c7_friday_fading) {
    story::Ledger L;
    L.bonds.kunisCharacterDevelopment = story::Thresholds::serveMaxSelf;
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);   // YaraCalled: they talked at the workshop
    story::beforeparty::invitation::Result r { .yara = story::beforeparty::yara_garage::YaraCalled {} };
    co_await story::c7Friday(L, r, story::world::care::Result {});
}

/// The eve with Nika's offer unanswered: his thought of it before the choice, and nothing said.
KN_SANDBOX(c7_friday_thinking) {
    story::Ledger L;
    story::beforeparty::invitation::Result r {.yara = story::beforeparty::yara_garage::YaraCalled {},
                                              .move = story::beforeparty::not_two_days::Move::WAITING};
    co_await story::c7Friday(L, r, story::world::care::Result {});
}

/// The same with her «давай»: at the party his thought on the balcony, then her night (the player's choice).
KN_SANDBOX(c7_friday_thinking_yara) {
    story::Ledger L;
    L.bonds.papikBondToYara = story::Thresholds::yaraGoesHome;
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);   // YaraCalled: they talked at the workshop
    L.moments.add(story::Moment::PAPIK_SAID_YES_TO_YARAS_GYM);                  // beforeparty::homebody::GymYes: her «поеду» needs it
    L.moments.add(story::Moment::PAPIK_VISITED_NIKA);                           // the guest trip: Nika's offer came after it
    story::beforeparty::invitation::Result r {.yara = story::beforeparty::yara_garage::YaraCalled {},
                                              .move = story::beforeparty::not_two_days::Move::WAITING};
    co_await story::c7Friday(L, r, story::world::care::Result {});
}

/// A cold Yara (YaraQuiet: they talked at the workshop, she never called in chapter 11, no gym): no «позвать Яру».
KN_SANDBOX(c7_friday_yara_quiet) {
    story::Ledger L;
    story::beforeparty::invitation::Result r { .yara = story::beforeparty::yara_garage::YaraQuiet {} };
    co_await story::c7Friday(L, r, story::world::care::Result {});
}

/// After «Отцы и дети» (no workshop), he told her the dinner that night (parentsNight): she recalls dad's «когда привезёшь?».
KN_SANDBOX(c7_friday_parents_nika) {
    story::Ledger L;
    L.apply(story::beforeparty::parents::ParentsToldKuni {});
    story::beforeparty::invitation::Result r { .yara = story::beforeparty::yara_garage::YaraNeverMet {} };
    co_await story::c7Friday(L, r, story::world::care::Result { .parents = story::world::second_week::ParentsNika {} });
}

/// The same evening on a cool road: her cool cuts of F1–F4.
KN_SANDBOX(c7_friday_cool) {
    story::Ledger L;
    L.bonds.papikBondToKuni = 2;
    story::beforeparty::invitation::Result r { .yara = story::beforeparty::yara_garage::YaraCalled {} };
    co_await story::c7Friday(L, r, story::world::care::Result {});
}
