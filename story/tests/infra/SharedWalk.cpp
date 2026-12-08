#include "infra/SharedWalk.h"

#include <gtest/gtest.h>
#include <kn/Registry.h>
#include <story/Entry.h>

namespace walk {
namespace {

struct Check {
    const char* test;
    Factory factory;
    Where where;
};

std::vector<Check>& registry() {
    static std::vector<Check> r;
    return r;
}

bool selected(const char* test) {
    const auto* unit = testing::UnitTest::GetInstance();
    for (int s = 0; s < unit->total_test_suite_count(); ++s) {
        const auto* suite = unit->GetTestSuite(s);
        for (int t = 0; t < suite->total_test_count(); ++t) {
            const auto* info = suite->GetTestInfo(t);
            if (std::string(info->test_suite_name()) + "." + info->name() == test) return info->should_run();
        }
    }
    ADD_FAILURE() << "walk::add: no test " << test;
    return false;
}

std::vector<Reports> run() {
    const auto& checks = registry();
    std::vector<bool> on(checks.size());
    for (size_t c = 0; c < checks.size(); ++c) on[c] = selected(checks[c].test);
    std::vector<Reports> out(checks.size());
    auto walkEntry = [&](const AString& name, const kn::Director::Entry& entry) {
        std::vector<kn::ExploreCheck> fns;
        std::vector<size_t> ids;
        for (size_t c = 0; c < checks.size(); ++c) {
            if (!on[c] || !checks[c].where(name)) continue;
            fns.push_back(checks[c].factory());
            ids.push_back(c);
        }
        if (fns.empty()) return;
        auto r = kn::exploreCoverage(entry, fns);
        for (size_t i = 0; i < ids.size(); ++i) out[ids[i]].emplace_back(name, std::move(r[i]));
    };
    walkEntry("", &story::start);
    for (const auto& [name, fn] : kn::sandboxes()) walkEntry(name, fn);
    return out;
}

}   // namespace

size_t add(const char* test, Factory factory, Where where) {
    registry().push_back({ test, std::move(factory), std::move(where) });
    return registry().size() - 1;
}

std::vector<AString> checkedTests() {
    std::vector<AString> out;
    for (const auto& c : registry()) {
        const auto* fn = c.factory.target<kn::ExploreCheck (*)()>();
        if (!fn || *fn != &noCheck) out.push_back(c.test);
    }
    return out;
}

const Reports& reports(size_t id) {
    static const std::vector<Reports> all = run();
    return all.at(id);
}

}   // namespace walk
