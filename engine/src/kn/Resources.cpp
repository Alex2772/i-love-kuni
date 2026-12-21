#include "Resources.h"

#include <AUI/IO/AFileInputStream.h>
#include <AUI/IO/AIOException.h>
#include <AUI/IO/AStrongByteBufferInputStream.h>
#include <AUI/Logging/ALogger.h>
#include <AUI/Platform/AProcess.h>

#include <zlib.h>

#if AUI_PLATFORM_EMSCRIPTEN
#include <emscripten.h>
#endif

#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <cstdint>
#include <map>
#include <string>

static constexpr auto LOG_TAG = "Resources";

namespace kn::res {

namespace {

constexpr auto SCHEME = "kn";

/// `size` bytes of `in` from `offset` on (fewer at the end of the file).
AByteBuffer readAt(AFileInputStream& in, std::uint64_t offset, size_t size) {
    in.seek(std::streamoff(offset), ASeekDir::BEGIN);
    AByteBuffer out;
    out.resize(size);
    size_t got = 0;
    while (got < size) {
        const auto n = in.read(out.data() + got, size - got);
        if (n == 0) break;
        got += n;
    }
    out.resize(got);
    return out;
}

/// Little-endian integers of the ZIP structures.
std::uint32_t le(const AByteBuffer& b, size_t at, size_t bytes) {
    if (at + bytes > b.size()) throw AIOException("truncated ZIP structure");
    std::uint32_t v = 0;
    for (size_t i = 0; i < bytes; ++i) v |= std::uint32_t(std::uint8_t(b.data()[at + i])) << (8 * i);
    return v;
}
std::uint16_t u16(const AByteBuffer& b, size_t at) { return std::uint16_t(le(b, at, 2)); }
std::uint32_t u32(const AByteBuffer& b, size_t at) { return le(b, at, 4); }

class FolderPack final : public Pack {
public:
    explicit FolderPack(APath root) : mRoot(std::move(root)) {}

    bool contains(AStringView path) const override { return file(path).isRegularFileExists(); }

    AByteBuffer read(AStringView path, AOptional<size_t> limit) const override {
        const auto f = file(path);
        if (!f.isRegularFileExists()) throw AIOException("no {}"_format(f));
        AFileInputStream in(f);
        if (limit) return readAt(in, 0, *limit);
        return AByteBuffer::fromStream(in);
    }

    AString describe() const override { return mRoot; }

private:
    APath mRoot;

    APath file(AStringView path) const { return mRoot.file(AString(path)); }
};

/// The directory is read once; each read opens the file anew, so reads of many threads don't share a position.
class ZipPack final : public Pack {
public:
    explicit ZipPack(APath file) : mFile(std::move(file)) { readDirectory(); }

    bool contains(AStringView path) const override { return mEntries.contains(std::string_view(path)); }

    AByteBuffer read(AStringView path, AOptional<size_t> limit) const override {
        const auto it = mEntries.find(std::string_view(path));
        if (it == mEntries.end()) throw AIOException("no {} in {}"_format(path, mFile));
        const auto& e = it->second;
        const size_t want = std::min<size_t>(e.size, limit.valueOr(e.size));
        AFileInputStream in(mFile);
        const auto local = readAt(in, e.localHeader, LOCAL_HEADER);
        if (u32(local, 0) != LOCAL_SIGNATURE) throw AIOException("broken entry {} in {}"_format(path, mFile));
        const std::uint64_t data = e.localHeader + LOCAL_HEADER + u16(local, 26) + u16(local, 28);
        switch (e.method) {
            case STORED: return readAt(in, data, want);
            case DEFLATED: return inflated(in, data, e, want, path);
            default: throw AIOException("{}: compression {} of {} is not supported"_format(mFile, e.method, path));
        }
    }

    AString describe() const override { return mFile; }

private:
    static constexpr std::uint32_t END_SIGNATURE = 0x06054b50;
    static constexpr std::uint32_t CENTRAL_SIGNATURE = 0x02014b50;
    static constexpr std::uint32_t LOCAL_SIGNATURE = 0x04034b50;
    static constexpr size_t END_RECORD = 22;
    static constexpr size_t MAX_COMMENT = 0xffff;
    static constexpr size_t CENTRAL_HEADER = 46;
    static constexpr size_t LOCAL_HEADER = 30;
    static constexpr std::uint16_t STORED = 0;
    static constexpr std::uint16_t DEFLATED = 8;
    static constexpr std::uint32_t ZIP64 = 0xffffffff;

    struct Entry {
        std::uint32_t localHeader;
        std::uint32_t compressed;
        std::uint32_t size;
        std::uint16_t method;
    };

    APath mFile;
    std::map<std::string, Entry, std::less<>> mEntries;

