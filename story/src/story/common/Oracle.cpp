// Registry of the questions to the Oracle (Oracle.h). A deque keeps returned references valid while it grows.
#include "Oracle.h"

namespace story {

namespace {

std::deque<AString>& registry() {
    static std::deque<AString> questions;
    return questions;
}

}   // namespace

const AString& oracleQuestion(AString text) { return registry().emplace_back(std::move(text)); }

const std::deque<AString>& oracleQuestions() { return registry(); }

}   // namespace story
