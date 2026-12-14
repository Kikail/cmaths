#include "../src/core/MathUtils.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define BR printf("\n")
#define EPS 1e-4f
#define PI 3.1415927f
#define HALF_PI 1.5707963f

static int g_total = 0;
static int g_failed = 0;

void debug_message_float(const char* message, float v) {
    printf("%s : %f\n", message, v + 0.0f);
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

static void check_angle(const char* message, float actual, float expected) {
    float diff = atan2f(sinf(actual - expected), cosf(actual - expected));
    begin_check(message, fabsf(diff) <= EPS);
    printf("%f (expected %f, modulo 2 pi)\n", actual + 0.0f, expected + 0.0f);
}

static void check_finite(const char* message, float actual) {
    begin_check(message, isfinite(actual) != 0);
    printf("%f\n", actual + 0.0f);
}

int main(void) {
    float deg = 90.0f;
    float rad = Math_DegToRad(deg);
    float backToDeg = Math_RadToDeg(rad);

    section("Overview");

    debug_message_float("DegToRad(90.0)", rad);
    debug_message_float("RadToDeg(rad)", backToDeg);
    debug_message_bool("Roundtrip approx 90.0", Math_EqualsApprox(backToDeg, deg, 1e-4f));
    BR;

    debug_message_float("Clamp(-2.5, 0.0, 10.0)", Math_Clamp(-2.5f, 0.0f, 10.0f));
    debug_message_float("Clamp(15.0, 0.0, 10.0)", Math_Clamp(15.0f, 0.0f, 10.0f));
    debug_message_float("Clamp(4.2, 0.0, 10.0)", Math_Clamp(4.2f, 0.0f, 10.0f));
    debug_message_float("Clamp01(1.8)", Math_Clamp01(1.8f));
    debug_message_float("Clamp01(-0.3)", Math_Clamp01(-0.3f));
    BR;

    debug_message_float("Lerp(0.0, 10.0, 0.25)", Math_Lerp(0.0f, 10.0f, 0.25f));
    debug_message_float("Lerp(0.0, 10.0, 1.5) [clamped]", Math_Lerp(0.0f, 10.0f, 1.5f));
    debug_message_float("LerpUnclamped(0.0, 10.0, 1.5)", Math_LerpUnclamped(0.0f, 10.0f, 1.5f));
    debug_message_float("InverseLerp(10.0, 20.0, 12.5)", Math_InverseLerp(10.0f, 20.0f, 12.5f));
    debug_message_float("InverseLerp(5.0, 5.0, 5.0) [equal edges]", Math_InverseLerp(5.0f, 5.0f, 5.0f));
    BR;

    debug_message_float("SmoothStep(0.0, 1.0, 0.0)", Math_SmoothStep(0.0f, 1.0f, 0.0f));
    debug_message_float("SmoothStep(0.0, 1.0, 0.5)", Math_SmoothStep(0.0f, 1.0f, 0.5f));
    debug_message_float("SmoothStep(0.0, 1.0, 1.0)", Math_SmoothStep(0.0f, 1.0f, 1.0f));
    debug_message_float("SmootherStep(0.0, 1.0, 0.5)", Math_SmootherStep(0.0f, 1.0f, 0.5f));
    debug_message_float("SmoothStep(2.0, 2.0, 3.0) [equal edges]", Math_SmoothStep(2.0f, 2.0f, 3.0f));
    BR;

    debug_message_float("MoveToward(0.0, 10.0, 3.0)", Math_MoveToward(0.0f, 10.0f, 3.0f));
    debug_message_float("MoveToward(8.0, 10.0, 5.0)", Math_MoveToward(8.0f, 10.0f, 5.0f));
    debug_message_float("WrapAngleRad(4.0)", Math_WrapAngleRad(4.0f));
    debug_message_float("LerpAngleRad(3.0, -3.0, 0.5)", Math_LerpAngleRad(3.0f, -3.0f, 0.5f));
    debug_message_bool("EqualsApprox(1.0, 1.00005, 1e-4)", Math_EqualsApprox(1.0f, 1.00005f, 1e-4f));

    section("DegToRad and RadToDeg");

    check_float("DegToRad(0)", Math_DegToRad(0.0f), 0.0f);
    check_float("DegToRad(90)", Math_DegToRad(90.0f), HALF_PI);
    check_float("DegToRad(180)", Math_DegToRad(180.0f), PI);
    check_float("DegToRad(360)", Math_DegToRad(360.0f), 2.0f * PI);
    check_float("DegToRad(-90)", Math_DegToRad(-90.0f), -HALF_PI);
    check_float("DegToRad(45)", Math_DegToRad(45.0f), PI * 0.25f);
    check_float("RadToDeg(0)", Math_RadToDeg(0.0f), 0.0f);
    check_float("RadToDeg(pi/2)", Math_RadToDeg(HALF_PI), 90.0f);
    check_float("RadToDeg(pi)", Math_RadToDeg(PI), 180.0f);
    check_float("RadToDeg(2 pi)", Math_RadToDeg(2.0f * PI), 360.0f);
    check_float("RadToDeg(-pi)", Math_RadToDeg(-PI), -180.0f);
    check_float("Roundtrip 33.3 degrees", Math_RadToDeg(Math_DegToRad(33.3f)), 33.3f);
    check_float("Roundtrip -170 degrees", Math_RadToDeg(Math_DegToRad(-170.0f)), -170.0f);
    check_bool("Roundtrip approx 90.0", Math_EqualsApprox(backToDeg, deg, 1e-4f), true);

    section("Clamp and Clamp01");

    check_float("Clamp(-2.5, 0, 10)", Math_Clamp(-2.5f, 0.0f, 10.0f), 0.0f);
    check_float("Clamp(15, 0, 10)", Math_Clamp(15.0f, 0.0f, 10.0f), 10.0f);
    check_float("Clamp(4.2, 0, 10)", Math_Clamp(4.2f, 0.0f, 10.0f), 4.2f);
    check_float("Clamp on lower bound", Math_Clamp(0.0f, 0.0f, 10.0f), 0.0f);
    check_float("Clamp on upper bound", Math_Clamp(10.0f, 0.0f, 10.0f), 10.0f);
    check_float("Clamp negative range inside", Math_Clamp(-5.0f, -10.0f, -1.0f), -5.0f);
    check_float("Clamp negative range below", Math_Clamp(-20.0f, -10.0f, -1.0f), -10.0f);
    check_float("Clamp negative range above", Math_Clamp(3.0f, -10.0f, -1.0f), -1.0f);
    check_float("Clamp degenerate range", Math_Clamp(5.0f, 2.0f, 2.0f), 2.0f);
    check_float("Clamp huge value", Math_Clamp(1e9f, -1.0f, 1.0f), 1.0f);
    check_float("Clamp01(1.8)", Math_Clamp01(1.8f), 1.0f);
    check_float("Clamp01(-0.3)", Math_Clamp01(-0.3f), 0.0f);
    check_float("Clamp01(0.5)", Math_Clamp01(0.5f), 0.5f);
    check_float("Clamp01(0)", Math_Clamp01(0.0f), 0.0f);
    check_float("Clamp01(1)", Math_Clamp01(1.0f), 1.0f);
    check_float("Clamp01(0.999)", Math_Clamp01(0.999f), 0.999f);

    section("Lerp, LerpUnclamped, InverseLerp");

    check_float("Lerp(0, 10, 0.25)", Math_Lerp(0.0f, 10.0f, 0.25f), 2.5f);
    check_float("Lerp t=0", Math_Lerp(3.0f, 7.0f, 0.0f), 3.0f);
    check_float("Lerp t=1", Math_Lerp(3.0f, 7.0f, 1.0f), 7.0f);
    check_float("Lerp t=0.5", Math_Lerp(-10.0f, 10.0f, 0.5f), 0.0f);
    check_float("Lerp t=1.5 clamped", Math_Lerp(0.0f, 10.0f, 1.5f), 10.0f);
    check_float("Lerp t=-0.5 clamped", Math_Lerp(0.0f, 10.0f, -0.5f), 0.0f);
    check_float("Lerp decreasing range", Math_Lerp(10.0f, 0.0f, 0.25f), 7.5f);
    check_float("Lerp same endpoints", Math_Lerp(4.0f, 4.0f, 0.7f), 4.0f);
    check_float("Lerp negative range", Math_Lerp(-4.0f, -2.0f, 0.5f), -3.0f);

    check_float("LerpUnclamped(0, 10, 1.5)", Math_LerpUnclamped(0.0f, 10.0f, 1.5f), 15.0f);
    check_float("LerpUnclamped(0, 10, -0.5)", Math_LerpUnclamped(0.0f, 10.0f, -0.5f), -5.0f);
    check_float("LerpUnclamped(0, 10, 0.5)", Math_LerpUnclamped(0.0f, 10.0f, 0.5f), 5.0f);
    check_float("LerpUnclamped t=0", Math_LerpUnclamped(3.0f, 7.0f, 0.0f), 3.0f);
    check_float("LerpUnclamped t=1", Math_LerpUnclamped(3.0f, 7.0f, 1.0f), 7.0f);
    check_float("LerpUnclamped t=2", Math_LerpUnclamped(3.0f, 7.0f, 2.0f), 11.0f);
    check_float("LerpUnclamped decreasing range", Math_LerpUnclamped(10.0f, 0.0f, 1.5f), -5.0f);

    check_float("InverseLerp(10, 20, 12.5)", Math_InverseLerp(10.0f, 20.0f, 12.5f), 0.25f);
    check_float("InverseLerp at start", Math_InverseLerp(10.0f, 20.0f, 10.0f), 0.0f);
    check_float("InverseLerp at end", Math_InverseLerp(10.0f, 20.0f, 20.0f), 1.0f);
    check_float("InverseLerp middle", Math_InverseLerp(10.0f, 20.0f, 15.0f), 0.5f);
    check_float("InverseLerp decreasing range", Math_InverseLerp(20.0f, 10.0f, 17.5f), 0.25f);
    check_float("InverseLerp negative range", Math_InverseLerp(-10.0f, 10.0f, 5.0f), 0.75f);
    check_float("InverseLerp inverts Lerp", Math_InverseLerp(3.0f, 9.0f, Math_Lerp(3.0f, 9.0f, 0.37f)), 0.37f);
    check_finite("InverseLerp equal edges is finite", Math_InverseLerp(5.0f, 5.0f, 5.0f));
    check_finite("InverseLerp equal edges other value is finite", Math_InverseLerp(5.0f, 5.0f, 9.0f));
    debug_message_float("InverseLerp(10, 20, 30) [out of range]", Math_InverseLerp(10.0f, 20.0f, 30.0f));
    debug_message_float("InverseLerp(10, 20, 0) [out of range]", Math_InverseLerp(10.0f, 20.0f, 0.0f));

    section("SmoothStep and SmootherStep");

    check_float("SmoothStep(0, 1, 0)", Math_SmoothStep(0.0f, 1.0f, 0.0f), 0.0f);
    check_float("SmoothStep(0, 1, 0.25)", Math_SmoothStep(0.0f, 1.0f, 0.25f), 0.15625f);
    check_float("SmoothStep(0, 1, 0.5)", Math_SmoothStep(0.0f, 1.0f, 0.5f), 0.5f);
    check_float("SmoothStep(0, 1, 0.75)", Math_SmoothStep(0.0f, 1.0f, 0.75f), 0.84375f);
    check_float("SmoothStep(0, 1, 1)", Math_SmoothStep(0.0f, 1.0f, 1.0f), 1.0f);
    check_float("SmoothStep below range", Math_SmoothStep(0.0f, 1.0f, -1.0f), 0.0f);
    check_float("SmoothStep above range", Math_SmoothStep(0.0f, 1.0f, 2.0f), 1.0f);
    check_float("SmoothStep(0, 10, 2.5)", Math_SmoothStep(0.0f, 10.0f, 2.5f), 0.15625f);
    check_float("SmoothStep(10, 20, 15)", Math_SmoothStep(10.0f, 20.0f, 15.0f), 0.5f);
    check_float("SmoothStep(10, 20, 5) below", Math_SmoothStep(10.0f, 20.0f, 5.0f), 0.0f);
    check_float("SmoothStep(10, 20, 25) above", Math_SmoothStep(10.0f, 20.0f, 25.0f), 1.0f);
    check_float("SmoothStep symmetry", Math_SmoothStep(0.0f, 1.0f, 0.3f) + Math_SmoothStep(0.0f, 1.0f, 0.7f), 1.0f);

    check_float("SmootherStep(0, 1, 0)", Math_SmootherStep(0.0f, 1.0f, 0.0f), 0.0f);
    check_float("SmootherStep(0, 1, 0.25)", Math_SmootherStep(0.0f, 1.0f, 0.25f), 0.1035156f);
    check_float("SmootherStep(0, 1, 0.5)", Math_SmootherStep(0.0f, 1.0f, 0.5f), 0.5f);
    check_float("SmootherStep(0, 1, 0.75)", Math_SmootherStep(0.0f, 1.0f, 0.75f), 0.8964844f);
    check_float("SmootherStep(0, 1, 1)", Math_SmootherStep(0.0f, 1.0f, 1.0f), 1.0f);
    check_float("SmootherStep below range", Math_SmootherStep(0.0f, 1.0f, -1.0f), 0.0f);
    check_float("SmootherStep above range", Math_SmootherStep(0.0f, 1.0f, 2.0f), 1.0f);
    check_float("SmootherStep(10, 20, 15)", Math_SmootherStep(10.0f, 20.0f, 15.0f), 0.5f);
    check_float("SmootherStep symmetry", Math_SmootherStep(0.0f, 1.0f, 0.3f) + Math_SmootherStep(0.0f, 1.0f, 0.7f), 1.0f);

    bool smoothMonotonic = true;
    bool smootherMonotonic = true;
    float prevSmooth = Math_SmoothStep(0.0f, 1.0f, 0.0f);
    float prevSmoother = Math_SmootherStep(0.0f, 1.0f, 0.0f);
    for (int i = 1; i <= 100; ++i) {
        float x = (float)i / 100.0f;
        float a = Math_SmoothStep(0.0f, 1.0f, x);
        float b = Math_SmootherStep(0.0f, 1.0f, x);
        if (a < prevSmooth - 1e-6f) {
            smoothMonotonic = false;
        }
        if (b < prevSmoother - 1e-6f) {
            smootherMonotonic = false;
        }
        prevSmooth = a;
        prevSmoother = b;
    }
    check_bool("SmoothStep is monotonic on [0, 1]", smoothMonotonic, true);
    check_bool("SmootherStep is monotonic on [0, 1]", smootherMonotonic, true);

    check_finite("SmoothStep equal edges below is finite", Math_SmoothStep(2.0f, 2.0f, 1.0f));
    check_finite("SmoothStep equal edges above is finite", Math_SmoothStep(2.0f, 2.0f, 3.0f));
    check_finite("SmoothStep equal edges on edge is finite", Math_SmoothStep(2.0f, 2.0f, 2.0f));
    check_finite("SmootherStep equal edges is finite", Math_SmootherStep(2.0f, 2.0f, 3.0f));

    section("MoveToward");

    check_float("MoveToward(0, 10, 3)", Math_MoveToward(0.0f, 10.0f, 3.0f), 3.0f);
    check_float("MoveToward(8, 10, 5) reaches target", Math_MoveToward(8.0f, 10.0f, 5.0f), 10.0f);
    check_float("MoveToward(10, 0, 3)", Math_MoveToward(10.0f, 0.0f, 3.0f), 7.0f);
    check_float("MoveToward already at target", Math_MoveToward(5.0f, 5.0f, 3.0f), 5.0f);
    check_float("MoveToward zero delta", Math_MoveToward(0.0f, 10.0f, 0.0f), 0.0f);
    check_float("MoveToward negative direction", Math_MoveToward(0.0f, -10.0f, 3.0f), -3.0f);
    check_float("MoveToward exact distance", Math_MoveToward(0.0f, 3.0f, 3.0f), 3.0f);
    check_float("MoveToward across zero", Math_MoveToward(-1.0f, 5.0f, 2.0f), 1.0f);
    check_float("MoveToward negative target overshoot", Math_MoveToward(-8.0f, -10.0f, 5.0f), -10.0f);
    check_float("MoveToward small steps", Math_MoveToward(Math_MoveToward(0.0f, 1.0f, 0.25f), 1.0f, 0.25f), 0.5f);

    section("WrapAngleRad");

    check_angle("WrapAngleRad(0)", Math_WrapAngleRad(0.0f), 0.0f);
    check_float("WrapAngleRad(0) value", Math_WrapAngleRad(0.0f), 0.0f);
    check_float("WrapAngleRad(1) unchanged", Math_WrapAngleRad(1.0f), 1.0f);
    check_float("WrapAngleRad(-1) unchanged", Math_WrapAngleRad(-1.0f), -1.0f);
    check_float("WrapAngleRad(4)", Math_WrapAngleRad(4.0f), 4.0f - 2.0f * PI);
    check_float("WrapAngleRad(-4)", Math_WrapAngleRad(-4.0f), -4.0f + 2.0f * PI);
    check_float("WrapAngleRad(7)", Math_WrapAngleRad(7.0f), 7.0f - 2.0f * PI);
    check_float("WrapAngleRad(-7)", Math_WrapAngleRad(-7.0f), -7.0f + 2.0f * PI);
    check_float("WrapAngleRad(2 pi)", Math_WrapAngleRad(2.0f * PI), 0.0f);
    check_float("WrapAngleRad(-2 pi)", Math_WrapAngleRad(-2.0f * PI), 0.0f);
    check_float("WrapAngleRad(100)", Math_WrapAngleRad(100.0f), -0.5309649f);
    check_float("WrapAngleRad(3)", Math_WrapAngleRad(3.0f), 3.0f);
    check_float("WrapAngleRad(-3)", Math_WrapAngleRad(-3.0f), -3.0f);
    check_float("WrapAngleRad(pi/2 + 2 pi)", Math_WrapAngleRad(HALF_PI + 2.0f * PI), HALF_PI);

    bool wrapInRange = true;
    for (int i = -200; i <= 200; ++i) {
        float w = Math_WrapAngleRad((float)i * 0.37f);
        if (w < -PI - EPS || w > PI + EPS) {
            wrapInRange = false;
        }
    }
    check_bool("WrapAngleRad stays in [-pi, pi]", wrapInRange, true);

    bool wrapEquivalent = true;
    for (int i = -50; i <= 50; ++i) {
        float angle = (float)i * 0.61f;
        float w = Math_WrapAngleRad(angle);
        if (fabsf(sinf(w) - sinf(angle)) > 1e-3f || fabsf(cosf(w) - cosf(angle)) > 1e-3f) {
            wrapEquivalent = false;
        }
    }
    check_bool("WrapAngleRad keeps the same direction", wrapEquivalent, true);

    section("LerpAngleRad");

    check_float("LerpAngleRad(3, -3, 0.5) goes through pi", cosf(Math_LerpAngleRad(3.0f, -3.0f, 0.5f)), -1.0f);
    check_angle("LerpAngleRad(0, pi/2, 0.5)", Math_LerpAngleRad(0.0f, HALF_PI, 0.5f), PI * 0.25f);
    check_angle("LerpAngleRad t=0", Math_LerpAngleRad(0.3f, 1.2f, 0.0f), 0.3f);
    check_angle("LerpAngleRad t=1", Math_LerpAngleRad(0.3f, 1.2f, 1.0f), 1.2f);
    check_angle("LerpAngleRad(0.1, -0.1, 0.5)", Math_LerpAngleRad(0.1f, -0.1f, 0.5f), 0.0f);
    check_angle("LerpAngleRad(6.0, 0.5, 0.5) shortest path", Math_LerpAngleRad(6.0f, 0.5f, 0.5f), 0.1084074f);
    check_angle("LerpAngleRad(0.5, 6.0, 0.5) shortest path", Math_LerpAngleRad(0.5f, 6.0f, 0.5f), 0.1084074f);
    check_angle("LerpAngleRad same angle", Math_LerpAngleRad(1.0f, 1.0f, 0.7f), 1.0f);
    check_angle("LerpAngleRad(-1, 1, 0.25)", Math_LerpAngleRad(-1.0f, 1.0f, 0.25f), -0.5f);
    check_angle("LerpAngleRad equivalent angles", Math_LerpAngleRad(0.2f, 0.2f + 2.0f * PI, 0.5f), 0.2f);
    check_angle("LerpAngleRad quarter", Math_LerpAngleRad(0.0f, 1.0f, 0.25f), 0.25f);

    section("EqualsApprox");

    check_bool("EqualsApprox(1.0, 1.00005, 1e-4)", Math_EqualsApprox(1.0f, 1.00005f, 1e-4f), true);
    check_bool("EqualsApprox(1.0, 1.001, 1e-4)", Math_EqualsApprox(1.0f, 1.001f, 1e-4f), false);
    check_bool("EqualsApprox same value zero epsilon", Math_EqualsApprox(2.5f, 2.5f, 0.0f), true);
    check_bool("EqualsApprox different values zero epsilon", Math_EqualsApprox(2.5f, 2.6f, 0.0f), false);
    check_bool("EqualsApprox symmetric", Math_EqualsApprox(1.00005f, 1.0f, 1e-4f), true);
    check_bool("EqualsApprox negative values", Math_EqualsApprox(-3.0f, -3.00001f, 1e-4f), true);
    check_bool("EqualsApprox opposite signs", Math_EqualsApprox(-1.0f, 1.0f, 1e-4f), false);
    check_bool("EqualsApprox large epsilon", Math_EqualsApprox(0.0f, 5.0f, 10.0f), true);
    check_bool("EqualsApprox around zero", Math_EqualsApprox(0.0f, 1e-6f, 1e-4f), true);
    check_bool("EqualsApprox negative zero", Math_EqualsApprox(0.0f, -0.0f, 0.0f), true);

    printf("\n%d / %d checks passed\n", g_total - g_failed, g_total);

    return g_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}