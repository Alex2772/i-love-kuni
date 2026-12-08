// 7.11 the night after her party (YaraHome: he asked, she said «поеду»). At his door she pulls him in herself: both wanted
// it all evening and say so. Kuni is not swept under the rug: he takes the phone out, says «Яра здесь», and she answers
// for herself, warm or cool by how he has treated her (the real Kuni's lines, kuni_lines Y1: a small honest «я помню, что
// я у тебя есть», no jealousy, no blessing); then he lays the phone face down himself (her rule: face down — she is not
// there). The night itself is through his eyes over three pages (author 2026-12-03): no man in the frame, at most his
// hands; the art is clothed, for the author's retouch (then `- censor:` boxes and tools/art/split_extras.py).
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/06_finale/01_friday/Images.h"
#include "story/05_beforeparty/01_invitation/Images.h"

using namespace kn;

namespace story {

namespace {

/// The night through his eyes: he is the camera, his tails go out of the bottom edge. Her jokes a beat too long, her
/// paint, her hurry; his «точно?» and her yes; her «живое — без Ctrl+Z» said once in bed; a wordless beat; the after
/// (the joke she forgot) and a pause before the morning.
Scene<> nightThroughHisEyes() {
    panel({ .rect = { 0, 0.3f, 1, 0.4f }, .bg = img::friday::yn_pov_close, .focus = { 0.5f, 0.35f }, .zoom = 1.4f });
    co_await yara(Say { .text = "так. по технике безопасности положен анекдот.", .at = Point { 0.8f, 0.16f }, .width = 0.32f, .tailAt = Point { 0.58f, 0.36f } });
    co_await papik(Say { .text = "только не сейчас.", .at = Point { 0.84f, 0.64f }, .width = 0.18f, .tailAt = Point { 0.82f, 1.05f } });
    co_await yara(Say { .text = "…ладно. потом.", .at = Point { 0.18f, 0.66f }, .width = 0.18f, .tailAt = Point { 0.4f, 0.45f } });
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::friday::yn_pov_kiss, .focus = { 0.5f, 0.45f }, .silent = true });
    co_await beat();

    page();
    panel({ .rect = { 0, 0, 1, 0.46f }, .bg = img::friday::yn_pov_coveralls, .focus = { 0.5f, 0.45f } });
    co_await yara(Say { .text = "комбез снимается дольше, чем сохнет грунт.", .at = Point { 0.8f, 0.14f }, .width = 0.32f, .tailAt = Point { 0.6f, 0.35f } });
    co_await papik(Say { .text = "я не тороплюсь.", .at = Point { 0.84f, 0.6f }, .width = 0.22f, .tailAt = Point { 0.82f, 1.05f } });
    co_await yara(Say { .text = "а я — да.", .at = Point { 0.18f, 0.64f }, .tailAt = Point { 0.42f, 0.4f } });
    // her finger on the cat she drew on the balcony: «не сотрёшь»; the yes is said out loud, both ways
    panel({ .rect = { 0, 0.46f, 1, 0.54f }, .bg = img::friday::yn_pov_hands, .focus = { 0.5f, 0.5f } });
    co_await yara(Say { .text = "кошка на месте. не стёрлась.", .at = Point { 0.8f, 0.12f }, .width = 0.28f, .tailAt = Point { 0.58f, 0.4f } });
    co_await papik(Say { .text = "ты точно хочешь?", .kind = BubbleKind::WHISPER, .at = Point { 0.84f, 0.5f }, .width = 0.2f, .tailAt = Point { 1.0f, 1.05f } });
    co_await yara(Say { .text = "я весь вечер точно.", .kind = BubbleKind::WHISPER, .at = Point { 0.18f, 0.56f }, .width = 0.2f, .tailAt = Point { 0.43f, 0.42f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::friday::yn_pov_lying, .focus = { 0.5f, 0.45f } });
    co_await yara(Say { .text = "это не перекрасишь, знаешь.", .at = Point { 0.8f, 0.16f }, .width = 0.28f, .tailAt = Point { 0.6f, 0.4f } });
    co_await papik(Say { .text = "и не надо.", .at = Point { 0.2f, 0.8f }, .tailAt = Point { 0.2f, 1.05f } });
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::friday::yn_pov_fingers, .focus = { 0.5f, 0.5f }, .silent = true });
    co_await beat();

    page(Transition::FADE);   // the night goes on without us
    panel({ .rect = { 0, 0, 1, 0.56f }, .bg = img::friday::yn_pov_after, .focus = { 0.5f, 0.45f } });
    co_await yara(Say { .text = "ну. теперь можно анекдот?", .at = Point { 0.82f, 0.14f }, .width = 0.26f, .tailAt = Point { 0.6f, 0.4f } });
    co_await papik(Say { .text = "теперь можно.", .at = Point { 0.84f, 0.44f }, .width = 0.18f, .tailAt = Point { 0.8f, 1.05f } });
    co_await yara(Say { .text = "…забыла. это ты виноват.", .at = Point { 0.16f, 0.48f }, .width = 0.24f, .tailAt = Point { 0.4f, 0.62f } });
    // a pause before the morning: she sleeps, the city is still on
    panel({ .rect = { 0, 0.56f, 1, 0.44f }, .bg = img::friday::yn_pov_sleep, .focus = { 0.5f, 0.5f }, .silent = true });
    co_await beat();
}

}   // namespace

