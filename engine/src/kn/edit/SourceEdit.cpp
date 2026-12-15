#include "SourceEdit.h"
#include "SourceText.h"

#include <AUI/IO/AFileInputStream.h>
#include <AUI/IO/AFileOutputStream.h>
#include <AUI/Common/AByteBuffer.h>
#include <AUI/Logging/ALogger.h>

#include <algorithm>
#include <array>
#include <string_view>
#include <cmath>
#include <functional>
#include <map>
#include <ranges>
#include <set>
#include <tuple>
#include <cstdlib>
#include <ctime>

namespace kn::edit {

namespace {

constexpr auto LOG_TAG = "Edit";

struct Span {
    size_t begin = 0, end = 0;   // [begin, end)
    [[nodiscard]] bool empty() const { return end <= begin; }
};

/// Offset of the start of 1-based `line`, or npos.
size_t lineStart(const std::string& s, int line) {
    size_t pos = 0;
    for (int i = 1; i < line; ++i) {
        pos = s.find('\n', pos);
        if (pos == std::string::npos) return std::string::npos;
        ++pos;
    }
    return pos;
}

size_t lineEnd(const std::string& s, size_t from) {
    auto e = s.find('\n', from);
    return e == std::string::npos ? s.size() : e;
}

/// Index after the string literal (or char literal) that starts at `i`.
size_t skipLiteral(const std::string& s, size_t i) {
    const char quote = s[i];
    if (quote == '"' && i > 0 && s[i - 1] == 'R' && i + 1 < s.size()) {
        // raw string R"delim( ... )delim"
        auto open = s.find('(', i);
        if (open == std::string::npos) return s.size();
        const std::string close = ")" + s.substr(i + 1, open - i - 1) + "\"";
        auto e = s.find(close, open);
        return e == std::string::npos ? s.size() : e + close.size();
    }
    for (++i; i < s.size(); ++i) {
        if (s[i] == '\\') ++i;
        else if (s[i] == quote) return i + 1;
    }
    return s.size();
}

/// Offset of the bracket that closes the one at `open` ("(" or "{"), or npos. Strings and comments are skipped.
size_t matching(const std::string& s, size_t open) {
    int depth = 0;
    for (size_t i = open; i < s.size(); ++i) {
        const char c = s[i];
        if (c == '"' || c == '\'') {
            i = skipLiteral(s, i) - 1;
        } else if (c == '/' && i + 1 < s.size() && s[i + 1] == '/') {
            i = lineEnd(s, i);
        } else if (c == '/' && i + 1 < s.size() && s[i + 1] == '*') {
            auto e = s.find("*/", i + 2);
            if (e == std::string::npos) return std::string::npos;
            i = e + 1;
        } else if (c == '(' || c == '{' || c == '[') {
            ++depth;
        } else if (c == ')' || c == '}' || c == ']') {
            if (--depth == 0) return i;
        }
    }
    return std::string::npos;
}

/// Top-level comma separated parts of `s[range]`.
std::vector<Span> splitArgs(const std::string& s, Span range) {
    std::vector<Span> parts;
    size_t start = range.begin;
    int depth = 0;
    for (size_t i = range.begin; i < range.end; ++i) {
        const char c = s[i];
        if (c == '"' || c == '\'') {
            i = skipLiteral(s, i) - 1;
        } else if (c == '/' && i + 1 < range.end && s[i + 1] == '/') {
            i = lineEnd(s, i) - 1;
        } else if (c == '(' || c == '{' || c == '[') {
            ++depth;
        } else if (c == ')' || c == '}' || c == ']') {
            --depth;
        } else if (c == ',' && depth == 0) {
            parts.push_back({ start, i });
            start = i + 1;
        }
    }
    parts.push_back({ start, range.end });
    return parts;
}

/// Without the spaces around and the comments before: a field after `,   // why` on the next line is still found by its
/// name (Cabinet.cpp: a `.tailAt` under a comment line was not seen, the editor added a second one, the build broke).
Span trimmed(const std::string& s, Span r) {
    for (;;) {
        while (r.begin < r.end && std::isspace(static_cast<unsigned char>(s[r.begin]))) ++r.begin;
        if (r.begin + 1 >= r.end || s[r.begin] != '/' || s[r.begin + 1] != '/') break;
        r.begin = std::min(lineEnd(s, r.begin), r.end);
    }
    while (r.end > r.begin && std::isspace(static_cast<unsigned char>(s[r.end - 1]))) --r.end;
    return r;
}

bool startsWith(const std::string& s, Span r, const char* what) { return s.compare(r.begin, std::strlen(what), what) == 0 && r.begin + std::strlen(what) <= r.end; }

size_t countNewlines(const std::string& s, Span r) { return size_t(std::count(s.begin() + std::ptrdiff_t(r.begin), s.begin() + std::ptrdiff_t(r.end), '\n')); }

/// Replaces `r` with `text` and keeps the number of lines: the lines of the running game stay valid.
void replaceKeepingLines(std::string& s, Span r, const std::string& text) {
    s.replace(r.begin, r.end - r.begin, text + std::string(countNewlines(s, r), '\n'));
}

AString pointLiteral(Point p) { return "Point { " + formatCoordinate(p.x) + ", " + formatCoordinate(p.y) + " }"; }

/// A value `--edit` may overwrite: numbers, `{ ... }` of numbers, `Point { ... }`, `Spot::X`. Anything else (`r.x + w`,
/// `at.a`, a ternary) is computed by the story, often in a helper shared by many pages: hardcoding a literal there
/// would move every caller to this page's place.
bool isLiteralValue(const std::string& s, Span r) {
    r = trimmed(s, r);
    if (r.empty()) return false;
    std::string v = s.substr(r.begin, r.end - r.begin);
    for (const char* p : { "kn::Point", "Point" }) {
        if (v.rfind(p, 0) == 0) {
            v.erase(0, std::strlen(p));
            break;
        }
    }
    if (v.rfind("Spot::", 0) == 0 || v.rfind("kn::Spot::", 0) == 0) {
        return std::all_of(v.begin() + std::ptrdiff_t(v.find("Spot::") + 6), v.end(),
                           [](char c) { return std::isalnum(static_cast<unsigned char>(c)) || c == '_'; });
    }
    bool digit = false;
    for (char c : v) {
        if (std::isdigit(static_cast<unsigned char>(c))) digit = true;
        else if (!std::strchr(".fF-+ \t\n\r,{}", c)) return false;
    }
    return digit;
}

/// `(` of the call that starts the statement on the line at `from` (after `co_await` if there is one).
size_t callParen(const std::string& s, size_t from, const char* callee = nullptr) {
    const size_t end = lineEnd(s, from);
    size_t pos = from;
    if (callee) {
        pos = s.find(callee, from);
        if (pos == std::string::npos || pos >= end) return std::string::npos;
        pos = s.find('(', pos);
    } else {
        // `co_await kuni(...)`, or a match arm `[](NameExplode) { return papik(...); }`: not the lambda's parameter list
        if (auto a = s.find("co_await", from); a != std::string::npos && a < end) pos = a;
        else if (auto r = s.find("return ", from); r != std::string::npos && r < end) pos = r;
        pos = s.find('(', pos);
    }
    return pos == std::string::npos || pos >= end ? std::string::npos : pos;
}

/// The name right before `(` at `paren`: `papik.think` of `co_await papik.think(`.
std::string_view calleeBefore(const std::string& s, size_t paren) {
    size_t begin = paren;
    while (begin > 0 && (std::isalnum(static_cast<unsigned char>(s[begin - 1])) || s[begin - 1] == '_' || s[begin - 1] == '.' || s[begin - 1] == ':')) --begin;
    return std::string_view(s).substr(begin, paren - begin);
}

/// Calls on a line that are not text boxes: a stale line of the running game must not write a box position into them.
constexpr std::array NOT_TEXT_BOXES = { std::string_view("panel"), std::string_view("sound"), std::string_view("music"),
                                        std::string_view("fx"), std::string_view("page"), std::string_view("screen") };

/// `Scene<> nextDay(const Ledger& L) {`: the parentheses are a signature (a function, a lambda, an `if`), not a call. A
/// call is followed by `;`, `,`, `)`, `:`; a signature by `{`, `const`, `noexcept`, `->`.
bool isDeclaration(const std::string& s, size_t close) {
    auto next = close + 1;
    while (next < s.size() && (s[next] == ' ' || s[next] == '\t')) ++next;
    if (next >= s.size()) return false;
    const auto c = static_cast<unsigned char>(s[next]);
    return c == '{' || c == '-' || std::isalpha(c);
}

/// `his(w, "...", 0.14f)`: a helper that builds the whole Say. Its fields are the helper's; wrapping it as `.text` (or
/// appending a Point to it) doesn't compile.
bool isHelperCall(const std::string& s, Span r) {
    if (r.begin >= r.end || s[r.end - 1] != ')') return false;
    const auto paren = s.find('(', r.begin);
    if (paren == std::string::npos || paren >= r.end || paren == r.begin) return false;
    for (size_t i = r.begin; i < paren; ++i) {
        const auto c = static_cast<unsigned char>(s[i]);
        if (!std::isalnum(c) && c != '_' && c != ':' && c != '.') return false;
    }
    return true;
}

}   // namespace

AString formatCoordinate(float v) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%.4f", double(v));
    std::string s = buf;
    if (s.find('.') != std::string::npos) {
        while (s.back() == '0') s.pop_back();
        if (s.back() == '.') s.pop_back();
    }
    if (s == "-0") s = "0";
    if (s.find('.') != std::string::npos) s += 'f';
    return AString(s);
}

AOptional<AString> rewritePanel(const AString& source, int line, const Rect& rect, const Quad& quad) {
    const std::string& s = source;
    const auto start = lineStart(s, line);
    if (start == std::string::npos) return std::nullopt;
    const auto paren = callParen(s, start, "panel(");
    if (paren == std::string::npos) return std::nullopt;
    const auto close = matching(s, paren);
    if (close == std::string::npos) return std::nullopt;
    auto key = s.find(".rect", paren);
    if (key == std::string::npos || key > close) return std::nullopt;
    auto open = s.find('{', key);
    if (open == std::string::npos || open > close) return std::nullopt;
    // `.rect = { ... }` and nothing but spaces and '=' between
    for (size_t i = key + 5; i < open; ++i) if (s[i] != ' ' && s[i] != '=') return std::nullopt;
    auto end = matching(s, open);
    if (end == std::string::npos || end > close) return std::nullopt;
    if (!isLiteralValue(s, { open, end + 1 })) return std::nullopt;   // computed (a helper): not ours to hardcode
    if (auto qk = s.find(".quad", end); qk != std::string::npos && qk < close) {
        auto qo = s.find('{', qk);
        auto qe = qo == std::string::npos ? std::string::npos : matching(s, qo);
        if (qe == std::string::npos || qe > close || !isLiteralValue(s, { qo, qe + 1 })) return std::nullopt;
    }
    std::string out = s;
    replaceKeepingLines(out, { open + 1, end },
                        " " + formatCoordinate(rect.x) + ", " + formatCoordinate(rect.y) + ", " +
                            formatCoordinate(rect.w) + ", " + formatCoordinate(rect.h) + " ");

    // `.quad`: right after `.rect` (the order of the fields of PanelArgs)
    const auto rectEnd = matching(out, out.find('{', out.find(".rect", paren)));
    const auto callEnd = matching(out, paren);
    std::string literal = "{ ";
    for (size_t i = 0; i < 4; ++i) {
        literal += "{ " + std::string(formatCoordinate(quad[i].x)) + ", " + std::string(formatCoordinate(quad[i].y)) + " }" + (i < 3 ? ", " : " ");
    }
    literal += "}";
    auto qkey = out.find(".quad", rectEnd);
    if (qkey != std::string::npos && qkey < callEnd) {
        auto qopen = out.find('{', qkey);
        auto qend = qopen == std::string::npos ? std::string::npos : matching(out, qopen);
        if (qend == std::string::npos || qend > callEnd) return std::nullopt;
        if (quad.isRect()) {
            // remove the whole field with the comma before it
            size_t b = out.rfind(',', qkey);
            if (b == std::string::npos || b < rectEnd) return std::nullopt;
            replaceKeepingLines(out, { b, qend + 1 }, "");
        } else {
            replaceKeepingLines(out, { qopen, qend + 1 }, literal);
        }
    } else if (!quad.isRect()) {
        out.insert(rectEnd + 1, ", .quad = " + literal);
    }
    return AString(out);
}

