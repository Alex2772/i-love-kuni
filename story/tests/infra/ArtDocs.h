#pragma once
// docs/art follows the story tree (story/src/story/README.md): docs/art/03_memory/02_locked.md describes the pictures of
// story/src/story/03_memory/02_locked/, ids `03_memory/02_locked/<name>`, in code `img::locked::<name>` (the folder's
// slug, no number). Tests that read the docs or match `img::` in the sources go through here.
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <map>
#include <regex>
#include <string>
#include <vector>

namespace artdocs {

namespace fs = std::filesystem;

/// docs/art/**/*.md, README.md aside, sorted.
inline std::vector<fs::path> docs(const fs::path& root) {
    std::vector<fs::path> r;
    for (const auto& e : fs::recursive_directory_iterator(root / "docs" / "art")) {
        if (e.path().extension() == ".md" && e.path() != root / "docs" / "art" / "README.md") r.push_back(e.path());
    }
    std::sort(r.begin(), r.end());
    return r;
}

/// docs/art/03_memory/02_locked.md -> "03_memory/02_locked": the folder of its pictures, the prefix of their ids.
inline std::string folderOf(const fs::path& root, const fs::path& md) {
    return fs::relative(md, root / "docs" / "art").replace_extension().generic_string();
}

/// "03_memory/02_locked" -> "locked": the namespace of its pictures in code (`img::locked::key`).
inline std::string slugOf(const std::string& folder) {
    static const std::regex numbered(R"(^\d\d_)");
    return std::regex_replace(folder.substr(folder.rfind('/') + 1), numbered, "");
}

/// "locked" -> "03_memory/02_locked", for every doc.
inline const std::map<std::string, std::string>& folders(const fs::path& root) {
    static const auto r = [&] {
        std::map<std::string, std::string> m;
        for (const auto& md : docs(root)) {
            const auto folder = folderOf(root, md);
            m.emplace(slugOf(folder), folder);
        }
        return m;
    }();
    return r;
}

/// "ch6::delta_room" -> "delta::delta_room": the old names that story/src/story/images/*.h keep for Delta.cpp (the
/// author keeps that file as it is), `namespace story::img::ch6 { using ::story::img::delta::delta_room; }`.
inline const std::map<std::string, std::string>& aliases(const fs::path& root) {
    static const auto r = [&] {
        std::map<std::string, std::string> m;
        const auto dir = root / "story" / "src" / "story" / "images";
        if (!fs::is_directory(dir)) return m;
        static const std::regex ns(R"(namespace story::img::(\w+))"), use(R"(using ::story::img::(\w+)::(\w+);)");
        for (const auto& e : fs::directory_iterator(dir)) {
            std::ifstream f(e.path());
            const std::string text { std::istreambuf_iterator<char>(f), {} };
            std::smatch n;
            if (!std::regex_search(text, n, ns)) continue;
            for (std::sregex_iterator it(text.begin(), text.end(), use), end; it != end; ++it) {
                m.emplace(n[1].str() + "::" + (*it)[2].str(), (*it)[1].str() + "::" + (*it)[2].str());
            }
        }
        return m;
    }();
    return r;
}

/// `img::locked::key` (slug "locked", name "key") -> "03_memory/02_locked/key"; slug/name when no doc has that slug.
inline std::string idOf(const fs::path& root, std::string slug, const std::string& name) {
    if (const auto a = aliases(root).find(slug + "::" + name); a != aliases(root).end()) slug = a->second.substr(0, a->second.find("::"));
    const auto& f = folders(root);
    const auto it = f.find(slug);
    return (it == f.end() ? slug : it->second) + "/" + name;
}

/// "03_memory/02_locked/key" -> "locked::key", the way the sources name it.
inline std::string codeName(const std::string& id) {
    const auto slash = id.rfind('/');
    if (slash == std::string::npos) return id;
    return slugOf(id.substr(0, slash)) + "::" + id.substr(slash + 1);
}

}   // namespace artdocs
