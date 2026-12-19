#include "PageDump.h"

#include <AUI/IO/AFileOutputStream.h>
#include <AUI/Image/png/PngImageLoader.h>
#include <AUI/Json/AJson.h>
#include <AUI/Logging/ALogger.h>

#include <array>
#include <cstring>
#include <map>
#include <algorithm>
#include <memory>
#include <set>

using namespace kn;

namespace {

constexpr auto LOG_TAG = "PageDump";

/// What the page looks like to a reader, one token per panel and per bubble. A page that is the start of another page
/// (the same tokens plus more) is an intermediate state of it.
std::vector<AString> tokensOf(const Page& page) {
    std::vector<AString> t;
    if (page.chapterTitle) {
        t.push_back("chapter:" + *page.chapterTitle + "|" + page.chapterSubtitle + (page.pov == kn::Pov::KUNI ? "|kuni" : ""));
        return t;
    }
    for (const auto& p : page.panels) {
        const auto image = p.depthCard ? p.depthCard->resource : p.bg;
        t.push_back("panel:" + p.origin + "|" + image + "|" + AString::number(p.rect.x) + "," +
                    AString::number(p.rect.y) + "," + AString::number(p.rect.w) + "," + AString::number(p.rect.h));
        // A VN screen shows only the latest line (the earlier ones are history), so each line is a page of its own: were
        // the whole list a token path, every line but the last of a panel would be a "prefix" of the next and be lost.
        const size_t first = p.vn && !p.bubbles.empty() ? p.bubbles.size() - 1 : 0;
        for (size_t i = first; i < p.bubbles.size(); ++i) {
            const auto& b = p.bubbles[i];
            t.push_back("bubble:" + AString::number(int(b.kind)) + "|" + b.speaker + "|" + b.text);
        }
    }
    return t;
}

struct Node {
    std::vector<std::pair<AString, std::unique_ptr<Node>>> children;   // in order of discovery
    AOptional<Page> page;
    AString chapter;
    std::vector<AString> choices;
    size_t firstVisit = 0;   // number of the state that first reached this node

