#include <gtest/gtest.h>

#include <algorithm>
#include <exception>
#include <map>
#include <random>
#include <set>
#include <stdexcept>
#include <vector>

#include "include/s21_containers.h"
#include "include/s21_containersplus.h"

namespace s21 {
namespace test {

TEST(StackTest, DefaultConstructor) {
  stack<int> s;
  EXPECT_TRUE(s.empty());
  EXPECT_EQ(s.size(), 0);
}

TEST(StackTest, InitializerListConstructor) {
  stack<int> s = {1, 2, 3, 4};
  EXPECT_EQ(s.size(), 4);
  EXPECT_EQ(s.top(), 4);
}

TEST(StackTest, CopyConstructor) {
  stack<int> original;
  original.push(1);
  original.push(2);

  stack<int> copy(original);
  EXPECT_EQ(copy.size(), 2);
  EXPECT_EQ(copy.top(), 2);
}

TEST(StackTest, MoveConstructor) {
  stack<int> original;
  original.push(1);
  original.push(2);

  stack<int> moved(std::move(original));
  EXPECT_EQ(moved.size(), 2);
  EXPECT_TRUE(original.empty());
}

TEST(StackTest, CopyAssignment) {
  stack<int> original;
  original.push(1);
  original.push(2);

  stack<int> copy;
  copy = original;
  EXPECT_EQ(copy.size(), 2);
  EXPECT_EQ(original.size(), 2);
  EXPECT_EQ(copy.top(), 2);
}

TEST(StackTest, MoveAssignment) {
  stack<int> original;
  original.push(1);
  original.push(2);

  stack<int> moved;
  moved = std::move(original);
  EXPECT_EQ(moved.size(), 2);
  EXPECT_TRUE(original.empty());
}

TEST(StackTest, PopEmptyStack) {
  stack<int> s;
  EXPECT_THROW(s.pop(), std::out_of_range);
}

TEST(StackTest, TopEmptyStack) {
  stack<int> s;
  EXPECT_THROW(s.top(), std::out_of_range);
}

TEST(StackTest, ConstTop) {
  const stack<int> s = {1, 2, 3};
  EXPECT_EQ(s.top(), 3);
}

TEST(StackTest, EmplaceCustomType) {
  struct Point {
    double x, y;
    Point() : x(0), y(0) {}
    Point(double x, double y) : x(x), y(y) {}
  };

  stack<Point> s;
  s.emplace(1.5, 2.5);
  s.emplace(3.5, 4.5);

  EXPECT_EQ(s.size(), 2);
  EXPECT_DOUBLE_EQ(s.top().x, 3.5);
  EXPECT_DOUBLE_EQ(s.top().y, 4.5);
}

TEST(StackTest, SwapWithEmpty) {
  stack<int> s1 = {1, 2, 3};
  stack<int> s2;

  s1.swap(s2);

  EXPECT_TRUE(s1.empty());
  EXPECT_EQ(s2.size(), 3);
  EXPECT_EQ(s2.top(), 3);
}

TEST(StackTest, LargeStack) {
  stack<int> s;
  const int count = 10000;

  for (int i = 0; i < count; ++i) {
    s.push(i);
  }

  EXPECT_EQ(s.size(), count);
  EXPECT_EQ(s.top(), count - 1);

  for (int i = count - 1; i >= 0; --i) {
    EXPECT_EQ(s.top(), i);
    s.pop();
  }

  EXPECT_TRUE(s.empty());
}

TEST(StackTest, int_test_ok) {
  stack<int> data;
  data.push(10);
  data.push(20);
  data.push(30);
  EXPECT_EQ(data.size(), 3);
  EXPECT_EQ(data.top(), 30);
  data.pop();
  EXPECT_EQ(data.top(), 20);
  data.pop();
  EXPECT_EQ(data.top(), 10);
  data.pop();
  EXPECT_TRUE(data.empty());
}

TEST(StackTest, char_test_ok) {
  stack<char> data;
  data.push('a');
  data.push('b');
  data.push('c');
  EXPECT_EQ(data.size(), 3);
  EXPECT_EQ(data.top(), 'c');
  data.pop();
  EXPECT_EQ(data.top(), 'b');
  data.pop();
  EXPECT_EQ(data.top(), 'a');
  data.pop();
  EXPECT_TRUE(data.empty());
}

TEST(StackTest, float_test_ok) {
  stack<float> data;
  data.push(28.44f);
  data.push(23.09f);
  data.push(123.78f);
  EXPECT_EQ(data.size(), 3);
  EXPECT_FLOAT_EQ(data.top(), 123.78f);
  data.pop();
  EXPECT_FLOAT_EQ(data.top(), 23.09f);
  data.pop();
  EXPECT_FLOAT_EQ(data.top(), 28.44f);
  data.pop();
  EXPECT_TRUE(data.empty());
}

TEST(StackTest, int_swap_test) {
  stack<int> data;
  data.push(1);
  data.push(2);
  EXPECT_EQ(data.size(), 2);
  EXPECT_EQ(data.top(), 2);

  stack<int> data2;
  data2.push(11);
  data2.push(22);
  data2.push(33);
  EXPECT_EQ(data2.size(), 3);
  EXPECT_EQ(data2.top(), 33);

  data.swap(data2);

  EXPECT_EQ(data.size(), 3);
  EXPECT_EQ(data.top(), 33);

  EXPECT_EQ(data2.size(), 2);
  EXPECT_EQ(data2.top(), 2);
}

TEST(StackTest, float_swap_test) {
  stack<float> data;
  data.push(456.907f);
  data.push(24.66f);
  EXPECT_EQ(data.size(), 2);
  EXPECT_EQ(data.top(), 24.66f);

  stack<float> data2;
  data2.push(1.123);
  data2.push(2.234);
  data2.push(3.345);
  EXPECT_EQ(data2.size(), 3);
  EXPECT_EQ(data2.top(), 3.345f);

  data.swap(data2);

  EXPECT_EQ(data.size(), 3);
  EXPECT_EQ(data.top(), 3.345f);

  EXPECT_EQ(data2.size(), 2);
  EXPECT_EQ(data2.top(), 24.66f);
}

TEST(StackTest, EmplaceStringTest) {
  stack<std::string> s;

  s.emplace("Hello world");
  s.emplace(3, 'X');

  EXPECT_EQ(s.size(), 2);
  EXPECT_EQ(s.top(), "XXX");
  s.pop();

  EXPECT_EQ(s.top(), "Hello world");
}

TEST(StackTest, char_swap_test) {
  stack<char> data;
  data.push('l');
  data.push('e');
  EXPECT_EQ(data.size(), 2);
  EXPECT_EQ(data.top(), 'e');

  stack<char> data2;
  data2.push('s');
  data2.push('m');
  data2.push('l');
  EXPECT_EQ(data2.size(), 3);
  EXPECT_EQ(data2.top(), 'l');

  data.swap(data2);

  EXPECT_EQ(data.size(), 3);
  EXPECT_EQ(data.top(), 'l');

  EXPECT_EQ(data2.size(), 2);
  EXPECT_EQ(data2.top(), 'e');
}

TEST(StackTest, InsertManyBack) {
  s21::stack<int> s({1, 2});
  s.insert_many_back(3, 4, 5);

  EXPECT_EQ(s.size(), 5);
  EXPECT_EQ(s.top(), 5);
  s.pop();
  EXPECT_EQ(s.top(), 4);
  s.pop();
  EXPECT_EQ(s.top(), 3);
  s.pop();
  EXPECT_EQ(s.top(), 2);
  s.pop();
  EXPECT_EQ(s.top(), 1);
}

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

TEST(VectorTest, InsertManyMiddle) {
  vector<int> v = {1, 2, 5, 6};
  auto it = v.insert_many(v.begin() + 2, 3, 4);

  EXPECT_EQ(v.size(), 6);
  EXPECT_EQ(*it, 3);
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 3);
  EXPECT_EQ(v[3], 4);
  EXPECT_EQ(v[4], 5);
  EXPECT_EQ(v[5], 6);
}

TEST(VectorTest, InsertManyBack) {
  vector<int> v = {1, 2};
  v.insert_many_back(3, 4, 5);

  EXPECT_EQ(v.size(), 5);
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 3);
  EXPECT_EQ(v[3], 4);
  EXPECT_EQ(v[4], 5);
}

TEST(VectorTest, InsertManyEmpty) {
  vector<int> v;
  v.insert_many(v.begin(), 1, 2, 3);

  EXPECT_EQ(v.size(), 3);
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 3);
}

TEST(ListTest, DefaultConstructor) {
  list<int> l;
  EXPECT_TRUE(l.empty());
  EXPECT_EQ(l.size(), 0);
}

TEST(ListTest, InitializerListConstructor) {
  list<int> l{1, 2, 3, 4, 5};
  EXPECT_EQ(l.size(), 5);
  EXPECT_EQ(l.front(), 1);
  EXPECT_EQ(l.back(), 5);
}

TEST(ListTest, CopyConstructor) {
  list<int> orig{1, 2, 3};
  list<int> copy(orig);
  EXPECT_EQ(copy.size(), 3);
  EXPECT_EQ(copy.front(), 1);
  EXPECT_EQ(copy.back(), 3);
}

TEST(ListTest, MoveConstructor) {
  list<int> orig{1, 2, 3};
  list<int> moved(std::move(orig));
  EXPECT_TRUE(orig.empty());
  EXPECT_EQ(moved.size(), 3);
  EXPECT_EQ(moved.front(), 1);
}

TEST(ListTest, CopyAssignment) {
  list<int> orig{1, 2, 3};
  list<int> copy;
  copy = orig;
  EXPECT_EQ(copy.size(), 3);
  EXPECT_EQ(copy.back(), 3);
}

TEST(ListTest, MoveAssignment) {
  list<int> orig{1, 2, 3};
  list<int> moved;
  moved = std::move(orig);
  EXPECT_TRUE(orig.empty());
  EXPECT_EQ(moved.size(), 3);
  EXPECT_EQ(moved.back(), 3);
}

TEST(ListTest, FrontBackAccess) {
  list<std::string> l{"first", "middle", "last"};
  EXPECT_EQ(l.front(), "first");
  EXPECT_EQ(l.back(), "last");
}

TEST(ListTest, EmptyListAccessThrows) {
  list<int> l;
  EXPECT_THROW(l.front(), std::out_of_range);
  EXPECT_THROW(l.back(), std::out_of_range);
}

TEST(ListTest, PushBack) {
  list<int> l;
  l.push_back(1);
  l.push_back(2);
  EXPECT_EQ(l.size(), 2);
  EXPECT_EQ(l.back(), 2);
}

TEST(ListTest, PushFront) {
  list<int> l;
  l.push_front(1);
  l.push_front(2);
  EXPECT_EQ(l.size(), 2);
  EXPECT_EQ(l.front(), 2);
}

TEST(ListTest, PopBack) {
  list<int> l{1, 2, 3};
  l.pop_back();
  EXPECT_EQ(l.size(), 2);
  EXPECT_EQ(l.back(), 2);
}

TEST(ListTest, PopFront) {
  list<int> l{1, 2, 3};
  l.pop_front();
  EXPECT_EQ(l.size(), 2);
  EXPECT_EQ(l.front(), 2);
}

TEST(ListTest, InsertMiddle) {
  list<int> l{1, 3};
  auto it = ++l.begin();
  auto res = l.insert(it, 2);
  EXPECT_EQ(*res, 2);
  EXPECT_EQ(l.size(), 3);

  auto check = l.begin();
  EXPECT_EQ(*check++, 1);
  EXPECT_EQ(*check++, 2);
  EXPECT_EQ(*check, 3);
}

TEST(ListTest, InsertFront) {
  list<int> l{2, 3};
  auto res = l.insert(l.begin(), 1);
  EXPECT_EQ(*res, 1);
  EXPECT_EQ(l.front(), 1);
}

TEST(ListTest, InsertBack) {
  list<int> l{1, 2};
  auto res = l.insert(l.end(), 3);
  EXPECT_EQ(*res, 3);
  EXPECT_EQ(l.back(), 3);
}

TEST(ListTest, EraseMiddle) {
  list<int> l{1, 2, 3};
  auto it = ++l.begin();
  l.erase(it);
  EXPECT_EQ(l.size(), 2);
  EXPECT_EQ(l.front(), 1);
  EXPECT_EQ(l.back(), 3);
}

TEST(ListTest, EraseFront) {
  list<int> l{1, 2, 3};
  l.erase(l.begin());
  EXPECT_EQ(l.size(), 2);
  EXPECT_EQ(l.front(), 2);
}

TEST(ListTest, Clear) {
  list<int> l{1, 2, 3};
  l.clear();
  EXPECT_TRUE(l.empty());
  EXPECT_EQ(l.size(), 0);
}

TEST(ListTest, InsertMany) {
  list<int> l{1, 5};
  auto it = ++l.begin();
  auto res = l.insert_many(it, 2, 3, 4);
  EXPECT_EQ(*res, 2);
  EXPECT_EQ(l.size(), 5);

  auto check = l.begin();
  EXPECT_EQ(*check++, 1);
  EXPECT_EQ(*check++, 2);
  EXPECT_EQ(*check++, 3);
  EXPECT_EQ(*check++, 4);
  EXPECT_EQ(*check, 5);
}
/*
TEST(ListTest, InsertManyFront) {
    list<int> l;
    l.insert_many_front(3, 2, 1);
    EXPECT_EQ(l.size(), 3);
    EXPECT_EQ(l.front(), 1);
    EXPECT_EQ(l.back(), 3);
}
*/

TEST(MultiSetTest, DefaultConstructor) {
  multiset<int> ms;
  EXPECT_TRUE(ms.empty());
  EXPECT_EQ(ms.size(), 0);
}

