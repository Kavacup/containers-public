#pragma once
#ifndef S21_ARRAY_H_
#define S21_ARRAY_H_

#include <cstddef>
#include <initializer_list>
#include <type_traits>

namespace s21 {

template <typename T, size_t N>
class array {
 private:
  T data_[N];

 public:
  using value_type = T;
  using reference = T&;
  using const_reference = const T&;
  using iterator = T*;
  using const_iterator = const T*;
  using size_type = size_t;

  /**
   * Create empty array
   */
  array();
  /**
   * Create array from initializer list
   *
   * @param items initializer list
   */
  array(std::initializer_list<value_type> const& items);
  array(const array& m);
  array(array&& m);
  ~array();

  array& operator=(const array& m);
  array& operator=(array&& m);

  /**
   * @brief
   * Returns a reference to the element at specified location pos, with bounds
   * checking.
   *
   * @param pos position of the element to return
   *
   * @returns Reference to the requested element
   *
   * @throws std::out_of_range if pos >= size()
   */
  constexpr reference at(size_type pos);
  /**
   * @brief
   * Returns a reference to the element at specified location pos, with bounds
   * checking.
   *
   * @param pos position of the element to return
   *
   * @returns Reference to the requested element
   *
   * @throws std::out_of_range if pos >= size()
   */
  constexpr const_reference at(size_type pos) const;
  /**
   * Returns a reference to the element at specified location pos
   *
   * @param position of the element to return
   *
   * @returns Reference to the requested element
   *
   * @warning The behavior is undefined if pos >= size()
   */
  constexpr reference operator[](size_type pos);
  /**
   * Returns a reference to the element at specified location pos
   *
   * @param position of the element to return
   *
   * @returns Reference to the requested element
   *
   * @warning The behavior is undefined if pos >= size()
   */
  constexpr const_reference operator[](size_type pos) const;
  /**
   * Returns a reference to the first element in the container
   *
   * @returns Reference to the first element
   *
   * @warning If empty() is true, the behavior is undefined
   */
  constexpr reference front();
  /**
   * Returns a reference to the first element in the container
   *
   * @returns Reference to the first element
   *
   * @warning If empty() is true, the behavior is undefined
   */
  constexpr const_reference front() const;
  /**
   * Returns a reference to the last element in the container
   *
   * @returns Reference to the last element
   *
   * @warning If empty() is true, the behavior is undefined
   */
  constexpr reference back();
  /**
   * Returns a reference to the last element in the container
   *
   * @returns Reference to the last element
   *
   * @warning If empty() is true, the behavior is undefined
   */
  constexpr const_reference back() const;
  /**
   * @brief
   * Returns a pointer to the underlying array serving as element storage.
   * The pointer is such that range [data(), data() + size()) is always a valid
   * range
   *
   * @returns Pointer to the underlying element storage. For non-empty
   * containers, the returned pointer compares equal to the address of the first
   * element.
   *
   * @warning If *this is empty, data() is not dereferenceable.
   */
  constexpr iterator data() noexcept;
  /**
   * @brief
   * Returns a pointer to the underlying array serving as element storage.
   * The pointer is such that range [data(), data() + size()) is always a valid
   * range
   *
   * @returns Pointer to the underlying element storage. For non-empty
   * containers, the returned pointer compares equal to the address of the first
   * element.
   *
   * @warning If *this is empty, data() is not dereferenceable.
   */
  constexpr const_iterator data() const noexcept;

  /**
   * @brief
   * Returns an iterator to the first element of *this.
   * If *this is empty, the returned iterator will be equal to end().
   *
   * @returns Iterator to the first element
   */
  constexpr iterator begin() noexcept;
  /**
   * @brief
   * Returns an iterator to the first element of *this.
   * If *this is empty, the returned iterator will be equal to end().
   *
   * @returns Iterator to the first element
   */
  constexpr const_iterator begin() const noexcept;
  /**
   * @brief
   * Returns an iterator to the first element of *this.
   * If *this is empty, the returned iterator will be equal to end().
   *
   * @returns Iterator to the first element
   */
  constexpr const_iterator cbegin() const noexcept;
  /**
   * @brief
   * Returns an iterator past the last element of *this.
   * This returned iterator only acts as a sentinel. It is not guaranteed to be
   * dereferenceable.
   *
   * @returns Iterator past the last element
   */
  constexpr iterator end() noexcept;
  /**
   * @brief
   * Returns an iterator past the last element of *this.
   * This returned iterator only acts as a sentinel. It is not guaranteed to be
   * dereferenceable.
   *
   * @returns Iterator past the last element
   */
  constexpr const_iterator end() const noexcept;
  /**
   * @brief
   * Returns an iterator past the last element of *this.
   * This returned iterator only acts as a sentinel. It is not guaranteed to be
   * dereferenceable.
   *
   * @returns Iterator past the last element
   */
  constexpr const_iterator cend() const noexcept;

  /**
   * Checks if the container has no elements
   *
   * @returns true if the container is empty, false otherwise
   */
  constexpr bool empty() const noexcept;
  /**
   * Returns the number of elements in the container
   *
   * @returns distance betwee begin() and end()
   */
  constexpr size_type size() const noexcept;
  /**
   * Returns the maximum number of elements the container is able to hold
   *
   * @returns Maximum number of elements, i.e. N
   */
  constexpr size_type max_size() const noexcept;

  /**
   * @brief
   * Exchanges the contents of the container with those of other. Does not cause
   * iterators and references to associate with the other container
   *
   * @param other	container to exchange the contents with
   */
  constexpr void swap(array& other) noexcept(std::is_nothrow_swappable_v<T>);
  /**
   * Assigns the value to all elements in the container.
   *
   * @param the value to assign to the elements
   */
  constexpr void fill(const_reference value);
};

template <typename T>
class array<T, 0> {
 private:
  T* data_ = nullptr;

