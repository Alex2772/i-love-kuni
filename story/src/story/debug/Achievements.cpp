// Every achievement card one after another over the clock of «03:47» (kn::achievement, story/Achievements.h). A card is
// shown once per machine: run it with a fresh KN_SAVE_DIR. Not part of the story.
#include "story/Achievements.h"
#include "story/ch1/Scenes.h"

KN_SANDBOX(debug_achievements) {
    for (const auto& a : story::achievements::ALL) kn::achievement(a);
    co_await story::ch1Clock(story::ch1::MaidFree {});
}
