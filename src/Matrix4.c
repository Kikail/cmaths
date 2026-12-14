#include "Matrix4.h"
#include <stdio.h>
#include <math.h>

void Matrix4_Print(Matrix4 mat) {
    for (int row = 0; row < 4; ++row) {
        printf("[ %f, %f, %f, %f ]\n",
               mat.m[row + 0],
               mat.m[row + 4],
               mat.m[row + 8],
               mat.m[row + 12]);
    }
}

Matrix4 Matrix4_Identity(void) {
    return (Matrix4){
        .m = {
            1.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 1.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 1.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f
        }
    };
}

Matrix4 Matrix4_Zero(void) {
    return (Matrix4){
        .m = {
            0.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 0.0f
        }
    };
}

Matrix4 Matrix4_Add(Matrix4 left, Matrix4 right) {
    Matrix4 res;
    for (int i = 0; i < 16; ++i) {
        res.m[i] = left.m[i] + right.m[i];
    }
    return res;
}

Matrix4 Matrix4_Sub(Matrix4 left, Matrix4 right) {
    Matrix4 res;
    for (int i = 0; i < 16; ++i) {
        res.m[i] = left.m[i] - right.m[i];
    }
    return res;
}

Matrix4 Matrix4_Scale(Matrix4 mat, float s) {
    Matrix4 res;
    for (int i = 0; i < 16; ++i) {
        res.m[i] = mat.m[i] * s;
    }
    return res;
}

Matrix4 Matrix4_Mul(Matrix4 left, Matrix4 right) {
    Matrix4 res;
    for (int col = 0; col < 4; ++col) {
        for (int row = 0; row < 4; ++row) {
            res.m[col * 4 + row] =
                left.m[0 * 4 + row] * right.m[col * 4 + 0] +
                left.m[1 * 4 + row] * right.m[col * 4 + 1] +
                left.m[2 * 4 + row] * right.m[col * 4 + 2] +
                left.m[3 * 4 + row] * right.m[col * 4 + 3];
        }
    }
    return res;
}

Matrix4 Matrix4_Transpose(Matrix4 mat) {
    Matrix4 res;
    for (int col = 0; col < 4; ++col) {
        for (int row = 0; row < 4; ++row) {
            res.m[row * 4 + col] = mat.m[col * 4 + row];
        }
    }
    return res;
}

float Matrix4_Determinant(Matrix4 mat) {
    float a00 = mat.m[0],  a01 = mat.m[4],  a02 = mat.m[8],  a03 = mat.m[12];
    float a10 = mat.m[1],  a11 = mat.m[5],  a12 = mat.m[9],  a13 = mat.m[13];
    float a20 = mat.m[2],  a21 = mat.m[6],  a22 = mat.m[10], a23 = mat.m[14];
    float a30 = mat.m[3],  a31 = mat.m[7],  a32 = mat.m[11], a33 = mat.m[15];

    float b00 = a00 * a11 - a01 * a10;
    float b01 = a00 * a12 - a02 * a10;
    float b02 = a00 * a13 - a03 * a10;
    float b03 = a01 * a12 - a02 * a11;
    float b04 = a01 * a13 - a03 * a11;
    float b05 = a02 * a13 - a03 * a12;
    float b06 = a20 * a31 - a21 * a30;
    float b07 = a20 * a32 - a22 * a30;
    float b08 = a20 * a33 - a23 * a30;
    float b09 = a21 * a32 - a22 * a31;
    float b10 = a21 * a33 - a23 * a31;
    float b11 = a22 * a33 - a23 * a32;

    return b00 * b11 - b01 * b10 + b02 * b09 + b03 * b08 - b04 * b07 + b05 * b06;
}

