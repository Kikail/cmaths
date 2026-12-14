#include "Quaternion.h"
#include <stdio.h>
#include <math.h>

void Quaternion_Print(Quaternion q) {
    printf("(%f, %f, %f, %f)",
           q.x + 0.0f,
           q.y + 0.0f,
           q.z + 0.0f,
           q.w + 0.0f);
}

Quaternion Quaternion_Identity(void) {
    return (Quaternion){ 0.0f, 0.0f, 0.0f, 1.0f };
}

Quaternion Quaternion_FromAxisAngle(Vector3 axis, float angleRad) {
    Vector3 n = Vector3_Normalize(axis);
    float halfAngle = angleRad * 0.5f;
    float s = sinf(halfAngle);
    return (Quaternion){
        n.x * s,
        n.y * s,
        n.z * s,
        cosf(halfAngle)
    };
}

Quaternion Quaternion_FromEuler(float pitchX, float yawY, float rollZ) {
    float cx = cosf(pitchX * 0.5f);
    float sx = sinf(pitchX * 0.5f);
    float cy = cosf(yawY * 0.5f);
    float sy = sinf(yawY * 0.5f);
    float cz = cosf(rollZ * 0.5f);
    float sz = sinf(rollZ * 0.5f);

    return (Quaternion){
        sx * cy * cz - cx * sy * sz,
        cx * sy * cz + sx * cy * sz,
        cx * cy * sz - sx * sy * cz,
        cx * cy * cz + sx * sy * sz
    };
}

Quaternion Quaternion_FromMatrix4(Matrix4 mat) {
    float m00 = mat.m[0], m01 = mat.m[4], m02 = mat.m[8];
    float m10 = mat.m[1], m11 = mat.m[5], m12 = mat.m[9];
    float m20 = mat.m[2], m21 = mat.m[6], m22 = mat.m[10];

    float trace = m00 + m11 + m22;
    Quaternion q;

    if (trace > 0.0f) {
        float s = 0.5f / sqrtf(trace + 1.0f);
        q.w = 0.25f / s;
        q.x = (m21 - m12) * s;
        q.y = (m02 - m20) * s;
        q.z = (m10 - m01) * s;
    } else if (m00 > m11 && m00 > m22) {
        float s = 2.0f * sqrtf(1.0f + m00 - m11 - m22);
        q.w = (m21 - m12) / s;
        q.x = 0.25f * s;
        q.y = (m01 + m10) / s;
        q.z = (m02 + m20) / s;
    } else if (m11 > m22) {
        float s = 2.0f * sqrtf(1.0f + m11 - m00 - m22);
        q.w = (m02 - m20) / s;
        q.x = (m01 + m10) / s;
        q.y = 0.25f * s;
        q.z = (m12 + m21) / s;
    } else {
        float s = 2.0f * sqrtf(1.0f + m22 - m00 - m11);
        q.w = (m10 - m01) / s;
        q.x = (m02 + m20) / s;
        q.y = (m12 + m21) / s;
        q.z = 0.25f * s;
    }

    return Quaternion_Normalize(q);
}

Matrix4 Quaternion_ToMatrix4(Quaternion q) {
    Quaternion n = Quaternion_Normalize(q);
    float x = n.x, y = n.y, z = n.z, w = n.w;

    float xx = x * x, yy = y * y, zz = z * z;
    float xy = x * y, xz = x * z, yz = y * z;
    float wx = w * x, wy = w * y, wz = w * z;

    return (Matrix4){
        .m = {
            1.0f - 2.0f * (yy + zz), 2.0f * (xy + wz),        2.0f * (xz - wy),        0.0f,
            2.0f * (xy - wz),        1.0f - 2.0f * (xx + zz), 2.0f * (yz + wx),        0.0f,
            2.0f * (xz + wy),        2.0f * (yz - wx),        1.0f - 2.0f * (xx + yy), 0.0f,
            0.0f,                    0.0f,                    0.0f,                    1.0f
        }
    };
}

