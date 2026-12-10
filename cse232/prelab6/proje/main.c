#include "hello.h"
#include "stats.h"



int main()
{
	#ifdef DEBUG 
		printf("Debug: main started");
	#endif
	hello("Systems");
	printf("sum3(4, 7, 2) =  %d max3(4, 7, 2) = %d",sum3(4,7,2),max3(4,7,2));
}
