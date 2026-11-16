#include "../include/graph.h"

int Graph::degree(int v) const
{
	int r = 0;
	for (int u = 0; u < n; u++)
	{
		if(adj[v][u] == 1)
			r++;
	}
	
	return r;
	
}


int Graph::inDegree(int v) const
{
	int r = 0;
	for(int w = 0; w < n; w++)
	{
		if(adj[w][v] == 1)
			r++;
	}
	return r;
}

