#include "../src/core/Matrix4.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define BR printf("\n")
#define EPS 1e-4f
#define HALF_PI 1.5707963f
#define PI 3.1415927f

static int g_total = 0;
static int g_failed = 0;

void debug_message_mat(const char* message, Matrix4 m) {
    printf("%s :\n", message);
    Matrix4_Print(m);
    BR;
}

void debug_message_vec3(const char* message, Vector3 v) {
    printf("%s : ", message);
    Vector3_Print(v);
    BR;
}

void debug_message_float(const char* message, float v) {
    printf("%s : %f\n", message, v);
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

static void check_abs_float(const char* message, float actual, float expected) {
    begin_check(message, fabsf(fabsf(actual) - fabsf(expected)) <= EPS);
    printf("%f (expected magnitude %f)\n", actual + 0.0f, fabsf(expected));
}

static void check_vec3(const char* message, Vector3 actual, Vector3 expected) {
    begin_check(message, Vector3_EqualsApprox(actual, expected, EPS));
    Vector3_Print(actual);
    printf(" (expected ");
    Vector3_Print(expected);
    printf(")\n");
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

int main() {
    Matrix4 id = Matrix4_Identity();
    Matrix4 t = Matrix4_Translate(Vector3(2.0f, 3.0f, -1.0f));
    Matrix4 s = Matrix4_ScaleVec(Vector3(2.0f, 1.0f, 0.5f));
    Matrix4 r = Matrix4_RotateZ(1.5707963f);
    Matrix4 trs = Matrix4_Mul(t, Matrix4_Mul(r, s));
    Matrix4 invTrs = Matrix4_Inverse(trs);
    Matrix4 prodInv = Matrix4_Mul(trs, invTrs);
    Vector3 pt = Vector3(1.0f, 0.0f, 2.0f);
    Matrix4 proj = Matrix4_Perspective(1.0471976f, 16.0f / 9.0f, 0.1f, 100.0f);
    Matrix4 ortho = Matrix4_Ortho(-10.0f, 10.0f, -10.0f, 10.0f, 0.1f, 100.0f);
    Matrix4 view = Matrix4_LookAt(Vector3(0.0f, 0.0f, 5.0f), Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 1.0f, 0.0f));

    section("Overview");

    debug_message_mat("Identity", id);
    debug_message_mat("Translate", t);
    debug_message_mat("ScaleVec", s);
    debug_message_mat("RotateZ(pi/2)", r);
    debug_message_mat("TRS", trs);
    debug_message_float("Det(TRS)", Matrix4_Determinant(trs));
    debug_message_mat("Inverse(TRS)", invTrs);
    debug_message_bool("TRS * Inverse(TRS) approx Identity", Matrix4_EqualsApprox(prodInv, id, 1e-4f));
    debug_message_mat("Transpose(TRS)", Matrix4_Transpose(trs));
    debug_message_vec3("TransformPoint", Matrix4_TransformPoint(trs, pt));
    debug_message_vec3("TransformDirection", Matrix4_TransformDirection(trs, pt));
    debug_message_mat("Perspective", proj);
    debug_message_mat("Ortho", ortho);
    debug_message_mat("LookAt", view);

    Matrix4 zero = { .m = { 0.0f } };
    Matrix4 generic = { .m = {
        1.0f, 2.0f, 0.0f, 1.0f,
        0.0f, 1.0f, 3.0f, 0.0f,
        2.0f, 0.0f, 1.0f, 4.0f,
        1.0f, 1.0f, 0.0f, 2.0f
    } };
    Matrix4 other = { .m = {
        2.0f, 0.0f, 1.0f, 0.0f,
        1.0f, 3.0f, 0.0f, 1.0f,
        0.0f, 1.0f, 1.0f, 2.0f,
        1.0f, 0.0f, 2.0f, 1.0f
    } };
    Vector3 vZero = Vector3(0.0f, 0.0f, 0.0f);

    section("Identity");

    float idSum = 0.0f;
    for (int i = 0; i < 16; ++i) {
        idSum += id.m[i];
    }
    check_float("Identity sum of elements", idSum, 4.0f);
    check_float("Identity m[0]", id.m[0], 1.0f);
    check_float("Identity m[5]", id.m[5], 1.0f);
    check_float("Identity m[10]", id.m[10], 1.0f);
    check_float("Identity m[15]", id.m[15], 1.0f);
    check_float("Identity m[12]", id.m[12], 0.0f);
    check_float("Identity determinant", Matrix4_Determinant(id), 1.0f);
    check_mat4("Identity * Identity", Matrix4_Mul(id, id), id);
    check_mat4("Identity transpose", Matrix4_Transpose(id), id);
    check_mat4("Identity inverse", Matrix4_Inverse(id), id);
    check_vec3("Identity TransformPoint", Matrix4_TransformPoint(id, pt), pt);
    check_vec3("Identity TransformDirection", Matrix4_TransformDirection(id, pt), pt);

    section("Builders");

    check_float("Translate m[12]", t.m[12], 2.0f);
    check_float("Translate m[13]", t.m[13], 3.0f);
    check_float("Translate m[14]", t.m[14], -1.0f);
    check_float("Translate m[15]", t.m[15], 1.0f);
    check_float("Translate m[0]", t.m[0], 1.0f);
    check_float("Translate m[5]", t.m[5], 1.0f);
    check_float("Translate m[10]", t.m[10], 1.0f);
    check_float("Translate m[3]", t.m[3], 0.0f);
    check_float("Scale m[0]", s.m[0], 2.0f);
    check_float("Scale m[5]", s.m[5], 1.0f);
    check_float("Scale m[10]", s.m[10], 0.5f);
    check_float("Scale m[15]", s.m[15], 1.0f);
    check_float("Scale m[12]", s.m[12], 0.0f);
    check_float("RotateZ(pi/2) m[0]", r.m[0], 0.0f);
    check_float("RotateZ(pi/2) m[1]", r.m[1], 1.0f);
    check_float("RotateZ(pi/2) m[4]", r.m[4], -1.0f);
    check_float("RotateZ(pi/2) m[5]", r.m[5], 0.0f);
    check_float("RotateZ(pi/2) m[10]", r.m[10], 1.0f);
    check_float("RotateZ(pi/2) m[15]", r.m[15], 1.0f);
    check_mat4("RotateZ(0) is identity", Matrix4_RotateZ(0.0f), id);
    check_mat4("Translate(0, 0, 0) is identity", Matrix4_Translate(vZero), id);
    check_mat4("ScaleVec(1, 1, 1) is identity", Matrix4_ScaleVec(Vector3(1.0f, 1.0f, 1.0f)), id);
    check_float("RotateZ(pi) m[0]", Matrix4_RotateZ(PI).m[0], -1.0f);
    check_float("RotateZ(-pi/2) m[1]", Matrix4_RotateZ(-HALF_PI).m[1], -1.0f);

    section("Multiplication");

    check_mat4("Identity * A", Matrix4_Mul(id, generic), generic);
    check_mat4("A * Identity", Matrix4_Mul(generic, id), generic);
    check_mat4("Zero * A", Matrix4_Mul(zero, generic), zero);
    check_mat4("Translate * Translate", Matrix4_Mul(Matrix4_Translate(Vector3(1.0f, 2.0f, 3.0f)), Matrix4_Translate(Vector3(4.0f, 5.0f, 6.0f))), Matrix4_Translate(Vector3(5.0f, 7.0f, 9.0f)));
    check_mat4("Scale * Scale", Matrix4_Mul(Matrix4_ScaleVec(Vector3(2.0f, 3.0f, 4.0f)), Matrix4_ScaleVec(Vector3(1.0f, 2.0f, 0.5f))), Matrix4_ScaleVec(Vector3(2.0f, 6.0f, 2.0f)));
    check_mat4("RotateZ(a) * RotateZ(b) == RotateZ(a + b)", Matrix4_Mul(Matrix4_RotateZ(HALF_PI), Matrix4_RotateZ(HALF_PI)), Matrix4_RotateZ(PI));
    check_mat4("RotateZ(a) * RotateZ(-a) == Identity", Matrix4_Mul(Matrix4_RotateZ(0.7f), Matrix4_RotateZ(-0.7f)), id);
    check_bool("T * S != S * T", Matrix4_EqualsApprox(Matrix4_Mul(t, s), Matrix4_Mul(s, t), EPS), false);
    check_bool("A * B != B * A", Matrix4_EqualsApprox(Matrix4_Mul(generic, other), Matrix4_Mul(other, generic), EPS), false);
    check_mat4("(A * B) * T == A * (B * T)", Matrix4_Mul(Matrix4_Mul(generic, other), t), Matrix4_Mul(generic, Matrix4_Mul(other, t)));
    check_mat4("(AB)^T == B^T A^T", Matrix4_Transpose(Matrix4_Mul(generic, other)), Matrix4_Mul(Matrix4_Transpose(other), Matrix4_Transpose(generic)));
    check_float("Mul TRS translation x", trs.m[12], 2.0f);
    check_float("Mul TRS translation y", trs.m[13], 3.0f);
    check_float("Mul TRS translation z", trs.m[14], -1.0f);

    section("Transpose");

    check_mat4("Transpose twice", Matrix4_Transpose(Matrix4_Transpose(generic)), generic);
    check_float("Transpose(Translate) m[3]", Matrix4_Transpose(t).m[3], 2.0f);
    check_float("Transpose(Translate) m[7]", Matrix4_Transpose(t).m[7], 3.0f);
    check_float("Transpose(Translate) m[11]", Matrix4_Transpose(t).m[11], -1.0f);
    check_float("Transpose(Translate) m[12]", Matrix4_Transpose(t).m[12], 0.0f);
    check_float("Transpose(A) m[1] == A m[4]", Matrix4_Transpose(generic).m[1], generic.m[4]);
    check_float("Transpose(A) m[6] == A m[9]", Matrix4_Transpose(generic).m[6], generic.m[9]);
    check_float("Transpose(A) m[11] == A m[14]", Matrix4_Transpose(generic).m[11], generic.m[14]);
    check_mat4("Transpose(Rotate) == RotateZ(-a)", Matrix4_Transpose(r), Matrix4_RotateZ(-HALF_PI));
    check_mat4("Transpose of diagonal", Matrix4_Transpose(s), s);

    section("Determinant");

    check_float("Det(Translate)", Matrix4_Determinant(t), 1.0f);
    check_float("Det(RotateZ)", Matrix4_Determinant(r), 1.0f);
    check_float("Det(Scale)", Matrix4_Determinant(s), 1.0f);
    check_float("Det(ScaleVec(2, 3, 4))", Matrix4_Determinant(Matrix4_ScaleVec(Vector3(2.0f, 3.0f, 4.0f))), 24.0f);
    check_float("Det(TRS)", Matrix4_Determinant(trs), 1.0f);
    check_float("Det(Zero)", Matrix4_Determinant(zero), 0.0f);
    check_float("Det(Transpose(A)) == Det(A)", Matrix4_Determinant(Matrix4_Transpose(generic)), Matrix4_Determinant(generic));
    check_float("Det(mirror)", Matrix4_Determinant(Matrix4_ScaleVec(Vector3(-1.0f, 1.0f, 1.0f))), -1.0f);
    check_float("Det(AB) == Det(A) * Det(B)", Matrix4_Determinant(Matrix4_Mul(Matrix4_ScaleVec(Vector3(2.0f, 3.0f, 4.0f)), Matrix4_ScaleVec(Vector3(1.0f, 2.0f, 0.5f)))), 24.0f);
    check_float("Det(2 * Identity scale)", Matrix4_Determinant(Matrix4_ScaleVec(Vector3(2.0f, 2.0f, 2.0f))), 8.0f);

    float detGeneric = Matrix4_Determinant(generic);
    float detOther = Matrix4_Determinant(other);
    float detProduct = Matrix4_Determinant(Matrix4_Mul(generic, other));
    begin_check("Det(A * B) == Det(A) * Det(B) (generic)", fabsf(detProduct - detGeneric * detOther) <= fmaxf(1.0f, fabsf(detProduct)) * 1e-3f);
    printf("%f (expected %f)\n", detProduct, detGeneric * detOther);

    Matrix4 singular = Matrix4_Identity();
    singular.m[15] = 0.0f;
    check_float("Det(singular)", Matrix4_Determinant(singular), 0.0f);

    section("Inverse");

    check_mat4("TRS * Inverse(TRS)", prodInv, id);
    check_mat4("Inverse(TRS) * TRS", Matrix4_Mul(invTrs, trs), id);
    check_mat4("Inverse(Translate)", Matrix4_Inverse(t), Matrix4_Translate(Vector3(-2.0f, -3.0f, 1.0f)));
    check_mat4("Inverse(Scale)", Matrix4_Inverse(Matrix4_ScaleVec(Vector3(2.0f, 4.0f, 8.0f))), Matrix4_ScaleVec(Vector3(0.5f, 0.25f, 0.125f)));
    check_mat4("Inverse(RotateZ)", Matrix4_Inverse(r), Matrix4_RotateZ(-HALF_PI));
    check_mat4("Inverse twice", Matrix4_Inverse(Matrix4_Inverse(trs)), trs);
    check_mat4("A * Inverse(A)", Matrix4_Mul(generic, Matrix4_Inverse(generic)), id);
    check_mat4("Inverse(A) * A", Matrix4_Mul(Matrix4_Inverse(generic), generic), id);
    check_mat4("Inverse(B) * B", Matrix4_Mul(Matrix4_Inverse(other), other), id);
    check_mat4("Inverse(AB) == Inverse(B) Inverse(A)", Matrix4_Inverse(Matrix4_Mul(generic, other)), Matrix4_Mul(Matrix4_Inverse(other), Matrix4_Inverse(generic)));
    check_float("Det(Inverse(TRS)) == 1 / Det(TRS)", Matrix4_Determinant(invTrs), 1.0f);

    Matrix4 singularInverse = Matrix4_Inverse(zero);
    float singularSum = 0.0f;
    for (int i = 0; i < 16; ++i) {
        singularSum += isfinite(singularInverse.m[i]) ? 0.0f : 1.0f;
    }
    check_float("Inverse(Zero) has no NaN or inf", singularSum, 0.0f);
    debug_message_mat("Inverse(Zero)", singularInverse);

    section("TransformPoint and TransformDirection");

    check_vec3("TransformPoint TRS", Matrix4_TransformPoint(trs, pt), Vector3(2.0f, 5.0f, 0.0f));
    check_vec3("TransformDirection TRS", Matrix4_TransformDirection(trs, pt), Vector3(0.0f, 2.0f, 1.0f));
    check_vec3("TransformPoint translate", Matrix4_TransformPoint(t, pt), Vector3(3.0f, 3.0f, 1.0f));
    check_vec3("TransformDirection ignores translate", Matrix4_TransformDirection(t, pt), pt);
    check_vec3("TransformPoint scale", Matrix4_TransformPoint(s, pt), Vector3(2.0f, 0.0f, 1.0f));
    check_vec3("TransformDirection scale", Matrix4_TransformDirection(s, pt), Vector3(2.0f, 0.0f, 1.0f));
    check_vec3("TransformPoint rotate", Matrix4_TransformPoint(r, Vector3(1.0f, 0.0f, 0.0f)), Vector3(0.0f, 1.0f, 0.0f));
    check_vec3("TransformPoint rotate keeps Z", Matrix4_TransformPoint(r, Vector3(0.0f, 0.0f, 5.0f)), Vector3(0.0f, 0.0f, 5.0f));
    check_vec3("TransformDirection rotate", Matrix4_TransformDirection(r, Vector3(0.0f, 1.0f, 0.0f)), Vector3(-1.0f, 0.0f, 0.0f));
    check_vec3("TransformPoint origin with translate", Matrix4_TransformPoint(t, vZero), Vector3(2.0f, 3.0f, -1.0f));
    check_vec3("TransformDirection zero", Matrix4_TransformDirection(trs, vZero), vZero);
    check_vec3("Point roundtrip through inverse", Matrix4_TransformPoint(invTrs, Matrix4_TransformPoint(trs, pt)), pt);
    check_vec3("Direction roundtrip through inverse", Matrix4_TransformDirection(invTrs, Matrix4_TransformDirection(trs, pt)), pt);
    check_float("Direction rotation keeps length", Vector3_Len(Matrix4_TransformDirection(r, pt)), Vector3_Len(pt));

    Matrix4 composed = Matrix4_Mul(Matrix4_Translate(Vector3(1.0f, 1.0f, 1.0f)), Matrix4_ScaleVec(Vector3(3.0f, 3.0f, 3.0f)));
    check_vec3("Translate * Scale applies scale first", Matrix4_TransformPoint(composed, Vector3(1.0f, 1.0f, 1.0f)), Vector3(4.0f, 4.0f, 4.0f));
    Matrix4 composedReverse = Matrix4_Mul(Matrix4_ScaleVec(Vector3(3.0f, 3.0f, 3.0f)), Matrix4_Translate(Vector3(1.0f, 1.0f, 1.0f)));
    check_vec3("Scale * Translate applies translate first", Matrix4_TransformPoint(composedReverse, Vector3(1.0f, 1.0f, 1.0f)), Vector3(6.0f, 6.0f, 6.0f));

    section("Perspective");

    check_float("Perspective m[5] == 1 / tan(fov / 2)", proj.m[5], 1.7320508f);
    check_float("Perspective m[0] == m[5] / aspect", proj.m[0], 0.9742785f);
    check_float("Perspective m[15]", proj.m[15], 0.0f);
    check_abs_float("Perspective m[11] has magnitude 1", proj.m[11], 1.0f);
    check_float("Perspective m[1]", proj.m[1], 0.0f);
    check_float("Perspective m[4]", proj.m[4], 0.0f);
    check_float("Perspective m[12]", proj.m[12], 0.0f);
    check_float("Perspective m[13]", proj.m[13], 0.0f);

    Matrix4 projSquare = Matrix4_Perspective(HALF_PI, 1.0f, 0.1f, 100.0f);
    check_float("Perspective 90 degrees m[0]", projSquare.m[0], 1.0f);
    check_float("Perspective 90 degrees m[5]", projSquare.m[5], 1.0f);

    Matrix4 projWide = Matrix4_Perspective(HALF_PI, 2.0f, 0.1f, 100.0f);
    check_float("Perspective aspect 2 m[0]", projWide.m[0], 0.5f);
    check_float("Perspective aspect 2 m[5]", projWide.m[5], 1.0f);

    Matrix4 projFarther = Matrix4_Perspective(1.0471976f, 16.0f / 9.0f, 0.5f, 1000.0f);
    check_float("Perspective near/far do not change m[0]", projFarther.m[0], proj.m[0]);
    check_float("Perspective near/far do not change m[5]", projFarther.m[5], proj.m[5]);

    section("Ortho");

    check_float("Ortho m[0] == 2 / (r - l)", ortho.m[0], 0.1f);
    check_float("Ortho m[5] == 2 / (t - b)", ortho.m[5], 0.1f);
    check_float("Ortho m[12] centered", ortho.m[12], 0.0f);
    check_float("Ortho m[13] centered", ortho.m[13], 0.0f);
    check_float("Ortho m[15]", ortho.m[15], 1.0f);
    check_float("Ortho m[1]", ortho.m[1], 0.0f);
    check_float("Ortho m[3]", ortho.m[3], 0.0f);

    Matrix4 orthoOffset = Matrix4_Ortho(0.0f, 20.0f, 0.0f, 10.0f, 0.1f, 100.0f);
    check_float("Ortho offset m[0]", orthoOffset.m[0], 0.1f);
    check_float("Ortho offset m[5]", orthoOffset.m[5], 0.2f);
    check_float("Ortho offset m[12]", orthoOffset.m[12], -1.0f);
    check_float("Ortho offset m[13]", orthoOffset.m[13], -1.0f);
    check_float("Ortho maps left edge to -1", Matrix4_TransformPoint(orthoOffset, Vector3(0.0f, 0.0f, -1.0f)).x, -1.0f);
    check_float("Ortho maps bottom edge to -1", Matrix4_TransformPoint(orthoOffset, Vector3(0.0f, 0.0f, -1.0f)).y, -1.0f);
    check_float("Ortho maps right edge to +1", Matrix4_TransformPoint(orthoOffset, Vector3(20.0f, 10.0f, -1.0f)).x, 1.0f);
    check_float("Ortho maps top edge to +1", Matrix4_TransformPoint(orthoOffset, Vector3(20.0f, 10.0f, -1.0f)).y, 1.0f);

    section("LookAt");

    check_vec3("LookAt maps eye to origin", Matrix4_TransformPoint(view, Vector3(0.0f, 0.0f, 5.0f)), vZero);
    Vector3 viewTarget = Matrix4_TransformPoint(view, vZero);
    check_float("LookAt target x", viewTarget.x, 0.0f);
    check_float("LookAt target y", viewTarget.y, 0.0f);
    check_abs_float("LookAt target distance along view axis", viewTarget.z, 5.0f);
    check_abs_float("LookAt determinant magnitude", Matrix4_Determinant(view), 1.0f);
    check_float("LookAt m[3]", view.m[3], 0.0f);
    check_float("LookAt m[7]", view.m[7], 0.0f);
    check_float("LookAt m[11]", view.m[11], 0.0f);
    check_float("LookAt m[15]", view.m[15], 1.0f);
    check_float("LookAt preserves distances", Vector3_Distance(Matrix4_TransformPoint(view, Vector3(1.0f, 2.0f, 3.0f)), Matrix4_TransformPoint(view, Vector3(-2.0f, 0.5f, 1.0f))), Vector3_Distance(Vector3(1.0f, 2.0f, 3.0f), Vector3(-2.0f, 0.5f, 1.0f)));
    check_float("LookAt keeps Y up", Matrix4_TransformDirection(view, Vector3(0.0f, 1.0f, 0.0f)).y, 1.0f);

    Matrix4 viewOffset = Matrix4_LookAt(Vector3(3.0f, 4.0f, 5.0f), Vector3(3.0f, 4.0f, -5.0f), Vector3(0.0f, 1.0f, 0.0f));
    check_vec3("LookAt offset eye maps to origin", Matrix4_TransformPoint(viewOffset, Vector3(3.0f, 4.0f, 5.0f)), vZero);
    check_abs_float("LookAt offset target distance", Matrix4_TransformPoint(viewOffset, Vector3(3.0f, 4.0f, -5.0f)).z, 10.0f);
    check_abs_float("LookAt offset determinant magnitude", Matrix4_Determinant(viewOffset), 1.0f);

    Matrix4 viewSide = Matrix4_LookAt(Vector3(5.0f, 0.0f, 0.0f), vZero, Vector3(0.0f, 1.0f, 0.0f));
    check_vec3("LookAt side eye maps to origin", Matrix4_TransformPoint(viewSide, Vector3(5.0f, 0.0f, 0.0f)), vZero);
    check_abs_float("LookAt side target distance", Matrix4_TransformPoint(viewSide, vZero).z, 5.0f);

    section("EqualsApprox");

    check_bool("EqualsApprox same", Matrix4_EqualsApprox(generic, generic, 0.0f), true);
    check_bool("EqualsApprox identity vs zero", Matrix4_EqualsApprox(id, zero, EPS), false);
    Matrix4 nearId = Matrix4_Identity();
    nearId.m[5] = 1.00005f;
    check_bool("EqualsApprox within epsilon", Matrix4_EqualsApprox(id, nearId, 1e-4f), true);
    check_bool("EqualsApprox outside epsilon", Matrix4_EqualsApprox(id, nearId, 1e-6f), false);
    Matrix4 lastOff = Matrix4_Identity();
    lastOff.m[15] = 2.0f;
    check_bool("EqualsApprox last element differs", Matrix4_EqualsApprox(id, lastOff, EPS), false);
    check_bool("EqualsApprox large epsilon", Matrix4_EqualsApprox(id, zero, 2.0f), true);
    check_bool("EqualsApprox symmetric", Matrix4_EqualsApprox(nearId, id, 1e-4f), true);

    printf("\n%d / %d checks passed\n", g_total - g_failed, g_total);

    return g_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}