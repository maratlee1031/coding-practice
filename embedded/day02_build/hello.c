// Day 2: four build stages. Run each command in this folder, then open the generated file.
//   gcc -E hello.c -o hello.i    (1) preprocess: expands #include / #define
//   gcc -S hello.c -o hello.s    (2) compile:    C -> assembly
//   gcc -c hello.c -o hello.o    (3) assemble:   assembly -> object file (machine code)
//   gcc hello.o -o hello         (4) link:       object file + C library -> hello.exe
//   ./hello
#include <stdio.h>

#define GREETING "Hello, firmware!"
#define SQUARE(x) ((x) * (x))

int main(void) {
    int n = 7;
    printf("%s\n", GREETING);
    printf("%d squared = %d\n", n, SQUARE(n));
    return 0;
}
