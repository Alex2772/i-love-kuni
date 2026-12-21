#include "GameView.h"
#include "kn/Resources.h"
#include "kn/Censor.h"
#include "kn/Lang.h"

#include <AUI/Platform/AFontManager.h>
#include <AUI/Platform/AWindow.h>
#include <AUI/Render/RenderHints.h>
#include <AUI/Logging/ALogger.h>

#include "render/Draw.h"
#include "render/DepthCard.h"

#include <glm/gtc/matrix_transform.hpp>

#include <cmath>
#include <cstdlib>
#include <numbers>

using namespace std::chrono_literals;

using namespace kn::draw;

namespace {

/// The images a page draws, as ImageCache keys.
std::set<AString> artKeys(const kn::Page& page) {
    std::set<AString> keys;
    for (const auto& p : page.panels) {
        if (!p.bg.empty()) keys.insert(kn::ImageCache::key(p.bg, p.tone));
        if (p.depthCard) {
            for (const auto& key : kn::ui::DepthCard::keys(p.depthCard->resource)) keys.insert(key);
        }
        for (const auto& l : p.layers) keys.insert(kn::ImageCache::key(l.image, p.tone));
        for (const auto& f : p.flicker) keys.insert(kn::ImageCache::key(f, p.tone));
        if (p.lag && !p.lag->face.empty()) keys.insert(kn::ImageCache::key(p.lag->face, p.tone));
        for (const auto& b : p.bubbles) {
            if (auto key = GameView::onomatopoeiaKey(b)) {
                keys.insert(*key);
                keys.insert(kn::ImageCache::haloKey(*key));
            }
        }
        if (p.screen) {
            for (const auto& n : p.screen->notifications) {
                if (!n.image.empty()) keys.insert(kn::ImageCache::key(n.image, p.tone));
            }
        }
    }
    if (auto cover = GameView::chapterCoverKey(page)) keys.insert(*cover);
    return keys;
}

}   // namespace

GameView::GameView(AStringView fontFile, AStringView shoutFontFile) {
    mImages.onLoaded = [this] {
        applyStagedIfReady();
        redraw();
    };
    mWakeup = _new<ATimer>(100ms);
    connect(mWakeup->fired, this, [this] {
        mWakeup->stop();
        redraw();
    });

    auto font = kn::layout::loadFont(fontFile);
    for (auto* fs : { &mSpeechFont, &mWhisperFont, &mShoutFont, &mSfxFont, &mTitleFont, &mToastFont,
                      &mPlaceholderFont }) {
        fs->font = font;
        fs->fontRendering = FontRendering::ANTIALIASING;
        fs->align = ATextAlign::LEFT;
    }
    auto shoutFont = kn::layout::loadFont(shoutFontFile);
    mShoutFont.font = shoutFont;
    mBubbleFonts = kn::layout::BubbleFonts::make(font, shoutFont, 1000.f);
    mReferenceFonts = kn::layout::BubbleFonts::make(font, shoutFont, kn::layout::REF_WIDTH);
    mMonoFont = kn::layout::loadFont(kn::layout::MONOSPACE_FONT);
    mToastFont.font = AFontManager::inst().getDefaultFont();
    mPlaceholderFont.font = AFontManager::inst().getDefaultFont();
}

void GameView::setCensorNudity(bool on) {
    if (std::exchange(mCensorNudity, on) == on) return;
    kn::res::setExtras(!on);
    mImages.retainOnly({});
    redraw();
}

// the editor always shows the whole page: it is easier to drag things around when nothing scrolls
bool GameView::landscape() const { return !mEdit.on && getSize().x > getSize().y; }

float GameView::viewHeight() const { return glm::max(1.f, float(getSize().y) - float(mBottomInset)); }

float GameView::viewMargin() const { return glm::min(float(getSize().x), viewHeight()) * 0.025f; }

