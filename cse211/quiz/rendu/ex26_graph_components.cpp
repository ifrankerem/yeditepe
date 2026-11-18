#include "../include/graph.h"
#include "../include/tqueue.h"

int Graph::countComponents() const
{
	bool visited[MAX_VERTICES] = {false};
	int count = 0;
	int start = 0;
	for(start = 0; start < n; start++)
	{
		if(visited[start])
			continue;
		count++;
		visited[start] = true;
		Queue<int> q;
		q.enqueue(start);
		while(!q.isEmpty())
		{
			int w;
			q.dequeue(w);
			for(int u = 0; u < n ; u++)
			{
				if(adj[w][u] == 1 && visited[u] != true)
				{
					q.enqueue(u);
					visited[u] = true;
				}
			}
		}
		
	}
		
	return count;

}
