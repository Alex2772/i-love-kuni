#include "Callers.h"

#include <AUI/Platform/AStacktrace.h>

#include <atomic>
#include <cctype>
#include <map>
#include <mutex>
#include <unordered_map>

#include "kn/Scene.h"
#include "SourceText.h"

namespace kn::edit {

namespace {

std::atomic_bool gRecord = false;

/// `story::(anonymous namespace)::meiChat(float, float, kn::Screen, ...)` -> `meiChat`.
AString shortName(AStringView function) {
    std::string s(function.bytes());
    for (const std::string_view anon : { "(anonymous namespace)::", "{anonymous}::" }) {
        for (auto at = s.find(anon); at != std::string::npos; at = s.find(anon)) s.erase(at, anon.size());
    }
    if (auto paren = s.find('('); paren != std::string::npos) s.resize(paren);
    if (auto colons = s.rfind("::"); colons != std::string::npos) s.erase(0, colons + 2);
    return AString(s);
}

/// The body of a coroutine (a scene): its own call is a co_await, in CallStack::awaits.
bool isCoroutineBody(AStringView function) {
    return function.contains(".actor") || function.contains(".resume") || function.contains(".destroy");
}

/// The story files by their basename (a frame of the stack names only that).
const std::map<AString, std::vector<AString>>& storyFiles(const APath& root) {
    static std::mutex lock;
    static std::map<AString, std::map<AString, std::vector<AString>>> cache;   // root -> basename -> relative paths
    std::unique_lock guard(lock);
    auto [it, fresh] = cache.try_emplace(root);
    if (!fresh) return it->second;
    const auto prefix = AString(root).length() + 1;
    for (const auto& dir : { "story/src", "story/tests", "engine/src", "engine/tests" }) {
        const auto base = root / dir;
        if (!base.isDirectoryExists()) continue;
        for (const auto& f : base.listDir(AFileListFlags::REGULAR_FILES | AFileListFlags::RECURSIVE)) {
            it->second[f.filename()].push_back(AString(f).substr(prefix));
        }
    }
    return it->second;
}

/// The file of a frame: the one with this basename whose `line` calls `callee`.
AOptional<AString> fileOf(const APath& root, AStringView basename, int line, AStringView callee) {
    const auto& files = storyFiles(root);
    auto it = files.find(AString(basename));
    if (it == files.end()) return std::nullopt;
    if (it->second.size() == 1) return it->second.front();
    for (const auto& candidate : it->second) {
        const auto text = readText(root / candidate);
        if (!text) continue;
        for (int l = std::max(1, line - 8); l <= line; ++l) {
            if (lineOf(*text, l).contains(callee + "(")) return candidate;
        }
    }
    return std::nullopt;
}

/// "story/src/story/05_beforeparty/04_mei/Mei.cpp:122:7"
AOptional<CallSite> parseAwait(const AString& text) {
    const std::string& s = text;
    const auto c2 = s.rfind(':');
    if (c2 == std::string::npos || c2 == 0) return std::nullopt;
    const auto c1 = s.rfind(':', c2 - 1);
    if (c1 == std::string::npos) return std::nullopt;
    CallSite site { .file = AString(s.substr(0, c1)), .line = std::atoi(s.substr(c1 + 1, c2 - c1 - 1).c_str()),
                    .column = std::atoi(s.substr(c2 + 1).c_str()), .awaited = true };
    if (site.line <= 0) return std::nullopt;
    return site;
}

/// `Scene<> mirror() {`: the line of a definition, not of a call. Debug info names the body of a coroutine by its
/// function, without the `.actor` of the symbol, and puts its frame on the line that opens it.
bool definesIt(const AString& line, AStringView callee) {
    std::string s(line);
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back()))) s.pop_back();
    if (s.empty() || s.back() != '{' || !line.contains(AString(callee) + "(")) return false;
    for (const std::string_view statement : { "if", "for", "while", "switch", "co_", "return", "=" }) {
        if (s.find(statement) != std::string::npos) return false;
    }
    return true;
}

/// `line` (or a few above it: gcc gives the end of a call that spans lines) calls `callee`.
bool callsIt(const APath& file, int line, AStringView callee) {
    const auto text = readText(file);
    if (!text) return false;
    for (int l = line; l >= std::max(1, line - 8); --l) {
        const auto code = lineOf(*text, l);
        if (code.contains(AString(callee) + "(")) return !definesIt(code, callee);
    }
    return false;   // a frame of the scene machinery that debug info put on some line of the story
}

}   // namespace

AString repoPath(AStringView path) {
    std::string file(path.bytes());
    for (const char* root : { "/story/src/", "/engine/src/", "/engine/tests/", "/story/tests/", "/src/" }) {
        if (auto cut = file.find(root); cut != std::string::npos) {
            file = file.substr(cut + 1);
            break;
        }
    }
    return AString(file);
}

AString originOf(const std::source_location& where) {
    // every text box and panel of a playthrough asks: the path of a file is cut once (file_name() is a literal of the
    // binary, its address names the file)
    thread_local std::unordered_map<const char*, AString> files;
    auto [it, fresh] = files.try_emplace(where.file_name());
    if (fresh) it->second = repoPath(where.file_name()) + ":";
    return it->second + AString::number(int(where.line()));
}

void recordCallers(bool on) noexcept { gRecord = on; }
bool recordingCallers() noexcept { return gRecord; }

CallStack captureCallers() {
    CallStack stack;
    for (const auto& e : AStacktrace::capture(0, 32)) stack.frames.push_back(e.ptr());
    for (auto* scene = detail::gRunning; scene && scene->awaitedAt.line() != 0; scene = scene->parent) {
        stack.awaits.push_back(originOf(scene->awaitedAt) + ":" + AString::number(int(scene->awaitedAt.column())));
    }
    return stack;
}

std::vector<CallSite> callersOf(const CallStack& stack, const APath& root) {
    std::vector<CallSite> sites;
    if (!stack.frames.empty()) {
        // a return address is the instruction after the call: one byte back is the call, on its line
        AVector<AStacktrace::Entry> entries;
        for (void* ptr : stack.frames) entries << AStacktrace::Entry(static_cast<char*>(ptr) - 1);
        const AStacktrace trace(aui::range(entries.begin(), entries.end()));
        trace.resolveSymbolsIfNeeded();
        const auto& frames = trace.entries();
        auto name = [&](size_t i) { return frames[i].functionName().valueOr(""); };
        size_t i = 0;
        while (i < frames.size() && !name(i).startsWith("kn::panel(")) ++i;
        // frames[i + 1] made the panel; while it is a plain function, the frame above it is its call
        for (size_t k = i + 1; k + 1 < frames.size() && !isCoroutineBody(name(k)); ++k) {
            const auto& outer = frames[k + 1];
            const int line = int(outer.lineNumber().valueOr(0));
            const auto callee = shortName(name(k));
            auto file = outer.fileName() ? fileOf(root, *outer.fileName(), line, callee) : std::nullopt;
            if (!file || line <= 0 || file->startsWith("engine/src/")) break;   // the engine: not the story's call any more
            if (!callsIt(root / *file, line, callee)) break;
            sites.push_back({ .file = std::move(*file), .line = line, .callee = callee });
        }
    }
    for (const auto& a : stack.awaits) {
        if (auto site = parseAwait(a)) sites.push_back(std::move(*site));
    }
    return sites;
}

}   // namespace kn::edit
