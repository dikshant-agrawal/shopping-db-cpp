/**
 * @file ShopDb.h
 * @brief A simple in-memory database of shops.
 * @author Dikshant Agrawal
 * @date 2026-07-18
 */

#ifndef SHOPDB_H_
#define SHOPDB_H_

#include <map>
#include <vector>
#include <memory>

class Shop;

/**
 * @brief Provides a very simple database with shops.
 */
class ShopDb {
private:
	std::map<std::string, std::unique_ptr<Shop>> knownShops;

public:
	/**
	 * @brief Adds a shop to the database.
	 *
	 * @param shop the shop to add
	 * @return the shop database for easy chaining of method invocations
	 */
	ShopDb& addShop(std::unique_ptr<Shop>&& shop);

	/**
	 * @brief Returns the shops in the database.
	 *
	 * @return the shops in the database as a vector of pointers to the
	 * shops
	 */
	std::vector<Shop*> shops() const;

	/**
	 * @brief Returns a pointer to the shop with the given name.
	 *
	 * @param name the shop's name
	 * @return a pointer to the shop with the given name if such a shop
	 * is known, else nullptr
	 */
	Shop* shopByName(std::string name);
};

#endif /* SHOPDB_H_ */