TEST(MultiSetTest, InitializerListConstructor) {
  multiset<int> ms({1, 2, 2, 3, 3, 3});
  EXPECT_EQ(ms.size(), 6);
  EXPECT_EQ(ms.count(2), 2);
  EXPECT_EQ(ms.count(3), 3);
}
/*
TEST(MultiSetTest, CopyConstructor) {
  multiset<int> original({1, 1, 2});
  multiset<int> copy(original);
  EXPECT_EQ(copy.size(), 3);
  EXPECT_EQ(copy.count(1), 2);
}
*/
TEST(MultiSetTest, MoveConstructor) {
  multiset<int> original({1, 2, 2});
  multiset<int> moved(std::move(original));
  EXPECT_EQ(moved.size(), 3);
  EXPECT_TRUE(original.empty());
}
/*
TEST(MultiSetTest, CopyAssignment) {
  multiset<int> original({1, 2, 2});
  multiset<int> copy;
  copy = original;
  EXPECT_EQ(copy.size(), 3);
  EXPECT_EQ(original.size(), 3);
  EXPECT_EQ(copy.count(2), 2);
}
*/
TEST(MultiSetTest, MoveAssignment) {
  multiset<int> original({1, 2, 2});
  multiset<int> moved;
  moved = std::move(original);
  EXPECT_EQ(moved.size(), 3);
  EXPECT_TRUE(original.empty());
}

TEST(MultiSetTest, Empty) {
  multiset<int> ms;
  EXPECT_TRUE(ms.empty());
  ms.insert(1);
  EXPECT_FALSE(ms.empty());
}

TEST(MultiSetTest, Size) {
  multiset<int> ms({1, 2, 2, 3});
  EXPECT_EQ(ms.size(), 4);
  ms.erase(ms.begin());
  EXPECT_EQ(ms.size(), 3);
}

TEST(MultiSetTest, MaxSize) {
  multiset<int> ms;
  EXPECT_GT(ms.max_size(), 0);
}

TEST(MultiSetTest, Clear) {
  multiset<int> ms({1, 2, 2});
  ms.clear();
  EXPECT_TRUE(ms.empty());
  EXPECT_EQ(ms.size(), 0);
}

TEST(MultiSetTest, Insert) {
  multiset<int> ms;
  auto it = ms.insert(5);
  EXPECT_EQ(*it, 5);
  it = ms.insert(5);
  EXPECT_EQ(*it, 5);
  EXPECT_EQ(ms.size(), 2);
}

TEST(MultiSetTest, InsertDuplicate) {
  multiset<int> ms({1, 2, 2});
  ms.insert(2);
  EXPECT_EQ(ms.size(), 4);
  EXPECT_EQ(ms.count(2), 3);
}

TEST(MultiSetTest, EraseSingle) {
  multiset<int> ms({1, 2, 2, 3});
  auto it = ms.find(2);
  ms.erase(it);
  EXPECT_EQ(ms.size(), 3);
  EXPECT_EQ(ms.count(2), 1);
}

TEST(MultiSetTest, EraseAll) {
  multiset<int> ms({1, 2, 2, 3});
  while (ms.count(2) > 0) {
    auto it = ms.find(2);
    ms.erase(it);
  }
  EXPECT_EQ(ms.size(), 2);
  EXPECT_EQ(ms.count(2), 0);
}

TEST(MultiSetTest, EraseEnd) {
  multiset<int> ms({1, 2, 3});
  EXPECT_NO_THROW(ms.erase(ms.end()));
}

TEST(MultiSetTest, Swap) {
  multiset<int> ms1({1, 2, 2});
  multiset<int> ms2({3, 4});
  ms1.swap(ms2);
  EXPECT_EQ(ms1.size(), 2);
  EXPECT_EQ(ms2.size(), 3);
  EXPECT_EQ(ms2.count(2), 2);
}

TEST(MultiSetTest, Merge) {
  multiset<int> ms1({1, 2});
  multiset<int> ms2({2, 3});
  ms1.merge(ms2);
  EXPECT_EQ(ms1.size(), 4);
  EXPECT_EQ(ms1.count(2), 2);
  EXPECT_TRUE(ms2.empty());
}

TEST(MultiSetTest, Count) {
  multiset<int> ms({1, 2, 2, 3, 3, 3});
  EXPECT_EQ(ms.count(1), 1);
  EXPECT_EQ(ms.count(2), 2);
  EXPECT_EQ(ms.count(3), 3);
  EXPECT_EQ(ms.count(4), 0);
}

TEST(MultiSetTest, Find) {
  multiset<int> ms({1, 2, 2, 3});
  auto it = ms.find(2);
  EXPECT_NE(it, ms.end());
  EXPECT_EQ(*it, 2);

  it = ms.find(5);
  EXPECT_EQ(it, ms.end());
}

TEST(MultiSetTest, Contains) {
  multiset<int> ms({1, 2, 2});
  EXPECT_TRUE(ms.contains(2));
  EXPECT_FALSE(ms.contains(3));
}

TEST(MultiSetTest, LowerBound) {
  multiset<int> ms({1, 2, 2, 3});
  auto it = ms.lower_bound(2);
  EXPECT_NE(it, ms.end());
  EXPECT_EQ(*it, 2);

  it = ms.lower_bound(4);
  EXPECT_EQ(it, ms.end());
}

TEST(MultiSetTest, UpperBound) {
  multiset<int> ms({1, 2, 2, 3});
  auto it = ms.upper_bound(2);
  EXPECT_NE(it, ms.end());
  EXPECT_EQ(*it, 3);

  it = ms.upper_bound(3);
  EXPECT_EQ(it, ms.end());
}

TEST(MultiSetTest, Iterator) {
  multiset<int> ms({1, 2, 2, 3});
  std::vector<int> expected = {1, 2, 2, 3};
  std::vector<int> actual;
  for (auto it = ms.begin(); it != ms.end(); ++it) {
    actual.push_back(*it);
  }
  EXPECT_EQ(actual, expected);
}

TEST(MultiSetTest, ConstIterator) {
  const multiset<int> ms({1, 2, 2, 3});
  std::vector<int> expected = {1, 2, 2, 3};
  std::vector<int> actual;
  for (auto it = ms.begin(); it != ms.end(); ++it) {
    actual.push_back(*it);
  }
  EXPECT_EQ(actual, expected);
}

TEST(MultiSetTest, InsertMany) {
  multiset<int> ms;
  auto results = ms.insert_many(1, 2, 2, 3);
  EXPECT_EQ(ms.size(), 4);
  EXPECT_EQ(results.size(), 4);
  EXPECT_EQ(ms.count(2), 2);

  for (const auto &[it, success] : results) {
    EXPECT_TRUE(success);
    EXPECT_NE(it, ms.end());
  }
}
/*
TEST(MultiSetTest, LargeInsert) {
  multiset<int> ms;
  const int count = 1000;
  for (int i = 0; i < count; ++i) {
    ms.insert(i % 10);
  }
  EXPECT_EQ(ms.size(), count);
  for (int i = 0; i < 10; ++i) {
    EXPECT_EQ(ms.count(i), count / 10);
  }
}

TEST(MultiSetTest, StringType) {
  multiset<std::string> ms({"apple", "banana", "apple"});
  EXPECT_EQ(ms.size(), 3);
  EXPECT_EQ(ms.count("apple"), 2);
}
*/
TEST(MultiSetTest, RandomInsertErase) {
  multiset<int> ms;
  std::mt19937 rng(42);
  std::uniform_int_distribution<int> dist(1, 100);

  for (int i = 0; i < 1000; ++i) {
    ms.insert(dist(rng));
  }

  for (int i = 0; i < 500; ++i) {
    int val = dist(rng);
    auto it = ms.find(val);
    if (it != ms.end()) {
      ms.erase(it);
    }
  }

  EXPECT_GT(ms.size(), 0);
}

TEST(MultiSetTest, IteratorIncrementDecrement) {
  multiset<int> ms({1, 2, 2, 3});
  auto it = ms.begin();
  ++it;
  EXPECT_EQ(*it, 2);
  --it;
  EXPECT_EQ(*it, 1);
  it++;
  EXPECT_EQ(*it, 2);
  it--;
  EXPECT_EQ(*it, 1);
}

TEST(QueueTest, DefaultConstructor) {
  queue<int> q;
  EXPECT_TRUE(q.empty());
  EXPECT_EQ(q.size(), 0);
}

TEST(QueueTest, InitializerListConstructor) {
  queue<int> q{1, 2, 3, 4, 5};
  EXPECT_EQ(q.size(), 5);
  EXPECT_EQ(q.front(), 1);
  EXPECT_EQ(q.back(), 5);
}

TEST(QueueTest, CopyConstructor) {
  queue<int> orig{1, 2, 3};
  queue<int> copy(orig);
  EXPECT_EQ(copy.size(), 3);
  EXPECT_EQ(copy.front(), 1);
  EXPECT_EQ(copy.back(), 3);
}

TEST(QueueTest, MoveConstructor) {
  queue<int> orig{1, 2, 3};
  queue<int> moved(std::move(orig));
  EXPECT_TRUE(orig.empty());
  EXPECT_EQ(moved.size(), 3);
  EXPECT_EQ(moved.front(), 1);
}

TEST(QueueTest, CopyAssignment) {
  queue<int> orig{1, 2, 3};
  queue<int> copy;
  copy = orig;
  EXPECT_EQ(copy.size(), 3);
  EXPECT_EQ(copy.back(), 3);
}

TEST(QueueTest, MoveAssignment) {
  queue<int> orig{1, 2, 3};
  queue<int> moved;
  moved = std::move(orig);
  EXPECT_TRUE(orig.empty());
  EXPECT_EQ(moved.size(), 3);
  EXPECT_EQ(moved.back(), 3);
}

TEST(QueueTest, FrontBackAccess) {
  queue<std::string> q{"first", "second", "third"};
  EXPECT_EQ(q.front(), "first");
  EXPECT_EQ(q.back(), "third");
}

TEST(QueueTest, EmptyQueueAccessThrows) {
  queue<int> q;
  EXPECT_THROW(q.front(), std::out_of_range);
  EXPECT_THROW(q.back(), std::out_of_range);
}

TEST(QueueTest, Push) {
  queue<int> q;
  q.push(1);
  q.push(2);
  EXPECT_EQ(q.size(), 2);
  EXPECT_EQ(q.back(), 2);
}

TEST(QueueTest, Pop) {
  queue<int> q;
  q.push(1);
  q.push(2);
  q.pop();
  EXPECT_EQ(q.size(), 1);
  EXPECT_EQ(q.front(), 2);
}

TEST(QueueTest, PopEmptyThrows) {
  queue<int> q;
  EXPECT_THROW(q.pop(), std::out_of_range);
}

TEST(QueueTest, Swap) {
  queue<int> q1{1, 2, 3};
  queue<int> q2{4, 5};
  q1.swap(q2);

  EXPECT_EQ(q1.size(), 2);
  EXPECT_EQ(q1.front(), 4);
  EXPECT_EQ(q1.back(), 5);

  EXPECT_EQ(q2.size(), 3);
  EXPECT_EQ(q2.front(), 1);
  EXPECT_EQ(q2.back(), 3);
}

TEST(QueueTest, Size) {
  queue<int> q;
  for (int i = 0; i < 10; ++i) q.push(i);
  EXPECT_EQ(q.size(), 10);
  for (int i = 0; i < 5; ++i) q.pop();
  EXPECT_EQ(q.size(), 5);
}

TEST(QueueTest, Empty) {
  queue<int> q;
  EXPECT_TRUE(q.empty());
  q.push(1);
  EXPECT_FALSE(q.empty());
  q.pop();
  EXPECT_TRUE(q.empty());
}

TEST(QueueTest, InsertManyBack) {
  queue<int> q;
  q.insert_many_back(1, 2, 3);
  EXPECT_EQ(q.size(), 3);
  EXPECT_EQ(q.front(), 1);
  EXPECT_EQ(q.back(), 3);
}

TEST(QueueTest, InsertManyBackMixedTypes) {
  queue<std::string> q;
  q.insert_many_back("hello", "world", "!");
  EXPECT_EQ(q.size(), 3);
  EXPECT_EQ(q.front(), "hello");
  EXPECT_EQ(q.back(), "!");
}

TEST(QueueTest, InsertManyBackEmpty) {
  queue<int> q{1, 2, 3};
  q.insert_many_back();  // No arguments
  EXPECT_EQ(q.size(), 3);
  EXPECT_EQ(q.front(), 1);
}

TEST(QueueTest, LargeDataset) {
  queue<int> q;
  const int count = 1000;
  for (int i = 0; i < count; ++i) q.push(i);
  EXPECT_EQ(q.size(), count);
  EXPECT_EQ(q.front(), 0);
  EXPECT_EQ(q.back(), count - 1);
}

TEST(SetTest, int_test_ok) {
  Set<int> s = {5, 3, 7, 2};
  s.insert(4);
  s.insert(6);

  EXPECT_EQ(s.size(), 6);

  EXPECT_TRUE(s.contains(2));
  EXPECT_TRUE(s.contains(3));
  EXPECT_TRUE(s.contains(4));
  EXPECT_TRUE(s.contains(5));
  EXPECT_TRUE(s.contains(6));
  EXPECT_TRUE(s.contains(7));

  EXPECT_FALSE(s.contains(10));

  std::vector<int> expected = {2, 3, 4, 5, 6, 7};
  std::vector<int> actual;
  for (auto it = s.begin(); it != s.end(); ++it) {
    actual.push_back(*it);
  }
  EXPECT_EQ(actual, expected);
}

TEST(SetTest, char_test_ok) {
  Set<char> s = {'a', 'b', 'c', 'd'};
  s.insert('f');
  s.insert('e');

  EXPECT_EQ(s.size(), 6);

  EXPECT_TRUE(s.contains('a'));
  EXPECT_TRUE(s.contains('b'));
  EXPECT_TRUE(s.contains('c'));
  EXPECT_TRUE(s.contains('d'));
  EXPECT_TRUE(s.contains('e'));
  EXPECT_TRUE(s.contains('f'));

  EXPECT_FALSE(s.contains('k'));

  std::vector<int> expected = {'a', 'b', 'c', 'd', 'e', 'f'};
  std::vector<int> actual;
  for (auto it = s.begin(); it != s.end(); ++it) {
    actual.push_back(*it);
  }
  EXPECT_EQ(actual, expected);
}

