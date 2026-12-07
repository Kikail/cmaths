//
// Created by killian on 12/7/26.
//

#ifndef CMATHS_VECTOR_H
#define CMATHS_VECTOR_H

#define VEC3_1(s)       ((Vector3){ (s), (s), (s) })
#define VEC3_3(x, y, z) ((Vector3){ (x), (y), (z) })
#define GET_VEC3_MACRO(_1, _2, _3, NAME, ...) NAME
#define Vector3(...) GET_VEC3_MACRO(__VA_ARGS__, VEC3_3, VEC3_2, VEC3_1)(__VA_ARGS__)

typedef struct {
    float x, y, z;
}Vector3;

void Vector3_Print(Vector3 v);
float Vector3_Size(Vector3 v);
float Vector3_Distance(Vector3 a, Vector3 b);
Vector3 Vector3_Add(Vector3 a, Vector3 b);
Vector3 Vector3_Sub(Vector3 a, Vector3 b);
Vector3 Vector3_Mul(Vector3 a, Vector3 b);
Vector3 Vector3_Scale(Vector3 v, float s);
Vector3 Vector3_Div(Vector3 a, Vector3 b);
Vector3 Vector3_Neg(Vector3 v);
Vector3 Vector3_Cross(Vector3 a, Vector3 b);
float Vector3_Dot(Vector3 a, Vector3 b);
Vector3 Vector3_Normalize(Vector3 v);
Vector3 Vector3_Lerp(Vector3 a, Vector3 b, float t);



#endif //CMATHS_VECTOR_H
