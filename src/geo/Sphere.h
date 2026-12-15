#ifndef CMATHS_SPHERE_H
#define CMATHS_SPHERE_H

#include <stdbool.h>
#include "core/Vector3.h"
#include "Ray.h"

typedef struct AABB AABB;

typedef struct Sphere {
    Vector3 center;
    float radius;
} Sphere;

void Sphere_Print(Sphere s);
Sphere Sphere_Create(Vector3 center, float radius);

Vector3 Sphere_ClosestPoint(Sphere s, Vector3 point);
bool Sphere_ContainsPoint(Sphere s, Vector3 point);
bool Sphere_IntersectsSphere(Sphere a, Sphere b);
bool Sphere_IntersectsAABB(Sphere s, AABB box);
bool Sphere_IntersectsRay(Sphere s, Ray ray, Ray* outNormal);

Sphere Sphere_Merge(Sphere a, Sphere b);
bool Sphere_EqualsApprox(Sphere a, Sphere b, float epsilon);

#endif