    Node* child(const AString& token) {
        for (auto& [k, v] : children) if (k == token) return v.get();
        children.emplace_back(token, std::make_unique<Node>());
        return children.back().second.get();
    }
};

struct Leaf {
    DumpedPage page;
    size_t firstVisit;
};

/// The final pages in trie order: the order of discovery of the first differing token, so two pages that start alike
/// come one after another, whenever they were shown.
void collectLeaves(Node& n, std::vector<AString>& path, std::vector<Leaf>& out) {
    if (n.children.empty()) {
        if (n.page) out.push_back({ .page = { *n.page, n.chapter, n.choices, path }, .firstVisit = n.firstVisit });
        return;
    }
    for (auto& [token, c] : n.children) {
        path.push_back(token);
        collectLeaves(*c, path, out);
        path.pop_back();
    }
}

/// A line placed into an earlier panel (a narration over the first panel after the second one opened) reorders the tokens,
/// so a state in the middle of a page stops being a prefix of the finished page and survives as a "half-empty page" of its
/// own (reports/reader-review: inv2 pp. 4, 8 had an empty bottom half). A page whose every token is on a bigger page of
/// the same layout start is such a state.
void dropIntermediate(std::vector<DumpedPage>& finals) {
    std::vector<std::set<AString>> sets;
    sets.reserve(finals.size());
    for (const auto& f : finals) sets.emplace_back(f.tokens.begin(), f.tokens.end());
    std::vector<bool> drop(finals.size(), false);
    for (size_t i = 0; i < finals.size(); ++i) {
        if (finals[i].tokens.empty()) continue;
        for (size_t j = 0; j < finals.size() && !drop[i]; ++j) {
            if (i == j || sets[j].size() <= sets[i].size() || finals[j].tokens.front() != finals[i].tokens.front()) continue;
            drop[i] = std::includes(sets[j].begin(), sets[j].end(), sets[i].begin(), sets[i].end());
        }
    }
    std::vector<DumpedPage> kept;
    for (size_t i = 0; i < finals.size(); ++i) if (!drop[i]) kept.push_back(std::move(finals[i]));
    finals = std::move(kept);
}

std::string hashOf(const std::vector<AString>& tokens) {
    uint64_t h = 1469598103934665603ull;   // FNV-1a: the same on every run and platform
    for (const auto& t : tokens) {
        for (unsigned char c : t.toStdString()) {
            h = (h ^ c) * 1099511628211ull;
        }
        h = (h ^ 0xff) * 1099511628211ull;
    }
    static constexpr char HEX[] = "0123456789abcdef";
    std::string s;
    for (int i = 0; i < 6; ++i) s += HEX[(h >> (i * 4)) & 15];
    return s;
}

/// `story/01_meeting/04_dare/Dare.cpp:15` -> `ch2-Dare`
std::string sceneOf(const Page& page) {
    for (const auto& p : page.panels) {
        if (p.origin.empty()) continue;
        std::string file = p.origin.toStdString();
        file = file.substr(0, file.rfind(':'));
        if (auto cut = file.find("story/src/story/"); cut != std::string::npos) file = file.substr(cut + 16);
        if (auto dot = file.rfind('.'); dot != std::string::npos) file = file.substr(0, dot);
        for (auto& c : file) if (c == '/') c = '-';
        return file;
    }
    return page.chapterTitle ? "chapter" : "page";
}

AImage crop(const AImage& image, glm::ivec2 pos, glm::ivec2 size) {
    pos = glm::clamp(pos, glm::ivec2(0), glm::ivec2(image.size()) - 1);
    size = glm::min(size, glm::ivec2(image.size()) - pos);
    AImage result(glm::uvec2(size), APixelFormat::RGBA_BYTE);
    const auto* src = reinterpret_cast<const uint8_t*>(image.buffer().data());
    auto* dst = reinterpret_cast<uint8_t*>(result.modifiableBuffer().data());
    for (int y = 0; y < size.y; ++y) {
        std::memcpy(dst + size_t(y) * size.x * 4, src + (size_t(pos.y + y) * image.width() + pos.x) * 4,
                    size_t(size.x) * 4);
    }
    return result;
}

/// Area average of `src` (w × h, RGBA) over the box [x0, x1) × [y0, y1) of its pixels.
std::array<uint8_t, 4> average(const uint8_t* src, int w, int x0, int x1, int y0, int y1) {
    std::array<int, 4> sum {};
    for (int yy = y0; yy < y1; ++yy) {
        for (int xx = x0; xx < x1; ++xx) {
            for (size_t c = 0; c < sum.size(); ++c) sum[c] += src[(size_t(yy) * w + xx) * 4 + c];
        }
    }
    const int n = (y1 - y0) * (x1 - x0);
    std::array<uint8_t, 4> out {};
    for (size_t c = 0; c < out.size(); ++c) out[c] = uint8_t((sum[c] + n / 2) / n);
    return out;
}

/// Bilinear sample of `src` at the pixel coordinates `p` (centers at .5).
std::array<uint8_t, 4> bilinear(const uint8_t* src, int w, int h, glm::vec2 p) {
    p = glm::clamp(p - 0.5f, glm::vec2(0), glm::vec2(w - 1, h - 1));
    const glm::ivec2 a(glm::floor(p));
    const glm::ivec2 b = glm::min(a + 1, glm::ivec2(w - 1, h - 1));
    const glm::vec2 t = p - glm::vec2(a);
    auto at = [&](int x, int y, size_t c) { return float(src[(size_t(y) * w + x) * 4 + c]); };
    std::array<uint8_t, 4> out {};
    for (size_t c = 0; c < out.size(); ++c) {
        const float top = glm::mix(at(a.x, a.y, c), at(b.x, a.y, c), t.x);
        const float bottom = glm::mix(at(a.x, b.y, c), at(b.x, b.y, c), t.x);
        out[c] = uint8_t(glm::clamp(glm::mix(top, bottom, t.y) + 0.5f, 0.f, 255.f));
    }
    return out;
}

/// The image scaled to `size`: area average down (crisp letters), bilinear up.
AImage resampled(const AImage& image, glm::ivec2 size) {
    const int w = int(image.width());
    const int h = int(image.height());
    AImage result(glm::uvec2(size), APixelFormat::RGBA_BYTE);
    const auto* src = reinterpret_cast<const uint8_t*>(image.buffer().data());
    auto* dst = reinterpret_cast<uint8_t*>(result.modifiableBuffer().data());
    const glm::vec2 scale = glm::vec2(w, h) / glm::vec2(size);
    const bool down = scale.x >= 1.f && scale.y >= 1.f;
    for (int y = 0; y < size.y; ++y) {
        const int y0 = int(float(y) * scale.y);
        const int y1 = glm::clamp(int(glm::ceil(float(y + 1) * scale.y)), y0 + 1, h);
        for (int x = 0; x < size.x; ++x) {
            const int x0 = int(float(x) * scale.x);
            const int x1 = glm::clamp(int(glm::ceil(float(x + 1) * scale.x)), x0 + 1, w);
            const auto px = down ? average(src, w, x0, x1, y0, y1)
                                 : bilinear(src, w, h, (glm::vec2(x, y) + 0.5f) * scale);
            std::memcpy(dst + (size_t(y) * size.x + x) * 4, px.data(), px.size());
        }
    }
    return result;
}

AJson jsonOf(const DumpedPage& f, const std::string& name) {
    AJson::Object o;
    o["file"] = AString(name);
    AJson::Array origins;
    AJson::Array bubbles;
    for (const auto& p : f.page.panels) {
        origins.push_back(p.origin);
        for (const auto& b : p.bubbles) {
            AJson::Object bo;
            bo["panel"] = p.origin;
            bo["speaker"] = b.speaker;
            bo["text"] = b.text;
            bubbles.push_back(std::move(bo));
        }
    }
    o["panels"] = std::move(origins);
    o["bubbles"] = std::move(bubbles);
    if (f.page.chapterTitle) o["chapterCard"] = *f.page.chapterTitle;
    o["chapter"] = f.chapter;
    AJson::Array choices;
    for (const auto& c : f.choices) choices.push_back(c);
    o["choices"] = std::move(choices);
    return o;
}

}   // namespace

