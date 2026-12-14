#include "Matrix3.h"
#include <stdio.h>
#include <math.h>

void Matrix3_Print(Matrix3 mat) {
    for (int row = 0; row < 3; ++row) {
        printf("[ %f, %f, %f ]\n",
               mat.m[row + 0] + 0.0f,
               mat.m[row + 3] + 0.0f,
               mat.m[row + 6] + 0.0f);
    }
}

Matrix3 Matrix3_Identity(void) {
    return (Matrix3){
        .m = {
            1.0f, 0.0f, 0.0f,
            0.0f, 1.0f, 0.0f,
            0.0f, 0.0f, 1.0f
        }
    };
}

Matrix3 Matrix3_Zero(void) {
    return (Matrix3){
        .m = {
            0.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 0.0f
        }
    };
}

Matrix3 Matrix3_Add(Matrix3 left, Matrix3 right) {
    Matrix3 res;
    for (int i = 0; i < 9; ++i) {
        res.m[i] = left.m[i] + right.m[i];
    }
    return res;
}

Matrix3 Matrix3_Sub(Matrix3 left, Matrix3 right) {
    Matrix3 res;
    for (int i = 0; i < 9; ++i) {
        res.m[i] = left.m[i] - right.m[i];
    }
    return res;
}

Matrix3 Matrix3_Scale(Matrix3 mat, float s) {
    Matrix3 res;
    for (int i = 0; i < 9; ++i) {
        res.m[i] = mat.m[i] * s;
    }
    return res;
}

Matrix3 Matrix3_Mul(Matrix3 left, Matrix3 right) {
    Matrix3 res;
    for (int col = 0; col < 3; ++col) {
        for (int row = 0; row < 3; ++row) {
            res.m[col * 3 + row] =
                left.m[0 * 3 + row] * right.m[col * 3 + 0] +
                left.m[1 * 3 + row] * right.m[col * 3 + 1] +
                left.m[2 * 3 + row] * right.m[col * 3 + 2];
        }
    }
    return res;
}

Matrix3 Matrix3_Transpose(Matrix3 mat) {
    Matrix3 res;
    for (int col = 0; col < 3; ++col) {
        for (int row = 0; row < 3; ++row) {
            res.m[row * 3 + col] = mat.m[col * 3 + row];
        }
    }
    return res;
}

float Matrix3_Determinant(Matrix3 mat) {
    float a00 = mat.m[0], a01 = mat.m[3], a02 = mat.m[6];
    float a10 = mat.m[1], a11 = mat.m[4], a12 = mat.m[7];
    float a20 = mat.m[2], a21 = mat.m[5], a22 = mat.m[8];

    return a00 * (a11 * a22 - a12 * a21) -
           a01 * (a10 * a22 - a12 * a20) +
           a02 * (a10 * a21 - a11 * a20);
}

Matrix3 Matrix3_Inverse(Matrix3 mat) {
    float a00 = mat.m[0], a01 = mat.m[3], a02 = mat.m[6];
    float a10 = mat.m[1], a11 = mat.m[4], a12 = mat.m[7];
    float a20 = mat.m[2], a21 = mat.m[5], a22 = mat.m[8];

    float m00 =  (a11 * a22 - a12 * a21);
    float m10 = -(a10 * a22 - a12 * a20);
    float m20 =  (a10 * a21 - a11 * a20);

    float m01 = -(a01 * a22 - a02 * a21);
    float m11 =  (a00 * a22 - a02 * a20);
    float m21 = -(a00 * a21 - a01 * a20);

    float m02 =  (a01 * a12 - a02 * a11);
    float m12 = -(a00 * a12 - a02 * a10);
    float m22 =  (a00 * a11 - a01 * a10);

    float det = a00 * m00 + a01 * m10 + a02 * m20;
    if (fabsf(det) <= 1e-12f) {
        return Matrix3_Identity();
    }

    float invDet = 1.0f / det;

    return (Matrix3){
        .m = {
            m00 * invDet, m10 * invDet, m20 * invDet,
            m01 * invDet, m11 * invDet, m21 * invDet,
            m02 * invDet, m12 * invDet, m22 * invDet
        }
    };
}

Matrix3 Matrix3_Translate(Vector2 v) {
    return (Matrix3){
        .m = {
            1.0f, 0.0f, 0.0f,
            0.0f, 1.0f, 0.0f,
            v.x,  v.y,  1.0f
        }
    };
}

Matrix3 Matrix3_Rotate(float angleRad) {
    float c = cosf(angleRad);
    float s = sinf(angleRad);
    return (Matrix3){
        .m = {
            c,    s,    0.0f,
            -s,   c,    0.0f,
            0.0f, 0.0f, 1.0f
        }
    };
}

Matrix3 Matrix3_ScaleVec(Vector2 v) {
    return (Matrix3){
        .m = {
            v.x,  0.0f, 0.0f,
            0.0f, v.y,  0.0f,
            0.0f, 0.0f, 1.0f
        }
    };
}

Vector2 Matrix3_TransformPoint(Matrix3 mat, Vector2 v) {
    float x = mat.m[0] * v.x + mat.m[3] * v.y + mat.m[6];
    float y = mat.m[1] * v.x + mat.m[4] * v.y + mat.m[7];
    float w = mat.m[2] * v.x + mat.m[5] * v.y + mat.m[8];
    if (fabsf(w) > 1e-12f && fabsf(w - 1.0f) > 1e-12f) {
        return Vector2(x / w, y / w);
    }
    return Vector2(x, y);
}

Vector2 Matrix3_TransformDirection(Matrix3 mat, Vector2 v) {
    return Vector2(
        mat.m[0] * v.x + mat.m[3] * v.y,
        mat.m[1] * v.x + mat.m[4] * v.y
    );
}

bool Matrix3_EqualsApprox(Matrix3 a, Matrix3 b, float epsilon) {
    for (int i = 0; i < 9; ++i) {
        if (fabsf(a.m[i] - b.m[i]) > epsilon) {
            return false;
        }
    }
    return true;
}