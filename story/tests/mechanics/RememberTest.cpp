// 8.4 «Помнишь?» (06_finale/03_morning/Remember.cpp, EDITS.md «в 8й главе показываются кадры…»): every moment the two of them remember
// comes back in the montage with a frame of its own. The list of moments is read from the event headers, so a new ⭐
// choice with a moment and no frame in the montage fails here.
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/Registry.h>
#include <kn/Story.h>
#include <story/Entry.h>
#include <story/05_beforeparty/01_invitation/Parts.h>

#include <filesystem>
#include <fstream>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <string>

namespace {

namespace fs = std::filesystem;

fs::path repoRoot() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        if (fs::is_directory(p / "story" / "src" / "story" / "events")) return p;
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << "story/src/story/events not found above " << fs::current_path();
    return {};
}

/// The moments that an event remembered by Kuni or by him («Куни/Он это запомнит.») writes: `remembers = &kuni` or
/// `&he` with `moment = Moment::X` in one struct. Other people's memories (Irina's «пять минут») are theirs, not the porch's.
std::set<std::string> rememberedMoments() {
    static const std::regex ownerRe(R"(remembers\s*=\s*&(kuni|he)\b)");
    static const std::regex momentRe(R"(moment\s*=\s*Moment::(\w+))");
    std::set<std::string> out;
    for (const auto& file : fs::directory_iterator(repoRoot() / "story" / "src" / "story" / "events")) {
        std::ifstream in(file.path());
        std::string body;   // the struct being read: from `struct X {` to the `};` at the start of a line
        auto close = [&] {
            std::smatch moment;
            if (std::regex_search(body, ownerRe) && std::regex_search(body, moment, momentRe)) out.insert(moment[1]);
            body.clear();
        };
        for (std::string line; std::getline(in, line);) {
            if (line.starts_with("struct ")) body = line;
            else if (!body.empty()) body += "\n" + line;
            if (!body.empty() && (line.starts_with("};") || (line.starts_with("struct ") && line.ends_with("};")))) close();
        }
    }
    return out;
}

/// Moment names as written in the headers (events/Ledger.h `enum class Moment`), for the messages and the lookup.
std::map<std::string, story::Moment> momentsByName() {
    std::map<std::string, story::Moment> out;
    std::ifstream in(repoRoot() / "story" / "src" / "story" / "events" / "Ledger.h");
    static const std::regex valueRe(R"(^\s*([A-Z_]+),)");
    bool inside = false;
    int index = 0;
    for (std::string line; std::getline(in, line);) {
        if (line.starts_with("enum class Moment")) {
            inside = true;
            continue;
        }
        if (!inside) continue;
        if (line.starts_with("};")) break;
        std::smatch m;
        if (std::regex_search(line, m, valueRe)) out[m[1]] = story::Moment(index++);
    }
    return out;
}

kn::Scene<> runRemember(story::Ledger L) {   // by value: lives in the coroutine frame
    co_await story::c8Remember(L, story::world::care::Result {}, story::crisis::crisis::Result {});
    // the story reads on after the montage: a last frame alone on its page (a whole-page picture, its lines all at
    // once) is clicked through on the way, as in the game
    kn::page();
    co_await kn::narrate("…");
}

/// The art the montage shows (MONO frames only: the memories), and whether any of it is struck through.
struct Seen {
    std::set<AString> frames;
    std::set<AString> crossed;
};

Seen seen(story::Flags<story::Moment> moments) {
    story::Ledger L;
    L.moments = moments;
    Seen out;
    auto entry = [L]() -> kn::Scene<> { return runRemember(L); };
    kn::ExploreCheck check = [&](const kn::Director& d) -> AString {
        for (const auto& p : d.page().panels) {
            if (p.tone != kn::Tone::MONO || p.bg.empty()) continue;
            const bool crossed = std::ranges::find(p.fx, kn::Fx::CROSSED) != p.fx.end();
            (crossed ? out.crossed : out.frames).insert(p.bg);
        }
        return {};
    };
    auto r = kn::exploreCoverage(entry, check);
    for (const auto& e : r.errors) ADD_FAILURE() << e;
    return out;
}

}   // namespace

/// Each remembered moment brings a frame into the montage that no other moment brings: its own picture, not a shared one.
TEST(Remember, EveryRememberedMomentHasItsOwnFrame) {
    const auto names = momentsByName();
    const auto remembered = rememberedMoments();
    ASSERT_FALSE(remembered.empty());
    // the frames that come with no moment at all (the choker and «маме сказал» are also read from story::world::care::Result) are nobody's own
    const auto base = seen({}).frames;
    std::map<std::string, std::set<AString>> framesOf;
    for (const auto& [name, m] : names) {
        for (const auto& f : seen({ m }).frames) {
            if (!base.contains(f)) framesOf[name].insert(f);
        }
    }
    for (const auto& name : remembered) {
        ASSERT_TRUE(names.contains(name)) << name;
        const auto& own = framesOf[name];
        EXPECT_FALSE(own.empty()) << "Moment::" << name << " is remembered (`remembers` on its event) but «Помнишь?» "
                                  << "(06_finale/03_morning/Remember.cpp) shows no frame of it";
        for (const auto& frame : own) {
            for (const auto& [other, frames] : framesOf) {
                if (other == name) continue;
                EXPECT_FALSE(frames.contains(frame)) << "Moment::" << name << " and Moment::" << other << " share the frame " << frame;
            }
        }
    }
}

/// The montage ends with one frame of what did not happen, struck through (docs/MECHANICS.md §2), and only that one is.
TEST(Remember, OneUnchosenFrameIsStruckThrough) {
    using story::Moment;
    const auto kissed = seen({ Moment::PAPIK_GAVE_KUNI_HIS_SHIRT, Moment::PAPIK_KISSED_KUNIS_HEAD });
    EXPECT_FALSE(kissed.frames.empty());
    EXPECT_EQ(kissed.crossed.size(), 1u) << "the bowl he did not share comes back struck through";
    for (const auto& f : kissed.crossed) EXPECT_FALSE(kissed.frames.contains(f)) << f << ": what happened is not struck through";

    const auto notKissed = seen({ Moment::PAPIK_GAVE_KUNI_HIS_SHIRT });
    EXPECT_EQ(notKissed.crossed.size(), 1u);
    EXPECT_TRUE(notKissed.crossed.contains("01_meeting/04_dare/kiss_head")) << "the kiss he did not choose comes first";
}
