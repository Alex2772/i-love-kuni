// `--edit`: moving and resizing panels and text boxes of the page on screen. Every change hardcodes the whole page
// (all bubbles get explicit `at`) and is handed to GameWindow, which writes it into the story sources
// (kn/edit/SourceEdit.h). Snapping: a grid, the page edges, the edges and centers of the neighbours; Alt turns it off
// (a drag or the wheel with Alt over bare art moves the picture inside the panel instead: `.focus` / `.zoom`).

#include "GameView.h"
#include "kn/layout/ScreenQuad.h"

#include <AUI/Logging/ALogger.h>
#include <AUI/Render/RenderHints.h>

#include <algorithm>
#include <array>
#include <cmath>

#include "render/Draw.h"

using namespace kn::draw;

namespace {

constexpr float HANDLE = 9.f;        // px: how close to an edge a press grabs it
constexpr float TURN_HANDLE_OFFSET = 26.f;   // px: the round handle that turns a screen, out of its top edge
constexpr float PANEL_GRID = 0.025f; // page fractions
constexpr float BUBBLE_GRID = 0.025f;   // panel fractions
constexpr float SNAP_PX = 8.f;
constexpr float MIN_PANEL = 0.06f;
constexpr float MIN_WIDTH = 0.15f;
constexpr int L = 1, R = 2, T = 4, B = 8;

/// The value of `v` snapped to the nearest of `targets` within `limit`; `hit` gets the target, if any.
float snapTo(float v, const std::vector<float>& targets, float limit, AOptional<float>& hit) {
    float best = limit;
    float result = v;
    hit.reset();
    for (float t : targets) {
        if (float d = std::abs(t - v); d < best) {
            best = d;
            result = t;
            hit = t;
        }
    }
    return result;
}

float gridOf(float v, float step) { return std::round(v / step) * step; }

}   // namespace

bool GameView::editable() const {
    return mEdit.on && !mCurrent.page.chapterTitle && !mCurrent.page.isVn() && !mTurning && !mCurrent.page.panels.empty();
}

void GameView::setEditMode(bool on) {
    mEdit = {};
    mEdit.on = on;
    setCursor(ACursor::DEFAULT);
    redraw();
}

/// The line over the page: what is selected and what was written.
AString GameView::editStatusText() const {
    AString label = "EDIT";
    if (mEdit.panel >= 0 && size_t(mEdit.panel) < mCurrent.page.panels.size()) {
        const auto& p = mCurrent.page.panels[size_t(mEdit.panel)];
        label += "  " + (mEdit.screen ? p.screenOrigin : mEdit.bubble >= 0 && size_t(mEdit.bubble) < p.bubbles.size() ? p.bubbles[size_t(mEdit.bubble)].origin : p.origin);
    }
    if (mEdit.cue >= 0 && size_t(mEdit.cue) < mCurrent.page.cues.size()) label += "  " + mCurrent.page.cues[size_t(mEdit.cue)].origin;
    if (!mEdit.status.empty()) label += "  |  " + mEdit.status;
    return label;
}

void GameView::setEditStatus(AString status) {
    mEdit.status = std::move(status);
    editStatusLine = editStatusText();
}

glm::vec2 GameView::editInner() const {
    const auto page = pageRect();
    return page.size - page.size.x * 0.045f * 2.f;
}

GameView::Rect GameView::editBubbleRect(size_t pi, size_t bi) const {
    const auto page = pageRect();
    auto r = panelRect(page, mCurrent.page.panels[pi]);
    auto it = mCurrent.layouts.find({ pi, bi });
    if (it == mCurrent.layouts.end()) return { r.pos, {} };
    return { r.pos + it->second.pos, it->second.size };
}

std::vector<GameView::EditItem> GameView::editItems() const {
    std::vector<EditItem> items;
    if (!editable()) return items;
    const auto page = pageRect();
    for (size_t pi = 0; pi < mCurrent.page.panels.size(); ++pi) {
        const auto& p = mCurrent.page.panels[pi];
        auto r = panelRect(page, p);
        items.push_back({ .panel = pi, .origin = p.origin, .text = p.bg, .pos = r.pos, .size = r.size,
                          .selected = mEdit.panel == int(pi) && mEdit.bubble < 0 && !mEdit.screen });
        if (auto g = editScreenGeom(pi)) {
            glm::vec2 lo = g->corners[0], hi = g->corners[0];
            for (auto c : g->corners) { lo = glm::min(lo, c); hi = glm::max(hi, c); }
            items.push_back({ .panel = pi, .origin = p.screenOrigin, .text = "screen", .pos = lo, .size = hi - lo,
                              .selected = mEdit.panel == int(pi) && mEdit.bubble < 0 && mEdit.screen,
                              .screen = true });
        }
        for (size_t bi = 0; bi < p.bubbles.size(); ++bi) {
            auto b = editBubbleRect(pi, bi);
            if (b.size.x <= 0) continue;
            items.push_back({ .bubble = true, .panel = pi, .bubbleIndex = bi, .origin = p.bubbles[bi].origin,
                              .text = p.bubbles[bi].text, .pos = b.pos, .size = b.size,
                              .selected = mEdit.panel == int(pi) && mEdit.bubble == int(bi) });
        }
    }
    return items;
}

AOptional<AString> GameView::editOriginAt(glm::vec2 pos) const {
    const auto items = editItems();
    auto under = [&](const EditItem& it) {
        return !it.origin.empty() && pos.x >= it.pos.x && pos.x <= it.pos.x + it.size.x && pos.y >= it.pos.y &&
               pos.y <= it.pos.y + it.size.y;
    };
    // the later item is drawn on top; a text box wins over a screen, a screen over a panel
    for (auto pick : { +[](const EditItem& it) { return it.bubble; }, +[](const EditItem& it) { return it.screen; },
                       +[](const EditItem& it) { return !it.bubble && !it.screen; } }) {
        for (auto it = items.rbegin(); it != items.rend(); ++it) {
            if (pick(*it) && under(*it)) return it->origin;
        }
    }
    return std::nullopt;
}

/// Only the panel that changed is laid out again, and only its text boxes lose their prerendered lines: a drag
/// produces an event per pixel, the whole page can't be rebuilt each time.
namespace {
glm::vec2 rotated(glm::vec2 v, float degrees) {
    const float a = glm::radians(degrees), co = std::cos(a), si = std::sin(a);
    return { v.x * co - v.y * si, v.x * si + v.y * co };
}
}   // namespace

AOptional<GameView::ScreenGeom> GameView::editScreenGeom(size_t pi) const {
    if (pi >= mCurrent.page.panels.size()) return std::nullopt;
    const auto& p = mCurrent.page.panels[pi];
    if (!p.screen || p.bg.empty()) return std::nullopt;
    auto art = artLookup()(kn::ImageCache::key(p.bg, p.tone));
    if (!art) return std::nullopt;
    auto r = panelRect(pageRect(), p);
    ScreenGeom g;
    g.fit = kn::layout::coverFit(r.pos, r.size, art->size, p.focus, p.zoom);
    if (p.screenCorners) {
        for (size_t i = 0; i < 4; ++i) g.corners[i] = g.fit.map({ (*p.screenCorners)[i].x, (*p.screenCorners)[i].y });
        g.byCorners = true;
        g.center = kn::layout::centerOf(g.corners);
        g.size = kn::layout::contentSize(g.corners);
        const glm::vec2 top = g.corners[1] - g.corners[0];
        g.angle = glm::degrees(std::atan2(top.y, top.x));
        return g;
    }
    glm::vec4 sc;
    if (p.screenArea) sc = { p.screenArea->x, p.screenArea->y, p.screenArea->w, p.screenArea->h };
    else if (art->layout && art->layout->screen) sc = *art->layout->screen;
    else return std::nullopt;
    g.size = glm::vec2(sc.z, sc.w) * g.fit.size;
    g.center = g.fit.map({ sc.x + sc.z * 0.5f, sc.y + sc.w * 0.5f });
    g.angle = art->layout ? art->layout->screenAngle : 0.f;
    g.corners = kn::layout::turnedRect(g.center, g.size, g.angle);
    return g;
}

