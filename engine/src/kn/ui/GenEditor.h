#pragma once

#include <AUI/Common/AProperty.h>
#include <AUI/Common/AString.h>
#include <AUI/View/AView.h>
#include <AUI/View/AViewContainer.h>

#include <glm/vec2.hpp>
#include <variant>

#include "kn/Page.h"

class ATextField;
class IDrawable;

namespace kn::ui {

/// The `- gen:` of an entry of docs/art (tools/art/generate.py, parse_gen) as a sum type.
namespace gen {

/// `ref[ cutout], WxH`: a new picture by gemini from the references.
struct Ref {
    int width = 1216;
    int height = 832;
    bool cutout = false;
};

/// `edit <id>[ cutout]`: a change of another picture, its size.
struct Edit {
    AString source;
    bool cutout = false;
};

/// `closeup <id> x y w h[ censored]`: a piece of another picture cut out by code and redrawn sharp: the framing and
/// the composition are the piece's own.
struct Closeup {
    AString source;
    kn::Rect piece { 0.25f, 0.25f, 0.5f, 0.5f };
    bool censored = false;
};

/// sdxl, text, or a line it does not understand: as the doc writes it.
struct Other {
    AString raw;
};

using Gen = std::variant<Ref, Edit, Closeup, Other>;

/// A gen line as the doc writes it; what it does not understand is Other.
Gen parse(AStringView text);
/// The line for the doc.
AString format(const Gen& gen);

}   // namespace gen

/**
 * @brief The piece of a close-up: the source picture with a frame over it. Dragging on the picture draws a new frame,
 * dragging inside the frame moves it. With `aspect` set, the frame keeps the proportions of the panel (w / h).
 * @details
 * The frame is a view laid out over the picture (the picture is the background). No dark veil around it: a translucent
 * black over the picture did not darken it in the dialog (by hand in render() or as views), only opaque things show.
 */
class PieceView : public AViewContainer {
public:
    /// `box`: the most it may take, dp; the view keeps the picture's proportions.
    PieceView(_<IDrawable> image, glm::vec2 imageSize, glm::vec2 box, kn::Rect piece);

    void setAspect(AOptional<float> aspect);
    [[nodiscard]] const kn::Rect& piece() const noexcept { return mPiece; }

    void onPointerPressed(const APointerPressedEvent& event) override;
    void onPointerMove(glm::vec2 pos, const APointerMoveEvent& event) override;
    void onPointerReleased(const APointerReleasedEvent& event) override;

    emits<kn::Rect> pieceChanged;

private:
    struct Draw {
        glm::vec2 from;   // fractions of the picture
    };
    struct Move {
        glm::vec2 grab;   // fractions: where in the frame it was taken
    };

    glm::vec2 mImageSize;
    glm::vec2 mViewSize;   // dp
    kn::Rect mPiece;
    AOptional<float> mAspect;
    std::variant<std::monostate, Draw, Move> mDrag;
    _<AView> mTop, mLeft, mFrame;   // the room above the frame, left of it, the frame

    /// The frame where mPiece is.
    void layoutPiece();

    [[nodiscard]] glm::vec2 toFraction(glm::vec2 pos) const;
    /// The frame from two corners, kept inside the picture and in proportions.
    [[nodiscard]] kn::Rect spanned(glm::vec2 a, glm::vec2 b) const;
    [[nodiscard]] kn::Rect fitted(kn::Rect r) const;
};

/**
 * @brief The `gen` of RedrawDialog: what kind of picture it is, in plain words, with the fields of that kind; a
 * close-up gets its piece by a frame over the source.
 */
class GenEditor : public AViewContainer {
public:
    struct Args {
        AString doc;          // "ch7": a source of the same doc is written by its short name
        AString previous;     // the art of the panel before it: the default source of an edit or a close-up
        float aspect = 1.f;   // the panel's w / h: the frame of a close-up keeps it
    };

    explicit GenEditor(Args args);

    /// The entry's gen; `artSize` is the size of the art as it is (the default size of a new picture).
    void setGen(AStringView text, glm::ivec2 artSize);
    /// The gen line for generate.py and the doc: the doc's own while nothing in it changed (its «0.2850» stays).
    [[nodiscard]] AString text() const;

private:
    Args mArgs;
    AString mOriginal;         // the gen as the doc writes it: given back as is while nothing in it changed
    AProperty<size_t> mKind;   // the index of the alternative of gen::Gen
    AProperty<bool> mCutout;
    AProperty<bool> mLockAspect = true;
    bool mCensored = false;
    glm::ivec2 mArtSize { 1216, 832 };
    _<ATextField> mWidth;
    _<ATextField> mHeight;
    _<ATextField> mSource;
    _<ATextField> mRaw;
    _<PieceView> mPieceView;
    kn::Rect mPiece { 0.25f, 0.25f, 0.5f, 0.5f };
    _<AViewContainer> mDetails;

    [[nodiscard]] gen::Gen current() const;
    void select(size_t kind);
    void showDetails();
    _<AView> sourceRow();
    _<AView> pieceArea();
    /// The id written in the field as a full id ("nika_room_noodles" → "05_beforeparty/05_one_shirt/nika_room_noodles").
    [[nodiscard]] AString sourceId() const;
    [[nodiscard]] AString previousName() const;
};

}   // namespace kn::ui
