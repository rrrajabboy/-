#include "MyList2.h"
#include "Container.h"
#define CRT_SECURE_NO_WARNINGS

int List2::push_back(void* elem, size_t elemSize)
{
	Node* temp = (Node*)_memory.allocMem(sizeof(Node));
	if (!temp) return 1;

	temp->element = _memory.allocMem(elemSize);
	if (!temp->element) {
		_memory.freeMem(temp);
		return 1;
	}

	memcpy(temp->element, elem, elemSize);
	temp->size = elemSize;
	temp->next = nullptr;

	if (last) {
		temp->prev = last;
		last->next = temp;
	}
	else {
		first = temp;
		first->prev = nullptr;
	}
	last = temp;
	count++;

	//cout << *(int*)(last->element) << "->"; 
	return 0;
}

int List2::push_front(void* elem, size_t elemSize)
{
	Node* temp = (Node*)_memory.allocMem(sizeof(Node));
	if (!temp) return 1;

	temp->element = _memory.allocMem(elemSize);
	if (!temp->element) {
		_memory.freeMem(temp);
		return 1;
	}

	memcpy(temp->element, elem, elemSize);
	temp->size = elemSize; 
	temp->prev = nullptr;

	if (first) {
		temp->next = first;
		first->prev = temp;
	}
	else {
		last = temp; 
		last->next = nullptr;
	}
	first = temp;
	count++;

	//cout << *(int*)(first->element) << "->"; 
	return 0;
}

void List2::pop_back()
{
	if (!last) return; 

	Node* temp = last;
	last = last->prev;

	if (last) {
		last->next = nullptr; 
	}
	else {
		first = nullptr; 
	}

	// cout << *(int*)(temp->element) << "<-"; 
	_memory.freeMem(temp->element);
	_memory.freeMem(temp);
	count--;
	if (count == 0)
		last = nullptr;
}

void List2::pop_front()
{
	if (!first) return; 

	Node* temp = first;
	first = first->next;

	if (first) {
		first->prev = nullptr; 
	}
	else {
		last = nullptr; 
	}

	// cout << *(int*)(temp->element) << "<-"; 
	_memory.freeMem(temp->element);
	_memory.freeMem(temp);
	count--;
	if (count == 0)
		first = nullptr;
	//cout << count << endl;
}

void* List2::front(size_t& size)
{
	if (!first) return nullptr;
	size = first->size; 
	return first->element;
}

void* List2::back(size_t& size)
{
	if (!last) return nullptr;
	size = last->size; 
	return last->element;
}

int List2::size() { return count; }

bool List2::empty()
{
	if (count == 0)
		return true;
	return false;
}

void List2::clear()
{
	while (first) {
		pop_front();
	}
}

void* List2::List2Iterator::getElement(size_t& size)
{
	if (!current) return nullptr;
	size = current->size;
	return current->element;
}

bool List2::List2Iterator::hasNext()
{
	return current != nullptr && current->next != nullptr;
}

void List2::List2Iterator::goToNext()
{
	if (current && current->next) {
		current = current->next;
	}
	
}

bool List2::List2Iterator::equals(Iterator* right)
{
	List2Iterator* itRight = (List2Iterator*)right;
	return this->current == itRight->current;
}

bool List2::List2Iterator::notNULL()
{
	if (current)
		return true;
	return false;
}

Container::Iterator* List2::newIterator()
{
	if (!first) return nullptr; 
	return new List2Iterator(first);
}

int List2::insert(Iterator* iter, void* elem, size_t elemSize)
{
	if (!iter)
		return 1;
	List2Iterator* it = (List2Iterator*)iter;
	Node* tmp = it->current;
	Node* newNode = (Node*)_memory.allocMem(sizeof(Node));
	if (!newNode)
		return 1;
	newNode->element = _memory.allocMem(sizeof(Node));
	if (!newNode->element) {
		_memory.freeMem(newNode->element);
		return 1;
	}
	memcpy(newNode->element, elem, elemSize);
	newNode->size = elemSize;
	newNode->next = tmp;
	if (!tmp->prev) {
		newNode->prev = nullptr;
		first = newNode;
		return 0;
	}
	tmp->prev->next = newNode;
	newNode->prev = tmp->prev;
	tmp->prev = newNode;
	count++;
	return 0;
}

void List2::remove(Iterator* iter)
{
	if (!iter) return;
	List2Iterator* it = (List2Iterator*)iter;
	Node* tmp = it->current;
	if (!tmp->prev && !tmp->next)
	{
		it->current = nullptr;
		_memory.freeMem(tmp->element);
		_memory.freeMem(tmp);
		count--;
		return;
	}
	if (tmp->prev)
		tmp->prev->next = tmp->next;
	else
		first = tmp->next;
	if (tmp->next)
		tmp->next->prev = tmp->prev;
	else
		last = tmp->prev;
	it->current = tmp->next;
	_memory.freeMem(tmp->element);
	_memory.freeMem(tmp);
	count--;
	return;
}

Container::Iterator* List2::find(void* elem, size_t size)
{
	Node* tmp = first;
	while (tmp) {
		
		if (tmp->size == size && memcmp(tmp->element, elem, size) == 0) {
			return new List2Iterator(tmp);
		}
		tmp = tmp->next;
	}
	return nullptr;
}

void List2::print_all()
{
	Node* tmp = first;
	while (tmp && tmp->next)
	{
		cout << *(int*)(tmp->element) << "->";
		tmp = tmp->next;
	}
	cout << endl;
}