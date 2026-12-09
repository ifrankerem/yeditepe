#include <stdio.h>


#define SWAP(a, b) { int t = a; \
                     a = b;     \
                     b = t; }

#define ORDER(a,b) if ((a > b)) SWAP(a,b)


int main()
{
	int x = 9, y = 4;  
	ORDER(x, y);
	printf("x: %d\ny: %d\n",x,y);
	int p = 9, q = 4;  
	ORDER(p, q);
	printf("p: %d\nq: %d\n",p,q);
}