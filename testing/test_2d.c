#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "core/Vector2.h"
#include "geo/Ray2D.h"
#include "geo/Box2D.h"
#include "geo/Circle.h"

static int g_failures = 0;
static int g_total = 0;

static void section(const char* title) {
    printf("\n=== %s ===\n", title);
}

static void check_bool(const char* label, bool actual, bool expected) {
    ++g_total;
    printf("[%-48s] actual=%-5s expected=%-5s -> %s\n",
           label, actual ? "true" : "false", expected ? "true" : "false",
           (actual == expected) ? "OK" : "FAIL");
    if (actual != expected) ++g_failures;
}

static void check_vec2(const char* label, Vector2 actual, Vector2 expected, float eps) {
    ++g_total;
    bool ok = Vector2_EqualsApprox(actual, expected, eps);
    printf("[%-48s] ", label);
    Vector2_Print(actual);
    printf(" vs ");
    Vector2_Print(expected);
    printf(" -> %s\n", ok ? "OK" : "FAIL");
    if (!ok) ++g_failures;
}

static void check_float(const char* label, float actual, float expected, float eps) {
    ++g_total;
    bool ok = fabsf(actual - expected) <= eps;
    printf("[%-48s] actual=%.6f expected=%.6f -> %s\n",
           label, actual, expected, ok ? "OK" : "FAIL");
    if (!ok) ++g_failures;
}

static void check_box(const char* label, Box2D actual, Box2D expected, float eps) {
    ++g_total;
    bool ok = Box2D_EqualsApprox(actual, expected, eps);
    printf("[%-48s] ", label);
    Box2D_Print(actual);
    printf(" vs ");
    Box2D_Print(expected);
    printf(" -> %s\n", ok ? "OK" : "FAIL");
    if (!ok) ++g_failures;
}

static void check_circle(const char* label, Circle actual, Circle expected, float eps) {
    ++g_total;
    bool ok = Circle_EqualsApprox(actual, expected, eps);
    printf("[%-48s] ", label);
    Circle_Print(actual);
    printf(" vs ");
    Circle_Print(expected);
    printf(" -> %s\n", ok ? "OK" : "FAIL");
    if (!ok) ++g_failures;
}

static void check_ray(const char* label, Ray2D actual, Ray2D expected, float eps) {
    ++g_total;
    bool ok = Ray2D_EqualsApprox(actual, expected, eps);
    printf("[%-48s] ", label);
    Ray2D_Print(actual);
    printf(" vs ");
    Ray2D_Print(expected);
    printf(" -> %s\n", ok ? "OK" : "FAIL");
    if (!ok) ++g_failures;
}

static void debug_ray(const char* label, Ray2D ray) {
    printf("[%-48s] ", label);
    Ray2D_Print(ray);
    printf("\n");
}

static void debug_float(const char* label, float v) {
    printf("[%-48s] %.6f (not asserted)\n", label, v);
}

