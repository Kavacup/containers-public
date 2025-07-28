#include <stdexcept>

#include "s21_set.h"

namespace s21 {

// Конструкторы

template <typename T>
Set<T>::Set() : root_(nullptr), size_(0) {}

template <typename T>
Set<T>::Set(std::initializer_list<T> items) : Set() {
  for (const auto& item : items) insert(item);
}

template <typename T>
Set<T>::Set(const Set& other) : Set() {
  copy_tree(other.root_);
}

template <typename T>
Set<T>::Set(Set&& other) noexcept : root_(other.root_), size_(other.size_) {
  other.root_ = nullptr;
  other.size_ = 0;
}

// Деструктор

template <typename T>
Set<T>::~Set() {
  destroy_tree(root_);
}

// Операторы присваивания

template <typename T>
Set<T>& Set<T>::operator=(const Set& other) {
  if (this != &other) {
    clear();
    copy_tree(other.root_);
  }
  return *this;
}

template <typename T>
Set<T>& Set<T>::operator=(Set&& other) noexcept {
  if (this != &other) {
    clear();
    root_ = other.root_;
    size_ = other.size_;
    other.root_ = nullptr;
    other.size_ = 0;
  }
  return *this;
}

// Методы вставки во множество

template <typename T>
std::pair<typename Set<T>::Iterator, bool> Set<T>::insert(const T& value) {
  bool inserted = false;
  root_ = insert_node(root_, value, nullptr, inserted);
  if (inserted) ++size_;
  return {Iterator(find_node(root_, value)), inserted};
}

template <typename T>
typename Set<T>::Node* Set<T>::insert_node(Node* node, const T& value,
                                           Node* parent, bool& inserted) {
  Node* returned = nullptr;
  if (!node) {
    inserted = true;
    Node* new_node = new Node(value);
    new_node->parent = parent;
    returned = new_node;
  } else {
    if (value < node->value) {
      node->left = insert_node(node->left, value, node, inserted);
    } else if (value > node->value) {
      node->right = insert_node(node->right, value, node, inserted);
    }
    returned = node;
  }
  return returned;
}

// Удаление узла

template <typename T>
void Set<T>::erase(Iterator pos) {
  erase_node(pos.node_);
  --size_;
}

template <typename T>
void Set<T>::erase_node(Node* node) {
  if (!node) return;

  if (!node->left) {
    transplant(node, node->right);
  } else if (!node->right) {
    transplant(node, node->left);
  } else {
    Node* succ = minimum(node->right);
    if (succ->parent != node) {
      transplant(succ, succ->right);
      succ->right = node->right;
      if (succ->right) succ->right->parent = succ;
    }
    transplant(node, succ);
    succ->left = node->left;
    if (succ->left) succ->left->parent = succ;
  }
  delete node;
}

template <typename T>
void Set<T>::transplant(Node* u, Node* v) {
  if (!u->parent) {
    root_ = v;
  } else if (u == u->parent->left) {
    u->parent->left = v;
  } else {
    u->parent->right = v;
  }
  if (v) v->parent = u->parent;
}

// Методы поиска узлов

template <typename T>
bool Set<T>::contains(const T& value) const {
  return find_node(root_, value) != nullptr;
}

template <typename T>
typename Set<T>::Node* Set<T>::find_node(Node* node, const T& value) const {
  Node* returned = nullptr;
  if (!node || node->value == value) {
    returned = node;
  } else if (value < node->value) {
    returned = find_node(node->left, value);
  } else {
    returned = find_node(node->right, value);
  }
  return returned;
}

template <typename T>
void Set<T>::copy_tree(Node* node) {
  if (node) {
    insert(node->value);
    copy_tree(node->left);
    copy_tree(node->right);
  }
}

template <typename T>
void Set<T>::destroy_tree(Node* node) {
  if (node) {
    destroy_tree(node->left);
    destroy_tree(node->right);
    delete node;
  }
}

template <typename T>
void Set<T>::clear() {
  destroy_tree(root_);
  root_ = nullptr;
  size_ = 0;
}

template <typename T>
size_t Set<T>::size() const {
  return size_;
}

template <typename T>
bool Set<T>::empty() const {
  return size_ == 0;
}

// Итераторы

template <typename T>
typename Set<T>::Iterator Set<T>::begin() const {
  Node* curr = root_;
  while (curr && curr->left) curr = curr->left;
  return Iterator(curr);
}

template <typename T>
typename Set<T>::Iterator Set<T>::end() const {
  return Iterator(nullptr);
}

template <typename T>
typename Set<T>::Node* Set<T>::minimum(Node* node) const {
  while (node && node->left) node = node->left;
  return node;
}

template <typename T>
typename Set<T>::Node* Set<T>::next_node(Node* node) const {
  Node* returned = nullptr;
  if (node->right) {
    returned = minimum(node->right);
  } else {
    Node* parent = node->parent;
    while (parent && node == parent->right) {
      node = parent;
      parent = parent->parent;
    }
    returned = parent;
  }
  return returned;
}

// Объявление операторов

template <typename T>
T& Set<T>::Iterator::operator*() const {
  return node_->value;
}

template <typename T>
typename Set<T>::Iterator& Set<T>::Iterator::operator++() {
  node_ = Set<T>().next_node(node_);
  return *this;
}

template <typename T>
typename Set<T>::Iterator Set<T>::Iterator::operator++(int) {
  Iterator tmp = *this;
  ++(*this);
  return tmp;
}

template <typename T>
bool Set<T>::Iterator::operator!=(const Iterator& other) const {
  return node_ != other.node_;
}

template <typename T>
bool Set<T>::Iterator::operator==(const Iterator& other) const {
  return node_ == other.node_;
}

// insert_many метод
template <typename T>
template <typename... Args>
vector<std::pair<typename Set<T>::Iterator, bool>> Set<T>::insert_many(
    Args&&... args) {
  vector<std::pair<Iterator, bool>> results;
  ((void)results.push_back(insert(std::forward<Args>(args))), ...);
  return results;
}

}  // namespace s21