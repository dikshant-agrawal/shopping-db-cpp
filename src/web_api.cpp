/**
 * @file web_api.cpp
 * @brief Embind bridge exposing the shopping-db-cpp library to
 * JavaScript/WebAssembly.
 * @author Dikshant Agrawal
 * @date 2026-07-18
 *
 * Embind (Emscripten's C++-to-JS binding library) can't directly bind
 * std::list iterators, std::set<const Item*>, or rvalue-reference
 * parameters - all of which the core library uses. Rather than change
 * the library's public API, this file adds a thin adapter class,
 * ShopDbSession, that wraps a ShopDb + one ShoppingList behind a
 * JS-friendly interface. The underlying ShopDb/Shop/Product/
 * ShoppingList/Discount logic is completely unchanged.
 *
 * ShopDbSession is deliberately "write and calculate" only - it does
 * not expose read-back methods like "list all shops". The web pages
 * that use this module keep their own JS-side copy of everything
 * they've added (see catalog-store.js) and replay it into a fresh
 * ShopDbSession on every page load, since a WebAssembly module's
 * memory does not persist across page loads on its own.
 */

#include <emscripten/bind.h>
#include <memory>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

#include "ShopDb.h"
#include "Shop.h"
#include "ShoppingList.h"
#include "Product.h"
#include "Item.h"
#include "FixedDiscount.h"
#include "QuantityDiscount.h"

using namespace emscripten;

/**
 * @brief Result of a purchase calculation, in a shape Embind can hand
 * back to JavaScript directly.
 */
struct PurchaseResult {
	bool found;
	float total;
	std::vector<std::string> unavailable;
};

/**
 * @brief A ShopDb plus one in-progress ShoppingList, exposed as one
 * JS-visible object.
 *
 * Every method reports success/failure via a return value (a bool, or
 * PurchaseResult::found) rather than throwing. Thrown C++ exceptions
 * don't reliably carry a readable message across the WASM/JS boundary
 * without extra toolchain support, so the caller-facing contract here
 * is deliberately exception-free.
 */
class ShopDbSession {
private:
	ShopDb db;
	ShoppingList list;

public:
	/** @return false if a shop with this name already exists. */
	bool addShop(std::string name) {
		if (db.shopByName(name) != nullptr) {
			return false;
		}
		db.addShop(std::make_unique<Shop>(name));
		return true;
	}

	/** @return false if the shop doesn't exist. */
	bool addProduct(std::string shopName, std::string productName, float basePrice) {
		Shop* shop = db.shopByName(shopName);
		if (shop == nullptr) {
			return false;
		}
		shop->addProduct(Product(productName, basePrice));
		return true;
	}

	/** @return false if the shop or product doesn't exist. */
	bool setFixedDiscount(std::string shopName, std::string productName, float discount) {
		Shop* shop = db.shopByName(shopName);
		if (shop == nullptr) {
			return false;
		}
		try {
			shop->setDiscount(productName, std::make_shared<FixedDiscount>(discount));
		} catch (const std::invalid_argument&) {
			return false;
		}
		return true;
	}

	/** @return false if the shop/product doesn't exist, or the two lists differ in length. */
	bool setQuantityDiscount(std::string shopName, std::string productName,
			std::vector<float> limits, std::vector<float> discounts) {
		if (limits.size() != discounts.size()) {
			return false;
		}
		Shop* shop = db.shopByName(shopName);
		if (shop == nullptr) {
			return false;
		}
		auto qd = std::make_shared<QuantityDiscount>();
		for (size_t i = 0; i < limits.size(); ++i) {
			qd->addLimit(limits[i], discounts[i]);
		}
		try {
			shop->setDiscount(productName, qd);
		} catch (const std::invalid_argument&) {
			return false;
		}
		return true;
	}

	void addItem(std::string name, float quantity) {
		list.addItem(name, quantity);
	}

	void clearList() {
		list = ShoppingList();
	}

	/** PurchaseResult::found is false if shopName doesn't exist. */
	PurchaseResult calculatePurchase(std::string shopName) {
		Shop* shop = db.shopByName(shopName);
		if (shop == nullptr) {
			return PurchaseResult{false, 0.0f, {}};
		}

		std::set<const Item*> notAvailable;
		float total = shop->calculatePurchase(list, notAvailable);

		PurchaseResult result;
		result.found = true;
		result.total = total;
		for (const Item* item : notAvailable) {
			result.unavailable.push_back(item->getName());
		}
		return result;
	}
};

EMSCRIPTEN_BINDINGS(shopping_module) {
	register_vector<std::string>("StringList");
	register_vector<float>("FloatList");

	value_object<PurchaseResult>("PurchaseResult")
		.field("found", &PurchaseResult::found)
		.field("total", &PurchaseResult::total)
		.field("unavailable", &PurchaseResult::unavailable);

	class_<ShopDbSession>("ShopDbSession")
		.constructor<>()
		.function("addShop", &ShopDbSession::addShop)
		.function("addProduct", &ShopDbSession::addProduct)
		.function("setFixedDiscount", &ShopDbSession::setFixedDiscount)
		.function("setQuantityDiscount", &ShopDbSession::setQuantityDiscount)
		.function("addItem", &ShopDbSession::addItem)
		.function("clearList", &ShopDbSession::clearList)
		.function("calculatePurchase", &ShopDbSession::calculatePurchase);
}