Quaternion Quaternion_Add(Quaternion a, Quaternion b) {
    return (Quaternion){ a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w };
}

Quaternion Quaternion_Sub(Quaternion a, Quaternion b) {
    return (Quaternion){ a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w };
}

Quaternion Quaternion_Scale(Quaternion q, float s) {
    return (Quaternion){ q.x * s, q.y * s, q.z * s, q.w * s };
}

Quaternion Quaternion_Mul(Quaternion a, Quaternion b) {
    return (Quaternion){
        a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
        a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
        a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w,
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z
    };
}

float Quaternion_Dot(Quaternion a, Quaternion b) {
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

float Quaternion_LenSquared(Quaternion q) {
    return q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
}

float Quaternion_Len(Quaternion q) {
    return sqrtf(Quaternion_LenSquared(q));
}

Quaternion Quaternion_Normalize(Quaternion q) {
    float lenSq = Quaternion_LenSquared(q);
    if (lenSq <= 1e-12f) {
        return Quaternion_Identity();
    }
    float invLen = 1.0f / sqrtf(lenSq);
    return (Quaternion){ q.x * invLen, q.y * invLen, q.z * invLen, q.w * invLen };
}

Quaternion Quaternion_Conjugate(Quaternion q) {
    return (Quaternion){ -q.x, -q.y, -q.z, q.w };
}

Quaternion Quaternion_Inverse(Quaternion q) {
    float lenSq = Quaternion_LenSquared(q);
    if (lenSq <= 1e-12f) {
        return Quaternion_Identity();
    }
    float invLenSq = 1.0f / lenSq;
    return (Quaternion){
        -q.x * invLenSq,
        -q.y * invLenSq,
        -q.z * invLenSq,
         q.w * invLenSq
    };
}

Vector3 Quaternion_RotateVector3(Quaternion q, Vector3 v) {
    Quaternion n = Quaternion_Normalize(q);
    Vector3 u = Vector3(n.x, n.y, n.z);
    float s = n.w;

    Vector3 t = Vector3_Scale(Vector3_Cross(u, v), 2.0f);
    return Vector3_Add(
        v,
        Vector3_Add(Vector3_Scale(t, s), Vector3_Cross(u, t))
    );
}

Quaternion Quaternion_Lerp(Quaternion a, Quaternion b, float t) {
    Quaternion res = {
        a.x * (1.0f - t) + b.x * t,
        a.y * (1.0f - t) + b.y * t,
        a.z * (1.0f - t) + b.z * t,
        a.w * (1.0f - t) + b.w * t
    };
    return Quaternion_Normalize(res);
}

Quaternion Quaternion_Slerp(Quaternion a, Quaternion b, float t) {
    Quaternion qa = Quaternion_Normalize(a);
    Quaternion qb = Quaternion_Normalize(b);

    float dot = Quaternion_Dot(qa, qb);
    if (dot < 0.0f) {
        qb = (Quaternion){ -qb.x, -qb.y, -qb.z, -qb.w };
        dot = -dot;
    }

    if (dot > 0.9995f) {
        return Quaternion_Lerp(qa, qb, t);
    }

    float theta0 = acosf(dot);
    float sinTheta0 = sinf(theta0);
    float theta = theta0 * t;
    float sinTheta = sinf(theta);

    float s0 = cosf(theta) - dot * sinTheta / sinTheta0;
    float s1 = sinTheta / sinTheta0;

    return (Quaternion){
        s0 * qa.x + s1 * qb.x,
        s0 * qa.y + s1 * qb.y,
        s0 * qa.z + s1 * qb.z,
        s0 * qa.w + s1 * qb.w
    };
}

bool Quaternion_EqualsApprox(Quaternion a, Quaternion b, float epsilon) {
    return fabsf(a.x - b.x) <= epsilon &&
           fabsf(a.y - b.y) <= epsilon &&
           fabsf(a.z - b.z) <= epsilon &&
           fabsf(a.w - b.w) <= epsilon;
}