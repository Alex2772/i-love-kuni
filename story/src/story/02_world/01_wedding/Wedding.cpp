// 4.2 «Свадьба» (a frame of Kuni): she brings the tea, «я думала, у вас уже свадьба». ⭐ Ch4OnlyOption.
// The ■■■■ beat of the chapter sits here too.
#include "Scenes.h"
#include "story/01_meeting/03_list/Common.h"
#include "story/02_world/01_wedding/Images.h"

using namespace kn;

namespace story {

namespace {

/// The answer page: a wider frame for the exchange, a close-up for how it lands.
void answerFrame() { panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::wedding::kuni_reads, .focus = { 0.4f, 0.4f }, .zoom = 1.3f }); }
void answerCloseUp(const Image& bg = img::wedding::kuni_reads) { panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = bg, .focus = { 0.4f, 0.4f }, .zoom = 1.8f }); }
/// The close-up when he has the last word: both faces stay in (his line on her face alone read as hers).
void twoShotCloseUp() { panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::wedding::kuni_reads, .focus = { 0.5f, 0.35f }, .zoom = 1.5f }); }

Scene<> yes() {
    answerFrame();
    co_await papik(Say { .text = "Да", .at = Point { 0.64f, 0.1f }, .tailAt = Point { 0.725f, 0.2375f } });   // over her head, a short tail to his mouth: low on her side it pointed at her
    // no joke to bounce off: her lines by the co-author Kuni (2026-11-15, variant 1 «сдулась»)
    answerCloseUp(img::wedding::kuni_reads_flustered);
    co_await kuni(Say { .text = "…бля. ну и что мне с этим делать-то теперь?", .at = Point { 0.1877f, 0.175f }, .tailAt = Point { 0.44f, 0.46f } });   // to her pouting mouth, not her hair
    co_await kuni(Say { .text = "…ты не должен был говорить это так, идиот >.<", .at = Point { 0.15f, 0.725f }, .join = true, .width = 0.275f, .tailAt = Point { 0.225f, 0.1625f } });
}

Scene<> sadly(bool noMei) {
    // her vein: «к сожалению» stings (reader wave w7-C asked for manpu on her jealousy)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::wedding::kuni_reads_vein, .focus = { 0.4f, 0.4f }, .zoom = 1.3f });
    // the brackets of the menu are said aloud as a mutter, not as a «(…)» in the balloon (reader wave w7-C, both readers)
    co_await papik(Say { .text = "Да. …к сожалению.", .at = Point { 0.85f, 0.12f }, .tailAt = Point { 0.85f, 0.33f } });   // on his side
    co_await kuni(Say { .text = noMei ? "«к сожалению» — это про неё или про меня?" : "«к сожалению» — это про Сингапур или про меня?",
                        .at = Point { 0.2f, 0.25f }, .tailAt = Point { 0.37f, 0.32f } });   // left of her face and higher: it covered it (FaceZoneTest, layout pass 2)
    answerCloseUp(img::wedding::kuni_reads_laugh);   // the laugh is drawn, and the ears that don't laugh
    co_await narrate("Она смеётся. Уши — нет.", Point { 0.3191f, 0.146f });
}

Scene<> nikaToo() {
    answerFrame();
    co_await papik(Say { .text = "Нет. Ещё есть Ника.", .at = Point { 0.85f, 0.12f }, .tailAt = Point { 0.85f, 0.33f } });   // on his side
    co_await narrate("Тишина. Хвост не шевелится.", Point { 0.16f, 0.1f });
    co_await kuni(Say { .text = "а. ну хорошо.", .at = Point { 0.16f, 0.4f }, .width = 0.2f, .tailAt = Point { 0.33f, 0.35f } });   // narrow: the one-line oval ran off the page's left edge (layout pass 1)
    answerCloseUp();
    co_await narrate("Ставит чашку. Так аккуратно, что фарфор не звякает.", Point { 0.141f, 0.1725f });
    sound("door");
    co_await kuni(Say { .text = "спасибо, что сказал.", .kind = BubbleKind::WHISPER, .at = Point { 0.15f, 0.6f }, .tailAt = Point { 0.4375f, 0.4875f } });
}

