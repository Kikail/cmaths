#include "../src/core/Matrix3.h"
#include <stdio.h>
#include <stdlib.h>

#define BR printf("\n")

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

int main() {
    Matrix3 id = Matrix3_Identity();
    Matrix3 t = Matrix3_Translate(Vector2(2.0f, 3.0f));
    Matrix3 s = Matrix3_ScaleVec(Vector2(2.0f, 0.5f));
    Matrix3 r = Matrix3_Rotate(1.5707963f);
    Matrix3 trs = Matrix3_Mul(t, Matrix3_Mul(r, s));
    Matrix3 invTrs = Matrix3_Inverse(trs);
    Matrix3 prodInv = Matrix3_Mul(trs, invTrs);
    Vector2 pt = Vector2(1.0f, 2.0f);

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

    return EXIT_SUCCESS;
}