#include "../src/core/Vector2.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define BR printf("\n")
#define EPS 1e-4f
#define PI 3.1415927f

static int g_total = 0;
static int g_failed = 0;

void debug_message(const char* message, Vector2 v) {
    printf("%s : ", message);
    Vector2_Print(v);
    BR;
}

void debug_message_float(const char* message, float v) {
    printf("%s : %f\n", message, v);
}

void debug_message_bool(const char* message, bool v) {
    printf("%s : %s\n", message, v ? "true" : "false");
}

static void section(const char* title) {
    printf("\n=== %s ===\n", title);
}

static void begin_check(const char* message, bool ok) {
    g_total++;
    if (!ok) {
        g_failed++;
    }
    printf("[%s] %s : ", ok ? "PASS" : "FAIL", message);
}

static void check_bool(const char* message, bool actual, bool expected) {
    begin_check(message, actual == expected);
    printf("%s (expected %s)\n", actual ? "true" : "false", expected ? "true" : "false");
}

static void check_float(const char* message, float actual, float expected) {
    begin_check(message, fabsf(actual - expected) <= EPS);
    printf("%f (expected %f)\n", actual + 0.0f, expected + 0.0f);
}

static void check_abs_float(const char* message, float actual, float expected) {
    begin_check(message, fabsf(fabsf(actual) - fabsf(expected)) <= EPS);
    printf("%f (expected magnitude %f)\n", actual + 0.0f, fabsf(expected));
}

static void check_vec2(const char* message, Vector2 actual, Vector2 expected) {
    begin_check(message, Vector2_EqualsApprox(actual, expected, EPS));
    Vector2_Print(actual);
    printf(" (expected ");
    Vector2_Print(expected);
    printf(")\n");
}

