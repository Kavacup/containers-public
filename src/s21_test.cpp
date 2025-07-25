#include <gtest/gtest.h>

#include <algorithm>
#include <exception>
#include <map>
#include <random>
#include <set>
#include <vector>

#include "include/rbtree/btree.h"
#include "include/rbtree/rbtree.h"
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

// Добавить в namespace s21::test

TEST(ListTest, DefaultConstructor) {
  s21::list<int> l;
  EXPECT_TRUE(l.empty());
  EXPECT_EQ(l.size(), 0);
}

TEST(ListTest, InitializerListConstructor) {
  s21::list<int> l = {1, 2, 3};
  EXPECT_EQ(l.size(), 3);
  EXPECT_EQ(l.front(), 1);
  EXPECT_EQ(l.back(), 3);
}

TEST(ListTest, PushBack) {
  s21::list<int> l;
  l.push_back(1);
  l.push_back(2);
  EXPECT_EQ(l.size(), 2);
  EXPECT_EQ(l.back(), 2);
}

TEST(ListTest, PushFront) {
  s21::list<int> l;
  l.push_front(1);
  l.push_front(2);
  EXPECT_EQ(l.size(), 2);
  EXPECT_EQ(l.front(), 2);
}

TEST(ListTest, PopBack) {
  s21::list<int> l = {1, 2, 3};
  l.pop_back();
  EXPECT_EQ(l.size(), 2);
  EXPECT_EQ(l.back(), 2);
}

TEST(ListTest, PopFront) {
  s21::list<int> l = {1, 2, 3};
  l.pop_front();
  EXPECT_EQ(l.size(), 2);
  EXPECT_EQ(l.front(), 2);
}

TEST(ListTest, Insert) {
  s21::list<int> l = {1, 3};
  auto it = l.begin();
  ++it;
  l.insert(it, 2);
  EXPECT_EQ(l.size(), 3);
  auto res_it = l.begin();
  ++res_it;
  EXPECT_EQ(*res_it, 2);
}

TEST(ListTest, Erase) {
  s21::list<int> l = {1, 2, 3};
  auto it = l.begin();
  ++it;
  l.erase(it);
  EXPECT_EQ(l.size(), 2);
  EXPECT_EQ(l.front(), 1);
  EXPECT_EQ(l.back(), 3);
}

TEST(ListTest, Swap) {
  s21::list<int> l1 = {1, 2, 3};
  s21::list<int> l2 = {4, 5};
  l1.swap(l2);
  EXPECT_EQ(l1.size(), 2);
  EXPECT_EQ(l2.size(), 3);
  EXPECT_EQ(l1.front(), 4);
  EXPECT_EQ(l2.front(), 1);
}

TEST(ListTest, InsertMany) {
  s21::list<int> l = {1, 4};
  auto it = l.begin();
  ++it;
  l.insert_many(it, 2, 3);
  EXPECT_EQ(l.size(), 4);
  auto res_it = l.begin();
  EXPECT_EQ(*res_it, 1);
  ++res_it;
  EXPECT_EQ(*res_it, 2);
  ++res_it;
  EXPECT_EQ(*res_it, 3);
  ++res_it;
  EXPECT_EQ(*res_it, 4);
}

TEST(ListTest, InsertManyFront) {
  s21::list<int> l;
  l.insert_many_front(1, 2, 3);
  EXPECT_EQ(l.size(), 3);
  EXPECT_EQ(l.front(), 1);
  EXPECT_EQ(l.back(), 3);
}

TEST(ListTest, InsertManyBack) {
  s21::list<int> l;
  l.insert_many_back(1, 2, 3);
  EXPECT_EQ(l.size(), 3);
  EXPECT_EQ(l.front(), 1);
  EXPECT_EQ(l.back(), 3);
}

TEST(EmptyBST, IsEmpty) {
  Btree<int, int> tree;
  EXPECT_TRUE(tree.Empty());
}

TEST(EmptyBST, Size) {
  Btree<int, int> tree;
  EXPECT_EQ(tree.Size(), 0);
}

TEST(EmptyBST, Get) {
  Btree<int, int> tree;
  bool thrown = false;
  try {
    tree.Get(0);
  } catch (std::out_of_range &e) {
    thrown = true;
  }
  EXPECT_TRUE(thrown);
}

TEST(EmptyBST, Remove) {
  Btree<int, int> tree;
  int key = 5;
  EXPECT_FALSE(tree.Remove(key));
}

TEST(EmptyBST, Add) {
  Btree<int, int> tree;
  int key = 5;
  int value = 54;
  EXPECT_TRUE(tree.Add(key, value));
}

TEST(EmptyBST, AssignEmpty) {
  Btree<int, int> tree;
  Btree<int, int> tree2;
  tree = tree2;
  EXPECT_EQ(tree.Size(), 0);
  EXPECT_EQ(tree2.Size(), 0);
  EXPECT_TRUE(tree.Empty());
}

TEST(EmptyBST, AssignFilled) {
  Btree<int, int> tree;
  Btree<int, int> tree2;
  ASSERT_TRUE(tree2.Add(5, 54));
  ASSERT_TRUE(tree2.Add(6, 64));
  ASSERT_TRUE(tree2.Add(3, 74));
  ASSERT_TRUE(tree2.Add(1, 84));
  ASSERT_TRUE(tree2.Add(4, 94));
  ASSERT_EQ(tree2.Size(), 5);
  tree = tree2;
  EXPECT_EQ(tree.Size(), 5);
  EXPECT_FALSE(tree.Empty());
}

TEST(EmptyBST, Clear) {
  Btree<int, int> tree;
  ASSERT_EQ(tree.Size(), 0);
  tree.Clear();
  EXPECT_EQ(tree.Size(), 0);
  EXPECT_TRUE(tree.Empty());
}

TEST(GeneralBST, AddSameKey) {
  Btree<int, int> tree;
  int key = 5;
  int value = 54;
  EXPECT_TRUE(tree.Add(key, value));
  EXPECT_FALSE(tree.Add(key, value));
  EXPECT_FALSE(tree.Add(key, value * 2));
}

TEST(GeneralBST, AddSameValue) {
  Btree<int, int> tree;
  int key = 8;
  int value = 54;
  EXPECT_TRUE(tree.Add(key, value));
  EXPECT_TRUE(tree.Add(key * 2, value));
  EXPECT_TRUE(tree.Add(key / 2, value));
}

TEST(GeneralBST, AddMany) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  EXPECT_TRUE(tree.Add(key, value));
  EXPECT_TRUE(tree.Add(key * 2, value * 2));
  EXPECT_TRUE(tree.Add(key / 2, value / 2));
  EXPECT_TRUE(tree.Add(key * 4, value * 4));
  EXPECT_TRUE(tree.Add(key / 4, value / 4));
  EXPECT_TRUE(tree.Add(key * 8, value * 8));
  EXPECT_TRUE(tree.Add(key / 8, value / 8));
  EXPECT_TRUE(tree.Add(key * 16, value * 16));
  EXPECT_TRUE(tree.Add(key / 16, value / 16));
  EXPECT_EQ(tree.Size(), 9);
}

