/**
 * @file ShoppingList.cpp
 * @brief Implementation of ShoppingList.
 * @author Dikshant Agrawal
 * @date 2026-07-18
 */

#include "ShoppingList.h"
#include "Item.h"

using namespace std;

ShoppingList& ShoppingList::addItem(std::string name, float quantity) {
	this->neededItems.push_back(Item(name, quantity));
	return *this;
}

void ShoppingList::items(std::list<Item>::const_iterator& begin,
		std::list<Item>::const_iterator& end) const {
	begin = neededItems.begin();
	end = neededItems.end();
}
