/**
 * @file Discount.h
 * @brief Abstract base class for product discounts.
 * @author Dikshant Agrawal
 * @date 2026-07-18
 */

#ifndef DISCOUNT_H_
#define DISCOUNT_H_

/**
 * @brief Models a discount that is granted when purchasing certain
 * quantities of a product.
 *
 * This is an abstract base class; concrete discount strategies (e.g.
 * NoDiscount, FixedDiscount, QuantityDiscount) implement discountFor()
 * according to their own rules.
 */
class Discount {
public:
	virtual ~Discount();

	/**
	 * @brief Returns the discount for the given quantity.
	 *
	 * @param quantity the quantity that the customer buys
	 * @return the discount, a value in the range [0, 1)
	 */
	virtual float discountFor(float quantity) const = 0;
};

#endif /* DISCOUNT_H_ */
