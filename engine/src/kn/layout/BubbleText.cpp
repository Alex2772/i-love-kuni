#include "BubbleText.h"

#include <cmath>

#include "kn/Lang.h"
#include "kn/Resources.h"
#include "kn/ui/render/Draw.h"

#include <AUI/Platform/AFontManager.h>

#include <algorithm>

namespace kn::layout {

void BubbleFonts::scale(float pageWidth) {
    auto px = [&](float k) { return unsigned(glm::max(9.f, pageWidth * k)); };
    speech.size = px(0.032f);
    whisper.size = px(0.026f);
    shout.size = px(0.045f);
    sfx.size = px(0.11f);
    for (auto* fs : { &speech, &whisper, &shout, &sfx }) fs->lineSpacing = 0.15f;
}

BubbleFonts BubbleFonts::make(const _<AFont>& font, const _<AFont>& shoutFont, float pageWidth) {
    BubbleFonts f;
    for (auto* fs : { &f.speech, &f.whisper, &f.shout, &f.sfx }) {
        fs->font = font;
        fs->fontRendering = FontRendering::ANTIALIASING;
        fs->align = ATextAlign::LEFT;
    }
    f.shout.font = shoutFont;
    f.scale(pageWidth);
    return f;
}

_<AFont> loadFont(AStringView file) { return AFontManager::inst().getFont(res::url("fonts/" + AString(file))); }

BubbleFonts BubbleFonts::load(float pageWidth) {
    return make(loadFont(DEFAULT_BUBBLE_FONT), loadFont(SHOUT_BUBBLE_FONT), pageWidth);
}

const AFontStyle& BubbleFonts::of(BubbleKind kind) const {
    switch (kind) {
        case BubbleKind::WHISPER: return whisper;
        case BubbleKind::SHOUT: return shout;
        case BubbleKind::SFX: return sfx;
        default: return speech;
    }
}

glm::vec2 bubblePadding(BubbleKind kind, float size) {
    switch (kind) {
        case BubbleKind::NARRATION: return { size * 0.6f, size * 0.45f };
        case BubbleKind::SFX: return { 0, 0 };
        case BubbleKind::SHOUT: return { size * 1.0f, size * 0.9f };
        default: return { size * 0.95f, size * 0.75f };   // ellipse needs room around text
    }
}

namespace {

/// Grows the box until every line lies inside the oval it is drawn as. The oval was half the box times a little over
/// one: in a tall narrow column the lines low and high are where it narrows, and the widest of them, «НОРМАЛЬНАЯ.»,
/// stuck out of the balloon on both sides (prologue/NikaCall, rr1-rr3 p25).
void fitOval(BubbleText& t, BubbleKind kind, float fontSize) {
    const auto oval = balloonOval(kind);
    if (oval.scale <= 0 || t.lines.empty()) return;
    const float textH = t.lineHeight * float(t.lines.size());
    auto fits = [&](glm::vec2 size) {
        const glm::vec2 r = size * 0.5f * oval.scale - oval.inset * fontSize;
        for (size_t i = 0; i < t.widths.size(); ++i) {
            // the far edge of the letters of the line (capitals: about 0.4 of the size from the line's middle)
            const float middle = t.lineHeight * (float(i) + 0.5f) - textH * 0.5f;
            const glm::vec2 corner = glm::vec2(t.widths[i] * 0.5f, std::abs(middle) + fontSize * 0.4f) / r;
            if (glm::dot(corner, corner) > 1.f) return false;
        }
        return true;
    };
    for (int i = 0; i < 40 && !fits(t.size); ++i) t.size *= 1.02f;
}

}   // namespace

BubbleText remeasure(const Bubble& b, const std::vector<AString>& lines, const AFontStyle& fs) {
    BubbleText t;
    t.lines = lines;
    t.lineHeight = float(fs.size) * 1.15f;
    float w = 0;
    for (const auto& line : lines) {
        float lw = float(fs.getWidth(line));
        t.widths.push_back(lw);
        w = glm::max(w, lw);
    }
    t.size = glm::vec2(w, t.lineHeight * float(lines.size())) + bubblePadding(b.kind, float(fs.size)) * 2.f;
    // the turned word reaches w·sin(tilt) higher at its right end and as much lower at its left one
    if (b.kind == BubbleKind::SFX) t.size.y += w * std::sin(SFX_TILT);
    fitOval(t, b.kind, float(fs.size));
    return t;
}

namespace {
float widestWordOf(const AString& text, const AFontStyle& fs) {
    float w = 0.f;
    for (const auto& word : text.split(' ')) w = glm::max(w, float(fs.getWidth(word)));
    return w;
}

/// A column a few letters wider rather than a bad hyphen: «глу-пос-ть» (a part with no vowel), «обы-чно» (two consonants
/// carried after a vowel), «дев-чо-нка» (three readers in three segments, w20). This many letters wider at most.
constexpr float CLEAN_BREAK_GROW_LETTERS = 3.f;

struct CleanWrap {
    std::vector<AString> lines;
    float width;
};

/// wrap() at `width`, or at the narrowest width up to CLEAN_BREAK_GROW_LETTERS letters wider (and `limit` at most) whose
/// broken words all break between syllables. Nothing better there: the lines at `width`.
CleanWrap wrapClean(const AString& text, const AFontStyle& fs, float width, float limit) {
    auto wrapped = draw::wrapRated(text, fs, width);
    const auto bad = [](const draw::Wrapped& w) { return w.worst && *w.worst > draw::Break::SYLLABLE; };
    if (!bad(wrapped)) return { .lines = std::move(wrapped.lines), .width = width };
    const float letter = float(fs.size) * 0.6f;
    const float most = glm::min(limit, width + letter * CLEAN_BREAK_GROW_LETTERS);
    for (float w = width + letter * 0.25f; w <= most; w += letter * 0.25f) {
        if (auto wider = draw::wrapRated(text, fs, w); !bad(wider)) return { .lines = std::move(wider.lines), .width = w };
    }
    return { .lines = std::move(wrapped.lines), .width = width };
}
}   // namespace

BubbleText measureBubble(const Bubble& b, const BubbleFonts& fonts, float maxWidth, float pageWidth) {
    const auto& fs = fonts.of(b.kind);
    const AString& text = b.text;
    float textMax = b.kind == BubbleKind::NARRATION ? maxWidth * 0.9f : maxWidth * 0.62f;
    // manga boxes are narrow columns (Japanese is set vertically): text takes ~a fifth of the page width at most
    textMax = glm::min(textMax, pageWidth * 0.22f);
    // English is never hyphenated (draw::canHyphenate): a column sized for the Russian text grows to the widest
    // English word instead of cutting it by letters («YOU'-RE», «CONVERSATI-ON»), up to the panel width
    const float widestWord = lang() == Lang::EN ? glm::min(widestWordOf(text, fs), maxWidth) : 0.f;
    textMax = glm::max(textMax, widestWord);
    // sfx letters span the frame unless the author narrowed them (w22 b)
    if (b.kind == BubbleKind::SFX) textMax = b.width ? *b.width * maxWidth : maxWidth;
    if (b.width && b.kind != BubbleKind::SFX) {
        // the author (or `--edit`) fixed the box width: wrap to it, no balancing, the box is exactly that wide
        const float pad = bubblePadding(b.kind, float(fs.size)).x * 2.f;
        const float boxW = std::max({ *b.width * maxWidth, fs.size * 3.f, glm::min(widestWord + pad, maxWidth) });
        // not narrower than the widest word: (word + pad) - pad came out a hair under the word and cut it by letters
        // («INCONVENIE-NT», rr3 p30)
        auto clean = wrapClean(text, fs, std::max({ 1.f, boxW - pad, glm::min(widestWord, maxWidth) }), maxWidth - pad);
        auto t = remeasure(b, clean.lines, fs);
        t.size.x = glm::max(boxW, clean.width + pad);
        fitOval(t, b.kind, float(fs.size));   // the fixed width with its lines may need a taller oval
        return t;
    }
    if (b.kind == BubbleKind::SFX) return remeasure(b, draw::wrap(text, fs, textMax), fs);
    auto lines = draw::wrap(text, fs, textMax);
    float width = textMax;
    if (lines.size() > 1) {
        // balance the lines: the narrowest width that still gives the same number of lines, so the last line is
        // not a lone word under a wide block; not narrower than the widest word: balancing must not break words
        float lo = glm::min(widestWordOf(text, fs), textMax), hi = textMax;
        for (int i = 0; i < 12; ++i) {
            float mid = (lo + hi) * 0.5f;
            if (draw::wrap(text, fs, mid).size() <= lines.size()) hi = mid; else lo = mid;
        }
        width = hi;
    }
    return remeasure(b, wrapClean(text, fs, width, glm::max(width, maxWidth * 0.9f)).lines, fs);
}

}   // namespace kn::layout
// Kuni was here 😸