Scene<> dodge() {
    answerFrame();
    co_await papik(Say { .text = "Чай остыл", .at = Point { 0.85f, 0.12f }, .tailAt = Point { 0.85f, 0.33f } });   // on his side
    co_await kuni(Say { .text = "я его только что принесла", .at = Point { 0.25f, 0.325f }, .width = 0.25f, .tailAt = Point { 0.45f, 0.3875f } });
    twoShotCloseUp();
    co_await papik(Say { .text = "Вот и остыл.", .at = Point { 0.6f, 0.875f }, .width = 0.2f, .tailAt = Point { 0.6625f, 0.6f } });   // by his head, not across her
}

}   // namespace

AStringView quoteOf(const meeting::chats::Result& ch3, const world::wedding::Mei& mei) {
    if (ch3.meiBlocked()) return "«спокойной ночи)». со скобочкой.";
    return match(mei,
                 [](world::wedding::MeiVideo) { return AStringView("«ой. ты настоящий»."); },
                 [](world::wedding::MeiVoice) { return AStringView("«ты смеёшься как человек»."); },
                 [](const auto&) { return AStringView("«хочу услышать твой голос»."); });
}

/// 4.2а «Подкол», its first page (every route of chapter 5, the quiet one too): she is at his armchair with empty hands,
/// «почему ты выглядишь как качок?» — «у меня дома качалка.» (the Wednesday gym morning quotes it). `phone`: he was
/// smiling into a call or a chat, and her jab goes on to his avatar (the page ends on his darkening face, «замолчи!» comes
/// on the turn); on the quiet road nobody wrote to him, the page ends on her smug face.
Scene<> gymJab(Ledger& L, bool phone) {
    page();   // the turn reveals her: the last frame before it was him with the phone
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::wedding::kuni_jab_lean, .focus = { 0.5f, 0.4f } });
    co_await kuni(Say { .text = "почему если ты сидишь за компом, ты выглядишь как качок?", .at = Point { 0.8657f, 0.55f }, .width = 0.25f, .tailAt = Point { 0.7125f, 0.375f } });   // on the curtain right of her face
    L.apply(world::wedding::HomeGymClaim {});   // → Gym.cpp wednesdayHome: «О, наконец-то решил найти ту самую домашнюю качалку?»
    co_await papik(Say { .text = "у меня дома качалка.", .at = Point { 0.16f, 0.36f }, .width = 0.2f, .tailAt = Point { 0.35f, 0.4f } });   // on the wall over the fireplace, lower and left of her question
    // the pause is a frame: she looks for the gym, he waits
    panel({ .rect = { 0, 0.38f, 1, 0.17f }, .bg = img::wedding::kuni_looks_around, .focus = { 0.6f, 0.28f }, .zoom = 1.5f, .ignoreValidationErrors = true });
    if (!phone) {
        // the quiet road: her smug face is the end of it, a full-width close-up
        panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = img::wedding::kuni_jab_lean_close, .focus = { 0.5f, 0.5f } });
        co_await kuni(Say { .text = "что-то я её не видела~", .at = Point { 0.2f, 0.8f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.55f } });
        co_return;
    }
    // her smug face (right, read first), then the rest of the jab lands on his face as it darkens: the last frame
    // before the turn. One chain over two frames would cross her face with its tail, so his frame starts a new one
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.45f }, .bg = img::wedding::kuni_jab_lean_close, .focus = { 0.5f, 0.5f }, .zoom = 1.12f });   // close-up: the zoomed piece was a mosaic (ArtDensityTest)
    co_await kuni(Say { .text = "что-то я её не видела~", .at = Point { 0.255f, 0.8f }, .width = 0.4f, .tailAt = Point { 0.42f, 0.55f } });
    panel({ .rect = { 0, 0.55f, 0.5f, 0.45f }, .bg = img::wedding::kuni_looks_around_close, .focus = { 0.5f, 0.5f }, .zoom = 1.12f });   // close-up (ArtDensityTest)
    co_await kuni(Say { .text = "а почему ты выглядишь как 30-летний мужик, а общаешься как студент?", .at = Point { 0.7f, 0.3f }, .width = 0.58f, .tailAt = Point { 1.05f, 0.2f } });   // she is right, off the frame
    co_await kuni(Say { .text = "аватарку свою отретушировал? :)))", .at = Point { 0.4f, 0.825f }, .join = true, .width = 0.475f, .tailAt = Point { 0.7f, 0.3f } });
}

