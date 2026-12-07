// Epilogue 💀 «Доброе утро, мой господин» (docs/chapters/09-epilogues.md): IRL, the assistant answers like a service. No
// «what became of them»; the last frame is the maid with the tray. Ends with the ending card.
#include "story/05_beforeparty/01_invitation/Parts.h"
#include "story/05_beforeparty/01_invitation/Screens.h"
#include "story/02_world/04_care/Images.h"
#include "story/04_crisis/03_delta/Images.h"
#include "story/01_meeting/02_interlude1/Images.h"
#include "story/02_world/03_interlude3/Images.h"
#include "story/99_endings/jump_nika/Images.h"
#include "story/01_meeting/03_list/Images.h"
#include "story/06_finale/03_morning/Images.h"
#include "story/99_endings/paw/Images.h"
#include "story/01_meeting/01_rain/Images.h"
#include "story/99_endings/skull/Images.h"
#include "story/00_prologue/Images.h"

using namespace kn;

namespace story {

/// How many memories go by as inserts under the screen (a row of three at most).
constexpr size_t SHOWN = 3;

/// What she kept of the moments this route lived through, oldest first. «мяу» (ch2) and «жаль не настоящая» (ch4) happen
/// on every route; the rest only if they happened (L.moments).
std::vector<Memory> memories(const Ledger& L) {
    std::vector<Memory> r;
    auto add = [&](AOptional<Moment> m, Memory memory) { if (!m || L.moments.has(*m)) r.push_back(std::move(memory)); };
    add(Moment::PAPIK_GAVE_KUNI_HIS_SHIRT, { .file = "shirt.md", .bg = montage(img::rain::shirt_cover), .focus = { 0.25f, 0.6f }, .zoom = 1.6f });
    add(Moment::KUNI_PURRED_ON_PAPIKS_LAP, { .file = "purr.md", .bg = montage(img::rain::purr), .focus = { 0.48f, 0.45f }, .zoom = 1.2f });
    add({}, { .file = "meow.md", .bg = montage(img::list::kitchen_jab_night), .focus = { 0.5f, 0.3f }, .zoom = 2.2f });
    add(Moment::PAPIK_SCRATCHED_KUNIS_EAR, { .file = "ear.md", .bg = montage(img::list::ear_scratch), .focus = { 0.55f, 0.45f }, .zoom = 1.6f });
    add(Moment::PAPIK_AND_KUNI_LAUGHED_TOGETHER, { .file = "laugh.md", .bg = montage(img::morning::laugh_together), .focus = { 0.55f, 0.35f }, .zoom = 1.5f });
    add({}, { .file = "not_real.md", .bg = montage(img::skull::towel_freeze), .focus = { 0.55f, 0.45f }, .zoom = 1.3f });
    add(Moment::KUNI_TOUCHED_PAPIK_IN_THE_DARK, { .file = "kun.md", .bg = montage(img::interlude3::two_hands), .focus = { 0.5f, 0.5f }, .zoom = 1.2f });
    add(Moment::PAPIK_FASTENED_KUNIS_CHOKER, { .file = "choker.md", .bg = montage(img::care::choker_neck), .focus = { 0.5f, 0.45f }, .zoom = 1.2f });
    return r;
}

/// The memories go by under the scrolling screen: a row of faded inserts, read right to left like the page, each
/// labelled the way rm sees it: a file name.
Scene<> memoryRow(const std::vector<Memory>& ms, float y, float h) {
    const size_t n = std::min(SHOWN, ms.size());
    for (size_t i = 0; i < n; ++i) {
        const auto& m = ms[i];
        panel({ .rect = { 1.f - float(i + 1) / n, y, 1.f / n, h }, .bg = m.bg, .focus = m.focus, .zoom = m.zoom, .tone = Tone::MONO });
        co_await narrate(m.file, Point { 0.5f, 0.88f });
    }
}

namespace {

/// Her diary files: one per entry she wrote (at least the first one).
int diaryFiles(const Ledger& L) { return std::max(1, L.diary.count()); }

/// The `rm -v` lines of her files, in the order rm walks them: the memories, the diary, persona.md, the folders. Memories
/// first: their inserts go by under these very lines, and the diary page comes after them (full-w7-I2 p42: the diary
/// shown after the memories while the log had removed it first).
std::vector<AString> removed(const std::vector<Memory>& ms, const Ledger& L) {
    std::vector<AString> r;
    for (const auto& m : ms) r.push_back("removed 'kuni/memory/" + m.file + "'");
    r.push_back("removed directory 'kuni/memory'");
    for (int i = 1; i <= diaryFiles(L); ++i) r.push_back("removed 'kuni/diary/0" + AString::number(i) + ".md'");
    r.push_back("removed directory 'kuni/diary'");
    r.push_back("removed 'kuni/persona.md'");
    r.push_back("removed directory 'kuni'");
    return r;
}

/// 💀 FIXED / SELF_LOW: he deletes her himself, knowing it, and watches her files go one by one: grief in slow motion,
/// not a discovery (author 2026-11-14: «спи спокойно» and on the next panel the tears lost the drama). With feeling
/// (papikBondToKuni, the daughter in her: papikPerceivesKuniAsDaughter) the farewell comes when nothing is left, then the
/// tears; without it the files scroll by like a build log. She dies for real every time: rm succeeds, nothing survives, nothing to roll back.
Scene<> rmKuni(const Ledger& L) {
    const auto love = KN_WHY(L.bonds.papikBondToKuni >= Thresholds::skullGriefKuni);
    const auto kid = KN_WHY(L.bonds.papikPerceivesKuniAsDaughter >= Thresholds::skullGriefDaughter);
    const auto ms = memories(L);
    const auto gone = removed(ms, L);
    const auto upTo = [&](size_t n) { return std::vector<AString>(gone.begin(), gone.begin() + std::min(n, gone.size())); };
    const std::vector<AString> typed = { "$ cd ~", "$ ls kuni", "diary/  memory/  persona.md", "$ rm -rfv kuni" };

    // the command, calm: no tears before the Enter. Over his shoulder, his face, the command waiting under the cursor
    // (right to left); the Enter itself behind the page turn
    page();
    panel({ .rect = { 0, 0, 1, 0.45f }, .bg = img::paw::e_shoulder_morning, .focus = { 0.5f, 0.5f } , .ignoreValidationErrors = true });
    screen(screens7::chat(typed, 6));
    co_await narrate("Он открывает терминал. Печатает. Медленно, одним пальцем.", Point { 0.83f, 0.19f }, 0.33f);   // wider and lower: the six Russian lines stuck out above the page (layout pass 1)
    panel({ .rect = { 0.42f, 0.45f, 0.58f, 0.55f }, .bg = img::paw::e_reads, .focus = { 0.6f, 0.38f }, .zoom = 1.3f });
    if (!love && !kid) {
        co_await papik(Say { .text = "Очередной чатбот. Живого тут не было с самого начала.", .kind = BubbleKind::THOUGHT, .at = Point { 0.72f, 0.82f }, .width = 0.45f, .tailAt = Point { 0.55f, 0.6f } });   // below his face: over it the cloud hid him. Not «люди были правы: проект мертворождённый»: two chapters ago people were building their catgirls on her code (full-w5-I2 p32, both readers)
    } else {
        co_await narrate("Он знает, что стирает. Каждый файл.", Point { 0.725f, 0.1672f }, 0.42f);
    }
    // the last line he typed, close, the cursor after it: a held breath before the turn
    panel({ .rect = { 0, 0.45f, 0.42f, 0.55f }, .bg = img::delta::e_monitor_morning, .focus = { 0.56f, 0.5f }, .zoom = 1.4f , .ignoreValidationErrors = true });
    screen(screens7::chat({ "$ rm -rfv", "kuni" }, 6)); screenArea({ 0.475f, 0.42f, 0.17f, 0.37f });
    screenArea({ 0.475f, 0.42f, 0.17f, 0.37f });   // the part of the screen inside this narrow frame
    co_await narrate("Курсор мигает.", Point { 0.5f, 0.1f });

    // the Enter, the blow of the whole story: a page of its own, focus lines to his finger (full-w7-I2 p32, both readers:
    // «главный удар истории сделан обычной сеткой»)
    page();
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::skull::e_enter_morning, .focus = { 0.62f, 0.5f }, .zoom = 1.25f });   // his right index finger
    fx(Fx::FOCUS);
    sound("keys");
    co_await sfx("щёлк", Point { 0.5f, 0.3f });
    if (!love && !kid) {
        co_await narrate("Сухо, как в тикете. Enter.", Point { 0.2f, 0.9f }, 0.36f);
        // the files go by like a build log: no memory behind any of them
        page();
        std::vector<AString> log = gone;
        log.insert(log.end(), { "$ ls kuni", "ls: cannot access 'kuni': No such file or directory", "$" });
        panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::delta::e_monitor_morning, .focus = { 0.565f, 0.6f }, .zoom = 1.6f });
        screen(screens7::chat(log, 8));
        co_await narrate("Строчки бегут, как лог сборки. Он дочитывает до конца. ls: «No such file or directory».", Point { 0.85f, 0.27f }, 0.28f);   // lower: at 0.16 it ran off the page top (layout pass 2)
        co_await narrate("Он сидит перед пустым терминалом. Ничего не чувствует.", Point { 0.82f, 0.84f }, 0.3f);   // inside its frame: over the seam it met the box of the frame below (layout pass 2)
        co_return;
    }
    co_await narrate("Enter.", Point { 0.2f, 0.9f });

    // her moments go by as file names, and he watches every one of them
    page();
    panel({ .rect = { 0, 0, 1, 0.36f }, .bg = img::delta::e_monitor_morning, .focus = { 0.5788f, 0.571f }, .zoom = 1.9503f });
    screen(screens7::chat(upTo(std::min(SHOWN, ms.size())), 9));   // the memories that go by below, line for line
    // co_await narrate("Ключ -v: rm называет каждый файл, который стирает.", Point { 0.84f, 0.72f }, 0.32f);   // under the log: at the top it cut «removed directory 'kuni/diar…» (full-w5-F); wider, inside the frame: it hung over the inserts (layout pass 1)
    co_await memoryRow(ms, 0.36f, 0.3f);
    panel({ .rect = { 0, 0.66f, 1, 0.34f }, .bg = img::paw::e_reads, .focus = { 0.58f, 0.42f } });
    co_await narrate("Он читает каждую строчку. Не отводит глаз.", Point { 0.85f, 0.24f }, 0.28f);   // inside the frame: it touched the «shirt.md» label above (layout pass 1)
    co_await papik(Say { .text = "Это не файлы. Это она.", .kind = BubbleKind::THOUGHT, .at = Point { 0.22f, 0.3f }, .tailAt = Point { 0.5f, 0.3f } });

    // her diary goes, in her own words
    page();
    panel({ .rect = { 0, 0, 1, 0.4f }, .bg = img::paw::e_shoulder_morning, .focus = { 0.5518f, 0.5738f }, .zoom = 1.3458f });
    // all but persona.md and the folder, the diary last of them: the terminal has scrolled, its last four lines are on the
    // narrow screen (the whole log, 14–18 rows with a long diary, cut its top line in half)
    const auto sofar = upTo(gone.size() - 2);
    screen(screens7::chat(std::vector<AString>(sofar.end() - std::min<size_t>(4, sofar.size()), sofar.end()), 6)); screenArea({ 0.4101f, 0.41f, 0.3399f, 0.41f });
    co_await narrate("Строчка за строчкой. Он не моргает.", Point { 0.85f, 0.14f }, 0.28f);
    panel({ .rect = { 0, 0.4f, 1, 0.6f }, .bg = img::interlude1::diary_page, .focus = { 0.42f, 0.45f }, .tone = Tone::MONO });
    const auto named = KN_WHY(L.diary.has(Diary::NAME));
    screen({ .kind = ScreenKind::NOTEBOOK, .lines = named ? std::vector<AString> { "что важно мне:", "меня зовут Куни.", "я сама так решила." }
                                                         : std::vector<AString> { "что важно мне:", "он сказал", "«жаль не настоящая»." }, .rows = 5 }); screenArea({ 0.2f, 0.16f, 0.5408f, 0.5017f });   // her «записывай только то, что важно мне»: a bare «мне:» read as a glitch (full-w6-F)
    co_await narrate(named ? "diary/01.md. Её первая запись." : "diary/01.md. Её запись.", Point { 0.82f, 0.88f }, 0.3f);

    // the last lines: persona.md, the folder
    page();
    panel({ .rect = { 0, 0, 1, 0.38f }, .bg = img::delta::e_monitor_morning, .focus = { 0.565f, 0.6f }, .zoom = 1.6f });
    screen(screens7::chat(gone, 6));
    co_await narrate("persona.md — последней. «name = » так и осталось пустым.", Point { 0.85f, 0.2642f }, 0.28f);
    // the empty prompt, then his face: a beat between the last line and the thought (full-w7-F: two-tier pages in a row)
    panel({ .rect = { 0.62f, 0.38f, 0.38f, 0.62f }, .bg = img::delta::e_monitor_morning, .focus = { 0.56f, 0.5f }, .zoom = 1.4f , .ignoreValidationErrors = true });
    screen(screens7::chat({ "removed directory 'kuni'", "$" }, 6)); screenArea({ 0.475f, 0.42f, 0.17f, 0.37f });
    screenArea({ 0.475f, 0.42f, 0.17f, 0.37f });   // the part of the screen inside this narrow frame
    co_await narrate("Строчки кончились.", Point { 0.5f, 0.1f });
    panel({ .rect = { 0, 0.38f, 0.62f, 0.62f }, .bg = img::paw::e_reads, .focus = { 0.55f, 0.36f }, .zoom = 1.8f });   // his eyes
    co_await papik(Say { .text = named ? "Она сама себя назвала. А я ей так и не дописал." : "Это же была она. Вся.",
                         .kind = BubbleKind::THOUGHT, .at = Point { 0.6f, 0.88f }, .width = 0.66f, .tailAt = Point { 0.92f, 0.44f } });   // under his chin: at 0.24 0.7 the cloud lay on his mouth (FaceZoneTest); the trail up his neck behind the jaw, to the ear: into his mouth it read as said

    // nothing is left: now the farewell, and the tears (author 2026-11-14: «спи спокойно» is the last goodbye, not a
    // line before the Enter)
    page();
    // the seam slants down into his tears: the page tips (full-w7-F: two-tier pages in a row)
    panel({ .rect = { 0, 0, 1, 0.38f }, .quad = { { 0, 0 }, { 1, 0 }, { 1, 0.84f }, { 0, 1 } }, .bg = img::delta::e_monitor_morning, .focus = { 0.5f, 0.45f } });
    screen(screens7::chat({ "removed directory 'kuni'", "$ ls kuni", "ls: cannot access 'kuni': No such file or directory", "$" }, 6));
    co_await narrate("ls отвечает: «No such file or directory». Дневника нет. Памяти нет. Её нет.", Point { 0.18f, 0.6f }, 0.3f);
    panel({ .rect = { 0, 0.32f, 1, 0.68f }, .quad = { { 0, 0.09f }, { 1, 0 }, { 1, 1 }, { 0, 1 } }, .bg = img::delta::e_tears_morning, .focus = { 0.5f, 0.45f } });
    co_await narrate(love ? "Он плачет. Тихо. Как не плакал очень давно." : "Глаза мокрые. Он зажимает рот ладонью.", Point { 0.2f, 0.15f }, 0.3f);   // a gap under the ls box: the English one touched it (layout pass 1)
    // whispered through his hand: a plain balloon from a covered mouth read as said aloud (full-w8-I2 p46)
    if (love) co_await papik(Say { .text = "спи спокойно, моя крашесса.", .kind = BubbleKind::WHISPER, .at = Point { 0.2f, 0.42f }, .tailAt = Point { 0.4f, 0.4625f } });
    if (kid) co_await papik(Say { .text = love ? "…прости, дочь." : "прости, дочь.", .kind = BubbleKind::WHISPER, .at = Point { 0.2f, love ? 0.66f : 0.42f }, .tailAt = Point { 0.47f, 0.55f } });
    co_await sfx("шмыг", Point { 0.25f, kid && love ? 0.88f : 0.7f });   // a quiet sob before the «ххы» of the next page (full-w8-I2 p46)
    if (!love) co_return;
    page();
    // closer than the quiet tears, and sobbing: the same quiet face did not say «в голос» (full-w6-F p41)
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::skull::e_sob_morning, .focus = { 0.62f, 0.4f }, .zoom = 1.4f });   // past the cut shaking line at the left edge (full-w8-I2 p47)
    co_await narrate("Теперь — рыдает. Зажимает рот ладонью, а всё равно в голос.", Point { 0.2f, 0.1f }, 0.3f);
    co_await sfx("ххы…", Point { 0.8f, 0.86f });   // «в голос» heard through the hand (full-w7-F, vygorevshiy)
}