TEST(SetTest, float_test_ok) {
  Set<float> s = {1.22, 77.45, 34.564, 0.28};
  s.insert(-1.89);
  s.insert(44.8);

  EXPECT_EQ(s.size(), 6);

  EXPECT_TRUE(s.contains(1.22));
  EXPECT_TRUE(s.contains(77.45));
  EXPECT_TRUE(s.contains(34.564));
  EXPECT_TRUE(s.contains(0.28));
  EXPECT_TRUE(s.contains(-1.89));
  EXPECT_TRUE(s.contains(44.8));

  EXPECT_FALSE(s.contains(1000.1));

  std::vector<float> expected = {-1.89, 0.28, 1.22, 34.564, 44.8, 77.45};
  std::vector<float> actual;
  for (auto it = s.begin(); it != s.end(); ++it) {
    actual.push_back(*it);
  }
  EXPECT_EQ(actual, expected);
}

TEST(SetTest, DefaultConstructor) {
  Set<int> s;
  EXPECT_TRUE(s.empty());
  EXPECT_EQ(s.size(), 0);
}

TEST(SetTest, InitializerListConstructor) {
  Set<int> s = {5, 3, 7, 2};
  EXPECT_EQ(s.size(), 4);
  EXPECT_TRUE(s.contains(2));
  EXPECT_TRUE(s.contains(3));
  EXPECT_TRUE(s.contains(5));
  EXPECT_TRUE(s.contains(7));
}

TEST(SetTest, CopyConstructor) {
  Set<int> s1 = {1, 2, 3};
  Set<int> s2(s1);
  EXPECT_EQ(s1.size(), s2.size());
  EXPECT_TRUE(s2.contains(1));
  EXPECT_TRUE(s2.contains(2));
  EXPECT_TRUE(s2.contains(3));
}

TEST(SetTest, MoveConstructor) {
  Set<int> s1 = {1, 2, 3};
  Set<int> s2(std::move(s1));
  EXPECT_EQ(s2.size(), 3);
  EXPECT_TRUE(s1.empty());
}

TEST(SetTest, CopyAssignment) {
  Set<int> s1 = {1, 2, 3};
  Set<int> s2;
  s2 = s1;
  EXPECT_EQ(s1.size(), s2.size());
  EXPECT_TRUE(s2.contains(1));
  EXPECT_TRUE(s2.contains(2));
  EXPECT_TRUE(s2.contains(3));
}

TEST(SetTest, MoveAssignment) {
  Set<int> s1 = {1, 2, 3};
  Set<int> s2;
  s2 = std::move(s1);
  EXPECT_EQ(s2.size(), 3);
  EXPECT_TRUE(s1.empty());
}

TEST(SetTest, InsertDuplicate) {
  Set<int> s = {1, 2, 3};
  auto [it, inserted] = s.insert(2);
  EXPECT_FALSE(inserted);
  EXPECT_EQ(*it, 2);
  EXPECT_EQ(s.size(), 3);
}

TEST(SetTest, InsertNewElement) {
  Set<int> s = {1, 2, 3};
  auto [it, inserted] = s.insert(4);
  EXPECT_TRUE(inserted);
  EXPECT_EQ(*it, 4);
  EXPECT_EQ(s.size(), 4);
}

TEST(SetTest, Clear) {
  Set<int> s = {1, 2, 3};
  s.clear();
  EXPECT_TRUE(s.empty());
  EXPECT_EQ(s.size(), 0);
}

TEST(SetTest, IteratorBeginEnd) {
  Set<int> s = {1, 2, 3};
  auto it = s.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(it, s.end());
}

TEST(SetTest, ConstIterator) {
  const Set<int> s = {1, 2, 3};
  auto it = s.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
}

TEST(SetTest, LargeSet) {
  Set<int> s;
  const int count = 1000;
  for (int i = 0; i < count; ++i) {
    s.insert(i);
  }
  EXPECT_EQ(s.size(), count);
  for (int i = 0; i < count; ++i) {
    EXPECT_TRUE(s.contains(i));
  }
}

TEST(SetTest, StringType) {
  Set<std::string> s = {"apple", "banana", "cherry"};
  s.insert("date");
  EXPECT_EQ(s.size(), 4);
  EXPECT_TRUE(s.contains("banana"));
  EXPECT_FALSE(s.contains("grape"));
}

TEST(SetTest, SingleElementSet) {
  Set<int> s = {42};
  EXPECT_EQ(s.size(), 1);
  EXPECT_EQ(*s.begin(), 42);
  s.erase(s.begin());
  EXPECT_TRUE(s.empty());
}

TEST(SetTest, InsertPerformance) {
  Set<int> s;
  const int count = 10000;
  for (int i = 0; i < count; ++i) {
    s.insert(i);
  }
  EXPECT_EQ(s.size(), count);
}

TEST(SetTest, FindPerformance) {
  Set<int> s;
  const int count = 10000;
  for (int i = 0; i < count; ++i) {
    s.insert(i);
  }
  for (int i = 0; i < count; ++i) {
    EXPECT_TRUE(s.contains(i));
  }
}

TEST(SetTest, InsertMany) {
  Set<int> s = {10, 20};
  auto results = s.insert_many(5, 15, 25, 20);

  EXPECT_EQ(s.size(), 5);
  EXPECT_TRUE(s.contains(5));
  EXPECT_TRUE(s.contains(10));
  EXPECT_TRUE(s.contains(15));
  EXPECT_TRUE(s.contains(20));
  EXPECT_TRUE(s.contains(25));

  EXPECT_EQ(results.size(), 4);
  EXPECT_TRUE(results[0].second);
  EXPECT_TRUE(results[1].second);
  EXPECT_TRUE(results[2].second);
  EXPECT_FALSE(results[3].second);
}

TEST(SetTest, InsertManyEmpty) {
  Set<int> s;
  auto results = s.insert_many(3, 1, 4, 1, 5);

  EXPECT_EQ(s.size(), 4);
  EXPECT_TRUE(s.contains(1));
  EXPECT_TRUE(s.contains(3));
  EXPECT_TRUE(s.contains(4));
  EXPECT_TRUE(s.contains(5));

  EXPECT_EQ(results.size(), 5);
  EXPECT_TRUE(results[0].second);
  EXPECT_TRUE(results[1].second);
  EXPECT_TRUE(results[2].second);
  EXPECT_FALSE(results[3].second);
  EXPECT_TRUE(results[4].second);
}

TEST(ListTest, InsertManyBack) {
  list<int> l;
  l.insert_many_back(1, 2, 3);
  EXPECT_EQ(l.size(), 3);
  EXPECT_EQ(l.front(), 1);
  EXPECT_EQ(l.back(), 3);
}

TEST(EmptyBST, IsEmpty) {
  Btree<int, int> tree;
  EXPECT_TRUE(tree.empty());
}

TEST(EmptyBST, Size) {
  Btree<int, int> tree;
  EXPECT_EQ(tree.size(), 0);
}

TEST(EmptyBST, Get) {
  Btree<int, int> tree;
  bool thrown = false;
  try {
    tree.get(0);
  } catch (std::out_of_range &e) {
    thrown = true;
  }
  EXPECT_TRUE(thrown);
}

TEST(EmptyBST, Remove) {
  Btree<int, int> tree;
  int key = 5;
  EXPECT_FALSE(tree.remove(key));
}

TEST(EmptyBST, Add) {
  Btree<int, int> tree;
  int key = 5;
  int value = 54;
  EXPECT_TRUE(tree.add(key, value));
}

TEST(EmptyBST, AssignEmpty) {
  Btree<int, int> tree;
  Btree<int, int> tree2;
  tree = tree2;
  EXPECT_EQ(tree.size(), 0);
  EXPECT_EQ(tree2.size(), 0);
  EXPECT_TRUE(tree.empty());
}

TEST(EmptyBST, AssignFilled) {
  Btree<int, int> tree;
  Btree<int, int> tree2;
  ASSERT_TRUE(tree2.add(5, 54));
  ASSERT_TRUE(tree2.add(6, 64));
  ASSERT_TRUE(tree2.add(3, 74));
  ASSERT_TRUE(tree2.add(1, 84));
  ASSERT_TRUE(tree2.add(4, 94));
  ASSERT_EQ(tree2.size(), 5);
  tree = tree2;
  EXPECT_EQ(tree.size(), 5);
  EXPECT_FALSE(tree.empty());
}

TEST(EmptyBST, Clear) {
  Btree<int, int> tree;
  ASSERT_EQ(tree.size(), 0);
  tree.clear();
  EXPECT_EQ(tree.size(), 0);
  EXPECT_TRUE(tree.empty());
}

TEST(GeneralBST, AddSameKey) {
  Btree<int, int> tree;
  int key = 5;
  int value = 54;
  EXPECT_TRUE(tree.add(key, value));
  EXPECT_FALSE(tree.add(key, value));
  EXPECT_FALSE(tree.add(key, value * 2));
}

TEST(GeneralBST, AddSameValue) {
  Btree<int, int> tree;
  int key = 8;
  int value = 54;
  EXPECT_TRUE(tree.add(key, value));
  EXPECT_TRUE(tree.add(key * 2, value));
  EXPECT_TRUE(tree.add(key / 2, value));
}

TEST(GeneralBST, AddMany) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  EXPECT_TRUE(tree.add(key, value));
  EXPECT_TRUE(tree.add(key * 2, value * 2));
  EXPECT_TRUE(tree.add(key / 2, value / 2));
  EXPECT_TRUE(tree.add(key * 4, value * 4));
  EXPECT_TRUE(tree.add(key / 4, value / 4));
  EXPECT_TRUE(tree.add(key * 8, value * 8));
  EXPECT_TRUE(tree.add(key / 8, value / 8));
  EXPECT_TRUE(tree.add(key * 16, value * 16));
  EXPECT_TRUE(tree.add(key / 16, value / 16));
  EXPECT_EQ(tree.size(), 9);
}

TEST(GeneralBST, RemoveSingleRoot) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_EQ(tree.size(), 1);
  EXPECT_TRUE(tree.remove(key));
  EXPECT_EQ(tree.size(), 0);
}

TEST(GeneralBST, RemoveRootOnlyOneLeft) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key / 2, value / 2));
  ASSERT_EQ(tree.size(), 2);
  EXPECT_TRUE(tree.remove(key));
  EXPECT_EQ(tree.size(), 1);
}

TEST(GeneralBST, RemoveRootOnlyOneRight) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key * 2, value * 2));
  ASSERT_EQ(tree.size(), 2);
  EXPECT_TRUE(tree.remove(key));
  EXPECT_EQ(tree.size(), 1);
}

TEST(GeneralBST, RemoveRootOnlyImmediateChildren) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key * 2, value * 2));
  ASSERT_TRUE(tree.add(key / 2, value / 2));
  ASSERT_EQ(tree.size(), 3);
  EXPECT_TRUE(tree.remove(key));
  EXPECT_EQ(tree.size(), 2);
}

TEST(GeneralBST, RemoveRoot) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key * 2, value * 2));
  ASSERT_TRUE(tree.add(key / 2, value / 2));
  ASSERT_TRUE(tree.add(key * 4, value * 4));
  ASSERT_TRUE(tree.add(key / 4, value / 4));
  ASSERT_TRUE(tree.add(key * 8, value * 8));
  ASSERT_TRUE(tree.add(key / 8, value / 8));
  ASSERT_TRUE(tree.add(key * 16, value * 16));
  ASSERT_TRUE(tree.add(key / 16, value / 16));
  ASSERT_EQ(tree.size(), 9);
  EXPECT_TRUE(tree.remove(key));
  EXPECT_EQ(tree.size(), 8);
}

TEST(GeneralBST, RemoveNoChildrenLeftmost1) {
  Btree<int, int> tree;
  int key = 64;
  int value = 64;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key * 2, value * 2));
  ASSERT_TRUE(tree.add(key / 2, value / 2));
  ASSERT_EQ(tree.size(), 3);
  EXPECT_TRUE(tree.remove(key / 2));
  EXPECT_EQ(tree.size(), 2);
}

TEST(GeneralBST, RemoveNoChildrenLeftmost2) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key * 2, value * 2));
  ASSERT_TRUE(tree.add(key / 2, value / 2));
  ASSERT_TRUE(tree.add(key * 4, value * 4));
  ASSERT_TRUE(tree.add(key / 4, value / 4));
  ASSERT_EQ(tree.size(), 5);
  EXPECT_TRUE(tree.remove(key / 4));
  EXPECT_EQ(tree.size(), 4);
}

TEST(GeneralBST, RemoveNoChildrenLeftmost3) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key * 2, value * 2));
  ASSERT_TRUE(tree.add(key / 2, value / 2));
  ASSERT_TRUE(tree.add(key * 4, value * 4));
  ASSERT_TRUE(tree.add(key / 4, value / 4));
  ASSERT_TRUE(tree.add(key * 8, value * 8));
  ASSERT_TRUE(tree.add(key / 8, value / 8));
  ASSERT_TRUE(tree.add(key * 16, value * 16));
  ASSERT_TRUE(tree.add(key / 16, value / 16));
  ASSERT_EQ(tree.size(), 9);
  EXPECT_TRUE(tree.remove(key / 16));
  EXPECT_EQ(tree.size(), 8);
}

TEST(GeneralBST, RemoveNoChildrenRightmost) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key * 2, value * 2));
  ASSERT_TRUE(tree.add(key / 2, value / 2));
  ASSERT_TRUE(tree.add(key * 4, value * 4));
  ASSERT_TRUE(tree.add(key / 4, value / 4));
  ASSERT_TRUE(tree.add(key * 8, value * 8));
  ASSERT_TRUE(tree.add(key / 8, value / 8));
  ASSERT_TRUE(tree.add(key * 16, value * 16));
  ASSERT_TRUE(tree.add(key / 16, value / 16));
  ASSERT_EQ(tree.size(), 9);
  EXPECT_TRUE(tree.remove(key * 16));
  EXPECT_EQ(tree.size(), 8);
}

