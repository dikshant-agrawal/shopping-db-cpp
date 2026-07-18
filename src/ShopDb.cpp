/**
 * @file ShopDb.cpp
 * @brief Implementation of ShopDb.
 * @author Dikshant Agrawal
 * @date 2026-07-18
 */

#include "ShopDb.h"
#include "Shop.h"

using namespace std;

ShopDb& ShopDb::addShop(std::unique_ptr<Shop>&& shop) {
	std::string shopName = shop->getName();
	knownShops[shopName] = std::move(shop);
	return *this;
}

vector<Shop*> ShopDb::shops() const {
	std::vector<Shop*> shops;

	for (const auto& it : knownShops) {
		shops.push_back(it.second.get());
	}
	return shops;
}

Shop* ShopDb::shopByName(std::string name) {
	for (const auto& it : knownShops) {
		if (it.first == name) {
			return it.second.get();
		}
	}
	return nullptr;
}
