// Day 2: compile this twice and compare.
//   gcc warn.c -o warn                       (no warnings at all)
//   gcc -Wall -Wextra -O2 warn.c -o warn     (two warnings: find and fix both bugs)
#include <stdio.h>

int main(void) {
    int total = 0;
    int n = 3;
    for (int i = 0; i < 5; i++) {
        if (i < n) total += i;
    }
    printf("%d\n", total);
    return 0;
}
