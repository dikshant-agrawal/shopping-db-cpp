/**
 * @file QuantityDiscount.h
 * @brief A discount strategy with tiered quantity thresholds.
 * @author Dikshant Agrawal
 * @date 2026-07-18
 */

#ifndef QUANTITYDISCOUNT_H_
#define QUANTITYDISCOUNT_H_

#include <map>

#include "Discount.h"

/**
 * @brief Models a discount depending on the quantity that you buy.
 *
 * E.g. "discount 0.05 (5%) for 10 or more", "discount 0.1 (10%) for
 * 20 or more".
 */
class QuantityDiscount: public Discount {
private:
	std::map<float, float> limits;

public:
	/**
	 * @brief Adds a new limit for a quantity and an associated discount.
	 *
	 * @param quantity the quantity
	 * @param discount the discount to apply
	 * @return the quantity discount for easy chaining of method invocations
	 */
	QuantityDiscount& addLimit(float quantity, float discount);

	/**
	 * @brief Evaluates the discount for the given (requested) quantity.
	 *
	 * The discount is 0 if the requested quantity is smaller than the
	 * quantity of the limit with the smallest quantity (see addLimit()).
	 * Otherwise the discount used is the one from the limit with the
	 * largest quantity that is smaller than or equal to the requested
	 * quantity.
	 *
	 * @param quantity the quantity that the customer buys (requests)
	 * @return the discount, a value in the range [0, 1)
	 */
	virtual float discountFor(float quantity) const;
};

#endif /* QUANTITYDISCOUNT_H_ */
