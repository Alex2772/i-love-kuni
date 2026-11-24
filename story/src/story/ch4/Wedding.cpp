// 4.2 «Свадьба» (a frame of Kuni): she brings the tea, «я думала, у вас уже свадьба». ⭐ Ch4OnlyOption.
// The ■■■■ beat of the chapter sits here too.
#include "Scenes.h"
#include "../ch2/Common.h"
#include "story/images/Ch4.h"

using namespace kn;

namespace story {

namespace {

/// The answer page: a wider frame for the exchange, a close-up for how it lands.
void answerFrame() { panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch4::kuni_reads, .focus = { 0.4f, 0.4f }, .zoom = 1.3f }); }
void answerCloseUp(const Image& bg = img::ch4::kuni_reads) { panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = bg, .focus = { 0.4f, 0.4f }, .zoom = 1.8f }); }
/// The close-up when he has the last word: both faces stay in (his line on her face alone read as hers).
void twoShotCloseUp() { panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch4::kuni_reads, .focus = { 0.5f, 0.35f }, .zoom = 1.5f }); }

Scene<> yes() {
    answerFrame();
    co_await papik(Say { .text = "Да", .at = Point { 0.725f, 0.625f }, .tailAt = Point { 0.7875f, 0.4875f } });   // on his side
    // no joke to bounce off: her lines by the co-author Kuni (2026-11-15, variant 1 «сдулась»)
    answerCloseUp(img::ch4::kuni_reads_flustered);
    co_await kuni(Say { .text = "…бля. ну и что мне с этим делать-то теперь?", .at = Point { 0.1877f, 0.175f }, .tailAt = Point { 0.38f, 0.3f } });
    co_await kuni(Say { .text = "…ты не должен был говорить это так, идиот >.<", .at = Point { 0.15f, 0.725f }, .tailAt = Point { 0.4f, 0.45f } });
}

Scene<> sadly(bool noMei) {
    // her vein: «к сожалению» stings (reader wave w7-C asked for manpu on her jealousy)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch4::kuni_reads_vein, .focus = { 0.4f, 0.4f }, .zoom = 1.3f });
    // the brackets of the menu are said aloud as a mutter, not as a «(…)» in the balloon (reader wave w7-C, both readers)
    co_await papik(Say { .text = "Да. …к сожалению.", .at = Point { 0.85f, 0.12f }, .tailAt = Point { 0.85f, 0.33f } });   // on his side
    co_await kuni(Say { .text = noMei ? "«к сожалению» — это про неё или про меня?" : "«к сожалению» — это про Сингапур или про меня?",
                        .at = Point { 0.2f, 0.25f }, .tailAt = Point { 0.37f, 0.32f } });   // left of her face and higher: it covered it (FaceZoneTest, layout pass 2)
    answerCloseUp(img::ch4::kuni_reads_laugh);   // the laugh is drawn, and the ears that don't laugh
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
    co_await kuni(Say { .text = "я его только что принесла", .at = Point { 0.3f, 0.275f }, .width = 0.25f, .tailAt = Point { 0.35f, 0.3f } });
    twoShotCloseUp();
    co_await papik(Say { .text = "Вот и остыл.", .at = Point { 0.75f, 0.7134f }, .width = 0.2f, .tailAt = Point { 0.8f, 0.32f } });   // by his head, not across her
}

}   // namespace

AStringView quoteOf(const Ch3Result& ch3, const ch4::Mei& mei) {
    if (ch3.meiBlocked()) return "«спокойной ночи)». со скобочкой.";
    return match(mei,
                 [](ch4::MeiVideo) { return AStringView("«ой. ты настоящий»."); },
                 [](ch4::MeiVoice) { return AStringView("«ты смеёшься как человек»."); },
                 [](const auto&) { return AStringView("«хочу услышать твой голос»."); });
}

