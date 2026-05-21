#include "Bag.h"
#include "BagIterator.h"
#include <exception>
#include <iostream>
using namespace std;


#include <cmath>

/*
Best Case: Theta(1)
Worst Case: Theta(1)
Total Complexity: Theta(1)
*/
int Bag::hash(TElem e) const {
	return std::abs(e) % m;
}

/*
Best Case: Theta(m + n), where m is the new capacity and n is the number of unique elements
Worst Case: Theta(m + n)
Total Complexity: Theta(m + n)
*/
void Bag::resize() {
	int oldCapacity = m;
	m *= 2;
	Node** newTable = new Node*[m];
	for (int i = 0; i < m; i++) {
		newTable[i] = nullptr;
	}

	for (int i = 0; i < oldCapacity; i++) {
		Node* curr = table[i];
		while (curr != nullptr) {
			Node* nextNode = curr->next;
			int pos = hash(curr->elem);
			curr->next = newTable[pos];
			newTable[pos] = curr;
			curr = nextNode;
		}
	}
	delete[] table;
	table = newTable;
}

/*
Best Case: Theta(m), where m is the initial capacity (10)
Worst Case: Theta(m)
Total Complexity: Theta(m)
*/
Bag::Bag() {
	m = 10;
	table = new Node*[m];
	for (int i = 0; i < m; i++) {
		table[i] = nullptr;
	}
	numNodes = 0;
	sz = 0;
	loadFactorThreshold = 0.75;
}

/*
Best Case: Theta(1) - when element is at the first position in the list and no resize is needed
Worst Case: Theta(n) or Theta(m + n) if resize is triggered
Total Complexity: Amortized Theta(1), O(n) average
*/
void Bag::add(TElem elem) {
	if ((double)numNodes / m > loadFactorThreshold) {
		resize();
	}

	int pos = hash(elem);
	Node* curr = table[pos];
	while (curr != nullptr) {
		if (curr->elem == elem) {
			curr->freq++;
			sz++;
			return;
		}
		curr = curr->next;
	}

	Node* newNode = new Node{elem, 1, table[pos]};
	table[pos] = newNode;
	numNodes++;
	sz++;
}

/*
Best Case: Theta(1) - element is found at the head of the list
Worst Case: Theta(n) - element is at the end of the list or not found (where n is the number of unique elements in a bucket)
Total Complexity: O(n) worst case, O(1) average
*/
bool Bag::remove(TElem elem) {
	int pos = hash(elem);
	Node* curr = table[pos];
	Node* prev = nullptr;

	while (curr != nullptr) {
		if (curr->elem == elem) {
			if (curr->freq > 1) {
				curr->freq--;
			} else {
				if (prev == nullptr) {
					table[pos] = curr->next;
				} else {
					prev->next = curr->next;
				}
				delete curr;
				numNodes--;
			}
			sz--;
			return true;
		}
		prev = curr;
		curr = curr->next;
	}
	return false; 
}

/*
Best Case: Theta(1) - element is found at the head of the list
Worst Case: Theta(n) - element is not found or is at the end of the list
Total Complexity: O(n) worst case, O(1) average
*/
bool Bag::search(TElem elem) const {
	int pos = hash(elem);
	Node* curr = table[pos];
	while (curr != nullptr) {
		if (curr->elem == elem) {
			return true;
		}
		curr = curr->next;
	}
	return false; 
}

/*
Best Case: Theta(1) - element is found at the head of the list
Worst Case: Theta(n) - element is not found or is at the end of the list
Total Complexity: O(n) worst case, O(1) average
*/
int Bag::nrOccurrences(TElem elem) const {
	int pos = hash(elem);
	Node* curr = table[pos];
	while (curr != nullptr) {
		if (curr->elem == elem) {
			return curr->freq;
		}
		curr = curr->next;
	}
	return 0; 
}

/*
Best Case: Theta(1)
Worst Case: Theta(1)
Total Complexity: Theta(1)
*/
int Bag::size() const {
	return sz;
}

/*
Best Case: Theta(1)
Worst Case: Theta(1)
Total Complexity: Theta(1)
*/
bool Bag::isEmpty() const {
	return sz == 0;
}

/*
Best Case: Theta(1)
Worst Case: Theta(m)
Total Complexity: O(m)
*/
BagIterator Bag::iterator() const {
	return BagIterator(*this);
}

/*
Best Case: Theta(m + n), where m is the capacity and n is the number of unique elements
Worst Case: Theta(m + n)
Total Complexity: Theta(m + n)
*/
Bag::~Bag() {
	for (int i = 0; i < m; i++) {
		Node* curr = table[i];
		while (curr != nullptr) {
			Node* nextNode = curr->next;
			delete curr;
			curr = nextNode;
		}
	}
	delete[] table;
}