TEST(GeneralBST, RemoveSingleRoot) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_EQ(tree.Size(), 1);
  EXPECT_TRUE(tree.Remove(key));
  EXPECT_EQ(tree.Size(), 0);
}

TEST(GeneralBST, RemoveRootOnlyOneLeft) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key / 2, value / 2));
  ASSERT_EQ(tree.Size(), 2);
  EXPECT_TRUE(tree.Remove(key));
  EXPECT_EQ(tree.Size(), 1);
}

TEST(GeneralBST, RemoveRootOnlyOneRight) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key * 2, value * 2));
  ASSERT_EQ(tree.Size(), 2);
  EXPECT_TRUE(tree.Remove(key));
  EXPECT_EQ(tree.Size(), 1);
}

TEST(GeneralBST, RemoveRootOnlyImmediateChildren) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key * 2, value * 2));
  ASSERT_TRUE(tree.Add(key / 2, value / 2));
  ASSERT_EQ(tree.Size(), 3);
  EXPECT_TRUE(tree.Remove(key));
  EXPECT_EQ(tree.Size(), 2);
}

TEST(GeneralBST, RemoveRoot) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key * 2, value * 2));
  ASSERT_TRUE(tree.Add(key / 2, value / 2));
  ASSERT_TRUE(tree.Add(key * 4, value * 4));
  ASSERT_TRUE(tree.Add(key / 4, value / 4));
  ASSERT_TRUE(tree.Add(key * 8, value * 8));
  ASSERT_TRUE(tree.Add(key / 8, value / 8));
  ASSERT_TRUE(tree.Add(key * 16, value * 16));
  ASSERT_TRUE(tree.Add(key / 16, value / 16));
  ASSERT_EQ(tree.Size(), 9);
  EXPECT_TRUE(tree.Remove(key));
  EXPECT_EQ(tree.Size(), 8);
}

TEST(GeneralBST, RemoveNoChildrenLeftmost1) {
  Btree<int, int> tree;
  int key = 64;
  int value = 64;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key * 2, value * 2));
  ASSERT_TRUE(tree.Add(key / 2, value / 2));
  ASSERT_EQ(tree.Size(), 3);
  EXPECT_TRUE(tree.Remove(key / 2));
  EXPECT_EQ(tree.Size(), 2);
}

TEST(GeneralBST, RemoveNoChildrenLeftmost2) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key * 2, value * 2));
  ASSERT_TRUE(tree.Add(key / 2, value / 2));
  ASSERT_TRUE(tree.Add(key * 4, value * 4));
  ASSERT_TRUE(tree.Add(key / 4, value / 4));
  ASSERT_EQ(tree.Size(), 5);
  EXPECT_TRUE(tree.Remove(key / 4));
  EXPECT_EQ(tree.Size(), 4);
}

TEST(GeneralBST, RemoveNoChildrenLeftmost3) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key * 2, value * 2));
  ASSERT_TRUE(tree.Add(key / 2, value / 2));
  ASSERT_TRUE(tree.Add(key * 4, value * 4));
  ASSERT_TRUE(tree.Add(key / 4, value / 4));
  ASSERT_TRUE(tree.Add(key * 8, value * 8));
  ASSERT_TRUE(tree.Add(key / 8, value / 8));
  ASSERT_TRUE(tree.Add(key * 16, value * 16));
  ASSERT_TRUE(tree.Add(key / 16, value / 16));
  ASSERT_EQ(tree.Size(), 9);
  EXPECT_TRUE(tree.Remove(key / 16));
  EXPECT_EQ(tree.Size(), 8);
}

TEST(GeneralBST, RemoveNoChildrenRightmost) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key * 2, value * 2));
  ASSERT_TRUE(tree.Add(key / 2, value / 2));
  ASSERT_TRUE(tree.Add(key * 4, value * 4));
  ASSERT_TRUE(tree.Add(key / 4, value / 4));
  ASSERT_TRUE(tree.Add(key * 8, value * 8));
  ASSERT_TRUE(tree.Add(key / 8, value / 8));
  ASSERT_TRUE(tree.Add(key * 16, value * 16));
  ASSERT_TRUE(tree.Add(key / 16, value / 16));
  ASSERT_EQ(tree.Size(), 9);
  EXPECT_TRUE(tree.Remove(key * 16));
  EXPECT_EQ(tree.Size(), 8);
}

TEST(GeneralBST, RemoveNoChildrenNoLeft) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key * 2, value * 2));
  ASSERT_TRUE(tree.Add(key / 2, value / 2));
  ASSERT_TRUE(tree.Add(key * 4, value * 4));
  ASSERT_TRUE(tree.Add(key / 4, value / 4));
  ASSERT_TRUE(tree.Add(key * 8, value * 8));
  ASSERT_TRUE(tree.Add(key / 8, value / 8));
  ASSERT_TRUE(tree.Add(key * 16, value * 16));
  ASSERT_TRUE(tree.Add(key / 16, value / 16));
  ASSERT_EQ(tree.Size(), 9);
  EXPECT_TRUE(tree.Remove(key / 8));
  EXPECT_EQ(tree.Size(), 8);
}

TEST(GeneralBST, RemoveNoChildrenNoRight) {
  Btree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key * 2, value * 2));
  ASSERT_TRUE(tree.Add(key / 2, value / 2));
  ASSERT_TRUE(tree.Add(key * 4, value * 4));
  ASSERT_TRUE(tree.Add(key / 4, value / 4));
  ASSERT_TRUE(tree.Add(key * 8, value * 8));
  ASSERT_TRUE(tree.Add(key / 8, value / 8));
  ASSERT_TRUE(tree.Add(key * 16, value * 16));
  ASSERT_TRUE(tree.Add(key / 16, value / 16));
  ASSERT_EQ(tree.Size(), 9);
  EXPECT_TRUE(tree.Remove(key * 4));
  EXPECT_EQ(tree.Size(), 8);
}

TEST(GeneralBST, RemoveLeftmostLeaf) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  ASSERT_TRUE(tree.Add(16, 32));
  ASSERT_TRUE(tree.Add(48, 96));
  ASSERT_TRUE(tree.Add(8, 16));

  EXPECT_TRUE(tree.Remove(8));
  EXPECT_EQ(tree.Size(), 5);
}

TEST(GeneralBST, RemoveRightmostLeaf) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  ASSERT_TRUE(tree.Add(80, 160));
  ASSERT_TRUE(tree.Add(112, 224));
  ASSERT_TRUE(tree.Add(120, 240));

  EXPECT_TRUE(tree.Remove(120));
  EXPECT_EQ(tree.Size(), 5);
}

TEST(GeneralBST, RemoveMiddleLeaf) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  ASSERT_TRUE(tree.Add(48, 96));
  ASSERT_TRUE(tree.Add(40, 80));
  ASSERT_TRUE(tree.Add(44, 88));

  EXPECT_TRUE(tree.Remove(44));
  EXPECT_EQ(tree.Size(), 5);
}

