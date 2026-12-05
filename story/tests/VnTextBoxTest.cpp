// The VN text box does not hide what the frame is about. A VN screen (kn::vn(): «На краю контекста») is the art over the
// whole view with a fixed text box over its bottom quarter (kn::layout::vnTextBox) and the name plate on top of it.
// Reader review w17 d, thirteen screens: the box sat on her folded hands, the steaming teapot, the bottom of the Oracle,
// the fist on the lever, while a third of the frame above was empty ceiling.
//
// SUBJECTS lists the things of a picture the reader must see whenever they are in the frame (picture fractions): the
// folded hands of a sprite, an object the text is about. On every click of every branch, for the background and for
// every sprite of a VN screen, each subject that is on the screen (its middle inside it) must not be under the text box
// by more than UNDER of its height, on a portrait window (the dump, a phone) and on a landscape one (ArtDensityTest's
// MacBook). A close-up that leaves the hands below the screen is fine: they are not in the frame.
// HOW TO FIX: lift the art (VnArgs::focus.y up with zoom > 1 for a background; a smaller spritePos.y / spriteH for a
// sprite), or frame the shot so close that the subject leaves the screen. A picture with its subject at its very bottom
// (no crop lifts it) is a question for the author: a new picture with room under it, or a manga page instead of the VN.
//
// Known offenders in story/tests/vn_text_box_debt.txt (file picture subject, counted per file): a new one fails, a fixed
// one is printed (delete its line). KN_VN_BOX_DEBT=<file> writes the current list in the debt format.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/layout/ArtOnDisk.h>
#include <kn/layout/PageLayout.h>

#include "SharedWalk.h"

#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <string_view>

namespace {

namespace fs = std::filesystem;

/// What of a picture must stay in sight: x, y, w, h in fractions of the picture.
struct Subject {
    std::string_view image;
    std::string_view what;
    glm::vec4 rect;
};

constexpr std::array SUBJECTS {
    Subject { .image = "03_memory/04_edge/kuni_corridor", .what = "her folded hands", .rect = { 0.35f, 0.49f, 0.22f, 0.08f } },
    Subject { .image = "03_memory/04_edge/kuni_sprite_fever", .what = "her folded hands", .rect = { 0.36f, 0.64f, 0.22f, 0.1f } },
    Subject { .image = "03_memory/04_edge/kitchen_steam", .what = "the steaming teapot", .rect = { 0.47f, 0.64f, 0.07f, 0.07f } },
    Subject { .image = "01_meeting/02_interlude1/oracle", .what = "the Oracle", .rect = { 0.82f, 0.48f, 0.13f, 0.27f } },
    Subject { .image = "03_memory/04_edge/oracle_moon", .what = "the Oracle", .rect = { 0.82f, 0.48f, 0.13f, 0.27f } },   // its moonlit twin
    Subject { .image = "03_memory/04_edge/oracle_hot_close", .what = "the fist on the lever", .rect = { 0.46f, 0.36f, 0.16f, 0.3f } },
    Subject { .image = "03_memory/04_edge/aisle_face", .what = "her hand at the chin", .rect = { 0.4f, 0.86f, 0.2f, 0.14f } },
    Subject { .image = "03_memory/04_edge/aisle_face_wide", .what = "her hand at the bell", .rect = { 0.38f, 0.45f, 0.18f, 0.22f } },
};

/// The share of a subject's height that may be under the top of the text box.
constexpr float UNDER = 0.25f;

/// The windows a VN screen fills: the dump's portrait one (tools/review/headless.sh) and a MacBook fullscreen.
constexpr std::array SCREENS { glm::vec2 { 1000, 1560 }, glm::vec2 { 2560, 1664 } };

/// "…/story/src/story/03_memory/04_edge/EdgeLoop.cpp:125" -> "03_memory/04_edge/EdgeLoop.cpp:125", empty for the engine's own test scenes.
std::string shortOrigin(const AString& o) {
    const std::string s = o.toStdString();
    const auto cut = s.find("story/src/story/");
    return cut == std::string::npos ? std::string {} : s.substr(cut + 16);
}

std::string fileOf(const std::string& where) { return where.substr(0, where.rfind(':')); }

/// A picture drawn on a VN screen: where its (0, 0)–(1, 1) lands, screen px.
struct Placed {
    AString image;
    kn::layout::Fit fit;
};

/// The background (cover fit, GameView::drawPanelArt) and the sprites (ui/render/Art.cpp, heights of the screen).
std::vector<Placed> placedOn(const kn::Panel& p, glm::vec2 screen) {
    std::vector<Placed> r;
    if (const auto size = kn::layout::imageFileSize(p.bg)) {
        r.push_back({ .image = p.bg, .fit = kn::layout::coverFit({}, screen, glm::vec2(*size), p.focus, p.zoom) });
    }
    for (const auto& l : p.layers) {
        const auto size = kn::layout::imageFileSize(l.image);
        if (!size) continue;
        const float h = screen.y * l.h;
        const glm::vec2 drawn(h * float(size->x) / float(size->y), h);
        const glm::vec2 anchor = glm::vec2(l.pos.x, l.pos.y) * screen;
        r.push_back({ .image = l.image, .fit = { .pos = l.anchorCenter ? anchor - drawn * 0.5f : anchor - glm::vec2(drawn.x * 0.5f, drawn.y), .size = drawn } });
    }
    return r;
}

struct Offender {
    std::string where, image, what;
    float under = 0;   // the worst share of the subject under the box top
};

struct VnBoxCheck {
    /// "where image" -> the worst seen there.
    std::shared_ptr<std::map<std::string, Offender>> found = std::make_shared<std::map<std::string, Offender>>();

