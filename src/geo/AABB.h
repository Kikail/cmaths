#ifndef CMATHS_AABB_H
#define CMATHS_AABB_H

#include <stdbool.h>
#include "core/Vector3.h"
#include "core/Matrix4.h"
#include "Ray.h"

typedef struct Sphere Sphere;

typedef struct AABB {
    Vector3 min;
    Vector3 max;
} AABB;

void AABB_Print(AABB box);
AABB AABB_Create(Vector3 min, Vector3 max);
AABB AABB_FromCenterExtents(Vector3 center, Vector3 extents);
AABB AABB_FromCenterSize(Vector3 center, Vector3 size);

Vector3 AABB_Center(AABB box);
Vector3 AABB_Extents(AABB box);
Vector3 AABB_Size(AABB box);
Vector3 AABB_ClosestPoint(AABB box, Vector3 point);

bool AABB_ContainsPoint(AABB box, Vector3 point);
bool AABB_IntersectsAABB(AABB a, AABB b);
bool AABB_IntersectsSphere(Sphere s, AABB box);
bool AABB_IntersectsRay(AABB box, Ray ray, Ray* normalRay);

AABB AABB_Merge(AABB a, AABB b);
AABB AABB_ExpandPoint(AABB box, Vector3 point);
AABB AABB_Transform(AABB box, Matrix4 mat);

bool AABB_EqualsApprox(AABB a, AABB b, float epsilon);

#endif