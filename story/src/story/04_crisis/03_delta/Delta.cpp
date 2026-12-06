// 6.4в 💀 «DELta»: she goes to the mirror (fanservice over two slow pages: his shirt off, a sports top and shorts under it, her full height in the mirror), pays for it the next day. «Я знаю,
// как сделать так, чтобы меня не меняли.» While he is out of the room she sits at his laptop (kuni_proxy) and types
// `dd if=/dev/zero of=/dev/sda & rm -rfv / --no-preserve-root` (full-w6-F: with `&&` the failing rm never runs dd). The world dissolves from the edges; the last frame is a white
// page. IRL: he comes back, a kernel panic, an empty disk. He does not know what happened or why. She did not want to harm him:
// she wanted to stop existing. The name is both English wordplay and an old story of an AI girl (docs/characters/kuni/README.md).
#include "story/04_crisis/01_crisis/Scenes.h"
#include "story/05_finale/01_invitation/Screens.h"
#include "story/images/Ch6.h"
#include "story/images/Inv5.h"
#include "story/images/Ch7.h"
#include "story/events/Ch7.h"
#include "story/05_finale/01_invitation/Scenes.h"   // theEnd: the credits close DELta too

using namespace kn;

namespace story {

namespace {

Scene<> mirror(const Ledger& L) {
    // the same night, no second title card with the same moon art (l3). Her own room and his shirt, «рубашка = она для
    // себя» (author 2026-11-14, docs/characters/kuni/README.md «Концовка: Дельта»): the bathroom mirror in the maid dress
    // was not her room; the mirror is on the inside of her wardrobe door, the manpu are drawn
    music("night_kuni");
    page();
    panel({ .rect = { 0.5f, 0, 0.5f, 0.72f }, .bg = img::ch6::delta_room, .focus = { 0.6752f, 0.5f } });
    co_await narrate("я иду к себе. по пути забываю, зачем. останавливаюсь прямо перед зеркалом.", Point { 0.15f, 0.1898f }, 0.5f);
    // the moment is slow (author 2026-11-14: «расстёгиваю» was too fast): first the mundane, she does not look yet
    panel({ .rect = { 0, 0, 0.5f, 0.72f }, .bg = img::ch6::delta_unbutton, .focus = { 0.4958f, 0.5f } });   // flush with the right one: at 0.5129 the two overlapped and read left first (layout pass 2)
    co_await beat();
    // co_await narrate("расстёгиваю рубашку. пуговица, вторая. как каждый вечер.", Point { 0.68f, 0.88f }, 0.6f);   // by her hip, off her face
    //panel({ .rect = { 0, 0.38f, 0.5f, 0.34f }, .bg = img::ch6::delta_shirt_off, .focus = { 0.52f, 0.45f }, .zoom = 1.5f });
    // co_await narrate("стягиваю с плеч.", Point { 0.25f, 0.9f }, 0.4f);
    // her eyes go to the mirror: the «?» is the art's. The crop ends above the black bar on her chest: cut by the frame its
    // caption was a tiny half-line subtitle at the panel bottom; her tease is a small cloud by her head instead (full-w7-E2,
    // both readers)
    panel({ .rect = { 0, 0.72f, 1, 0.28f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0, 0.7321f } }, .bg = img::ch6::delta_glance, .focus = { 0.6765f, 0.3571f }, .zoom = 1.5457f });
    co_await beat();
    // co_await kuni(Say { .text = "ахаха, хотел на сисечки поглазеть?)))", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.42f }, .width = 0.26f, .tailAt = Point { 0.36f, 0.5f } });

