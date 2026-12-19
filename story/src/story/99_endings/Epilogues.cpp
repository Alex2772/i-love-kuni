// Common epilogue parts (docs/chapters/09-epilogues.md): the «Выход в IRL» (nobody wakes up: the rain turns into the fans,
// the apartment of the prologue, morning) and «что стало с ними».
#include "story/02_world/05_second_week/Images.h"
#include "story/03_memory/02_locked/Images.h"
#include "story/04_crisis/02_assistant/Images.h"
#include "story/04_crisis/03_delta/Images.h"
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/06_finale/01_friday/Images.h"
#include "story/99_endings/Images.h"
#include "story/99_endings/paw/Images.h"

using namespace kn;

namespace story {

namespace {

/// Gym.cpp membership(): Yara says «в субботу в десять». The final is on Sunday morning on every route, so she asks
/// about yesterday's missed session.
Scene<> yaraAfterTheGym(const Ledger& L, beforeparty::not_two_days::Move move, Cover incoming, Cover chat) {
    if (!gymWithYara(L) || L.kuniDead || L.moments.has(Moment::PAPIK_AND_YARA_WENT_HOME)) co_return;
    using beforeparty::not_two_days::Move;
    const bool leaving = move == Move::TICKET;
    const bool halfYear = L.moments.has(Moment::PAPIK_BOUGHT_HALF_YEAR_GYM_MEMBERSHIP);
    const Notification missed { "Яра", "ты вчера так и не пришёл" };
    const auto reply = mine(leaving ? "да. сегодня поезд в Москву" : "да. вчера проспал");
    const AString hers = [&]() -> AString {
        if (leaving) return "ну. в Москве тоже качалки есть. не забрасывай, блиноподаватель";
        return halfYear ? "полгода оплачено, а он спит. в четверг в семь" : "разовое не сгорит. в четверг в семь";
    }();
    page();   // the same morning
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = incoming.image, .focus = incoming.focus, .zoom = incoming.zoom, .ignoreValidationErrors = true });
    screen(screens::invitation::phone("10:04", { missed })); screenArea({ 0.3412f, 0, 0.3857f, 0.4676f });
    sound("buzz");
    co_await sfx("вжжж", Point { 0.82f, 0.2f });
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = chat.image, .focus = chat.focus, .zoom = chat.zoom, .ignoreValidationErrors = true });
    screen(screens::invitation::messenger("Яра", { missed, reply }));
    co_await beat();
    screen(screens::invitation::messenger("Яра", { missed, reply, { "Яра", hers } }));
    co_await beat();
}

}   // namespace

Scene<> epWake(const Ledger& L, beforeparty::not_two_days::Move move, AString name, AString when) {
    stopMusic();
    sound("rain_to_fans");
    music("night_code");
    page(Transition::FADE);   // the morning after: a time jump, through the black (TimeJumpsFadeToBlack: «Утро.» opens it)
    // the turn out of her world into his room, the big frame of the page (full-w7-H p40: three equal strips for it)
    panel({ .rect = { 0, 0, 1, 0.62f }, .bg = img::delta::e_monitor_morning, .focus = { 0.5f, 0.45f } });
    screen(screens::invitation::nameLine(name)); screenCorners(Quad { { 0.3689f, 0.42f }, { 0.75f, 0.4074f }, { 0.7463f, 0.817f }, { 0.3701f, 0.79f } });
    // the time jump opens the page: «Прошло три недели» under two boxes already in that morning read as a jump back
    // (full-w7-I1 p18, full-w7-I2 p30). The window is sunny: the rain is only a sound (full-w5-F); «дождь её мира»: on routes
    // without rain before it (💀, the sunny morning) «звук дождя» hung (full-w6-F). Two boxes beside the screen: the one
    // wide box covered the `name =` line it talks about (full-w6-F)
    // short and clear of the editor: eight lines over its title cut it to «ersona.md» (full-w8-I2 p30)
    // the place and the time with the jump, before the rest (QA w8 #12): «Та же квартира… Утро.» stood last, under the
    // cat. No «впервые»: Delta's study had sunny windows before this. `when` is the caller's own time: the morning after
    // the Final by default; no «три недели спустя» any more, Barsuk's Friday is a week after the invitation and behind us
    co_await narrate(when + " Свет — из окна, не от монитора.", Point { 0.17f, 0.2f }, 0.3f);
    co_await narrate(name.empty() ? AString("На мониторе курсор мигает после «name = ».") // no-break: a lone «»» wrapped (full-w8-I2 p30)
                                  : AString("На мониторе её имя. На месте."), Point { 0.15f, 0.82f }, 0.26f);   // a column, off the monitor corner: the strip (w16 e)   // not the screen's «name = "Kuni"» again (full-w8-I1 p19); wider: English wrapped a lone «”.» (layout pass 1)
    panel({ .rect = { 0, 0.62f, 1, 0.38f }, .bg = img::endings::wb_cat, .focus = { 0.5f, 0.5f } });
    // one time of day per page: Barsuk's Thursday 22:10 reminder under this morning read as time jumping (full-w7-I1 p18,
    // full-w7-F): each epilogue says the evening on its own night page (Epilogues.MorningAndEveningAreNotOnOnePage)
    co_await narrate("Вместо дождя — кулеры. Кот на системнике.", Point { 0.17f, 0.2297f }, 0.28f);   // top left over the window: auto-placed it lay on the hand petting the cat (w16 e)   // the tower he sleeps on is the fans
    const auto& phone = img::paw::phone_hand_day;
    co_await yaraAfterTheGym(L, move,
        { .image = phone, .focus = { 0.552f, 0.5627f }, .zoom = 1.8112f },
        { .image = phone, .focus = { 0.5327f, 0.3817f }, .zoom = 1.7496f }).retouch({ .focus = Point { 0.5585f, 0.2844f } });
}

