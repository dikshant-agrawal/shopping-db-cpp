/**
 * @file QuantityDiscount.cpp
 * @brief Implementation of QuantityDiscount.
 * @author Dikshant Agrawal
 * @date 2026-07-18
 */

#include "QuantityDiscount.h"

QuantityDiscount& QuantityDiscount::addLimit(float quantity, float discount) {
	limits[quantity] = discount;
	return *this;
}

float QuantityDiscount::discountFor(float quantity) const {
	float disc = 0;

	for (const auto& it : limits) {
		if (quantity >= it.first) {
			disc = it.second;
		}
	}

	return disc;
}
