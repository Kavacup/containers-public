CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -Werror -Iinclude
GTEST_FLAGS = -lgtest -lgtest_main -pthread

SRC_DIR = .
TESTS_DIR = .
BUILD_DIR = build

TEST_SOURCE = $(SRC_DIR)/s21_test.cpp

TEST_TARGET = $(BUILD_DIR)/tests

all: test

$(TEST_TARGET): $(TEST_SOURCE) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@ $(GTEST_FLAGS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -rf $(BUILD_DIR)

clang-format:
	cd ../materials/linters/ && clang-format -i ../../src/*.cpp ../../src/include/*.h ../../src/include/vector/*.tpp ../../src/include/vector/*.h

valgrind:
	make all
	valgrind --tool=memcheck --leak-check=yes ./build/tests
	make clean

.PHONY: all test clean