int main() {
    Vector2 v1 = Vector2(1.0f, 2.0f);
    Vector2 v2 = Vector2(2.0f);
    Vector2 n = Vector2(0.0f, 1.0f);
    Vector2 onto = Vector2(1.0f, 0.0f);
    Vector2 minBounds = Vector2(-1.0f, -1.0f);
    Vector2 maxBounds = Vector2(1.5f, 1.5f);
    Vector2 zero = Vector2(0.0f, 0.0f);
    Vector2 right = Vector2(1.0f, 0.0f);
    Vector2 up = Vector2(0.0f, 1.0f);

    section("Overview");

    debug_message("Vector2 v1", v1);
    debug_message("Vector2 v2", v2);
    debug_message_float("Size v1", Vector2_Len(v1));
    debug_message_float("SizeSq v1", Vector2_LenSquared(v1));
    debug_message_float("Distance v1 v2", Vector2_Distance(v1, v2));
    debug_message("Vector2 v1 + v2", Vector2_Add(v1, v2));
    debug_message("Vector2 v1 - v2", Vector2_Sub(v1, v2));
    debug_message("Vector2 v1 * v2", Vector2_Mul(v1, v2));
    debug_message("Vector2 v1 * 5", Vector2_Scale(v1, 5.0f));
    debug_message("Vector2 v1 / v2", Vector2_Div(v1, v2));
    debug_message("Vector2 -v1", Vector2_Neg(v1));
    debug_message_float("Vector2 v1 cross v2", Vector2_Cross(v1, v2));
    debug_message_float("v1 dot v2", Vector2_Dot(v1, v2));
    debug_message("Vector2 v1 Normalized", Vector2_Normalize(v1));
    debug_message("Lerp(v1, v2, 0.6)", Vector2_Lerp(v1, v2, 0.6f));
    debug_message("Reflect(v1, n)", Vector2_Reflect(v1, n));
    debug_message("Project(v1, onto)", Vector2_Project(v1, onto));
    debug_message("Reject(v1, onto)", Vector2_Reject(v1, onto));
    debug_message_float("Angle(v1, v2)", Vector2_Angle(v1, v2));
    debug_message("MoveToward(v1, v2, 0.5)", Vector2_MoveToward(v1, v2, 0.5f));
    debug_message("Clamp(v1, min, max)", Vector2_Clamp(v1, minBounds, maxBounds));
    debug_message("ClampMagnitude(v1, 2.0)", Vector2_ClampMagnitude(v1, 2.0f));
    debug_message("Min(v1, v2)", Vector2_Min(v1, v2));
    debug_message("Max(v1, v2)", Vector2_Max(v1, v2));
    debug_message_bool("EqualsApprox(v1, v2, 0.1)", Vector2_EqualsApprox(v1, v2, 0.1f));

    section("Construction");

    check_vec2("Vector2(1, 2)", v1, Vector2(1.0f, 2.0f));
    check_vec2("Vector2(2) splat", v2, Vector2(2.0f, 2.0f));
    check_float("Field x", v1.x, 1.0f);
    check_float("Field y", v1.y, 2.0f);

    section("Length and distance");

    check_float("Len v1", Vector2_Len(v1), 2.236068f);
    check_float("LenSquared v1", Vector2_LenSquared(v1), 5.0f);
    check_float("Len (3, 4)", Vector2_Len(Vector2(3.0f, 4.0f)), 5.0f);
    check_float("Len zero", Vector2_Len(zero), 0.0f);
    check_float("LenSquared zero", Vector2_LenSquared(zero), 0.0f);
    check_float("Len negative components", Vector2_Len(Vector2(-3.0f, -4.0f)), 5.0f);
    check_float("Distance v1 v2", Vector2_Distance(v1, v2), 1.0f);
    check_float("Distance symmetric", Vector2_Distance(v2, v1), 1.0f);
    check_float("Distance v1 v1", Vector2_Distance(v1, v1), 0.0f);
    check_float("Distance (0,0) (3,4)", Vector2_Distance(zero, Vector2(3.0f, 4.0f)), 5.0f);

    section("Arithmetic");

    check_vec2("Add", Vector2_Add(v1, v2), Vector2(3.0f, 4.0f));
    check_vec2("Add zero", Vector2_Add(v1, zero), v1);
    check_vec2("Sub", Vector2_Sub(v1, v2), Vector2(-1.0f, 0.0f));
    check_vec2("Sub itself", Vector2_Sub(v1, v1), zero);
    check_vec2("Mul", Vector2_Mul(v1, v2), Vector2(2.0f, 4.0f));
    check_vec2("Mul by one", Vector2_Mul(v1, Vector2(1.0f)), v1);
    check_vec2("Mul by zero", Vector2_Mul(v1, zero), zero);
    check_vec2("Scale 5", Vector2_Scale(v1, 5.0f), Vector2(5.0f, 10.0f));
    check_vec2("Scale 0", Vector2_Scale(v1, 0.0f), zero);
    check_vec2("Scale -1", Vector2_Scale(v1, -1.0f), Vector2(-1.0f, -2.0f));
    check_vec2("Div", Vector2_Div(v1, v2), Vector2(0.5f, 1.0f));
    check_vec2("Div by one", Vector2_Div(v1, Vector2(1.0f)), v1);
    check_vec2("Neg", Vector2_Neg(v1), Vector2(-1.0f, -2.0f));
    check_vec2("Neg twice", Vector2_Neg(Vector2_Neg(v1)), v1);
    check_vec2("v + (-v)", Vector2_Add(v1, Vector2_Neg(v1)), zero);

    section("Dot and cross");

    check_float("Dot v1 v2", Vector2_Dot(v1, v2), 6.0f);
    check_float("Dot commutative", Vector2_Dot(v2, v1), 6.0f);
    check_float("Dot perpendicular", Vector2_Dot(right, up), 0.0f);
    check_float("Dot with itself equals LenSquared", Vector2_Dot(v1, v1), Vector2_LenSquared(v1));
    check_float("Dot opposite", Vector2_Dot(right, Vector2_Neg(right)), -1.0f);
    check_float("Cross v1 v2", Vector2_Cross(v1, v2), -2.0f);
    check_float("Cross anticommutative", Vector2_Cross(v2, v1), 2.0f);
    check_float("Cross Right Up", Vector2_Cross(right, up), 1.0f);
    check_float("Cross Up Right", Vector2_Cross(up, right), -1.0f);
    check_float("Cross parallel", Vector2_Cross(v1, Vector2_Scale(v1, 3.0f)), 0.0f);
    check_float("Cross with itself", Vector2_Cross(v1, v1), 0.0f);

    section("Normalize");

    check_vec2("Normalize v1", Vector2_Normalize(v1), Vector2(0.4472136f, 0.8944272f));
    check_float("Normalize v1 has unit length", Vector2_Len(Vector2_Normalize(v1)), 1.0f);
    check_vec2("Normalize (3, 4)", Vector2_Normalize(Vector2(3.0f, 4.0f)), Vector2(0.6f, 0.8f));
    check_vec2("Normalize zero", Vector2_Normalize(zero), zero);
    check_vec2("Normalize tiny vector", Vector2_Normalize(Vector2(1e-8f, 0.0f)), zero);
    check_vec2("Normalize already unit", Vector2_Normalize(up), up);
    check_vec2("Normalize large vector", Vector2_Normalize(Vector2(0.0f, 1000.0f)), up);
    check_vec2("Normalize negative", Vector2_Normalize(Vector2(-5.0f, 0.0f)), Vector2(-1.0f, 0.0f));

    section("Lerp");

    check_vec2("Lerp 0.6", Vector2_Lerp(v1, v2, 0.6f), Vector2(1.6f, 2.0f));
    check_vec2("Lerp t=0", Vector2_Lerp(v1, v2, 0.0f), v1);
    check_vec2("Lerp t=1", Vector2_Lerp(v1, v2, 1.0f), v2);
    check_vec2("Lerp t=0.5", Vector2_Lerp(zero, Vector2(10.0f, 20.0f), 0.5f), Vector2(5.0f, 10.0f));
    check_vec2("Lerp extrapolation t=2", Vector2_Lerp(v1, v2, 2.0f), Vector2(3.0f, 2.0f));
    check_vec2("Lerp extrapolation t=-1", Vector2_Lerp(v1, v2, -1.0f), Vector2(0.0f, 2.0f));
    check_vec2("Lerp same vectors", Vector2_Lerp(v1, v1, 0.3f), v1);

    section("Reflect, Project, Reject");

    check_vec2("Reflect v1 n", Vector2_Reflect(v1, n), Vector2(1.0f, -2.0f));
    check_vec2("Reflect 45 degrees", Vector2_Reflect(Vector2(1.0f, -1.0f), n), Vector2(1.0f, 1.0f));
    check_vec2("Reflect parallel to surface", Vector2_Reflect(right, n), right);
    check_vec2("Reflect along normal", Vector2_Reflect(Vector2(0.0f, -3.0f), n), Vector2(0.0f, 3.0f));
    check_float("Reflect preserves length", Vector2_Len(Vector2_Reflect(v1, n)), Vector2_Len(v1));
    check_vec2("Reflect twice returns original", Vector2_Reflect(Vector2_Reflect(v1, n), n), v1);

    check_vec2("Project v1 onto", Vector2_Project(v1, onto), Vector2(1.0f, 0.0f));
    check_vec2("Project onto non unit vector", Vector2_Project(Vector2(3.0f, 4.0f), Vector2(0.0f, 2.0f)), Vector2(0.0f, 4.0f));
    check_vec2("Project onto zero", Vector2_Project(v1, zero), zero);
    check_vec2("Project perpendicular", Vector2_Project(up, onto), zero);
    check_vec2("Project onto itself", Vector2_Project(v1, v1), v1);
    check_vec2("Project onto opposite direction", Vector2_Project(Vector2(2.0f, 0.0f), Vector2(-1.0f, 0.0f)), Vector2(2.0f, 0.0f));

    check_vec2("Reject v1 onto", Vector2_Reject(v1, onto), Vector2(0.0f, 2.0f));
    check_vec2("Reject onto zero", Vector2_Reject(v1, zero), v1);
    check_vec2("Project + Reject = v", Vector2_Add(Vector2_Project(v1, v2), Vector2_Reject(v1, v2)), v1);
    check_float("Reject is perpendicular to onto", Vector2_Dot(Vector2_Reject(v1, v2), v2), 0.0f);
    check_vec2("Reject parallel", Vector2_Reject(Vector2(5.0f, 0.0f), onto), zero);

    section("Angle");

    check_abs_float("Angle v1 v2", Vector2_Angle(v1, v2), 0.3217506f);
    check_abs_float("Angle Right Up", Vector2_Angle(right, up), PI * 0.5f);
    check_abs_float("Angle Right Left", Vector2_Angle(right, Vector2(-1.0f, 0.0f)), PI);
    check_abs_float("Angle parallel", Vector2_Angle(right, right), 0.0f);
    check_abs_float("Angle 45 degrees", Vector2_Angle(right, Vector2(1.0f, 1.0f)), PI * 0.25f);
    check_abs_float("Angle ignores magnitude", Vector2_Angle(right, Vector2(0.0f, 5.0f)), PI * 0.5f);
    check_abs_float("Angle symmetric", Vector2_Angle(v2, v1), Vector2_Angle(v1, v2));
    check_abs_float("Angle with zero vector", Vector2_Angle(v1, zero), 0.0f);
    check_abs_float("Angle both zero", Vector2_Angle(zero, zero), 0.0f);
    check_abs_float("Angle identical non unit vectors", Vector2_Angle(v1, v1), 0.0f);

    section("MoveToward");

    check_vec2("MoveToward v1 v2 0.5", Vector2_MoveToward(v1, v2, 0.5f), Vector2(1.5f, 2.0f));
    check_vec2("MoveToward large delta reaches target", Vector2_MoveToward(v1, v2, 10.0f), v2);
    check_vec2("MoveToward exact distance reaches target", Vector2_MoveToward(zero, Vector2(0.0f, 3.0f), 3.0f), Vector2(0.0f, 3.0f));
    check_vec2("MoveToward along X", Vector2_MoveToward(zero, Vector2(10.0f, 0.0f), 3.0f), Vector2(3.0f, 0.0f));
    check_vec2("MoveToward already at target", Vector2_MoveToward(v1, v1, 1.0f), v1);
    check_vec2("MoveToward zero delta", Vector2_MoveToward(v1, v2, 0.0f), v1);
    check_float("MoveToward travels exactly delta", Vector2_Distance(zero, Vector2_MoveToward(zero, Vector2(3.0f, 4.0f), 2.0f)), 2.0f);
    check_float("MoveToward gets closer", Vector2_Distance(Vector2_MoveToward(v1, Vector2(10.0f, 10.0f), 1.0f), Vector2(10.0f, 10.0f)), Vector2_Distance(v1, Vector2(10.0f, 10.0f)) - 1.0f);

    section("Clamp and ClampMagnitude");

    check_vec2("Clamp v1", Vector2_Clamp(v1, minBounds, maxBounds), Vector2(1.0f, 1.5f));
    check_vec2("Clamp inside bounds", Vector2_Clamp(Vector2(0.0f, 0.5f), minBounds, maxBounds), Vector2(0.0f, 0.5f));
    check_vec2("Clamp below bounds", Vector2_Clamp(Vector2(-5.0f, -5.0f), minBounds, maxBounds), minBounds);
    check_vec2("Clamp above bounds", Vector2_Clamp(Vector2(9.0f, 9.0f), minBounds, maxBounds), maxBounds);
    check_vec2("Clamp mixed", Vector2_Clamp(Vector2(-5.0f, 9.0f), minBounds, maxBounds), Vector2(-1.0f, 1.5f));
    check_vec2("Clamp on bounds", Vector2_Clamp(maxBounds, minBounds, maxBounds), maxBounds);

    check_vec2("ClampMagnitude v1 2", Vector2_ClampMagnitude(v1, 2.0f), Vector2(0.8944272f, 1.7888544f));
    check_float("ClampMagnitude result length", Vector2_Len(Vector2_ClampMagnitude(v1, 2.0f)), 2.0f);
    check_vec2("ClampMagnitude inside", Vector2_ClampMagnitude(right, 2.0f), right);
    check_vec2("ClampMagnitude exact length", Vector2_ClampMagnitude(Vector2(3.0f, 4.0f), 5.0f), Vector2(3.0f, 4.0f));
    check_vec2("ClampMagnitude zero max", Vector2_ClampMagnitude(v1, 0.0f), zero);
    check_vec2("ClampMagnitude negative max", Vector2_ClampMagnitude(v1, -1.0f), zero);
    check_vec2("ClampMagnitude keeps direction", Vector2_Normalize(Vector2_ClampMagnitude(v1, 0.5f)), Vector2_Normalize(v1));
    check_vec2("ClampMagnitude zero vector", Vector2_ClampMagnitude(zero, 1.0f), zero);

    section("Min, Max, EqualsApprox");

    check_vec2("Min v1 v2", Vector2_Min(v1, v2), Vector2(1.0f, 2.0f));
    check_vec2("Max v1 v2", Vector2_Max(v1, v2), Vector2(2.0f, 2.0f));
    check_vec2("Min negative", Vector2_Min(Vector2(-1.0f, 5.0f), Vector2(-2.0f, 6.0f)), Vector2(-2.0f, 5.0f));
    check_vec2("Max negative", Vector2_Max(Vector2(-1.0f, 5.0f), Vector2(-2.0f, 6.0f)), Vector2(-1.0f, 6.0f));
    check_vec2("Min with itself", Vector2_Min(v1, v1), v1);
    check_vec2("Max with itself", Vector2_Max(v1, v1), v1);

    check_bool("EqualsApprox(v1, v2, 0.1)", Vector2_EqualsApprox(v1, v2, 0.1f), false);
    check_bool("EqualsApprox(v1, v1, 0)", Vector2_EqualsApprox(v1, v1, 0.0f), true);
    check_bool("EqualsApprox small diff", Vector2_EqualsApprox(v1, Vector2(1.05f, 2.05f), 0.1f), true);
    check_bool("EqualsApprox one component off", Vector2_EqualsApprox(v1, Vector2(1.0f, 2.5f), 0.1f), false);
    check_bool("EqualsApprox large eps", Vector2_EqualsApprox(v1, v2, 2.0f), true);
    check_bool("EqualsApprox symmetric", Vector2_EqualsApprox(v2, v1, 0.1f), false);

    printf("\n%d / %d checks passed\n", g_total - g_failed, g_total);

    return g_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}