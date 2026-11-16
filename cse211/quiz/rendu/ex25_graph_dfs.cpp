#include <string>
#include "../include/tstack.h"
#include "../include/graph.h"

std::string Graph::dfs(int start) const
{
	std::string r;
	bool visited[MAX_VERTICES] = {false};
	Stack<int> s;
	s.push(start);
	r += std::to_string(start);
	visited[start] = true;
	while(!s.isEmpty())
	{
		int w;
		s.getTop(w);
		int u = 0;
		for (; u < n; u++) 
		{
			if(adj[w][u] == 1 && visited[u] != true)
			{
				s.push(u);
				visited[u] = true;
				r += ' ';
				r += std::to_string(u);
				break;
			}
		}
		if(u == n)
			s.pop(w);
	}
	return r;
}