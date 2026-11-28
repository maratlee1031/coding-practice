// Day 6: what is a pointer? Predict first, then run.
//   gcc -std=c17 -Wall -Wextra basics.c -o basics; if ($?) { ./basics }
// One warning is expected (part H): it points at a real trap.
#include <stdint.h>
#include <stdio.h>

void show_size(int arr[]) {
    printf("H2 sizeof(arr) in function = %zu\n", sizeof(arr));
}

int main(void) {
    // A. & gives the address, * goes to that address.   My prediction: A x=42 *p=42 A address of x = 0x7ffee3b8c9ac, value of p = 0x7ffee3b8c9ac
    int x = 42;
    int *p = &x;
    printf("A x=%d *p=%d\n", x, *p);
    printf("A address of x = %p, value of p = %p\n", (void *)&x, (void *)p);

    // B. Writing through the pointer changes x.          My prediction: B x=7
    *p = 7;
    printf("B x=%d\n", x);

    // C. Size of the pointer vs size of what it points to.   My prediction: C sizeof(p)=8 sizeof(*p)=4
    printf("C sizeof(p)=%zu sizeof(*p)=%zu\n", sizeof(p), sizeof(*p));

    // D. An array name becomes a pointer to element 0.   My prediction: D 10 30 40
    int a[4] = {10, 20, 30, 40};
    int *q = a;
    printf("D %d %d %d\n", *q, *(q + 2), q[3]);

    // E. +1 moves by one ELEMENT, not one byte.          My prediction: E 0x7ffee3b8c9b0 0x7ffee3b8c9b4 E bytes between q and q + 1 = 4
    printf("E %p %p\n", (void *)&a[0], (void *)&a[1]);
    printf("E bytes between q and q + 1 = %d\n", (int)((char *)(q + 1) - (char *)q));

    // F. Walk the array with a pointer.                  My prediction: F total=100
    int total = 0;
    for (int *it = a; it < a + 4; it++) total += *it;
    printf("F total=%d\n", total);

    // G. Look at the 4 bytes of a uint32_t one by one.   My prediction: G 78 56 34 12
    uint32_t word = 0x12345678u;
    uint8_t *bytes = (uint8_t *)&word;
    printf("G %02X %02X %02X %02X\n", bytes[0], bytes[1], bytes[2], bytes[3]);

    // H. sizeof an array, in main and inside a function.  My prediction: H1 sizeof(a) in main = 16 H sizeof(arr) in function = 8
    printf("H1 sizeof(a) in main = %zu\n", sizeof(a));
    show_size(a);

    // TODO: make a char *c = (char *)a; and print c + 1 vs (char *)(q + 1)
    //       as addresses with %p. How many bytes apart are they?
    char *c = (char *)a;
    printf("TODO: c + 1 = %p, (char *)(q + 1) = %p\n", (void *)(c + 1), (void *)((char *)(q + 1)));
    printf("TODO: bytes between c + 1 and (char *)(q + 1) = %d\n", (int)((char *)(q + 1) - (char *)(c + 1)));
    return 0;
}