TEST(GeneralBST, RemoveNoChildrenNoLeft) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key * 2, value * 2));
  ASSERT_TRUE(tree.add(key / 2, value / 2));
  ASSERT_TRUE(tree.add(key * 4, value * 4));
  ASSERT_TRUE(tree.add(key / 4, value / 4));
  ASSERT_TRUE(tree.add(key * 8, value * 8));
  ASSERT_TRUE(tree.add(key / 8, value / 8));
  ASSERT_TRUE(tree.add(key * 16, value * 16));
  ASSERT_TRUE(tree.add(key / 16, value / 16));
  ASSERT_EQ(tree.size(), 9);
  EXPECT_TRUE(tree.remove(key / 8));
  EXPECT_EQ(tree.size(), 8);
}

TEST(GeneralBST, RemoveNoChildrenNoRight) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key * 2, value * 2));
  ASSERT_TRUE(tree.add(key / 2, value / 2));
  ASSERT_TRUE(tree.add(key * 4, value * 4));
  ASSERT_TRUE(tree.add(key / 4, value / 4));
  ASSERT_TRUE(tree.add(key * 8, value * 8));
  ASSERT_TRUE(tree.add(key / 8, value / 8));
  ASSERT_TRUE(tree.add(key * 16, value * 16));
  ASSERT_TRUE(tree.add(key / 16, value / 16));
  ASSERT_EQ(tree.size(), 9);
  EXPECT_TRUE(tree.remove(key * 4));
  EXPECT_EQ(tree.size(), 8);
}

TEST(GeneralBST, RemoveLeftmostLeaf) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  ASSERT_TRUE(tree.add(16, 32));
  ASSERT_TRUE(tree.add(48, 96));
  ASSERT_TRUE(tree.add(8, 16));

  EXPECT_TRUE(tree.remove(8));
  EXPECT_EQ(tree.size(), 5);
}

TEST(GeneralBST, RemoveRightmostLeaf) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  ASSERT_TRUE(tree.add(80, 160));
  ASSERT_TRUE(tree.add(112, 224));
  ASSERT_TRUE(tree.add(120, 240));

  EXPECT_TRUE(tree.remove(120));
  EXPECT_EQ(tree.size(), 5);
}

TEST(GeneralBST, RemoveMiddleLeaf) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  ASSERT_TRUE(tree.add(48, 96));
  ASSERT_TRUE(tree.add(40, 80));
  ASSERT_TRUE(tree.add(44, 88));

  EXPECT_TRUE(tree.remove(44));
  EXPECT_EQ(tree.size(), 5);
}

TEST(GeneralBST, RemoveAllCases) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  ASSERT_TRUE(tree.add(16, 32));
  ASSERT_TRUE(tree.add(48, 96));
  ASSERT_TRUE(tree.add(80, 160));
  ASSERT_TRUE(tree.add(112, 224));
  ASSERT_TRUE(tree.add(8, 16));
  ASSERT_TRUE(tree.add(120, 240));

  EXPECT_TRUE(tree.remove(8));
  EXPECT_TRUE(tree.remove(120));
  EXPECT_TRUE(tree.remove(48));
  EXPECT_TRUE(tree.remove(64));
  EXPECT_EQ(tree.size(), 5);
}

TEST(GeneralBST, RemoveNonPresent) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  ASSERT_TRUE(tree.add(16, 32));
  ASSERT_TRUE(tree.add(48, 96));
  ASSERT_TRUE(tree.add(80, 160));
  ASSERT_TRUE(tree.add(112, 224));
  ASSERT_TRUE(tree.add(8, 16));
  ASSERT_TRUE(tree.add(120, 240));

  EXPECT_FALSE(tree.remove(1000));
  EXPECT_EQ(tree.size(), 9);
}

TEST(GeneralBST, RemoveDeepestLeavesFirst) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  ASSERT_TRUE(tree.add(16, 32));
  ASSERT_TRUE(tree.add(48, 96));
  ASSERT_TRUE(tree.add(80, 160));
  ASSERT_TRUE(tree.add(112, 224));
  ASSERT_TRUE(tree.add(8, 16));
  ASSERT_TRUE(tree.add(56, 112));
  ASSERT_TRUE(tree.add(88, 176));
  ASSERT_TRUE(tree.add(120, 240));

  EXPECT_TRUE(tree.remove(8));
  EXPECT_TRUE(tree.remove(56));
  EXPECT_TRUE(tree.remove(88));
  EXPECT_TRUE(tree.remove(120));
  EXPECT_TRUE(tree.remove(16));
  EXPECT_TRUE(tree.remove(48));
  EXPECT_TRUE(tree.remove(80));
  EXPECT_TRUE(tree.remove(112));
  EXPECT_TRUE(tree.remove(32));
  EXPECT_TRUE(tree.remove(96));
  EXPECT_TRUE(tree.remove(64));
  EXPECT_TRUE(tree.empty());
  EXPECT_EQ(tree.size(), 0);
}

TEST(GeneralBST, RemoveAllByRoot) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  ASSERT_TRUE(tree.add(16, 32));
  ASSERT_TRUE(tree.add(48, 96));
  ASSERT_TRUE(tree.add(80, 160));
  ASSERT_TRUE(tree.add(112, 224));
  ASSERT_TRUE(tree.add(8, 16));
  ASSERT_TRUE(tree.add(56, 112));
  ASSERT_TRUE(tree.add(88, 176));
  ASSERT_TRUE(tree.add(120, 240));

  EXPECT_TRUE(tree.remove(64));
  EXPECT_TRUE(tree.remove(80));
  EXPECT_TRUE(tree.remove(88));
  EXPECT_TRUE(tree.remove(96));
  EXPECT_TRUE(tree.remove(112));
  EXPECT_TRUE(tree.remove(120));
  EXPECT_TRUE(tree.remove(32));
  EXPECT_TRUE(tree.remove(48));
  EXPECT_TRUE(tree.remove(56));
  EXPECT_TRUE(tree.remove(16));
  EXPECT_TRUE(tree.remove(8));
  EXPECT_TRUE(tree.empty());
  EXPECT_EQ(tree.size(), 0);
}

TEST(GeneralBST, RandomInsertAndRemove) {
  constexpr int max_sz = 1000;
  Btree<int, int> tree;

  std::set<int> unique_keys;
  std::mt19937 rng(time(nullptr));
  std::uniform_int_distribution<int> dist(1, 10000);

  while (unique_keys.size() < max_sz) {
    int key = dist(rng);
    if (unique_keys.insert(key).second) {
      ASSERT_TRUE(tree.add(key, key * 2));
    }
  }

  ASSERT_EQ(tree.size(), unique_keys.size());

  for (int key : unique_keys) {
    EXPECT_EQ(tree.get(key), key * 2);
  }

  std::vector<int> keys_to_remove(unique_keys.begin(), unique_keys.end());
  std::shuffle(keys_to_remove.begin(), keys_to_remove.end(), rng);

  for (int key : keys_to_remove) {
    EXPECT_TRUE(tree.remove(key));
  }

  EXPECT_TRUE(tree.empty());
}

TEST(GeneralBST, AssignEmpty) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.add(5, 54));
  ASSERT_TRUE(tree.add(6, 64));
  ASSERT_TRUE(tree.add(3, 74));
  ASSERT_TRUE(tree.add(1, 84));
  ASSERT_TRUE(tree.add(4, 94));
  ASSERT_EQ(tree.size(), 5);
  Btree<int, int> tree2;
  tree = tree2;
  EXPECT_EQ(tree.size(), 0);
  EXPECT_EQ(tree2.size(), 0);
  EXPECT_TRUE(tree.empty());
}

TEST(GeneralBST, AssignFilled) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.add(5, 54));
  ASSERT_TRUE(tree.add(6, 64));
  ASSERT_TRUE(tree.add(3, 74));
  ASSERT_EQ(tree.size(), 3);
  Btree<int, int> tree2;
  ASSERT_TRUE(tree2.add(5, 54));
  ASSERT_TRUE(tree2.add(6, 64));
  ASSERT_TRUE(tree2.add(3, 74));
  ASSERT_TRUE(tree2.add(1, 84));
  ASSERT_TRUE(tree2.add(4, 94));
  ASSERT_EQ(tree2.size(), 5);
  tree = tree2;
  EXPECT_EQ(tree.size(), 5);
  EXPECT_FALSE(tree.empty());
}

TEST(GeneralBST, Clear) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.add(5, 54));
  ASSERT_TRUE(tree.add(6, 64));
  ASSERT_TRUE(tree.add(3, 74));
  ASSERT_EQ(tree.size(), 3);
  tree.clear();
  EXPECT_EQ(tree.size(), 0);
  EXPECT_TRUE(tree.empty());
}

TEST(Copy, Empty) {
  Btree<int, int> tree1;
  Btree<int, int> tree2(tree1);
  EXPECT_EQ(tree2.size(), tree1.size());
  EXPECT_EQ(tree2.empty(), tree1.empty());
}

TEST(Copy, One) {
  Btree<int, int> tree1;
  ASSERT_TRUE(tree1.add(5, 10));
  Btree<int, int> tree2(tree1);
  EXPECT_EQ(tree2.size(), tree1.size());
  EXPECT_EQ(tree2.empty(), tree1.empty());
  EXPECT_EQ(tree2.get(5), tree1.get(5));
}

TEST(Copy, Big) {
  constexpr int max_sz1 = 100;
  constexpr int max_key = 150;

  Btree<int, int> tree1;

  std::set<int> used_keys;

  std::mt19937 rng(42);
  std::uniform_int_distribution<int> dist_key(1, max_key);
  std::uniform_int_distribution<int> dist_val(1, 1000);

  while (tree1.size() < max_sz1) {
    int key = dist_key(rng);
    int value = dist_val(rng);
    if (tree1.add(key, value)) used_keys.insert(key);
  }

  Btree<int, int> tree2(tree1);

  for (std::set<int>::const_iterator it = used_keys.begin();
       it != used_keys.end(); ++it) {
    int key = *it;
    EXPECT_EQ(tree1.get(key), tree1.get(key));
  }

  EXPECT_EQ(tree2.size(), tree1.size());
  EXPECT_EQ(tree2.empty(), tree1.empty());
}

TEST(Iterators, DefaultIterators) {
  Btree<int, int> tree;
  Btree<int, int>::Iterator begin = tree.begin();
  Btree<int, int>::Iterator end = tree.end();
  EXPECT_TRUE(begin == end);
  EXPECT_FALSE(begin != end);

  bool catched = false;
  try {
    *begin;
  } catch (std::exception &e) {
    catched = true;
  }
  EXPECT_TRUE(catched);

  catched = false;
  try {
    begin.key();
  } catch (std::exception &e) {
    catched = true;
  }
  EXPECT_TRUE(catched);
}

TEST(Iterators, IteratorSmallTree) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  Btree<int, int>::Iterator begin = tree.begin();
  ASSERT_EQ(begin.key(), 32);
  ASSERT_EQ(*begin, 64);
  ++begin;
  ASSERT_EQ(begin.key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.key(), 96);
  ASSERT_EQ(*begin, 192);
  ++begin;
  EXPECT_TRUE(begin == tree.end());
}

TEST(Iterators, IteratorSmallTreeGetBack) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  Btree<int, int>::Iterator begin = tree.begin();
  ASSERT_EQ(begin.key(), 32);
  ASSERT_EQ(*begin, 64);
  ++begin;
  ASSERT_EQ(begin.key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.key(), 96);
  ASSERT_EQ(*begin, 192);
  --begin;
  ASSERT_EQ(begin.key(), 64);
  ASSERT_EQ(*begin, 128);
  --begin;
  ASSERT_EQ(begin.key(), 32);
  ASSERT_EQ(*begin, 64);
  EXPECT_FALSE(begin == tree.end());
}

TEST(Iterators, IteratorSmallTreeGetBackInfinity) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  Btree<int, int>::Iterator begin = tree.begin();
  ASSERT_EQ(begin.key(), 32);
  ASSERT_EQ(*begin, 64);
  ++begin;
  ASSERT_EQ(begin.key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.key(), 96);
  ASSERT_EQ(*begin, 192);
  --begin;
  --begin;
  --begin;
  --begin;
  --begin;
  --begin;
  EXPECT_EQ(begin.key(), 32);
  EXPECT_EQ(*begin, 64);
  EXPECT_FALSE(begin == tree.end());
  ++begin;
  EXPECT_EQ(begin.key(), 64);
  EXPECT_EQ(*begin, 128);
  EXPECT_FALSE(begin == tree.end());
}

TEST(Iterators, IteratorDifferentTrees) {
  Btree<int, int> tree1;
  ASSERT_TRUE(tree1.add(64, 128));
  ASSERT_TRUE(tree1.add(32, 64));
  ASSERT_TRUE(tree1.add(96, 192));
  Btree<int, int>::Iterator begin1 = tree1.begin();

  Btree<int, int> tree2;
  ASSERT_TRUE(tree2.add(64, 128));
  ASSERT_TRUE(tree2.add(32, 64));
  ASSERT_TRUE(tree2.add(96, 192));
  Btree<int, int>::Iterator begin2 = tree2.begin();

  EXPECT_FALSE(begin1 == begin2);
  EXPECT_TRUE(begin1 != begin2);
}

TEST(Iterators, IteratorDifferentNodes) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  Btree<int, int>::Iterator it1 = tree.begin();
  Btree<int, int>::Iterator it2 = tree.begin();
  Btree<int, int>::Iterator it_temp = it2++;

  EXPECT_TRUE(it1 == it_temp);
  EXPECT_FALSE(it1 == it2);
}