AImage kn::toDumpPage(const AImage& page) {
    const glm::ivec2 target(DUMP_PAGE_SIZE);
    const glm::vec2 from(glm::max(glm::ivec2(page.size()), glm::ivec2(1)));
    // a manga page has the target's aspect; a VN screen is the whole window, whatever its aspect: it is fitted in
    const float scale = glm::min(float(target.x) / from.x, float(target.y) / from.y);
    const glm::ivec2 fitted = glm::clamp(glm::ivec2(glm::round(from * scale)), glm::ivec2(1), target);
    if (fitted == target) return resampled(page, target);
    AImage result(glm::uvec2(target), APixelFormat::RGBA_BYTE);
    auto* dst = reinterpret_cast<uint8_t*>(result.modifiableBuffer().data());
    const std::array<uint8_t, 4> desk { 33, 31, 36, 255 };   // kn::draw::DESK, what the game shows around a page
    for (size_t i = 0; i < size_t(target.x) * target.y; ++i) std::memcpy(dst + i * 4, desk.data(), desk.size());
    const auto inner = resampled(page, fitted);
    const auto* src = reinterpret_cast<const uint8_t*>(inner.buffer().data());
    const glm::ivec2 at = (target - fitted) / 2;
    for (int y = 0; y < fitted.y; ++y) {
        std::memcpy(dst + (size_t(at.y + y) * target.x + at.x) * 4, src + size_t(y) * fitted.x * 4, size_t(fitted.x) * 4);
    }
    return result;
}

