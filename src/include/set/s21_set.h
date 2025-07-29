#ifndef S21_SET_H_
#define S21_SET_H_

#include <initializer_list>
#include <utility>

#include "../vector/s21_vector.h"

namespace s21 {
template <typename T>
class Set {
 private:
  struct Node {
    T value;
    Node* left;
    Node* right;
    Node* parent;
    Node(const T& val)
        : value(val), left(nullptr), right(nullptr), parent(nullptr) {}
  };

 public:
  class Iterator {
   public:
    Iterator(Node* ptr = nullptr) : node_(ptr) {}

    T& operator*() const;
    Iterator& operator++();
    Iterator operator++(int);
    bool operator!=(const Iterator& other) const;
    bool operator==(const Iterator& other) const;

   private:
    Node* node_;
    friend class Set;
  };

  // Конструторы
  Set();
  Set(std::initializer_list<T> items);
  Set(const Set& other);
  Set(Set&& other) noexcept;

  // Деструктор
  ~Set();

  // Операторы присваивания
  Set& operator=(const Set& other);
  Set& operator=(Set&& other) noexcept;

  // Методы
  std::pair<Iterator, bool> insert(const T& value);
  void erase(Iterator pos);
  void clear();
  bool contains(const T& value) const;
  size_t size() const;
  bool empty() const;

  Iterator begin() const;
  Iterator end() const;

  // insert_many метод
  template <typename... Args>
  vector<std::pair<Iterator, bool>> insert_many(Args&&... args);

 private:
  Node* root_;
  size_t size_;

  void copy_tree(Node* node);
  void destroy_tree(Node* node);
  Node* insert_node(Node* node, const T& value, Node* parent, bool& inserted);
  Node* minimum(Node* node) const;
  Node* next_node(Node* node) const;
  Node* find_node(Node* node, const T& value) const;
  void transplant(Node* u, Node* v);
  void erase_node(Node* node);
};
}  // namespace s21

#include "s21_set.tpp"

#endif