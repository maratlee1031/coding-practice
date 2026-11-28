// Day 6 main exercise: write every function with pointers only.
// Rule: no [] inside the 5 functions. Use *p, p + k, p++ instead.
//   gcc -std=c17 -Wall -Wextra pointers.c -o pointers; if ($?) { ./pointers }
// Goal: 5 PASS and no warnings.
#include <stddef.h>
#include <stdio.h>

// 1. Swap the two ints that a and b point to.
void swap_int(int *a, int *b) {
    // TODO
    int temp = *a;
    *a = *b;
    *b = temp;
}

// 2. Reverse a[0..n-1] in place. Use two pointers: left = a, right = a + n - 1.
void reverse(int *a, int n) {
    // TODO: while (left < right) { swap_int(left, right); ... }
    int *left = a;
    int *right = a + n - 1;
    while (left < right) {
        swap_int(left, right);
        left++;
        right--;
    }
}

// 3. Return the sum of n ints. Walk with a pointer from a to a + n.
int sum(const int *a, int n) {
    int total = 0;
    // TODO
    for(const int *p = a; p < a + n; p++) {
        total += *p;
    }
    return total;
}

// 4. Return a POINTER to the largest element, or NULL when n == 0.
int *find_max(int *a, int n) {
    // TODO
    if (n != 0){
        int *max = a;
        for(int *p = a + 1; p < a + n; p++) {
            if (*p > *max) {
                max = p;
            }
        }
        return max;
    }
    return NULL;
}

// 5. Write the smallest value to *out_min and the largest to *out_max.
//    Return 0 when n == 0 (nothing written), otherwise 1.
int min_max(const int *a, int n, int *out_min, int *out_max) {
    // TODO
    if(n != 0) {
        const int *min = a;
        const int *max = a;
        for(const int *p = a + 1; p < a + n; p++) {
            if (*p < *min) {
                min = p;
            }
            if (*p > *max) {
                max = p;
            }
        }
        *out_min = *min;
        *out_max = *max;
        return 1;
    }
    return 0;
}

// ---------------- tests: do not change ----------------
int same(const int *a, const int *b, int n) {
    for (int i = 0; i < n; i++)
        if (a[i] != b[i]) return 0;
    return 1;
}

void check(const char *name, int ok) {
    printf("[%s] %s\n", ok ? "PASS" : "FAIL", name);
}

int main(void) {
    int x = 3, y = 9;
    swap_int(&x, &y);
    check("1 swap_int", x == 9 && y == 3);

    int r1[] = {1, 2, 3, 4, 5}, e1[] = {5, 4, 3, 2, 1};
    int r2[] = {7, 8}, e2[] = {8, 7};
    int r3[] = {6}, e3[] = {6};
    reverse(r1, 5);
    reverse(r2, 2);
    reverse(r3, 1);
    reverse(r3, 0);
    check("2 reverse", same(r1, e1, 5) && same(r2, e2, 2) && same(r3, e3, 1));

    int s[] = {4, -2, 10, 3};
    check("3 sum", sum(s, 4) == 15 && sum(s, 0) == 0 && sum(s + 2, 2) == 13);

    int m[] = {4, 9, 2, 9, 1};
    int *big = find_max(m, 5);
    int ok4 = big == &m[1] && find_max(m, 0) == NULL;
    if (big != NULL) *big = 0;            // change the array through the pointer
    check("4 find_max", ok4 && m[1] == 0);

    int lo = -1, hi = -1;
    int got = min_max(s, 4, &lo, &hi);
    int lo2 = 123, hi2 = 456;
    int got0 = min_max(s, 0, &lo2, &hi2);
    check("5 min_max", got == 1 && lo == -2 && hi == 10 && got0 == 0 && lo2 == 123 && hi2 == 456);
    return 0;
}
