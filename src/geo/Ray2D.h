#ifndef CMATHS_RAY2D_H
#define CMATHS_RAY2D_H

#include <stdbool.h>
#include "core/Vector2.h"

typedef struct Box2D Box2D;
typedef struct Circle Circle;

typedef struct Ray2D {
    Vector2 origin;
    Vector2 direction;
    float length;
} Ray2D;

void Ray2D_Print(Ray2D ray);
Ray2D Ray2D_Create(Vector2 origin, Vector2 direction, float length);
Ray2D Ray2D_FromPoints(Vector2 start, Vector2 end);

Vector2 Ray2D_At(Ray2D ray, float t);
Vector2 Ray2D_EndPoint(Ray2D ray);
bool Box2D_CheckSlab2D(float origin,float dir,float minB,float maxB,int axisIndex,float* tMin,float* tMax,int* hitAxis,float* hitSign);
float Ray2D_MaxT(Ray2D ray);

Vector2 Ray2D_ClosestPoint(Ray2D ray, Vector2 point);
float Ray2D_DistanceSqToPoint(Ray2D ray, Vector2 point);
float Ray2D_DistanceToPoint(Ray2D ray, Vector2 point);

bool Box2D_IntersectsRay2D(Box2D box, Ray2D ray, Ray2D* outNormal);
bool Circle_IntersectsRay2D(Circle c, Ray2D ray, Ray2D* outNormal);

bool Ray2D_EqualsApprox(Ray2D a, Ray2D b, float epsilon);

#endif