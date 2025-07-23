#ifndef S21_LIST_TPP_
#define S21_LIST_TPP_

#include <algorithm>
#include <stdexcept>

#include "s21_list.h"

namespace s21 {

template <typename T>
void list<T>::init_sentinels() {
  head_ = new Node();
  tail_ = new Node();
  head_->next = tail_;
  tail_->prev = head_;
}

template <typename T>
list<T>::list() : head_(nullptr), tail_(nullptr), size_(0) {
  init_sentinels();
}

template <typename T>
list<T>::list(size_type n) : list() {
  for (size_type i = 0; i < n; ++i) {
    push_back(T());
  }
}

template <typename T>
list<T>::list(std::initializer_list<T> const& items) : list() {
  for (const auto& item : items) {
    push_back(item);
  }
}

template <typename T>
list<T>::list(const list& other) : list() {
  for (auto it = other.begin(); it != other.end(); ++it) {
    push_back(*it);
  }
}

template <typename T>
list<T>::list(list&& other) noexcept
    : head_(other.head_), tail_(other.tail_), size_(other.size_) {
  other.head_ = other.tail_ = nullptr;
  other.size_ = 0;
}

template <typename T>
list<T>::~list() {
  clear_list();
  delete head_;
  delete tail_;
}

template <typename T>
list<T>& list<T>::operator=(const list& other) {
  if (this != &other) {
    list temp(other);
    swap(temp);
  }
  return *this;
}

template <typename T>
list<T>& list<T>::operator=(list&& other) noexcept {
  if (this != &other) {
    clear_list();
    delete head_;
    delete tail_;

    head_ = other.head_;
    tail_ = other.tail_;
    size_ = other.size_;

    other.head_ = other.tail_ = nullptr;
    other.size_ = 0;
  }
  return *this;
}

template <typename T>
typename list<T>::const_reference list<T>::front() const {
  if (empty()) throw std::out_of_range("List is empty");
  return head_->next->value;
}

template <typename T>
typename list<T>::const_reference list<T>::back() const {
  if (empty()) throw std::out_of_range("List is empty");
  return tail_->prev->value;
}

template <typename T>
typename list<T>::iterator list<T>::begin() noexcept {
  return iterator(head_->next);
}

template <typename T>
typename list<T>::const_iterator list<T>::begin() const noexcept {
  return const_iterator(head_->next);
}

template <typename T>
typename list<T>::iterator list<T>::end() noexcept {
  return iterator(tail_);
}

template <typename T>
typename list<T>::const_iterator list<T>::end() const noexcept {
  return const_iterator(tail_);
}

template <typename T>
bool list<T>::empty() const noexcept {
  return size_ == 0;
}

template <typename T>
typename list<T>::size_type list<T>::size() const noexcept {
  return size_;
}

template <typename T>
typename list<T>::size_type list<T>::max_size() const noexcept {
  return std::numeric_limits<size_type>::max() / sizeof(Node) / 2;
}

template <typename T>
void list<T>::clear_list() noexcept {
  while (!empty()) {
    pop_back();
  }
}

template <typename T>
void list<T>::clear() noexcept {
  clear_list();
}

template <typename T>
typename list<T>::iterator list<T>::insert(iterator pos, const T& value) {
  Node* new_node = new Node(value);
  return insert_node(pos.node(), new_node);
}

template <typename T>
typename list<T>::iterator list<T>::insert_node(Node* pos_node,
                                                Node* new_node) {
  Node* prev_node = pos_node->prev;

  new_node->prev = prev_node;
  new_node->next = pos_node;

  prev_node->next = new_node;
  pos_node->prev = new_node;

  ++size_;
  return iterator(new_node);
}

template <typename T>
void list<T>::erase(iterator pos) {
  if (pos == end()) return;
  erase_node(pos.node());
}

template <typename T>
void list<T>::erase_node(Node* node) {
  if (node == head_ || node == tail_) return;

  node->prev->next = node->next;
  node->next->prev = node->prev;

  delete node;
  --size_;
}

template <typename T>
void list<T>::push_back(const T& value) {
  insert(end(), value);
}

template <typename T>
void list<T>::pop_back() {
  if (!empty()) erase(iterator(tail_->prev));
}

template <typename T>
void list<T>::push_front(const T& value) {
  insert(begin(), value);
}

template <typename T>
void list<T>::pop_front() {
  if (!empty()) erase(begin());
}

template <typename T>
void list<T>::swap(list& other) noexcept {
  std::swap(head_, other.head_);
  std::swap(tail_, other.tail_);
  std::swap(size_, other.size_);
}

// ... остальной код без изменений ...

template <typename T>
template <typename... Args>
typename list<T>::iterator list<T>::insert_many(iterator pos, Args&&... args) {
  Node* pos_node = pos.node();
  Node* prev_node = pos_node->prev;
  Node* first_new = nullptr;
  Node* last_new = nullptr;

  auto add_node = [&](T&& value) {
    Node* new_node = new Node(std::forward<T>(value));
    if (!first_new) {
      first_new = last_new = new_node;
      new_node->prev = nullptr;
      new_node->next = nullptr;
    } else {
      last_new->next = new_node;
      new_node->prev = last_new;
      last_new = new_node;
    }
  };

  (add_node(std::forward<Args>(args)), ...);

  if (first_new) {
    first_new->prev = prev_node;
    last_new->next = pos_node;
    
    if (prev_node) {
      prev_node->next = first_new;
    } else {
      head_->next = first_new;
    }
    
    pos_node->prev = last_new;
    size_ += sizeof...(args);
    return iterator(first_new);
  }
  return pos;
}

// ... остальной код без изменений ...

template <typename T>
template <typename... Args>
void list<T>::insert_many_back(Args&&... args) {
  (push_back(std::forward<Args>(args)), ...);
}

template <typename T>
template <typename... Args>
void list<T>::insert_many_front(Args&&... args) {
  iterator it = begin();
  (insert(it, std::forward<Args>(args)), ...);
}

}  // namespace s21

#endif  // S21_LIST_TPP_