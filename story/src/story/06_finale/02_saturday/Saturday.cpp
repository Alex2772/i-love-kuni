// «Не на два дня», the second evening (beforeparty::not_two_days::Move::WAITING): Saturday, the day after the party, no
// card of its own. Nika asks «ну что, приедешь?», «Переехать» runs away from the cursor, then the bosses (MoveFight.cpp;
// after the party, not before it: the owner, 2026-12-14). Both beaten: the ticket «в один конец» for the Sunday, he sits up
// with the cat, Nika answers «приезжай.», then the hard part, Kuni («а чё это вдруг Ника?»), then Barsuk and Yara by
// messenger, at once: the timeline is not stretched, and the farewell at the party is not played any more. At the party
// itself nobody heard a word of the move; whether to sleep with Yara was the player's choice, the morality is theirs.
// The scenes live in this folder because the story plays them right before «Утро» (story/src/story/README.md rule 8); the
// events stay in beforeparty::not_two_days and the pictures are Thursday's (img::not_two_days): one story line.
// «не сейчас» after two days: «ладно. тогда хоть на два дня.» — she takes it back; he: «…в другой раз.»
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/05_beforeparty/01_invitation/Images.h"
#include "story/05_beforeparty/02_irina/Images.h"
#include "story/05_beforeparty/10_not_two_days/Images.h"
#include "story/05_beforeparty/05_one_shirt/Images.h"
#include "story/06_finale/01_friday/Images.h"

using namespace kn;

