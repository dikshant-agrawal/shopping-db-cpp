/**
 * @file Shop.cpp
 * @brief Implementation of Shop.
 * @author Dikshant Agrawal
 * @date 2026-07-18
 */

#include <list>
#include <stdexcept>

#include "Shop.h"
#include "ShoppingList.h"
#include "Item.h"
#include "Discount.h"

using namespace std;

Shop::Shop(std::string name) : name{name} {
}

std::string Shop::getName() const {
	return name;
}

Shop& Shop::addProduct(const Product &product) {
	std::string prodName = product.getName();
	this->products.emplace(prodName, product);
	return *this;
}

Shop& Shop::setBasePrice(std::string productName, float basePrice) {
	auto it = products.find(productName);
	if (it == products.end()) {
		throw std::invalid_argument("Not found");
	}
	it->second.setBasePrice(basePrice);
	return *this;
}

Shop& Shop::setDiscount(std::string productName,
		std::shared_ptr<Discount> discount) {
	auto it = products.find(productName);
	if (it == products.end()) {
		throw std::invalid_argument("Not found");
	}

	it->second.setDiscount(discount);

	return *this;
}

float Shop::calculatePurchase(const ShoppingList& shoppingList,
		std::set<const Item*>& notAvailable) const {
	notAvailable.clear();

	std::list<Item>::const_iterator begin;
	std::list<Item>::const_iterator end;
	shoppingList.items(begin, end);

	float total = 0.0f;

	for (std::list<Item>::const_iterator i = begin; i != end; i++) {
		auto it = products.find(i->getName());
		if (it != products.end()) {
			total += it->second.priceFor(i->getQuantity());
		} else {
			notAvailable.emplace(&(*i));
		}
	}

	return total;
}
