/**
 * @file Shop.h
 * @brief A shop that offers products and can price a shopping list.
 * @author Dikshant Agrawal
 * @date 2026-07-18
 */

#ifndef SHOP_H_
#define SHOP_H_

#include <string>
#include <map>
#include <set>
#include <memory>

#include "Product.h"

class Discount;
class Item;
class ShoppingList;

/**
 * @brief Represents a shop.
 *
 * A shop has a name and products that it offers.
 */
class Shop {
private:
	std::string name;
	std::map<std::string, Product> products;

public:
	/**
	 * @brief Initializes a shop with the given name.
	 *
	 * @param name the name
	 */
	Shop(std::string name);

	/**
	 * @brief Returns the shop's name.
	 *
	 * @return the name
	 */
	std::string getName() const;

	/**
	 * @brief Adds a product to the products offered by the shop.
	 *
	 * @param product the product to add
	 * @return the shop for easy chaining of method invocations
	 */
	Shop& addProduct(const Product& product);

	/**
	 * @brief Changes the base price for a product offered by the shop.
	 *
	 * @param productName the product's name
	 * @param basePrice the new price per unit
	 * @return the shop for easy chaining of method invocations
	 * @throws std::invalid_argument if the product is not available at
	 * the shop
	 */
	Shop& setBasePrice(std::string productName, float basePrice);

	/**
	 * @brief Changes the discount for a product offered by the shop.
	 *
	 * @param productName the product's name
	 * @param discount the new discount
	 * @return the shop for easy chaining of method invocations
	 * @throws std::invalid_argument if the product is not available at
	 * the shop
	 */
	Shop& setDiscount
		(std::string productName, std::shared_ptr<Discount> discount);

	/**
	 * @brief Calculates the price for a purchase.
	 *
	 * @param shoppingList the items to be bought
	 * @param notAvailable collected items from the shopping list that
	 * are not available at the shop. The set is cleared before
	 * evaluation, i.e. it does not need to be empty when the method is
	 * called.
	 * @return the total price of all available items on the shopping
	 * list
	 */
	float calculatePurchase(const ShoppingList& shoppingList,
			std::set<const Item*>& notAvailable) const;
};

#endif /* SHOP_H_ */