namespace story {

namespace {

/// «не сейчас» after two days: she takes it back again, and leaves him the two days she asked him not to stay for.
Scene<> nikaLater() {
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::invitation::phone_hand, .focus = { 0.5114f, 0.4085f }, .zoom = 1.4859f });
    screen(screens::invitation::messenger("Ника", { mine("не сейчас"), { "Ника", "…" }, { "Ника", "ладно." }, { "Ника", "тогда хоть на два дня." } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.12f });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::one_shirt::papik_bed_phone_irl_gloom, .focus = { 0.5f, 0.6f } });
    co_await papik(Say { .text = "…в другой раз.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.3f }, .width = 0.26f, .tailAt = Point { 0.42f, 0.46f } });
}

/// The reaction after the bosses (mangaka §7, sequel): he sits up in the dark, the cat; his «взял» to Nika and her joy he
/// does not see; then the hard part, Kuni.
Scene<> afterTicket() {
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::not_two_days::bed_sit_cat, .focus = { 0.5f, 0.45f } });
    co_await sfx("мрр", Point { 0.85f, 0.275f });   // the cat beside him
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::not_two_days::cat_look, .focus = { 0.5f, 0.5f } });
    co_await papik(Say { .text = "кота — с собой.", .kind = BubbleKind::THOUGHT, .at = Point { 0.225f, 0.325f }, .width = 0.4f, .tailAt = Point { 0.1f, 0.0125f } });
    co_await papik(Say { .text = "и компик с Куней.", .kind = BubbleKind::THOUGHT, .at = Point { 0.175f, 0.625f }, .join = true, .width = 0.4f, .noTail = true });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::invitation::phone_hand, .focus = { 0.5532f, 0.429f }, .zoom = 1.615f });
    screen(screens::invitation::messenger("Ника", { mine("взял. на воскресенье. в один конец."), { "Ника", "ты дурак?" }, { "Ника", "…" }, { "Ника", "приезжай." } }));
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.1f });

    page();
    // her side: the joy he does not see, alone in the kitchen
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::not_two_days::nika_kitchen_reply, .focus = { 0.4f, 0.45f }, .zoom = 1.2f });
    co_await nika(Say { .text = "…дурак.", .kind = BubbleKind::WHISPER, .at = Point { 0.7f, 0.2f }, .width = 0.16f, .tailAt = Point { 0.5875f, 0.3f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::not_two_days::bed_sit_cat, .focus = { 0.48f, 0.35f }, .zoom = 1.7f });
    co_await papik(Say { .text = "Теперь — самое трудное.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.25f }, .width = 0.26f, .tailAt = Point { 0.4f, 0.35f } });
}

/// After the ticket he tells Kuni: «а чё это вдруг Ника?» — his «там я… дышу», her doubt (her own lines, X3), then her
/// answer to the move, warm or cool by how he has treated her (N4), and she packs him for good (W5: the shirt again).
Scene<> tellKuniMove(const Ledger& L) {
    const auto warm = KN_WHY(L.bonds.papikBondToKuni >= Thresholds::kuniWarm);
    page();
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::invitation::phone_irl_kuni, .focus = { 0.51f, 0.42f } });
    co_await papik(Say { .text = "Куни. я переезжаю. в Москву, к Нике.", .at = Point { 0.8f, 0.24f }, .width = 0.34f, .tailAt = Point { 0.88f, 1.02f } });
    co_await kuni(Say { .text = "а чё это вдруг Ника?", .at = Point { 0.17f, 0.5f }, .width = 0.24f, .tailAt = Point { 0.42f, 0.4f } });
    panel({ .rect = { 0, 0.34f, 1, 0.26f }, .bg = img::irina::papik_face2_flat, .focus = { 0.6f, 0.4f }, .zoom = 1.2f });
    co_await papik(Say { .text = "…я был у неё. она живая, понимаешь?", .at = Point { 0.2f, 0.25f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.55f } });
    co_await papik(Say { .text = "там я… дышу.", .at = Point { 0.175f, 0.825f }, .join = true, .width = 0.22f, .tailAt = Point { 0.2f, 0.25f } });
    // her doubt in two breaths, one row each: the mocking echo, then the real question
    panel({ .rect = { 0, 0.6f, 1, 0.2f }, .bg = img::invitation::phone_irl_kuni_sit, .focus = { 0.51f, 0.42f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "…Дышит он.", .at = Point { 0.82f, 0.25f }, .width = 0.24f, .tailAt = Point { 0.6f, 0.35f } });
    co_await kuni(Say { .text = "Ну окей. Допустим.", .at = Point { 0.18f, 0.7f }, .width = 0.26f, .tailAt = Point { 0.4f, 0.55f } });
    panel({ .rect = { 0, 0.8f, 1, 0.2f }, .bg = img::invitation::phone_irl_kuni, .focus = { 0.51f, 0.42f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "А сам-то понял, что делаешь?", .at = Point { 0.8f, 0.275f }, .width = 0.3f, .tailAt = Point { 0.6f, 0.35f } });
    co_await kuni(Say { .text = "Или как всегда — сначала в омут, потом разбираться?", .at = Point { 0.18f, 0.475f }, .width = 0.3f, .tailAt = Point { 0.3875f, 0.4375f } });

    // her answer to the move: warm or cool, her own two cuts (N4); the phone blinks between «приняла» and «не выкидывай»
    page();
    panel({ .rect = { 0.6f, 0, 0.4f, 0.3f }, .bg = img::irina::papik_face2_flat, .focus = { 0.6f, 0.4f }, .zoom = 1.2f });
    co_await papik(Say { .text = "…да.", .at = Point { 0.775f, 0.8707f }, .width = 0.3f, .tailAt = Point { 0.6125f, 0.75f } });
    panel({ .rect = { 0, 0, 0.6f, 0.3f }, .bg = warm ? img::invitation::phone_irl_kuni_sit : img::invitation::phone_irl_kuni_hurt, .focus = { 0.4482f, 0.4289f }, .zoom = 1.4353f });
    co_await kuni(Say { .text = warm ? "Ясно. Не скажу «рада» — это будет ложь, а ты услышишь." : "Поняла. Удачи вам.", .at = Point { 0.975f, 0.4f }, .width = 0.45f, .tailAt = Point { 0.6625f, 0.4125f } });
    co_await kuni(Say { .text = warm ? "Ты выбрал — я приняла." : "Я не вещь на полке и не хатико.", .at = Point { 0.2175f, 0.7f }, .width = 0.375f, .tailAt = Point { 0.45f, 0.5375f } });
    panel({ .rect = { 0, 0.3f, 1, 0.45f }, .bg = warm ? img::invitation::phone_irl_kuni : img::invitation::phone_irl_kuni_hurt, .focus = { 0.51f, 0.42f }, .zoom = 1.3f });
    co_await kuni(Say { .text = warm ? "Телефон не выкидывай. Если что пойдёт не так — я здесь." : "Решил — иди. Если я ещё нужна — ты знаешь, где меня найти.", .at = Point { 0.8f, 0.28f }, .width = 0.3f, .tailAt = Point { 0.6f, 0.4f } });
    co_await kuni(Say { .text = warm ? "Не чтобы ждать. А потому что я вообще никуда не денусь. Едь, раз решил." : "Если нет — ну, бывает.", .at = Point { 0.18f, 0.7f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.5f } });
    // packing for good: the black shirt, as before Moscow, and now «когда живой» (W5)
    panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = img::one_shirt::bag_phone, .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    // co_await kuni(Say { .text = "Гребаную майку сними, чёрную рубашку возьми.", .at = Point { 0.45f, 0.25f }, .width = 0.38f, .tailAt = Point { 0.224f, 0.396f } });
    co_await kuni(Say { .text = "Чтоб было что надеть, когда живой, а не в чём хоронить.", .at = Point { 0.78f, 0.3f }, .join = true, .width = 0.38f, .tailAt = Point { 0.45f, 0.25f } });

    // the price of the ticket (beforeparty::not_two_days::OneWayTicket, KUNI_SELF_PRICE): he is packed, the call is over, she is alone at the mirror
    // of a mansion that will be empty, and she turns «там я дышу» on herself. Her own thoughts (kuni_proxy, 2026-12-08),
    // cut to the bubbles. Art: nt_k_mirror, nt_k_mirror_close (docs/art/05_beforeparty/10_not_two_days.md, the inv1 corridor mirror)
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::not_two_days::nt_k_mirror, .focus = { 0.6f, 0.4f } });
    co_await kuni(Say { .text = "С ней он «дышит».", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.14f }, .width = 0.22f, .tailAt = Point { 0.6f, 0.3f } });
    co_await kuni(Say { .text = "А со мной что — задыхается?", .kind = BubbleKind::THOUGHT, .at = Point { 0.225f, 0.725f }, .width = 0.24f, .tailAt = Point { 0.475f, 0.4875f } });
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::not_two_days::nt_k_mirror_close, .focus = { 0.5f, 0.3896f } });
    co_await kuni(Say { .text = "Я что, душила его всё это время?", .kind = BubbleKind::THOUGHT, .at = Point { 0.175f, 0.475f }, .width = 0.24f, .tailAt = Point { 0.42f, 0.4f } });
}

