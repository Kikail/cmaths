#include "../src/core/Matrix4.h"
#include <stdio.h>
#include <stdlib.h>

#define BR printf("\n")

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

    return EXIT_SUCCESS;
}