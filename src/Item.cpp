/**
 * @file Item.cpp
 * @brief Implementation of Item.
 * @author Dikshant Agrawal
 * @date 2026-07-18
 */

#include "Item.h"

Item::Item(std::string name, float quantity)
	: name{name}, quantity{quantity} {
}

std::string Item::getName() const {
	return name;
}

float Item::getQuantity() const {
	return quantity;
}
