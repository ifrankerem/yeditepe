#include "../include/tqueue.h"

template <class T>
void interleave(Queue<T>& q)
{
	if(q.isEmpty())
		return;
	int size = 0;
	Queue<T> temp_q;
	while(q.isEmpty() != true)
	{
		T temp;
	 	q.dequeue(temp);
		size++;
		temp_q.enqueue(temp);
	}
	int slash = size % 2;
	if(slash == 1)
		size = size + 1;
	Queue<T> first_half;
	Queue<T> final;
	for(int i = 0; i < size/2 ; i++)
	{
		T temp;
	 	temp_q.dequeue(temp);
		first_half.enqueue(temp);
	}

	for(int i = 0; i < size; i++)
	{
		if(i % 2 == 1)
		{
			T temp;
			temp_q.dequeue(temp);
			final.enqueue(temp);
		}
		else {
			T temp;
			first_half.dequeue(temp);
			final.enqueue(temp);
		}
		if(temp_q.isEmpty() && first_half.isEmpty())
			break;
	}

	while(final.isEmpty() != true)
	{
		T temp;
	 	final.dequeue(temp);
		size++;
		q.enqueue(temp);
	}

}