float GameView::layoutWidth(const PageState& state) const {
    glm::vec2 view(float(getSize().x), viewHeight());
    glm::vec2 avail = view - viewMargin() * 2.f;
    // portrait, and a chapter card in any orientation: the whole page fits (a card has nothing to scroll to)
    if (!landscape() || state.page.chapterTitle) return glm::floor(glm::min(avail.x, avail.y / PAGE_ASPECT));
    // phone held sideways / desktop: the whole page would be tiny, so fill the width and scroll; zoom out when the
    // panel being read is taller than the view
    float w = avail.x;
    if (!state.page.panels.empty()) {
        if (float k = readingBox(state).size.y / kn::layout::REF_WIDTH; k > 0) w = glm::min(w, avail.y / k);
    }
    return glm::floor(glm::max(w, 1.f));
}

kn::layout::Box GameView::readingBox(const PageState& state) const {
    const glm::vec2 pageSize(kn::layout::REF_WIDTH, kn::layout::REF_WIDTH * PAGE_ASPECT);
    const auto& panel = state.page.panels.back();
    const auto rect = kn::layout::panelBox(pageSize, panel);
    glm::vec2 lo = rect.pos, hi = rect.pos + rect.size;
    // the reference is for the page as it is now (ensureReference before the camera): its last panel is this one
    if (state.reference.size() == state.page.panels.size()) {
        const auto& ref = state.reference.back();
        for (const auto& b : ref.bubbles) {
            lo = glm::min(lo, ref.rect.pos + b.box.pos);
            hi = glm::max(hi, ref.rect.pos + b.box.pos + b.box.size);
        }
    }
    lo = glm::max(lo, glm::vec2(0));
    hi = glm::min(hi, pageSize);
    return { lo, hi - lo };
}

GameView::Rect GameView::pageRect(const PageState& state) const {
    glm::vec2 view(float(getSize().x), viewHeight());
    if (state.page.isVn()) return { { 0, 0 }, view };   // a VN screen is the whole view, not a page on a desk
    const float lw = layoutWidth(state);
    if (!landscape() || state.page.chapterTitle) {
        glm::vec2 size = glm::floor(glm::vec2(lw, lw * PAGE_ASPECT));
        const Rect whole { glm::floor((view - size) * 0.5f), size };
        if (&state == &mCurrent) {
            if (auto focused = focusedPage(whole)) return *focused;
        }
        return whole;
    }
    const float w = state.width > 0 ? state.width : lw;
    glm::vec2 size = glm::floor(glm::vec2(w, w * PAGE_ASPECT));
    return { glm::floor(glm::vec2((view.x - size.x) * 0.5f, viewMargin() - state.camY)), size };
}

float GameView::maxScroll(const PageState& state) const {
    if (!landscape()) return 0;
    return glm::max(0.f, pageRect(state).size.y + viewMargin() * 2.f - viewHeight());
}

GameView::CamTarget GameView::cameraTarget(const PageState& state) const {
    const float lw = layoutWidth(state);
    if (!landscape() || state.page.chapterTitle || state.page.panels.empty() || state.page.isVn()) return { 0, lw };
    const float viewH = viewHeight(), margin = viewMargin();
    Rect page { { 0, 0 }, glm::floor(glm::vec2(lw, lw * PAGE_ASPECT)) };
    // the panel being read is the newest one, with its text boxes it fits in height (layoutWidth zooms out): center it
    const auto box = readingBox(state);
    const float k = page.size.x / kn::layout::REF_WIDTH;
    float target = margin + (box.pos.y + box.size.y * 0.5f) * k - viewH * 0.5f;
    float maxScroll = glm::max(0.f, page.size.y + margin * 2.f - viewH);
    return { glm::clamp(target, 0.f, maxScroll), lw };
}

void GameView::updateCamera() {
    if (getSize() != mCamForSize) {
        // window resized: no zoom animation from a stale size
        mCamForSize = getSize();
        mCamSnap = true;
    }
    auto target = cameraTarget(mCurrent);
    auto now = Clock::now();
    if (mCamSnap) {
        mCamSnap = false;
        mCamMoving = false;
        mCamRefocus = false;
        mCurrent.camY = mCamTo = target.y;
        mCurrent.width = mWidthTo = target.width;
        return;
    }
    if (mCamRefocus || std::abs(target.y - mCamTo) > 0.5f || std::abs(target.width - mWidthTo) > 0.5f) {
        mCamRefocus = false;
        if (std::abs(target.y - mCurrent.camY) > 0.5f || std::abs(target.width - mCurrent.width) > 0.5f) {
            mCamFrom = mCurrent.camY;
            mWidthFrom = mCurrent.width;
            mCamStart = now;
            mCamMoving = true;
        }
        mCamTo = target.y;
        mWidthTo = target.width;
    }
    if (mCamMoving) {
        float t = glm::min(secs(now - mCamStart) / secs(CAMERA_DURATION), 1.f);
        mCurrent.camY = glm::mix(mCamFrom, mCamTo, easeOutCubic(t));
        mCurrent.width = glm::mix(mWidthFrom, mWidthTo, easeOutCubic(t));
        if (t >= 1.f) mCamMoving = false;
    }
}

