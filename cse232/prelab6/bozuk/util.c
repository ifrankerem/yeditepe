#include <stdio.h>
#include "util.h"

void print_rect(struct rect r) {
    printf("%d x %d: area %d, perimeter %d\n", r.w, r.h, area(r), perimeter(r));
}
