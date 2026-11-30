// Day 9: pointers to pointers, 2D arrays, const, function pointers.
// Predict first, then run:
//   gcc -std=c17 -Wall -Wextra basics.c -o basics; if ($?) { ./basics }
#include <stdio.h>
#include <stdlib.h>

int twice(int v) { return 2 * v; }
int square(int v) { return v * v; }
int negate(int v) { return -v; }

// Moves the CALLER's pointer one element forward.
void move_next(int **pp) {
    (*pp)++;
}

// qsort calls this to compare two elements. Negative: x first. Positive: y first.
int cmp_int(const void *x, const void *y) {
    int a = *(const int *)x;
    int b = *(const int *)y;
    return (a > b) - (a < b);
}

int main(void) {
    // A. A pointer to a pointer.                          My prediction:
    int x = 5;
    int *p = &x;
    int **pp = &p;
    printf("A **pp=%d  *pp==p: %d  sizeof(pp)=%zu\n", **pp, *pp == p, sizeof(pp));
    **pp = 9;
    printf("A x=%d\n", x);

    // B. A function that moves the caller's pointer.     My prediction:
    int a[4] = {10, 20, 30, 40};
    int *cur = a;
    move_next(&cur);
    move_next(&cur);
    printf("B *cur=%d\n", *cur);

    // C. A 2D array is an array of rows.                 My prediction:
    int m[3][4] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12},
    };
    printf("C sizeof(m)=%zu sizeof(m[0])=%zu\n", sizeof(m), sizeof(m[0]));
    printf("C m[1][2]=%d  *(*(m + 1) + 2)=%d\n", m[1][2], *(*(m + 1) + 2));
    int (*row)[4] = m;           // pointer to a row of 4 ints
    printf("C bytes between row and row + 1 = %d, (*(row + 2))[0]=%d\n",
           (int)((char *)(row + 1) - (char *)row), (*(row + 2))[0]);

    // D. Where const goes.                               My prediction:
    int y = 1;
    const int *pc = &x;          // cannot change *pc, can move pc
    pc = &y;
    int *const cp = &x;          // cannot move cp, can change *cp
    *cp = 3;
    printf("D *pc=%d x=%d\n", *pc, x);
    // Try each line alone, read the gcc error, then comment it out again:
    // *pc = 100;
    // cp = &y;

    // E. A function pointer.                             My prediction:
    int (*f)(int) = twice;
    printf("E f(5)=%d", f(5));
    f = square;
    printf("  f(5)=%d\n", f(5));

    // F. qsort takes a function pointer.                 My prediction:1 2 3 4 5
    int s[5] = {5, 1, 4, 2, 3};
    qsort(s, 5, sizeof(int), cmp_int);
    printf("F %d %d %d %d %d\n", s[0], s[1], s[2], s[3], s[4]);

    // G. An array of function pointers.                  My prediction:
    int (*ops[3])(int) = {twice, square, negate};
    printf("G");
    for (int i = 0; i < 3; i++) printf(" %d", ops[i](4));
    printf("\n");

    // TODO: write the same table with a typedef:
    //   typedef int (*unary_fn)(int);
    //   unary_fn ops2[3] = {...};
    // and print ops2[2](7)  (expected -7)
    typedef int (*unary_fn)(int);
    unary_fn ops2[3] = {twice, square, negate};
    printf("G2 %d\n", ops2[2](7));
    return 0;
}