void GameView::onScroll(const AScrollEvent& event) {
    AView::onScroll(event);
    if (mInteract && !mEdit.on) {
        event.delta.y = 0;   // kn::interact: a finger dragged over the page is the gesture, not the camera
        return;
    }
    // Alt + wheel over bare art: zoom the picture inside the panel around the pointer (`.zoom`, and `.focus` to keep the point under it)
    if (mEdit.on && editable() && event.delta.y != 0 && (AInput::isKeyDown(AInput::LALT) || AInput::isKeyDown(AInput::RALT))) {
        if (const int pi = editPanTarget(mEdit.pointer); pi >= 0) {
            editFreeze();
            const auto& p = mCurrent.page.panels[size_t(pi)];
            if (auto art = artLookup()(kn::ImageCache::key(p.bg, p.tone))) {
                const auto r = panelRect(pageRect(), p);
                const auto from = kn::layout::coverFit(r.pos, r.size, art->size, p.focus, p.zoom);
                const float zoom = glm::clamp(p.zoom * std::exp(-event.delta.y * 0.0015f), 1.f, 8.f);
                // the image point under the pointer stays under it
                const glm::vec2 anchor = (mEdit.pointer - from.pos) / from.size;
                const glm::vec2 drawn = art->size * (glm::max(r.size.x / art->size.x, r.size.y / art->size.y) * zoom);
                const glm::vec2 pos = mEdit.pointer - anchor * drawn;
                const glm::vec2 focus = (r.pos + r.size * 0.5f - pos) / drawn;
                editSetFrame(size_t(pi), { focus.x, focus.y }, zoom);
                editCommit();
            }
            event.delta.y = 0;
            return;
        }
    }
    // wheel and finger drag: look around the page; the next line glides the camera back to the panel being read
    if (!landscape() || mCurrent.page.chapterTitle || mCurrent.page.isVn() || event.delta.y == 0) return;
    if (mCamMoving) {
        mCamMoving = false;
        mCurrent.width = mWidthTo;
    }
    const float before = mCurrent.camY;
    mCurrent.camY = glm::clamp(mCurrent.camY + event.delta.y, 0.f, maxScroll(mCurrent));
    event.delta.y = 0;   // consumed
    if (mCurrent.camY != before) {
        // a finger drag is not a tap: don't advance the story on release
        if (auto* surface = ASurface::current()) surface->preventClickOnPointerRelease();
    }
    redraw();
}

GameView::Rect GameView::panelRect(const Rect& page, const kn::Panel& panel) const {
    auto b = kn::layout::panelBox(page.size, panel);
    return { glm::floor(page.pos + b.pos), glm::floor(b.size) };
}

void GameView::updateFonts() {
    const float pageWidth = fontPageWidth();
    // the toasts belong to the window, not to the page: a landscape page is wider than the view is tall, they are not
    const float toastWidth = glm::min(pageWidth, viewHeight() * 1.1f);
    if (std::abs(mFontScaleFor - pageWidth) < 0.5f && std::abs(mToastScaleFor - toastWidth) < 0.5f) return;
    mFontScaleFor = pageWidth;
    mToastScaleFor = toastWidth;
    auto px = [&](float k) { return unsigned(glm::max(9.f, pageWidth * k)); };
    mSpeechFont.size = px(0.032f);
    mWhisperFont.size = px(0.026f);
    mShoutFont.size = px(0.045f);
    mSfxFont.size = px(0.11f);
    mTitleFont.size = px(0.07f);
    mToastFont.size = unsigned(glm::max(12.f, toastWidth * 0.028f));
    mPlaceholderFont.size = px(0.022f);
    for (auto* fs : { &mSpeechFont, &mWhisperFont, &mShoutFont, &mSfxFont, &mTitleFont }) fs->lineSpacing = 0.15f;
    mBubbleFonts.scale(pageWidth);
    // fonts changed: the text of the page must be set again. Not that of the page being turned away: it is laid out
    // at its own width and keeps its letters (BubbleLayout::font is a copy), remaking all its balloons for the
    // few frames it is still seen was the longest frame of a page turn in landscape
    mCurrent.layouts.clear();
}

