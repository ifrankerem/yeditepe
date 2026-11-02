#include <string>
#include "../include/tqueue.h"

bool inLanguage(const std::string& str)
{
	Queue<char> first_part;
	Queue<char> second_part;
	size_t i = str.find('$');
	if (i == std::string::npos || str.find('$', i + 1) != std::string::npos)
    	return false;
	int first_part_size = 0;
	for(size_t x = 0; x < i ; x++)
	{
		first_part.enqueue(str[x]);
		first_part_size++;
	}

	int sec_part_size = 0;


	for(size_t x = i + 1; x < str.size() ; x++)
	{
		second_part.enqueue(str[x]);
		sec_part_size++;
	}

	if(first_part_size != sec_part_size)
		return false;

	for(int i = 0; i < first_part_size; i++)
	{
		char f;
		char s;
		first_part.dequeue(f);
		second_part.dequeue(s);
		if(s != f)
			return false;
	}
	return true;

	

}