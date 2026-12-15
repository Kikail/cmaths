//
// Created by killian on 12/7/26.
//

#ifndef CMATHS_VECTOR3_H
#define CMATHS_VECTOR3_H

#include <stdbool.h>

#define VEC3_1(s)       ((Vector3){ (s), (s), (s) })
#define VEC3_3(x, y, z) ((Vector3){ (x), (y), (z) })
#define GET_VEC3_MACRO(_1, _2, _3, NAME, ...) NAME
#define Vector3(...) GET_VEC3_MACRO(__VA_ARGS__, VEC3_3, VEC3_2, VEC3_1)(__VA_ARGS__)

typedef struct Vector3 {
    float x, y, z;
}Vector3;

#define Vector3_Right       Vector3(1.0f, 0.0f, 0.0f)
#define Vector3_Left        Vector3(-1.0f, 0.0f, 0.0f)
#define Vector3_Forward     Vector3(0.0f, 0.0f, 1.0f)
#define Vector3_Backward    Vector3(0.0f, 0.0f, -1.0f)
#define Vector3_Up          Vector3(0.0f, 1.0f, 0.0f)
#define Vector3_Down        Vector3(0.0f, -1.0f, 0.0f)

void Vector3_Print(Vector3 v);
float Vector3_Len(Vector3 v);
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
float Vector3_LenSquared(Vector3 v);
Vector3 Vector3_Reflect(Vector3 v, Vector3 n);
Vector3 Vector3_Project(Vector3 v, Vector3 onto);
Vector3 Vector3_Reject(Vector3 v, Vector3 onto);
float Vector3_Angle(Vector3 v1, Vector3 v2);
Vector3 Vector3_MoveToward(Vector3 v, Vector3 target, float maxDelta);
Vector3 Vector3_Clamp(Vector3 v, Vector3 min, Vector3 max);
Vector3 Vector3_ClampMagnitude(Vector3 v, float maxLen);
Vector3 Vector3_Min(Vector3 a, Vector3 b);
Vector3 Vector3_Max(Vector3 a, Vector3 b);
bool Vector3_EqualsApprox(Vector3 a, Vector3 b, float epsilon);

#endif //CMATHS_VECTOR3_H
