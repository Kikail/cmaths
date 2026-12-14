#include <stdio.h>
#include "Vector2.h"
#include <math.h>

void Vector2_Print(Vector2 v) {
    printf("(%f, %f)", v.x, v.y);
}

float Vector2_Len(Vector2 v) {
    return sqrtf(v.x * v.x + v.y * v.y);
}

float Vector2_Distance(Vector2 a, Vector2 b) {
    return Vector2_Len(Vector2_Sub(b, a));
}

Vector2 Vector2_Add(Vector2 a, Vector2 b) {
    return Vector2(a.x + b.x, a.y + b.y);
}

Vector2 Vector2_Sub(Vector2 a, Vector2 b) {
    return Vector2(a.x - b.x, a.y - b.y);
}

Vector2 Vector2_Mul(Vector2 a, Vector2 b) {
    return Vector2(a.x * b.x, a.y * b.y);
}

Vector2 Vector2_Scale(Vector2 v, float s) {
    return Vector2(v.x * s, v.y * s);
}

Vector2 Vector2_Div(Vector2 a, Vector2 b) {
    return Vector2(a.x / b.x, a.y / b.y);
}

Vector2 Vector2_Neg(Vector2 v) {
    return Vector2(-v.x, -v.y);
}

float Vector2_Cross(Vector2 a, Vector2 b) {
    return a.x * b.y - a.y * b.x;
}

float Vector2_Dot(Vector2 a, Vector2 b) {
    return a.x * b.x + a.y * b.y;
}

Vector2 Vector2_Normalize(Vector2 v) {
    float lenSq = Vector2_LenSquared(v);
    if (lenSq <= 1e-12f) {
        return Vector2(0.0f, 0.0f);
    }
    float invLen = 1.0f / sqrtf(lenSq);
    return Vector2(v.x * invLen, v.y * invLen);
}

Vector2 Vector2_Lerp(Vector2 a, Vector2 b, float t) {
    return Vector2(
        a.x * (1.0f - t) + b.x * t,
        a.y * (1.0f - t) + b.y * t
    );
}

float Vector2_LenSquared(Vector2 v) {
    return v.x * v.x + v.y * v.y;
}

Vector2 Vector2_Reflect(Vector2 v, Vector2 n) {
    float dot = Vector2_Dot(v, n);
    return (Vector2){
        v.x - 2.0f * dot * n.x,
        v.y - 2.0f * dot * n.y
    };
}

Vector2 Vector2_Project(Vector2 v, Vector2 onto) {
    float ontoLenSq = Vector2_LenSquared(onto);
    if (ontoLenSq <= 1e-12f) {
        return (Vector2){ 0.0f, 0.0f };
    }
    float scale = Vector2_Dot(v, onto) / ontoLenSq;
    return (Vector2){
        onto.x * scale,
        onto.y * scale
    };
}

Vector2 Vector2_Reject(Vector2 v, Vector2 onto) {
    Vector2 proj = Vector2_Project(v, onto);
    return (Vector2){
        v.x - proj.x,
        v.y - proj.y
    };
}

float Vector2_Angle(Vector2 v1, Vector2 v2) {
    float lenSq1 = Vector2_LenSquared(v1);
    float lenSq2 = Vector2_LenSquared(v2);
    if (lenSq1 <= 1e-12f || lenSq2 <= 1e-12f) {
        return 0.0f;
    }
    float cosTheta = Vector2_Dot(v1, v2) / sqrtf(lenSq1 * lenSq2);
    if (cosTheta > 1.0f) {
        cosTheta = 1.0f;
    } else if (cosTheta < -1.0f) {
        cosTheta = -1.0f;
    }
    return acosf(cosTheta);
}

Vector2 Vector2_MoveToward(Vector2 v, Vector2 target, float maxDelta) {
    float dx = target.x - v.x;
    float dy = target.y - v.y;
    float distSq = dx * dx + dy * dy;
    if (distSq <= 1e-12f || (maxDelta >= 0.0f && distSq <= maxDelta * maxDelta)) {
        return target;
    }
    float dist = sqrtf(distSq);
    float scale = maxDelta / dist;
    return (Vector2){
        v.x + dx * scale,
        v.y + dy * scale
    };
}

Vector2 Vector2_Clamp(Vector2 v, Vector2 min, Vector2 max) {
    Vector2 res;
    res.x = v.x < min.x ? min.x : (v.x > max.x ? max.x : v.x);
    res.y = v.y < min.y ? min.y : (v.y > max.y ? max.y : v.y);
    return res;
}

Vector2 Vector2_ClampMagnitude(Vector2 v, float maxLen) {
    if (maxLen <= 0.0f) {
        return (Vector2){ 0.0f, 0.0f };
    }
    float lenSq = Vector2_LenSquared(v);
    if (lenSq > maxLen * maxLen) {
        float scale = maxLen / sqrtf(lenSq);
        return (Vector2){
            v.x * scale,
            v.y * scale
        };
    }
    return v;
}

Vector2 Vector2_Min(Vector2 a, Vector2 b) {
    return (Vector2){
        a.x < b.x ? a.x : b.x,
        a.y < b.y ? a.y : b.y
    };
}

Vector2 Vector2_Max(Vector2 a, Vector2 b) {
    return (Vector2){
        a.x > b.x ? a.x : b.x,
        a.y > b.y ? a.y : b.y
    };
}

bool Vector2_EqualsApprox(Vector2 a, Vector2 b, float epsilon) {
    return fabsf(a.x - b.x) <= epsilon &&
           fabsf(a.y - b.y) <= epsilon;
}