TEST(ReverseIterators, DefaultIterators) {
  Btree<int, int> tree;
  Btree<int, int>::ReverseIterator begin = tree.rbegin();
  Btree<int, int>::ReverseIterator end = tree.rend();
  EXPECT_TRUE(begin == end);
  EXPECT_FALSE(begin != end);

  bool catched = false;
  try {
    *begin;
  } catch (std::exception &e) {
    catched = true;
  }
  EXPECT_TRUE(catched);

  catched = false;
  try {
    begin.key();
  } catch (std::exception &e) {
    catched = true;
  }
  EXPECT_TRUE(catched);
}

TEST(ReverseIterators, IteratorSmallTree) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  Btree<int, int>::ReverseIterator begin = tree.rbegin();
  ASSERT_EQ(begin.key(), 96);
  ASSERT_EQ(*begin, 192);
  ++begin;
  ASSERT_EQ(begin.key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.key(), 32);
  ASSERT_EQ(*begin, 64);
  ++begin;
  EXPECT_TRUE(begin == tree.rend());
}

TEST(ReverseIterators, IteratorSmallTreeGetBack) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  Btree<int, int>::ReverseIterator begin = tree.rbegin();
  ASSERT_EQ(begin.key(), 96);
  ASSERT_EQ(*begin, 192);
  ++begin;
  ASSERT_EQ(begin.key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.key(), 32);
  ASSERT_EQ(*begin, 64);
  --begin;
  ASSERT_EQ(begin.key(), 64);
  ASSERT_EQ(*begin, 128);
  --begin;
  ASSERT_EQ(begin.key(), 96);
  ASSERT_EQ(*begin, 192);
  EXPECT_FALSE(begin == tree.rend());
}

TEST(ReverseIterators, IteratorSmallTreeGetBackInfinity) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  Btree<int, int>::ReverseIterator begin = tree.rbegin();
  ASSERT_EQ(begin.key(), 96);
  ASSERT_EQ(*begin, 192);
  ++begin;
  ASSERT_EQ(begin.key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.key(), 32);
  ASSERT_EQ(*begin, 64);
  --begin;
  --begin;
  --begin;
  --begin;
  --begin;
  --begin;
  EXPECT_EQ(begin.key(), 96);
  EXPECT_EQ(*begin, 192);
  EXPECT_FALSE(begin == tree.rend());
  ++begin;
  EXPECT_EQ(begin.key(), 64);
  EXPECT_EQ(*begin, 128);
  EXPECT_FALSE(begin == tree.rend());
}

TEST(ReverseIterators, IteratorDifferentTrees) {
  Btree<int, int> tree1;
  ASSERT_TRUE(tree1.add(64, 128));
  ASSERT_TRUE(tree1.add(32, 64));
  ASSERT_TRUE(tree1.add(96, 192));
  Btree<int, int>::ReverseIterator begin1 = tree1.rbegin();

  Btree<int, int> tree2;
  ASSERT_TRUE(tree2.add(64, 128));
  ASSERT_TRUE(tree2.add(32, 64));
  ASSERT_TRUE(tree2.add(96, 192));
  Btree<int, int>::ReverseIterator begin2 = tree2.rbegin();

  EXPECT_FALSE(begin1 == begin2);
  EXPECT_TRUE(begin1 != begin2);
}

TEST(ReverseIterators, IteratorDifferentNodes) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  Btree<int, int>::ReverseIterator it1 = tree.rbegin();
  Btree<int, int>::ReverseIterator it2 = tree.rbegin();
  Btree<int, int>::ReverseIterator it_temp = it2++;

  EXPECT_TRUE(it1 == it_temp);
  EXPECT_FALSE(it1 == it2);
}
// RBTREE
TEST(EmptyRB, IsEmpty) {
  RBtree<int, int> tree;
  EXPECT_TRUE(tree.empty());
}

TEST(EmptyRB, Size) {
  RBtree<int, int> tree;
  EXPECT_EQ(tree.size(), 0);
}

TEST(EmptyRB, Get) {
  RBtree<int, int> tree;
  bool thrown = false;
  try {
    tree.get(0);
  } catch (std::out_of_range &e) {
    thrown = true;
  }
  EXPECT_TRUE(thrown);
}

TEST(EmptyRB, Remove) {
  RBtree<int, int> tree;
  int key = 5;
  EXPECT_FALSE(tree.remove(key));
}

TEST(EmptyRB, Add) {
  RBtree<int, int> tree;
  int key = 5;
  int value = 54;
  EXPECT_TRUE(tree.add(key, value));
}

TEST(EmptyRB, AssignEmpty) {
  RBtree<int, int> tree;
  RBtree<int, int> tree2;
  tree = tree2;
  EXPECT_EQ(tree.size(), 0);
  EXPECT_EQ(tree2.size(), 0);
  EXPECT_TRUE(tree.empty());
}

TEST(EmptyRB, AssignFilled) {
  RBtree<int, int> tree;
  RBtree<int, int> tree2;
  ASSERT_TRUE(tree2.add(5, 54));
  ASSERT_TRUE(tree2.add(6, 64));
  ASSERT_TRUE(tree2.add(3, 74));
  ASSERT_TRUE(tree2.add(1, 84));
  ASSERT_TRUE(tree2.add(4, 94));
  ASSERT_EQ(tree2.size(), 5);
  tree = tree2;
  EXPECT_EQ(tree.size(), 5);
  EXPECT_FALSE(tree.empty());
}

TEST(EmptyRB, Clear) {
  RBtree<int, int> tree;
  ASSERT_EQ(tree.size(), 0);
  tree.clear();
  EXPECT_EQ(tree.size(), 0);
  EXPECT_TRUE(tree.empty());
}

TEST(GeneralRB, AddSameKey) {
  RBtree<int, int> tree;
  int key = 5;
  int value = 54;
  EXPECT_TRUE(tree.add(key, value));
  EXPECT_FALSE(tree.add(key, value));
  EXPECT_FALSE(tree.add(key, value * 2));
}

TEST(GeneralRB, AddSameValue) {
  RBtree<int, int> tree;
  int key = 8;
  int value = 54;
  EXPECT_TRUE(tree.add(key, value));
  EXPECT_TRUE(tree.add(key * 2, value));
  EXPECT_TRUE(tree.add(key / 2, value));
}

TEST(GeneralRB, AddMany) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  EXPECT_TRUE(tree.add(key, value));
  EXPECT_TRUE(tree.add(key * 2, value * 2));
  EXPECT_TRUE(tree.add(key / 2, value / 2));
  EXPECT_TRUE(tree.add(key * 4, value * 4));
  EXPECT_TRUE(tree.add(key / 4, value / 4));
  EXPECT_TRUE(tree.add(key * 8, value * 8));
  EXPECT_TRUE(tree.add(key / 8, value / 8));
  EXPECT_TRUE(tree.add(key * 16, value * 16));
  EXPECT_TRUE(tree.add(key / 16, value / 16));
  EXPECT_EQ(tree.size(), 9);
}

TEST(GeneralRB, RemoveSingleRoot) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_EQ(tree.size(), 1);
  EXPECT_TRUE(tree.remove(key));
  EXPECT_EQ(tree.size(), 0);
}

TEST(GeneralRB, RemoveRootOnlyOneLeft) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key / 2, value / 2));
  ASSERT_EQ(tree.size(), 2);
  // tree.Print();
  EXPECT_TRUE(tree.remove(key));
  EXPECT_EQ(tree.size(), 1);
  // tree.Print();
}

TEST(GeneralRB, RemoveRootOnlyOneRight) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key * 2, value * 2));
  ASSERT_EQ(tree.size(), 2);
  // tree.Print();
  EXPECT_TRUE(tree.remove(key));
  EXPECT_EQ(tree.size(), 1);
  // tree.Print();
}

TEST(GeneralRB, RemoveRootOnlyImmediateChildren) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key * 2, value * 2));
  ASSERT_TRUE(tree.add(key / 2, value / 2));
  ASSERT_EQ(tree.size(), 3);
  // tree.Print();
  EXPECT_TRUE(tree.remove(key));
  EXPECT_EQ(tree.size(), 2);
  // tree.Print();
}

TEST(GeneralRB, RemoveRoot) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key * 2, value * 2));
  ASSERT_TRUE(tree.add(key / 2, value / 2));
  ASSERT_TRUE(tree.add(key * 4, value * 4));
  ASSERT_TRUE(tree.add(key / 4, value / 4));
  ASSERT_TRUE(tree.add(key * 8, value * 8));
  ASSERT_TRUE(tree.add(key / 8, value / 8));
  ASSERT_TRUE(tree.add(key * 16, value * 16));
  ASSERT_TRUE(tree.add(key / 16, value / 16));
  ASSERT_EQ(tree.size(), 9);
  // tree.Print();
  EXPECT_TRUE(tree.remove(key));
  EXPECT_EQ(tree.size(), 8);
  // tree.Print();
}

TEST(GeneralRB, RemoveNoChildrenLeftmost1) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 64;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key * 2, value * 2));
  ASSERT_TRUE(tree.add(key / 2, value / 2));
  ASSERT_EQ(tree.size(), 3);
  // tree.Print();
  EXPECT_TRUE(tree.remove(key / 2));
  EXPECT_EQ(tree.size(), 2);
  // tree.Print();
}

TEST(GeneralRB, RemoveNoChildrenLeftmost2) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key * 2, value * 2));
  ASSERT_TRUE(tree.add(key / 2, value / 2));
  ASSERT_TRUE(tree.add(key * 4, value * 4));
  ASSERT_TRUE(tree.add(key / 4, value / 4));
  ASSERT_EQ(tree.size(), 5);
  // tree.Print();
  EXPECT_TRUE(tree.remove(key / 4));
  EXPECT_EQ(tree.size(), 4);
  // tree.Print();
}

TEST(GeneralRB, RemoveNoChildrenLeftmost3) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key * 2, value * 2));
  ASSERT_TRUE(tree.add(key / 2, value / 2));
  ASSERT_TRUE(tree.add(key * 4, value * 4));
  ASSERT_TRUE(tree.add(key / 4, value / 4));
  ASSERT_TRUE(tree.add(key * 8, value * 8));
  ASSERT_TRUE(tree.add(key / 8, value / 8));
  ASSERT_TRUE(tree.add(key * 16, value * 16));
  ASSERT_TRUE(tree.add(key / 16, value / 16));
  ASSERT_EQ(tree.size(), 9);
  // tree.Print();
  EXPECT_TRUE(tree.remove(key / 16));
  EXPECT_EQ(tree.size(), 8);
  // tree.Print();
}

TEST(GeneralRB, RemoveNoChildrenRightmost) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key * 2, value * 2));
  ASSERT_TRUE(tree.add(key / 2, value / 2));
  ASSERT_TRUE(tree.add(key * 4, value * 4));
  ASSERT_TRUE(tree.add(key / 4, value / 4));
  ASSERT_TRUE(tree.add(key * 8, value * 8));
  ASSERT_TRUE(tree.add(key / 8, value / 8));
  ASSERT_TRUE(tree.add(key * 16, value * 16));
  ASSERT_TRUE(tree.add(key / 16, value / 16));
  ASSERT_EQ(tree.size(), 9);
  // tree.Print();
  EXPECT_TRUE(tree.remove(key * 16));
  EXPECT_EQ(tree.size(), 8);
  // tree.Print();
}

TEST(GeneralRB, RemoveNoChildrenNoLeft) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key * 2, value * 2));
  ASSERT_TRUE(tree.add(key / 2, value / 2));
  ASSERT_TRUE(tree.add(key * 4, value * 4));
  ASSERT_TRUE(tree.add(key / 4, value / 4));
  ASSERT_TRUE(tree.add(key * 8, value * 8));
  ASSERT_TRUE(tree.add(key / 8, value / 8));
  ASSERT_TRUE(tree.add(key * 16, value * 16));
  ASSERT_TRUE(tree.add(key / 16, value / 16));
  ASSERT_EQ(tree.size(), 9);
  // tree.Print();
  EXPECT_TRUE(tree.remove(key / 8));
  EXPECT_EQ(tree.size(), 8);
  // tree.Print();
}

TEST(GeneralRB, RemoveNoChildrenNoRight) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.add(key, value));
  ASSERT_TRUE(tree.add(key * 2, value * 2));
  ASSERT_TRUE(tree.add(key / 2, value / 2));
  ASSERT_TRUE(tree.add(key * 4, value * 4));
  ASSERT_TRUE(tree.add(key / 4, value / 4));
  ASSERT_TRUE(tree.add(key * 8, value * 8));
  ASSERT_TRUE(tree.add(key / 8, value / 8));
  ASSERT_TRUE(tree.add(key * 16, value * 16));
  ASSERT_TRUE(tree.add(key / 16, value / 16));
  ASSERT_EQ(tree.size(), 9);
  // tree.Print();
  EXPECT_TRUE(tree.remove(key * 4));
  EXPECT_EQ(tree.size(), 8);
  // tree.Print();
}

TEST(GeneralRB, RemoveLeftmostLeaf) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  ASSERT_TRUE(tree.add(16, 32));
  ASSERT_TRUE(tree.add(48, 96));
  ASSERT_TRUE(tree.add(8, 16));
  // tree.Print();
  EXPECT_TRUE(tree.remove(8));
  EXPECT_EQ(tree.size(), 5);
  // tree.Print();
}

TEST(GeneralRB, RemoveRightmostLeaf) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  ASSERT_TRUE(tree.add(80, 160));
  ASSERT_TRUE(tree.add(112, 224));
  ASSERT_TRUE(tree.add(120, 240));
  // tree.Print();
  EXPECT_TRUE(tree.remove(120));
  EXPECT_EQ(tree.size(), 5);
  // tree.Print();
}

