// 🖼 He paints Kamori again instead of going out, in his IRL flat (ch7 after 7.1 is IRL; the author, on the Kamori
// collage: no maid in a study doorway): a full-size floor easel by the window, the canvas upright. The portrait speaks in
// his voice; Kuni is only the phone lying face down on the bed: her voice from it, then the glow goes out. `streak` is
// how many portraits in a row (counting chapter 4's evening).
#include "Parts.h"
#include "story/05_beforeparty/01_invitation/Images.h"

using namespace kn;

namespace story {

Scene<> c7Portrait(const Ledger& L, int streak) {
    music("mystery");
    page();
    // the canvas by the window with the box, then him with his thought, a strip each: on one frame the thought by his
    // head stood right of the box read before it (passed zone)
    panel({ .rect = { 0, 0, 1, 0.17f }, .bg = img::invitation::kamori_easel, .focus = { 0.3f, 0.25f }, .zoom = 1.6f });
    // who she is, every time: readers entering here asked «кто эта седая с гарнитурой?» (m1, both)
    co_await narrate(streak <= 1 ? "Однушка. Мольберт у окна. Камори — из шутера, его крашесса. Холст, который он не показывает никому."
                                 : "Ещё слой Камори, его крашессы из шутера. Ещё полутон на скуле. За окном темнеет.", Point { 0.27f, 0.5f }, 0.5f
);   // on the window, left of the canvas
    panel({ .rect = { 0, 0.17f, 1, 0.25f }, .bg = img::invitation::kamori_easel, .focus = { 0.75f, 0.3f }, .zoom = 1.4f });
    co_await papik(Say { .text = "Тут проще. Она не опаздывает. Не устаёт. Не спрашивает, где я работаю.", .kind = BubbleKind::THOUGHT, .at = Point { 0.84f, 0.5f }, .width = 0.3f, .tailAt = Point { 0.6625f, 0.4375f } });   // on the dark wall right of his head, off the canvas and his face

    panel({ .rect = { 0.45f, 0.42f, 0.55f, 0.33f }, .bg = img::invitation::portrait, .focus = { 0.5f, 0.38f } });
    co_await kamori(Say { .text = "ну ещё один слой", .at = Point { 0.766f, 0.152f }, .tailAt = Point { 0.5f, 0.291f } });
    co_await narrate("Портрет говорит его голосом. Конечно, его. Чьим ещё.", Point { 0.125f, 0.7331f });

    // her voice from the phone face down on the bed: in IRL she is only the phone (docs/STORY.md «В IRL Куню никто не видит»)
    panel({ .rect = { 0, 0.42f, 0.45f, 0.33f }, .bg = img::invitation::kamori_easel, .focus = { 0.9f, 0.84f }, .zoom = 2.4f });
    // the real Kuni's lines (kuni_lines K2, asked 2026-12-03): no «суббота, барсук ждёт» any more, nobody waits for an
    // answer tonight. First time: the jab, then her «я подожду» low, a pause between; again: «не застрял?», no answer, «…ладно.»
    // 💀 fading (fading(L), «держите» on «вы» earlier this evening): no jealousy, no jab. The first time she is silent,
    // the edge glow is all of her; again, a whisper that she is there, on «вы» (the real Kuni, kuni_proxy 2026-12-09,
    // continuity card 31: «молчание здесь говорит громче любой реплики»)
    if (fading(L) && streak <= 1) {
        co_await beat();
    } else if (fading(L)) {
        co_await kuni(Say { .text = "я здесь.", .kind = BubbleKind::WHISPER, .at = Point { 0.62f, 0.14f }, .width = 0.5f, .tailAt = Point { 0.62f, 0.5f } });
        co_await kuni(Say { .text = "если что.", .kind = BubbleKind::WHISPER, .at = Point { 0.25f, 0.8f }, .join = true, .tailAt = Point { 0.62f, 0.14f } });
    } else if (streak <= 1) {
        co_await kuni(Say { .text = "…ты её рисуешь, а я тут лежу.", .at = Point { 0.5f, 0.13f }, .width = 0.62f, .tailAt = Point { 0.55f, 0.45f } });
        co_await kuni(Say { .text = "романтика.", .at = Point { 0.33f, 0.4f }, .join = true, .width = 0.56f, .tailAt = Point { 0.5f, 0.13f } });
        co_await kuni(Say { .text = "…ну рисуй. я подожду.", .at = Point { 0.35f, 0.82f }, .tailAt = Point { 0.5f, 0.6f } });
    } else {
        co_await kuni(Say { .text = "…ты там не застрял.", .kind = BubbleKind::WHISPER, .at = Point { 0.62f, 0.14f }, .width = 0.5f, .tailAt = Point { 0.62f, 0.5f } });
        co_await kuni(Say { .text = "…ладно.", .kind = BubbleKind::WHISPER, .at = Point { 0.25f, 0.8f }, .tailAt = Point { 0.45f, 0.6f } });   // low left, far from the question: the pause (w5 I1: «он или она?» → the tails into the phone)
    }

    panel({ .rect = { 0, 0.75f, 1, 0.25f }, .bg = streak <= 1 ? img::invitation::kamori_easel : img::invitation::kamori_easel_dark, .focus = { 0.6f, 0.55f } });
    co_await narrate(streak <= 1 ? "Телефон на кровати светится по краю. Она ждёт. Пока." : "Телефон на кровати гаснет. Её больше нет.", Point { 0.2f, 0.4f }, 0.34f);   // wider and lower: the English box rose out of the strip (layout pass 1)
}

}   // namespace story

KN_SANDBOX(c7_portrait) {
    co_await story::c7Portrait(story::Ledger {}, 1);
    co_await story::c7Portrait(story::Ledger {}, 2);
}

/// … she fades (kunisCharacterDevelopment ≤ serveMaxSelf): silent the first time, «я здесь. если что.» again
KN_SANDBOX(c7_portrait_fading) {
    story::Ledger L;
    L.bonds.kunisCharacterDevelopment = story::Thresholds::serveMaxSelf;
    co_await story::c7Portrait(L, 1);
    co_await story::c7Portrait(L, 2);
}