glm::vec2 GameView::ScreenGeom::turnHandle() const {
    const glm::vec2 mid = (corners[0] + corners[1]) * 0.5f, side = corners[1] - corners[0];
    glm::vec2 out(side.y, -side.x);   // the normal of the top edge, away from the screen
    if (glm::dot(out, mid - kn::layout::centerOf(corners)) < 0) out = -out;
    const float len = glm::length(out);
    return len > 0 ? mid + out / len * TURN_HANDLE_OFFSET : mid;
}

void GameView::editInvalidate(size_t pi, int onlyBubble) {
    auto& st = mCurrent;
    if (pi < st.page.panels.size() && pi < st.reference.size()) {
        st.reference[pi] = kn::layout::layoutPanel(
            st.page.panels[pi],
            [&](const kn::Bubble& b, float panelWidth, float pageWidth) {
                return kn::layout::measureBubble(b, mReferenceFonts, panelWidth, pageWidth).size;
            },
            artLookup());
        // the text is measured again (`font` = none), the balloon outline stays until it is time to remake it
        for (auto& [key, l] : st.layouts) {
            if (key.first == pi && onlyBubble != -2 && (onlyBubble == -1 || int(key.second) == onlyBubble)) l.font.reset();
        }
    } else {
        st.layouts.clear();
        st.referenceFor = size_t(-1);
    }
    redraw();
}

/// Any change turns the whole page into manual positioning: every text box gets the place it has now as a literal.
void GameView::editFreeze() {
    auto& st = mCurrent;
    for (size_t pi = 0; pi < st.page.panels.size() && pi < st.reference.size(); ++pi) {
        auto& p = st.page.panels[pi];
        if (p.vn) continue;
        const auto& ref = st.reference[pi];
        const glm::vec2 size = glm::max(ref.rect.size, glm::vec2(1));
        for (size_t bi = 0; bi < p.bubbles.size() && bi < ref.bubbles.size(); ++bi) {
            if (p.bubbles[bi].at) continue;
            const auto c = ref.bubbles[bi].box.center() / size;
            p.bubbles[bi].at = kn::Point { c.x, c.y };
        }
    }
}

namespace {
bool altDown() { return AInput::isKeyDown(AInput::LALT) || AInput::isKeyDown(AInput::RALT); }
/// Not Ctrl: held, it is the skip of the game (GameWindow::skipTick) and turns the pages.
bool shiftDown() { return AInput::isKeyDown(AInput::LSHIFT) || AInput::isKeyDown(AInput::RSHIFT); }
}   // namespace

int GameView::editPanTarget(glm::vec2 pos) const {
    const auto& panels = mCurrent.page.panels;
    for (size_t pi = panels.size(); pi-- > 0;) {
        for (size_t bi = panels[pi].bubbles.size(); bi-- > 0;) {
            auto r = editBubbleRect(pi, bi);
            if (r.size.x > 0 && pos.x >= r.pos.x - HANDLE * 0.5f && pos.x <= r.pos.x + r.size.x + HANDLE * 0.5f &&
                pos.y >= r.pos.y - HANDLE * 0.5f && pos.y <= r.pos.y + r.size.y + HANDLE * 0.5f) return -1;
        }
    }
    for (size_t pi = panels.size(); pi-- > 0;) {
        auto g = editScreenGeom(pi);
        if (!g) continue;
        if (kn::layout::insideQuad(g->corners, pos)) return -1;
    }
    // the topmost panel under the pointer decides; the ones with nothing to move (VN, white, no `panel(` call) say no
    const auto pi = panelUnder(pos);
    if (!pi) return -1;
    const auto& p = panels[*pi];
    return !p.vn && !p.bg.empty() && !p.origin.empty() ? int(*pi) : -1;
}

AOptional<size_t> GameView::panelUnder(glm::vec2 pos) const {
    const auto& panels = mCurrent.page.panels;
    const auto page = pageRect();
    for (size_t pi = panels.size(); pi-- > 0;) {
        const auto& p = panels[pi];
        const auto r = panelRect(page, p);
        const auto q = quadPoints(r.pos, r.size, p.quad);
        bool in = false;
        for (size_t i = 0, j = 3; i < 4; j = i++) {
            if ((q[i].y > pos.y) != (q[j].y > pos.y) &&
                pos.x < (q[j].x - q[i].x) * (pos.y - q[i].y) / (q[j].y - q[i].y) + q[i].x) in = !in;
        }
        if (in) return pi;
    }
    return std::nullopt;
}

AOptional<GameView::RedrawRequest> GameView::redrawAt(glm::vec2 pos) const {
    const auto pi = panelUnder(pos);
    if (!pi) return std::nullopt;
    const auto& panels = mCurrent.page.panels;
    if (panels[*pi].bg.empty()) return std::nullopt;
    // the panel declared before it: the previous step of the scene, the first reference (/mangaka §10)
    const auto previous = std::find_if(std::make_reverse_iterator(panels.begin() + *pi), panels.rend(),
                                       [&](const kn::Panel& p) { return !p.bg.empty() && p.bg != panels[*pi].bg; });
    const auto r = panelRect(pageRect(), panels[*pi]);
    return RedrawRequest {
        .id = panels[*pi].bg,
        .previous = previous == panels.rend() ? AString {} : previous->bg,
        .aspect = r.size.x / r.size.y,
    };
}

void GameView::reloadImage(const AString& id) {
    mImages.forget(id);
    redraw();
}

void GameView::editSetFrame(size_t pi, kn::Point focus, float zoom) {
    if (pi >= mCurrent.page.panels.size()) return;
    auto& p = mCurrent.page.panels[pi];
    auto art = artLookup()(kn::ImageCache::key(p.bg, p.tone));
    if (!art) return;
    zoom = glm::clamp(zoom, 1.f, 8.f);
    const auto r = panelRect(pageRect(), p);
    // the art covers the panel (kn::layout::coverFit clamps the same way): the center stays where no edge shows
    const glm::vec2 drawn = art->size * (glm::max(r.size.x / art->size.x, r.size.y / art->size.y) * zoom);
    const glm::vec2 lo = glm::min(r.size * 0.5f / drawn, glm::vec2(0.5f)), hi = glm::vec2(1.f) - lo;
    p.focus = { glm::clamp(focus.x, lo.x, hi.x), glm::clamp(focus.y, lo.y, hi.y) };
    p.zoom = zoom;
    mEdit.touched.framed.insert(pi);
    editInvalidate(pi, -2);
}

void GameView::editUpdateCursor() {
    const bool pan = mEdit.on && editable() && (mEdit.drag == EditState::Drag::PAN || (altDown() && editPanTarget(mEdit.pointer) >= 0));
    if (pan == mEdit.panCursor) return;
    mEdit.panCursor = pan;
    setCursor(pan ? ACursor::MOVE : ACursor::DEFAULT);
}

void GameView::onKeyUp(AInput::Key key) {
    AView::onKeyUp(key);
    editUpdateCursor();
}

namespace {
struct KindLabel {
    kn::BubbleKind kind;
    const char* label;
};
constexpr KindLabel KINDS[] = { { kn::BubbleKind::SPEECH, "речь" },        { kn::BubbleKind::WHISPER, "шёпот" },
                                { kn::BubbleKind::THOUGHT, "мысль" },      { kn::BubbleKind::SHOUT, "крик" },
                                { kn::BubbleKind::NARRATION, "автор" },    { kn::BubbleKind::SFX, "звук" } };
}   // namespace