namespace {

/// Offset of the `{` of the designated initializer of the `panel({ ... })` call at 1-based `line`, or npos.
size_t panelArgsOpen(const std::string& s, int line) {
    const auto start = lineStart(s, line);
    if (start == std::string::npos) return std::string::npos;
    const auto paren = callParen(s, start, "panel(");
    if (paren == std::string::npos) return std::string::npos;
    const auto close = matching(s, paren);
    if (close == std::string::npos) return std::string::npos;
    const auto open = s.find('{', paren);
    if (open == std::string::npos || open > close) return std::string::npos;
    for (size_t i = paren + 1; i < open; ++i) if (!std::isspace(static_cast<unsigned char>(s[i]))) return std::string::npos;
    const auto end = matching(s, open);
    if (end == std::string::npos || end > close) return std::string::npos;
    return open;
}

/// The fields `.name = value` of the designated initializer `{ ... }` at `open`, with the index of `.name`.
struct Fields {
    std::vector<Span> spans;
    int indexOf(const std::string& s, std::string_view name) const {
        for (size_t i = 0; i < spans.size(); ++i) {
            const auto t = trimmed(s, spans[i]);
            const std::string key = "." + std::string(name);
            if (t.end - t.begin > key.size() && s.compare(t.begin, key.size(), key) == 0 &&
                (s[t.begin + key.size()] == ' ' || s[t.begin + key.size()] == '=')) return int(i);
        }
        return -1;
    }
};

AOptional<Fields> fieldsAt(const std::string& s, size_t open) {
    if (open >= s.size() || s[open] != '{') return std::nullopt;
    const auto end = matching(s, open);
    if (end == std::string::npos) return std::nullopt;
    if (trimmed(s, { open + 1, end }).empty()) return Fields {};
    return Fields { splitArgs(s, { open + 1, end }) };
}

/// The value of `.name = value` in the designated initializer at `open`.
AOptional<Span> fieldValue(const std::string& s, size_t open, std::string_view name) {
    const auto fields = fieldsAt(s, open);
    if (!fields) return std::nullopt;
    const int i = fields->indexOf(s, name);
    if (i < 0) return std::nullopt;
    const auto t = trimmed(s, fields->spans[size_t(i)]);
    const auto eq = s.find('=', t.begin);
    if (eq == std::string::npos || eq >= t.end) return std::nullopt;
    return trimmed(s, { eq + 1, t.end });
}

/// Sets the field `.name` of the designated initializer `{ ... }` at `open` to `literal`; an absent field is inserted
/// after the last of `after` (the fields that come before it in the struct), a field with `remove` is taken out. The
/// number of lines never changes. False if the old value is computed and `computedToo` is off.
bool setField(std::string& s, size_t open, const std::string& name, const std::string& literal, bool remove,
              const std::vector<std::string>& after, bool computedToo = false) {
    const auto fields = fieldsAt(s, open);
    if (!fields) return false;
    if (const int i = fields->indexOf(s, name); i >= 0) {
        const auto t = trimmed(s, fields->spans[size_t(i)]);
        const auto eq = s.find('=', t.begin);
        if (eq == std::string::npos || eq >= t.end) return false;
        const Span value = trimmed(s, { eq + 1, t.end });
        if (!computedToo && !isLiteralValue(s, value)) return false;   // computed: not ours to hardcode
        if (!remove) {
            replaceKeepingLines(s, value, literal);
        } else if (i > 0) {
            // the field with the comma before it
            const auto prev = trimmed(s, fields->spans[size_t(i) - 1]);
            replaceKeepingLines(s, { prev.end, t.end }, "");
        } else {
            replaceKeepingLines(s, value, literal);   // the first field: keep it written, with the default value
        }
        return true;
    }
    if (remove) return true;   // nothing there, nothing to say
    int where = -1;
    for (const auto& n : after) if (const int i = fields->indexOf(s, n); i > where) where = i;
    if (where >= 0) {
        s.insert(trimmed(s, fields->spans[size_t(where)]).end, ", ." + name + " = " + literal);
    } else if (fields->spans.empty()) {
        s.insert(open + 1, " ." + name + " = " + literal + " ");
    } else {
        s.insert(open + 1, " ." + name + " = " + literal + ",");
    }
    return true;
}

/// Sets the field `.name` of the `panel({ ... })` call at `line` (see setField). False if the call isn't there or the old
/// value is computed.
bool setPanelField(std::string& s, int line, const std::string& name, const std::string& literal, bool remove,
                   const std::vector<std::string>& after) {
    const auto open = panelArgsOpen(s, line);
    return open != std::string::npos && setField(s, open, name, literal, remove, after);
}

}   // namespace

AOptional<AString> rewritePanelFrame(const AString& source, int line, const AOptional<Point>& focus, const AOptional<float>& zoom) {
    std::string out = source;
    // the order of PanelArgs: rect, quad, bg, focus, zoom
    if (focus) {
        const bool plain = std::abs(focus->x - 0.5f) < 1e-4f && std::abs(focus->y - 0.5f) < 1e-4f;
        if (!setPanelField(out, line, "focus", "{ " + std::string(formatCoordinate(focus->x)) + ", " + std::string(formatCoordinate(focus->y)) + " }",
                           plain, { "rect", "quad", "bg" })) return std::nullopt;
    }
    if (zoom) {
        if (!setPanelField(out, line, "zoom", std::string(formatCoordinate(*zoom)), std::abs(*zoom - 1.f) < 1e-4f,
                           { "rect", "quad", "bg", "focus" })) return std::nullopt;
    }
    return AString(out);
}

namespace {

const char* kindMethod(BubbleKind k) {
    switch (k) {
        case BubbleKind::WHISPER: return "whisper";
        case BubbleKind::THOUGHT: return "think";
        case BubbleKind::SHOUT: return "shout";
        default: return "";
    }
}

const char* kindEnum(BubbleKind k) {
    switch (k) {
        case BubbleKind::WHISPER: return "BubbleKind::WHISPER";
        case BubbleKind::THOUGHT: return "BubbleKind::THOUGHT";
        case BubbleKind::SHOUT: return "BubbleKind::SHOUT";
        case BubbleKind::NARRATION: return "BubbleKind::NARRATION";
        case BubbleKind::SFX: return "BubbleKind::SFX";
        default: return "BubbleKind::SPEECH";
    }
}

bool endsWith(const std::string& s, const std::string& end) {
    return s.size() >= end.size() && s.compare(s.size() - end.size(), end.size(), end) == 0 &&
           (s.size() == end.size() || !(std::isalnum(static_cast<unsigned char>(s[s.size() - end.size() - 1])) || s[s.size() - end.size() - 1] == '_'));
}

}   // namespace

// ---------------------------------------------------------------------------------------------------------------------
// A computed value: where a drag goes when the panel() line has no literal for it. The value is read as an expression of
// floats (a number, `{ a, b }`, `Point { a, b }`, `c ? a : b`, a parameter `y` / `f.rect` / `frame->focus`, a constant
// `MEI_CHAT`); the game's value (Panel::story) tells which branch of a ternary is on and that the line is not stale.

