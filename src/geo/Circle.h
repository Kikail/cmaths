#ifndef CMATHS_CIRCLE_H
#define CMATHS_CIRCLE_H

#include <stdbool.h>
#include "Ray2D.h"
#include "core/Vector2.h"

typedef struct Box2D Box2D;

typedef struct Circle {
    Vector2 center;
    float radius;
} Circle;

void Circle_Print(Circle c);
Circle Circle_Create(Vector2 center, float radius);

Vector2 Circle_ClosestPoint(Circle c, Vector2 point);
bool Circle_ContainsPoint(Circle c, Vector2 point);
bool Circle_IntersectsCircle(Circle a, Circle b);
bool Circle_IntersectsBox2D(Circle c, Box2D box);
bool Circle_IntersectsRay2D(Circle c, Ray2D ray, Ray2D* outNormal);

Circle Circle_Merge(Circle a, Circle b);
bool Circle_EqualsApprox(Circle a, Circle b, float epsilon);

#endif