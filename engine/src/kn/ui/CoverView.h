#pragma once

#include <AUI/View/AView.h>

#include "kn/ImageCache.h"
#include "kn/Story.h"

namespace kn::ui {

/**
 * @brief A story picture filling the view whatever its shape, cropped around Cover::focus, under a black veil of `veil`
 * opacity (0: none): the background of an ending card of the «Концовки» screen, the icon of an achievement.
 * @details Decoded away from the main thread (ImageCache): the view is black until the picture arrives.
 */
class CoverView : public AView {
public:
    CoverView(Cover cover, float veil);

    void render(ARenderContext ctx) override;

private:
    AString mKey;
    Point mFocus;
    float mZoom;
    float mVeil;
    ImageCache mImages;
};

}   // namespace kn::ui
