// Day 9 main exercise: callbacks, pointer to pointer, 2D arrays, a command table.
//   gcc -std=c17 -Wall -Wextra funcptr.c -o funcptr; if ($?) { ./funcptr }
// Goal: 6 PASS and no warnings.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 1. Replace every a[i] with op(a[i]).
void apply(int *a, int n, int (*op)(int)) {
    for (int i = 0; i < n; i++) {
        a[i] = op(a[i]);
    }
}

// 2. Return how many a[i] make pred(a[i]) return non-zero.
int count_if(const int *a, int n, int (*pred)(int)) {
    // TODO
    int count = 0;
    for (const int *p = a; p < a + n; p++)
        if (pred(*p)) count++;
    return count;
}

// 3. Compare function for qsort that sorts from LARGEST to smallest.
//    Do not return b - a: it can overflow. Use comparisons.
int cmp_desc(const void *x, const void *y) {
    // TODO: read the two ints like cmp_int in basics.c
    int a = *(const int *)x;
    int b = *(const int *)y;
    return (a < b) - (a > b);
}

// 4. A reader that moves the caller's cursor.
//    If *cursor == end, return 0 and do nothing.
//    Otherwise write the value at *cursor to *out, move *cursor one step, return 1.
int next_value(const int **cursor, const int *end, int *out) {
    // TODO
    if (*cursor == end) return 0;
    *out = **cursor;
    (*cursor)++;
    return 1;
}

// 5. m has `rows` rows and COLS columns. Write the sum of column c to out[c].
#define COLS 3
void col_sums(const int (*m)[COLS], int rows, int *out) {
    // TODO: two loops, m[r][c]
    for (int c = 0; c < COLS; c++) {
        out[c] = 0;
        for (int r = 0; r < rows; r++) {
            out[c] += m[r][c];
        }
    }
}

// 6. A command table, like a firmware shell: "name arg" -> handler(arg).
int cmd_double(int v) { return 2 * v; }
int cmd_square(int v) { return v * v; }
int cmd_negate(int v) { return -v; }

typedef int (*handler_fn)(int);

struct command {
    const char *name;
    handler_fn handler;
};

// TODO: fill the table: "double" -> cmd_double, "square" -> cmd_square, "negate" -> cmd_negate
static const struct command commands[] = {
    {"double", cmd_double},
    {"square", cmd_square},
    {"negate", cmd_negate},
};
#define NUM_COMMANDS (sizeof(commands) / sizeof(commands[0]))

// Find name in the table. Found: write handler(arg) to *result and return 1.
// Not found: return 0 and do not touch *result.
int run_command(const char *name, int arg, int *result) {
    // TODO: loop over commands, compare with strcmp(...) == 0
    for (size_t i = 0; i < NUM_COMMANDS; i++) {
        if (strcmp(commands[i].name, name) == 0) {
            *result = commands[i].handler(arg);
            return 1;
        }
    }
    return 0;
}

// ---------------- tests: do not change ----------------
int is_even(int v) { return v % 2 == 0; }
int is_positive(int v) { return v > 0; }
int add_one(int v) { return v + 1; }

int same(const int *a, const int *b, int n) {
    for (int i = 0; i < n; i++)
        if (a[i] != b[i]) return 0;
    return 1;
}

void check(const char *name, int ok) {
    printf("[%s] %s\n", ok ? "PASS" : "FAIL", name);
}

int main(void) {
    int a1[] = {1, -2, 3, 4}, e1[] = {2, -1, 4, 5}, e1b[] = {4, 1, 16, 25};
    apply(a1, 4, add_one);
    int ok1 = same(a1, e1, 4);
    apply(a1, 4, cmd_square);
    check("1 apply", ok1 && same(a1, e1b, 4));

    int a2[] = {4, -1, 0, 7, -6, 2};
    check("2 count_if", count_if(a2, 6, is_even) == 4 && count_if(a2, 6, is_positive) == 3 &&
                        count_if(a2, 0, is_even) == 0);

    int a3[] = {3, -2147483647 - 1, 9, 2147483647, 0, 9}, e3[] = {2147483647, 9, 9, 3, 0, -2147483647 - 1};
    qsort(a3, 6, sizeof(int), cmp_desc);
    check("3 cmp_desc", same(a3, e3, 6));

    const int data[] = {7, 8, 9};
    const int *cur = data;
    int v = -1, total = 0, reads = 0;
    while (next_value(&cur, data + 3, &v)) {
        total += v;
        reads++;
    }
    int keep = 55;
    int got0 = next_value(&cur, data + 3, &keep);
    check("4 next_value", reads == 3 && total == 24 && cur == data + 3 && got0 == 0 && keep == 55);

    const int m[4][COLS] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 11, 12}};
    int sums[COLS] = {-1, -1, -1}, e5[COLS] = {22, 26, 30}, e5b[COLS] = {5, 7, 9};
    col_sums(m, 4, sums);
    int ok5 = same(sums, e5, COLS);
    col_sums(m, 2, sums);
    check("5 col_sums", ok5 && same(sums, e5b, COLS));

    int r1 = 0, r2 = 0, r3 = 0, r4 = 77;
    int ok6 = run_command("double", 21, &r1) && r1 == 42 &&
              run_command("square", -5, &r2) && r2 == 25 &&
              run_command("negate", 8, &r3) && r3 == -8 &&
              run_command("reboot", 1, &r4) == 0 && r4 == 77;
    check("6 run_command", ok6);
    return 0;
}
