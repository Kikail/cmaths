#include "Box2D.h"
#include "Circle.h"
#include "core/MathUtils.h"
#include <stdio.h>
#include <math.h>

void Box2D_Print(Box2D box) {
    printf("{");
    Vector2_Print(box.min);
    printf(", ");
    Vector2_Print(box.max);
    printf("}");
}

Box2D Box2D_Create(Vector2 min, Vector2 max) {
    return (Box2D){
        .min = Vector2_Min(min, max),
        .max = Vector2_Max(min, max)
    };
}

Box2D Box2D_FromCenterExtents(Vector2 center, Vector2 extents) {
    return (Box2D){
        .min = Vector2(center.x - extents.x, center.y - extents.y),
        .max = Vector2(center.x + extents.x, center.y + extents.y)
    };
}

Box2D Box2D_FromCenterSize(Vector2 center, Vector2 size) {
    return (Box2D){
        .min = Vector2(center.x - size.x * 0.5f, center.y - size.y * 0.5f),
        .max = Vector2(center.x + size.x * 0.5f, center.y + size.y * 0.5f)
    };
}

Vector2 Box2D_Center(Box2D box) {
    return Vector2_Lerp(box.min, box.max, 0.5f);
}

Vector2 Box2D_Extents(Box2D box) {
    return Vector2_Scale(Vector2_Sub(box.max, box.min), 0.5f);
}

Vector2 Box2D_Size(Box2D box) {
    return Vector2_Sub(box.max, box.min);
}

Vector2 Box2D_ClosestPoint(Box2D box, Vector2 point) {
    return Vector2(
        Math_Clamp(point.x, box.min.x, box.max.x),
        Math_Clamp(point.y, box.min.y, box.max.y)
    );
}

bool Box2D_ContainsPoint(Box2D box, Vector2 point) {
    return (point.x >= box.min.x && point.x <= box.max.x) &&
           (point.y >= box.min.y && point.y <= box.max.y);
}

bool Box2D_IntersectsBox2D(Box2D a, Box2D b) {
    return (a.min.x <= b.max.x && a.max.x >= b.min.x) &&
           (a.min.y <= b.max.y && a.max.y >= b.min.y);
}

bool Box2D_IntersectsCircle(Circle c, Box2D box) {
    Vector2 closest = Box2D_ClosestPoint(box, c.center);
    float distSq = Vector2_LenSquared(Vector2_Sub(c.center, closest));
    float r = fmaxf(0.0f, c.radius);
    return distSq <= r * r;
}

bool Box2D_IntersectsRay2D(Box2D box, Ray2D ray, Ray2D* outNormal) {
    float tMin = 0.0f;
    float tMax = Ray2D_MaxT(ray);

    if (tMax < tMin) {
        return false;
    }

    int hitAxis = -1;
    float hitSign = 0.0f;

    if (!Box2D_CheckSlab2D(ray.origin.x, ray.direction.x, box.min.x, box.max.x, 0, &tMin, &tMax, &hitAxis, &hitSign)) {
        return false;
    }
    if (!Box2D_CheckSlab2D(ray.origin.y, ray.direction.y, box.min.y, box.max.y, 1, &tMin, &tMax, &hitAxis, &hitSign)) {
        return false;
    }

    if (outNormal) {
        Vector2 hitPoint = Ray2D_At(ray, tMin);
        Vector2 normal = Vector2(0.0f, 0.0f);

        if (hitAxis == 0) {
            normal = Vector2(hitSign, 0.0f);
        } else if (hitAxis == 1) {
            normal = Vector2(0.0f, hitSign);
        } else {
            float dxMin = fabsf(ray.origin.x - box.min.x);
            float dxMax = fabsf(box.max.x - ray.origin.x);
            float dyMin = fabsf(ray.origin.y - box.min.y);
            float dyMax = fabsf(box.max.y - ray.origin.y);

            float best = dxMin;
            normal = Vector2(-1.0f, 0.0f);

            if (dxMax < best) { best = dxMax; normal = Vector2(1.0f, 0.0f); }
            if (dyMin < best) { best = dyMin; normal = Vector2(0.0f, -1.0f); }
            if (dyMax < best) { best = dyMax; normal = Vector2(0.0f, 1.0f); }
        }

        *outNormal = Ray2D_Create(hitPoint, normal, 1.0f);
    }

    return true;
}

Box2D Box2D_Merge(Box2D a, Box2D b) {
    return (Box2D){
        .min = Vector2_Min(a.min, b.min),
        .max = Vector2_Max(a.max, b.max)
    };
}

Box2D Box2D_ExpandPoint(Box2D box, Vector2 point) {
    return (Box2D){
        .min = Vector2_Min(box.min, point),
        .max = Vector2_Max(box.max, point)
    };
}

bool Box2D_EqualsApprox(Box2D a, Box2D b, float epsilon) {
    return Vector2_EqualsApprox(a.min, b.min, epsilon) &&
           Vector2_EqualsApprox(a.max, b.max, epsilon);
}