PageWalk kn::walkPages(const Director::Entry& entry, const AOptional<std::vector<size_t>>& route) {
    PageWalk walk;
    Node root;
    // The page waiting for a gesture (kn::interact) is the same page as the one after it, only the frame of its panel is
    // swapped: a different token, so not a prefix, and the readers saw it twice, half empty (full-w10 ch1 Oracle).
    // Only while the story stays on that page: a gesture that ends its page (page() right after it) leaves the page
    // before it the last look at it, and dropping it lost the page (inv2 Spy: the kettle boils, then the pour).
    Node* beforeGesture = nullptr;
    size_t gesturePage = 0;   // d.pages().size() when the gesture was made
    Node* lastRecorded = nullptr;
    auto record = [&](const Director& d) {
        if (d.page().minigame) return;   // a minigame is not part of the dump
        ++walk.states;
        Node* n = &root;
        for (const auto& t : tokensOf(d.page())) n = n->child(t);
        if (auto* g = std::exchange(beforeGesture, nullptr); g && g != n && g->children.empty() && d.pages().size() == gesturePage) g->page.reset();
        if (!n->page) n->firstVisit = walk.states;
        n->page = d.page();
        lastRecorded = n;
        n->chapter = d.pages().empty() ? AString {} : d.pages().back().chapter;
        n->choices.clear();
        for (const auto& c : d.position().choices) n->choices.push_back(c.text);
    };
    if (route) {
        // one path: the given option indices in order, option 0 after they run out
        Director director;
        try {
            auto r = director.start(entry);
            size_t next = 0;
            for (uint64_t clicks = 0; clicks < 1'000'000;) {
                record(director);
                if (r.wait == Wait::CLICK) {
                    r = director.advance();
                    ++clicks;
                } else if (r.wait == Wait::CHOICE && director.choiceStyle().interact && r.options.size() == 1) {
                    beforeGesture = lastRecorded;
                    gesturePage = director.pages().size();
                    r = director.choose(0);   // a gesture on the panel (kn::interact): made, not part of the route
                    // (a gesture that is one of several options, Option::gesture, is a choice of the route like any)
                } else if (r.wait == Wait::CHOICE && director.choiceStyle().ticTacToe) {
                    // a minigame is not part of the dump, nor of its route: the match is won (option 0) without taking
                    // an index of `--choices`, so the routes of the reader reviews stay what they were before it
                    r = director.choose(size_t(ttt::Outcome::KUNI_WON));
                } else if (r.wait == Wait::CHOICE && director.choiceStyle().clicker) {
                    // the clicker likewise: won, without an index of `--choices` (the walks of the tests take both ends)
                    // (with a sequel, the one who came after him is fought: the dump shows his fight too)
                    r = director.choose(size_t(director.choiceStyle().clicker->sequel ? clicks::Outcome::FIGHT_ON : clicks::Outcome::WON));
                } else if (r.wait == Wait::CHOICE && director.choiceStyle().credits) {
                    r = director.choose(0);   // the credits roll is not a page of the dump nor a choice of its route
                } else if (r.wait == Wait::CHOICE && director.choiceStyle().race) {
                    // the race likewise: driven to a fixed result (first, kart::DUMP_RESULT frames)
                    r = director.choose(kart::encode(kart::DUMP_RESULT));
                } else if (r.wait == Wait::CHOICE) {
                    const size_t i = next < route->size() ? (*route)[next] : 0;
                    AJson::Array options;
                    for (const auto& o : r.options) options.push_back(o);
                    AJson::Array crossed, hints;
                    for (const auto& c : director.crossedOutOptions()) crossed.push_back(c);
                    for (const auto& h : director.choiceStyle().hints) hints.push_back(h);
                    AJson::Object o;
                    o["options"] = std::move(options);
                    o["crossedOut"] = std::move(crossed);   // the roads closed (kn::Option::crossedOut): struck through
                    o["hints"] = std::move(hints);          // kn::Option::hint of each option ("" = none)
                    // the choices taken before this one, minigames and gestures included: the pages of the dump asked
                    // here are the ones whose `choices` are this many (tools/review/dump.sh puts its choice page after them)
                    o["at"] = int(director.position().choices.size());
                    AJson::Array asked;   // the texts on the page the choice is asked on: dump.sh finds that page by them
                    for (const auto& p : director.page().panels) {
                        for (const auto& b : p.bubbles) asked.push_back(b.text);
                    }
                    o["asked"] = std::move(asked);
                    o["taken"] = int(i);
                    o["given"] = next < route->size();
                    walk.route.push_back(std::move(o));
                    ++next;
                    if (i >= r.options.size()) {
                        walk.report.errors.push_back("choice #" + AString::number(next) + ": no option " +
                                                     AString::number(i));
                        break;
                    }
                    r = director.choose(i);
                } else {
                    if (r.wait == Wait::ENDING) walk.ending = director.ending();
                    break;
                }
            }
        } catch (const std::exception& e) {
            walk.report.errors.push_back(e.what());
        }
    } else {
        walk.report = exploreCoverage(entry, [&](const Director& d) -> AString {
            record(d);
            return {};
        });
    }
    std::vector<Leaf> leaves;
    std::vector<AString> path;
    collectLeaves(root, path, leaves);
    if (route) {
        // one path is one reading: the trie order would put a page next to an alike one shown much later
        std::ranges::stable_sort(leaves, {}, &Leaf::firstVisit);
    }
    for (auto& l : leaves) walk.pages.push_back(std::move(l.page));
    dropIntermediate(walk.pages);
    return walk;
}