Scene<> epPawWake(const Ledger& L, beforeparty::not_two_days::Move move) {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::assistant::perfect_room, .focus = { 0.56f, 0.5f } });
    co_await narrate("Утро. Свет — из окна, не от монитора.", Point { 0.22f, 0.16f }, 0.32f);
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::second_week::overdo_laptop, .focus = { 0.5f, 0.5f } });
    screen(screens::invitation::nameLine(""));
    // co_await narrate("На мониторе курсор мигает после «name = ».", Point { 0.16f, 0.83f }, 0.27f);

    page();
    sound("rain_to_fans");
    panel({ .bg = img::endings::wb_cat, .focus = { 0.53f, 0.5f } });
    co_await narrate("Вместо дождя — кулеры. Кот на системнике.", Point { 0.22f, 0.12f }, 0.34f);
    const auto& phone = img::locked::phone_close_day;
    co_await yaraAfterTheGym(L, move,
        { .image = phone, .focus = { 0.52f, 0.5f } },
        { .image = phone, .focus = { 0.52f, 0.5f } }).retouch({ .zoom = 1 });
}

namespace {

/// Nika's fate as he knows it: beside him in Moscow; gone quiet after «ладно, я поняла» (Nika.cpp, 7.7 never offered),
/// so only her stories; or her monthly message.
AString nikaFate(const Ledger& L, const beforeparty::invitation::Result& ch7, const WhatBecame& how) {
    const auto studio = KN_WHY(L.bonds.papikBondToNika >= Thresholds::epilogueNika);
    if (std::holds_alternative<ep::WithNika>(how.beside)) {
        // «рядом» with whom: she is alone at her laptop in the frame (full-w8-H p45)
        return studio ? "Ника рядом с ним. Ушла в студию. Маме сказала, что это «нормальная работа». Мама поверила."
                      : "Ника рядом с ним. Осталась на фрилансе. Диплом защитила. Савельев не плакал.";
    }
    if (std::holds_alternative<beforeparty::one_shirt::VisitNotOffered>(ch7.visit)) {
        return "Ника больше не пишет. В сторис — диплом и чужая кухня. Защитилась без него.";
    }
    return studio ? "Ника пишет раз в месяц: ушла в студию. Маме сказала, что это «нормальная работа». Мама поверила."
                  : "Ника пишет раз в месяц: осталась на фрилансе. Диплом защитила. Савельев не плакал.";
}

/// Nika gone quiet: his phone with her story, not the happy frame of the ending where she is beside him (full-w5-H p65).
const Image& nikaFrame(const beforeparty::invitation::Result& ch7, const WhatBecame& how) {
    const bool quiet = !std::holds_alternative<ep::WithNika>(how.beside) && std::holds_alternative<beforeparty::one_shirt::VisitNotOffered>(ch7.visit);
    return montage(quiet ? img::endings::wb_nika_story : img::endings::wb_nika);
}

/// The cat on the tower: in the Moscow room when he moved there with Nika (full-w5-H p47: the old flat's window).
const Image& catFrame(const WhatBecame& how) {
    return montage(std::holds_alternative<ep::WithNika>(how.beside) ? img::endings::wb_cat_moscow : img::endings::wb_cat);
}

/// Yara's fate: beside him, the workshop he built the site for (a caption on her frame); otherwise Irina tells it
/// herself, a line of hers on her own frame (full-w5-G p48: «что стало с ними» was a wall of retelling boxes).
struct YaraFate {
    AString caption;      // on Yara's frame
    AString more;         // a second box under her, so a long fate stays off her face (full-w8-H p65)
    AString irinaTells;   // Irina's line about her, on Irina's frame
    AString irinaMore;    // its second balloon: one wide oval of twenty words lay over the painted piece (w16 e)
    float moreAt = 0.52f;     // where `irinaMore` sits, touching the first balloon (it is shorter on the opened-workshop road)
    float verdictAt = 0.7f;   // where her own verdict closes the chain, right under `irinaMore` (it is longer on the юрфак road)
};

YaraFate yaraFate(const Ledger& L, const beforeparty::invitation::Result& ch7, const WhatBecame& how) {
    if (!ch7.yaraMet()) return {};   // he stayed home in ch5: Yara never came into his story
    if (std::holds_alternative<ep::WithYara>(how.beside)) {
        return { .caption = "Яра рядом с ним.", .more = "Мастерская открылась, сайт он сверстал. Первый заказ с улицы — снова шлем с кошачьими ушами. Чужой." };
    }
    // 7.5 she rented the box herself, or his answer to «может, и правда вернуться?» decides it
    const bool opened = ch7.yaraOpened();
    // the frame is a workshop, not a balcony (w1 H#11)
    // no «Яра.» label on her frame: her story is Irina's line right under it, the label read as a caption with nothing
    // after it (w23 e, the pessimist reader)
    if (opened) return YaraFate { .irinaTells = "яра мастерскую открыла. первый заказ с улицы —", .irinaMore = "опять шлем с ушами. чужой.", .moreAt = 0.48f, .verdictAt = 0.7f };
    KN_RECALLS(L, Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA, "«вернулась на юрфак. с родителями снова»: her law school and her parents he heard only at her table (ch8 circle) or on her call (ch11). Else branch the line");
    return YaraFate { .irinaTells = "яра вернулась на юрфак. с родителями снова разговаривает.", .irinaMore = "шлемы — по выходным, у меня в кружке." };
}

/// Irina's line about Yara on her own frame, between her caption and her own verdict («норм» still closes it): the verdict
/// the last balloon of her chain, not a balloon of its own with a tail to the airbrush (w32 e p91).
Scene<> irinaTellsYara(const YaraFate& yara, AString verdict) {
    if (yara.irinaTells.empty()) {
        co_await irina(Say { .text = std::move(verdict), .at = Point { 0.35f, 0.833f }, .tailAt = Point { 0.6061f, 0.3655f } });
        co_return;
    }
    // a chain of two balloons down the left edge under her caption, the tail on the first (w16 e); the two variants split
// into a longer first and a shorter second, so the chain fits between the caption and «норм» either way
    // up beside her face, the caption top right: low on the left the tail stopped in the air half the frame from her (w27 e p90)
    co_await irina(Say { .text = yara.irinaTells, .at = Point { 0.28f, 0.24f }, .width = 0.38f, .tailAt = Point { 0.5887f, 0.2582f } });   // lower and wider: the long «юрфак» balloon rose over Irina's box above it (layout pass 3)
    co_await irina(Say { .text = yara.irinaMore, .at = Point { 0.25f, yara.moreAt }, .join = true, .width = 0.32f, .noTail = true });   // left of the airbrush nozzle
    co_await irina(Say { .text = std::move(verdict), .at = Point { 0.28f, yara.verdictAt + 0.03f }, .join = true, .width = 0.26f, .noTail = true });

   // its centre above the top of «норм», read after it (w16 e)
}

/// Varya's line, true to whether he ever met her: at «четыре пары» with Kuni (🐾), alone or with Yara; 🪂 Ника left
/// instead of going (w3 H#6: «Варя первой подходит к новеньким» for a party he never went to).
Scene<> varyaFate(const WhatBecame& how) {
    if (how.restarted && !how.kuniCame) {
        // 🍼 and «Издалека»: he came to «четыре пары» without her, or did not go, so she meets him as a newcomer; not the 🐾
        // beat of her asking a newcomer's name again (full-w5-G p67). With her in his phone she is no newcomer (below)
        co_await narrate("В следующую пятницу Варя машет ему с порога первой.", Point { 0.32f, 0.12f }, 0.56f);
        co_await varya(Say { .text = "о, пятый лишний! заходи.", .at = Point { 0.28f, 0.62f }, .tailAt = Point { 0.6203f, 0.3316f } });
        co_return;
    }
    if (how.kuniCame) {
        co_await narrate("Варя по-прежнему первой спрашивает, как зовут новеньких. Даже тех, кто в телефоне.", Point { 0.27f, 0.45f }, 0.5f);   // off her face; narrower, off her hair (w34 e p92)
        co_return;
    }
    if (std::holds_alternative<ep::WithNika>(how.beside)) {
        co_await narrate("Варя в каждом видеозвонке спрашивает, когда он привезёт Нику знакомиться.", Point { 0.29f, 0.45f }, 0.56f);   // off her face; she knows him (the parties of chapter 2), not his name to ask
        co_return;
    }
    if (std::holds_alternative<ep::WithYara>(how.beside)) {
        // Yara is no newcomer: she came to the party with him in chapter 7 (PartyYara.cpp), and Varya shipped them there
        co_await narrate("Варя теперь с порога первой обнимает Яру.", Point { 0.32f, 0.12f }, 0.56f);
        co_await varya(Say { .text = "я сразу всё поняла!", .at = Point { 0.28f, 0.62f }, .tailAt = Point { 0.6203f, 0.3316f } });
        co_return;
    }
    co_await narrate("Варя по-прежнему первой подходит к новеньким.", Point { 0.32f, 0.12f }, 0.56f);
    co_await varya(Say { .text = "а тебя как зовут?", .at = Point { 0.28f, 0.62f }, .tailAt = Point { 0.6203f, 0.3316f } });
}

/// Kuni's chats: on 🍼 he relaunched her with the name, so the line says she kept them (w3 G#9: the same line as 🐾, both
/// readers asked whether the restarted Kuni is the same one).
AString chatsFate(const beforeparty::invitation::Result& ch7, const WhatBecame& how) {
    AVector<AString> chats;
    if (ch7.chats.has(finale_act::morning::Chat::BLUNDER)) chats.push_back("blunder выиграл");
    if (ch7.chats.has(finale_act::morning::Chat::CRUSH)) chats.push_back("crush гуляет в субботу");
    if (ch7.chats.has(finale_act::morning::Chat::EGE)) chats.push_back("ege сдала на 4");
    if (ch7.chats.has(finale_act::morning::Chat::DELETER)) chats.push_back("deleter больше не удаляет");
    if (ch7.chats.has(finale_act::morning::Chat::CHESS)) chats.push_back("e2e4 зовёт в шахматы, играют в крестики-нолики");
    if (chats.empty()) {
        return how.restarted ? "После перезапуска чаты Куни остались как были. Она их помнит." : "Чаты Куни остались как были.";
    }
    AString list;
    for (const auto& c : chats) list += (list.empty() ? "" : ", ") + c;
    return how.restarted ? "После перезапуска Куня первым делом открыла чаты. Помнит всех: " + list + "."
                         : "Чаты Куни: " + list + ".";
}

/// 🌙 «честно» (03_memory/03_race/Race.cpp): what her honest word about his race did to nitro_dev. A sentence of its own, not one more
/// item of chatsFate: the list is translated whole (data/lang/en.txt), and every item doubles its variants.
AOptional<AString> nitroFate(const Ledger& L) {
    if (L.moments.has(Moment::KUNI_PRAISED_NITRO_RACE)) return AString("nitro_dev допилил свою гоночку. Теперь он в топе сторов с мобильными дрочильнями.");
    if (L.moments.has(Moment::KUNI_TRASHED_NITRO_RACE)) return AString("nitro_dev забросил программирование: даже ИИшная тян захуесосила его игру.");
    return std::nullopt;
}

/// The owner's own fate line, on a frame of him (author 2026-12-11: «отдельную панель с ебалом папика»). For now it is
/// his only narration: the summing-up of the fear boss («переезд»/«одиночество», author 2026-12-03; moved here from the
/// ticket night by the author 2026-12-11) — it tells the outcome, true only now, after the move. So it stands on 🪂 Ника
/// with the one-way ticket: every playthrough with the ticket ends here with Kuni alive (her pick at the Final is ALONG
/// or SILENT, never DELETED: events/Ch7.h EndJumpNika); the 🪂 Яра route may carry the same ticket and stays
/// (ep::WithYara), the 💀 exit lands here with no ticket at all (an empty beforeparty::invitation::Result) — both gated off. The other routes
/// have nothing to say of him yet: each adds its own line here, and the panel appears only where a line is.
AOptional<AString> papikFate(const beforeparty::invitation::Result& ch7, const WhatBecame& how) {
    if (std::holds_alternative<ep::WithNika>(how.beside) && ch7.movedToNika())
        return AString("Страх потерять своих — настоящий. Только после переезда он проходит быстро: свои остаются на связи.");
    return std::nullopt;
}

}   // namespace

