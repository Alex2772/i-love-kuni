#include <algorithm>
#include "BubblePlacer.h"

#include <cmath>
#include <limits>

namespace kn::layout {

float overlap(const Box& a, const Box& b) {
    glm::vec2 lo = glm::max(a.pos, b.pos), hi = glm::min(a.pos + a.size, b.pos + b.size);
    glm::vec2 d = glm::max(hi - lo, glm::vec2(0));
    return d.x * d.y;
}

namespace {

bool level(const Box& a, const Box& b, float tolerance) {
    const float shorter = glm::min(a.size.y, b.size.y);
    if (std::abs(a.top() - b.top()) < shorter * tolerance) return true;
    // a small box beside a tall one: it sits inside the tall one's height, so the eye sees one row (screenshot
    // 16-51-50: «И он.» lower than, but inside the span of, the box to its left, shown after it)
    const float shared = glm::min(a.bottom(), b.bottom()) - glm::max(a.top(), b.top());
    return shared > shorter * 0.9f;
}

}   // namespace

std::vector<size_t> readingOrder(const std::vector<Box>& boxes, float tolerance) {
    std::vector<size_t> rest(boxes.size()), order;
    for (size_t i = 0; i < rest.size(); ++i) rest[i] = i;
    order.reserve(boxes.size());
    while (!rest.empty()) {
        // the highest box starts the row (ties: the right one)
        size_t top = 0;
        for (size_t k = 1; k < rest.size(); ++k) {
            const auto &a = boxes[rest[k]], &b = boxes[rest[top]];
            if (a.top() < b.top() || (a.top() == b.top() && a.center().x > b.center().x)) top = k;
        }
        // of the boxes level with it, the rightmost one is read first
        size_t next = top;
        for (size_t k = 0; k < rest.size(); ++k) {
            const auto &a = boxes[rest[k]], &b = boxes[rest[next]];
            if (!level(a, boxes[rest[top]], tolerance)) continue;
            if (a.center().x > b.center().x || (a.center().x == b.center().x && a.top() < b.top())) next = k;
        }
        order.push_back(rest[next]);
        rest.erase(rest.begin() + long(next));
    }
    return order;
}

namespace {

/// readingOrder(boxes) == 0, 1, 2, ... without building it: if every step took the next box in script order, the
/// boxes left are exactly the tail. `at(i)` gives box i. Hot: the placer asks this for every grid candidate.
template <typename At>
bool inOrderBy(size_t n, At at, float tolerance) {
    for (size_t s = 0; s + 1 < n; ++s) {
        size_t top = s;
        for (size_t k = s + 1; k < n; ++k) {
            const Box &a = at(k), &b = at(top);
            if (a.top() < b.top() || (a.top() == b.top() && a.center().x > b.center().x)) top = k;
        }
        size_t next = top;
        for (size_t k = s; k < n; ++k) {
            const Box &a = at(k), &b = at(next);
            if (!level(a, at(top), tolerance)) continue;
            if (a.center().x > b.center().x || (a.center().x == b.center().x && a.top() < b.top())) next = k;
        }
        if (next != s) return false;
    }
    return true;
}

}   // namespace

bool readsInScriptOrder(const std::vector<Box>& boxes, float tolerance) {
    return inOrderBy(boxes.size(), [&](size_t i) -> const Box& { return boxes[i]; }, tolerance);
}

bool readsAfter(const Box& a, const Box& b) {
    return inOrderBy(2, [&](size_t i) -> const Box& { return i == 0 ? a : b; }, LEVEL);
}

namespace {

/// The ordered (read) boxes of a panel, in script order.
std::vector<Box> orderedBoxes(const std::vector<Placed>& placed) {
    std::vector<Box> boxes;
    for (const auto& p : placed) {
        if (p.ordered) boxes.push_back(p.box);
    }
    return boxes;
}

/// `boxes` + `next` + `after` are read in script order.
bool readsNext(const std::vector<Box>& boxes, const Box& next, const Box* after = nullptr, float tolerance = LEVEL) {
    const size_t n = boxes.size();
    return inOrderBy(
        n + 1 + (after ? 1 : 0),
        [&](size_t i) -> const Box& { return i < n ? boxes[i] : i == n ? next : *after; }, tolerance);
}

/// Where one more box could go after the placed ones (SFX don't count): grid positions, checked once per placement.
std::vector<Box> nextSlots(const PanelSpace& panel, const std::vector<Box>& ordered, glm::vec2 size) {
    const int steps = 12;
    glm::vec2 lo(panel.margin * 0.5f), hi = glm::max(lo, panel.size - size - panel.margin * 0.5f);
    std::vector<Box> slots;
    for (int iy = 0; iy <= steps; ++iy) {
        for (int ix = 0; ix <= steps; ++ix) {
            Box c { glm::mix(lo, hi, glm::vec2(ix, iy) / float(steps)), size };
            const bool passed = std::any_of(ordered.begin(), ordered.end(), [&](const Box& e) { return inPassedZone(e, c, passedEdge(panel.size.x)); });
            if (readsNext(ordered, c) && !passed) slots.push_back(c);
        }
    }
    return slots;
}

}   // namespace

glm::vec4 spotRegion(Spot spot) {
    constexpr float T = 1.f / 3.f;
    switch (spot) {
        case Spot::AUTO: break;
        case Spot::TOP_RIGHT: return { 2 * T, 0, T, T };
        case Spot::TOP: return { T, 0, T, T };
        case Spot::TOP_LEFT: return { 0, 0, T, T };
        case Spot::RIGHT: return { 2 * T, T, T, T };
        case Spot::CENTER: return { T, T, T, T };
        case Spot::LEFT: return { 0, T, T, T };
        case Spot::BOTTOM_RIGHT: return { 2 * T, 2 * T, T, T };
        case Spot::BOTTOM: return { T, 2 * T, T, T };
        case Spot::BOTTOM_LEFT: return { 0, 2 * T, T, T };
    }
    return { 0, 0, 1, 1 };
}

namespace {
bool ordered(const Request& r) { return r.kind != BubbleKind::SFX; }
}   // namespace

namespace {
}   // namespace

glm::vec2 place(const PanelSpace& panel, const std::vector<Placed>& placed, const Request& r) {
    const glm::vec2 size = glm::min(r.size, panel.size);
    if (r.at) return *r.at - size * 0.5f;

    const float area = glm::max(1.f, size.x * size.y);
    const float diag = glm::length(panel.size);
    const float m = panel.margin;
    const bool isOrdered = r.kind != BubbleKind::SFX;
    const Placed* prev = nullptr;
    for (const auto& p : placed) {
        if (p.ordered) prev = &p;
    }

    const bool spot = r.spot != Spot::AUTO;
    const std::vector<Box> before = orderedBoxes(placed);
    // the next line is unknown yet: assume it is a bit bigger than this one. A spot is the author's choice: no guess
    const auto slots = isOrdered && !spot
                           ? nextSlots(panel, before,
                                   glm::min(glm::max(size * glm::vec2(1.f, 1.5f), panel.size * glm::vec2(0.26f, 0.4f)),
                                            panel.size))
                           : std::vector<Box> {};
    const glm::vec4 region = spotRegion(r.spot);
    auto score = [&](glm::vec2 pos) {
        Box c { pos, size };
        float cost = 0;
        if (isOrdered) {
            // the rule, not a preference: a bubble read before an earlier line breaks the dialogue. A stricter and a
            // laxer reader must agree too, or the order depends on how the player's eye moves
            if (!readsNext(before, c)) cost += 1000.f;
            if (std::any_of(before.begin(), before.end(), [&](const Box& e) { return inPassedZone(e, c, passedEdge(panel.size.x)); })) cost += 1000.f;
            if (!readsNext(before, c, nullptr, LEVEL * 0.6f)) cost += 300.f;
            if (!readsNext(before, c, nullptr, LEVEL * 1.4f)) cost += 300.f;
            if (spot) {
                // the author's place: no guesses about the room for the next lines
            } else if (cost == 0) {
                // a dead end is a broken order one line later: leave a place for the next one (same size)
                bool room = false;
                // (slots are read after the earlier lines already; pairwise is enough for a guess)
                for (const auto& slot : slots) {
                    if (readsAfter(c, slot) && !inPassedZone(c, slot, passedEdge(panel.size.x))) {
                        room = true;
                        break;
                    }
                }
                if (!room) cost += 100.f;
            }
        }
        for (const auto& a : panel.avoid) {
            // even a corner on a face or on screen text is bad: a flat fee, then by area
            if (float o = overlap(c, a); o > 0) cost += 2.f + o / area * 10.f;
        }
        for (const auto& p : placed) {
            Box padded { p.box.pos - m * 0.4f, p.box.size + m * 0.8f };
            if (float o = overlap(c, padded); o > 0) cost += 5.f + o / area * 60.f;
        }
        if (spot) {
            // outside the requested third: more than any taste below, less than covering a face or a bubble
            glm::vec2 f = c.center() / panel.size;
            glm::vec2 out = glm::max(glm::vec2(region.x, region.y) - f, glm::vec2(0)) +
                            glm::max(f - glm::vec2(region.x + region.z, region.y + region.w), glm::vec2(0));
            if (float d = glm::length(out); d > 0) cost += 30.f + d * 40.f;
        }
        if (r.kind == BubbleKind::SFX) return cost + glm::length(c.center() - panel.size * 0.5f) / diag;

        // higher is better: the next lines need room below. Leaving no room for one more row is a dead end:
        // the next line could only go above, out of order
        cost += pos.y / panel.size.y * 3.f;
        if (panel.size.y - c.bottom() < size.y * 2.f + m) cost += 8.f;   // room for two more rows
        if (prev) {
            // close to where the eye is: under the previous bubble or left of it
            glm::vec2 from { prev->box.center().x, prev->box.bottom() };
            cost += glm::length(c.center() - from) / diag * 0.6f;
            // a bubble left of the previous one continues its row: tops aligned, or a shorter one read earlier
            // ends up lower than a taller one read after it
            if (c.center().x < prev->box.center().x) cost += std::abs(c.top() - prev->box.top()) / panel.size.y * 4.f;
        } else {
            // the page starts at the top-right corner
            cost += (panel.size.x - pos.x - size.x) / panel.size.x * 0.5f;
        }
        if (r.kind == BubbleKind::NARRATION) {
            float edge = glm::min(glm::min(pos.x, panel.size.x - pos.x - size.x),
                                  glm::min(pos.y, panel.size.y - pos.y - size.y));
            cost += glm::max(0.f, edge) / panel.size.y * 1.5f;
        } else if (r.head) {
            float want = glm::length(size) * 0.5f + m * 2.f;
            cost += std::abs(glm::length(c.center() - *r.head) - want) / diag * 2.f;
        }
        return cost;
    };

    const int steps = 24;
    glm::vec2 lo(m * 0.5f), hi = glm::max(lo, panel.size - size - m * 0.5f);
    float best = std::numeric_limits<float>::infinity();
    glm::vec2 bestPos = lo;
    for (int iy = 0; iy <= steps; ++iy) {
        for (int ix = 0; ix <= steps; ++ix) {
            glm::vec2 pos = glm::mix(lo, hi, glm::vec2(ix, iy) / float(steps));
            if (float c = score(pos); c < best) {   // the first of equals wins: deterministic
                best = c;
                bestPos = pos;
            }
        }
    }
    return bestPos;
}

bool inReadingOrder(const std::vector<Placed>& placed) { return readsInScriptOrder(orderedBoxes(placed)); }

void append(const PanelSpace& panel, std::vector<Placed>& placed, const Request& r) {
    glm::vec2 size = glm::min(r.size, panel.size);
    placed.push_back({ { place(panel, placed, r), size }, r.kind, ordered(r) });
}

}   // namespace kn::layout
