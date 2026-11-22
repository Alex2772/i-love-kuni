#pragma once

/// The credits roll on screen (kn::credits): a full-window overlay over the manga page, like kn::ui::TicTacToeView. The
/// page fades to black, the art comes up out of the black and fills the window, the lines scroll up over it by
/// themselves (they come up out of the dark above the bottom of the art and go dark again under its top edge), the art
/// fades to black and `onDone` is called; the way back from black is kn::ui::fadeFromBlack. All of it lasts `length`,
/// one play of the song of the credits: the speed is the height to scroll over that. A click (or skip()) fades out at
/// once.

#include <AUI/Font/AFontStyle.h>
#include <AUI/View/AView.h>

#include "kn/ImageCache.h"
#include "kn/Story.h"

#include <chrono>
#include <functional>

namespace kn::ui {

class CreditsView : public AView {
public:
    using Clock = std::chrono::steady_clock;

    CreditsView(CreditsArgs args, std::chrono::milliseconds length, std::function<void()> onDone);

    void render(ARenderContext ctx) override;
    void onPointerPressed(const APointerPressedEvent& event) override;

    /// The rest is skipped: the art fades to black now (a click, Esc, aui-remote).
    void skip();

    /// "fade_in", "roll", "fade_out" or "done".
    [[nodiscard]] AString phaseName() const;

private:
    /// A line as set for the current size of the window: wrapped into rows.
    struct Row {
        AString text;
        CreditsKind kind;
        float size = 0;   // of its font: a title too long for a row is set smaller
        float y = 0;   // its top, from the top of the text
    };

    CreditsArgs mArgs;
    std::chrono::milliseconds mLength;
    std::function<void()> mOnDone;
    ImageCache mImages;
    AFontStyle mFont;
    Clock::time_point mStart = Clock::now();
    AOptional<Clock::time_point> mSkippedAt;   // the fade out began then, before its time
    bool mDoneCalled = false;

    // the rows for the size they were set for
    glm::vec2 mSetFor {};
    std::vector<Row> mRows;
    float mHeight = 0;   // of all the rows
    float mArtAspect = 0.7f;   // width / height of the art, once it is loaded: the text is as wide as it

    [[nodiscard]] float elapsed() const;
    [[nodiscard]] float fadeOutAt() const;   // seconds from the start
    [[nodiscard]] float size(CreditsKind kind) const;
    void set(glm::vec2 view);
    void drawArt(IRenderer& render, glm::vec2 view);
    void drawRows(IRenderer& render, glm::vec2 view);
};

}   // namespace kn::ui