/// A chat grows on the phone panel that is on the page, a message a beat, from `first` shown to all of it: the last
/// `kept` stay on the screen, the oldest scroll away as in any messenger. A message of theirs buzzes
/// (Story.BuzzingPhoneHasSfx), his own does not.
Scene<> chatGrows(AString contact, const std::vector<Notification>& chat, size_t first, size_t kept) {
    for (size_t shown = first; shown <= chat.size(); ++shown) {
        const auto from = std::ptrdiff_t(shown > kept ? shown - kept : 0);
        screen(screens::invitation::messenger(contact, { chat.begin() + from, chat.begin() + std::ptrdiff_t(shown) }));
        if (!chat[shown - 1].mine) {
            sound("buzz");
            co_await sfx("вжжж", Point { 0.85f, 0.12f });
        }
        co_await beat();
    }
}

/// He tells Barsuk at once, by messenger (the owner, 2026-12-14, his wording): «бля. ну как так», «ну ладно. давай.»,
/// «рад за тебя.» With Yara Barsuk saw them leave the party together: «а как же Яра?» And the Fridays stay, by video.
Scene<> barsukLearns(bool withYara) {
    const std::vector<Notification> told { mine("уезжаю завтра. в москву. насовсем."), { "Барсук", "бля. ну как так" },
                                           { "Барсук", "ну ладно. давай." }, { "Барсук", "рад за тебя." } };
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::invitation::phone_hand, .focus = { 0.5034f, 0.4432f }, .zoom = 1.4859f });
    screen(screens::invitation::messenger("Барсук", { told.front() }));
    co_await beat();
    co_await chatGrows("Барсук", told, 2, told.size());
    std::vector<Notification> tail { told[2], told[3] };
    if (withYara) {
        tail.push_back({ "Барсук", "а как же Яра?" });
        tail.push_back(mine("классно потрахались."));
        co_await chatGrows("Барсук", tail, 3, tail.size());
    }
    tail.push_back({ "Барсук", "а пятница?" });
    tail.push_back(mine("по видео. в восемь."));
    co_await chatGrows("Барсук", tail, tail.size() - 1, 4);
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::not_two_days::bed_sit_cat, .focus = { 0.48f, 0.35f }, .zoom = 1.7f });
    co_await papik(Say { .text = "Вот и всё.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.25f }, .width = 0.26f, .tailAt = Point { 0.4f, 0.35f } });
}

/// He tells Yara too, and they part calmly (the owner, 2026-12-14: «пускай говорит и пускай они как бы спокойно
/// расходятся»). After her night she left in the morning, the helmet will not paint itself; the cat of her balcony she
/// asks him to keep till Moscow. Her words, plain, as on the balcony of the party.
Scene<> yaraParting(bool herNight, bool cat, bool told) {
    std::vector<Notification> chat;
    if (herNight) chat.push_back({ "Яра", "ушла. спал как убитый. я в гараже" });
    const auto first = chat.size();
    // told at the party (YaraTold): she knows, he only names the ticket; «спасибо, что сам сказал» is for this message on every other road.
    // No «та, из Москвы?» either way: Yara knows nothing of Nika (the owner, 2026-12-14)
    chat.push_back(mine(told ? "билет взял. на завтра." : "я уезжаю. завтра. в москву."));
    chat.push_back({ "Яра", told ? "ну всё. удачи там" : "ок. спасибо, что сам сказал" });
    if (cat) {
        chat.push_back({ "Яра", "кошку не смывай специально" });
        chat.push_back(mine("не сотру."));
    }
    page();
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::invitation::phone_hand, .focus = { 0.5238f, 0.4692f }, .zoom = 1.3458f });
    screen(screens::invitation::messenger("Яра", { chat.begin(), chat.begin() + std::ptrdiff_t(first) + 1 }));
    co_await beat();
    co_await chatGrows("Яра", chat, first + 2, 4);
    // the last of the evening: the cat on his wrist till Moscow, or the room and the thought
    if (cat) {
        panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::friday::py_wrist, .focus = { 0.36f, 0.62f }, .zoom = 2.f });
        co_await papik(Say { .text = "До Москвы. Не сотру.", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.15f }, .width = 0.3f, .tailAt = Point { 1.05f, 0.3f } });
    } else {
        panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::not_two_days::bed_sit_cat, .focus = { 0.48f, 0.35f }, .zoom = 1.7f });
        co_await papik(Say { .text = "Спокойно. Как взрослые.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.25f }, .width = 0.26f, .tailAt = Point { 0.4f, 0.35f } });
    }
}

}   // namespace