    void readDirectory() {
        AFileInputStream in(mFile);
        in.seek(0, ASeekDir::END);
        const auto fileSize = std::uint64_t(in.tell());
        const auto tailFrom = fileSize - std::min<std::uint64_t>(fileSize, END_RECORD + MAX_COMMENT);
        const auto tail = readAt(in, tailFrom, size_t(fileSize - tailFrom));
        AOptional<size_t> end;
        for (size_t at = tail.size() >= END_RECORD ? tail.size() - END_RECORD + 1 : 0; at-- > 0;) {
            if (u32(tail, at) == END_SIGNATURE) {
                end = at;
                break;
            }
        }
        if (!end) throw AIOException(mFile + " is not a ZIP");
        const auto count = u16(tail, *end + 10);
        const auto directorySize = u32(tail, *end + 12);
        const auto directoryAt = u32(tail, *end + 16);
        if (directoryAt == ZIP64 || directorySize == ZIP64) throw AIOException(mFile + ": ZIP64 is not supported");

        const auto dir = readAt(in, directoryAt, directorySize);
        size_t at = 0;
        for (size_t i = 0; i < count; ++i) {
            if (u32(dir, at) != CENTRAL_SIGNATURE) throw AIOException(mFile + ": broken directory");
            const auto nameLength = u16(dir, at + 28);
            const auto next = at + CENTRAL_HEADER + nameLength + u16(dir, at + 30) + u16(dir, at + 32);
            if (at + CENTRAL_HEADER + nameLength > dir.size()) throw AIOException(mFile + ": broken directory");
            std::string name(dir.data() + at + CENTRAL_HEADER, nameLength);
            const Entry e {
                .localHeader = u32(dir, at + 42),
                .compressed = u32(dir, at + 20),
                .size = u32(dir, at + 24),
                .method = u16(dir, at + 10),
            };
            at = next;
            if (name.starts_with("./")) name.erase(0, 2);
            if (name.empty() || name.ends_with('/')) continue;   // a folder
            if (e.localHeader == ZIP64 || e.size == ZIP64 || e.compressed == ZIP64) {
                throw AIOException(mFile + ": ZIP64 entry " + AString(name) + " is not supported");
            }
            mEntries.emplace(std::move(name), e);
        }
    }

    /// The first `want` bytes of a deflated entry: the compressed data is read in chunks until they are there.
    AByteBuffer inflated(AFileInputStream& in, std::uint64_t data, const Entry& e, size_t want, AStringView path) const {
        constexpr size_t CHUNK = 256 * 1024;
        AByteBuffer out;
        out.resize(want);
        z_stream z {};
        if (inflateInit2(&z, -MAX_WBITS) != Z_OK) throw AIOException("inflateInit2 failed");
        struct End {
            z_stream& z;
            ~End() { inflateEnd(&z); }
        } guard { z };
        z.next_out = reinterpret_cast<Bytef*>(out.data());
        z.avail_out = uInt(want);
        std::uint64_t read = 0;
        while (z.avail_out > 0) {
            const auto chunk = readAt(in, data + read, size_t(std::min<std::uint64_t>(CHUNK, e.compressed - read)));
            if (chunk.size() == 0) break;
            read += chunk.size();
            z.next_in = reinterpret_cast<Bytef*>(const_cast<char*>(chunk.data()));
            z.avail_in = uInt(chunk.size());
            const auto r = inflate(&z, Z_NO_FLUSH);
            if (r == Z_STREAM_END) break;
            if (r != Z_OK && r != Z_BUF_ERROR) throw AIOException("{}: can't inflate {}: {}"_format(mFile, path, r));
        }
        out.resize(want - z.avail_out);
        return out;
    }
};

#if AUI_PLATFORM_EMSCRIPTEN

// clang-format off
EM_JS_DEPS(kn_packs, "$UTF8ToString");
EM_JS(int, kn_pack_loaded, (const char* name), { return Module.knPacks.loaded(UTF8ToString(name)) ? 1 : 0; });
EM_JS(int, kn_pack_contains, (const char* name, const char* path), {
    return Module.knPacks.contains(UTF8ToString(name), UTF8ToString(path)) ? 1 : 0;
});
EM_JS(void, kn_packs_set_extras, (int on), { Module.knPacks.setExtras(!!on); });
// clang-format on

/// A pack the page keeps in the browser's Cache Storage (web/pre.js). What it has is asked of the page; the files but
/// the art are in /kn/<name>/ of the in-memory file system, the art is read by the browser (kn/ImageCache.cpp).
class WebPack final : public Pack {
public:
    explicit WebPack(AString name) : mName(std::move(name)), mMemory(APath("/kn").file(mName)) {}

    bool contains(AStringView path) const override {
        return kn_pack_contains(mName.toStdString().c_str(), std::string(path).c_str()) != 0;
    }

    AByteBuffer read(AStringView path, AOptional<size_t> limit) const override { return mMemory.read(path, limit); }

