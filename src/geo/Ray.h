#ifndef CMATHS_RAY_H
#define CMATHS_RAY_H

#include <stdbool.h>
#include "core/Vector3.h"

typedef struct Ray {
    Vector3 origin;
    Vector3 direction;
    float length;
} Ray;

void Ray_Print(Ray r);
Ray Ray_Create(Vector3 origin, Vector3 direction, float length);
Ray Ray_FromPoints(Vector3 start, Vector3 end);

Vector3 Ray_At(Ray r, float t);
Vector3 Ray_ClosestPoint(Ray r, Vector3 point);
float Ray_DistanceToPoint(Ray r, Vector3 point);

bool Ray_EqualsApprox(Ray a, Ray b, float epsilon);

#endif