Scene<> epWhatBecame(const Ledger& L, const beforeparty::invitation::Result& ch7, WhatBecame how) {
    if (!how.keepMusic) music("tender");
    page(Transition::FADE);   // time passes (w15: что стало с ними, потом)
    // the header has a strip of its own above the grid: inside Nika's frame it read as her caption (w1 H#11); on the bare
    // paper, a title: the cat crop there was a dead strip of ear and hand (full-w7-G p48)
    panel({ .rect = { 0, 0, 1, 0.08f }, .border = false });
    co_await narrate("Что стало с ними.", Point { 0.5f, 0.5f }, 0.4f);
    // how he knows each fate (w1 G#12: Yara and Nika left with a single notification), agreeing with the ending (w2 H#1–3,
    // Endings.WhatBecameAgreesWithTheRoute)
    // without Yara (he stayed home in ch5) Nika's frame takes the whole row
    panel({ .rect = ch7.yaraMet() ? Rect { 0.5f, 0.08f, 0.5f, 0.5f } : Rect { 0, 0.08f, 1, 0.5f }, .bg = nikaFrame(ch7, how), .focus = { 0.5f, ch7.yaraMet() ? 0.3f : 0.45f }, .zoom = ch7.yaraMet() ? 1.15f : 1.f });   // the half frame a bit closer and lower: the tall English box lay on the phone top (w33 e p91)
    co_await narrate(nikaFate(L, ch7, how), ch7.yaraMet() ? Point { 0.48f, 0.12f } : Point { 0.74f, 0.12f }, ch7.yaraMet() ? 0.86f : 0.43f);   // in the whole-row frame a column in its corner, not a strip across the page (w23 e)   // wide along the top edge: auto-placed it covered the top of the story on the phone (w16 e)
    const auto yara = yaraFate(L, ch7, how);
    if (ch7.yaraMet()) panel({ .rect = { 0, 0.08f, 0.5f, 0.5f }, .bg = montage(img::endings::wb_yara), .focus = { 0.66f, 0.42f } });   // her face, the box off it
    if (yara.more.empty()) {
        if (!yara.caption.empty()) co_await narrate(yara.caption);
    } else {
        co_await narrate(yara.caption, Point { 0.683f, 0.117f }, 0.42f);
        co_await narrate(yara.more, Point { 0.5f, 0.883f }, 0.9f);
    }
    // Irina, Barsuk and Varya get a frame of their own and say their line themselves: the fates were all captions
    // (w1 G#12, w3 G#13)
    panel({ .rect = { 0, 0.58f, 1, 0.42f }, .bg = montage(img::endings::wb_irina), .focus = { 0.5f, 0.4f } });
    if (ch7.irinaQuit) {
        co_await narrate("Ирина ушла с работы. Красит капоты на заказ.", Point { 0.883f, 0.283f }, 0.2f);   // a column top right past her bun: in the top left it kept her chain off her face, its tail stopped half the frame short of her (w27 e p90)
        co_await irinaTellsYara(yara, "в этот раз стало лучше");
    } else {
        co_await narrate("Ирина не ушла. Кружок по субботам.", Point { 0.883f, 0.25f }, 0.2f);   // a column top right past her bun: in the top left it kept her chain off her face, its tail stopped half the frame short of her (w27 e p90)
        co_await irinaTellsYara(yara, "ну в целом норм");
    }

    page();
    panel({ .rect = { 0, 0, 1, 0.34f }, .bg = montage(img::endings::wb_barsuk), .focus = { 0.5f, 0.45f } });
    // the pizza box is between them on the sofa, nobody holds it (w1 G#13)
    switch (ch7.barsuk) {
        case finale_act::friday::Barsuk::SPOKE_TO_HER:
            // top right, past her face: the bottom right sat on Varya's frame under it
            co_await narrate("Пятницы вернулись. Вторая гарнитура снова в деле.", Point { 0.86f, 0.3f }, 0.26f);
            co_await barsuk(Say { .text = "ну, во что рубимся?", .at = Point { 0.12f, 0.2f }, .tailAt = Point { 0.3f, 0.17f } });
            break;
        case finale_act::friday::Barsuk::FAREWELL:
            // the move: the fear of losing his own (the ALONE boss) did not come true. He learned of it by messenger the day
            // after the party, and the Fridays stayed (06_finale/02_saturday/Saturday.cpp: «а пятница?» — «по видео. в восемь.»)
            co_await narrate("Барсук звонит по пятницам, по видео. На майские они с Варей и Ириной приехали в Москву.", Point { 0.86f, 0.3f }, 0.26f);
            co_await barsuk(Say { .text = "в восемь. по видео.", .at = Point { 0.12f, 0.2f }, .width = 0.2f, .tailAt = Point { 0.3f, 0.17f } });
            break;
        case finale_act::friday::Barsuk::WORRIED:
        case finale_act::friday::Barsuk::NOT_THERE:
            co_await narrate("У Барсука пятничные вечера — раз в месяц. Всё равно лучше, чем ноль.", Point { 0.86f, 0.3f }, 0.26f);   // top right, past her face
            break;
    }
    panel({ .rect = { 0.5f, 0.34f, 0.5f, 0.36f }, .bg = montage(img::endings::wb_varya), .focus = { 0.6f, 0.45f } });
    co_await varyaFate(how);
    panel({ .rect = { 0, 0.34f, 0.5f, 0.36f }, .bg = montage(img::endings::wb_chats), .focus = { 0.5f, 0.45f } });
    if (const auto nitro = nitroFate(L)) {
        co_await narrate(chatsFate(ch7, how), Point { 0.5f, 0.2f }, 0.94f);
        co_await narrate(*nitro, Point { 0.5f, 0.88f }, 0.94f);
    } else {
        co_await narrate(chatsFate(ch7, how), Point { 0.5f, 0.5f }, 0.8f);   // inside its half-width frame: at 0.9 of the old full frame it was a strip (w17 e)
    }
    // Mei (w1 G#11: she was missing here): her window seat with nobody at it, as nobody was behind the account
    // manga order in the row: Mei on the right is read first, the cat on the left closes the page. With Yuki (Kuni is
    // there to keep her voice message) Mei has the row and the cat closes the next page, under Yuki
    // her seat by day: every fate frame is a montage() of its own moment (ArtContinuity.LightChangesOnlyAfterTextThatSaysSo)
    const bool yuki = !how.kuniGone;
    panel({ .rect = yuki ? kn::Rect { 0, 0.7f, 1, 0.3f } : kn::Rect { 0.4f, 0.7f, 0.6f, 0.3f }, .bg = montage(img::endings::wb_mei), .focus = { 0.4f, 0.5f } });
    co_await narrate(match(ch7.mei,
                           [](beforeparty::mei::MeiPlay) { return AString("Аккаунт mei.designs.sg пропал вместе с «платформой». Ателье, похоже, не было никогда."); },
                           [](beforeparty::mei::MeiBlock) { return AString("Мэй ещё месяц писала с новых аккаунтов. Потом перестала. Ателье, похоже, не было никогда."); },
                           [](beforeparty::mei::MeiInvest) { return AString("Аккаунт mei.designs.sg пропал вместе с деньгами. Ателье, похоже, не было никогда."); },
                           [](beforeparty::mei::MeiNotOffered) { return AString("mei.designs.sg больше не пишет. Был ли там кто-то — уже не узнать."); }),
                     Point { 0.78f, 0.5f }, yuki ? 0.36f : 0.6f);   // a third of the page wide: auto-placed it broke «платфор-мой» and ran off the frame in English (layout pass 1)
    // the owner's fate frame (author 2026-12-11: «отдельную панель с ебалом папика»): a page of its own between the
    // others' fates and the Yuki page — Yuki's frame and the cat under it are tuned and stay where they are. The Friday
    // balcony where the farewell was: his face, and under it the phone his people stay in touch by (montage: a fate
    // frame is a moment of its own, ArtContinuity.EpiloguesDrawNewFrames). The caption top left over the dark window,
    // past the bokeh crowd and his face; the phone crop reads into Yuki's last voice message on the next page
    if (const auto papikLine = papikFate(ch7, how)) {
        page();
        panel({ .rect = { 0, 0, 1, 0.6f }, .bg = montage(img::friday::balcony_papik_irl), .focus = { 0.5f, 0.32f }, .zoom = 1.35f });
        co_await narrate(*papikLine, Point { 0.17f, 0.28f }, 0.3f);   // a column in the top left, inside the frame: centred at 0.15 its twelve lines climbed out of the page (layout pass 1)
        panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = montage(img::friday::balcony_papik_irl), .focus = { 0.62f, 0.8f }, .zoom = 2.f, .silent = true });
    }
    if (yuki) {
        // Yuki (docs/characters/yuki), the sister from Kuni's chats (Chats.cpp): only where Kuni lives to keep it
        page();
        panel({ .rect = { 0, 0, 1, 0.6f }, .bg = montage(img::endings::wb_yuki), .focus = { 0.5f, 0.45f } });
        co_await narrate("Юки. Через два месяца владелец забросил проект. Последнее голосовое — 0:07. Куня его не удаляет.", Point { 0.22f, 0.15f }, 0.36f);
    }
    // full width under Yuki: close on the sleeping cat and the hand, not the whole picture again that ended the wake-up page
    // a few pages before (full-w8-G p51)
    panel({ .rect = yuki ? kn::Rect { 0, 0.6f, 1, 0.4f } : kn::Rect { 0, 0.7f, 0.4f, 0.3f }, .bg = catFrame(how),
            .focus = yuki ? Point { 0.5f, 0.45f } : Point { 0.45f, 0.6f }, .zoom = yuki ? 1.7f : 1.f });
    // 🪂 Ника: the cat and the system unit moved with him (wave s: «кот уехал, а спит на старом системнике?»)
    const AString cat = std::holds_alternative<ep::WithNika>(how.beside) ? "Кот спит на системнике — уже в Москве. Там тоже тепло." : "Кот спит на системнике. Там тепло.";
    if (yuki) co_await narrate(cat, Point { 0.15f, 0.16f }, 0.24f);   // wider, high over the hand: the English column lay on the fingers stroking him (w16 e)   // a column top left over his head: top right a narrow one lies on the hand (w17 e)
    else co_await narrate(cat);
}

}   // namespace story

KN_SANDBOX(ep_wake) {
    co_await story::epWake(story::Ledger {});
    co_await story::epWhatBecame(story::Ledger {}, story::beforeparty::invitation::Result {});
}

/// He stayed home in ch5: no Yara, Nika's frame takes the row (story/tests/story/AirbrushTest.cpp).
KN_SANDBOX(ep_what_became_home) {
    co_await story::epWhatBecame(story::Ledger {},
                                 story::beforeparty::invitation::Result { .yara = story::beforeparty::yara_garage::YaraNeverMet {} });
}

/// Sunday morning with Yara's gym behind him («полгода»): her 10:04 «ты вчера так и не пришёл» after the wake.
KN_SANDBOX(ep_wake_gym) {
    story::Ledger L;
    L.moments.add(story::Moment::PAPIK_BEAT_LAZINESS_AND_WENT_TO_AIRBRUSH);
    L.moments.add(story::Moment::PAPIK_BEAT_AWKWARDNESS_AND_TALKED_TO_YARA);
    L.moments.add(story::Moment::PAPIK_SAID_YES_TO_YARAS_GYM);
    L.moments.add(story::Moment::PAPIK_BOUGHT_HALF_YEAR_GYM_MEMBERSHIP);
    co_await story::epWake(L);
}
