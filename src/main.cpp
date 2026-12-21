#include <AUI/Platform/Entry.h>
#include <AUI/Platform/AApplication.h>
#include <AUI/Platform/ARenderingContextOptions.h>
#include <AUI/Thread/AThread.h>

#include <chrono>
#include <kn/Lang.h>
#include <kn/Registry.h>
#include <kn/ui/GameWindow.h>
#include <kn/ui/PageDump.h>
#include <kn/ui/Remote.h>
#include <story/Achievements.h>
#include <story/Endings.h>
#include <story/Entry.h>

#include <Version.h>

#include <AUI/Json/AJson.h>
#include <iostream>

#if KN_HOT_RELOAD
#include <AUI/Remote/AHotCodeReload.h>
#endif

namespace {
/// `--lang en|ru`: the language of this run over the one of the settings (not stored).
AOptional<kn::Lang> langArg(const AStringVector& args) {
    auto it = std::find(args.begin(), args.end(), "--lang");
    if (it == args.end() || std::next(it) == args.end()) return std::nullopt;
    return kn::langFromString(*std::next(it));
}

/// `--dump-images`: ids of every KN_IMAGE as JSON, for tools/art/generate.py (prompts are in docs/art/*.md).
int dumpImages() {
    AJson::Array list;
    for (const auto& [id, img] : kn::images()) list.push_back(id);
    std::cout << AJson::toString(list) << std::endl;
    return 0;
}
}   // namespace

AUI_ENTRY {
    if (args.contains("--dump-images")) return dumpImages();
#if AUI_DEBUG
    // `--dump <dir>`: every page of the story as a PNG (kn/ui/PageDump.h)
    if (auto it = std::find(args.begin(), args.end(), "--dump"); it != args.end()) {
        if (std::next(it) == args.end()) {
            std::cerr << "usage: --dump <folder>" << std::endl;
            return 2;
        }
        // no vsync: a frame is not waited for, a page costs milliseconds instead of a monitor refresh
        ARenderingContextOptions::set({
          .initializationOrder { ARenderingContextOptions::OpenGL {} },
          .flags = ARenderContextFlags::NO_VSYNC,
        });
        // `--sandbox <name>`: walk one KN_SANDBOX instead of the whole story; `--choices 0,2,1`: one path through it
        kn::Director::Entry entry = &story::start;
        if (auto sb = std::find(args.begin(), args.end(), "--sandbox"); sb != args.end() && std::next(sb) != args.end()) {
            auto found = kn::sandboxes().find(*std::next(sb));
            if (found == kn::sandboxes().end()) {
                std::cerr << "no such sandbox: " << std::next(sb)->toStdString() << std::endl;
                return 2;
            }
            entry = found->second;
        }
        AOptional<std::vector<size_t>> route;
        if (auto ch = std::find(args.begin(), args.end(), "--choices"); ch != args.end() && std::next(ch) != args.end()) {
            route.emplace();
            for (const auto& part : std::next(ch)->split(',')) {
                if (!part.empty()) route->push_back(size_t(part.toInt().valueOr(0)));
            }
        } else if (args.contains("--sandbox")) {
            route.emplace();   // a sandbox is read along one path (first options) unless told otherwise
        }
        APath dir(*std::next(it));
        dir.makeDirs();
        dir = dir.absolute();
        auto window = _new<kn::GameWindow>(kn::GameConfig {
            .windowTitle = "I love Kuni (dump)",
            .entry = &story::start,
            .audio = false,
            .lang = langArg(args),
        });
        window->setSize({ 1000, 1560 });
        window->show();
        // a frame must exist before the first screenshot: the dump runs from the event loop
        AThread::main()->enqueue([window, dir, entry, route] {
            const int code = kn::dumpPages(*window, entry, dir, route);
            AApplication::inst().quit(code);
        });
        return 0;
    }
#endif
#if AUI_DEBUG
    // `--edit`: drag and resize panels and text boxes; the changes are written into the story sources
    const bool edit = args.contains("--edit");
#else
    if (args.contains("--edit")) {
        std::cerr << "--edit is available in Debug builds only" << std::endl;
        return 2;
    }
#endif
    auto window = _new<kn::GameWindow>(kn::GameConfig {
        .windowTitle = "I love Kuni",
        .menuTitle = "I ♥ KUNI",
        .menuSubtitle = std::chrono::high_resolution_clock::now().time_since_epoch().count() % 100 > 0 ? "манга-новелла об ИИ-кошкoдевочке" : "чё смотришь, б*я?",
        .menuVersion = "v{} · {}"_format(version::FULL, version::BUILD_TIME),
        .build = AString(version::FULL),
        .entry = &story::start,
        // «Расклад от Куни»: opens after the first reading in the story (kn::unlock("tarot")), none on a fresh machine
        .menuExtras = { { .unlock = "tarot", .label = "Расклад от Куни", .entry = "tarot_menu" } },
        .endings = { story::ENDINGS.begin(), story::ENDINGS.end() },
        .achievements = { story::achievements::ALL.begin(), story::achievements::ALL.end() },
        .machine = story::achievements::machine(),
        .contentWarning = "Игра содержит прямую наготу, мат, сцены курения, вспышки и внезапные звуки. Все персонажи взрослые.",
        .aiDisclosure = "В игре есть ассеты, созданные генеративным ИИ.",
        .lang = langArg(args),
    });
#if AUI_DEBUG
    if (edit) {
        window->setSize({ window->getWidth() * 3, window->getHeight() });   // room for the page, side panels and toolbar
        window->setEditMode(true);
    }
#endif
    kn::startRemoteDebug(window);
#if KN_HOT_RELOAD
    // a scene's object file rebuilt: its new code is linked in (CMakeLists.txt), the page is replayed with it, and the
    // drags `--edit` could not write before are written now
    AObject::connect(AHotCodeReload::inst().patchEnd, AUI_SLOT(window)::codeReloaded);
#endif
    window->show();
    // `--play <sandbox>`: straight into a sandbox (KN_SANDBOX), e.g. to profile the race: `perf record -- i_love_kuni --play inv4_race`
    if (auto it = std::find(args.begin(), args.end(), "--play"); it != args.end() && std::next(it) != args.end()) {
        if (!window->newGame(*std::next(it))) {
            std::cerr << "no sandbox " << *std::next(it) << std::endl;
            return 2;
        }
    }
    return 0;
}
// Kuni was here 😸
