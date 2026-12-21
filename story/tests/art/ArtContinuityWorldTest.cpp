// Art ↔ text continuity, the worlds and the twins (the rules in ArtContinuity.h): one page stays in one world, IRL
// pictures draw the IRL Papik, screens are big enough to read, the _pink/_conf twins exist and are declared, epilogues
// draw new frames.
#include <gtest/gtest.h>

#include "ArtContinuity.h"
#include "infra/ArtDocs.h"
#include "infra/Debt.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <map>
#include <optional>
#include <ranges>
#include <regex>
#include <set>
#include <string>
#include <vector>

using namespace art_continuity;

TEST(ArtContinuity, OnePageStaysInOneWorld) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const std::regex use(R"(img::(\w+)::(\w+))");
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp") continue;
        const auto lines = linesOf(e.path());
        std::string world, name;
        size_t at = 0;
        for (size_t i = 0; i < lines.size(); ++i) {
            if (lines[i].find("page();") != std::string::npos || lines[i].find("page(Transition::") != std::string::npos) world.clear();
            std::smatch m;
            if (lines[i].find("panel(") == std::string::npos || !std::regex_search(lines[i], m, use)) continue;
            auto a = art.find(m[1].str() + "::" + m[2].str());
            if (a == art.end() || a->second.world.empty()) continue;
            if (a->second.world == "both") {   // a world tear: the bridge, the next panel may be in either world
                world.clear();
                continue;
            }
            if (!world.empty() && world != a->second.world) {
                ADD_FAILURE() << e.path().string() << ":" << i + 1 << ": «" << m[2] << "» is drawn in the " << a->second.world
                              << " world, but «" << name << "» (line " << at + 1 << ") on the same page is " << world
                              << "; start a new page() or use the picture of the right world (docs/art `- world:`)";
            }
            world = a->second.world;
            name = m[2];
            at = i;
        }
    }
}

/// The party «четыре пары» happens once, in the real world (author 2026-11-13): every picture of its scenes is `world: irl`,
/// so Papik there is the IRL one (open black hoodie, white tank top, no glasses; IrlPicturesDrawTheIrlPapik checks the art).
TEST(ArtContinuity, FourCouplesPartyIsIrl) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const std::regex use(R"(img::(\w+)::(\w+))");
    for (const char* file : { "Party.cpp", "Balcony.cpp", "PartyYara.cpp", "YaraNight.cpp", "EpilogueJumpYara.cpp" }) {
        const auto path = sceneFile(root, file);
        const auto lines = linesOf(path);
        ASSERT_FALSE(lines.empty()) << path;
        for (size_t i = 0; i < lines.size(); ++i) {   // the film at home (Film.cpp) is not the party
            for (std::sregex_iterator m(lines[i].begin(), lines[i].end(), use), end; m != end; ++m) {
                std::string id = (*m)[2].str();
                if (id.ends_with("_pink")) id.resize(id.size() - 5);   // the twin is the same frame
                const auto a = art.find((*m)[1].str() + "::" + id);
                ASSERT_NE(a, art.end()) << path.string() << ":" << i + 1 << ": " << m->str() << " has no spec in docs/art";
                EXPECT_EQ(a->second.world, "irl") << path.string() << ":" << i + 1 << ": «" << (*m)[2] << "» at the «четыре пары» party must be an IRL picture";
            }
        }
    }
}

/// The Paw scenes stay in the mansion. The real-world cat and the shared fates are staged in Epilogues.cpp.
TEST(ArtContinuity, PawEpilogueStaysInTheMansion) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const auto path = sceneFile(root, "EpiloguePaw.cpp");
    const auto lines = linesOf(path);
    ASSERT_FALSE(lines.empty()) << path;
    const std::regex use(R"(img::(\w+)::(\w+))");
    for (const auto& line : lines) {
        std::smatch m;
        if (!std::regex_search(line, m, use)) continue;
        const auto key = m[1].str() + "::" + m[2].str();
        const auto a = art.find(key);
        ASSERT_NE(a, art.end()) << key;
        EXPECT_NE(a->second.world, "irl") << key;
        EXPECT_NE(a->second.world, "both") << key;
        EXPECT_FALSE(a->second.irlPapik) << key;
        EXPECT_FALSE(a->second.has.contains("oracle")) << key;
    }
}

