#include "../src/core/Quaternion.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define BR printf("\n")
#define EPS 1e-4f
#define HALF_PI 1.5707963f
#define PI 3.1415927f
#define QUARTER_PI 0.7853982f

static int g_total = 0;
static int g_failed = 0;

void debug_message_quat(const char* message, Quaternion q) {
    printf("%s : ", message);
    Quaternion_Print(q);
    BR;
}

void debug_message_vec3(const char* message, Vector3 v) {
    printf("%s : ", message);
    Vector3_Print(v);
    BR;
}

void debug_message_mat4(const char* message, Matrix4 m) {
    printf("%s :\n", message);
    Matrix4_Print(m);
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

static void check_bool(const char* message, bool actual, bool expected) {
    begin_check(message, actual == expected);
    printf("%s (expected %s)\n", actual ? "true" : "false", expected ? "true" : "false");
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

static void check_quat(const char* message, Quaternion actual, Quaternion expected) {
    begin_check(message, Quaternion_EqualsApprox(actual, expected, EPS));
    Quaternion_Print(actual);
    printf(" (expected ");
    Quaternion_Print(expected);
    printf(")\n");
}

static void check_rotation(const char* message, Quaternion actual, Quaternion expected) {
    Quaternion a = Quaternion_Normalize(actual);
    Quaternion b = Quaternion_Normalize(expected);
    begin_check(message, fabsf(Quaternion_Dot(a, b)) >= 1.0f - EPS);
    Quaternion_Print(actual);
    printf(" (expected ");
    Quaternion_Print(expected);
    printf(", sign agnostic)\n");
}

static void check_mat4(const char* message, Matrix4 actual, Matrix4 expected) {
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
        Matrix4_Print(actual);
        printf("  expected:\n");
        Matrix4_Print(expected);
    }
}

static void check_roundtrip(const char* message, Quaternion q) {
    Quaternion back = Quaternion_FromMatrix4(Quaternion_ToMatrix4(q));
    check_rotation(message, back, q);
}

int main() {
    Quaternion id = Quaternion_Identity();
    Quaternion qz = Quaternion_FromAxisAngle(Vector3(0.0f, 0.0f, 1.0f), 1.5707963f);
    Matrix4 rotZMat4 = Matrix4_RotateZ(1.5707963f);
    Matrix4 qToMat = Quaternion_ToMatrix4(qz);
    Quaternion matToQ = Quaternion_FromMatrix4(rotZMat4);
    Vector3 pt = Vector3(1.0f, 0.0f, 0.0f);
    Quaternion invQz = Quaternion_Inverse(qz);
    Quaternion prodInv = Quaternion_Mul(qz, invQz);
    Quaternion slerpMid = Quaternion_Slerp(id, qz, 0.5f);

    section("Overview");

    debug_message_quat("Identity", id);
    debug_message_quat("FromAxisAngle(Z, pi/2)", qz);
    debug_message_mat4("ToMatrix4(qz)", qToMat);
    debug_message_bool("ToMatrix4(qz) approx RotateZ(pi/2)", Matrix4_EqualsApprox(qToMat, rotZMat4, 1e-4f));
    debug_message_quat("FromMatrix4(RotateZ)", matToQ);
    debug_message_vec3("RotateVector3((1, 0, 0), Z, pi/2)", Quaternion_RotateVector3(qz, pt));
    debug_message_bool("qz * Inverse(qz) approx Identity", Quaternion_EqualsApprox(prodInv, id, 1e-4f));
    debug_message_quat("Slerp(id, qz, 0.5)", slerpMid);

    Quaternion qx = Quaternion_FromAxisAngle(Vector3(1.0f, 0.0f, 0.0f), HALF_PI);
    Quaternion qy = Quaternion_FromAxisAngle(Vector3(0.0f, 1.0f, 0.0f), HALF_PI);
    Quaternion qz180 = Quaternion_FromAxisAngle(Vector3(0.0f, 0.0f, 1.0f), PI);
    Quaternion qz45 = Quaternion_FromAxisAngle(Vector3(0.0f, 0.0f, 1.0f), QUARTER_PI);
    Quaternion qa = Quaternion_FromAxisAngle(Vector3(1.0f, 2.0f, 3.0f), 0.7f);
    Quaternion qb = Quaternion_FromAxisAngle(Vector3(-1.0f, 0.5f, 2.0f), 1.9f);
    Quaternion q1234 = { 1.0f, 2.0f, 3.0f, 4.0f };
    Quaternion q4321 = { 4.0f, 3.0f, 2.0f, 1.0f };
    Quaternion qZero = { 0.0f, 0.0f, 0.0f, 0.0f };
    Vector3 vZero = Vector3(0.0f, 0.0f, 0.0f);
    Vector3 sample = Vector3(0.3f, -1.2f, 2.5f);

    section("Identity and FromAxisAngle");

    check_quat("Identity", id, (Quaternion){ 0.0f, 0.0f, 0.0f, 1.0f });
    check_float("Identity length", Quaternion_Len(id), 1.0f);
    check_quat("FromAxisAngle(Z, pi/2)", qz, (Quaternion){ 0.0f, 0.0f, 0.7071068f, 0.7071068f });
    check_quat("FromAxisAngle(X, pi/2)", qx, (Quaternion){ 0.7071068f, 0.0f, 0.0f, 0.7071068f });
    check_quat("FromAxisAngle(Y, pi/2)", qy, (Quaternion){ 0.0f, 0.7071068f, 0.0f, 0.7071068f });
    check_quat("FromAxisAngle angle 0", Quaternion_FromAxisAngle(Vector3(0.0f, 1.0f, 0.0f), 0.0f), id);
    check_quat("FromAxisAngle(Z, pi)", qz180, (Quaternion){ 0.0f, 0.0f, 1.0f, 0.0f });
    check_quat("FromAxisAngle normalizes the axis", Quaternion_FromAxisAngle(Vector3(0.0f, 0.0f, 5.0f), HALF_PI), qz);
    check_quat("FromAxisAngle negative angle", Quaternion_FromAxisAngle(Vector3(0.0f, 0.0f, 1.0f), -HALF_PI), (Quaternion){ 0.0f, 0.0f, -0.7071068f, 0.7071068f });
    check_float("FromAxisAngle result is unit", Quaternion_Len(qa), 1.0f);
    check_float("FromAxisAngle diagonal axis is unit", Quaternion_Len(qb), 1.0f);
    check_rotation("FromAxisAngle(2 pi) is identity", Quaternion_FromAxisAngle(Vector3(0.0f, 1.0f, 0.0f), 2.0f * PI), id);

    section("FromEuler");

    check_quat("FromEuler(0, 0, 0)", Quaternion_FromEuler(0.0f, 0.0f, 0.0f), id);
    check_quat("FromEuler pitch X", Quaternion_FromEuler(HALF_PI, 0.0f, 0.0f), qx);
    check_quat("FromEuler yaw Y", Quaternion_FromEuler(0.0f, HALF_PI, 0.0f), qy);
    check_quat("FromEuler roll Z", Quaternion_FromEuler(0.0f, 0.0f, HALF_PI), qz);
    check_float("FromEuler result is unit", Quaternion_Len(Quaternion_FromEuler(0.3f, 0.5f, 0.7f)), 1.0f);
    check_quat("FromEuler negative X", Quaternion_FromEuler(-HALF_PI, 0.0f, 0.0f), Quaternion_FromAxisAngle(Vector3(1.0f, 0.0f, 0.0f), -HALF_PI));
    check_vec3("FromEuler(pi/2, 0, pi/2) rotates Y into Z", Quaternion_RotateVector3(Quaternion_FromEuler(HALF_PI, 0.0f, HALF_PI), Vector3(0.0f, 1.0f, 0.0f)), Vector3(0.0f, 0.0f, 1.0f));
    check_vec3("FromEuler(0, pi/2, pi/2) rotates X into -Z", Quaternion_RotateVector3(Quaternion_FromEuler(0.0f, HALF_PI, HALF_PI), Vector3(1.0f, 0.0f, 0.0f)), Vector3(0.0f, 0.0f, -1.0f));
    check_rotation("FromEuler == qz * qy * qx", Quaternion_FromEuler(0.3f, 0.5f, 0.7f), Quaternion_Mul(Quaternion_FromAxisAngle(Vector3(0.0f, 0.0f, 1.0f), 0.7f), Quaternion_Mul(Quaternion_FromAxisAngle(Vector3(0.0f, 1.0f, 0.0f), 0.5f), Quaternion_FromAxisAngle(Vector3(1.0f, 0.0f, 0.0f), 0.3f))));

    section("ToMatrix4 and FromMatrix4");

    check_mat4("ToMatrix4(identity)", Quaternion_ToMatrix4(id), Matrix4_Identity());
    check_mat4("ToMatrix4(qz) == RotateZ(pi/2)", qToMat, rotZMat4);
    check_mat4("ToMatrix4(Z, pi) == RotateZ(pi)", Quaternion_ToMatrix4(qz180), Matrix4_RotateZ(PI));
    check_mat4("ToMatrix4(Z, pi/4) == RotateZ(pi/4)", Quaternion_ToMatrix4(qz45), Matrix4_RotateZ(QUARTER_PI));
    check_mat4("ToMatrix4(Z, -pi/2) == RotateZ(-pi/2)", Quaternion_ToMatrix4(Quaternion_FromAxisAngle(Vector3(0.0f, 0.0f, 1.0f), -HALF_PI)), Matrix4_RotateZ(-HALF_PI));
    check_mat4("ToMatrix4 normalizes input", Quaternion_ToMatrix4((Quaternion){ 0.0f, 0.0f, 2.0f, 2.0f }), rotZMat4);
    check_float("ToMatrix4 m[15]", qToMat.m[15], 1.0f);
    check_float("ToMatrix4 m[3]", qToMat.m[3], 0.0f);
    check_float("ToMatrix4 m[12]", qToMat.m[12], 0.0f);
    check_float("ToMatrix4 determinant", Matrix4_Determinant(Quaternion_ToMatrix4(qa)), 1.0f);

    Matrix4 generic = Quaternion_ToMatrix4(qa);
    check_vec3("ToMatrix4 column 0 length", Vector3(Vector3_Len(Vector3(generic.m[0], generic.m[1], generic.m[2])), 0.0f, 0.0f), Vector3(1.0f, 0.0f, 0.0f));
    check_vec3("ToMatrix4 applied to point equals RotateVector3", Matrix4_TransformPoint(generic, sample), Quaternion_RotateVector3(qa, sample));
    check_vec3("ToMatrix4 applied to second point equals RotateVector3", Matrix4_TransformPoint(Quaternion_ToMatrix4(qb), sample), Quaternion_RotateVector3(qb, sample));

    check_quat("FromMatrix4(identity)", Quaternion_FromMatrix4(Matrix4_Identity()), id);
    check_rotation("FromMatrix4(RotateZ(pi/2))", matToQ, qz);
    check_float("FromMatrix4 result is unit", Quaternion_Len(matToQ), 1.0f);
    check_rotation("FromMatrix4(RotateZ(pi/4))", Quaternion_FromMatrix4(Matrix4_RotateZ(QUARTER_PI)), qz45);
    check_roundtrip("Roundtrip identity", id);
    check_roundtrip("Roundtrip Z pi/2", qz);
    check_roundtrip("Roundtrip X pi (trace < 0, X branch)", Quaternion_FromAxisAngle(Vector3(1.0f, 0.0f, 0.0f), PI));
    check_roundtrip("Roundtrip Y pi (trace < 0, Y branch)", Quaternion_FromAxisAngle(Vector3(0.0f, 1.0f, 0.0f), PI));
    check_roundtrip("Roundtrip Z pi (trace < 0, Z branch)", qz180);
    check_roundtrip("Roundtrip 120 degrees around (1, 1, 1)", Quaternion_FromAxisAngle(Vector3(1.0f, 1.0f, 1.0f), 2.0943951f));
    check_roundtrip("Roundtrip generic A", qa);
    check_roundtrip("Roundtrip generic B", qb);
    check_roundtrip("Roundtrip near pi around diagonal axis", Quaternion_FromAxisAngle(Vector3(1.0f, -2.0f, 0.5f), 3.0f));

    bool sweepOk = true;
    for (int i = 0; i < 24; ++i) {
        Quaternion q = Quaternion_FromAxisAngle(Vector3(1.0f, 2.0f, 3.0f), (float)i * 0.5f);
        Quaternion back = Quaternion_FromMatrix4(Quaternion_ToMatrix4(q));
        if (fabsf(Quaternion_Dot(back, q)) < 1.0f - EPS) {
            sweepOk = false;
        }
    }
    check_bool("Roundtrip sweep of 24 angles", sweepOk, true);

    section("Add, Sub, Scale");

    check_quat("Add", Quaternion_Add(q1234, q4321), (Quaternion){ 5.0f, 5.0f, 5.0f, 5.0f });
    check_quat("Sub", Quaternion_Sub(q1234, q4321), (Quaternion){ -3.0f, -1.0f, 1.0f, 3.0f });
    check_quat("Scale 2", Quaternion_Scale(q1234, 2.0f), (Quaternion){ 2.0f, 4.0f, 6.0f, 8.0f });
    check_quat("Scale 0", Quaternion_Scale(q1234, 0.0f), qZero);
    check_quat("Scale -1", Quaternion_Scale(q1234, -1.0f), (Quaternion){ -1.0f, -2.0f, -3.0f, -4.0f });
    check_quat("Add zero", Quaternion_Add(q1234, qZero), q1234);
    check_quat("Sub itself", Quaternion_Sub(q1234, q1234), qZero);
    check_quat("Add commutative", Quaternion_Add(q4321, q1234), Quaternion_Add(q1234, q4321));

    section("Multiplication");

    check_quat("Identity * q", Quaternion_Mul(id, qa), qa);
    check_quat("q * Identity", Quaternion_Mul(qa, id), qa);
    check_rotation("qz * qz == Z pi", Quaternion_Mul(qz, qz), qz180);
    check_rotation("qz45 * qz45 == qz", Quaternion_Mul(qz45, qz45), qz);
    check_bool("qx * qy != qy * qx", Quaternion_EqualsApprox(Quaternion_Mul(qx, qy), Quaternion_Mul(qy, qx), EPS), false);
    check_rotation("(a * b) * c == a * (b * c)", Quaternion_Mul(Quaternion_Mul(qa, qb), qx), Quaternion_Mul(qa, Quaternion_Mul(qb, qx)));
    check_float("Product of unit quaternions is unit", Quaternion_Len(Quaternion_Mul(qa, qb)), 1.0f);
    check_vec3("Mul(a, b) applies b first", Quaternion_RotateVector3(Quaternion_Mul(qa, qb), sample), Quaternion_RotateVector3(qa, Quaternion_RotateVector3(qb, sample)));
    check_vec3("Mul(qz, qx) applies qx first", Quaternion_RotateVector3(Quaternion_Mul(qz, qx), Vector3(0.0f, 1.0f, 0.0f)), Vector3(0.0f, 0.0f, 1.0f));
    check_vec3("Mul(qx, qz) applies qz first", Quaternion_RotateVector3(Quaternion_Mul(qx, qz), Vector3(0.0f, 1.0f, 0.0f)), Vector3(-1.0f, 0.0f, 0.0f));
    check_quat("Mul(i, j) == k", Quaternion_Mul((Quaternion){ 1.0f, 0.0f, 0.0f, 0.0f }, (Quaternion){ 0.0f, 1.0f, 0.0f, 0.0f }), (Quaternion){ 0.0f, 0.0f, 1.0f, 0.0f });
    check_quat("Mul(j, i) == -k", Quaternion_Mul((Quaternion){ 0.0f, 1.0f, 0.0f, 0.0f }, (Quaternion){ 1.0f, 0.0f, 0.0f, 0.0f }), (Quaternion){ 0.0f, 0.0f, -1.0f, 0.0f });
    check_quat("Mul(i, i) == -1", Quaternion_Mul((Quaternion){ 1.0f, 0.0f, 0.0f, 0.0f }, (Quaternion){ 1.0f, 0.0f, 0.0f, 0.0f }), (Quaternion){ 0.0f, 0.0f, 0.0f, -1.0f });
    check_quat("Mul with zero", Quaternion_Mul(q1234, qZero), qZero);

    section("Dot, Len, Normalize");

    check_float("Dot(q1234, q4321)", Quaternion_Dot(q1234, q4321), 20.0f);
    check_float("Dot commutative", Quaternion_Dot(q4321, q1234), 20.0f);
    check_float("Dot with itself equals LenSquared", Quaternion_Dot(q1234, q1234), Quaternion_LenSquared(q1234));
    check_float("Dot identity identity", Quaternion_Dot(id, id), 1.0f);
    check_float("Dot orthogonal", Quaternion_Dot(qx, (Quaternion){ 0.0f, 1.0f, 0.0f, 0.0f }), 0.0f);
    check_float("LenSquared q1234", Quaternion_LenSquared(q1234), 30.0f);
    check_float("Len q1234", Quaternion_Len(q1234), 5.4772258f);
    check_float("Len zero", Quaternion_Len(qZero), 0.0f);
    check_float("Len identity", Quaternion_Len(id), 1.0f);
    check_float("Normalize q1234 is unit", Quaternion_Len(Quaternion_Normalize(q1234)), 1.0f);
    check_quat("Normalize q1234", Quaternion_Normalize(q1234), (Quaternion){ 0.1825742f, 0.3651484f, 0.5477226f, 0.7302967f });
    check_quat("Normalize zero returns identity", Quaternion_Normalize(qZero), id);
    check_quat("Normalize tiny returns identity", Quaternion_Normalize((Quaternion){ 1e-8f, 0.0f, 0.0f, 0.0f }), id);
    check_quat("Normalize already unit", Quaternion_Normalize(qz), qz);
    check_quat("Normalize scaled quaternion", Quaternion_Normalize((Quaternion){ 0.0f, 0.0f, 2.0f, 2.0f }), qz);
    check_quat("Normalize negative scale", Quaternion_Normalize((Quaternion){ 0.0f, 0.0f, -2.0f, -2.0f }), (Quaternion){ 0.0f, 0.0f, -0.7071068f, -0.7071068f });

    section("Conjugate and Inverse");

    check_quat("Conjugate", Quaternion_Conjugate(q1234), (Quaternion){ -1.0f, -2.0f, -3.0f, 4.0f });
    check_quat("Conjugate twice", Quaternion_Conjugate(Quaternion_Conjugate(q1234)), q1234);
    check_quat("Conjugate of identity", Quaternion_Conjugate(id), id);
    check_quat("Inverse of unit == Conjugate", Quaternion_Inverse(qz), Quaternion_Conjugate(qz));
    check_quat("Inverse of non unit", Quaternion_Inverse((Quaternion){ 0.0f, 0.0f, 0.0f, 2.0f }), (Quaternion){ 0.0f, 0.0f, 0.0f, 0.5f });
    check_quat("Inverse of zero returns identity", Quaternion_Inverse(qZero), id);
    check_quat("qz * Inverse(qz)", prodInv, id);
    check_quat("Inverse(qz) * qz", Quaternion_Mul(invQz, qz), id);
    check_quat("q * Inverse(q) non unit", Quaternion_Mul(q1234, Quaternion_Inverse(q1234)), id);
    check_quat("Inverse(q) * q non unit", Quaternion_Mul(Quaternion_Inverse(q1234), q1234), id);
    check_quat("Inverse twice", Quaternion_Inverse(Quaternion_Inverse(q1234)), q1234);
    check_quat("Inverse(a * b) == Inverse(b) * Inverse(a)", Quaternion_Inverse(Quaternion_Mul(qa, qb)), Quaternion_Mul(Quaternion_Inverse(qb), Quaternion_Inverse(qa)));
    check_quat("Inverse of identity", Quaternion_Inverse(id), id);

    section("RotateVector3");

    check_vec3("RotateVector3 qz (1, 0, 0)", Quaternion_RotateVector3(qz, pt), Vector3(0.0f, 1.0f, 0.0f));
    check_vec3("RotateVector3 qz (0, 1, 0)", Quaternion_RotateVector3(qz, Vector3(0.0f, 1.0f, 0.0f)), Vector3(-1.0f, 0.0f, 0.0f));
    check_vec3("RotateVector3 qz keeps Z axis", Quaternion_RotateVector3(qz, Vector3(0.0f, 0.0f, 1.0f)), Vector3(0.0f, 0.0f, 1.0f));
    check_vec3("RotateVector3 identity", Quaternion_RotateVector3(id, sample), sample);
    check_vec3("RotateVector3 qx (0, 1, 0)", Quaternion_RotateVector3(qx, Vector3(0.0f, 1.0f, 0.0f)), Vector3(0.0f, 0.0f, 1.0f));
    check_vec3("RotateVector3 qy (0, 0, 1)", Quaternion_RotateVector3(qy, Vector3(0.0f, 0.0f, 1.0f)), Vector3(1.0f, 0.0f, 0.0f));
    check_vec3("RotateVector3 qy (1, 0, 0)", Quaternion_RotateVector3(qy, pt), Vector3(0.0f, 0.0f, -1.0f));
    check_vec3("RotateVector3 qz180", Quaternion_RotateVector3(qz180, Vector3(1.0f, 2.0f, 3.0f)), Vector3(-1.0f, -2.0f, 3.0f));
    check_vec3("RotateVector3 non unit quaternion", Quaternion_RotateVector3((Quaternion){ 0.0f, 0.0f, 2.0f, 2.0f }, pt), Vector3(0.0f, 1.0f, 0.0f));
    check_vec3("RotateVector3 zero quaternion is identity", Quaternion_RotateVector3(qZero, sample), sample);
    check_vec3("RotateVector3 zero vector", Quaternion_RotateVector3(qa, vZero), vZero);
    check_float("RotateVector3 preserves length", Vector3_Len(Quaternion_RotateVector3(qa, sample)), Vector3_Len(sample));
    check_vec3("RotateVector3 by conjugate undoes rotation", Quaternion_RotateVector3(Quaternion_Conjugate(qa), Quaternion_RotateVector3(qa, sample)), sample);
    check_vec3("RotateVector3 by inverse undoes rotation", Quaternion_RotateVector3(Quaternion_Inverse(qb), Quaternion_RotateVector3(qb, sample)), sample);
    check_vec3("RotateVector3 axis is unchanged", Quaternion_RotateVector3(Quaternion_FromAxisAngle(Vector3(0.0f, 1.0f, 0.0f), 1.1f), Vector3(0.0f, 4.0f, 0.0f)), Vector3(0.0f, 4.0f, 0.0f));
    check_float("RotateVector3 preserves dot products", Vector3_Dot(Quaternion_RotateVector3(qa, sample), Quaternion_RotateVector3(qa, pt)), Vector3_Dot(sample, pt));

    section("Lerp");

    check_quat("Lerp t=0", Quaternion_Lerp(id, qz, 0.0f), id);
    check_quat("Lerp t=1", Quaternion_Lerp(id, qz, 1.0f), qz);
    check_rotation("Lerp t=0.5", Quaternion_Lerp(id, qz, 0.5f), qz45);
    check_float("Lerp result is unit", Quaternion_Len(Quaternion_Lerp(id, qz, 0.3f)), 1.0f);
    check_quat("Lerp same quaternion", Quaternion_Lerp(qa, qa, 0.4f), qa);
    check_float("Lerp unit at several t", Quaternion_Len(Quaternion_Lerp(qa, qb, 0.77f)), 1.0f);
    check_quat("Lerp normalizes non unit inputs", Quaternion_Lerp((Quaternion){ 0.0f, 0.0f, 0.0f, 2.0f }, (Quaternion){ 0.0f, 0.0f, 0.0f, 4.0f }, 0.5f), id);

    section("Slerp");

    check_quat("Slerp t=0", Quaternion_Slerp(id, qz, 0.0f), id);
    check_quat("Slerp t=1", Quaternion_Slerp(id, qz, 1.0f), qz);
    check_quat("Slerp(id, qz, 0.5)", slerpMid, qz45);
    check_float("Slerp(id, qz, 0.5) is unit", Quaternion_Len(slerpMid), 1.0f);
    check_quat("Slerp quarter", Quaternion_Slerp(id, qz, 0.25f), Quaternion_FromAxisAngle(Vector3(0.0f, 0.0f, 1.0f), HALF_PI * 0.25f));
    check_rotation("Slerp(qz, qz180, 0.5)", Quaternion_Slerp(qz, qz180, 0.5f), Quaternion_FromAxisAngle(Vector3(0.0f, 0.0f, 1.0f), HALF_PI * 1.5f));
    check_rotation("Slerp takes the shortest path", Quaternion_Slerp(id, Quaternion_Scale(qz, -1.0f), 0.5f), qz45);
    check_quat("Slerp same quaternion", Quaternion_Slerp(qa, qa, 0.5f), qa);
    check_rotation("Slerp nearly equal quaternions", Quaternion_Slerp(id, Quaternion_FromAxisAngle(Vector3(0.0f, 0.0f, 1.0f), 0.01f), 0.5f), Quaternion_FromAxisAngle(Vector3(0.0f, 0.0f, 1.0f), 0.005f));
    check_rotation("Slerp normalizes non unit inputs", Quaternion_Slerp((Quaternion){ 0.0f, 0.0f, 0.0f, 3.0f }, (Quaternion){ 0.0f, 0.0f, 2.0f, 2.0f }, 0.5f), qz45);
    check_rotation("Slerp along an arbitrary axis", Quaternion_Slerp(id, qa, 0.5f), Quaternion_FromAxisAngle(Vector3(1.0f, 2.0f, 3.0f), 0.35f));

    bool slerpUnit = true;
    bool slerpMonotonic = true;
    float previousAngle = -1.0f;
    for (int i = 0; i <= 20; ++i) {
        float t = (float)i / 20.0f;
        Quaternion q = Quaternion_Slerp(id, qb, t);
        if (fabsf(Quaternion_Len(q) - 1.0f) > EPS) {
            slerpUnit = false;
        }
        float angle = 2.0f * acosf(fminf(1.0f, fabsf(Quaternion_Dot(id, q))));
        if (angle < previousAngle - 1e-3f) {
            slerpMonotonic = false;
        }
        previousAngle = angle;
    }
    check_bool("Slerp keeps unit length over a sweep", slerpUnit, true);
    check_bool("Slerp angle grows monotonically", slerpMonotonic, true);

    section("EqualsApprox");

    check_bool("EqualsApprox same", Quaternion_EqualsApprox(qa, qa, 0.0f), true);
    check_bool("EqualsApprox different", Quaternion_EqualsApprox(id, qz, EPS), false);
    check_bool("EqualsApprox within epsilon", Quaternion_EqualsApprox(id, (Quaternion){ 0.00005f, 0.0f, 0.0f, 1.0f }, 1e-4f), true);
    check_bool("EqualsApprox outside epsilon", Quaternion_EqualsApprox(id, (Quaternion){ 0.001f, 0.0f, 0.0f, 1.0f }, 1e-4f), false);
    check_bool("EqualsApprox w differs", Quaternion_EqualsApprox(id, (Quaternion){ 0.0f, 0.0f, 0.0f, 0.5f }, EPS), false);
    check_bool("EqualsApprox q vs -q is false", Quaternion_EqualsApprox(qz, Quaternion_Scale(qz, -1.0f), EPS), false);
    check_bool("EqualsApprox symmetric", Quaternion_EqualsApprox(qz, id, EPS), Quaternion_EqualsApprox(id, qz, EPS));
    check_bool("EqualsApprox large epsilon", Quaternion_EqualsApprox(id, qz, 2.0f), true);

    printf("\n%d / %d checks passed\n", g_total - g_failed, g_total);

    return g_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}