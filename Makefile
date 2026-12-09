CXX := g++
BUILD_DIR := build

CXXFLAGS := -std=c++20 -g -Wall -Wextra -Wpedantic -Werror -fsanitize=address

TEST_TARGET := $(BUILD_DIR)/test
TEST_SRCS := src/Splay_Tree.cpp src/Tests.cpp
TEST_HEADERS := src/Splay_Tree.hpp src/ADS_metrics.hpp

main: $(TEST_TARGET)

$(TEST_TARGET): $(TEST_SRCS) $(TEST_HEADERS)
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(TEST_SRCS) -o $(TEST_TARGET)
