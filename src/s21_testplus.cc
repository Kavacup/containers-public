#include <gtest/gtest.h>

#include <array>
#include <utility>

#include "include/s21_containersplus.h"

namespace s21 {
namespace test {

void equal_arrays_capacity(auto&& std_arr, auto&& s21_arr) {
  EXPECT_EQ(std_arr.empty(), s21_arr.empty());
  EXPECT_EQ(std_arr.size(), s21_arr.size());
  EXPECT_EQ(std_arr.max_size(), s21_arr.max_size());
}

void equal_zero_arrays_data(auto&& std_arr, auto&& s21_arr) {
  EXPECT_EQ(std_arr.data(), s21_arr.data());      // nullptr
  EXPECT_EQ(std_arr.begin(), s21_arr.begin());    // nullptr
  EXPECT_EQ(std_arr.cbegin(), s21_arr.cbegin());  // nullptr
  EXPECT_EQ(std_arr.end(), s21_arr.end());        // nullptr
  EXPECT_EQ(std_arr.cend(), s21_arr.cend());      // nullptr
  EXPECT_THROW(std_arr.at(0), std::out_of_range);
  EXPECT_THROW(s21_arr.at(0), std::out_of_range);
}

void equal_arrays_data(auto&& std_arr, auto&& s21_arr) {
  ASSERT_EQ(std_arr.size(), s21_arr.size());
  EXPECT_EQ(*(std_arr.data()), *(s21_arr.data()));
  for (size_t i = 0; i < std_arr.size(); i++) {
    EXPECT_EQ(std_arr[i], s21_arr[i]);
    EXPECT_EQ(std_arr.at(i), s21_arr.at(i));
  }
  EXPECT_EQ(std_arr.front(), s21_arr.front());
  EXPECT_EQ(std_arr.back(), s21_arr.back());
  EXPECT_NE(std_arr.data(), s21_arr.data());
}

void equal_arrays_iterators(auto&& std_arr, auto&& s21_arr) {
  ASSERT_EQ(std_arr.size(), s21_arr.size());
  for (auto it_s21 = s21_arr.begin(), it_std = std_arr.begin();
       it_s21 != s21_arr.end() && it_std != std_arr.end(); ++it_std, ++it_s21) {
    EXPECT_EQ(*it_std, *it_s21);
  }
  for (auto it_s21 = s21_arr.cbegin(), it_std = std_arr.cbegin();
       it_s21 != s21_arr.cend() && it_std != std_arr.cend();
       ++it_std, ++it_s21) {
    EXPECT_EQ(*it_std, *it_s21);
  }
}

TEST(ArrayTest, ZeroSizeCapacity) {
  std::array<int, 0> std_arr;
  s21::array<int, 0> s21_arr;
  equal_arrays_capacity(std_arr, s21_arr);
}

TEST(ArrayTest, ZeroSizeData) {
  std::array<int, 0> std_arr;
  s21::array<int, 0> s21_arr;
  equal_zero_arrays_data(std_arr, s21_arr);
}

TEST(ArrayTest, ZeroSizeCopy) {
  std::array<int, 0> std_arr_0;
  std::array<int, 0> std_arr(std_arr_0);
  s21::array<int, 0> s21_arr_0;
  s21::array<int, 0> s21_arr(s21_arr_0);
  equal_arrays_capacity(std_arr, s21_arr);
  equal_zero_arrays_data(std_arr, s21_arr);
}

TEST(ArrayTest, ZeroSizeMoveConstructor) {
  std::array<int, 0> std_arr_0;
  std::array<int, 0> std_arr = std::move(std_arr_0);
  s21::array<int, 0> s21_arr_0;
  s21::array<int, 0> s21_arr = std::move(s21_arr_0);
  equal_arrays_capacity(std_arr, s21_arr);
  equal_zero_arrays_data(std_arr, s21_arr);
}

TEST(ArrayTest, ZeroSizeFill) {
  std::array<int, 0> std_arr;
  s21::array<int, 0> s21_arr;
  std_arr.fill(1);
  s21_arr.fill(1);
  equal_arrays_capacity(std_arr, s21_arr);
}

TEST(ArrayTest, ZeroSizeSwap) {
  std::array<int, 0> std_arr_1;
  std::array<int, 0> std_arr_2;
  s21::array<int, 0> s21_arr_1;
  s21::array<int, 0> s21_arr_2;
  std_arr_1.swap(std_arr_2);
  s21_arr_1.swap(s21_arr_2);
  equal_arrays_capacity(std_arr_1, s21_arr_1);
  equal_arrays_capacity(std_arr_2, s21_arr_2);
}

TEST(ArrayTest, ZeroSizeConst) {
  const std::array<int, 0> std_arr;
  const s21::array<int, 0> s21_arr;
  equal_arrays_capacity(std_arr, s21_arr);
  equal_zero_arrays_data(std_arr, s21_arr);
}

TEST(ArrayTest, ZeroSizeAssign) {
  std::array<int, 0> std_arr_0;
  std::array<int, 0> std_arr;
  std_arr = std_arr_0;
  s21::array<int, 0> s21_arr_0;
  s21::array<int, 0> s21_arr;
  s21_arr = s21_arr_0;
  equal_arrays_capacity(std_arr, s21_arr);
  equal_zero_arrays_data(std_arr, s21_arr);
}

TEST(ArrayTest, ZeroSizeMove) {
  std::array<int, 0> std_arr_0;
  std::array<int, 0> std_arr;
  std_arr = std::move(std_arr_0);
  s21::array<int, 0> s21_arr_0;
  s21::array<int, 0> s21_arr;
  s21_arr = std::move(s21_arr_0);
  equal_arrays_capacity(std_arr, s21_arr);
  equal_zero_arrays_data(std_arr, s21_arr);
}

TEST(ArrayTest, ZeroSizeInitList) {
  // std::array<int, 0> std_arr = {{1, 2, 3}}; // won't compile
  bool exception = false;
  try {
    s21::array<int, 0> s21_arr = {1, 2, 3};
  } catch (...) {
    exception = true;
  }
  EXPECT_TRUE(exception);
}

TEST(ArrayTest, ListInitializer) {
  std::array<int, 3> std_arr = {1, 2, 3};
  s21::array<int, 3> s21_arr = {1, 2, 3};
  equal_arrays_capacity(std_arr, s21_arr);
  equal_arrays_data(std_arr, s21_arr);
  equal_arrays_iterators(std_arr, s21_arr);
}

TEST(ArrayTest, ListInitializerWrongSize) {
  bool exception = false;
  try {
    // std::array<int, 3> std_arr = {1, 2, 3, 4}; // won't compile
    s21::array<int, 3> s21_arr = {1, 2, 3, 4};
  } catch (...) {
    exception = true;
  }
  EXPECT_TRUE(exception);
}

TEST(ArrayTest, AtOOB) {
  std::array<int, 3> std_arr = {1, 2, 3};
  s21::array<int, 3> s21_arr = {1, 2, 3};
  EXPECT_THROW(std_arr.at(3), std::out_of_range);
  EXPECT_THROW(s21_arr.at(3), std::out_of_range);
}

TEST(ArrayTest, ConstAtOOB) {
  const std::array<int, 3> std_arr = {1, 2, 3};
  const s21::array<int, 3> s21_arr = {1, 2, 3};
  EXPECT_THROW(std_arr.at(3), std::out_of_range);
  EXPECT_THROW(s21_arr.at(3), std::out_of_range);
}

TEST(ArrayTest, CopyConstructor) {
  std::array<int, 3> std_arr_0 = {1, 2, 3};
  std::array<int, 3> std_arr(std_arr_0);
  s21::array<int, 3> s21_arr_0 = {1, 2, 3};
  s21::array<int, 3> s21_arr(s21_arr_0);
  equal_arrays_capacity(std_arr, s21_arr);
  equal_arrays_data(std_arr, s21_arr);
  equal_arrays_iterators(std_arr, s21_arr);
}

TEST(ArrayTest, MoveConstructor) {
  std::array<int, 3> std_arr_0 = {1, 2, 3};
  std::array<int, 3> std_arr = std::move(std_arr_0);
  s21::array<int, 3> s21_arr_0 = {1, 2, 3};
  s21::array<int, 3> s21_arr = std::move(s21_arr_0);
  equal_arrays_capacity(std_arr, s21_arr);
  equal_arrays_data(std_arr, s21_arr);
  equal_arrays_iterators(std_arr, s21_arr);
}

TEST(ArrayTest, FillInitialized) {
  std::array<int, 3> std_arr = {1, 2, 3};
  s21::array<int, 3> s21_arr = {1, 2, 3};
  std_arr.fill(5);
  s21_arr.fill(5);
  equal_arrays_capacity(std_arr, s21_arr);
  equal_arrays_data(std_arr, s21_arr);
  equal_arrays_iterators(std_arr, s21_arr);
}

TEST(ArrayTest, FillEmpty) {
  std::array<int, 10> std_arr;
  s21::array<int, 10> s21_arr;
  std_arr.fill(5);
  s21_arr.fill(5);
  equal_arrays_capacity(std_arr, s21_arr);
  equal_arrays_data(std_arr, s21_arr);
  equal_arrays_iterators(std_arr, s21_arr);
}

TEST(ArrayTest, Swap) {
  std::array<int, 3> std_arr_1 = {1, 2, 3};
  std::array<int, 3> std_arr_2 = {4, 5, 6};
  s21::array<int, 3> s21_arr_1 = {1, 2, 3};
  s21::array<int, 3> s21_arr_2 = {4, 5, 6};
  std_arr_1.swap(std_arr_2);
  s21_arr_1.swap(s21_arr_2);
  equal_arrays_capacity(std_arr_1, s21_arr_1);
  equal_arrays_data(std_arr_1, s21_arr_1);
  equal_arrays_iterators(std_arr_1, s21_arr_1);
}

TEST(ArrayTest, Const) {
  const s21::array<int, 3> s21_arr = {1, 2, 3};
  const std::array<int, 3> std_arr = {1, 2, 3};
  equal_arrays_capacity(std_arr, s21_arr);
  equal_arrays_data(std_arr, s21_arr);
  equal_arrays_iterators(std_arr, s21_arr);
}

TEST(ArrayTest, Assign) {
  std::array<int, 3> std_arr_0 = {1, 2, 3};
  std::array<int, 3> std_arr;
  std_arr = std_arr_0;
  s21::array<int, 3> s21_arr_0 = {1, 2, 3};
  s21::array<int, 3> s21_arr;
  s21_arr = s21_arr_0;
  equal_arrays_capacity(std_arr, s21_arr);
  equal_arrays_data(std_arr, s21_arr);
  equal_arrays_iterators(std_arr, s21_arr);
}

TEST(ArrayTest, Move) {
  std::array<int, 3> std_arr_0 = {1, 2, 3};
  std::array<int, 3> std_arr;
  std_arr = std::move(std_arr_0);
  s21::array<int, 3> s21_arr_0 = {1, 2, 3};
  s21::array<int, 3> s21_arr;
  s21_arr = std::move(s21_arr_0);
  equal_arrays_capacity(std_arr, s21_arr);
  equal_arrays_data(std_arr, s21_arr);
  equal_arrays_iterators(std_arr, s21_arr);
}

}  // namespace test
}  // namespace s21