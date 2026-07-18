/**
 * @file tests.cpp
 * @brief Small self-contained checks that exercise every public class
 * in the shopping-db-cpp library.
 * @author Dikshant Agrawal
 * @date 2026-07-18
 */

#include <iostream>
#include <cstdlib>
#include <memory>
#include <set>
#include <cmath>
#include <stdexcept>

#include "FixedDiscount.h"
#include "ShoppingList.h"
#include "ShopDb.h"
#include "Shop.h"
#include "Item.h"
#include "QuantityDiscount.h"

using namespace std;

/**
 * @brief Prints failedMessage to the console if condition is false.
 *
 * @param condition the condition
 * @param failedMessage the message to print on failure
 */
void assertTrue(bool condition, string failedMessage) {
	if (!condition) {
		cout << failedMessage << endl;
	}
}

/**
 * @brief Exercises ShoppingList: adding items and reading them back
 * through the begin/end iterator pair.
 */
void shoppingListTests() {
	ShoppingList SL;
	SL.addItem("milk", 2.0f).addItem("butter", .250f).addItem("bread", 1.5f);

	std::list<Item>::const_iterator begin;
	std::list<Item>::const_iterator end;
	SL.items(begin, end);

	std::vector<std::string> itemName = {"milk", "butter", "bread"};
	std::vector<float> itemQty = {2.0f, 0.250f, 1.5f};

	int index = 0;
	for (std::list<Item>::const_iterator i = begin; i != end; i++) {
		assertTrue(itemName[index] == i->getName(), "Incorrect name");
		assertTrue(itemQty[index] == i->getQuantity(), "Incorrect Qty");
		index++;
	}
}

/**
 * @brief Exercises ShopDb, FixedDiscount, QuantityDiscount, and the
 * exception thrown by Shop::setBasePrice() for an unknown product.
 */
void shopDbTests() {
	// ShopDb: add a batch of shops, then verify shops()/shopByName()
	// stay consistent with each other.
	set<string> names = { "Foodie1", "Bakers4less", "Spiceology", "Grainfruit",
		"Sweetteas", "Savorystyle", "TheSpiceHouse", "FoodieFun",
		"FlavorStation", "DoughLife", "INGredientsOnly", "FreshFix", "Tastync",
		"FlavorFile", "BiteMe", "TheFlavorSpot", "AtisfyMyCravings",
		"TastyTreats", "TheFoodFactor", "MunchiesLand", "TheSnackCave",
		"FoodieFrenzy", "TheMorselMansion", "BiteClub", "TheSavorStore",
		"TheFoodieFactor", "FlavorfulFinds", "TheTastyTrove" };

	ShopDb SDB;

	for (auto it = names.begin(); it != names.end(); it++) {
		std::unique_ptr<Shop> s = std::make_unique<Shop>(*it);
		SDB.addShop(std::move(s));
	}

	std::vector<Shop*> shops = SDB.shops();

	for (const auto& it : shops) {
		assertTrue(names.find(it->getName()) != names.end(),
				"Shop name not found");

		assertTrue(it == SDB.shopByName(it->getName()),
				"Shop name not found");

		names.erase(it->getName());
	}

	assertTrue(names.empty(), "Not all shops were returned by ShopDb::shops()");

	// FixedDiscount: a discount value that should not depend on
	// quantity.
	FixedDiscount fd1(0.05);
	FixedDiscount fd2(0.1);

	assertTrue(fd1.discountFor(0) == 0.05f, "Incorrect discount");
	assertTrue(fd1.discountFor(10) == 0.05f, "Incorrect discount");
	assertTrue(fd1.discountFor(100) == 0.05f, "Incorrect discount");
	assertTrue(fd2.discountFor(0) == 0.1f, "Incorrect discount");
	assertTrue(fd2.discountFor(10) == 0.1f, "Incorrect discount");
	assertTrue(fd2.discountFor(100) == 0.1f, "Incorrect discount");

	// QuantityDiscount: tiered discounts at 10/50/100 units.
	QuantityDiscount qd1;

	qd1.addLimit(10, 0.05);
	qd1.addLimit(50, 0.1);
	qd1.addLimit(100, 0.15);

	assertTrue(qd1.discountFor(0) == 0.0f, "Incorrect discount");
	assertTrue(qd1.discountFor(9) == 0.0f, "Incorrect discount");
	assertTrue(qd1.discountFor(10) == 0.05f, "Incorrect discount");
	assertTrue(qd1.discountFor(11) == 0.05f, "Incorrect discount");
	assertTrue(qd1.discountFor(49) == 0.05f, "Incorrect discount");
	assertTrue(qd1.discountFor(50) == 0.1f, "Incorrect discount");
	assertTrue(qd1.discountFor(51) == 0.1f, "Incorrect discount");
	assertTrue(qd1.discountFor(99) == 0.1f, "Incorrect discount");
	assertTrue(qd1.discountFor(100) == 0.15f, "Incorrect discount");
	assertTrue(qd1.discountFor(101) == 0.15f, "Incorrect discount");

	// Shop::setBasePrice() must throw for a product the shop doesn't
	// carry.
	Shop shopB("Bakers4less");
	shopB.addProduct(Product("bread", 5.6f));

	bool threw = false;
	try {
		shopB.setBasePrice("milk", 4.0f);
	} catch (const std::invalid_argument& e) {
		threw = true;
	}
	assertTrue(threw, "Expected setBasePrice to throw for an unknown product");
}

/**
 * @brief End-to-end check: build a couple of shops and a shopping
 * list, then verify Shop::calculatePurchase() totals and reports
 * unavailable items correctly.
 */
void evalTests() {
	ShopDb SDB;

	std::unique_ptr<Shop> s = std::make_unique<Shop>("Bakers4less");
	std::unique_ptr<Shop> s1 = std::make_unique<Shop>("Foodie1");
	SDB.addShop(std::move(s)).addShop(std::move(s1));

	Shop *Foodie1 = SDB.shopByName("Foodie1");
	Shop *Bakers = SDB.shopByName("Bakers4less");

	Foodie1->addProduct(Product("milk", 2.1f)).
				addProduct(Product("bread", 5.8f)).
				addProduct(Product("butter", 0.00996f));

	Bakers->addProduct(Product("bread", 5.6f));

	std::set<const Item*> notAvailable;

	ShoppingList SL;
	SL.addItem("milk", 2.0f).addItem("butter", .250f).addItem("bread", 1.5f);

	float value = (Foodie1->calculatePurchase(SL, notAvailable));
	assertTrue(std::abs(value - 12.9025) < 0.0001f, "Incorrect price");
	assertTrue(notAvailable.size() == 0, "Item not available");

	assertTrue(Bakers->calculatePurchase(SL, notAvailable) == 8.40f,
			"Incorrect price");

	for (auto it : notAvailable) {
		assertTrue(it->getName() == "milk" || it->getName() == "butter",
				"Milk and Butter not available");
	}
}

/**
 * @brief Runs every check defined in this file.
 */
void allTests() {
	shoppingListTests();
	shopDbTests();
	evalTests();
}
