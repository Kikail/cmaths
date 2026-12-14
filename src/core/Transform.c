#include "Transform.h"
#include <stdio.h>
#include <math.h>

static bool Transform_IsAncestor(const Transform* potentialAncestor, const Transform* node) {
    const Transform* curr = node ? node->parent : NULL;
    while (curr != NULL) {
        if (curr == potentialAncestor) {
            return true;
        }
        curr = curr->parent;
    }
    return false;
}

static Matrix4 Transform_ComputeLocalMatrix(Vector3 pos, Quaternion rot, Vector3 scale) {
    Matrix4 matT = Matrix4_Translate(pos);
    Matrix4 matR = Quaternion_ToMatrix4(Quaternion_Normalize(rot));
    Matrix4 matS = Matrix4_ScaleVec(scale);
    return Matrix4_Mul(matT, Matrix4_Mul(matR, matS));
}

void Transform_Print(const Transform* t) {
    if (!t) {
        printf("Transform { NULL }");
        return;
    }
    printf("Transform { pos: ");
    Vector3_Print(t->position);
    printf(", rot: ");
    Quaternion_Print(t->rotation);
    printf(", scale: ");
    Vector3_Print(t->scale);
    printf(", parent: %s, child: %s, dirty: %s }",
           t->parent ? "set" : "none",
           t->child ? "set" : "none",
           t->dirty ? "true" : "false");
}

Transform Transform_Identity(void) {
    return (Transform){
        .position = Vector3(0.0f, 0.0f, 0.0f),
        .rotation = Quaternion_Identity(),
        .scale = Vector3(1.0f, 1.0f, 1.0f),
        .child = NULL,
        .parent = NULL,
        .worldMatrix = Matrix4_Identity(),
        .dirty = true
    };
}

Transform Transform_Create(Vector3 position, Quaternion rotation, Vector3 scale) {
    Transform t = {
        .position = position,
        .rotation = Quaternion_Normalize(rotation),
        .scale = scale,
        .child = NULL,
        .parent = NULL,
        .worldMatrix = Matrix4_Identity(),
        .dirty = true
    };
    t.worldMatrix = Transform_ComputeLocalMatrix(t.position, t.rotation, t.scale);
    t.dirty = false;
    return t;
}

void Transform_MarkDirty(Transform* t) {
    Transform* curr = t;
    while (curr != NULL) {
        curr->dirty = true;
        curr = curr->child;
    }
}

void Transform_UpdateWorldMatrix(Transform* t) {
    if (!t) {
        return;
    }
    if (t->parent) {
        Transform_UpdateWorldMatrix(t->parent);
        Matrix4 localMat = Transform_ComputeLocalMatrix(t->position, t->rotation, t->scale);
        t->worldMatrix = Matrix4_Mul(t->parent->worldMatrix, localMat);
    } else {
        t->worldMatrix = Transform_ComputeLocalMatrix(t->position, t->rotation, t->scale);
    }
    t->dirty = false;
}

void Transform_DetachParent(Transform* t) {
    if (!t || !t->parent) {
        return;
    }
    if (t->parent->child == t) {
        t->parent->child = NULL;
    }
    t->parent = NULL;
    Transform_MarkDirty(t);
}

void Transform_SetParent(Transform* child, Transform* parent) {
    if (!child || child == parent) {
        return;
    }
    if (Transform_IsAncestor(child, parent)) {
        return;
    }
    Transform_DetachParent(child);
    child->parent = parent;
    if (parent) {
        if (parent->child && parent->child != child) {
            parent->child->parent = NULL;
            Transform_MarkDirty(parent->child);
        }
        parent->child = child;
    }
    Transform_MarkDirty(child);
}

void Transform_SetChild(Transform* parent, Transform* child) {
    Transform_SetParent(child, parent);
}

Transform* Transform_GetRoot(Transform* t) {
    if (!t) {
        return NULL;
    }
    Transform* curr = t;
    while (curr->parent != NULL) {
        curr = curr->parent;
    }
    return curr;
}

const Transform* Transform_GetRootConst(const Transform* t) {
    if (!t) {
        return NULL;
    }
    const Transform* curr = t;
    while (curr->parent != NULL) {
        curr = curr->parent;
    }
    return curr;
}

