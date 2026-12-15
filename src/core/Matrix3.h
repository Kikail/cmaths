#ifndef CMATHS_MATRIX3_H
#define CMATHS_MATRIX3_H

#include <stdbool.h>
#include "Vector2.h"

typedef struct Matrix3{
    float m[9];
} Matrix3;

void Matrix3_Print(Matrix3 mat);
Matrix3 Matrix3_Identity(void);
Matrix3 Matrix3_Zero(void);
Matrix3 Matrix3_Add(Matrix3 left, Matrix3 right);
Matrix3 Matrix3_Sub(Matrix3 left, Matrix3 right);
Matrix3 Matrix3_Scale(Matrix3 mat, float s);
Matrix3 Matrix3_Mul(Matrix3 left, Matrix3 right);
Matrix3 Matrix3_Transpose(Matrix3 mat);
float Matrix3_Determinant(Matrix3 mat);
Matrix3 Matrix3_Inverse(Matrix3 mat);
Matrix3 Matrix3_Translate(Vector2 v);
Matrix3 Matrix3_Rotate(float angleRad);
Matrix3 Matrix3_ScaleVec(Vector2 v);
Vector2 Matrix3_TransformPoint(Matrix3 mat, Vector2 v);
Vector2 Matrix3_TransformDirection(Matrix3 mat, Vector2 v);
bool Matrix3_EqualsApprox(Matrix3 a, Matrix3 b, float epsilon);

#endif