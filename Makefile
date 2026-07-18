CXX      := g++
CXXFLAGS := -std=c++17 -O0 -g -Wall
SRC_DIR  := src
BUILD_DIR:= build
TARGET   := $(BUILD_DIR)/shopping-db-cpp

SOURCES  := $(filter-out $(SRC_DIR)/web_api.cpp,$(wildcard $(SRC_DIR)/*.cpp))
OBJECTS  := $(SOURCES:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)

WASM_SOURCES := src/Shop.cpp src/ShopDb.cpp src/Product.cpp src/ShoppingList.cpp src/Item.cpp \
                src/Discount.cpp src/NoDiscount.cpp src/FixedDiscount.cpp \
                src/QuantityDiscount.cpp src/web_api.cpp

.PHONY: all run clean docs wasm

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c -o $@ $<

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: all
	./$(TARGET)

docs:
	doxygen Doxyfile

# Requires the Emscripten SDK (emcc/em++) to be installed and on PATH.
# Rebuilds docs/shopping.js + docs/shopping.wasm, the WebAssembly
# module the GitHub Pages site (docs/index.html) loads.
wasm:
	em++ -std=c++17 -O2 -fexceptions -s WASM=1 -s MODULARIZE=1 -s EXPORT_NAME=ShoppingModule \
		-s ALLOW_MEMORY_GROWTH=1 -s ENVIRONMENT=web --bind \
		-o docs/shopping.js $(WASM_SOURCES)

clean:
	rm -rf $(BUILD_DIR)
