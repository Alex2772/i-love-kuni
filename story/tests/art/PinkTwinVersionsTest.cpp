// After the cabinet («оставь» / «в следующий раз спроси») the ends of Kuni's hair stay pink for the rest of the story
// (Moment::KUNI_KEPT_PINK_HAIR), so from 04_crisis on every picture of her exists twice: `<id>` with the blue ends for the
// story that reverted them, and `<id>_pink`. ArtContinuity.PinkHairTwinsExistAfterTheCabinet trusts the `- kuni:` tag and
// the chapters from 05_beforeparty on, so it let through what the drawing agents forgot (author 2026-12-19: «в какой-то
// момент Нейронка про это забыла и начала рисовать исключительно синие или исключительно розовые волосы»): a late expression
// of a picture that has its twin (`stairs_ears_up`, `stairs_closed`), the whole day of the Second (04_crisis/02_assistant),
// a twin whose prompt never colours the hair.
//
// This test reads each spec as its picture was drawn from it (docs/art: the prompt with its macros, the refs, the picture it
// edits) and decides from that text, never from pixels:
//  - is Kuni in the frame? The `- kuni:` anchor; a sentence of the prompt that names her (a sentence that takes her out
//    does not count: «remove the cat-eared maid girl», «the study is EMPTY»); an edit of such a picture that does not take
//    her out. Her canon among the refs while the prompt never names her is «под вопросом».
//  - what are the ends? What the prompt says (a negation read first: «nothing pink»), else what the picture it edits says,
//    else the canon reference (blue). A spec that says nothing is «молчит»: the report shows it, the picture decides.
// A picture whose scene exists only where the moment is set (6.6 «Ночь» needs Moment::KUNI_KEPT_PINK_HAIR) was drawn with
// the pink ends at once; it comes as a pair too (author 2026-12-20): the original is its `_pink` twin, marked `- hair: pink`
// because its prompt may be silent about the colour, and the base is made from it (tools/art/pink_tips.py --blue; for
// night_neck, night_scratch and night_push a gemini edit of the hair colour only, the author rejected their recolour),
// seen by a sandbox or a dump without the moment only.
// The pictures in story/tests/debt/pink_twin_debt.txt need no twin: the author exempted them on 2026-12-20 after the
// first report («только 04_crisis/01_crisis/night_* и stairs_* адресуем, всё остальное — либо false positive, либо не
// нужно»); the Second (docs/characters/second: Kuni's face, another girl) is among them by his canon: her ends do not
// follow Kuni's. A picture a scene shows only inside `montage(…)` is a memory of an earlier day and needs no twin.
// Every run writes out/pink_twins.html: a card per problem with both files as they lie in data/img (inside the page as
// base64, never decoded: the page shows them wherever it is opened from), its prompt and why the test judged it so.
#include <gtest/gtest.h>

#include "ArtContinuity.h"
#include "infra/ArtDocs.h"
#include "infra/Debt.h"

#include <AUI/Common/AByteBufferView.h>

#include <array>
#include <cctype>
#include <cstddef>
#include <fstream>
#include <iterator>
#include <map>
#include <regex>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

namespace fs = std::filesystem;
using art_continuity::Art;
using ArtMap = std::map<std::string, Art>;

constexpr std::string_view PINK = "_pink";

/// A rule of a sentence: the regex, and the words it needs (a sentence is lowercase; with none of them in it the regex
/// is not run at all, which makes a run of the test take a second, not ten).
class Rule {
public:
    Rule(std::string_view needs, const char* pattern) : mNeeds(needs), mRegex(pattern, std::regex::icase) {}

    /// True when the regex holds in the (lowercase) sentence.
    bool in(const std::string& sentence) const {
        for (auto rest = mNeeds;; rest = rest.substr(rest.find(' ') + 1)) {
            if (sentence.find(rest.substr(0, rest.find(' '))) != std::string::npos) return std::regex_search(sentence, mRegex);
            if (rest.find(' ') == std::string_view::npos) return false;
        }
    }

private:
    std::string_view mNeeds;   // space-separated; one of them must be in the sentence
    std::regex mRegex;
};