TEST(GeneralRB, RemoveMiddleLeaf) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  ASSERT_TRUE(tree.add(48, 96));
  ASSERT_TRUE(tree.add(40, 80));
  ASSERT_TRUE(tree.add(44, 88));
  // tree.Print();
  EXPECT_TRUE(tree.remove(44));
  EXPECT_EQ(tree.size(), 5);
  // tree.Print();
}

TEST(GeneralRB, RemoveAllCases) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  ASSERT_TRUE(tree.add(16, 32));
  ASSERT_TRUE(tree.add(48, 96));
  ASSERT_TRUE(tree.add(80, 160));
  ASSERT_TRUE(tree.add(112, 224));
  ASSERT_TRUE(tree.add(8, 16));
  ASSERT_TRUE(tree.add(120, 240));
  // tree.Print();
  EXPECT_TRUE(tree.remove(8));
  EXPECT_TRUE(tree.remove(120));
  EXPECT_TRUE(tree.remove(48));
  EXPECT_TRUE(tree.remove(64));
  EXPECT_EQ(tree.size(), 5);
  // tree.Print();
}

TEST(GeneralRB, RemoveNonPresent) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  ASSERT_TRUE(tree.add(16, 32));
  ASSERT_TRUE(tree.add(48, 96));
  ASSERT_TRUE(tree.add(80, 160));
  ASSERT_TRUE(tree.add(112, 224));
  ASSERT_TRUE(tree.add(8, 16));
  ASSERT_TRUE(tree.add(120, 240));
  // tree.Print();
  EXPECT_FALSE(tree.remove(1000));
  EXPECT_EQ(tree.size(), 9);
  // tree.Print();
}

TEST(GeneralRB, RemoveDeepestLeavesFirst) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  ASSERT_TRUE(tree.add(16, 32));
  ASSERT_TRUE(tree.add(48, 96));
  ASSERT_TRUE(tree.add(80, 160));
  ASSERT_TRUE(tree.add(112, 224));
  ASSERT_TRUE(tree.add(8, 16));
  ASSERT_TRUE(tree.add(56, 112));
  ASSERT_TRUE(tree.add(88, 176));
  ASSERT_TRUE(tree.add(120, 240));
  // tree.Print();
  EXPECT_TRUE(tree.remove(8));
  EXPECT_TRUE(tree.remove(56));
  EXPECT_TRUE(tree.remove(88));
  EXPECT_TRUE(tree.remove(120));
  EXPECT_TRUE(tree.remove(16));
  EXPECT_TRUE(tree.remove(48));
  EXPECT_TRUE(tree.remove(80));
  EXPECT_TRUE(tree.remove(112));
  EXPECT_TRUE(tree.remove(32));
  EXPECT_TRUE(tree.remove(96));
  EXPECT_TRUE(tree.remove(64));
  EXPECT_TRUE(tree.empty());
  EXPECT_EQ(tree.size(), 0);
}

TEST(GeneralRB, RemoveAllByRoot) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  ASSERT_TRUE(tree.add(16, 32));
  ASSERT_TRUE(tree.add(48, 96));
  ASSERT_TRUE(tree.add(80, 160));
  ASSERT_TRUE(tree.add(112, 224));
  ASSERT_TRUE(tree.add(8, 16));
  ASSERT_TRUE(tree.add(56, 112));
  ASSERT_TRUE(tree.add(88, 176));
  ASSERT_TRUE(tree.add(120, 240));
  // tree.Print();
  EXPECT_TRUE(tree.remove(64));
  EXPECT_TRUE(tree.remove(80));
  EXPECT_TRUE(tree.remove(88));
  EXPECT_TRUE(tree.remove(96));
  EXPECT_TRUE(tree.remove(112));
  EXPECT_TRUE(tree.remove(120));
  EXPECT_TRUE(tree.remove(32));
  EXPECT_TRUE(tree.remove(48));
  EXPECT_TRUE(tree.remove(56));
  EXPECT_TRUE(tree.remove(16));
  EXPECT_TRUE(tree.remove(8));
  EXPECT_TRUE(tree.empty());
  EXPECT_EQ(tree.size(), 0);
}

TEST(GeneralRB, Remove1) {
  RBtree<int, int> tree;
  // ASSERT_TRUE(tree.Add(14, 14));
  // ASSERT_TRUE(tree.Add(11, 11));
  // ASSERT_TRUE(tree.Add(69, 69));
  // ASSERT_TRUE(tree.Add(3, 3));
  // ASSERT_TRUE(tree.Add(50, 50));
  // ASSERT_TRUE(tree.Add(12, 12));
  // ASSERT_TRUE(tree.Add(82, 82));
  // ASSERT_TRUE(tree.Add(1, 1));
  // ASSERT_TRUE(tree.Add(77, 77));
  // ASSERT_TRUE(tree.Add(4, 4));
  ASSERT_TRUE(tree.add(1, 1));
  ASSERT_TRUE(tree.add(11, 11));
  ASSERT_TRUE(tree.add(12, 12));
  ASSERT_TRUE(tree.add(69, 69));
  ASSERT_TRUE(tree.add(4, 4));
  ASSERT_TRUE(tree.add(14, 14));
  ASSERT_TRUE(tree.add(82, 82));
  ASSERT_TRUE(tree.add(50, 50));
  ASSERT_TRUE(tree.add(77, 77));
  ASSERT_TRUE(tree.add(3, 3));
  // tree.Print();
  EXPECT_TRUE(tree.remove(1));
  // tree.Print();
  EXPECT_TRUE(tree.remove(11));
  // tree.Print();
  EXPECT_TRUE(tree.remove(12));
  // tree.Print();
  EXPECT_TRUE(tree.remove(69));
  // tree.Print();
  EXPECT_TRUE(tree.remove(4));
  // tree.Print();
  EXPECT_TRUE(tree.remove(14));
  // tree.Print();
  EXPECT_TRUE(tree.remove(82));
  // tree.Print();
  EXPECT_TRUE(tree.remove(50));
  // tree.Print();
  EXPECT_TRUE(tree.remove(77));
  // tree.Print();
  EXPECT_TRUE(tree.remove(3));
  // tree.Print();
  EXPECT_EQ(tree.size(), 0);
  EXPECT_TRUE(tree.empty());
}

TEST(GeneralRB, RandomInsertAndRemove) {
  constexpr int max_sz = 1000;
  RBtree<int, int> tree;

  std::set<int> unique_keys;
  std::mt19937 rng(time(nullptr));
  std::uniform_int_distribution<int> dist(1, 10000);

  while (unique_keys.size() < max_sz) {
    int key = dist(rng);
    if (unique_keys.insert(key).second) {
      ASSERT_TRUE(tree.add(key, key * 2));
      // tree.Print();
      // std::cout << "==========\n";
    }
  }

  ASSERT_EQ(tree.size(), unique_keys.size());

  for (int key : unique_keys) {
    EXPECT_EQ(tree.get(key), key * 2);
  }

  std::vector<int> keys_to_remove(unique_keys.begin(), unique_keys.end());
  std::shuffle(keys_to_remove.begin(), keys_to_remove.end(), rng);

  // std::cout << "Removing keys:\n";
  for (int key : keys_to_remove) {
    // std::cout << "key: " << key << std::endl;
    EXPECT_TRUE(tree.remove(key));
    // tree.Print();
    // std::cout << "==========" << std::endl;
  }

  EXPECT_TRUE(tree.empty());
}

TEST(GeneralRB, AssignEmpty) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.add(5, 54));
  ASSERT_TRUE(tree.add(6, 64));
  ASSERT_TRUE(tree.add(3, 74));
  ASSERT_TRUE(tree.add(1, 84));
  ASSERT_TRUE(tree.add(4, 94));
  ASSERT_EQ(tree.size(), 5);
  RBtree<int, int> tree2;
  tree = tree2;
  EXPECT_EQ(tree.size(), 0);
  EXPECT_EQ(tree2.size(), 0);
  EXPECT_TRUE(tree.empty());
}

TEST(GeneralRB, AssignFilled) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.add(5, 54));
  ASSERT_TRUE(tree.add(6, 64));
  ASSERT_TRUE(tree.add(3, 74));
  ASSERT_EQ(tree.size(), 3);
  RBtree<int, int> tree2;
  ASSERT_TRUE(tree2.add(5, 54));
  ASSERT_TRUE(tree2.add(6, 64));
  ASSERT_TRUE(tree2.add(3, 74));
  ASSERT_TRUE(tree2.add(1, 84));
  ASSERT_TRUE(tree2.add(4, 94));
  ASSERT_EQ(tree2.size(), 5);
  tree = tree2;
  EXPECT_EQ(tree.size(), 5);
  EXPECT_FALSE(tree.empty());
}

TEST(GeneralRB, Clear) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.add(5, 54));
  ASSERT_TRUE(tree.add(6, 64));
  ASSERT_TRUE(tree.add(3, 74));
  ASSERT_EQ(tree.size(), 3);
  tree.clear();
  EXPECT_EQ(tree.size(), 0);
  EXPECT_TRUE(tree.empty());
}

TEST(CopyRB, Empty) {
  RBtree<int, int> tree1;
  RBtree<int, int> tree2(tree1);
  EXPECT_EQ(tree2.size(), tree1.size());
  EXPECT_EQ(tree2.empty(), tree1.empty());
}

TEST(CopyRB, One) {
  RBtree<int, int> tree1;
  ASSERT_TRUE(tree1.add(5, 10));
  RBtree<int, int> tree2(tree1);
  EXPECT_EQ(tree2.size(), tree1.size());
  EXPECT_EQ(tree2.empty(), tree1.empty());
  EXPECT_EQ(tree2.get(5), tree1.get(5));
}

TEST(CopyRB, Big) {
  constexpr int max_sz1 = 100;
  constexpr int max_key = 150;

  RBtree<int, int> tree1;

  std::set<int> used_keys;

  std::mt19937 rng(42);
  std::uniform_int_distribution<int> dist_key(1, max_key);
  std::uniform_int_distribution<int> dist_val(1, 1000);

  while (tree1.size() < max_sz1) {
    int key = dist_key(rng);
    int value = dist_val(rng);
    if (tree1.add(key, value)) used_keys.insert(key);
  }

  RBtree<int, int> tree2(tree1);

  for (std::set<int>::const_iterator it = used_keys.begin();
       it != used_keys.end(); ++it) {
    int key = *it;
    EXPECT_EQ(tree1.get(key), tree1.get(key));
  }

  EXPECT_EQ(tree2.size(), tree1.size());
  EXPECT_EQ(tree2.empty(), tree1.empty());
}

TEST(IteratorsRB, DefaultIterators) {
  RBtree<int, int> tree;
  RBtree<int, int>::Iterator begin = tree.begin();
  RBtree<int, int>::Iterator end = tree.end();
  EXPECT_TRUE(begin == end);
  EXPECT_FALSE(begin != end);

  bool catched = false;
  try {
    *begin;
  } catch (std::exception &e) {
    catched = true;
  }
  EXPECT_TRUE(catched);

  catched = false;
  try {
    begin.key();
  } catch (std::exception &e) {
    catched = true;
  }
  EXPECT_TRUE(catched);
}

TEST(IteratorsRB, IteratorSmallTree) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  RBtree<int, int>::Iterator begin = tree.begin();
  ASSERT_EQ(begin.key(), 32);
  ASSERT_EQ(*begin, 64);
  ++begin;
  ASSERT_EQ(begin.key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.key(), 96);
  ASSERT_EQ(*begin, 192);
  ++begin;
  EXPECT_TRUE(begin == tree.end());
}

TEST(IteratorsRB, IteratorSmallTreeGetBack) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  RBtree<int, int>::Iterator begin = tree.begin();
  ASSERT_EQ(begin.key(), 32);
  ASSERT_EQ(*begin, 64);
  ++begin;
  ASSERT_EQ(begin.key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.key(), 96);
  ASSERT_EQ(*begin, 192);
  --begin;
  ASSERT_EQ(begin.key(), 64);
  ASSERT_EQ(*begin, 128);
  --begin;
  ASSERT_EQ(begin.key(), 32);
  ASSERT_EQ(*begin, 64);
  EXPECT_FALSE(begin == tree.end());
}

TEST(IteratorsRB, IteratorSmallTreeGetBackInfinity) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  RBtree<int, int>::Iterator begin = tree.begin();
  ASSERT_EQ(begin.key(), 32);
  ASSERT_EQ(*begin, 64);
  ++begin;
  ASSERT_EQ(begin.key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.key(), 96);
  ASSERT_EQ(*begin, 192);
  --begin;
  --begin;
  --begin;
  --begin;
  --begin;
  --begin;
  EXPECT_EQ(begin.key(), 32);
  EXPECT_EQ(*begin, 64);
  EXPECT_FALSE(begin == tree.end());
  ++begin;
  EXPECT_EQ(begin.key(), 64);
  EXPECT_EQ(*begin, 128);
  EXPECT_FALSE(begin == tree.end());
}

TEST(IteratorsRB, IteratorDifferentTrees) {
  RBtree<int, int> tree1;
  ASSERT_TRUE(tree1.add(64, 128));
  ASSERT_TRUE(tree1.add(32, 64));
  ASSERT_TRUE(tree1.add(96, 192));
  RBtree<int, int>::Iterator begin1 = tree1.begin();

  RBtree<int, int> tree2;
  ASSERT_TRUE(tree2.add(64, 128));
  ASSERT_TRUE(tree2.add(32, 64));
  ASSERT_TRUE(tree2.add(96, 192));
  RBtree<int, int>::Iterator begin2 = tree2.begin();

  EXPECT_FALSE(begin1 == begin2);
  EXPECT_TRUE(begin1 != begin2);
}

TEST(IteratorsRB, IteratorDifferentNodes) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  RBtree<int, int>::Iterator it1 = tree.begin();
  RBtree<int, int>::Iterator it2 = tree.begin();
  RBtree<int, int>::Iterator it_temp = it2++;

  EXPECT_TRUE(it1 == it_temp);
  EXPECT_FALSE(it1 == it2);
}

