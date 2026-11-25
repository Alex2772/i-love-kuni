#include "PanelOrder.h"

#include <algorithm>

namespace kn::layout {

namespace {
constexpr float EPS = 0.005f;   // panels are laid edge to edge: touching is not overlapping

AString describe(const Rect& r) {
    return "{ " + AString::number(r.x) + ", " + AString::number(r.y) + ", " + AString::number(r.w) + ", " +
           AString::number(r.h) + " }";
}
}   // namespace

bool panelReadsAfter(const Rect& a, const Rect& b) {
    const float shared = std::min(a.y + a.h, b.y + b.h) - std::max(a.y, b.y);
    if (shared > EPS) return b.x + b.w <= a.x + EPS;   // one row: strictly to the left
    return b.y >= a.y + a.h - EPS;                      // rows: strictly below
}

Rect panelCore(const Panel& p) {
    if (p.clear) {
        // its edge may lie over the neighbour: only the inner part keeps the order
        const float dx = std::min(CLEAR_OVERLAP, p.rect.w * 0.5f), dy = std::min(CLEAR_OVERLAP, p.rect.h * 0.5f);
        return { p.rect.x + dx, p.rect.y + dy, p.rect.w - 2 * dx, p.rect.h - 2 * dy };
    }
    if (p.quad.isRect()) return p.rect;
    // the biggest upright rectangle inside the corners: a slanted gutter makes the boxes of two neighbours overlap,
    // the panels themselves don't
    auto x = [&](Point q) { return p.rect.x + q.x * p.rect.w; };
    auto y = [&](Point q) { return p.rect.y + q.y * p.rect.h; };
    const float x0 = std::max(x(p.quad.tl), x(p.quad.bl)), x1 = std::min(x(p.quad.tr), x(p.quad.br));
    const float y0 = std::max(y(p.quad.tl), y(p.quad.tr)), y1 = std::min(y(p.quad.bl), y(p.quad.br));
    const float cx = (x0 + x1) * 0.5f, cy = (y0 + y1) * 0.5f;
    return { x1 > x0 ? x0 : cx, y1 > y0 ? y0 : cy, std::max(0.f, x1 - x0), std::max(0.f, y1 - y0) };
}

AString panelOrderError(const std::vector<Panel>& panels) {
    for (size_t i = 0; i < panels.size(); ++i) {
        for (size_t j = i + 1; j < panels.size(); ++j) {
            if (!panelReadsAfter(panelCore(panels[i]), panelCore(panels[j]))) {
                return "panel #" + AString::number(j) + " " + describe(panels[j].rect) + " (" + panels[j].bg +
                       ") is read before panel #" + AString::number(i) + " " + describe(panels[i].rect) + " (" +
                       panels[i].bg + ")";
            }
        }
    }
    return {};
}

}   // namespace kn::layout