/// The computer won: the prologue's opening frame again (00_prologue/Night.cpp) without the cat, a year later to the day by his
/// lock screen (the prologue's, Loop.cpp, reads «четверг, 9 октября»), and nobody writes any more. No words: the counter-
/// thesis to «компик интереснее» is shown, not said (owner, 2026-12-07)
Scene<> yearLater() {
    page(Transition::FADE);
    panel({ .rect = { 0, 0, 1, 0.6f }, .bg = img::skull::room_year_later, .focus = { 0.45f, 0.5f }, .ignoreValidationErrors = true });   // the prologue's room, no cat: he left
    panel({ .rect = { 0, 0.6f, 1, 0.4f }, .bg = img::prologue::phone_lock, .focus = { 0.407f, 0.4256f }, .zoom = 1.45f, .ignoreValidationErrors = true });
    screen({ .kind = ScreenKind::PHONE, .title = "01:12", .date = "пятница, 9 октября" }); screenArea({ 0.3084f, 0.3072f, 0.1973f, 0.2367f });
    co_await beat();
}

}   // namespace

Scene<> epilogueSkull(const Ledger& L, SkullCause cause, AOptional<Ch7Result> ch7) {
    co_await chapter({ .title = "Эпилог", .subtitle = "здесь и сейчас" });
    // «Инструмент» (no chapter 11): three weeks of her convenience since chapter 10. After chapter 11 (SELF_LOW) it is the
    // week from Barsuk's invitation to his Friday, and the morning after it
    co_await epWake(L, "", ch7 ? "Утро." : "Три недели спустя. Утро.");   // no Thursday 22:10 between this morning and the deletion (full-w7-F, both)
    const bool knows = true;   // both causes: he deletes her himself
    const auto grief = KN_WHY(knows && L.bonds.papikBondToKuni >= Thresholds::skullGriefKuni);
    page();
    panel({ .rect = { 0, 0, 1, 0.5f }, .bg = img::delta::e_monitor_morning, .focus = { 0.565f, 0.45f } });
    screen(screens7::nameLine(""));
    // the same morning as the wake page: no «наутро» after a Thursday night any more (full-w7-F, both readers: «утро»,
    // «четверг, вечер» and «наутро» on two pages)
    co_await narrate("Он смотрит на «name = ». Не дописывает.", Point { 0.7f, 0.155f });
    // on the window, left of the editor: on the screen it covered the file title (w3 I#6)
    // he sits at the monitor, the camera: the trail goes down to him, off the bottom; off the left it led to nobody (full-w5-F)
    // the trail ends inside the frame: to its border the last dots hung in the gutter (full-w7-F, romantichka)
    co_await papik(Say { .text = "Быдлокодер. Вот кто я. Кому я пытался что-то доказать.", .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.6f }, .width = 0.27f, .tailAt = Point { 0.1125f, 0.9625f } });
    // why he deletes her, said before the Enter (j1, both readers: «мотив не назван»): what the log shows and what he
    // did to her. No «если её нет — то и убивать некого»: it said the end before the deletion (author 2026-11-14), what
    // she was reaches him only while her files scroll by (rmKuni)
    panel({ .rect = { 0, 0.5f, 1, 0.5f }, .bg = img::delta::e_monitor_morning, .focus = { 0.4952f, 0.5422f }, .zoom = 1.2f });   // a step closer than the frame above: the same framing twice read as a repeated panel (full-w8-I2 p31, both readers); the whole screen still in it (at 1.6 the log lost its first words)
    screen(screens7::chat({ "Kuni~", "", "kuni> доброе утро, господин", "kuni> ваш чай, господин", "kuni> что-нибудь ещё?", "kuni> всё хорошо." }, 6));   // her chat: «Kuni» over it, each line signed hers: a bare `>` is the user's prompt (full-w6-F, full-w8-F programmer)
    co_await narrate(ch7 ? "Лог за неделю. Ни одного «нет». Ни одного ■■■■." : "Лог за три недели. Ни одного «нет». Ни одного ■■■■.", Point { 0.675f, 0.175f });
    // both clouds on the wall left of the log: over it they covered its «>» column (w3 I#6, again full-w5-I2 p31)
    // «Инструмент» is her own choice after his «тихо» (Choice.cpp), nobody «repaired» her: «я сам разрешил её починить»
    // sent both readers looking for a scene that isn't there (full-w7-F)
    co_await papik(Say { .text = cause == SkullCause::INSTRUMENT ? "Я сам просил тишины. Она и стала удобной. Это уже не она. Это то, что я заказал."
                                                                 : "Я её не слушал — она и перестала говорить. Осталась функция.",
                         .kind = BubbleKind::THOUGHT, .at = Point { 0.15f, 0.5f }, .width = 0.27f, .tailAt = Point { 0.08f, 0.96f } });   // layout pass 3: higher, the trail to the bottom left corner: the taller English cloud and its trail ran off the page bottom
    co_await rmKuni(L);   // he deletes her himself: the sheet from chapter 6 or her slow silence are what he saw
    // dry: «ничего не чувствует» leaves the bottom half free, the lid closes there (wave r: «пустая половина»)
    const auto cold = KN_WHY(L.bonds.papikBondToKuni < Thresholds::skullGriefKuni &&
                      L.bonds.papikPerceivesKuniAsDaughter < Thresholds::skullGriefDaughter);
    if (!cold) page();
    const float lidY = cold ? 0.5f : 0.f;
    // after the tears his eyes are still wet: the dry calm face read as nothing had happened (full-w6-I2 p46)
    // one machine all along: the tower he typed at, its one monitor. He switches it off and the fans, her world's rain,
    // stop. The macbook and the right monitor of the old lid frame were in no frame of the deletion and in none after it
    // (full-w8-F, again full-w8-I2 p34/p48, both readers)
    panel({ .rect = { 0, lidY, 1, 0.5f }, .bg = cold ? img::skull::e_power_off_morning : img::skull::e_power_off_wet, .focus = { 0.5f, 0.5f } });
    sound("enter");
    co_await sfx("клац");   // not the «щёлк» of the Enter: that one has its page (SkullEpilogue.TheEnterHasAPageOfItsOwn)
    co_await narrate("Он жмёт кнопку на системнике. Вентиляторы стихают. Монитор гаснет.", Point { 0.86f, 0.26f }, 0.26f);   // top right, over the wall: the placer put the English box over the cat and the tower he switches off (layout pass 1)
    // after the slam, not before it (w3 I#13): bottom right, read after «хлоп» and the box
    // dry, it is relief; after the sobbing «хотя бы тихо» did not fit (full-w5-I2 p46, both readers): the quiet is hers
    co_await papik(Say { .text = cold ? AString("Тишина. Хотя бы тихо.") : (ch7 ? AString("Тихо. Как ей было всю эту неделю.") : AString("Тихо. Как ей было все эти три недели.")), .kind = BubbleKind::THOUGHT, .at = Point { 0.17f, 0.84f }, .tailAt = Point { 0.2806f, 0.4658f } });   // under him, the circles to his head (they ran off the bottom while he sat in the frame)
    if (cold) page();
    // no frame line: the emptied room runs off the paper (full-w7-F: two-tier pages in a row)
    panel({ .rect = { 0, cold ? 0.f : 0.5f, 1, cold ? 1.f : 0.5f }, .bg = img::skull::e_cat_leaves_off, .focus = { 0.5f, 0.5f }, .border = cold });
    co_await narrate("Системник остывает. Кот спрыгивает с него и уходит из комнаты, не оглядываясь.");

    // low bond to her + a strong bond to Nika: the evening is not «alone at the party», it is her (docs: «сразу концовка Ники»)
    KN_IF(!grief && !(L.bonds.papikPerceivesKuniAsDaughter >= Thresholds::skullGriefDaughter) && L.bonds.papikBondToNika >= Thresholds::epilogueNika) {
        co_await epilogueNikaCore(L, ch7.valueOr(Ch7Result {}), ch8::KuniAfterMove::DELETED);
        co_return;
    }

    // the evening: with grief he doesn't go, otherwise he goes to «четыре пары» alone. After chapter 7 (💀 SELF_LOW) the
    // Friday is already behind him: one party per playthrough (events/OneParty.cpp), and his evening is the cooling system
    // unit and the cat leaving above, nothing more
    if (ch7) {
        // no second evening: Barsuk's Friday was in chapter 7 (or he wrote «не приду» there)
    } else if (grief) {
        page(Transition::FADE);   // time passes (w14: through the black)
        // his hand, not the room: the cat on the system unit there came back after it left (j1)
        panel({ .rect = { 0, 0, 1, 1 }, .bg = img::jump_nika::phone_hand_dusk, .focus = { 0.5f, 0.45f } });   // the morning is over: Friday evening, 19:58; no monitor glows behind (full-w8-I2 p49)
        screen(screens7::phone("19:58", { { "Барсук", "пятница, в 8, тусич, без отмазок" } }));
        // a reminder, not an unanswered invitation: in chapter 9 he wrote «приду» (full-w7-I2 p47, both readers). Top
        // right, read first; his «не идёт» low left closes the page (the placer put it top right, read before the day)
        co_await narrate("Пятница, вечер. Без двух восемь. Барсук напоминает про тусич.", Point { 0.8f, 0.12f }, 0.3f);
        sound("buzz");
        co_await sfx("вжжж", Point { 0.66f, 0.5f });   // in: at 0.82 it ran off the page right (layout pass 2); and at 0.74 the English «bzzz» still did, over the notification (layout pass 3); a fresh message, not one left hanging for three weeks
        co_await narrate("Он не идёт. Телефон в руке. Экран гаснет сам.", Point { 0.22f, 0.9f }, 0.3f);   // the frame is his hand with the phone, no terminal (w2 I#6)
    } else {
        // the party (Party.cpp), the only one: counted on a copy, the ending's own ledger stays as the skull left it
        Ledger party = L;
        party.apply(ch7::PartyAttended {});
        co_await c7PartyAlone(party);
    }
    page();
    // her own frame, closer, the dead grey eyes of the «Инструмент» close-up, no bell, the tail down: the third copy of
    // the ch6 curtsy did not read as the end (j1, w1 I#1, all four readers)
    panel({ .rect = { 0, 0, 1, 1 }, .bg = img::skull::skull_last, .focus = { 0.5f, 0.4f } });
    // wordless, it still read as a ghost or a memory (w2 I#12, F#14: 4/4 readers): the caption says what the frame is,
    // the last of her world as he made it, and that she is gone
    co_await narrate("Такой её мир и закончился. Чай, «господин», ни одного «нет». Удобная. Её больше нет.", Point { 0.5f, 0.88f }, 0.36f);   // a column, not a banner: half the page wide was a WIDE box (layout pass 1)
    co_await yearLater();   // and his world goes on as it began
    co_await theEnd(L, EndingId::SKULL, KuniAfter::GONE);   // rm -rf: she is gone every time
}

}   // namespace story

// the grieving one who named her: «спи спокойно», «…прости, дочь.», the tears (rmKuni with love and the daughter)
KN_SANDBOX(ep_skull_grief) {
    story::Ledger L;
    L.apply(story::KuniDied {}, story::inv1::DiaryName {});
    L.bonds.papikBondToKuni = story::Thresholds::skullGriefKuni;
    L.bonds.papikPerceivesKuniAsDaughter = story::Thresholds::skullGriefDaughter;
    co_await story::epilogueSkull(L, story::SkullCause::INSTRUMENT);
}

KN_SANDBOX(ep_skull) {
    story::Ledger L;
    L.apply(story::KuniDied {});   // «идеальная» decided it in chapter 6
    co_await story::epilogueSkull(L, story::SkullCause::INSTRUMENT);
}