TEST(GeneralBST, RemoveAllCases) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  ASSERT_TRUE(tree.Add(16, 32));
  ASSERT_TRUE(tree.Add(48, 96));
  ASSERT_TRUE(tree.Add(80, 160));
  ASSERT_TRUE(tree.Add(112, 224));
  ASSERT_TRUE(tree.Add(8, 16));
  ASSERT_TRUE(tree.Add(120, 240));

  EXPECT_TRUE(tree.Remove(8));
  EXPECT_TRUE(tree.Remove(120));
  EXPECT_TRUE(tree.Remove(48));
  EXPECT_TRUE(tree.Remove(64));
  EXPECT_EQ(tree.Size(), 5);
}

TEST(GeneralBST, RemoveNonPresent) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  ASSERT_TRUE(tree.Add(16, 32));
  ASSERT_TRUE(tree.Add(48, 96));
  ASSERT_TRUE(tree.Add(80, 160));
  ASSERT_TRUE(tree.Add(112, 224));
  ASSERT_TRUE(tree.Add(8, 16));
  ASSERT_TRUE(tree.Add(120, 240));

  EXPECT_FALSE(tree.Remove(1000));
  EXPECT_EQ(tree.Size(), 9);
}

TEST(GeneralBST, RemoveDeepestLeavesFirst) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  ASSERT_TRUE(tree.Add(16, 32));
  ASSERT_TRUE(tree.Add(48, 96));
  ASSERT_TRUE(tree.Add(80, 160));
  ASSERT_TRUE(tree.Add(112, 224));
  ASSERT_TRUE(tree.Add(8, 16));
  ASSERT_TRUE(tree.Add(56, 112));
  ASSERT_TRUE(tree.Add(88, 176));
  ASSERT_TRUE(tree.Add(120, 240));

  EXPECT_TRUE(tree.Remove(8));
  EXPECT_TRUE(tree.Remove(56));
  EXPECT_TRUE(tree.Remove(88));
  EXPECT_TRUE(tree.Remove(120));
  EXPECT_TRUE(tree.Remove(16));
  EXPECT_TRUE(tree.Remove(48));
  EXPECT_TRUE(tree.Remove(80));
  EXPECT_TRUE(tree.Remove(112));
  EXPECT_TRUE(tree.Remove(32));
  EXPECT_TRUE(tree.Remove(96));
  EXPECT_TRUE(tree.Remove(64));
  EXPECT_TRUE(tree.Empty());
  EXPECT_EQ(tree.Size(), 0);
}

TEST(GeneralBST, RemoveAllByRoot) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  ASSERT_TRUE(tree.Add(16, 32));
  ASSERT_TRUE(tree.Add(48, 96));
  ASSERT_TRUE(tree.Add(80, 160));
  ASSERT_TRUE(tree.Add(112, 224));
  ASSERT_TRUE(tree.Add(8, 16));
  ASSERT_TRUE(tree.Add(56, 112));
  ASSERT_TRUE(tree.Add(88, 176));
  ASSERT_TRUE(tree.Add(120, 240));

  EXPECT_TRUE(tree.Remove(64));
  EXPECT_TRUE(tree.Remove(80));
  EXPECT_TRUE(tree.Remove(88));
  EXPECT_TRUE(tree.Remove(96));
  EXPECT_TRUE(tree.Remove(112));
  EXPECT_TRUE(tree.Remove(120));
  EXPECT_TRUE(tree.Remove(32));
  EXPECT_TRUE(tree.Remove(48));
  EXPECT_TRUE(tree.Remove(56));
  EXPECT_TRUE(tree.Remove(16));
  EXPECT_TRUE(tree.Remove(8));
  EXPECT_TRUE(tree.Empty());
  EXPECT_EQ(tree.Size(), 0);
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
      ASSERT_TRUE(tree.Add(key, key * 2));
    }
  }

  ASSERT_EQ(tree.Size(), unique_keys.size());

  for (int key : unique_keys) {
    EXPECT_EQ(tree.Get(key), key * 2);
  }

  std::vector<int> keys_to_remove(unique_keys.begin(), unique_keys.end());
  std::shuffle(keys_to_remove.begin(), keys_to_remove.end(), rng);

  for (int key : keys_to_remove) {
    EXPECT_TRUE(tree.Remove(key));
  }

  EXPECT_TRUE(tree.Empty());
}

TEST(GeneralBST, AssignEmpty) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.Add(5, 54));
  ASSERT_TRUE(tree.Add(6, 64));
  ASSERT_TRUE(tree.Add(3, 74));
  ASSERT_TRUE(tree.Add(1, 84));
  ASSERT_TRUE(tree.Add(4, 94));
  ASSERT_EQ(tree.Size(), 5);
  Btree<int, int> tree2;
  tree = tree2;
  EXPECT_EQ(tree.Size(), 0);
  EXPECT_EQ(tree2.Size(), 0);
  EXPECT_TRUE(tree.Empty());
}

TEST(GeneralBST, AssignFilled) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.Add(5, 54));
  ASSERT_TRUE(tree.Add(6, 64));
  ASSERT_TRUE(tree.Add(3, 74));
  ASSERT_EQ(tree.Size(), 3);
  Btree<int, int> tree2;
  ASSERT_TRUE(tree2.Add(5, 54));
  ASSERT_TRUE(tree2.Add(6, 64));
  ASSERT_TRUE(tree2.Add(3, 74));
  ASSERT_TRUE(tree2.Add(1, 84));
  ASSERT_TRUE(tree2.Add(4, 94));
  ASSERT_EQ(tree2.Size(), 5);
  tree = tree2;
  EXPECT_EQ(tree.Size(), 5);
  EXPECT_FALSE(tree.Empty());
}

TEST(GeneralBST, Clear) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.Add(5, 54));
  ASSERT_TRUE(tree.Add(6, 64));
  ASSERT_TRUE(tree.Add(3, 74));
  ASSERT_EQ(tree.Size(), 3);
  tree.Clear();
  EXPECT_EQ(tree.Size(), 0);
  EXPECT_TRUE(tree.Empty());
}

TEST(Copy, Empty) {
  Btree<int, int> tree1;
  Btree<int, int> tree2(tree1);
  EXPECT_EQ(tree2.Size(), tree1.Size());
  EXPECT_EQ(tree2.Empty(), tree1.Empty());
}

TEST(Copy, One) {
  Btree<int, int> tree1;
  ASSERT_TRUE(tree1.Add(5, 10));
  Btree<int, int> tree2(tree1);
  EXPECT_EQ(tree2.Size(), tree1.Size());
  EXPECT_EQ(tree2.Empty(), tree1.Empty());
  EXPECT_EQ(tree2.Get(5), tree1.Get(5));
}

TEST(Copy, Big) {
  constexpr int max_sz1 = 100;
  constexpr int max_key = 150;

  Btree<int, int> tree1;

  std::set<int> used_keys;

  std::mt19937 rng(42);
  std::uniform_int_distribution<int> dist_key(1, max_key);
  std::uniform_int_distribution<int> dist_val(1, 1000);

  while (tree1.Size() < max_sz1) {
    int key = dist_key(rng);
    int value = dist_val(rng);
    if (tree1.Add(key, value)) used_keys.insert(key);
  }

  Btree<int, int> tree2(tree1);

  for (std::set<int>::const_iterator it = used_keys.begin();
       it != used_keys.end(); ++it) {
    int key = *it;
    EXPECT_EQ(tree1.Get(key), tree1.Get(key));
  }

  EXPECT_EQ(tree2.Size(), tree1.Size());
  EXPECT_EQ(tree2.Empty(), tree1.Empty());
}

