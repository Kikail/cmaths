#include "Circle.h"
#include "Box2D.h"
#include <math.h>
#include <stdio.h>

void Circle_Print(Circle c) {
    printf("{");
    Vector2_Print(c.center);
    printf(", r=%.6f}", c.radius);
}

Circle Circle_Create(Vector2 center, float radius) {
    return (Circle){
        .center = center,
        .radius = fmaxf(0.0f, radius)
    };
}

Vector2 Circle_ClosestPoint(Circle c, Vector2 point) {
    Vector2 delta = Vector2_Sub(point, c.center);
    float distSq = Vector2_LenSquared(delta);
    float r = fmaxf(0.0f, c.radius);

    if (distSq <= r * r) {
        return point;
    }

    float dist = sqrtf(distSq);
    if (dist <= 1e-8f) {
        return c.center;
    }

    return Vector2_Add(c.center, Vector2_Scale(delta, r / dist));
}

bool Circle_ContainsPoint(Circle c, Vector2 point) {
    float distSq = Vector2_LenSquared(Vector2_Sub(point, c.center));
    float r = fmaxf(0.0f, c.radius);
    return distSq <= r * r;
}

bool Circle_IntersectsCircle(Circle a, Circle b) {
    float rSum = fmaxf(0.0f, a.radius) + fmaxf(0.0f, b.radius);
    float distSq = Vector2_LenSquared(Vector2_Sub(a.center, b.center));
    return distSq <= rSum * rSum;
}

bool Circle_IntersectsBox2D(Circle c, Box2D box) {
    Vector2 closest = Box2D_ClosestPoint(box, c.center);
    float distSq = Vector2_LenSquared(Vector2_Sub(c.center, closest));
    float r = fmaxf(0.0f, c.radius);
    return distSq <= r * r;
}

bool Circle_IntersectsRay2D(Circle c, Ray2D ray, Ray2D* outNormal) {
    float dirLen = Vector2_Len(ray.direction);
    if (dirLen <= 1e-8f) {
        return false;
    }

    Vector2 dir = Vector2_Scale(ray.direction, 1.0f / dirLen);
    float r = fmaxf(0.0f, c.radius);
    Vector2 oc = Vector2_Sub(ray.origin, c.center);

    float b = Vector2_Dot(oc, dir);
    float cTerm = Vector2_Dot(oc, oc) - r * r;
    float disc = b * b - cTerm;

    if (disc < 0.0f) {
        return false;
    }

    float sqrtDisc = sqrtf(disc);
    float t = -b - sqrtDisc;
    bool inside = false;

    if (t < 0.0f) {
        t = -b + sqrtDisc;
        inside = true;
        if (t < 0.0f) {
            return false;
        }
    }

    float maxT = Ray2D_MaxT(ray);
    if (isfinite(maxT) && t > maxT) {
        return false;
    }

    if (outNormal) {
        Vector2 hitPoint = Vector2_Add(ray.origin, Vector2_Scale(dir, t));
        Vector2 normal = Vector2_Sub(hitPoint, c.center);
        float nLen = Vector2_Len(normal);

        if (nLen > 1e-8f) {
            normal = Vector2_Scale(normal, 1.0f / nLen);
        } else {
            normal = Vector2_Scale(dir, -1.0f);
        }

        if (inside) {
            normal = Vector2_Scale(normal, -1.0f);
        }

        *outNormal = Ray2D_Create(hitPoint, normal, 1.0f);
    }

    return true;
}

Circle Circle_Merge(Circle a, Circle b) {
    float ra = fmaxf(0.0f, a.radius);
    float rb = fmaxf(0.0f, b.radius);

    Vector2 delta = Vector2_Sub(b.center, a.center);
    float dist = Vector2_Len(delta);

    if (dist + rb <= ra) {
        return Circle_Create(a.center, ra);
    }
    if (dist + ra <= rb) {
        return Circle_Create(b.center, rb);
    }

    float newRadius = 0.5f * (dist + ra + rb);
    Vector2 newCenter = a.center;

    if (dist > 1e-8f) {
        Vector2 dir = Vector2_Scale(delta, 1.0f / dist);
        newCenter = Vector2_Add(a.center, Vector2_Scale(dir, newRadius - ra));
    }

    return Circle_Create(newCenter, newRadius);
}

bool Circle_EqualsApprox(Circle a, Circle b, float epsilon) {
    return Vector2_EqualsApprox(a.center, b.center, epsilon) &&
           fabsf(a.radius - b.radius) <= epsilon;
}