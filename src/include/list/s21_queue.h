#ifndef S21_QUEUE_H_
#define S21_QUEUE_H_

#include "s21_list.h"  // Используем вашу реализацию list как основу

namespace s21 {

template <typename T>
class queue {
 private:
  // Основа реализации - ваш list
  list<T> container_;

 public:
  // Типы данных
  using value_type = T;              // Тип элементов
  using reference = T&;              // Ссылка на элемент
  using const_reference = const T&;  // Константная ссылка
  using size_type = size_t;          // Тип для размера

  // Конструктор по умолчанию
  queue() = default;

  // Конструктор с инициализацией через список
  explicit queue(std::initializer_list<value_type> const& items)
      : container_(items) {}

  // Конструктор копирования
  queue(const queue& q) : container_(q.container_) {}

  // Конструктор перемещения
  queue(queue&& q) noexcept : container_(std::move(q.container_)) {}

  // Деструктор (автоматически вызовется деструктор list)
  ~queue() = default;

  // Оператор присваивания копированием
  queue& operator=(const queue& q) {
    if (this != &q) {
      container_ = q.container_;
    }
    return *this;
  }

  // Оператор присваивания перемещением
  queue& operator=(queue&& q) noexcept {
    if (this != &q) {
      container_ = std::move(q.container_);
    }
    return *this;
  }

  // Доступ к первому элементу (константная версия)
  const_reference front() const {
    if (empty()) {
      throw std::out_of_range("Queue is empty");
    }
    return container_.front();
  }

  // Доступ к последнему элементу (константная версия)
  const_reference back() const {
    if (empty()) {
      throw std::out_of_range("Queue is empty");
    }
    return container_.back();
  }

  // Проверка на пустоту
  bool empty() const noexcept { return container_.empty(); }

  // Текущий размер очереди
  size_type size() const noexcept { return container_.size(); }

  // Добавление элемента в конец
  void push(const_reference value) { container_.push_back(value); }

  // Удаление первого элемента
  void pop() {
    if (empty()) {
      throw std::out_of_range("Queue is empty");
    }
    container_.pop_front();
  }

  // Обмен содержимого с другой очередью
  void swap(queue& other) noexcept { container_.swap(other.container_); }

  // Вставка нескольких элементов в конец
  template <typename... Args>
  void insert_many_back(Args&&... args) {
    // Используем fold expression для последовательной вставки
    (container_.push_back(std::forward<Args>(args)), ...);
  }
};

}  // namespace s21

#endif  // S21_QUEUE_H_