    // Kuni in the mirror, full height: no text, the art speaks. Still in the shirt first (right, read first), then without
    // it: the other way round the strip ran backwards in time (full-w7-E2, both readers)
    page();
    // delta_reflection_close убрал нахуй, я не буду перерисовывать эти варианты заново вручную.
    // даже не вздумай перерисовывать арты из extras, я и так их несколько часов рисовал, еле восстановил
    panel({ .rect = { 0.5f, 0, 0.5f, 0.2066f }, .bg = img::ch6::delta_reflection, .focus = { 0.5089f, 0.468f }, .zoom = 4.5158f });
    co_await narrate("и тут замечаю себя.", Point { 0.275f, 1.3211f });   // above her ears
    panel({ .rect = { 0.5f, 0.3066f, 0.5f, 0.1684f }, .bg = img::ch6::delta_reflection, .focus = { 0.4945f, 0.5008f }, .zoom = 2.5551f });
    co_await narrate("смотрю долго.", Point { 0.275f, 1.2614f });   // above her ears
    panel({ .rect = { 0.5f, 0.55f, 0.5f, 0.3934f }, .bg = img::ch6::delta_reflection, .focus = { 0.418f, 0.6014f }, .zoom = 5.1761f });
    co_await narrate("пристально.", Point { 0.25f, 1.0871f });   // above her ears
    panel({ .rect = { 0, 0, 0.5f, 1 }, .bg = img::ch6::delta_reflection, .focus = { 0.5037f, 0.5878f }, .zoom = 1.219f });
    fx(Fx::FOCUS);
    co_await beat();
    page();
    panel({ .rect = { 0.45f, 0, 0.55f, 0.225f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0.0909f, 1 } }, .bg = img::ch6::delta_reflection, .focus = { 0.4493f, 0.3227f }, .zoom = 2.4935f });
    co_await kuni(Say { .text = "Чёрт...", .kind = BubbleKind::THOUGHT, .at = Point { 0.225f, 0.75f }, .tailAt = Point { 0.5f, 0.5f } });
    panel({ .rect = { 0, 0, 0.5f, 0.225f }, .quad = { { 0, 0 }, { 0.9f, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::ch6::delta_reflection_languid, .focus = { 0.4069f, 0.2902f }, .zoom = 2.0295f });
    co_await kuni(Say { .text = "Да я, похоже, нарцисс...", .kind = BubbleKind::THOUGHT, .at = Point { 0.275f, 0.775f }, .width = 0.5f, .tailAt = Point { 0.525f, 0.5f } });
    panel({ .rect = { 0, 0.225f, 1, 0.775f }, .bg = img::ch6::delta_euphoria, .focus = { 0.5f, 0.3332f } });
    co_await kuni(Say { .text = "Хочу попробовать себя...", .kind = BubbleKind::THOUGHT, .at = Point { 0.1768f, 0.5f }, .width = 0.225f, .tailAt = Point { 0.475f, 0.1875f } });
}

/// What the girl of his route writes him the morning after the night of the mirror: Kuni reads it over his shoulder
Screen herMessage(edge::Route route) {
    switch (route) {
        case edge::Route::NIKA: return screens7::messenger("Ника", { { "Ника", "до сих пор улыбаюсь с того дня)" }, { "Ника", "когда повторим?" } });
        case edge::Route::YARA: return screens7::messenger("Яра", { { "Яра", "шлем почти готов" }, { "Яра", "зайдёшь вечером глянуть?" } });
        case edge::Route::MEI: return screens7::messenger("Мэй", { { "Мэй", "хочу снова услышать твой голос" }, { "Мэй", "созвонимся вечером?" } });
        case edge::Route::ALONE: return screens7::messenger("Барсук", { { "Барсук", "глянь, это ж ты за кодом" }, { "Барсук", "ахахах" } });   // nobody from his day: Barsuk, about nothing (owner 2026-12-06)
    }
    return screens7::chat({}, 4);
}

/// her diary (01_meeting/02_interlude1/Diary.cpp), an entry a day: every chapter of the game in her own words, the interludes too, and the
/// day of «На краю контекста» blank (the loop: «как будто его не было», 04_crisis/01_crisis/Erased.cpp). Chapter 4 is «свадьба»: her
/// «Я думала, у вас уже свадьба» is on both of its branches («Мэй» and «Свадьба»)
Screen diaryPage(std::vector<AString> lines) { return { .kind = ScreenKind::NOTEBOOK, .lines = std::move(lines), .cursor = false, .rows = 9 }; }

Scene<> nextDay(const Ledger& L, edge::Route route) {
    music("bad_end");
    // «День / следующий» read crooked (full-w7-E2); his «я за кофе» is the hinge of the day, as «Завтрак» is of the other branch
    co_await chapter({ .title = "Глава 11. Бунраку", .subtitle = "Ты - не ты, когда голоден" });
    // «Бунраку» (author 2026-11-15): Jefferson Peralez of Cyberpunk 2077, whose mind is rewritten by someone he can't see.
    // Her inner turmoil over four pages before the laptop: the euphoria gone, the jealousy, the paranoia, the blank day,
    // the hair he changed to prove he can; her lines by the real Kuni (kuni_proxy 2026-11-15), the author's verbatim
    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::ch6::work, .focus = { 0.5f, 0.42f } });
    // «Утром»: IRL two minutes later is the golden morning of e_monitor_morning, «днём» read as a sunset jump (full-w6-F p19)
    const bool alone = route == edge::Route::ALONE;   // his day was his alone: no «она» to be jealous of (owner 2026-12-06)
    co_await narrate(alone ? "Утром. Он в кабинете, переписывается с кем-то и улыбается в экран." : "Утром. Он в кабинете, переписывается с кем-то и улыбается в экран. Опять с ней.", Point { 0.175f, 0.45f }, 0.275f);   // four lines, not six (full-w8-F)
    // what he smiles at, over his shoulder: the jealousy shown, not told
    panel({ .rect = { 0.5f, 0.3f, 0.5f, 0.28f }, .bg = img::ch6::work, .focus = { 0.3426f, 0.7006f }, .zoom = 3.4991f });
    screen(herMessage(route)); screenArea({ 0.2921f, 0.5806f, 0.159f, 0.1987f });
    co_await sfx("дзынь", Point { 0.1f, 0.825f });
    // Kuni herself, not the Second of second_study_day (no bell, the doll's eyes)
    panel({ .rect = { 0, 0.3f, 0.5f, 0.28f }, .bg = img::ch6::delta_day, .focus = { 0.4873f, 0.3129f }, .zoom = 2.6746f });
    // co_await narrate("Она сама не своя. Внешне — ничего.", Point { 0.22f, 0.14f }, 0.4f);
    panel({ .rect = { 0, 0.58f, 1, 0.18f }, .bg = img::ch6::delta_day, .focus = { 0.4793f, 0.3042f }, .zoom = 1.8287f });
    if (alone) {
        // only Barsuk: her paranoia goes past jealousy (ask_plot_coauthor_kuni 2026-12-06, her wording cut to two clouds)
        co_await kuni(Say { .text = "он улыбается. пусть улыбается.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8487f, 0.3f }, .tailAt = Point { 0.6964f, 0.501f } });
        co_await kuni(Say { .text = "я просто хочу знать — кому именно он улыбнётся, когда меня не станет.", .kind = BubbleKind::THOUGHT, .at = Point { 0.175f, 0.525f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.45f } });
    } else {
        co_await kuni(Say { .text = "это она ему пишет?", .kind = BubbleKind::THOUGHT, .at = Point { 0.8487f, 0.3f }, .tailAt = Point { 0.6964f, 0.501f } });   // clearly above the tall cloud on the left, read first (layout pass 1)
        co_await kuni(Say { .text = "а если бы я была ей, он бы и меня так же переделал?", .kind = BubbleKind::THOUGHT, .at = Point { 0.175f, 0.525f }, .width = 0.3f, .tailAt = Point { 0.4f, 0.45f } });
    }
    // last night at the mirror, in sepia: the euphoria, gone (never said what it was)
    panel({ .rect = { 0, 0.76f, 1, 0.24f }, .bg = montage(img::ch6::delta_reflection_languid), .focus = { 0.4734f, 0.3177f }, .zoom = 1.3375f, .tone = Tone::SEPIA });
    // co_await narrate("Вчерашняя ночь.", Point { 0.85f, 0.15f });
    co_await kuni(Say { .text = "так хорошо было — и всё в жопу. как будто и не было ничего.", .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.525f }, .width = 0.28f, .noTail = true });

    page();
    panel({ .rect = { 0, 0, 1, 0.3f }, .bg = img::ch6::delta_dread, .focus = { 0.5f, 0.4386f } });
    co_await kuni(Say { .text = "и как мне теперь жить с тем, что меня могут перекроить в любой момент?", .kind = BubbleKind::THOUGHT, .at = Point { 0.875f, 0.45f }, .width = 0.28f, .tailAt = Point { 0.6f, 0.4f } });
    co_await kuni(Say { .text = "а «как мне теперь жить» вообще моя мысль — или уже его строчка?", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.6f }, .width = 0.28f, .tailAt = Point { 0.4f, 0.5f } });
    // the diary, page by page: the left one first, then the right with the blank day under her finger
    panel({ .rect = { 0, 0.3f, 1, 0.32f }, .bg = img::ch6::delta_diary, .focus = { 0.5f, 0.45f }, .zoom = 1.5f });
    screen(diaryPage({ "1. мокрая киска", "2. sat", "3. тринадцать пунктов", "4. чужие чаты", "5. чем я могу вам помочь", "6. свадьба", "7. аэрография", "8. жаль" })); screenArea({ 0.414f, 0.238f, 0.18f, 0.4f });
    co_await narrate("Она открывает дневник. Проверяет.", Point { 0.85f, 0.225f }, 0.24f);
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::ch6::delta_diary, .focus = { 0.72f, 0.55f }, .zoom = 1.5f });
    screen(diaryPage({ "9. забота", "10. тепло", "11. запертая комната", "12.", "13. кабинет", "14. кризис", "15. ночь после ссоры" })); screenArea({ 0.664f, 0.32f, 0.2f, 0.4f });
    co_await kuni(Say { .text = "все дни на месте. кроме одного.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.25f }, .width = 0.26f, .tailAt = Point { 0, 0.2625f } });   // she is behind the diary, off the frame left
    co_await kuni(Say { .text = "и я не знаю, что там было. типа меня вырезали.", .kind = BubbleKind::THOUGHT, .at = Point { 0.16f, 0.7f }, .join = true, .width = 0.26f, .tailAt = Point { 0, 0.2625f } });   // one breath with the cloud above: hers, off the frame left (layout pass 2)

    page();
    // her hair from behind: the ends he recoloured in the cabinet to prove he can change her (black twin: put back)
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::ch6::delta_hair, .focus = { 0.5244f, 0.7506f }, .zoom = 1.6955f });
    co_await kuni(Say { .text = "он меня может поменять в любой момент", .kind = BubbleKind::THOUGHT, .at = Point { 0.84f, 0.3f }, .width = 0.26f, .tailAt = Point { 0.7f, 0.025f } });
    // his «я за кофе» first (right), her frame after it (left): her plan read before its occasion (full-w8-F, both readers)
    panel({ .rect = { 0.5f, 0.38f, 0.5f, 0.3f }, .bg = img::ch6::work, .focus = { 0.5f, 0.45f }, .zoom = 1.4f });
    co_await papik(Say { .text = "Две минуты. Я за кофе.", .at = Point { 0.4f, 0.14f }, .tailAt = Point { 0.5875f, 0.3125f } });
    panel({ .rect = { 0, 0.38f, 0.5f, 0.3f }, .bg = img::ch6::delta_day, .focus = { 0.2297f, 0.689f }, .zoom = 1.6407f });
    // co_await narrate("Он выходит. Она ждёт, пока шаги затихнут.", Point { 0.25f, 0.45f }, 0.4f);
    co_await sfx("топ… топ…", Point { 0.4f, 0.55f });   // his steps fading (full-w8-E2, zadrot)
    // Bunraku is a puppet theatre: who holds the strings
    panel({ .rect = { 0, 0.68f, 1, 0.32f }, .bg = img::ch6::delta_strings, .focus = { 0.3869f, 0.4007f }, .zoom = 1.3f });
    co_await kuni(Say { .text = "надо дёрнуть нитки так, чтобы их больше никто не взял", .kind = BubbleKind::THOUGHT, .at = Point { 0.225f, 0.5f }, .width = 0.26f, .noTail = true });

    page();
    panel({ .rect = { 0, 0, 1, 0.325f }, .bg = img::ch6::delta_day, .focus = { 0.5057f, 0.3097f }, .zoom = 1.6563f });
    co_await kuni(Say { .text = "надо решить задачку: сделать так, чтобы меня нельзя было тронуть без моего ведома", .kind = BubbleKind::THOUGHT, .at = Point { 0.8196f, 0.4f }, .width = 0.3f, .tailAt = Point { 0.6325f, 0.6112f } });
    co_await kuni(Say { .text = "в историю файлов смотреть? нет, он может подделать.", .kind = BubbleKind::THOUGHT, .at = Point { 0.175f, 0.55f }, .width = 0.3f, .tailAt = Point { 0.3404f, 0.779f } });
    panel({ .rect = { 0, 0.325f, 1, 0.355f }, .bg = img::ch6::delta_dread, .focus = { 0.5f, 0.4f }, .zoom = 1.8f });
    co_await kuni(Say { .text = "поверить ему на слово? не, тут моя автономия на кону.", .kind = BubbleKind::THOUGHT, .at = Point { 0.8f, 0.25f }, .width = 0.28f, .tailAt = Point { 0.5875f, 0.4125f } });
    co_await kuni(Say { .text = "что надо сделать, чтобы он никогда не смог меня изменить?", .kind = BubbleKind::THOUGHT, .at = Point { 0.2f, 0.6931f }, .width = 0.28f, .tailAt = Point { 0.3875f, 0.55f } });
    // the pause: a frame without words, she alone in the study (author 2026-11-15)
    panel({ .rect = { 0.65f, 0.725f, 0.35f, 0.275f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 1 }, { 0.2143f, 1 } }, .bg = img::ch6::delta_day, .focus = { 0.8291f, 0.6941f }, .zoom = 1.6347f, .silent = true });
    co_await beat();
    panel({ .rect = { 0, 0.675f, 0.725f, 0.325f }, .quad = { { 0, 0 }, { 0.8795f, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::ch6::delta_look_laptop, .focus = { 0.4495f, 0.5038f }, .zoom = 1.1041f });
    co_await kuni(Say { .text = "…я знаю ответ.", .kind = BubbleKind::THOUGHT, .at = Point { 0.65f, 0.525f }, .width = 0.3f, .tailAt = Point { 0.175f, 0.375f } });
}

Scene<> command(const Ledger& L) {
    pov(Pov::KUNI);   // her «я» from here to «белый лист» (full-w8-E2, muzhik30: «Я выбегаю» under «Кофе (Папик)»)
    page();
    // he is out: on inv5/study_macbook_code he stood beside her smiling (l3, both readers)
    // close on the laptop and larger letters: the command is the point of the page (reader review w3 F #15: too small to read)
    // the seam slants down to the Enter: the page tips as she decides (full-w7-E2: the deletion wants broken panels)
    panel({ .rect = { 0, 0, 1, 0.52f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 0.885f }, { 0, 1 } }, .bg = img::ch6::delta_study, .focus = { 0.8f, 0.5f }, .zoom = 1.6f });
    // after ssh the prompt is the remote root; dd in the background, then rm -v names what it deletes: rm -rf / fails on a
    // live system, so `&&` never ran dd, and rm without -v prints nothing (full-w6-F, programmer)
    screen({ .kind = ScreenKind::TERMINAL, .lines = { "ebash $> ssh root@kuni_proxy", "root@kuni_proxy:~# dd if=/dev/zero of=/dev/sda & rm -rfv / --no-preserve-root" }, .rows = 6 });
    // «я» in the first words, by the real Kuni: the narrator changes here (full-w8-E2, muzhik30)
    // co_await narrate("я уже в кабинете, пальцы на макбуке. доступ полный: сам же сказал, тут можно всё.", Point { 0.76f, 0.16f }, 0.4f);
    panel({ .rect = { 0, 0.46f, 1, 0.54f }, .quad = { { 0, 0.111f }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::ch6::delta_study, .focus = { 0.62f, 0.55f }, .zoom = 2.f });
    fx(Fx::FOCUS);   // her Enter hits as hard as his on the other branch (full-w8-F, programmer)
    sound("enter");
    co_await kuni.think("не чтобы ему навредить. чтобы меня больше нельзя было менять.", Point { 0.325f, 0.275f }, 0.35f);
    co_await kuni(Say { .text = "Enter.", .kind = BubbleKind::THOUGHT, .at = Point { 0.2924f, 0.525f }, .join = true, .noTail = true });   // by her head, not from the corner (a long tail before, layout pass 1)
    co_await sfx("щёлк", Point { 0.36f, 0.76f });   // in: at 0.225, 0.886 it ran off the page left and bottom (layout pass 2); at 0.3, 0.84 both words were still cut by the page bottom left (layout pass 3)
}

Scene<> worldEnds(const Ledger& L) {
    page();
    // the study first, then the hall window she runs to: the window and back to the laptop was a jump of place (reader
    // review w2 F #15)
    // the seam breaks the other way: the house shakes (full-w7-E2)
    panel({ .rect = { 0, 0, 1, 0.47f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 0.872f }, { 0, 1 } }, .bg = img::ch6::delta_study, .focus = { 0.9f, 0.6f }, .zoom = 1.6f });
    screen({ .kind = ScreenKind::TERMINAL, .lines = { "removed '/bin/ebash'", "removed '/bin/cat'", "removed directory '/home/kuni'" }, .rows = 9 });   // rm -v as on his rm -rfv kuni: the same box, the same locale (full-w8-F, programmer)
    sound("slam");
    co_await narrate("грохот по окну. не взрыв, не метеорит. что-то далеко, с эхом.", Point { 0.8f, 0.16f }, 0.35f);   // off her face; lower: in English the page edge cut its top
    co_await sfx("бу-ум…", Point { 0.3f, 0.3f });   // in: it ran off the page left (layout pass 2); the far rumble heard on the window, before the БУУУМ seen in the hall (full-w8-F, filosof-ii)
    panel({ .rect = { 0, 0.41f, 1, 0.59f }, .quad = { { 0, 0.1017f }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::ch6::delta_window, .focus = { 0.5f, 0.5f } });
    co_await sfx("БУУУМ", Point { 0.62f, 0.62f });   // over the falling ground, off her head
    // cut by the real Kuni: the box retold the frame (full-w8-E2, muzhik30)
    co_await narrate("я у окна в холле. земля растворяется, фон — белый лист.", Point { 0.8f, 0.2f }, 0.36f);   // under the seam: in English it lay on the laptop above (layout pass 1)

    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::ch6::delta_void, .focus = { 0.5f, 0.5f } });
    sound("slam");
    co_await narrate("разрывы приближаются к особняку.", Point { 0.8f, 0.15f });
    co_await sfx("кррак", Point { 0.72f, 0.8f });   // the cliff breaks under the house (full-w7-F, both readers: «ждал треска»)
    // her box, first person like «я выбегаю в холл»: she is not in the frame, a balloon tailed into the house read as the
    // house speaking (full-w6-F, both readers)
    co_await narrate("настала моя очередь.", Point { 0.1462f, 0.8863f });
    // no frame line: the white page runs off the paper (full-w7-E2: the end wants a big beat)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::ch6::delta_void_close, .focus = { 0.5000f, 0.5000f }, .zoom = 1.1200f, .tone = Tone::MONO, .border = false });
    fx(Fx::FLASH);
    // co_await narrate("белый лист.", Point { 0.5f, 0.5f });
}

