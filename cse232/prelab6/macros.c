#define CUBE(x) ((x)*(x)*(x))
#define MIN(a,b) (a < b ? a : b)
#define ABS(x)	(x > 0 ? x : -x)
#define DOUBLE(x) (x+x)


#include <stdio.h>

int main()
{
	printf("%d\n",CUBE(3));
	printf("%d\n",CUBE(1+1));
	printf("%d\n",MIN(4,9));
	printf("%d\n",ABS(-7));
	printf("%d\n",ABS(2-5));
	printf("%d\n",3 * DOUBLE(2));
}