 public:
  using value_type = T;
  using reference = T&;
  using const_reference = const T&;
  using iterator = T*;
  using const_iterator = const T*;
  using size_type = size_t;

  /**
   * Create empty array
   */
  array();
  /**
   * Create array from initializer list
   *
   * @param items initializer list
   */
  array(std::initializer_list<value_type> const& items);
  array(const array& m);
  array(array&& m);
  ~array();

  array& operator=(const array& m);
  array& operator=(array&& m);

  /**
   * @brief
   * Returns a reference to the element at specified location pos, with bounds
   * checking.
   *
   * @param pos position of the element to return
   *
   * @returns Reference to the requested element
   *
   * @throws std::out_of_range if pos >= size()
   */
  constexpr reference at(size_type pos);
  /**
   * @brief
   * Returns a reference to the element at specified location pos, with bounds
   * checking.
   *
   * @param pos position of the element to return
   *
   * @returns Reference to the requested element
   *
   * @throws std::out_of_range if pos >= size()
   */
  constexpr const_reference at(size_type pos) const;
  /**
   * Returns a reference to the element at specified location pos
   *
   * @param position of the element to return
   *
   * @returns Reference to the requested element
   *
   * @warning The behavior is undefined if pos >= size()
   */
  constexpr reference operator[](size_type pos);
  /**
   * Returns a reference to the element at specified location pos
   *
   * @param position of the element to return
   *
   * @returns Reference to the requested element
   *
   * @warning The behavior is undefined if pos >= size()
   */
  constexpr const_reference operator[](size_type pos) const;
  /**
   * Returns a reference to the first element in the container
   *
   * @returns Reference to the first element
   *
   * @warning If empty() is true, the behavior is undefined
   */
  constexpr reference front();
  /**
   * Returns a reference to the first element in the container
   *
   * @returns Reference to the first element
   *
   * @warning If empty() is true, the behavior is undefined
   */
  constexpr const_reference front() const;
  /**
   * Returns a reference to the last element in the container
   *
   * @returns Reference to the last element
   *
   * @warning If empty() is true, the behavior is undefined
   */
  constexpr reference back();
  /**
   * Returns a reference to the last element in the container
   *
   * @returns Reference to the last element
   *
   * @warning If empty() is true, the behavior is undefined
   */
  constexpr const_reference back() const;
  /**
   * @brief
   * Returns a pointer to the underlying array serving as element storage.
   * The pointer is such that range [data(), data() + size()) is always a valid
   * range
   *
   * @returns Pointer to the underlying element storage. For non-empty
   * containers, the returned pointer compares equal to the address of the first
   * element.
   *
   * @warning If *this is empty, data() is not dereferenceable.
   */
  constexpr iterator data() noexcept;
  /**
   * @brief
   * Returns a pointer to the underlying array serving as element storage.
   * The pointer is such that range [data(), data() + size()) is always a valid
   * range
   *
   * @returns Pointer to the underlying element storage. For non-empty
   * containers, the returned pointer compares equal to the address of the first
   * element.
   *
   * @warning If *this is empty, data() is not dereferenceable.
   */
  constexpr const_iterator data() const noexcept;

  /**
   * @brief
   * Returns an iterator to the first element of *this.
   * If *this is empty, the returned iterator will be equal to end().
   *
   * @returns Iterator to the first element
   */
  constexpr iterator begin() noexcept;
  /**
   * @brief
   * Returns an iterator to the first element of *this.
   * If *this is empty, the returned iterator will be equal to end().
   *
   * @returns Iterator to the first element
   */
  constexpr const_iterator begin() const noexcept;
  /**
   * @brief
   * Returns an iterator to the first element of *this.
   * If *this is empty, the returned iterator will be equal to end().
   *
   * @returns Iterator to the first element
   */
  constexpr const_iterator cbegin() const noexcept;
  /**
   * @brief
   * Returns an iterator past the last element of *this.
   * This returned iterator only acts as a sentinel. It is not guaranteed to be
   * dereferenceable.
   *
   * @returns Iterator past the last element
   */
  constexpr iterator end() noexcept;
  /**
   * @brief
   * Returns an iterator past the last element of *this.
   * This returned iterator only acts as a sentinel. It is not guaranteed to be
   * dereferenceable.
   *
   * @returns Iterator past the last element
   */
  constexpr const_iterator end() const noexcept;
  /**
   * @brief
   * Returns an iterator past the last element of *this.
   * This returned iterator only acts as a sentinel. It is not guaranteed to be
   * dereferenceable.
   *
   * @returns Iterator past the last element
   */
  constexpr const_iterator cend() const noexcept;

  /**
   * Checks if the container has no elements
   *
   * @returns true if the container is empty, false otherwise
   */
  constexpr bool empty() const noexcept;
  /**
   * Returns the number of elements in the container
   *
   * @returns distance betwee begin() and end()
   */
  constexpr size_type size() const noexcept;
  /**
   * Returns the maximum number of elements the container is able to hold
   *
   * @returns Maximum number of elements, i.e. N
   */
  constexpr size_type max_size() const noexcept;

  /**
   * @brief
   * Exchanges the contents of the container with those of other. Does not cause
   * iterators and references to associate with the other container
   *
   * @param other	container to exchange the contents with
   */
  constexpr void swap(array& other) noexcept;
  /**
   * Assigns the value to all elements in the container.
   *
   * @param the value to assign to the elements
   */
  constexpr void fill(const_reference value);
};

}  // namespace s21

#include "s21_array.tpp"

#endif