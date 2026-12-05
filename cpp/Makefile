# BUILD := build
# DAY ?= 01
#
# .PHONY: configure build run test new clean
#
# configure:
# 	cmake -B $(BUILD) -DCMAKE_CXX_COMPILER=$(CXX)
#
# build: configure
# 	cmake --build $(BUILD) -j
#
# run: configure
# 	cmake --build $(BUILD) --target day$(DAY)
# 	./$(BUILD)/day$(DAY)
#
# test: build
# 	ctest --test-dir $(BUILD) --output-on-failure
#
# new:
# 	../scripts/start_day.sh $(DAY)
#
# clean:
# 	rm -rf $(BUILD)


DAY     ?= 01
RELEASE ?= 0
NOTEST  ?= 0

BUILD      := build
CMAKE_ARGS := -DCMAKE_CXX_COMPILER=$(CXX)
CMAKE_ARGS += -G Ninja
CXXDEFS    :=

# production build: -O2, in its own directory
ifeq ($(RELEASE),1)
BUILD := $(BUILD)-release
CMAKE_ARGS += -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS_RELEASE="-O2 -DNDEBUG"
endif

# compile doctest out, also in its own directory
ifeq ($(NOTEST),1)
BUILD := $(BUILD)-notest
CXXDEFS += -DDOCTEST_CONFIG_DISABLE
endif

CMAKE_ARGS += -DCMAKE_CXX_FLAGS="$(CXXDEFS)"

.PHONY: configure build run run-all prod prod-all test new clean

configure: $(BUILD)/build.ninja

# configure once per build dir; ninja re-runs cmake itself when CMakeLists.txt changes
$(BUILD)/build.ninja:
	@cmake -B $(BUILD) $(CMAKE_ARGS) --log-level=WARNING

build: configure
	cmake --build $(BUILD) -j -- --quiet

run: configure
	cmake --build $(BUILD) --target day$(DAY) -- --quiet
	./$(BUILD)/day$(DAY)

run-all: build
	@for exe in ./$(BUILD)/day[0-9][0-9]; do \
		echo "== $${exe##*/} =="; \
		$$exe || exit 1; \
	done

prod:
	$(MAKE) run RELEASE=1 NOTEST=1

prod-all:
	$(MAKE) run-all RELEASE=1 NOTEST=1

test: build
	ctest --test-dir $(BUILD) --output-on-failure

new:
	../scripts/start_day.sh $(DAY)

clean:
	rm -rf build build-release build-notest build-release-notest