/// The buttons under the page for the selected text box: its kind and who its tail points at.
AVector<kn::ui::EditToolRow> GameView::editToolbar() const {
    using Tool = kn::ui::EditTool;
    if (!editable() || mEdit.panel < 0 || mEdit.bubble < 0 || size_t(mEdit.panel) >= mCurrent.page.panels.size()) return {};
    const auto& p = mCurrent.page.panels[size_t(mEdit.panel)];
    if (size_t(mEdit.bubble) >= p.bubbles.size()) return {};
    const auto& b = p.bubbles[size_t(mEdit.bubble)];
    const bool speaker = !b.speaker.empty();
    AVector<kn::ui::EditToolRow> rows;

    kn::ui::EditToolRow type { .title = "тип:" };
    for (const auto& k : KINDS) {
        const bool narrator = k.kind == kn::BubbleKind::NARRATION || k.kind == kn::BubbleKind::SFX;
        type.tools.push_back({ .label = k.label, .active = b.kind == k.kind, .enabled = narrator != speaker,
                               .action = Tool::Action::KIND, .id = AString::number(int(k.kind)) });
    }
    // one cloud with the previous box of the panel (clouds only: the narrator and sound boxes stay separate)
    auto cloud = [](const kn::Bubble& x) { return x.kind != kn::BubbleKind::NARRATION && x.kind != kn::BubbleKind::SFX; };
    type.tools.push_back({ .label = "влить в предыдущий", .active = b.join,
                           .enabled = mEdit.bubble > 0 && cloud(b) && cloud(p.bubbles[size_t(mEdit.bubble) - 1]),
                           .action = Tool::Action::JOIN });
    rows.push_back(std::move(type));

    if (!speaker || b.kind == kn::BubbleKind::SFX || b.kind == kn::BubbleKind::NARRATION) return rows;
    // a thought poured into the balloon before it draws no trail (kn::layout::joinedThought): nothing to aim, «нет»
    const bool poured = kn::layout::joinedThought(p, size_t(mEdit.bubble));
    kn::ui::EditToolRow tail { .title = "носик:" };
    tail.tools.push_back({ .label = "авто", .active = !poured && b.target.empty() && !b.noTail && !b.tailAt, .enabled = !poured, .action = Tool::Action::TARGET });
    if (size_t(mEdit.panel) < mCurrent.reference.size()) {
        for (const auto& [id, head] : mCurrent.reference[size_t(mEdit.panel)].heads) {
            tail.tools.push_back({ .label = id, .active = !poured && !b.noTail && !b.tailAt && b.target == id, .enabled = !poured, .action = Tool::Action::TARGET, .id = id });
        }
    }
    tail.tools.push_back({ .label = "нет", .active = b.noTail || poured, .action = Tool::Action::NO_TAIL });
    rows.push_back(std::move(tail));
    return rows;
}

void GameView::editToolPress(const kn::ui::EditTool& btn) {
    {
        if (!btn.enabled || mEdit.panel < 0 || mEdit.bubble < 0) return;
        const size_t pi = size_t(mEdit.panel), bi = size_t(mEdit.bubble);
        editFreeze();   // any change turns the page manual
        auto& b = mCurrent.page.panels[pi].bubbles[bi];
        switch (btn.action) {
            case kn::ui::EditTool::Action::KIND:
                b.kind = static_cast<kn::BubbleKind>(btn.id.toInt().valueOr(0));
                break;
            case kn::ui::EditTool::Action::TARGET:
                // the speaker is the default: naming it is the same as «авто»
                b.target = btn.id == b.speaker ? AString {} : btn.id;
                b.noTail = false;
                b.tailAt.reset();
                break;
            case kn::ui::EditTool::Action::JOIN:
                b.join = !b.join;
                break;
            case kn::ui::EditTool::Action::NO_TAIL:
                b.noTail = true;
                b.tailAt.reset();
                b.target.clear();
                break;
        }
        mCurrent.layouts.erase({ pi, bi });   // another font and another outline
        editInvalidate(pi, -2);
        editCommit();
    }
}



/// Every fact of the game as it stands on the page: the left panel («Moments»).
AVector<kn::ui::EditRow> GameView::editToggleList() const {
    AVector<kn::ui::EditRow> rows;
    for (const auto& t : mCurrent.page.toggles) rows.push_back({ .label = t.name, .kind = kn::ui::EditRow::Kind::TOGGLE, .checked = t.on });
    return rows;
}

AVector<kn::ui::EditRow> GameView::editList() const {
    AVector<kn::ui::EditRow> rows;
    const auto& page = mCurrent.page;
    for (const auto& hint : page.hints) rows.push_back({ .label = hint.text, .kind = kn::ui::EditRow::Kind::HINT, .color = hint.color });
    if (!editable()) return rows;
    struct Item {
        bool cue;
        size_t panel, index, seq;
    };
    std::vector<Item> items;
    for (size_t pi = 0; pi < page.panels.size(); ++pi) {
        for (size_t bi = 0; bi < page.panels[pi].bubbles.size(); ++bi) items.push_back({ false, pi, bi, page.panels[pi].bubbles[bi].seq });
    }
    std::stable_sort(items.begin(), items.end(), [](const Item& a, const Item& b) { return a.seq < b.seq; });
    // a sound called before the n-th box plays before it
    std::vector<Item> ordered;
    size_t ci = 0;
    auto flushCues = [&](size_t upTo) {
        for (; ci < page.cues.size() && page.cues[ci].seq <= upTo; ++ci) ordered.push_back({ true, 0, ci, page.cues[ci].seq });
    };
    for (const auto& it : items) {
        flushCues(it.seq);
        ordered.push_back(it);
    }
    flushCues(size_t(-1));

    auto oneLine = [](AString s) {
        s.replaceAll("\n", " ");
        return s;
    };
    int n = 0;
    for (const auto& it : ordered) {
        kn::ui::EditRow row { .kind = it.cue ? kn::ui::EditRow::Kind::CUE : kn::ui::EditRow::Kind::BUBBLE, .panel = it.panel, .index = it.index };
        if (it.cue) {
            const auto& c = page.cues[it.index];
            const char* what = c.kind == kn::Cue::Kind::MUSIC ? "музыка" : c.kind == kn::Cue::Kind::STOP_MUSIC ? "тишина"
                               : c.kind == kn::Cue::Kind::LOOP ? "луп" : "звук";
            row.label = AString("♪ ") + what + " " + c.id;
            row.selected = mEdit.cue == int(it.index);
        } else {
            const auto& b = page.panels[it.panel].bubbles[it.index];
            ++n;
            row.label = oneLine(AString::number(n) + ". " + (b.speaker.empty() ? AString {} : b.speaker + ": ") + b.text);
            row.selected = mEdit.cue < 0 && !mEdit.screen && mEdit.panel == int(it.panel) && mEdit.bubble == int(it.index);
        }
        rows.push_back(std::move(row));
    }
    return rows;
}

void GameView::editPick(const kn::ui::EditRow& row) {
    using Kind = kn::ui::EditRow::Kind;
    if (!editable() || row.kind == Kind::HINT) return;
    mEdit.drag = EditState::Drag::NONE;
    mEdit.screen = false;
    if (row.kind == Kind::CUE) {
        mEdit.cue = int(row.index);
        mEdit.panel = mEdit.bubble = -1;
    } else {
        mEdit.cue = -1;
        mEdit.panel = int(row.panel);
        mEdit.bubble = int(row.index);
    }
    redraw();
}

