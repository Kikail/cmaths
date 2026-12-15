#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "geo/AABB.h"

#define BR printf("\n")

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

static void check_aabb(const char* label, AABB actual, AABB expected, float eps) {
    bool ok = AABB_EqualsApprox(actual, expected, eps);
    printf("[%-48s] ", label);
    AABB_Print(actual);
    printf(" vs ");
    AABB_Print(expected);
    printf(" -> %s\n", ok ? "OK" : "FAIL");
    if (!ok) {
        ++g_failures;
    }
}

int main(void) {
    const float eps = 1e-4f;

    /* 1. Création et normalisation min/max */
    AABB created = AABB_Create(Vector3(4.0f, -2.0f, 6.0f), Vector3(-2.0f, 4.0f, 0.0f));
    check_vec3("AABB_Create min sorted", created.min, Vector3(-2.0f, -2.0f, 0.0f), eps);
    check_vec3("AABB_Create max sorted", created.max, Vector3(4.0f, 4.0f, 6.0f), eps);

    /* 2. Center / Extents (demi-taille) / Size (taille complète) */
    Vector3 center = Vector3(1.0f, 2.0f, 3.0f);
    Vector3 extents = Vector3(2.0f, 3.0f, 4.0f);
    AABB fromExtents = AABB_FromCenterExtents(center, extents);
    check_vec3("FromCenterExtents min", fromExtents.min, Vector3(-1.0f, -1.0f, -1.0f), eps);
    check_vec3("FromCenterExtents max", fromExtents.max, Vector3(3.0f, 5.0f, 7.0f), eps);
    check_vec3("AABB_Center", AABB_Center(fromExtents), center, eps);
    check_vec3("AABB_Extents (half-size)", AABB_Extents(fromExtents), extents, eps);
    check_vec3("AABB_Size (full size)", AABB_Size(fromExtents), Vector3(4.0f, 6.0f, 8.0f), eps);

    AABB fromSize = AABB_FromCenterSize(center, Vector3(4.0f, 6.0f, 8.0f));
    check_bool("FromCenterSize == FromCenterExtents", AABB_EqualsApprox(fromSize, fromExtents, eps), true);

    /* 3. ClosestPoint & ContainsPoint */
    check_bool("ContainsPoint inside", AABB_ContainsPoint(fromExtents, Vector3(0.0f, 2.0f, 3.0f)), true);
    check_bool("ContainsPoint outside", AABB_ContainsPoint(fromExtents, Vector3(10.0f, 2.0f, 3.0f)), false);
    check_vec3("ClosestPoint clamped",
               AABB_ClosestPoint(fromExtents, Vector3(10.0f, -5.0f, 2.0f)),
               Vector3(3.0f, -1.0f, 2.0f),
               eps);

    /* 4. Intersection AABB / AABB */
    AABB boxA = AABB_FromCenterExtents(Vector3(0.0f, 0.0f, 0.0f), Vector3(2.0f, 2.0f, 2.0f));
    AABB boxB = AABB_FromCenterExtents(Vector3(3.0f, 0.0f, 0.0f), Vector3(2.0f, 2.0f, 2.0f));
    AABB boxC = AABB_FromCenterExtents(Vector3(6.0f, 0.0f, 0.0f), Vector3(1.0f, 1.0f, 1.0f));
    check_bool("IntersectsAABB overlapping", AABB_IntersectsAABB(boxA, boxB), true);
    check_bool("IntersectsAABB separated", AABB_IntersectsAABB(boxA, boxC), false);

    /* 5. Intersection Ray / AABB avec normalRay */
    Ray hitRay = Ray_Create(Vector3(-5.0f, 0.0f, 0.0f), Vector3(1.0f, 0.0f, 0.0f), INFINITY);
    Ray outNormalRay;
    bool hit = AABB_IntersectsRay(boxA, hitRay, &outNormalRay);
    check_bool("IntersectsRay hit X-", hit, true);
    check_vec3("normalRay origin at (-2, 0, 0)", outNormalRay.origin, Vector3(-2.0f, 0.0f, 0.0f), eps);
    check_vec3("normalRay direction (-1, 0, 0)", outNormalRay.direction, Vector3(-1.0f, 0.0f, 0.0f), eps);

    Ray missRay = Ray_Create(Vector3(-5.0f, 10.0f, 0.0f), Vector3(1.0f, 0.0f, 0.0f), INFINITY);
    check_bool("IntersectsRay miss", AABB_IntersectsRay(boxA, missRay, NULL), false);

    /* 6. Merge & ExpandPoint */
    AABB merged = AABB_Merge(boxA, boxC);
    check_vec3("AABB_Merge min", merged.min, Vector3(-2.0f, -2.0f, -2.0f), eps);
    check_vec3("AABB_Merge max", merged.max, Vector3(7.0f, 2.0f, 2.0f), eps);

    AABB expanded = AABB_ExpandPoint(boxA, Vector3(0.0f, 5.0f, 0.0f));
    check_vec3("AABB_ExpandPoint max.y == 5", expanded.max, Vector3(2.0f, 5.0f, 2.0f), eps);

    /* 7. AABB_Transform (translation simple) */
    Matrix4 matT = Matrix4_Translate(Vector3(10.0f, 20.0f, 30.0f));
    AABB expectedMoved = {
        .min = Vector3(8.0f, 18.0f, 28.0f),
        .max = Vector3(12.0f, 22.0f, 32.0f)
    };
    check_aabb("AABB_Transform translation", AABB_Transform(boxA, matT), expectedMoved, eps);

    BR;
    if (g_failures == 0) {
        printf("Tous les tests AABB ont reussi.\n");
        return EXIT_SUCCESS;
    }
    printf("%d test(s) AABB en echec.\n", g_failures);
    return EXIT_FAILURE;
}