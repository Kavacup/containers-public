#include <gtest/gtest.h>

#include "s21_containers.h"

namespace s21 {
namespace test {

TEST(VectorTest, DefaultConstructor) {
  vector<int> v;
  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0);
  EXPECT_EQ(v.capacity(), 0);
}

TEST(VectorTest, SizeConstructor) {
  vector<int> v(5);
  EXPECT_EQ(v.size(), 5);
  EXPECT_GE(v.capacity(), 5);
}

TEST(VectorTest, InitializerListConstructor) {
  vector<int> v = {1, 2, 3};
  EXPECT_EQ(v.size(), 3);
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 3);
}

TEST(VectorTest, CopyConstructor) {
  vector<int> original = {1, 2, 3};
  vector<int> copy(original);
  EXPECT_EQ(copy.size(), 3);
  EXPECT_EQ(copy[0], 1);
  EXPECT_EQ(copy[1], 2);
  EXPECT_EQ(copy[2], 3);
}

TEST(VectorTest, MoveConstructor) {
  vector<int> original = {1, 2, 3};
  vector<int> moved(std::move(original));
  EXPECT_EQ(moved.size(), 3);
  EXPECT_TRUE(original.empty());
}

TEST(VectorTest, CopyAssignment) {
  vector<int> original = {1, 2, 3};
  vector<int> copy;
  copy = original;
  EXPECT_EQ(copy.size(), 3);
  EXPECT_EQ(copy[0], 1);
}

TEST(VectorTest, MoveAssignment) {
  vector<int> original = {1, 2, 3};
  vector<int> moved;
  moved = std::move(original);
  EXPECT_EQ(moved.size(), 3);
  EXPECT_TRUE(original.empty());
}

TEST(VectorTest, AtMethod) {
  vector<int> v = {10, 20, 30};
  EXPECT_EQ(v.at(0), 10);
  EXPECT_EQ(v.at(2), 30);
  EXPECT_THROW(v.at(3), std::out_of_range);
}

TEST(VectorTest, OperatorBrackets) {
  vector<int> v = {1, 2, 3};
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[2], 3);
}

TEST(VectorTest, FrontAndBack) {
  vector<int> v = {1, 2, 3};
  EXPECT_EQ(v.front(), 1);
  EXPECT_EQ(v.back(), 3);
}

TEST(VectorTest, Iterators) {
  vector<int> v = {1, 2, 3};
  int sum = 0;
  for (auto it = v.begin(); it != v.end(); ++it) {
    sum += *it;
  }
  EXPECT_EQ(sum, 6);
}

TEST(VectorTest, Reserve) {
  vector<int> v;
  v.reserve(10);
  EXPECT_GE(v.capacity(), 10);
  EXPECT_TRUE(v.empty());
}

TEST(VectorTest, ShrinkToFit) {
  vector<int> v = {1, 2, 3};
  v.reserve(100);
  v.shrink_to_fit();
  EXPECT_EQ(v.capacity(), 3);
}

TEST(VectorTest, PushBack) {
  vector<int> v;
  v.push_back(1);
  v.push_back(2);
  EXPECT_EQ(v.size(), 2);
  EXPECT_EQ(v[1], 2);
}

TEST(VectorTest, EmplaceBack) {
  vector<std::string> v;
  v.emplace_back("hello");
  v.emplace_back(5, 'a');
  EXPECT_EQ(v.size(), 2);
  EXPECT_EQ(v[0], "hello");
  EXPECT_EQ(v[1], "aaaaa");
}

TEST(VectorTest, PopBack) {
  vector<int> v = {1, 2, 3};
  v.pop_back();
  EXPECT_EQ(v.size(), 2);
  EXPECT_EQ(v.back(), 2);
}

TEST(VectorTest, Clear) {
  vector<int> v = {1, 2, 3};
  v.clear();
  EXPECT_TRUE(v.empty());
}

TEST(VectorTest, Swap) {
  vector<int> v1 = {1, 2, 3};
  vector<int> v2 = {4, 5};
  v1.swap(v2);
  EXPECT_EQ(v1.size(), 2);
  EXPECT_EQ(v2.size(), 3);
}

}  // namespace test
}  // namespace s21

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}