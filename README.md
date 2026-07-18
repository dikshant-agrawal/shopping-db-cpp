# shopping-db-cpp

A small C++ library that models shops, products, shopping lists, and
pluggable discount strategies, and can price a shopping list against a
given shop — plus a browser demo that runs the same C++ compiled to
WebAssembly.

**Live demo:** update this README with your GitHub Pages URL once
deployed — see "Publishing to GitHub Pages" below.

## Overview

- **Item** – a single named entry with a quantity, used on a
  `ShoppingList`.
- **ShoppingList** – an ordered collection of `Item`s.
- **Product** – a named item a shop sells, with a base price per unit
  and an attached `Discount`.
- **Discount** – abstract strategy for computing a discount; three
  implementations are provided:
  - `NoDiscount` – always 0.
  - `FixedDiscount` – a constant discount value, independent of
    quantity.
  - `QuantityDiscount` – tiered discounts unlocked at quantity
    thresholds (e.g. 5% off for 10+ units, 10% off for 50+ units).
- **Shop** – has a name and a catalog of `Product`s; can price an
  entire `ShoppingList`, reporting which items it doesn't carry.
- **ShopDb** – an in-memory map of shop name to `Shop`, owning the
  shops via `std::unique_ptr`.

## Building the console demo

Requires a C++17 compiler.

```sh
make          # builds ./build/shopping-db-cpp
make run      # builds and runs the demo/test binary
make clean    # removes build artifacts
```

## Building the web demo (WebAssembly)

The `docs/` folder is a static site (plain HTML/CSS/JS) that loads the
library compiled to WebAssembly via
[Emscripten](https://emscripten.org/). It's already built and
committed, so you don't need Emscripten installed just to view the
site — only to rebuild it after changing the C++ source:

```sh
make wasm     # requires emcc/em++ on PATH; rebuilds docs/shopping.js + docs/shopping.wasm
```

There are two pages:

- **`admin.html`** – add shops, add products with a price, and set a
  discount per product (a fixed percentage, or tiered quantity
  discounts).
- **`index.html`** – pick a shop, build a shopping list, and calculate
  the total.

Since this is a static site with no server, whatever you add on the
admin page is saved as JSON in the browser's `localStorage` (see
`docs/catalog-store.js`) and replayed into a fresh `ShopDbSession` on
every page load — that's how the shopper page picks up shops the admin
page created. This only works within the same browser; it isn't
shared between visitors.

To preview locally:

```sh
cd docs && python3 -m http.server 8000
# then open http://localhost:8000/admin.html to add data, and
# http://localhost:8000/index.html to shop
```

## Publishing to GitHub Pages

1. Push this repository to GitHub.
2. In the repo, go to **Settings → Pages**.
3. Under "Build and deployment", set **Source** to "Deploy from a
   branch", **Branch** to `main`, and the folder to **`/docs`**.
4. Save. GitHub will publish the contents of `docs/` at
   `https://<your-username>.github.io/<repo-name>/` within a minute or
   two.

## Documentation

API documentation is generated with [Doxygen](https://www.doxygen.nl/)
into `apidocs/` (not committed — regenerate locally):

```sh
make docs     # generates apidocs/html/index.html
```

## Project layout

```
shopping-db-cpp/
├── src/          # all C++ headers/source, incl. web_api.cpp (Embind bindings)
├── docs/         # the GitHub Pages site:
│   ├── index.html        # shopper page (pick a shop, build a list, calculate)
│   ├── admin.html         # admin page (add shops/products/discounts)
│   ├── theme.css          # shared design system (reuse across other projects)
│   ├── style.css          # page-specific styles for this project
│   ├── catalog-store.js   # localStorage-backed shared state between the two pages
│   ├── admin.js / shop.js # per-page logic
│   └── shopping.js / shopping.wasm  # compiled library
├── apidocs/      # generated Doxygen output (created by `make docs`, gitignored)
├── Doxyfile      # Doxygen configuration
├── Makefile
└── README.md
```

## Shared design system

`docs/theme.css` is written to be reused, unmodified, across other
project pages (e.g. a Reversi game, a PID controller demo) so they
share the same header, buttons, cards, and typography. Copy it as-is
into a new project's `docs/` folder and add a page-specific
`style.css` alongside it for anything unique to that page.
