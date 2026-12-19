// Text on monitors and phones in panel art. The art has an empty screen, so the story text stays translatable.
#include "kn/ui/GameView.h"
#include "Draw.h"
#include "kn/layout/ScreenFit.h"
#include "kn/layout/ScreenQuad.h"

#include <AUI/Render/RenderHints.h>

#include <glm/gtc/matrix_transform.hpp>

using namespace kn::draw;

namespace {

// opaque: a screen rect of the art larger than the glass showed the hand under a chat as a ghost (reader wave 2,
// full-w2-G #5, ch7 phone_hand_home)
const AColor EDITOR_BG { 0.055f, 0.07f, 0.11f };
const AColor EDITOR_BAR { 0.10f, 0.13f, 0.19f };
const AColor EDITOR_TEXT { 0.84f, 0.90f, 0.96f };
const AColor EDITOR_HEADING { 0.50f, 0.80f, 1.00f };
const AColor EDITOR_DIM { 0.38f, 0.44f, 0.55f };
const AColor TERMINAL_BG { 0.01f, 0.012f, 0.02f };
const AColor TERMINAL_TEXT { 0.86f, 0.93f, 0.88f };
const AColor CURSOR { 0.80f, 0.95f, 1.00f, 0.9f };
// messages: the incoming ones pale, his own blue, as in every messenger
const AColor MESSAGE_IN { 0.93f, 0.95f, 0.98f, 0.88f };
const AColor MESSAGE_MINE { 0.20f, 0.47f, 0.86f, 0.95f };
const AColor CHAT_BG { 0.13f, 0.16f, 0.21f };
const AColor CHAT_BAR { 0.19f, 0.23f, 0.30f };
const AColor CHAT_STATUS { 0.72f, 0.76f, 0.83f, 0.9f };
// a video site in its dark theme
const AColor VIDEOS_BG { 0.06f, 0.06f, 0.06f };
const AColor VIDEOS_LOGO { 0.96f, 0.55f, 0.16f };   // a ginger dog's paw
const AColor VIDEOS_CHANNEL { 0.67f, 0.67f, 0.67f };
// handwriting: dark blue ink on the paper of the art, no plate under it (reader wave 3, full-w3-B #3)
const AColor PAPER_INK { 0.10f, 0.12f, 0.30f, 0.92f };

AFontStyle sized(const _<AFont>& font, float px) {
    AFontStyle fs;
    fs.font = font;
    fs.size = unsigned(glm::max(6.f, std::floor(px)));
    fs.fontRendering = FontRendering::ANTIALIASING;
    fs.lineSpacing = 0.f;
    return fs;
}

/// Cuts a line that does not fit (a screen shows what fits, like an editor without word wrap).
AString clip(const AString& line, const AFontStyle& fs, float width) {
    if (textWidth(fs, line) <= width) return line;
    AString out;
    for (auto ch : line) {
        AString next = out;
        next += ch;
        if (textWidth(fs, next) > width) break;
        out = std::move(next);
    }
    return out;
}

void text(IRenderer& render, glm::vec2 topLeft, const AString& s, const AFontStyle& fs, AColor color) {
    if (s.empty()) return;   // AUI asserts on an empty string
    RenderHints::PushColor c(render);
    render.setColor(color);
    render.string({ topLeft.x, topLeft.y + float(fs.getAscenderHeight()) }, s, fs);
}

/// A row of handwriting: `~~word~~` is written and struck through with one line (ch1 «хозяину» → «мне»): the
/// correction stays text, so it is translated with the line.
void handwriting(IRenderer& render, glm::vec2 topLeft, const AString& s, const AFontStyle& fs) {
    bool struck = false;
    for (const auto& part : s.split("~~")) {
        const float w = textWidth(fs, part);
        text(render, topLeft, part, fs, PAPER_INK);
        if (struck && w > 0.f) {
            const float y = topLeft.y + float(fs.getAscenderHeight()) * 0.62f;
            render.rectangle(ASolidBrush { PAPER_INK }, { topLeft.x - fs.size * 0.05f, y }, { w + fs.size * 0.1f, glm::max(1.5f, fs.size * 0.08f) });
        }
        topLeft.x += w;
        struck = !struck;
    }
}

}   // namespace

