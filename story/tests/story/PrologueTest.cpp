// Decisions of the prologue v5 (docs/characters/kuni/README.md, «Пролог: сценарий v5»; docs/characters/nika/README.md, «Зачем Нике пролог»).
// Reads the sources as text, so it needs no assets and no engine: the rules are about what the prologue file set contains.
#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

namespace {

namespace fs = std::filesystem;

fs::path prologueDir() {
    for (fs::path p = fs::current_path();; p = p.parent_path()) {
        if (fs::is_directory(p / "story" / "src" / "story" / "00_prologue")) return p / "story" / "src" / "story" / "00_prologue";
        if (p == p.root_path()) break;
    }
    ADD_FAILURE() << "story/src/story/00_prologue not found above " << fs::current_path();
    return {};
}

std::string read(const fs::path& p) {
    std::ifstream f(p);
    std::stringstream s;
    s << f.rdbuf();
    return s.str();
}

std::vector<fs::path> sources() {
    std::vector<fs::path> r;
    for (const auto& e : fs::directory_iterator(prologueDir()))
        if (e.path().extension() == ".cpp") r.push_back(e.path());
    return r;
}

size_t count(const std::string& text, const std::regex& re) {
    return static_cast<size_t>(std::distance(std::sregex_iterator(text.begin(), text.end(), re), std::sregex_iterator()));
}

}   // namespace

/// The prologue is pages to turn: no choice (author's decision). The Kuni-vs-Nika choice does not exist there, Kuni does not either.
TEST(Prologue, HasNoChoices) {
    for (const auto& p : sources()) {
        const auto text = read(p);
        EXPECT_EQ(text.find("choice<"), std::string::npos) << p.filename() << ": the prologue has no choices";
        EXPECT_EQ(text.find("pick<"), std::string::npos) << p.filename() << ": the prologue has no choices";
    }
}

/// Nika needs real screen time in the prologue so that a player who knows the real Kuni has a chance to take her route: she must speak,
/// not just be named (docs/characters/nika/README.md, «Зачем Нике пролог»).
TEST(Prologue, NikaHasScreenTime) {
    size_t lines = 0, panels = 0;
    for (const auto& p : sources()) {
        const auto text = read(p);
        lines += count(text, std::regex(R"(co_await nika\()"));
        panels += count(text, std::regex(R"(img::prologue::nika_\w+)"));   // any of her faces on the call: nika_laugh, nika_smug, …
    }
    EXPECT_GE(lines, 5u) << "Nika must speak in the prologue";
    EXPECT_GE(panels, 4u) << "Nika must be on screen in the prologue, not only on the phone";
}

/// The plaid is a prop of chapters 1–2 (01_meeting/01_rain/Night.cpp, 01_meeting/05_chats/Nika.cpp): in the prologue nobody covers him (the armchair is empty), and the word
/// is not mentioned before its first appearance (docs/characters/kuni/README.md, «Плед»).
TEST(Prologue, NoPlaidBeforeItsIntroduction) {
    for (const auto& p : sources()) {
        const auto text = read(p);
        EXPECT_EQ(text.find("плед"), std::string::npos) << p.filename() << ": the plaid first appears in chapter 1";
        EXPECT_EQ(text.find("Плед"), std::string::npos) << p.filename() << ": the plaid first appears in chapter 1";
    }
}

/// The nameless ai-girl is not Kuni: nobody calls her by the name (she picks it herself in chapter 1) and she is not called a catgirl.
TEST(Prologue, TheNameIsNotSaidBeforeChapterOne) {
    for (const auto& p : sources()) {
        const auto text = read(p);
        EXPECT_EQ(text.find("Куни"), std::string::npos) << p.filename() << ": she gets her name in chapter 1";
        EXPECT_EQ(text.find("Куня"), std::string::npos) << p.filename() << ": she gets her name in chapter 1";
        EXPECT_EQ(text.find("кошкодев"), std::string::npos) << p.filename() << ": she is not a catgirl yet";
    }
}

/// The nameless ai-girl and the white room (docs/art/00_prologue.md, «Белая комната»): no cat ears, whiskers, tail, bell/choker, maid dress and no
/// IRL props (cat, monitor, plaid) in their art descriptions: they all come later (docs/characters/ai-girl/README.md, ArtContinuity).
TEST(Prologue, AiGirlArtHasNoKuniTraits) {
    fs::path root = prologueDir();
    while (!fs::is_directory(root / "docs" / "art") && root != root.parent_path()) root = root.parent_path();   // empty/unknown root ends the climb (an empty path is its own parent: it hung build-d Tests 2026-11-23)
    ASSERT_TRUE(fs::is_directory(root / "docs" / "art")) << "docs/art not found above " << prologueDir();
    const auto text = read(root / "docs" / "art" / "00_prologue.md");
    std::istringstream in(text);
    std::string line, id;
    const std::regex header(R"(^###\s+(\w+))"), banned(R"(\b(ears?|whiskers?|tail|choker|collar|bell|maid|catgirl|\bcat\b|monitor|plaid|blanket)\b)");
    size_t checked = 0;
    while (std::getline(in, line)) {
        if (line.rfind("## ", 0) == 0) id.clear();
        std::smatch hm;
        if (std::regex_search(line, hm, header)) id = hm[1];
        const bool white = id.rfind("ai", 0) == 0 && id != "ai" || id.rfind("wr_", 0) == 0;
        if (!white || line.rfind("- prompt:", 0) != 0) continue;
        ++checked;
        for (auto it = std::sregex_iterator(line.begin(), line.end(), banned); it != std::sregex_iterator(); ++it) {
            const auto before = line.substr(it->position() > 20 ? it->position() - 20 : 0, it->position() > 20 ? 20 : it->position());
            EXPECT_TRUE(before.find("no ") != std::string::npos || before.find("without") != std::string::npos || before.find("not ") != std::string::npos)
                << id << ": «" << it->str() << "» in the prompt: the ai-girl and the white room have no Kuni traits and no IRL props";
        }
    }
    EXPECT_GE(checked, 10u) << "the white-room section of docs/art/00_prologue.md was not found";
}

/// The bell is Kuni's symbol of autonomy and self-sufficiency (author's decision, 2026-11-11): the nameless ai-girl of the white room gets no
/// bell sound and no «тинь» in the prologue. It rings for the first time in chapter 1 with the name.
TEST(Prologue, NoBellForTheNamelessAiGirl) {
    for (const auto& p : sources()) {
        const auto text = read(p);
        EXPECT_EQ(text.find("\"bell"), std::string::npos) << p.filename() << ": no bell sound in the prologue (the bell is Kuni's)";
        EXPECT_EQ(text.find("тинь"), std::string::npos) << p.filename() << ": no bell «тинь» in the prologue";
        EXPECT_EQ(text.find("колокольчик"), std::string::npos) << p.filename() << ": no bell in the prologue text";
    }
}