TEST(Iterators, DefaultIterators) {
  Btree<int, int> tree;
  Btree<int, int>::Iterator begin = tree.Begin();
  Btree<int, int>::Iterator end = tree.End();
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
    begin.Key();
  } catch (std::exception &e) {
    catched = true;
  }
  EXPECT_TRUE(catched);
}

TEST(Iterators, IteratorSmallTree) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  Btree<int, int>::Iterator begin = tree.Begin();
  ASSERT_EQ(begin.Key(), 32);
  ASSERT_EQ(*begin, 64);
  ++begin;
  ASSERT_EQ(begin.Key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.Key(), 96);
  ASSERT_EQ(*begin, 192);
  ++begin;
  EXPECT_TRUE(begin == tree.End());
}

TEST(Iterators, IteratorSmallTreeGetBack) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  Btree<int, int>::Iterator begin = tree.Begin();
  ASSERT_EQ(begin.Key(), 32);
  ASSERT_EQ(*begin, 64);
  ++begin;
  ASSERT_EQ(begin.Key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.Key(), 96);
  ASSERT_EQ(*begin, 192);
  --begin;
  ASSERT_EQ(begin.Key(), 64);
  ASSERT_EQ(*begin, 128);
  --begin;
  ASSERT_EQ(begin.Key(), 32);
  ASSERT_EQ(*begin, 64);
  EXPECT_FALSE(begin == tree.End());
}

TEST(Iterators, IteratorSmallTreeGetBackInfinity) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  Btree<int, int>::Iterator begin = tree.Begin();
  ASSERT_EQ(begin.Key(), 32);
  ASSERT_EQ(*begin, 64);
  ++begin;
  ASSERT_EQ(begin.Key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.Key(), 96);
  ASSERT_EQ(*begin, 192);
  --begin;
  --begin;
  --begin;
  --begin;
  --begin;
  --begin;
  EXPECT_EQ(begin.Key(), 32);
  EXPECT_EQ(*begin, 64);
  EXPECT_FALSE(begin == tree.End());
  ++begin;
  EXPECT_EQ(begin.Key(), 64);
  EXPECT_EQ(*begin, 128);
  EXPECT_FALSE(begin == tree.End());
}

TEST(Iterators, IteratorDifferentTrees) {
  Btree<int, int> tree1;
  ASSERT_TRUE(tree1.Add(64, 128));
  ASSERT_TRUE(tree1.Add(32, 64));
  ASSERT_TRUE(tree1.Add(96, 192));
  Btree<int, int>::Iterator begin1 = tree1.Begin();

  Btree<int, int> tree2;
  ASSERT_TRUE(tree2.Add(64, 128));
  ASSERT_TRUE(tree2.Add(32, 64));
  ASSERT_TRUE(tree2.Add(96, 192));
  Btree<int, int>::Iterator begin2 = tree2.Begin();

  EXPECT_FALSE(begin1 == begin2);
  EXPECT_TRUE(begin1 != begin2);
}

TEST(Iterators, IteratorDifferentNodes) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  Btree<int, int>::Iterator it1 = tree.Begin();
  Btree<int, int>::Iterator it2 = tree.Begin();
  Btree<int, int>::Iterator it_temp = it2++;

  EXPECT_TRUE(it1 == it_temp);
  EXPECT_FALSE(it1 == it2);
}

TEST(ReverseIterators, DefaultIterators) {
  Btree<int, int> tree;
  Btree<int, int>::ReverseIterator begin = tree.Rbegin();
  Btree<int, int>::ReverseIterator end = tree.Rend();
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
    begin.Key();
  } catch (std::exception &e) {
    catched = true;
  }
  EXPECT_TRUE(catched);
}

TEST(ReverseIterators, IteratorSmallTree) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  Btree<int, int>::ReverseIterator begin = tree.Rbegin();
  ASSERT_EQ(begin.Key(), 96);
  ASSERT_EQ(*begin, 192);
  ++begin;
  ASSERT_EQ(begin.Key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.Key(), 32);
  ASSERT_EQ(*begin, 64);
  ++begin;
  EXPECT_TRUE(begin == tree.Rend());
}

TEST(ReverseIterators, IteratorSmallTreeGetBack) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  Btree<int, int>::ReverseIterator begin = tree.Rbegin();
  ASSERT_EQ(begin.Key(), 96);
  ASSERT_EQ(*begin, 192);
  ++begin;
  ASSERT_EQ(begin.Key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.Key(), 32);
  ASSERT_EQ(*begin, 64);
  --begin;
  ASSERT_EQ(begin.Key(), 64);
  ASSERT_EQ(*begin, 128);
  --begin;
  ASSERT_EQ(begin.Key(), 96);
  ASSERT_EQ(*begin, 192);
  EXPECT_FALSE(begin == tree.Rend());
}

TEST(ReverseIterators, IteratorSmallTreeGetBackInfinity) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  Btree<int, int>::ReverseIterator begin = tree.Rbegin();
  ASSERT_EQ(begin.Key(), 96);
  ASSERT_EQ(*begin, 192);
  ++begin;
  ASSERT_EQ(begin.Key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.Key(), 32);
  ASSERT_EQ(*begin, 64);
  --begin;
  --begin;
  --begin;
  --begin;
  --begin;
  --begin;
  EXPECT_EQ(begin.Key(), 96);
  EXPECT_EQ(*begin, 192);
  EXPECT_FALSE(begin == tree.Rend());
  ++begin;
  EXPECT_EQ(begin.Key(), 64);
  EXPECT_EQ(*begin, 128);
  EXPECT_FALSE(begin == tree.Rend());
}

TEST(ReverseIterators, IteratorDifferentTrees) {
  Btree<int, int> tree1;
  ASSERT_TRUE(tree1.Add(64, 128));
  ASSERT_TRUE(tree1.Add(32, 64));
  ASSERT_TRUE(tree1.Add(96, 192));
  Btree<int, int>::ReverseIterator begin1 = tree1.Rbegin();

  Btree<int, int> tree2;
  ASSERT_TRUE(tree2.Add(64, 128));
  ASSERT_TRUE(tree2.Add(32, 64));
  ASSERT_TRUE(tree2.Add(96, 192));
  Btree<int, int>::ReverseIterator begin2 = tree2.Rbegin();

  EXPECT_FALSE(begin1 == begin2);
  EXPECT_TRUE(begin1 != begin2);
}

TEST(ReverseIterators, IteratorDifferentNodes) {
  Btree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  Btree<int, int>::ReverseIterator it1 = tree.Rbegin();
  Btree<int, int>::ReverseIterator it2 = tree.Rbegin();
  Btree<int, int>::ReverseIterator it_temp = it2++;

  EXPECT_TRUE(it1 == it_temp);
  EXPECT_FALSE(it1 == it2);
}
// RBTREE
TEST(EmptyRB, IsEmpty) {
  RBtree<int, int> tree;
  EXPECT_TRUE(tree.Empty());
}

TEST(EmptyRB, Size) {
  RBtree<int, int> tree;
  EXPECT_EQ(tree.Size(), 0);
}

