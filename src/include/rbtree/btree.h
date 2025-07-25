#pragma once
#ifndef BTREE_H_
#define BTREE_H_

#include <functional>
#include <memory>

namespace s21 {

template <typename K, typename T>
class Btree {
 protected:
  class Node;
  Node *root_;
  size_t size_;

 public:
  Btree();
  Btree(const Btree<K, T> &tree);
  Btree(Btree<K, T> &&tree);
  ~Btree();

  size_t size() const;
  size_t max_size() const;
  bool empty() const;
  void clear();
  bool contains(const K &key) const;

  T &get(const K &key) const;
  virtual bool add(const K &key, const T &value);
  virtual bool remove(const K &key);

  Btree<K, T> &operator=(const Btree<K, T> &tree);
  Btree<K, T> &operator=(Btree<K, T> &&tree);

 public:
  class Iterator {
   public:
    Iterator();
    Iterator(const Btree<K, T> *tree, bool isSet);
    Iterator(const Btree<K, T>::Iterator &it);
    Iterator(Btree<K, T>::Iterator &&it);

    bool operator==(const Iterator &it) const;
    bool operator!=(const Iterator &it) const;
    Iterator &operator=(const Iterator &it);
    Iterator &operator=(Iterator &&it);

    Iterator &operator++();
    Iterator operator++(int);
    Iterator &operator--();
    Iterator operator--(int);

    K key() const;
    T &operator*() const;

   private:
    Btree<K, T> *tree_rawptr_;
    std::shared_ptr<Btree<K, T>> tree_ptr_;
    bool isSet_;
    K key_;
  };
  friend class Iterator;

  class ReverseIterator {
   public:
    ReverseIterator();
    ReverseIterator(const Btree<K, T> *tree, bool isSet);
    ReverseIterator(const Btree<K, T>::ReverseIterator &it);
    ReverseIterator(Btree<K, T>::ReverseIterator &&it);

    bool operator==(const ReverseIterator &it) const;
    bool operator!=(const ReverseIterator &it) const;
    ReverseIterator &operator=(const ReverseIterator &it);
    ReverseIterator &operator=(ReverseIterator &&it);

    ReverseIterator &operator++();
    ReverseIterator operator++(int);
    ReverseIterator &operator--();
    ReverseIterator operator--(int);

    K key() const;
    T &operator*() const;

   private:
    Btree<K, T> *tree_rawptr_;
    std::shared_ptr<Btree<K, T>> tree_ptr_;
    bool isSet_;
    K key_;
  };
  friend class ReverseIterator;

  Iterator begin() const;
  Iterator end() const;
  ReverseIterator rbegin() const;
  ReverseIterator rend() const;

  Iterator find(const K &key) const;

 protected:
  K get_largest_key() const;
  K get_least_key() const;
  K get_next_key(const K &key) const;
  Node *do_tree_next(Node *node, const K &key) const;
  K get_prev_key(const K &key) const;
  Node *do_tree_prev(Node *node, const K &key) const;

  void traverse_all_LRT(
      std::function<void(const Node *, size_t)> callback) const;
  void traverse_node_LRT(
      const Node *node, size_t level,
      std::function<void(const Node *, size_t)> callback) const;
  void traverse_all(std::function<void(const Node *, size_t)> callback) const;
  void traverse_node(const Node *node, size_t level,
                     std::function<void(const Node *, size_t)> callback) const;

  Node *merge(Node *t1, Node *t2);
  Node *insert_copy(Node *dest, Node *src);
  Node *root_insert(Node *dest, Node *newNode);

 protected:
  class Node {
   public:
    enum class color_t { red, black };
    Node();
    Node(const K &key, const T &value, Node *parent, Node *left, Node *right,
         color_t color);
    Node(const K &key, const T &value);
    Node(const Node &node);
    ~Node();

    K key() const;
    T &value() const;
    Node *parent() const;
    Node *left() const;
    Node *right() const;

    void set_key(const K &key);
    void set_value(const T &value);
    void set_parent(Node *parent);
    void set_left(Node *left);
    void set_right(Node *right);

    enum color_t color() const;
    void set_color(enum color_t color);

   private:
    K key_;
    std::shared_ptr<T> value_ptr_;
    Node *parent_;
    Node *left_;
    Node *right_;
    enum color_t color_;
  };
};

}  // namespace s21

#include "btree.tpp"

#endif