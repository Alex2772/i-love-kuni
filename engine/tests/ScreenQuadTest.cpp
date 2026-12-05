// A screen set by its four corners (kn::screenCorners, `--edit`) is drawn through rectToQuad: the corners of the laid
// out rectangle must land exactly on the corners the author dragged, its middle where perspective puts it.
#include <gtest/gtest.h>

#include "kn/layout/ScreenQuad.h"

using namespace kn::layout;

namespace {

glm::vec2 project(const glm::mat4& m, glm::vec2 p) {
    const glm::vec4 r = m * glm::vec4(p, 0, 1);
    return glm::vec2(r) / r.w;
}

void expectNear(glm::vec2 a, glm::vec2 b) {
    EXPECT_NEAR(a.x, b.x, 1e-3f);
    EXPECT_NEAR(a.y, b.y, 1e-3f);
}

}   // namespace

TEST(ScreenQuad, CornersGoToCorners) {
    const Corners q { glm::vec2 { 110, 40 }, glm::vec2 { 300, 70 }, glm::vec2 { 280, 260 }, glm::vec2 { 90, 200 } };
    const glm::vec2 size { 200, 150 };
    const auto m = rectToQuad(size, q);
    expectNear(project(m, { 0, 0 }), q[0]);
    expectNear(project(m, { size.x, 0 }), q[1]);
    expectNear(project(m, size), q[2]);
    expectNear(project(m, { 0, size.y }), q[3]);
}

TEST(ScreenQuad, MiddleIsWhereTheDiagonalsCross) {
    // a trapezoid (a monitor seen from below): the middle of the screen is the crossing of the diagonals, not the
    // mean of the corners
    const Corners q { glm::vec2 { 0, 0 }, glm::vec2 { 100, 0 }, glm::vec2 { 80, 100 }, glm::vec2 { 20, 100 } };
    const auto m = rectToQuad({ 10, 10 }, q);
    // the diagonals (0,0)-(80,100) and (100,0)-(20,100) cross at x = 50, y = 100 * 50 / 90 ... by symmetry x = 50
    const glm::vec2 mid = project(m, { 5, 5 });
    EXPECT_NEAR(mid.x, 50.f, 1e-3f);
    const float t = mid.y / 100.f;   // on the first diagonal: x = 80 t
    EXPECT_NEAR(mid.x, 80.f * t, 1e-3f);
}

TEST(ScreenQuad, PlainRectangleIsAffine) {
    const auto q = turnedRect({ 50, 40 }, { 60, 20 }, 0);
    const auto m = rectToQuad({ 60, 20 }, q);
    expectNear(project(m, { 30, 10 }), { 50, 40 });
    EXPECT_NEAR((m * glm::vec4(17, 3, 0, 1)).w, 1.f, 1e-5f);
    expectNear(contentSize(q), { 60, 20 });
}

TEST(ScreenQuad, TurnedRectAndInside) {
    const auto q = turnedRect({ 0, 0 }, { 20, 10 }, 90);
    expectNear(q[0], { 5, -10 });   // the top-left corner of a rectangle turned clockwise by 90°
    EXPECT_TRUE(insideQuad(q, { 0, 0 }));
    EXPECT_TRUE(insideQuad(q, { 4, 9 }));
    EXPECT_FALSE(insideQuad(q, { 9, 4 }));
    expectNear(centerOf(q), { 0, 0 });
}
