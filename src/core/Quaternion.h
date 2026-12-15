#ifndef CMATHS_QUATERNION_H
#define CMATHS_QUATERNION_H

#include <stdbool.h>
#include "Vector3.h"
#include "Matrix4.h"

typedef struct Quaternion{
    float x;
    float y;
    float z;
    float w;
} Quaternion;

void Quaternion_Print(Quaternion q);
Quaternion Quaternion_Identity(void);
Quaternion Quaternion_FromAxisAngle(Vector3 axis, float angleRad);
Quaternion Quaternion_FromEuler(float pitchX, float yawY, float rollZ);
Quaternion Quaternion_FromMatrix4(Matrix4 mat);
Matrix4 Quaternion_ToMatrix4(Quaternion q);
Quaternion Quaternion_Add(Quaternion a, Quaternion b);
Quaternion Quaternion_Sub(Quaternion a, Quaternion b);
Quaternion Quaternion_Scale(Quaternion q, float s);
Quaternion Quaternion_Mul(Quaternion a, Quaternion b);
float Quaternion_Dot(Quaternion a, Quaternion b);
float Quaternion_LenSquared(Quaternion q);
float Quaternion_Len(Quaternion q);
Quaternion Quaternion_Normalize(Quaternion q);
Quaternion Quaternion_Conjugate(Quaternion q);
Quaternion Quaternion_Inverse(Quaternion q);
Vector3 Quaternion_RotateVector3(Quaternion q, Vector3 v);
Quaternion Quaternion_Lerp(Quaternion a, Quaternion b, float t);
Quaternion Quaternion_Slerp(Quaternion a, Quaternion b, float t);
bool Quaternion_EqualsApprox(Quaternion a, Quaternion b, float epsilon);

#endif