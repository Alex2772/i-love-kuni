#pragma once

#include <AUI/Common/AByteBuffer.h>
#include <AUI/Common/AString.h>
#include <AUI/Common/AVector.h>
#include <AUI/IO/APath.h>
#include <AUI/Url/AUrl.h>

#include <cstddef>

/// The game's files (art, music, sounds, fonts, translations) by their path in data/: "img/ch1/towel.webp".
///
/// They come from packs, the first one that has a file wins:
/// - extras: what the public repository has not (extras.zip next to the executable, uploaded to itch.io by hand);
/// - data: the rest (data-<group>.zip next to the executable or the web page, cut by folders: the `kn_packs`
///   target, cmake/Pack.cmake).
/// A Debug build reads the folders of the source tree instead (extras/, data/): an edited picture is in the game on
/// its next load, and the editor writes there. A Release build without data-*.zip falls back to them as well.
namespace kn::res {

/// A source of files: a folder or a ZIP (entries stored or deflated). Reads may come from any thread.
class Pack {
public:
    virtual ~Pack() = default;

    [[nodiscard]] virtual bool contains(AStringView path) const = 0;

    /// The file's bytes, the first `limit` of them if given; AIOException if there is no such file.
    [[nodiscard]] virtual AByteBuffer read(AStringView path, AOptional<size_t> limit = std::nullopt) const = 0;

    [[nodiscard]] virtual AString describe() const = 0;

    [[nodiscard]] static _unique<Pack> folder(APath root);

    /// Reads the archive's directory now: AIOException if the file is not a ZIP.
    [[nodiscard]] static _unique<Pack> zip(APath file);
};

/// True if there is an extras pack (the nudity: tools/art/split_extras.py). Without it the setting «Цензурировать
/// наготу» has nothing to hide and is not shown.
[[nodiscard]] bool hasExtras();

/// Off: extras are skipped, the art is read from data (its nudity painted black). On by default.
void setExtras(bool on);

/// Whether the player allows the uncensored resources.
[[nodiscard]] bool extrasEnabled();

#if !AUI_PLATFORM_EMSCRIPTEN
/// The packs of data/ next to the executable: data-*.zip, sorted (none in a Debug build before `-t kn_packs`).
[[nodiscard]] AVector<APath> dataZips();
#endif

/// `kn://img/ch1/towel.webp`: for what takes an AUrl (fonts, sounds).
[[nodiscard]] AUrl url(AStringView path);

[[nodiscard]] bool exists(AStringView path);

/// The file's bytes; AIOException if no pack has it.
[[nodiscard]] AByteBuffer read(AStringView path);

/// The first `bytes` of the file (fewer if it is shorter): a header, without reading or inflating the rest.
[[nodiscard]] AByteBuffer head(AStringView path, size_t bytes);

}   // namespace kn::res
