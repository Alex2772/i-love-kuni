#include "Paths.h"

#include <cstdlib>

#include <AUI/IO/AFileInputStream.h>
#include <AUI/IO/AFileOutputStream.h>
#include <AUI/Common/AByteBuffer.h>
#include <AUI/Platform/AProcess.h>

#if AUI_PLATFORM_EMSCRIPTEN
#include <emscripten.h>
#endif

namespace kn {

const APath& dataDir() {
#if AUI_PLATFORM_EMSCRIPTEN
    // packed into the .data file by --preload-file (CMakeLists.txt)
    static const APath dir = "/data";
#else
    static APath dir = [] {
        APath candidates[] = {
            AProcess::self()->getPathToExecutable().parent().file("data"),
#ifdef KN_SOURCE_DATA_DIR
            APath(KN_SOURCE_DATA_DIR),
#endif
        };
        for (const auto& c : candidates) {
            if (c.isDirectoryExists()) return c;
        }
        return candidates[0];
    }();
#endif
    return dir;
}

const APath& saveDir() {
#if AUI_PLATFORM_EMSCRIPTEN
    // IndexedDB, mounted and read before main() by web/pre.js
    static const APath dir = "/save";
#else
    static APath dir = [] {
        // KN_SAVE_DIR keeps test runs (aui-remote, agents) away from the player's real saves
        const char* overridden = std::getenv("KN_SAVE_DIR");
        auto d = overridden && *overridden ? APath(overridden) : APath::getDefaultPath(APath::APPDATA).file("i-love-kuni");
        d.makeDirs();
        return d;
    }();
#endif
    return dir;
}

AString readTextFile(const APath& path) {
    auto buffer = AByteBuffer::fromStream(AFileInputStream(path));
    return AString(buffer.data(), buffer.size());
}

void writeTextFile(const APath& path, const AString& text) {
    AFileOutputStream out(path);
    out.write(text.data(), text.size());
}

void persistSaves() {
#if AUI_PLATFORM_EMSCRIPTEN
    EM_ASM({ if (Module.knPersistSaves) Module.knPersistSaves(); });
#endif
}

}   // namespace kn
