CXX := g++-14
BUILD := build
DAY ?= 01

.PHONY: configure build run test new clean

configure:
	cmake -B $(BUILD) -DCMAKE_CXX_COMPILER=$(CXX)

build: configure
	cmake --build $(BUILD) -j

run: configure
	cmake --build $(BUILD) --target day$(DAY)
	./$(BUILD)/day$(DAY)

test: build
	ctest --test-dir $(BUILD) --output-on-failure

new:
	./scripts/new_day.sh $(DAY)

clean:
	rm -rf $(BUILD)