void GameView::editDelete() {
    if (!editable()) return;
    auto& page = mCurrent.page;
    if (mEdit.cue >= 0 && size_t(mEdit.cue) < page.cues.size()) {
        const auto& cue = page.cues[size_t(mEdit.cue)];
        mEdit.deletions.push_back({ .origin = cue.origin, .what = kn::edit::Deletion::Cue { .id = cue.id, .seq = cue.seq } });
        page.cues.erase(page.cues.begin() + mEdit.cue);
        mEdit.cue = -1;
    } else if (mEdit.panel >= 0 && mEdit.bubble >= 0 && size_t(mEdit.panel) < page.panels.size() &&
               size_t(mEdit.bubble) < page.panels[size_t(mEdit.panel)].bubbles.size()) {
        const size_t pi = size_t(mEdit.panel), bi = size_t(mEdit.bubble);
        editFreeze();   // the rest keep the places they have now
        auto& p = page.panels[pi];
        const auto& b = p.bubbles[bi];
        mEdit.deletions.push_back({ .origin = b.origin,
                                    .what = kn::edit::Deletion::Box { .panel = pi, .seq = b.seq, .speaker = b.speaker, .text = b.text } });
        p.bubbles.erase(p.bubbles.begin() + std::ptrdiff_t(bi));
        // indexes after the removed one moved: the outlines of this panel are made again
        std::erase_if(mCurrent.layouts, [&](const auto& kv) { return kv.first.first == pi; });
        std::erase_if(mBubbleAnims, [&](const BubbleAnim& a) { return a.panel == pi; });
        mEdit.bubble = -1;
        mEdit.drag = EditState::Drag::NONE;
        editInvalidate(pi, -2);
    } else {
        return;
    }
    redraw();
    editCommit();
}

AOptional<glm::vec2> GameView::editTailHandle() const {
    if (!editable() || mEdit.cue >= 0 || mEdit.screen || mEdit.panel < 0 || mEdit.bubble < 0) return std::nullopt;
    const size_t pi = size_t(mEdit.panel), bi = size_t(mEdit.bubble);
    if (pi >= mCurrent.page.panels.size() || bi >= mCurrent.page.panels[pi].bubbles.size()) return std::nullopt;
    const auto& p = mCurrent.page.panels[pi];
    const auto& b = p.bubbles[bi];
    if (b.speaker.empty() || kn::layout::hasNoTail(p, bi) || b.kind == kn::BubbleKind::NARRATION || b.kind == kn::BubbleKind::SFX) return std::nullopt;
    auto it = mCurrent.layouts.find({ pi, bi });
    if (it == mCurrent.layouts.end()) return std::nullopt;
    const auto panel = panelRect(pageRect(), p);
    // a place chosen by hand: the handle stays on it and the drawn tail ends right there (tailByHand). An off-panel
    // voice keeps its edge point
    if (b.tailAt && !kn::layout::tailsOffPanel(b)) return panel.pos + glm::vec2(b.tailAt->x, b.tailAt->y) * panel.size;
    if (it->second.tail) return panel.pos + *it->second.tail;
    // no head in the panel: the handle waits under the box, drag it to where the tail should point
    const auto box = editBubbleRect(pi, bi);
    return glm::vec2(box.pos.x + box.size.x * 0.5f, box.pos.y + box.size.y + float(mPlaceholderFont.size) * 1.5f);
}

void GameView::onPointerPressed(const APointerPressedEvent& event) {
    AView::onPointerPressed(event);
    mLastTouch = event.pointerIndex.isFinger();
    mSwallowRelease = false;
    if (mInteract && !mEdit.on && !mInputLocked && event.asButton == AInput::LBUTTON) {
        interactPress(event.position);
        return;
    }
    if (mEdit.on && event.asButton == AInput::CBUTTON && editable()) {
        if (auto origin = editOriginAt(event.position)) emit sourceRequested(std::move(*origin));
        return;
    }
    if (!mEdit.on || mInputLocked || event.asButton != AInput::LBUTTON || !editable()) return;
    const glm::vec2 pos = event.position;
    if (shiftDown()) {
        if (auto request = redrawAt(pos)) emit redrawRequested(std::move(*request));
        return;
    }
    mEdit.cue = -1;
    const auto page = pageRect();
    mEdit.moved = false;
    mEdit.press = pos;
    // the screen selected before this press: its corners and the turn handle grab first
    const int screenPanel = mEdit.screen && mEdit.bubble < 0 ? mEdit.panel : -1;
    mEdit.screen = false;
    mEdit.drag = EditState::Drag::NONE;

    auto edgesOf = [&](glm::vec2 p, glm::vec2 size, bool vertical) {
        int e = 0;
        if (std::abs(pos.x - p.x) <= HANDLE) e |= L;
        if (std::abs(pos.x - (p.x + size.x)) <= HANDLE) e |= R;
        if (vertical) {
            if (std::abs(pos.y - p.y) <= HANDLE) e |= T;
            if (std::abs(pos.y - (p.y + size.y)) <= HANDLE) e |= B;
        }
        return e;
    };
    auto inside = [&](glm::vec2 p, glm::vec2 size, float slop) {
        return pos.x >= p.x - slop && pos.x <= p.x + size.x + slop && pos.y >= p.y - slop && pos.y <= p.y + size.y + slop;
    };
    auto grabBubble = [&](size_t pi, size_t bi) {
        const auto& b = mCurrent.page.panels[pi].bubbles[bi];
        auto r = editBubbleRect(pi, bi);
        mEdit.panel = int(pi);
        mEdit.bubble = int(bi);
        mEdit.startAt = b.at.valueOr(kn::Point {});
        mEdit.startWidth = b.width;
        mEdit.startBox = r.size;
        int e = b.kind == kn::BubbleKind::SFX ? 0 : (edgesOf(r.pos, r.size, false) & (L | R));
        mEdit.edges = e;
        mEdit.drag = e ? EditState::Drag::RESIZE : EditState::Drag::MOVE;
    };
    auto polyOf = [&](size_t pi) {
        const auto& p = mCurrent.page.panels[pi];
        auto r = panelRect(page, p);
        return quadPoints(r.pos, r.size, p.quad);
    };
    auto nearVertex = [&](size_t pi) {
        auto pts = polyOf(pi);
        for (int i = 0; i < 4; ++i) if (glm::distance(pos, pts[size_t(i)]) <= HANDLE + 2.f) return i;
        return -1;
    };
    auto grabVertex = [&](size_t pi, int v) {
        mEdit.panel = int(pi);
        mEdit.bubble = -1;
        mEdit.startRect = mCurrent.page.panels[pi].rect;
        mEdit.startQuad = mCurrent.page.panels[pi].quad;
        mEdit.vertex = v;
        mEdit.drag = EditState::Drag::VERTEX;
    };
    auto grabPanel = [&](size_t pi) {
        mEdit.panel = int(pi);
        mEdit.bubble = -1;
        mEdit.startRect = mCurrent.page.panels[pi].rect;
        mEdit.startQuad = mCurrent.page.panels[pi].quad;
        auto r = panelRect(page, mCurrent.page.panels[pi]);
        // the sides of the bounding box (a polygon panel: only the middle handles, its sides are not on the box)
        int e = 0;
        if (mCurrent.page.panels[pi].quad.isRect()) {
            e = edgesOf(r.pos, r.size, true);
        } else {
            const glm::vec2 c = r.pos + r.size * 0.5f;
            if (glm::distance(pos, { r.pos.x, c.y }) <= HANDLE) e = L;
            else if (glm::distance(pos, { r.pos.x + r.size.x, c.y }) <= HANDLE) e = R;
            else if (glm::distance(pos, { c.x, r.pos.y }) <= HANDLE) e = T;
            else if (glm::distance(pos, { c.x, r.pos.y + r.size.y }) <= HANDLE) e = B;
        }
        mEdit.edges = e;
        mEdit.drag = e ? EditState::Drag::RESIZE : EditState::Drag::MOVE;
    };
    auto inPoly = [&](size_t pi) {
        auto q = polyOf(pi);
        bool in = false;
        for (size_t i = 0, j = 3; i < 4; j = i++) {
            if ((q[i].y > pos.y) != (q[j].y > pos.y) &&
                pos.x < (q[j].x - q[i].x) * (pos.y - q[i].y) / (q[j].y - q[i].y) + q[i].x) in = !in;
        }
        return in;
    };

    // the tail handle of the selected text box
    if (auto tail = editTailHandle(); tail && glm::distance(pos, *tail) <= HANDLE + 4.f) {
        mEdit.drag = EditState::Drag::TAIL;
        redraw();
        return;
    }

    // Alt + drag over bare art: the picture moves inside the panel, the panel stays (`.focus`)
    if (altDown()) {
        if (int pi = editPanTarget(pos); pi >= 0) {
            const auto& p = mCurrent.page.panels[size_t(pi)];
            mEdit.panel = pi;
            mEdit.bubble = -1;
            mEdit.startFocus = p.focus;
            mEdit.startZoom = p.zoom;
            mEdit.drag = EditState::Drag::PAN;
            editUpdateCursor();
            redraw();
            return;
        }
    }

    // the corner squares of the selected panel win over everything
    if (mEdit.panel >= 0 && mEdit.bubble < 0 && size_t(mEdit.panel) < mCurrent.page.panels.size()) {
        if (int v = nearVertex(size_t(mEdit.panel)); v >= 0) {
            grabVertex(size_t(mEdit.panel), v);
            redraw();
            return;
        }
    }

    // the selected bubble first (its handles may lie outside of its box), then bubbles top-down, then panels
    for (size_t pi = mCurrent.page.panels.size(); pi-- > 0;) {
        const auto& p = mCurrent.page.panels[pi];
        for (size_t bi = p.bubbles.size(); bi-- > 0;) {
            auto r = editBubbleRect(pi, bi);
            if (r.size.x > 0 && inside(r.pos, r.size, HANDLE * 0.5f)) {
                grabBubble(pi, bi);
                redraw();
                return;
            }
        }
    }
    // the screen on the art (text on a monitor or a phone) lies over the panel
    for (size_t pi = mCurrent.page.panels.size(); pi-- > 0;) {
        auto g = editScreenGeom(pi);
        if (!g) continue;
        const bool selected = screenPanel == int(pi);
        // the selected screen: its corners go into perspective one by one, the round handle turns it
        const int corner = [&] {
            if (!selected) return -1;
            for (int i = 0; i < 4; ++i) if (glm::distance(pos, g->corners[size_t(i)]) <= HANDLE) return i;
            return -1;
        }();
        const bool turn = selected && glm::distance(pos, g->turnHandle()) <= HANDLE;
        const glm::vec2 local = rotated(pos - g->center, -g->angle), half = g->size * 0.5f;
        const bool in = g->byCorners ? kn::layout::insideQuad(g->corners, pos)
                                     : std::abs(local.x) <= half.x + HANDLE * 0.5f && std::abs(local.y) <= half.y + HANDLE * 0.5f;
        if (corner < 0 && !turn && !in) continue;
        mEdit.panel = int(pi);
        mEdit.bubble = -1;
        mEdit.screen = true;
        mEdit.sCenter = g->center;
        mEdit.sSize = g->size;
        mEdit.sAngle = g->angle;
        mEdit.sCorners = g->corners;
        mEdit.sByCorners = g->byCorners;
        if (corner >= 0 || turn || g->byCorners) {
            mEdit.sCorner = glm::max(corner, 0);
            mEdit.edges = 0;
            mEdit.drag = corner >= 0 ? EditState::Drag::CORNER : turn ? EditState::Drag::TURN : EditState::Drag::MOVE;
            redraw();
            return;
        }
        int e = 0;
        if (std::abs(local.x + half.x) <= HANDLE) e |= L;
        if (std::abs(local.x - half.x) <= HANDLE) e |= R;
        if (std::abs(local.y + half.y) <= HANDLE) e |= T;
        if (std::abs(local.y - half.y) <= HANDLE) e |= B;
        mEdit.edges = e;
        mEdit.drag = e ? EditState::Drag::RESIZE : EditState::Drag::MOVE;
        redraw();
        return;
    }
    for (size_t pi = mCurrent.page.panels.size(); pi-- > 0;) {
        if (int v = nearVertex(pi); v >= 0) {
            grabVertex(pi, v);
            redraw();
            return;
        }
        auto r = panelRect(page, mCurrent.page.panels[pi]);
        const bool rect = mCurrent.page.panels[pi].quad.isRect();
        if (rect ? inside(r.pos, r.size, HANDLE * 0.5f) : inPoly(pi)) {
            grabPanel(pi);
            redraw();
            return;
        }
    }
    mEdit.panel = mEdit.bubble = -1;
    redraw();
}

