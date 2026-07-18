/**
 * @file NoDiscount.h
 * @brief A discount strategy representing "no discount at all".
 * @author Dikshant Agrawal
 * @date 2026-07-18
 */

#ifndef NODISCOUNT_H_
#define NODISCOUNT_H_

#include <memory>

#include "Discount.h"

/**
 * @brief Represents a "no discount".
 *
 * This is used when there is no discount granted, no matter how much
 * the customer buys. It is the default discount assigned to a new
 * Product.
 */
class NoDiscount: public Discount {
public:
	/**
	 * @brief Shared instance used e.g. by the constructor of Product.
	 */
	static std::shared_ptr<Discount> instance;

	/**
	 * @brief Returns 0.
	 *
	 * @param quantity the quantity that the customer buys
	 * @return 0 (no discount)
	 */
	virtual float discountFor(float quantity) const;
};

#endif /* NODISCOUNT_H_ */
