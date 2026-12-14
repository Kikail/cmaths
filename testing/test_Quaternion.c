#include "../src/core/Quaternion.h"
#include <stdio.h>
#include <stdlib.h>

#define BR printf("\n")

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

    debug_message_quat("Identity", id);
    debug_message_quat("FromAxisAngle(Z, pi/2)", qz);
    debug_message_mat4("ToMatrix4(qz)", qToMat);
    debug_message_bool("ToMatrix4(qz) approx RotateZ(pi/2)", Matrix4_EqualsApprox(qToMat, rotZMat4, 1e-4f));
    debug_message_quat("FromMatrix4(RotateZ)", matToQ);
    debug_message_vec3("RotateVector3((1, 0, 0), Z, pi/2)", Quaternion_RotateVector3(qz, pt));
    debug_message_bool("qz * Inverse(qz) approx Identity", Quaternion_EqualsApprox(prodInv, id, 1e-4f));
    debug_message_quat("Slerp(id, qz, 0.5)", slerpMid);

    return EXIT_SUCCESS;
}