// 5.6 «Родители» (voice only): Mom calls, he puts her on speaker, Kuni is in the room with the towel. Only the phone
// and the bubbles from it are drawn. The word «настоящую». ⭐ Ch5Parents.
#include <AUI/Traits/strings.h>
#include "story/02_world/04_care/Scenes.h"
#include "story/02_world/05_second_week/Images.h"

#include <kn/EditorHint.h>

#include <algorithm>

using namespace kn;

namespace story {

namespace {

Scene<world::second_week::Parents> joke(world::second_week::ParentsJoke e) {
    co_await papik(Say { .text = "Мам, я занят. Потом, ладно? Целую.", .at = Point { 0.8f, 0.15f }, .tailAt = Point { 1.05f, 0.25f } });   // he sits right of the phone, off the frame
    sound("buzz");
    co_await sfx("пик", Point { 0.62f, 0.62f });   // the hang-up (full-w8-D p. 14)
    co_await narrate("Сбрасывает. Уходит к себе. С мокрой головой.", Point { 0.5f, 0.1725f });
    co_return e;
}

/// Kuni is in the room, with the towel: the frame of her hearing something that is not about her (every answer but her own name).
void hurtFrame() {
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::second_week::towel_alone_hurt, .focus = { 0.5f, 0.45f } });
    fx(Fx::VIGNETTE);
}

/// «…Куни»: her name lands on her ears (the second half of the call is on the ears_up frame).
Scene<world::second_week::Parents> nameKuni(world::second_week::ParentsKuni e) {
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::second_week::ears_up, .focus = { 0.5f, 0.4f } });
    fx(Fx::SPARKLE);
    co_await papik(Say { .text = "…Куни", .at = Point { 0.88f, 0.14f }, .tailAt = Point { 1, 0.1f } });
    co_await mom(Say { .text = "какое странное имя", .at = Point { 0.14f, 0.7f }, .width = 0.22f, .tailAt = Point { 0, 0.5f } });
    co_return e;
}

/// Any other name (or none): the same frame as «Сбросить», she hears it from the bathroom. Mum's line is hers to the name.
template <typename E>
Scene<world::second_week::Parents> nameOther(E e, AStringView said, AStringView momSays) {
    hurtFrame();
    co_await papik(Say { .text = AString(said), .at = Point { 0.88f, 0.14f }, .tailAt = Point { 1, 0.1f } });
    co_await mom(Say { .text = AString(momSays), .at = Point { 0.14f, 0.7f }, .width = 0.22f, .tailAt = Point { 0, 0.5f } });
    co_return e;
}

/// A girl he could name to mum: offered by her bond, Yara also only if he met her (`open`); `why` is the editor's line.
struct Girl {
    AString button;
    world::second_week::ParentsName pick;
    bool open;
    AString why;
};

/// «а как зовут?» → who passes by bond. The lines of the editor tell for each why she is (green) or is not (red) there.
std::vector<Girl> girls(const Ledger& L, const world::wedding::Result& ch4) {
    using T = Thresholds;
    const auto& b = L.bonds;
    const auto bond = [](AStringView field, int value, int need) {
        return "{} = {} {} {}"_format(field, value, value >= need ? "≥" : "<", need);
    };
    const bool metYara = ch4.workshop();
    return {
        { "«Куни»", world::second_week::ParentsKuni {}, b.papikBondToKuni >= T::parentsKuni, bond("papikBondToKuni", b.papikBondToKuni, T::parentsKuni) },
        { "«Ника»", world::second_week::ParentsNika {}, b.papikBondToNika >= T::parentsNika, bond("papikBondToNika", b.papikBondToNika, T::parentsNika) },
        { "«Яра»", world::second_week::ParentsYara {}, metYara && b.papikBondToYara >= T::parentsYara,
          metYara ? bond("papikBondToYara", b.papikBondToYara, T::parentsYara) : AString("в мастерскую не ходил: Яры в истории нет") },
        { "«Мэй»", world::second_week::ParentsMei {}, b.papikBondToMei >= T::parentsMei, bond("papikBondToMei", b.papikBondToMei, T::parentsMei) },
    };
}

