#ifndef S21_VECTOR_H_
#define S21_VECTOR_H_

#include <cstddef>           // Для size_t
#include <initializer_list>  // Для std::initializer_list
#include <stdexcept>         // Для std::out_of_range
#include <utility>           // Для std::move

namespace s21 {

template <typename T>
class vector {
 public:
  // Типы данных
  using value_type = T;
  using reference = T&;
  using const_reference = const T&;
  using iterator = T*;
  using const_iterator = const T*;
  using size_type = size_t;

  // Конструкторы и деструктор
  vector() noexcept;
  explicit vector(size_type size);
  vector(std::initializer_list<T> init_list);
  vector(const vector& other);
  vector(vector&& other) noexcept;
  ~vector();

  // Операторы присваивания
  vector& operator=(const vector& other);
  vector& operator=(vector&& other) noexcept;

  // Доступ к элементам
  reference operator[](size_type pos);
  const_reference operator[](size_type pos) const;
  reference at(size_type pos);
  const_reference at(size_type pos) const;
  reference front();
  const_reference front() const;
  reference back();
  const_reference back() const;
  T* data() noexcept;
  const T* data() const noexcept;

  // Итераторы
  iterator begin() noexcept;
  const_iterator begin() const noexcept;
  iterator end() noexcept;
  const_iterator end() const noexcept;

  // Ёмкость
  bool empty() const noexcept;
  size_type size() const noexcept;
  size_type capacity() const noexcept;
  void reserve(size_type new_cap);
  void shrink_to_fit();

  // Модификаторы
  void clear() noexcept;
  void push_back(const T& value);
  void push_back(T&& value);
  template <typename... Args>
  void emplace_back(Args&&... args);
  void pop_back();
  void swap(vector& other) noexcept;

  // insert_many методы
  template <typename... Args>
  iterator insert_many(const_iterator pos, Args&&... args);

  template <typename... Args>
  void insert_many_back(Args&&... args);

 private:
  T* data_;
  size_type size_;
  size_type capacity_;

  void reallocate(size_type new_cap);
};

}  // namespace s21

#include "s21_vector.tpp"  // Объявление содержимого шаблонного класса

#endif