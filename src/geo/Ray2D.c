#include "Ray2D.h"
#include "core/MathUtils.h"
#include <math.h>
#include <stdio.h>

float Ray2D_MaxT(Ray2D ray) {
    if (ray.length > 0.0f && isfinite(ray.length)) {
        return ray.length;
    }
    return INFINITY;
}

void Ray2D_Print(Ray2D ray) {
    printf("{origin=");
    Vector2_Print(ray.origin);
    printf(", dir=");
    Vector2_Print(ray.direction);
    printf(", len=%.6f}", ray.length);
}

Ray2D Ray2D_Create(Vector2 origin, Vector2 direction, float length) {
    float len = Vector2_Len(direction);
    Vector2 normDir = (len > 1e-8f)
        ? Vector2_Scale(direction, 1.0f / len)
        : Vector2(1.0f, 0.0f);

    float rayLen = (length < 0.0f) ? 0.0f : length;

    return (Ray2D){
        .origin = origin,
        .direction = normDir,
        .length = rayLen
    };
}

Ray2D Ray2D_FromPoints(Vector2 start, Vector2 end) {
    Vector2 delta = Vector2_Sub(end, start);
    float dist = Vector2_Len(delta);
    Vector2 dir = (dist > 1e-8f)
        ? Vector2_Scale(delta, 1.0f / dist)
        : Vector2(1.0f, 0.0f);

    return (Ray2D){
        .origin = start,
        .direction = dir,
        .length = dist
    };
}

Vector2 Ray2D_At(Ray2D ray, float t) {
    return Vector2_Add(ray.origin, Vector2_Scale(ray.direction, t));
}

Vector2 Ray2D_EndPoint(Ray2D ray) {
    float maxT = Ray2D_MaxT(ray);
    if (!isfinite(maxT)) {
        return ray.origin;
    }
    return Ray2D_At(ray, maxT);
}

Vector2 Ray2D_ClosestPoint(Ray2D ray, Vector2 point) {
    Vector2 toPoint = Vector2_Sub(point, ray.origin);
    float t = Vector2_Dot(toPoint, ray.direction);
    float maxT = Ray2D_MaxT(ray);

    if (t < 0.0f) {
        t = 0.0f;
    } else if (isfinite(maxT) && t > maxT) {
        t = maxT;
    }

    return Ray2D_At(ray, t);
}

float Ray2D_DistanceSqToPoint(Ray2D ray, Vector2 point) {
    Vector2 closest = Ray2D_ClosestPoint(ray, point);
    return Vector2_LenSquared(Vector2_Sub(point, closest));
}

float Ray2D_DistanceToPoint(Ray2D ray, Vector2 point) {
    return sqrtf(Ray2D_DistanceSqToPoint(ray, point));
}

bool Box2D_CheckSlab2D(
    float origin,
    float dir,
    float minB,
    float maxB,
    int axisIndex,
    float* tMin,
    float* tMax,
    int* hitAxis,
    float* hitSign
) {
    if (fabsf(dir) <= 1e-8f) {
        return origin >= minB && origin <= maxB;
    }

    float invD = 1.0f / dir;
    float t1 = (minB - origin) * invD;
    float t2 = (maxB - origin) * invD;
    float sign = -1.0f;

    if (t1 > t2) {
        float tmp = t1;
        t1 = t2;
        t2 = tmp;
        sign = 1.0f;
    }

    if (t1 > *tMin) {
        *tMin = t1;
        *hitAxis = axisIndex;
        *hitSign = sign;
    }
    if (t2 < *tMax) {
        *tMax = t2;
    }

    return *tMin <= *tMax;
}

bool Ray2D_EqualsApprox(Ray2D a, Ray2D b, float epsilon) {
    bool lenMatch = (!isfinite(a.length) && !isfinite(b.length)) ||
                    (fabsf(a.length - b.length) <= epsilon);
    return Vector2_EqualsApprox(a.origin, b.origin, epsilon) &&
           Vector2_EqualsApprox(a.direction, b.direction, epsilon) &&
           lenMatch;
}