#pragma once
#ifndef S21_ARRAY_TPP_
#define S21_ARRAY_TPP_

#include <string>

#include "s21_array.h"

namespace s21 {

template <typename T, size_t N>
array<T, N>::array() = default;

// TODO what if items.size() > N
template <typename T, size_t N>
array<T, N>::array(std::initializer_list<value_type> const& items) {
  if (items.size() > N)
    throw std::out_of_range("TODO what if items.size() > N");
  for (size_t i = 0; i < items.size(); i++) {
    data_[i] = items.begin()[i];
  }
}

template <typename T, size_t N>
array<T, N>::array(const array& m) = default;

template <typename T, size_t N>
array<T, N>::array(array&& m) = default;

template <typename T, size_t N>
array<T, N>::~array() = default;

template <typename T, size_t N>
array<T, N>& array<T, N>::operator=(const array& m) = default;

template <typename T, size_t N>
array<T, N>& array<T, N>::operator=(array&& m) = default;

template <typename T, size_t N>
constexpr array<T, N>::reference array<T, N>::at(size_type pos) {
  if (pos >= N) {
    std::string what_str =
        "pos (" + std::to_string(pos) + ") >= N (" + std::to_string(N) + ")";
    throw std::out_of_range(what_str);
  }
  return data_[pos];
}

template <typename T, size_t N>
constexpr array<T, N>::const_reference array<T, N>::at(size_type pos) const {
  if (pos >= N) {
    std::string what_str =
        "pos (" + std::to_string(pos) + ") >= N (" + std::to_string(N) + ")";
    throw std::out_of_range(what_str);
  }
  return data_[pos];
}

template <typename T, size_t N>
constexpr array<T, N>::reference array<T, N>::operator[](size_type pos) {
  return data_[pos];
}

template <typename T, size_t N>
constexpr array<T, N>::const_reference array<T, N>::operator[](
    size_type pos) const {
  return data_[pos];
}

template <typename T, size_t N>
constexpr array<T, N>::reference array<T, N>::front() {
  return data_[0];
}

template <typename T, size_t N>
constexpr array<T, N>::const_reference array<T, N>::front() const {
  return data_[0];
}

template <typename T, size_t N>
constexpr array<T, N>::reference array<T, N>::back() {
  return data_[N - 1];
}

template <typename T, size_t N>
constexpr array<T, N>::const_reference array<T, N>::back() const {
  return data_[N - 1];
}

template <typename T, size_t N>
constexpr array<T, N>::iterator array<T, N>::data() noexcept {
  return data_;
}

template <typename T, size_t N>
constexpr array<T, N>::const_iterator array<T, N>::data() const noexcept {
  return data_;
}

template <typename T, size_t N>
constexpr array<T, N>::iterator array<T, N>::begin() noexcept {
  return data_;
}

template <typename T, size_t N>
constexpr array<T, N>::const_iterator array<T, N>::begin() const noexcept {
  return data_;
}

template <typename T, size_t N>
constexpr array<T, N>::const_iterator array<T, N>::cbegin() const noexcept {
  return data_;
}

template <typename T, size_t N>
constexpr array<T, N>::iterator array<T, N>::end() noexcept {
  return data_ + N * sizeof(T);
}

template <typename T, size_t N>
constexpr array<T, N>::const_iterator array<T, N>::end() const noexcept {
  return data_ + N * sizeof(T);
}

template <typename T, size_t N>
constexpr array<T, N>::const_iterator array<T, N>::cend() const noexcept {
  return data_ + N * sizeof(T);
}

template <typename T, size_t N>
constexpr bool array<T, N>::empty() const noexcept {
  return N == 0;
}

template <typename T, size_t N>
constexpr array<T, N>::size_type array<T, N>::size() const noexcept {
  return N;
}

template <typename T, size_t N>
constexpr array<T, N>::size_type array<T, N>::max_size() const noexcept {
  return N;
}

template <typename T, size_t N>
constexpr void array<T, N>::swap(array& other) noexcept(
    std::is_nothrow_swappable_v<T>) {
  std::swap(data_, other.data_);
}

template <typename T, size_t N>
constexpr void array<T, N>::fill(const_reference value) {
  for (size_t i = 0; i < N; i++) {
    data_[i] = value;
  }
}

template <typename T>
array<T, 0>::array() = default;

template <typename T>
array<T, 0>::array(std::initializer_list<value_type> const& items) {
  if (items.size() > 0)
    throw std::out_of_range("Funny non existing in STL constructor");
}

template <typename T>
array<T, 0>::array(const array& m) = default;

// TODO what if m.size() > N
template <typename T>
array<T, 0>::array(array&& m) = default;

template <typename T>
array<T, 0>::~array() = default;

template <typename T>
array<T, 0>& array<T, 0>::operator=(const array& m) = default;

template <typename T>
array<T, 0>& array<T, 0>::operator=(array&& m) = default;

template <typename T>
constexpr array<T, 0>::reference array<T, 0>::at(size_type pos) {
  std::string what_str = "pos (" + std::to_string(pos) + ") >= N (0)";
  throw std::out_of_range(what_str);
}

template <typename T>
constexpr array<T, 0>::const_reference array<T, 0>::at(size_type pos) const {
  std::string what_str = "pos (" + std::to_string(pos) + ") >= N (0)";
  throw std::out_of_range(what_str);
}

template <typename T>
constexpr array<T, 0>::reference array<T, 0>::operator[](size_type pos) {
  return data_[pos];
}

template <typename T>
constexpr array<T, 0>::const_reference array<T, 0>::operator[](
    size_type pos) const {
  return data_[pos];
}

template <typename T>
constexpr array<T, 0>::reference array<T, 0>::front() {
  return data_[0];
}

template <typename T>
constexpr array<T, 0>::const_reference array<T, 0>::front() const {
  return data_[0];
}

template <typename T>
constexpr array<T, 0>::reference array<T, 0>::back() {
  return data_[0];
}

template <typename T>
constexpr array<T, 0>::const_reference array<T, 0>::back() const {
  return data_[0];
}

template <typename T>
constexpr array<T, 0>::iterator array<T, 0>::data() noexcept {
  return data_;
}

template <typename T>
constexpr array<T, 0>::const_iterator array<T, 0>::data() const noexcept {
  return data_;
}

template <typename T>
constexpr array<T, 0>::iterator array<T, 0>::begin() noexcept {
  return data_;
}

template <typename T>
constexpr array<T, 0>::const_iterator array<T, 0>::begin() const noexcept {
  return data_;
}

template <typename T>
constexpr array<T, 0>::const_iterator array<T, 0>::cbegin() const noexcept {
  return data_;
}

template <typename T>
constexpr array<T, 0>::iterator array<T, 0>::end() noexcept {
  return data_;
}

template <typename T>
constexpr array<T, 0>::const_iterator array<T, 0>::end() const noexcept {
  return data_;
}

template <typename T>
constexpr array<T, 0>::const_iterator array<T, 0>::cend() const noexcept {
  return data_;
}

template <typename T>
constexpr bool array<T, 0>::empty() const noexcept {
  return true;
}

template <typename T>
constexpr array<T, 0>::size_type array<T, 0>::size() const noexcept {
  return 0;
}

template <typename T>
constexpr array<T, 0>::size_type array<T, 0>::max_size() const noexcept {
  return 0;
}

template <typename T>
constexpr void array<T, 0>::swap(array& other) noexcept {
  (void)other;
}

template <typename T>
constexpr void array<T, 0>::fill(const_reference value) {
  (void)value;
}

}  // namespace s21

#endif