Matrix4 Matrix4_Inverse(Matrix4 mat) {
    float a00 = mat.m[0],  a01 = mat.m[4],  a02 = mat.m[8],  a03 = mat.m[12];
    float a10 = mat.m[1],  a11 = mat.m[5],  a12 = mat.m[9],  a13 = mat.m[13];
    float a20 = mat.m[2],  a21 = mat.m[6],  a22 = mat.m[10], a23 = mat.m[14];
    float a30 = mat.m[3],  a31 = mat.m[7],  a32 = mat.m[11], a33 = mat.m[15];

    float b00 = a00 * a11 - a01 * a10;
    float b01 = a00 * a12 - a02 * a10;
    float b02 = a00 * a13 - a03 * a10;
    float b03 = a01 * a12 - a02 * a11;
    float b04 = a01 * a13 - a03 * a11;
    float b05 = a02 * a13 - a03 * a12;
    float b06 = a20 * a31 - a21 * a30;
    float b07 = a20 * a32 - a22 * a30;
    float b08 = a20 * a33 - a23 * a30;
    float b09 = a21 * a32 - a22 * a31;
    float b10 = a21 * a33 - a23 * a31;
    float b11 = a22 * a33 - a23 * a32;

    float det = b00 * b11 - b01 * b10 + b02 * b09 + b03 * b08 - b04 * b07 + b05 * b06;
    if (fabsf(det) <= 1e-12f) {
        return Matrix4_Identity();
    }

    float invDet = 1.0f / det;

    Matrix4 inv;
    inv.m[0]  = (a11 * b11 - a12 * b10 + a13 * b09) * invDet;
    inv.m[4]  = (-a01 * b11 + a02 * b10 - a03 * b09) * invDet;
    inv.m[8]  = (a31 * b05 - a32 * b04 + a33 * b03) * invDet;
    inv.m[12] = (-a21 * b05 + a22 * b04 - a23 * b03) * invDet;

    inv.m[1]  = (-a10 * b11 + a12 * b08 - a13 * b07) * invDet;
    inv.m[5]  = (a00 * b11 - a02 * b08 + a03 * b07) * invDet;
    inv.m[9]  = (-a30 * b05 + a32 * b02 - a33 * b01) * invDet;
    inv.m[13] = (a20 * b05 - a22 * b02 + a23 * b01) * invDet;

    inv.m[2]  = (a10 * b10 - a11 * b08 + a13 * b06) * invDet;
    inv.m[6]  = (-a00 * b10 + a01 * b08 - a03 * b06) * invDet;
    inv.m[10] = (a30 * b04 - a31 * b02 + a33 * b00) * invDet;
    inv.m[14] = (-a20 * b04 + a21 * b02 - a23 * b00) * invDet;

    inv.m[3]  = (-a10 * b09 + a11 * b07 - a12 * b06) * invDet;
    inv.m[7]  = (a00 * b09 - a01 * b07 + a02 * b06) * invDet;
    inv.m[11] = (-a30 * b03 + a31 * b01 - a32 * b00) * invDet;
    inv.m[15] = (a20 * b03 - a21 * b01 + a22 * b00) * invDet;

    return inv;
}

Matrix4 Matrix4_Translate(Vector3 v) {
    return (Matrix4){
        .m = {
            1.0f, 0.0f, 0.0f, 0.0f,
            0.0f, 1.0f, 0.0f, 0.0f,
            0.0f, 0.0f, 1.0f, 0.0f,
            v.x,  v.y,  v.z,  1.0f
        }
    };
}

Matrix4 Matrix4_Rotate(Vector3 axis, float angleRad) {
    Vector3 n = Vector3_Normalize(axis);
    float c = cosf(angleRad);
    float s = sinf(angleRad);
    float t = 1.0f - c;

    float x = n.x;
    float y = n.y;
    float z = n.z;

    return (Matrix4){
        .m = {
            t * x * x + c,     t * x * y + s * z, t * x * z - s * y, 0.0f,
            t * x * y - s * z, t * y * y + c,     t * y * z + s * x, 0.0f,
            t * x * z + s * y, t * y * z - s * x, t * z * z + c,     0.0f,
            0.0f,              0.0f,              0.0f,              1.0f
        }
    };
}

Matrix4 Matrix4_RotateX(float angleRad) {
    float c = cosf(angleRad);
    float s = sinf(angleRad);
    return (Matrix4){
        .m = {
            1.0f, 0.0f, 0.0f, 0.0f,
            0.0f, c,    s,    0.0f,
            0.0f, -s,   c,    0.0f,
            0.0f, 0.0f, 0.0f, 1.0f
        }
    };
}

Matrix4 Matrix4_RotateY(float angleRad) {
    float c = cosf(angleRad);
    float s = sinf(angleRad);
    return (Matrix4){
        .m = {
            c,    0.0f, -s,   0.0f,
            0.0f, 1.0f, 0.0f, 0.0f,
            s,    0.0f, c,    0.0f,
            0.0f, 0.0f, 0.0f, 1.0f
        }
    };
}

