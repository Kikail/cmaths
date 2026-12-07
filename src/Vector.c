//
// Created by killian on 12/7/26.
//
#include <stdio.h>
#include "Vector.h"
#include <math.h>

void Vector3_Print(Vector3 v) {
    printf("(%f, %f, %f)", v.x, v.y, v.z);
}
float Vector3_Size(Vector3 v) {
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}
float Vector3_Distance(Vector3 a, Vector3 b) {
    return Vector3_Size(Vector3_Sub(b, a));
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
    float size = Vector3_Size(v);
    return Vector3(v.x / size, v.y / size, v.z / size);
}
Vector3 Vector3_Lerp(Vector3 a, Vector3 b, float t) {
    return Vector3(
        a.x * (1 - t) + b.x * t,
        a.y * (1 - t) + b.y * t,
        a.z * (1 - t) + b.z * t
    );
}