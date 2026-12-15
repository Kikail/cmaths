//
// Created by killian on 12/14/26.
//
#include <stdio.h>
#include "AABB.h"
#include "Sphere.h"
#include <math.h>

#include "core/MathUtils.h"

void AABB_Print(AABB box) {
    printf("{");
    Vector3_Print(box.min);
    printf(", ");
    Vector3_Print(box.max);
    printf("}");
}
AABB AABB_Create(Vector3 min, Vector3 max) {
    return (AABB){Vector3_Min(min,max), Vector3_Max(min,max)};
}
AABB AABB_FromCenterExtents(Vector3 center, Vector3 extents) {
    return (AABB){
        .min = Vector3(center.x - extents.x, center.y - extents.y, center.z - extents.z),
        .max = Vector3(center.x + extents.x, center.y + extents.y, center.z + extents.z)
    };
}
AABB AABB_FromCenterSize(Vector3 center, Vector3 size) {
    return (AABB){
        Vector3(center.x - size.x * 0.5f, center.y - size.y * 0.5f, center.z - size.z * 0.5f),
        Vector3(center.x + size.x * 0.5f, center.y + size.y * 0.5f, center.z + size.z * 0.5f)
    };
}

Vector3 AABB_Center(AABB box) {
    return Vector3_Lerp(box.min, box.max, 0.5f);
}
Vector3 AABB_Extents(AABB box) {
    return Vector3_Scale(Vector3_Sub(box.max, box.min), 0.5f);
}
Vector3 AABB_Size(AABB box) {
    return Vector3_Sub(box.max, box.min);
}
Vector3 AABB_ClosestPoint(AABB box, Vector3 point) {
    return Vector3(
        Math_Clamp(point.x, box.min.x, box.max.x),
        Math_Clamp(point.y, box.min.y, box.max.y),
        Math_Clamp(point.z, box.min.z, box.max.z)
    );
}

bool AABB_ContainsPoint(AABB box, Vector3 point) {
    return (point.x >= box.min.x && point.x <= box.max.x) &&
           (point.y >= box.min.y && point.y <= box.max.y) &&
           (point.z >= box.min.z && point.z <= box.max.z);
}

bool AABB_IntersectsAABB(AABB a, AABB b) {
    return (a.min.x <= b.max.x && a.max.x >= b.min.x) &&
           (a.min.y <= b.max.y && a.max.y >= b.min.y) &&
           (a.min.z <= b.max.z && a.max.z >= b.min.z);
}

bool AABB_IntersectsSphere(Sphere s, AABB box) {
    Vector3 closest = AABB_ClosestPoint(box, s.center);
    float distSq = Vector3_LenSquared(Vector3_Sub(s.center, closest));
    float r = fmaxf(0.0f, s.radius);
    return distSq <= r * r;
}

bool AABB_IntersectsRay(AABB box, Ray ray, Ray* normalRay) {
    float tMin = 0.0f;
    float tMax = INFINITY;

    const float origins[3] = { ray.origin.x, ray.origin.y, ray.origin.z };
    const float dirs[3]    = { ray.direction.x, ray.direction.y, ray.direction.z };
    const float mins[3]    = { box.min.x, box.min.y, box.min.z };
    const float maxs[3]    = { box.max.x, box.max.y, box.max.z };

    int hitAxis = -1;
    float hitSign = 0.0f;

    for (int i = 0; i < 3; ++i) {
        if (fabsf(dirs[i]) <= 1e-8f) {
            if (origins[i] < mins[i] || origins[i] > maxs[i]) {
                return false;
            }
        } else {
            float invD = 1.0f / dirs[i];
            float t1 = (mins[i] - origins[i]) * invD;
            float t2 = (maxs[i] - origins[i]) * invD;
            float sign = -1.0f;

            if (t1 > t2) {
                float tmp = t1;
                t1 = t2;
                t2 = tmp;
                sign = 1.0f;
            }

            if (t1 > tMin) {
                tMin = t1;
                hitAxis = i;
                hitSign = sign;
            }
            if (t2 < tMax) {
                tMax = t2;
            }

            if (tMin > tMax) {
                return false;
            }
        }
    }

    if (normalRay) {
        Vector3 hitPoint = Ray_At(ray, tMin);
        Vector3 normal = Vector3(0.0f, 0.0f, 0.0f);

        if (hitAxis == 0) {
            normal.x = hitSign;
        } else if (hitAxis == 1) {
            normal.y = hitSign;
        } else if (hitAxis == 2) {
            normal.z = hitSign;
        } else {
            float bestDist = INFINITY;
            for (int i = 0; i < 3; ++i) {
                float dMin = fabsf(origins[i] - mins[i]);
                float dMax = fabsf(maxs[i] - origins[i]);
                if (dMin < bestDist) {
                    bestDist = dMin;
                    normal = Vector3(0.0f, 0.0f, 0.0f);
                    if (i == 0) normal.x = -1.0f;
                    else if (i == 1) normal.y = -1.0f;
                    else normal.z = -1.0f;
                }
                if (dMax < bestDist) {
                    bestDist = dMax;
                    normal = Vector3(0.0f, 0.0f, 0.0f);
                    if (i == 0) normal.x = 1.0f;
                    else if (i == 1) normal.y = 1.0f;
                    else normal.z = 1.0f;
                }
            }
        }

        *normalRay = Ray_Create(hitPoint, normal, 1.0);
    }

    return true;
}

AABB AABB_Merge(AABB a, AABB b) {
    return (AABB){
        .min = Vector3_Min(a.min, b.min),
        .max = Vector3_Max(a.max, b.max)
    };
}

AABB AABB_ExpandPoint(AABB box, Vector3 point) {
    return (AABB){
        .min = Vector3_Min(box.min, point),
        .max = Vector3_Max(box.max, point)
    };
}

AABB AABB_Transform(AABB box, Matrix4 mat) {
    Vector3 corners[8] = {
        Vector3(box.min.x, box.min.y, box.min.z),
        Vector3(box.max.x, box.min.y, box.min.z),
        Vector3(box.min.x, box.max.y, box.min.z),
        Vector3(box.max.x, box.max.y, box.min.z),
        Vector3(box.min.x, box.min.y, box.max.z),
        Vector3(box.max.x, box.min.y, box.max.z),
        Vector3(box.min.x, box.max.y, box.max.z),
        Vector3(box.max.x, box.max.y, box.max.z)
    };

    // Remplace Matrix4_TransformPoint par ta fonction de transformation de point (ex: Matrix4_MulVector3 / Matrix4_MulVec4)
    Vector3 first = Matrix4_TransformPoint(mat, corners[0]);
    Vector3 newMin = first;
    Vector3 newMax = first;

    for (int i = 1; i < 8; ++i) {
        Vector3 p = Matrix4_TransformPoint(mat, corners[i]);
        newMin = Vector3_Min(newMin, p);
        newMax = Vector3_Max(newMax, p);
    }

    return (AABB){ .min = newMin, .max = newMax };
}

bool AABB_EqualsApprox(AABB a, AABB b, float epsilon) {
    return Vector3_EqualsApprox(a.min, b.min, epsilon) &&
           Vector3_EqualsApprox(a.max, b.max, epsilon);
}