/// Papik has two canons (docs/characters/owner/README.md «Не смешивать»): a picture of the real world shows the IRL one.
/// The party, the metro and Moscow drew the dream face, and readers took the IRL call for another man (n_jump_nika, n_baby).
TEST(ArtContinuity, IrlPicturesDrawTheIrlPapik) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const std::regex use(R"(img::(\w+)::(\w+))");
    std::set<std::string> used;
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp") continue;
        for (const auto& l : linesOf(e.path()))
            for (std::sregex_iterator m(l.begin(), l.end(), use), end; m != end; ++m) used.insert((*m)[1].str() + "::" + (*m)[2].str());
    }
    for (const auto& id : used) {
        auto a = art.find(id);
        if (a == art.end() || a->second.world != "irl") continue;
        // the dream face comes from its own spec, or from the edit source unless the edit brings the IRL reference
        bool dream = a->second.dreamPapik;
        for (auto s = a; !dream && !s->second.irlPapik && !s->second.editOf.empty();) {
            s = art.find(s->second.editOf);
            if (s == art.end()) break;
            dream = s->second.dreamPapik && !s->second.irlPapik;
        }
        EXPECT_FALSE(dream) << id << ": `- world: irl`, but drawn with the dream Papik (papik-dream*/{PAPIK}); use papik-irl-out.png / {PAPIK_IRL}";
    }
}

TEST(ArtContinuity, ScreenWithTextIsBigEnoughToRead) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const std::regex use(R"(img::(\w+)::(\w+))");
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp") continue;
        std::string bg;
        for (const auto& l : linesOf(e.path())) {
            std::smatch m;
            if (l.find("panel(") != std::string::npos && std::regex_search(l, m, use)) bg = m[1].str() + "::" + m[2].str();
            if (l.find("screen(") == std::string::npos || bg.empty()) continue;
            auto a = art.find(bg);
            if (a == art.end() || a->second.screenW == 0) continue;   // missing markup: VisibleTest reports it
            EXPECT_TRUE(a->second.screenW * a->second.screenH >= 0.012)
                << e.path().string() << ": screen() on «" << bg << "» whose `- screen:` is " << a->second.screenW << "x" << a->second.screenH
                << " of the picture: the text is unreadable, draw a close-up (docs/art/README.md «Экраны»)";
        }
    }
}

// docs/characters/kuni/README.md «Одежда по сценам»: in chapter 6 (v4: Kuni after the restart, polished) she wears the
// uniform all day, never his shirt (one more clue for `suspicion`); a picture of chapter 6 with the shirt on her would
// give the «convenient Kuni» away for free. Two exceptions are her own nights, «рубашка = она для себя»: 💀 DELta's night
// in her own room at the mirror (`delta_room`, `delta_unbutton` … `delta_hide`, author 2026-11-14) and 6.6 «Ночь», days
// after the Second: she comes to his bedroom in his shirt (`night_door` … `night_bell`, author 2026-12-14), with the
// sleepless hour before it in her own room (6.5в `night_awake` … `night_corridor`, Sleepless.cpp).
TEST(ArtContinuity, Ch6KuniNeverWearsTheShirt) {
    const auto root = repoRoot();
    const std::regex shirtOnHer(R"(KSHIRT|kuni-shirt|oversized (black )?(men's )?(black )?(button-up )?shirt)", std::regex::icase);
    const std::regex herOwnNight(
        R"(^### (delta_(room|mirror|unbutton|shirt_off|glance|reflection|look|hide)|night_(door|hand|bell|climb|neck|scratch|purr|awake|eyes|belly|wet|resolve|sit_up|corridor))\w*$)");
    int docs = 0;
    for (const auto& md : artdocs::docs(root)) {
        if (!artdocs::folderOf(root, md).starts_with("04_crisis/")) continue;
        ++docs;
        const auto lines = linesOf(md);
        bool alone = true;   // the head of the doc: notes taken over from other docs (inv3: the shirt night)
        for (size_t i = 0; i < lines.size(); ++i) {
            if (lines[i].starts_with("### ")) alone = std::regex_search(lines[i], herOwnNight);
            if (alone) continue;
            EXPECT_FALSE(std::regex_search(lines[i], shirtOnHer))
                << md.string() << ":" << i + 1 << ": in chapter 6 she never wears the shirt, only the uniform (docs/characters/kuni/README.md «Одежда по сценам»)";
        }
    }
    EXPECT_EQ(docs, 3) << "docs/art/04_crisis/*.md";
}

