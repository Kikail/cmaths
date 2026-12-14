//
// Created by killian on 12/14/26.
//
#include "Ray.h"
#include <stdio.h>

void Ray_Print(Ray r) {
    printf("{");
    Vector3_Print(r.origin);
    printf(", ");
    Vector3_Print(r.direction);
    printf(", %f}",r.length);
}
Ray Ray_Create(Vector3 origin, Vector3 direction, float length) {
    if (Vector3_LenSquared(direction) > 1.0) {
        direction = Vector3_Normalize(direction);
    }
    return (Ray){origin, direction, length};
}
Ray Ray_FromPoints(Vector3 start, Vector3 end) {
    Vector3 ba = Vector3_Sub(end,start);
    float length = Vector3_Len(ba);
    return (Ray){start, Vector3_Normalize(ba), length};
}
Vector3 Ray_At(Ray r, float t) {
    return Vector3_Lerp(r.origin, Vector3_Add(r.origin,r.direction), t);
}
Vector3 Ray_ClosestPoint(Ray r, Vector3 point) {
    Vector3 toPoint = Vector3_Sub(point, r.origin);
    float t = Vector3_Dot(toPoint, r.direction);
    if (t < 0.0f) {
        t = 0.0f;
    }
    return Vector3_Add(r.origin, Vector3_Scale(r.direction, t));
}
float Ray_DistanceToPoint(Ray r, Vector3 point) {
    Vector3 closest = Ray_ClosestPoint(r, point);
    return Vector3_Len(Vector3_Sub(point, closest));
}
bool Ray_EqualsApprox(Ray a, Ray b, float epsilon) {
    return Vector3_EqualsApprox(a.origin, b.origin, epsilon) &&
           Vector3_EqualsApprox(a.direction, b.direction, epsilon);
}