Transform Transform_GetWorldTransform(const Transform* t) {
    if (!t) {
        return Transform_Identity();
    }
    Transform local = {
        .position = t->position,
        .rotation = t->rotation,
        .scale = t->scale,
        .child = NULL,
        .parent = NULL,
        .worldMatrix = Matrix4_Identity(),
        .dirty = false
    };
    local.worldMatrix = Transform_ComputeLocalMatrix(local.position, local.rotation, local.scale);
    if (!t->parent) {
        return local;
    }
    Transform parentWorld = Transform_GetWorldTransform(t->parent);
    return Transform_Combine(parentWorld, local);
}

Vector3 Transform_GetWorldPosition(const Transform* t) {
    return Transform_GetWorldTransform(t).position;
}

Quaternion Transform_GetWorldRotation(const Transform* t) {
    return Transform_GetWorldTransform(t).rotation;
}

Vector3 Transform_GetLossyScale(const Transform* t) {
    return Transform_GetWorldTransform(t).scale;
}

Matrix4 Transform_ToLocalMatrix4(const Transform* t) {
    if (!t) {
        return Matrix4_Identity();
    }
    return Transform_ComputeLocalMatrix(t->position, t->rotation, t->scale);
}

Matrix4 Transform_ToWorldMatrix4(Transform* t) {
    if (!t) {
        return Matrix4_Identity();
    }
    if (t->dirty || (t->parent && t->parent->dirty)) {
        Transform_UpdateWorldMatrix(t);
    }
    return t->worldMatrix;
}

Matrix4 Transform_GetCachedWorldMatrix4(const Transform* t) {
    if (!t) {
        return Matrix4_Identity();
    }
    return t->worldMatrix;
}

Transform Transform_FromMatrix4(Matrix4 mat) {
    Vector3 pos = Vector3(mat.m[12], mat.m[13], mat.m[14]);

    Vector3 col0 = Vector3(mat.m[0], mat.m[1], mat.m[2]);
    Vector3 col1 = Vector3(mat.m[4], mat.m[5], mat.m[6]);
    Vector3 col2 = Vector3(mat.m[8], mat.m[9], mat.m[10]);

    float sx = Vector3_Len(col0);
    float sy = Vector3_Len(col1);
    float sz = Vector3_Len(col2);

    float det = Matrix4_Determinant(mat);
    if (det < 0.0f) {
        sx = -sx;
    }

    Matrix4 rotMat = Matrix4_Identity();
    if (fabsf(sx) > 1e-12f) {
        rotMat.m[0] = mat.m[0] / sx;
        rotMat.m[1] = mat.m[1] / sx;
        rotMat.m[2] = mat.m[2] / sx;
    }
    if (fabsf(sy) > 1e-12f) {
        rotMat.m[4] = mat.m[4] / sy;
        rotMat.m[5] = mat.m[5] / sy;
        rotMat.m[6] = mat.m[6] / sy;
    }
    if (fabsf(sz) > 1e-12f) {
        rotMat.m[8]  = mat.m[8] / sz;
        rotMat.m[9]  = mat.m[9] / sz;
        rotMat.m[10] = mat.m[10] / sz;
    }

    Transform out = {
        .position = pos,
        .rotation = Quaternion_FromMatrix4(rotMat),
        .scale = Vector3(sx, sy, sz),
        .child = NULL,
        .parent = NULL,
        .worldMatrix = mat,
        .dirty = false
    };
    return out;
}

Vector3 Transform_Right(const Transform* t) {
    if (!t) {
        return Vector3(1.0f, 0.0f, 0.0f);
    }
    return Vector3_Normalize(Quaternion_RotateVector3(t->rotation, Vector3(1.0f, 0.0f, 0.0f)));
}

Vector3 Transform_Up(const Transform* t) {
    if (!t) {
        return Vector3(0.0f, 1.0f, 0.0f);
    }
    return Vector3_Normalize(Quaternion_RotateVector3(t->rotation, Vector3(0.0f, 1.0f, 0.0f)));
}

Vector3 Transform_Forward(const Transform* t) {
    if (!t) {
        return Vector3(0.0f, 0.0f, -1.0f);
    }
    return Vector3_Normalize(Quaternion_RotateVector3(t->rotation, Vector3(0.0f, 0.0f, -1.0f)));
}

Vector3 Transform_TransformPoint(const Transform* t, Vector3 point) {
    if (!t) {
        return point;
    }
    Vector3 scaled = Vector3(point.x * t->scale.x, point.y * t->scale.y, point.z * t->scale.z);
    Vector3 rotated = Quaternion_RotateVector3(t->rotation, scaled);
    return Vector3_Add(t->position, rotated);
}

