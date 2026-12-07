//
// Created by killian on 12/7/26.
//
#include "../src/Vector.h"
#include <stdio.h>
#include <stdlib.h>

#define BR printf("\n")
void debug_message(const char* message, Vector3 v) {
    printf("%s : ", message);
    Vector3_Print(v);
    BR;
};
void debug_message_float(const char* message, float v) {
    printf("%s : %f\n", message,v);
};

/*
void Vector3_Print(Vector3 v);
float Vector3_Size(Vector3 v);
float Vector3_Distance(Vector3 a, Vector3 b);
Vector3 Vector3_Add(Vector3 a, Vector3 b);
Vector3 Vector3_Sub(Vector3 a, Vector3 b);
Vector3 Vector3_Mul(Vector3 a, Vector3 b);
Vector3 Vector3_Scale(Vector3 v, float s);
Vector3 Vector3_Div(Vector3 a, Vector3 b);
Vector3 Vector3_Neg(Vector3 v);
Vector3 Vector3_Cross(Vector3 a, Vector3 b);
float Vector3_Dot(Vector3 a, Vector3 b);
Vector3 Vector3_Normalize(Vector3 v);
Vector3 Vector3_Lerp(Vector3 a, Vector3 b, float t);
*/

int main() {
    Vector3 v1 = Vector3(1.0, 2.0, 3.0);
    Vector3 v2 = Vector3(2.0);

    debug_message("Vector3 v1", v1);
    debug_message("Vector3 v2", v2);
    debug_message_float("Size v1", Vector3_Size(v1));
    debug_message_float("Distance v1 v2", Vector3_Distance(v1, v2));
    debug_message("Vector3 v1 + v2", Vector3_Add(v1,v2));
    debug_message("Vector3 v1 - v2", Vector3_Sub(v1,v2));
    debug_message("Vector3 v1 * v2", Vector3_Mul(v1,v2));
    debug_message("Vector3 v1 * 5", Vector3_Scale(v1,5));
    debug_message("Vector3 v1 / v2", Vector3_Div(v1,v2));
    debug_message("Vector3 -v1", Vector3_Neg(v1));
    debug_message("Vector3 v1 cross v2", Vector3_Cross(v1, v2));
    debug_message_float("v1 dot v2", Vector3_Dot(v1, v2));
    debug_message("Vector3 v1 Normalized", Vector3_Normalize(v1));
    debug_message("Lerp(v1, v2, 0.6)", Vector3_Lerp(v1, v2, 0.6));

    return EXIT_SUCCESS;
}