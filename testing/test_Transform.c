#include "../src/core/Transform.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define BR printf("\n")
#define EPS 1e-4f
#define HALF_PI 1.5707963f
#define PI 3.1415927f
#define QUARTER_PI 0.7853982f

static int g_total = 0;
static int g_failed = 0;

void debug_message_transform(const char* message, const Transform* t) {
    printf("%s : ", message);
    Transform_Print(t);
    BR;
}

void debug_message_vec3(const char* message, Vector3 v) {
    printf("%s : ", message);
    Vector3_Print(v);
    BR;
}

void debug_message_bool(const char* message, bool v) {
    printf("%s : %s\n", message, v ? "true" : "false");
}

static void section(const char* title) {
    printf("\n=== %s ===\n", title);
}

static void begin_check(const char* message, bool ok) {
    g_total++;
    if (!ok) {
        g_failed++;
    }
    printf("[%s] %s : ", ok ? "PASS" : "FAIL", message);
}

static void print_matrix4(Matrix4 mat) {
    for (int row = 0; row < 4; ++row) {
        printf("    [ %f, %f, %f, %f ]\n",
               mat.m[row + 0] + 0.0f,
               mat.m[row + 4] + 0.0f,
               mat.m[row + 8] + 0.0f,
               mat.m[row + 12] + 0.0f);
    }
}

static Vector3 matrix_translation(Matrix4 mat) {
    return Vector3(mat.m[12], mat.m[13], mat.m[14]);
}

static void check_bool(const char* message, bool actual, bool expected) {
    begin_check(message, actual == expected);
    printf("%s (expected %s)\n", actual ? "true" : "false", expected ? "true" : "false");
}

static void check_ptr(const char* message, const void* actual, const void* expected) {
    begin_check(message, actual == expected);
    printf("%s\n", actual == expected ? "same pointer" : "different pointer");
}

static void check_float(const char* message, float actual, float expected) {
    begin_check(message, fabsf(actual - expected) <= EPS);
    printf("%f (expected %f)\n", actual + 0.0f, expected + 0.0f);
}

static void check_vec3(const char* message, Vector3 actual, Vector3 expected) {
    begin_check(message, Vector3_EqualsApprox(actual, expected, EPS));
    Vector3_Print(actual);
    printf(" (expected ");
    Vector3_Print(expected);
    printf(")\n");
}

static void check_rotation(const char* message, Quaternion actual, Quaternion expected) {
    Quaternion a = Quaternion_Normalize(actual);
    Quaternion b = Quaternion_Normalize(expected);
    begin_check(message, fabsf(Quaternion_Dot(a, b)) >= 1.0f - EPS);
    Quaternion_Print(actual);
    printf(" (expected ");
    Quaternion_Print(expected);
    printf(")\n");
}

static void check_matrix4(const char* message, Matrix4 actual, Matrix4 expected) {
    bool ok = true;
    for (int i = 0; i < 16; ++i) {
        if (fabsf(actual.m[i] - expected.m[i]) > EPS) {
            ok = false;
        }
    }
    begin_check(message, ok);
    BR;
    if (!ok) {
        printf("  actual:\n");
        print_matrix4(actual);
        printf("  expected:\n");
        print_matrix4(expected);
    }
}

static void check_transform(const char* message, Transform actual, Transform expected) {
    begin_check(message, Transform_EqualsApprox(actual, expected, EPS));
    Transform_Print(&actual);
    printf("\n    expected ");
    Transform_Print(&expected);
    BR;
}

