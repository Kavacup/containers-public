#ifndef S21_MULTISET_TPP_
#define S21_MULTISET_TPP_

#include "s21_multiset.h"

namespace s21 {

// Реализация методов multiset
template <typename Key>
multiset<Key>::multiset()
    : root(nullptr), nil(new Node(Key(), nullptr, false)), size_(0) {
  nil->left = nil->right = nil->parent = nil;
  root = nil;
}

template <typename Key>
multiset<Key>::multiset(std::initializer_list<value_type> const& items)
    : multiset() {
  for (const auto& item : items) {
    insert(item);
  }
}

template <typename Key>
multiset<Key>::multiset(const multiset& other) : multiset() {
  if (other.root != other.nil) {
    root = copy_tree(other.root, nil);
    size_ = other.size_;
  }
}

template <typename Key>
multiset<Key>::multiset(multiset&& other) noexcept
    : root(other.root), nil(other.nil), size_(other.size_) {
  other.root = other.nil;
  other.size_ = 0;
}

template <typename Key>
multiset<Key>::~multiset() {
  clear_tree(root);
  delete nil;
}

template <typename Key>
multiset<Key>& multiset<Key>::operator=(const multiset& other) {
  if (this != &other) {
    clear();
    if (other.root != other.nil) {
      root = copy_tree(other.root, nil);
      size_ = other.size_;
    }
  }
  return *this;
}

template <typename Key>
multiset<Key>& multiset<Key>::operator=(multiset&& other) noexcept {
  if (this != &other) {
    clear_tree(root);
    delete nil;

    root = other.root;
    nil = other.nil;
    size_ = other.size_;

    other.root = other.nil;
    other.size_ = 0;
  }
  return *this;
}

// Итераторы
template <typename Key>
typename multiset<Key>::iterator multiset<Key>::begin() const {
  return iterator(minimum(root), nil);
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::end() const {
  return iterator(nil, nil);
}

// Ёмкость
template <typename Key>
bool multiset<Key>::empty() const {
  return size_ == 0;
}

template <typename Key>
typename multiset<Key>::size_type multiset<Key>::size() const {
  return size_;
}

template <typename Key>
typename multiset<Key>::size_type multiset<Key>::max_size() const {
  return std::numeric_limits<size_type>::max() / sizeof(Node) / 2;
}

// Модификаторы
template <typename Key>
void multiset<Key>::clear() {
  clear_tree(root);
  root = nil;
  size_ = 0;
}

template <typename Key>
std::pair<typename multiset<Key>::iterator, bool> multiset<Key>::insert(
    const value_type& value) {
  Node* y = nil;
  Node* x = root;
  while (x != nil) {
    y = x;
    if (value < x->value) {
      x = x->left;
    } else {
      x = x->right;
    }
  }
  Node* z = new Node(value, y);
  if (y == nil) {
    root = z;
  } else if (z->value < y->value) {
    y->left = z;
  } else {
    y->right = z;
  }
  z->left = z->right = nil;
  insert_fixup(z);
  size_++;
  return std::make_pair(iterator(z, nil), true);
}

// Insert_many для multiset
template <typename Key>
template <typename... Args>
std::vector<std::pair<typename multiset<Key>::iterator, bool>>
multiset<Key>::insert_many(Args&&... args) {
  std::vector<std::pair<iterator, bool>> result;
  (result.push_back(insert(std::forward<Args>(args)), ...);
  return result;
}

}  // namespace s21

#endif  // S21_MULTISET_TPP_