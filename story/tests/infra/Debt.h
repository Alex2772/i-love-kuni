// The debt files of the story tests: the known cases a check still lets pass, one per line, `#` comments. They live in
// story/tests/debt/ and only shrink: fix a case, delete its line. A missing file is no debt, so a paid-off file is
// deleted, not left empty. What a line says (`file:line`, `<file> <count>`, an id) is the test's business.
#pragma once

#include <AUI/Common/AStringView.h>
#include <AUI/Common/AVector.h>
#include <AUI/IO/APath.h>

#include <fstream>
#include <string>

namespace debts {

/// A debt file as failure messages name it: story/tests/debt/<name>.
inline std::string shown(AStringView name) { return "story/tests/debt/" + std::string(name.bytes()); }

/// The debt file in the repo the tests run in.
inline APath path(AStringView name) {
    for (auto p = APath::workingDir();; p = p.parent()) {
        if ((p / "story" / "tests" / "debt").isDirectoryExists()) return p / "story" / "tests" / "debt" / name;
        if (p.parent() == p || p.empty()) return APath::workingDir() / name;
    }
}

/// Its entries: the lines that are neither empty nor `#` comments. A missing file is no debt.
inline AVector<std::string> entries(AStringView name) {
    std::ifstream f(path(name).toStdString());
    AVector<std::string> r;
    for (std::string l; std::getline(f, l);) {
        if (l.empty() || l[0] == '#') continue;
        r.push_back(std::move(l));
    }
    return r;
}

}   // namespace debts
