#ifndef IMATH
#define IMATH

#include <algorithm>
using namespace std;

float lerp(float a, float b, float t) {
    return a * (1.0f - t) + b * t;
}

float lerpClamped(float a, float b, float t) {
    t = min(max(t, 0.0f), 1.0f);
    return a * (1.0f - t) + b * t;
}

int clamp(const int a, const int b, const int v) {
    return max(a, min(b, v));
}

#endif