/// The twins a scene picks by hand (06_finale/03_morning/Porch.cpp, Final.cpp): `m_serious_name_pink_porch` is the pink
/// of `m_serious_name_porch`, `m_serious_name_conf_porch` its own look, `m_serious_name_conf_pink_porch` both — the tag
/// inside the name, where the engine's own `<id>_pink` / `<id>_conf` cannot stand (PinkTwinVersionsTest.cpp reads them so).
struct HandPickedTwins {
    std::set<std::string> pink;                 // the pink ones
    std::set<std::string> look;                 // the ones in her own look
    std::map<std::string, std::string> pinkOf;  // picture -> its hand-picked pink twin
    std::map<std::string, std::string> lookOf;  // picture -> its hand-picked own-look twin

    template <typename Art>
    explicit HandPickedTwins(const Art& art) {
        for (const auto& id : std::views::keys(art)) {
            if (const auto at = id.find("_pink_"); at != std::string::npos) {
                pink.insert(id);
                pinkOf.emplace(id.substr(0, at) + id.substr(at + 5), id);
            }
            if (const auto at = id.find("_conf_"); at != std::string::npos) {
                look.insert(id);
                lookOf.emplace(id.substr(0, at) + id.substr(at + 5), id);
            }
        }
    }
};

TEST(ArtContinuity, PinkHairTwinsExistAfterTheCabinet) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const HandPickedTwins twins(art);
    for (const auto& [id, a] : art) {
        // drawn for the chapters before the finale and shown again by it: «Помнишь?» memories, the 💀 morning's ch6 frames
        static const std::set<std::string> earlier = { "morning::laugh_together", "skull::curtsy", "skull::still_ear", "skull::towel_freeze" };
        if (earlier.contains(id)) continue;
        if (!afterCabinet(root, id) || !a.kuni || a.hairHidden || id.ends_with("_pink") || id.ends_with("_home")) continue;
        if (twins.pink.contains(id)) continue;   // it is a pink twin itself
        EXPECT_TRUE(art.contains(id + "_pink") || twins.pinkOf.contains(id))
            << "docs/art: «" << id << "» shows Kuni after the cabinet but has no «" << id
            << "_pink» twin (QA.md #1: the pink ends stay); add `### " << id.substr(id.find("::") + 2)
            << "_pink` (gen: edit) or mark `- hair: hidden`";
    }
}

/// A twin is picked by the engine only if its folder declares it (`KN_IMAGE(<id>_pink)` in Images.h): a drawn but undeclared
/// twin leaves her blue in a pink story («Домосед» 2026-12-06: k_hall_stairs_pink / k_hall_phone_pink were never shown).
TEST(ArtContinuity, DrawnTwinsAreDeclared) {
    const auto root = repoRoot();
    const std::regex twin(R"(^(\w+_(pink|conf|conf_pink|home))\.webp$)");
    for (const auto& e : fs::recursive_directory_iterator(root / "data" / "img")) {
        std::smatch m;
        const auto name = e.path().filename().string();
        if (!e.is_regular_file() || !std::regex_match(name, m, twin)) continue;
        const auto folder = fs::relative(e.path().parent_path(), root / "data" / "img");
        const auto header = root / "story" / "src" / "story" / folder / "Images.h";
        if (!fs::exists(header)) continue;
        bool declared = false;
        for (const auto& l : linesOf(header)) declared = declared || l.find("KN_IMAGE(" + m[1].str() + ")") != std::string::npos;
        EXPECT_TRUE(declared) << header.string() << ": data/img/" << folder.string() << "/" << name
                              << " is drawn but not declared: add `KN_IMAGE(" << m[1].str() << ");` or the engine never shows it";
    }
}