TEST(EmptyRB, Get) {
  RBtree<int, int> tree;
  bool thrown = false;
  try {
    tree.Get(0);
  } catch (std::out_of_range &e) {
    thrown = true;
  }
  EXPECT_TRUE(thrown);
}

TEST(EmptyRB, Remove) {
  RBtree<int, int> tree;
  int key = 5;
  EXPECT_FALSE(tree.Remove(key));
}

TEST(EmptyRB, Add) {
  RBtree<int, int> tree;
  int key = 5;
  int value = 54;
  EXPECT_TRUE(tree.Add(key, value));
}

TEST(EmptyRB, AssignEmpty) {
  RBtree<int, int> tree;
  RBtree<int, int> tree2;
  tree = tree2;
  EXPECT_EQ(tree.Size(), 0);
  EXPECT_EQ(tree2.Size(), 0);
  EXPECT_TRUE(tree.Empty());
}

TEST(EmptyRB, AssignFilled) {
  RBtree<int, int> tree;
  RBtree<int, int> tree2;
  ASSERT_TRUE(tree2.Add(5, 54));
  ASSERT_TRUE(tree2.Add(6, 64));
  ASSERT_TRUE(tree2.Add(3, 74));
  ASSERT_TRUE(tree2.Add(1, 84));
  ASSERT_TRUE(tree2.Add(4, 94));
  ASSERT_EQ(tree2.Size(), 5);
  tree = tree2;
  EXPECT_EQ(tree.Size(), 5);
  EXPECT_FALSE(tree.Empty());
}

TEST(EmptyRB, Clear) {
  RBtree<int, int> tree;
  ASSERT_EQ(tree.Size(), 0);
  tree.Clear();
  EXPECT_EQ(tree.Size(), 0);
  EXPECT_TRUE(tree.Empty());
}

TEST(GeneralRB, AddSameKey) {
  RBtree<int, int> tree;
  int key = 5;
  int value = 54;
  EXPECT_TRUE(tree.Add(key, value));
  EXPECT_FALSE(tree.Add(key, value));
  EXPECT_FALSE(tree.Add(key, value * 2));
}

TEST(GeneralRB, AddSameValue) {
  RBtree<int, int> tree;
  int key = 8;
  int value = 54;
  EXPECT_TRUE(tree.Add(key, value));
  EXPECT_TRUE(tree.Add(key * 2, value));
  EXPECT_TRUE(tree.Add(key / 2, value));
}

TEST(GeneralRB, AddMany) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  EXPECT_TRUE(tree.Add(key, value));
  EXPECT_TRUE(tree.Add(key * 2, value * 2));
  EXPECT_TRUE(tree.Add(key / 2, value / 2));
  EXPECT_TRUE(tree.Add(key * 4, value * 4));
  EXPECT_TRUE(tree.Add(key / 4, value / 4));
  EXPECT_TRUE(tree.Add(key * 8, value * 8));
  EXPECT_TRUE(tree.Add(key / 8, value / 8));
  EXPECT_TRUE(tree.Add(key * 16, value * 16));
  EXPECT_TRUE(tree.Add(key / 16, value / 16));
  EXPECT_EQ(tree.Size(), 9);
}

TEST(GeneralRB, RemoveSingleRoot) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_EQ(tree.Size(), 1);
  EXPECT_TRUE(tree.Remove(key));
  EXPECT_EQ(tree.Size(), 0);
}

TEST(GeneralRB, RemoveRootOnlyOneLeft) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key / 2, value / 2));
  ASSERT_EQ(tree.Size(), 2);
  // tree.Print();
  EXPECT_TRUE(tree.Remove(key));
  EXPECT_EQ(tree.Size(), 1);
  // tree.Print();
}

TEST(GeneralRB, RemoveRootOnlyOneRight) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key * 2, value * 2));
  ASSERT_EQ(tree.Size(), 2);
  // tree.Print();
  EXPECT_TRUE(tree.Remove(key));
  EXPECT_EQ(tree.Size(), 1);
  // tree.Print();
}

TEST(GeneralRB, RemoveRootOnlyImmediateChildren) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key * 2, value * 2));
  ASSERT_TRUE(tree.Add(key / 2, value / 2));
  ASSERT_EQ(tree.Size(), 3);
  // tree.Print();
  EXPECT_TRUE(tree.Remove(key));
  EXPECT_EQ(tree.Size(), 2);
  // tree.Print();
}

TEST(GeneralRB, RemoveRoot) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key * 2, value * 2));
  ASSERT_TRUE(tree.Add(key / 2, value / 2));
  ASSERT_TRUE(tree.Add(key * 4, value * 4));
  ASSERT_TRUE(tree.Add(key / 4, value / 4));
  ASSERT_TRUE(tree.Add(key * 8, value * 8));
  ASSERT_TRUE(tree.Add(key / 8, value / 8));
  ASSERT_TRUE(tree.Add(key * 16, value * 16));
  ASSERT_TRUE(tree.Add(key / 16, value / 16));
  ASSERT_EQ(tree.Size(), 9);
  // tree.Print();
  EXPECT_TRUE(tree.Remove(key));
  EXPECT_EQ(tree.Size(), 8);
  // tree.Print();
}

TEST(GeneralRB, RemoveNoChildrenLeftmost1) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 64;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key * 2, value * 2));
  ASSERT_TRUE(tree.Add(key / 2, value / 2));
  ASSERT_EQ(tree.Size(), 3);
  // tree.Print();
  EXPECT_TRUE(tree.Remove(key / 2));
  EXPECT_EQ(tree.Size(), 2);
  // tree.Print();
}

TEST(GeneralRB, RemoveNoChildrenLeftmost2) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key * 2, value * 2));
  ASSERT_TRUE(tree.Add(key / 2, value / 2));
  ASSERT_TRUE(tree.Add(key * 4, value * 4));
  ASSERT_TRUE(tree.Add(key / 4, value / 4));
  ASSERT_EQ(tree.Size(), 5);
  // tree.Print();
  EXPECT_TRUE(tree.Remove(key / 4));
  EXPECT_EQ(tree.Size(), 4);
  // tree.Print();
}

TEST(GeneralRB, RemoveNoChildrenLeftmost3) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key * 2, value * 2));
  ASSERT_TRUE(tree.Add(key / 2, value / 2));
  ASSERT_TRUE(tree.Add(key * 4, value * 4));
  ASSERT_TRUE(tree.Add(key / 4, value / 4));
  ASSERT_TRUE(tree.Add(key * 8, value * 8));
  ASSERT_TRUE(tree.Add(key / 8, value / 8));
  ASSERT_TRUE(tree.Add(key * 16, value * 16));
  ASSERT_TRUE(tree.Add(key / 16, value / 16));
  ASSERT_EQ(tree.Size(), 9);
  // tree.Print();
  EXPECT_TRUE(tree.Remove(key / 16));
  EXPECT_EQ(tree.Size(), 8);
  // tree.Print();
}