int main(void) {
    Quaternion rotZ90 = Quaternion_FromAxisAngle(Vector3(0.0f, 0.0f, 1.0f), HALF_PI);
    Quaternion rotZ180 = Quaternion_FromAxisAngle(Vector3(0.0f, 0.0f, 1.0f), PI);
    Quaternion rotX90 = Quaternion_FromAxisAngle(Vector3(1.0f, 0.0f, 0.0f), HALF_PI);
    Quaternion rotY90 = Quaternion_FromAxisAngle(Vector3(0.0f, 1.0f, 0.0f), HALF_PI);

    section("Parent / child basics");

    Transform parent = Transform_Create(
        Vector3(10.0f, 0.0f, 0.0f),
        Quaternion_Identity(),
        Vector3(2.0f, 2.0f, 2.0f)
    );
    Transform child = Transform_Create(
        Vector3(1.0f, 2.0f, 0.0f),
        rotZ90,
        Vector3(1.0f, 1.0f, 1.0f)
    );

    debug_message_transform("Parent", &parent);
    debug_message_transform("Child", &child);

    Transform_SetParent(&child, &parent);
    check_bool("Child dirty after SetParent", child.dirty, true);
    check_ptr("Child parent pointer", child.parent, &parent);
    check_ptr("Parent child pointer", parent.child, &child);

    Matrix4 w1 = Transform_ToWorldMatrix4(&child);
    check_bool("Child dirty after ToWorldMatrix4", child.dirty, false);
    check_vec3("Child world matrix translation", matrix_translation(w1), Vector3(12.0f, 4.0f, 0.0f));

    Transform_Translate(&parent, Vector3(5.0f, 0.0f, 0.0f));
    check_bool("Child dirty after parent Translate", child.dirty, true);

    Transform_ToWorldMatrix4(&child);
    check_bool("Child dirty after recompute", child.dirty, false);
    check_vec3("Child world pos after parent +5 X", Transform_GetWorldPosition(&child), Vector3(17.0f, 4.0f, 0.0f));
    check_vec3("Child world matrix translation after parent +5 X", matrix_translation(Transform_GetCachedWorldMatrix4(&child)), Vector3(17.0f, 4.0f, 0.0f));
    check_ptr("GetRoot(&child) == &parent", Transform_GetRoot(&child), &parent);
    check_rotation("Child world rotation", Transform_GetWorldRotation(&child), rotZ90);
    check_vec3("Child lossy scale", Transform_GetLossyScale(&child), Vector3(2.0f, 2.0f, 2.0f));

    Transform mover = Transform_Create(
        Vector3(0.0f, 0.0f, 0.0f),
        rotZ90,
        Vector3(1.0f, 1.0f, 1.0f)
    );
    Transform_TranslateLocal(&mover, Vector3(0.0f, 3.0f, 0.0f));
    check_vec3("Mover after TranslateLocal((0, 3, 0)) with rotZ=pi/2", mover.position, Vector3(-3.0f, 0.0f, 0.0f));

    Transform orbiter = Transform_Create(
        Vector3(1.0f, 0.0f, 0.0f),
        Quaternion_Identity(),
        Vector3(1.0f, 1.0f, 1.0f)
    );
    Transform_RotateAround(&orbiter, Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 1.0f), HALF_PI);
    check_vec3("Orbiter around origin by pi/2", orbiter.position, Vector3(0.0f, 1.0f, 0.0f));
    check_bool("Orbiter rot approx rotZ90", Quaternion_EqualsApprox(orbiter.rotation, rotZ90, 1e-4f), true);

    section("Identity / Create / Print");

    Transform ident = Transform_Identity();
    debug_message_transform("Identity", &ident);
    check_vec3("Identity position", ident.position, Vector3(0.0f, 0.0f, 0.0f));
    check_vec3("Identity scale", ident.scale, Vector3(1.0f, 1.0f, 1.0f));
    check_rotation("Identity rotation", ident.rotation, Quaternion_Identity());
    check_bool("Identity dirty", ident.dirty, true);
    check_ptr("Identity parent", ident.parent, NULL);
    check_ptr("Identity child", ident.child, NULL);
    check_matrix4("Identity world matrix", ident.worldMatrix, Matrix4_Identity());

    Transform created = Transform_Create(
        Vector3(3.0f, 4.0f, 5.0f),
        (Quaternion){ 0.0f, 0.0f, 2.0f, 2.0f },
        Vector3(2.0f, 2.0f, 2.0f)
    );
    debug_message_transform("Created", &created);
    check_float("Created rotation length", Quaternion_Len(created.rotation), 1.0f);
    check_rotation("Created rotation is rotZ90", created.rotation, rotZ90);
    check_bool("Created dirty", created.dirty, false);
    check_matrix4("Created cached matrix equals local matrix", Transform_GetCachedWorldMatrix4(&created), Transform_ToLocalMatrix4(&created));

    printf("Print NULL : ");
    Transform_Print(NULL);
    BR;

    section("Hierarchy management");

    Transform selfT = Transform_Identity();
    Transform_SetParent(&selfT, &selfT);
    check_ptr("SetParent on itself ignored", selfT.parent, NULL);
    Transform_SetParent(NULL, &selfT);
    Transform_SetChild(&selfT, NULL);
    Transform_SetChild(NULL, &selfT);
    check_ptr("SetParent(NULL, x) does not crash", selfT.parent, NULL);

    Transform ca = Transform_Identity();
    Transform cb = Transform_Identity();
    Transform cc = Transform_Identity();
    Transform_SetParent(&cb, &ca);
    Transform_SetParent(&cc, &cb);
    Transform_SetParent(&ca, &cc);
    check_ptr("Cycle rejected (a.parent)", ca.parent, NULL);
    check_ptr("Chain intact (b.parent)", cb.parent, &ca);
    check_ptr("Chain intact (c.parent)", cc.parent, &cb);
    check_ptr("GetRoot of chain", Transform_GetRoot(&cc), &ca);
    check_ptr("GetRootConst of chain", Transform_GetRootConst(&cc), &ca);
    check_ptr("GetRoot of root", Transform_GetRoot(&ca), &ca);
    check_ptr("GetRoot(NULL)", Transform_GetRoot(NULL), NULL);
    check_ptr("GetRootConst(NULL)", Transform_GetRootConst(NULL), NULL);

    Transform sp = Transform_Identity();
    Transform sc = Transform_Identity();
    Transform_SetChild(&sp, &sc);
    check_ptr("SetChild sets child.parent", sc.parent, &sp);
    check_ptr("SetChild sets parent.child", sp.child, &sc);
    Transform_DetachParent(&sc);
    check_ptr("DetachParent clears parent", sc.parent, NULL);
    check_ptr("DetachParent clears parent.child", sp.child, NULL);
    check_bool("DetachParent marks dirty", sc.dirty, true);
    Transform_DetachParent(&sc);
    Transform_DetachParent(NULL);
    check_ptr("DetachParent twice is safe", sc.parent, NULL);

    Transform rp = Transform_Identity();
    Transform rc1 = Transform_Identity();
    Transform rc2 = Transform_Identity();
    Transform_SetParent(&rc1, &rp);
    Transform_SetParent(&rc2, &rp);
    check_ptr("Replaced child loses parent", rc1.parent, NULL);
    check_ptr("New child is parent.child", rp.child, &rc2);
    check_ptr("New child parent", rc2.parent, &rp);
    check_bool("Replaced child dirty", rc1.dirty, true);

    Transform p1 = Transform_Identity();
    Transform p2 = Transform_Identity();
    Transform mv = Transform_Identity();
    Transform_SetParent(&mv, &p1);
    Transform_SetParent(&mv, &p2);
    check_ptr("Reparent clears old parent.child", p1.child, NULL);
    check_ptr("Reparent sets new parent", mv.parent, &p2);
    check_ptr("Reparent sets new parent.child", p2.child, &mv);
    Transform_SetParent(&mv, NULL);
    check_ptr("SetParent(NULL) detaches", mv.parent, NULL);
    check_ptr("SetParent(NULL) clears old parent.child", p2.child, NULL);

    Transform_SetParent(&mv, &p1);
    Transform_SetParent(&mv, &p1);
    check_ptr("SetParent twice same parent", p1.child, &mv);
    check_ptr("SetParent twice same parent (parent ptr)", mv.parent, &p1);

    section("Dirty propagation and chain world matrices");

    Transform r = Transform_Create(Vector3(1.0f, 0.0f, 0.0f), Quaternion_Identity(), Vector3(1.0f, 1.0f, 1.0f));
    Transform m = Transform_Create(Vector3(0.0f, 1.0f, 0.0f), Quaternion_Identity(), Vector3(1.0f, 1.0f, 1.0f));
    Transform l = Transform_Create(Vector3(0.0f, 0.0f, 1.0f), Quaternion_Identity(), Vector3(1.0f, 1.0f, 1.0f));
    Transform_SetParent(&m, &r);
    Transform_SetParent(&l, &m);
    check_ptr("Leaf root", Transform_GetRoot(&l), &r);
    check_vec3("Leaf world pos (chain)", Transform_GetWorldPosition(&l), Vector3(1.0f, 1.0f, 1.0f));
    check_vec3("Leaf matrix translation (chain)", matrix_translation(Transform_ToWorldMatrix4(&l)), Vector3(1.0f, 1.0f, 1.0f));
    check_bool("Leaf clean after update", l.dirty, false);
    check_bool("Mid clean after leaf update", m.dirty, false);
    check_bool("Root clean after leaf update", r.dirty, false);

    Transform_SetRotation(&r, rotZ90);
    check_bool("Leaf dirty after root SetRotation", l.dirty, true);
    check_bool("Mid dirty after root SetRotation", m.dirty, true);
    check_vec3("Leaf world pos after root rotZ90", Transform_GetWorldPosition(&l), Vector3(0.0f, 0.0f, 1.0f));
    check_vec3("Leaf matrix translation after root rotZ90", matrix_translation(Transform_ToWorldMatrix4(&l)), Vector3(0.0f, 0.0f, 1.0f));
    check_vec3("Mid matrix translation after root rotZ90", matrix_translation(Transform_ToWorldMatrix4(&m)), Vector3(0.0f, 0.0f, 0.0f));

    Transform_SetScale(&r, Vector3(2.0f, 2.0f, 2.0f));
    check_bool("Leaf dirty after root SetScale", l.dirty, true);
    check_vec3("Leaf world pos after root scale 2", Transform_GetWorldPosition(&l), Vector3(-1.0f, 0.0f, 2.0f));
    check_vec3("Leaf matrix translation after root scale 2", matrix_translation(Transform_ToWorldMatrix4(&l)), Vector3(-1.0f, 0.0f, 2.0f));

    Transform_MarkDirty(&m);
    check_bool("MarkDirty marks node", m.dirty, true);
    check_bool("MarkDirty marks descendants", l.dirty, true);
    Transform_UpdateWorldMatrix(&l);
    check_bool("UpdateWorldMatrix clears leaf dirty", l.dirty, false);
    check_bool("UpdateWorldMatrix clears ancestors dirty", m.dirty, false);
    Transform_UpdateWorldMatrix(NULL);
    Transform_MarkDirty(NULL);

    Transform cp = Transform_Create(Vector3(1.0f, 0.0f, 0.0f), Quaternion_Identity(), Vector3(1.0f, 1.0f, 1.0f));
    Transform cq = Transform_Create(Vector3(0.0f, 1.0f, 0.0f), Quaternion_Identity(), Vector3(1.0f, 1.0f, 1.0f));
    Transform_SetParent(&cq, &cp);
    check_vec3("Cache initial", matrix_translation(Transform_ToWorldMatrix4(&cq)), Vector3(1.0f, 1.0f, 0.0f));
    Transform_Translate(&cp, Vector3(4.0f, 0.0f, 0.0f));
    check_vec3("Cached matrix stays stale before update", matrix_translation(Transform_GetCachedWorldMatrix4(&cq)), Vector3(1.0f, 1.0f, 0.0f));
    check_vec3("Matrix refreshed after ToWorldMatrix4", matrix_translation(Transform_ToWorldMatrix4(&cq)), Vector3(5.0f, 1.0f, 0.0f));
    check_vec3("Cached matrix refreshed", matrix_translation(Transform_GetCachedWorldMatrix4(&cq)), Vector3(5.0f, 1.0f, 0.0f));

    section("World transform getters");

    Transform wp = Transform_Create(Vector3(0.0f, 0.0f, 0.0f), rotZ90, Vector3(1.0f, 1.0f, 1.0f));
    Transform wc = Transform_Create(Vector3(1.0f, 0.0f, 0.0f), rotZ90, Vector3(1.0f, 1.0f, 1.0f));
    Transform_SetParent(&wc, &wp);
    check_vec3("World position (rotated parent)", Transform_GetWorldPosition(&wc), Vector3(0.0f, 1.0f, 0.0f));
    check_rotation("World rotation (rotZ90 * rotZ90)", Transform_GetWorldRotation(&wc), rotZ180);
    check_vec3("Lossy scale (unit)", Transform_GetLossyScale(&wc), Vector3(1.0f, 1.0f, 1.0f));

    Transform wt = Transform_GetWorldTransform(&wc);
    check_vec3("GetWorldTransform position", wt.position, Vector3(0.0f, 1.0f, 0.0f));
    check_matrix4("GetWorldTransform matrix equals ToWorldMatrix4", wt.worldMatrix, Transform_ToWorldMatrix4(&wc));
    check_ptr("GetWorldTransform has no parent", wt.parent, NULL);
    check_ptr("GetWorldTransform has no child", wt.child, NULL);

    Transform wroot = Transform_GetWorldTransform(&wp);
    check_matrix4("GetWorldTransform of root has local matrix", wroot.worldMatrix, Transform_ToLocalMatrix4(&wp));

    check_transform("GetWorldTransform(NULL) is identity", Transform_GetWorldTransform(NULL), Transform_Identity());
    check_vec3("GetWorldPosition(NULL)", Transform_GetWorldPosition(NULL), Vector3(0.0f, 0.0f, 0.0f));
    check_rotation("GetWorldRotation(NULL)", Transform_GetWorldRotation(NULL), Quaternion_Identity());
    check_vec3("GetLossyScale(NULL)", Transform_GetLossyScale(NULL), Vector3(1.0f, 1.0f, 1.0f));

    Transform sp2 = Transform_Create(Vector3(0.0f, 0.0f, 0.0f), Quaternion_Identity(), Vector3(2.0f, 3.0f, 4.0f));
    Transform sc2 = Transform_Create(Vector3(0.0f, 0.0f, 0.0f), Quaternion_Identity(), Vector3(1.0f, 2.0f, 3.0f));
    Transform_SetParent(&sc2, &sp2);
    check_vec3("Lossy scale (non uniform)", Transform_GetLossyScale(&sc2), Vector3(2.0f, 6.0f, 12.0f));

    section("Matrices");

    Transform mt = Transform_Create(Vector3(3.0f, 4.0f, 5.0f), Quaternion_Identity(), Vector3(2.0f, 2.0f, 2.0f));
    Matrix4 lm = Transform_ToLocalMatrix4(&mt);
    check_float("Local matrix m[0]", lm.m[0], 2.0f);
    check_float("Local matrix m[5]", lm.m[5], 2.0f);
    check_float("Local matrix m[10]", lm.m[10], 2.0f);
    check_float("Local matrix m[12]", lm.m[12], 3.0f);
    check_float("Local matrix m[13]", lm.m[13], 4.0f);
    check_float("Local matrix m[14]", lm.m[14], 5.0f);
    check_float("Local matrix m[15]", lm.m[15], 1.0f);
    check_matrix4("ToLocalMatrix4(NULL)", Transform_ToLocalMatrix4(NULL), Matrix4_Identity());
    check_matrix4("ToWorldMatrix4(NULL)", Transform_ToWorldMatrix4(NULL), Matrix4_Identity());
    check_matrix4("GetCachedWorldMatrix4(NULL)", Transform_GetCachedWorldMatrix4(NULL), Matrix4_Identity());

    Transform src = Transform_Create(
        Vector3(1.0f, 2.0f, 3.0f),
        Quaternion_FromAxisAngle(Vector3(0.0f, 1.0f, 0.0f), 0.7f),
        Vector3(2.0f, 3.0f, 4.0f)
    );
    Transform back = Transform_FromMatrix4(Transform_ToLocalMatrix4(&src));
    check_transform("FromMatrix4 roundtrip", back, src);
    check_bool("FromMatrix4 dirty false", back.dirty, false);
    check_ptr("FromMatrix4 parent", back.parent, NULL);
    check_ptr("FromMatrix4 child", back.child, NULL);

    Transform src2 = Transform_Create(
        Vector3(-5.0f, 0.5f, 7.0f),
        Quaternion_FromAxisAngle(Vector3(1.0f, 1.0f, 0.0f), 2.5f),
        Vector3(1.0f, 1.0f, 1.0f)
    );
    check_transform("FromMatrix4 roundtrip (large angle)", Transform_FromMatrix4(Transform_ToLocalMatrix4(&src2)), src2);

    check_transform("FromMatrix4(identity)", Transform_FromMatrix4(Matrix4_Identity()), Transform_Identity());

    Transform neg = Transform_Create(Vector3(0.0f, 0.0f, 0.0f), Quaternion_Identity(), Vector3(-1.0f, 1.0f, 1.0f));
    Transform negBack = Transform_FromMatrix4(Transform_ToLocalMatrix4(&neg));
    check_vec3("FromMatrix4 negative scale", negBack.scale, Vector3(-1.0f, 1.0f, 1.0f));
    check_rotation("FromMatrix4 negative scale rotation", negBack.rotation, Quaternion_Identity());

    section("Direction vectors");

    check_vec3("Right(NULL)", Transform_Right(NULL), Vector3(1.0f, 0.0f, 0.0f));
    check_vec3("Up(NULL)", Transform_Up(NULL), Vector3(0.0f, 1.0f, 0.0f));
    check_vec3("Forward(NULL)", Transform_Forward(NULL), Vector3(0.0f, 0.0f, -1.0f));

    Transform dirId = Transform_Identity();
    check_vec3("Right(identity)", Transform_Right(&dirId), Vector3(1.0f, 0.0f, 0.0f));
    check_vec3("Up(identity)", Transform_Up(&dirId), Vector3(0.0f, 1.0f, 0.0f));
    check_vec3("Forward(identity)", Transform_Forward(&dirId), Vector3(0.0f, 0.0f, -1.0f));

    Transform dirZ = Transform_Create(Vector3(0.0f, 0.0f, 0.0f), rotZ90, Vector3(3.0f, 3.0f, 3.0f));
    check_vec3("Right(rotZ90)", Transform_Right(&dirZ), Vector3(0.0f, 1.0f, 0.0f));
    check_vec3("Up(rotZ90)", Transform_Up(&dirZ), Vector3(-1.0f, 0.0f, 0.0f));
    check_vec3("Forward(rotZ90)", Transform_Forward(&dirZ), Vector3(0.0f, 0.0f, -1.0f));

    Transform dirY = Transform_Create(Vector3(0.0f, 0.0f, 0.0f), rotY90, Vector3(1.0f, 1.0f, 1.0f));
    check_vec3("Right(rotY90)", Transform_Right(&dirY), Vector3(0.0f, 0.0f, -1.0f));
    check_vec3("Up(rotY90)", Transform_Up(&dirY), Vector3(0.0f, 1.0f, 0.0f));
    check_vec3("Forward(rotY90)", Transform_Forward(&dirY), Vector3(-1.0f, 0.0f, 0.0f));

    section("Point and direction transforms");

    Transform pt = Transform_Create(Vector3(1.0f, 2.0f, 3.0f), rotZ90, Vector3(2.0f, 2.0f, 2.0f));
    check_vec3("TransformPoint", Transform_TransformPoint(&pt, Vector3(1.0f, 0.0f, 0.0f)), Vector3(1.0f, 4.0f, 3.0f));
    check_vec3("TransformDirection", Transform_TransformDirection(&pt, Vector3(1.0f, 0.0f, 0.0f)), Vector3(0.0f, 2.0f, 0.0f));
    check_vec3("InverseTransformPoint", Transform_InverseTransformPoint(&pt, Vector3(1.0f, 4.0f, 3.0f)), Vector3(1.0f, 0.0f, 0.0f));
    check_vec3("InverseTransformDirection", Transform_InverseTransformDirection(&pt, Vector3(0.0f, 2.0f, 0.0f)), Vector3(1.0f, 0.0f, 0.0f));
    check_vec3("TransformPoint origin is position", Transform_TransformPoint(&pt, Vector3(0.0f, 0.0f, 0.0f)), pt.position);
    check_vec3("InverseTransformPoint(position) is origin", Transform_InverseTransformPoint(&pt, pt.position), Vector3(0.0f, 0.0f, 0.0f));

    Vector3 roundtripPoint = Vector3(-2.5f, 7.0f, 0.25f);
    check_vec3("Point roundtrip", Transform_InverseTransformPoint(&pt, Transform_TransformPoint(&pt, roundtripPoint)), roundtripPoint);
    check_vec3("Direction roundtrip", Transform_InverseTransformDirection(&pt, Transform_TransformDirection(&pt, roundtripPoint)), roundtripPoint);

    check_vec3("TransformPoint(NULL)", Transform_TransformPoint(NULL, Vector3(1.0f, 2.0f, 3.0f)), Vector3(1.0f, 2.0f, 3.0f));
    check_vec3("TransformDirection(NULL)", Transform_TransformDirection(NULL, Vector3(1.0f, 2.0f, 3.0f)), Vector3(1.0f, 2.0f, 3.0f));
    check_vec3("InverseTransformPoint(NULL)", Transform_InverseTransformPoint(NULL, Vector3(1.0f, 2.0f, 3.0f)), Vector3(1.0f, 2.0f, 3.0f));
    check_vec3("InverseTransformDirection(NULL)", Transform_InverseTransformDirection(NULL, Vector3(1.0f, 2.0f, 3.0f)), Vector3(1.0f, 2.0f, 3.0f));

    Transform ns = Transform_Create(Vector3(0.0f, 0.0f, 0.0f), rotZ90, Vector3(1.0f, 2.0f, 3.0f));
    check_vec3("TransformPoint non uniform scale", Transform_TransformPoint(&ns, Vector3(1.0f, 1.0f, 1.0f)), Vector3(-2.0f, 1.0f, 3.0f));
    check_vec3("InverseTransformPoint non uniform scale", Transform_InverseTransformPoint(&ns, Vector3(-2.0f, 1.0f, 3.0f)), Vector3(1.0f, 1.0f, 1.0f));

    Transform zs = Transform_Create(Vector3(0.0f, 0.0f, 0.0f), Quaternion_Identity(), Vector3(0.0f, 1.0f, 1.0f));
    check_vec3("InverseTransformPoint zero scale", Transform_InverseTransformPoint(&zs, Vector3(1.0f, 1.0f, 1.0f)), Vector3(0.0f, 1.0f, 1.0f));
    check_vec3("InverseTransformDirection zero scale", Transform_InverseTransformDirection(&zs, Vector3(1.0f, 1.0f, 1.0f)), Vector3(0.0f, 1.0f, 1.0f));

    Transform matrixCheck = Transform_Create(Vector3(1.0f, 2.0f, 3.0f), rotY90, Vector3(2.0f, 2.0f, 2.0f));
    Matrix4 mc = Transform_ToLocalMatrix4(&matrixCheck);
    Vector3 viaTransform = Transform_TransformPoint(&matrixCheck, Vector3(1.0f, 1.0f, 1.0f));
    Vector3 viaMatrix = Vector3(
        mc.m[0] * 1.0f + mc.m[4] * 1.0f + mc.m[8] * 1.0f + mc.m[12],
        mc.m[1] * 1.0f + mc.m[5] * 1.0f + mc.m[9] * 1.0f + mc.m[13],
        mc.m[2] * 1.0f + mc.m[6] * 1.0f + mc.m[10] * 1.0f + mc.m[14]
    );
    check_vec3("TransformPoint matches local matrix", viaTransform, viaMatrix);

    section("Combine");

    Transform cmbParent = Transform_Create(Vector3(10.0f, 0.0f, 0.0f), Quaternion_Identity(), Vector3(2.0f, 2.0f, 2.0f));
    Transform cmbLocal = Transform_Create(Vector3(1.0f, 2.0f, 0.0f), rotZ90, Vector3(1.0f, 1.0f, 1.0f));
    Transform cmb = Transform_Combine(cmbParent, cmbLocal);
    check_vec3("Combine position", cmb.position, Vector3(12.0f, 4.0f, 0.0f));
    check_vec3("Combine scale", cmb.scale, Vector3(2.0f, 2.0f, 2.0f));
    check_rotation("Combine rotation", cmb.rotation, rotZ90);
    check_bool("Combine dirty false", cmb.dirty, false);
    check_ptr("Combine parent NULL", cmb.parent, NULL);
    check_ptr("Combine child NULL", cmb.child, NULL);
    check_matrix4("Combine matrix equals local matrix of result", cmb.worldMatrix, Transform_ToLocalMatrix4(&cmb));

    check_transform("Combine(identity, local) == local", Transform_Combine(Transform_Identity(), cmbLocal), cmbLocal);
    check_transform("Combine(parent, identity) == parent", Transform_Combine(cmbParent, Transform_Identity()), cmbParent);

    Transform cmbRotParent = Transform_Create(Vector3(0.0f, 0.0f, 0.0f), rotZ90, Vector3(1.0f, 1.0f, 1.0f));
    Transform cmbRotLocal = Transform_Create(Vector3(1.0f, 0.0f, 0.0f), Quaternion_Identity(), Vector3(1.0f, 1.0f, 1.0f));
    check_vec3("Combine rotated parent position", Transform_Combine(cmbRotParent, cmbRotLocal).position, Vector3(0.0f, 1.0f, 0.0f));

    Transform cmbScaleParent = Transform_Create(Vector3(0.0f, 0.0f, 0.0f), Quaternion_Identity(), Vector3(2.0f, 3.0f, 4.0f));
    Transform cmbScaleLocal = Transform_Create(Vector3(1.0f, 1.0f, 1.0f), Quaternion_Identity(), Vector3(1.0f, 2.0f, 3.0f));
    Transform cmbScaled = Transform_Combine(cmbScaleParent, cmbScaleLocal);
    check_vec3("Combine scaled position", cmbScaled.position, Vector3(2.0f, 3.0f, 4.0f));
    check_vec3("Combine scaled scale", cmbScaled.scale, Vector3(2.0f, 6.0f, 12.0f));

    Transform assocA = Transform_Create(Vector3(1.0f, 0.0f, 0.0f), rotX90, Vector3(2.0f, 2.0f, 2.0f));
    Transform assocB = Transform_Create(Vector3(0.0f, 1.0f, 0.0f), rotY90, Vector3(1.0f, 1.0f, 1.0f));
    Transform assocC = Transform_Create(Vector3(0.0f, 0.0f, 1.0f), rotZ90, Vector3(3.0f, 3.0f, 3.0f));
    check_transform(
        "Combine associativity",
        Transform_Combine(Transform_Combine(assocA, assocB), assocC),
        Transform_Combine(assocA, Transform_Combine(assocB, assocC))
    );

    section("Inverse");

    Transform invSrc = Transform_Create(Vector3(1.0f, 2.0f, 3.0f), rotZ90, Vector3(2.0f, 2.0f, 2.0f));
    Transform inv = Transform_Inverse(invSrc);
    check_rotation("Inverse rotation", inv.rotation, Quaternion_Conjugate(rotZ90));
    check_vec3("Inverse scale", inv.scale, Vector3(0.5f, 0.5f, 0.5f));
    check_bool("Inverse dirty false", inv.dirty, false);
    check_transform("Combine(inverse, t) == identity", Transform_Combine(inv, invSrc), Transform_Identity());
    check_transform("Combine(t, inverse) == identity", Transform_Combine(invSrc, inv), Transform_Identity());
    Vector3 invPoint = Vector3(0.5f, -1.0f, 2.0f);
    check_vec3("Inverse maps point back", Transform_TransformPoint(&inv, Transform_TransformPoint(&invSrc, invPoint)), invPoint);

    Transform nuSrc = Transform_Create(Vector3(1.0f, 2.0f, 3.0f), Quaternion_Identity(), Vector3(1.0f, 2.0f, 4.0f));
    Transform nuInv = Transform_Inverse(nuSrc);
    check_vec3("Inverse non uniform position", nuInv.position, Vector3(-1.0f, -1.0f, -0.75f));
    check_vec3("Inverse non uniform scale", nuInv.scale, Vector3(1.0f, 0.5f, 0.25f));
    check_transform("Combine(inverse, t) == identity (non uniform)", Transform_Combine(nuInv, nuSrc), Transform_Identity());

    Transform zeroInv = Transform_Inverse(zs);
    check_vec3("Inverse zero scale component", zeroInv.scale, Vector3(0.0f, 1.0f, 1.0f));

    check_transform("Inverse(identity) == identity", Transform_Inverse(Transform_Identity()), Transform_Identity());

    section("Lerp");

    Transform lerpA = Transform_Identity();
    Transform lerpB = Transform_Create(Vector3(10.0f, 20.0f, 30.0f), rotZ90, Vector3(3.0f, 3.0f, 3.0f));
    Transform lerpMid = Transform_Lerp(lerpA, lerpB, 0.5f);
    check_vec3("Lerp position", lerpMid.position, Vector3(5.0f, 10.0f, 15.0f));
    check_vec3("Lerp scale", lerpMid.scale, Vector3(2.0f, 2.0f, 2.0f));
    check_rotation("Lerp rotation", lerpMid.rotation, Quaternion_FromAxisAngle(Vector3(0.0f, 0.0f, 1.0f), QUARTER_PI));
    check_bool("Lerp dirty false", lerpMid.dirty, false);
    check_matrix4("Lerp matrix equals local matrix of result", lerpMid.worldMatrix, Transform_ToLocalMatrix4(&lerpMid));
    check_transform("Lerp t=0", Transform_Lerp(lerpA, lerpB, 0.0f), lerpA);
    check_transform("Lerp t=1", Transform_Lerp(lerpA, lerpB, 1.0f), lerpB);
    check_transform("Lerp t=2 clamped", Transform_Lerp(lerpA, lerpB, 2.0f), lerpB);
    check_transform("Lerp t=-1 clamped", Transform_Lerp(lerpA, lerpB, -1.0f), lerpA);
    check_transform("Lerp same transform", Transform_Lerp(lerpB, lerpB, 0.3f), lerpB);

    section("Setters");

    Transform st = Transform_Create(Vector3(0.0f, 0.0f, 0.0f), Quaternion_Identity(), Vector3(1.0f, 1.0f, 1.0f));
    Transform_SetPosition(&st, Vector3(1.0f, 2.0f, 3.0f));
    check_vec3("SetPosition", st.position, Vector3(1.0f, 2.0f, 3.0f));
    check_bool("SetPosition marks dirty", st.dirty, true);

    Transform_ToWorldMatrix4(&st);
    Transform_SetRotation(&st, (Quaternion){ 0.0f, 0.0f, 2.0f, 2.0f });
    check_float("SetRotation normalizes", Quaternion_Len(st.rotation), 1.0f);
    check_rotation("SetRotation value", st.rotation, rotZ90);
    check_bool("SetRotation marks dirty", st.dirty, true);

    Transform_ToWorldMatrix4(&st);
    Transform_SetScale(&st, Vector3(4.0f, 5.0f, 6.0f));
    check_vec3("SetScale", st.scale, Vector3(4.0f, 5.0f, 6.0f));
    check_bool("SetScale marks dirty", st.dirty, true);

    Transform_SetRotation(&st, (Quaternion){ 0.0f, 0.0f, 0.0f, 0.0f });
    check_rotation("SetRotation zero quaternion gives identity", st.rotation, Quaternion_Identity());

    Transform_SetPosition(NULL, Vector3(1.0f, 1.0f, 1.0f));
    Transform_SetRotation(NULL, rotZ90);
    Transform_SetScale(NULL, Vector3(1.0f, 1.0f, 1.0f));
    Transform_Translate(NULL, Vector3(1.0f, 1.0f, 1.0f));
    Transform_TranslateLocal(NULL, Vector3(1.0f, 1.0f, 1.0f));
    Transform_Rotate(NULL, rotZ90);
    Transform_RotateLocal(NULL, rotZ90);
    Transform_RotateAround(NULL, Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 1.0f), 1.0f);
    Transform_LookAt(NULL, Vector3(0.0f, 0.0f, -1.0f), Vector3(0.0f, 1.0f, 0.0f));
    check_bool("NULL setters do not crash", true, true);

    section("Translate");

    Transform tr = Transform_Create(Vector3(1.0f, 1.0f, 1.0f), Quaternion_Identity(), Vector3(1.0f, 1.0f, 1.0f));
    Transform_Translate(&tr, Vector3(1.0f, 2.0f, 3.0f));
    check_vec3("Translate", tr.position, Vector3(2.0f, 3.0f, 4.0f));
    check_bool("Translate marks dirty", tr.dirty, true);

    Transform trl = Transform_Create(Vector3(0.0f, 0.0f, 0.0f), rotY90, Vector3(5.0f, 5.0f, 5.0f));
    Transform_TranslateLocal(&trl, Vector3(0.0f, 0.0f, 5.0f));
    check_vec3("TranslateLocal rotY90 ignores scale", trl.position, Vector3(5.0f, 0.0f, 0.0f));
    check_bool("TranslateLocal marks dirty", trl.dirty, true);

    Transform trli = Transform_Create(Vector3(1.0f, 1.0f, 1.0f), Quaternion_Identity(), Vector3(1.0f, 1.0f, 1.0f));
    Transform_TranslateLocal(&trli, Vector3(1.0f, 2.0f, 3.0f));
    check_vec3("TranslateLocal identity equals Translate", trli.position, Vector3(2.0f, 3.0f, 4.0f));

    section("Rotate");

    Transform rw = Transform_Create(Vector3(0.0f, 0.0f, 0.0f), rotX90, Vector3(1.0f, 1.0f, 1.0f));
    Transform_Rotate(&rw, rotZ90);
    check_vec3("Right after world Rotate", Transform_Right(&rw), Vector3(0.0f, 1.0f, 0.0f));
    check_bool("Rotate marks dirty", rw.dirty, true);

    Transform rl = Transform_Create(Vector3(0.0f, 0.0f, 0.0f), rotX90, Vector3(1.0f, 1.0f, 1.0f));
    Transform_RotateLocal(&rl, rotZ90);
    check_vec3("Right after local Rotate", Transform_Right(&rl), Vector3(0.0f, 0.0f, 1.0f));
    check_bool("RotateLocal marks dirty", rl.dirty, true);

    Transform rn = Transform_Create(Vector3(0.0f, 0.0f, 0.0f), Quaternion_Identity(), Vector3(1.0f, 1.0f, 1.0f));
    Transform_Rotate(&rn, (Quaternion){ 0.0f, 0.0f, 2.0f, 2.0f });
    check_float("Rotate keeps unit length", Quaternion_Len(rn.rotation), 1.0f);
    check_rotation("Rotate with non unit quaternion", rn.rotation, rotZ90);
    Transform_RotateLocal(&rn, (Quaternion){ 0.0f, 0.0f, 2.0f, 2.0f });
    check_float("RotateLocal keeps unit length", Quaternion_Len(rn.rotation), 1.0f);
    check_rotation("RotateLocal twice gives rotZ180", rn.rotation, rotZ180);

    Transform rfull = Transform_Create(Vector3(0.0f, 0.0f, 0.0f), Quaternion_Identity(), Vector3(1.0f, 1.0f, 1.0f));
    for (int i = 0; i < 4; ++i) {
        Transform_Rotate(&rfull, rotZ90);
    }
    check_rotation("Four rotZ90 give identity", rfull.rotation, Quaternion_Identity());

    section("RotateAround");

    Transform ra = Transform_Create(Vector3(2.0f, 0.0f, 0.0f), Quaternion_Identity(), Vector3(1.0f, 1.0f, 1.0f));
    Transform_RotateAround(&ra, Vector3(1.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 5.0f), HALF_PI);
    check_vec3("RotateAround pivot (1,0,0) position", ra.position, Vector3(1.0f, 1.0f, 0.0f));
    check_rotation("RotateAround rotation", ra.rotation, rotZ90);
    check_bool("RotateAround marks dirty", ra.dirty, true);

    Transform rb = Transform_Create(Vector3(2.0f, 0.0f, 0.0f), Quaternion_Identity(), Vector3(1.0f, 1.0f, 1.0f));
    Transform_RotateAround(&rb, Vector3(1.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 1.0f), 2.0f * PI);
    check_vec3("RotateAround full turn position", rb.position, Vector3(2.0f, 0.0f, 0.0f));
    check_rotation("RotateAround full turn rotation", rb.rotation, Quaternion_Identity());

    Transform rc = Transform_Create(Vector3(0.0f, 0.0f, 3.0f), Quaternion_Identity(), Vector3(1.0f, 1.0f, 1.0f));
    Transform_RotateAround(&rc, Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 1.0f, 0.0f), HALF_PI);
    check_vec3("RotateAround Y axis position", rc.position, Vector3(3.0f, 0.0f, 0.0f));
    check_float("RotateAround preserves distance", Vector3_Len(rc.position), 3.0f);

    Transform rd = Transform_Create(Vector3(4.0f, 5.0f, 6.0f), Quaternion_Identity(), Vector3(1.0f, 1.0f, 1.0f));
    Transform_RotateAround(&rd, Vector3(4.0f, 5.0f, 6.0f), Vector3(0.0f, 0.0f, 1.0f), 1.0f);
    check_vec3("RotateAround pivot == position keeps position", rd.position, Vector3(4.0f, 5.0f, 6.0f));

    section("LookAt");

    Transform la = Transform_Identity();
    Transform_LookAt(&la, Vector3(0.0f, 0.0f, -5.0f), Vector3(0.0f, 1.0f, 0.0f));
    check_vec3("LookAt -Z forward", Transform_Forward(&la), Vector3(0.0f, 0.0f, -1.0f));
    check_vec3("LookAt -Z right", Transform_Right(&la), Vector3(1.0f, 0.0f, 0.0f));
    check_vec3("LookAt -Z up", Transform_Up(&la), Vector3(0.0f, 1.0f, 0.0f));
    check_bool("LookAt marks dirty", la.dirty, true);

    Transform lb = Transform_Identity();
    Transform_LookAt(&lb, Vector3(5.0f, 0.0f, 0.0f), Vector3(0.0f, 1.0f, 0.0f));
    check_vec3("LookAt +X forward", Transform_Forward(&lb), Vector3(1.0f, 0.0f, 0.0f));
    check_vec3("LookAt +X up", Transform_Up(&lb), Vector3(0.0f, 1.0f, 0.0f));
    check_vec3("LookAt +X right", Transform_Right(&lb), Vector3(0.0f, 0.0f, 1.0f));

    Transform lc = Transform_Create(Vector3(1.0f, 1.0f, 1.0f), Quaternion_Identity(), Vector3(1.0f, 1.0f, 1.0f));
    Transform_LookAt(&lc, Vector3(1.0f, 1.0f, -4.0f), Vector3(0.0f, 1.0f, 0.0f));
    check_vec3("LookAt with offset position forward", Transform_Forward(&lc), Vector3(0.0f, 0.0f, -1.0f));
    check_vec3("LookAt does not move transform", lc.position, Vector3(1.0f, 1.0f, 1.0f));

    Transform ld = Transform_Create(Vector3(0.0f, 0.0f, 0.0f), rotZ90, Vector3(1.0f, 1.0f, 1.0f));
    Transform_LookAt(&ld, Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 1.0f, 0.0f));
    check_rotation("LookAt target == position leaves rotation unchanged", ld.rotation, rotZ90);

    Transform le = Transform_Identity();
    Transform_LookAt(&le, Vector3(0.0f, 5.0f, 0.0f), Vector3(0.0f, 1.0f, 0.0f));
    check_vec3("LookAt straight up forward (degenerate up)", Transform_Forward(&le), Vector3(0.0f, 1.0f, 0.0f));
    check_float("LookAt straight up keeps unit rotation", Quaternion_Len(le.rotation), 1.0f);

    Transform lf = Transform_Identity();
    Transform_LookAt(&lf, Vector3(0.0f, -5.0f, 0.0f), Vector3(0.0f, 1.0f, 0.0f));
    check_vec3("LookAt straight down forward (degenerate up)", Transform_Forward(&lf), Vector3(0.0f, -1.0f, 0.0f));

    Transform lg = Transform_Identity();
    Transform_LookAt(&lg, Vector3(3.0f, 4.0f, 5.0f), Vector3(0.0f, 1.0f, 0.0f));
    check_vec3("LookAt diagonal forward", Transform_Forward(&lg), Vector3_Normalize(Vector3(3.0f, 4.0f, 5.0f)));
    check_float("LookAt diagonal right/forward orthogonal", Vector3_Dot(Transform_Right(&lg), Transform_Forward(&lg)), 0.0f);
    check_float("LookAt diagonal up/forward orthogonal", Vector3_Dot(Transform_Up(&lg), Transform_Forward(&lg)), 0.0f);

    section("EqualsApprox");

    Transform ea = Transform_Create(Vector3(1.0f, 2.0f, 3.0f), rotZ90, Vector3(1.0f, 1.0f, 1.0f));
    check_bool("EqualsApprox same", Transform_EqualsApprox(ea, ea, EPS), true);

    Transform eb = ea;
    eb.rotation = Quaternion_Scale(ea.rotation, -1.0f);
    check_bool("EqualsApprox negated quaternion", Transform_EqualsApprox(ea, eb, EPS), true);

    Transform ec = ea;
    ec.position.x += 1.0f;
    check_bool("EqualsApprox different position", Transform_EqualsApprox(ea, ec, EPS), false);

    Transform ed = ea;
    ed.scale.y = 2.0f;
    check_bool("EqualsApprox different scale", Transform_EqualsApprox(ea, ed, EPS), false);

    Transform ee = ea;
    ee.rotation = rotX90;
    check_bool("EqualsApprox different rotation", Transform_EqualsApprox(ea, ee, EPS), false);

    Transform ef = ea;
    ef.position.x += 0.05f;
    check_bool("EqualsApprox within large epsilon", Transform_EqualsApprox(ea, ef, 0.1f), true);

    printf("\n%d / %d checks passed\n", g_total - g_failed, g_total);

    return g_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}