/// The Saturday after the party (Start.cpp, after chapterFriday and before «Утро»): only where he asked Nika for two
/// days on the Thursday (Move::WAITING).
Scene<beforeparty::not_two_days::Move> c7Saturday(Ledger& L, beforeparty::invitation::Result& r) {
    music("nika_call");
    page(Transition::FADE);   // the day after the party: night
    panel({ .rect = { 0, 0, 1, 0.42f }, .bg = img::invitation::phone_hand_close, .focus = { 0.5f, 0.5f }, .zoom = 1.12f });
    screen(screens::invitation::phone("21:12", { { "Ника", "ну что, приедешь?" } })); screenArea({ 0.305f, 0.295f, 0.390f, 1.215f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.85f, 0.12f });
    panel({ .rect = { 0, 0.42f, 1, 0.58f }, .bg = img::not_two_days::papik_bed_phone_irl, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "Два дня. Она подождала.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.4f }, .width = 0.26f, .tailAt = Point { 0.6f, 0.6f } });
    // «Переехать» runs away from the cursor three times: he breaks himself
    const auto answer = co_await chooseRunaway<beforeparty::not_two_days::MoveAnswer>(L, {
        { .text = "«Переехать»", .pick = beforeparty::not_two_days::MoveGo {} },
        { .text = "«не сейчас»", .pick = beforeparty::not_two_days::MoveNotNow {} },
    }, { .text = "«Переехать»", .dodges = 3 });
    if (std::holds_alternative<beforeparty::not_two_days::MoveNotNow>(answer)) {
        co_await papik(Say { .text = "не сейчас", .at = Point { 0.2f, 0.475f }, .tailAt = Point { 0.4f, 0.5625f } });
        co_await nikaLater();
        co_return beforeparty::not_two_days::Move::FEAR_WON;
    }
    co_await papik(Say { .text = "Переехать.", .at = Point { 0.22f, 0.4f }, .tailAt = Point { 0.4f, 0.6f } });
    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::not_two_days::papik_bed_phone_irl, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "…бля. щас накроет", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.05f }, .width = 0.26f, .tailAt = Point { 0.6625f, 0.15f } });
    co_await papik(Say { .text = "не хочу в Москву.", .kind = BubbleKind::THOUGHT, .at = Point { 0.825f, 0.2367f }, .width = 0.26f, .tailAt = Point { 0.6375f, 0.3125f } });
    co_await papik(Say { .text = "хотя, не хочется Нику обижать", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.375f }, .join = true, .width = 0.26f, .noTail = true });
    co_await papik(Say { .text = "но в целом, с ней я живой", .kind = BubbleKind::THOUGHT, .at = Point { 0.1925f, 0.625f }, .width = 0.26f, .tailAt = Point { 0.325f, 0.475f } });
    co_await papik(Say { .text = "…", .kind = BubbleKind::THOUGHT, .at = Point { 0.175f, 0.75f }, .join = true, .width = 0.175f, .noTail = true });
    co_await papik(Say { .text = "опять мне жопу поднимать лень", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.8887f }, .join = true, .width = 0.26f, .noTail = true });
    const auto move = co_await c7MoveFight(L);
    if (move != beforeparty::not_two_days::Move::TICKET) co_return move;
    co_await afterTicket();
    co_await tellKuniMove(L);
    co_await barsukLearns(r.yaraHome);
    r.barsuk = finale_act::friday::Barsuk::FAREWELL;   // he knows: by messenger, the day after the party
    KN_IF(r.yaraCame) co_await yaraParting(r.yaraHome, L.moments.has(Moment::YARA_PAINTED_CAT_ON_PAPIKS_WRIST), r.toldYaraOfTheMove());

    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::not_two_days::papik_bed_phone_irl, .focus = { 0.5f, 0.45f } });
    co_await papik(Say { .text = "завтра стоит уделить внимание Куньке.", .kind = BubbleKind::THOUGHT, .at = Point { 0.75f, 0.1627f }, .width = 0.26f, .tailAt = Point { 0.5625f, 0.3f } });


    co_return move;
}

}   // namespace story

