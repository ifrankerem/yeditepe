#include "stdio.h"


#ifndef LANG
#define LANG 1
#endif

int main(void) {
    #if LANG == 1
    	printf("Merhaba\n");
    #elif LANG == 2
    	printf("Hello\n");
    #else
   		printf("Unknown language\n");
    #endif

     return 0;

}    