Vector3 Transform_TransformDirection(const Transform* t, Vector3 dir) {
    if (!t) {
        return dir;
    }
    Vector3 scaled = Vector3(dir.x * t->scale.x, dir.y * t->scale.y, dir.z * t->scale.z);
    return Quaternion_RotateVector3(t->rotation, scaled);
}

Vector3 Transform_InverseTransformPoint(const Transform* t, Vector3 point) {
    if (!t) {
        return point;
    }
    Vector3 delta = Vector3_Sub(point, t->position);
    Quaternion invRot = Quaternion_Conjugate(Quaternion_Normalize(t->rotation));
    Vector3 unrotated = Quaternion_RotateVector3(invRot, delta);

    return Vector3(
        (fabsf(t->scale.x) > 1e-12f) ? (unrotated.x / t->scale.x) : 0.0f,
        (fabsf(t->scale.y) > 1e-12f) ? (unrotated.y / t->scale.y) : 0.0f,
        (fabsf(t->scale.z) > 1e-12f) ? (unrotated.z / t->scale.z) : 0.0f
    );
}

Vector3 Transform_InverseTransformDirection(const Transform* t, Vector3 dir) {
    if (!t) {
        return dir;
    }
    Quaternion invRot = Quaternion_Conjugate(Quaternion_Normalize(t->rotation));
    Vector3 unrotated = Quaternion_RotateVector3(invRot, dir);

    return Vector3(
        (fabsf(t->scale.x) > 1e-12f) ? (unrotated.x / t->scale.x) : 0.0f,
        (fabsf(t->scale.y) > 1e-12f) ? (unrotated.y / t->scale.y) : 0.0f,
        (fabsf(t->scale.z) > 1e-12f) ? (unrotated.z / t->scale.z) : 0.0f
    );
}

Transform Transform_Combine(Transform parent, Transform local) {
    Quaternion parentRot = Quaternion_Normalize(parent.rotation);
    Quaternion combinedRot = Quaternion_Normalize(Quaternion_Mul(parentRot, local.rotation));

    Vector3 scaledLocalPos = Vector3(
        local.position.x * parent.scale.x,
        local.position.y * parent.scale.y,
        local.position.z * parent.scale.z
    );
    Vector3 worldPos = Vector3_Add(parent.position, Quaternion_RotateVector3(parentRot, scaledLocalPos));

    Vector3 combinedScale = Vector3(
        parent.scale.x * local.scale.x,
        parent.scale.y * local.scale.y,
        parent.scale.z * local.scale.z
    );

    Transform out = {
        .position = worldPos,
        .rotation = combinedRot,
        .scale = combinedScale,
        .child = NULL,
        .parent = NULL,
        .worldMatrix = Matrix4_Identity(),
        .dirty = true
    };
    out.worldMatrix = Transform_ComputeLocalMatrix(out.position, out.rotation, out.scale);
    out.dirty = false;
    return out;
}

Transform Transform_Inverse(Transform t) {
    Quaternion invRot = Quaternion_Conjugate(Quaternion_Normalize(t.rotation));
    Vector3 invScale = Vector3(
        (fabsf(t.scale.x) > 1e-12f) ? (1.0f / t.scale.x) : 0.0f,
        (fabsf(t.scale.y) > 1e-12f) ? (1.0f / t.scale.y) : 0.0f,
        (fabsf(t.scale.z) > 1e-12f) ? (1.0f / t.scale.z) : 0.0f
    );

    Vector3 rotatedNegPos = Quaternion_RotateVector3(invRot, Vector3_Neg(t.position));
    Vector3 invPos = Vector3_Mul(invScale, rotatedNegPos);

    Transform out = {
        .position = invPos,
        .rotation = invRot,
        .scale = invScale,
        .child = NULL,
        .parent = NULL,
        .worldMatrix = Matrix4_Identity(),
        .dirty = true
    };
    out.worldMatrix = Transform_ComputeLocalMatrix(out.position, out.rotation, out.scale);
    out.dirty = false;
    return out;
}

Transform Transform_Lerp(Transform a, Transform b, float t) {
    float clampedT = (t < 0.0f) ? 0.0f : ((t > 1.0f) ? 1.0f : t);
    Transform out = {
        .position = Vector3_Lerp(a.position, b.position, clampedT),
        .rotation = Quaternion_Slerp(a.rotation, b.rotation, clampedT),
        .scale = Vector3_Lerp(a.scale, b.scale, clampedT),
        .child = NULL,
        .parent = NULL,
        .worldMatrix = Matrix4_Identity(),
        .dirty = true
    };
    out.worldMatrix = Transform_ComputeLocalMatrix(out.position, out.rotation, out.scale);
    out.dirty = false;
    return out;
}