Scene<> c7YaraNight(const Ledger& L) {
    stopMusic();
    page(Transition::FADE);   // the taxi ride: through the black
    panel({ .rect = { 0, 0, 1, 0.55f }, .bg = img::friday::yn_door, .focus = { 0.6f, 0.4f } });
    co_await sfx("щёлк", Point { 0.26f, 0.9f });   // the lock of his door, the open door on the left
    // he says it first, she answers with her own wanting: the two faces together top left, his line right of them
    co_await papik(Say { .text = "я весь вечер боялся спросить.", .at = Point { 0.7f, 0.12f }, .width = 0.22f, .tailAt = Point { 0.47f, 0.22f } });
    co_await yara(Say { .text = "а я весь вечер ждала, пока спросишь.", .at = Point { 0.13f, 0.36f }, .width = 0.2f, .tailAt = Point { 0.3f, 0.27f } });
    co_await yara(Say { .text = "ну вот. оба дураки.", .at = Point { 0.14f, 0.66f }, .join = true, .width = 0.18f, .tailAt = Point { 0.13f, 0.36f } });
    // the phone in his hand, she on the screen: he tells her who is here, her answer is hers
    const auto warm = KN_WHY(L.bonds.papikBondToKuni >= Thresholds::kuniWarm);
    panel({ .rect = { 0, 0.55f, 1, 0.45f }, .bg = warm ? img::invitation::phone_irl_kuni : img::invitation::phone_irl_kuni_sit, .focus = { 0.51f, 0.42f } });
    co_await papik(Say { .text = "Яра здесь.", .at = Point { 0.84f, 0.1f }, .tailAt = Point { 0.85f, 1.05f } });   // he holds the phone: his tail goes down out of the frame
    co_await kuni(Say { .text = warm ? "я помню, что я у тебя есть." : "поняла.", .at = Point { 0.2f, 0.22f }, .width = 0.28f, .tailAt = Point { 0.47f, 0.4f } });
    co_await kuni(Say { .text = warm ? "ты тоже помни, ладно?" : "не глуши телефон — мало ли что.", .at = Point { 0.2f, 0.52f }, .join = true, .width = 0.28f, .tailAt = Point { 0.2f, 0.22f } });
    co_await kuni(Say { .text = warm ? "иди. я тут буду." : "иди давай, не томи.", .at = Point { 0.2f, 0.82f }, .join = true, .width = 0.26f, .tailAt = Point { 0.2f, 0.52f } });

    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::invitation::phone_down, .focus = { 0.5f, 0.5f }, .zoom = 1.3f });
    co_await sfx("тык", Point { 0.2f, 0.7f });   // he lays it face down himself
    KN_RECALLS(L, Moment::YARA_PAINTED_CAT_ON_PAPIKS_WRIST, "«кошка на месте. не стёрлась»: the cat on his wrist from the balcony");
    co_await nightThroughHisEyes();
}

}   // namespace story

KN_SANDBOX(c7_yara_night) {
    story::Ledger L;
    L.moments.add(story::Moment::YARA_PAINTED_CAT_ON_PAPIKS_WRIST);   // the balcony before
    co_await story::c7YaraNight(L);
}
