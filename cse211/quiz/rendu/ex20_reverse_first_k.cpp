#include "../include/tqueue.h"
#include "../include/tstack.h"


template <class T>
void reverseFirstK(Queue<T>& q, int k)
{
	if(k <= 0)
		return;
	Stack<T> s;
	Queue<T> q_clone;
	int size = 0;
	while(q.isEmpty() != true)
	{
		T t;
		q.dequeue(t);
		q_clone.enqueue(t);
		size++;
	}
	if(k >= size)
		k = size;
	for(int i = 0; i < k; i++)
	{
		T t;
		q_clone.dequeue(t);
		s.push(t);
	}
	while(s.isEmpty() != true)
	{
		T t;
		s.pop(t);
		q_clone.enqueue(t);
	}
	while(q_clone.isEmpty() != true)
	{
		T t;
		q_clone.dequeue(t);
		q.enqueue(t);
	}
	for(int i = 0; i < size - k; i++)
	{
		T t;
		q.dequeue(t);
		q.enqueue(t);
	}
}