const Rule HER("kuni cat maid", R"(\bkuni\b|catgirl|cat girl|cat-ear|maid girl)");
const Rule TAKEN_OUT("remove nobody no people add", R"(\bremove\b|\bnobody\b|no people|do not add|don't add|never add)");
const Rule EMPTIED("empty alone gone", R"(\b(is|are|was)\s+(now\s+)?(empty|alone|gone)\b)");
// a colour said of the hair, not of a blush, a shirt or the tip of her tail: the colour and a hair word in one breath
const Rule HAIR("hair end tip strand lock tress", R"(\b(hair|ends|strands?|locks?|tresses)\b|\btips\b)");
const Rule PINK_SAID("pink ff7fb0",
                     R"((?:\bpink\b[^,;.]{0,25}\b(?:hair|ends|tips|strands?|locks?)\b|#ff7fb0|)"
                     R"(\b(?:hair|ends|strands?|locks?|tresses)\b[^;.]{0,40}\bpink\b))");
const Rule PINK_DENIED("pink", R"(nothing pink|not pink|no longer pink|instead of pink|never pink)");
const Rule BLUE_SAID("blue",
                     R"((?:\b(?:navy-blue|navy blue|sky-blue|sky blue|blue)\b[^,;.]{0,25}\b(?:hair|ends|tips|strands?)\b|)"
                     R"(\b(?:hair|ends|strands?|locks?|tresses)\b[^;.]{0,40}\b(?:navy-blue|navy blue|sky-blue|sky blue|blue)\b))");
const Rule BLUE_DENIED("blue", R"(not blue|nothing blue|no longer blue|instead of (sky-)?blue)");
const Rule LEFT_ALONE("nobody no people no one alone", R"(\bnobody\b|no people|no one\b|\b(?:man|woman|he)\b[^;.]*\balone\b)");

/// Kuni in the frame, as her spec says.
enum class Kuni { no, doubt, inFrame };

/// The colour of her hair ends, as her spec draws them.
enum class Ends { hidden, pink, blue, silent };

/// A girl who is not Kuni though she looks like her.
enum class NotKuni { none, yuki, second };

struct Verdict {
    Kuni kuni = Kuni::no;
    NotKuni notKuni = NotKuni::none;
    Ends ends = Ends::silent;
    std::string why;   // the words the verdict rests on, for the report
};

/// The sentences of a text, lowercase: a colour or a removal is said of one thing in one sentence.
std::vector<std::string> sentencesOf(const std::string& text) {
    std::vector<std::string> r;
    std::string sentence;
    for (const char c : text) {
        if (c == '.' || c == ';') {
            r.push_back(std::exchange(sentence, {}));
        } else if (c != '\n') {
            sentence += char(std::tolower(static_cast<unsigned char>(c)));
        }
    }
    r.push_back(std::move(sentence));
    std::erase_if(r, [](const std::string& s) { return s.find_first_not_of(" ,\t\r") == std::string::npos; });
    return r;
}

/// A sentence that takes her out of the frame or empties the place: «remove the cat-eared maid girl», «the study is EMPTY».
bool emptied(const std::string& sentence) { return EMPTIED.in(sentence) || (HER.in(sentence) && TAKEN_OUT.in(sentence)); }

/// A sentence after which an edit does not keep her: she is taken out, or the frame is somebody else's («a close-up of the
/// man alone», «Nobody else in the frame»).
bool withoutHer(const std::string& sentence) { return emptied(sentence) || LEFT_ALONE.in(sentence); }

