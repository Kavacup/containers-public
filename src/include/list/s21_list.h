#ifndef S21_LIST_H_
#define S21_LIST_H_

#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <utility>

namespace s21 {

template <typename T>
class list {
 private:
  struct Node {
    T value;
    Node* prev;
    Node* next;

    Node(const T& val = T(), Node* p = nullptr, Node* n = nullptr)
        : value(val), prev(p), next(n) {}
  };

  Node* head_;
  Node* tail_;
  size_t size_;

  void clear_list() noexcept;
  void init_sentinels();

 public:
  class ListIterator;
  class ListConstIterator;

  using value_type = T;
  using reference = T&;
  using const_reference = const T&;
  using iterator = ListIterator;
  using const_iterator = ListConstIterator;
  using size_type = size_t;

  // Конструкторы
  list();
  explicit list(size_type n);
  list(std::initializer_list<T> const& items);
  list(const list& other);
  list(list&& other) noexcept;
  ~list();

  // Операторы присваивания
  list& operator=(const list& other);
  list& operator=(list&& other) noexcept;

  // Доступ к элементам
  const_reference front() const;
  const_reference back() const;

  // Итераторы
  iterator begin() noexcept;
  const_iterator begin() const noexcept;
  iterator end() noexcept;
  const_iterator end() const noexcept;

  // Ёмкость
  bool empty() const noexcept;
  size_type size() const noexcept;
  size_type max_size() const noexcept;

  // Модификаторы
  void clear() noexcept;
  iterator insert(iterator pos, const T& value);
  void erase(iterator pos);
  void push_back(const T& value);
  void pop_back();
  void push_front(const T& value);
  void pop_front();
  void swap(list& other) noexcept;

  // Part 3
  template <typename... Args>
  iterator insert_many(iterator pos, Args&&... args);  // Исправлено

  template <typename... Args>
  void insert_many_back(Args&&... args);

  template <typename... Args>
  void insert_many_front(Args&&... args);

 private:
  iterator insert_node(Node* pos_node, Node* new_node);
  void erase_node(Node* node);
};

// Итератор
template <typename T>
class list<T>::ListIterator {
 public:
  ListIterator() : current_(nullptr) {}
  explicit ListIterator(Node* node) : current_(node) {}

  reference operator*() { return current_->value; }
  ListIterator& operator++() {
    current_ = current_->next;
    return *this;
  }
  ListIterator operator++(int) {
    ListIterator tmp = *this;
    current_ = current_->next;
    return tmp;
  }
  ListIterator& operator--() {
    current_ = current_->prev;
    return *this;
  }
  ListIterator operator--(int) {
    ListIterator tmp = *this;
    current_ = current_->prev;
    return tmp;
  }
  bool operator==(const ListIterator& other) const {
    return current_ == other.current_;
  }
  bool operator!=(const ListIterator& other) const {
    return current_ != other.current_;
  }

  Node* node() const { return current_; }

 private:
  Node* current_;
};

// Константный итератор
// Константный итератор
template <typename T>
class list<T>::ListConstIterator : public ListIterator {
 public:
  ListConstIterator() : ListIterator() {}
  explicit ListConstIterator(Node* node) : ListIterator(node) {}
  const_reference operator*() const {
    return const_cast<const Node*>(this->node())->value;
  }
};

}  // namespace s21

#include "s21_list.tpp"

#endif  // S21_LIST_H_