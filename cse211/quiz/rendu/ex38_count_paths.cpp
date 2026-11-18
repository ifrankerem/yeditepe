#include "../include/graph.h"

int Graph::countPaths(int from, int to) const
{
	int total = 0;
	if(from == to)
		return 1;
	for(int u = 0; u < n ; u++)
	{
		if(adj[from][u] == 1)
			total += countPaths(u,to);
	}
	return total;
}