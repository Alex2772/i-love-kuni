#include "kn/layout/ScreenFit.h"

#include "kn/ui/render/Draw.h"

#include <algorithm>
#include <cmath>

namespace kn::layout {

namespace {
AFontStyle sized(const _<AFont>& font, float px) {
    AFontStyle fs;
    fs.font = font;
    fs.size = unsigned(glm::max(6.f, std::floor(px)));
    fs.fontRendering = FontRendering::ANTIALIASING;
    fs.lineSpacing = 0.f;
    return fs;
}
}   // namespace

namespace {
/// The name line of a card: the name, and the time right-aligned a gap after it.
float nameLineWidth(const PhoneLayout& l, const AString& from, const AString& time) {
    if (time.empty()) return draw::textWidth(l.from, from);
    return draw::textWidth(l.from, from) + float(l.from.size) + draw::textWidth(l.from, time);
}

PhoneLayout layoutPhoneAt(const Screen& s, glm::vec2 size, const _<AFont>& font, float k) {
    PhoneLayout l;
    l.scale = k;
    const bool chat = s.kind == ScreenKind::CHAT;
    // a messenger on a laptop is landscape: its text goes by the height too, or three lines filled a whole screen
    // and is read at a glance over a shoulder: a size bigger than a lock screen's, the overflow check shrinks it to fit
    const float unit = chat ? glm::min(size.x, size.y * 1.1f) * 1.3f : size.x;
    const bool hasButton = !s.button.empty();   // the clock gives way to the button
    l.time = sized(font, unit * (chat ? 0.07f : hasButton ? 0.1f : 0.2f) * k);
    l.time.bold = chat;
    l.from = sized(font, unit * 0.075f * k);
    l.from.bold = true;
    l.body = sized(font, unit * 0.07f * k);
    l.pad = unit * 0.05f;
    l.inner = unit * 0.04f * k;
    l.corner = unit * 0.04f * k;
    l.lineHeight = float(l.body.size) * 1.25f;
    float y = 0;
    if (chat) {
        l.header = float(l.time.size) * 1.8f;
        l.timePos = { (size.x - float(l.time.getWidth(s.title))) * 0.5f, (l.header - float(l.time.size)) * 0.5f };
        y = l.header + size.y * 0.025f * k;
    } else {
        float top = size.y * 0.04f;
        if (!s.date.empty()) {   // the date a line over the clock, as iOS draws it
            l.date = sized(font, unit * 0.07f * k);
            l.datePos = { (size.x - float(l.date.getWidth(s.date))) * 0.5f, top };
            top += float(l.date.size) * 1.3f;
        }
        l.timePos = { (size.x - float(l.time.getWidth(s.title))) * 0.5f, top };
        y = l.timePos.y + float(l.time.size) * 1.25f;
    }
    if (hasButton) {
        l.buttonFont = sized(font, unit * 0.075f * k);
        const float bh = float(l.buttonFont.size) * 2.2f;
        l.button = { { l.pad, size.y - bh - size.y * 0.03f }, { size.x - l.pad * 2.f, bh } };
    }
    const float full = size.x - l.pad * 2.f;
    for (const auto& n : s.notifications) {
        const bool status = chat && n.from.empty() && !n.mine;
        // a lock-screen notification takes the whole width; a message in a chat hugs its text, his own on the right
        const bool bubble = chat || n.mine;
        const float maxW = bubble ? full * 0.8f : full;
        auto lines = n.text.empty() ? std::vector<AString> {} : draw::wrap(n.text, l.body, maxW - l.inner * 2.f);
        float w = maxW;
        if (bubble && n.image.empty()) {   // a photo takes the whole bubble width
            float widest = 0;
            for (const auto& line : lines) widest = glm::max(widest, draw::textWidth(l.body, line));
            w = glm::min(maxW, widest + l.inner * 2.f + 1.f);
        }
        // a name line only where one is given; in a chat the header already names the contact
        const AString from = chat && n.from == s.title ? AString {} : n.from;
        const bool nameLine = !from.empty() || !n.time.empty();
        const float nameH = nameLine ? float(l.from.size) * 1.3f : 0.f;
        if (bubble && nameLine) {   // the name (and the time beside it) is not cut by a card as wide as a short text:
            // «→ Irina» over «later» came out «→ Irin» (w24 b p. 79)
            w = glm::min(full, glm::max(w, nameLineWidth(l, from, n.time) + l.inner * 2.f + 1.f));   // a long name may take the whole row
        }
        const float photoH = n.image.empty() ? 0.f : (w - l.inner * 2.f) / PHOTO_ASPECT;
        const float photoGap = photoH > 0 && !lines.empty() ? l.inner : 0.f;
        const float h = (status ? 0.f : l.inner * 2.f) + nameH + photoH + photoGap + l.lineHeight * float(lines.size());
        const float x = n.mine ? size.x - l.pad - w : status ? (size.x - w) * 0.5f : l.pad;
        l.cards.push_back({ .box = { { x, y }, { w, h } }, .from = from, .time = n.time, .lines = std::move(lines), .mine = n.mine, .status = status,
                            .image = n.image, .photo = { { x + l.inner, y + l.inner + nameH }, { w - l.inner * 2.f, photoH } } });
        y += h + size.y * 0.02f * k;
    }
    return l;
}

bool fits(const PhoneLayout& l, float height) {
    if (l.cards.empty()) return true;
    if (l.button.size.y > 0) height = l.button.pos.y - l.button.size.y * 0.1f;   // the cards stop above the button
    return l.cards.back().box.pos.y + l.cards.back().box.size.y <= height;
}
}   // namespace

PhoneLayout layoutPhone(const Screen& s, glm::vec2 size, const _<AFont>& font) {
    // a long chat on a small screen: the text shrinks (like a phone's chat does) until it fits or gets too small to read
    PhoneLayout l = layoutPhoneAt(s, size, font, 1.f);
    for (float k = 0.95f; !fits(l, size.y) && k >= MIN_PHONE_SCALE - 0.001f; k -= 0.05f) {
        l = layoutPhoneAt(s, size, font, k);
    }
    return l;
}

namespace {
VideosLayout layoutVideosAt(const Screen& s, glm::vec2 size, const _<AFont>& font, float k) {
    VideosLayout l;
    const float pad = size.y * 0.035f;
    l.header = size.y * 0.11f;
    l.site = sized(font, l.header * 0.5f);
    l.site.bold = true;
    const float logoH = l.header * 0.52f;
    l.logo = { { pad, (l.header - logoH) * 0.5f }, { logoH * 1.1f, logoH } };
    l.sitePos = { l.logo.pos.x + l.logo.size.x + pad * 0.5f, (l.header - float(l.site.size)) * 0.5f };
    const size_t n = glm::max<size_t>(s.notifications.size(), 1);
    const float rowH = l.rowH = (size.y - l.header - pad * float(n + 1)) / float(n);
    l.title = sized(font, rowH * 0.2f * k);
    l.title.bold = true;
    l.channel = sized(font, rowH * 0.14f * k);
    l.titleLineHeight = float(l.title.size) * 1.2f;
    const float thumbW = glm::min(rowH * 16.f / 9.f, size.x * 0.46f);
    const float textX = pad * 2.f + thumbW;
    const float textW = l.textW = size.x - textX - pad;
    float y = l.header + pad;
    for (const auto& v : s.notifications) {
        VideoRow r { .thumb = { { pad, y }, { thumbW, thumbW * 9.f / 16.f } }, .image = v.image, .channel = v.from };
        r.title = v.text.empty() ? std::vector<AString> {} : draw::wrap(v.text, l.title, textW);
        r.titlePos = { textX, y + rowH * 0.04f };
        r.channelPos = { textX, r.titlePos.y + l.titleLineHeight * float(r.title.size()) + float(l.channel.size) * 0.4f };
        l.rows.push_back(std::move(r));
        y += rowH + pad;
    }
    return l;
}

/// The title and the channel of each row end inside the row, and no word of a title is cut.
bool videosFit(const VideosLayout& l) {
    return std::ranges::all_of(l.rows, [&](const VideoRow& r) {
        return r.channelPos.y + float(l.channel.size) * 1.2f <= r.thumb.pos.y + l.rowH &&
               std::ranges::all_of(r.title, [&](const AString& line) { return draw::textWidth(l.title, line) <= l.textW + 0.5f; });
    });
}
}   // namespace

VideosLayout layoutVideos(const Screen& s, glm::vec2 size, const _<AFont>& font) {
    VideosLayout l = layoutVideosAt(s, size, font, 1.f);
    for (float k = 0.95f; !videosFit(l) && k >= MIN_PHONE_SCALE - 0.001f; k -= 0.05f) l = layoutVideosAt(s, size, font, k);
    return l;
}

AString screenOverflowError(const Screen& screen, glm::vec2 size, const _<AFont>& font) {
    if (screen.kind == ScreenKind::VIDEOS) {
        if (videosFit(layoutVideos(screen, size, font))) return {};
        return "video screen: the titles do not fit their rows at " + AString::number(int(size.x)) + "x" + AString::number(int(size.y)) +
               " px even at the smallest text: fewer videos, shorter titles or a bigger screen";
    }
    if (!isCardScreen(screen.kind)) return {};
    auto l = layoutPhone(screen, size, font);
    for (size_t i = 0; i < l.cards.size(); ++i) {
        float bottom = l.cards[i].box.pos.y + l.cards[i].box.size.y;
        const auto& c = l.cards[i];
        if (!c.status && nameLineWidth(l, c.from, c.time) > c.box.size.x - l.inner * 2.f + 0.5f) {
            return "phone screen: the name line «" + c.from + "» of message " + AString::number(i + 1) + " («" +
                   screen.notifications[i].text + "») is cut by its card (" + AString::number(int(size.x)) + "x" +
                   AString::number(int(size.y)) + "): a shorter name";
        }
        if (bottom > (l.button.size.y > 0 ? l.button.pos.y : size.y)) {   // does not fit even at the smallest readable text
            return "phone screen: message " + AString::number(i + 1) + " of " + AString::number(l.cards.size()) + " («" +
                   screen.notifications[i].text + "») ends " + AString::number(int(bottom - size.y)) +
                   "px below the free part of the screen (" + AString::number(int(size.x)) + "x" + AString::number(int(size.y)) +
                   "): fewer or shorter messages, or a bigger screen";
        }
    }
    return {};
}

TextScreenMetrics textScreenMetrics(const Screen& s, glm::vec2 size, const _<AFont>& mono, bool strict) {
    const bool editor = s.kind == ScreenKind::EDITOR;
    float widest = 0;   // measured at 100 px and scaled: glyph widths of a mono font grow with the size
    const AFontStyle probe = sized(mono, 100.f);
    for (const auto& line : s.lines) {
        for (const auto& word : line.split(' ')) widest = glm::max(widest, draw::textWidth(probe, word) / 100.f);
    }
    const float byRows = size.y / float(glm::max(s.rows, 1)) * 0.62f;   // one row: a word that fills a tag («от Мэй»)
    const float bar = editor ? byRows / 0.62f * 1.1f : 0.f;
    // a narrow screen: each word on its own row scrolls the heading away («5» of «# гл. 5»); down to 60% of the size the
    // rows give, the text also shrinks until all its wrapped rows fit
    const float floorPx = byRows * 0.6f;
    TextScreenMetrics m;
    for (float px = strict ? std::ceil(byRows) : std::floor(byRows);; px -= 1.f) {
        m.font = sized(mono, px);
        m.rowH = float(m.font.size) / 0.62f;
        m.gutter = editor ? float(m.font.getWidth("00")) + m.rowH * 0.6f : 0.f;
        m.width = size.x - size.x * 0.04f - m.gutter - size.x * 0.03f;
        if (px <= 6.f) break;
        if (widest * float(m.font.size) > m.width) continue;
        // the scaled probe is only an estimate: small sizes round glyph advances up, and wrap() splits a word that is
        // a pixel too wide («чистоплотн-» at 214 px); the word itself is measured at the size it is drawn
        if (std::ranges::any_of(s.lines, [&](const AString& line) {
                return std::ranges::any_of(line.split(' '), [&](const AString& w) { return draw::textWidth(m.font, w) > m.width; });
            })) continue;
        if (px <= floorPx) break;
        size_t rows = 0;
        for (const auto& line : s.lines) rows += line.empty() ? 1 : draw::wrap(line, m.font, m.width).size();
        const float top = editor ? bar + m.rowH * 0.4f : size.y * 0.04f;
        if (float(rows) * m.rowH <= size.y - m.rowH * 0.3f - top) break;
    }
    // the tab bar keeps the height the rows give: a long word shrinks the text, not the bar
    m.bar = bar;
    m.tab = sized(mono, m.bar * 0.5f);
    m.first = { size.x * 0.04f, editor ? m.bar + m.rowH * 0.4f : size.y * 0.04f };
    m.bottom = size.y - m.rowH * 0.3f;
    return m;
}

Box visibleTextScreen(const Screen& s, const Box& screen, glm::vec2 panelSize) {
    // a chat window and a video site are cropped like a monitor
    if (!isTextScreen(s.kind) && s.kind != ScreenKind::CHAT && s.kind != ScreenKind::VIDEOS) return screen;
    const glm::vec2 lo = glm::max(screen.pos, glm::vec2(0));
    const glm::vec2 hi = glm::min(screen.pos + screen.size, panelSize);
    if (hi.x - lo.x < 8.f || hi.y - lo.y < 8.f) return screen;
    return { lo, hi - lo };
}

AString textScreenOverflowError(const Screen& s, glm::vec2 size, const _<AFont>& mono) {
    if (!isTextScreen(s.kind)) return {};
    const auto m = textScreenMetrics(s, size, mono, true);
    const auto& fs = m.font;
    const float rowH = m.rowH, top = m.first.y, width = m.width, bottom = m.bottom;
    const int count = int(s.lines.size());
    const int cursorLine = s.cursorLine < 0 ? count - 1 : glm::min(s.cursorLine, count - 1);
    int rows = 0, cursorRow = 0;
    std::vector<int> lineOfRow;
    std::vector<bool> startsLine;
    for (int i = 0; i < count; ++i) {
        auto parts = s.lines[i].empty() ? std::vector<AString> { "" } : draw::wrap(s.lines[i], fs, width);
        for (const auto& part : parts) {
            if (part.endsWith("-") && !s.lines[i].contains(part)) {
                return "text screen: «" + s.lines[i] + "» breaks a word («" + part + "») at " + AString::number(int(size.x)) +
                       "x" + AString::number(int(size.y)) + " px: shorter lines or more rows";
            }
            if (draw::textWidth(fs, part) > width + 0.5f) {   // drawScreen would clip it
                return "text screen: «" + part + "» of «" + s.lines[i] + "» is cut by the edge at " + AString::number(int(size.x)) +
                       "x" + AString::number(int(size.y)) + " px: a wider screen";
            }
        }
        for (size_t k = 0; k < parts.size(); ++k) { lineOfRow.push_back(i); startsLine.push_back(k == 0); }
        rows += int(parts.size());
        if (i == cursorLine) cursorRow = rows - 1;
    }
    const int fits = glm::max(1, int((bottom - top) / rowH));
    const int first = glm::clamp(cursorRow - fits + 1, 0, glm::max(0, rows - 1));
    // whole lines may scroll away like in any editor; a top row that is the tail of a wrapped line starts mid-sentence
    // (a chat: an EDITOR is a notes file the author lets scroll as it is typed)
    if (s.kind == ScreenKind::TERMINAL && first > 0 && first < rows && !startsLine[first]) {
        return "text screen: the top row starts in the middle of «" + s.lines[lineOfRow[first]] + "» (" + AString::number(rows) +
               " rows, " + AString::number(fits) + " fit): fewer or shorter lines, or more rows";
    }
    return {};
}

}   // namespace kn::layout
