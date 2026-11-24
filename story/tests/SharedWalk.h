// One coverage walk of story::start() and every KN_SANDBOX for all the story tests that check what the player sees.
// The walk is the expensive part (seconds), a check is cheap: a dozen tests walking the story each on its own was most of
// the suite's time. A test registers its check with `walk::add` (a static initializer) and reads its reports with
// `walk::reports`; the walk runs once, on the first `reports` call, with the checks of the tests that --gtest_filter
// selected, on the entries they need.
#pragma once

#include <kn/Director.h>

#include <functional>
#include <utility>
#include <vector>

namespace walk {

/// Makes the check for one entry. A fresh object per entry, as each test used to pass a copy to its own walk; a check
/// that collects over all entries keeps its state behind a shared_ptr.
using Factory = std::function<kn::ExploreCheck()>;

/// Which entries the check runs on: "" is story::start(), otherwise the sandbox name.
using Where = std::function<bool(const AString& entry)>;
/// Every entry a reader can be in: story::start() and the sandboxes, but not the `debug_*` ones. Those chain scenes out of
/// story order for the author (gestures, minigames back to back), so a frame «repeats» across scenes and the credits come
/// mid-route; each scene they chain is walked by its own sandbox anyway.
inline bool everywhere(const AString& entry) { return !entry.startsWith("debug_"); }
inline bool startOnly(const AString& entry) { return entry.empty(); }

/// `test` is "Suite.Name" of the test that reads the reports: the check runs only when that test is selected.
size_t add(const char* test, Factory factory, Where where = everywhere);

/// For a test that needs the walk itself, no check: exceptions, branches that fall off the end, endings.
inline kn::ExploreCheck noCheck() { return {}; }

/// (entry, report) for every entry of `where` of check `id`; story::start() first, entry "".
using Reports = std::vector<std::pair<AString, kn::ExploreReport>>;
const Reports& reports(size_t id);

/// The tests whose check runs on the walk (not `noCheck`), in registration order. Each pays for a walk of its own and its
/// check, the expensive part of the suite: the test runner (TestMain.cpp) gives each one a process of its own.
std::vector<AString> checkedTests();

inline AString what(const AString& entry) { return entry.empty() ? AString("main story") : "sandbox " + entry; }

}   // namespace walk