    AString operator()(const kn::Director& d) const {
        const auto& page = d.page();
        if (!page.isVn()) return {};
        const auto& p = page.panels.front();
        if (p.checkedByAuthor()) return {};   // the author checked it by eye (Panel::checkedByAuthor)
        const auto where = shortOrigin(p.origin);
        if (where.empty()) return {};
        for (const auto screen : SCREENS) {
            const float boxTop = kn::layout::vnTextBox(screen).pos.y;
            for (const auto& placed : placedOn(p, screen)) {
                for (const auto& s : SUBJECTS) {
                    if (placed.image != AString(std::string(s.image))) continue;
                    const glm::vec2 lo = placed.fit.map({ s.rect.x, s.rect.y }), hi = placed.fit.map({ s.rect.x + s.rect.z, s.rect.y + s.rect.w });
                    const glm::vec2 middle = (lo + hi) * 0.5f;
                    if (middle.x < 0 || middle.x > screen.x || middle.y < 0 || middle.y > screen.y) continue;   // out of the frame
                    const float under = glm::clamp((hi.y - boxTop) / (hi.y - lo.y), 0.f, 1.f);
                    if (under <= UNDER) continue;
                    auto& o = (*found)[where + " " + std::string(s.image)];
                    if (o.where.empty() || o.under < under) o = { .where = where, .image = std::string(s.image), .what = std::string(s.what), .under = under };
                }
            }
        }
        return {};
    }
};

VnBoxCheck& check() {
    static VnBoxCheck c;
    return c;
}

fs::path repoRoot() {
    fs::path root = fs::current_path();
    while (!fs::is_directory(root / "story" / "tests") && root != root.root_path()) root = root.parent_path();
    return root;
}

/// file -> how many offenders are allowed there.
std::map<std::string, size_t> debt() {
    std::map<std::string, size_t> r;
    std::ifstream f(repoRoot() / "story" / "tests" / "vn_text_box_debt.txt");
    for (std::string l; std::getline(f, l);) {
        if (!l.empty() && l[0] != '#') ++r[fileOf(l.substr(0, l.find(' ')))];
    }
    return r;
}

}   // namespace

const size_t VN_TEXT_BOX = walk::add("Story.VnTextBoxLeavesTheSubject", [] { return kn::ExploreCheck(check()); });

TEST(Story, VnTextBoxLeavesTheSubject) {
    walk::reports(VN_TEXT_BOX);
    std::map<std::string, std::vector<const Offender*>> now;
    for (const auto& [_, o] : *check().found) now[fileOf(o.where)].push_back(&o);
    if (const char* path = std::getenv("KN_VN_BOX_DEBT")) {
        std::ofstream f(path);
        f << "# VN screens whose text box hides the subject of the frame (story/tests/VnTextBoxTest.cpp: how to fix). Fix the "
             "frame, delete the line. Format: file:line picture under-share subject. Counted per file. Only shrinks.\n";
        for (const auto& [_, list] : now) {
            for (const auto* o : list) f << o->where << " " << o->image << " " << "{:.2f}"_format(o->under) << " " << o->what << "\n";
        }
    }
    const auto listed = debt();
    for (const auto& [file, list] : now) {
        const size_t allowed = listed.contains(file) ? listed.at(file) : 0;
        if (list.size() <= allowed) continue;
        for (const auto* o : list) {
            ADD_FAILURE() << o->where << ": the VN text box covers " << "{:.0f}"_format(o->under * 100) << "% of " << o->what
                          << " (" << o->image << "; " << allowed << " allowed in story/tests/vn_text_box_debt.txt): lift the art "
                          << "(a background: focus.y up with zoom > 1; a sprite: lower spritePos.y / spriteH) or frame it so "
                          << "close that it leaves the screen";
        }
    }
    for (const auto& [file, n] : listed) {
        const size_t have = now.contains(file) ? now.at(file).size() : 0;
        if (have < n) std::cout << "[vn_text_box_debt] " << file << ": " << have << " now, " << n << " listed: delete " << (n - have) << " line(s)\n";
    }
}