TEST(ReverseIteratorsRB, DefaultIterators) {
  RBtree<int, int> tree;
  RBtree<int, int>::ReverseIterator begin = tree.rbegin();
  RBtree<int, int>::ReverseIterator end = tree.rend();
  EXPECT_TRUE(begin == end);
  EXPECT_FALSE(begin != end);

  bool catched = false;
  try {
    *begin;
  } catch (std::exception &e) {
    catched = true;
  }
  EXPECT_TRUE(catched);

  catched = false;
  try {
    begin.key();
  } catch (std::exception &e) {
    catched = true;
  }
  EXPECT_TRUE(catched);
}

TEST(ReverseIteratorsRB, IteratorSmallTree) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  RBtree<int, int>::ReverseIterator begin = tree.rbegin();
  ASSERT_EQ(begin.key(), 96);
  ASSERT_EQ(*begin, 192);
  ++begin;
  ASSERT_EQ(begin.key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.key(), 32);
  ASSERT_EQ(*begin, 64);
  ++begin;
  EXPECT_TRUE(begin == tree.rend());
}

TEST(ReverseIteratorsRB, IteratorSmallTreeGetBack) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  RBtree<int, int>::ReverseIterator begin = tree.rbegin();
  ASSERT_EQ(begin.key(), 96);
  ASSERT_EQ(*begin, 192);
  ++begin;
  ASSERT_EQ(begin.key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.key(), 32);
  ASSERT_EQ(*begin, 64);
  --begin;
  ASSERT_EQ(begin.key(), 64);
  ASSERT_EQ(*begin, 128);
  --begin;
  ASSERT_EQ(begin.key(), 96);
  ASSERT_EQ(*begin, 192);
  EXPECT_FALSE(begin == tree.rend());
}

TEST(ReverseIteratorsRB, IteratorSmallTreeGetBackInfinity) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  RBtree<int, int>::ReverseIterator begin = tree.rbegin();
  ASSERT_EQ(begin.key(), 96);
  ASSERT_EQ(*begin, 192);
  ++begin;
  ASSERT_EQ(begin.key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.key(), 32);
  ASSERT_EQ(*begin, 64);
  --begin;
  --begin;
  --begin;
  --begin;
  --begin;
  --begin;
  EXPECT_EQ(begin.key(), 96);
  EXPECT_EQ(*begin, 192);
  EXPECT_FALSE(begin == tree.rend());
  ++begin;
  EXPECT_EQ(begin.key(), 64);
  EXPECT_EQ(*begin, 128);
  EXPECT_FALSE(begin == tree.rend());
}

TEST(ReverseIteratorsRB, IteratorDifferentTrees) {
  RBtree<int, int> tree1;
  ASSERT_TRUE(tree1.add(64, 128));
  ASSERT_TRUE(tree1.add(32, 64));
  ASSERT_TRUE(tree1.add(96, 192));
  RBtree<int, int>::ReverseIterator begin1 = tree1.rbegin();

  RBtree<int, int> tree2;
  ASSERT_TRUE(tree2.add(64, 128));
  ASSERT_TRUE(tree2.add(32, 64));
  ASSERT_TRUE(tree2.add(96, 192));
  RBtree<int, int>::ReverseIterator begin2 = tree2.rbegin();

  EXPECT_FALSE(begin1 == begin2);
  EXPECT_TRUE(begin1 != begin2);
}

TEST(ReverseIteratorsRB, IteratorDifferentNodes) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.add(64, 128));
  ASSERT_TRUE(tree.add(32, 64));
  ASSERT_TRUE(tree.add(96, 192));
  RBtree<int, int>::ReverseIterator it1 = tree.rbegin();
  RBtree<int, int>::ReverseIterator it2 = tree.rbegin();
  RBtree<int, int>::ReverseIterator it_temp = it2++;

  EXPECT_TRUE(it1 == it_temp);
  EXPECT_FALSE(it1 == it2);
}

TEST(MapTest, DefaultConstructor) {
  map<int, int> map;
  EXPECT_EQ(map.size(), 0);
  EXPECT_TRUE(map.empty());
}

TEST(MapTest, MaxSize) {
  map<int, int> map;
  std::map<int, int> std_map;
  EXPECT_LE(map.max_size(), std_map.max_size());
}

TEST(MapTest, EmptyClear) {
  map<int, int> map;
  EXPECT_TRUE(map.empty());
  map.clear();
  EXPECT_TRUE(map.empty());
}

TEST(MapTest, EmptyFind) {
  map<int, int> map;
  ASSERT_TRUE(map.empty());
  EXPECT_TRUE(map.find(1) == map.end());
}

TEST(MapTest, EmptyConstFind) {
  const map<int, int> map;
  ASSERT_TRUE(map.empty());
  EXPECT_TRUE(map.find(1) == map.end());
}

TEST(MapTest, EmptyContains) {
  map<int, int> map;
  ASSERT_TRUE(map.empty());
  EXPECT_FALSE(map.contains(1));
}

TEST(MapTest, EmptyAt) {
  map<int, int> map;
  ASSERT_TRUE(map.empty());
  EXPECT_THROW(map.at(1), std::out_of_range);
}

TEST(MapTest, EmptyBracketsInsertion) {
  map<int, int> map;
  ASSERT_TRUE(map.empty());
  map[1] = 5;
  EXPECT_EQ(map[1], 5);
  EXPECT_EQ(map.at(1), 5);
  EXPECT_EQ(map.size(), 1);
}

TEST(MapTest, EmptyInsertPair) {
  map<int, int> map;
  ASSERT_TRUE(map.empty());
  auto pair = map.insert({1, 5});
  EXPECT_EQ(map[1], 5);
  EXPECT_EQ(map.at(1), 5);
  EXPECT_EQ(map.size(), 1);
  EXPECT_EQ(pair.first, map.find(1));
  EXPECT_TRUE(pair.second);
}

TEST(MapTest, EmptyInsert) {
  map<int, int> map;
  ASSERT_TRUE(map.empty());
  auto pair = map.insert(1, 5);
  EXPECT_EQ(map[1], 5);
  EXPECT_EQ(map.at(1), 5);
  EXPECT_EQ(map.size(), 1);
  EXPECT_EQ(pair.first, map.find(1));
  EXPECT_TRUE(pair.second);
}

TEST(MapTest, InsertExistingPair) {
  map<int, int> map;
  ASSERT_TRUE(map.empty());
  map.insert({1, 91});
  auto pair = map.insert({1, 5});
  EXPECT_EQ(map[1], 91);
  EXPECT_EQ(map.at(1), 91);
  EXPECT_EQ(map.size(), 1);
  EXPECT_EQ(pair.first, map.find(1));
  EXPECT_FALSE(pair.second);
}

TEST(MapTest, InsertExisting) {
  map<int, int> map;
  ASSERT_TRUE(map.empty());
  map.insert(1, 91);
  auto pair = map.insert(1, 5);
  EXPECT_EQ(map[1], 91);
  EXPECT_EQ(map.at(1), 91);
  EXPECT_EQ(map.size(), 1);
  EXPECT_EQ(pair.first, map.find(1));
  EXPECT_FALSE(pair.second);
}

TEST(MapTest, ReplaceAt) {
  map<int, int> map;
  map.insert(1, 91);
  map.at(1) = 5;
  EXPECT_EQ(map[1], 5);
  EXPECT_EQ(map.at(1), 5);
  EXPECT_EQ(map.size(), 1);
}

TEST(MapTest, ReplaceBrackets) {
  map<int, int> map;
  map.insert(1, 91);
  map[1] = 5;
  EXPECT_EQ(map[1], 5);
  EXPECT_EQ(map.at(1), 5);
  EXPECT_EQ(map.size(), 1);
}

TEST(MapTest, ReplaceConstAt) {
  map<int, int> m;
  m.insert(1, 91);
  const map<int, int> cm = m;
  EXPECT_EQ(cm.at(1), 91);
  EXPECT_EQ(cm.size(), 1);
}

TEST(MapTest, EmptyInsertAssign) {
  map<int, int> map;
  ASSERT_TRUE(map.empty());
  auto pair = map.insert_or_assign(1, 5);
  EXPECT_EQ(map[1], 5);
  EXPECT_EQ(map.at(1), 5);
  EXPECT_EQ(map.size(), 1);
  EXPECT_EQ(pair.first, map.find(1));
  EXPECT_TRUE(pair.second);
}

TEST(MapTest, InsertAssignExisting) {
  map<int, int> map;
  ASSERT_TRUE(map.empty());
  map.insert(1, 91);
  auto pair = map.insert_or_assign(1, 5);
  EXPECT_EQ(map[1], 5);
  EXPECT_EQ(map.at(1), 5);
  EXPECT_EQ(map.size(), 1);
  EXPECT_EQ(pair.first, map.find(1));
  EXPECT_FALSE(pair.second);
}

TEST(MapTest, EraseOnly) {
  map<int, int> map;
  ASSERT_TRUE(map.empty());
  map.insert(1, 91);
  auto it = map.find(1);
  map.erase(it);
  EXPECT_EQ(map.size(), 0);
}

TEST(MapTest, EraseKey) {
  map<int, int> map;
  ASSERT_TRUE(map.empty());
  map.insert(1, 91);
  map.insert(2, 92);
  auto it = map.find(1);
  map.erase(it);
  EXPECT_EQ(map.size(), 1);
  EXPECT_TRUE(map.find(1) == map.end());
  EXPECT_EQ(map.at(2), 92);
}

TEST(MapTest, EraseOnlyConst) {
  map<int, int> m;
  ASSERT_TRUE(m.empty());
  m.insert(1, 91);
  auto it = m.cbegin();
  ASSERT_EQ((*it).first, 1);
  m.erase(it);
  EXPECT_EQ(m.size(), 0);
}

TEST(MapTest, EraseKeyConst) {
  map<int, int> map;
  ASSERT_TRUE(map.empty());
  map.insert(1, 91);
  map.insert(2, 92);
  auto it = map.cbegin();
  ASSERT_EQ((*it).first, 1);
  map.erase(it);
  EXPECT_EQ(map.size(), 1);
  EXPECT_TRUE(map.find(1) == map.end());
  EXPECT_EQ(map.at(2), 92);
}

TEST(MapTest, Swap) {
  map<int, int> map1;
  map1.insert(1, 91);
  map1.insert(2, 92);
  map<int, int> map2;
  map2.insert(3, 93);
  map2.insert(4, 94);
  map1.swap(map2);
  EXPECT_EQ(map1.at(3), 93);
  EXPECT_EQ(map1.at(4), 94);
  EXPECT_EQ(map2.at(1), 91);
  EXPECT_EQ(map2.at(2), 92);
}

TEST(MapTest, MergeDiff) {
  map<int, int> map1;
  map1.insert(1, 91);
  map1.insert(2, 92);
  map<int, int> map2;
  map2.insert(3, 93);
  map2.insert(4, 94);
  map1.merge(map2);
  EXPECT_EQ(map1.at(1), 91);
  EXPECT_EQ(map1.at(2), 92);
  EXPECT_EQ(map1.at(3), 93);
  EXPECT_EQ(map1.at(4), 94);
  EXPECT_EQ(map2.size(), 0);
}

TEST(MapTest, MergeEqual) {
  map<int, int> map1;
  map1.insert(1, 91);
  map1.insert(2, 92);
  map<int, int> map2;
  map2.insert(1, 5);
  map2.insert(3, 93);
  map2.insert(4, 94);
  map1.merge(map2);
  EXPECT_EQ(map1.at(1), 91);
  EXPECT_EQ(map1.at(2), 92);
  EXPECT_EQ(map1.at(3), 93);
  EXPECT_EQ(map1.at(4), 94);
  EXPECT_EQ(map2.size(), 1);
  EXPECT_EQ(map2.at(1), 5);
}

TEST(MapTest, IteratorCopy) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  auto it = m.begin();
  auto it2 = it;
  ASSERT_EQ((*it).first, 1);
  ASSERT_EQ((*it).second, 1);
  ASSERT_EQ((*it2).first, 1);
  ASSERT_EQ((*it2).second, 1);
  ++it;
  ASSERT_EQ((*it).first, 2);
  ASSERT_EQ((*it).second, 2);
  ++it;
  ASSERT_EQ((*it).first, 3);
  ASSERT_EQ((*it).second, 3);
  ++it2;
  ASSERT_EQ((*it2).first, 2);
  ASSERT_EQ((*it2).second, 2);
  ++it2;
  ASSERT_EQ((*it2).first, 3);
  ASSERT_EQ((*it2).second, 3);
}

TEST(MapTest, IteratorCopyEnd) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  auto it = m.end();
  auto it2 = it;
  EXPECT_TRUE(it == it2);
  EXPECT_TRUE(it2 == m.end());
}

TEST(MapTest, IteratorDiffMaps) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  map<int, int> m2;
  m2[1] = 1;
  m2[2] = 2;
  m2[3] = 3;
  EXPECT_FALSE(m.begin() == m2.begin());
  EXPECT_FALSE(m.end() == m2.end());
  EXPECT_TRUE(m.begin() != m2.begin());
  EXPECT_TRUE(m.end() != m2.end());
}

TEST(MapTest, IteratorConstVSNonconst) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  auto it = m.begin();
  auto cit = m.cbegin();
  EXPECT_TRUE(*it == *cit);
  ++it;
  ++cit;
  EXPECT_TRUE(*it == *cit);
  ++it;
  ++cit;
  EXPECT_TRUE(*it == *cit);
  ++it;
  ++cit;
  EXPECT_TRUE(it == m.end());
  EXPECT_TRUE(cit == m.cend());
}

TEST(MapTest, IteratorAssign) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  auto it = m.begin();
  auto it2 = m.end();
  it2 = it++;
  EXPECT_FALSE(it == it2);
  --it;
  EXPECT_TRUE(it == it2);
}

TEST(MapTest, IteratorAssignEnd) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  auto it = m.end();
  auto it2 = m.begin();
  it2 = it;
  EXPECT_TRUE(it == it2);
}

