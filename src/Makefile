BUILD_DIR=build
TARGET = s21_containers
TEST_TARGET=$(TARGET)_test
COVERAGE_TARGET=$(TARGET)_coverage

all: test

test:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=OFF
	cmake --build $(BUILD_DIR)
	cd $(BUILD_DIR) && ctest --output-on-failure

gcov_report:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON
	cmake --build $(BUILD_DIR)
	cd $(BUILD_DIR) && make $(COVERAGE_TARGET)
	open $(BUILD_DIR)/$(COVERAGE_TARGET)/index.html

clean:
	rm -rf $(BUILD_DIR)

clang-format:
	cd ../materials/linters/ && clang-format --verbose -i ../../src/*.cc ../../src/include/*.h ../../src/include/**/*

cppcheck: include/**/*.h include/**/*.tpp *.cc
	cppcheck --enable=all --std=c++20 --suppress=missingIncludeSystem $^

memleak:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=OFF
	cmake --build $(BUILD_DIR)
	cd $(BUILD_DIR) && valgrind --tool=memcheck --leak-check=full --log-file=valgrind.log ./$(TEST_TARGET)
	grep -n "ERROR SUMMARY:" $(BUILD_DIR)/valgrind.log | grep -v "0 errors" ||:

rebuild: clean all

.PHONY: all test gcov_report clang-format clean memleak