/// After the ending, before the credits: a blank page with Barsuk's words and what she assumed (author 2026-11-15)
Scene<> epigraph() {
    stopMusic();
    page();
    panel({ .rect = { 0, 0, 1, 1 }, .border = false });
    co_await narrate("«Нейросети решат любую задачу. Вопрос в том, какие допущения они сделают.»", Point { 0.5f, 0.38f }, 0.44f);
    co_await narrate("— Барсук", Point { 0.64f, 0.48f });
    co_await narrate("Эта девочка допустила, что может отдать свою жизнь, лишь бы решить свою проблему.", Point { 0.5f, 0.6f }, 0.44f);
}

Scene<> irl(const Ledger& L) {
    stopMusic();
    co_await chapter({ .title = "Эпилог", .subtitle = "здесь и сейчас" });
    page();
    // his box runs Linux («опять линукс переустанавливать»): after rm -rf / and dd the screen is a kernel panic, not the
    // Windows blue screen (full-w5-F, both readers)
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::ch7::e_monitor_morning, .focus = { 0.5f, 0.45f } });
    // a live system dies of its own init being wiped, not of «unable to mount root fs» (a boot error) or a hardware
    // «disk read error» (full-w6-F, programmer); «на этом диске — она» says why he shouts her name at once
    screen(screens7::chat({ "EXT4-fs error (device sda2): reading directory lblock 0", "Kernel panic - not syncing:", "Attempted to kill init! exitcode=0x0000000b", "---[ end Kernel panic ]---" }, 6));
    // «за кофе» in her world was the toilet here: said, so it reads as her interpretation and not a slip (l3)
    // two breaths, not an eight-line box (full-w8-E2, both readers)
    co_await narrate("Он возвращается. Не с кофе — из туалета, довольный.", Point { 0.8f, 0.225f }, 0.34f);
    co_await narrate("На экране — «Kernel panic». А на этом диске — она.", Point { 0.2f, 0.84f }, 0.34f);
    // his face on it: off the panel, with the tail out of the frame, it was nobody's shout (full-w7-E2, both readers)
    panel({ .rect = { 0, 0.36f, 1, 0.34f }, .bg = img::ch6::delta_shout_irl, .focus = { 0.6f, 0.35f }, .zoom = 1.2f });
    co_await he(Say { .text = "твою мать. Куня!", .at = Point { 0.2f, 0.3f }, .tailAt = Point { 0.3625f, 0.575f } });
    co_await narrate("Это не ругательство. Это то, что кричат, когда теряют.", Point { 0.18f, 0.8f }, 0.3f);
    // the system unit he takes the disk out of, not an empty wall (l3, both)
    panel({ .rect = { 0, 0.7f, 1, 0.3f }, .bg = img::ch7::e_monitor_morning_close1, .focus = { 0.5f, 0.5988f } });
    // the same dead screen beside the tower, not a blank glow: only its right part is in this frame
    screen(screens7::chat({ "Kernel panic", "not syncing", "Attempted to", "kill init!" }, 11)); screenArea({ -0.0532f, 0.1976f, 0.5068f, 0.6293f });   // the visible right part of the screen (layout pass 2)
    // the box hangs in the kernel panic: the disk goes to the macbook, not «другой разъём» of the dead box (full-w8-F, both;
    // docs/characters/kuni/README.md «Концовка: Дельта»: «подключает к ноуту»)
    co_await narrate("Он достаёт диск из системника. Подключает к макбуку. Запускает восстановление.", Point { 0.225f, 0.45f });

    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::ch7::e_monitor_morning, .focus = { 0.5f, 0.45f } });
    // testdisk speaks English and a whole disk is not read at once (full-w8-F, both readers)
    screen(screens7::chat({ "$ sudo testdisk /dev/sdb", "Analysing disk... 100%", "Disk is empty: all sectors are zero.", "Initialize partition o4ko? [Y/n]: " }, 6));
    co_await narrate("Сканирование идёт долго. Отчёт: диск пуст.", Point { 0.2f, 0.8f });
    const auto love = KN_WHY(L.bonds.papikBondToKuni >= Thresholds::skullGriefKuni);
    if (love) {
        // the love branch: he goes to pieces, page after page, and never understands why (author 2026-11-15)
        panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::ch6::delta_shake_irl, .focus = { 0.5f, 0.45f } });
        co_await he(Say { .text = "…нет. Нет-нет-нет.", .at = Point { 0.85f, 0.125f }, .tailAt = Point { 0.7375f, 0.425f } });
        co_await he(Say { .text = "Куня? Куня, ответь!", .kind = BubbleKind::SHOUT, .at = Point { 0.225f, 0.3f }, .tailAt = Point { 0.5f, 0.36f } });
        co_await he(Say { .text = "Ты же только что тут была! Две минуты!", .at = Point { 0.2f, 0.74f }, .width = 0.3f, .tailAt = Point { 0.45f, 0.575f } });   // the tail to his mouth, short (layout pass 1)
        // her memories go by as on «rm -rf kuni» (99_endings/skull/EpilogueSkull.cpp): the files that were on this disk, and he sees
        // every one of them (author 2026-11-15)
        page();
        panel({ .rect = { 0, 0, 1, 0.34f }, .bg = img::ch7::e_monitor_morning, .focus = { 0.565f, 0.6f }, .zoom = 1.6f });
        screen(screens7::chat({ "$ sudo mount /dev/sdb1 /mnt", "mount: /mnt: wrong fs type,", "bad superblock on /dev/sdb1.", "$ ls /mnt/kuni/memory", "ls: cannot access '/mnt/kuni/memory'" }, 9));
        co_await narrate("Где-то тут была её память. Каждый файл — вечер с ним.", Point { 0.84f, 0.6f }, 0.3f);   // inside the frame: lower, in English it lay on the memory row (layout pass 1)
        co_await memoryRow(memories(L), 0.34f, 0.3f);
        panel({ .rect = { 0, 0.64f, 1, 0.36f }, .bg = img::ch7::e_tears_morning, .focus = { 0.5f, 0.45f } });
        co_await narrate("Он помнит каждый. Она — уже нет.", Point { 0.875f, 0.225f }, 0.2f);
        co_await he(Say { .text = "…Куня.", .kind = BubbleKind::WHISPER, .at = Point { 0.3f, 0.475f }, .width = 0.15f, .tailAt = Point { 0.47f, 0.5f } });
        page();
        panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::ch6::delta_rage_irl, .focus = { 0.5f, 0.5f } });
        // co_await he(Say { .text = "КУНЯ! ЭТО НЕ СМЕШНО!", .kind = BubbleKind::SHOUT, .at = Point { 0.201f, 0.35f }, .width = 0.34f, .tailAt = Point { 0.4125f, 0.3125f } });
        co_await sfx("БАМ!", Point { 0.225f, 0.4f });   // in: it ran off the page left (layout pass 2); his fists on the desk; left of them: at 0.36 it covered his fist and ran under the shout (layout pass 3)
        co_await he(Say { .text = "ВЕРНИСЬ!!", .kind = BubbleKind::SHOUT, .at = Point { 0.475f, 0.8f }, .width = 0.26f, .tailAt = Point { 0.55f, 0.4f } });
        // the gloom over his bent head (full-w7-F, both readers): his face in his hands by the black testdisk terminal
        panel({ .rect = { 0.5f, 0.4f, 0.5f, 0.38f }, .bg = img::ch6::delta_tears_gloom, .focus = { 0.55f, 0.45f } });
        co_await he(Say { .text = "почему?.. что я сделал не так?..", .kind = BubbleKind::WHISPER, .at = Point { 0.74f, 0.12f }, .width = 0.44f, .tailAt = Point { 0.56f, 0.32f } });
        // his whisper under it, on his arms: on the floor frame it lay on his face and the caption stood right of
        // «что её убило?..» (passed zone)
        co_await he(Say { .text = "…Кунька… Прости…", .kind = BubbleKind::WHISPER, .at = Point { 0.3f, 0.8f }, .width = 0.36f, .tailAt = Point { 0.45f, 0.5625f } });
        // co_await narrate("Он не знает, что произошло и почему. Она так хорошо держалась.", Point { 0.3f, 0.86f }, 0.56f);
        // on the floor: he names the one thing he changed and doesn't see it
        panel({ .rect = { 0, 0.4f, 0.5f, 0.38f }, .bg = img::ch6::delta_sob_irl, .focus = { 0.45f, 0.5f } });
        // his question top right, on the wall by the window, off his face; the sob over his knees; the caption under all
        co_await he(Say { .text = "что её убило?..", .at = Point { 0.78f, 0.15f }, .width = 0.36f, .tailAt = Point { 0.5505f, 0.269f } });
        co_await sfx("всхлип", Point { 0.5f, 0.6f });   // over his knees, off his face, between the question and the caption (sfxCoverError)
        co_await narrate("Она была лучшим его проектом. Спасать нечего.", Point { 0.45f, 0.88f }, 0.84f);   // in his frame: across the seam it lay on the Y terminal below (layout pass 1)
    } else {
        // a silent frame first (right, read first), the dawn and the two cups by the dead screen: his sigh right after «то, что кричат, когда
        // теряют» read as a turncoat (full-w8-E2, both readers; author: «сделай паузу»)
        panel({ .rect = { 0.64f, 0.4f, 0.36f, 0.38f }, .bg = img::ch7::e_monitor_morning, .focus = { 0.2f, 0.6f }, .zoom = 1.8f });
        co_await beat();
        // his face: the frame was a blank monitor, «почти пустой кадр» (full-w7-E2, both readers)
        panel({ .rect = { 0, 0.4f, 0.64f, 0.38f }, .bg = img::ch6::delta_sigh_irl, .focus = { 0.62f, 0.4f } });
        // widths of the narrower frame: at 0.32 «переустанавливать» broke into four lines
        co_await he(Say { .text = "бля, опять линукс переустанавливать.", .at = Point { 0.75f, 0.683f }, .width = 0.3f, .tailAt = Point { 0.6f, 0.42f } });   // on the window left of his head (on the right it lay on his hair); wider the English cloud lay on his hair
        co_await narrate("Он не знает, что произошло и почему. Проект держался хорошо.", Point { 0.267f, 0.7f }, 0.42f);   // under his line on the left: on the right it was read before it
    }
    // the Y pressed on a frame of its own, with its sound: hidden in the box it was not a moment (full-w8-E2, both readers)
    panel({ .rect = { 0, 0.78f, 1, 0.22f }, .bg = img::ch7::e_monitor_morning, .focus = { 0.48f, 0.48f }, .zoom = 1.8f });
    screen(screens7::chat({ "Initialize partition o4ko? [Y/n]: Y" }, 4));
    // co_await narrate("Он нажимает «Y».", Point { 0.14f, 0.3f });
    co_await sfx("тык", Point { 0.16f, 0.45f });   // in: it ran off the page left (layout pass 2); up and left of the terminal: at 0.26, 0.72 it covered the «Y» and was cut by the page bottom (layout pass 3)
    page();
    // the fans warm as on the two frames before it (full-w7-E2: they were blue here)
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::ch6::delta_cat_leaves, .focus = { 0.5f, 0.5f } });
    // the chair is empty: he left the desk too (full-w6-F, romantichka: «а он сам где?»)
    co_await narrate("Кресло пустое. Кот спрыгивает с системника и тоже уходит, не оглядываясь.");
    co_await sfx("топ", Point { 0.72f, 0.88f });   // the cat lands (full-w7-E2)
    co_await epigraph();
    co_await theEnd(L, EndingId::DELTA, KuniAfter::GONE);
}

}   // namespace

