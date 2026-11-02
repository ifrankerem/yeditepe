#include "../include/tqueue.h"

int timeToBuy(const int tickets[], int n, int k)
{
	Queue<int> line;
	int left[100];
	int time = 0;
	for(int i = 0; i < n; i++)
	{
		line.enqueue(i);
		left[i] = tickets[i];
	}
	while(1)
	{
		int p;
		line.dequeue(p);
		left[p]--;
		time++;
		if(p == k)
		{
			if(left[p] == 0)
				break;
		}
		if(left[p] > 0)
			line.enqueue(p);
	}
	return time;
	
}