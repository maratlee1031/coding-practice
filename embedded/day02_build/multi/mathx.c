// Definitions: the actual function bodies.
#include "mathx.h"

int add(int a, int b) {
    return a + b;
}

int clamp(int x, int lo, int hi) {
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}