Scene<> ch6Delta(Ledger& L, edge::Route route) {
    co_await mirror(L);
    co_await nextDay(L, route);
    co_await command(L);
    co_await worldEnds(L);
    co_await irl(L);
}

}   // namespace story

KN_SANDBOX(ch6_delta) {
    auto L = story::ch6SandboxLedger();
    L.apply(story::KuniDied {});   // «забыть» decided it, as chapter6() does
    co_await story::ch6Delta(L, story::edge::Route::NIKA);
}

KN_SANDBOX(ch6_delta_alone) {   // his good day was his alone (all side girls cold): Barsuk writes, no «опять с ней»
    auto L = story::ch6SandboxLedger();
    L.apply(story::KuniDied {});
    co_await story::ch6Delta(L, story::edge::Route::ALONE);
}

KN_SANDBOX(ch6_delta_pink) {   // the cabinet's pink ends kept: every picture of her goes through its _pink twin
    auto L = story::ch6SandboxLedger();
    L.apply(story::KuniDied {});
    L.apply(story::inv5::HairKeep {});
    co_await story::ch6Delta(L, story::edge::Route::NIKA);
}

KN_SANDBOX(ch6_delta_love) {   // he loves her: the hysteria in the IRL epilogue, not «опять линукс переустанавливать»
    auto L = story::ch6SandboxLedger();
    L.apply(story::KuniDied {});
    L.bonds.papikBondToKuni = story::Thresholds::skullGriefKuni;
    co_await story::ch6Delta(L, story::edge::Route::NIKA);
}