namespace {

using Values = std::vector<float>;

bool same(float a, float b) { return std::abs(a - b) < 2e-3f; }
bool same(const Values& a, const Values& b) {
    return a.size() == b.size() && std::ranges::all_of(std::views::iota(size_t(0), a.size()), [&](size_t i) { return same(a[i], b[i]); });
}

Values valuesOf(Rect r) { return { r.x, r.y, r.w, r.h }; }
Values valuesOf(Point p) { return { p.x, p.y }; }
Values valuesOf(float v) { return { v }; }

std::string textOf(const std::string& s, Span r) { return s.substr(r.begin, r.end - r.begin); }

bool isIdentChar(char c) { return std::isalnum(static_cast<unsigned char>(c)) || c == '_'; }

/// `( ... )` around the whole span: its inside.
Span unparenthesized(const std::string& s, Span r) {
    r = trimmed(s, r);
    while (r.end > r.begin + 1 && s[r.begin] == '(' && matching(s, r.begin) == r.end - 1) r = trimmed(s, { r.begin + 1, r.end - 1 });
    return r;
}

AOptional<float> numberOf(const std::string& s, Span r) {
    r = trimmed(s, r);
    std::string v = textOf(s, r);
    if (!v.empty() && (v.back() == 'f' || v.back() == 'F')) v.pop_back();
    if (v.empty() || !std::ranges::all_of(v, [](char c) { return std::isdigit(static_cast<unsigned char>(c)) || c == '.' || c == '-' || c == '+' || c == 'e'; })) return std::nullopt;
    if (!std::ranges::any_of(v, [](char c) { return std::isdigit(static_cast<unsigned char>(c)); })) return std::nullopt;
    char* end = nullptr;
    const float f = std::strtof(v.c_str(), &end);
    if (end != v.c_str() + v.size()) return std::nullopt;
    return f;
}

/// The inside of `{ ... }` / `Point { ... }` / `kn::Rect { ... }` that is the whole span.
AOptional<Span> bracedInner(const std::string& s, Span r) {
    r = trimmed(s, r);
    size_t i = r.begin;
    while (i < r.end && (isIdentChar(s[i]) || s[i] == ':')) ++i;
    while (i < r.end && std::isspace(static_cast<unsigned char>(s[i]))) ++i;
    if (i >= r.end || s[i] != '{' || matching(s, i) != r.end - 1) return std::nullopt;
    return Span { i + 1, r.end - 1 };
}

struct Ternary {
    Span cond, yes, no;
};

/// `cond ? yes : no` at the top level of the span (a nested one stays in `no`: `a ? x : b ? y : z`).
AOptional<Ternary> ternaryOf(const std::string& s, Span r) {
    r = unparenthesized(s, r);
    size_t question = std::string::npos;
    int depth = 0, nested = 0;
    for (size_t i = r.begin; i < r.end; ++i) {
        const char c = s[i];
        if (c == '"' || c == '\'') {
            i = skipLiteral(s, i) - 1;
        } else if (c == '(' || c == '{' || c == '[') {
            ++depth;
        } else if (c == ')' || c == '}' || c == ']') {
            --depth;
        } else if (depth == 0 && c == '?') {
            if (question == std::string::npos) question = i;
            else ++nested;
        } else if (depth == 0 && c == ':' && question != std::string::npos) {
            if ((i + 1 < r.end && s[i + 1] == ':') || (i > r.begin && s[i - 1] == ':')) continue;   // `::`
            if (nested-- > 0) continue;
            return Ternary { { r.begin, question }, { question + 1, i }, { i + 1, r.end } };
        }
    }
    return std::nullopt;
}

/// The value if the expression is literal through and through (numbers in braces); a ternary is not.
AOptional<Values> literalOf(const std::string& s, Span r) {
    r = unparenthesized(s, r);
    if (auto v = numberOf(s, r)) return Values { *v };
    auto inner = bracedInner(s, r);
    if (!inner) return std::nullopt;
    Values all;
    for (const auto& part : splitArgs(s, *inner)) {
        if (trimmed(s, part).empty()) continue;
        auto v = literalOf(s, part);
        if (!v) return std::nullopt;
        all.insert(all.end(), v->begin(), v->end());
    }
    return all;
}

/// `y`, `f.rect`, `frame->focus`, `MEI_CHAT`, `kn::X`: a name and the field taken of it.
struct Path {
    std::string name;
    std::string field;
};

AOptional<Path> pathOf(const std::string& s, Span r) {
    r = unparenthesized(s, r);
    const std::string v = textOf(s, r);
    size_t i = 0;
    while (i < v.size() && (isIdentChar(v[i]) || v[i] == ':')) ++i;
    if (i == 0 || std::isdigit(static_cast<unsigned char>(v[0]))) return std::nullopt;
    Path p { v.substr(0, i), {} };
    if (i == v.size()) return p;
    size_t f = i;
    if (v.compare(i, 1, ".") == 0) f = i + 1;
    else if (v.compare(i, 2, "->") == 0) f = i + 2;
    else return std::nullopt;
    if (f >= v.size() || !std::ranges::all_of(v.substr(f), isIdentChar)) return std::nullopt;
    p.field = v.substr(f);
    return p;
}

/// `MEI_CHAT_ZOOM`, `kn::layout::GUTTER`: a constant by this project's naming.
bool isConstantName(std::string_view name) {
    if (auto colons = name.rfind("::"); colons != std::string_view::npos) name.remove_prefix(colons + 2);
    return !name.empty() && std::isupper(static_cast<unsigned char>(name[0])) &&
           std::ranges::all_of(name, [](char c) { return std::isupper(static_cast<unsigned char>(c)) || std::isdigit(static_cast<unsigned char>(c)) || c == '_'; });
}

/// `constexpr float NAME = 2.2f;`, `constexpr Point NAME { 0.2f, 0.4f };` of this file: its value.
AOptional<Values> constantValue(const std::string& s, std::string_view qualified) {
    std::string name(qualified);
    if (auto colons = name.rfind("::"); colons != std::string::npos) name.erase(0, colons + 2);
    for (size_t at = s.find(name); at != std::string::npos; at = s.find(name, at + 1)) {
        if ((at > 0 && isIdentChar(s[at - 1])) || (at + name.size() < s.size() && isIdentChar(s[at + name.size()]))) continue;
        const auto declStart = s.rfind('\n', at);
        const auto line = s.substr(declStart == std::string::npos ? 0 : declStart + 1, at - (declStart == std::string::npos ? 0 : declStart + 1));
        if (line.find("constexpr") == std::string::npos && line.find("const ") == std::string::npos) continue;
        size_t v = at + name.size();
        while (v < s.size() && s[v] == ' ') ++v;
        if (v < s.size() && s[v] == '=') ++v;
        const auto semi = s.find(';', v);
        if (semi == std::string::npos) return std::nullopt;
        return literalOf(s, { v, semi });
    }
    return std::nullopt;
}

AString literalFor(const Values& v) {
    if (v.size() == 1) return formatCoordinate(v[0]);
    if (v.size() == 2) return "Point { " + formatCoordinate(v[0]) + ", " + formatCoordinate(v[1]) + " }";
    if (v.size() == 4) return "Rect { " + formatCoordinate(v[0]) + ", " + formatCoordinate(v[1]) + ", " + formatCoordinate(v[2]) + ", " + formatCoordinate(v[3]) + " }";
    return {};
}

/// The function whose body holds `pos`: its name and the names of its parameters. A lambda has no name.
struct Function {
    std::string name;
    std::vector<std::string> params;
    bool lambda = false;
};

AOptional<Function> functionOf(const std::string& s, size_t brace) {
    // back from `{` over `const`, `noexcept`, `-> Scene<beforeparty::mei::Mei>` to the `)` of the parameters
    size_t i = brace;
    while (i > 0) {
        const char c = s[i - 1];
        if (c == ')') break;
        if (!(isIdentChar(c) || std::isspace(static_cast<unsigned char>(c)) || c == ':' || c == '<' || c == '>' || c == '-' || c == ',' || c == '&' || c == '*')) return std::nullopt;
        if (brace - i > 160) return std::nullopt;
        --i;
    }
    if (i == 0) return std::nullopt;
    const size_t close = i - 1;
    int depth = 0;
    size_t open = std::string::npos;
    for (size_t k = close + 1; k-- > 0;) {
        if (s[k] == ')') ++depth;
        else if (s[k] == '(' && --depth == 0) {
            open = k;
            break;
        }
    }
    if (open == std::string::npos || open == 0) return std::nullopt;
    size_t nameEnd = open;
    while (nameEnd > 0 && std::isspace(static_cast<unsigned char>(s[nameEnd - 1]))) --nameEnd;
    size_t nameBegin = nameEnd;
    while (nameBegin > 0 && isIdentChar(s[nameBegin - 1])) --nameBegin;
    Function f;
    if (nameBegin == nameEnd) {
        if (nameEnd == 0 || s[nameEnd - 1] != ']') return std::nullopt;
        f.lambda = true;
    } else {
        f.name = s.substr(nameBegin, nameEnd - nameBegin);
        for (const std::string_view keyword : { "if", "for", "while", "switch", "catch", "return", "sizeof", "decltype" }) {
            if (f.name == keyword) return std::nullopt;
        }
        if (isConstantName(f.name)) return std::nullopt;   // KN_IF(...) {
    }
    if (!trimmed(s, { open + 1, close }).empty()) {
        for (const auto& part : splitArgs(s, { open + 1, close })) {
            Span p = trimmed(s, part);
            int d = 0;
            for (size_t k = p.begin; k < p.end; ++k) {
                if (s[k] == '(' || s[k] == '{' || s[k] == '<') ++d;
                else if (s[k] == ')' || s[k] == '}' || s[k] == '>') --d;
                else if (s[k] == '=' && d == 0) {
                    p = trimmed(s, { p.begin, k });
                    break;
                }
            }
            size_t b = p.end;
            while (b > p.begin && isIdentChar(s[b - 1])) --b;
            f.params.push_back(s.substr(b, p.end - b));
        }
    }
    return f;
}

AOptional<Function> enclosingFunction(const std::string& s, size_t pos) {
    std::vector<size_t> braces;
    for (size_t i = 0; i < pos && i < s.size(); ++i) {
        const char c = s[i];
        if (c == '"' || c == '\'') {
            i = skipLiteral(s, i) - 1;
        } else if (c == '/' && i + 1 < s.size() && s[i + 1] == '/') {
            i = lineEnd(s, i);
        } else if (c == '/' && i + 1 < s.size() && s[i + 1] == '*') {
            const auto e = s.find("*/", i + 2);
            i = e == std::string::npos ? s.size() : e + 1;
        } else if (c == '{') {
            braces.push_back(i);
        } else if (c == '}' && !braces.empty()) {
            braces.pop_back();
        }
    }
    for (auto it = braces.rbegin(); it != braces.rend(); ++it) {
        if (auto f = functionOf(s, *it)) return f;
    }
    return std::nullopt;
}

/// How many calls of `name` the file has (its definition and declarations aside).
size_t callsOf(const std::string& s, const std::string& name) {
    size_t count = 0;
    for (size_t at = s.find(name); at != std::string::npos; at = s.find(name, at + 1)) {
        if (at > 0 && (isIdentChar(s[at - 1]) || s[at - 1] == '.')) continue;
        size_t paren = at + name.size();
        while (paren < s.size() && s[paren] == ' ') ++paren;
        if (paren >= s.size() || s[paren] != '(') continue;
        // the word before: a type (a declaration) or `co_await` / `return` / punctuation (a call)
        size_t b = at;
        while (b > 0 && std::isspace(static_cast<unsigned char>(s[b - 1]))) --b;
        if (b > 0 && (s[b - 1] == '>' || s[b - 1] == '&' || s[b - 1] == '*')) continue;
        if (b > 0 && isIdentChar(s[b - 1])) {
            size_t w = b;
            while (w > 0 && isIdentChar(s[w - 1])) --w;
            const auto word = s.substr(w, b - w);
            if (word != "co_await" && word != "return" && word != "else" && word != "case" && word != "do") continue;
        }
        ++count;
    }
    return count;
}

bool mentions(const std::string& s, Span r, const std::vector<std::string>& names) {
    for (size_t i = r.begin; i < r.end;) {
        if (!isIdentChar(s[i]) || (i > r.begin && (isIdentChar(s[i - 1]) || s[i - 1] == '.' || s[i - 1] == '>'))) {
            ++i;
            continue;
        }
        size_t e = i;
        while (e < r.end && isIdentChar(s[e])) ++e;
        if (std::ranges::find(names, s.substr(i, e - i)) != names.end()) return true;
        i = e;
    }
    return false;
}

/// A call in the text: `name(args)` and the `.retouch(...)` calls chained on it.
struct Call {
    size_t name = 0;          // where the callee begins
    std::string callee;       // `publish`, `act::chapter::foo`, `choose<X>` without the template arguments
    size_t open = 0, close = 0;
    std::vector<Span> args;
    std::vector<size_t> retouches;   // the `{` of each `.retouch({ ... })` chained on it
    size_t end = 0;           // after the last `)` of the chain
};

AOptional<Call> callAt(const std::string& s, size_t at) {
    Call c { .name = at };
    size_t i = at;
    while (i < s.size() && (isIdentChar(s[i]) || s[i] == ':')) ++i;
    c.callee = s.substr(at, i - at);
    if (c.callee.empty()) return std::nullopt;
    if (i < s.size() && s[i] == '<') {   // template arguments
        int depth = 0;
        for (; i < s.size(); ++i) {
            if (s[i] == '<') ++depth;
            else if (s[i] == '>' && --depth == 0) {
                ++i;
                break;
            } else if (s[i] == ';' || s[i] == '{') return std::nullopt;
        }
    }
    while (i < s.size() && s[i] == ' ') ++i;
    if (i >= s.size() || s[i] != '(') return std::nullopt;
    c.open = i;
    c.close = matching(s, i);
    if (c.close == std::string::npos) return std::nullopt;
    if (!trimmed(s, { c.open + 1, c.close }).empty()) c.args = splitArgs(s, { c.open + 1, c.close });
    c.end = c.close + 1;
    for (;;) {
        size_t k = c.end;
        while (k < s.size() && std::isspace(static_cast<unsigned char>(s[k]))) ++k;
        if (s.compare(k, 9, ".retouch(") != 0) break;
        const auto paren = k + 8;
        const auto close = matching(s, paren);
        if (close == std::string::npos) return std::nullopt;
        const auto brace = s.find('{', paren);
        if (brace != std::string::npos && brace < close) c.retouches.push_back(brace);
        c.end = close + 1;
    }
    return c;
}

size_t lineNumberAt(const std::string& s, size_t offset) { return size_t(std::count(s.begin(), s.begin() + std::ptrdiff_t(std::min(offset, s.size())), '\n')) + 1; }

/// The plain call of `callee` that the stack frame names (its line is one of the lines of the call).
AOptional<Call> plainCallAt(const std::string& s, int line, const std::string& callee) {
    const auto from = lineStart(s, std::max(1, line - 12));
    const auto to = lineStart(s, line + 1);
    if (from == std::string::npos) return std::nullopt;
    AOptional<Call> found;
    for (size_t at = s.find(callee, from); at != std::string::npos && at < (to == std::string::npos ? s.size() : to); at = s.find(callee, at + 1)) {
        if (at > 0 && (isIdentChar(s[at - 1]) || s[at - 1] == '.')) continue;
        auto c = callAt(s, at);
        if (!c || c->callee != callee || isDeclaration(s, c->close)) continue;
        if (int(lineNumberAt(s, c->name)) <= line && int(lineNumberAt(s, c->close)) >= line) found = std::move(c);
    }
    return found;
}

/// The `co_await call(...)` at `line:column` (the column is anywhere in it: gcc gives its end, clang its start).
AOptional<Call> awaitedCallAt(const std::string& s, int line, int column) {
    const auto start = lineStart(s, line);
    if (start == std::string::npos) return std::nullopt;
    const size_t offset = column > 0 ? std::min(start + size_t(column - 1), lineEnd(s, start)) : lineEnd(s, start);
    const auto earliest = lineStart(s, std::max(1, line - 20));
    for (size_t at = s.rfind("co_await", offset); at != std::string::npos && at >= earliest; at = at == 0 ? std::string::npos : s.rfind("co_await", at - 1)) {
        size_t i = at + 8;
        while (i < s.size() && std::isspace(static_cast<unsigned char>(s[i]))) ++i;
        auto c = callAt(s, i);
        if (!c) continue;
        if (column > 0 ? at <= offset && offset <= c->end : int(lineNumberAt(s, at)) <= line && int(lineNumberAt(s, c->end)) >= line) return c;
    }
    return std::nullopt;
}

/// A text change of the resolver, applied when the whole drag resolved.
struct Patch {
    AString file;
    Span span;
    std::string text;
};

/// Reads the sources the resolver goes to (the calls of a helper may be in another file).
using TextSource = std::function<AOptional<std::string>(const AString& file)>;

class Resolver {
public:
    Resolver(TextSource texts, const std::vector<CallSite>& callers) : mTexts(std::move(texts)), mCallers(callers) {}

