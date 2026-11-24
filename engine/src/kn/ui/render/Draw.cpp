#include "Draw.h"
#include "kn/Lang.h"
#include "kn/layout/BubbleText.h"

#include <AUI/Render/RenderHints.h>
#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>

#include <cmath>
#include <numbers>
#include <utility>

namespace kn::draw {

float secs(std::chrono::steady_clock::duration d) { return std::chrono::duration<float>(d).count(); }

float easeOutCubic(float t) { return 1.f - std::pow(1.f - glm::clamp(t, 0.f, 1.f), 3.f); }

float easeOutBack(float t) {
    t = glm::clamp(t, 0.f, 1.f);
    const float c1 = 1.70158f, c3 = c1 + 1.f;
    return 1.f + c3 * std::pow(t - 1.f, 3.f) + c1 * std::pow(t - 1.f, 2.f);
}

/// Deterministic hash so procedural fx don't flicker between frames.
float rnd(size_t seed, size_t i) {
    uint32_t x = uint32_t(seed * 2654435761u) ^ uint32_t(i * 2246822519u + 0x9e3779b9u);
    x ^= x >> 15;
    x *= 0x2c1b3c6du;
    x ^= x >> 12;
    x *= 0x297a2d39u;
    x ^= x >> 15;
    return float(x & 0xffffff) / float(0xffffff);
}

namespace {

constexpr std::u32string_view VOWELS = U"аеёиоуыэюяАЕЁИОУЫЭЮЯaeiouyAEIOUY";
constexpr std::u32string_view SIGNS = U"йьъЙЬЪ";   // never start the carried part

constexpr bool isVowel(char32_t c) { return VOWELS.find(c) != std::u32string_view::npos; }
constexpr bool isLetter(char32_t c) {
    return (c >= U'а' && c <= U'я') || (c >= U'А' && c <= U'Я') || c == U'ё' || c == U'Ё' || (c >= U'a' && c <= U'z') ||
           (c >= U'A' && c <= U'Z');
}

constexpr size_t letters(std::u32string_view s) { return size_t(std::ranges::count_if(s, isLetter)); }
constexpr bool hasVowel(std::u32string_view s) { return std::ranges::any_of(s, isVowel); }

}   // namespace

float textWidth(const AFontStyle& fs, AStringView text) {
    const auto spaces = std::ranges::count(text.bytes(), ' ');
    const float measured = float(fs.getWidth(text));
    if (spaces == 0) return measured;
    auto& space = fs.font->getCharacter(fs.getFontEntry(), U' ');
    const float spaceWidth = float(fs.getSpaceWidth());
    const float drawn = space.empty() ? space.emptyAdvance(spaceWidth) : space.horizontal.advance;
    // never narrower than getWidth: where the font's space is the narrower one (the manga font, 6 px vs 7) the old
    // measure is kept, so bubble boxes laid out by hand do not grow onto one line and off the panel
    return measured + float(spaces) * glm::max(drawn - spaceWidth, 0.f);
}

namespace {

constexpr bool isConsonant(char32_t c) { return isLetter(c) && !isVowel(c) && SIGNS.find(c) == std::u32string_view::npos; }

constexpr char32_t lower(char32_t c) {
    if (c >= U'А' && c <= U'Я') return c + (U'а' - U'А');
    if (c >= U'A' && c <= U'Z') return c + (U'a' - U'A');
    return c == U'Ё' ? U'ё' : c;
}

/// the letters of `s` in lower case, punctuation dropped: «ТСЯ?» is «тся»
std::u32string lettersOf(std::u32string_view s) {
    std::u32string out;
    for (char32_t c : s) {
        if (isLetter(c)) out += lower(c);
    }
    return out;
}

}   // namespace

bool canHyphenate(std::u32string_view word, size_t at) {
    if (at == 0 || at >= word.size()) return false;
    const auto head = word.substr(0, at), tail = word.substr(at);
    if (letters(head) < MIN_HYPHEN_HEAD || letters(tail) < MIN_HYPHEN_TAIL) return false;
    const char32_t before = word[at - 1], after = word[at];
    if (before == U'-') return isLetter(after);   // «кто-|то»: the word's own hyphen
    if (kn::lang() == kn::Lang::EN) return false;   // the syllable rules below are Russian; English lettering doesn't hyphenate
    if (!isLetter(before) || !isLetter(after)) return false;
    if (!hasVowel(head) || !hasVowel(tail)) return false;   // each part is a syllable at least
    if (SIGNS.find(after) != std::u32string_view::npos) return false;
    // «раскручиваю-тся»: the verb ending is never carried alone
    if (const auto rest = lettersOf(tail); rest == U"тся" || rest == U"ться") return false;
    // «расс-кажу»: a doubled consonant is split, «рас-скажу», never left whole at the line end
    if (at >= 2 && isConsonant(before) && lower(word[at - 2]) == lower(before)) return false;
    // a consonant stays with the vowel after it: «непод-вижен», «неподви-жен», never «неподв-ижен»
    return !(isVowel(after) && !isVowel(before) && SIGNS.find(before) == std::u32string_view::npos);
}

AOptional<Break> breakKind(std::u32string_view word, size_t at) {
    if (at == 0 || at >= word.size()) return {};
    if (word[at - 1] == U'-' && isLetter(word[at]) && letters(word.substr(0, at)) >= 2 && letters(word.substr(at)) >= 2) {
        return Break::OWN_HYPHEN;   // «кто-|то», «крепко-|крепко»
    }
    if (canHyphenate(word, at)) {
        // «кре-пко»: a vowel before two consonants is a weaker break than «креп-ко»; so is a consonant with its soft
        // sign carried: «кварта-льный» is «квар-тальный» (reader 08, w21c p84)
        const bool cluster = isVowel(word[at - 1]) && at + 1 < word.size() && isConsonant(word[at]) &&
                             (isConsonant(word[at + 1]) || SIGNS.find(word[at + 1]) != std::u32string_view::npos);
        return cluster ? Break::BEFORE_CLUSTER : Break::SYLLABLE;
    }
    // no syllable break: letters are cut, but the carried part starts with a letter and is no lone punctuation
    // («БЫЛО-» / «?», reader wave 3, full-w3-B #8)
    if (!isLetter(word[at])) return {};
    return letters(word.substr(at)) >= 2 ? Break::LETTERS : Break::LAST_LETTER;
}

/// Splits UTF-8 text into lines that fit maxWidth (by words; a long word is broken with a hyphen between syllables).
namespace {

/// The words of a line with every word that has no letter or digit («—», «=», «”.», «…») glued to the word before it:
/// such a mark never starts a line (EN «“name = ”.» left «”.» alone on the last row; RU «Он — ему» started a row with «—»).
/// Not when the two together are wider than a line: a narrow phone would break the word instead («ма-» of «машет ]»)
std::vector<AString> glueBareMarks(std::vector<AString> words, const AFontStyle& fs, float maxWidth) {
    auto bare = [](const AString& w) {
        return !w.empty() && std::ranges::none_of(w.toUtf32(), [](char32_t c) {
            return (c >= U'0' && c <= U'9') || (c >= U'A' && c <= U'Z') || (c >= U'a' && c <= U'z') || (c >= U'А' && c <= U'я') ||
                   c == U'Ё' || c == U'ё' || c == U'■';
        });
    };
    std::vector<AString> glued;
    for (auto& w : words) {
        if (!glued.empty() && !glued.back().empty() && bare(w) && textWidth(fs, glued.back() + " " + w) <= maxWidth) {
            glued.back() += " " + w;
            continue;
        }
        glued.push_back(std::move(w));
    }
    return glued;
}

}   // namespace

std::vector<AString> wrap(const AString& text, const AFontStyle& fs, float maxWidth) { return wrapRated(text, fs, maxWidth).lines; }

Wrapped wrapRated(const AString& text, const AFontStyle& fs, float maxWidth) {
    std::vector<AString> lines;
    AOptional<Break> worst;
    AString current;
    auto width = [&](const std::u32string& s) { return textWidth(fs, AString::fromUtf32(s)); };
    // a word wider than the line is broken, and a broken word always ends with a hyphen; the word that starts a new
    // line is broken too (it used to stay whole there, and the editor screen clipped it to «голо» from «голову»).
    // The break goes between syllables, a part is never shorter than two letters (reader wave 2: «неподв-ижен»,
    // «непрочитанны-х»); only a word with no such break that fits is cut by letters
    auto start = [&](const AString& whole) {
        std::u32string word = whole.toUtf32();   // not (begin, end): those are UTF-8 bytes
        while (width(word) > maxWidth && word.size() > 1) {
            auto headOf = [&](size_t at) {
                auto head = word.substr(0, at);
                if (head.back() != U'-') head += U'-';
                return head;
            };
            // the best kind of break that fits, the rightmost of that kind: the word's own hyphen, a syllable, …
            size_t at = 0;
            for (auto kind = Break::OWN_HYPHEN; at == 0 && kind <= Break::LAST_LETTER; kind = Break(int(kind) + 1)) {
                for (size_t i = word.size() - 1; i > 0 && at == 0; --i) {
                    if (const auto k = breakKind(word, i); k && *k == kind && width(headOf(i)) <= maxWidth) at = i;
                }
            }
            const auto kind = at == 0 ? Break::LAST_LETTER : breakKind(word, at).valueOr(Break::LAST_LETTER);
            if (!worst || *worst < kind) worst = kind;
            if (at == 0) at = 1;
            lines.push_back(AString::fromUtf32(headOf(at)));
            word.erase(0, at);
        }
        return AString::fromUtf32(word);
    };
    for (const auto& word : glueBareMarks(text.split(' '), fs, maxWidth)) {
        if (current.empty()) {
            current = start(word);
            continue;
        }
        AString candidate = current + " " + word;
        if (textWidth(fs, candidate) <= maxWidth) {
            current = std::move(candidate);
            continue;
        }
        lines.push_back(std::exchange(current, {}));
        current = start(word);
    }
    if (!current.empty()) lines.push_back(current);
    return { .lines = std::move(lines), .worst = worst };
}

/// Polygon of an ellipse as triangle-free outline points.
std::vector<glm::vec2> ellipse(glm::vec2 c, glm::vec2 r, int n, float wobble, size_t seed) {
    std::vector<glm::vec2> pts;
    pts.reserve(n + 1);
    for (int i = 0; i <= n; ++i) {
        float a = float(i % n) / float(n) * 2.f * std::numbers::pi_v<float>;
        float k = 1.f + (wobble > 0 ? (rnd(seed, i % n) - 0.5f) * wobble : 0.f);
        pts.emplace_back(c.x + std::cos(a) * r.x * k, c.y + std::sin(a) * r.y * k);
    }
    return pts;
}

/// Fills an ellipse with horizontal spans (renderer has no polygon fill).
void fillEllipse(IRenderer& render, const ABrush& brush, glm::vec2 c, glm::vec2 r) {
    const float step = 2.f;
    for (float y = -r.y; y < r.y; y += step) {
        float yy = (y + step * 0.5f) / r.y;
        float hw = r.x * std::sqrt(glm::max(0.f, 1.f - yy * yy));
        render.rectangle(brush, { c.x - hw, c.y + y }, { hw * 2.f, step + 0.5f });
    }
}

/// Fills a triangle with horizontal spans.
void fillTriangle(IRenderer& render, const ABrush& brush, glm::vec2 a, glm::vec2 b, glm::vec2 c) {
    if (a.y > b.y) std::swap(a, b);
    if (a.y > c.y) std::swap(a, c);
    if (b.y > c.y) std::swap(b, c);
    auto xAt = [](glm::vec2 p, glm::vec2 q, float y) {
        if (std::abs(q.y - p.y) < 0.001f) return p.x;
        return p.x + (q.x - p.x) * (y - p.y) / (q.y - p.y);
    };
    for (float y = a.y; y < c.y; y += 1.5f) {
        float x1 = xAt(a, c, y);
        float x2 = y < b.y ? xAt(a, b, y) : xAt(b, c, y);
        if (x1 > x2) std::swap(x1, x2);
        render.rectangle(brush, { x1, y }, { x2 - x1 + 0.5f, 2.f });
    }
}

std::array<glm::vec2, 4> quadPoints(glm::vec2 pos, glm::vec2 size, const kn::Quad& q) {
    std::array<glm::vec2, 4> pts;
    for (size_t i = 0; i < 4; ++i) pts[i] = pos + glm::vec2(q[i].x, q[i].y) * size;
    return pts;
}

void fillQuad(IRenderer& render, const ABrush& brush, const std::array<glm::vec2, 4>& q) {
    // one-pixel rows that don't overlap (a mask counts overlaps: stacked spans show as stripes)
    float lo = q[0].y, hi = q[0].y;
    for (const auto& v : q) {
        lo = glm::min(lo, v.y);
        hi = glm::max(hi, v.y);
    }
    for (float y = std::floor(lo); y < hi; y += 1.f) {
        const float yc = y + 0.5f;
        float xs[4];
        int n = 0;
        for (size_t i = 0; i < 4; ++i) {
            glm::vec2 a = q[i], b = q[(i + 1) % 4];
            if ((a.y <= yc) == (b.y <= yc)) continue;
            xs[n++] = a.x + (b.x - a.x) * (yc - a.y) / (b.y - a.y);
        }
        std::sort(xs, xs + n);
        for (int k = 0; k + 1 < n; k += 2) {
            render.rectangle(brush, { std::floor(xs[k]), y }, { std::ceil(xs[k + 1]) - std::floor(xs[k]), 1.f });
        }
    }
}

namespace {
/// Where the row at `yc` crosses a convex quad: [left, right], or none above/below it.
AOptional<std::pair<float, float>> rowSpan(const std::array<glm::vec2, 4>& q, float yc) {
    AOptional<std::pair<float, float>> span;
    for (size_t i = 0; i < 4; ++i) {
        const glm::vec2 a = q[i], b = q[(i + 1) % 4];
        if ((a.y <= yc) == (b.y <= yc)) continue;
        const float x = a.x + (b.x - a.x) * (yc - a.y) / (b.y - a.y);
        span = span ? std::pair { glm::min(span->first, x), glm::max(span->second, x) } : std::pair { x, x };
    }
    return span;
}

/// The convex quad with every edge moved `d` px inwards (its corners are where the moved edges cross).
std::array<glm::vec2, 4> insetQuad(const std::array<glm::vec2, 4>& q, float d) {
    float area = 0.f;
    for (size_t i = 0; i < 4; ++i) area += q[i].x * q[(i + 1) % 4].y - q[(i + 1) % 4].x * q[i].y;
    const float inwards = area > 0.f ? 1.f : -1.f;   // which side of an edge the inside is (y down)
    const auto movedEdge = [&](size_t i) {
        const glm::vec2 a = q[i], b = q[(i + 1) % 4];
        const glm::vec2 dir = glm::normalize(b - a);
        const glm::vec2 normal = glm::vec2(-dir.y, dir.x) * inwards;
        return std::pair { a + normal * d, dir };
    };
    std::array<glm::vec2, 4> out;
    for (size_t i = 0; i < 4; ++i) {
        const auto [p1, d1] = movedEdge((i + 3) % 4);   // the edge coming into corner i
        const auto [p2, d2] = movedEdge(i);             // the edge going out of it
        const float cross = d1.x * d2.y - d1.y * d2.x;
        if (std::abs(cross) < 1e-4f) {
            out[i] = p2;   // a straight corner: the edges are one line
            continue;
        }
        const glm::vec2 delta = p2 - p1;
        out[i] = p1 + d1 * ((delta.x * d2.y - delta.y * d2.x) / cross);
    }
    return out;
}
}   // namespace

void strokeQuad(IRenderer& render, const ABrush& brush, const std::array<glm::vec2, 4>& q, float width) {
    // the ring between the quad and its inset, in rows that don't overlap: no line widths (WebGL draws every line one
    // pixel wide whatever is asked, the corner squares stood out of the hairline edges on iPhone) and no doubled alpha
    const auto inner = insetQuad(q, width);
    float lo = q[0].y, hi = q[0].y;
    for (const auto& v : q) {
        lo = glm::min(lo, v.y);
        hi = glm::max(hi, v.y);
    }
    for (float y = std::floor(lo); y < hi; y += 1.f) {
        const float yc = y + 0.5f;
        const auto outer = rowSpan(q, yc);
        if (!outer) continue;
        const float left = std::floor(outer->first), right = std::ceil(outer->second);
        const auto hole = rowSpan(inner, yc);
        if (!hole || hole->second - hole->first < 1.f) {
            render.rectangle(brush, { left, y }, { right - left, 1.f });
            continue;
        }
        const float holeLeft = glm::clamp(std::round(hole->first), left, right);
        const float holeRight = glm::clamp(std::round(hole->second), holeLeft, right);
        render.rectangle(brush, { left, y }, { holeLeft - left, 1.f });
        render.rectangle(brush, { holeRight, y }, { right - holeRight, 1.f });
    }
}

/// Effects drawn under character layers (they belong to the background).
bool isBackgroundFx(kn::Fx fx) {
    return fx == kn::Fx::DARK || fx == kn::Fx::VIGNETTE || fx == kn::Fx::FOCUS;
}


}   // namespace kn::draw

