#pragma once

/**
 * @file
 * @brief Sending a session to the server of the play statistics (docs/ANALYTICS.md «Протокол»).
 * @details Natively through aui.curl, in the browser through emscripten's fetch: the build of the web has no aui.curl.
 * Never blocks, never throws at the caller: a failed request is an empty answer, the game says nothing about it.
 */

#include <AUI/Common/AOptional.h>
#include <AUI/Common/AString.h>
#include <AUI/Thread/AFuture.h>

#include <string_view>

namespace kn::stats {

/// The build has the server and the key (`KN_STATS_URL`, `KN_STATS_KEY` in the environment of its configure). False:
/// no statistics at all, no check box, no offer at an ending, no «Глобальная статистика».
[[nodiscard]] bool available() noexcept;

/// The signature of a request body: hex HMAC-SHA256 under `key` (the build's one, shared with the server: the
/// `X-Kuni-Sig` header).
[[nodiscard]] AString signature(const AString& body, std::string_view key);

/// Where the sessions go: none if the build has no server (available()); `KN_STATS_URL` of the environment if it is set
/// (empty: nowhere); none for a test run (`KN_SAVE_DIR` is set: aui-remote, agents, the tests); otherwise the server of
/// the build.
[[nodiscard]] AOptional<AString> endpoint();

/// The address of the install check-in: `sessionUrl` with its last path segment (`session`) replaced by `checkin`; the
/// query and the fragment, if any, stay.
[[nodiscard]] AString checkinUrl(AStringView sessionUrl);

/// The body of an answer `200`; empty for any other answer or a network error (logged, never shown).
using Answer = AOptional<AString>;

/// POSTs `body` (signed) to `url`. The future never fails; its callbacks come on whatever thread finished the request.
[[nodiscard]] AFuture<Answer> post(const AString& url, AString body);

}   // namespace kn::stats