    std::vector<Patch> patches;

    /// Writes `now` into the value `r` of `file` (whose text is `s`) where the game had `old`. `level`: which of the
    /// callers called the function holding `r`. `inPlace`: a literal here may change (false: the function is a helper
    /// called from several places and the value depends on its parameters). An error says what stopped it.
    AOptional<AString> resolve(const AString& file, const std::string& s, Span r, size_t level, const Values& old, const Values& now, bool inPlace) {
        r = unparenthesized(s, r);
        if (same(old, now)) return std::nullopt;
        const auto expr = AString(textOf(s, r));
        if (auto t = ternaryOf(s, r)) return branch(file, s, *t, level, old, now, inPlace);
        if (auto inner = bracedInner(s, r)) {
            const auto parts = splitArgs(s, *inner);
            if (parts.size() != old.size()) return "`" + expr + "` has " + AString::number(int(parts.size())) + " values, the field " + AString::number(int(old.size()));
            for (size_t i = 0; i < parts.size(); ++i) {
                if (auto e = resolve(file, s, parts[i], level, { old[i] }, { now[i] }, inPlace)) return e;
            }
            return std::nullopt;
        }
        if (auto v = numberOf(s, r)) {
            if (old.size() != 1) return "`" + expr + "` is one number, the field has " + AString::number(int(old.size()));
            if (!same(*v, old[0])) return stale(file, s, r, old);
            if (!inPlace) return calledFromSeveralPlaces(file, s, r);
            patches.push_back({ file, r, std::string(formatCoordinate(now[0])) });
            return std::nullopt;
        }
        if (auto p = pathOf(s, r)) return named(file, s, r, *p, level, old, now, inPlace);
        return "`" + expr + "` (" + file + ":" + AString::number(int(lineNumberAt(s, r.begin))) + ") is computed: make it a literal (an if/else per branch)";
    }

private:
    TextSource mTexts;
    const std::vector<CallSite>& mCallers;

    static AString stale(const AString& file, const std::string& s, Span r, const Values& old) {
        AString game;
        for (float v : old) game += (game.empty() ? "" : ", ") + formatCoordinate(v);
        return file + ":" + AString::number(int(lineNumberAt(s, r.begin))) + " has `" + AString(textOf(s, r)) + "` where the game has " + game +
               ": the file changed after the build (rebuild and reopen --edit)";
    }

    static AString calledFromSeveralPlaces(const AString& file, const std::string& s, Span r) {
        return "`" + AString(textOf(s, r)) + "` (" + file + ":" + AString::number(int(lineNumberAt(s, r.begin))) +
               ") is in a helper called from several places: it would move them all";
    }

    AOptional<AString> branch(const AString& file, const std::string& s, const Ternary& t, size_t level, const Values& old, const Values& now, bool inPlace) {
        const auto yes = literalOf(s, t.yes), no = literalOf(s, t.no);
        const bool yesOn = yes && same(*yes, old), noOn = no && same(*no, old);
        if (yesOn != noOn) return resolve(file, s, yesOn ? t.yes : t.no, level, old, now, inPlace);
        const auto expr = "`" + AString(textOf(s, { t.cond.begin, t.no.end })) + "` (" + file + ":" + AString::number(int(lineNumberAt(s, t.cond.begin))) + ")";
        if (yesOn) return expr + ": both branches are the game's value, can't tell which one is on: make it an if/else";
        if (yes && no) return stale(file, s, { t.cond.begin, t.no.end }, old);
        // a computed branch: the one that resolves to the game's value
        AOptional<std::vector<Patch>> taken;
        int ways = 0;
        for (const Span b : { t.yes, t.no }) {
            if (literalOf(s, b)) continue;
            Resolver dry(mTexts, mCallers);
            if (!dry.resolve(file, s, b, level, old, now, inPlace)) {
                ++ways;
                taken = std::move(dry.patches);
            }
        }
        if (ways != 1) return expr + ": can't tell which branch is on";
        patches.insert(patches.end(), taken->begin(), taken->end());
        return std::nullopt;
    }

    AOptional<AString> named(const AString& file, const std::string& s, Span r, const Path& p, size_t level, const Values& old, const Values& now, bool inPlace) {
        const auto where = file + ":" + AString::number(int(lineNumberAt(s, r.begin)));
        const auto fn = enclosingFunction(s, r.begin);
        const auto param = fn ? std::ranges::find(fn->params, p.name) : std::vector<std::string>::const_iterator {};
        if (!fn || param == fn->params.end()) {
            if (!isConstantName(p.name) || !p.field.empty()) {
                return "`" + AString(textOf(s, r)) + "` (" + where + ") is computed in the code: make it a literal (an if/else per branch)";
            }
            if (!inPlace) return calledFromSeveralPlaces(file, s, r);
            const auto value = constantValue(s, p.name);
            if (!value) return "`" + AString(p.name) + "` (" + where + ") is defined in another file: write a literal there";
            if (!same(*value, old)) return stale(file, s, r, old);
            const auto literal = literalFor(now);
            if (literal.empty()) return "`" + AString(p.name) + "` (" + where + "): no literal for " + AString::number(int(now.size())) + " values";
            patches.push_back({ file, r, std::string(literal) });
            return std::nullopt;
        }
        // a parameter: its argument at the call
        const auto fnName = fn->lambda ? std::string("a lambda") : "`" + fn->name + "`";
        if (fn->lambda || level >= mCallers.size()) return "`" + AString(p.name) + "` (" + where + ") is a parameter of " + AString(fnName) + ", its call is not known";
        const auto& site = mCallers[level];
        const auto text = mTexts(site.file);
        if (!text) return "can't read " + site.file;
        const auto call = site.awaited ? awaitedCallAt(*text, site.line, site.column) : plainCallAt(*text, site.line, std::string(site.callee));
        if (!call) return "can't find the call of " + AString(fnName) + " at " + site.where();
        if (call->callee != fn->name && !call->callee.ends_with("::" + fn->name)) return site.where() + " calls `" + AString(call->callee) + "`, not " + AString(fnName);
        const auto index = size_t(param - fn->params.begin());
        if (index >= call->args.size()) return site.where() + ": " + AString(fnName) + " is called without `" + AString(p.name) + "` (its default)";
        Span arg = call->args[index];
        if (!p.field.empty()) {
            const auto inner = bracedInner(*text, arg);
            const auto value = inner ? fieldValue(*text, inner->begin - 1, p.field) : std::nullopt;
            if (!value) return site.where() + ": `." + AString(p.field) + "` of `" + AString(p.name) + "` is not given there";
            arg = *value;
        }
        // there it may be a literal: in place, unless that function is a helper of several calls too
        const auto outer = enclosingFunction(*text, arg.begin);
        const bool outerInPlace = !outer || outer->lambda || callsOf(*text, outer->name) <= 1 || !mentions(*text, arg, outer->params);
        return resolve(site.file, *text, arg, level + 1, old, now, outerInPlace);
    }
};

/// Applies the patches to the texts (by file, from the end, so the offsets hold). False if two overlap.
bool applyPatches(std::map<AString, std::string>& texts, std::vector<Patch> patches) {
    std::ranges::sort(patches, [](const Patch& a, const Patch& b) { return a.file != b.file ? a.file < b.file : a.span.begin > b.span.begin; });
    for (size_t i = 0; i + 1 < patches.size(); ++i) {
        if (patches[i].file == patches[i + 1].file && patches[i + 1].span.end > patches[i].span.begin) return false;
    }
    for (const auto& p : patches) replaceKeepingLines(texts.at(p.file), p.span, p.text);
    return true;
}

/// The resolver on one text, no calls known (a text box: its `.at` is a ternary of its scene).
AOptional<std::vector<Patch>> resolveHere(const std::string& s, Span r, const Values& old, const Values& now) {
    const std::vector<CallSite> none;
    Resolver resolver([](const AString&) -> AOptional<std::string> { return std::nullopt; }, none);
    if (resolver.resolve({}, s, r, 0, old, now, true)) return std::nullopt;
    return std::move(resolver.patches);
}

}   // namespace