/// What the sentences say of the ends of her hair.
Ends endsSaid(const std::vector<std::string>& sentences) {
    bool blue = false;
    for (const auto& s : sentences) {
        if (!HAIR.in(s)) continue;
        const bool pink = PINK_SAID.in(s) && !PINK_DENIED.in(s);
        if (pink) return Ends::pink;
        blue = blue || (BLUE_SAID.in(s) && !BLUE_DENIED.in(s));
    }
    return blue ? Ends::blue : Ends::silent;
}

bool hasRef(const Art& a, std::string_view dir) {
    return std::ranges::any_of(a.refs, [&](const std::string& r) { return r.starts_with(dir); });
}

/// The verdicts of every picture, each from its own spec and the one it edits.
class Judge {
public:
    explicit Judge(const ArtMap& art) : mArt(art) {}

    Verdict of(const std::string& key) {
        if (const auto it = mDone.find(key); it != mDone.end()) return it->second;
        if (!mArt.contains(key) || !mVisiting.insert(key).second) return {};   // no such picture, or a chain that loops
        Verdict v = judge(mArt.at(key), key);
        mVisiting.erase(key);
        mDone.emplace(key, v);
        return v;
    }

private:
    const ArtMap& mArt;
    std::map<std::string, Verdict> mDone;
    std::set<std::string> mVisiting;

    Verdict judge(const Art& a, const std::string& key) {
        const auto all = sentencesOf(a.prompt);
        const bool names = std::ranges::any_of(all, [](const std::string& s) { return !emptied(s) && HER.in(s); });
        // an edit whose prompt takes somebody out does not inherit her from the picture it edits
        const bool takenOut = std::ranges::any_of(all, withoutHer);
        const Verdict from = a.source.empty() ? Verdict {} : of(a.source);   // the picture it edits
        const bool herCanon = hasRef(a, "docs/characters/kuni/");
        const bool yuki = hasRef(a, "docs/characters/yuki/");   // her sister, hair of her own
        const bool second = !yuki && (hasRef(a, "docs/characters/second/") || (from.notKuni == NotKuni::second && !herCanon && !names));

        Verdict v;
        if (yuki || second) {
            v.notKuni = second ? NotKuni::second : NotKuni::yuki;
            v.why = second ? "Вторая (docs/characters/second): лицо Куни, другая девушка; автор 2026-12-20: её кончики не следуют за Куниными"
                           : "Юки (docs/characters/yuki): её сестра со своими волосами";
        } else if (a.kuni || names) {
            v.kuni = Kuni::inFrame;
            v.why = a.kuni ? "якорь `- kuni:`" : "промпт называет её";
        } else if (!takenOut && (from.kuni == Kuni::inFrame || from.kuni == Kuni::doubt)) {
            v.kuni = from.kuni;
            v.why = (from.kuni == Kuni::inFrame ? "правка кадра с ней" : "правка кадра, где она под вопросом") + std::string(" (") + a.source + ")";
        } else if (herCanon) {
            v.kuni = Kuni::doubt;
            v.why = "в refs приложен её канон, промпт её не называет";
        }

        if (a.hairHidden) {
            v.ends = Ends::hidden;
            v.why += "; `- hair: hidden`";
        } else if (a.hairPink) {
            v.ends = Ends::pink;
            v.why += "; `- hair: pink`: нарисована сразу розовой";
        } else if (const Ends said = endsSaid(all); said != Ends::silent) {
            v.ends = said;
            v.why += said == Ends::pink ? "; промпт красит кончики в розовый" : "; промпт оставляет кончики синими";
        } else if (from.ends == Ends::pink || from.ends == Ends::blue) {
            v.ends = from.ends;
            v.why += from.ends == Ends::pink ? "; промпт молчит: розовые за источником правки" : "; промпт молчит: синие за источником правки";
        } else if (std::ranges::any_of(a.refs, [&](const std::string& r) { return of(r).ends == Ends::pink; })) {
            // a panel drawn from references follows the picture of her it was given
            v.ends = herCanon ? Ends::silent : Ends::pink;
            v.why += herCanon ? "; промпт молчит, refs спорят (розовый кадр и синий канон)" : "; промпт молчит: розовые за кадром из refs";
        } else if (herCanon) {
            v.ends = Ends::blue;
            v.why += "; промпт молчит: синий канон из refs";
        } else {
            v.ends = Ends::silent;
            v.why += key.ends_with(PINK) ? "; промпт молчит: `_pink` есть только в имени" : "; промпт молчит о цвете";
        }
        return v;
    }
};