void Transform_SetPosition(Transform* t, Vector3 position) {
    if (!t) {
        return;
    }
    t->position = position;
    Transform_MarkDirty(t);
}

void Transform_SetRotation(Transform* t, Quaternion rotation) {
    if (!t) {
        return;
    }
    t->rotation = Quaternion_Normalize(rotation);
    Transform_MarkDirty(t);
}

void Transform_SetScale(Transform* t, Vector3 scale) {
    if (!t) {
        return;
    }
    t->scale = scale;
    Transform_MarkDirty(t);
}

void Transform_Translate(Transform* t, Vector3 delta) {
    if (!t) {
        return;
    }
    t->position = Vector3_Add(t->position, delta);
    Transform_MarkDirty(t);
}

void Transform_TranslateLocal(Transform* t, Vector3 deltaLocal) {
    if (!t) {
        return;
    }
    Vector3 worldDelta = Quaternion_RotateVector3(t->rotation, deltaLocal);
    t->position = Vector3_Add(t->position, worldDelta);
    Transform_MarkDirty(t);
}

void Transform_Rotate(Transform* t, Quaternion deltaRot) {
    if (!t) {
        return;
    }
    t->rotation = Quaternion_Normalize(Quaternion_Mul(Quaternion_Normalize(deltaRot), t->rotation));
    Transform_MarkDirty(t);
}

void Transform_RotateLocal(Transform* t, Quaternion deltaRotLocal) {
    if (!t) {
        return;
    }
    t->rotation = Quaternion_Normalize(Quaternion_Mul(t->rotation, Quaternion_Normalize(deltaRotLocal)));
    Transform_MarkDirty(t);
}

void Transform_RotateAround(Transform* t, Vector3 pivot, Vector3 axis, float angleRad) {
    if (!t) {
        return;
    }
    Quaternion rot = Quaternion_FromAxisAngle(axis, angleRad);
    Vector3 dir = Vector3_Sub(t->position, pivot);
    Vector3 rotatedDir = Quaternion_RotateVector3(rot, dir);

    t->position = Vector3_Add(pivot, rotatedDir);
    t->rotation = Quaternion_Normalize(Quaternion_Mul(rot, t->rotation));
    Transform_MarkDirty(t);
}

void Transform_LookAt(Transform* t, Vector3 target, Vector3 up) {
    if (!t) {
        return;
    }
    Vector3 toTarget = Vector3_Sub(target, t->position);
    if (Vector3_LenSquared(toTarget) <= 1e-12f) {
        return;
    }

    Vector3 forward = Vector3_Normalize(toTarget);
    Vector3 right = Vector3_Cross(forward, up);
    if (Vector3_LenSquared(right) <= 1e-12f) {
        Vector3 fallbackUp = (fabsf(forward.y) < 0.999f)
            ? Vector3(0.0f, 1.0f, 0.0f)
            : Vector3(1.0f, 0.0f, 0.0f);
        right = Vector3_Cross(forward, fallbackUp);
    }
    right = Vector3_Normalize(right);
    Vector3 trueUp = Vector3_Cross(right, forward);

    Matrix4 rotMat = Matrix4_Identity();
    rotMat.m[0] = right.x;     rotMat.m[1] = right.y;     rotMat.m[2]  = right.z;
    rotMat.m[4] = trueUp.x;    rotMat.m[5] = trueUp.y;    rotMat.m[6]  = trueUp.z;
    rotMat.m[8] = -forward.x;  rotMat.m[9] = -forward.y;  rotMat.m[10] = -forward.z;

    t->rotation = Quaternion_FromMatrix4(rotMat);
    Transform_MarkDirty(t);
}

bool Transform_EqualsApprox(Transform a, Transform b, float epsilon) {
    Quaternion negB = Quaternion_Scale(b.rotation, -1.0f);
    bool rotationEqual = Quaternion_EqualsApprox(a.rotation, b.rotation, epsilon) ||
                         Quaternion_EqualsApprox(a.rotation, negB, epsilon);
    return Vector3_EqualsApprox(a.position, b.position, epsilon) &&
           rotationEqual &&
           Vector3_EqualsApprox(a.scale, b.scale, epsilon);
}