AOptional<AString> rewriteBubble(const AString& source, int line, const BubbleEdit& e) {
    const std::string& s = source;
    const auto start = lineStart(s, line);
    if (start == std::string::npos) return std::nullopt;
    const auto paren = callParen(s, start);
    if (paren == std::string::npos) return std::nullopt;
    const auto close = matching(s, paren);
    if (close == std::string::npos) return std::nullopt;
    auto args = splitArgs(s, { paren + 1, close });
    if (args.empty()) return std::nullopt;
    const auto first = trimmed(s, args[0]);
    if (first.empty()) return std::nullopt;
    if (std::ranges::find(NOT_TEXT_BOXES, calleeBefore(s, paren)) != NOT_TEXT_BOXES.end()) return std::nullopt;
    if (isDeclaration(s, close)) return std::nullopt;
    if (isHelperCall(s, first)) return std::nullopt;

    std::string out = s;
    // `kuni({ .text = "...", .kind = ... })`: the bare braces are the same aggregate, the position goes into it
    if (s[first.begin] == '{' || startsWith(s, first, "Say {") || startsWith(s, first, "kn::Say {") || startsWith(s, first, "Say{") ||
        startsWith(s, first, "kn::Say{")) {
        // kuni(Say { .text = "...", .spot = Spot::TOP, ... }): the fields of the aggregate
        const auto open = s.find('{', first.begin);
        const auto end = matching(s, open);
        if (end == std::string::npos || end > first.end) return std::nullopt;
        auto fields = splitArgs(s, { open + 1, end });
        auto find = [&](const char* name) -> int {
            for (size_t i = 0; i < fields.size(); ++i) {
                auto f = trimmed(s, fields[i]);
                if (startsWith(s, f, name) && (f.begin + std::strlen(name) >= f.end || !std::isalnum(static_cast<unsigned char>(s[f.begin + std::strlen(name)])))) return int(i);
            }
            return -1;
        };
        struct Edit {
            Span span;
            std::string text;
        };
        std::vector<Edit> edits;
        std::map<std::string, std::string> pending;   // fields the call does not have yet: name -> value
        auto valueSpan = [&](int i) {
            auto f = trimmed(s, fields[size_t(i)]);
            auto eq = s.find('=', f.begin);
            return trimmed(s, { eq + 1, f.end });
        };
        // a computed position (`.at = at.a`) is the story's: refuse instead of hardcoding it. A ternary
        // (`Point { 0.3f, quit && recall ? 0.62f : 0.8f }`) is written in the branch the game took (by the value it had)
        bool atWritten = false;
        if (const int i = find(".at"); i >= 0 && !isLiteralValue(s, valueSpan(i))) {
            if (!e.storyAt) return std::nullopt;
            auto patches = resolveHere(s, valueSpan(i), valuesOf(*e.storyAt), valuesOf(e.at));
            if (!patches) return std::nullopt;
            for (auto& p : *patches) edits.push_back({ p.span, std::move(p.text) });
            atWritten = true;
        }
        for (const char* name : { ".width", ".tailAt" }) {
            if (const int i = find(name); i >= 0 && !isLiteralValue(s, valueSpan(i))) return std::nullopt;
        }
        auto remove = [&](int i) {
            // the whole field with the comma before it (the first field: with the comma after it)
            Span f = fields[size_t(i)];
            Span t = trimmed(s, f);
            size_t b = i > 0 ? fields[size_t(i) - 1].end : t.begin;
            size_t en = t.end;
            if (i == 0) en = std::min(f.end + 1, end);
            edits.push_back({ { b, en }, "" });
        };
        auto set = [&](const char* name, AOptional<std::string> value) {
            int i = find((std::string(".") + name).c_str());
            if (i >= 0) {
                if (value) edits.push_back({ valueSpan(i), *value });
                else remove(i);
            } else if (value) {
                pending[name] = *value;
            }
        };
        if (!atWritten) set("at", std::string(pointLiteral(e.at)));
        if (e.width) set("width", std::string(formatCoordinate(*e.width)));
        set("spot", std::nullopt);
        if (e.kind) {
            const bool speech = *e.kind == BubbleKind::SPEECH;
            set("kind", speech ? AOptional<std::string>() : AOptional<std::string>(kindEnum(*e.kind)));
        }
        set("target", e.target.empty() ? AOptional<std::string>() : AOptional<std::string>("\"" + std::string(e.target) + "\""));
        set("tailAt", e.tailAt ? AOptional<std::string>(std::string(pointLiteral(*e.tailAt))) : AOptional<std::string>());
        set("noTail", e.noTail ? AOptional<std::string>("true") : AOptional<std::string>());
        if (e.join) {
            const int j = find(".join");
            if (!*e.join) {
                if (j >= 0) remove(j);
            } else if (j >= 0) {
                edits.push_back({ valueSpan(j), "true" });
            } else {
                pending["join"] = "true";
            }
        }
        if (!pending.empty()) {
            // C++ wants the designators in the order of `Say`: every new field goes right after the last present field
            // that comes before it (what is not there yet counts too, so the new ones keep the order among themselves)
            static const char* const ORDER[] = { "text", "kind", "at", "spot", "join", "width", "target", "noTail", "tailAt" };
            std::map<size_t, std::string> inserts;   // position -> text
            std::map<std::string, size_t> placed;    // name -> where its text ends (new fields: where they were put)
            const size_t allEnd = trimmed(s, { open + 1, end }).end;
            for (const char* name : ORDER) {
                if (const int i = find((std::string(".") + name).c_str()); i >= 0) placed[name] = trimmed(s, fields[size_t(i)]).end;
                auto it = pending.find(name);
                if (it == pending.end()) continue;
                size_t pos = std::string::npos;
                for (const auto& [other, where] : placed) {
                    if (other == name) continue;
                    if (std::find_if(std::begin(ORDER), std::end(ORDER), [&](const char* o) { return other == o; }) <
                        std::find_if(std::begin(ORDER), std::end(ORDER), [&](const char* o) { return name == std::string(o); })) {
                        pos = pos == std::string::npos ? where : std::max(pos, where);
                    }
                }
                if (pos == std::string::npos) pos = allEnd;
                inserts[pos] += std::string(", .") + name + " = " + it->second;
                placed[name] = pos;
            }
            for (const auto& [pos, text] : inserts) edits.push_back({ { pos, pos }, text });
        }
        std::sort(edits.begin(), edits.end(), [](const Edit& a, const Edit& b) {
            return a.span.begin != b.span.begin ? a.span.begin > b.span.begin : a.span.end > b.span.end;   // a removal before an insertion at its start
        });
        for (const auto& ed : edits) replaceKeepingLines(out, ed.span, ed.text);
        return AString(out);
    }

    // a call with the text first: narrate("...", ...), kuni("...", ...), papik.think("...", ...)
    // the arguments after the text are the position: a computed one (`narrate("x", at.c)`) is the story's
    for (size_t i = 1; i < args.size(); ++i) {
        if (!isLiteralValue(s, args[i])) return std::nullopt;
    }
    const std::string arg0 = s.substr(first.begin, first.end - first.begin);
    size_t calleeBegin = start;
    const auto aw = s.find("co_await", start);
    const bool hasAwait = aw != std::string::npos && aw < paren;
    std::string callee;
    if (hasAwait) {
        calleeBegin = aw + 8;
        while (calleeBegin < paren && std::isspace(static_cast<unsigned char>(s[calleeBegin]))) ++calleeBegin;
        callee = s.substr(calleeBegin, paren - calleeBegin);
        while (!callee.empty() && std::isspace(static_cast<unsigned char>(callee.back()))) callee.pop_back();
    }

    std::string tail = ", " + std::string(pointLiteral(e.at));
    std::string head = callee;   // the new callee
    std::string call;            // what goes between the parentheses
    if (hasAwait && !callee.empty() && (endsWith(callee, "narrate") || endsWith(callee, "sfx"))) {
        // the narrator: narration <-> sound effect
        const bool wasSfx = endsWith(callee, "sfx");
        const std::string prefix = callee.substr(0, callee.size() - (wasSfx ? 3 : 7));
        BubbleKind kind = wasSfx ? BubbleKind::SFX : BubbleKind::NARRATION;
        if (e.kind && (*e.kind == BubbleKind::SFX || *e.kind == BubbleKind::NARRATION)) kind = *e.kind;
        head = prefix + (kind == BubbleKind::SFX ? "sfx" : "narrate");
        if (e.width && kind == BubbleKind::NARRATION) tail += ", " + std::string(formatCoordinate(*e.width));
        call = arg0 + tail;
    } else if (hasAwait && !callee.empty()) {
        // a character: speech, whisper, thought, shout (and the tail target)
        std::string base = callee, suffix;
        if (auto dot = callee.rfind('.'); dot != std::string::npos) {
            suffix = callee.substr(dot + 1);
            if (suffix == "think" || suffix == "whisper" || suffix == "shout") base = callee.substr(0, dot);
            else suffix.clear();
        }
        BubbleKind kind = suffix == "think" ? BubbleKind::THOUGHT : suffix == "whisper" ? BubbleKind::WHISPER :
                          suffix == "shout" ? BubbleKind::SHOUT : BubbleKind::SPEECH;
        if (e.kind && *e.kind != BubbleKind::NARRATION && *e.kind != BubbleKind::SFX) kind = *e.kind;
        const bool join = e.join.valueOr(false);
        if (e.target.empty() && !e.noTail && !e.tailAt && !join) {
            head = base + (kind == BubbleKind::SPEECH ? "" : std::string(".") + kindMethod(kind));
            if (e.width) tail += ", " + std::string(formatCoordinate(*e.width));
            call = arg0 + tail;
        } else {
            // the target has no argument of its own: the Say form
            head = base;
            call = "Say { .text = " + arg0;
            if (kind != BubbleKind::SPEECH) call += std::string(", .kind = ") + kindEnum(kind);
            call += ", .at = " + std::string(pointLiteral(e.at));
            if (join) call += ", .join = true";
            if (e.width) call += ", .width = " + std::string(formatCoordinate(*e.width));
            if (e.tailAt) call += ", .tailAt = " + std::string(pointLiteral(*e.tailAt));
            if (!e.target.empty()) call += ", .target = \"" + std::string(e.target) + "\"";
            if (e.noTail) call += ", .noTail = true";
            call += " }";
        }
    } else {
        // not a `co_await call(` line: only the position, the arguments after the text
        if (e.width) tail += ", " + std::string(formatCoordinate(*e.width));
        const std::string old = s.substr(first.end, close - first.end);
        if (old == tail) return source;
        replaceKeepingLines(out, { first.end, close }, tail);
        return AString(out);
    }

    const Span whole { calleeBegin, close + 1 };
    std::string replacement = head + "(" + call;
    const auto padding = int(countNewlines(s, whole)) - int(std::count(replacement.begin(), replacement.end(), '\n'));
    if (padding > 0) replacement += std::string(size_t(padding), '\n');   // the lines of the running game stay valid
    replacement += ")";
    if (s.compare(calleeBegin, close + 1 - calleeBegin, replacement) == 0) return source;
    out.replace(whole.begin, whole.end - whole.begin, replacement);
    return AString(out);
}

AOptional<AString> rewriteDelete(const AString& source, int line) {
    const std::string& s = source;
    const auto start = lineStart(s, line);
    if (start == std::string::npos) return std::nullopt;
    const auto paren = callParen(s, start);
    if (paren == std::string::npos) return std::nullopt;
    // only `[co_await] [obj.]call(` before the paren: not an assignment, not a branch of an `if`
    size_t from = start;
    while (from < paren && std::isspace(static_cast<unsigned char>(s[from]))) ++from;
    for (size_t i = from; i < paren; ++i) {
        const char c = s[i];
        if (!(std::isalnum(static_cast<unsigned char>(c)) || c == '_' || c == '.' || c == ':' || c == ' ')) return std::nullopt;
    }
    if (s.compare(from, 2, "if") == 0 || s.compare(from, 4, "else") == 0 || s.compare(from, 5, "while") == 0) return std::nullopt;
    const auto close = matching(s, paren);
    if (close == std::string::npos) return std::nullopt;
    size_t semi = close + 1;
    while (semi < s.size() && std::isspace(static_cast<unsigned char>(s[semi]))) ++semi;
    if (semi >= s.size() || s[semi] != ';') return std::nullopt;
    std::string out = s;
    // the statement is commented out, not erased: the author can bring it back. A comment after the `;` stays as it is
    size_t tailEnd = semi + 1;
    while (tailEnd < s.size() && (s[tailEnd] == ' ' || s[tailEnd] == '\t')) ++tailEnd;
    const bool tailIsCode = tailEnd < s.size() && s[tailEnd] != '\n' && s[tailEnd] != '\r' && s.compare(tailEnd, 2, "//") != 0;
    const std::string statement = s.substr(from, semi + 1 - from);
    if (tailIsCode) {
        // other code follows on the last line: only a block comment can leave it alone
        if (statement.find("*/") != std::string::npos) return std::nullopt;
        out.replace(from, semi + 1 - from, "/* " + statement + " */");
        return AString(out);
    }
    // `//` before every line of the statement (after its indentation); no line is added, the lines stay valid
    std::string commented;
    size_t pos = start;
    while (pos < semi + 1) {
        size_t lineEnd = s.find('\n', pos);
        if (lineEnd == std::string::npos || lineEnd > semi) lineEnd = semi + 1;
        size_t text = pos;
        while (text < lineEnd && (s[text] == ' ' || s[text] == '\t')) ++text;
        commented.append(s, pos, text - pos);
        if (text < lineEnd) commented += "// ";
        commented.append(s, text, lineEnd - text);
        if (lineEnd < semi + 1) commented += '\n';
        pos = lineEnd + 1;
    }
    out.replace(start, semi + 1 - start, commented);
    return AString(out);
}

namespace {

AString quadLiteral(const Quad& q);   // below, with the panel literals

/// `call` (`screenArea({ ... })`) right after the `screen(...);` statement at `line`, in place of a screenArea() or
/// screenCorners() that is there.
AOptional<AString> rewriteScreenPlacement(const AString& source, int line, const std::string& call) {
    const std::string& s = source;
    const auto start = lineStart(s, line);
    if (start == std::string::npos) return std::nullopt;
    const auto paren = callParen(s, start, "screen(");
    if (paren == std::string::npos) return std::nullopt;
    const auto close = matching(s, paren);
    if (close == std::string::npos) return std::nullopt;
    const auto semi = s.find(';', close);
    if (semi == std::string::npos) return std::nullopt;
    for (size_t i = close + 1; i < semi; ++i) if (!std::isspace(static_cast<unsigned char>(s[i]))) return std::nullopt;
    std::string out = s;
    // an earlier placement on the same line right after the statement
    size_t next = semi + 1;
    while (next < s.size() && (s[next] == ' ' || s[next] == '\t')) ++next;
    for (std::string_view name : { std::string_view("screenArea("), std::string_view("screenCorners(") }) {
        if (s.compare(next, name.size(), name) != 0) continue;
        const auto c2 = matching(s, next + name.size() - 1);
        if (c2 == std::string::npos) return std::nullopt;
        replaceKeepingLines(out, { next, c2 + 1 }, call);
        return AString(out);
    }
    out.insert(semi + 1, " " + call + ";");
    return AString(out);
}

}   // namespace

AOptional<AString> rewriteScreenArea(const AString& source, int line, const Rect& area) {
    const std::string literal = "{ " + std::string(formatCoordinate(area.x)) + ", " + std::string(formatCoordinate(area.y)) + ", " +
                                std::string(formatCoordinate(area.w)) + ", " + std::string(formatCoordinate(area.h)) + " }";
    return rewriteScreenPlacement(source, line, "screenArea(" + literal + ")");
}

AOptional<AString> rewriteScreenCorners(const AString& source, int line, const Quad& corners) {
    return rewriteScreenPlacement(source, line, "screenCorners(" + std::string(quadLiteral(corners)) + ")");
}