/// The scenes name only the plain picture; the engine picks the twin (events/KuniLook.cpp). A twin named in a scene would
/// show the pink ends or her own look on a road where she never chose them. The one place that names them: the cabinet,
/// where the hair is dyed before her answer.
TEST(ArtContinuity, ScenesNameNoTwin) {
    const auto root = repoRoot();
    for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src")) {
        if (e.path().extension() != ".cpp" || e.path().filename() == "Cabinet.cpp") continue;
        const auto lines = linesOf(e.path());
        for (size_t i = 0; i < lines.size(); ++i) {
            static const std::regex twin(R"(img::\w+::\w+_(pink|conf)\b)");
            if (std::smatch m; std::regex_search(lines[i], m, twin))
                ADD_FAILURE() << e.path().string() << ":" << i + 1 << ": «" << m.str() << "» is a twin: name the plain picture, "
                              << "the engine shows the twin after its event (events/KuniLook.cpp)";
        }
    }
}

/// kn::wear looks the twin up next to its picture: a twin without the plain picture is never shown.
TEST(ArtContinuity, EveryTwinHasItsPicture) {
    const auto art = readArt(repoRoot());
    for (const auto& [key, a] : art) {
        for (std::string_view suffix : { "_pink", "_conf" }) {
            if (!key.ends_with(suffix)) continue;
            const auto base = key.substr(0, key.size() - suffix.size());
            EXPECT_TRUE(art.contains(base)) << "«" << key << "» has no «" << base << "» to be the twin of";
        }
    }
}

TEST(ArtContinuity, ConfidentTwinsExistAfterTheReveal) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    const HandPickedTwins twins(art);
    // the scenes after «Утро» 8.1 (Quiet.cpp reveals the look; Remember.cpp is flashbacks to before it). The party is in
    // chapter 7 now, before the reveal (Friday.cpp)
    for (const char* f : { "Quiet", "Chats", "Clock", "Porch", "Name", "WhoAmI", "Final", "Epilogues", "EpiloguePaw", "EpilogueJumpNika",
                           "EpilogueJumpYara", "Stinger" }) {
        const auto path = sceneFile(root, std::string(f) + ".cpp");
        if (path.empty()) continue;   // Clock and WhoAmI are scenes inside Quiet.cpp and Name.cpp
        const auto lines = linesOf(path);
        for (size_t i = 0; i < lines.size(); ++i) {
            static const std::regex ref(R"(img::(\w+)::(\w+))");
            for (std::sregex_iterator m(lines[i].begin(), lines[i].end(), ref), end; m != end; ++m) {
                const std::string key = std::string((*m)[1]) + "::" + std::string((*m)[2]);
                if (key.ends_with("_pink") || key.ends_with("_conf") || key == "morning::conf_kitchen") continue;
                if (twins.look.contains(key)) continue;   // a hand-picked twin in her own look (`m_serious_name_conf_porch`)
                // These expressions are only used by fading(L), whose self is below the own-look threshold.
                if (std::string_view(f) == "Chats" && (key == "morning::kuni_chats_flat" ||
                    key == "morning::kuni_chats_flat_close" || key == "morning::kuni_chats_cold")) continue;
                const auto a = art.find(key);
                // Those close-ups show her sleeves and hands, so they also need the outfit variant.
                const bool chatHands = key == "morning::phone_her_hands_home" || key == "morning::yuki_voice" || key == "morning::itd_unread";
                if (a == art.end() || (!a->second.kuni && !chatHands) || a->second.outfitHidden) continue;
                EXPECT_TRUE(art.contains(key + "_conf") || twins.lookOf.contains(key))
                    << path.string() << ":" << i + 1 << ": «" << key << "» shows Kuni after the reveal of her own look (8.1) but has no «"
                    << key << "_conf» twin; add it (gen: edit, refs: 06_finale/03_morning/conf_kitchen) or mark `- outfit: hidden`";
            }
        }
    }
}

