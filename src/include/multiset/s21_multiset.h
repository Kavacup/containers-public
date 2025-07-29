#ifndef S21_MULTISET_H_
#define S21_MULTISET_H_

#include <stdexcept>

#include "../vector/s21_vector.h"

namespace s21 {

template <typename Key>
class multiset {
 public:
  using key_type = Key;
  using value_type = Key;
  using reference = value_type&;
  using const_reference = const value_type&;
  using size_type = size_t;

  struct Node {
    value_type value;
    Node* left;
    Node* right;
    Node* parent;
    bool is_red;

    Node(const value_type& val = value_type(), Node* p = nullptr,
         bool red = true)
        : value(val), left(nullptr), right(nullptr), parent(p), is_red(red) {}
  };

  class iterator {
   public:
    iterator() : current_(nullptr), nil_(nullptr) {}
    iterator(Node* node, Node* nil) : current_(node), nil_(nil) {}

    reference operator*() const;
    iterator& operator++();
    iterator operator++(int);
    iterator& operator--();
    iterator operator--(int);
    bool operator==(const iterator& other) const;
    bool operator!=(const iterator& other) const;

    Node* node() const { return current_; }

   private:
    Node* current_;
    Node* nil_;
  };

  multiset();
  multiset(std::initializer_list<value_type> const& items);
  multiset(const multiset& other);
  multiset(multiset&& other) noexcept;
  ~multiset();

  multiset& operator=(const multiset& other);
  multiset& operator=(multiset&& other) noexcept;

  iterator begin() const;
  iterator end() const;

  bool empty() const;
  size_type size() const;
  size_type max_size() const;

  void clear();
  iterator insert(const value_type& value);
  void erase(iterator pos);
  void swap(multiset& other);
  void merge(multiset& other);

  size_type count(const Key& key) const;
  iterator find(const Key& key) const;
  bool contains(const Key& key) const;
  std::pair<iterator, iterator> equal_range(const Key& key) const;
  iterator lower_bound(const Key& key) const;
  iterator upper_bound(const Key& key) const;
  template <typename... Args>
  vector<std::pair<iterator, bool>> insert_many(Args&&... args);

 private:
  Node* nil;  // Объявляем первым
  Node* root;
  size_type size_;

  void left_rotate(Node* x);
  void right_rotate(Node* y);
  void insert_fixup_rotation_1(Node** z);
  void insert_fixup_rotation_2(Node** z);
  void insert_fixup(Node* z);
  void transplant(Node* u, Node* v);
  void erase_fixup_case_1(Node** x);
  void erase_fixup_case_2(Node** x);
  void erase_fixup(Node* x);
  Node* minimum(Node* node) const;
  Node* maximum(Node* node) const;
  void clear_tree(Node* node);
  Node* copy_tree(Node* node, Node* parent);
};

}  // namespace s21

#include "s21_multiset.tpp"

#endif  // S21_MULTISET_H_