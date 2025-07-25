#pragma once
#ifndef RBTREE_H_
#define RBTREE_H_

#include "btree.h"

namespace s21 {

template <typename K, typename T>
class RBtree : public Btree<K, T> {
  using typename Btree<K, T>::Node;

 public:
  RBtree();
  RBtree(const RBtree<K, T> &tree);
  RBtree(RBtree<K, T> &&tree);

  bool add(const K &key, const T &value) override;
  bool remove(const K &key) override;

  RBtree<K, T> &operator=(const RBtree<K, T> &tree);
  RBtree<K, T> &operator=(RBtree<K, T> &&tree);

 private:
  bool add_find_prev_node(Node **prev, const K &key);
  Node *add_create_new_node(Node *prev, const K &key, const T &value);
  void RB_insert_fixup(Node *node);
  void RB_remove_fixup(Node *node);

  void left_rotation(Node *node);
  void right_rotation(Node *node);

  Node *left_most(Node *node);
  Node *get_successor(Node *node);
};

}  // namespace s21

#include "rbtree.tpp"

#endif