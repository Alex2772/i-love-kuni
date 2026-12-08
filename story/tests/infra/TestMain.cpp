// main() of `Tests`: the suite spread over processes. One process took 5–6 minutes, one core busy: the shared story walk
// (SharedWalk.h) with every check on it, and the check of each test is what costs (the walk alone is ~15 s). The checks
// can't share one walk on threads: they keep state across the entries in statics, and they lay pages out with AFont,
// which is not thread-safe. So each process is the same `Tests` binary with a part of the tests, run just as it would be
// alone: same walk, same checks, same results, every process walks with its own checks.
//
// Units of the split: every test with a check on the walk (walk::checkedTests) on its own, and every other test with its
// suite (a suite shares statics: Endings walks the route sandboxes once for all its tests). The units are dealt over
// KN_TEST_THREADS processes (half the cores by default); each prints its output when it's done, then the summary.
// KN_TEST_THREADS=1, --gtest_list_tests, --gtest_output, --gtest_repeat, GTEST_TOTAL_SHARDS: one process as before.
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <AUI/Platform/AProcess.h>

#include "infra/SharedWalk.h"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <regex>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

namespace {

namespace fs = std::filesystem;

constexpr auto CHILD_ENV = "KN_TEST_SHARD";   // set in a child: it runs its tests itself

size_t threads() {
    if (const char* t = std::getenv("KN_TEST_THREADS")) return std::max(1, std::atoi(t));
    return std::max(1u, std::thread::hardware_concurrency() / 2);
}

bool split() {
    if (std::getenv(CHILD_ENV) || std::getenv("GTEST_TOTAL_SHARDS") || threads() < 2) return false;
    return !GTEST_FLAG_GET(list_tests) && GTEST_FLAG_GET(output).empty() && GTEST_FLAG_GET(repeat) == 1 &&
           GTEST_FLAG_GET(internal_run_death_test).empty();
}

std::string readFile(const fs::path& path) {
    std::ifstream f(path, std::ios::binary);
    std::ostringstream s;
    s << f.rdbuf();
    return s.str();
}

/// This binary, started again with `args` and its stdout and stderr in files of its own.
struct Child {
    _<AChildProcess> process;
    fs::path out, err;

    Child(const std::vector<std::string>& args, const std::string& tag) {
        const auto base = fs::temp_directory_path() / "kn-tests-{}-{}"_format(AProcess::self()->getPid(), tag).toStdString();
        out = fs::path(base).concat(".out");
        err = fs::path(base).concat(".err");
        AStringVector list;
        for (const auto& a : args) list << AString(a);
        process = AProcess::create({
            .executable = AProcess::self()->getPathToExecutable(),
            .args = AProcess::ArgStringList { .list = std::move(list) },
            .environment = { { CHILD_ENV, AString(tag) } },
            .stdOutFile = APath(out.string()),
            .stdErrFile = APath(err.string()),
        });
        process->run();
    }

    struct Done {
        int code;
        std::string out, err;
    };

