cmake_minimum_required(VERSION 3.24)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

project(s21_containers)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/6910c9d9165801d8827d628cb72eb7ea9dd538c5.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

set(test_executable ${PROJECT_NAME}_test)

file(GLOB_RECURSE TEST_SOURCES s21_test*.cc)

add_compile_options(-Wall -Werror -Wextra -Wpedantic)

add_executable(
  ${test_executable}
  ${TEST_SOURCES}
)

target_link_libraries(
  ${test_executable}
  GTest::gtest_main
)

target_include_directories(
  ${test_executable}
  PRIVATE
  ${PROJECT_SOURCE_DIR}/include
)

option(ENABLE_COVERAGE "Enable coverage reporting" OFF)

if(ENABLE_COVERAGE AND CMAKE_COMPILER_IS_GNUCXX)
  list(APPEND CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR}/cmake)
  include(CodeCoverage)
  APPEND_COVERAGE_COMPILER_FLAGS()
  setup_target_for_coverage_gcovr_html(
    NAME ${PROJECT_NAME}_coverage
    EXECUTABLE ${test_executable}
    DEPENDENCIES ${test_executable}
    BASE_DIRECTORY ${PROJECT_SOURCE_DIR}
    EXCLUDE ${PROJECT_BINARY_DIR}
  )

endif()

include(GoogleTest)
gtest_discover_tests(${test_executable})