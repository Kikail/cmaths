#include "../src/core/Matrix3.h"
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

void debug_message_mat3(const char* message, Matrix3 m) {
    printf("%s :\n", message);
    Matrix3_Print(m);
    BR;
}

void debug_message_vec2(const char* message, Vector2 v) {
    printf("%s : ", message);
    Vector2_Print(v);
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

static void check_vec2(const char* message, Vector2 actual, Vector2 expected) {
    begin_check(message, Vector2_EqualsApprox(actual, expected, EPS));
    Vector2_Print(actual);
    printf(" (expected ");
    Vector2_Print(expected);
    printf(")\n");
}

static void check_mat3(const char* message, Matrix3 actual, Matrix3 expected) {
    bool ok = true;
    for (int i = 0; i < 9; ++i) {
        if (fabsf(actual.m[i] - expected.m[i]) > EPS) {
            ok = false;
        }
    }
    begin_check(message, ok);
    BR;
    if (!ok) {
        printf("  actual:\n");
        Matrix3_Print(actual);
        printf("  expected:\n");
        Matrix3_Print(expected);
    }
}

int main() {
    Matrix3 id = Matrix3_Identity();
    Matrix3 t = Matrix3_Translate(Vector2(2.0f, 3.0f));
    Matrix3 s = Matrix3_ScaleVec(Vector2(2.0f, 0.5f));
    Matrix3 r = Matrix3_Rotate(1.5707963f);
    Matrix3 trs = Matrix3_Mul(t, Matrix3_Mul(r, s));
    Matrix3 invTrs = Matrix3_Inverse(trs);
    Matrix3 prodInv = Matrix3_Mul(trs, invTrs);
    Vector2 pt = Vector2(1.0f, 2.0f);

    section("Overview");

    debug_message_mat3("Identity", id);
    debug_message_mat3("Translate", t);
    debug_message_mat3("ScaleVec", s);
    debug_message_mat3("Rotate(pi/2)", r);
    debug_message_mat3("TRS", trs);
    debug_message_float("Det(TRS)", Matrix3_Determinant(trs));
    debug_message_mat3("Inverse(TRS)", invTrs);
    debug_message_bool("TRS * Inverse(TRS) approx Identity", Matrix3_EqualsApprox(prodInv, id, 1e-4f));
    debug_message_mat3("Transpose(TRS)", Matrix3_Transpose(trs));
    debug_message_vec2("TransformPoint", Matrix3_TransformPoint(trs, pt));
    debug_message_vec2("TransformDirection", Matrix3_TransformDirection(trs, pt));

    Matrix3 a = { .m = { 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f, 9.0f } };
    Matrix3 d = { .m = { 1.0f, 0.0f, 2.0f, 3.0f, 1.0f, 0.0f, 0.0f, 4.0f, 1.0f } };
    Matrix3 diag = { .m = { 2.0f, 0.0f, 0.0f, 0.0f, 3.0f, 0.0f, 0.0f, 0.0f, 4.0f } };
    Matrix3 zero = Matrix3_Zero();

    section("Identity and Zero");

    check_float("Identity m[0]", id.m[0], 1.0f);
    check_float("Identity m[1]", id.m[1], 0.0f);
    check_float("Identity m[4]", id.m[4], 1.0f);
    check_float("Identity m[8]", id.m[8], 1.0f);
    check_float("Identity determinant", Matrix3_Determinant(id), 1.0f);
    check_mat3("Identity * Identity", Matrix3_Mul(id, id), id);
    check_mat3("Identity transpose", Matrix3_Transpose(id), id);
    check_mat3("Identity inverse", Matrix3_Inverse(id), id);

    float zeroSum = 0.0f;
    for (int i = 0; i < 9; ++i) {
        zeroSum += fabsf(zero.m[i]);
    }
    check_float("Zero matrix is all zeros", zeroSum, 0.0f);
    check_float("Zero determinant", Matrix3_Determinant(zero), 0.0f);
    check_mat3("Zero + Identity", Matrix3_Add(zero, id), id);
    check_mat3("Zero * A", Matrix3_Mul(zero, a), zero);

    section("Builders");

    check_float("Translate m[6]", t.m[6], 2.0f);
    check_float("Translate m[7]", t.m[7], 3.0f);
    check_float("Translate m[8]", t.m[8], 1.0f);
    check_float("Translate m[0]", t.m[0], 1.0f);
    check_float("Translate m[4]", t.m[4], 1.0f);
    check_float("Scale m[0]", s.m[0], 2.0f);
    check_float("Scale m[4]", s.m[4], 0.5f);
    check_float("Scale m[8]", s.m[8], 1.0f);
    check_float("Scale m[6]", s.m[6], 0.0f);
    check_float("Rotate(pi/2) m[0]", r.m[0], 0.0f);
    check_float("Rotate(pi/2) m[1]", r.m[1], 1.0f);
    check_float("Rotate(pi/2) m[3]", r.m[3], -1.0f);
    check_float("Rotate(pi/2) m[4]", r.m[4], 0.0f);
    check_float("Rotate(pi/2) m[8]", r.m[8], 1.0f);
    check_mat3("Rotate(0) is identity", Matrix3_Rotate(0.0f), id);
    check_mat3("Translate(0, 0) is identity", Matrix3_Translate(Vector2(0.0f, 0.0f)), id);
    check_mat3("ScaleVec(1, 1) is identity", Matrix3_ScaleVec(Vector2(1.0f, 1.0f)), id);
    check_float("Rotate(pi) m[0]", Matrix3_Rotate(PI).m[0], -1.0f);
    check_float("Rotate(-pi/2) m[1]", Matrix3_Rotate(-HALF_PI).m[1], -1.0f);

    section("Add, Sub, Scale");

    Matrix3 sum = Matrix3_Add(a, a);
    Matrix3 doubled = Matrix3_Scale(a, 2.0f);
    check_mat3("A + A == 2 * A", sum, doubled);
    check_float("Add m[4]", sum.m[4], 10.0f);
    check_mat3("A - A == 0", Matrix3_Sub(a, a), zero);
    check_mat3("A + 0 == A", Matrix3_Add(a, zero), a);
    check_mat3("(A + A) - A == A", Matrix3_Sub(sum, a), a);
    check_float("Sub m[8]", Matrix3_Sub(a, id).m[8], 8.0f);
    check_float("Sub m[1]", Matrix3_Sub(a, id).m[1], 2.0f);
    check_mat3("Scale by 1", Matrix3_Scale(a, 1.0f), a);
    check_mat3("Scale by 0", Matrix3_Scale(a, 0.0f), zero);
    check_float("Scale by -1 m[2]", Matrix3_Scale(a, -1.0f).m[2], -3.0f);
    check_float("Scale by 0.5 m[8]", Matrix3_Scale(a, 0.5f).m[8], 4.5f);

    section("Multiplication");

    check_mat3("Identity * A", Matrix3_Mul(id, a), a);
    check_mat3("A * Identity", Matrix3_Mul(a, id), a);
    check_mat3("Translate * Translate", Matrix3_Mul(Matrix3_Translate(Vector2(1.0f, 2.0f)), Matrix3_Translate(Vector2(3.0f, 4.0f))), Matrix3_Translate(Vector2(4.0f, 6.0f)));
    check_mat3("Scale * Scale", Matrix3_Mul(Matrix3_ScaleVec(Vector2(2.0f, 3.0f)), Matrix3_ScaleVec(Vector2(4.0f, 5.0f))), Matrix3_ScaleVec(Vector2(8.0f, 15.0f)));
    check_mat3("Rotate(a) * Rotate(b) == Rotate(a + b)", Matrix3_Mul(Matrix3_Rotate(HALF_PI), Matrix3_Rotate(HALF_PI)), Matrix3_Rotate(PI));
    check_mat3("Rotate(a) * Rotate(-a) == Identity", Matrix3_Mul(Matrix3_Rotate(0.7f), Matrix3_Rotate(-0.7f)), id);
    check_bool("T * S != S * T", Matrix3_EqualsApprox(Matrix3_Mul(t, s), Matrix3_Mul(s, t), EPS), false);
    check_mat3("(D * diag) * T == D * (diag * T)", Matrix3_Mul(Matrix3_Mul(d, diag), t), Matrix3_Mul(d, Matrix3_Mul(diag, t)));
    check_mat3("(AB)^T == B^T A^T", Matrix3_Transpose(Matrix3_Mul(d, diag)), Matrix3_Mul(Matrix3_Transpose(diag), Matrix3_Transpose(d)));

    Matrix3 mulExpected = { .m = { 2.0f, 0.0f, 4.0f, 9.0f, 3.0f, 0.0f, 0.0f, 16.0f, 4.0f } };
    check_mat3("D * diag explicit", Matrix3_Mul(d, diag), mulExpected);

    check_float("Det(A * B) == Det(A) * Det(B)", Matrix3_Determinant(Matrix3_Mul(d, Matrix3_ScaleVec(Vector2(0.5f, 2.0f)))), 25.0f);

    section("Transpose");

    Matrix3 aT = { .m = { 1.0f, 4.0f, 7.0f, 2.0f, 5.0f, 8.0f, 3.0f, 6.0f, 9.0f } };
    check_mat3("Transpose(A)", Matrix3_Transpose(a), aT);
    check_mat3("Transpose twice", Matrix3_Transpose(Matrix3_Transpose(a)), a);
    check_float("Transpose(Translate) m[2]", Matrix3_Transpose(t).m[2], 2.0f);
    check_float("Transpose(Translate) m[5]", Matrix3_Transpose(t).m[5], 3.0f);
    check_float("Transpose(Translate) m[6]", Matrix3_Transpose(t).m[6], 0.0f);
    check_mat3("Transpose(Rotate) == Rotate inverse", Matrix3_Transpose(r), Matrix3_Rotate(-HALF_PI));
    check_mat3("Transpose of symmetric diag", Matrix3_Transpose(diag), diag);

    section("Determinant");

    check_float("Det(A) singular", Matrix3_Determinant(a), 0.0f);
    check_float("Det(D)", Matrix3_Determinant(d), 25.0f);
    check_float("Det(diag)", Matrix3_Determinant(diag), 24.0f);
    check_float("Det(Translate)", Matrix3_Determinant(t), 1.0f);
    check_float("Det(Rotate)", Matrix3_Determinant(r), 1.0f);
    check_float("Det(Scale)", Matrix3_Determinant(s), 1.0f);
    check_float("Det(ScaleVec(2, 3))", Matrix3_Determinant(Matrix3_ScaleVec(Vector2(2.0f, 3.0f))), 6.0f);
    check_float("Det(TRS)", Matrix3_Determinant(trs), 1.0f);
    check_float("Det(Transpose(D))", Matrix3_Determinant(Matrix3_Transpose(d)), 25.0f);
    check_float("Det(2 * Identity)", Matrix3_Determinant(Matrix3_Scale(id, 2.0f)), 8.0f);
    check_float("Det(mirror)", Matrix3_Determinant(Matrix3_ScaleVec(Vector2(-1.0f, 1.0f))), -1.0f);

    section("Inverse");

    check_mat3("TRS * Inverse(TRS)", prodInv, id);
    check_mat3("Inverse(TRS) * TRS", Matrix3_Mul(invTrs, trs), id);
    check_mat3("D * Inverse(D)", Matrix3_Mul(d, Matrix3_Inverse(d)), id);
    check_mat3("Inverse(D) * D", Matrix3_Mul(Matrix3_Inverse(d), d), id);
    check_mat3("Inverse twice", Matrix3_Inverse(Matrix3_Inverse(d)), d);
    check_mat3("Inverse(Translate)", Matrix3_Inverse(t), Matrix3_Translate(Vector2(-2.0f, -3.0f)));
    check_mat3("Inverse(Rotate)", Matrix3_Inverse(r), Matrix3_Rotate(-HALF_PI));
    check_mat3("Inverse(Scale)", Matrix3_Inverse(s), Matrix3_ScaleVec(Vector2(0.5f, 2.0f)));
    Matrix3 diagInvExpected = { .m = { 0.5f, 0.0f, 0.0f, 0.0f, 0.3333333f, 0.0f, 0.0f, 0.0f, 0.25f } };
    check_mat3("Inverse(diag)", Matrix3_Inverse(diag), diagInvExpected);
    check_mat3("Inverse of singular returns identity", Matrix3_Inverse(a), id);
    check_mat3("Inverse of zero returns identity", Matrix3_Inverse(zero), id);
    check_mat3("Inverse(AB) == Inverse(B) Inverse(A)", Matrix3_Inverse(Matrix3_Mul(d, trs)), Matrix3_Mul(invTrs, Matrix3_Inverse(d)));

    section("TransformPoint and TransformDirection");

    check_vec2("TransformPoint TRS", Matrix3_TransformPoint(trs, pt), Vector2(1.0f, 5.0f));
    check_vec2("TransformDirection TRS", Matrix3_TransformDirection(trs, pt), Vector2(-1.0f, 2.0f));
    check_vec2("TransformPoint identity", Matrix3_TransformPoint(id, pt), pt);
    check_vec2("TransformDirection identity", Matrix3_TransformDirection(id, pt), pt);
    check_vec2("TransformPoint translate", Matrix3_TransformPoint(t, pt), Vector2(3.0f, 5.0f));
    check_vec2("TransformDirection ignores translate", Matrix3_TransformDirection(t, pt), pt);
    check_vec2("TransformPoint scale", Matrix3_TransformPoint(s, pt), Vector2(2.0f, 1.0f));
    check_vec2("TransformDirection scale", Matrix3_TransformDirection(s, pt), Vector2(2.0f, 1.0f));
    check_vec2("TransformPoint rotate", Matrix3_TransformPoint(r, Vector2(1.0f, 0.0f)), Vector2(0.0f, 1.0f));
    check_vec2("TransformDirection rotate", Matrix3_TransformDirection(r, Vector2(0.0f, 1.0f)), Vector2(-1.0f, 0.0f));
    check_vec2("TransformPoint origin with translate", Matrix3_TransformPoint(t, Vector2(0.0f, 0.0f)), Vector2(2.0f, 3.0f));
    check_vec2("TransformDirection zero", Matrix3_TransformDirection(trs, Vector2(0.0f, 0.0f)), Vector2(0.0f, 0.0f));
    check_vec2("Point roundtrip through inverse", Matrix3_TransformPoint(invTrs, Matrix3_TransformPoint(trs, pt)), pt);
    check_vec2("Direction roundtrip through inverse", Matrix3_TransformDirection(invTrs, Matrix3_TransformDirection(trs, pt)), pt);

    Matrix3 homogeneous = Matrix3_Identity();
    homogeneous.m[8] = 2.0f;
    check_vec2("TransformPoint divides by w", Matrix3_TransformPoint(homogeneous, Vector2(2.0f, 4.0f)), Vector2(1.0f, 2.0f));

    Matrix3 composed = Matrix3_Mul(Matrix3_Translate(Vector2(1.0f, 1.0f)), Matrix3_ScaleVec(Vector2(3.0f, 3.0f)));
    check_vec2("Translate * Scale applies scale first", Matrix3_TransformPoint(composed, Vector2(1.0f, 1.0f)), Vector2(4.0f, 4.0f));
    Matrix3 composedReverse = Matrix3_Mul(Matrix3_ScaleVec(Vector2(3.0f, 3.0f)), Matrix3_Translate(Vector2(1.0f, 1.0f)));
    check_vec2("Scale * Translate applies translate first", Matrix3_TransformPoint(composedReverse, Vector2(1.0f, 1.0f)), Vector2(6.0f, 6.0f));

    section("EqualsApprox");

    check_bool("EqualsApprox same", Matrix3_EqualsApprox(a, a, 0.0f), true);
    check_bool("EqualsApprox identity vs zero", Matrix3_EqualsApprox(id, zero, EPS), false);
    Matrix3 nearId = Matrix3_Identity();
    nearId.m[4] = 1.00005f;
    check_bool("EqualsApprox within epsilon", Matrix3_EqualsApprox(id, nearId, 1e-4f), true);
    check_bool("EqualsApprox outside epsilon", Matrix3_EqualsApprox(id, nearId, 1e-6f), false);
    Matrix3 lastOff = Matrix3_Identity();
    lastOff.m[8] = 2.0f;
    check_bool("EqualsApprox last element differs", Matrix3_EqualsApprox(id, lastOff, EPS), false);
    check_bool("EqualsApprox large epsilon", Matrix3_EqualsApprox(id, zero, 2.0f), true);
    check_bool("EqualsApprox symmetric", Matrix3_EqualsApprox(nearId, id, 1e-4f), true);

    printf("\n%d / %d checks passed\n", g_total - g_failed, g_total);

    return g_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}