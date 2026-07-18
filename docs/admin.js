/*
 * admin.js
 * Wires the admin page's forms to the WASM ShopDbSession and keeps
 * the JS-side catalog (see catalog-store.js) in sync so the shopper
 * page can pick up the same data.
 */

ShoppingModule().then(function (Module) {
	const session = new Module.ShopDbSession();
	let catalog = loadCatalog();
	applyCatalog(Module, session, catalog);

	let pendingTiers = [];

	// ---- element refs ----
	const shopForm = document.getElementById("shop-form");
	const shopNameInput = document.getElementById("shop-name");
	const shopError = document.getElementById("shop-error");

	const productForm = document.getElementById("product-form");
	const productShopSelect = document.getElementById("product-shop");
	const productNameInput = document.getElementById("product-name");
	const productPriceInput = document.getElementById("product-price");
	const productError = document.getElementById("product-error");

	const discountForm = document.getElementById("discount-form");
	const discountShopSelect = document.getElementById("discount-shop");
	const discountProductSelect = document.getElementById("discount-product");
	const discountTypeRadios = document.querySelectorAll('input[name="discount-type"]');
	const fixedFields = document.getElementById("fixed-fields");
	const quantityFields = document.getElementById("quantity-fields");
	const fixedPercentInput = document.getElementById("fixed-percent");
	const tierQuantityInput = document.getElementById("tier-quantity");
	const tierPercentInput = document.getElementById("tier-percent");
	const addTierBtn = document.getElementById("add-tier-btn");
	const tierList = document.getElementById("tier-list");
	const discountError = document.getElementById("discount-error");

	const catalogShopsEl = document.getElementById("catalog-shops");
	const catalogProductsEl = document.getElementById("catalog-products");
	const catalogDiscountsEl = document.getElementById("catalog-discounts");
	const resetBtn = document.getElementById("reset-btn");

	function showError(el, message) {
		el.textContent = message;
		el.hidden = false;
	}

	function hideError(el) {
		el.hidden = true;
	}

	function populateSelect(select, values, placeholder) {
		const previous = select.value;
		select.innerHTML = "";
		if (values.length === 0) {
			const opt = document.createElement("option");
			opt.textContent = placeholder;
			opt.disabled = true;
			opt.selected = true;
			select.appendChild(opt);
			return;
		}
		values.forEach(function (v) {
			const opt = document.createElement("option");
			opt.value = v;
			opt.textContent = v;
			select.appendChild(opt);
		});
		if (values.includes(previous)) select.value = previous;
	}

	function productsForShop(shopName) {
		return catalog.products.filter(function (p) { return p.shop === shopName; })
			.map(function (p) { return p.name; });
	}

	function refreshDropdowns() {
		populateSelect(productShopSelect, catalog.shops, "Add a shop first");
		populateSelect(discountShopSelect, catalog.shops, "Add a shop first");
		populateSelect(discountProductSelect, productsForShop(discountShopSelect.value), "Add a product first");
	}

	function renderCatalog() {
		catalogShopsEl.innerHTML = "";
		if (catalog.shops.length === 0) {
			catalogShopsEl.innerHTML = '<li class="entry-list__empty">No shops yet.</li>';
		} else {
			catalog.shops.forEach(function (name) {
				const li = document.createElement("li");
				li.innerHTML = '<span class="entry-list__name">' + escapeHtml(name) + "</span>";
				catalogShopsEl.appendChild(li);
			});
		}

		catalogProductsEl.innerHTML = "";
		if (catalog.products.length === 0) {
			catalogProductsEl.innerHTML = '<li class="entry-list__empty">No products yet.</li>';
		} else {
			catalog.products.forEach(function (p) {
				const li = document.createElement("li");
				li.innerHTML = '<span class="entry-list__name">' + escapeHtml(p.shop) + " &middot; " + escapeHtml(p.name) +
					'</span><span class="entry-list__value mono">$' + p.price.toFixed(2) + "</span>";
				catalogProductsEl.appendChild(li);
			});
		}

		catalogDiscountsEl.innerHTML = "";
		if (catalog.discounts.length === 0) {
			catalogDiscountsEl.innerHTML = '<li class="entry-list__empty">No discounts yet.</li>';
		} else {
			catalog.discounts.forEach(function (d) {
				const li = document.createElement("li");
				const desc = d.type === "fixed"
					? (d.value * 100).toFixed(0) + "% off"
					: d.limits.map(function (l, i) { return l + "+: " + (d.discounts[i] * 100).toFixed(0) + "%"; }).join(", ");
				li.innerHTML = '<span class="entry-list__name">' + escapeHtml(d.shop) + " &middot; " + escapeHtml(d.product) +
					'</span><span class="entry-list__value mono">' + desc + "</span>";
				catalogDiscountsEl.appendChild(li);
			});
		}
	}

	function escapeHtml(s) {
		const div = document.createElement("div");
		div.textContent = s;
		return div.innerHTML;
	}

	function renderTiers() {
		tierList.innerHTML = "";
		if (pendingTiers.length === 0) {
			tierList.innerHTML = '<li class="entry-list__empty">No tiers added yet.</li>';
			return;
		}
		pendingTiers.forEach(function (t) {
			const li = document.createElement("li");
			li.innerHTML = '<span class="entry-list__name">' + t.quantity + '+ units</span>' +
				'<span class="entry-list__value mono">' + (t.discount * 100).toFixed(0) + '%</span>';
			tierList.appendChild(li);
		});
	}

	// ---- add shop ----
	shopForm.addEventListener("submit", function (event) {
		event.preventDefault();
		hideError(shopError);
		const name = shopNameInput.value.trim();
		if (!name) return;

		if (!session.addShop(name)) {
			showError(shopError, "A shop named \"" + name + "\" already exists.");
			return;
		}
		catalog.shops.push(name);
		saveCatalog(catalog);
		refreshDropdowns();
		renderCatalog();
		shopForm.reset();
		shopNameInput.focus();
	});

	// ---- add product ----
	productForm.addEventListener("submit", function (event) {
		event.preventDefault();
		hideError(productError);
		const shop = productShopSelect.value;
		const name = productNameInput.value.trim();
		const price = parseFloat(productPriceInput.value);
		if (!shop || !name || Number.isNaN(price)) return;

		if (!session.addProduct(shop, name, price)) {
			showError(productError, "Could not add that product.");
			return;
		}
		catalog.products.push({ shop: shop, name: name, price: price });
		saveCatalog(catalog);
		refreshDropdowns();
		renderCatalog();
		productNameInput.value = "";
		productPriceInput.value = "";
		productNameInput.focus();
	});

	// ---- discount type toggle ----
	discountTypeRadios.forEach(function (radio) {
		radio.addEventListener("change", function () {
			const isFixed = discountForm.querySelector('input[name="discount-type"]:checked').value === "fixed";
			fixedFields.hidden = !isFixed;
			quantityFields.hidden = isFixed;
		});
	});

	discountShopSelect.addEventListener("change", function () {
		populateSelect(discountProductSelect, productsForShop(discountShopSelect.value), "Add a product first");
	});

	// ---- add a quantity tier to the pending list ----
	addTierBtn.addEventListener("click", function () {
		const quantity = parseFloat(tierQuantityInput.value);
		const percent = parseFloat(tierPercentInput.value);
		if (Number.isNaN(quantity) || Number.isNaN(percent)) return;
		pendingTiers.push({ quantity: quantity, discount: percent / 100 });
		pendingTiers.sort(function (a, b) { return a.quantity - b.quantity; });
		renderTiers();
		tierQuantityInput.value = "";
		tierPercentInput.value = "";
		tierQuantityInput.focus();
	});

	// ---- save discount (either type) ----
	discountForm.addEventListener("submit", function (event) {
		event.preventDefault();
		hideError(discountError);
		const shop = discountShopSelect.value;
		const product = discountProductSelect.value;
		if (!shop || !product) return;

		const type = discountForm.querySelector('input[name="discount-type"]:checked').value;
		let ok = false;
		let record = null;

		if (type === "fixed") {
			const percent = parseFloat(fixedPercentInput.value);
			if (Number.isNaN(percent)) return;
			const value = percent / 100;
			ok = session.setFixedDiscount(shop, product, value);
			record = { shop: shop, product: product, type: "fixed", value: value };
		} else {
			if (pendingTiers.length === 0) {
				showError(discountError, "Add at least one tier first.");
				return;
			}
			const limits = new Module.FloatList();
			const discounts = new Module.FloatList();
			pendingTiers.forEach(function (t) { limits.push_back(t.quantity); discounts.push_back(t.discount); });
			ok = session.setQuantityDiscount(shop, product, limits, discounts);
			limits.delete();
			discounts.delete();
			record = {
				shop: shop, product: product, type: "quantity",
				limits: pendingTiers.map(function (t) { return t.quantity; }),
				discounts: pendingTiers.map(function (t) { return t.discount; }),
			};
		}

		if (!ok) {
			showError(discountError, "Could not save that discount.");
			return;
		}

		// Replace any existing discount for this shop+product (setDiscount
		// itself overwrites in the C++ layer; mirror that in the catalog).
		catalog.discounts = catalog.discounts.filter(function (d) {
			return !(d.shop === shop && d.product === product);
		});
		catalog.discounts.push(record);
		saveCatalog(catalog);
		renderCatalog();

		pendingTiers = [];
		renderTiers();
		discountForm.reset();
		fixedFields.hidden = false;
		quantityFields.hidden = true;
	});

	// ---- reset everything ----
	resetBtn.addEventListener("click", function () {
		if (!confirm("This clears every shop, product, and discount stored in this browser. Continue?")) return;
		resetCatalog();
		location.reload();
	});

	refreshDropdowns();
	renderCatalog();
	renderTiers();
});
