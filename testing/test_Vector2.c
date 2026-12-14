#include "../src/core/Vector2.h"
#include <stdio.h>
#include <stdlib.h>

#define BR printf("\n")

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

int main() {
    Vector2 v1 = Vector2(1.0f, 2.0f);
    Vector2 v2 = Vector2(2.0f);
    Vector2 n = Vector2(0.0f, 1.0f);
    Vector2 onto = Vector2(1.0f, 0.0f);
    Vector2 minBounds = Vector2(-1.0f, -1.0f);
    Vector2 maxBounds = Vector2(1.5f, 1.5f);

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

    return EXIT_SUCCESS;
}