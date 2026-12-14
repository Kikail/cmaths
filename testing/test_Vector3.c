#include "../src/core/Vector3.h"
#include <stdio.h>
#include <stdlib.h>

#define BR printf("\n")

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

int main() {
    Vector3 v1 = Vector3(1.0f, 2.0f, 3.0f);
    Vector3 v2 = Vector3(2.0f);
    Vector3 n = Vector3(0.0f, 1.0f, 0.0f);
    Vector3 onto = Vector3(1.0f, 0.0f, 0.0f);
    Vector3 minBounds = Vector3(-1.0f, -1.0f, -1.0f);
    Vector3 maxBounds = Vector3(1.5f, 1.5f, 1.5f);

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

    return EXIT_SUCCESS;
}