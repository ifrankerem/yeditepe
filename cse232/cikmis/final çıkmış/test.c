#include "header1.h"
#define A 5
#define f(x) 2*(x)

int main () {
    int a=2, b=3, c=10;
    #ifndef A
        c = A * f(a);
    #else
        c = k * f(b+2);
    #endif
    printf("c: %d\n", c);
}