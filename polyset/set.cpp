#include "set.hpp"

set::set(searchable_bag& s_bag): _bag(s_bag) {}

set::~set() {}

bool set::has(int value) const
{
	return(this->_bag.has(value));
}

void set::insert(int value)
{
	if (!(this->has(value)))
		_bag.insert(value);
}

void set::insert(int *data, int size)
{
	for(int i = 0; i < size; i++)
		this->insert(data[i]);

	//this.insert(data, size);
}

void set::print() const
{
	_bag.print();
}

void set::clear()
{
	_bag.clear();
}

const searchable_bag& set::get_bag() const
{
	return(this->_bag);
}



		
