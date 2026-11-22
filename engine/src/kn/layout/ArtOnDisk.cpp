#include "ArtOnDisk.h"


#include <array>
#include <memory>

#include "kn/Resources.h"

namespace kn::layout {

AOptional<glm::uvec2> imageFileSize(const AString& id) {
    const AString path = "img/{}.webp"_format(id);
    if (!res::exists(path)) return std::nullopt;
    std::array<std::uint8_t, 30> h {};
    try {
        const auto bytes = res::head(path, h.size());
        if (bytes.size() < h.size()) return std::nullopt;
        std::copy_n(reinterpret_cast<const std::uint8_t*>(bytes.data()), h.size(), h.begin());
    } catch (const AException&) {
        return std::nullopt;
    }
    auto is = [&](size_t at, const char* tag) { return std::equal(tag, tag + 4, h.begin() + long(at)); };
    if (!is(0, "RIFF") || !is(8, "WEBP")) return std::nullopt;
    auto u16 = [&](size_t at) { return unsigned(h[at]) | unsigned(h[at + 1]) << 8; };
    auto u24 = [&](size_t at) { return u16(at) | unsigned(h[at + 2]) << 16; };
    if (is(12, "VP8 ")) return glm::uvec2(u16(26) & 0x3fff, u16(28) & 0x3fff);
    if (is(12, "VP8L")) {
        unsigned b0 = h[21], b1 = h[22], b2 = h[23], b3 = h[24];
        return glm::uvec2(1 + (b0 | (b1 & 0x3f) << 8), 1 + ((b1 >> 6) | b2 << 2 | (b3 & 0xf) << 10));
    }
    if (is(12, "VP8X")) return glm::uvec2(1 + u24(24), 1 + u24(27));
    return std::nullopt;
}

ArtLookup artOnDisk() {
    struct Art {
        glm::vec2 size;
        ImageCache::Layout layout;
    };
    auto cache = std::make_shared<std::map<AString, AOptional<Art>>>();
    return [cache](const AString& key) -> AOptional<ArtView> {
        auto it = cache->find(key);
        if (it == cache->end()) {
            AString id(key.substr(0, key.find('@')));
            AOptional<Art> art;
            if (auto size = imageFileSize(id)) art = Art { glm::vec2(*size), ImageCache::readLayout(id) };
            it = cache->emplace(key, std::move(art)).first;
        }
        if (!it->second) return std::nullopt;
        return ArtView { .size = it->second->size, .layout = &it->second->layout };
    };
}

}   // namespace kn::layout
