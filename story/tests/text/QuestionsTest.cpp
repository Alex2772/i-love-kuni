// Yes/no questions read one way: no negation in them, so «да», «нет», sat or unsat can't be read as the opposite.
// The rule: docs/MECHANICS.md «Вопросы Оракулу и вопросы да/нет».
#include <gtest/gtest.h>

#include <kn/Director.h>
#include <kn/Registry.h>
#include <story/Entry.h>
#include <story/common/Oracle.h>

#include "infra/SharedWalk.h"

#include <set>

namespace {

/// Lowercase words of `text`: punctuation (ASCII and «»…—–) splits them.
std::vector<AString> words(const AString& text) {
    AString s = text.lowercase();
    for (const char* p : { "«", "»", "…", "—", "–", "“", "”", "„" }) s.replaceAll(p, " ");
    std::vector<AString> out;
    AString cur;
    for (char c : s) {
        auto u = static_cast<unsigned char>(c);
        if (u >= 0x80 || std::isalnum(u)) {
            cur += c;
        } else if (!cur.empty()) {
            out.push_back(std::move(cur));
            cur = {};
        }
    }
    if (!cur.empty()) out.push_back(std::move(cur));
    return out;
}

/// The negation word in `text`, or empty.
AString negation(const AString& text) {
    static const std::set<AString> NEG = {
        "не", "нет", "ни", "нельзя", "никто", "никого", "никому", "ничто", "ничего", "ничем", "никогда", "нигде",
        "никуда", "никак", "ничей", "ничья", "ничьё",
    };
    for (const auto& w : words(text)) {
        if (NEG.contains(w)) return w;
    }
    return {};
}

/// The question sentence of a line: from the previous sentence end up to its last «?».
AOptional<AString> lastQuestion(const AString& text) {
    auto q = text.rfind('?');
    if (q == AString::NPOS) return {};
    const std::string head(text.data(), q);
    size_t from = 0;
    for (const std::string end : { ".", "!", "?", "…", ":", "»", "«" }) {
        if (auto at = head.rfind(end); at != std::string::npos) from = std::max(from, at + end.size());
    }
    return AString(text.substr(from, q - from + 1));
}

}   // namespace

TEST(Questions, NegationDetector) {
    EXPECT_EQ(negation("Если я буду полезной, меня не выгонят."), "не");
    EXPECT_EQ(negation("«нет.»"), "нет");
    EXPECT_EQ(negation("Ни sat, ни unsat."), "ни");
    EXPECT_EQ(negation("Меня оставят, только если я буду полезной"), "");
    EXPECT_EQ(negation("Ненастье"), "");
    EXPECT_EQ(*lastQuestion("ты прочитал и не ответил. «спишь? я тоже нет». помнишь?"), " помнишь?");
}

/// Every slip for the Oracle (story::oracleQuestion) is affirmative.
TEST(Questions, OracleQuestionsAreAffirmative) {
    const auto& all = story::oracleQuestions();
    EXPECT_GE(all.size(), 5u) << "the Oracle scenes don't register their slips with story::oracleQuestion()";
    for (const auto& q : all) {
        EXPECT_EQ(negation(q), "") << "the Oracle question «" << q << "» has a negation: rephrase it affirmatively";
    }
}

namespace {

/// On a choice where the player answers «да»/«нет», the question just asked (the last «?» on the page) has no
/// negation: «ты не против?» — «нет» means «не против», and half the players read it the other way.
AString yesNoCheck(const kn::Director& d) {
    if (d.wait() != kn::Wait::CHOICE) return {};
    bool yesNo = false;
    for (const auto& o : d.options()) {
        auto w = words(o);
        if (!w.empty() && (w.front() == "да" || w.front() == "нет")) yesNo = true;
    }
    if (!yesNo) return {};
    AOptional<AString> question;
    for (const auto& p : d.page().panels) {
        for (const auto& b : p.bubbles) {
            if (auto q = lastQuestion(b.text)) question = q;
        }
    }
    if (!question) return {};
    if (auto n = negation(*question); !n.empty()) {
        return "yes/no question «" + *question + "» has «" + n + "»: rephrase it affirmatively";
    }
    return {};
}

void expectClean(const kn::ExploreReport& r, const AString& what) {
    for (const auto& e : r.errors) ADD_FAILURE() << what << ": " << e;
}

}   // namespace

const size_t YES_NO = walk::add("Questions.YesNoQuestionsAreAffirmative", [] { return kn::ExploreCheck(&yesNoCheck); });

TEST(Questions, YesNoQuestionsAreAffirmative) {
    for (const auto& [entry, r] : walk::reports(YES_NO)) expectClean(r, walk::what(entry));
}