kn::Page GameView::shown(const kn::Page& source) const {
    kn::Page page = kn::tr(source);
    return mCensorProfanity ? kn::censorProfanity(std::move(page)) : page;
}

void GameView::setCensorProfanity(bool on) {
    if (std::exchange(mCensorProfanity, on) == on) return;
    retext();
}

void GameView::retext() {
    mCurrent.page = shown(mSource);
    mCurrent.layouts.clear();
    mCurrent.referenceFor = size_t(-1);
    redraw();
}

void GameView::showPage(const kn::Page& source, bool newPage) {
    // The page waits until its art is decoded (off the main thread): meanwhile the old one stays on screen and keeps
    // animating, instead of a frame frozen on the decoding. Several steps can pile up, a page turn among them stays.
    mStaged = Staged { .source = source, .newPage = newPage || (mStaged && mStaged->newPage) };
    mStagedAt = Clock::now();
    mPageDrawn = false;
    mImages.request(artKeys(shown(source)));
    applyStagedIfReady();
}

void GameView::prefetch(const kn::Page& page) {
    const auto keys = artKeys(shown(page));
    mPrefetched.insert(keys.begin(), keys.end());
    mImages.request(keys);
}

void GameView::applyStagedIfReady() {
    if (!mStaged || !mImages.ready(artKeys(shown(mStaged->source)))) return;
    auto staged = std::move(*mStaged);
    mStaged.reset();
    if (std::getenv("KN_IMG_LOG")) {
        ALogger::info("ImageCache") << "the page waited " << std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - mStagedAt).count()
                                    << " ms for its art";
    }

    applyPage(staged.source, staged.newPage);
}

void GameView::applyPage(const kn::Page& source, bool newPage) {
    mSource = source;
    const kn::Page page = shown(source);
    auto now = Clock::now();
    auto animFor = [&](size_t pi, size_t bi, Clock::time_point start) {
        const auto& p = page.panels[pi];
        // a VN line is typed letter by letter; a manga bubble pops in
        const Clock::duration duration = p.vn ? Clock::duration(VN_CHAR_TIME * int(std::max<size_t>(p.bubbles[bi].text.length(), 1))) : Clock::duration(BUBBLE_DURATION);
        return BubbleAnim { pi, bi, start, duration };
    };
    if (newPage) {
        mTurning = false;
        mPrevious.reset();
        if ((!mCurrent.page.panels.empty() || mCurrent.page.chapterTitle) && page.transition != kn::Transition::CUT) {
            mPrevious = std::move(mCurrent);
            mTurnStart = now;
            mTurnLength = page.transition == kn::Transition::SLIDE_DOWN ? Clock::duration(SLIDE_DURATION)
                        : page.transition == kn::Transition::FADE     ? Clock::duration(FADE_DURATION)
                                                                      : Clock::duration(TURN_DURATION);
            mTurning = true;
        }
        mCurrent = { .page = page, .fxStart = now };
        mCamSnap = true;
        mBubbleAnims.clear();
    } else {
        // find new bubbles to animate
        for (size_t pi = 0; pi < page.panels.size(); ++pi) {
            size_t oldCount = pi < mCurrent.page.panels.size() ? mCurrent.page.panels[pi].bubbles.size() : 0;
            for (size_t bi = oldCount; bi < page.panels[pi].bubbles.size(); ++bi) {
                mBubbleAnims.push_back(animFor(pi, bi, now));
            }
            if (pi < mCurrent.page.panels.size() && page.panels[pi].fx.size() != mCurrent.page.panels[pi].fx.size()) {
                mCurrent.fxStart = now;   // a new effect starts its own short run
            }
        }
        // new panels or layers invalidate nothing but bubbles keep their layouts
        mCurrent.page = page;
        mCamRefocus = true;
    }
    if (newPage) {
        for (size_t pi = 0; pi < page.panels.size(); ++pi) {
            for (size_t bi = 0; bi < page.panels[pi].bubbles.size(); ++bi) {
                mBubbleAnims.push_back(animFor(pi, bi, now + (mTurning ? mTurnLength : 0ms)));
            }
        }
        // the art of the page is loaded already (showPage waited for it); keep previous page's art for the turn
        auto keys = artKeys(page);
        if (mPrevious) keys.merge(artKeys(mPrevious->page));
        // what the scout asked for while this page was still loading is for the pages to come: the page it is for
        // keeps it (GameWindow::load, a choice)
        keys.merge(mPrefetched);
        mPrefetched.clear();
        mImages.retainOnly(keys);
    }
    if (newPage) depthCardInput(kn::ui::DepthCard::isPage(page));
    redraw();
    if (!mTurning) emit pageSettled;
}

