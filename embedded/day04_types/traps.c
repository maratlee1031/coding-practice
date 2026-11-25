// Day 4: predict first, then run.
//   gcc -std=c17 -Wall -Wextra traps.c -o traps; if ($?) { ./traps }
// Two warnings are expected (traps B and E): they point at real traps.
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

int main(void) {
    // A. Integer promotion.          My prediction:A 300 300 - 256
    uint8_t a = 200;
    uint8_t b = 100;
    int sum = a + b;
    uint8_t narrow = a + b;
    printf("A %d %d\n", sum, narrow);

    // B. Signed vs unsigned.         My prediction:1u -> unsigned, -1 -> big number 
    printf("B %d\n", -1 < 1u);

    // C. Same bits, other type.      My prediction: -128
    printf("C %d\n", (int8_t)0x80);

    // D. Unsigned wraps around.      My prediction: 0x00000000 - 1 -> 0xFFFFFFFF
    uint32_t z = 0;
    z--;
    printf("D %" PRIu32 "\n", z);

    // E. ~ also promotes to int.     My prediction: 0 1
    uint8_t m = 0x0F;
    printf("E %d %d\n", ~m == 0xF0, (uint8_t)~m == 0xF0);

    // F. Integer division.           My prediction:  0 1611
    int raw = 2000;
    printf("F %d %d\n", raw / 4095 * 3300, raw * 3300 / 4095);

    // G. Timer wrap: only 5 ticks passed, timeout is 20.   My prediction: 1 0
    uint32_t start = 0xFFFFFFF0u;
    uint32_t now = 0xFFFFFFF5u;
    printf("G %d %d\n", now >= start + 20u, now - start >= 20u);
    return 0;
}
