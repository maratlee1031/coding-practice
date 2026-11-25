// Day 4: how big is each type, and what range can it hold?
//   gcc -std=c17 -Wall -Wextra sizes.c -o sizes; if ($?) { ./sizes }
#include <inttypes.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>

int main(void) {
    printf("char      %zu\n", sizeof(char));
    printf("short     %zu\n", sizeof(short));
    printf("int       %zu\n", sizeof(int));
    printf("long      %zu\n", sizeof(long));
    printf("long long %zu\n", sizeof(long long));
    printf("void *    %zu\n", sizeof(void *));

    printf("INT_MAX    %d\n", INT_MAX);
    printf("UINT8_MAX  %d\n", UINT8_MAX);
    printf("INT8_MIN   %d\n", INT8_MIN);
    printf("UINT32_MAX %" PRIu32 "\n", UINT32_MAX);

    // TODO: print sizeof(uint8_t), sizeof(int16_t), sizeof(int32_t), sizeof(int64_t)
    printf("uint8_t   %zu\n", sizeof(uint8_t));
    printf("int16_t   %zu\n", sizeof(int16_t));
    printf("int32_t   %zu\n", sizeof(int32_t));
    printf("int64_t   %zu\n", sizeof(int64_t));

    return 0;
}
