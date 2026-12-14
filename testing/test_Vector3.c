#include "../src/core/Vector3.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define BR printf("\n")
#define EPS 1e-4f
#define PI 3.1415927f

static int g_total = 0;
static int g_failed = 0;

void debug_message(const char* message, Vector3 v) {
    printf("%s : ", message);
    Vector3_Print(v);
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

static void check_vec3(const char* message, Vector3 actual, Vector3 expected) {
    begin_check(message, Vector3_EqualsApprox(actual, expected, EPS));
    Vector3_Print(actual);
    printf(" (expected ");
    Vector3_Print(expected);
    printf(")\n");
}

int main() {
    Vector3 v1 = Vector3(1.0f, 2.0f, 3.0f);
    Vector3 v2 = Vector3(2.0f);
    Vector3 n = Vector3(0.0f, 1.0f, 0.0f);
    Vector3 onto = Vector3(1.0f, 0.0f, 0.0f);
    Vector3 minBounds = Vector3(-1.0f, -1.0f, -1.0f);
    Vector3 maxBounds = Vector3(1.5f, 1.5f, 1.5f);
    Vector3 zero = Vector3(0.0f, 0.0f, 0.0f);

    section("Overview");

    debug_message("Vector3 v1", v1);
    debug_message("Vector3 v2", v2);
    debug_message_float("Size v1", Vector3_Len(v1));
    debug_message_float("SizeSq v1", Vector3_LenSquared(v1));
    debug_message_float("Distance v1 v2", Vector3_Distance(v1, v2));
    debug_message("Vector3 v1 + v2", Vector3_Add(v1, v2));
    debug_message("Vector3 v1 - v2", Vector3_Sub(v1, v2));
    debug_message("Vector3 v1 * v2", Vector3_Mul(v1, v2));
    debug_message("Vector3 v1 * 5", Vector3_Scale(v1, 5.0f));
    debug_message("Vector3 v1 / v2", Vector3_Div(v1, v2));
    debug_message("Vector3 -v1", Vector3_Neg(v1));
    debug_message("Vector3 v1 cross v2", Vector3_Cross(v1, v2));
    debug_message_float("v1 dot v2", Vector3_Dot(v1, v2));
    debug_message("Vector3 v1 Normalized", Vector3_Normalize(v1));
    debug_message("Lerp(v1, v2, 0.6)", Vector3_Lerp(v1, v2, 0.6f));
    debug_message("Reflect(v1, n)", Vector3_Reflect(v1, n));
    debug_message("Project(v1, onto)", Vector3_Project(v1, onto));
    debug_message("Reject(v1, onto)", Vector3_Reject(v1, onto));
    debug_message_float("Angle(v1, v2)", Vector3_Angle(v1, v2));
    debug_message("MoveToward(v1, v2, 0.5)", Vector3_MoveToward(v1, v2, 0.5f));
    debug_message("Clamp(v1, min, max)", Vector3_Clamp(v1, minBounds, maxBounds));
    debug_message("ClampMagnitude(v1, 2.0)", Vector3_ClampMagnitude(v1, 2.0f));
    debug_message("Min(v1, v2)", Vector3_Min(v1, v2));
    debug_message("Max(v1, v2)", Vector3_Max(v1, v2));
    debug_message_bool("EqualsApprox(v1, v2, 0.1)", Vector3_EqualsApprox(v1, v2, 0.1f));

    section("Construction and constants");

    check_vec3("Vector3(1, 2, 3)", v1, Vector3(1.0f, 2.0f, 3.0f));
    check_vec3("Vector3(2) splat", v2, Vector3(2.0f, 2.0f, 2.0f));
    check_vec3("Vector3_Right", Vector3_Right, Vector3(1.0f, 0.0f, 0.0f));
    check_vec3("Vector3_Left", Vector3_Left, Vector3(-1.0f, 0.0f, 0.0f));
    check_vec3("Vector3_Up", Vector3_Up, Vector3(0.0f, 1.0f, 0.0f));
    check_vec3("Vector3_Down", Vector3_Down, Vector3(0.0f, -1.0f, 0.0f));
    check_vec3("Vector3_Forward", Vector3_Forward, Vector3(0.0f, 0.0f, 1.0f));
    check_vec3("Vector3_Backward", Vector3_Backward, Vector3(0.0f, 0.0f, -1.0f));
    check_vec3("Right + Left", Vector3_Add(Vector3_Right, Vector3_Left), zero);
    check_vec3("Up + Down", Vector3_Add(Vector3_Up, Vector3_Down), zero);
    check_vec3("Forward + Backward", Vector3_Add(Vector3_Forward, Vector3_Backward), zero);

    section("Length and distance");

    check_float("Len v1", Vector3_Len(v1), 3.7416575f);
    check_float("LenSquared v1", Vector3_LenSquared(v1), 14.0f);
    check_float("Len (3, 4, 0)", Vector3_Len(Vector3(3.0f, 4.0f, 0.0f)), 5.0f);
    check_float("Len zero", Vector3_Len(zero), 0.0f);
    check_float("LenSquared zero", Vector3_LenSquared(zero), 0.0f);
    check_float("Len negative components", Vector3_Len(Vector3(-3.0f, -4.0f, 0.0f)), 5.0f);
    check_float("Distance v1 v2", Vector3_Distance(v1, v2), 1.4142135f);
    check_float("Distance v2 v1 (symmetric)", Vector3_Distance(v2, v1), 1.4142135f);
    check_float("Distance v1 v1", Vector3_Distance(v1, v1), 0.0f);
    check_float("Distance (0,0,0) (0,0,7)", Vector3_Distance(zero, Vector3(0.0f, 0.0f, 7.0f)), 7.0f);

    section("Arithmetic");

    check_vec3("Add", Vector3_Add(v1, v2), Vector3(3.0f, 4.0f, 5.0f));
    check_vec3("Add zero", Vector3_Add(v1, zero), v1);
    check_vec3("Sub", Vector3_Sub(v1, v2), Vector3(-1.0f, 0.0f, 1.0f));
    check_vec3("Sub itself", Vector3_Sub(v1, v1), zero);
    check_vec3("Mul", Vector3_Mul(v1, v2), Vector3(2.0f, 4.0f, 6.0f));
    check_vec3("Mul by one", Vector3_Mul(v1, Vector3(1.0f)), v1);
    check_vec3("Mul by zero", Vector3_Mul(v1, zero), zero);
    check_vec3("Scale 5", Vector3_Scale(v1, 5.0f), Vector3(5.0f, 10.0f, 15.0f));
    check_vec3("Scale 0", Vector3_Scale(v1, 0.0f), zero);
    check_vec3("Scale -1", Vector3_Scale(v1, -1.0f), Vector3(-1.0f, -2.0f, -3.0f));
    check_vec3("Div", Vector3_Div(v1, v2), Vector3(0.5f, 1.0f, 1.5f));
    check_vec3("Div by one", Vector3_Div(v1, Vector3(1.0f)), v1);
    check_vec3("Neg", Vector3_Neg(v1), Vector3(-1.0f, -2.0f, -3.0f));
    check_vec3("Neg twice", Vector3_Neg(Vector3_Neg(v1)), v1);
    check_vec3("v + (-v)", Vector3_Add(v1, Vector3_Neg(v1)), zero);

    section("Dot and cross");

    check_float("Dot v1 v2", Vector3_Dot(v1, v2), 12.0f);
    check_float("Dot commutative", Vector3_Dot(v2, v1), 12.0f);
    check_float("Dot perpendicular", Vector3_Dot(Vector3_Right, Vector3_Up), 0.0f);
    check_float("Dot with itself equals LenSquared", Vector3_Dot(v1, v1), Vector3_LenSquared(v1));
    check_float("Dot opposite", Vector3_Dot(Vector3_Right, Vector3_Left), -1.0f);
    check_vec3("Cross v1 v2", Vector3_Cross(v1, v2), Vector3(-2.0f, 4.0f, -2.0f));
    check_vec3("Cross anticommutative", Vector3_Cross(v2, v1), Vector3(2.0f, -4.0f, 2.0f));
    check_vec3("Cross parallel", Vector3_Cross(v1, Vector3_Scale(v1, 3.0f)), zero);
    check_vec3("Cross with itself", Vector3_Cross(v1, v1), zero);
    check_vec3("Cross Right x Up", Vector3_Cross(Vector3_Right, Vector3_Up), Vector3(0.0f, 0.0f, 1.0f));
    check_vec3("Cross Up x Forward", Vector3_Cross(Vector3_Up, Vector3_Forward), Vector3(1.0f, 0.0f, 0.0f));
    check_vec3("Cross Forward x Right", Vector3_Cross(Vector3_Forward, Vector3_Right), Vector3(0.0f, 1.0f, 0.0f));
    check_float("Cross is perpendicular to a", Vector3_Dot(Vector3_Cross(v1, v2), v1), 0.0f);
    check_float("Cross is perpendicular to b", Vector3_Dot(Vector3_Cross(v1, v2), v2), 0.0f);

    section("Normalize");

    check_vec3("Normalize v1", Vector3_Normalize(v1), Vector3(0.2672612f, 0.5345225f, 0.8017837f));
    check_float("Normalize v1 has unit length", Vector3_Len(Vector3_Normalize(v1)), 1.0f);
    check_vec3("Normalize (3, 4, 0)", Vector3_Normalize(Vector3(3.0f, 4.0f, 0.0f)), Vector3(0.6f, 0.8f, 0.0f));
    check_vec3("Normalize zero", Vector3_Normalize(zero), zero);
    check_vec3("Normalize tiny vector", Vector3_Normalize(Vector3(1e-8f, 0.0f, 0.0f)), zero);
    check_vec3("Normalize already unit", Vector3_Normalize(Vector3_Up), Vector3_Up);
    check_vec3("Normalize large vector", Vector3_Normalize(Vector3(0.0f, 0.0f, 1000.0f)), Vector3_Forward);
    check_vec3("Normalize negative", Vector3_Normalize(Vector3(0.0f, -5.0f, 0.0f)), Vector3_Down);

    section("Lerp");

    check_vec3("Lerp 0.6", Vector3_Lerp(v1, v2, 0.6f), Vector3(1.6f, 2.0f, 2.4f));
    check_vec3("Lerp t=0", Vector3_Lerp(v1, v2, 0.0f), v1);
    check_vec3("Lerp t=1", Vector3_Lerp(v1, v2, 1.0f), v2);
    check_vec3("Lerp t=0.5", Vector3_Lerp(zero, Vector3(10.0f, 20.0f, 30.0f), 0.5f), Vector3(5.0f, 10.0f, 15.0f));
    check_vec3("Lerp extrapolation t=2", Vector3_Lerp(v1, v2, 2.0f), Vector3(3.0f, 2.0f, 1.0f));
    check_vec3("Lerp extrapolation t=-1", Vector3_Lerp(v1, v2, -1.0f), Vector3(0.0f, 2.0f, 4.0f));
    check_vec3("Lerp same vectors", Vector3_Lerp(v1, v1, 0.3f), v1);

    section("Reflect, Project, Reject");

    check_vec3("Reflect v1 n", Vector3_Reflect(v1, n), Vector3(1.0f, -2.0f, 3.0f));
    check_vec3("Reflect 45 degrees", Vector3_Reflect(Vector3(1.0f, -1.0f, 0.0f), n), Vector3(1.0f, 1.0f, 0.0f));
    check_vec3("Reflect parallel to surface", Vector3_Reflect(Vector3(1.0f, 0.0f, 0.0f), n), Vector3(1.0f, 0.0f, 0.0f));
    check_vec3("Reflect along normal", Vector3_Reflect(Vector3(0.0f, -3.0f, 0.0f), n), Vector3(0.0f, 3.0f, 0.0f));
    check_float("Reflect preserves length", Vector3_Len(Vector3_Reflect(v1, n)), Vector3_Len(v1));
    check_vec3("Reflect twice returns original", Vector3_Reflect(Vector3_Reflect(v1, n), n), v1);

    check_vec3("Project v1 onto", Vector3_Project(v1, onto), Vector3(1.0f, 0.0f, 0.0f));
    check_vec3("Project onto non unit vector", Vector3_Project(Vector3(3.0f, 4.0f, 5.0f), Vector3(0.0f, 0.0f, 2.0f)), Vector3(0.0f, 0.0f, 5.0f));
    check_vec3("Project onto zero", Vector3_Project(v1, zero), zero);
    check_vec3("Project perpendicular", Vector3_Project(Vector3_Up, onto), zero);
    check_vec3("Project onto itself", Vector3_Project(v1, v1), v1);
    check_vec3("Project onto opposite direction", Vector3_Project(Vector3(2.0f, 0.0f, 0.0f), Vector3(-1.0f, 0.0f, 0.0f)), Vector3(2.0f, 0.0f, 0.0f));

    check_vec3("Reject v1 onto", Vector3_Reject(v1, onto), Vector3(0.0f, 2.0f, 3.0f));
    check_vec3("Reject onto zero", Vector3_Reject(v1, zero), v1);
    check_vec3("Project + Reject = v", Vector3_Add(Vector3_Project(v1, v2), Vector3_Reject(v1, v2)), v1);
    check_float("Reject is perpendicular to onto", Vector3_Dot(Vector3_Reject(v1, v2), v2), 0.0f);
    check_vec3("Reject parallel", Vector3_Reject(Vector3(5.0f, 0.0f, 0.0f), onto), zero);

    section("Angle");

    check_float("Angle v1 v2", Vector3_Angle(v1, v2), 0.387597f);
    check_float("Angle Right Up", Vector3_Angle(Vector3_Right, Vector3_Up), PI * 0.5f);
    check_float("Angle Right Left", Vector3_Angle(Vector3_Right, Vector3_Left), PI);
    check_float("Angle parallel", Vector3_Angle(Vector3_Right, Vector3_Right), 0.0f);
    check_float("Angle 45 degrees", Vector3_Angle(Vector3_Right, Vector3(1.0f, 1.0f, 0.0f)), PI * 0.25f);
    check_float("Angle ignores magnitude", Vector3_Angle(Vector3_Right, Vector3(0.0f, 5.0f, 0.0f)), PI * 0.5f);
    check_float("Angle symmetric", Vector3_Angle(v2, v1), Vector3_Angle(v1, v2));
    check_float("Angle with zero vector", Vector3_Angle(v1, zero), 0.0f);
    check_float("Angle both zero", Vector3_Angle(zero, zero), 0.0f);
    check_float("Angle identical non unit vectors", Vector3_Angle(v1, v1), 0.0f);

    section("MoveToward");

    check_vec3("MoveToward v1 v2 0.5", Vector3_MoveToward(v1, v2, 0.5f), Vector3(1.3535534f, 2.0f, 2.6464466f));
    check_vec3("MoveToward large delta reaches target", Vector3_MoveToward(v1, v2, 10.0f), v2);
    check_vec3("MoveToward exact distance reaches target", Vector3_MoveToward(zero, Vector3(0.0f, 0.0f, 3.0f), 3.0f), Vector3(0.0f, 0.0f, 3.0f));
    check_vec3("MoveToward along X", Vector3_MoveToward(zero, Vector3(10.0f, 0.0f, 0.0f), 3.0f), Vector3(3.0f, 0.0f, 0.0f));
    check_vec3("MoveToward already at target", Vector3_MoveToward(v1, v1, 1.0f), v1);
    check_vec3("MoveToward zero delta", Vector3_MoveToward(v1, v2, 0.0f), v1);
    check_float("MoveToward travels exactly delta", Vector3_Distance(zero, Vector3_MoveToward(zero, Vector3(3.0f, 4.0f, 12.0f), 2.0f)), 2.0f);
    check_float("MoveToward gets closer", Vector3_Distance(Vector3_MoveToward(v1, Vector3(10.0f, 10.0f, 10.0f), 1.0f), Vector3(10.0f, 10.0f, 10.0f)), Vector3_Distance(v1, Vector3(10.0f, 10.0f, 10.0f)) - 1.0f);

    section("Clamp and ClampMagnitude");

    check_vec3("Clamp v1", Vector3_Clamp(v1, minBounds, maxBounds), Vector3(1.0f, 1.5f, 1.5f));
    check_vec3("Clamp inside bounds", Vector3_Clamp(Vector3(0.0f, 0.5f, -0.5f), minBounds, maxBounds), Vector3(0.0f, 0.5f, -0.5f));
    check_vec3("Clamp below bounds", Vector3_Clamp(Vector3(-5.0f, -5.0f, -5.0f), minBounds, maxBounds), minBounds);
    check_vec3("Clamp above bounds", Vector3_Clamp(Vector3(9.0f, 9.0f, 9.0f), minBounds, maxBounds), maxBounds);
    check_vec3("Clamp mixed", Vector3_Clamp(Vector3(-5.0f, 0.0f, 9.0f), minBounds, maxBounds), Vector3(-1.0f, 0.0f, 1.5f));
    check_vec3("Clamp on bounds", Vector3_Clamp(maxBounds, minBounds, maxBounds), maxBounds);

    check_vec3("ClampMagnitude v1 2", Vector3_ClampMagnitude(v1, 2.0f), Vector3(0.5345225f, 1.069045f, 1.6035675f));
    check_float("ClampMagnitude result length", Vector3_Len(Vector3_ClampMagnitude(v1, 2.0f)), 2.0f);
    check_vec3("ClampMagnitude inside", Vector3_ClampMagnitude(Vector3_Right, 2.0f), Vector3_Right);
    check_vec3("ClampMagnitude exact length", Vector3_ClampMagnitude(Vector3(3.0f, 4.0f, 0.0f), 5.0f), Vector3(3.0f, 4.0f, 0.0f));
    check_vec3("ClampMagnitude zero max", Vector3_ClampMagnitude(v1, 0.0f), zero);
    check_vec3("ClampMagnitude negative max", Vector3_ClampMagnitude(v1, -1.0f), zero);
    check_vec3("ClampMagnitude keeps direction", Vector3_Normalize(Vector3_ClampMagnitude(v1, 0.5f)), Vector3_Normalize(v1));
    check_vec3("ClampMagnitude zero vector", Vector3_ClampMagnitude(zero, 1.0f), zero);

    section("Min, Max, EqualsApprox");

    check_vec3("Min v1 v2", Vector3_Min(v1, v2), Vector3(1.0f, 2.0f, 2.0f));
    check_vec3("Max v1 v2", Vector3_Max(v1, v2), Vector3(2.0f, 2.0f, 3.0f));
    check_vec3("Min negative", Vector3_Min(Vector3(-1.0f, 5.0f, 0.0f), Vector3(-2.0f, 6.0f, 1.0f)), Vector3(-2.0f, 5.0f, 0.0f));
    check_vec3("Max negative", Vector3_Max(Vector3(-1.0f, 5.0f, 0.0f), Vector3(-2.0f, 6.0f, 1.0f)), Vector3(-1.0f, 6.0f, 1.0f));
    check_vec3("Min with itself", Vector3_Min(v1, v1), v1);
    check_vec3("Max with itself", Vector3_Max(v1, v1), v1);

    check_bool("EqualsApprox(v1, v2, 0.1)", Vector3_EqualsApprox(v1, v2, 0.1f), false);
    check_bool("EqualsApprox(v1, v1, 0)", Vector3_EqualsApprox(v1, v1, 0.0f), true);
    check_bool("EqualsApprox small diff", Vector3_EqualsApprox(v1, Vector3(1.05f, 2.05f, 3.05f), 0.1f), true);
    check_bool("EqualsApprox one component off", Vector3_EqualsApprox(v1, Vector3(1.0f, 2.0f, 3.5f), 0.1f), false);
    check_bool("EqualsApprox large eps", Vector3_EqualsApprox(v1, v2, 2.0f), true);
    check_bool("EqualsApprox symmetric", Vector3_EqualsApprox(v2, v1, 0.1f), false);

    printf("\n%d / %d checks passed\n", g_total - g_failed, g_total);

    return g_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}