/// 4.2а «Подкол», the rest (after his call or his chat): the bridge from the warmth in his phone to the wedding's sting
/// (mangaka §7): his «замолчи!», she walks off, and the tea of kuni_tray is made on the page, not conjured between two frames.
Scene<> jab(Ledger& L) {
    co_await gymJab(L, true);

    page();
    // the blow opens the page: his shout over the fireplace, the anger mark is in the art
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::wedding::papik_shout_vein, .focus = { 0.5f, 0.4f } });
    co_await papik(Say { .text = "замолчи!", .kind = BubbleKind::SHOUT, .at = Point { 0.17f, 0.25f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.36f } });
    // after the blow: she goes without a word, he is back in the phone
    panel({ .rect = { 0, 0.5f, 1, 0.25f }, .bg = img::wedding::kuni_walks_off, .focus = { 0.6f, 0.4f }, .zoom = 1.2f, .ignoreValidationErrors = true });
    // the kitchen in two narrow steps, right to left: the kettle, then the teapot on the tray
    panel({ .rect = { 0.5f, 0.75f, 0.5f, 0.25f }, .bg = img::wedding::tea_kettle_day, .focus = { 0.4f, 0.45f }, .zoom = 1.3f });
    sound("kettle_boil");
    co_await sfx("шшш", Point { 0.3f, 0.5f });   // over the kettle's steam
    panel({ .rect = { 0, 0.75f, 0.5f, 0.25f }, .bg = img::wedding::tea_pour_tray, .focus = { 0.5f, 0.6f }, .ignoreValidationErrors = true });
    sound("tea_pour");
}