int main(void) {
    const float eps = 1e-4f;
    const float s2 = 0.70710678f;
    Vector2 zero = Vector2(0.0f, 0.0f);

    section("Box2D");

    Box2D box = Box2D_FromCenterExtents(Vector2(2.0f, 3.0f), Vector2(4.0f, 2.0f));
    check_vec2("Box2D min", box.min, Vector2(-2.0f, 1.0f), eps);
    check_vec2("Box2D max", box.max, Vector2(6.0f, 5.0f), eps);
    check_vec2("Box2D Center", Box2D_Center(box), Vector2(2.0f, 3.0f), eps);
    check_vec2("Box2D Extents", Box2D_Extents(box), Vector2(4.0f, 2.0f), eps);
    check_vec2("Box2D Size", Box2D_Size(box), Vector2(8.0f, 4.0f), eps);
    check_vec2("Box2D ClosestPoint", Box2D_ClosestPoint(box, Vector2(10.0f, -1.0f)), Vector2(6.0f, 1.0f), eps);
    check_bool("Box2D ContainsPoint inside", Box2D_ContainsPoint(box, Vector2(0.0f, 2.0f)), true);

    Box2D boxOverlap = Box2D_FromCenterSize(Vector2(7.0f, 3.0f), Vector2(4.0f, 2.0f));
    Box2D boxApart = Box2D_FromCenterSize(Vector2(20.0f, 3.0f), Vector2(2.0f, 2.0f));
    check_bool("Box2D Intersects overlapping", Box2D_IntersectsBox2D(box, boxOverlap), true);
    check_bool("Box2D Intersects apart", Box2D_IntersectsBox2D(box, boxApart), false);

    section("Box2D construction");

    Box2D created = Box2D_Create(Vector2(-1.0f, -2.0f), Vector2(3.0f, 4.0f));
    check_vec2("Create min", created.min, Vector2(-1.0f, -2.0f), eps);
    check_vec2("Create max", created.max, Vector2(3.0f, 4.0f), eps);
    check_vec2("Create Center", Box2D_Center(created), Vector2(1.0f, 1.0f), eps);
    check_vec2("Create Extents", Box2D_Extents(created), Vector2(2.0f, 3.0f), eps);
    check_vec2("Create Size", Box2D_Size(created), Vector2(4.0f, 6.0f), eps);

    Box2D fromSize = Box2D_FromCenterSize(Vector2(7.0f, 3.0f), Vector2(4.0f, 2.0f));
    check_vec2("FromCenterSize min", fromSize.min, Vector2(5.0f, 2.0f), eps);
    check_vec2("FromCenterSize max", fromSize.max, Vector2(9.0f, 4.0f), eps);
    check_vec2("FromCenterSize Center", Box2D_Center(fromSize), Vector2(7.0f, 3.0f), eps);
    check_vec2("FromCenterSize Size", Box2D_Size(fromSize), Vector2(4.0f, 2.0f), eps);
    check_vec2("FromCenterSize Extents", Box2D_Extents(fromSize), Vector2(2.0f, 1.0f), eps);
    check_box("FromCenterSize == FromCenterExtents", Box2D_FromCenterSize(Vector2(2.0f, 3.0f), Vector2(8.0f, 4.0f)), box, eps);
    check_box("FromCenterExtents zero extents", Box2D_FromCenterExtents(Vector2(1.0f, 1.0f), zero), Box2D_Create(Vector2(1.0f, 1.0f), Vector2(1.0f, 1.0f)), eps);
    check_vec2("Zero size box has zero Size", Box2D_Size(Box2D_FromCenterExtents(Vector2(1.0f, 1.0f), zero)), zero, eps);
    check_box("Create from Center/Extents roundtrip", Box2D_FromCenterExtents(Box2D_Center(created), Box2D_Extents(created)), created, eps);
    check_vec2("Size == 2 * Extents", Box2D_Size(box), Vector2_Scale(Box2D_Extents(box), 2.0f), eps);
    check_vec2("Center on origin box", Box2D_Center(Box2D_FromCenterExtents(zero, Vector2(3.0f, 3.0f))), zero, eps);

    section("Box2D ClosestPoint and ContainsPoint");

    check_vec2("ClosestPoint inside returns the point", Box2D_ClosestPoint(box, Vector2(0.0f, 2.0f)), Vector2(0.0f, 2.0f), eps);
    check_vec2("ClosestPoint above", Box2D_ClosestPoint(box, Vector2(3.0f, 10.0f)), Vector2(3.0f, 5.0f), eps);
    check_vec2("ClosestPoint left", Box2D_ClosestPoint(box, Vector2(-10.0f, 3.0f)), Vector2(-2.0f, 3.0f), eps);
    check_vec2("ClosestPoint below", Box2D_ClosestPoint(box, Vector2(2.0f, -4.0f)), Vector2(2.0f, 1.0f), eps);
    check_vec2("ClosestPoint right", Box2D_ClosestPoint(box, Vector2(20.0f, 4.0f)), Vector2(6.0f, 4.0f), eps);
    check_vec2("ClosestPoint top left corner", Box2D_ClosestPoint(box, Vector2(-9.0f, 9.0f)), Vector2(-2.0f, 5.0f), eps);
    check_vec2("ClosestPoint bottom right corner", Box2D_ClosestPoint(box, Vector2(9.0f, -9.0f)), Vector2(6.0f, 1.0f), eps);
    check_vec2("ClosestPoint on boundary", Box2D_ClosestPoint(box, Vector2(6.0f, 3.0f)), Vector2(6.0f, 3.0f), eps);
    check_vec2("ClosestPoint at center", Box2D_ClosestPoint(box, Vector2(2.0f, 3.0f)), Vector2(2.0f, 3.0f), eps);

    check_bool("ContainsPoint center", Box2D_ContainsPoint(box, Vector2(2.0f, 3.0f)), true);
    check_bool("ContainsPoint min corner", Box2D_ContainsPoint(box, Vector2(-2.0f, 1.0f)), true);
    check_bool("ContainsPoint max corner", Box2D_ContainsPoint(box, Vector2(6.0f, 5.0f)), true);
    check_bool("ContainsPoint on edge", Box2D_ContainsPoint(box, Vector2(2.0f, 5.0f)), true);
    check_bool("ContainsPoint just outside right", Box2D_ContainsPoint(box, Vector2(6.01f, 3.0f)), false);
    check_bool("ContainsPoint just outside left", Box2D_ContainsPoint(box, Vector2(-2.01f, 3.0f)), false);
    check_bool("ContainsPoint just below", Box2D_ContainsPoint(box, Vector2(2.0f, 0.99f)), false);
    check_bool("ContainsPoint just above", Box2D_ContainsPoint(box, Vector2(2.0f, 5.01f)), false);
    check_bool("ContainsPoint far away", Box2D_ContainsPoint(box, Vector2(100.0f, 100.0f)), false);
    check_bool("ContainsPoint origin of a box away", Box2D_ContainsPoint(box, zero), false);

    section("Box2D IntersectsBox2D");

    Box2D boxTouch = Box2D_FromCenterSize(Vector2(8.0f, 3.0f), Vector2(4.0f, 2.0f));
    Box2D boxInside = Box2D_FromCenterExtents(Vector2(2.0f, 3.0f), Vector2(1.0f, 1.0f));
    Box2D boxAbove = Box2D_FromCenterSize(Vector2(2.0f, 10.0f), Vector2(2.0f, 2.0f));
    Box2D boxDiagonal = Box2D_FromCenterSize(Vector2(10.0f, 10.0f), Vector2(2.0f, 2.0f));
    Box2D boxBig = Box2D_FromCenterExtents(Vector2(2.0f, 3.0f), Vector2(50.0f, 50.0f));
    check_bool("Intersects touching edge", Box2D_IntersectsBox2D(box, boxTouch), true);
    check_bool("Intersects contained box", Box2D_IntersectsBox2D(box, boxInside), true);
    check_bool("Intersects container box", Box2D_IntersectsBox2D(boxInside, box), true);
    check_bool("Intersects identical", Box2D_IntersectsBox2D(box, box), true);
    check_bool("Intersects separated on Y only", Box2D_IntersectsBox2D(box, boxAbove), false);
    check_bool("Intersects separated diagonally", Box2D_IntersectsBox2D(box, boxDiagonal), false);
    check_bool("Intersects huge box", Box2D_IntersectsBox2D(box, boxBig), true);
    check_bool("Intersects symmetric (overlap)", Box2D_IntersectsBox2D(boxOverlap, box), true);
    check_bool("Intersects symmetric (apart)", Box2D_IntersectsBox2D(boxApart, box), false);
    check_bool("Intersects symmetric (Y apart)", Box2D_IntersectsBox2D(boxAbove, box), false);
    check_bool("Intersects touching corner", Box2D_IntersectsBox2D(box, Box2D_Create(Vector2(6.0f, 5.0f), Vector2(8.0f, 7.0f))), true);
    check_bool("Intersects just past corner", Box2D_IntersectsBox2D(box, Box2D_Create(Vector2(6.1f, 5.1f), Vector2(8.0f, 7.0f))), false);

    section("Box2D Merge and ExpandPoint");

    check_box("Merge with far box", Box2D_Merge(box, boxApart), Box2D_Create(Vector2(-2.0f, 1.0f), Vector2(21.0f, 5.0f)),eps);
    check_box("Merge symmetric", Box2D_Merge(boxApart, box), Box2D_Merge(box, boxApart), eps);
    check_box("Merge with itself", Box2D_Merge(box, box), box, eps);
    check_box("Merge with contained box", Box2D_Merge(box, boxInside), box, eps);
    check_box("Merge overlapping", Box2D_Merge(box, boxOverlap), Box2D_Create(Vector2(-2.0f, 1.0f), Vector2(9.0f, 5.0f)), eps);
    check_box("Merge diagonal", Box2D_Merge(box, boxDiagonal), Box2D_Create(Vector2(-2.0f, 1.0f), Vector2(11.0f, 11.0f)), eps);
    check_bool("Merge contains both boxes", Box2D_ContainsPoint(Box2D_Merge(box, boxApart), boxApart.max) && Box2D_ContainsPoint(Box2D_Merge(box, boxApart), box.min), true);

    check_box("ExpandPoint outside", Box2D_ExpandPoint(box, Vector2(10.0f, -3.0f)), Box2D_Create(Vector2(-2.0f, -3.0f), Vector2(10.0f, 5.0f)), eps);
    check_box("ExpandPoint inside is unchanged", Box2D_ExpandPoint(box, Vector2(1.0f, 2.0f)), box, eps);
    check_box("ExpandPoint left", Box2D_ExpandPoint(box, Vector2(-5.0f, 3.0f)), Box2D_Create(Vector2(-5.0f, 1.0f), Vector2(6.0f, 5.0f)), eps);
    check_box("ExpandPoint on boundary is unchanged", Box2D_ExpandPoint(box, Vector2(6.0f, 5.0f)), box, eps);
    check_bool("ExpandPoint then ContainsPoint", Box2D_ContainsPoint(Box2D_ExpandPoint(box, Vector2(30.0f, 30.0f)), Vector2(30.0f, 30.0f)), true);
    check_box("ExpandPoint twice", Box2D_ExpandPoint(Box2D_ExpandPoint(box, Vector2(10.0f, 5.0f)), Vector2(-5.0f, -5.0f)), Box2D_Create(Vector2(-5.0f, -5.0f), Vector2(10.0f, 5.0f)), eps);

    section("Box2D EqualsApprox");

    check_bool("EqualsApprox same", Box2D_EqualsApprox(box, box, 0.0f), true);
    check_bool("EqualsApprox different", Box2D_EqualsApprox(box, boxApart, eps), false);
    check_bool("EqualsApprox within epsilon", Box2D_EqualsApprox(box, Box2D_Create(Vector2(-2.00005f, 1.0f), Vector2(6.0f, 5.00005f)), eps), true);
    check_bool("EqualsApprox outside epsilon", Box2D_EqualsApprox(box, Box2D_Create(Vector2(-2.1f, 1.0f), Vector2(6.0f, 5.0f)), eps), false);
    check_bool("EqualsApprox max differs", Box2D_EqualsApprox(box, Box2D_Create(Vector2(-2.0f, 1.0f), Vector2(6.0f, 6.0f)), eps), false);
    check_bool("EqualsApprox large epsilon", Box2D_EqualsApprox(box, boxOverlap, 100.0f), true);

    section("Circle");

    Circle c = Circle_Create(Vector2(0.0f, 0.0f), 5.0f);
    check_bool("Circle ContainsPoint inside", Circle_ContainsPoint(c, Vector2(3.0f, 4.0f)), true);
    check_bool("Circle ContainsPoint outside", Circle_ContainsPoint(c, Vector2(4.0f, 4.0f)), false);
    check_vec2("Circle ClosestPoint outside", Circle_ClosestPoint(c, Vector2(10.0f, 0.0f)), Vector2(5.0f, 0.0f), eps);

    Circle cTouch = Circle_Create(Vector2(8.0f, 0.0f), 3.0f);
    Circle cFar = Circle_Create(Vector2(12.0f, 0.0f), 3.0f);
    check_bool("Circle IntersectsCircle touching", Circle_IntersectsCircle(c, cTouch), true);
    check_bool("Circle IntersectsCircle far", Circle_IntersectsCircle(c, cFar), false);

    Box2D boxHitCircle = Box2D_FromCenterExtents(Vector2(6.0f, 0.0f), Vector2(1.0f, 1.0f));
    check_bool("Circle IntersectsBox2D touching", Circle_IntersectsBox2D(c, boxHitCircle), true);

    Circle merged = Circle_Merge(Circle_Create(Vector2(0.0f, 0.0f), 2.0f), Circle_Create(Vector2(6.0f, 0.0f), 2.0f));
    check_vec2("Circle_Merge center", merged.center, Vector2(3.0f, 0.0f), eps);
    check_float("Circle_Merge radius", merged.radius, 5.0f, eps);

    section("Circle construction and ContainsPoint");

    Circle offset = Circle_Create(Vector2(2.0f, -3.0f), 1.5f);
    check_vec2("Create center", offset.center, Vector2(2.0f, -3.0f), eps);
    check_float("Create radius", offset.radius, 1.5f, eps);
    check_bool("ContainsPoint center", Circle_ContainsPoint(c, zero), true);
    check_bool("ContainsPoint on boundary (axis)", Circle_ContainsPoint(c, Vector2(5.0f, 0.0f)), true);
    check_bool("ContainsPoint on boundary (negative axis)", Circle_ContainsPoint(c, Vector2(0.0f, -5.0f)), true);
    check_bool("ContainsPoint just outside", Circle_ContainsPoint(c, Vector2(0.0f, 5.01f)), false);
    check_bool("ContainsPoint negative quadrant", Circle_ContainsPoint(c, Vector2(-3.0f, -4.0f)), true);
    check_bool("ContainsPoint far", Circle_ContainsPoint(c, Vector2(100.0f, 100.0f)), false);
    check_bool("ContainsPoint offset circle inside", Circle_ContainsPoint(offset, Vector2(2.5f, -3.5f)), true);
    check_bool("ContainsPoint offset circle outside", Circle_ContainsPoint(offset, Vector2(4.0f, -3.0f)), false);
    check_bool("ContainsPoint offset circle origin", Circle_ContainsPoint(offset, zero), false);

    section("Circle ClosestPoint");

    check_vec2("ClosestPoint above", Circle_ClosestPoint(c, Vector2(0.0f, 10.0f)), Vector2(0.0f, 5.0f), eps);
    check_vec2("ClosestPoint left", Circle_ClosestPoint(c, Vector2(-10.0f, 0.0f)), Vector2(-5.0f, 0.0f), eps);
    check_vec2("ClosestPoint inside returns the point", Circle_ClosestPoint(c, Vector2(1.0f, 1.0f)), Vector2(1.0f, 1.0f), eps);
    check_vec2("ClosestPoint at center", Circle_ClosestPoint(c, zero), zero, eps);
    check_vec2("ClosestPoint diagonal", Circle_ClosestPoint(c, Vector2(10.0f, 10.0f)), Vector2(5.0f * s2, 5.0f * s2), eps);
    check_vec2("ClosestPoint on boundary", Circle_ClosestPoint(c, Vector2(0.0f, 5.0f)), Vector2(0.0f, 5.0f), eps);
    check_vec2("ClosestPoint offset circle", Circle_ClosestPoint(offset, Vector2(2.0f, 10.0f)), Vector2(2.0f, -1.5f), eps);
    check_float("ClosestPoint outside lies on the circle", Vector2_Distance(Circle_ClosestPoint(c, Vector2(7.0f, 24.0f)), c.center), 5.0f, eps);

    section("Circle IntersectsCircle");

    check_bool("Circles overlapping", Circle_IntersectsCircle(c, Circle_Create(Vector2(4.0f, 0.0f), 3.0f)), true);
    check_bool("Circles contained", Circle_IntersectsCircle(c, Circle_Create(Vector2(1.0f, 0.0f), 1.0f)), true);
    check_bool("Circles container", Circle_IntersectsCircle(Circle_Create(Vector2(1.0f, 0.0f), 1.0f), c), true);
    check_bool("Circles identical", Circle_IntersectsCircle(c, c), true);
    check_bool("Circles internal tangent", Circle_IntersectsCircle(c, Circle_Create(Vector2(3.0f, 0.0f), 2.0f)), true);
    check_bool("Circles concentric", Circle_IntersectsCircle(c, Circle_Create(zero, 1.0f)), true);
    check_bool("Circles just apart", Circle_IntersectsCircle(c, Circle_Create(Vector2(8.1f, 0.0f), 3.0f)), false);
    check_bool("Circles apart diagonally", Circle_IntersectsCircle(c, Circle_Create(Vector2(10.0f, 10.0f), 2.0f)), false);
    check_bool("Circles symmetric (touching)", Circle_IntersectsCircle(cTouch, c), true);
    check_bool("Circles symmetric (far)", Circle_IntersectsCircle(cFar, c), false);

    section("Circle IntersectsBox2D");

    Box2D boxMiss = Box2D_FromCenterExtents(Vector2(7.0f, 0.0f), Vector2(1.0f, 1.0f));
    Box2D boxCornerHit = Box2D_FromCenterExtents(Vector2(4.5f, 4.5f), Vector2(1.5f, 1.5f));
    Box2D boxCornerMiss = Box2D_FromCenterExtents(Vector2(5.0f, 5.0f), Vector2(1.0f, 1.0f));
    Box2D boxAroundCenter = Box2D_FromCenterExtents(zero, Vector2(1.0f, 1.0f));
    Box2D boxContainsCircle = Box2D_FromCenterExtents(zero, Vector2(10.0f, 10.0f));
    Box2D boxInsideCircle = Box2D_FromCenterExtents(Vector2(1.0f, 1.0f), Vector2(1.0f, 1.0f));
    check_bool("Box left of circle gap", Circle_IntersectsBox2D(c, boxMiss), false);
    check_bool("Box corner inside circle", Circle_IntersectsBox2D(c, boxCornerHit), true);
    check_bool("Box corner outside circle", Circle_IntersectsBox2D(c, boxCornerMiss), false);
    check_bool("Circle center inside box", Circle_IntersectsBox2D(c, boxAroundCenter), true);
    check_bool("Box contains circle", Circle_IntersectsBox2D(c, boxContainsCircle), true);
    check_bool("Box inside circle", Circle_IntersectsBox2D(c, boxInsideCircle), true);
    check_bool("Box touching circle (given)", Circle_IntersectsBox2D(c, boxHitCircle), true);
    check_bool("Box above circle", Circle_IntersectsBox2D(c, Box2D_FromCenterExtents(Vector2(0.0f, 9.0f), Vector2(2.0f, 1.0f))), false);
    check_bool("Box below circle touching", Circle_IntersectsBox2D(c, Box2D_FromCenterExtents(Vector2(0.0f, -6.0f), Vector2(2.0f, 1.0f))), true);
    check_bool("Box2D_IntersectsCircle overlap", Box2D_IntersectsCircle(c, boxCornerHit), true);
    check_bool("Box2D_IntersectsCircle miss", Box2D_IntersectsCircle(c, boxCornerMiss), false);
    check_bool("Box2D_IntersectsCircle contained", Box2D_IntersectsCircle(c, boxContainsCircle), true);
    check_bool("Box2D_IntersectsCircle matches Circle version", Box2D_IntersectsCircle(c, boxMiss), Circle_IntersectsBox2D(c, boxMiss));
    check_bool("Offset circle vs box", Circle_IntersectsBox2D(offset, Box2D_FromCenterExtents(Vector2(2.0f, -3.0f), Vector2(0.1f, 0.1f))), true);

    section("Circle Merge");

    check_circle("Merge disjoint equal circles", Circle_Merge(Circle_Create(zero, 2.0f), Circle_Create(Vector2(6.0f, 0.0f), 2.0f)), Circle_Create(Vector2(3.0f, 0.0f), 5.0f), eps);
    check_circle("Merge different radii", Circle_Merge(Circle_Create(zero, 1.0f), Circle_Create(Vector2(10.0f, 0.0f), 3.0f)), Circle_Create(Vector2(6.0f, 0.0f), 7.0f), eps);
    check_circle("Merge symmetric", Circle_Merge(Circle_Create(Vector2(10.0f, 0.0f), 3.0f), Circle_Create(zero, 1.0f)), Circle_Merge(Circle_Create(zero, 1.0f), Circle_Create(Vector2(10.0f, 0.0f), 3.0f)), eps);
    check_circle("Merge contained circle", Circle_Merge(c, Circle_Create(Vector2(1.0f, 0.0f), 1.0f)), c, eps);
    check_circle("Merge container circle", Circle_Merge(Circle_Create(Vector2(1.0f, 0.0f), 1.0f), c), c, eps);
    check_circle("Merge identical", Circle_Merge(c, c), c, eps);
    check_circle("Merge vertical", Circle_Merge(Circle_Create(zero, 1.0f), Circle_Create(Vector2(0.0f, 8.0f), 1.0f)), Circle_Create(Vector2(0.0f, 4.0f), 5.0f), eps);
    check_circle("Merge diagonal", Circle_Merge(Circle_Create(zero, 1.0f), Circle_Create(Vector2(3.0f, 4.0f), 1.0f)), Circle_Create(Vector2(1.5f, 2.0f), 3.5f), eps);
    check_bool("Merge contains both centers", Circle_ContainsPoint(Circle_Merge(cTouch, cFar), cTouch.center) && Circle_ContainsPoint(Circle_Merge(cTouch, cFar), cFar.center), true);

    section("Circle EqualsApprox");

    check_bool("EqualsApprox same", Circle_EqualsApprox(c, c, 0.0f), true);
    check_bool("EqualsApprox different center", Circle_EqualsApprox(c, cTouch, eps), false);
    check_bool("EqualsApprox different radius", Circle_EqualsApprox(c, Circle_Create(zero, 5.5f), eps), false);
    check_bool("EqualsApprox within epsilon", Circle_EqualsApprox(c, Circle_Create(Vector2(0.00005f, 0.0f), 5.00005f), eps), true);
    check_bool("EqualsApprox outside epsilon", Circle_EqualsApprox(c, Circle_Create(Vector2(0.1f, 0.0f), 5.0f), eps), false);
    check_bool("EqualsApprox large epsilon", Circle_EqualsApprox(c, cFar, 100.0f), true);

    section("Ray2D construction");

    Ray2D ray = Ray2D_Create(Vector2(1.0f, 2.0f), Vector2(0.0f, 1.0f), 10.0f);
    check_vec2("Create origin", ray.origin, Vector2(1.0f, 2.0f), eps);
    check_vec2("Create direction", ray.direction, Vector2(0.0f, 1.0f), eps);
    check_float("Create length", ray.length, 10.0f, eps);
    check_vec2("At t=0", Ray2D_At(ray, 0.0f), Vector2(1.0f, 2.0f), eps);
    check_vec2("At t=3", Ray2D_At(ray, 3.0f), Vector2(1.0f, 5.0f), eps);
    check_vec2("At t=10", Ray2D_At(ray, 10.0f), Vector2(1.0f, 12.0f), eps);
    check_vec2("EndPoint", Ray2D_EndPoint(ray), Vector2(1.0f, 12.0f), eps);
    check_vec2("EndPoint == At(length)", Ray2D_EndPoint(ray), Ray2D_At(ray, ray.length), eps);

    Ray2D rayX = Ray2D_Create(zero, Vector2(1.0f, 0.0f), 10.0f);
    check_vec2("Ray along X At(4)", Ray2D_At(rayX, 4.0f), Vector2(4.0f, 0.0f), eps);
    check_vec2("Ray along X EndPoint", Ray2D_EndPoint(rayX), Vector2(10.0f, 0.0f), eps);

    Ray2D fromPoints = Ray2D_FromPoints(zero, Vector2(3.0f, 4.0f));
    check_vec2("FromPoints origin", fromPoints.origin, zero, eps);
    check_vec2("FromPoints direction", fromPoints.direction, Vector2(0.6f, 0.8f), eps);
    check_float("FromPoints length", fromPoints.length, 5.0f, eps);
    check_vec2("FromPoints EndPoint", Ray2D_EndPoint(fromPoints), Vector2(3.0f, 4.0f), eps);

    Ray2D fromPointsVertical = Ray2D_FromPoints(Vector2(1.0f, 1.0f), Vector2(1.0f, 6.0f));
    check_vec2("FromPoints vertical direction", fromPointsVertical.direction, Vector2(0.0f, 1.0f), eps);
    check_float("FromPoints vertical length", fromPointsVertical.length, 5.0f, eps);
    check_vec2("FromPoints vertical EndPoint", Ray2D_EndPoint(fromPointsVertical), Vector2(1.0f, 6.0f), eps);

    Ray2D fromPointsNegative = Ray2D_FromPoints(Vector2(5.0f, 5.0f), Vector2(2.0f, 1.0f));
    check_vec2("FromPoints negative direction", fromPointsNegative.direction, Vector2(-0.6f, -0.8f), eps);
    check_float("FromPoints negative length", fromPointsNegative.length, 5.0f, eps);
    check_vec2("FromPoints negative EndPoint", Ray2D_EndPoint(fromPointsNegative), Vector2(2.0f, 1.0f), eps);
    check_float("FromPoints direction is unit", Vector2_Len(fromPoints.direction), 1.0f, eps);

    debug_float("MaxT of ray (length 10)", Ray2D_MaxT(ray));
    debug_float("MaxT of FromPoints ray (length 5)", Ray2D_MaxT(fromPoints));

    section("Ray2D ClosestPoint and distances");

    check_vec2("ClosestPoint projection", Ray2D_ClosestPoint(rayX, Vector2(4.0f, 3.0f)), Vector2(4.0f, 0.0f), eps);
    check_vec2("ClosestPoint on the ray", Ray2D_ClosestPoint(rayX, Vector2(7.0f, 0.0f)), Vector2(7.0f, 0.0f), eps);
    check_vec2("ClosestPoint behind the origin", Ray2D_ClosestPoint(rayX, Vector2(-5.0f, 2.0f)), zero, eps);
    check_vec2("ClosestPoint below the ray", Ray2D_ClosestPoint(rayX, Vector2(2.0f, -8.0f)), Vector2(2.0f, 0.0f), eps);
    check_vec2("ClosestPoint vertical ray", Ray2D_ClosestPoint(Ray2D_Create(Vector2(2.0f, 2.0f), Vector2(0.0f, 1.0f), 5.0f), Vector2(5.0f, 4.0f)), Vector2(2.0f, 4.0f), eps);
    check_vec2("ClosestPoint at origin", Ray2D_ClosestPoint(rayX, zero), zero, eps);
    check_float("DistanceSqToPoint (4, 3)", Ray2D_DistanceSqToPoint(rayX, Vector2(4.0f, 3.0f)), 9.0f, eps);
    check_float("DistanceToPoint (4, 3)", Ray2D_DistanceToPoint(rayX, Vector2(4.0f, 3.0f)), 3.0f, eps);
    check_float("DistanceToPoint on the ray", Ray2D_DistanceToPoint(rayX, Vector2(6.0f, 0.0f)), 0.0f, eps);
    check_float("DistanceSqToPoint behind origin", Ray2D_DistanceSqToPoint(rayX, Vector2(-5.0f, 2.0f)), 29.0f, eps);
    check_float("DistanceToPoint behind origin", Ray2D_DistanceToPoint(rayX, Vector2(-5.0f, 2.0f)), 5.3851648f, eps);
    check_float("DistanceToPoint^2 == DistanceSqToPoint", Ray2D_DistanceToPoint(rayX, Vector2(3.0f, -4.0f)) * Ray2D_DistanceToPoint(rayX, Vector2(3.0f, -4.0f)), Ray2D_DistanceSqToPoint(rayX, Vector2(3.0f, -4.0f)), eps);
    check_float("DistanceToPoint symmetric below the ray", Ray2D_DistanceToPoint(rayX, Vector2(4.0f, -3.0f)), 3.0f, eps);
    printf("[%-48s] ", "ClosestPoint beyond the end (not asserted)");
    Vector2_Print(Ray2D_ClosestPoint(rayX, Vector2(15.0f, 2.0f)));
    printf("\n");

    section("Ray2D EqualsApprox");

    check_ray("EqualsApprox same", ray, ray, eps);
    check_bool("EqualsApprox different origin", Ray2D_EqualsApprox(ray, Ray2D_Create(Vector2(2.0f, 2.0f), Vector2(0.0f, 1.0f), 10.0f), eps), false);
    check_bool("EqualsApprox different direction", Ray2D_EqualsApprox(ray, Ray2D_Create(Vector2(1.0f, 2.0f), Vector2(1.0f, 0.0f), 10.0f), eps), false);
    check_bool("EqualsApprox different length", Ray2D_EqualsApprox(ray, Ray2D_Create(Vector2(1.0f, 2.0f), Vector2(0.0f, 1.0f), 11.0f), eps), false);
    check_bool("EqualsApprox within epsilon", Ray2D_EqualsApprox(ray, Ray2D_Create(Vector2(1.00005f, 2.0f), Vector2(0.0f, 1.0f), 10.00005f), eps), true);
    check_bool("EqualsApprox large epsilon", Ray2D_EqualsApprox(ray, rayX, 100.0f), true);

    section("Circle IntersectsRay2D");

    Ray2D hitRay = Ray2D_Create(Vector2(-10.0f, 0.0f), Vector2(1.0f, 0.0f), 20.0f);
    Ray2D hitDown = Ray2D_Create(Vector2(0.0f, 10.0f), Vector2(0.0f, -1.0f), 20.0f);
    Ray2D hitOffset = Ray2D_Create(Vector2(-10.0f, 3.0f), Vector2(1.0f, 0.0f), 20.0f);
    Ray2D shortRay = Ray2D_Create(Vector2(-10.0f, 0.0f), Vector2(1.0f, 0.0f), 3.0f);
    Ray2D awayRay = Ray2D_Create(Vector2(-10.0f, 0.0f), Vector2(-1.0f, 0.0f), 20.0f);
    Ray2D missRay = Ray2D_Create(Vector2(-10.0f, 6.0f), Vector2(1.0f, 0.0f), 20.0f);
    Ray2D insideRay = Ray2D_Create(zero, Vector2(1.0f, 0.0f), 20.0f);
    Ray2D diagonalRay = Ray2D_Create(Vector2(-10.0f, -10.0f), Vector2(s2, s2), 30.0f);
    Ray2D normal;

    normal = (Ray2D){ zero, zero, 0.0f };
    check_bool("Ray hits circle head on", Circle_IntersectsRay2D(c, hitRay, &normal), true);
    debug_ray("Normal of head on hit", normal);
    check_vec2("Head on hit normal direction", normal.direction, Vector2(-1.0f, 0.0f), eps);

    normal = (Ray2D){ zero, zero, 0.0f };
    check_bool("Ray hits circle from above", Circle_IntersectsRay2D(c, hitDown, &normal), true);
    check_vec2("From above normal direction", normal.direction, Vector2(0.0f, 1.0f), eps);

    normal = (Ray2D){ zero, zero, 0.0f };
    check_bool("Ray hits circle off center", Circle_IntersectsRay2D(c, hitOffset, &normal), true);
    check_vec2("Off center normal direction", normal.direction, Vector2(-0.8f, 0.6f), eps);

    normal = (Ray2D){ zero, zero, 0.0f };
    check_bool("Diagonal ray hits circle", Circle_IntersectsRay2D(c, diagonalRay, &normal), true);
    check_vec2("Diagonal normal direction", normal.direction, Vector2(-s2, -s2), eps);

    check_bool("Ray too short", Circle_IntersectsRay2D(c, shortRay, NULL), false);
    check_bool("Ray pointing away", Circle_IntersectsRay2D(c, awayRay, NULL), false);
    check_bool("Ray passing beside", Circle_IntersectsRay2D(c, missRay, NULL), false);
    check_bool("Ray starting inside", Circle_IntersectsRay2D(c, insideRay, NULL), true);
    check_bool("Ray hit with NULL normal", Circle_IntersectsRay2D(c, hitRay, NULL), true);
    check_bool("Ray along X from FromPoints", Circle_IntersectsRay2D(c, Ray2D_FromPoints(Vector2(-10.0f, 0.0f), Vector2(10.0f, 0.0f)), NULL), true);
    check_bool("Ray FromPoints stopping before circle", Circle_IntersectsRay2D(c, Ray2D_FromPoints(Vector2(-10.0f, 0.0f), Vector2(-7.0f, 0.0f)), NULL), false);
    check_bool("Ray hits offset circle", Circle_IntersectsRay2D(cTouch, hitRay, NULL), true);
    check_bool("Ray misses far circle", Circle_IntersectsRay2D(Circle_Create(Vector2(50.0f, 0.0f), 1.0f), hitRay, NULL), false);
    check_bool("Ray hits circle behind it", Circle_IntersectsRay2D(Circle_Create(Vector2(-30.0f, 0.0f), 1.0f), hitRay, NULL), false);

    section("Box2D IntersectsRay2D");

    Ray2D boxFromLeft = Ray2D_Create(Vector2(-10.0f, 3.0f), Vector2(1.0f, 0.0f), 20.0f);
    Ray2D boxFromRight = Ray2D_Create(Vector2(20.0f, 3.0f), Vector2(-1.0f, 0.0f), 40.0f);
    Ray2D boxFromTop = Ray2D_Create(Vector2(2.0f, 10.0f), Vector2(0.0f, -1.0f), 20.0f);
    Ray2D boxFromBottom = Ray2D_Create(Vector2(2.0f, -10.0f), Vector2(0.0f, 1.0f), 20.0f);
    Ray2D boxDiagonalRay = Ray2D_Create(Vector2(-6.0f, 0.0f), Vector2(s2, s2), 10.0f);
    Ray2D boxShort = Ray2D_Create(Vector2(-10.0f, 3.0f), Vector2(1.0f, 0.0f), 3.0f);
    Ray2D boxAway = Ray2D_Create(Vector2(-10.0f, 3.0f), Vector2(-1.0f, 0.0f), 20.0f);
    Ray2D boxParallelMiss = Ray2D_Create(Vector2(-10.0f, 10.0f), Vector2(1.0f, 0.0f), 40.0f);
    Ray2D boxInsideRay = Ray2D_Create(Vector2(2.0f, 3.0f), Vector2(1.0f, 0.0f), 20.0f);
    Ray2D boxPassBelow = Ray2D_Create(Vector2(-10.0f, 0.0f), Vector2(1.0f, 0.0f), 40.0f);

    normal = (Ray2D){ zero, zero, 0.0f };
    check_bool("Ray hits box from left", Box2D_IntersectsRay2D(box, boxFromLeft, &normal), true);
    debug_ray("Normal of left hit", normal);
    check_vec2("Left hit normal direction", normal.direction, Vector2(-1.0f, 0.0f), eps);

    normal = (Ray2D){ zero, zero, 0.0f };
    check_bool("Ray hits box from right", Box2D_IntersectsRay2D(box, boxFromRight, &normal), true);
    check_vec2("Right hit normal direction", normal.direction, Vector2(1.0f, 0.0f), eps);

    normal = (Ray2D){ zero, zero, 0.0f };
    check_bool("Ray hits box from top", Box2D_IntersectsRay2D(box, boxFromTop, &normal), true);
    check_vec2("Top hit normal direction", normal.direction, Vector2(0.0f, 1.0f), eps);

    normal = (Ray2D){ zero, zero, 0.0f };
    check_bool("Ray hits box from bottom", Box2D_IntersectsRay2D(box, boxFromBottom, &normal), true);
    check_vec2("Bottom hit normal direction", normal.direction, Vector2(0.0f, -1.0f), eps);

    normal = (Ray2D){ zero, zero, 0.0f };
    check_bool("Diagonal ray hits left face", Box2D_IntersectsRay2D(box, boxDiagonalRay, &normal), true);
    check_vec2("Diagonal hit normal direction", normal.direction, Vector2(-1.0f, 0.0f), eps);

    check_bool("Box ray too short", Box2D_IntersectsRay2D(box, boxShort, NULL), false);
    check_bool("Box ray pointing away", Box2D_IntersectsRay2D(box, boxAway, NULL), false);
    check_bool("Box ray parallel miss", Box2D_IntersectsRay2D(box, boxParallelMiss, NULL), false);
    check_bool("Box ray passing below", Box2D_IntersectsRay2D(box, boxPassBelow, NULL), false);
    check_bool("Box ray starting inside", Box2D_IntersectsRay2D(box, boxInsideRay, NULL), true);
    check_bool("Box ray hit with NULL normal", Box2D_IntersectsRay2D(box, boxFromLeft, NULL), true);
    check_bool("Box ray from FromPoints", Box2D_IntersectsRay2D(box, Ray2D_FromPoints(Vector2(-10.0f, 3.0f), Vector2(10.0f, 3.0f)), NULL), true);
    check_bool("Box ray FromPoints stopping before box", Box2D_IntersectsRay2D(box, Ray2D_FromPoints(Vector2(-10.0f, 3.0f), Vector2(-5.0f, 3.0f)), NULL), false);
    check_bool("Box ray misses a distant box", Box2D_IntersectsRay2D(boxApart, boxFromLeft, NULL), false);
    check_bool("Box ray hits a distant box", Box2D_IntersectsRay2D(boxApart, Ray2D_Create(Vector2(-10.0f, 3.0f), Vector2(1.0f, 0.0f), 40.0f), NULL), true);

    section("Box2D_CheckSlab2D");

    float tMin = 0.0f;
    float tMax = 100.0f;
    int hitAxis = -1;
    float hitSign = 0.0f;
    check_bool("Slab entering from the min side", Box2D_CheckSlab2D(-10.0f, 1.0f, -2.0f, 6.0f, 0, &tMin, &tMax, &hitAxis, &hitSign), true);
    check_float("Slab tMin", tMin, 8.0f, eps);
    check_float("Slab tMax", tMax, 16.0f, eps);
    check_float("Slab hitAxis", (float)hitAxis, 0.0f, eps);
    debug_float("Slab hitSign (entering from the min side)", hitSign);

    tMin = 0.0f;
    tMax = 100.0f;
    hitAxis = -1;
    hitSign = 0.0f;
    check_bool("Slab entering from the max side", Box2D_CheckSlab2D(10.0f, -1.0f, -2.0f, 6.0f, 1, &tMin, &tMax, &hitAxis, &hitSign), true);
    check_float("Slab reversed tMin", tMin, 4.0f, eps);
    check_float("Slab reversed tMax", tMax, 12.0f, eps);
    check_float("Slab reversed hitAxis", (float)hitAxis, 1.0f, eps);
    debug_float("Slab hitSign (entering from the max side)", hitSign);

    tMin = 0.0f;
    tMax = 100.0f;
    hitAxis = -1;
    hitSign = 0.0f;
    check_bool("Slab parallel inside", Box2D_CheckSlab2D(0.0f, 0.0f, -2.0f, 6.0f, 0, &tMin, &tMax, &hitAxis, &hitSign), true);
    check_float("Slab parallel inside leaves tMin", tMin, 0.0f, eps);
    check_float("Slab parallel inside leaves tMax", tMax, 100.0f, eps);

    tMin = 0.0f;
    tMax = 100.0f;
    hitAxis = -1;
    hitSign = 0.0f;
    check_bool("Slab parallel outside", Box2D_CheckSlab2D(10.0f, 0.0f, -2.0f, 6.0f, 0, &tMin, &tMax, &hitAxis, &hitSign), false);

    tMin = 0.0f;
    tMax = 5.0f;
    hitAxis = -1;
    hitSign = 0.0f;
    check_bool("Slab entry beyond tMax", Box2D_CheckSlab2D(-10.0f, 1.0f, -2.0f, 6.0f, 0, &tMin, &tMax, &hitAxis, &hitSign), false);

    tMin = 0.0f;
    tMax = 100.0f;
    hitAxis = -1;
    hitSign = 0.0f;
    check_bool("Slab pointing away", Box2D_CheckSlab2D(-10.0f, -1.0f, -2.0f, 6.0f, 0, &tMin, &tMax, &hitAxis, &hitSign), false);

    tMin = 0.0f;
    tMax = 100.0f;
    hitAxis = -1;
    hitSign = 0.0f;
    check_bool("Slab origin inside moving", Box2D_CheckSlab2D(0.0f, 1.0f, -2.0f, 6.0f, 0, &tMin, &tMax, &hitAxis, &hitSign), true);
    check_float("Slab origin inside tMin stays 0", tMin, 0.0f, eps);
    check_float("Slab origin inside tMax", tMax, 6.0f, eps);

    printf("\n%d / %d checks passed\n", g_total - g_failures, g_total);
    if (g_failures == 0) {
        printf("Tous les tests 2D ont reussi.\n");
        return EXIT_SUCCESS;
    }
    printf("%d test(s) 2D en echec.\n", g_failures);
    return EXIT_FAILURE;
}