void GameView::showStatic(const kn::Page& source) {
    mSource = source;
    const kn::Page page = shown(source);
    mPrevious.reset();
    mTurning = false;
    mBubbleAnims.clear();
    mToasts.clear();
    mCurrent = { .page = page, .fxStart = Clock::now() - std::chrono::hours(1) };   // a dump shows the picture at rest
    depthCardInput(mEdit.on && kn::ui::DepthCard::isPage(page));
    mCamSnap = true;
    mStaged.reset();
    mPageDrawn = false;
    const auto keys = artKeys(page);
    mPrefetched.clear();
    mImages.preload(keys);
    mImages.retainOnly(keys);
    redraw();
}

void GameView::showToasts(const std::vector<AString>& toasts) {
    auto now = Clock::now();
    for (size_t i = 0; i < toasts.size(); ++i) {
        mToasts.push_back({ .text = AString(toasts[i]), .start = now + i * 250ms });
    }
    redraw();
}

bool GameView::isAnimating() const {
    return mStaged || mTurning || mCamMoving || !mBubbleAnims.empty() || !mToasts.empty() || vnFxMoving(mCurrent) ||
           interactAnimating();
}

float GameView::bubbleAppear(size_t panel, size_t bubble) const {
    for (const auto& a : mBubbleAnims) {
        if (a.panel == panel && a.bubble == bubble) {
            // a hung page stays as it was the moment it hung (kn::lag())
            const auto now = lagging(mCurrent) ? *mCurrent.lagStart : Clock::now();
            return glm::clamp(secs(now - a.start) / secs(a.duration), 0.f, 1.f);
        }
    }
    return 1.f;
}

bool GameView::finishAnimations() {
    const bool any = mStaged || !mPageDrawn || mTurning || mCamMoving || !mBubbleAnims.empty();
    if (!any) return false;
    // Let the settled panel render before another input can advance the story.
    mPageDrawn = false;
    if (mCamMoving) mCamSnap = true;
    const bool wasTurning = mTurning;
    mTurning = false;
    mPrevious.reset();
    mBubbleAnims.clear();
    if (wasTurning) emit pageSettled;
    return true;
}

void GameView::scheduleWakeup() {
    // Only toasts in their HOLD phase are static for a long time: sleep until they need to move again.
    auto now = Clock::now();
    AOptional<Clock::duration> next;
    for (const auto& t : mToasts) {
        auto age = now - t.start;
        Clock::duration until;
        if (age < 0ms) until = -age;
        else if (age < TOAST_IN) return;   // animating: frames are requested already
        else if (age < TOAST_IN + TOAST_HOLD) until = TOAST_IN + TOAST_HOLD - age;
        else return;
        if (!next || until < *next) next = until;
    }
    if (next) {
        mWakeup->stop();
        mWakeup = _new<ATimer>(std::chrono::duration_cast<std::chrono::milliseconds>(*next) + 5ms);
        connect(mWakeup->fired, this, [this] {
            mWakeup->stop();
            redraw();
        });
        mWakeup->start();
    }
}