Matrix4 Matrix4_RotateZ(float angleRad) {
    float c = cosf(angleRad);
    float s = sinf(angleRad);
    return (Matrix4){
        .m = {
            c,    s,    0.0f, 0.0f,
            -s,   c,    0.0f, 0.0f,
            0.0f, 0.0f, 1.0f, 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f
        }
    };
}

Matrix4 Matrix4_ScaleVec(Vector3 v) {
    return (Matrix4){
        .m = {
            v.x,  0.0f, 0.0f, 0.0f,
            0.0f, v.y,  0.0f, 0.0f,
            0.0f, 0.0f, v.z,  0.0f,
            0.0f, 0.0f, 0.0f, 1.0f
        }
    };
}

Vector3 Matrix4_TransformPoint(Matrix4 mat, Vector3 v) {
    float x = mat.m[0] * v.x + mat.m[4] * v.y + mat.m[8]  * v.z + mat.m[12];
    float y = mat.m[1] * v.x + mat.m[5] * v.y + mat.m[9]  * v.z + mat.m[13];
    float z = mat.m[2] * v.x + mat.m[6] * v.y + mat.m[10] * v.z + mat.m[14];
    float w = mat.m[3] * v.x + mat.m[7] * v.y + mat.m[11] * v.z + mat.m[15];
    if (fabsf(w) > 1e-12f && fabsf(w - 1.0f) > 1e-12f) {
        return Vector3(x / w, y / w, z / w);
    }
    return Vector3(x, y, z);
}

Vector3 Matrix4_TransformDirection(Matrix4 mat, Vector3 v) {
    return Vector3(
        mat.m[0] * v.x + mat.m[4] * v.y + mat.m[8]  * v.z,
        mat.m[1] * v.x + mat.m[5] * v.y + mat.m[9]  * v.z,
        mat.m[2] * v.x + mat.m[6] * v.y + mat.m[10] * v.z
    );
}

Matrix4 Matrix4_Frustum(float left, float right, float bottom, float top, float nearPlane, float farPlane) {
    float rl = right - left;
    float tb = top - bottom;
    float fn = farPlane - nearPlane;

    return (Matrix4){
        .m = {
            (2.0f * nearPlane) / rl, 0.0f,                    0.0f,                       0.0f,
            0.0f,                    (2.0f * nearPlane) / tb, 0.0f,                       0.0f,
            (right + left) / rl,     (top + bottom) / tb,     -(farPlane + nearPlane) / fn, -1.0f,
            0.0f,                    0.0f,                    -(2.0f * farPlane * nearPlane) / fn, 0.0f
        }
    };
}

Matrix4 Matrix4_Perspective(float fovYRad, float aspect, float nearPlane, float farPlane) {
    float top = nearPlane * tanf(fovYRad * 0.5f);
    float right = top * aspect;
    return Matrix4_Frustum(-right, right, -top, top, nearPlane, farPlane);
}

Matrix4 Matrix4_Ortho(float left, float right, float bottom, float top, float nearPlane, float farPlane) {
    float rl = right - left;
    float tb = top - bottom;
    float fn = farPlane - nearPlane;

    return (Matrix4){
        .m = {
            2.0f / rl,         0.0f,              0.0f,               0.0f,
            0.0f,              2.0f / tb,         0.0f,               0.0f,
            0.0f,              0.0f,              -2.0f / fn,         0.0f,
            -(right + left) / rl, -(top + bottom) / tb, -(farPlane + nearPlane) / fn, 1.0f
        }
    };
}

Matrix4 Matrix4_LookAt(Vector3 eye, Vector3 target, Vector3 up) {
    Vector3 f = Vector3_Normalize(Vector3_Sub(target, eye));
    Vector3 s = Vector3_Normalize(Vector3_Cross(f, up));
    Vector3 u = Vector3_Cross(s, f);

    return (Matrix4){
        .m = {
            s.x,                 u.x,                 -f.x,                0.0f,
            s.y,                 u.y,                 -f.y,                0.0f,
            s.z,                 u.z,                 -f.z,                0.0f,
            -Vector3_Dot(s, eye), -Vector3_Dot(u, eye), Vector3_Dot(f, eye), 1.0f
        }
    };
}

bool Matrix4_EqualsApprox(Matrix4 a, Matrix4 b, float epsilon) {
    for (int i = 0; i < 16; ++i) {
        if (fabsf(a.m[i] - b.m[i]) > epsilon) {
            return false;
        }
    }
    return true;
}