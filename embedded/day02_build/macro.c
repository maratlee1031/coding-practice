// Day 2: why macro parameters need parentheses.
//   gcc macro.c -o macro; ./macro
// Predict the two numbers before running. Then look at: gcc -E macro.c | Select-Object -Last 8
#include <stdio.h>

#define BAD_SQUARE(x) x * x
#define SQUARE(x) ((x) * (x))

int main(void) {
    printf("%d %d\n", BAD_SQUARE(1 + 2), SQUARE(1 + 2));
    return 0;
}