void GameView::onPointerReleased(const APointerReleasedEvent& event) {
    AView::onPointerReleased(event);
    if (mEdit.on) {
        if (mInputLocked) return;
        if (event.pointerIndex.button() == AInput::RBUTTON) {
            emit menuRequested;
            return;
        }
        if (mEdit.drag != EditState::Drag::NONE) {
            const bool moved = mEdit.moved;
            mEdit.drag = EditState::Drag::NONE;
            mEdit.guideX.clear();
            mEdit.guideY.clear();
            if (moved) editCommit();
            editUpdateCursor();
            redraw();
        }
        return;   // a click selects, it never turns the page
    }
    if (mInteract && !mInputLocked && event.pointerIndex.button() != AInput::RBUTTON) {
        interactRelease();   // kn::interact: a tap on the page is the gesture, it never turns the page
        return;
    }
    if (std::exchange(mSwallowRelease, false)) return;   // the end of the gesture's stroke, not a click
    if (mInputLocked || !event.triggerClick || lagging(mCurrent)) return;   // a hung game does not hear the clicks
    if (event.pointerIndex.button() == AInput::RBUTTON) {
        emit menuRequested;
        return;
    }
    // first tap only skips running animations, like in manga readers
    if (finishAnimations()) {
        redraw();
        return;
    }
    emit advanceRequested;
}

void GameView::onKeyDown(AInput::Key key) {
    AView::onKeyDown(key);
    if (mEdit.on) editUpdateCursor();   // Alt: the cursor says the art can be moved
    if (mInputLocked || lagging(mCurrent)) return;
    if (mEdit.on && key == AInput::DEL) {
        editDelete();
        return;
    }
    if (mEdit.on && key == AInput::LEFT) {
        emit previousPageRequested;
        return;
    }
    if (key == AInput::SPACE || key == AInput::RETURN || key == AInput::RIGHT) {
        if (finishAnimations()) {
            redraw();
            return;
        }
        emit advanceRequested;
    }
}