/// QA.md #2: the prologue is not in her world yet (the white room is the assistant's), and the move into her world is
/// shown, not implied: no Kuni picture before ch1 (she has no name, no body, no uniform yet), the white room soaks into
/// colour (`world_grows`) on the last page, and ch1 never calls the mansion a dream or a simulation.
TEST(ArtContinuity, PrologueBridgesIntoHerWorld) {
    const auto root = repoRoot();
    const auto art = readArt(root);
    bool bridge = false;
    static const std::regex ref(R"(img::(\w+)::(\w+))");
    for (const auto& e : fs::directory_iterator(root / "story" / "src" / "story" / "00_prologue")) {
        if (e.path().extension() != ".cpp") continue;
        const auto lines = linesOf(e.path());
        for (size_t i = 0; i < lines.size(); ++i) {
            for (std::sregex_iterator m(lines[i].begin(), lines[i].end(), ref), end; m != end; ++m) {
                const std::string key = std::string((*m)[1]) + "::" + std::string((*m)[2]);
                if (key == "prologue::world_grows") bridge = true;
                const auto a = art.find(key);
                EXPECT_FALSE(key.rfind("prologue::", 0) != 0 && a != art.end() && a->second.kuni)
                    << e.path().string() << ":" << i + 1 << ": «" << key << "» shows Kuni in the prologue, before she exists";
            }
        }
    }
    EXPECT_TRUE(bridge) << "the prologue must end on prologue::world_grows: the white room becoming her world";
    const std::regex str(R"re("((?:[^"\\]|\\.)*)")re");
    const std::regex bad(R"re(симуляц|\bсон\b|снится|приснил|проснулся в)re", std::regex::icase);
    for (const auto& e : fs::directory_iterator(root / "story" / "src" / "story" / "01_meeting" / "01_rain")) {
        if (e.path().extension() != ".cpp") continue;
        const auto lines = linesOf(e.path());
        for (size_t i = 0; i < lines.size(); ++i) {
            if (lines[i].find("//") == lines[i].find_first_not_of(' ')) continue;
            for (std::sregex_iterator it(lines[i].begin(), lines[i].end(), str), end; it != end; ++it) {
                const std::string text = (*it)[1];
                std::smatch m;
                EXPECT_FALSE(std::regex_search(text, m, bad))
                    << e.path().string() << ":" << i + 1 << ": «" << m.str() << "»: the mansion is her world, not a dream or a sim: " << text;
            }
        }
    }
}

/// An epilogue is a new time: it draws new frames, not a chapter's again. The 🪂 Nika epilogue reused the ch7 bridge
/// (wave s, both readers: «опять тот же мост — это флэшбек?»). Epilogue scenes are Epilogue*.cpp (the party is in
/// chapter 7 now, Friday.cpp); `phone_hand` (a hand with a phone, no face) and its day twin are inserts.
TEST(ArtContinuity, EpiloguesDrawNewFrames) {
    const auto root = repoRoot();
    const std::regex use(R"(img::\w+::(\w+))");
    const std::set<std::string> inserts = { "phone_hand", "phone_hand_day" };
    const auto epilogue = [](const fs::path& p) {
        const auto n = p.filename().string();
        return n.starts_with("Epilogue");
    };
    std::map<std::string, std::string> chapter;   // frame -> a chapter file that shows it
    // the old ch7: the finale and the endings
    std::vector<fs::path> files;
    for (const char* act : { "05_beforeparty", "06_finale", "99_endings" }) {
        for (const auto& e : fs::recursive_directory_iterator(root / "story" / "src" / "story" / act)) {
            if (e.path().extension() == ".cpp") files.push_back(e.path());
        }
    }
    for (const auto& path : files) {
        if (epilogue(path)) continue;
        for (const auto& l : linesOf(path))
            for (std::sregex_iterator m(l.begin(), l.end(), use), end; m != end; ++m) chapter.emplace((*m)[1], path.filename().string());
    }
    for (const auto& path : files) {
        if (!epilogue(path)) continue;
        const auto lines = linesOf(path);
        for (size_t i = 0; i < lines.size(); ++i)
            for (const auto& m : presentUses(lines[i])) {   // a montage() insert is a memory, not a frame drawn again
                if (m[1] == "prologue") continue;   // the opening again (the 💀 mirror: its lock screen a year later), not a flashback
                const auto c = chapter.find(m[2]);
                if (c == chapter.end() || inserts.count(c->first)) continue;
                ADD_FAILURE() << path.string() << ":" << i + 1 << ": «" << c->first << "» is a frame of " << c->second
                              << "; the epilogue repeats it (reads as a flashback): draw a new one";
            }
    }
}

/// The text says what is in the frame, and the frame has it. The picture is the last `img::` above the line in its
/// file (the panel the line stands on); a line inside a helper defined above every panel (no picture above) is skipped.
