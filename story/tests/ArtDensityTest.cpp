// The art is not blown up into visible pixels. Author 2026-11-18, MacBook fullscreen: 01_meeting/01_rain/Morning.cpp «Она стоит на
// своём. Хвост дёргается…» (kitchen_maid, 1216×832 at zoom 3.57) is a mosaic: the panel shows a 305×233 px piece of the
// picture, one pixel of it is ~7×7 pixels of the screen (density 0.15).
//
// Density = pixels of the picture per pixel of the screen, as the game draws it: the panel box (layout::panelBox), the
// cover fit times the panel's zoom (layout::coverFit), the page width the landscape camera picks for the panel being
// read (GameView::layoutWidth: the view width, less when the panel is taller than the view). Measured on TARGET, a
// MacBook fullscreen, the worst case we ship to: a phone or a portrait window shows the whole page, smaller. The text
// boxes that stick out of the panel (readingBox) are not counted: the camera zooms out for them, so this is a bit
// stricter than the game. A VN screen covers the whole view. Checked on every click of every branch, for the newest panel.
//
// A panel below MIN_DENSITY is an offender. HOW TO FIX (author 2026-11-18), one of two:
//   1. a close-up (zoom > ~1.6) — draw the zoomed piece as a picture of its own via openrouter: `gen: closeup <wide
//      shot> x y w h` in docs/art (the piece cut out, scaled to 1K, redrawn sharp by gemini), shown with zoom ~1. The
//      crop of the wide shot is not a close-up, it is the same pixels made bigger. KN_DENSITY_CROPS and
//      tools/art/closeup_plan.py write the docs/art blocks and the new `.focus`/`.zoom` of the panels.
//   2. a wide panel that is soft as a whole — render the whole picture again in higher resolution (openrouter, the same
//      prompt/refs, a bigger image size), keep the frame.
// Never fix it by lowering the zoom so the panel loses its subject, or by lowering MIN_DENSITY.
//
// Known offenders in story/tests/art_density_debt.txt, counted per file (moving lines does not break it): a new one fails,
// a fixed one is printed (delete its line). KN_DENSITY_DEBT=<file> writes the current list in the debt format,
// KN_DENSITY_CROPS=<file> what each offender's panel shows of its picture (for tools/art/closeup_plan.py).
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/layout/ArtOnDisk.h>
#include <kn/layout/PageLayout.h>

#include "SharedWalk.h"

#include "story/04_crisis/03_delta/Images.h"

#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <string>

namespace {

namespace fs = std::filesystem;
using kn::layout::PAGE_ASPECT;
using kn::layout::REF_WIDTH;

/// Pixels of the picture per pixel of the screen, below which the reader sees pixels (author 2026-11-18: 0.4 at first, 0.25 to start with). A full-width
/// panel at zoom 1 of a 1216 px picture is ~0.59 on TARGET, the complained-about one 0.15.
constexpr float MIN_DENSITY = 0.25f;

/// Frames left soft on purpose, by their image id (any panel of them, wherever it moves).
/// Author placed this crop deliberately, 2026-12-02 — do not regenerate or reframe (memory delta-cpp-hands-off):
/// 04_crisis/03_delta/Delta.cpp, Kuni in the mirror, her close-ups are crops of the hand-retouched reflection and its pink twin.
bool isDeliberateCrop(AStringView bg) {
    const std::array crops = { story::img::delta::delta_reflection.id, story::img::delta::delta_reflection_pink.id };
    return std::ranges::find(crops, bg) != crops.end();
}

/// MacBook Air 13" fullscreen, physical pixels.
constexpr glm::vec2 TARGET { 2560, 1664 };

/// GameView::viewMargin / layoutWidth / pageRect for TARGET (landscape, no edit list, no bottom inset).
struct Screen {
    static float margin() { return std::min(TARGET.x, TARGET.y) * 0.025f; }

    /// The page width while `panel` is the newest one.
    static float pageWidth(const kn::Page& page, const kn::Panel& panel) {
        const glm::vec2 avail = TARGET - margin() * 2.f;
        if (page.chapterTitle) return std::floor(std::min(avail.x, avail.y / PAGE_ASPECT));
        const glm::vec2 ref(REF_WIDTH, REF_WIDTH * PAGE_ASPECT);
        const auto box = kn::layout::panelBox(ref, panel);
        const float top = std::max(box.pos.y, 0.f), bottom = std::min(box.pos.y + box.size.y, ref.y);
        float w = avail.x;
        if (const float k = (bottom - top) / REF_WIDTH; k > 0) w = std::min(w, avail.y / k);
        return std::floor(std::max(w, 1.f));
    }