void GameView::render(ARenderContext ctx) {
    AView::render(ctx);
    ++mFrames;
    if (!mStaged) mPageDrawn = true;   // this frame draws it
    auto& render = ctx.render;
    auto now = Clock::now();

    render.rectangle(ASolidBrush { DESK }, { 0, 0 }, getSize());

    ensureReference(mCurrent);   // the fonts and the camera depend on where the text boxes of the newest panel are
    updateFonts();

    // expire finished animations
    if (mTurning && now - mTurnStart >= mTurnLength) {
        mTurning = false;
        mPrevious.reset();
        emit pageSettled;
    }
    updateLag(now);
    // the line that hung is still being typed: it waits for the game to «catch up»
    if (!lagging(mCurrent)) std::erase_if(mBubbleAnims, [&](const BubbleAnim& a) { return now - a.start >= a.duration; });
    std::erase_if(mToasts, [&](const ToastState& t) { return now - t.start >= TOAST_IN + TOAST_HOLD + TOAST_OUT; });

    updateCamera();
    auto page = pageRect();

    if (mTurning && mPrevious && mCurrent.page.transition == kn::Transition::FADE) {
        // Days pass: the old page goes to black, the black holds, the new page comes up out of it (as after a minigame).
        const float t = secs(now - mTurnStart) / secs(mTurnLength);
        const bool out = t < FADE_OUT_PART;
        if (out) drawPageOnScreen(*mPrevious, render, pageRect(*mPrevious), false);
        else drawPageOnScreen(mCurrent, render, page, true);
        const float black = out ? t / FADE_OUT_PART : glm::clamp((1.f - t) / FADE_OUT_PART, 0.f, 1.f);
        // the whole view, the strip of the HUD under the page too: the black is the screen's, not the page's
        render.rectangle(ASolidBrush { AColor(0, 0, 0, black) }, { 0, 0 }, glm::vec2(getSize()));
    } else if (mTurning && mPrevious && mCurrent.page.transition == kn::Transition::SLIDE_DOWN) {
        // The page does not turn, it slides down off the screen and the VN screen is already under it.
        const float t = easeOutCubic(secs(now - mTurnStart) / secs(mTurnLength));
        drawPageOnScreen(mCurrent, render, page, true);
        RenderHints::PushState s(render);
        render.translate({ 0, getSize().y * t });
        const auto prev = pageRect(*mPrevious);
        render.rectangle(ASolidBrush { DESK }, { 0, 0 }, { float(getSize().x), viewHeight() });
        drawPageOnScreen(*mPrevious, render, prev, false);
    } else if (mTurning && mPrevious) {
        // Page turn left-to-right: the new page slides in from the left over the old one, which recedes and darkens.
        float t = easeOutCubic(secs(now - mTurnStart) / secs(mTurnLength));
        {
            RenderHints::PushState s(render);
            render.translate({ page.size.x * 0.08f * t, 0 });
            auto prev = pageRect(*mPrevious);
            drawPageOnScreen(*mPrevious, render, prev, false);
            render.rectangle(ASolidBrush { AColor(0, 0, 0, 0.45f * t) }, prev.pos, prev.size);
        }
        {
            RenderHints::PushState s(render);
            float offset = -(page.pos.x + page.size.x) * (1.f - t);
            render.translate({ offset, 0 });
            // shadow of the incoming page edge
            render.boxShadow(page.pos + glm::vec2(page.size.x, 0), { page.size.x * 0.04f, page.size.y },
                             page.size.x * 0.03f, AColor(0, 0, 0, 0.5f * (1.f - t)));
            drawPageOnScreen(mCurrent, render, page, true);
        }
    } else {
        drawPageOnScreen(mCurrent, render, page, true);
    }

    if (mDepthCard && !kn::ui::DepthCard::isPage(mCurrent.page) &&
        (!mPrevious || !kn::ui::DepthCard::isPage(mPrevious->page))) mDepthCard.reset();
    if (mEdit.on) drawEditOverlay(render);
    drawToasts(render);

    if (const bool stutter = lagging(mCurrent); stutter != mStutter) {
        mStutter = stutter;
        emit stutterChanged(stutter);
    }

    if (isAnimating()) {
        // keep producing frames only while something moves
        bool movingToast = false;
        for (const auto& t : mToasts) {
            auto age = now - t.start;
            if (age >= 0ms && (age < TOAST_IN || age >= TOAST_IN + TOAST_HOLD)) movingToast = true;
        }
        if (mTurning || mCamMoving || !mBubbleAnims.empty() || movingToast || vnFxMoving(mCurrent) || interactAnimating()) {
            redraw();
        } else {
            scheduleWakeup();
        }
    }
}

void GameView::updateLag(Clock::time_point now) {
    auto& s = mCurrent;
    const auto& panels = s.page.panels;
    const auto hung = std::find_if(panels.begin(), panels.end(), [](const kn::Panel& p) { return bool(p.lag); });
    if (hung == panels.end()) return;
    if (!s.lagStart) {
        // the first line of the screen (of the panel, on a manga page) while it is typed or pops in (a skipped or
        // finished line never hangs: no `--dump`, no skip)
        const size_t panel = size_t(hung - panels.begin());
        auto a = std::find_if(mBubbleAnims.begin(), mBubbleAnims.end(), [&](const BubbleAnim& a) { return a.panel == panel && a.bubble == 0; });
        if (a == mBubbleAnims.end()) return;
        const auto after = std::min(Clock::duration(VN_LAG_AFTER),
                                    std::chrono::duration_cast<Clock::duration>(a->duration * VN_LAG_AFTER_MAX));
        if (now < a->start + after) return;
        s.lagStart = a->start + after;
        s.lagShifts.assign(VN_LAG_STRIPS, 0);
        return;
    }
    if (s.lagOver || now < *s.lagStart + VN_LAG_HOLD + VN_LAG_FACE) return;
    // the game «caught up»: the line goes on from the letter it hung on
    for (auto& a : mBubbleAnims) a.start += VN_LAG_HOLD + VN_LAG_FACE;
    s.lagOver = true;
}

