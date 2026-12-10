#include <stdio.h>
#include "shapes.h"
#include "util.h"

#define COUNT 3
#define BIGGER(a, b) ((a) > (b) ? (a) : (b))

int main(void) {
    struct rect list[COUNT] = {{2, 3}, {4, 5}, {1, 1}};
    int best = 0;

    for (int i = 0; i < COUNT; i++) {
        print_rect(list[i]);
        best = BIGGER(best, area(list[i]));
    }
	#ifdef DEBUG
	    printf("Debug: checked %d rects\n", COUNT);
	    printf("Biggest area: %d\n", best);
	#endif
 	return 0;

}