void GameView::drawPhoto(const AString& image, const kn::layout::Box& box, float corner, IRenderer& render) {
    if (box.size.x < 1 || box.size.y < 1) return;
    auto* img = mImages.get(kn::ImageCache::key(image, kn::Tone::NONE), render);
    if (!img || img->size.x == 0 || img->size.y == 0) {
        render.roundedRectangle(ASolidBrush { CHAT_STATUS }, box.pos, box.size, corner);   // still loading
        return;
    }
    // cover: the middle of the picture, cut to the card the way a chat crops a preview
    const float imageAspect = float(img->size.x) / float(img->size.y);
    const float boxAspect = box.size.x / box.size.y;
    const glm::vec2 visible = imageAspect > boxAspect ? glm::vec2(boxAspect / imageAspect, 1.f) : glm::vec2(1.f, imageAspect / boxAspect);
    const glm::vec2 from = (glm::vec2(1.f) - visible) * 0.5f;
    ATexturedBrush brush { .texture = img->texture, .imageRendering = ImageRendering::SMOOTH };
    brush.uv1 = from;
    brush.uv2 = from + visible;
    render.rectangle(brush, box.pos, box.size);   // square corners: AUI rounds only solid brushes
}

void GameView::drawScreen(const kn::Screen& s, const kn::ImageCache::Layout& layout, const Fit& fit,
                          const Rect& panel, IRenderer& render, kn::Tone tone, AOptional<kn::Rect> area,
                          AOptional<kn::Quad> corners) {
    if (!layout.screen && !area && !corners) return;
    if (!layout.screen && !area) area = kn::Rect {};   // only the corners: the rectangle is not used
    glm::vec4 sc = area ? glm::vec4(area->x, area->y, area->w, area->h) : *layout.screen;
    if (s.kind == kn::ScreenKind::CARD && s.reversed) {
        // the face art is drawn upside down (drawPanelArt): its writing area is turned around the centre with it
        sc.x = 1.f - sc.x - sc.z;
        sc.y = 1.f - sc.y - sc.w;
    }
    const float angle = layout.screenAngle + (s.kind == kn::ScreenKind::CARD && s.reversed ? 180.f : 0.f);
    // set by its corners (kn::screenCorners): laid out in a plain rectangle, drawn onto the corners in perspective
    const auto quad = [&]() -> AOptional<kn::layout::Corners> {
        if (!corners) return std::nullopt;
        kn::layout::Corners q;
        // a reversed card is turned upside down: its top-left is the bottom-right of the art
        const size_t shift = s.kind == kn::ScreenKind::CARD && s.reversed ? 2 : 0;
        for (size_t i = 0; i < q.size(); ++i) {
            const auto c = (*corners)[(i + shift) % 4];
            q[i] = fit.map({ c.x, c.y });
        }
        return q;
    }();
    const auto [size, center] = [&] {
        if (quad) {
            const auto full = kn::layout::contentSize(*quad);
            return std::pair { full, kn::layout::centerOf(*quad) };
        }
        const glm::vec2 full = glm::vec2(sc.z, sc.w) * fit.size;
        const glm::vec2 mid = fit.map({ sc.x + sc.z * 0.5f, sc.y + sc.w * 0.5f });
        if (angle != 0) return std::pair { full, mid };
        // text is laid out in the part the panel shows (the story tests measure the same part)
        const auto v = kn::layout::visibleTextScreen(s, { mid - full * 0.5f - panel.pos, full }, panel.size);
        return std::pair { v.size, panel.pos + v.pos + v.size * 0.5f };
    }();
    if (size.x < 8 || size.y < 8) return;

    // local coordinates start at the screen's top-left corner: AUI drops glyphs at negative x
    RenderHints::PushState state(render);
    if (quad) {
        render.setTransform(kn::layout::rectToQuad(size, *quad));
    } else {
        render.translate(glm::floor(center - size * 0.5f));
    }
    if (!quad && angle != 0) {
        glm::vec3 half(size * 0.5f, 0);
        render.setTransform(glm::translate(glm::mat4(1.f), half) *
                            glm::rotate(glm::mat4(1.f), glm::radians(angle), glm::vec3(0, 0, 1)) *
                            glm::translate(glm::mat4(1.f), -half));
    }
    const glm::vec2 tl { 0, 0 };

    if (s.kind == kn::ScreenKind::VIDEOS) {   // a video site at night: the dark theme, a paw print by its name (not
        // the red play button of a real site: the site is a parody, «тузик»)
        const auto l = kn::layout::layoutVideos(s, size, mToastFont.font);
        render.rectangle(ASolidBrush { VIDEOS_BG }, tl, size);
        {   // the paw: a wide pad under four round toes
            const glm::vec2 o = l.logo.pos;
            const float u = l.logo.size.y;
            auto dot = [&](glm::vec2 c, glm::vec2 r) { render.roundedRectangle(ASolidBrush { VIDEOS_LOGO }, o + c - r, r * 2.f, glm::min(r.x, r.y)); };
            const float cx = l.logo.size.x * 0.5f;
            dot({ cx, u * 0.7f }, { u * 0.3f, u * 0.25f });
            dot({ cx - u * 0.4f, u * 0.36f }, { u * 0.12f, u * 0.14f });
            dot({ cx - u * 0.14f, u * 0.14f }, { u * 0.12f, u * 0.14f });
            dot({ cx + u * 0.14f, u * 0.14f }, { u * 0.12f, u * 0.14f });
            dot({ cx + u * 0.4f, u * 0.36f }, { u * 0.12f, u * 0.14f });
        }
        text(render, l.sitePos, s.title, l.site, AColor(1, 1, 1, 0.95f));
        for (const auto& r : l.rows) {
            drawPhoto(r.image, r.thumb, l.rowH * 0.05f, render);
            float y = r.titlePos.y;
            for (const auto& line : r.title) {
                text(render, { r.titlePos.x, y }, line, l.title, AColor(0.95f, 0.95f, 0.95f));
                y += l.titleLineHeight;
            }
            text(render, r.channelPos, r.channel, l.channel, VIDEOS_CHANNEL);
        }
        return;
    }

    if (kn::layout::isCardScreen(s.kind)) {
        auto phone = kn::layout::layoutPhone(s, size, mToastFont.font);
        if (s.kind == kn::ScreenKind::CHAT) {   // a messenger window: its own plate, the contact in the header bar
            render.rectangle(ASolidBrush { CHAT_BG }, tl, size);
            render.rectangle(ASolidBrush { CHAT_BAR }, tl, { size.x, phone.header });
        }
        if (!s.date.empty()) text(render, phone.datePos, s.date, phone.date, AColor(1, 1, 1, 0.85f));
        text(render, phone.timePos, s.title, phone.time, AColor(1, 1, 1, 0.92f));
        // a chat that does not fit scrolls: the newest messages stay (the story tests keep it from happening)
        float shift = 0;
        if (!phone.cards.empty()) {
            const auto& last = phone.cards.back().box;
            shift = glm::max(0.f, last.pos.y + last.size.y - (phone.button.size.y > 0 ? phone.button.pos.y : size.y));
        }
        for (const auto& c : phone.cards) {
            float y = c.box.pos.y - shift;
            if (y < glm::max(phone.header, phone.timePos.y + float(phone.time.size) * 1.25f) - 0.5f && shift > 0) continue;
            if (c.status) {
                float ly = y;
                for (const auto& l : c.lines) {
                    text(render, { (size.x - textWidth(phone.body, l)) * 0.5f, ly }, l, phone.body, CHAT_STATUS);
                    ly += phone.lineHeight;
                }
                continue;
            }
            render.roundedRectangle(ASolidBrush { c.mine ? MESSAGE_MINE : MESSAGE_IN }, { c.box.pos.x, y }, c.box.size, phone.corner);
            text(render, { c.box.pos.x + phone.inner, y + phone.inner }, c.from, phone.from, AColor(0.08f, 0.09f, 0.12f));
            if (!c.time.empty()) {
                auto font = phone.from;
                font.bold = false;
                text(render, { c.box.pos.x + c.box.size.x - phone.inner - textWidth(font, c.time), y + phone.inner }, c.time, font,
                     c.mine ? AColor(1, 1, 1, 0.7f) : AColor(0.45f, 0.47f, 0.52f));
            }
            const bool nameLine = !c.from.empty() || !c.time.empty();
            float ly = y + phone.inner + (nameLine ? float(phone.from.size) * 1.3f : 0.f);
            if (!c.image.empty()) {
                drawPhoto(c.image, { { c.photo.pos.x, c.photo.pos.y - shift }, c.photo.size }, phone.corner * 0.6f, render);
                ly += c.photo.size.y + (c.lines.empty() ? 0.f : phone.inner);
            }
            for (const auto& l : c.lines) {
                text(render, { c.box.pos.x + phone.inner, ly }, l, phone.body, c.mine ? AColor(1, 1, 1, 0.96f) : AColor(0.18f, 0.2f, 0.25f));
                ly += phone.lineHeight;
            }
        }
        if (phone.button.size.y > 0) {   // the grey template-reply button
            const auto& b = phone.button;
            render.roundedRectangle(ASolidBrush { AColor(0.62f, 0.64f, 0.68f, 0.95f) }, b.pos, b.size, b.size.y * 0.5f);
            AString label = clip(s.button, phone.buttonFont, b.size.x - phone.inner * 2.f);
            text(render, { b.pos.x + (b.size.x - float(phone.buttonFont.getWidth(label))) * 0.5f,
                           b.pos.y + (b.size.y - float(phone.buttonFont.size)) * 0.45f },
                 label, phone.buttonFont, AColor(0.15f, 0.16f, 0.19f));
        }
        return;
    }

    if (s.kind == kn::ScreenKind::CARD) {
        // a tarot card: the art is the picture in the common frame (tools/art/tarot_card.py), the numeral and the name
        // are written here
        const AColor ink { 0.20f, 0.12f, 0.09f };
        auto centered = [&](float y, const AString& str, const AFontStyle& fs) {
            text(render, { glm::floor((size.x - float(fs.getWidth(str))) * 0.5f), y }, str, fs, ink);
        };
        // the screen area of a card face (`- screen:` of tarot/card_*) runs from under the star to over the moon: the
        // numeral on top, over the picture, the name at the bottom, under it
        if (!s.lines.empty()) {
            AFontStyle fs = sized(mToastFont.font, size.y * 0.06f);
            centered(0, s.lines[0], fs);
        }
        // the name: as big as fits into the band under the picture, one line if it can
        const float band = size.y * 0.095f;
        float nameSize = size.y * 0.07f;
        std::vector<AString> name;
        for (; nameSize > 7.f; nameSize *= 0.92f) {
            const auto fs = sized(mToastFont.font, nameSize);
            name = wrap(s.title, fs, size.x * 0.92f);
            // a word is never broken in the middle («Колесни-ца»): the size shrinks until the longest word fits
            float widest = 0.f;
            AString word;
            for (auto ch : s.title + " ") {
                if (ch != ' ') {
                    word += ch;
                    continue;
                }
                if (!word.empty()) widest = glm::max(widest, float(fs.getWidth(word)));
                word.clear();
            }
            if (float(name.size()) * nameSize * 1.1f <= band && widest <= size.x * 0.92f) break;
        }
        AFontStyle nameFs = sized(mToastFont.font, nameSize);
        float y = size.y - float(name.size()) * float(nameFs.size) * 1.1f;
        for (const auto& line : name) {
            centered(y, line, nameFs);
            y += float(nameFs.size) * 1.1f;
        }
        // the keywords are not on the card: drawCardCaption() writes them on the paper below it, never upside down
        return;
    }

    const bool editor = s.kind == kn::ScreenKind::EDITOR;
    const bool paper = s.kind == kn::ScreenKind::NOTEBOOK;
    const auto monitorColor = [tone](AColor color) {
        if (tone != kn::Tone::MONO) return color;
        const float gray = 0.299f * color.r + 0.587f * color.g + 0.114f * color.b;
        return AColor(gray, gray, gray, color.a);
    };
    if (!paper) render.rectangle(ASolidBrush { monitorColor(editor ? EDITOR_BG : TERMINAL_BG) }, tl, size);
    // the same rows the story tests measure (kn::layout::textScreenMetrics): a long word makes the text smaller, never cut;
    // the tests measure handwriting with the mono font too, which is wider than the manga one: what fits there fits here
    const auto m = kn::layout::textScreenMetrics(s, size, paper ? mSpeechFont.font : mMonoFont);
    const AFontStyle& fs = m.font;
    const float rowH = m.rowH;
    glm::vec2 cur = tl + m.first;
    const float gutter = m.gutter;
    if (editor) {
        render.rectangle(ASolidBrush { monitorColor(EDITOR_BAR) }, tl, { size.x, m.bar });
        text(render, { tl.x + size.x * 0.03f, tl.y + (m.bar - float(m.tab.size)) * 0.45f }, s.title, m.tab, monitorColor(EDITOR_DIM));
    }
    const float width = m.width;
    const float bottom = tl.y + m.bottom;
    // soft wrap: a long line continues on the next row without a line number
    struct Row { AString text; int line; bool first; };
    std::vector<Row> rows;
    const int count = int(s.lines.size());
    const int cursorLine = s.cursorLine < 0 ? count - 1 : glm::min(s.cursorLine, count - 1);
    int cursorRow = 0;
    for (int i = 0; i < count; ++i) {
        auto parts = s.lines[i].empty() ? std::vector<AString> { "" } : wrap(s.lines[i], fs, width);
        // handwriting is not cut: its `~~` marks are measured as letters, a struck-through line lost its last word
        for (size_t k = 0; k < parts.size(); ++k) rows.push_back({ paper ? parts[k] : clip(parts[k], fs, width), i, k == 0 });
        if (i == cursorLine) cursorRow = int(rows.size()) - 1;
    }
    // scroll like an editor does: the cursor stays in view
    const int fits = glm::max(1, int((bottom - cur.y) / rowH));
    const int first = glm::clamp(cursorRow - fits + 1, 0, glm::max(0, int(rows.size()) - 1));
    glm::vec2 cursorAt = cur + glm::vec2(gutter, 0);
    for (int r = first; r < int(rows.size()) && r < first + fits; ++r) {
        const auto& row = rows[r];
        if (editor && row.first) text(render, cur, AString::number(row.line + 1), fs, monitorColor(EDITOR_DIM));
        bool heading = editor && s.lines[row.line].startsWith("#");
        const AColor color = paper ? PAPER_INK : editor ? (heading ? EDITOR_HEADING : EDITOR_TEXT) : TERMINAL_TEXT;
        if (paper) handwriting(render, cur + glm::vec2(gutter, 0), row.text, fs);
        else text(render, cur + glm::vec2(gutter, 0), row.text, fs, monitorColor(color));
        if (r == cursorRow) cursorAt = cur + glm::vec2(gutter + textWidth(fs, row.text), 0);
        cur.y += rowH;
    }
    if (s.cursor && !paper) {
        render.rectangle(ASolidBrush { monitorColor(CURSOR) }, cursorAt + glm::vec2(rowH * 0.08f, rowH * 0.02f),
                         { float(fs.size) * 0.55f, float(fs.size) * 1.05f });
    }
}

void GameView::drawCardCaption(const kn::Screen& s, IRenderer& render, const Rect& card, const Rect& page) {
    // the keywords of a tarot card on the paper under it (the gutter of the spread page): upright even for a reversed
    // card, a hint for the reader, not a part of the card
    if (s.lines.size() < 2) return;
    const AColor ink { 0.20f, 0.12f, 0.09f };
    AFontStyle fs = sized(mToastFont.font, page.size.y * 0.016f);
    float y = card.pos.y + card.size.y + page.size.y * 0.006f;
    for (size_t i = 1; i < s.lines.size(); ++i) {
        const AString str = clip(s.lines[i], fs, card.size.x);
        text(render, { glm::floor(card.pos.x + (card.size.x - float(fs.getWidth(str))) * 0.5f), glm::floor(y) }, str, fs, ink);
        y += float(fs.size) * 1.2f;
    }
}
