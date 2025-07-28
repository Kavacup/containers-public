#ifndef S21_STACK_TPP_
#define S21_STACK_TPP_

#include <stdexcept>

#include "s21_stack.h"

namespace s21 {

// Конструкторы
template <typename T>
stack<T>::stack() = default;

template <typename T>
stack<T>::stack(std::initializer_list<value_type> init) : data_(init) {}

template <typename T>
stack<T>::stack(const stack& other) = default;

template <typename T>
stack<T>::stack(stack&& other) noexcept = default;

// Операторы присваивания
template <typename T>
stack<T>& stack<T>::operator=(const stack& other) = default;

template <typename T>
stack<T>& stack<T>::operator=(stack&& other) noexcept = default;

// Деструктор
template <typename T>
stack<T>::~stack() = default;

// Методы
template <typename T>
bool stack<T>::empty() const noexcept {
  return data_.empty();
}

template <typename T>
typename stack<T>::size_type stack<T>::size() const noexcept {
  return data_.size();
}

template <typename T>
typename stack<T>::reference stack<T>::top() {
  if (data_.empty()) {
    throw std::out_of_range("Stack is empty");
  }
  return data_.back();
}

template <typename T>
typename stack<T>::const_reference stack<T>::top() const {
  if (data_.empty()) {
    throw std::out_of_range("Stack is empty");
  }
  return data_.back();
}

template <typename T>
void stack<T>::push(const_reference value) {
  data_.push_back(value);
}

template <typename T>
void stack<T>::push(value_type&& value) {
  data_.push_back(std::move(value));
}

template <typename T>
template <typename... Args>
void stack<T>::emplace(Args&&... args) {
  data_.emplace_back(std::forward<Args>(args)...);
}

template <typename T>
void stack<T>::pop() {
  if (data_.empty()) {
    throw std::out_of_range("Stack is empty");
  }
  data_.pop_back();
}

template <typename T>
void stack<T>::swap(stack& other) noexcept {
  data_.swap(other.data_);
}

// insert_many метод
template <typename T>
template <typename... Args>
void stack<T>::insert_many_back(Args&&... args) {
  ((void)data_.push_back(std::forward<Args>(args)), ...);
}

}  // namespace s21

#endif  // S21_STACK_TPP_