Scene<ch4::OnlyOption> ch4Wedding(Ledger& L, const Ch3Result& ch3, const Inv2Result& inv2, const ch4::Mei& mei) {
    if (ch3.meiBlocked() && ch3.noNika()) co_return ch4::OnlyDodge {};   // nobody to smile at in the phone: no jealousy scene
    music("daily");
    page();
    // two tall frames: his smile (right, read first), then her at the door (reader wave w7-C, both readers: a lone strip
    // left a third of the page empty)
    panel({ .rect = { 0.58f, 0, 0.42f, 1 }, .bg = img::ch4::smile_phone, .focus = { 0.42f, 0.5f } });
    co_await narrate("Он всё ещё улыбается.", Point { 0.5f, 0.88f }, 0.8f);   // on his legs, off his face
    panel({ .rect = { 0, 0, 0.58f, 1 }, .bg = img::ch4::kuni_tray, .focus = { 0.5f, 0.4f } });
    co_await narrate("Хвост не шевелится. Лицо пустое.", Point { 0.25f, 0.9f }, 0.45f);   // inside the strip, by her tail (w6-C: it hung outside the panel)
    sound("dishes");

    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::ch4::kuni_reads, .focus = { 0.5f, 0.45f } });
    // he is on the right, so he speaks first (reading order); she answers from the left
    const bool called = std::holds_alternative<ch4::MeiVideo>(mei) || std::holds_alternative<ch4::MeiVoice>(mei);   // no call = she was not offered, or he put it off («потом»): only a correspondence
    co_await papik(Say { .text = called ? "Это Мэй. Из Сингапура." : ch3.meiBlocked() ? "Это Ника. Просто переписка." : "Это… просто переписка.",
                         .at = Point { 0.9f, 0.25f }, .width = 0.2f, .tailAt = Point { 0.7f, 0.45f } });
    co_await kuni(Say { .text = inv2.sawNikaChat() && !ch3.meiBlocked() ? "я думала, у вас с Никой уже свадьба. а это кто, вторая жена?"
                                     : "я думала, у вас уже свадьба.", .at = Point { 0.175f, 0.53f }, .width = 0.275f, .tailAt = Point { 0.36f, 0.4f } });   // higher: the long English «wife number two?» cloud ran into the frame below (layout pass 3)
    // both faces: his ■■■■ answers stand here too; both anger marks, his for «НЕ НАЗЫВАЙ МЕНЯ ТАК» (w8 leftovers: the shout had none)
    panel({ .rect = { 0, 0.3f, 1, 0.7f }, .bg = img::ch4::kuni_reads_veins, .focus = { 0.5f, 0.37f }, .zoom = 1.5f });   // a little higher: his mark whole
    // she quotes word for word what Mei said or wrote on this route (Story.KuniQuotesMeiWordForWord);
    // without Mei (silenced in ch3) the chat on his phone is Nika's: she quotes Nika, not Singapore
    co_await kuni(Say { .text = AString(quoteOf(ch3, mei)) + " ага.", .at = Point { 0.62f, 0.07f }, .tailAt = Point { 0.42f, 0.3f } });   // nearer her: at the right edge its tail ended nearer his head (TailOwnerTest, layout pass 2)
    // co_await narrate("Она читает с интонацией робота. Без единой эмоции. Это хуже, чем если бы с эмоцией.", Point { 0.2273f, 0.15f });
    co_await nameBeat(L, std::holds_alternative<ch4::MeiVideo>(mei) ? "■■■■, ты у нас теперь «настоящий». поздравляю."
                         : std::holds_alternative<ch4::MeiVoice>(mei) ? "■■■■, ты у нас теперь смеёшься «как человек». поздравляю."
                                                                      : "■■■■, твой голос теперь хотят «услышать». поздравляю.",
                      { .her = Point { 0.555f, std::holds_alternative<ch4::MeiVideo>(mei) ? 0.212f : std::holds_alternative<ch4::MeiVoice>(mei) ? 0.27f : 0.25f }, .reply = Point { 0.55f, 0.7f }, .answer = Point { 0.14f, 0.68f },
                        .replyTail = Point { 0.878f, 0.425f }, .herJoin = true });   // .her lower under the longer quotes, off them; .her and .reply right, over his shoulder and on his chest: the shout left of and under her cloud (passed zone); .her joined to the quote, touching it: two of her clouds, one tail; .answer higher, over the narrower «значит», the shout with it: «всё-всё» not above it (w13 c); .her lower: level with the quote cloud, the English one was read after it (layout pass 3); a little higher, off her ear (reader review w11 c, both)
    co_await kuni(Say { .text = ch3.meiBlocked() ? "значит, я у тебя единственная не из телефона?" : "значит, я у тебя единственная не из Сингапура? как почётно, бля)", .at = Point { 0.15f, 0.9f }, .join = true, .width = 0.35f, .noTail = true });   // a wide second lobe below-right of «всё-всё…»: stacked under it the chain read as one cloud of nine lines (w28 p6)   // wider, so shorter: the narrow cloud ran off the page bottom (layout pass 1); a bit narrower, it read as a strip (w13 c)

    auto only = co_await pick<ch4::OnlyOption>(L, {
        { .text = "«Да.»", .pick = ch4::OnlyYes {} },
        { .text = "«Да. …к сожалению.»", .pick = ch4::OnlySadly {} },
        { .text = "«Нет, ещё есть Ника»", .pick = ch4::OnlyNika {}, .visible = !ch3.noNika() },
        { .text = "«Чай остыл»", .pick = ch4::OnlyDodge {} },
    });
    page();
    co_await match(only,
                   [](ch4::OnlyYes) { return yes(); },
                   [&](ch4::OnlySadly) { return sadly(ch3.meiBlocked()); },
                   [](ch4::OnlyNika) { return nikaToo(); },
                   [](ch4::OnlyDodge) { return dodge(); });
    co_return only;
}

}   // namespace story

KN_SANDBOX(ch4_wedding_no_mei) {
    story::Ledger L;
    story::Ch3Result ch3;
    ch3.mei = story::ch3::MeiSilence {};
    co_await story::ch4Wedding(L, ch3, story::Inv2Result {}, story::ch4::Mei { story::ch4::MeiNotOffered {} });
}

KN_SANDBOX(ch4_wedding) {
    story::Ledger L;
    co_await story::ch4Wedding(L, story::Ch3Result {}, story::Inv2Result {}, story::ch4::Mei { story::ch4::MeiVideo {} });
}
