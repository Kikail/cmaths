#ifndef CMATHS_MATRIX4_H
#define CMATHS_MATRIX4_H

#include <stdbool.h>
#include "Vector3.h"

typedef struct Matrix4 {
    float m[16];
} Matrix4;

void Matrix4_Print(Matrix4 mat);
Matrix4 Matrix4_Identity(void);
Matrix4 Matrix4_Zero(void);
Matrix4 Matrix4_Add(Matrix4 left, Matrix4 right);
Matrix4 Matrix4_Sub(Matrix4 left, Matrix4 right);
Matrix4 Matrix4_Scale(Matrix4 mat, float s);
Matrix4 Matrix4_Mul(Matrix4 left, Matrix4 right);
Matrix4 Matrix4_Transpose(Matrix4 mat);
float Matrix4_Determinant(Matrix4 mat);
Matrix4 Matrix4_Inverse(Matrix4 mat);
Matrix4 Matrix4_Translate(Vector3 v);
Matrix4 Matrix4_Rotate(Vector3 axis, float angleRad);
Matrix4 Matrix4_RotateX(float angleRad);
Matrix4 Matrix4_RotateY(float angleRad);
Matrix4 Matrix4_RotateZ(float angleRad);
Matrix4 Matrix4_ScaleVec(Vector3 v);
Vector3 Matrix4_TransformPoint(Matrix4 mat, Vector3 v);
Vector3 Matrix4_TransformDirection(Matrix4 mat, Vector3 v);
Matrix4 Matrix4_Frustum(float left, float right, float bottom, float top, float nearPlane, float farPlane);
Matrix4 Matrix4_Perspective(float fovYRad, float aspect, float nearPlane, float farPlane);
Matrix4 Matrix4_Ortho(float left, float right, float bottom, float top, float nearPlane, float farPlane);
Matrix4 Matrix4_LookAt(Vector3 eye, Vector3 target, Vector3 up);
bool Matrix4_EqualsApprox(Matrix4 a, Matrix4 b, float epsilon);

#endif