TEST(GeneralRB, RemoveNoChildrenRightmost) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key * 2, value * 2));
  ASSERT_TRUE(tree.Add(key / 2, value / 2));
  ASSERT_TRUE(tree.Add(key * 4, value * 4));
  ASSERT_TRUE(tree.Add(key / 4, value / 4));
  ASSERT_TRUE(tree.Add(key * 8, value * 8));
  ASSERT_TRUE(tree.Add(key / 8, value / 8));
  ASSERT_TRUE(tree.Add(key * 16, value * 16));
  ASSERT_TRUE(tree.Add(key / 16, value / 16));
  ASSERT_EQ(tree.Size(), 9);
  // tree.Print();
  EXPECT_TRUE(tree.Remove(key * 16));
  EXPECT_EQ(tree.Size(), 8);
  // tree.Print();
}

TEST(GeneralRB, RemoveNoChildrenNoLeft) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key * 2, value * 2));
  ASSERT_TRUE(tree.Add(key / 2, value / 2));
  ASSERT_TRUE(tree.Add(key * 4, value * 4));
  ASSERT_TRUE(tree.Add(key / 4, value / 4));
  ASSERT_TRUE(tree.Add(key * 8, value * 8));
  ASSERT_TRUE(tree.Add(key / 8, value / 8));
  ASSERT_TRUE(tree.Add(key * 16, value * 16));
  ASSERT_TRUE(tree.Add(key / 16, value / 16));
  ASSERT_EQ(tree.Size(), 9);
  // tree.Print();
  EXPECT_TRUE(tree.Remove(key / 8));
  EXPECT_EQ(tree.Size(), 8);
  // tree.Print();
}

TEST(GeneralRB, RemoveNoChildrenNoRight) {
  RBtree<int, int> tree;
  int key = 64;
  int value = 128;
  ASSERT_TRUE(tree.Add(key, value));
  ASSERT_TRUE(tree.Add(key * 2, value * 2));
  ASSERT_TRUE(tree.Add(key / 2, value / 2));
  ASSERT_TRUE(tree.Add(key * 4, value * 4));
  ASSERT_TRUE(tree.Add(key / 4, value / 4));
  ASSERT_TRUE(tree.Add(key * 8, value * 8));
  ASSERT_TRUE(tree.Add(key / 8, value / 8));
  ASSERT_TRUE(tree.Add(key * 16, value * 16));
  ASSERT_TRUE(tree.Add(key / 16, value / 16));
  ASSERT_EQ(tree.Size(), 9);
  // tree.Print();
  EXPECT_TRUE(tree.Remove(key * 4));
  EXPECT_EQ(tree.Size(), 8);
  // tree.Print();
}

TEST(GeneralRB, RemoveLeftmostLeaf) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  ASSERT_TRUE(tree.Add(16, 32));
  ASSERT_TRUE(tree.Add(48, 96));
  ASSERT_TRUE(tree.Add(8, 16));
  // tree.Print();
  EXPECT_TRUE(tree.Remove(8));
  EXPECT_EQ(tree.Size(), 5);
  // tree.Print();
}

TEST(GeneralRB, RemoveRightmostLeaf) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  ASSERT_TRUE(tree.Add(80, 160));
  ASSERT_TRUE(tree.Add(112, 224));
  ASSERT_TRUE(tree.Add(120, 240));
  // tree.Print();
  EXPECT_TRUE(tree.Remove(120));
  EXPECT_EQ(tree.Size(), 5);
  // tree.Print();
}

TEST(GeneralRB, RemoveMiddleLeaf) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  ASSERT_TRUE(tree.Add(48, 96));
  ASSERT_TRUE(tree.Add(40, 80));
  ASSERT_TRUE(tree.Add(44, 88));
  // tree.Print();
  EXPECT_TRUE(tree.Remove(44));
  EXPECT_EQ(tree.Size(), 5);
  // tree.Print();
}

TEST(GeneralRB, RemoveAllCases) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  ASSERT_TRUE(tree.Add(16, 32));
  ASSERT_TRUE(tree.Add(48, 96));
  ASSERT_TRUE(tree.Add(80, 160));
  ASSERT_TRUE(tree.Add(112, 224));
  ASSERT_TRUE(tree.Add(8, 16));
  ASSERT_TRUE(tree.Add(120, 240));
  // tree.Print();
  EXPECT_TRUE(tree.Remove(8));
  EXPECT_TRUE(tree.Remove(120));
  EXPECT_TRUE(tree.Remove(48));
  EXPECT_TRUE(tree.Remove(64));
  EXPECT_EQ(tree.Size(), 5);
  // tree.Print();
}

TEST(GeneralRB, RemoveNonPresent) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  ASSERT_TRUE(tree.Add(16, 32));
  ASSERT_TRUE(tree.Add(48, 96));
  ASSERT_TRUE(tree.Add(80, 160));
  ASSERT_TRUE(tree.Add(112, 224));
  ASSERT_TRUE(tree.Add(8, 16));
  ASSERT_TRUE(tree.Add(120, 240));
  // tree.Print();
  EXPECT_FALSE(tree.Remove(1000));
  EXPECT_EQ(tree.Size(), 9);
  // tree.Print();
}

TEST(GeneralRB, RemoveDeepestLeavesFirst) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  ASSERT_TRUE(tree.Add(16, 32));
  ASSERT_TRUE(tree.Add(48, 96));
  ASSERT_TRUE(tree.Add(80, 160));
  ASSERT_TRUE(tree.Add(112, 224));
  ASSERT_TRUE(tree.Add(8, 16));
  ASSERT_TRUE(tree.Add(56, 112));
  ASSERT_TRUE(tree.Add(88, 176));
  ASSERT_TRUE(tree.Add(120, 240));
  // tree.Print();
  EXPECT_TRUE(tree.Remove(8));
  EXPECT_TRUE(tree.Remove(56));
  EXPECT_TRUE(tree.Remove(88));
  EXPECT_TRUE(tree.Remove(120));
  EXPECT_TRUE(tree.Remove(16));
  EXPECT_TRUE(tree.Remove(48));
  EXPECT_TRUE(tree.Remove(80));
  EXPECT_TRUE(tree.Remove(112));
  EXPECT_TRUE(tree.Remove(32));
  EXPECT_TRUE(tree.Remove(96));
  EXPECT_TRUE(tree.Remove(64));
  EXPECT_TRUE(tree.Empty());
  EXPECT_EQ(tree.Size(), 0);
}

