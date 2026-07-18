/**
 * @file NoDiscount.cpp
 * @brief Implementation of NoDiscount.
 * @author Dikshant Agrawal
 * @date 2026-07-18
 */

#include "NoDiscount.h"

using namespace std;

shared_ptr<Discount> NoDiscount::instance
	= shared_ptr<Discount>(new NoDiscount());

float NoDiscount::discountFor(float quantity) const {
	return 0;
}