int kn::dumpPages(GameWindow& window, const Director::Entry& entry, const APath& dir,
                  const AOptional<std::vector<size_t>>& route) {
    // 1. walk the story
    auto walk = walkPages(entry, route);
    for (const auto& e : walk.report.errors) ALogger::err(LOG_TAG) << "story error: " << e;
    const auto& finals = walk.pages;
    ALogger::info(LOG_TAG) << walk.states << " states, " << finals.size() << " distinct pages, " << walk.report.paths
                           << " paths (" << walk.report.truncated << " truncated)";

    // 2. a clean folder
    // (only what an earlier dump left: a mistyped folder must not lose anything else)
    dir.makeDirs();
    for (const auto& old : dir.listDir()) {
        if (old.extension() == "png" || old.extension() == "json") old.removeFile();   // ending.json too
    }

    // 3. render
    window.prepareForDump();
    auto view = window.gameView();
    int index = 0;
    bool warned = false;
    for (const auto& f : finals) {
        char number[16];
        const bool afterCard = &f != finals.data() && (&f - 1)->page.chapterTitle;
        if (f.page.transition == Transition::FADE && !afterCard) {
            // the screen goes to black between the two (days pass): a black page of its own, the readers see the jump
            // (not after a chapter card: the card is the break already)
            std::snprintf(number, sizeof(number), "%04d", ++index);
            const std::string black = std::string(number) + "_fade_" + hashOf(f.tokens);
            AImage image(glm::uvec2(DUMP_PAGE_SIZE), APixelFormat::RGBA_BYTE);
            auto* px = reinterpret_cast<uint8_t*>(image.modifiableBuffer().data());
            for (size_t i = 0; i < size_t(DUMP_PAGE_SIZE.x) * DUMP_PAGE_SIZE.y; ++i) {
                px[i * 4] = px[i * 4 + 1] = px[i * 4 + 2] = 0;
                px[i * 4 + 3] = 255;
            }
            PngImageLoader::save(AFileOutputStream(dir / AString(black + ".png")), image);
            AFileOutputStream(dir / AString(black + ".json"))
                << AJson::toString(AJson::Object { { "file", AString(black + ".png") }, { "fade", true }, { "panels", AJson::Array {} },
                                                   { "bubbles", AJson::Array {} }, { "chapter", f.chapter } }) << "\n";
        }
        std::snprintf(number, sizeof(number), "%04d", ++index);
        const std::string name = std::string(number) + "_" + sceneOf(f.page) + "_" + hashOf(f.tokens);

        view->showStatic(f.page);
        window.redraw();
        auto shot = window.getRenderingContext()->makeScreenshot();
        if (shot.width() == 0) {
            ALogger::err(LOG_TAG) << "the rendering context returned an empty screenshot";
            return 1;
        }
        // the screenshot is in device pixels, the page rect in logical ones of the view
        const float k = float(shot.width()) / float(glm::max(window.getSize().x, 1));
        const auto pageRect = view->pageRect();
        const auto origin = glm::vec2(view->getPositionInWindow()) + pageRect.pos;
        const auto image = crop(shot, glm::ivec2(glm::floor(origin * k)), glm::ivec2(glm::ceil(pageRect.size * k)));
        if (!warned && (image.width() < DUMP_PAGE_SIZE.x || image.height() < DUMP_PAGE_SIZE.y)) {
            warned = true;
            ALogger::warn(LOG_TAG) << "the window got " << window.getSize() << " from the compositor, the page is "
                                   << image.size() << " px: scaled up to " << DUMP_PAGE_SIZE;
        }
        PngImageLoader::save(AFileOutputStream(dir / AString(name + ".png")), toDumpPage(image));
        AFileOutputStream(dir / AString(name + ".json")) << AJson::toString(jsonOf(f, name + ".png")) << "\n";
    }
    if (route) AFileOutputStream(dir / "route.json") << AJson::toString(walk.route) << "\n";
    if (const auto& e = walk.ending) {
        AFileOutputStream(dir / "ending.json") << AJson::toString(AJson::Object { { "title", e->title }, { "pseudo", e->pseudo } }) << "\n";
    }
    ALogger::info(LOG_TAG) << "rendered " << index << " pages into " << dir;
    return 0;
}
