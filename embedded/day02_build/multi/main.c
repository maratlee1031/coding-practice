// Day 2: multi-file build.
//   gcc main.c -o app                          (linker error: undefined reference)
//   gcc -c main.c -o main.o; gcc -c mathx.c -o mathx.o; gcc main.o mathx.o -o app; ./app
//   nm main.o   /   nm mathx.o                  (U = needed from elsewhere, T = defined here)
#include <stdio.h>
#include "mathx.h"

int main(void) {
    printf("add(2, 3) = %d\n", add(2, 3));
    printf("clamp(300, 0, 255) = %d\n", clamp(300, 0, 255));
    return 0;
}
