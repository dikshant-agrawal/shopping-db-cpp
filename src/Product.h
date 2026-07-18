/**
 * @file Product.h
 * @brief A product offered by a shop, with a price and a discount.
 * @author Dikshant Agrawal
 * @date 2026-07-18
 */

#ifndef PRODUCT_H_
#define PRODUCT_H_

#include <string>
#include <memory>

class Discount;

/**
 * @brief Represents a product offered by a shop.
 *
 * The product has a name and a price. The price is the price per
 * "unit". The precise definition of a "unit" is not important; assume
 * the unit to be something commonly used when shopping, e.g.
 * "litre/liter" for milk, "kg" for bread, "g" for butter and "piece"
 * for a tooth brush. All shops use the same units for similar
 * products.
 */
class Product {
private:
	std::string name;
	float basePrice;
	std::shared_ptr<Discount> discount;

public:
	/**
	 * @brief Initializes a new instance with the given name and price
	 * per unit.
	 *
	 * The discount is set to NoDiscount::instance.
	 *
	 * @param name the product's name
	 * @param basePrice the price per unit
	 */
	Product(std::string name, float basePrice);

	/**
	 * @brief Returns the product's name.
	 *
	 * @return the name
	 */
	std::string getName() const;

	/**
	 * @brief Changes the product's price per unit.
	 *
	 * @param basePrice the new price per unit
	 * @return the product for easy chaining of method invocations
	 */
	Product& setBasePrice(float basePrice);

	/**
	 * @brief Sets the discount to be applied when calculating the
	 * price for a given quantity of this product.
	 *
	 * @param discount the discount to set
	 * @return the product for easy chaining of method invocations
	 */
	Product& setDiscount(std::shared_ptr<Discount> discount);

	/**
	 * @brief Calculates the price for a desired quantity of this
	 * product, taking into account the discount.
	 *
	 * @param quantity the quantity
	 * @return the price for the given quantity
	 */
	float priceFor(float quantity) const;
};

#endif /* PRODUCT_H_ */
