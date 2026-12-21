#pragma once

#include <AUI/Image/AImage.h>
#include <AUI/Render/ITexture.h>
#include <AUI/Thread/AFuture.h>

#include "Page.h"

#include <AUI/Common/AString.h>

#include <functional>
#include <map>
#include <set>
#include <vector>

class IRenderer;

namespace kn {

/// Decodes story images (img/<id>.{webp,png,jpg} of the packs, kn/Resources.h) away from the main thread and uploads
/// them to GPU lazily on render: on the thread pool natively; on the web a Web Worker decodes the slice of the pack in
/// Cache Storage with the browser's own decoder (web/pre.js). Images are loaded per page (the next one's too, before
/// it is shown: GameView::prefetch for kn::Scout) and evicted when no longer referenced by the current or previous page
/// nor asked for ahead, so memory stays low on phones.
class ImageCache {
public:
    ImageCache() = default;
    ImageCache(const ImageCache&) = delete;
    ImageCache& operator=(const ImageCache&) = delete;

    /// Layout hints from `data/img/<id>.json` (written by tools/art from docs/art), in image fractions.
    struct Layout {
        std::vector<glm::vec4> avoid;           // x, y, w, h: what bubbles must not cover
        std::vector<glm::vec4> censor;          // x, y, w, h: nudity, painted black with «Цензурировать наготу»
        std::map<AString, glm::vec2> anchors;   // cast id -> head point: bubble tails point there
        AOptional<glm::vec4> screen;            // x, y, w, h of an empty screen the engine draws text on
        float screenAngle = 0;                  // degrees, clockwise, around the screen center
    };
    struct Entry {
        _<AImage> image;          // null if the file does not exist (placeholder is drawn)
        Layout layout;
        _<ITexture> texture;
        glm::uvec2 size {};
        bool missing = false;
    };

    /// Starts decoding of the given keys (`id` or `id@mono` / `id@sepia`) that are not loaded or loading yet and
    /// returns at once. Each arrives on the main thread, then `onLoaded` is called. A page that needs them later
    /// finds them loaded (GameView::prefetch).
    void request(const std::set<AString>& keys);

    /// True if every key is loaded (or known to be missing): what `peek` and `get` need without waiting.
    [[nodiscard]] bool ready(const std::set<AString>& keys) const;

    /// Called on the main thread when a requested image has arrived.
    std::function<void()> onLoaded;

    /// Decodes the given keys and waits for all of them: for `--dump` and tests, which need the picture now.
    /// Decoding is parallel, so a page of 5 images costs about as much as the slowest one. The web can't wait (the
    /// pictures come from the network): there it is `request`.
    void preload(const std::set<AString>& keys);

    /// Drops everything not in `keep`, loads in flight included: what was asked for ahead and is not kept is lost.
    void retainOnly(const std::set<AString>& keep);
    /// Drops image `id` in every tone (a load in flight included): the next `get` reads the file again. `--edit` after
    /// the art of a panel was redrawn (ui::RedrawDialog).
    void forget(const AString& id);

    /// Decoded entry without touching the GPU (size and layout are known after preload), nullptr if not loaded.
    [[nodiscard]] const Entry* peek(const AString& key) const;

    /// Returns a ready entry (texture uploaded) or nullptr if missing. A key nobody asked for is decoded here
    /// natively; on the web it is requested and drawn when it arrives.
    Entry* get(const AString& key, IRenderer& render);

    /// Layout hints of image `id` read from disk (empty if there is no sidecar). Story tests check them too.
    static Layout readLayout(const AString& id);

    /// True if `img/<id>.{webp,png,jpg}` is in the packs (otherwise the game draws a placeholder).
    static bool exists(const AString& id);

    /// An image outside img/, given its path in the packs without an extension.
    static AString resourceKey(AStringView stem) { return "res:" + AString(stem); }

    /// Key of an image drawn as MULTIPLY: lettering on white paper becomes black ink with its darkness as alpha.
    static AString multiplyKey(const AString& id) { return id + "@multiply"; }

    /// Key of the white rim of a lettering picture (`key` its multiplyKey or plain id): drawn under the black ink, so a
    /// sound reads over dark art.
    static AString haloKey(const AString& key) { return AString(key.substr(0, key.find('@'))) + "@halo"; }

    static AString key(const AString& id, Tone tone) {
        switch (tone) {
            case Tone::MONO: return id + "@mono";
            case Tone::SEPIA: return id + "@sepia";
            case Tone::NONE: break;
        }
        return id;
    }

private:
    std::map<AString, Entry> mEntries;
    /// `load` of each requested key. Dropping one cancels it, so a load outlived by its cache never comes back. A
    /// finished one is erased by the next `request` (not by itself: it would destroy its own future while running).
    std::map<AString, AFuture<>> mLoading;

    /// Decodes `key` and stores it; runs on the main thread between its awaits.
    AFuture<> load(AString key);
    void arrived(const AString& key, _<AImage> image);
};

}   // namespace kn
// Kuni was here 😸
