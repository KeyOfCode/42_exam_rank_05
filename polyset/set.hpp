#pragma once

# include "searchable_bag.hpp"

class set
{
	private:
		searchable_bag &_bag;
	public:
		set(searchable_bag &bag) : _bag(bag) {};

		bool	has(int value) const;
		void	insert(int value);
		void	insert(int *data, int value);
		void	print() const;
		void	clear();
		const searchable_bag&	get_bag()const;
};

