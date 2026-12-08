CXX := g++
BUILD_DIR := build

CXXFLAGS := -std=c++20 -g -Wall -Wextra -Wpedantic -Werror -fsanitize=address

TEST_TARGET := $(BUILD_DIR)/test
TEST_SRCS := src/Splay_Tree.cpp src/Tests.cpp
TEST_HEADERS := src/Splay_Tree.hpp src/ADS_metrics.hpp

.PHONY: rebuild

main: $(TEST_TARGET)

$(TEST_TARGET): $(TEST_SRCS) $(TEST_HEADERS)
	$(CXX) $(CXXFLAGS) $(TEST_SRCS) -o $(TEST_TARGET)