    /// The panel's box on the screen.
    static glm::vec2 box(const kn::Page& page, const kn::Panel& panel) {
        if (page.isVn()) return TARGET;
        const float w = pageWidth(page, panel);
        return glm::floor(kn::layout::panelBox(glm::floor(glm::vec2(w, w * PAGE_ASPECT)), panel).size);
    }
};

/// What a panel of `box` shows of a picture of `image` px.
struct Shown {
    float density = 0;   // picture px per screen px
    glm::vec4 region {};   // x y w h of the picture that is in the panel, fractions of it
};

Shown shownOf(glm::vec2 box, glm::vec2 image, kn::Point focus, float zoom) {
    const auto fit = kn::layout::coverFit({}, box, image, focus, zoom);
    return { .density = image.x / fit.size.x, .region = { -fit.pos / fit.size, box / fit.size } };
}

/// "…/story/src/story/01_meeting/01_rain/Bell.cpp:31" -> "01_meeting/01_rain/Bell.cpp:31", empty for the engine's own test scenes.
std::string shortOrigin(const AString& o) {
    const std::string s = o.toStdString();
    const auto cut = s.find("story/src/story/");
    return cut == std::string::npos ? std::string {} : s.substr(cut + 16);
}

std::string fileOf(const std::string& where) { return where.substr(0, where.rfind(':')); }

struct Offender {
    std::string where;   // 01_meeting/01_rain/Morning.cpp:80
    std::string art;
    float density = 0;
    glm::vec4 region {};   // what the panel shows of the picture (Shown::region)
    glm::vec2 box {};      // the panel on the reference page, px (a VN screen: TARGET)
};

struct DensityCheck {
    /// "where art" -> the worst density seen there.
    std::shared_ptr<std::map<std::string, Offender>> found = std::make_shared<std::map<std::string, Offender>>();

    AString operator()(const kn::Director& d) const {
        const auto& page = d.page();
        if (page.panels.empty()) return {};
        const auto& p = page.panels.back();
        if (p.bg.empty() || p.checkedByAuthor()) return {};   // checked by the author's eye (Panel::checkedByAuthor)
        if (isDeliberateCrop(p.bg)) return {};
        const auto where = shortOrigin(p.origin);
        if (where.empty()) return {};
        const auto size = kn::layout::imageFileSize(p.bg);
        if (!size) return {};   // a missing picture is PanelsHaveArtTest's
        const auto shown = shownOf(Screen::box(page, p), glm::vec2(*size), p.focus, p.zoom);
        if (shown.density >= MIN_DENSITY) return {};
        auto& o = (*found)[where + " " + p.bg.toStdString()];
        if (!o.where.empty() && o.density <= shown.density) return {};
        const glm::vec2 ref(REF_WIDTH, REF_WIDTH * PAGE_ASPECT);
        o = { .where = where, .art = p.bg.toStdString(), .density = shown.density, .region = shown.region,
              .box = page.isVn() ? TARGET : kn::layout::panelBox(ref, p).size };
        return {};
    }
};

DensityCheck& check() {
    static DensityCheck c;
    return c;
}

/// file -> how many offenders are allowed there.
std::map<std::string, size_t> debt() {
    fs::path root = fs::current_path();
    while (!fs::is_directory(root / "story" / "tests") && root != root.root_path()) root = root.parent_path();
    std::map<std::string, size_t> r;
    std::ifstream f(root / "story" / "tests" / "art_density_debt.txt");
    for (std::string l; std::getline(f, l);) {
        if (!l.empty() && l[0] != '#') ++r[fileOf(l.substr(0, l.find(' ')))];
    }
    return r;
}

}   // namespace

const size_t ART_DENSITY = walk::add("Story.ArtIsNotBlownUpIntoPixels", [] { return kn::ExploreCheck(check()); });

TEST(Story, ArtIsNotBlownUpIntoPixels) {
    walk::reports(ART_DENSITY);
    std::vector<Offender> all;
    for (const auto& [_, o] : *check().found) all.push_back(o);
    std::ranges::sort(all, {}, &Offender::density);
    if (const char* path = std::getenv("KN_DENSITY_DEBT")) {
        std::ofstream f(path);
        f << "# Panels whose art is blown up into pixels (story/tests/ArtDensityTest.cpp: how to fix). Fix the panel, "
             "delete the line. Format: file:line picture density. Counted per file. Only shrinks.\n";
        for (const auto& o : all) f << o.where << " " << o.art << " " << "{:.2f}"_format(o.density) << "\n";
    }
    if (const char* path = std::getenv("KN_DENSITY_CROPS")) {
        // for a close-up of each offender (tools/art/closeup_plan.py): what its panel shows of the picture
        std::ofstream f(path);
        for (const auto& o : all) {
            f << "{:.4f} {:.4f} {:.4f} {:.4f} {:.1f} {:.1f} "_format(o.region.x, o.region.y, o.region.z, o.region.w, o.box.x, o.box.y)
              << o.where << " " << o.art << " " << "{:.3f}"_format(o.density) << "\n";
        }
    }
    std::map<std::string, std::vector<const Offender*>> now;
    for (const auto& o : all) now[fileOf(o.where)].push_back(&o);
    const auto listed = debt();
    for (const auto& [file, list] : now) {
        const size_t allowed = listed.contains(file) ? listed.at(file) : 0;
        if (list.size() <= allowed) continue;
        for (const auto* o : list) {
            ADD_FAILURE() << o->where << ": " << o->art << " is drawn at density " << "{:.2f}"_format(o->density)
                          << " < " << MIN_DENSITY << " (" << allowed << " allowed in story/tests/art_density_debt.txt): "
                          << "a close-up — draw the zoomed piece as its own picture via openrouter and show it at zoom 1; "
                          << "a soft wide panel — re-render the whole picture in higher resolution";
        }
    }
    for (const auto& [file, n] : listed) {
        const size_t have = now.contains(file) ? now.at(file).size() : 0;
        if (have < n) std::cout << "[art_density_debt] " << file << ": " << have << " now, " << n << " listed: delete "
                                << (n - have) << " line(s)\n";
    }
}
