//
// Created by killian on 12/14/26.
//
#include <stdio.h>
#include "AABB.h"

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

}

bool AABB_ContainsPoint(AABB box, Vector3 point);
bool AABB_IntersectsAABB(AABB a, AABB b);
bool AABB_IntersectsRay(AABB box, Ray ray, Ray* normalRay);

AABB AABB_Merge(AABB a, AABB b);
AABB AABB_ExpandPoint(AABB box, Vector3 point);
AABB AABB_Transform(AABB box, Matrix4 mat);

bool AABB_EqualsApprox(AABB a, AABB b, float epsilon);