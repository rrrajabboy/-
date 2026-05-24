#pragma once
#include "MyList2.h"
#include "Mem.h"
#include <chrono>

class Test
{
private:
	AbstractList2& ls;
public:
	Test(List2& list) : ls(list) { ; }

	void check_order_after_insert(unsigned int step)
	{
		Container::Iterator* iterator = ls.newIterator();
		size_t elem;
		cout << "--- Checking elements order..." << endl;
		while (true)
		{
			if (*(int*)(iterator->getElement(elem)) != 69)
			{
				cout << "Elements inserted incorrectly" << endl << endl;
				delete iterator;
				return;
			}
			for (unsigned int i = 0; i < step + 1; i++)
			{
				if (iterator->hasNext())
					iterator->goToNext();
				else
					break;
			}
			if (!iterator->hasNext())
				break;
		}
		cout << "Elements are inserted correctly" << endl << endl;
		delete iterator;
	}

	void check_order()
	{
		int N = ls.size();
		size_t size;
		Container::Iterator* iter = ls.newIterator();
		for (unsigned int i = N - 1; i > -1; i--)
		{
			if (*(int*)iter->getElement(size) != i)
			{
				cout << "=== Elements added incorrectly:( ===" << endl;
			}
			if (i != 0 && !iter->hasNext())
			{
				cout << "Number of elements is less than should be" << endl << endl;;
				return;
			}
		}
		cout << "=== Elements located correctly :) ===" << endl;
	}

	void write_ls_empty() { cout << "list is empty" << endl << endl; }
	void write_time_spent(std::chrono::milliseconds duration) { cout << "Time spent " << duration.count() << " ms" << endl << endl; }

	void add_N_elements(unsigned int N)
	{
		size_t size;
		cout << "--- Adding elements..." << endl;

		chrono::high_resolution_clock clock;
		auto start = clock.now();

		for (int i = 0; i < N; i++)
		{
			ls.push_back(&i, 4);
		}

		auto end = clock.now();
		auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

		cout << N << " elements added" << endl;
		write_time_spent(duration);

		check_order();
	}
	
	void insert_by_iterator(unsigned int step)
	{
		size_t size;
		if (ls.empty())
		{
			write_ls_empty();
		}
		Container::Iterator* iterator = ls.newIterator();
		int elem = 69;
		cout << "Inserting elements by iterator..." << endl;
		while (true)
		{
			ls.print_all();
			if (ls.insert(iterator, &elem, sizeof(int)))
			{
				cout << "Something went wrong..." << endl;
				delete iterator;
			}
			if (!iterator->hasNext())
				break;
			for (unsigned int i = 0; i < step; i++)
			{
				if (iterator->hasNext())
				{
					iterator->goToNext();
				}
				else
				{
					cout << endl;
					break;
				}
			}
		}
		cout << "Elements are added to list" << endl;
		ls.print_all();
		check_order_after_insert(step);
		delete iterator;
	}

	void clear()
	{
		cout << "--- Clearing list..." << endl;
		chrono::high_resolution_clock clock;
		auto start = clock.now();
		ls.clear();
		auto end = clock.now();
		auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
		write_time_spent(duration);
	}

	void delete_all_elements_in_list_by_remove()
	{
		if (ls.empty())
		{
			write_ls_empty();
			return;
		}
		Container::Iterator* iter = ls.newIterator();
		size_t tmp = ls.size();
		cout << "--- Testing remove list..." << endl;
		chrono::high_resolution_clock clock;
		auto start = clock.now();
		while (!ls.empty())
		{
			ls.remove(iter);
		}
		auto end = clock.now();
		auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
		write_time_spent(duration);
	}

	void delete_elements_in_list_with_step_by_remove(unsigned int step)
	{
		if (ls.empty())
		{
			write_ls_empty();
			return;
		}
		Container::Iterator* iter = ls.newIterator();
		int size_before_remove = ls.size();
		int count = 0;
		cout << "--- Testing remove list by step " << step << "..." << endl;
		chrono::high_resolution_clock clock;
		auto start = clock.now();
		while (iter->notNULL())
		{
			ls.remove(iter);
			//ls.print_all();
			cout << endl;
			count++;
			for (unsigned int i = 0; i < step - 1; i++)
			{
				if (!iter->notNULL())
					break;
				if (!iter->hasNext())
				{
					iter->goToNext();
					break;
				}
				iter->goToNext();
			}
		}
		if (size_before_remove - count != ls.size())
			cout << "smth went wrong" << endl << endl;
		auto end = clock.now();
		auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
		write_time_spent(duration);
		check_order();
	}

	void find_element_after_remove()
	{
		if (ls.empty())
		{
			write_ls_empty();
			return;
		}
		size_t size;
		Container::Iterator* iter = ls.newIterator();
		while (true)
		{
			if (*(int*)iter->getElement(size) / 2 != 0)
			{
				iter->goToNext();
				if (!iter->hasNext())
				{
					break;
				}
			}
			else
			{
				return;
			}
		}
		return;
	}

};