#include <iostream>
#include "MyList2.h"
#include "Mem.h"
#include "Test.h"
#define CRT_SECURE_NO_WARNINGS

int main()
{
	Mem n = 1000000;
	List2 ls(n);

	Test t(ls);
	size_t size;
	cout << endl;
	unsigned int m = 1000000;
	t.add_N_elements(m);
	//t.insert_by_iterator(5);
	//t.clear();
	//t.delete_all_elements_in_list_by_remove();
	t.delete_elements_in_list_with_step_by_remove(2);

	return 0;
}