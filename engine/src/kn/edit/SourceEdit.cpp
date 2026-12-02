#include "SourceEdit.h"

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

/// Sets the field `.name` of the designated initializer `{ ... }` of the `panel(` call at `line` to `literal`; an absent field is
/// inserted after the last of `after` (the fields that come before it in PanelArgs), a field with `remove` is taken out.
/// The number of lines never changes. False if the call isn't there or the old value is computed.
bool setPanelField(std::string& s, int line, const std::string& name, const std::string& literal, bool remove,
                   const std::vector<std::string>& after) {
    const auto start = lineStart(s, line);
    if (start == std::string::npos) return false;
    const auto paren = callParen(s, start, "panel(");
    if (paren == std::string::npos) return false;
    const auto close = matching(s, paren);
    if (close == std::string::npos) return false;
    const auto open = s.find('{', paren);
    if (open == std::string::npos || open > close) return false;
    for (size_t i = paren + 1; i < open; ++i) if (!std::isspace(static_cast<unsigned char>(s[i]))) return false;
    const auto end = matching(s, open);
    if (end == std::string::npos || end > close) return false;
    const auto fields = splitArgs(s, { open + 1, end });
    auto indexOf = [&](const std::string& n) -> int {
        for (size_t i = 0; i < fields.size(); ++i) {
            const auto t = trimmed(s, fields[i]);
            const std::string key = "." + n;
            if (t.end - t.begin > key.size() && s.compare(t.begin, key.size(), key) == 0 &&
                (s[t.begin + key.size()] == ' ' || s[t.begin + key.size()] == '=')) return int(i);
        }
        return -1;
    };
    if (const int i = indexOf(name); i >= 0) {
        const auto t = trimmed(s, fields[size_t(i)]);
        const auto eq = s.find('=', t.begin);
        if (eq == std::string::npos || eq >= t.end) return false;
        const Span value = trimmed(s, { eq + 1, t.end });
        if (!isLiteralValue(s, value)) return false;   // computed: not ours to hardcode
        if (!remove) {
            replaceKeepingLines(s, value, literal);
        } else if (i > 0) {
            // the field with the comma before it
            const auto prev = trimmed(s, fields[size_t(i) - 1]);
            replaceKeepingLines(s, { prev.end, t.end }, "");
        } else {
            replaceKeepingLines(s, value, literal);   // the first field: keep it written, with the default value
        }
        return true;
    }
    if (remove) return true;   // nothing there, nothing to say
    int where = -1;
    for (const auto& n : after) if (const int i = indexOf(n); i > where) where = i;
    if (where >= 0) {
        s.insert(trimmed(s, fields[size_t(where)]).end, ", ." + name + " = " + literal);
    } else {
        s.insert(open + 1, " ." + name + " = " + literal + ",");
    }
    return true;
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
        // a computed position (`.at = at.a`, a ternary) is the story's: refuse instead of hardcoding it
        for (const char* name : { ".at", ".width", ".tailAt" }) {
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
        set("at", std::string(pointLiteral(e.at)));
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

AOptional<AString> rewriteScreenArea(const AString& source, int line, const Rect& area) {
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
    const std::string literal = "{ " + std::string(formatCoordinate(area.x)) + ", " + std::string(formatCoordinate(area.y)) + ", " +
                                std::string(formatCoordinate(area.w)) + ", " + std::string(formatCoordinate(area.h)) + " }";
    std::string out = s;
    // an earlier `screenArea(...)` on the same line right after the statement
    size_t next = semi + 1;
    while (next < s.size() && (s[next] == ' ' || s[next] == '\t')) ++next;
    if (s.compare(next, 11, "screenArea(") == 0) {
        const auto p2 = next + 10;
        const auto c2 = matching(s, p2);
        if (c2 == std::string::npos) return std::nullopt;
        replaceKeepingLines(out, { p2 + 1, c2 }, literal);
    } else {
        out.insert(semi + 1, " screenArea(" + literal + ");");
    }
    return AString(out);
}

APath repositoryRoot() {
    std::string file = __FILE__;   // <repo>/engine/src/kn/edit/SourceEdit.cpp
    if (auto cut = file.find("/engine/src/"); cut != std::string::npos) return APath(file.substr(0, cut));
    return APath(".");
}

namespace {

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

PageEdit pageEditOf(const Page& page, const Touched& touched) {
    PageEdit edit;
    for (size_t pi = 0; pi < page.panels.size(); ++pi) {
        const auto& p = page.panels[pi];
        if (p.vn) continue;
        const bool framed = touched.framed.contains(pi);
        if (!p.origin.empty() && (framed || touched.reshaped.contains(pi))) {
            PanelEdit pe { p.origin, p.rect, p.quad };
            if (framed) {
                pe.focus = p.focus;
                pe.zoom = p.zoom;
            }
            edit.panels.push_back(std::move(pe));
        }
        if (p.screenArea && !p.screenOrigin.empty()) edit.screens.push_back({ p.screenOrigin, *p.screenArea });
        for (const auto& b : p.bubbles) {
            if (b.origin.empty() || !b.at) continue;
            edit.bubbles.push_back({ b.origin, *b.at, b.width, b.kind, b.target, b.noTail, b.tailAt, b.join });
        }
    }
    return edit;
}

AOptional<AString> SourceGuard::refusal(const APath& path, const AString& text) const {
    if (auto it = mWritten.find(path); it != mWritten.end()) {
        if (it->second == text) return std::nullopt;
        return AString("changed since --edit wrote it (another session or the IDE): rebuild and reopen, the lines moved");
    }
    if (path.fileModifyTime() > mBuiltAt) return AString("changed after the build: rebuild and reopen, the lines moved");
    return std::nullopt;
}

ApplyReport apply(const APath& root, const PageEdit& edit, SourceGuard& guard) {
    ApplyReport report;
    struct Job {
        int line;
        std::function<AOptional<AString>(const AString&)> rewrite;
        AString what;
    };
    std::map<AString, std::vector<Job>> byFile;
    std::map<AString, AString> seen;   // origin -> what was written, to catch two items sharing a source line
    auto addJob = [&](const AString& origin, const AString& what, auto&& make) {
        auto o = parseOrigin(origin);
        if (!o) {
            report.warnings.push_back("no source position for " + what);
            return;
        }
        if (auto it = seen.find(origin); it != seen.end() && it->second != what) {
            report.warnings.push_back(origin + ": drawn by one line of code several times (a loop or a helper), the "
                                               "last position wins");
        }
        seen[origin] = what;
        const int line = o->line;
        byFile[o->file].push_back({ line, [make, line](const AString& s) { return make(s, line); }, origin + " " + what });
    };
    for (const auto& p : edit.panels) {
        // one job per call: the rect and the frame of the picture are the same `panel(...)`
        addJob(p.origin, "panel " + formatCoordinate(p.rect.x) + formatCoordinate(p.rect.y) + formatCoordinate(p.rect.w) + formatCoordinate(p.rect.h) +
                             (p.focus ? " focus " + pointLiteral(*p.focus) : AString {}) + (p.zoom ? " zoom " + formatCoordinate(*p.zoom) : AString {}),
               [p](const AString& s, int line) -> AOptional<AString> {
                   auto out = rewritePanel(s, line, p.rect, p.quad);
                   if (out && (p.focus || p.zoom)) out = rewritePanelFrame(*out, line, p.focus, p.zoom);
                   return out;
               });
    }
    for (const auto& sc : edit.screens) {
        addJob(sc.origin, "screen " + formatCoordinate(sc.area.x) + formatCoordinate(sc.area.y) + formatCoordinate(sc.area.w) + formatCoordinate(sc.area.h),
               [a = sc.area](const AString& s, int line) { return rewriteScreenArea(s, line, a); });
    }
    for (const auto& b : edit.bubbles) {
        addJob(b.origin, "bubble " + pointLiteral(b.at) + (b.width ? formatCoordinate(*b.width) : AString {}) + AString::number(b.kind ? int(*b.kind) : -1) + b.target + (b.noTail ? "!" : "") + (b.tailAt ? pointLiteral(*b.tailAt) : AString {}) + (b.join ? (*b.join ? "J" : "j") : ""),
               [b](const AString& s, int line) { return rewriteBubble(s, line, b); });
    }
    // the last: the lines stay in place, but a call that was moved and removed is not worth two rewrites
    for (const auto& origin : edit.deletions) {
        addJob(origin, "delete", [](const AString& s, int line) { return rewriteDelete(s, line); });
    }

    for (auto& [file, jobs] : byFile) {
        const auto path = root / file;
        auto text = readText(path);
        if (!text) {
            report.warnings.push_back("can't read " + file);
            continue;
        }
        if (auto why = guard.refusal(path, *text)) {
            report.warnings.push_back(file + ": not written, " + *why);
            continue;
        }
        AString current = *text;
        bool dirty = false;
        for (const auto& job : jobs) {
            auto next = job.rewrite(current);
            if (!next) {
                report.warnings.push_back(file + ":" + AString::number(job.line) +
                                          ": can't hardcode it here (the value is not a literal): " + job.what);
                continue;
            }
            if (*next != current) {
                current = std::move(*next);
                dirty = true;
                ++report.changed;
            }
        }
        if (dirty) {
            try {
                AFileOutputStream(path) << current;
                guard.wrote(path, std::move(current));
            } catch (const AException& e) {
                report.warnings.push_back("can't write " + file + ": " + e.getMessage());
            }
        }
    }
    return report;
}

}   // namespace kn::edit
