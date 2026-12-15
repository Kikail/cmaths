#ifndef CMATHS_MATH_UTILS_H
#define CMATHS_MATH_UTILS_H

#include <stdbool.h>

#define CMATHS_PI       3.14159265358979323846f
#define CMATHS_TWO_PI   6.28318530717958647692f
#define CMATHS_HALF_PI  1.57079632679489661923f
#define CMATHS_DEG2RAD  0.01745329251994329577f
#define CMATHS_RAD2DEG  57.29577951308232087680f

float Math_DegToRad(float deg);
float Math_RadToDeg(float rad);
float Math_Clamp(float value, float minVal, float maxVal);
float Math_Clamp01(float value);
float Math_Lerp(float a, float b, float t);
float Math_LerpUnclamped(float a, float b, float t);
float Math_InverseLerp(float a, float b, float value);
float Math_SmoothStep(float edge0, float edge1, float x);
float Math_SmootherStep(float edge0, float edge1, float x);
float Math_MoveToward(float current, float target, float maxDelta);
float Math_WrapAngleRad(float angleRad);
float Math_LerpAngleRad(float a, float b, float t);
bool Math_EqualsApprox(float a, float b, float epsilon);
float Math_EaseInOutQuad(float t);
float Math_EaseOutCubic(float t);
float Math_MoveTowards(float current, float target, float maxDelta);
float Math_PingPong(float t, float length);
float Math_WrapAngle(float angleRad);

#endif