void kn::draw::strokeRect(IRenderer& render, const ABrush& brush, glm::vec2 pos, glm::vec2 size, float width) {
    width = glm::min(width, glm::min(size.x, size.y) * 0.5f);
    render.rectangle(brush, pos, { size.x, width });                                    // top
    render.rectangle(brush, { pos.x, pos.y + size.y - width }, { size.x, width });      // bottom
    render.rectangle(brush, { pos.x, pos.y + width }, { width, size.y - width * 2.f }); // left
    render.rectangle(brush, { pos.x + size.x - width, pos.y + width }, { width, size.y - width * 2.f });   // right
}

void kn::draw::bubbleText(IRenderer& render, kn::BubbleKind kind, const TextLines& text) {
    const float top = -text.lineHeight * float(text.lines.size()) * 0.5f;
    for (size_t i = 0; i < text.lines.size(); ++i) {
        // the whole state per line: the colour of the ink is not carried into the stroke of the next line
        RenderHints::PushState line(render);
        const float x = kind == kn::BubbleKind::NARRATION ? -text.size.x * 0.5f + text.font.size * 0.6f : -text.widths[i] * 0.5f;
        const glm::vec2 baseline { x, top + text.lineHeight * float(i) + float(text.font.getAscenderHeight()) };
        if (kind == kn::BubbleKind::SFX) {
            // outlined SFX: white stroke behind black letters, slight tilt
            render.setTransform(glm::rotate(glm::mat4(1.f), -kn::layout::SFX_TILT, glm::vec3(0, 0, 1)));
            for (glm::vec2 o : { glm::vec2(-3, 0), glm::vec2(3, 0), glm::vec2(0, -3), glm::vec2(0, 3) }) {
                RenderHints::PushState stroke(render);
                render.translate(baseline + o);
                render.setColor(AColor::WHITE);
                text.lines[i]->draw();
            }
        }
        render.translate(baseline);
        render.setColor(INK);
        text.lines[i]->draw();
    }
}