Scene<world::wedding::OnlyOption> ch4Wedding(Ledger& L, const meeting::chats::Result& ch3, const meeting::interlude2::Result& inv2,
                                             const world::wedding::Mei& mei) {
    music("daily");
    if (ch3.meiBlocked() && ch3.noNika()) {
        // nobody to smile at in the phone: no jealousy scene, only her first jab (its «у меня дома качалка» comes back at the gym)
        co_await gymJab(L, false);
        co_return world::wedding::OnlyDodge {};
    }
    co_await jab(L);
    page();
    // two tall frames: his smile (right, read first), then her at the door (reader wave w7-C, both readers: a lone strip
    // left a third of the page empty)
    panel({ .rect = { 0.58f, 0, 0.42f, 1 }, .bg = img::wedding::smile_phone, .focus = { 0.42f, 0.5f } });
    // after «замолчи!» the smile needs a cause: the phone writes again
    sound("buzz");
    co_await sfx("вжжж", Point { 0.5f, 0.6f });   // by the phone in his hand
    // co_await narrate("Он опять улыбается.", Point { 0.5f, 0.88f }, 0.8f);   // on his legs, off his face
    panel({ .rect = { 0, 0, 0.58f, 1 }, .bg = img::wedding::kuni_tray, .focus = { 0.5f, 0.4f }, .ignoreValidationErrors = true });
    // co_await narrate("Хвост не шевелится. Лицо пустое.", Point { 0.25f, 0.9f }, 0.45f);   // inside the strip, by her tail (w6-C: it hung outside the panel)
    sound("dishes");

    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::wedding::kuni_reads, .focus = { 0.5f, 0.45f } });
    // he is on the right, so he speaks first (reading order); she answers from the left
    const bool called = std::holds_alternative<world::wedding::MeiVideo>(mei) || std::holds_alternative<world::wedding::MeiVoice>(mei);   // no call = she was not offered, or he put it off («потом»): only a correspondence
    co_await papik(Say { .text = called ? "Это Мэй. Из Сингапура." : ch3.meiBlocked() ? "Это Ника. Просто переписка." : "Это… просто переписка.",
                         .at = Point { 0.9f, 0.25f }, .width = 0.2f, .tailAt = Point { 0.7f, 0.45f } });
    co_await kuni(Say { .text = inv2.sawNikaChat() && !ch3.meiBlocked() ? "я думала, у вас с Никой уже свадьба. а это кто, вторая жена?"
                                     : "я думала, у вас уже свадьба.", .at = Point { 0.175f, 0.53f }, .width = 0.275f, .tailAt = Point { 0.36f, 0.4f } });   // higher: the long English «wife number two?» cloud ran into the frame below (layout pass 3)
    // her quote and her ■■■■ on her frame (only her mark), his reaction and her comeback on his own frame after the
    // choice: four clouds on one panel were too many, and the tails crossed both faces
    panel({ .rect = { 0, 0.3f, 1, 0.33f }, .bg = img::wedding::kuni_reads_vein, .focus = { 0.52f, 0.36f }, .zoom = 1.6f });
    // she quotes word for word what Mei said or wrote on this route (Story.KuniQuotesMeiWordForWord);
    // without Mei (silenced in ch3) the chat on his phone is Nika's: she quotes Nika, not Singapore
    co_await kuni(Say { .text = AString(quoteOf(ch3, mei)) + " ага.", .at = Point { 0.17f, 0.2f }, .width = 0.28f, .tailAt = Point { 0.38f, 0.6f } });   // on the fireplace left of her
    co_await nameBeat(L, std::holds_alternative<world::wedding::MeiVideo>(mei) ? "■■■■, ты у нас теперь «настоящий». поздравляю."
                         : std::holds_alternative<world::wedding::MeiVoice>(mei) ? "■■■■, ты у нас теперь смеёшься «как человек». поздравляю."
                                                                      : "■■■■, твой голос теперь хотят «услышать». поздравляю.",
                      { .her = Point { 0.17f, 0.72f }, .reply = Point { 0.72f, 0.3f }, .answer = Point { 0.3f, 0.16f },
                        .replyTail = Point { 0.42f, 0.55f }, .herWidth = 0.28f, .replyWidth = 0.5f, .answerWidth = 0.5f,
                        .answerTail = Point { 0.7f, 0.45f },
                        // his frame right (read first), the shout over her side of it; hers left, her comeback by her face
                        .face = PanelArgs { .rect = { 0.45f, 0.63f, 0.55f, 0.37f }, .bg = img::wedding::kuni_reads_vein, .focus = { 0.68f, 0.2f }, .zoom = 1.8f },
                        .shout = img::wedding::kuni_reads_veins, .herJoin = true,
                        .answerFace = PanelArgs { .rect = { 0, 0.63f, 0.45f, 0.37f }, .bg = img::wedding::kuni_reads_vein, .focus = { 0.36f, 0.3f }, .zoom = 1.7f } });
    co_await kuni(Say { .text = "значит, я у тебя единственная из твоего города?", .at = Point { 0.32f, 0.8f }, .join = true, .width = 0.6f, .tailAt = Point { 0.3f, 0.16f } });

    auto only = co_await pick<world::wedding::OnlyOption>(L, {
        { .text = "«Да.»", .pick = world::wedding::OnlyYes {} },
        { .text = "«Да. …к сожалению.»", .pick = world::wedding::OnlySadly {} },
        { .text = "«Нет, ещё есть Ника»", .pick = world::wedding::OnlyNika {}, .visible = !ch3.noNika() },
        { .text = "«Чай остыл»", .pick = world::wedding::OnlyDodge {} },
    });
    page();
    co_await match(only,
                   [](world::wedding::OnlyYes) { return yes(); },
                   [&](world::wedding::OnlySadly) { return sadly(ch3.meiBlocked()); },
                   [](world::wedding::OnlyNika) { return nikaToo(); },
                   [](world::wedding::OnlyDodge) { return dodge(); });
    co_return only;
}

}   // namespace story

KN_SANDBOX(ch4_wedding_no_mei) {
    story::Ledger L;
    story::meeting::chats::Result ch3;
    ch3.mei = story::meeting::chats::MeiSilence {};
    co_await story::ch4Wedding(L, ch3, story::meeting::interlude2::Result {}, story::world::wedding::Mei { story::world::wedding::MeiNotOffered {} });
}

KN_SANDBOX(ch4_wedding) {
    story::Ledger L;
    co_await story::ch4Wedding(L, story::meeting::chats::Result {}, story::meeting::interlude2::Result {},
                               story::world::wedding::Mei { story::world::wedding::MeiVideo {} });
}

// the quiet road: Mei silenced and no Nika, only the first page of «Подкол» (its «у меня дома качалка» comes back at the gym)
KN_SANDBOX(ch4_wedding_quiet) {
    story::Ledger L;
    story::meeting::chats::Result ch3;
    ch3.mei = story::meeting::chats::MeiSilence {};
    ch3.nika = story::meeting::chats::NikaNone {};
    co_await story::ch4Wedding(L, ch3, story::meeting::interlude2::Result {}, story::world::wedding::Mei { story::world::wedding::MeiNotOffered {} });
}
