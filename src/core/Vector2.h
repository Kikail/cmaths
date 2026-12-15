//
// Created by killian on 12/7/26.
//

#ifndef CMATHS_VECTOR2_H
#define CMATHS_VECTOR2_H

#include <stdbool.h>

#define VEC2_1(s)       ((Vector2){ (s), (s) })
#define VEC2_2(x, y)    ((Vector2){ (x), (y) })
#define GET_VEC2_MACRO(_1, _2, NAME, ...) NAME
#define Vector2(...) GET_VEC2_MACRO(__VA_ARGS__, VEC2_2, VEC2_1)(__VA_ARGS__)

typedef struct Vector2 {
    float x, y;
}Vector2;

#define Vector2_Right       Vector2(1.0f, 0.0f)
#define Vector2_Left        Vector2(-1.0f, 0.0f)
#define Vector2_Up          Vector2(0.0f, 1.0f)
#define Vector2_Down        Vector2(0.0f, -1.0f)

void Vector2_Print(Vector2 v);
float Vector2_Len(Vector2 v);
float Vector2_Distance(Vector2 a, Vector2 b);
Vector2 Vector2_Add(Vector2 a, Vector2 b);
Vector2 Vector2_Sub(Vector2 a, Vector2 b);
Vector2 Vector2_Mul(Vector2 a, Vector2 b);
Vector2 Vector2_Scale(Vector2 v, float s);
Vector2 Vector2_Div(Vector2 a, Vector2 b);
Vector2 Vector2_Neg(Vector2 v);
float Vector2_Cross(Vector2 a, Vector2 b);
float Vector2_Dot(Vector2 a, Vector2 b);
Vector2 Vector2_Normalize(Vector2 v);
Vector2 Vector2_Lerp(Vector2 a, Vector2 b, float t);
float Vector2_LenSquared(Vector2 v);
Vector2 Vector2_Reflect(Vector2 v, Vector2 n);
Vector2 Vector2_Project(Vector2 v, Vector2 onto);
Vector2 Vector2_Reject(Vector2 v, Vector2 onto);
float Vector2_Angle(Vector2 v1, Vector2 v2);
Vector2 Vector2_MoveToward(Vector2 v, Vector2 target, float maxDelta);
Vector2 Vector2_Clamp(Vector2 v, Vector2 min, Vector2 max);
Vector2 Vector2_ClampMagnitude(Vector2 v, float maxLen);
Vector2 Vector2_Min(Vector2 a, Vector2 b);
Vector2 Vector2_Max(Vector2 a, Vector2 b);
bool Vector2_EqualsApprox(Vector2 a, Vector2 b, float epsilon);

#endif //CMATHS_VECTOR2_H
