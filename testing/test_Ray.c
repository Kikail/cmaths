//
// Created by killian on 12/14/26.
//
#include <stdio.h>
#include <stdlib.h>
#include "geo/Ray.h"

#define BR printf("\n")

int main() {
    // Ray Create
    Ray ray = Ray_Create(Vector3(0), Vector3(1.0), 1);
    Ray_Print(ray);

    BR;

    // From points
    Vector3 a = Vector3(1, 2, 3);
    Vector3 b = Vector3(1,0,3);
    Ray ray2 = Ray_FromPoints(a,b);
    Ray_Print(ray2);

    return EXIT_SUCCESS;
}