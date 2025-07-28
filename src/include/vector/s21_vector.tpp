#ifndef S21_VECTOR_TPP_
#define S21_VECTOR_TPP_

#include <algorithm>
#include <new>

#include "s21_vector.h"

namespace s21 {

// Конструкторы
template <typename T>
vector<T>::vector() noexcept : data_(nullptr), size_(0), capacity_(0) {}

template <typename T>
vector<T>::vector(size_type size)
    : data_(new T[size]{}), size_(size), capacity_(size) {}

template <typename T>
vector<T>::vector(std::initializer_list<T> init_list)
    : data_(new T[init_list.size()]),
      size_(init_list.size()),
      capacity_(init_list.size()) {
  std::copy(init_list.begin(), init_list.end(), data_);
}

template <typename T>
vector<T>::vector(const vector& other)
    : data_(new T[other.capacity_]),
      size_(other.size_),
      capacity_(other.capacity_) {
  std::copy(other.data_, other.data_ + other.size_, data_);
}

template <typename T>
vector<T>::vector(vector&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
  other.data_ = nullptr;
  other.size_ = other.capacity_ = 0;
}

// Деструктор
template <typename T>
vector<T>::~vector() {
  delete[] data_;
}

// Операторы присваивания
template <typename T>
vector<T>& vector<T>::operator=(const vector& other) {
  if (this != &other) {
    vector<T> temp(other);
    swap(temp);
  }
  return *this;
}

template <typename T>
vector<T>& vector<T>::operator=(vector&& other) noexcept {
  if (this != &other) {
    delete[] data_;
    data_ = other.data_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.data_ = nullptr;
    other.size_ = other.capacity_ = 0;
  }
  return *this;
}

// Доступ к элементам
template <typename T>
typename vector<T>::reference vector<T>::operator[](size_type pos) {
  return data_[pos];
}

template <typename T>
typename vector<T>::const_reference vector<T>::operator[](size_type pos) const {
  return data_[pos];
}

template <typename T>
typename vector<T>::reference vector<T>::at(size_type pos) {
  if (pos >= size_) throw std::out_of_range("Index out of range");
  return data_[pos];
}

template <typename T>
typename vector<T>::const_reference vector<T>::at(size_type pos) const {
  if (pos >= size_) throw std::out_of_range("Index out of range");
  return data_[pos];
}

template <typename T>
typename vector<T>::reference vector<T>::front() {
  return data_[0];
}

template <typename T>
typename vector<T>::const_reference vector<T>::front() const {
  return data_[0];
}

template <typename T>
typename vector<T>::reference vector<T>::back() {
  return data_[size_ - 1];
}

template <typename T>
typename vector<T>::const_reference vector<T>::back() const {
  return data_[size_ - 1];
}

template <typename T>
T* vector<T>::data() noexcept {
  return data_;
}

template <typename T>
const T* vector<T>::data() const noexcept {
  return data_;
}

// Итераторы
template <typename T>
typename vector<T>::iterator vector<T>::begin() noexcept {
  return data_;
}

template <typename T>
typename vector<T>::const_iterator vector<T>::begin() const noexcept {
  return data_;
}

template <typename T>
typename vector<T>::iterator vector<T>::end() noexcept {
  return data_ + size_;
}

template <typename T>
typename vector<T>::const_iterator vector<T>::end() const noexcept {
  return data_ + size_;
}

// Ёмкость
template <typename T>
bool vector<T>::empty() const noexcept {
  return size_ == 0;
}

template <typename T>
typename vector<T>::size_type vector<T>::size() const noexcept {
  return size_;
}

template <typename T>
typename vector<T>::size_type vector<T>::capacity() const noexcept {
  return capacity_;
}

template <typename T>
void vector<T>::reserve(size_type new_cap) {
  if (new_cap > capacity_) reallocate(new_cap);
}

template <typename T>
void vector<T>::shrink_to_fit() {
  if (size_ != capacity_) reallocate(size_);
}

// Модификаторы
template <typename T>
void vector<T>::clear() noexcept {
  size_ = 0;
}

template <typename T>
void vector<T>::push_back(const T& value) {
  if (size_ == capacity_) {
    reserve(capacity_ == 0 ? 1 : capacity_ * 2);
  }
  data_[size_++] = value;
}

template <typename T>
void vector<T>::push_back(T&& value) {
  if (size_ == capacity_) {
    reserve(capacity_ == 0 ? 1 : capacity_ * 2);
  }
  data_[size_++] = std::move(value);
}

template <typename T>
template <typename... Args>
void vector<T>::emplace_back(Args&&... args) {
  if (size_ == capacity_) {
    reserve(capacity_ == 0 ? 1 : capacity_ * 2);
  }
  new (data_ + size_) T(std::forward<Args>(args)...);
  ++size_;
}

template <typename T>
void vector<T>::pop_back() {
  if (size_ > 0) --size_;
}

template <typename T>
void vector<T>::swap(vector& other) noexcept {
  std::swap(data_, other.data_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}

// Приватные методы
template <typename T>
void vector<T>::reallocate(size_type new_cap) {
  if (new_cap == 0) {
    delete[] data_;
    data_ = nullptr;
    capacity_ = 0;
    return;
  }

  T* new_data = new T[new_cap];
  std::move(data_, data_ + size_, new_data);
  delete[] data_;
  data_ = new_data;
  capacity_ = new_cap;
}

// insert_many методы
template <typename T>
template <typename... Args>
typename vector<T>::iterator vector<T>::insert_many(const_iterator pos,
                                                    Args&&... args) {
  size_type offset = pos - begin();
  reserve(size_ + sizeof...(args));

  for (size_type i = size_; i > offset; --i) {
    data_[i + sizeof...(args) - 1] = std::move(data_[i - 1]);
  }

  size_type index = offset;
  ((void)(new (data_ + index++) T(std::forward<Args>(args))), ...);

  size_ += sizeof...(args);
  return begin() + offset;
}

template <typename T>
template <typename... Args>
void vector<T>::insert_many_back(Args&&... args) {
  ((void)emplace_back(std::forward<Args>(args)), ...);
}

}  // namespace s21

#endif