void GameView::onPointerMove(glm::vec2 pos, const APointerMoveEvent& event) {
    AView::onPointerMove(pos, event);
    tiltDepthCard(pos, event.pointerIndex.isFinger());
    if (mInteract && !mEdit.on && !mInputLocked) interactMove(pos);
    mEdit.pointer = pos;
    editUpdateCursor();
    if (!mEdit.on || mEdit.drag == EditState::Drag::NONE || !editable()) return;
    if (!mEdit.moved && glm::distance(pos, mEdit.press) < 3.f) return;   // a click, not a drag
    if (!mEdit.moved) {
        mEdit.moved = true;
        editFreeze();   // first real change: the page goes manual
        if (mEdit.bubble >= 0) {
            // the box that was placed by the engine is now at its reference place
            const auto& ps = mCurrent.page.panels[size_t(mEdit.panel)];
            if (size_t(mEdit.bubble) < ps.bubbles.size()) mEdit.startAt = ps.bubbles[size_t(mEdit.bubble)].at.valueOr(kn::Point {});
        }
    }
    editDrag(pos, !AInput::isKeyDown(AInput::LALT) && !AInput::isKeyDown(AInput::RALT));
}

void GameView::editDrag(glm::vec2 pos, bool snap) {
    mEdit.guideX.clear();
    mEdit.guideY.clear();
    auto& page = mCurrent.page;
    const size_t pi = size_t(mEdit.panel);
    if (pi >= page.panels.size()) return;
    const auto screen = pageRect();
    const glm::vec2 delta = pos - mEdit.press;

    if (mEdit.drag == EditState::Drag::TAIL) {
        // ---- the end of a tail: a place of the panel, panel fractions
        if (mEdit.bubble < 0 || size_t(mEdit.bubble) >= page.panels[pi].bubbles.size()) return;
        const auto panel = panelRect(screen, page.panels[pi]);
        const glm::vec2 f = glm::clamp((pos - panel.pos) / panel.size, glm::vec2(0), glm::vec2(1));
        glm::vec2 v = f;
        if (snap) { v.x = std::round(f.x / 0.0125f) * 0.0125f; v.y = std::round(f.y / 0.0125f) * 0.0125f; }
        page.panels[pi].bubbles[size_t(mEdit.bubble)].tailAt = kn::Point { v.x, v.y };
        page.panels[pi].bubbles[size_t(mEdit.bubble)].noTail = false;   // a dragged tail is a tail: it kept «нет» and the source had both
        editInvalidate(pi, -2);
        return;
    }

    if (mEdit.drag == EditState::Drag::PAN) {
        // ---- the picture follows the pointer: the focus (the image point in the center of the panel) goes the other way
        auto& p = page.panels[pi];
        auto art = artLookup()(kn::ImageCache::key(p.bg, p.tone));
        if (!art) return;
        const auto r = panelRect(screen, p);
        const auto from = kn::layout::coverFit(r.pos, r.size, art->size, mEdit.startFocus, mEdit.startZoom);
        const glm::vec2 f = (r.pos + r.size * 0.5f - from.pos) / from.size;   // where the center really is (coverFit clamps)
        const glm::vec2 now = f - delta / from.size;
        editSetFrame(pi, { now.x, now.y }, mEdit.startZoom);
        return;
    }

    if (mEdit.bubble < 0 && mEdit.screen &&
        (mEdit.drag == EditState::Drag::CORNER || mEdit.drag == EditState::Drag::TURN ||
         (mEdit.drag == EditState::Drag::MOVE && mEdit.sByCorners))) {
        // ---- the screen by its corners: one corner, all of them turned around the middle, or all moved
        auto g = editScreenGeom(pi);
        if (!g) return;
        auto corners = mEdit.sCorners;
        if (mEdit.drag == EditState::Drag::CORNER) {
            corners[size_t(mEdit.sCorner)] += delta;
        } else if (mEdit.drag == EditState::Drag::TURN) {
            const glm::vec2 c = kn::layout::centerOf(mEdit.sCorners), from = mEdit.press - c, to = pos - c;
            float degrees = glm::degrees(std::atan2(to.y, to.x) - std::atan2(from.y, from.x));
            if (snap) degrees = std::round(degrees * 2.f) / 2.f;   // half-degree steps; Alt turns freely
            for (auto& v : corners) v = c + rotated(v - c, degrees);
        } else {
            for (auto& v : corners) v += delta;
        }
        kn::Quad q;
        for (size_t i = 0; i < 4; ++i) {
            const glm::vec2 f = (corners[i] - g->fit.pos) / g->fit.size;
            q.at(i) = kn::Point { f.x, f.y };
        }
        page.panels[pi].screenCorners = q;
        editInvalidate(pi, -1);
        return;
    }

    if (mEdit.bubble < 0 && mEdit.screen) {
        // ---- the screen of the art: a rectangle in the image, maybe turned; the work is done in its own axes
        auto g = editScreenGeom(pi);
        if (!g) return;
        auto& p = page.panels[pi];
        const auto panelBox = panelRect(screen, p);
        glm::vec2 center = mEdit.sCenter, size = mEdit.sSize;
        const glm::vec2 local = rotated(delta, -mEdit.sAngle);
        std::vector<float> xs { panelBox.pos.x, panelBox.pos.x + panelBox.size.x * 0.5f, panelBox.pos.x + panelBox.size.x },
            ys { panelBox.pos.y, panelBox.pos.y + panelBox.size.y * 0.5f, panelBox.pos.y + panelBox.size.y };
        const bool straight = mEdit.sAngle == 0.f && snap;   // a turned screen has no edges to line up with
        AOptional<float> hit;
        if (mEdit.drag == EditState::Drag::MOVE) {
            center += delta;
            if (straight) {
                // the left, the middle or the right of the screen onto a line
                float bestX = SNAP_PX, bestY = SNAP_PX, shiftX = 0, shiftY = 0;
                for (float t : xs) for (float e : { center.x - size.x * 0.5f, center.x, center.x + size.x * 0.5f }) {
                    if (std::abs(t - e) < bestX) { bestX = std::abs(t - e); shiftX = t - e; mEdit.guideX = { t }; }
                }
                for (float t : ys) for (float e : { center.y - size.y * 0.5f, center.y, center.y + size.y * 0.5f }) {
                    if (std::abs(t - e) < bestY) { bestY = std::abs(t - e); shiftY = t - e; mEdit.guideY = { t }; }
                }
                center += glm::vec2(shiftX, shiftY);
            }
        } else {
            glm::vec2 lo = -size * 0.5f, hi = size * 0.5f;
            if (mEdit.edges & L) lo.x += local.x;
            if (mEdit.edges & R) hi.x += local.x;
            if (mEdit.edges & T) lo.y += local.y;
            if (mEdit.edges & B) hi.y += local.y;
            glm::vec2 c0 = mEdit.sCenter;
            if (straight) {
                // the dragged edges onto the lines of the panel (in view px, the screen is not turned)
                if (mEdit.edges & L) { lo.x = snapTo(c0.x + lo.x, xs, SNAP_PX, hit) - c0.x; if (hit) mEdit.guideX.push_back(*hit); }
                if (mEdit.edges & R) { hi.x = snapTo(c0.x + hi.x, xs, SNAP_PX, hit) - c0.x; if (hit) mEdit.guideX.push_back(*hit); }
                if (mEdit.edges & T) { lo.y = snapTo(c0.y + lo.y, ys, SNAP_PX, hit) - c0.y; if (hit) mEdit.guideY.push_back(*hit); }
                if (mEdit.edges & B) { hi.y = snapTo(c0.y + hi.y, ys, SNAP_PX, hit) - c0.y; if (hit) mEdit.guideY.push_back(*hit); }
            }
            if (mEdit.edges & L) lo.x = glm::min(lo.x, hi.x - 12.f);
            if (mEdit.edges & R) hi.x = glm::max(hi.x, lo.x + 12.f);
            if (mEdit.edges & T) lo.y = glm::min(lo.y, hi.y - 12.f);
            if (mEdit.edges & B) hi.y = glm::max(hi.y, lo.y + 12.f);
            size = hi - lo;
            center = c0 + rotated((lo + hi) * 0.5f, mEdit.sAngle);
        }
        const glm::vec2 corner = center - size * 0.5f;
        p.screenArea = kn::Rect { (corner.x - g->fit.pos.x) / g->fit.size.x, (corner.y - g->fit.pos.y) / g->fit.size.y,
                                  size.x / g->fit.size.x, size.y / g->fit.size.y };
        editInvalidate(pi, -1);
        return;
    }

    if (mEdit.bubble < 0 && mEdit.drag == EditState::Drag::VERTEX) {
        // ---- a corner of a polygon panel: the vertex goes where the pointer is, the rectangle is the box of the four
        auto& p = page.panels[pi];
        const glm::vec2 inner = editInner();
        const glm::vec2 d = delta / inner;
        const float outer = screen.size.x * 0.045f;
        std::array<glm::vec2, 4> abs;
        for (size_t i = 0; i < 4; ++i) {
            abs[i] = glm::vec2(mEdit.startRect.x, mEdit.startRect.y) +
                     glm::vec2(mEdit.startQuad[i].x, mEdit.startQuad[i].y) * glm::vec2(mEdit.startRect.w, mEdit.startRect.h);
        }
        std::vector<float> xs { 0.f, 1.f }, ys { 0.f, 1.f };
        for (float g = 0; g <= 1.0001f; g += PANEL_GRID) {
            xs.push_back(g);
            ys.push_back(g);
        }
        for (size_t i = 0; i < page.panels.size(); ++i) {
            if (i == pi) continue;
            const auto& o = page.panels[i];
            for (size_t k = 0; k < 4; ++k) {
                xs.push_back(o.rect.x + o.quad[k].x * o.rect.w);
                ys.push_back(o.rect.y + o.quad[k].y * o.rect.h);
            }
        }
        for (size_t k = 0; k < 4; ++k) {
            if (k == size_t(mEdit.vertex)) continue;
            xs.push_back(abs[k].x);
            ys.push_back(abs[k].y);
        }
        glm::vec2 v = abs[size_t(mEdit.vertex)] + d;
        AOptional<float> hx, hy;
        v.x = snapTo(v.x, xs, snap ? SNAP_PX / inner.x : 0.f, hx);
        v.y = snapTo(v.y, ys, snap ? SNAP_PX / inner.y : 0.f, hy);
        if (hx) mEdit.guideX.push_back(screen.pos.x + outer + *hx * inner.x);
        if (hy) mEdit.guideY.push_back(screen.pos.y + outer + *hy * inner.y);
        abs[size_t(mEdit.vertex)] = glm::clamp(v, glm::vec2(0), glm::vec2(1));
        glm::vec2 lo = abs[0], hi = abs[0];
        for (const auto& a : abs) {
            lo = glm::min(lo, a);
            hi = glm::max(hi, a);
        }
        if (hi.x - lo.x < MIN_PANEL || hi.y - lo.y < MIN_PANEL) return;   // collapsed: keep the last good shape
        p.rect = { lo.x, lo.y, hi.x - lo.x, hi.y - lo.y };
        for (size_t i = 0; i < 4; ++i) {
            glm::vec2 q = (abs[i] - lo) / (hi - lo);
            p.quad.at(i) = kn::Point { q.x, q.y };
        }
        mEdit.touched.reshaped.insert(pi);
        editInvalidate(pi, -1);
        return;
    }

    if (mEdit.bubble < 0) {
        // ---- a panel: page fractions
        auto& p = page.panels[pi];
        const glm::vec2 inner = editInner();
        const glm::vec2 d = delta / inner;
        const float outer = screen.size.x * 0.045f;
        auto guideX = [&](float f) { mEdit.guideX.push_back(screen.pos.x + outer + f * inner.x); };
        auto guideY = [&](float f) { mEdit.guideY.push_back(screen.pos.y + outer + f * inner.y); };
        std::vector<float> xs { 0.f, 1.f }, ys { 0.f, 1.f };
        for (float g = 0; g <= 1.0001f; g += PANEL_GRID) {
            xs.push_back(g);
            ys.push_back(g);
        }
        for (size_t i = 0; i < page.panels.size(); ++i) {
            if (i == pi) continue;
            const auto& o = page.panels[i].rect;
            xs.insert(xs.end(), { o.x, o.x + o.w });
            ys.insert(ys.end(), { o.y, o.y + o.h });
        }
        const float limX = snap ? SNAP_PX / inner.x : 0.f, limY = snap ? SNAP_PX / inner.y : 0.f;
        kn::Rect r = mEdit.startRect;
        AOptional<float> hit;
        if (mEdit.drag == EditState::Drag::MOVE) {
            r.x += d.x;
            r.y += d.y;
            // the edge (left or right) that is closer to a target decides
            float bx = r.x, by = r.y;
            AOptional<float> hl, hr, ht, hb;
            float sl = snapTo(r.x, xs, limX, hl), sr = snapTo(r.x + r.w, xs, limX, hr) - r.w;
            if (hl && (!hr || std::abs(sl - r.x) <= std::abs(sr - r.x))) { bx = sl; guideX(*hl); }
            else if (hr) { bx = sr; guideX(*hr); }
            float st = snapTo(r.y, ys, limY, ht), sb = snapTo(r.y + r.h, ys, limY, hb) - r.h;
            if (ht && (!hb || std::abs(st - r.y) <= std::abs(sb - r.y))) { by = st; guideY(*ht); }
            else if (hb) { by = sb; guideY(*hb); }
            r.x = glm::clamp(bx, 0.f, 1.f - r.w);
            r.y = glm::clamp(by, 0.f, 1.f - r.h);
        } else {
            float left = r.x, right = r.x + r.w, top = r.y, bottom = r.y + r.h;
            if (mEdit.edges & L) { left = snapTo(left + d.x, xs, limX, hit); if (hit) guideX(*hit); }
            if (mEdit.edges & R) { right = snapTo(right + d.x, xs, limX, hit); if (hit) guideX(*hit); }
            if (mEdit.edges & T) { top = snapTo(top + d.y, ys, limY, hit); if (hit) guideY(*hit); }
            if (mEdit.edges & B) { bottom = snapTo(bottom + d.y, ys, limY, hit); if (hit) guideY(*hit); }
            left = glm::clamp(left, 0.f, 1.f);
            right = glm::clamp(right, 0.f, 1.f);
            top = glm::clamp(top, 0.f, 1.f);
            bottom = glm::clamp(bottom, 0.f, 1.f);
            if (mEdit.edges & L) left = glm::min(left, right - MIN_PANEL);
            if (mEdit.edges & R) right = glm::max(right, left + MIN_PANEL);
            if (mEdit.edges & T) top = glm::min(top, bottom - MIN_PANEL);
            if (mEdit.edges & B) bottom = glm::max(bottom, top + MIN_PANEL);
            r = { left, top, right - left, bottom - top };
        }
        p.rect = r;
        mEdit.touched.reshaped.insert(pi);
        // a panel that only moves keeps its text; resized, the lines wrap differently
        editInvalidate(pi, mEdit.drag == EditState::Drag::MOVE ? -2 : -1);
        return;
    }

    // ---- a text box: panel fractions
    auto& p = page.panels[pi];
    const size_t bi = size_t(mEdit.bubble);
    if (bi >= p.bubbles.size()) return;
    auto& b = p.bubbles[bi];
    const auto panel = panelRect(screen, p);
    const glm::vec2 d = delta / panel.size;
    const glm::vec2 half = mEdit.startBox / panel.size * 0.5f;   // half of the box in panel fractions
    auto guideX = [&](float f) { mEdit.guideX.push_back(panel.pos.x + f * panel.size.x); };
    auto guideY = [&](float f) { mEdit.guideY.push_back(panel.pos.y + f * panel.size.y); };
    const float limX = snap ? SNAP_PX / panel.size.x : 0.f, limY = snap ? SNAP_PX / panel.size.y : 0.f;

    if (mEdit.drag == EditState::Drag::MOVE) {
        // targets for the left edge, the center and the right edge of the box
        std::vector<float> xs { 0.5f, 0.03f + half.x, 0.97f - half.x }, ys { 0.5f, 0.03f + half.y, 0.97f - half.y };
        std::vector<float> lines, hlines;   // positions of other boxes' edges and centers
        for (size_t j = 0; j < p.bubbles.size(); ++j) {
            if (j == bi) continue;
            auto o = editBubbleRect(pi, j);
            if (o.size.x <= 0) continue;
            glm::vec2 c = (o.pos + o.size * 0.5f - panel.pos) / panel.size, oh = o.size / panel.size * 0.5f;
            xs.insert(xs.end(), { c.x, c.x - oh.x + half.x, c.x + oh.x - half.x });
            ys.insert(ys.end(), { c.y, c.y - oh.y + half.y, c.y + oh.y - half.y });
        }
        for (float g = 0; g <= 1.0001f; g += BUBBLE_GRID) {
            xs.push_back(g);
            ys.push_back(g);
        }
        float x = mEdit.startAt.x + d.x, y = mEdit.startAt.y + d.y;
        AOptional<float> hx, hy;
        x = snapTo(x, xs, limX, hx);
        y = snapTo(y, ys, limY, hy);
        if (hx) guideX(*hx);
        if (hy) guideY(*hy);
        // a box may hang over the edge of the page (as in manga): its center only has to stay near the page
        const float mx = screen.size.x * 0.05f, my = screen.size.y * 0.05f;
        const float loX = (screen.pos.x - mx - panel.pos.x) / panel.size.x, hiX = (screen.pos.x + screen.size.x + mx - panel.pos.x) / panel.size.x;
        const float loY = (screen.pos.y - my - panel.pos.y) / panel.size.y, hiY = (screen.pos.y + screen.size.y + my - panel.pos.y) / panel.size.y;
        b.at = kn::Point { glm::clamp(x, loX, hiX), glm::clamp(y, loY, hiY) };
    } else {
        // the box grows around its center: the dragged edge is `half` away from it
        const float cx = b.at ? b.at->x : 0.5f;
        float edge = (pos.x - panel.pos.x) / panel.size.x;
        float halfW = std::abs(edge - cx);
        float w = halfW * 2.f;
        std::vector<float> ws;
        for (float g = MIN_WIDTH; g <= 1.0001f; g += BUBBLE_GRID) ws.push_back(g);
        AOptional<float> hit;
        w = snapTo(w, ws, snap ? SNAP_PX * 2.f / panel.size.x : 0.f, hit);
        w = glm::clamp(w, MIN_WIDTH, 0.98f);
        if (hit) {
            guideX(cx - w * 0.5f);
            guideX(cx + w * 0.5f);
        }
        b.width = w;
    }
    editInvalidate(pi, mEdit.drag == EditState::Drag::MOVE ? -2 : int(bi));
}

