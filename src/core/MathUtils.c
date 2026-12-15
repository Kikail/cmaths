#include "MathUtils.h"
#include <math.h>

float Math_DegToRad(float deg) {
    return deg * CMATHS_DEG2RAD;
}

float Math_RadToDeg(float rad) {
    return rad * CMATHS_RAD2DEG;
}

float Math_Clamp(float value, float minVal, float maxVal) {
    if (value < minVal) {
        return minVal;
    }
    if (value > maxVal) {
        return maxVal;
    }
    return value;
}

float Math_Clamp01(float value) {
    return Math_Clamp(value, 0.0f, 1.0f);
}

float Math_Lerp(float a, float b, float t) {
    return Math_LerpUnclamped(a, b, Math_Clamp01(t));
}

float Math_LerpUnclamped(float a, float b, float t) {
    return a + (b - a) * t;
}

float Math_InverseLerp(float a, float b, float value) {
    float delta = b - a;
    if (fabsf(delta) <= 1e-12f) {
        return 0.0f;
    }
    return Math_Clamp01((value - a) / delta);
}

float Math_SmoothStep(float edge0, float edge1, float x) {
    float delta = edge1 - edge0;
    if (fabsf(delta) <= 1e-12f) {
        return (x >= edge1) ? 1.0f : 0.0f;
    }
    float t = Math_Clamp01((x - edge0) / delta);
    return t * t * (3.0f - 2.0f * t);
}

float Math_SmootherStep(float edge0, float edge1, float x) {
    float delta = edge1 - edge0;
    if (fabsf(delta) <= 1e-12f) {
        return (x >= edge1) ? 1.0f : 0.0f;
    }
    float t = Math_Clamp01((x - edge0) / delta);
    return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}

float Math_MoveToward(float current, float target, float maxDelta) {
    float diff = target - current;
    if (fabsf(diff) <= maxDelta || maxDelta < 0.0f) {
        return target;
    }
    return current + ((diff > 0.0f) ? maxDelta : -maxDelta);
}

float Math_WrapAngleRad(float angleRad) {
    float wrapped = fmodf(angleRad + CMATHS_PI, CMATHS_TWO_PI);
    if (wrapped < 0.0f) {
        wrapped += CMATHS_TWO_PI;
    }
    return wrapped - CMATHS_PI;
}

float Math_LerpAngleRad(float a, float b, float t) {
    float diff = Math_WrapAngleRad(b - a);
    return a + diff * Math_Clamp01(t);
}

bool Math_EqualsApprox(float a, float b, float epsilon) {
    return fabsf(a - b) <= epsilon;
}
float Math_EaseInOutQuad(float t) {
    if (t <= 0.0f) {
        return 0.0f;
    }
    if (t >= 1.0f) {
        return 1.0f;
    }
    if (t < 0.5f) {
        return 2.0f * t * t;
    }
    float u = -2.0f * t + 2.0f;
    return 1.0f - (u * u) * 0.5f;
}

float Math_EaseOutCubic(float t) {
    if (t <= 0.0f) {
        return 0.0f;
    }
    if (t >= 1.0f) {
        return 1.0f;
    }
    float u = 1.0f - t;
    return 1.0f - u * u * u;
}

float Math_MoveTowards(float current, float target, float maxDelta) {
    float delta = target - current;
    float absDelta = fabsf(delta);

    if (absDelta <= maxDelta || maxDelta < 0.0f) {
        return target;
    }

    return current + (delta > 0.0f ? maxDelta : -maxDelta);
}

float Math_PingPong(float t, float length) {
    if (length <= 1e-8f) {
        return 0.0f;
    }
    float twoLen = 2.0f * length;
    float mod = fmodf(t, twoLen);
    if (mod < 0.0f) {
        mod += twoLen;
    }
    return length - fabsf(mod - length);
}

float Math_WrapAngle(float angleRad) {
    float wrapped = fmodf(angleRad + CMATHS_PI, CMATHS_TWO_PI);
    if (wrapped < 0.0f) {
        wrapped += CMATHS_TWO_PI;
    }
    return wrapped - CMATHS_PI;
}