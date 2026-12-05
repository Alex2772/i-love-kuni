#include "Registry.h"

#include <cstdio>
#include <cstdlib>
#include <deque>

namespace kn {

namespace {
// function-local statics: registration happens during static initialization of story TUs
std::map<AString, SceneFn, std::less<>>& sandboxMap() {
    static std::map<AString, SceneFn, std::less<>> m;
    return m;
}
std::map<AString, const Image*, std::less<>>& imageMap() {
    static std::map<AString, const Image*, std::less<>> m;
    return m;
}
std::deque<Image>& imageStorage() {
    static std::deque<Image> s;   // stable addresses
    return s;
}
}   // namespace

const std::map<AString, SceneFn, std::less<>>& sandboxes() { return sandboxMap(); }
const std::map<AString, const Image*, std::less<>>& images() { return imageMap(); }

namespace detail {

bool registerSandbox(AStringView name, SceneFn fn) {
    auto [it, inserted] = sandboxMap().emplace(AString(name), fn);
    if (!inserted && it->second != fn) {
        // static init: no logger yet, and a duplicate would make `game.jump` ambiguous
        std::fprintf(stderr, "kn: duplicate KN_SANDBOX(%.*s)\n", int(name.size()), name.data());
        std::abort();
    }
    return true;
}

const Image& registerImage(AStringView dir, AStringView name) {
    // Image::id is a view: the joined id lives in a deque (stable addresses) for the whole run. Same id from several
    // TUs is the same inline variable, so it is registered once.
    static std::deque<AString> ids;
    const auto& id = ids.emplace_back(AString(dir) + "/" + AString(name));
    auto& stored = imageStorage().emplace_back(Image { .id = id });
    imageMap().emplace(id, &stored);
    return stored;
}

}   // namespace detail

}   // namespace kn
