/**
 * @file FixedDiscount.h
 * @brief A discount strategy with a fixed, quantity-independent value.
 * @author Dikshant Agrawal
 * @date 2026-07-18
 */

#ifndef FIXEDDISCOUNT_H_
#define FIXEDDISCOUNT_H_

#include "Discount.h"

/**
 * @brief Represents a fixed discount.
 *
 * This is simply a value in the range [0, 1), i.e. the discount is
 * effectively independent of the quantity.
 */
class FixedDiscount: public Discount {
private:
	float discount;

public:
	/**
	 * @brief Initializes a new fixed discount with the given value.
	 *
	 * @param discount the discount
	 */
	FixedDiscount(float discount);

	/**
	 * @brief Returns the fixed discount.
	 *
	 * @param quantity the quantity that the customer buys
	 * @return the discount (the value passed to the constructor)
	 */
	virtual float discountFor(float quantity) const;
};

#endif /* FIXEDDISCOUNT_H_ */
