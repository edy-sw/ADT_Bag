#include <exception>
#include "BagIterator.h"
#include "Bag.h"

using namespace std;


/*
Best Case: Theta(1)
Worst Case: Theta(m) - where m is the capacity of the hashtable
Total Complexity: O(m)
*/
BagIterator::BagIterator(const Bag& c): bag(c)
{
	first();
}

/*
Best Case: Theta(1) - an element is at the first position in the hashtable
Worst Case: Theta(m) - the hashtable is empty or the first element is at the very end
Total Complexity: O(m)
*/
void BagIterator::first() {
	currentPos = 0;
	currentNode = nullptr;
	currentFreqCount = 1;
	
	while (currentPos < bag.m && bag.table[currentPos] == nullptr) {
		currentPos++;
	}
	
	if (currentPos < bag.m) {
		currentNode = bag.table[currentPos];
	}
}

/*
Best Case: Theta(1) - we just increment the frequency count or the next node in the list
Worst Case: Theta(m) - we reached the end of the current bucket and need to search the rest of the array (which could be empty)
Total Complexity: O(m) 
*/
void BagIterator::next() {
	if (!valid()) {
		throw exception();
	}

	if (currentFreqCount < currentNode->freq) {
		currentFreqCount++;
	} else {
		currentFreqCount = 1;
		currentNode = currentNode->next;
		if (currentNode == nullptr) {
			currentPos++;
			while (currentPos < bag.m && bag.table[currentPos] == nullptr) {
				currentPos++;
			}
			if (currentPos < bag.m) {
				currentNode = bag.table[currentPos];
			} else {
				currentNode = nullptr;
			}
		}
	}
}

/*
Best Case: Theta(1)
Worst Case: Theta(1)
Total Complexity: Theta(1)
*/
bool BagIterator::valid() const {
	return currentPos < bag.m && currentNode != nullptr;
}


/*
Best Case: Theta(1)
Worst Case: Theta(1)
Total Complexity: Theta(1)
*/
TElem BagIterator::getCurrent() const
{
	if (!valid()) {
		throw exception();
	}
	return currentNode->elem;
}