/// The folder of a picture is after the cabinet: from 04_crisis (the night of the choice) to the endings.
bool afterTheChoice(const std::string& folder) {
    return folder == "99_endings" || folder.starts_with("04_crisis/") || folder.starts_with("05_beforeparty/") || folder.starts_with("06_finale/");
}

fs::path fileOf(const fs::path& root, const std::string& id) { return root / "data" / "img" / (id + ".webp"); }

/// Where a key says `_pink` inside its name, not as the suffix (`m_serious_name_pink_porch`); npos when it does not.
size_t pinkInside(const std::string& key) {
    static const std::regex inside(R"(_pink(?=_))");
    std::smatch m;
    return std::regex_search(key, m, inside) ? size_t(m.position()) : std::string::npos;
}

/// `KN_IMAGE(<name>)` in the Images.h of its folder: without it the engine never shows the picture.
bool declared(const fs::path& root, const std::string& id) {
    const auto header = root / "story" / "src" / "story" / id.substr(0, id.rfind('/')) / "Images.h";
    const auto name = id.substr(id.rfind('/') + 1);
    return fs::is_regular_file(header) &&
           std::ranges::any_of(art_continuity::linesOf(header), [&](const std::string& l) { return l.find("KN_IMAGE(" + name + ")") != std::string::npos; });
}

/// «slug::name» of every picture the scenes name, and of those they name in their own time: not only inside `montage(…)`,
/// a memory of an earlier day.
struct Mentions {
    std::set<std::string> any, now;
};

Mentions mentionsInScenes(const fs::path& root) {
    static const std::regex use(R"(img::(\w+)::(\w+))");
    Mentions r;
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp") continue;
        for (const auto& l : art_continuity::linesOf(e.path())) {
            std::string present = l;   // the line without its montage frames
            for (auto at = l.find("montage("); at != std::string::npos; at = l.find("montage(", at + 1)) {
                size_t end = at + 8;
                for (int depth = 1; end < l.size() && depth > 0; ++end) depth += l[end] == '(' ? 1 : l[end] == ')' ? -1 : 0;
                present.replace(at, end - at, std::string(end - at, ' '));
            }
            for (const auto& [line, set] : { std::pair { &l, &r.any }, { &present, &r.now } }) {
                for (std::sregex_iterator m(line->begin(), line->end(), use), end; m != end; ++m) set->insert((*m)[1].str() + "::" + (*m)[2].str());
            }
        }
    }
    return r;
}

// ---- the report ------------------------------------------------------------------------------

std::string esc(std::string s) {
    for (const auto [from, to] : { std::pair { '&', "&amp;" }, { '<', "&lt;" }, { '>', "&gt;" } }) {
        for (auto at = s.find(from); at != std::string::npos; at = s.find(from, at + 2)) s.replace(at, 1, to);
    }
    return s;
}

/// The first bytes of a UTF-8 text, cut between letters.
std::string head(std::string_view text, size_t max) {
    if (text.size() <= max) return std::string(text);
    auto at = max;
    while ((static_cast<unsigned char>(text[at]) & 0xC0) == 0x80) --at;   // inside a letter of several bytes
    return std::string(text.substr(0, at)) + "…";
}

std::string endsName(Ends ends) {
    switch (ends) {
        case Ends::pink: return "розовые";
        case Ends::blue: return "синие";
        case Ends::hidden: return "скрыты";
        case Ends::silent: return "цвет неясен";
    }
    return {};
}