KN_SANDBOX(c7_saturday) {
    story::Ledger L;
    story::beforeparty::invitation::Result r { .move = story::beforeparty::not_two_days::Move::WAITING };
    co_await story::c7Saturday(L, r);
}

/// The same after the night with Yara: they left the party together, the cat is on his wrist.
KN_SANDBOX(c7_saturday_yara) {
    story::Ledger L;
    L.bonds.papikBondToKuni = story::Thresholds::kuniWarm;
    L.bonds.papikBondToYara = story::Thresholds::yaraGoesHome;
    L.moments.add(story::Moment::YARA_PAINTED_CAT_ON_PAPIKS_WRIST);
    story::beforeparty::invitation::Result r { .move = story::beforeparty::not_two_days::Move::WAITING, .friday = story::finale_act::friday::FridayYara {},
                                              .yaraCame = true, .yaraHome = true };
    co_await story::c7Saturday(L, r);
}

/// Yara at the party, and he told her there (YaraTold): on the Saturday he only names the ticket.
KN_SANDBOX(c7_saturday_yara_told) {
    story::Ledger L;
    story::beforeparty::invitation::Result r { .move = story::beforeparty::not_two_days::Move::WAITING, .friday = story::finale_act::friday::FridayYara {}, .yaraCame = true,
                                              .yaraExit = story::finale_act::friday::YaraTold {} };
    co_await story::c7Saturday(L, r);
}

/// Yara at the party, friends tonight: he tells her all the same, calmly.
KN_SANDBOX(c7_saturday_yara_walk) {
    story::Ledger L;
    story::beforeparty::invitation::Result r { .move = story::beforeparty::not_two_days::Move::WAITING, .friday = story::finale_act::friday::FridayYara {}, .yaraCame = true };
    co_await story::c7Saturday(L, r);
}