void GameView::drawPageOnScreen(PageState& state, IRenderer& render, const Rect& screen, bool animateBubbles) {
    if (state.page.isVn()) {
        drawVn(state, render, screen);
        return;
    }
    const float lw = layoutWidth(state);
    const glm::vec2 layout = glm::floor(glm::vec2(lw, lw * PAGE_ASPECT));
    RenderHints::PushState s(render);
    render.translate(screen.pos);
    if (float k = screen.size.x / layout.x; std::abs(k - 1.f) > 1e-3f) {
        // zoom in flight: scale the layout instead of rebuilding bubbles every frame
        render.setTransform(glm::scale(glm::mat4(1.f), glm::vec3(k, k, 1.f)));
    }
    const Rect r { { 0, 0 }, layout };
    if (!lagging(state)) {
        drawPage(state, render, r, animateBubbles);
        return;
    }
    // a manga page hangs as a VN screen does, without a face: the frozen page itself stays up until it goes on
    if (Clock::now() < *state.lagStart + VN_LAG_HOLD) drawLagStrips(state, render, r, [&] { drawPage(state, render, r, animateBubbles); });
    else drawPage(state, render, r, animateBubbles);
}

void GameView::drawPage(PageState& state, IRenderer& render, const Rect& page, bool animateBubbles) {
    if (kn::ui::DepthCard::isPage(state.page)) {
        drawDepthCard(state, render, page);
        return;
    }
    render.boxShadow(page.pos + glm::vec2(4, 6), page.size, page.size.x * 0.02f, AColor(0, 0, 0, 0.5f));
    render.rectangle(ASolidBrush { PAPER }, page.pos, page.size);

    if (state.page.chapterTitle) {
        drawChapter(state.page, render, page);
        return;
    }

    ensureLayout(state, render, page);

    for (size_t pi = 0; pi < state.page.panels.size(); ++pi) {
        const auto& p = state.page.panels[pi];
        auto r = panelRect(page, p);
        const auto quad = quadPoints(r.pos, r.size, p.quad);
        {
            RenderHints::PushMask mask(render, [&] {
                if (p.quad.isRect()) render.rectangle(ASolidBrush {}, r.pos, r.size);
                else fillQuad(render, ASolidBrush {}, quad);
            });
            drawPanelArt(p, render, r, pi);
        }
        if (p.border && !p.clear) {
            const float w = glm::max(2.f, page.size.x * 0.004f);
            if (p.quad.isRect()) strokeRect(render, ASolidBrush { INK }, r.pos, r.size, w);
            else strokeQuad(render, ASolidBrush { INK }, quad, w);
        }
        if (p.screen && p.screen->kind == kn::ScreenKind::CARD) drawCardCaption(*p.screen, render, r, page);
    }
    // bubbles over panels: they may overlap gutters like in real manga
    for (size_t pi = 0; pi < state.page.panels.size(); ++pi) {
        const auto& p = state.page.panels[pi];
        auto r = panelRect(page, p);
        for (size_t bi = 0; bi < p.bubbles.size(); ++bi) {
            auto it = state.layouts.find({ pi, bi });
            if (it == state.layouts.end()) continue;
            // the whole chain of joined balloons before this one: joining only the previous one would draw its full
            // outline again, across the balloon it is itself joined to
            std::vector<JoinedBalloon> joined;
            for (size_t j = bi; j > 0 && p.bubbles[j].join; --j) {
                auto pit = state.layouts.find({ pi, j - 1 });
                if (pit == state.layouts.end()) break;
                joined.push_back({ .bubble = p.bubbles[j - 1], .layout = pit->second });
            }
            drawBubble(p, p.bubbles[bi], it->second, render, r, animateBubbles ? bubbleAppear(pi, bi) : 1.f, joined);
        }
    }
}

AString GameView::menuFaceId() const {
    if (!mCurrent.page.isVn()) return {};
    const auto& p = mCurrent.page.panels.front();
    if (p.flicker.empty()) return {};
    return p.flicker[size_t(rnd(Clock::now().time_since_epoch().count() & 0xFFFF, 5) * float(p.flicker.size())) % p.flicker.size()];
}

void GameView::drawFace(IRenderer& render, const AString& id, glm::vec2 size) {
    auto* img = mImages.get(id, render);
    if (!img) return;
    // full height, pressed to the right edge
    const float h = size.y, w = h * float(img->size.x) / float(img->size.y);
    render.rectangle(ATexturedBrush { .texture = img->texture, .imageRendering = ImageRendering::SMOOTH },
                     { size.x - w - size.x * 0.02f, 0 }, { w, h });
}
