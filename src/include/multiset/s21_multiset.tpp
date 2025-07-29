#ifndef S21_MULTISET_TPP_
#define S21_MULTISET_TPP_

#include <algorithm>
#include <limits>

#include "s21_multiset.h"

namespace s21 {

// Iterator implementation
template <typename Key>
typename multiset<Key>::reference multiset<Key>::iterator::operator*() const {
  if (current_ == nil_) throw std::out_of_range("Dereferencing end iterator");
  return current_->value;
}

template <typename Key>
typename multiset<Key>::iterator& multiset<Key>::iterator::operator++() {
  if (current_ != nil_) {
    if (current_->right != nil_) {
      current_ = current_->right;
      while (current_->left != nil_) current_ = current_->left;
    } else {
      Node* parent = current_->parent;
      while (parent != nil_ && current_ == parent->right) {
        current_ = parent;
        parent = parent->parent;
      }
      current_ = parent;
    }
  }
  return *this;
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::iterator::operator++(int) {
  iterator tmp = *this;
  ++(*this);
  return tmp;
}

template <typename Key>
typename multiset<Key>::iterator& multiset<Key>::iterator::operator--() {
  if (current_ == nil_) {
    // Can't decrement end iterator without access to the tree
    throw std::out_of_range("Cannot decrement end iterator");
  } else if (current_->left != nil_) {
    current_ = current_->left;
    while (current_->right != nil_) current_ = current_->right;
  } else {
    Node* parent = current_->parent;
    while (parent != nil_ && current_ == parent->left) {
      current_ = parent;
      parent = parent->parent;
    }
    current_ = parent;
  }
  return *this;
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::iterator::operator--(int) {
  iterator tmp = *this;
  --(*this);
  return tmp;
}

template <typename Key>
bool multiset<Key>::iterator::operator==(const iterator& other) const {
  return current_ == other.current_;
}

template <typename Key>
bool multiset<Key>::iterator::operator!=(const iterator& other) const {
  return current_ != other.current_;
}
/*
template <typename Key>
multiset<Key>::multiset(multiset&& other) noexcept
    : nil(other.nil),  // Инициализируем nil первым
      root(other.root),
      size_(other.size_) {
  other.root = other.nil;
  other.size_ = 0;
}
*/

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
    : multiset() {  // Создаем временный объект
  swap(other);      // Обмениваем состояние с other
}

template <typename Key>
multiset<Key>::multiset()
    : nil(new Node()),  // Инициализируем первым
      root(nil),
      size_(0) {
  // Настройка sentinel-узла
  nil->is_red = false;
  nil->left = nil;
  nil->right = nil;
  nil->parent = nil;
}

template <typename Key>
multiset<Key>::~multiset() {
  clear_tree(root);
  delete nil;
}

template <typename Key>
multiset<Key>& multiset<Key>::operator=(const multiset& other) {
  if (this != &other) {
    clear();  // Очищаем текущее дерево
    if (other.root != other.nil) {
      root = copy_tree(other.root, nil);  // Копируем дерево
      size_ = other.size_;
    } else {
      root = nil;  // Если other пуст, сбрасываем root в nil
    }
  }
  return *this;
}

// ▼▼▼ Далее идет оператор перемещающего присваивания ▼▼▼
template <typename Key>
multiset<Key>& multiset<Key>::operator=(multiset&& other) noexcept {
  if (this != &other) {
    clear();
    swap(other);
  }
  return *this;
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::begin() const {
  return iterator(minimum(root), nil);
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::end() const {
  return iterator(nil, nil);
}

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

template <typename Key>
void multiset<Key>::clear() {
  clear_tree(root);
  root = nil;
  size_ = 0;
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::insert(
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
  } else if (value < y->value) {
    y->left = z;
  } else {
    y->right = z;
  }

  z->left = nil;
  z->right = nil;
  z->is_red = true;

  insert_fixup(z);
  size_++;
  return iterator(z, nil);
}

template <typename Key>
void multiset<Key>::erase(iterator pos) {
  if (pos == end()) return;

  Node* z = pos.node();
  Node* y = z;
  Node* x;
  bool y_original_color = y->is_red;

  if (z->left == nil) {
    x = z->right;
    transplant(z, z->right);
  } else if (z->right == nil) {
    x = z->left;
    transplant(z, z->left);
  } else {
    y = minimum(z->right);
    y_original_color = y->is_red;
    x = y->right;
    if (y->parent == z) {
      x->parent = y;
    } else {
      transplant(y, y->right);
      y->right = z->right;
      y->right->parent = y;
    }
    transplant(z, y);
    y->left = z->left;
    y->left->parent = y;
    y->is_red = z->is_red;
  }

  if (!y_original_color) {
    erase_fixup(x);
  }

  delete z;
  size_--;
}

template <typename Key>
void multiset<Key>::swap(multiset& other) {
  std::swap(root, other.root);
  std::swap(nil, other.nil);
  std::swap(size_, other.size_);
}

template <typename Key>
void multiset<Key>::merge(multiset& other) {
  for (auto it = other.begin(); it != other.end(); ++it) {
    insert(*it);
  }
  other.clear();
}

template <typename Key>
typename multiset<Key>::size_type multiset<Key>::count(const Key& key) const {
  size_type cnt = 0;
  Node* current = root;

  while (current != nil) {
    if (key == current->value) {
      cnt++;
      current = current->right;
    } else if (key < current->value) {
      current = current->left;
    } else {
      current = current->right;
    }
  }
  return cnt;
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::find(const Key& key) const {
  Node* current = root;
  auto found = end();
  while (current != nil) {
    if (key == current->value) {
      found = iterator(current, nil);
      break;
    } else if (key < current->value) {
      current = current->left;
    } else {
      current = current->right;
    }
  }
  return found;
}

template <typename Key>
bool multiset<Key>::contains(const Key& key) const {
  return find(key) != end();
}

template <typename Key>
std::pair<typename multiset<Key>::iterator, typename multiset<Key>::iterator>
multiset<Key>::equal_range(const Key& key) const {
  return {lower_bound(key), upper_bound(key)};
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::lower_bound(
    const Key& key) const {
  Node* current = root;
  Node* result = nil;

  while (current != nil) {
    if (!(current->value < key)) {
      result = current;
      current = current->left;
    } else {
      current = current->right;
    }
  }

  return iterator(result, nil);
}

template <typename Key>
typename multiset<Key>::iterator multiset<Key>::upper_bound(
    const Key& key) const {
  Node* current = root;
  Node* result = nil;

  while (current != nil) {
    if (key < current->value) {
      result = current;
      current = current->left;
    } else {
      current = current->right;
    }
  }

  return iterator(result, nil);
}

template <typename Key>
template <typename... Args>
std::vector<std::pair<typename multiset<Key>::iterator, bool>>
multiset<Key>::insert_many(Args&&... args) {
  std::vector<std::pair<iterator, bool>> result;
  (result.emplace_back(insert(std::forward<Args>(args)), true), ...);
  return result;
}

// RB-tree helper methods
template <typename Key>
void multiset<Key>::left_rotate(Node* x) {
  Node* y = x->right;
  x->right = y->left;
  if (y->left != nil) {
    y->left->parent = x;
  }
  y->parent = x->parent;
  if (x->parent == nil) {
    root = y;
  } else if (x == x->parent->left) {
    x->parent->left = y;
  } else {
    x->parent->right = y;
  }
  y->left = x;
  x->parent = y;
}

template <typename Key>
void multiset<Key>::right_rotate(Node* y) {
  Node* x = y->left;
  y->left = x->right;
  if (x->right != nil) {
    x->right->parent = y;
  }
  x->parent = y->parent;
  if (y->parent == nil) {
    root = x;
  } else if (y == y->parent->right) {
    y->parent->right = x;
  } else {
    y->parent->left = x;
  }
  x->right = y;
  y->parent = x;
}

template <typename Key>
void multiset<Key>::insert_fixup_rotation_1(Node** z) {
  if (*z == (*z)->parent->right) {
    *z = (*z)->parent;
    left_rotate(*z);
  }
  (*z)->parent->is_red = false;
  (*z)->parent->parent->is_red = true;
  right_rotate((*z)->parent->parent);
}

template <typename Key>
void multiset<Key>::insert_fixup_rotation_2(Node** z) {
  if (*z == (*z)->parent->left) {
    *z = (*z)->parent;
    right_rotate(*z);
  }
  (*z)->parent->is_red = false;
  (*z)->parent->parent->is_red = true;
  left_rotate((*z)->parent->parent);
}

template <typename Key>
void multiset<Key>::insert_fixup(Node* z) {
  while (z->parent->is_red) {
    if (z->parent == z->parent->parent->left) {
      Node* y = z->parent->parent->right;
      if (y->is_red) {
        z->parent->is_red = false;
        y->is_red = false;
        z->parent->parent->is_red = true;
        z = z->parent->parent;
      } else {
        insert_fixup_rotation_1(&z);
      }
    } else {
      Node* y = z->parent->parent->left;
      if (y->is_red) {
        z->parent->is_red = false;
        y->is_red = false;
        z->parent->parent->is_red = true;
        z = z->parent->parent;
      } else {
        insert_fixup_rotation_2(&z);
      }
    }
  }
  root->is_red = false;
}

template <typename Key>
void multiset<Key>::transplant(Node* u, Node* v) {
  if (u->parent == nil) {
    root = v;
  } else if (u == u->parent->left) {
    u->parent->left = v;
  } else {
    u->parent->right = v;
  }
  v->parent = u->parent;
}

template <typename Key>
void multiset<Key>::erase_fixup_case_1(Node** x) {
  Node* w = (*x)->parent->right;
  if (w->is_red) {
    w->is_red = false;
    (*x)->parent->is_red = true;
    left_rotate((*x)->parent);
    w = (*x)->parent->right;
  }
  if (!w->left->is_red && !w->right->is_red) {
    w->is_red = true;
    *x = (*x)->parent;
  } else {
    if (!w->right->is_red) {
      w->left->is_red = false;
      w->is_red = true;
      right_rotate(w);
      w = (*x)->parent->right;
    }
    w->is_red = (*x)->parent->is_red;
    (*x)->parent->is_red = false;
    w->right->is_red = false;
    left_rotate((*x)->parent);
    *x = root;
  }
}

template <typename Key>
void multiset<Key>::erase_fixup_case_2(Node** x) {
  Node* w = (*x)->parent->left;
  if (w->is_red) {
    w->is_red = false;
    (*x)->parent->is_red = true;
    right_rotate((*x)->parent);
    w = (*x)->parent->left;
  }
  if (!w->right->is_red && !w->left->is_red) {
    w->is_red = true;
    *x = (*x)->parent;
  } else {
    if (!w->left->is_red) {
      w->right->is_red = false;
      w->is_red = true;
      left_rotate(w);
      w = (*x)->parent->left;
    }
    w->is_red = (*x)->parent->is_red;
    (*x)->parent->is_red = false;
    w->left->is_red = false;
    right_rotate((*x)->parent);
    *x = root;
  }
}

template <typename Key>
void multiset<Key>::erase_fixup(Node* x) {
  while (x != root && !x->is_red) {
    if (x == x->parent->left) {
      erase_fixup_case_1(&x);
    } else {
      erase_fixup_case_2(&x);
    }
  }
  x->is_red = false;
}

template <typename Key>
typename multiset<Key>::Node* multiset<Key>::minimum(Node* node) const {
  while (node->left != nil) {
    node = node->left;
  }
  return node;
}

template <typename Key>
typename multiset<Key>::Node* multiset<Key>::maximum(Node* node) const {
  while (node->right != nil) {
    node = node->right;
  }
  return node;
}

template <typename Key>
void multiset<Key>::clear_tree(Node* node) {
  if (node != nil) {
    clear_tree(node->left);
    clear_tree(node->right);
    delete node;
  }
}

template <typename Key>
typename multiset<Key>::Node* multiset<Key>::copy_tree(Node* node,
                                                       Node* parent) {
  Node* returned = nil;  // this->nil
  if (node != nil) {
    Node* new_node = new Node(node->value, parent, node->is_red);
    new_node->left = copy_tree(node->left, new_node);
    new_node->right = copy_tree(node->right, new_node);
    returned = new_node;
  }
  return returned;
}
}  // namespace s21

#endif  // S21_MULTISET_TPP_