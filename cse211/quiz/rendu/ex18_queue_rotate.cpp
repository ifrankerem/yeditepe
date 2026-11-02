#include "../include/tqueue.h"

template <class T>
void Queue<T>::rotate(int k)
{
	if(k <= 0 || frontPtr == nullptr || backPtr == nullptr)
		return;
	QueueNode *it = frontPtr;
	for(int i = 1; i < k ; i++)
	{
		if(it == backPtr)
		{
			k = k % i;
			if(k == 0)
				return;
			i = 0;
			it = frontPtr;
		}
		else
			it = it->next;
	}
	backPtr->next = frontPtr;
	frontPtr = it->next;
	it->next = nullptr;
	backPtr = it;
}