void GameView::adoptEdit(const kn::edit::PageEdit& edit) {
    auto& page = mCurrent.page;
    if (page.panels.size() != edit.panelCount) return;
    for (const auto& p : edit.panels) {
        auto& panel = page.panels[p.panel];
        if (p.reshaped) {
            panel.rect = p.rect;
            panel.quad = p.quad;
        }
        if (p.focus) panel.focus = *p.focus;
        if (p.zoom) panel.zoom = *p.zoom;
    }
    for (const auto& sc : edit.screens) {
        auto& panel = page.panels[sc.panel];
        if (sc.corners) panel.screenCorners = sc.corners;
        else panel.screenArea = sc.area;
    }
    auto box = [&](size_t pi, size_t seq) -> AOptional<std::vector<kn::Bubble>::iterator> {
        auto& bubbles = page.panels[pi].bubbles;
        auto it = std::ranges::find(bubbles, seq, &kn::Bubble::seq);
        if (it == bubbles.end()) return std::nullopt;
        return it;
    };
    for (const auto& e : edit.bubbles) {
        auto it = box(e.panel, e.seq);
        if (!it) continue;
        auto& b = **it;
        b.at = e.at;
        b.width = e.width;
        if (e.kind) b.kind = *e.kind;
        b.target = e.target;
        b.noTail = e.noTail;
        b.tailAt = e.tailAt;
        if (e.join) b.join = *e.join;
    }
    for (const auto& d : edit.deletions) {
        if (const auto* what = std::get_if<kn::edit::Deletion::Box>(&d.what)) {
            if (auto it = box(what->panel, what->seq)) page.panels[what->panel].bubbles.erase(*it);
            continue;
        }
        const auto& cue = std::get<kn::edit::Deletion::Cue>(d.what);
        std::erase_if(page.cues, [&](const kn::Cue& c) { return c.id == cue.id && c.seq == cue.seq; });
    }
    mCurrent.layouts.clear();
    mBubbleAnims.clear();
    redraw();
}

