/**
 * @file FixedDiscount.cpp
 * @brief Implementation of FixedDiscount.
 * @author Dikshant Agrawal
 * @date 2026-07-18
 */

#include "FixedDiscount.h"

FixedDiscount::FixedDiscount(float discount) : discount{discount} {
}

float FixedDiscount::discountFor(float quantity) const {
	return discount;
}
