#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "core/Vector3.h"
#include "geo/AABB.h"
#include "geo/Sphere.h"

static int g_failures = 0;

static void check_bool(const char* label, bool actual, bool expected) {
    printf("[%-48s] actual=%-5s expected=%-5s -> %s\n",
           label,
           actual ? "true" : "false",
           expected ? "true" : "false",
           (actual == expected) ? "OK" : "FAIL");
    if (actual != expected) {
        ++g_failures;
    }
}

static void check_vec3(const char* label, Vector3 actual, Vector3 expected, float eps) {
    bool ok = Vector3_EqualsApprox(actual, expected, eps);
    printf("[%-48s] ", label);
    Vector3_Print(actual);
    printf(" vs ");
    Vector3_Print(expected);
    printf(" -> %s\n", ok ? "OK" : "FAIL");
    if (!ok) {
        ++g_failures;
    }
}

static void check_float(const char* label, float actual, float expected, float eps) {
    bool ok = fabsf(actual - expected) <= eps;
    printf("[%-48s] actual=%.6f expected=%.6f -> %s\n",
           label, actual, expected, ok ? "OK" : "FAIL");
    if (!ok) {
        ++g_failures;
    }
}

int main(void) {
    const float eps = 1e-4f;

    /* 1. Création et clamp du rayon négatif */
    Sphere s = Sphere_Create(Vector3(0.0f, 0.0f, 0.0f), 5.0f);
    Sphere negR = Sphere_Create(Vector3(1.0f, 2.0f, 3.0f), -4.0f);
    check_vec3("Sphere_Create center", s.center, Vector3(0.0f, 0.0f, 0.0f), eps);
    check_float("Sphere_Create radius", s.radius, 5.0f, eps);
    check_float("Sphere_Create clamps negative radius", negR.radius, 0.0f, eps);

    /* 2. ContainsPoint & ClosestPoint */
    check_bool("ContainsPoint inside", Sphere_ContainsPoint(s, Vector3(2.0f, 2.0f, 1.0f)), true);
    check_bool("ContainsPoint outside", Sphere_ContainsPoint(s, Vector3(10.0f, 0.0f, 0.0f)), false);
    check_vec3("ClosestPoint inside stays unchanged",
               Sphere_ClosestPoint(s, Vector3(1.0f, 2.0f, 0.0f)),
               Vector3(1.0f, 2.0f, 0.0f),
               eps);
    check_vec3("ClosestPoint outside projected on surface",
               Sphere_ClosestPoint(s, Vector3(10.0f, 0.0f, 0.0f)),
               Vector3(5.0f, 0.0f, 0.0f),
               eps);

    /* 3. IntersectsSphere */
    Sphere sOverlap = Sphere_Create(Vector3(7.0f, 0.0f, 0.0f), 3.0f);
    Sphere sApart = Sphere_Create(Vector3(12.0f, 0.0f, 0.0f), 3.0f);
    check_bool("IntersectsSphere overlapping", Sphere_IntersectsSphere(s, sOverlap), true);
    check_bool("IntersectsSphere apart", Sphere_IntersectsSphere(s, sApart), false);

    /* 4. IntersectsAABB */
    AABB boxTouch = AABB_FromCenterExtents(Vector3(6.0f, 0.0f, 0.0f), Vector3(1.0f, 1.0f, 1.0f));
    AABB boxMiss = AABB_FromCenterExtents(Vector3(10.0f, 0.0f, 0.0f), Vector3(1.0f, 1.0f, 1.0f));
    check_bool("IntersectsAABB touching surface", Sphere_IntersectsAABB(s, boxTouch), true);
    check_bool("IntersectsAABB separated", Sphere_IntersectsAABB(s, boxMiss), false);

    /* 5. IntersectsRay avec outNormal */
    Ray rayHit = Ray_Create(Vector3(-10.0f, 0.0f, 0.0f), Vector3(1.0f, 0.0f, 0.0f), INFINITY);
    Ray outNormal;
    check_bool("IntersectsRay hit X-", Sphere_IntersectsRay(s, rayHit, &outNormal), true);
    check_vec3("outNormal origin at (-5, 0, 0)", outNormal.origin, Vector3(-5.0f, 0.0f, 0.0f), eps);
    check_vec3("outNormal direction (-1, 0, 0)", outNormal.direction, Vector3(-1.0f, 0.0f, 0.0f), eps);

    Ray rayShort = Ray_Create(Vector3(-10.0f, 0.0f, 0.0f), Vector3(1.0f, 0.0f, 0.0f), 3.0f);
    check_bool("IntersectsRay too short (length=3)", Sphere_IntersectsRay(s, rayShort, NULL), false);

    Ray rayMiss = Ray_Create(Vector3(-10.0f, 8.0f, 0.0f), Vector3(1.0f, 0.0f, 0.0f), INFINITY);
    check_bool("IntersectsRay miss", Sphere_IntersectsRay(s, rayMiss, NULL), false);

    /* 6. Sphere_Merge */
    Sphere mA = Sphere_Create(Vector3(0.0f, 0.0f, 0.0f), 2.0f);
    Sphere mB = Sphere_Create(Vector3(6.0f, 0.0f, 0.0f), 2.0f);
    Sphere merged = Sphere_Merge(mA, mB);
    check_vec3("Sphere_Merge center", merged.center, Vector3(3.0f, 0.0f, 0.0f), eps);
    check_float("Sphere_Merge radius", merged.radius, 5.0f, eps);

    Sphere insideSmall = Sphere_Create(Vector3(1.0f, 0.0f, 0.0f), 1.0f);
    Sphere mergedContained = Sphere_Merge(s, insideSmall);
    check_bool("Sphere_Merge contained sphere", Sphere_EqualsApprox(mergedContained, s, eps), true);

    printf("\n");
    if (g_failures == 0) {
        printf("Tous les tests Sphere ont reussi.\n");
        return EXIT_SUCCESS;
    }
    printf("%d test(s) Sphere en echec.\n", g_failures);
    return EXIT_FAILURE;
}