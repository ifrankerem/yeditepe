#include "stats.h"


int sum3(int a,int b, int c)
{
	return a + b +c;
}
int max3(int a,int b, int c)
{
	if(a > b)
	{
		if(a > c)
			return a;
		else
		{
			if(c > b)
				return c;
			else
				return b;
		}
	}
	else if(b > c)
		return b;
	else
	 	return c;
}