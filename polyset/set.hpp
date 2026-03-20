#pragma once

# include "searchable_bag.hpp"

class set
{
	private:
		searchable_bag &_bag;
		set();
		set(const set&);
		set& operator=(const set&);
	public:
		set(searchable_bag &bag);
		~set();

		bool	has(int value) const;
		void	insert(int value);
		void	insert(int *data, int value);
		void	print() const;
		void	clear();
		const searchable_bag&	get_bag()const;
};

