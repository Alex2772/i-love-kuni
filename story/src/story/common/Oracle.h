#pragma once

/// Slips for the Oracle: every yes/no question to it (sat / unsat / silence) goes through oracleQuestion(), so the
/// story tests can read them all without walking the story.
#include <AUI/Common/AString.h>

#include <deque>

namespace story {

/**
 * @brief Registers the text of a question to the Oracle and returns it. Declare every one at namespace scope:
 * @code
 * const AString& Q_WARM = oracleQuestion("Существует стул, на котором тепло");
 * @endcode
 * @details The lamp answers «да» or «нет», so the question is affirmative: no «не», «нет», «ни». Otherwise the
 * answer reads both ways (unsat on «меня не выгонят» = «выгонят»?). docs/MECHANICS.md «Вопросы Оракулу»;
 * guarded by the test Story.OracleQuestionsAreAffirmative.
 */
const AString& oracleQuestion(AString text);

/// Every registered question, in registration order.
const std::deque<AString>& oracleQuestions();

}   // namespace story