void GameView::editCommit() {
    auto edit = kn::edit::pageEditOf(mCurrent.page, std::exchange(mEdit.touched, {}));
    edit.deletions = std::exchange(mEdit.deletions, {});
    emit pageEdited(std::move(edit));
}

void GameView::drawEditOverlay(IRenderer& render) {
    if (!editable()) {
        editStatusLine = {};
        return;
    }
    const auto page = pageRect();
    auto line = [&](glm::vec2 pos, glm::vec2 size, AColor color, float w) {
        strokeRect(render, ASolidBrush { color }, pos, size, w);
    };
    auto handle = [&](glm::vec2 c, AColor color, float size = HANDLE) {
        render.rectangle(ASolidBrush { AColor::WHITE }, c - glm::vec2(size * 0.5f + 1), glm::vec2(size + 2));
        render.rectangle(ASolidBrush { color }, c - glm::vec2(size * 0.5f - 1), glm::vec2(size - 2));
    };
    const AColor panelColor(0.1f, 0.7f, 1.f, 0.9f), bubbleColor(1.f, 0.35f, 0.75f, 0.9f), selColor(1.f, 0.6f, 0.1f, 1.f);
    for (size_t pi = 0; pi < mCurrent.page.panels.size(); ++pi) {
        const auto& p = mCurrent.page.panels[pi];
        auto r = panelRect(page, p);
        const bool sel = mEdit.panel == int(pi) && mEdit.bubble < 0 && !mEdit.screen;
        const auto quad = quadPoints(r.pos, r.size, p.quad);
        if (p.quad.isRect()) line(r.pos, r.size, sel ? selColor : panelColor, sel ? 3.f : 1.f);
        else strokeQuad(render, ASolidBrush { sel ? selColor : panelColor }, quad, sel ? 3.f : 1.f);
        if (sel) {
            // the squares at the corners are the vertices of the polygon; the small ones in the middle of the sides
            // of the box resize it
            if (!p.quad.isRect()) line(r.pos, r.size, AColor(selColor.r, selColor.g, selColor.b, 0.35f), 1.f);
            for (glm::vec2 m : { glm::vec2(0.f, 0.5f), glm::vec2(1.f, 0.5f), glm::vec2(0.5f, 0.f), glm::vec2(0.5f, 1.f) }) {
                handle(r.pos + r.size * m, selColor, HANDLE * 0.7f);
            }
            for (const auto& v : quad) handle(v, selColor, HANDLE + 3.f);
        }
        if (auto g = editScreenGeom(pi)) {
            const bool ssel = mEdit.panel == int(pi) && mEdit.bubble < 0 && mEdit.screen;
            const auto& corners = g->corners;
            const AColor screenColor(0.2f, 1.f, 0.7f, 0.95f);
            strokeQuad(render, ASolidBrush { ssel ? selColor : screenColor }, corners, ssel ? 3.f : 1.f);
            if (ssel) {
                // the corners go into perspective; the sides resize a screen that is still a rectangle
                for (const auto& v : corners) handle(v, selColor, HANDLE + 3.f);
                if (!g->byCorners) {
                    for (size_t i = 0; i < 4; ++i) handle((corners[i] + corners[(i + 1) % 4]) * 0.5f, selColor, HANDLE * 0.7f);
                }
                // the round handle on a stem out of the top edge turns it
                const glm::vec2 top = (corners[0] + corners[1]) * 0.5f, knob = g->turnHandle();
                const glm::vec2 dir = knob - top;
                const float len = glm::length(dir);
                if (len > 0) {
                    const glm::vec2 n = glm::vec2(-dir.y, dir.x) / len;
                    strokeQuad(render, ASolidBrush { selColor }, { top - n, knob - n, knob + n, top + n }, 1.f);
                }
                render.roundedRectangle(ASolidBrush { AColor::WHITE }, knob - glm::vec2(HANDLE * 0.5f + 1.5f), glm::vec2(HANDLE + 3.f), HANDLE * 0.5f + 1.5f);
                render.roundedRectangle(ASolidBrush { selColor }, knob - glm::vec2(HANDLE * 0.5f), glm::vec2(HANDLE), HANDLE * 0.5f);
            }
        }
        for (size_t bi = 0; bi < p.bubbles.size(); ++bi) {
            auto b = editBubbleRect(pi, bi);
            if (b.size.x <= 0) continue;
            const bool bsel = mEdit.panel == int(pi) && mEdit.bubble == int(bi);
            line(b.pos, b.size, bsel ? selColor : bubbleColor, bsel ? 3.f : 1.f);
            if (bsel && p.bubbles[bi].kind != kn::BubbleKind::SFX) {
                handle(b.pos + glm::vec2(0, b.size.y * 0.5f), selColor);
                handle(b.pos + glm::vec2(b.size.x, b.size.y * 0.5f), selColor);
            }
        }
    }
    for (float x : mEdit.guideX) render.rectangle(ASolidBrush { AColor(1.f, 0.2f, 0.2f, 0.9f) }, { x - 0.5f, page.pos.y }, { 1.f, page.size.y });
    for (float y : mEdit.guideY) render.rectangle(ASolidBrush { AColor(1.f, 0.2f, 0.2f, 0.9f) }, { page.pos.x, y - 0.5f }, { page.size.x, 1.f });

    // the end of the tail of the selected text box: a handle to drag
    if (auto tail = editTailHandle()) {
        const auto& p = mCurrent.page.panels[size_t(mEdit.panel)];
        auto box = editBubbleRect(size_t(mEdit.panel), size_t(mEdit.bubble));
        const bool manual = p.bubbles[size_t(mEdit.bubble)].tailAt.hasValue();
        const AColor tailColor = manual ? AColor(1.f, 0.2f, 0.2f, 1.f) : AColor(1.f, 0.85f, 0.1f, 1.f);
        // a thread from the box to the handle
        const glm::vec2 from = box.pos + box.size * 0.5f, d = *tail - from;
        const float len = glm::length(d);
        for (float t = 0; len > 1.f && t < len; t += 6.f) {
            render.rectangle(ASolidBrush { tailColor }, from + d * (t / len) - glm::vec2(1), glm::vec2(2));
        }
        handle(*tail, tailColor, HANDLE + 5.f);
    }

    // the panels and the strips around the page are AUI views (ui::EditSidebar, ui::EditToolbar): they only need the data
    editRows = editList();
    editToolbarRows = editToolbar();
    editToggleRows = editToggleList();

    editStatusLine = editStatusText();
}