APath repositoryRoot() {
    std::string file = __FILE__;   // <repo>/engine/src/kn/edit/SourceEdit.cpp
    if (auto cut = file.find("/engine/src/"); cut != std::string::npos) return APath(file.substr(0, cut));
    return APath(".");
}

AOptional<AString> readText(const APath& path) {
    try {
        AByteBuffer buf;
        buf << AFileInputStream(path);
        return AString(std::string(reinterpret_cast<const char*>(buf.data()), buf.size()));
    } catch (const AException& e) {
        ALogger::warn(LOG_TAG) << "can't read " << path << ": " << e;
        return std::nullopt;
    }
}

AString lineOf(const AString& text, int line) {
    const std::string& s = text;
    const auto start = lineStart(s, line);
    if (start == std::string::npos) return {};
    return AString(s.substr(start, lineEnd(s, start) - start));
}

namespace {

struct Origin {
    AString file;
    int line = 0;
};

AOptional<Origin> parseOrigin(const AString& origin) {
    auto colon = origin.rfind(':');
    if (colon == std::string::npos || origin.empty()) return std::nullopt;
    Origin o { AString(origin.substr(0, colon)), std::atoi(origin.c_str() + colon + 1) };
    if (o.line <= 0) return std::nullopt;
    return o;
}

}   // namespace

PageEdit pageEditOf(const Page& page, const Touched& touched, const APath& root) {
    PageEdit edit { .panelCount = page.panels.size() };
    for (size_t pi = 0; pi < page.panels.size(); ++pi) {
        const auto& p = page.panels[pi];
        if (p.vn) continue;
        const bool framed = touched.framed.contains(pi);
        const bool reshaped = touched.reshaped.contains(pi);
        if (!p.origin.empty() && (framed || reshaped)) {
            PanelEdit pe {
                .origin = p.origin,
                .panel = pi,
                .bg = p.bg,
                .rect = p.rect,
                .quad = p.quad,
                .reshaped = reshaped,
                .story = p.story,
                .retouchOrigin = p.retouchOrigin,
                .sceneOrdinal = p.sceneOrdinal,
                .callers = callersOf(p.callers, root),
            };
            if (framed) {
                pe.focus = p.focus;
                pe.zoom = p.zoom;
            }
            // kn::retouch reframes the last panel of its call: a later panel of the same call takes it
            if (!pe.callers.empty() && !pe.callers.front().awaited) {
                for (size_t later = pi + 1; later < page.panels.size(); ++later) {
                    const auto next = callersOf(page.panels[later].callers, root);
                    if (!next.empty() && next.front() == pe.callers.front()) pe.lastOfCall = false;
                }
            }
            edit.panels.push_back(std::move(pe));
        }
        if ((p.screenArea || p.screenCorners) && !p.screenOrigin.empty()) {
            edit.screens.push_back({ .origin = p.screenOrigin, .panel = pi, .area = p.screenArea.valueOr(Rect {}), .corners = p.screenCorners });
        }
        for (const auto& b : p.bubbles) {
            if (b.origin.empty() || !b.at) continue;
            edit.bubbles.push_back({ .origin = b.origin, .at = *b.at, .width = b.width, .kind = b.kind, .target = b.target,
                                     .noTail = b.noTail, .tailAt = b.tailAt, .join = b.join, .storyAt = b.storyAt,
                                     .panel = pi, .seq = b.seq, .speaker = b.speaker, .text = b.text });
        }
    }
    return edit;
}

SourceGuard::SourceGuard(time_t builtAt, std::map<APath, APath> objects) : mBuiltAt(builtAt), mObjects(std::move(objects)) {
    takeObjectTimes();
}

void SourceGuard::takeObjectTimes() {
    mCompiled.clear();
    for (const auto& [source, object] : mObjects) {
        if (!object.isRegularFileExists()) continue;
        // before the first reload the binary is what runs: an object file rebuilt and not linked yet is not
        const auto written = object.fileModifyTime();
        mCompiled[source] = mGeneration == 0 ? std::min(written, mBuiltAt) : written;
    }
}

void SourceGuard::rebase() {
    ++mGeneration;
    mFramed.clear();   // keyed by the old lines; the code gives the frames now
    takeObjectTimes();
    // a source compiled as it is has the lines of its text now (the baseline comes again from it); one still newer than
    // its object file was not rebuilt and keeps its baseline (a source outside `objects`: rebuilt as far as the guard knows)
    std::erase_if(mBaseline, [&](const auto& entry) {
        const auto now = mCompiled.find(entry.first);
        return now == mCompiled.end() || !entry.first.isRegularFileExists() || entry.first.fileModifyTime() <= now->second;
    });
}

SourceGuard::Probe SourceGuard::probe() const {
    Probe probe { .generation = mGeneration };
    for (const auto& [source, object] : mObjects) {
        if (!source.isRegularFileExists()) continue;
        const auto modified = source.fileModifyTime();
        const bool newer = modified > builtAt(source);
        if (auto it = mBaseline.find(source); it != mBaseline.end()) {
            if (modified >= builtAt(source) && readText(source) != *it->second) probe.ahead.push_back(source);
            continue;
        }
        if (newer) {
            probe.ahead.push_back(source);
            continue;
        }
        // as compiled: its text is the baseline, if nobody writes it while it is read
        auto text = readText(source);
        if (text && source.fileModifyTime() == modified) probe.baselines[source] = _new<const AString>(std::move(*text));
    }
    return probe;
}

void SourceGuard::adopt(Probe probe) {
    if (probe.generation != mGeneration) return;
    for (auto& [source, text] : probe.baselines) mBaseline.try_emplace(source, std::move(text));
}

namespace {

std::vector<std::string_view> splitLines(std::string_view s) {
    std::vector<std::string_view> lines;
    for (size_t start = 0;;) {
        const auto end = s.find('\n', start);
        lines.push_back(s.substr(start, end == std::string_view::npos ? std::string_view::npos : end - start));
        if (end == std::string_view::npos) return lines;
        start = end + 1;
    }
}

}   // namespace

LineMap mapLines(std::string_view from, std::string_view to) {
    const auto a = splitLines(from), b = splitLines(to);
    std::vector<int> map(a.size(), 0);
    // the common head and tail first: an edit is one place, the rest is the same
    size_t head = 0;
    while (head < a.size() && head < b.size() && a[head] == b[head]) {
        map[head] = int(head) + 1;
        ++head;
    }
    size_t tail = 0;
    while (tail < a.size() - head && tail < b.size() - head && a[a.size() - 1 - tail] == b[b.size() - 1 - tail]) {
        map[a.size() - 1 - tail] = int(b.size() - tail);
        ++tail;
    }
    // the middle: the longest common subsequence (a big rewrite of a big file is left unmatched: refused, not guessed)
    const size_t n = a.size() - head - tail, m = b.size() - head - tail;
    constexpr size_t MAX_CELLS = 4'000'000;
    if (n == 0 || m == 0 || (n + 1) * (m + 1) > MAX_CELLS) return LineMap(std::move(map));
    std::vector<uint32_t> lcs((n + 1) * (m + 1), 0);
    const auto at = [&](size_t i, size_t j) -> uint32_t& { return lcs[i * (m + 1) + j]; };
    for (size_t i = n; i-- > 0;) {
        for (size_t j = m; j-- > 0;) {
            at(i, j) = a[head + i] == b[head + j] ? at(i + 1, j + 1) + 1 : std::max(at(i + 1, j), at(i, j + 1));
        }
    }
    for (size_t i = 0, j = 0; i < n && j < m;) {
        if (a[head + i] == b[head + j]) {
            map[head + i] = int(head + j) + 1;
            ++i;
            ++j;
        } else if (at(i + 1, j) >= at(i, j + 1)) {
            ++i;
        } else {
            ++j;
        }
    }
    return LineMap(std::move(map));
}

time_t SourceGuard::builtAt(const APath& path) const {
    if (auto it = mCompiled.find(path); it != mCompiled.end()) return it->second;
    return mBuiltAt;
}

std::variant<LineMap, AString> SourceGuard::lines(const APath& path, const AString& text) const {
    if (auto it = mBaseline.find(path); it != mBaseline.end()) {
        if (*it->second == text) return LineMap {};
        return mapLines(std::string_view(*it->second), std::string_view(text));
    }
    if (path.fileModifyTime() > builtAt(path)) return AString("changed after the build: F9 rebuilds, it is written after the reload");
    return LineMap {};
}

void SourceGuard::seen(const APath& path, const AString& text) {
    mBaseline.try_emplace(path, _new<const AString>(text));
}

void SourceGuard::wrote(const APath& path, const AString& text, const LineMap& lines) {
    auto it = mBaseline.find(path);
    if (it == mBaseline.end() || lines.identity()) {
        mBaseline[path] = _new<const AString>(text);
        return;
    }
    // the baseline keeps its lines (the running code's), each with the text its line has now
    const auto now = splitLines(text);
    const auto old = splitLines(*it->second);
    std::string base;
    for (size_t i = 0; i < old.size(); ++i) {
        const int line = lines.at(int(i) + 1);
        base += line > 0 && size_t(line) <= now.size() ? now[size_t(line) - 1] : old[i];
        if (i + 1 < old.size()) base += '\n';
    }
    it->second = _new<const AString>(std::move(base));
}

namespace {
std::map<APath, APath>& objectRegistry() {
    static std::map<APath, APath> registry;
    return registry;
}
}   // namespace

void SourceGuard::registerObjects(AStringView sourceDir, AStringView objects) {
    // ".../build/story/CMakeFiles/kn_story.dir/./src/story/00_prologue/Iter1.cpp.o" -> "<sourceDir>/src/story/00_prologue/Iter1.cpp"
    for (const auto& object : AString(objects).split(';')) {
        const auto dir = object.find(".dir/");
        if (dir == std::string::npos || !object.endsWith(".o")) continue;
        AString relative = object.substr(dir + 5, object.length() - dir - 5 - 2);
        while (relative.startsWith("./")) relative = relative.substr(2);
        objectRegistry()[APath(sourceDir).file(relative)] = APath(object);
    }
}

const std::map<APath, APath>& SourceGuard::registeredObjects() { return objectRegistry(); }

namespace {
AOptional<StoryBuild>& storyBuildSlot() {
    static AOptional<StoryBuild> build;
    return build;
}
}   // namespace

void registerStoryBuild(StoryBuild build) { storyBuildSlot() = std::move(build); }
const AOptional<StoryBuild>& storyBuild() { return storyBuildSlot(); }

AOptional<Framing> SourceGuard::framed(const AString& key) const {
    if (auto it = mFramed.find(key); it != mFramed.end()) return it->second;
    return std::nullopt;
}

namespace {

/// The sources one apply() reads and changes: loaded once, checked by the guard, written at the end.
class Workspace {
public:
    Workspace(const APath& root, SourceGuard& guard) : mRoot(root), mGuard(guard) {}

    std::map<AString, std::string> texts;   // file -> its text as changed so far
    bool guardRefused = false;              // a load was refused by the guard since this was reset (the source is ahead of the code)

    /// Loads `file`; why it can't be changed if it can't.
    AOptional<AString> load(const AString& file) {
        if (texts.contains(file)) return std::nullopt;
        if (auto it = mRefused.find(file); it != mRefused.end()) {
            guardRefused = guardRefused || mByGuard.contains(file);
            return it->second;
        }
        const auto path = mRoot / file;
        auto text = readText(path);
        if (!text) return mRefused[file] = "can't read " + file;
        auto lines = mGuard.lines(path, *text);
        if (const auto* why = std::get_if<AString>(&lines)) {
            mByGuard.insert(file);
            guardRefused = true;
            return mRefused[file] = file + ": not written, " + *why;
        }
        auto& map = mLines[file] = std::get<LineMap>(std::move(lines));
        if (map.identity()) mGuard.seen(path, *text);
        mOriginal[file] = *text;
        texts[file] = std::move(*text);
        return std::nullopt;
    }

    /// The line `line` of the running code has in the loaded `file` now (LineMap); 0 = it was changed itself.
    [[nodiscard]] int line(const AString& file, int line) const { return mLines.at(file).at(line); }

    /// A reader for the Resolver: the current text, or nothing if the file can't be changed.
    TextSource source() {
        return [this](const AString& file) -> AOptional<std::string> {
            if (load(file)) return std::nullopt;
            return texts.at(file);
        };
    }

