// Week 1 project: a table of every integer type, its size and its range.
// The ranges are computed from the number of bits only, then checked
// against the values in <limits.h> and <stdint.h>.
//   gcc -std=c17 -Wall -Wextra types_table.c -o types_table; if ($?) { ./types_table }
#include <inttypes.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>

// 1. Largest unsigned value with `bits` bits (1..64).   umax(8) = 255
//    Careful: 1ULL << 64 is undefined behavior. Hint: ~0ULL >> (64 - bits)
uint64_t umax(int bits) {
    return ~0ULL >> (64 - bits);
}

// 2. Largest signed value with `bits` bits (two's complement).   smax(8) = 127
int64_t smax(int bits) {
    return (int64_t)(umax(bits) >> 1);
}

// 3. Smallest signed value with `bits` bits.   smin(8) = -128
int64_t smin(int bits) {
    return -smax(bits) - 1;
}

struct type_info {
    const char *name;
    size_t bytes;
    int is_signed;
};

void check(const char *name, int ok) {
    printf("[%s] %s\n", ok ? "PASS" : "FAIL", name);
}

int main(void) {
    check("umax", umax(8) == UINT8_MAX && umax(16) == UINT16_MAX
                  && umax(32) == UINT32_MAX && umax(64) == UINT64_MAX);
    check("smax", smax(8) == INT8_MAX && smax(8 * (int)sizeof(int)) == INT_MAX
                  && smax(64) == INT64_MAX);
    check("smin", smin(8) == INT8_MIN && smin(16) == INT16_MIN
                  && smin(8 * (int)sizeof(long long)) == LLONG_MIN);

    struct type_info types[] = {
        {"signed char", sizeof(signed char), 1},
        {"unsigned char", sizeof(unsigned char), 0},
        {"short", sizeof(short), 1},
        {"unsigned short", sizeof(unsigned short), 0},
        {"int", sizeof(int), 1},
        {"unsigned int", sizeof(unsigned int), 0},
        {"long", sizeof(long), 1},
        {"long long", sizeof(long long), 1},
        {"unsigned long long", sizeof(unsigned long long), 0},
        {"int8_t", sizeof(int8_t), 1},
        {"uint16_t", sizeof(uint16_t), 0},
        {"int32_t", sizeof(int32_t), 1},
        {"uint64_t", sizeof(uint64_t), 0},
    };
    int count = (int)(sizeof(types) / sizeof(types[0]));

    printf("\n%-20s %5s %21s %21s\n", "type", "bytes", "min", "max");
    for (int i = 0; i < count; i++) {
        int bits = 8 * (int)types[i].bytes;
        if (types[i].is_signed) {
            printf("%-20s %5zu %21" PRId64 " %21" PRId64 "\n",
                   types[i].name, types[i].bytes, smin(bits), smax(bits));
        } else {
            printf("%-20s %5zu %21" PRIu64 " %21" PRIu64 "\n",
                   types[i].name, types[i].bytes, (uint64_t)0, umax(bits));
        }
    }
    return 0;
}