TEST(MapTest, IteratorIncDec) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  auto it = m.begin();
  ++it;
  --it;
  EXPECT_TRUE(it == m.begin());
}

TEST(MapTest, IteratorDec) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  auto it = m.begin();
  ASSERT_EQ((*it).first, 1);
  ++it;
  ASSERT_EQ((*it).first, 2);
  ++it;
  ASSERT_EQ((*it).first, 3);
  --it;
  EXPECT_EQ((*it).first, 2);
  --it;
  EXPECT_EQ((*it).first, 1);
  EXPECT_TRUE(it == m.begin());
}

TEST(MapTest, IteratorPostDec) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  auto it = m.begin();
  ASSERT_EQ((*it).first, 1);
  ++it;
  ASSERT_EQ((*it).first, 2);
  ++it;
  ASSERT_EQ((*it).first, 3);
  auto it2 = it--;
  EXPECT_EQ((*it).first, 2);
  EXPECT_EQ((*it2).first, 3);
  it2 = it--;
  EXPECT_EQ((*it).first, 1);
  EXPECT_EQ((*it2).first, 2);
  EXPECT_TRUE(it == m.begin());
}

TEST(MapTest, IteratorInf) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  auto it = m.begin();
  for (size_t i = 0; i < 10; i++) ++it;
  EXPECT_TRUE(it == m.end());
  it = m.begin();
  for (size_t i = 0; i < 10; i++) --it;
  EXPECT_TRUE(it == m.begin());
  it = m.begin();
  for (size_t i = 0; i < 10; i++) it++;
  EXPECT_TRUE(it == m.end());
  it = m.begin();
  for (size_t i = 0; i < 10; i++) it--;
  EXPECT_TRUE(it == m.begin());
}

TEST(MapTest, IteratorCopyConst) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  auto it = m.cbegin();
  auto it2 = it;
  ASSERT_EQ((*it).first, 1);
  ASSERT_EQ((*it).second, 1);
  ASSERT_EQ((*it2).first, 1);
  ASSERT_EQ((*it2).second, 1);
  ++it;
  ASSERT_EQ((*it).first, 2);
  ASSERT_EQ((*it).second, 2);
  ++it;
  ASSERT_EQ((*it).first, 3);
  ASSERT_EQ((*it).second, 3);
  ++it2;
  ASSERT_EQ((*it2).first, 2);
  ASSERT_EQ((*it2).second, 2);
  ++it2;
  ASSERT_EQ((*it2).first, 3);
  ASSERT_EQ((*it2).second, 3);
}

TEST(MapTest, IteratorCopyEndConst) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  auto it = m.cend();
  auto it2 = it;
  EXPECT_TRUE(it == it2);
  EXPECT_TRUE(it2 == m.cend());
}

TEST(MapTest, IteratorDiffMapsConst) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  map<int, int> m2;
  m2[1] = 1;
  m2[2] = 2;
  m2[3] = 3;
  EXPECT_FALSE(m.cbegin() == m2.cbegin());
  EXPECT_FALSE(m.cend() == m2.cend());
  EXPECT_TRUE(m.cbegin() != m2.cbegin());
  EXPECT_TRUE(m.cend() != m2.cend());
}

TEST(MapTest, IteratorAssignConst) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  auto it = m.cbegin();
  auto it2 = m.cend();
  it2 = it++;
  EXPECT_FALSE(it == it2);
  --it;
  EXPECT_TRUE(it == it2);
}

TEST(MapTest, IteratorAssignEndConst) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  auto it = m.cend();
  auto it2 = m.cbegin();
  it2 = it;
  EXPECT_TRUE(it == it2);
}

TEST(MapTest, IteratorIncDecConst) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  auto it = m.cbegin();
  ++it;
  --it;
  EXPECT_TRUE(it == m.cbegin());
}

TEST(MapTest, IteratorDecConst) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  auto it = m.cbegin();
  ASSERT_EQ((*it).first, 1);
  ++it;
  ASSERT_EQ((*it).first, 2);
  ++it;
  ASSERT_EQ((*it).first, 3);
  --it;
  EXPECT_EQ((*it).first, 2);
  --it;
  EXPECT_EQ((*it).first, 1);
  EXPECT_TRUE(it == m.cbegin());
}

TEST(MapTest, IteratorPostDecConst) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  auto it = m.cbegin();
  ASSERT_EQ((*it).first, 1);
  ++it;
  ASSERT_EQ((*it).first, 2);
  ++it;
  ASSERT_EQ((*it).first, 3);
  auto it2 = it--;
  EXPECT_EQ((*it).first, 2);
  EXPECT_EQ((*it2).first, 3);
  it2 = it--;
  EXPECT_EQ((*it).first, 1);
  EXPECT_EQ((*it2).first, 2);
  EXPECT_TRUE(it == m.cbegin());
}

TEST(MapTest, IteratorInfConst) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  auto it = m.cbegin();
  for (size_t i = 0; i < 10; i++) ++it;
  EXPECT_TRUE(it == m.cend());
  it = m.cbegin();
  for (size_t i = 0; i < 10; i++) --it;
  EXPECT_TRUE(it == m.cbegin());
  it = m.cbegin();
  for (size_t i = 0; i < 10; i++) it++;
  EXPECT_TRUE(it == m.cend());
  it = m.cbegin();
  for (size_t i = 0; i < 10; i++) it--;
  EXPECT_TRUE(it == m.cbegin());
}

TEST(MapTest, AssignMap) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  map<int, int> m2;
  m2 = m;
  EXPECT_EQ(m2[1], m[1]);
  EXPECT_EQ(m2[2], m[2]);
  EXPECT_EQ(m2[3], m[3]);
}

TEST(MapTest, CopyMap) {
  map<int, int> m;
  m[1] = 1;
  m[2] = 2;
  m[3] = 3;
  map<int, int> m2 = m;
  EXPECT_EQ(m2[1], m[1]);
  EXPECT_EQ(m2[2], m[2]);
  EXPECT_EQ(m2[3], m[3]);
}

TEST(MapTest, ListInitMap) {
  map<int, int> m = {{1, 1}, {2, 2}, {3, 3}};
  EXPECT_EQ(m[1], 1);
  EXPECT_EQ(m[2], 2);
  EXPECT_EQ(m[3], 3);
}

TEST(MapTest, MoveMap) {
  map<int, int> m = {{1, 1}, {2, 2}, {3, 3}};
  map<int, int> m2 = std::move(m);
  EXPECT_FALSE(m2.empty());
  EXPECT_EQ(m2.size(), 3);
  EXPECT_EQ(m2[1], 1);
  EXPECT_EQ(m2[2], 2);
  EXPECT_EQ(m2[3], 3);
  EXPECT_TRUE(m.empty());
  EXPECT_EQ(m.size(), 0);
}

TEST(MapTest, MoveAssingMap) {
  map<int, int> m = {{1, 1}, {2, 2}, {3, 3}};
  map<int, int> m2;
  m2 = std::move(m);
  EXPECT_FALSE(m2.empty());
  EXPECT_EQ(m2.size(), 3);
  EXPECT_EQ(m2[1], 1);
  EXPECT_EQ(m2[2], 2);
  EXPECT_EQ(m2[3], 3);
  EXPECT_TRUE(m.empty());
  EXPECT_EQ(m.size(), 0);
}

void map_random_test_insert(map<int, int> &s21_map, std::map<int, int> &std_map,
                            std::vector<std::pair<int, int>> &inserted, int key,
                            int value) {
  auto [it1, inserted1] = s21_map.insert({key, value});
  auto [it2, inserted2] = std_map.insert({key, value});
  EXPECT_EQ(inserted1, inserted2);
  if (inserted1) inserted.emplace_back(key, value);
}

void map_random_test_insert_or_assign(
    map<int, int> &s21_map, std::map<int, int> &std_map,
    std::vector<std::pair<int, int>> &inserted, int key, int value) {
  auto [it1, inserted1] = s21_map.insert_or_assign(key, value);
  auto [it2, inserted2] = std_map.insert_or_assign(key, value);
  EXPECT_EQ((*it1).second, (*it2).second);
  auto it = std::find_if(inserted.begin(), inserted.end(),
                         [&](auto &p) { return p.first == key; });
  if (it != inserted.end()) {
    it->second = value;
  } else {
    inserted.emplace_back(key, value);
  }
}

void map_random_test_op_brackets(map<int, int> &s21_map,
                                 std::map<int, int> &std_map,
                                 std::vector<std::pair<int, int>> &inserted,
                                 int key, int value) {
  int &ref1 = s21_map[key];
  int &ref2 = std_map[key];
  EXPECT_EQ(ref1, ref2);
  ref1 = value;
  ref2 = value;
  auto it = std::find_if(inserted.begin(), inserted.end(),
                         [&](auto &p) { return p.first == key; });
  if (it != inserted.end()) {
    it->second = value;
  } else {
    inserted.emplace_back(key, value);
  }
}

void map_random_test_at(map<int, int> &s21_map, std::map<int, int> &std_map,
                        int key) {
  if (std_map.count(key)) {
    EXPECT_NO_THROW({
      int v1 = s21_map.at(key);
      int v2 = std_map.at(key);
      EXPECT_EQ(v1, v2);
    });
  } else {
    EXPECT_THROW(s21_map.at(key), std::out_of_range);
  }
}

void map_random_test_size(map<int, int> &s21_map, std::map<int, int> &std_map) {
  EXPECT_EQ(s21_map.size(), std_map.size());
  EXPECT_EQ(s21_map.empty(), std_map.empty());
}

void map_random_test_iterator(map<int, int> &s21_map,
                              std::map<int, int> &std_map) {
  auto it1 = s21_map.begin();
  auto it2 = std_map.begin();
  while (it1 != s21_map.end() && it2 != std_map.end()) {
    EXPECT_EQ((*it1).first, (*it2).first);
    EXPECT_EQ((*it1).second, (*it2).second);
    ++it1;
    ++it2;
  }
  EXPECT_EQ(it1 == s21_map.end(), it2 == std_map.end());
}

void map_random_test_erase(map<int, int> &s21_map, std::map<int, int> &std_map,
                           std::vector<std::pair<int, int>> &inserted,
                           int key) {
  auto it1 = s21_map.find(key);
  auto it2 = std_map.find(key);
  if (it1 != s21_map.end() && it2 != std_map.end()) {
    inserted.erase(std::remove(inserted.begin(), inserted.end(),
                               std::make_pair(key, (*it1).second)),
                   inserted.end());
    s21_map.erase(it1);
    std_map.erase(it2);
  }
}

void map_random_test_final_checks(map<int, int> &s21_map,
                                  std::map<int, int> &std_map) {
  for (const auto &[key, val] : std_map) {
    EXPECT_TRUE(s21_map.contains(key));
    EXPECT_EQ(s21_map.at(key), val);
  }
  EXPECT_EQ(s21_map.size(), std_map.size());
  auto it1 = s21_map.begin();
  auto it2 = std_map.begin();
  while (it1 != s21_map.end() && it2 != std_map.end()) {
    EXPECT_EQ((*it1).first, (*it2).first);
    EXPECT_EQ((*it1).second, (*it2).second);
    ++it1;
    ++it2;
  }
  EXPECT_EQ(it1 == s21_map.end(), it2 == std_map.end());
}

TEST(MapTest, RandomizedStressTest) {
  constexpr int kNumOperations = 100;
  constexpr int kKeyRange = 100;
  map<int, int> s21_map;
  std::map<int, int> std_map;
  std::vector<std::pair<int, int>> inserted;
  std::mt19937 rng(42);
  std::uniform_int_distribution<int> key_dist(0, kKeyRange);
  std::uniform_int_distribution<int> value_dist(-1000, 1000);
  std::uniform_int_distribution<int> op_dist(0, 6);
  for (int i = 0; i < kNumOperations; ++i) {
    int key = key_dist(rng);
    int value = value_dist(rng);
    int op = op_dist(rng);
    switch (op) {
      case 0:
        map_random_test_insert(s21_map, std_map, inserted, key, value);
        break;
      case 1:
        map_random_test_insert_or_assign(s21_map, std_map, inserted, key,
                                         value);
        break;
      case 2:
        map_random_test_op_brackets(s21_map, std_map, inserted, key, value);
        break;
      case 3:
        map_random_test_at(s21_map, std_map, key);
        break;
      case 4:
        map_random_test_size(s21_map, std_map);
        break;
      case 5:
        map_random_test_iterator(s21_map, std_map);
        break;
      case 6:
        map_random_test_erase(s21_map, std_map, inserted, key);
        break;
    }
    map_random_test_final_checks(s21_map, std_map);
  }
}

TEST(MapTest, InsertMany) {
  map<int, int> s21_map;
  s21_map.insert(7, 2);
  auto result = s21_map.insert_many(std::pair(1, 2), std::make_pair(3, 4),
                                    std::make_pair(5, 6), std::make_pair(7, 8),
                                    std::pair(9, 10));
  EXPECT_EQ(result.size(), 5);
  EXPECT_EQ((*(result[0].first)).first, 1);
  EXPECT_EQ((*(result[0].first)).second, 2);
  EXPECT_EQ(result[0].second, true);
  EXPECT_EQ((*(result[1].first)).first, 3);
  EXPECT_EQ((*(result[1].first)).second, 4);
  EXPECT_EQ(result[1].second, true);
  EXPECT_EQ((*(result[2].first)).first, 5);
  EXPECT_EQ((*(result[2].first)).second, 6);
  EXPECT_EQ(result[2].second, true);
  EXPECT_EQ((*(result[3].first)).first, 7);
  EXPECT_EQ((*(result[3].first)).second, 2);
  EXPECT_EQ(result[3].second, false);
  EXPECT_EQ((*(result[4].first)).first, 9);
  EXPECT_EQ((*(result[4].first)).second, 10);
  EXPECT_EQ(result[4].second, true);
}

}  // namespace test
}  // namespace s21