    /// Writes the changed files; the warnings of the writes that failed.
    /// The text of `file` differs from what was read.
    [[nodiscard]] bool changed(const AString& file) const { return texts.at(file) != mOriginal.at(file); }

    std::vector<AString> commit() {
        std::vector<AString> warnings;
        for (auto& [file, text] : texts) {
            if (text == mOriginal.at(file)) continue;
            const auto path = mRoot / file;
            try {
                AFileOutputStream(path) << AString(text);
                mGuard.wrote(path, AString(text), mLines.at(file));
            } catch (const AException& e) {
                warnings.push_back("can't write " + file + ": " + e.getMessage());
            }
        }
        return warnings;
    }

private:
    APath mRoot;
    SourceGuard& mGuard;
    std::map<AString, std::string> mOriginal;
    std::map<AString, AString> mRefused;
    std::set<AString> mByGuard;   // the refused files the guard refused
    std::map<AString, LineMap> mLines;   // loaded file -> where the lines of the running code are in it
};

/// Why a line of the running code can't be written: someone changed that line itself.
AString lineChanged(const AString& where) {
    return where + ": this very line was changed under --edit (another session or the IDE): F9 rebuilds, it is written after the reload";
}

/// The fields of a panel the author changed.
enum class Field { SHAPE, FOCUS, ZOOM };

AString rectLiteral(Rect r) { return literalFor(valuesOf(r)); }
AString quadLiteral(const Quad& q) {
    AString s = "Quad { ";
    for (size_t i = 0; i < 4; ++i) s += "{ " + formatCoordinate(q[i].x) + ", " + formatCoordinate(q[i].y) + " }" + (i < 3 ? ", " : " ");
    return s + "}";
}

/// The `.retouch({ ... })` / `retouch({ ... })` fields for `fields` of the panel.
const std::vector<std::string> RETOUCH_ORDER = { "panel", "rect", "quad", "focus", "zoom" };

bool setRetouchFields(std::string& s, size_t open, const PanelEdit& p, const std::set<Field>& fields) {
    auto after = [](std::string_view name) {
        std::vector<std::string> before;
        for (const auto& n : RETOUCH_ORDER) {
            if (n == name) break;
            before.push_back(n);
        }
        return before;
    };
    auto set = [&](const std::string& name, const AString& literal, bool remove = false) {
        return setField(s, open, name, std::string(literal), remove, after(name), true);
    };
    if (fields.contains(Field::SHAPE)) {
        if (!set("rect", rectLiteral(p.rect))) return false;
        if (!set("quad", quadLiteral(p.quad), p.quad.isRect())) return false;
    }
    if (fields.contains(Field::FOCUS) && p.focus && !set("focus", literalFor(valuesOf(*p.focus)))) return false;
    if (fields.contains(Field::ZOOM) && p.zoom && !set("zoom", formatCoordinate(*p.zoom))) return false;
    return true;
}

std::string retouchLiteral(const PanelEdit& p, const std::set<Field>& fields, bool withPanel) {
    std::string s = "{}";
    if (withPanel && p.sceneOrdinal != 0) setField(s, 0, "panel", std::to_string(p.sceneOrdinal), false, {});
    setRetouchFields(s, 0, p, fields);
    return s;
}

/// `.panel = k` of the retouch at `open` (absent: 0).
int retouchPanel(const std::string& s, size_t open) {
    const auto v = fieldValue(s, open, "panel");
    if (!v) return 0;
    return int(numberOf(s, *v).valueOr(-1));
}

/// Rewrites the retouch that already frames the panel (Panel::retouchOrigin).
AOptional<AString> rewriteRetouch(Workspace& ws, const PanelEdit& p, const std::set<Field>& fields) {
    const auto o = parseOrigin(p.retouchOrigin);
    if (!o) return "no source position of its retouch";
    if (auto e = ws.load(o->file)) return e;
    auto& s = ws.texts.at(o->file);
    const auto start = lineStart(s, o->line);
    if (start == std::string::npos) return p.retouchOrigin + ": no such line";
    // gcc puts the line of a call at its end: the retouch may begin a few lines above
    const auto from = lineStart(s, std::max(1, o->line - 6));
    const auto to = lineEnd(s, start);
    size_t chosen = std::string::npos;
    for (size_t at = s.find("retouch(", from); at != std::string::npos && at < to; at = s.find("retouch(", at + 1)) {
        const auto close = matching(s, at + 7);
        if (close == std::string::npos || close < start) continue;
        const auto open = s.find('{', at);
        if (open == std::string::npos || open > close) continue;
        const bool chained = at > 0 && s[at - 1] == '.';   // Scene::retouch: by its `.panel`; kn::retouch: the last panel
        if (!chained || retouchPanel(s, open) == p.sceneOrdinal) chosen = open;
    }
    if (chosen == std::string::npos) return p.retouchOrigin + ": its retouch({ ... }) is not there";
    if (!setRetouchFields(s, chosen, p, fields)) return p.retouchOrigin + ": can't write into its retouch";
    return std::nullopt;
}

/// Adds (or rewrites) the retouch at the innermost call of the helper that made the panel.
AOptional<AString> writeRetouch(Workspace& ws, const PanelEdit& p, const std::set<Field>& fields) {
    if (p.callers.empty()) return "nobody called it with the values: there is no place for a retouch";
    const auto& site = p.callers.front();
    if (auto e = ws.load(site.file)) return e;
    auto& s = ws.texts.at(site.file);
    if (site.awaited) {
        const auto call = awaitedCallAt(s, site.line, site.column);
        if (!call) return site.where() + ": the co_await of the scene is not a call (`co_await scene(...)`): add `.retouch({ ... })` to it by hand";
        for (const auto open : call->retouches) {
            if (retouchPanel(s, open) != p.sceneOrdinal) continue;
            if (!setRetouchFields(s, open, p, fields)) return site.where() + ": can't write into its .retouch";
            return std::nullopt;
        }
        s.insert(call->end, ".retouch(" + retouchLiteral(p, fields, true) + ")");
        return std::nullopt;
    }
    const auto call = plainCallAt(s, site.line, std::string(site.callee));
    if (!call) return site.where() + ": the call of `" + site.callee + "` is not found there";
    if (!p.lastOfCall) return site.where() + ": `" + site.callee + "` makes more panels after this one: kn::retouch() frames only the last; make the helper take this one's frame";
    // `meiChat(...);` as a statement of its own: `retouch(...)` right after it is the same road
    size_t semi = call->close + 1;
    while (semi < s.size() && std::isspace(static_cast<unsigned char>(s[semi]))) ++semi;
    size_t before = call->name;
    while (before > 0 && std::isspace(static_cast<unsigned char>(s[before - 1]))) --before;
    const bool statement = semi < s.size() && s[semi] == ';' && (before == 0 || s[before - 1] == ';' || s[before - 1] == '{' || s[before - 1] == '}');
    if (!statement) return site.where() + ": `" + site.callee + "(...)` is not a statement of its own (an if without braces?): put it in `{ }`";
    size_t next = semi + 1;
    while (next < s.size() && (s[next] == ' ' || s[next] == '\t')) ++next;
    if (s.compare(next, 8, "retouch(") == 0) {
        const auto open = s.find('{', next);
        if (open == std::string::npos || !setRetouchFields(s, open, p, fields)) return site.where() + ": can't write into its retouch";
        return std::nullopt;
    }
    s.insert(semi + 1, " retouch(" + retouchLiteral(p, fields, false) + ");");
    return std::nullopt;
}

/// The value span of `.name` of the panel() call at `line`.
AOptional<Span> panelFieldValue(const std::string& s, int line, std::string_view name) {
    const auto open = panelArgsOpen(s, line);
    if (open == std::string::npos) return std::nullopt;
    return fieldValue(s, open, name);
}

/// The identity of a panel for SourceGuard::framed.
AString panelKey(const PanelEdit& p) {
    return p.origin + "|" + (p.callers.empty() ? AString {} : p.callers.front().where()) + "|" + AString::number(p.sceneOrdinal);
}

/// `p` with the lines of the running code moved to where they are in the sources now (LineMap). The error: its panel()
/// line or its retouch was changed itself (ws.guardRefused: worth retrying after the reload).
std::variant<PanelEdit, AString> movedPanel(Workspace& ws, PanelEdit p) {
    const auto move = [&](AString& origin) -> AOptional<AString> {
        const auto o = parseOrigin(origin);
        if (!o) return std::nullopt;
        if (auto e = ws.load(o->file)) return e;
        const int line = ws.line(o->file, o->line);
        if (line == 0) {
            ws.guardRefused = true;
            return lineChanged(origin);
        }
        origin = o->file + ":" + AString::number(line);
        return std::nullopt;
    };
    if (auto e = move(p.origin)) return *e;
    if (auto e = move(p.retouchOrigin)) return *e;
    for (size_t i = 0; i < p.callers.size(); ++i) {
        auto& site = p.callers[i];
        const int line = ws.load(site.file) ? 0 : ws.line(site.file, site.line);
        if (line == 0) {
            p.callers.resize(i);   // the calls from there on are not known any more
            break;
        }
        site.line = line;
    }
    return p;
}

/// Writes one dragged panel: the literals of its panel() line, the branch of a ternary, the argument of the helper's
/// call, or a retouch at that call. The error says what is left and what to do.
/// `key`: panelKey of the panel as the running code has it (its lines do not move with the source).
AOptional<AString> writePanel(Workspace& ws, const PanelEdit& p, SourceGuard& guard, const AString& key) {
    std::set<Field> fields;
    if (p.reshaped) fields.insert(Field::SHAPE);
    if (p.focus) fields.insert(Field::FOCUS);
    if (p.zoom) fields.insert(Field::ZOOM);
    if (!p.retouchOrigin.empty()) return rewriteRetouch(ws, p, fields);

    const auto o = parseOrigin(p.origin);
    if (!o) return "no source position";
    if (auto e = ws.load(o->file)) return e;
    const auto old = p.story ? AOptional<Framing>(guard.framed(key).valueOr(*p.story)) : std::nullopt;

    // 1. the literals of the panel() line, as they always were
    std::set<Field> computed;
    {
        auto& s = ws.texts.at(o->file);
        if (fields.contains(Field::SHAPE)) {
            if (auto out = rewritePanel(AString(s), o->line, p.rect, p.quad)) s = std::move(*out);
            else computed.insert(Field::SHAPE);
        }
        if (fields.contains(Field::FOCUS)) {
            const bool plain = std::abs(p.focus->x - 0.5f) < 1e-4f && std::abs(p.focus->y - 0.5f) < 1e-4f;
            if (!setPanelField(s, o->line, "focus", "{ " + std::string(formatCoordinate(p.focus->x)) + ", " + std::string(formatCoordinate(p.focus->y)) + " }",
                               plain, { "rect", "quad", "bg" })) computed.insert(Field::FOCUS);
        }
        if (fields.contains(Field::ZOOM)) {
            if (!setPanelField(s, o->line, "zoom", std::string(formatCoordinate(*p.zoom)), std::abs(*p.zoom - 1.f) < 1e-4f,
                               { "rect", "quad", "bg", "focus" })) computed.insert(Field::ZOOM);
        }
    }
    if (computed.empty()) return std::nullopt;
    if (panelArgsOpen(ws.texts.at(o->file), o->line) == std::string::npos) {
        return p.origin + ": no `panel({ ... })` call on this line (the file changed after the build?)";
    }

    // 2. computed: the branch of a ternary, the argument of the helper's call
    std::vector<AString> why;
    std::set<Field> retouched;
    if (old) {
        for (const auto field : computed) {
            const auto& s = ws.texts.at(o->file);
            const auto [name, before, now] = [&]() -> std::tuple<std::string_view, Values, Values> {
                switch (field) {
                    case Field::SHAPE: return { "rect", valuesOf(old->rect), valuesOf(p.rect) };
                    case Field::FOCUS: return { "focus", valuesOf(old->focus), valuesOf(*p.focus) };
                    case Field::ZOOM: return { "zoom", valuesOf(old->zoom), valuesOf(*p.zoom) };
                }
                return {};
            }();
            if (field == Field::SHAPE && !(p.quad.isRect() && old->quad.isRect())) {
                why.push_back("the panel is bent (`.quad`)");
                retouched.insert(field);
                continue;
            }
            const auto value = panelFieldValue(s, o->line, name);
            if (!value) {
                why.push_back(p.origin + ": no `." + AString(name) + "` to write");
                retouched.insert(field);
                continue;
            }
            const auto fn = enclosingFunction(s, value->begin);
            const bool inPlace = !fn || fn->lambda || callsOf(s, fn->name) <= 1 || !mentions(s, *value, fn->params);
            Resolver resolver(ws.source(), p.callers);
            if (auto e = resolver.resolve(o->file, s, *value, 0, before, now, inPlace)) {
                why.push_back(*e);
                retouched.insert(field);
                continue;
            }
            if (!applyPatches(ws.texts, std::move(resolver.patches))) {
                why.push_back(p.origin + ": two writes of `." + AString(name) + "` overlap");
                retouched.insert(field);
            }
        }
    } else {
        why.push_back("the running build has no story values of the panel (an old binary): rebuild");
        retouched = computed;
    }
    if (retouched.empty()) return std::nullopt;

    // 3. a retouch at the call of the helper
    if (old) {
        if (auto e = writeRetouch(ws, p, retouched)) why.push_back(*e);
        else return std::nullopt;
    }
    AString message;
    for (const auto& w : why) message += (message.empty() ? "" : "; ") + w;
    return message;
}

AString describe(const PanelEdit& p) {
    AString s = "panel";
    if (p.reshaped) s += " rect " + rectLiteral(p.rect) + (p.quad.isRect() ? AString {} : " quad " + quadLiteral(p.quad));
    if (p.focus) s += " focus " + pointLiteral(*p.focus);
    if (p.zoom) s += " zoom " + formatCoordinate(*p.zoom);
    if (!p.callers.empty()) s += " (called at " + p.callers.front().where() + ")";
    return s;
}

APath pendingFile(const APath& root) { return root / "out" / "edit_pending.txt"; }

/// Appends what could not be written to `root`/out/edit_pending.txt: the author's drags are never lost (a crash after a
/// reload included). Returns the header of the block (removePending); empty if nothing was saved.
AString savePending(const APath& root, const std::vector<AString>& lines) {
    if (lines.empty()) return {};
    static size_t counter = 0;
    try {
        const auto file = pendingFile(root);
        file.parent().makeDirs();
        AString text = readText(file).valueOr("");
        const auto now = std::time(nullptr);
        std::array<char, 32> stamp {};
        std::strftime(stamp.data(), stamp.size(), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
        // the block is removed by its header: unique within the process, and the process by its start
        static const auto session = now;
        const AString header = "# {} [{}.{}]"_format(stamp.data(), session, ++counter);
        text += header + "\n";
        for (const auto& l : lines) text += l + "\n";
        AFileOutputStream(file) << text;
        return header;
    } catch (const AException& e) {
        ALogger::warn(LOG_TAG) << "can't save out/edit_pending.txt: " << e;
        return {};
    }
}

}   // namespace

ApplyReport apply(const APath& root, const PageEdit& edit, SourceGuard& guard, ApplyOptions options) {
    ApplyReport report;
    report.refused.panelCount = edit.panelCount;
    Workspace ws(root, guard);
    auto fail = [&](const AString& where, const AString& what, const AString& why) {
        report.warnings.push_back(where + ": " + why + " — " + what);
        report.pending.push_back(where + " " + what + "  # " + why);
    };

    for (const auto& p : edit.panels) {
        const auto before = ws.texts;
        ws.guardRefused = false;
        auto moved = movedPanel(ws, p);
        if (const auto* why = std::get_if<AString>(&moved)) {
            ws.texts = before;
            fail(p.origin, describe(p), *why);
            if (ws.guardRefused) report.refused.panels.push_back(p);
            continue;
        }
        if (auto e = writePanel(ws, std::get<PanelEdit>(moved), guard, panelKey(p))) {
            ws.texts = before;   // nothing half-written
            fail(p.origin, describe(p), *e);
            if (ws.guardRefused) report.refused.panels.push_back(p);
            continue;
        }
        const bool changed = std::ranges::any_of(ws.texts, [&](const auto& entry) {
            const auto it = before.find(entry.first);
            return it == before.end() ? ws.changed(entry.first) : it->second != entry.second;
        });
        if (changed) {
            ++report.changed;
            if (p.story) {
                const auto old = guard.framed(panelKey(p)).valueOr(*p.story);
                guard.framed(panelKey(p), Framing { .rect = p.reshaped ? p.rect : old.rect, .quad = p.reshaped ? p.quad : old.quad,
                                                    .focus = p.focus.valueOr(old.focus), .zoom = p.zoom.valueOr(old.zoom) });
            }
        }
    }

    // text boxes, screens, deletions: a rewrite of the call on their line
    struct Job {
        AString origin;
        std::function<AOptional<AString>(const AString&, int)> rewrite;
        AString what;
        std::function<void(PageEdit&)> keep;   // puts the item into ApplyReport::refused
    };
    std::vector<Job> jobs;
    for (const auto& sc : edit.screens) {
        if (sc.corners) {
            jobs.push_back({ sc.origin, [q = *sc.corners](const AString& s, int line) { return rewriteScreenCorners(s, line, q); },
                             "screenCorners(" + quadLiteral(*sc.corners) + ")", [sc](PageEdit& e) { e.screens.push_back(sc); } });
            continue;
        }
        jobs.push_back({ sc.origin, [a = sc.area](const AString& s, int line) { return rewriteScreenArea(s, line, a); },
                         "screenArea(" + rectLiteral(sc.area) + ")", [sc](PageEdit& e) { e.screens.push_back(sc); } });
    }
    for (const auto& b : edit.bubbles) {
        jobs.push_back({ b.origin, [b](const AString& s, int line) { return rewriteBubble(s, line, b); },
                         "bubble at " + pointLiteral(b.at) + (b.width ? " width " + formatCoordinate(*b.width) : AString {}) +
                             (b.tailAt ? " tailAt " + pointLiteral(*b.tailAt) : AString {}) + (b.target.empty() ? AString {} : " target " + b.target) +
                             (b.noTail ? " noTail" : "") + (b.join && *b.join ? " join" : ""),
                         [b](PageEdit& e) { e.bubbles.push_back(b); } });
    }
    // the last: the lines stay in place, but a call that was moved and removed is not worth two rewrites
    for (const auto& d : edit.deletions) {
        jobs.push_back({ d.origin, [](const AString& s, int line) { return rewriteDelete(s, line); }, "delete",
                         [d](PageEdit& e) { e.deletions.push_back(d); } });
    }
    std::map<AString, AString> seen;   // origin -> what was written, to catch two items sharing a source line
    for (const auto& job : jobs) {
        const auto o = parseOrigin(job.origin);
        if (!o) {
            report.warnings.push_back("no source position for " + job.what);
            continue;
        }
        if (auto it = seen.find(job.origin); it != seen.end() && it->second != job.what) {
            report.warnings.push_back(job.origin + ": drawn by one line of code several times (a loop or a helper), the last position wins");
        }
        seen[job.origin] = job.what;
        ws.guardRefused = false;
        if (auto e = ws.load(o->file)) {
            fail(job.origin, job.what, *e);
            if (ws.guardRefused) job.keep(report.refused);
            continue;
        }
        const int line = ws.line(o->file, o->line);
        if (line == 0) {
            fail(job.origin, job.what, lineChanged(job.origin));
            job.keep(report.refused);
            continue;
        }
        auto& text = ws.texts.at(o->file);
        auto next = job.rewrite(AString(text), line);
        if (!next) {
            fail(job.origin, job.what, "can't hardcode it here (the value is computed, or the line is not that call): write it by hand");
            continue;
        }
        if (std::string(*next) != text) {
            text = std::move(*next);
            ++report.changed;
        }
    }

    for (auto& w : ws.commit()) report.warnings.push_back(std::move(w));
    if (options.savePending) report.pendingBlock = savePending(root, report.pending);
    return report;
}

void removePending(const APath& root, AStringView block) {
    if (block.empty()) return;
    const auto file = pendingFile(root);
    const auto text = readText(file);
    if (!text) return;
    // the block: its header line and the lines up to the next header
    AString kept;
    bool inBlock = false;
    for (const auto& line : text->split('\n')) {
        if (line.startsWith("# ")) inBlock = line == block;
        if (inBlock || line.empty()) continue;
        kept += line + "\n";
    }
    try {
        if (kept.empty()) file.removeFile();
        else AFileOutputStream(file) << kept;
    } catch (const AException& e) {
        ALogger::warn(LOG_TAG) << "can't update out/edit_pending.txt: " << e;
    }
}

namespace {

/// The text box of `fresh` that is `who` (the same panel, speaker and text; the nearest in the reading order of those).
template <typename Who>
AOptional<Bubble> findBox(const Page& fresh, const Who& who) {
    if (who.panel >= fresh.panels.size()) return std::nullopt;
    const auto distance = [&](const Bubble& x) { return x.seq > who.seq ? x.seq - who.seq : who.seq - x.seq; };
    AOptional<Bubble> best;
    for (const auto& b : fresh.panels[who.panel].bubbles) {
        if (b.speaker != who.speaker || b.text != who.text || b.origin.empty()) continue;
        if (!best || distance(b) < distance(*best)) best = b;
    }
    return best;
}

}   // namespace

AOptional<PageEdit> remap(const PageEdit& edit, const Page& fresh, const APath& root) {
    if (fresh.panels.size() != edit.panelCount) return std::nullopt;
    PageEdit out { .panelCount = edit.panelCount };

    // panels: the author's frame on the fresh panel, then the edit of it as pageEditOf makes it (callers, story, origin)
    if (!edit.panels.empty()) {
        Page page = fresh;
        Touched touched;
        for (const auto& p : edit.panels) {
            if (p.panel >= page.panels.size() || page.panels[p.panel].bg != p.bg) return std::nullopt;
            auto& panel = page.panels[p.panel];
            if (p.reshaped) {
                panel.rect = p.rect;
                panel.quad = p.quad;
                touched.reshaped.insert(p.panel);
            }
            if (p.focus || p.zoom) {
                panel.focus = p.focus.valueOr(panel.focus);
                panel.zoom = p.zoom.valueOr(panel.zoom);
                touched.framed.insert(p.panel);
            }
        }
        out.panels = pageEditOf(page, touched, root).panels;
        if (out.panels.size() != edit.panels.size()) return std::nullopt;
        // pageEditOf takes the frame of a reframed panel whole: keep what the author did not touch empty as it was
        for (auto& p : out.panels) {
            const auto was = std::ranges::find(edit.panels, p.panel, &PanelEdit::panel);
            p.focus = was->focus;
            p.zoom = was->zoom;
        }
    }
    for (const auto& sc : edit.screens) {
        if (sc.panel >= fresh.panels.size() || fresh.panels[sc.panel].screenOrigin.empty()) return std::nullopt;
        auto moved = sc;
        moved.origin = fresh.panels[sc.panel].screenOrigin;
        out.screens.push_back(std::move(moved));
    }
    for (const auto& b : edit.bubbles) {
        const auto box = findBox(fresh, b);
        if (!box) return std::nullopt;
        auto moved = b;
        moved.origin = box->origin;
        moved.storyAt = box->storyAt;
        moved.seq = box->seq;
        out.bubbles.push_back(std::move(moved));
    }
    for (const auto& d : edit.deletions) {
        const auto origin = std::visit(
            [&]<typename T>(const T& what) -> AString {
                if constexpr (std::is_same_v<T, Deletion::Box>) {
                    const auto box = findBox(fresh, what);
                    return box ? box->origin : AString {};
                } else {
                    const auto cue = std::ranges::find_if(fresh.cues, [&](const Cue& c) { return c.id == what.id && c.seq == what.seq; });
                    return cue == fresh.cues.end() ? AString {} : cue->origin;
                }
            },
            d.what);
        if (origin.empty()) return std::nullopt;
        out.deletions.push_back({ .origin = origin, .what = d.what });
    }
    return out;
}

}   // namespace kn::edit