TEST(GeneralRB, RemoveAllByRoot) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  ASSERT_TRUE(tree.Add(16, 32));
  ASSERT_TRUE(tree.Add(48, 96));
  ASSERT_TRUE(tree.Add(80, 160));
  ASSERT_TRUE(tree.Add(112, 224));
  ASSERT_TRUE(tree.Add(8, 16));
  ASSERT_TRUE(tree.Add(56, 112));
  ASSERT_TRUE(tree.Add(88, 176));
  ASSERT_TRUE(tree.Add(120, 240));
  // tree.Print();
  EXPECT_TRUE(tree.Remove(64));
  EXPECT_TRUE(tree.Remove(80));
  EXPECT_TRUE(tree.Remove(88));
  EXPECT_TRUE(tree.Remove(96));
  EXPECT_TRUE(tree.Remove(112));
  EXPECT_TRUE(tree.Remove(120));
  EXPECT_TRUE(tree.Remove(32));
  EXPECT_TRUE(tree.Remove(48));
  EXPECT_TRUE(tree.Remove(56));
  EXPECT_TRUE(tree.Remove(16));
  EXPECT_TRUE(tree.Remove(8));
  EXPECT_TRUE(tree.Empty());
  EXPECT_EQ(tree.Size(), 0);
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
  ASSERT_TRUE(tree.Add(1, 1));
  ASSERT_TRUE(tree.Add(11, 11));
  ASSERT_TRUE(tree.Add(12, 12));
  ASSERT_TRUE(tree.Add(69, 69));
  ASSERT_TRUE(tree.Add(4, 4));
  ASSERT_TRUE(tree.Add(14, 14));
  ASSERT_TRUE(tree.Add(82, 82));
  ASSERT_TRUE(tree.Add(50, 50));
  ASSERT_TRUE(tree.Add(77, 77));
  ASSERT_TRUE(tree.Add(3, 3));
  // tree.Print();
  EXPECT_TRUE(tree.Remove(1));
  // tree.Print();
  EXPECT_TRUE(tree.Remove(11));
  // tree.Print();
  EXPECT_TRUE(tree.Remove(12));
  // tree.Print();
  EXPECT_TRUE(tree.Remove(69));
  // tree.Print();
  EXPECT_TRUE(tree.Remove(4));
  // tree.Print();
  EXPECT_TRUE(tree.Remove(14));
  // tree.Print();
  EXPECT_TRUE(tree.Remove(82));
  // tree.Print();
  EXPECT_TRUE(tree.Remove(50));
  // tree.Print();
  EXPECT_TRUE(tree.Remove(77));
  // tree.Print();
  EXPECT_TRUE(tree.Remove(3));
  // tree.Print();
  EXPECT_EQ(tree.Size(), 0);
  EXPECT_TRUE(tree.Empty());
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
      ASSERT_TRUE(tree.Add(key, key * 2));
      // tree.Print();
      // std::cout << "==========\n";
    }
  }

  ASSERT_EQ(tree.Size(), unique_keys.size());

  for (int key : unique_keys) {
    EXPECT_EQ(tree.Get(key), key * 2);
  }

  std::vector<int> keys_to_remove(unique_keys.begin(), unique_keys.end());
  std::shuffle(keys_to_remove.begin(), keys_to_remove.end(), rng);

  // std::cout << "Removing keys:\n";
  for (int key : keys_to_remove) {
    // std::cout << "key: " << key << std::endl;
    EXPECT_TRUE(tree.Remove(key));
    // tree.Print();
    // std::cout << "==========" << std::endl;
  }

  EXPECT_TRUE(tree.Empty());
}

TEST(GeneralRB, AssignEmpty) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.Add(5, 54));
  ASSERT_TRUE(tree.Add(6, 64));
  ASSERT_TRUE(tree.Add(3, 74));
  ASSERT_TRUE(tree.Add(1, 84));
  ASSERT_TRUE(tree.Add(4, 94));
  ASSERT_EQ(tree.Size(), 5);
  RBtree<int, int> tree2;
  tree = tree2;
  EXPECT_EQ(tree.Size(), 0);
  EXPECT_EQ(tree2.Size(), 0);
  EXPECT_TRUE(tree.Empty());
}

TEST(GeneralRB, AssignFilled) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.Add(5, 54));
  ASSERT_TRUE(tree.Add(6, 64));
  ASSERT_TRUE(tree.Add(3, 74));
  ASSERT_EQ(tree.Size(), 3);
  RBtree<int, int> tree2;
  ASSERT_TRUE(tree2.Add(5, 54));
  ASSERT_TRUE(tree2.Add(6, 64));
  ASSERT_TRUE(tree2.Add(3, 74));
  ASSERT_TRUE(tree2.Add(1, 84));
  ASSERT_TRUE(tree2.Add(4, 94));
  ASSERT_EQ(tree2.Size(), 5);
  tree = tree2;
  EXPECT_EQ(tree.Size(), 5);
  EXPECT_FALSE(tree.Empty());
}

TEST(GeneralRB, Clear) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.Add(5, 54));
  ASSERT_TRUE(tree.Add(6, 64));
  ASSERT_TRUE(tree.Add(3, 74));
  ASSERT_EQ(tree.Size(), 3);
  tree.Clear();
  EXPECT_EQ(tree.Size(), 0);
  EXPECT_TRUE(tree.Empty());
}

TEST(CopyRB, Empty) {
  RBtree<int, int> tree1;
  RBtree<int, int> tree2(tree1);
  EXPECT_EQ(tree2.Size(), tree1.Size());
  EXPECT_EQ(tree2.Empty(), tree1.Empty());
}

TEST(CopyRB, One) {
  RBtree<int, int> tree1;
  ASSERT_TRUE(tree1.Add(5, 10));
  RBtree<int, int> tree2(tree1);
  EXPECT_EQ(tree2.Size(), tree1.Size());
  EXPECT_EQ(tree2.Empty(), tree1.Empty());
  EXPECT_EQ(tree2.Get(5), tree1.Get(5));
}

TEST(CopyRB, Big) {
  constexpr int max_sz1 = 100;
  constexpr int max_key = 150;

  RBtree<int, int> tree1;

  std::set<int> used_keys;

  std::mt19937 rng(42);
  std::uniform_int_distribution<int> dist_key(1, max_key);
  std::uniform_int_distribution<int> dist_val(1, 1000);

  while (tree1.Size() < max_sz1) {
    int key = dist_key(rng);
    int value = dist_val(rng);
    if (tree1.Add(key, value)) used_keys.insert(key);
  }

  RBtree<int, int> tree2(tree1);

  for (std::set<int>::const_iterator it = used_keys.begin();
       it != used_keys.end(); ++it) {
    int key = *it;
    EXPECT_EQ(tree1.Get(key), tree1.Get(key));
  }

  EXPECT_EQ(tree2.Size(), tree1.Size());
  EXPECT_EQ(tree2.Empty(), tree1.Empty());
}

TEST(IteratorsRB, DefaultIterators) {
  RBtree<int, int> tree;
  RBtree<int, int>::Iterator begin = tree.Begin();
  RBtree<int, int>::Iterator end = tree.End();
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
    begin.Key();
  } catch (std::exception &e) {
    catched = true;
  }
  EXPECT_TRUE(catched);
}

TEST(IteratorsRB, IteratorSmallTree) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  RBtree<int, int>::Iterator begin = tree.Begin();
  ASSERT_EQ(begin.Key(), 32);
  ASSERT_EQ(*begin, 64);
  ++begin;
  ASSERT_EQ(begin.Key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.Key(), 96);
  ASSERT_EQ(*begin, 192);
  ++begin;
  EXPECT_TRUE(begin == tree.End());
}

TEST(IteratorsRB, IteratorSmallTreeGetBack) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  RBtree<int, int>::Iterator begin = tree.Begin();
  ASSERT_EQ(begin.Key(), 32);
  ASSERT_EQ(*begin, 64);
  ++begin;
  ASSERT_EQ(begin.Key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.Key(), 96);
  ASSERT_EQ(*begin, 192);
  --begin;
  ASSERT_EQ(begin.Key(), 64);
  ASSERT_EQ(*begin, 128);
  --begin;
  ASSERT_EQ(begin.Key(), 32);
  ASSERT_EQ(*begin, 64);
  EXPECT_FALSE(begin == tree.End());
}

