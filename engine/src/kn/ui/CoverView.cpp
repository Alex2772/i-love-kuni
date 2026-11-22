#include "CoverView.h"

#include <AUI/Render/IRenderer.h>

#include <algorithm>

namespace kn::ui {

namespace {
/// The part of the picture (uv, 0..1) a frame of `frame` shows when the picture covers it: as large as fits, `zoom`
/// times closer, `focus` in the middle unless that would leave the picture.
std::pair<glm::vec2, glm::vec2> coverUv(glm::vec2 picture, glm::vec2 frame, Point focus, float zoom) {
    const float scale = std::max(frame.x / picture.x, frame.y / picture.y) * std::max(zoom, 1.f);
    const glm::vec2 extent = frame / scale / picture;
    const glm::vec2 center = glm::clamp(glm::vec2 { focus.x, focus.y }, extent / 2.f, 1.f - extent / 2.f);
    return { center - extent / 2.f, center + extent / 2.f };
}
}   // namespace

CoverView::CoverView(Cover cover, float veil)
    : mKey(ImageCache::key(AString(cover.image.id), Tone::NONE)), mFocus(cover.focus), mZoom(cover.zoom), mVeil(veil) {
    mImages.onLoaded = [this] { redraw(); };
    mImages.request({ mKey });
}

void CoverView::render(ARenderContext ctx) {
    AView::render(ctx);
    const glm::vec2 frame = getSize();
    ctx.render.rectangle(ASolidBrush { AColor::BLACK }, { 0, 0 }, frame);
    if (!mImages.ready({ mKey })) return;   // not decoded yet: get() would decode it here, on the main thread
    const auto* e = mImages.get(mKey, ctx.render);
    if (e && e->texture && frame.x > 0 && frame.y > 0) {
        const auto [uv1, uv2] = coverUv(glm::vec2(e->size), frame, mFocus, mZoom);
        ctx.render.rectangle(
            ATexturedBrush { .texture = e->texture, .uv1 = uv1, .uv2 = uv2, .imageRendering = ImageRendering::SMOOTH },
            { 0, 0 }, frame);
    }
    if (mVeil > 0) ctx.render.rectangle(ASolidBrush { AColor(0, 0, 0, mVeil) }, { 0, 0 }, frame);
}

}   // namespace kn::ui
