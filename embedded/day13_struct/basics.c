// Day 13: struct padding, packed, union, enum. Predict first, then run.
//   gcc -std=c17 -Wall -Wextra basics.c -o basics; if ($?) { ./basics }
// Write your answer after every "My prediction:" BEFORE you run it.
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

// A. Same three members, different order.             My prediction: sizeof = 12 and 8
struct a_bad {
    char c;       // 1 byte
    int i;        // 4 bytes
    char d;       // 1 byte
};
struct a_good {
    int i;
    char c;
    char d;
};

// B. Where does each member start?                     My prediction: offsets = 0, 4, 8
//    (uses struct a_bad from A)

// C. A double needs 8-byte alignment.                  My prediction: sizeof = 16
struct with_double {
    char c;
    double x;
};

// D. packed: no padding at all.                        My prediction: sizeof = 7, offset of i = 1
struct __attribute__((packed)) a_packed {
    char c;
    int i;
    char d;
};

// E. A union: all members share the same bytes.        My prediction: sizeof = 4  , bytes = 78 56 34 12
union word {
    uint32_t u;
    uint8_t b[4];
};

// F. enum values count up from 0 unless you set one.   My prediction: values = 0, 5, 6, 7
enum color { RED, GREEN = 5, BLUE, WHITE };

int main(void) {
    printf("A sizeof(struct a_bad) = %zu, sizeof(struct a_good) = %zu\n",
           sizeof(struct a_bad), sizeof(struct a_good));

    printf("B offsets in a_bad: c=%zu i=%zu d=%zu\n", offsetof(struct a_bad, c),
           offsetof(struct a_bad, i), offsetof(struct a_bad, d));

    printf("C sizeof(struct with_double) = %zu, offset of x = %zu\n",
           sizeof(struct with_double), offsetof(struct with_double, x));

    printf("D sizeof(struct a_packed) = %zu, offset of i = %zu\n", sizeof(struct a_packed),
           offsetof(struct a_packed, i));

    union word w;
    w.u = 0x12345678;
    printf("E sizeof(union word) = %zu, bytes in memory: %02X %02X %02X %02X\n", sizeof(union word),
           w.b[0], w.b[1], w.b[2], w.b[3]);

    printf("F RED=%d GREEN=%d BLUE=%d WHITE=%d, sizeof(enum color) = %zu\n", RED, GREEN, BLUE,
           WHITE, sizeof(enum color));
    return 0;
}
