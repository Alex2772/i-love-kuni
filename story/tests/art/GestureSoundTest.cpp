// A gesture on the panel (kn::interact) sounds as the hand makes it: the spoon on the cup each half turn, the lever's
// clunk, the airbrush. The author asked for it (2026-11-20: «они всё-таки должны работать на иммерсивность»): a silent
// gesture is a bug, and its sound must be there in data/sound, or Audio drops it quietly («Audio: missing»).
#include <gtest/gtest.h>

#include <kn/Director.h>

#include "infra/SharedWalk.h"

#include <filesystem>
#include <map>
#include <memory>

namespace {

namespace fs = std::filesystem;

fs::path repoRoot() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        if (fs::is_directory(p / "docs") && fs::is_directory(p / "story" / "src")) return p;
        if (p == p.root_path()) return {};
    }
}

/// The options of the gesture's choice ("Жест: …" or the option it is one of) → its sound.
struct Sounds {
    std::shared_ptr<std::map<AString, kn::gesture::Sound>> found = std::make_shared<std::map<AString, kn::gesture::Sound>>();

    AString operator()(const kn::Director& d) const {
        const auto& interaction = d.choiceStyle().interact;
        if (!interaction) return {};
        const auto sound = kn::match(interaction->gesture, [](const auto& g) { return g.sound; });
        const auto& options = d.options();
        found->emplace(interaction->option < options.size() ? options[interaction->option] : AString("?"), sound);
        return {};
    }
};

Sounds& sounds() {
    static Sounds s;
    return s;
}

}   // namespace

const size_t GESTURE_SOUND = walk::add("Story.EveryGestureSounds", [] { return kn::ExploreCheck(sounds()); });

TEST(Story, EveryGestureSounds) {
    walk::reports(GESTURE_SOUND);
    const auto root = repoRoot();
    ASSERT_FALSE(root.empty());
    EXPECT_GE(sounds().found->size(), 10u) << "the walk met fewer gestures than the story has";
    for (const auto& [where, sound] : *sounds().found) {
        if (sound.takes.empty()) {
            ADD_FAILURE() << "«" << where << "»: the gesture makes no sound (gesture::*::sound)";
            continue;
        }
        for (const auto& take : sound.takes) {
            EXPECT_TRUE(fs::exists(root / "data" / "sound" / (take.toStdString() + ".ogg")))
                << "«" << where << "»: data/sound/" << take << ".ogg is not there (tools/music/render.py)";
        }
    }
}
