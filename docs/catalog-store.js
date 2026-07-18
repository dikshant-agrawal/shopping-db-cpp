/*
 * catalog-store.js
 * The WASM module's memory doesn't persist between page loads (each
 * page load creates a fresh, empty ShopDbSession). Since this is a
 * static site with no server, we keep the "source of truth" for
 * shops/products/discounts as plain JSON in localStorage, and replay
 * it onto a fresh ShopDbSession every time either page loads.
 */

const CATALOG_KEY = "shopping-db-cpp:catalog";

function emptyCatalog() {
	return { shops: [], products: [], discounts: [] };
}

function loadCatalog() {
	try {
		const raw = localStorage.getItem(CATALOG_KEY);
		if (!raw) return emptyCatalog();
		const parsed = JSON.parse(raw);
		return {
			shops: parsed.shops || [],
			products: parsed.products || [],
			discounts: parsed.discounts || [],
		};
	} catch (e) {
		console.warn("Could not read stored catalog, starting fresh.", e);
		return emptyCatalog();
	}
}

function saveCatalog(catalog) {
	localStorage.setItem(CATALOG_KEY, JSON.stringify(catalog));
}

function resetCatalog() {
	localStorage.removeItem(CATALOG_KEY);
}

/*
 * Replays every recorded admin action onto a freshly-created
 * ShopDbSession so this page's WASM instance matches what's stored.
 */
function applyCatalog(Module, session, catalog) {
	catalog.shops.forEach(function (name) {
		session.addShop(name);
	});

	catalog.products.forEach(function (p) {
		session.addProduct(p.shop, p.name, p.price);
	});

	catalog.discounts.forEach(function (d) {
		if (d.type === "fixed") {
			session.setFixedDiscount(d.shop, d.product, d.value);
		} else if (d.type === "quantity") {
			const limits = new Module.FloatList();
			const discounts = new Module.FloatList();
			d.limits.forEach(function (v) { limits.push_back(v); });
			d.discounts.forEach(function (v) { discounts.push_back(v); });
			session.setQuantityDiscount(d.shop, d.product, limits, discounts);
			limits.delete();
			discounts.delete();
		}
	});
}