    AString describe() const override { return mName + ".zip in the browser's cache"; }

private:
    AString mName;
    FolderPack mMemory;
};

#endif

/// The packs in the order a file is looked for: extras (if any) first.
struct Packs {
    _unique<Pack> extras;
    AVector<_unique<Pack>> data;
};

#ifdef KN_SOURCE_DATA_DIR
/// The folders of the source tree: extras/ next to data/, if the author has it.
void addSourceFolders(Packs& packs) {
    const APath data(KN_SOURCE_DATA_DIR);
    if (const auto extras = data.parent().file("extras"); extras.isDirectoryExists()) packs.extras = Pack::folder(extras);
    packs.data << Pack::folder(data);
}
#endif

#if !AUI_PLATFORM_EMSCRIPTEN
AOptional<_unique<Pack>> openZip(const APath& file) {
    if (!file.isRegularFileExists()) return std::nullopt;
    try {
        return Pack::zip(file);
    } catch (const AException& e) {
        ALogger::err(LOG_TAG) << "can't open " << file << ": " << e;
    }
    return std::nullopt;
}

void addZips(Packs& packs) {
    if (auto extras = openZip(AProcess::self()->getPathToExecutable().parent().file("extras.zip"))) {
        packs.extras = std::move(*extras);
    }
    for (const auto& file : dataZips()) {
        if (auto data = openZip(file)) packs.data << std::move(*data);
    }
}
#endif

Packs findPacks() {
    Packs packs;
#if AUI_PLATFORM_EMSCRIPTEN
    if (kn_pack_loaded("extras")) packs.extras = std::make_unique<WebPack>("extras");
    packs.data << std::make_unique<WebPack>("data");
#elif AUI_DEBUG && defined(KN_SOURCE_DATA_DIR)
    // KN_PACKS=1: what a Release build reads (after `cmake --build build -t kn_packs`)
    if (const char* zips = std::getenv("KN_PACKS"); zips && AStringView(zips) == "1") addZips(packs);
    else addSourceFolders(packs);
#else
    addZips(packs);
#ifdef KN_SOURCE_DATA_DIR
    if (packs.data.empty()) {
        ALogger::warn(LOG_TAG) << "no data-*.zip next to the executable, reading the source tree";
        addSourceFolders(packs);
    }
#endif
#endif
    if (packs.extras) ALogger::info(LOG_TAG) << "extras " << packs.extras->describe();
    for (const auto& p : packs.data) ALogger::info(LOG_TAG) << "pack " << p->describe();
    return packs;
}

const Packs& packs() {
    static const auto list = findPacks();
    return list;
}

std::atomic_bool gExtras = true;

/// The packs to look a file up in, in order, until `visit` returns a value.
template <typename F>
auto firstOf(F&& visit) -> decltype(visit(std::declval<const Pack&>())) {
    const auto& p = packs();
    if (p.extras && gExtras) {
        if (auto r = visit(*p.extras)) return r;
    }
    for (const auto& d : p.data) {
        if (auto r = visit(*d)) return r;
    }
    return {};
}

AByteBuffer readFrom(AStringView path, AOptional<size_t> limit) {
    auto bytes = firstOf([&](const Pack& p) -> AOptional<AByteBuffer> {
        if (!p.contains(path)) return std::nullopt;
        return p.read(path, limit);
    });
    if (!bytes) throw AIOException("no game file " + AString(path));
    return std::move(*bytes);
}

}   // namespace

#if !AUI_PLATFORM_EMSCRIPTEN
AVector<APath> dataZips() {
    AVector<APath> zips;
    for (const auto& file : AProcess::self()->getPathToExecutable().parent().listDir(AFileListFlags::REGULAR_FILES)) {
        if (const auto name = file.filename(); name.startsWith("data-") && name.endsWith(".zip")) zips << file;
    }
    std::sort(zips.begin(), zips.end());
    return zips;
}
#endif

_unique<Pack> Pack::folder(APath root) { return std::make_unique<FolderPack>(std::move(root)); }

_unique<Pack> Pack::zip(APath file) { return std::make_unique<ZipPack>(std::move(file)); }

AUrl url(AStringView path) {
    static const bool registered = [] {
        AUrl::registerResolver(SCHEME, [](const AUrl& u) -> _unique<IInputStream> {
            if (!exists(u.path())) return nullptr;
            return std::make_unique<AStrongByteBufferInputStream>(read(u.path()));
        });
        return true;
    }();
    (void) registered;
    return AUrl(SCHEME, AString(path));
}

bool exists(AStringView path) {
    return firstOf([&](const Pack& p) { return p.contains(path); });
}

bool hasExtras() { return packs().extras != nullptr; }

bool extrasEnabled() { return gExtras; }

void setExtras(bool on) {
    gExtras = on;
#if AUI_PLATFORM_EMSCRIPTEN
    kn_packs_set_extras(on);
#endif
}

AByteBuffer read(AStringView path) { return readFrom(path, std::nullopt); }

AByteBuffer head(AStringView path, size_t bytes) { return readFrom(path, bytes); }

}   // namespace kn::res
