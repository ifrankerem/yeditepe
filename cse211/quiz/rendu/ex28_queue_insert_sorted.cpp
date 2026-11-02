#include "../include/tqueue.h"


template <class T>
void Queue<T>::insertSorted(const T& x)
{
	if(this->isEmpty() == true)
	{
		this->enqueue(x);
		return;
	}
	Queue<T> temp;
	bool is_added = false;
	while(this->isEmpty() != true)
	{
		T t;
		this->dequeue(t);
		if(t < x)
			temp.enqueue(t);
		else
		{
			temp.enqueue(x);
			is_added = true;
			temp.enqueue(t);
			while(this->isEmpty() != true)
			{
				T t;
				this->dequeue(t);
				temp.enqueue(t);
			}
		}
	}
	while(temp.isEmpty() != true)
	{
		T t;
		temp.dequeue(t);
		this->enqueue(t);
	}
	if(is_added == false)
		this->enqueue(x);
}