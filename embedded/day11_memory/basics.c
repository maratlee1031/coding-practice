// Day 11: where does each variable live?
//   gcc -std=c17 -Wall -Wextra basics.c -o basics; if ($?) { ./basics }
// Addresses change on every run. Look at the ORDER and which ones are close together.
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int g_init = 42;              // initialized global
int g_zero;                   // global without a value
const int g_const = 7;        // const global
static int s_file = 5;        // static at file level: only this file can see it

struct place {
    const char *name;
    uintptr_t addr;
};

int compare_addr(const void *x, const void *y) {
    uintptr_t a = ((const struct place *)x)->addr;
    uintptr_t b = ((const struct place *)y)->addr;
    return (a > b) - (a < b);
}

// A. A static local keeps its value between calls.    My prediction:
int counter(void) {
    static int count = 0;     // set to 0 once, before main starts
    int normal = 0;           // set to 0 on every call
    count++;
    normal++;
    printf("A count=%d normal=%d\n", count, normal);
    return count;
}

// B. Every call gets its own stack frame.             My prediction:
void depth(int level, uintptr_t parent) {
    int local = level;
    uintptr_t here = (uintptr_t)&local;
    if (parent != 0)
        printf("B level %d local is %lld bytes from the caller's local\n", level,
               (long long)here - (long long)parent);
    if (level < 3) depth(level + 1, here);
}

int main(void) {
    counter();
    counter();
    counter();

    depth(1, 0);

    // C. Where does everything live?                  My prediction:
    static int s_local = 9;
    int local = 1;
    int *heap = malloc(sizeof(int));
    if (heap == NULL) return 1;
    *heap = 3;
    const char *text = "hello";

    struct place places[] = {
        {"code  main()          (.text)", (uintptr_t)main},
        {"const g_const         (.rodata)", (uintptr_t)&g_const},
        {"literal \"hello\"       (.rodata)", (uintptr_t)text},
        {"global g_init = 42    (.data)", (uintptr_t)&g_init},
        {"static s_file = 5     (.data)", (uintptr_t)&s_file},
        {"static local s_local  (.data)", (uintptr_t)&s_local},
        {"global g_zero         (.bss)", (uintptr_t)&g_zero},
        {"malloc block          (heap)", (uintptr_t)heap},
        {"local variable        (stack)", (uintptr_t)&local},
    };
    int n = (int)(sizeof(places) / sizeof(places[0]));
    qsort(places, n, sizeof(places[0]), compare_addr);
    printf("C from low address to high address:\n");
    for (int i = 0; i < n; i++)
        printf("C   0x%016llx  %s\n", (unsigned long long)places[i].addr, places[i].name);

    // D. Globals without a value start at 0.          My prediction:
    printf("D g_zero=%d g_init=%d s_file=%d s_local=%d\n", g_zero, g_init, s_file, s_local);

    free(heap);
    heap = NULL;              // so nobody uses the freed block by mistake
    return 0;
}
