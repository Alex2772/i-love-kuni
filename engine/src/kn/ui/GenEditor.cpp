#include "kn/ui/GenEditor.h"

#include <AUI/ASS/ASS.h>
#include <AUI/Image/AImage.h>
#include <AUI/Render/IRenderer.h>
#include <AUI/Util/AImageDrawable.h>
#include <AUI/Util/UIBuildingHelpers.h>
#include <AUI/View/AButton.h>
#include <AUI/View/ACheckBox.h>
#include <AUI/View/ALabel.h>
#include <AUI/View/ARadioButton.h>
#include <AUI/View/AText.h>
#include <AUI/View/ATextField.h>

#include <array>

#include "kn/Story.h"   // kn::match
#include "kn/ui/RedrawDialog.h"

using namespace declarative;
using namespace ass;

namespace kn::ui {

// ------------------------------------------------------------------------------------------------------ gen::

namespace gen {

namespace {

/// "0.5000" → "0.5" (the docs write up to 4 decimals): the doc reads like the author wrote it.
AString number(float value) {
    auto text = "{:.4f}"_format(value);
    while (text.endsWith("0")) text.pop_back();
    if (text.endsWith(".")) text.pop_back();
    return text;
}

}   // namespace

Gen parse(AStringView text) {
    auto words = AString(text).replacedAll(",", " ").split(' ');
    words.removeIf([](const AString& w) { return w.empty(); });
    const auto other = Other { AString(text) };
    if (words.empty()) return other;
    const auto& kind = words.first();
    if (kind == "ref") {
        auto size = words.last().split('x');
        auto w = size.size() == 2 ? size[0].toInt() : AOptional<int> {};
        auto h = size.size() == 2 ? size[1].toInt() : AOptional<int> {};
        if (!w || !h) return other;
        return Ref { .width = *w, .height = *h, .cutout = words.contains("cutout") };
    }
    if (kind == "edit" && words.size() >= 2) return Edit { .source = words[1], .cutout = words.contains("cutout") };
    if (kind == "closeup" && words.size() >= 6) {
        std::array<float, 4> piece {};
        for (size_t k = 0; k < piece.size(); ++k) {
            auto v = words[2 + k].toFloat();
            if (!v) return other;
            piece[k] = *v;
        }
        return Closeup {
            .source = words[1],
            .piece = { piece[0], piece[1], piece[2], piece[3] },
            .censored = words.contains("censored"),
        };
    }
    return other;
}

AString format(const Gen& gen) {
    return kn::match(
        gen,
        [](const Ref& r) -> AString { return "ref{}, {}x{}"_format(r.cutout ? " cutout" : "", r.width, r.height); },
        [](const Edit& e) -> AString { return "edit {}{}"_format(e.source, e.cutout ? " cutout" : ""); },
        [](const Closeup& c) -> AString {
            return "closeup {} {} {} {} {}{}"_format(c.source, number(c.piece.x), number(c.piece.y), number(c.piece.w),
                                                    number(c.piece.h), c.censored ? " censored" : "");
        },
        [](const Other& o) -> AString { return o.raw; });
}

}   // namespace gen

// ------------------------------------------------------------------------------------------------------ PieceView

namespace {

constexpr float MIN_PIECE = 0.03f;   // a click without a drag does not make a frame of nothing

}   // namespace

PieceView::PieceView(_<IDrawable> image, glm::vec2 imageSize, glm::vec2 box, kn::Rect piece)
  : mImageSize(imageSize), mViewSize(imageSize * glm::min(box.x / imageSize.x, box.y / imageSize.y)), mPiece(piece) {
    mTop = _new<AView>();
    mLeft = _new<AView>();
    // white inside a thin dark edge: seen on a light picture and on a night one
    mFrame = Vertical { _new<AView>() AUI_OVERRIDE_STYLE { Expanding {}, Border { 2_px, AColor::WHITE } } };
    setContents(Vertical {
        mTop,
        Horizontal { mLeft, mFrame },
    });
    // after setContents, which resets the style of the container
    setCustomStyle({
        FixedSize { AMetric(mViewSize.x, AMetric::T_DP), AMetric(mViewSize.y, AMetric::T_DP) },
        ACursor::POINTER,
        BackgroundImage { std::move(image), {}, {}, Sizing::FIT },
    });
    layoutPiece();
}

void PieceView::layoutPiece() {
    const auto dp = [](float v) { return AMetric(v, AMetric::T_DP); };
    mTop->setCustomStyle({ FixedSize { {}, dp(mPiece.y * mViewSize.y) } });
    mLeft->setCustomStyle({ FixedSize { dp(mPiece.x * mViewSize.x), {} } });
    mFrame->setCustomStyle({
        FixedSize { dp(mPiece.w * mViewSize.x), dp(mPiece.h * mViewSize.y) },
        Border { 1_px, AColor(0.f, 0.f, 0.f, 0.9f) },
        Padding { 1_px },
    });
}

void PieceView::setAspect(AOptional<float> aspect) {
    mAspect = aspect;
    if (!mAspect) return;
    // the same width around the same centre, the height from the proportions
    const glm::vec2 centre(mPiece.x + mPiece.w / 2, mPiece.y + mPiece.h / 2);
    const float h = mPiece.w * mImageSize.x / (*mAspect * mImageSize.y);
    mPiece = fitted({ centre.x - mPiece.w / 2, centre.y - h / 2, mPiece.w, h });
    emit pieceChanged(mPiece);
    layoutPiece();
}

void PieceView::onPointerPressed(const APointerPressedEvent& event) {
    AView::onPointerPressed(event);   // not the container's: the shades and the frame are decoration, the press is ours
    const auto f = toFraction(event.position);
    const bool inside = f.x >= mPiece.x && f.x <= mPiece.x + mPiece.w && f.y >= mPiece.y && f.y <= mPiece.y + mPiece.h;
    if (inside) {
        mDrag = Move { .grab = f - glm::vec2(mPiece.x, mPiece.y) };
    } else {
        mDrag = Draw { .from = f };
    }
}

void PieceView::onPointerMove(glm::vec2 pos, const APointerMoveEvent& event) {
    AView::onPointerMove(pos, event);
    const auto f = toFraction(pos);
    const bool changed = kn::match(
        mDrag,
        [](std::monostate) { return false; },
        [&](const Draw& d) {
            if (glm::any(glm::lessThan(glm::abs(f - d.from), glm::vec2(MIN_PIECE)))) return false;
            mPiece = spanned(d.from, f);
            return true;
        },
        [&](const Move& m) {
            mPiece = fitted({ f.x - m.grab.x, f.y - m.grab.y, mPiece.w, mPiece.h });
            return true;
        });
    if (!changed) return;
    emit pieceChanged(mPiece);
    layoutPiece();
}

void PieceView::onPointerReleased(const APointerReleasedEvent& event) {
    AView::onPointerReleased(event);
    mDrag = std::monostate {};
}

glm::vec2 PieceView::toFraction(glm::vec2 pos) const {
    return glm::clamp(pos / glm::vec2(getSize()), glm::vec2(0), glm::vec2(1));
}

kn::Rect PieceView::spanned(glm::vec2 a, glm::vec2 b) const {
    const glm::vec2 dir(b.x < a.x ? -1 : 1, b.y < a.y ? -1 : 1);
    glm::vec2 d = glm::abs(b - a);
    if (mAspect) {
        // the bigger side of the drag leads, in pixels of the picture
        auto px = d * mImageSize;
        if (px.x / px.y > *mAspect) {
            px.y = px.x / *mAspect;
        } else {
            px.x = px.y * *mAspect;
        }
        d = px / mImageSize;
    }
    // from the corner it was started at, as far as the picture goes
    const glm::vec2 room(dir.x > 0 ? 1 - a.x : a.x, dir.y > 0 ? 1 - a.y : a.y);
    d *= glm::min(1.f, glm::min(room.x / d.x, room.y / d.y));
    const glm::vec2 lo(dir.x > 0 ? a.x : a.x - d.x, dir.y > 0 ? a.y : a.y - d.y);
    return { lo.x, lo.y, d.x, d.y };
}

kn::Rect PieceView::fitted(kn::Rect r) const {
    // too big for the picture: smaller, the proportions kept
    const float k = glm::min(1.f, glm::min(1 / r.w, 1 / r.h));
    r.w *= k;
    r.h *= k;
    r.x = glm::clamp(r.x, 0.f, 1 - r.w);
    r.y = glm::clamp(r.y, 0.f, 1 - r.h);
    return r;
}

// ------------------------------------------------------------------------------------------------------ GenEditor

namespace {

struct Kind {
    const char* name;
    const char* hint;
};

/// In the order of the alternatives of gen::Gen.
constexpr std::array<Kind, std::variant_size_v<gen::Gen>> KINDS = { {
    { "По референсам", "Новая картинка: gemini рисует по картинкам из refs и prompt. Композицию прошлой панели не держит." },
    { "Правка картинки", "Правит картинку-источник: её кадр и размер. В prompt — что поменять." },
    { "Крупный план", "Кусок источника вырезается по рамке, gemini только дорисовывает детали: композиция ровно как в "
                      "рамке. В prompt — что в куске. Тяни по картинке — новая рамка, внутри рамки — сдвинуть." },
    { "Другое", "sdxl или text, как пишется в доке (docs/art/README.md)." },
} };

constexpr glm::vec2 PIECE_BOX { 480, 260 };   // dp: the source of a close-up

/// The art file of an image id: the game's in data/img, a helper image in art/base.
AOptional<APath> artFile(AStringView id) {
    for (const auto& dir : { "data/img", "art/base" }) {
        if (auto file = redraw::repoRoot() / dir / (AString(id) + ".webp"); file.isRegularFileExists()) return file;
    }
    return std::nullopt;
}

_<AView> hint(const char* text) {
    // AText wraps at the width of the window, a Label would run past it
    return AText::fromString(text) AUI_OVERRIDE_STYLE { FontSize { 8_pt }, TextColor { AColor(0.4f, 0.4f, 0.4f) }, Expanding { 1, 0 } };
}

}   // namespace

GenEditor::GenEditor(Args args) : mArgs(std::move(args)) {
    mWidth = _new<ATextField>() AUI_OVERRIDE_STYLE { FixedSize { 60_dp, {} } };
    mHeight = _new<ATextField>() AUI_OVERRIDE_STYLE { FixedSize { 60_dp, {} } };
    mSource = _new<ATextField>() AUI_OVERRIDE_STYLE { Expanding { 1, 0 } };
    mRaw = _new<ATextField>() AUI_OVERRIDE_STYLE { Expanding { 1, 0 } };
    mDetails = Vertical {} AUI_OVERRIDE_STYLE { LayoutSpacing { 4_dp } };
    // the source typed in: the close-up shows its picture
    AObject::connect(mSource->textChanged, this, [this] {
        if (*mKind == 2) showDetails();
    });

    auto kinds = Horizontal {} AUI_OVERRIDE_STYLE { LayoutSpacing { 8_dp } };
    for (size_t k = 0; k < KINDS.size(); ++k) {
        kinds->addView(RadioButton {
            .checked = AUI_REACT(*mKind == k),
            .onClick = [this, k] { select(k); },
            .content = Label { KINDS[k].name },
        });
    }
    setContents(Vertical { kinds, mDetails } AUI_OVERRIDE_STYLE { LayoutSpacing { 4_dp } });
    showDetails();
}

void GenEditor::setGen(AStringView text, glm::ivec2 artSize) {
    mArtSize = artSize;
    mOriginal = text;
    const auto g = gen::parse(text);
    mWidth->setText(AString::number(artSize.x));
    mHeight->setText(AString::number(artSize.y));
    mCutout = false;
    mCensored = false;
    kn::match(
        g,
        [&](const gen::Ref& r) {
            mWidth->setText(AString::number(r.width));
            mHeight->setText(AString::number(r.height));
            mCutout = r.cutout;
        },
        [&](const gen::Edit& e) {
            mSource->setText(e.source);
            mCutout = e.cutout;
        },
        [&](const gen::Closeup& c) {
            mSource->setText(c.source);
            mPiece = c.piece;
            mCensored = c.censored;
            mLockAspect = false;   // a piece written by hand keeps its own proportions until asked
        },
        [&](const gen::Other& o) { mRaw->setText(o.raw); });
    mKind = g.index();
    showDetails();
}

AString GenEditor::text() const {
    auto line = gen::format(current());
    return line == gen::format(gen::parse(mOriginal)) ? mOriginal : line;
}

gen::Gen GenEditor::current() const {
    switch (*mKind) {
        case 0:
            return gen::Ref {
                .width = AString(mWidth->text()).toInt().valueOr(mArtSize.x),
                .height = AString(mHeight->text()).toInt().valueOr(mArtSize.y),
                .cutout = *mCutout,
            };
        case 1: return gen::Edit { .source = mSource->text(), .cutout = *mCutout };
        case 2: return gen::Closeup { .source = mSource->text(), .piece = mPiece, .censored = mCensored };
        default: return gen::Other { .raw = mRaw->text() };
    }
}

void GenEditor::select(size_t kind) {
    if (kind == *mKind) return;
    // a close-up is nearly always of the panel before (the same frame, closer); an edit keeps what it had
    if (AString(mSource->text()).empty() || (kind == 2 && !mArgs.previous.empty())) mSource->setText(previousName());
    if (kind == 3) mRaw->setText(gen::format(current()));   // «Другое»: the line as it stands, to be typed over
    mKind = kind;
    showDetails();
}

void GenEditor::showDetails() {
    const auto& kind = KINDS[*mKind];
    auto cutout = CheckBox {
        .checked = AUI_REACT(*mCutout),
        .onCheckedChange = [this](bool on) { mCutout = on; },
        .content = Label { "вырезать белый фон (cutout)" },
    };
    mDetails->removeAllViews();
    mDetails->addView(hint(kind.hint));
    switch (*mKind) {
        case 0:
            mDetails->addView(Horizontal {
                Label { "размер" }, mWidth, Label { "×" }, mHeight, SpacerExpanding {}, std::move(cutout),
            } AUI_OVERRIDE_STYLE { LayoutSpacing { 4_dp } });
            break;
        case 1:
            mDetails->addView(sourceRow());
            mDetails->addView(std::move(cutout));
            break;
        case 2:
            mDetails->addView(sourceRow());
            mDetails->addView(pieceArea());
            break;
        default: mDetails->addView(mRaw);
    }
}

_<AView> GenEditor::sourceRow() {
    return Horizontal {
        Label { "из картинки" },
        mSource,
        Button {
            .content = Label { "предыдущая панель" },
            .onClick = [this] {
                mSource->setText(previousName());
                showDetails();
            },
        } AUI_LET { it->setEnabled(!mArgs.previous.empty()); },
    } AUI_OVERRIDE_STYLE { LayoutSpacing { 4_dp } };
}

_<AView> GenEditor::pieceArea() {
    mPieceView = nullptr;
    const auto file = artFile(sourceId());
    auto image = file ? AImage::fromFile(*file) : nullptr;
    if (!image) return hint("нет файла источника: впиши id картинки (короткое имя для этого дока) или жми «предыдущая панель»");
    const glm::vec2 size(image->width(), image->height());
    mPieceView = _new<PieceView>(_new<AImageDrawable>(image), size, PIECE_BOX, mPiece);
    auto numbers = Label {} AUI_OVERRIDE_STYLE { FontSize { 8_pt }, TextColor { AColor(0.4f, 0.4f, 0.4f) } };
    auto show = [numbers](const kn::Rect& r) {
        numbers->setText("x {:.2f}  y {:.2f}  w {:.2f}  h {:.2f}"_format(r.x, r.y, r.w, r.h));
    };
    show(mPiece);
    AObject::connect(mPieceView->pieceChanged, this, [this, show](kn::Rect r) {
        mPiece = r;
        show(r);
    });
    if (*mLockAspect) mPieceView->setAspect(mArgs.aspect);
    return Vertical {
        Centered { mPieceView },
        Horizontal {
            numbers,
            SpacerExpanding {},
            CheckBox {
                .checked = AUI_REACT(*mLockAspect),
                .onCheckedChange =
                    [this](bool on) {
                        mLockAspect = on;
                        if (mPieceView) mPieceView->setAspect(on ? AOptional<float>(mArgs.aspect) : std::nullopt);
                    },
                .content = Label { "пропорции панели" },
            },
        } AUI_OVERRIDE_STYLE { LayoutSpacing { 4_dp } },
    } AUI_OVERRIDE_STYLE { LayoutSpacing { 4_dp } };
}

AString GenEditor::sourceId() const {
    const AString name = mSource->text();
    return name.contains('/') ? name : mArgs.doc + "/" + name;
}

AString GenEditor::previousName() const {
    const auto slash = mArgs.previous.rfind('/');
    if (slash == AString::NPOS || mArgs.previous.substr(0, slash) != mArgs.doc) return mArgs.previous;
    return AString(mArgs.previous.substr(slash + 1));
}

}   // namespace kn::ui