TEST(IteratorsRB, IteratorSmallTreeGetBackInfinity) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  RBtree<int, int>::Iterator begin = tree.Begin();
  ASSERT_EQ(begin.Key(), 32);
  ASSERT_EQ(*begin, 64);
  ++begin;
  ASSERT_EQ(begin.Key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.Key(), 96);
  ASSERT_EQ(*begin, 192);
  --begin;
  --begin;
  --begin;
  --begin;
  --begin;
  --begin;
  EXPECT_EQ(begin.Key(), 32);
  EXPECT_EQ(*begin, 64);
  EXPECT_FALSE(begin == tree.End());
  ++begin;
  EXPECT_EQ(begin.Key(), 64);
  EXPECT_EQ(*begin, 128);
  EXPECT_FALSE(begin == tree.End());
}

TEST(IteratorsRB, IteratorDifferentTrees) {
  RBtree<int, int> tree1;
  ASSERT_TRUE(tree1.Add(64, 128));
  ASSERT_TRUE(tree1.Add(32, 64));
  ASSERT_TRUE(tree1.Add(96, 192));
  RBtree<int, int>::Iterator begin1 = tree1.Begin();

  RBtree<int, int> tree2;
  ASSERT_TRUE(tree2.Add(64, 128));
  ASSERT_TRUE(tree2.Add(32, 64));
  ASSERT_TRUE(tree2.Add(96, 192));
  RBtree<int, int>::Iterator begin2 = tree2.Begin();

  EXPECT_FALSE(begin1 == begin2);
  EXPECT_TRUE(begin1 != begin2);
}

TEST(IteratorsRB, IteratorDifferentNodes) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  RBtree<int, int>::Iterator it1 = tree.Begin();
  RBtree<int, int>::Iterator it2 = tree.Begin();
  RBtree<int, int>::Iterator it_temp = it2++;

  EXPECT_TRUE(it1 == it_temp);
  EXPECT_FALSE(it1 == it2);
}

TEST(ReverseIteratorsRB, DefaultIterators) {
  RBtree<int, int> tree;
  RBtree<int, int>::ReverseIterator begin = tree.Rbegin();
  RBtree<int, int>::ReverseIterator end = tree.Rend();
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
    begin.Key();
  } catch (std::exception &e) {
    catched = true;
  }
  EXPECT_TRUE(catched);
}

TEST(ReverseIteratorsRB, IteratorSmallTree) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  RBtree<int, int>::ReverseIterator begin = tree.Rbegin();
  ASSERT_EQ(begin.Key(), 96);
  ASSERT_EQ(*begin, 192);
  ++begin;
  ASSERT_EQ(begin.Key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.Key(), 32);
  ASSERT_EQ(*begin, 64);
  ++begin;
  EXPECT_TRUE(begin == tree.Rend());
}

TEST(ReverseIteratorsRB, IteratorSmallTreeGetBack) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  RBtree<int, int>::ReverseIterator begin = tree.Rbegin();
  ASSERT_EQ(begin.Key(), 96);
  ASSERT_EQ(*begin, 192);
  ++begin;
  ASSERT_EQ(begin.Key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.Key(), 32);
  ASSERT_EQ(*begin, 64);
  --begin;
  ASSERT_EQ(begin.Key(), 64);
  ASSERT_EQ(*begin, 128);
  --begin;
  ASSERT_EQ(begin.Key(), 96);
  ASSERT_EQ(*begin, 192);
  EXPECT_FALSE(begin == tree.Rend());
}

TEST(ReverseIteratorsRB, IteratorSmallTreeGetBackInfinity) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  RBtree<int, int>::ReverseIterator begin = tree.Rbegin();
  ASSERT_EQ(begin.Key(), 96);
  ASSERT_EQ(*begin, 192);
  ++begin;
  ASSERT_EQ(begin.Key(), 64);
  ASSERT_EQ(*begin, 128);
  ++begin;
  ASSERT_EQ(begin.Key(), 32);
  ASSERT_EQ(*begin, 64);
  --begin;
  --begin;
  --begin;
  --begin;
  --begin;
  --begin;
  EXPECT_EQ(begin.Key(), 96);
  EXPECT_EQ(*begin, 192);
  EXPECT_FALSE(begin == tree.Rend());
  ++begin;
  EXPECT_EQ(begin.Key(), 64);
  EXPECT_EQ(*begin, 128);
  EXPECT_FALSE(begin == tree.Rend());
}

TEST(ReverseIteratorsRB, IteratorDifferentTrees) {
  RBtree<int, int> tree1;
  ASSERT_TRUE(tree1.Add(64, 128));
  ASSERT_TRUE(tree1.Add(32, 64));
  ASSERT_TRUE(tree1.Add(96, 192));
  RBtree<int, int>::ReverseIterator begin1 = tree1.Rbegin();

  RBtree<int, int> tree2;
  ASSERT_TRUE(tree2.Add(64, 128));
  ASSERT_TRUE(tree2.Add(32, 64));
  ASSERT_TRUE(tree2.Add(96, 192));
  RBtree<int, int>::ReverseIterator begin2 = tree2.Rbegin();

  EXPECT_FALSE(begin1 == begin2);
  EXPECT_TRUE(begin1 != begin2);
}

TEST(ReverseIteratorsRB, IteratorDifferentNodes) {
  RBtree<int, int> tree;
  ASSERT_TRUE(tree.Add(64, 128));
  ASSERT_TRUE(tree.Add(32, 64));
  ASSERT_TRUE(tree.Add(96, 192));
  RBtree<int, int>::ReverseIterator it1 = tree.Rbegin();
  RBtree<int, int>::ReverseIterator it2 = tree.Rbegin();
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

void map_random_test_insert(s21::map<int, int> &s21_map,
                            std::map<int, int> &std_map,
                            std::vector<std::pair<int, int>> &inserted, int key,
                            int value) {
  auto [it1, inserted1] = s21_map.insert({key, value});
  auto [it2, inserted2] = std_map.insert({key, value});
  EXPECT_EQ(inserted1, inserted2);
  if (inserted1) inserted.emplace_back(key, value);
}

void map_random_test_insert_or_assign(
    s21::map<int, int> &s21_map, std::map<int, int> &std_map,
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

void map_random_test_op_brackets(s21::map<int, int> &s21_map,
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

void map_random_test_at(s21::map<int, int> &s21_map,
                        std::map<int, int> &std_map, int key) {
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

void map_random_test_size(s21::map<int, int> &s21_map,
                          std::map<int, int> &std_map) {
  EXPECT_EQ(s21_map.size(), std_map.size());
  EXPECT_EQ(s21_map.empty(), std_map.empty());
}

void map_random_test_iterator(s21::map<int, int> &s21_map,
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

void map_random_test_erase(s21::map<int, int> &s21_map,
                           std::map<int, int> &std_map,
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

void map_random_test_final_checks(s21::map<int, int> &s21_map,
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
  s21::map<int, int> s21_map;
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

}  // namespace test
}  // namespace s21