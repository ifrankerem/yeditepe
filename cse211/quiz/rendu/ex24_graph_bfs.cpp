#include <string>
#include "../include/tqueue.h"
#include "../include/graph.h"


std::string Graph::bfs(int start) const
{
	bool visited[MAX_VERTICES] = {false};
	std::string r;
	visited[start] = true;
	Queue<int> q;
	q.enqueue(start);
	while(!q.isEmpty())
	{

		int w;
		q.dequeue(w);
		r += std::to_string(w);
		
		for(int u = 0; u < n; u++)
		{
			if(adj[w][u] == 1 && visited[u] != true)
			{
				visited[u] = true;
				q.enqueue(u);
			}
		}
		if(!q.isEmpty())
			r += ' ';
	}
	return r;
}