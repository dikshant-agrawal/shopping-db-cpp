/*
 * app.js
 * Connects the page's DOM to the compiled C++ (via ShoppingModule /
 * shopping.wasm). All pricing logic lives in C++; this file only
 * reads form inputs, calls into the WASM module, and renders results.
 */

ShoppingModule().then(function (Module) {
	const session = new Module.ShopSession("demo-shop");

	const products = [];
	const items = [];

	const productForm = document.getElementById("product-form");
	const productNameInput = document.getElementById("product-name");
	const productPriceInput = document.getElementById("product-price");
	const productList = document.getElementById("product-list");

	const itemForm = document.getElementById("item-form");
	const itemNameInput = document.getElementById("item-name");
	const itemQtyInput = document.getElementById("item-qty");
	const itemList = document.getElementById("item-list");

	const calculateBtn = document.getElementById("calculate-btn");
	const resultSection = document.getElementById("result");
	const resultTotal = document.getElementById("result-total");
	const resultUnavailable = document.getElementById("result-unavailable");

	function renderList(el, entries, formatValue) {
		el.innerHTML = "";
		if (entries.length === 0) {
			const li = document.createElement("li");
			li.className = "entry-list__empty";
			li.textContent = el === productList ? "No products yet." : "List is empty.";
			el.appendChild(li);
			return;
		}
		entries.forEach(function (entry) {
			const li = document.createElement("li");
			const name = document.createElement("span");
			name.className = "entry-list__name";
			name.textContent = entry.name;
			const value = document.createElement("span");
			value.className = "entry-list__value mono";
			value.textContent = formatValue(entry);
			li.appendChild(name);
			li.appendChild(value);
			el.appendChild(li);
		});
	}

	function renderProducts() {
		renderList(productList, products, function (p) {
			return "$" + p.price.toFixed(2) + " / unit";
		});
	}

	function renderItems() {
		renderList(itemList, items, function (i) {
			return "qty " + i.quantity;
		});
	}

	productForm.addEventListener("submit", function (event) {
		event.preventDefault();
		const name = productNameInput.value.trim();
		const price = parseFloat(productPriceInput.value);
		if (!name || Number.isNaN(price)) return;

		session.addProduct(name, price);
		products.push({ name: name, price: price });
		renderProducts();

		productForm.reset();
		productNameInput.focus();
	});

	itemForm.addEventListener("submit", function (event) {
		event.preventDefault();
		const name = itemNameInput.value.trim();
		const quantity = parseFloat(itemQtyInput.value);
		if (!name || Number.isNaN(quantity)) return;

		session.addItem(name, quantity);
		items.push({ name: name, quantity: quantity });
		renderItems();

		itemForm.reset();
		itemNameInput.focus();
	});

	calculateBtn.addEventListener("click", function () {
		const result = session.calculate();

		resultTotal.textContent = "$" + result.total.toFixed(2);

		const unavailableNames = [];
		for (let i = 0; i < result.unavailable.size(); i++) {
			unavailableNames.push(result.unavailable.get(i));
		}

		resultUnavailable.textContent = unavailableNames.length > 0
			? "Not available at this shop: " + unavailableNames.join(", ")
			: "Everything on the list is available.";

		resultSection.hidden = false;
		resultSection.scrollIntoView({ behavior: "smooth", block: "nearest" });
	});
});
