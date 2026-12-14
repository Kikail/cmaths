#include "../src/core/MathUtils.h"
#include <stdio.h>
#include <stdlib.h>

#define BR printf("\n")

void debug_message_float(const char* message, float v) {
    printf("%s : %f\n", message, v + 0.0f);
}

void debug_message_bool(const char* message, bool v) {
    printf("%s : %s\n", message, v ? "true" : "false");
}

int main(void) {
    float deg = 90.0f;
    float rad = Math_DegToRad(deg);
    float backToDeg = Math_RadToDeg(rad);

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

    return EXIT_SUCCESS;
}