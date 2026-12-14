#ifndef CMATHS_TRANSFORM_H
#define CMATHS_TRANSFORM_H

#include <stdbool.h>
#include "Vector3.h"
#include "Quaternion.h"
#include "Matrix4.h"

typedef struct Transform Transform;

struct Transform {
    Vector3 position;
    Quaternion rotation;
    Vector3 scale;
    Transform* child;
    Transform* parent;

    Matrix4 worldMatrix;
    bool dirty;
};

void Transform_Print(const Transform* t);
Transform Transform_Identity(void);
Transform Transform_Create(Vector3 position, Quaternion rotation, Vector3 scale);

void Transform_MarkDirty(Transform* t);
void Transform_UpdateWorldMatrix(Transform* t);

void Transform_SetParent(Transform* child, Transform* parent);
void Transform_SetChild(Transform* parent, Transform* child);
void Transform_DetachParent(Transform* t);
Transform* Transform_GetRoot(Transform* t);
const Transform* Transform_GetRootConst(const Transform* t);

Transform Transform_GetWorldTransform(const Transform* t);
Vector3 Transform_GetWorldPosition(const Transform* t);
Quaternion Transform_GetWorldRotation(const Transform* t);
Vector3 Transform_GetLossyScale(const Transform* t);

Matrix4 Transform_ToLocalMatrix4(const Transform* t);
Matrix4 Transform_ToWorldMatrix4(Transform* t);
Matrix4 Transform_GetCachedWorldMatrix4(const Transform* t);
Transform Transform_FromMatrix4(Matrix4 mat);

Vector3 Transform_Right(const Transform* t);
Vector3 Transform_Up(const Transform* t);
Vector3 Transform_Forward(const Transform* t);

Vector3 Transform_TransformPoint(const Transform* t, Vector3 point);
Vector3 Transform_TransformDirection(const Transform* t, Vector3 dir);
Vector3 Transform_InverseTransformPoint(const Transform* t, Vector3 point);
Vector3 Transform_InverseTransformDirection(const Transform* t, Vector3 dir);

Transform Transform_Combine(Transform parent, Transform local);
Transform Transform_Inverse(Transform t);
Transform Transform_Lerp(Transform a, Transform b, float t);

void Transform_SetPosition(Transform* t, Vector3 position);
void Transform_SetRotation(Transform* t, Quaternion rotation);
void Transform_SetScale(Transform* t, Vector3 scale);

void Transform_Translate(Transform* t, Vector3 delta);
void Transform_TranslateLocal(Transform* t, Vector3 deltaLocal);
void Transform_Rotate(Transform* t, Quaternion deltaRot);
void Transform_RotateLocal(Transform* t, Quaternion deltaRotLocal);
void Transform_RotateAround(Transform* t, Vector3 pivot, Vector3 axis, float angleRad);
void Transform_LookAt(Transform* t, Vector3 target, Vector3 up);

bool Transform_EqualsApprox(Transform a, Transform b, float epsilon);

#endif