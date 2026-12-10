CXX := g++
BUILD_DIR := build

CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -Werror -fsanitize=address
DEBUG_FLAGS := -O0 -g
RELEASE_FLAGS := -O2

TEST_TARGET := $(BUILD_DIR)/test
OPTIMIZED_TARGET := $(BUILD_DIR)/otest
TEST_SRCS := src/Splay_Tree.cpp src/Tests.cpp
TEST_HEADERS := src/Splay_Tree.hpp src/ADS_metrics.hpp

.PHONY: optimized

main: $(TEST_TARGET)

$(TEST_TARGET): $(TEST_SRCS) $(TEST_HEADERS)
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(DEBUG_FLAGS) $(TEST_SRCS) -o $(TEST_TARGET)

optimized: $(OPTIMIZED_TARGET)

$(OPTIMIZED_TARGET): $(TEST_SRCS) $(TEST_HEADERS)
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(RELEASE_FLAGS) $(TEST_SRCS) -o $(OPTIMIZED_TARGET)
