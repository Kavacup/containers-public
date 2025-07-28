#ifndef S21_STACK_H_
#define S21_STACK_H_

#include "../vector/s21_vector.h"

namespace s21 {

template <typename T>
class stack {
 public:
  using value_type = T;
  using reference = T&;
  using const_reference = const T&;
  using size_type = std::size_t;

  // Конструкторы
  stack();
  stack(std::initializer_list<value_type> init);
  stack(const stack& other);
  stack(stack&& other) noexcept;

  // Операторы присваивания
  stack& operator=(const stack& other);
  stack& operator=(stack&& other) noexcept;

  // Деструктор
  ~stack();

  // Методы
  bool empty() const noexcept;
  size_type size() const noexcept;
  reference top();
  const_reference top() const;

  void push(const_reference value);
  void push(value_type&& value);
  template <typename... Args>
  void emplace(Args&&... args);
  void pop();
  void swap(stack& other) noexcept;

  // insert_many метод
  template <typename... Args>
  void insert_many_back(Args&&... args);

 private:
  vector<T> data_;
};

}  // namespace s21

#include "s21_stack.tpp"  // Подключаем только ПОСЛЕ закрытия шаблона и namespace

#endif  // S21_STACK_H_
