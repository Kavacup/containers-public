#pragma once
#ifndef BTREE_TPP_
#define BTREE_TPP_

#include <exception>
#include <string>

#include "btree.h"

namespace s21 {

template <typename K, typename T>
Btree<K, T>::Btree() : root_(nullptr), size_(0) {}

template <typename K, typename T>
Btree<K, T>::Btree(const Btree<K, T> &tree) : size_(tree.size_) {
  if (tree.root_)
    root_ = new Node(*(tree.root_));
  else
    root_ = nullptr;
}

template <typename K, typename T>
Btree<K, T>::Btree(Btree<K, T> &&tree) {
  root_ = tree.root_;
  size_ = tree.size_;
  tree.root_ = nullptr;
  tree.size_ = 0;
}

template <typename K, typename T>
Btree<K, T>::~Btree() {
  delete root_;
}

template <typename K, typename T>
size_t Btree<K, T>::size() const {
  return size_;
}

template <typename K, typename T>
size_t Btree<K, T>::max_size() const {
  return std::numeric_limits<size_t>::max() / sizeof(Node);
}

template <typename K, typename T>
bool Btree<K, T>::empty() const {
  return root_ == nullptr;
}

template <typename K, typename T>
void Btree<K, T>::clear() {
  delete root_;
  root_ = nullptr;
  size_ = 0;
}

template <typename K, typename T>
bool Btree<K, T>::contains(const K &key) const {
  Node *node = root_;
  while (node && key != node->key()) {
    if (key < node->key()) {
      node = node->left();
    } else {
      node = node->right();
    }
  }
  return node != nullptr;
}

template <typename K, typename T>
T &Btree<K, T>::get(const K &key) const {
  Node *node = root_;
  while (node && key != node->key()) {
    if (key < node->key()) {
      node = node->left();
    } else {
      node = node->right();
    }
  }
  if (!node) throw std::out_of_range("key not found");
  return node->value();
}

template <typename K, typename T>
bool Btree<K, T>::add_find_prev_node(Node **prev, const K &key) {
  Node *prev_tmp = nullptr;
  Node *node = this->root_;
  bool free_key = true;
  while (node && free_key) {
    prev_tmp = node;
    if (key == node->key())
      free_key = false;
    else if (key < node->key()) {
      node = node->left();
    } else {
      node = node->right();
    }
  }
  *prev = prev_tmp;
  return free_key;
}

template <typename K, typename T>
bool Btree<K, T>::add(const K &key, const T &value) {
  bool free_key;
  if (!root_) {
    free_key = true;
    root_ = new Node(key, value);
    size_++;
  } else {
    Node *parent;
    free_key = add_find_prev_node(&parent, key);
    if (free_key) {
      Node *new_node = new Node(key, value);
      if (key < parent->key()) {
        parent->set_left(new_node);
      } else {
        parent->set_right(new_node);
      }
      size_++;
    }
  }
  return free_key;
}

template <typename K, typename T>
bool Btree<K, T>::remove_find_nodes(const K &key, Node **parent, Node **node) {
  Node *node_tmp = root_;
  Node *parent_tmp = nullptr;
  bool found = true;
  while (node_tmp && key != node_tmp->key()) {
    parent_tmp = node_tmp;
    if (key < node_tmp->key()) {
      node_tmp = node_tmp->left();
    } else {
      node_tmp = node_tmp->right();
    }
  }
  if (!node_tmp) found = false;
  *parent = parent_tmp;
  *node = node_tmp;
  return found;
}

template <typename K, typename T>
void Btree<K, T>::remove_main_algo(Node *node, Node *parent) {
  Node *temp_x, *temp_y;
  if (!node->left() && !node->right()) {
    temp_x = nullptr;
  } else if (!node->left()) {
    temp_x = node->right();
    node->set_right(nullptr);  // else double free
  } else if (!node->right()) {
    temp_x = node->left();
    node->set_left(nullptr);  // else double free
  } else {
    parent = node;
    temp_y = node->right();
    while (temp_y->left()) {
      parent = temp_y;
      temp_y = temp_y->left();
    }
    node->set_key(temp_y->key());
    node->set_value(temp_y->value());
    temp_x = temp_y->right();
    node = temp_y;
    node->set_right(nullptr);  // because right[temp_y] points to temp_x
  }
  if (!parent) {
    root_ = temp_x;
  } else {
    if (node->key() < parent->key()) {
      parent->set_left(temp_x);
    } else {
      parent->set_right(temp_x);
    }
  }
  delete node;
  size_--;
}

template <typename K, typename T>
bool Btree<K, T>::remove(const K &key) {
  bool result = true;
  if (!root_) {
    result = false;
  } else {
    Node *node, *parent;
    bool found = remove_find_nodes(key, &parent, &node);
    if (!found) {
      result = false;
    } else {
      remove_main_algo(node, parent);
    }
  }
  return result;
}

template <typename K, typename T>
Btree<K, T> &Btree<K, T>::operator=(const Btree<K, T> &tree) {
  if (this != &tree) {
    delete root_;
    if (tree.root_)
      root_ = new Node(*tree.root_);
    else
      root_ = tree.root_;
    size_ = tree.size_;
  }
  return *this;
}

template <typename K, typename T>
Btree<K, T> &Btree<K, T>::operator=(Btree<K, T> &&tree) {
  if (this != &tree) {
    root_ = tree.root_;
    size_ = tree.size_;
    tree.root_ = nullptr;
    tree.size_ = 0;
  }
  return *this;
}

template <typename K, typename T>
Btree<K, T>::Iterator::Iterator() : tree_rawptr_(nullptr), tree_ptr_(nullptr) {}

template <typename K, typename T>
Btree<K, T>::Iterator::Iterator(const Btree<K, T> *tree, bool isSet)
    : tree_rawptr_(const_cast<Btree<K, T> *>(tree)),
      tree_ptr_(std::make_shared<Btree<K, T>>(*tree)),
      isSet_(isSet) {
  if (!tree) throw std::logic_error("No root present");
  if (isSet) key_ = tree->get_least_key();
}

template <typename K, typename T>
Btree<K, T>::Iterator::Iterator(const Btree<K, T>::Iterator &it)
    : tree_rawptr_(it.tree_rawptr_),
      tree_ptr_(std::make_shared<Btree<K, T>>(*it.tree_ptr_)),
      isSet_(it.isSet_),
      key_(it.key_) {}

template <typename K, typename T>
Btree<K, T>::Iterator::Iterator(Btree<K, T>::Iterator &&it) {
  tree_rawptr_ = it.tree_rawptr_;
  tree_ptr_ = std::move(it.tree_ptr_);
  isSet_ = it.isSet_;
  key_ = it.key_;
  it.tree_rawptr_ = nullptr;
  it.tree_ptr_ = nullptr;
  it.isSet_ = false;
  it.key_ = 0;
}

template <typename K, typename T>
bool Btree<K, T>::Iterator::operator==(const Iterator &it) const {
  bool isEqual = true;
  if (tree_rawptr_ != it.tree_rawptr_)
    isEqual = false;
  else if (isSet_ != it.isSet_)
    isEqual = false;
  else if (isSet_ && key_ != it.key_)
    isEqual = false;
  return isEqual;
}

template <typename K, typename T>
bool Btree<K, T>::Iterator::operator!=(const Iterator &it) const {
  return !(*this == it);
}

template <typename K, typename T>
Btree<K, T>::Iterator &Btree<K, T>::Iterator::operator=(const Iterator &it) {
  tree_rawptr_ = it.tree_rawptr_;
  tree_ptr_ = std::make_shared<Btree<K, T>>(*(it.tree_ptr_));
  isSet_ = it.isSet_;
  key_ = it.key_;
  return *this;
}

template <typename K, typename T>
Btree<K, T>::Iterator &Btree<K, T>::Iterator::operator=(Iterator &&it) {
  tree_rawptr_ = it.tree_rawptr_;
  tree_ptr_ = std::move(it.tree_ptr_);
  isSet_ = it.isSet_;
  key_ = it.key_;
  it.tree_rawptr_ = nullptr;
  it.tree_ptr_ = nullptr;
  it.isSet_ = false;
  it.key_ = 0;
  return *this;
}

template <typename K, typename T>
Btree<K, T>::Iterator &Btree<K, T>::Iterator::operator++() {
  if (isSet_) {
    try {
      key_ = tree_rawptr_->get_next_key(key_);
    } catch (std::exception &e) {
      isSet_ = false;
    }
  }
  return *this;
}

template <typename K, typename T>
Btree<K, T>::Iterator Btree<K, T>::Iterator::operator++(int) {
  Iterator it = *this;
  if (isSet_) {
    try {
      key_ = tree_rawptr_->get_next_key(key_);
    } catch (std::exception &e) {
      isSet_ = false;
    }
  }
  return it;
}

template <typename K, typename T>
Btree<K, T>::Iterator &Btree<K, T>::Iterator::operator--() {
  if (isSet_) {
    try {
      key_ = tree_rawptr_->get_prev_key(key_);
    } catch (std::exception &ignored) {
    }
  }
  return *this;
}

template <typename K, typename T>
Btree<K, T>::Iterator Btree<K, T>::Iterator::operator--(int) {
  Iterator it = *this;
  if (isSet_) {
    try {
      key_ = tree_rawptr_->get_prev_key(key_);
    } catch (std::exception &ignored) {
    }
  }
  return it;
}

template <typename K, typename T>
K Btree<K, T>::Iterator::key() const {
  if (isSet_) return key_;
  throw std::out_of_range("iterator is not set");
}

template <typename K, typename T>
T &Btree<K, T>::Iterator::operator*() const {
  if (isSet_) return tree_rawptr_->get(key_);
  throw std::out_of_range("iterator is not set");
}

template <typename K, typename T>
Btree<K, T>::ReverseIterator::ReverseIterator()
    : tree_rawptr_(nullptr), tree_ptr_(nullptr), isSet_(false) {}

template <typename K, typename T>
Btree<K, T>::ReverseIterator::ReverseIterator(const Btree<K, T> *tree,
                                              bool isSet)
    : tree_rawptr_(const_cast<Btree<K, T> *>(tree)),
      tree_ptr_(std::make_shared<Btree<K, T>>(*tree)),
      isSet_(isSet) {
  if (!tree) throw std::logic_error("No root present");
  if (isSet) key_ = tree->get_largest_key();
}

template <typename K, typename T>
Btree<K, T>::ReverseIterator::ReverseIterator(const ReverseIterator &it)
    : tree_rawptr_(it.tree_rawptr_),
      tree_ptr_(std::make_shared<Btree<K, T>>(*it.tree_ptr_)),
      isSet_(it.isSet_),
      key_(it.key_) {}

template <typename K, typename T>
Btree<K, T>::ReverseIterator::ReverseIterator(ReverseIterator &&it) {
  tree_rawptr_ = it.tree_rawptr_;
  tree_ptr_ = std::move(it.tree_ptr_);
  isSet_ = it.isSet_;
  key_ = it.key_;
  it.tree_rawptr_ = nullptr;
  it.tree_ptr_ = nullptr;
  it.isSet_ = false;
  it.key_ = 0;
}

template <typename K, typename T>
bool Btree<K, T>::ReverseIterator::operator==(const ReverseIterator &it) const {
  bool isEqual = true;
  if (tree_rawptr_ != it.tree_rawptr_)
    isEqual = false;
  else if (isSet_ != it.isSet_)
    isEqual = false;
  else if (isSet_ && key_ != it.key_)
    isEqual = false;
  return isEqual;
}

template <typename K, typename T>
bool Btree<K, T>::ReverseIterator::operator!=(const ReverseIterator &it) const {
  return !(*this == it);
}

template <typename K, typename T>
Btree<K, T>::ReverseIterator &Btree<K, T>::ReverseIterator::operator=(
    const ReverseIterator &it) {
  tree_rawptr_ = it.tree_rawptr_;
  tree_ptr_ = std::make_shared<Btree<K, T>>(*it.tree_ptr_);
  isSet_ = it.isSet_;
  key_ = it.key_;
  return *this;
}

template <typename K, typename T>
Btree<K, T>::ReverseIterator &Btree<K, T>::ReverseIterator::operator=(
    ReverseIterator &&it) {
  tree_rawptr_ = it.tree_rawptr_;
  tree_ptr_ = std::move(it.tree_ptr_);
  isSet_ = it.isSet_;
  key_ = it.key_;
  it.tree_rawptr_ = nullptr;
  it.tree_ptr_ = nullptr;
  it.isSet_ = false;
  it.key_ = 0;
  return *this;
}

template <typename K, typename T>
Btree<K, T>::ReverseIterator &Btree<K, T>::ReverseIterator::operator++() {
  if (isSet_) {
    try {
      key_ = tree_rawptr_->get_prev_key(key_);
    } catch (std::exception &e) {
      isSet_ = false;
    }
  }
  return *this;
}

template <typename K, typename T>
Btree<K, T>::ReverseIterator Btree<K, T>::ReverseIterator::operator++(int) {
  ReverseIterator it = *this;
  if (isSet_) {
    try {
      key_ = tree_rawptr_->get_prev_key(key_);
    } catch (std::exception &e) {
      isSet_ = false;
    }
  }
  return it;
}

template <typename K, typename T>
Btree<K, T>::ReverseIterator &Btree<K, T>::ReverseIterator::operator--() {
  if (isSet_) {
    try {
      key_ = tree_rawptr_->get_next_key(key_);
    } catch (std::exception &ignored) {
    }
  }
  return *this;
}

template <typename K, typename T>
Btree<K, T>::ReverseIterator Btree<K, T>::ReverseIterator::operator--(int) {
  ReverseIterator it = *this;
  if (isSet_) {
    try {
      key_ = tree_rawptr_->get_next_key(key_);
    } catch (std::exception &ignored) {
    }
  }
  return it;
}

template <typename K, typename T>
K Btree<K, T>::ReverseIterator::key() const {
  if (isSet_) return key_;
  throw std::out_of_range("iterator is not set");
}

template <typename K, typename T>
T &Btree<K, T>::ReverseIterator::operator*() const {
  if (isSet_) return tree_rawptr_->get(key_);
  throw std::out_of_range("iterator is not set");
}

template <typename K, typename T>
Btree<K, T>::Iterator Btree<K, T>::begin() const {
  if (!root_) return end();
  return Iterator(this, true);
}

template <typename K, typename T>
Btree<K, T>::Iterator Btree<K, T>::end() const {
  return Iterator(this, false);
}

template <typename K, typename T>
Btree<K, T>::ReverseIterator Btree<K, T>::rbegin() const {
  if (!root_) return rend();
  return ReverseIterator(this, true);
}

template <typename K, typename T>
Btree<K, T>::ReverseIterator Btree<K, T>::rend() const {
  return ReverseIterator(this, false);
}

template <typename K, typename T>
Btree<K, T>::Iterator Btree<K, T>::find(const K &key) const {
  auto it = begin();
  while (it != end() && it.key() != key) ++it;
  return it;
}

template <typename K, typename T>
K Btree<K, T>::get_largest_key() const {
  if (!root_) throw std::logic_error("No root present");
  Node *node = root_;
  while (node->right()) node = node->right();
  return node->key();
}

template <typename K, typename T>
K Btree<K, T>::get_least_key() const {
  if (!root_) throw std::logic_error("No root present");
  Node *node = root_;
  while (node->left()) node = node->left();
  return node->key();
}

template <typename K, typename T>
K Btree<K, T>::get_next_key(const K &key) const {
  if (!root_) throw std::logic_error("No root present");
  Node *result = do_tree_next(root_, key);
  if (!result) throw std::logic_error("No next node");
  return result->key();
}

template <typename K, typename T>
Btree<K, T>::Node *Btree<K, T>::do_tree_next(Node *node, const K &key) const {
  if (!node) return NULL;
  if (node->key() > key) {
    Node *candidate = do_tree_next(node->left(), key);
    if (candidate) return candidate;
    return node;
  } else {
    return do_tree_next(node->right(), key);
  }
}

template <typename K, typename T>
K Btree<K, T>::get_prev_key(const K &key) const {
  if (!root_) throw std::logic_error("No root present");
  Node *result = do_tree_prev(root_, key);
  if (!result) throw std::logic_error("No next node");
  return result->key();
}

template <typename K, typename T>
Btree<K, T>::Node *Btree<K, T>::do_tree_prev(Node *node, const K &key) const {
  if (!node) return NULL;
  if (node->key() < key) {
    Node *candidate = do_tree_prev(node->right(), key);
    if (candidate) return candidate;
    return node;
  } else {
    return do_tree_prev(node->left(), key);
  }
}

template <typename K, typename T>
Btree<K, T>::Node::Node() {
  value_ptr_ = nullptr;
  parent_ = nullptr;
  left_ = nullptr;
  right_ = nullptr;
  color_ = color_t::black;
}

template <typename K, typename T>
Btree<K, T>::Node::Node(const K &key, const T &value, Node *parent, Node *left,
                        Node *right, enum Btree<K, T>::Node::color_t color)
    : key_(key),
      value_ptr_(std::make_shared<T>(value)),
      parent_(parent),
      left_(left),
      right_(right),
      color_(color) {}

template <typename K, typename T>
Btree<K, T>::Node::Node(const K &key, const T &value)
    : Node(key, value, nullptr, nullptr, nullptr, color_t::black) {}

template <typename K, typename T>
Btree<K, T>::Node::Node(const Node &node)
    : key_(node.key_), value_ptr_(std::make_shared<T>(*(node.value_ptr_))) {
  parent_ = nullptr;
  left_ = node.left_ ? new Node(*(node.left_)) : nullptr;
  right_ = node.right_ ? new Node(*(node.right_)) : nullptr;
  color_ = node.color_;
}

template <typename K, typename T>
Btree<K, T>::Node::~Node() {
  if (left_) delete left_;
  if (right_) delete right_;
}

template <typename K, typename T>
K Btree<K, T>::Node::key() const {
  return key_;
}

template <typename K, typename T>
T &Btree<K, T>::Node::value() const {
  return *value_ptr_;
}

template <typename K, typename T>
Btree<K, T>::Node *Btree<K, T>::Node::parent() const {
  return parent_;
}

template <typename K, typename T>
Btree<K, T>::Node *Btree<K, T>::Node::left() const {
  return left_;
}

template <typename K, typename T>
Btree<K, T>::Node *Btree<K, T>::Node::right() const {
  return right_;
}

template <typename K, typename T>
void Btree<K, T>::Node::set_key(const K &key) {
  this->key_ = key;
}

template <typename K, typename T>
void Btree<K, T>::Node::set_value(const T &value) {
  value_ptr_ = std::make_shared<T>(value);
}

template <typename K, typename T>
void Btree<K, T>::Node::set_parent(Node *parent) {
  parent_ = parent;
}

template <typename K, typename T>
void Btree<K, T>::Node::set_left(Node *left) {
  left_ = left;
}

template <typename K, typename T>
void Btree<K, T>::Node::set_right(Node *right) {
  right_ = right;
}

template <typename K, typename T>
typename Btree<K, T>::Node::color_t Btree<K, T>::Node::color() const {
  return color_;
}

template <typename K, typename T>
void Btree<K, T>::Node::set_color(enum Btree<K, T>::Node::color_t color) {
  color_ = color;
}

}  // namespace s21

#endif