std::string picture(const fs::path& root, const std::string& id, const std::string& caption) {
    if (!fs::is_regular_file(fileOf(root, id))) {
        return "<figure class=missing><figcaption>" + esc(id) + "</figcaption>нет файла в data/img</figure>";
    }
    // the file itself inside the page: the report shows its pictures wherever it is opened from, sent to
    std::ifstream f(fileOf(root, id), std::ios::binary);
    const std::string bytes { std::istreambuf_iterator<char>(f), std::istreambuf_iterator<char>() };
    const auto src = AByteBufferView(bytes).toBase64String().toStdString();
    return "<figure><img src=\"data:image/webp;base64," + src + "\" alt=\"" + esc(id) + "\"><figcaption>" + esc(caption) + "</figcaption></figure>";
}

/// One picture of the report: its files, why the test judged it so, its prompt and notes.
struct Card {
    std::string id;         // the picture the card is about
    std::string twin;       // shown beside it when its file exists
    std::string failure;    // the line the test fails with
    const Art* art;
    Verdict verdict;
};

std::string card(const fs::path& root, const Card& c) {
    std::string r = "<div class=card><div class=where>" + esc(c.id) + (c.art->source.empty() ? "" : " ← " + esc(c.art->source)) + "</div><div class=shots>";
    r += picture(root, c.id, c.id + " — " + endsName(c.verdict.ends));
    if (!c.twin.empty() && c.twin != c.id && fs::is_regular_file(fileOf(root, c.twin))) r += picture(root, c.twin, c.twin);
    r += "</div><p class=why>" + esc(c.verdict.why) + "</p>";
    if (!c.art->notes.empty()) r += "<p class=notes>" + esc(head(c.art->notes, 700)) + "</p>";
    if (!c.art->prompt.empty()) r += "<details open><summary>промпт</summary><pre>" + esc(c.art->prompt) + "</pre></details>";
    return r + "</div>";
}

struct Section {
    std::string id, title, about;
    bool fails;   // its pictures fail the test; else they wait for the author's eye or canon
};

/// The sections of the report in their order.
const std::array SECTIONS {
    Section { .id = "noTwin", .title = "Нет розовой версии", .about = "Картинка с Куней после «🌙 ночь после ссоры», а `<id>_pink` в docs/art не описана: на истории, где кончики остались розовыми, читатель видит их синими.", .fails = true },
    Section { .id = "twinNotPink", .title = "Розовая описана, но промпт кончики не красит", .about = "Двойник `_pink` есть, а его промпт (и промпт того, что он правит) ни слова не говорит о розовом: скорее всего картинка нарисована синей.", .fails = true },
    Section { .id = "twinMissing", .title = "Розовая описана, файла нет", .about = "Запись `### <id>_pink` есть в docs/art, а data/img/…_pink.webp нет: игра показывает синюю.", .fails = true },
    Section { .id = "twinNotDeclared", .title = "Розовая есть, но не объявлена", .about = "Файл `…_pink.webp` лежит в data/img, а KN_IMAGE(…_pink) в Images.h нет: движок её никогда не подставит.", .fails = true },
    Section { .id = "pinkBase", .title = "База нарисована розовой", .about = "Картинка без суффикса `_pink` по своей спецификации нарисована с розовыми кончиками (так говорит её промпт, то, что она правит, или пометка `- hair: pink` на ней самой): на истории, где кончики вернули, читатель увидит розовые. Нужны две версии: синяя база `<id>` и розовый `<id>_pink`. Если сцена существует только при розовых и кадр нарисован сразу розовым — исходный файл становится `<id>_pink` (пометка `- hair: pink` на нём), а `<id>` перекрашивается на месте (tools/art/pink_tips.py --blue).", .fails = true },
    Section { .id = "pinkOnly", .title = "Розовая без синей", .about = "`<id>_pink.webp` есть, а картинки `<id>` нет: истории с синими кончиками нечего показать.", .fails = true },
    Section { .id = "doubt", .title = "Куня под вопросом", .about = "В refs приложен её канон, а промпт её не называет, и розовой версии нет: если волосы в кадре видны — она нужна, если нет — `- hair: hidden`.", .fails = false },
};

