BUILD_DIR := build
BUILD_TYPE ?= Debug
JOBS ?= 4

.PHONY: all configure build run clean rebuild

all: build

configure:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=$(BUILD_TYPE)
	ln -sf $(BUILD_DIR)/compile_commands.json compile_commands.json

build: configure
	cmake --build $(BUILD_DIR) --parallel $(JOBS)

run: build
	./$(BUILD_DIR)/engine

clean:
	cmake -E rm -rf $(BUILD_DIR)

rebuild: clean
	$(MAKE) build

.PHONY: test
test:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=$(BUILD_TYPE) -DBUILD_TESTING=ON
	cmake --build $(BUILD_DIR) --target engine_tests --parallel $(JOBS)
	ctest --test-dir $(BUILD_DIR) --output-on-failure --no-tests=error
