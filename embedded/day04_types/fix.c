// Day 4 main exercise: every function below has one integer bug. Fix all 6.
//   gcc -std=c17 -Wall -Wextra fix.c -o fix; if ($?) { ./fix }
// Goal: 6 PASS and no warnings.
#include <stdint.h>
#include <stdio.h>

// 1. Convert a 12-bit ADC reading (0..4095) to millivolts (0..3300).
int adc_to_mv(int raw) {
    return raw * 3300 / 4095;
}

// 2. Return 1 if a < b, also when a is negative.
int is_less(int a, unsigned int b) {
    if(a < 0) return 1;
    return (a < (int)b);
}

// 3. Add two bytes, but stop at 255 instead of wrapping (saturating add).
uint8_t add_saturate(uint8_t a, uint8_t b) {
    int sum = a + b;
    if (sum > 255) return 255;
    return (uint8_t)sum;
}

// 4. Return 1 if at least `timeout` ticks passed since `start`.
//    Must also work when the 32-bit tick counter wraps around to 0.
int timed_out(uint32_t now, uint32_t start, uint32_t timeout) {
    return (now - start) >= timeout;
}

// 5. Average of n bytes (n >= 1).
int average(const uint8_t data[], int n) {
    int total = 0;
    for (int i = 0; i < n; i++) total += data[i];
    return total / n;
}

// 6. Return 1 if b is the bitwise inverse of a (used in simple checksums).
int is_inverse(uint8_t a, uint8_t b) {
    return (uint8_t)~a == b;
}

void check(const char *name, int ok) {
    printf("[%s] %s\n", ok ? "PASS" : "FAIL", name);
}

int main(void) {
    uint8_t data[] = {200, 100, 250, 50};
    check("1 adc_to_mv", adc_to_mv(2000) == 1611 && adc_to_mv(4095) == 3300);
    check("2 is_less", is_less(-1, 1) == 1 && is_less(3, 2) == 0 && is_less(0, 1) == 1);
    check("3 add_saturate", add_saturate(200, 100) == 255 && add_saturate(1, 2) == 3);
    check("4 timed_out", timed_out(0xFFFFFFF5u, 0xFFFFFFF0u, 20) == 0
                         && timed_out(0x10u, 0xFFFFFFF0u, 20) == 1
                         && timed_out(120, 100, 20) == 1);
    check("5 average", average(data, 4) == 150);
    check("6 is_inverse", is_inverse(0x0F, 0xF0) == 1 && is_inverse(0x0F, 0xF1) == 0);
    return 0;
}
