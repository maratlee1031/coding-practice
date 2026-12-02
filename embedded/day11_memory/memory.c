// Day 11 main exercise: static, malloc / realloc / free, and a static memory pool.
//   gcc -std=c17 -Wall -Wextra memory.c -o memory; if ($?) { ./memory }
// Goal: 5 PASS, no warnings, and every malloc has a matching free.
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 1. Return 1 on the first call, 2 on the second, 3 on the third, ...
//    Use a static local variable (no globals).
int next_id(void) {
    static int id = 0;
    id++;
    return id;
}

// 2. Return a NEW array {0, 1, 2, ..., n-1} made with malloc.
//    Return NULL when n <= 0 or when malloc fails. The caller frees it.
int *make_range(int n) {
    // TODO: int *a = malloc(n * sizeof(int)); check for NULL; fill it
    if (n <= 0) {
        return NULL;
    }
    int *a = malloc(n * sizeof(int));
    if (a == NULL) {
        return NULL;
    }
    for (int i = 0; i < n; i++) {
        a[i] = i;
    }
    return a;
}

// 3. Return a NEW copy of the string s (like strdup). The caller frees it.
//    Remember the '\0' at the end needs one more byte.
char *dup_string(const char *s) {
    // TODO: strlen, malloc, memcpy
    size_t len = strlen(s);
    char *copy = malloc((len + 1) * sizeof(char));
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, s, len + 1);
    return copy;
}

// 4. Make the array a (old_n ints) hold new_n ints. New slots must be 0.
//    Use realloc. If realloc fails, return NULL (a is still valid then).
int *grow(int *a, int old_n, int new_n) {
    if (new_n <= 0) {
        return NULL;
    }
    int *b = realloc(a, (size_t)new_n * sizeof(int));
    if (b == NULL) {
        return NULL;
    }
    for (int i = old_n; i < new_n; i++) {
        b[i] = 0;
    }
    return b;
}

// 5. A static memory pool: firmware's replacement for malloc.
//    All memory comes from one fixed array. pool_alloc hands out the next
//    n bytes, rounded up to a multiple of 8 so every block is 8-byte aligned.
//    Not enough room left: return NULL. There is no free(), only pool_reset().
#define POOL_SIZE 64
static _Alignas(8) uint8_t pool[POOL_SIZE];   // the pool itself starts on an 8-byte boundary
static size_t pool_used = 0;

void *pool_alloc(size_t n) {
    // TODO: size_t size = (n + 7) / 8 * 8;  check room; return &pool[old pool_used]
    size_t size = (n + 7) / 8 * 8;
    if (pool_used + size > POOL_SIZE) {
        return NULL;
    }
    void *ptr = &pool[pool_used];
    pool_used += size;
    return ptr;
}

void pool_reset(void) {
    pool_used = 0;
}

// ---------------- tests: do not change ----------------
void check(const char *name, int ok) {
    printf("[%s] %s\n", ok ? "PASS" : "FAIL", name);
}

int main(void) {
    int a = next_id(), b = next_id(), c = next_id();
    check("1 next_id", a == 1 && b == 2 && c == 3);

    int *r = make_range(5);
    int ok2 = r != NULL && make_range(0) == NULL && make_range(-3) == NULL;
    if (r != NULL)
        for (int i = 0; i < 5; i++) ok2 = ok2 && r[i] == i;
    free(r);
    check("2 make_range", ok2);

    const char *word = "firmware";
    char *copy = dup_string(word);
    int ok3 = copy != NULL && copy != word && strcmp(copy, word) == 0;
    if (copy != NULL) {
        copy[0] = 'F';                     // changing the copy must not change the original
        ok3 = ok3 && word[0] == 'f';
    }
    free(copy);
    char *empty = dup_string("");
    ok3 = ok3 && empty != NULL && empty[0] == '\0';
    free(empty);
    check("3 dup_string", ok3);

    int *g = malloc(3 * sizeof(int));
    int ok4 = 0;
    if (g != NULL) {
        g[0] = 7; g[1] = 8; g[2] = 9;
        int *bigger = grow(g, 3, 6);
        if (bigger != NULL) {
            ok4 = bigger[0] == 7 && bigger[1] == 8 && bigger[2] == 9 &&
                  bigger[3] == 0 && bigger[4] == 0 && bigger[5] == 0;
            free(bigger);
        } else {
            free(g);
        }
    }
    check("4 grow", ok4);

    pool_reset();
    uint8_t *p1 = pool_alloc(5);     // takes 8 bytes
    uint8_t *p2 = pool_alloc(16);    // takes 16 bytes
    uint8_t *p3 = pool_alloc(40);    // takes 40 bytes -> 64 used, pool is full
    uint8_t *p4 = pool_alloc(1);     // no room
    int ok5 = p1 != NULL && p2 == p1 + 8 && p3 == p2 + 16 && p4 == NULL &&
              (uintptr_t)p2 % 8 == 0;
    pool_reset();
    uint8_t *p5 = pool_alloc(64);
    ok5 = ok5 && p5 == p1 && pool_alloc(1) == NULL;
    check("5 pool_alloc", ok5);
    return 0;
}
