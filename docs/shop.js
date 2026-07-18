/*
 * shop.js
 * The shopper-facing page: pick a shop (from whatever the admin page
 * has set up), build a shopping list, and price it.
 */

ShoppingModule().then(function (Module) {
	const session = new Module.ShopDbSession();
	const catalog = loadCatalog();
	applyCatalog(Module, session, catalog);

	const items = [];

	const shopSelect = document.getElementById("shop-select");
	const noShopsNotice = document.getElementById("no-shops-notice");

	const itemForm = document.getElementById("item-form");
	const itemNameInput = document.getElementById("item-name");
	const itemQtyInput = document.getElementById("item-qty");
	const itemList = document.getElementById("item-list");

	const calculateBtn = document.getElementById("calculate-btn");
	const resultSection = document.getElementById("result");
	const resultTotal = document.getElementById("result-total");
	const resultUnavailable = document.getElementById("result-unavailable");

	if (catalog.shops.length === 0) {
		noShopsNotice.hidden = false;
		shopSelect.disabled = true;
		calculateBtn.disabled = true;
	} else {
		catalog.shops.forEach(function (name) {
			const opt = document.createElement("option");
			opt.value = name;
			opt.textContent = name;
			shopSelect.appendChild(opt);
		});
	}

	function renderItems() {
		itemList.innerHTML = "";
		if (items.length === 0) {
			itemList.innerHTML = '<li class="entry-list__empty">List is empty.</li>';
			return;
		}
		items.forEach(function (i) {
			const li = document.createElement("li");
			const name = document.createElement("span");
			name.className = "entry-list__name";
			name.textContent = i.name;
			const value = document.createElement("span");
			value.className = "entry-list__value mono";
			value.textContent = "qty " + i.quantity;
			li.appendChild(name);
			li.appendChild(value);
			itemList.appendChild(li);
		});
	}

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
		const shopName = shopSelect.value;
		if (!shopName) return;

		const result = session.calculatePurchase(shopName);
		if (!result.found) return;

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