/// After mum's «а как зовут?». Nobody passes by bond = nobody to name, the choice is not given at all (not the choice's job).
Scene<world::second_week::ParentsName> askName(Ledger& L, const world::wedding::Result& ch4) {
    const auto candidates = girls(L, ch4);
    std::vector<EditorHintLineScope> hints;   // every page of the answer carries who was offered and why
    for (const auto& girl : candidates) {
        hints.emplace_back("{} {}: {}"_format(girl.open ? "✓" : "✗", girl.button, girl.why), girl.open ? editor_hint::YES : editor_hint::NO);
    }
    if (std::ranges::none_of(candidates, &Girl::open)) {
        EditorHintLineScope alone("«а как зовут?» не спрашивается: назвать некого, он выкручивается сам", editor_hint::NO);
        L.apply(world::second_week::ParentsNobody {});
        co_return world::second_week::ParentsNobody {};
    }
    std::vector<Option<world::second_week::ParentsName>> options;
    for (const auto& girl : candidates) {
        options.push_back({ .text = girl.button, .pick = girl.pick, .visible = girl.open });   // who was offered and why: the scopes above say it, on this page and on the answer's
    }
    options.push_back({ .text = "«…никого. Шучу»", .pick = world::second_week::ParentsNobody {} });
    // later lines read this choice via world::care::Result::girlNamedToMum(): the 🖼 «Камори» night (PseudoEndings.cpp, mum's text),
    // «Отцы и дети» (09_parents/ParentMeet.cpp: mum's «фотку пришли», dad's «а Ника эта твоя» on the balcony)
    co_return co_await choose<world::second_week::ParentsName>(L, std::move(options));
}

Scene<world::second_week::Parents> girlfriend(Ledger& L, const world::wedding::Result& ch4) {
    co_await papik(Say { .text = "У меня есть девушка.", .at = Point { 0.8364f, 0.175f }, .width = 0.225f, .tailAt = Point { 1, 0.2625f } });
    co_await narrate("Тишина в трубке. Долгая. Даже вода из крана капает тише.", Point { 0.5589f, 0.1725f });
    co_await mom(Say { .text = "…правда? а как зовут?", .at = Point { 0.525f, 0.5f }, .tailAt = Point { 0.6625f, 0.625f } });
    const auto name = co_await askName(L, ch4);
    co_return co_await match(name, [](world::second_week::ParentsKuni e) { return nameKuni(e); },
                                   [](world::second_week::ParentsNika e) { return nameOther(e, "…Ника", "Ника? хорошее имя."); },
                                   [](world::second_week::ParentsYara e) { return nameOther(e, "…Яра", "Яра. необычное имя."); },
                                   [](world::second_week::ParentsMei e) { return nameOther(e, "…Мэй", "Мэй? она что, иностранка?"); },
                                   [](world::second_week::ParentsNobody e) { return nameOther(e, "…никого. Шучу, мам.", "ну и шутки у тебя. ищи давай."); });
}

Scene<world::second_week::Parents> drop(world::second_week::ParentsDrop e) {
    // co_await narrate("Он сбрасывает. Не дослушав.", Point { 0.833f, 0.133f });
    co_await kuni(Say { .text = "это мама была", .at = Point { 0.2f, 0.2f }, .width = 0.3f, .tailAt = Point { -0.05f, 0.3f } });   // she, with the towel, left of the frame
    co_await papik(Say { .text = "Я знаю", .at = Point { 0.3f, 0.917f }, .width = 0.2f, .tailAt = Point { 0.34f, 1.05f } });   // under hers, from his hand with the phone off the bottom: from the right it stood right of her line (Story.NoBoxRightOfOrAboveAnEarlierOne)
    co_return e;
}

}   // namespace

