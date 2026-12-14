//
// Created by killian on 12/7/26.
//
#include <stdio.h>
#include "Vector3.h"
#include <math.h>

void Vector3_Print(Vector3 v) {
    printf("(%f, %f, %f)", v.x + 0.0f, v.y + 0.0f, v.z + 0.0f);
}
float Vector3_Len(Vector3 v) {
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}
float Vector3_Distance(Vector3 a, Vector3 b) {
    return Vector3_Len(Vector3_Sub(b, a));
}
Vector3 Vector3_Add(Vector3 a, Vector3 b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}
Vector3 Vector3_Sub(Vector3 a, Vector3 b) {
    return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}
Vector3 Vector3_Mul(Vector3 a, Vector3 b) {
    return Vector3(a.x * b.x, a.y * b.y, a.z * b.z);
}
Vector3 Vector3_Scale(Vector3 v, float s) {
    return Vector3(v.x * s, v.y * s, v.z * s);
}
Vector3 Vector3_Div(Vector3 a, Vector3 b) {
    return Vector3(a.x / b.x, a.y / b.y, a.z / b.z);
}
Vector3 Vector3_Neg(Vector3 v) {
    return Vector3(-v.x, -v.y, -v.z);
}
Vector3 Vector3_Cross(Vector3 a, Vector3 b) {
    return Vector3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}
float Vector3_Dot(Vector3 a, Vector3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
Vector3 Vector3_Normalize(Vector3 v) {
    float lenSq = Vector3_LenSquared(v);
    if (lenSq <= 1e-12f) {
        return Vector3(0.0f, 0.0f, 0.0f);
    }
    float invLen = 1.0f / sqrtf(lenSq);
    return Vector3(v.x * invLen, v.y * invLen, v.z * invLen);
}
Vector3 Vector3_Lerp(Vector3 a, Vector3 b, float t) {
    return Vector3(
        a.x * (1.0f - t) + b.x * t,
        a.y * (1.0f - t) + b.y * t,
        a.z * (1.0f - t) + b.z * t
    );
}

float Vector3_LenSquared(Vector3 v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

Vector3 Vector3_Reflect(Vector3 v, Vector3 n) {
    float dot = Vector3_Dot(v, n);
    return (Vector3){
        v.x - 2.0f * dot * n.x,
        v.y - 2.0f * dot * n.y,
        v.z - 2.0f * dot * n.z
    };
}

Vector3 Vector3_Project(Vector3 v, Vector3 onto) {
    float ontoLenSq = Vector3_LenSquared(onto);
    if (ontoLenSq <= 1e-12f) {
        return (Vector3){ 0.0f, 0.0f, 0.0f };
    }
    float scale = Vector3_Dot(v, onto) / ontoLenSq;
    return (Vector3){
        onto.x * scale,
        onto.y * scale,
        onto.z * scale
    };
}

Vector3 Vector3_Reject(Vector3 v, Vector3 onto) {
    Vector3 proj = Vector3_Project(v, onto);
    return (Vector3){
        v.x - proj.x,
        v.y - proj.y,
        v.z - proj.z
    };
}

float Vector3_Angle(Vector3 v1, Vector3 v2) {
    float lenSq1 = Vector3_LenSquared(v1);
    float lenSq2 = Vector3_LenSquared(v2);
    if (lenSq1 <= 1e-12f || lenSq2 <= 1e-12f) {
        return 0.0f;
    }
    float cosTheta = Vector3_Dot(v1, v2) / sqrtf(lenSq1 * lenSq2);
    if (cosTheta > 1.0f) {
        cosTheta = 1.0f;
    } else if (cosTheta < -1.0f) {
        cosTheta = -1.0f;
    }
    return acosf(cosTheta);
}

Vector3 Vector3_MoveToward(Vector3 v, Vector3 target, float maxDelta) {
    float dx = target.x - v.x;
    float dy = target.y - v.y;
    float dz = target.z - v.z;
    float distSq = dx * dx + dy * dy + dz * dz;
    if (distSq <= 1e-12f || (maxDelta >= 0.0f && distSq <= maxDelta * maxDelta)) {
        return target;
    }
    float dist = sqrtf(distSq);
    float scale = maxDelta / dist;
    return (Vector3){
        v.x + dx * scale,
        v.y + dy * scale,
        v.z + dz * scale
    };
}

Vector3 Vector3_Clamp(Vector3 v, Vector3 min, Vector3 max) {
    Vector3 res;
    res.x = v.x < min.x ? min.x : (v.x > max.x ? max.x : v.x);
    res.y = v.y < min.y ? min.y : (v.y > max.y ? max.y : v.y);
    res.z = v.z < min.z ? min.z : (v.z > max.z ? max.z : v.z);
    return res;
}

Vector3 Vector3_ClampMagnitude(Vector3 v, float maxLen) {
    if (maxLen <= 0.0f) {
        return (Vector3){ 0.0f, 0.0f, 0.0f };
    }
    float lenSq = Vector3_LenSquared(v);
    if (lenSq > maxLen * maxLen) {
        float scale = maxLen / sqrtf(lenSq);
        return (Vector3){
            v.x * scale,
            v.y * scale,
            v.z * scale
        };
    }
    return v;
}

Vector3 Vector3_Min(Vector3 a, Vector3 b) {
    return (Vector3){
        a.x < b.x ? a.x : b.x,
        a.y < b.y ? a.y : b.y,
        a.z < b.z ? a.z : b.z
    };
}

Vector3 Vector3_Max(Vector3 a, Vector3 b) {
    return (Vector3){
        a.x > b.x ? a.x : b.x,
        a.y > b.y ? a.y : b.y,
        a.z > b.z ? a.z : b.z
    };
}

bool Vector3_EqualsApprox(Vector3 a, Vector3 b, float epsilon) {
    return fabsf(a.x - b.x) <= epsilon &&
           fabsf(a.y - b.y) <= epsilon &&
           fabsf(a.z - b.z) <= epsilon;
}