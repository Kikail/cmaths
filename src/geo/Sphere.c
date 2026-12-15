//
// Created by killian on 12/15/26.
//
#include "Sphere.h"
#include "core/MathUtils.h"
#include <math.h>
#include <stdio.h>
#include "geo/AABB.h"

void Sphere_Print(Sphere s) {
    printf("{");
    Vector3_Print(s.center);
    printf(", r=%.6f}", s.radius);
}

Sphere Sphere_Create(Vector3 center, float radius) {
    return (Sphere){
        .center = center,
        .radius = fmaxf(0.0f, radius)
    };
}

Vector3 Sphere_ClosestPoint(Sphere s, Vector3 point) {
    Vector3 delta = Vector3_Sub(point, s.center);
    float distSq = Vector3_LenSquared(delta);
    float r = fmaxf(0.0f, s.radius);

    if (distSq <= r * r) {
        return point;
    }

    float dist = sqrtf(distSq);
    if (dist <= 1e-8f) {
        return s.center;
    }

    return Vector3_Add(s.center, Vector3_Scale(delta, r / dist));
}

bool Sphere_ContainsPoint(Sphere s, Vector3 point) {
    float distSq = Vector3_LenSquared(Vector3_Sub(point, s.center));
    float r = fmaxf(0.0f, s.radius);
    return distSq <= r * r;
}

bool Sphere_IntersectsSphere(Sphere a, Sphere b) {
    float rSum = fmaxf(0.0f, a.radius) + fmaxf(0.0f, b.radius);
    float distSq = Vector3_LenSquared(Vector3_Sub(a.center, b.center));
    return distSq <= rSum * rSum;
}

bool Sphere_IntersectsAABB(Sphere s, AABB box) {
    Vector3 closest = AABB_ClosestPoint(box, s.center);
    float distSq = Vector3_LenSquared(Vector3_Sub(s.center, closest));
    float r = fmaxf(0.0f, s.radius);
    return distSq <= r * r;
}

bool Sphere_IntersectsRay(Sphere s, Ray ray, Ray* outNormal) {
    Vector3 dir = Vector3_Normalize(ray.direction);
    float dirLen = Vector3_Len(ray.direction);
    if (dirLen <= 1e-8f) {
        return false;
    }

    float r = fmaxf(0.0f, s.radius);
    Vector3 oc = Vector3_Sub(ray.origin, s.center);

    float b = Vector3_Dot(oc, dir);
    float c = Vector3_Dot(oc, oc) - r * r;
    float discriminant = b * b - c;

    if (discriminant < 0.0f) {
        return false;
    }

    float sqrtDisc = sqrtf(discriminant);
    float t = -b - sqrtDisc;
    bool inside = false;

    if (t < 0.0f) {
        t = -b + sqrtDisc;
        inside = true;
        if (t < 0.0f) {
            return false;
        }
    }

    if (ray.length > 0.0f && isfinite(ray.length) && t > ray.length) {
        return false;
    }

    if (outNormal) {
        Vector3 hitPoint = Vector3_Add(ray.origin, Vector3_Scale(dir, t));
        Vector3 normal = Vector3_Sub(hitPoint, s.center);
        float nLen = Vector3_Len(normal);

        if (nLen > 1e-8f) {
            normal = Vector3_Scale(normal, 1.0f / nLen);
        } else {
            normal = Vector3_Scale(dir, -1.0f);
        }

        if (inside) {
            normal = Vector3_Scale(normal, -1.0f);
        }

        *outNormal = Ray_Create(hitPoint, normal, 1.0f);
    }

    return true;
}

Sphere Sphere_Merge(Sphere a, Sphere b) {
    float ra = fmaxf(0.0f, a.radius);
    float rb = fmaxf(0.0f, b.radius);

    Vector3 delta = Vector3_Sub(b.center, a.center);
    float dist = Vector3_Len(delta);

    // Si une sphère contient déjà l'autre
    if (dist + rb <= ra) {
        return Sphere_Create(a.center, ra);
    }
    if (dist + ra <= rb) {
        return Sphere_Create(b.center, rb);
    }

    // Sphère englobante minimale couvrant les deux extrémités sur l'axe a.center -> b.center
    float newRadius = 0.5f * (dist + ra + rb);
    Vector3 newCenter = a.center;

    if (dist > 1e-8f) {
        Vector3 dir = Vector3_Scale(delta, 1.0f / dist);
        float shift = newRadius - ra;
        newCenter = Vector3_Add(a.center, Vector3_Scale(dir, shift));
    }

    return Sphere_Create(newCenter, newRadius);
}

bool Sphere_EqualsApprox(Sphere a, Sphere b, float epsilon) {
    return Vector3_EqualsApprox(a.center, b.center, epsilon) &&
           fabsf(a.radius - b.radius) <= epsilon;
}