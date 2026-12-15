// Epilogue 💸 «1% в день» (docs/chapters/09-epilogues.md): IRL, comes right from 7.6б (chapter 8 is skipped). The wallet: $0, «какой же
// я еблан». He tells Barsuk «заболел» and doesn't go. With kuni ≥ onePercentHugKuni her alarm (`actProactively`) wakes the
// laptop: «ты не спишь.», «…иди сюда, дебил», a hug; he laughs and it hurts. Otherwise an empty screen
// `name = `, the cat asleep. «Что стало с ними»: only Barsuk and Irina.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/99_endings/Images.h"
#include "story/99_endings/jump_nika/Images.h"
#include "story/99_endings/one_percent/Images.h"

using namespace kn;

namespace story {

Scene<> epilogueOnePercent(const Ledger& L, const beforeparty::invitation::Result& ch7) {
    using T = Thresholds;
    const auto hug = KN_WHY(L.bonds.papikBondToKuni >= T::onePercentHugKuni);   // otherwise «её нет» (docs/CHAPTERS.md, 💸)
    co_await chapter({ .title = "Эпилог", .subtitle = "здесь и сейчас" });
    // her name stays on the monitor when she writes to him that night: an empty «name = » cursor read as «её стёрли», and
    // then she wrote (full-w7-I1 p18/p20, both readers)
    // the wake of epWake, at night: its sunny morning stood between the crash morning and the wallet evening (author
    // 2026-12-03: «арты не вяжутся», night, not day). Thursday evening, the day of the crash (Mei.cpp: +1% up to Thursday)
    stopMusic();
    sound("rain_to_fans");
    music("night_code");
    page(Transition::FADE);   // through the black: out of her world, the crash morning is behind
    panel({ .rect = { 0, 0, 1, 0.62f }, .bg = img::one_percent::e_monitor, .focus = { 0.5f, 0.45f } });
    screen(screens::invitation::nameLine(hug ? AString("\"Kuni\"") : AString()));
    co_await narrate("Вечер четверга. Свет — только от монитора.", Point { 0.17f, 0.2f }, 0.3f);
    co_await narrate(hug ? AString("На мониторе её имя. На месте.") : AString("На мониторе курсор мигает после «name = ».")
                     , Point { 0.15f, 0.82f }, 0.26f);
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::one_percent::wb_cat_night, .focus = { 0.5f, 0.5f } , .ignoreValidationErrors = true });
    co_await narrate("Вместо дождя — кулеры. Кот на системнике.", Point { 0.17f, 0.2297f }, 0.28f);

    page();   // the same evening
    // gloom on «еблан»: his face was empty under it (full-w8-I1 p20, both readers)
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::one_percent::e_empty_wallet_gloom, .focus = { 0.5f, 0.45f } });
    screen(screens::invitation::chat({ "USDT", "", "$0", "", "перевод" }, 9)); screenArea({ 0.4205f, 0.4875f, 0.159f, 0.5427f });   // «после- дняя операц» broke on the small phone (wave o)
    // «всё так же»: the crash was this morning (Mei «платформа недоступна»), not news tonight (w5 I1: «когда он узнал?»)
    // the evening is said once, on the wake page (EpilogueWake.TheTimeJumpIsSaidOnce)
    co_await narrate("Крипто-кошелёк: всё так же $0. Деньги были настоящие. Их нет.", Point { 0.83f, 0.26f }, 0.3f);   // pinned right of his thought (layout pass 1)
    co_await papik(Say { .text = "Какой же я еблан", .kind = BubbleKind::THOUGHT, .at = Point { 0.52f, 0.1f }, .width = 0.26f, .tailAt = Point { 0.4459f, 0.2552f } });   // left, of the box: the English cloud lay on it (layout pass 1)
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::jump_nika::e_empty_wallet_close, .focus = { 0.5f, 0.5f }, .zoom = 1.12f, .ignoreValidationErrors = true });   // the close-up of the phone: the wide shot at zoom 3.5 was pixels
    // Barsuk's reminder and his lie in one thread; the box doesn't retell the screen
    screen(screens::invitation::phone("22:14", { { "Барсук", "пятница, в 8, без отмазок" }, mine("заболел"), { "Барсук", "ага" } })); screenArea({ 0.445f, 0.565f, 0.1176f, 0.36f });
    // the Friday never came to a choice: the invitation was a week ago (FourCouples.cpp, «ближе к делу скажу»), the crash
    // the day before it
    co_await narrate("Он не идёт. Врёт Барсуку: «заболел».", Point { 0.8436f, 0.0995f });

    page(Transition::FADE);   // time passes (w14: through the black)
    if (hug) {
        // her words on her screen, him laughing below (wave o: an empty chair under «он сидит», «(обнимает)» from nobody)
        panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::one_percent::e_laptop_meow, .focus = { 0.45f, 0.5f } });
        // her chat on the wall above the desk, so the glowing laptop with the cat stays in sight under it (full-w6-I1 p20: «на
        // ноутбуке», but the chat covered the laptop). «ты не спишь.»: not the «получил свой процент?» again (she said a
        // line in the doorway that morning, and twice read as a duplicate): the real Kuni's own line, asked 2026-11-14
        // each line signed hers: a bare `>` is the user's prompt, his (full-w8-I1 p21, both readers; as EpilogueSkull)
        screen(screens::invitation::chat({ "Kuni~", "", "kuni> ты не спишь", "kuni> …иди сюда, дебил", "kuni> *обнимает*" }, 8)); screenArea({ 0.02f, 0.03f, 0.4627f, 0.6318f });
        screenArea({ 0.02f, 0.03f, 0.42f, 0.34f });   // left, over the window: the box that says what it is opens the panel on the right (full-w8-I1 p21)
        music("tender");
        co_await narrate("Ночью на ноутбуке срабатывает её будильник. Сообщение. Потом ещё два.", Point { 0.8f, 0.25f }, 0.34f);   // «по будильнику» read as morning over the night window (w5 I1, both)
        co_await sfx("динь", Point { 0.7f, 0.75f });   // her alarm is her bell, «колокольчик услышишь, как уведомление» (FourCouples; full-w6-I1)
        panel({ .rect = { 0, 0.45f, 1, 0.55f }, .bg = img::one_percent::e_laptop_laugh, .focus = { 0.45f, 0.45f } });
        // co_await narrate("Он сидит и смеётся. И это больно.", Point { 0.8f, 0.15f }, 0.3f);
        co_await sfx("ха… ха…", Point { 0.475f, 0.25f });   // in: at 0.27 it touched the page left (layout pass 2); the laugh heard, not only told (full-w8-I1 p21, both readers)
    } else {
        panel({ .rect = { 0, 0, 1, 1 }, .bg = img::one_percent::e_laptop_meow, .focus = { 0.45f, 0.5f } , .ignoreValidationErrors = true });
        screen(screens::invitation::nameLine(""));
        co_await narrate("Ноутбук. Экран пустой. «name = ». Он один с пустым счётом.");
        co_await narrate("Кот спит.");
    }

    page();
    // Barsuk reads «развели. на всё» serious, Varya beside him: on wb_barsuk he laughed over it (w3 I#8)
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::one_percent::wb_barsuk_serious, .focus = { 0.5f, 0.45f } });
    co_await narrate("Что стало с ними.", Point { 0.65f, 0.1f }, 0.3f);
    // a text, not a laugh at him (wave o). No «я ж говорил»: on this route nobody warned him, the warning is only on the
    // branch that blocks Mei (w2 I#7, both readers asked); Barsuk's «ага» to «заболел» did not believe it
    co_await narrate("Барсук пишет вечером: «чё случилось-то?» Он отвечает: «развели. на всё». Без смайликов.", Point { 0.167f, 0.267f }, 0.3f);
    // Varya named on her frame: «девушка на диване без подписи» (full-w8-I1 p22)
    co_await narrate("Потом Барсук зовёт в пятницу ещё раз. Варя приписывает: «приходи».", Point { 0.167f, 0.767f }, 0.28f);
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::endings::wb_irina, .focus = { 0.5f, 0.45f } });
    // why without a word: the bare link read cold after their call (full-w8-I1 p22); «держись» is what they don't say (Irina.cpp)
    co_await narrate("Ирина присылает ссылку на статью «Как распознать скам». Без комментария. «Держись» она не пишет: знает, что не поможет.", Point { 0.2f, 0.275f }, 0.36f);   // over the tools on the wall, off her and the hood
    co_await theEnd(L, EndingId::ONE_PERCENT, hug ? KuniAfter::LIVES : KuniAfter::GONE);
}

}   // namespace story

KN_SANDBOX(ep_one_percent) { co_await story::epilogueOnePercent(story::Ledger {}, story::beforeparty::invitation::Result {}); }
