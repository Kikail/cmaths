#ifndef CMATHS_BOX2D_H
#define CMATHS_BOX2D_H

#include <stdbool.h>
#include "Ray2D.h"
#include "core/Vector2.h"

typedef struct Circle Circle;

typedef struct Box2D {
    Vector2 min;
    Vector2 max;
} Box2D;

void Box2D_Print(Box2D box);
Box2D Box2D_Create(Vector2 min, Vector2 max);
Box2D Box2D_FromCenterExtents(Vector2 center, Vector2 extents);
Box2D Box2D_FromCenterSize(Vector2 center, Vector2 size);

Vector2 Box2D_Center(Box2D box);
Vector2 Box2D_Extents(Box2D box);
Vector2 Box2D_Size(Box2D box);

Vector2 Box2D_ClosestPoint(Box2D box, Vector2 point);
bool Box2D_ContainsPoint(Box2D box, Vector2 point);
bool Box2D_IntersectsBox2D(Box2D a, Box2D b);
bool Box2D_IntersectsCircle(Circle c, Box2D box);
bool Box2D_IntersectsRay2D(Box2D box, Ray2D ray, Ray2D* outNormal);

Box2D Box2D_Merge(Box2D a, Box2D b);
Box2D Box2D_ExpandPoint(Box2D box, Vector2 point);
bool Box2D_EqualsApprox(Box2D a, Box2D b, float epsilon);

#endif