Scene<world::second_week::Parents> ch5Parents(Ledger& L, const world::wedding::Result& ch4, const world::second_week::Hair& hair) {
    page();
    // the towel right, read first: it answers «Дальше я сам» of the page before; the call comes after it (w16 c: the
    // phone right was read first)
    // still shirtless from the wash (wave 5 D: the hair wash left him bare, here he was suddenly in the black shirt)
    panel({ .rect = { 0.55f, 0, 0.45f, 0.36f }, .bg = img::second_week::towel_reverse_bare, .focus = { 0.4801f, 0.4102f }, .zoom = 1.219f });
    if (std::holds_alternative<world::second_week::HairBrake>(hair)) {
        co_await narrate("Куня возвращается — забрать полотенце. Молча берёт и сушит ему голову. Злобно.", Point { 0.5f, 0.85f }, 0.92f);   // 0.85: at 0.8 its top lay on his chin (layout pass 3)   // low: at the top the four lines ran off the page and over her face (layout pass 1; pass 3: the head marks of towel_reverse_bare moved onto the faces)   // low: at the top the four lines ran off the page and over her face (layout pass 1)
    } else if (!std::holds_alternative<world::second_week::HairStay>(hair)) {
        // she dries him herself after his «дальше я сам»: the frame shows it, a caption here was read before the call next to it
        // (w1c, both readers)
        co_await beat();
    }

    panel({ .rect = { 0, 0, 0.55f, 0.36f }, .bg = img::second_week::phone_speaker, .focus = { 0.5f, 0.5f } });   // left now, read second (w16 c)
    screen({ .kind = ScreenKind::PHONE, .title = "19:40", .notifications = { { "Мама", "Входящий вызов" } } });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.3f, 0.9f });   // on the phone's body: at the top the English «bzzz» ran off the page and over «19:40» (layout pass 3); low on the towel under the phone, smaller by the page edge: it covered the ringing phone (w16 c)

    // co_await narrate("«Мама». Руки заняты. Громкую связь он жмёт локтем.", Point { 0.5f, 0.85f }, 0.92f);

    panel({ .rect = { 0, 0.36f, 1, 0.34f }, .bg = img::second_week::phone_speaker, .focus = { 0.5091f, 0.5711f }, .zoom = 1.3f, .ignoreValidationErrors = true });   // the boxes touching: checked by the author (2026-11-30)
    music("tension");
    co_await mom(Say { .text = "ну как ты там? нашёл кого-нибудь?", .at = Point { 0.75f, 0.1979f }, .tailAt = Point { 0.7f, 0.6125f } });   // a bit lower, off the long caption of the towel frame above, now on the right (w16 c)
    co_await mom(Say { .text = "когда уже настоящую найдёшь?", .at = Point { 0.425f, 0.375f }, .join = true, .tailAt = Point { 0.7f, 0.225f } });   // joined to her first line: one voice, one tail (w13 c)
    co_await mom(Say { .text = "а работаешь-то ты кем, скажи наконец?", .at = Point { 0.1381f, 0.75f }, .join = true, .tailAt = Point { 0.4625f, 0.3f } });   // the phone on the table; higher: ran out of the panel bottom (layout pass 1); the pair a bit apart: in English the two texts ran into each other (layout pass 3); touching the moved «когда уже…» (w13 c)

    // gloom over her, her hands stop (wave 7 D: «"Настоящую".» over a calm face)
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::second_week::towel_reverse_bare_gloom, .focus = { 0.5f, 0.35f }, .zoom = 1.6f });
    fx(Fx::FOCUS);
    // layout pass 3: both boxes right of him, over the steam: on the left they lay on her gloomy face, the point of the frame
    // co_await narrate("Полотенце на его голове замирает.", Point { 0.88f, 0.18f }, 0.22f);
    co_await narrate(ch4.list14() ? "«Настоящую». Четырнадцатый пункт. Он сам его вписал."
                                  : "«Настоящую».", Point { 0.88f, 0.62f }, 0.22f);

    const auto answer = co_await choose<world::second_week::ParentsAnswer>(L, {
        { .text = "Отмахнуться и уйти к себе", .pick = world::second_week::ParentsJoke {} },
        { .text = "«У меня есть девушка»", .pick = world::second_week::ParentsGirlfriend {} },
        { .text = "Сбросить", .pick = world::second_week::ParentsDrop {} },
    });

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::second_week::phone_speaker, .focus = { 0.5f, 0.5f }, .zoom = 1.1f });
    const world::second_week::Parents parents = co_await match(answer,
                                                [](world::second_week::ParentsJoke e) { return joke(e); },
                                                [&](world::second_week::ParentsGirlfriend) { return girlfriend(L, ch4); },
                                                [](world::second_week::ParentsDrop e) { return drop(e); });

    // «Куня остаётся… с полотенцем»: after the joke or the hang-up (a name has the frame itself, with its bubbles)
    const bool named = !std::holds_alternative<world::second_week::ParentsJoke>(parents) && !std::holds_alternative<world::second_week::ParentsDrop>(parents);
    if (!named) {
        // no smile after «настоящую» (full-w8-D p. 14: she smiled and blushed over the wet towel)
        hurtFrame();
        // «остаётся… с полотенцем в руках» on the frame where she holds it (wave 2 D: it stood on the towel on the sink)
        co_await narrate(std::holds_alternative<world::second_week::ParentsJoke>(parents) ? "Куня остаётся в ванной. Полотенце в её руках так и висит. Мокрое."
                                                                         : "Полотенце в её руках так и висит. Мокрое.", Point { 0.8436f, 0.1196f });
    }
    co_return parents;
}

}   // namespace story

KN_SANDBOX(ch5_parents) {
    story::Ledger L;
    co_await story::ch5Parents(L, story::world::wedding::Result {}, story::world::second_week::HairStay {});
}

/// Everyone passes by bond and he met Yara: «а как зовут?» offers Куни / Ника / Яра / Мэй / никого (the call by `--choices 1,i`).
KN_SANDBOX(ch5_parents_girls) {
    using T = story::Thresholds;
    story::Ledger L;
    L.bonds.papikBondToKuni = T::parentsKuni;
    L.bonds.papikBondToNika = T::parentsNika;
    L.bonds.papikBondToYara = T::parentsYara;
    L.bonds.papikBondToMei = T::parentsMei;
    co_await story::ch5Parents(L, story::world::wedding::Result { .airbrush = story::world::workshop::AirbrushGo {} },
                               story::world::second_week::HairStay {});
}

/// Only Nika passes (Yara has the bond but he stayed home: she is not in the story): Куни / Ника? no, Ника / никого.
KN_SANDBOX(ch5_parents_nika) {
    story::Ledger L;
    L.bonds.papikBondToNika = story::Thresholds::parentsNika;
    L.bonds.papikBondToYara = story::Thresholds::parentsYara;
    co_await story::ch5Parents(L, story::world::wedding::Result {}, story::world::second_week::HairStay {});
}