    Done wait() {
        const int code = process->waitForExitCode();
        Done d { .code = code, .out = readFile(out), .err = readFile(err) };
        std::error_code ignored;
        fs::remove(out, ignored);
        fs::remove(err, ignored);
        return d;
    }
};

/// "Suite.Test" of every test the flags select, in gtest's order.
std::vector<std::string> selectedTests(const std::vector<std::string>& args) {
    auto listArgs = args;
    listArgs.push_back("--gtest_list_tests");
    const auto listed = Child(listArgs, "list").wait();
    static const std::regex SUITE_LINE(R"(^([A-Za-z_][\w/]*\.)(\s+#.*)?$)");
    static const std::regex TEST_LINE(R"(^  ([A-Za-z_][\w/]*)(\s+#.*)?$)");
    std::vector<std::string> out;
    std::string suite;
    std::istringstream lines(listed.out);
    for (std::string l; std::getline(lines, l);) {
        if (!l.empty() && l.back() == '\r') l.pop_back();
        std::smatch m;
        if (std::regex_match(l, m, SUITE_LINE)) suite = m[1];
        else if (std::regex_match(l, m, TEST_LINE) && !suite.empty()) out.push_back(suite + m[1].str());
    }
    return out;
}

/// What is dealt over the processes: tests with a check on the walk one by one, the other tests by suite.
struct Units {
    std::vector<std::string> walks;
    std::vector<std::vector<std::string>> suites;
};

Units unitsOf(const std::vector<std::string>& tests) {
    std::set<std::string> checked;
    for (const auto& t : walk::checkedTests()) checked.insert(t.toStdString());
    Units out;
    std::map<std::string, size_t> suiteUnit;
    for (const auto& t : tests) {
        if (checked.contains(t)) {
            out.walks.push_back(t);
            continue;
        }
        auto [it, fresh] = suiteUnit.try_emplace(t.substr(0, t.find('.')), out.suites.size());
        if (fresh) out.suites.emplace_back();
        out.suites[it->second].push_back(t);
    }
    return out;
}

/// The walks one per process; the suites the other way round, onto the processes with fewer walks.
std::vector<std::vector<std::string>> deal(const Units& units, size_t n) {
    std::vector<std::vector<std::string>> parts(n);
    for (size_t i = 0; i < units.walks.size(); ++i) parts[i % n].push_back(units.walks[i]);
    for (size_t i = 0; i < units.suites.size(); ++i) {
        auto& to = parts[n - 1 - i % n];
        to.insert(to.end(), units.suites[i].begin(), units.suites[i].end());
    }
    return parts;
}

struct Summary {
    size_t passed = 0;
    std::vector<std::string> failed;
};

/// gtest's own summary at the end of a child's output.
Summary summaryOf(const std::string& out) {
    static const std::regex PASSED(R"(^\[  PASSED  \] (\d+) tests?\.)");
    static const std::regex FAILED_LINE(R"(^\[  FAILED  \] (\S.*)$)");
    Summary s;
    bool list = false;
    std::istringstream lines(out);
    for (std::string l; std::getline(lines, l);) {
        if (!l.empty() && l.back() == '\r') l.pop_back();
        std::smatch m;
        if (std::regex_search(l, m, PASSED)) s.passed += std::stoul(m[1]);
        if (!std::regex_match(l, m, FAILED_LINE)) continue;
        const std::string what = m[1];
        if (what.find("listed below:") != std::string::npos) {
            list = true;
            continue;
        }
        if (list) s.failed.push_back(what);
    }
    return s;
}

/// Runs the selected tests in child processes; the exit code, or nothing when this process runs them itself.
AOptional<int> runSplit(const std::vector<std::string>& args) {
    if (!split()) return std::nullopt;
    const auto started = std::chrono::steady_clock::now();
    const auto tests = selectedTests(args);
    const auto units = unitsOf(tests);
    const size_t n = std::min(threads(), units.walks.size() + units.suites.size());
    if (n < 2) return std::nullopt;
    const auto parts = deal(units, n);

    std::cout << "[==========] " << tests.size() << " tests in " << n << " processes (KN_TEST_THREADS)" << std::endl;
    std::vector<std::string> own;   // the arguments but --gtest_filter, which each child gets its own
    std::copy_if(args.begin(), args.end(), std::back_inserter(own), [](const std::string& a) {
        return !a.starts_with("--gtest_filter");
    });
    std::vector<Child> children;
    for (size_t i = 0; i < n; ++i) {
        auto childArgs = own;
        std::string filter = "--gtest_filter=";
        for (const auto& t : parts[i]) filter += (filter.back() == '=' ? "" : ":") + t;
        childArgs.push_back(std::move(filter));
        children.emplace_back(childArgs, "{}of{}"_format(i + 1, n).toStdString());
    }

    Summary total;
    int code = 0;
    for (size_t i = 0; i < n; ++i) {
        auto done = children[i].wait();
        std::cout << "\n[----------] process " << (i + 1) << "/" << n << ": " << parts[i].size() << " tests\n"
                  << done.out << done.err << std::flush;
        auto s = summaryOf(done.out);
        if (done.code != 0 && s.failed.empty()) s.failed.push_back("process {}/{} exited with code {}"_format(i + 1, n, done.code).toStdString());
        if (done.code != 0) code = 1;
        total.passed += s.passed;
        total.failed.insert(total.failed.end(), s.failed.begin(), s.failed.end());
    }

    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - started);
    std::cout << "\n[==========] " << tests.size() << " tests ran in " << n << " processes. (" << ms.count()
              << " ms total)\n[  PASSED  ] " << total.passed << " tests.\n";
    if (!total.failed.empty()) {
        std::cout << "[  FAILED  ] " << total.failed.size() << " tests, listed below:\n";
        for (const auto& f : total.failed) std::cout << "[  FAILED  ] " << f << "\n";
    }
    std::cout << std::flush;
    return code;
}

}   // namespace

int main(int argc, char** argv) {
#if defined(__linux) && defined(AUI_CATCH_UNHANDLED)
    extern void aui_init_signal_handler();
    aui_init_signal_handler();
#endif
    const std::vector<std::string> args(argv + 1, argv + argc);   // before gtest takes its flags out of argv
    testing::InitGoogleMock(&argc, argv);
    if (auto code = runSplit(args)) {
        // no static destructors: AUI's IO thread still tears down the children's pipe watchers while exit() destroys
        // AFontManager etc., and the race corrupted the heap; abort's handler then hung in exit() (build-c, 2026-11-23)
        std::cout << std::flush;
        std::cerr << std::flush;
        std::_Exit(*code);
    }
    return RUN_ALL_TESTS();
}