std::string page(const fs::path& root, const std::string& tiles, const std::map<std::string, std::vector<Card>>& sections, const std::string& all) {
    std::string r = "<!doctype html><meta charset=utf-8><title>Розовые кончики после кабинета</title><style>" R"css(
body{background:#17181d;color:#d8dae0;font:15px/1.45 system-ui,sans-serif;margin:20px}h1{font-size:22px;margin:0 0 6px}
h2{font-size:19px;margin:34px 0 4px;border-top:1px solid #333;padding-top:14px}.about{color:#9aa;margin:0 0 12px;max-width:1100px}
.tiles{display:flex;flex-wrap:wrap;gap:10px;margin:14px 0}.tile{background:#22242b;border-radius:10px;padding:10px 16px;min-width:150px}
.tile b{display:block;font-size:26px}.tile.bad{outline:2px solid #d64545}.tile.ask{outline:2px solid #d0a030}.tile.ok{outline:2px solid #3a9d5d}
.cards{display:grid;grid-template-columns:repeat(auto-fill,minmax(470px,1fr));gap:12px}.card{background:#22242b;border-radius:10px;padding:12px}
.shots{display:flex;gap:8px;margin-top:8px}.shots figure{margin:0;flex:1;min-width:0}
.shots img{width:100%;height:280px;object-fit:contain;background:#111;border-radius:6px;cursor:zoom-in}figcaption{font-size:12px;color:#9aa;word-break:break-all}
img.big{cursor:zoom-out;position:fixed;inset:0;width:100vw;height:100vh;object-fit:contain;background:#000;z-index:9;margin:0;border-radius:0}
figure.missing{flex:1;display:flex;flex-direction:column;justify-content:center;align-items:center;background:#111;border-radius:6px;color:#d64545;min-height:120px}
.quiet{color:#6f7788;margin:6px 0}.where{color:#c9d2e6;font-size:13px;word-break:break-all}.why{color:#e8c88a;margin:6px 0}.notes{color:#a9b0c0;font-style:italic;margin:4px 0}
pre{white-space:pre-wrap;word-break:break-word;background:#15161a;padding:8px;border-radius:6px;max-height:210px;overflow:auto;font:12px/1.4 ui-monospace,monospace}
summary{cursor:pointer;color:#8891a8;font-size:13px}nav a{color:#8ab4f8;margin-right:14px}table{border-collapse:collapse;font-size:13px}
td,th{padding:3px 10px;border-bottom:1px solid #2c2e36;text-align:left}
)css" "</style><h1>Розовые кончики после кабинета</h1><p>Что спецификация каждой картинки (docs/art: промпт, refs, источник правки) говорит о том, что Куня в кадре и какого цвета у неё кончики — и у каких картинок после «🌙 ночь после ссоры» нет одной из версий. Картинки не декодируются: файлы вшиты в страницу как лежат в data/img, клик по картинке — во весь экран.<br>Красные секции — тест падает. Жёлтые — вопрос автору: без его решения тест не краснеет.</p>"
           "<div class=tiles>" + tiles + "</div><nav>";
    for (const auto& s : SECTIONS) {
        r += "<a href=\"#" + s.id + "\">" + esc(s.title) + " (" + std::to_string(sections.contains(s.id) ? sections.at(s.id).size() : 0) + ")</a>";
    }
    r += "<a href=#all>все картинки</a></nav>";
    for (const auto& s : SECTIONS) {
        r += "<h2 id=" + s.id + ">" + esc(s.title) + "</h2><p class=about>" + esc(s.about) + "</p><div class=cards>";
        if (const auto it = sections.find(s.id); it != sections.end()) {
            for (const auto& c : it->second) r += card(root, c);
        } else {
            r += "<p class=quiet>пусто</p>";
        }
        r += "</div>";
    }
    return r + "<h2 id=all>Все картинки после кабинета</h2><p class=about>Каждая картинка в data/img от 04_crisis до концовок и что тест понял из её спецификации. «цвет неясен» — промпт о цвете молчит.</p>" + all +
           "<script>addEventListener('click',e=>{const i=e.target.closest('img');if(i)i.classList.toggle('big')});"
           "addEventListener('keydown',e=>{if(e.key==='Escape')document.querySelectorAll('img.big').forEach(i=>i.classList.remove('big'))});</script></html>";
}

/// A number tile of the summary.
std::string tile(size_t n, std::string_view label, std::string_view tone) {
    return "<div class=\"tile " + std::string(tone) + "\"><b>" + std::to_string(n) + "</b>" + std::string(label) + "</div>";
}

}   // namespace

TEST(PinkTwin, EveryKuniPictureHasBothVersions) {
    const auto root = art_continuity::repoRoot();
    const ArtMap art = art_continuity::readArt(root);
    const auto& folders = artdocs::folders(root);
    const auto mentions = mentionsInScenes(root);
    Judge judge(art);

    // the pictures after the cabinet by their key: "crisis::stairs_low" -> "04_crisis/01_crisis/stairs_low"; `ids` are the
    // game ones (a base of art/base is never shown), `described` every entry of docs/art
    std::map<std::string, std::string> described, ids;
    for (const auto& [key, a] : art) {
        const auto slug = key.substr(0, key.find("::"));
        const auto folder = folders.find(slug);
        if (folder == folders.end() || !afterTheChoice(folder->second)) continue;   // an alias, or before the cabinet
        described.emplace(key, folder->second + "/" + key.substr(key.find("::") + 2));
    }
    for (const auto& [key, id] : described) {
        if (fs::is_regular_file(fileOf(root, id))) ids.emplace(key, id);
    }
    // a twin a scene picks by hand, `m_serious_name_pink_porch` for `m_serious_name_porch` (06_finale/03_morning/Porch.cpp):
    // the name of its picture with `_pink` inside; the engine's own twin is `<id>_pink`, the suffix
    std::map<std::string, std::pair<std::string, std::string>> handPicked;   // picture key -> (twin key, twin id)
    for (const auto& [key, id] : ids) {
        if (const auto at = pinkInside(key); at != std::string::npos) handPicked[key.substr(0, at) + key.substr(at + PINK.size())] = { key, id };
    }

    std::map<std::string, std::vector<Card>> sections;
    const auto debt = debts::entries("pink_twin_debt.txt");   // the author's exceptions
    const std::set<std::string> exempt(debt.begin(), debt.end());
    size_t ofKuni = 0, pairs = 0, exempted = 0;
    std::string all = "<table><tr><th>картинка<th>Куня<th>кончики<th>розовая версия<th>почему";
    // a card of a section; `failure` is the line the test fails with
    const auto add = [&](std::string_view section, std::string failure, const std::string& key, std::string twin = {}) {
        sections[std::string(section)].push_back({ .id = ids.at(key), .twin = std::move(twin), .failure = std::move(failure), .art = &art.at(key), .verdict = judge.of(key) });
    };
    const auto row = [&](const std::string& key, std::string_view kuni, std::string_view twin) {
        all += "<tr><td>" + ids.at(key) + "<td>" + std::string(kuni) + "<td>" + endsName(judge.of(key).ends) + "<td>" + std::string(twin) + "<td><i>" + esc(judge.of(key).why) + "</i>";
    };

    for (const auto& [key, id] : ids) {
        const auto name = key.substr(key.find("::") + 2);
        const Verdict v = judge.of(key);
        // a twin is judged with its picture, unless the picture is missing
        const bool isTwin = name.ends_with(PINK) || std::ranges::any_of(handPicked, [&](const auto& e) { return e.second.first == key; });
        if (isTwin) {
            const auto base = name.ends_with(PINK) ? key.substr(0, key.size() - PINK.size()) : key.substr(0, pinkInside(key)) + key.substr(pinkInside(key) + PINK.size());
            if (!described.contains(base)) add("pinkOnly", id + ": a `_pink` twin without its picture", key);
            continue;
        }
        const auto twinKey = key + std::string(PINK), twinId = id + std::string(PINK);
        const bool hasTwin = described.contains(twinKey);   // the engine's own twin: `<id>_pink`
        std::pair<std::string, std::string> twinOf;   // the pink twin: its key and its id, empty when there is none
        if (hasTwin) {
            twinOf = { twinKey, twinId };
        } else if (const auto it = handPicked.find(key); it != handPicked.end()) {
            twinOf = it->second;
        }
        const bool paired = !twinOf.first.empty();

        const std::string kuniCell = v.notKuni == NotKuni::second ? "Вторая (решено автором)" : v.kuni == Kuni::inFrame ? "в кадре" : v.kuni == Kuni::doubt ? "под вопросом" : "нет";
        const std::string twinCell = !paired ? "нет" : fs::is_regular_file(fileOf(root, twinOf.second)) ? (hasTwin ? "есть" : "подбирает сцена") : "запись без файла";
        // shown only as a memory of an earlier day: the ends are those of that day
        const bool memory = mentions.any.contains(key) && !mentions.now.contains(key);
        if (v.kuni == Kuni::inFrame && v.ends != Ends::hidden && !memory) ++ofKuni;
        if (v.kuni == Kuni::no || v.ends == Ends::hidden || memory) {
            row(key, memory ? "воспоминание" : kuniCell, twinCell);
        } else if (exempt.contains(id)) {
            // the author looked at the first report: a false positive, or no twin needed
            ++exempted;
            row(key, kuniCell + " → debt", twinCell);
        } else if (v.kuni == Kuni::doubt) {
            if (!paired) add("doubt", id + ": Kuni doubtful, no `_pink` twin", key);
            row(key, kuniCell, twinCell);
        } else if (v.ends == Ends::pink) {
            add("pinkBase", id + ": drawn with the pink ends, no blue picture", key);
            row(key, kuniCell, twinCell);
        } else if (!paired) {
            add("noTwin", id + ": shows Kuni after the cabinet but has no `_pink` twin", key);
            row(key, kuniCell, twinCell);
        } else {
            ++pairs;
            const Verdict tv = judge.of(twinOf.first);
            if (!ids.contains(twinOf.first)) {
                add("twinMissing", twinOf.second + ": described in docs/art but not drawn", twinOf.first, id);
            } else if (tv.ends != Ends::pink) {
                add("twinNotPink", twinOf.second + ": its prompt never colours the ends pink", twinOf.first, id);
            } else if (!declared(root, twinOf.second)) {
                add("twinNotDeclared", twinOf.second + ": drawn but not declared with KN_IMAGE", twinOf.first, id);
            }
            row(key, kuniCell, twinCell);
        }
    }

    std::string tiles = tile(ids.size(), "картинок после кабинета в data/img", "") + tile(ofKuni, "с Куней и видимыми волосами", "") + tile(pairs, "пар синяя + розовая", "ok") +
                      tile(exempted, "исключения автора (pink_twin_debt.txt)", "ask");
    for (const auto& s : SECTIONS) tiles += tile(sections.contains(s.id) ? sections.at(s.id).size() : 0, s.title, s.fails ? "bad" : "ask");
    fs::create_directories(root / "out");
    const auto report = root / "out" / "pink_twins.html";
    if (std::ofstream f(report, std::ios::trunc); f) f << page(root, tiles, sections, all) << std::flush;

    for (const auto& s : SECTIONS) {
        if (!s.fails || !sections.contains(s.id)) continue;
        for (const auto& c : sections.at(s.id)) ADD_FAILURE() << c.failure << " (" << s.id << ", the report: out/pink_twins.html)";
    }
}
