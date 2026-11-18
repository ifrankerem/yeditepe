#include "../include/graph.h"
#include <string>


std::string Graph::topoSort() const
{
	std::string r;
	bool removed [MAX_VERTICES] = {false};
	int order[MAX_VERTICES] = {};
	for(int step = 0; step < n ; step++)
	{
		int cand = -1;
		for(int w = 0; w < n ; w++)
		{
			bool remove_it = true;
			if(removed[w] == true)
				continue;
			for(int u = 0; u < n ; u++)
			{
				if(adj[w][u] == 1 && !removed[u])
					remove_it = false;
			}
			if(remove_it == true)
			{
				cand = w;
				removed[cand] = true;
				order[n - 1 - step] = cand;
				break;
			}
		}
		if(cand == -1)
			return "";
	}
	for(int i = 0; i < n ; i++)
	{
		if(!r.empty())
			r += ' ';
		r += std::to_string(order[i]);

	}
	return r;
}