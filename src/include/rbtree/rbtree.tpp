#pragma once
#ifndef RBTREE_TPP_
#define RBTREE_TPP_

#include <exception>
#include <functional>
#include <memory>
#include <string>

#include "rbtree.h"

namespace s21 {

template <typename K, typename T>
RBtree<K, T>::RBtree() : Btree<K, T>() {}

template <typename K, typename T>
RBtree<K, T>::RBtree(const RBtree<K, T> &tree) : Btree<K, T>() {
  this->size_ = tree.size_;
  if (tree.root_)
    this->root_ = new Node(*(tree.root_));
  else
    this->root_ = nullptr;
}

template <typename K, typename T>
RBtree<K, T>::RBtree(RBtree<K, T> &&tree) {
  this->root_ = tree.root_;
  this->size_ = tree.size_;
  tree.root_ = nullptr;
  tree.size_ = 0;
}

template <typename K, typename T>
bool RBtree<K, T>::add_find_prev_node(Node **prev, const K &key) {
  Node *prev_tmp = nullptr;
  Node *node = this->root_;
  bool free_key = true;
  while (node && free_key) {
    prev_tmp = node;
    if (key == node->key())
      free_key = false;
    else if (key < node->key()) {
      node = node->left();
    } else {
      node = node->right();
    }
  }
  *prev = prev_tmp;
  return free_key;
}

template <typename K, typename T>
RBtree<K, T>::Node *RBtree<K, T>::add_create_new_node(Node *prev, const K &key,
                                                      const T &value) {
  Node *new_node = new Node(key, value);
  new_node->set_parent(prev);
  if (!prev) {
    this->root_ = new_node;
  } else if (key < prev->key()) {
    prev->set_left(new_node);
  } else {
    prev->set_right(new_node);
  }
  new_node->set_color(Node::color_t::red);
  return new_node;
}

template <typename K, typename T>
bool RBtree<K, T>::add(const K &key, const T &value) {
  Node *prev;
  bool free_key = add_find_prev_node(&prev, key);
  if (free_key) {
    Node *new_node = add_create_new_node(prev, key, value);
    RB_insert_fixup(new_node);
    this->size_++;
  }
  return free_key;
}

template <typename K, typename T>
RBtree<K, T>::Node *RBtree<K, T>::remove_find_node(const K &key) {
  Node *node = this->root_;
  while (node && key != node->key()) {
    node = key < node->key() ? node->left() : node->right();
  }
  return node;
}

template <typename K, typename T>
RBtree<K, T>::Node *RBtree<K, T>::remove_pick_deleted(Node *target) {
  Node *deleted = nullptr;
  if (!target->left() || !target->right()) {
    deleted = target;
  } else {
    deleted = get_successor(target);  // with use of parent, really fast
  }
  return deleted;
}

template <typename K, typename T>
void RBtree<K, T>::remove_delete_node(Node *deleted) {
  deleted->set_left(nullptr);
  deleted->set_right(nullptr);
  delete deleted;
  this->size_--;
}

template <typename K, typename T>
RBtree<K, T>::Node *RBtree<K, T>::remove_pick_fixup(Node *deleted_son,
                                                    Node *deleted) {
  Node *fixup_node = deleted_son;
  if (!deleted_son) {
    fixup_node = new Node();
    fixup_node->set_parent(deleted->parent());
  } else {
    deleted_son->set_parent(deleted->parent());
  }
  return fixup_node;
}

template <typename K, typename T>
void RBtree<K, T>::remove_reformat_ptrs(Node *deleted, Node *deleted_son,
                                        Node *fixup_node, Node *target) {
  if (!deleted->parent()) {
    this->root_ = deleted_son ? deleted_son : fixup_node;
  } else if (deleted->parent()->left() == deleted) {
    deleted->parent()->set_left(deleted_son ? deleted_son : fixup_node);
  } else {
    deleted->parent()->set_right(deleted_son ? deleted_son : fixup_node);
  }
  if (deleted != target) {
    target->set_key(deleted->key());
    target->set_value(deleted->value());
  }
}

template <typename K, typename T>
void RBtree<K, T>::remove_delete_fixup(Node *deleted_son, Node *fixup_node) {
  if (!deleted_son) {
    if (fixup_node->parent()) {
      if (fixup_node->parent()->left() == fixup_node)
        fixup_node->parent()->set_left(nullptr);
      else if (fixup_node->parent()->right() == fixup_node)
        fixup_node->parent()->set_right(nullptr);
    }
    if (fixup_node == this->root_) this->root_ = nullptr;
    delete fixup_node;
  }
}

template <typename K, typename T>
bool RBtree<K, T>::remove(const K &key) {
  Node *target = remove_find_node(key);
  if (target) {
    Node *deleted = remove_pick_deleted(target);
    Node *deleted_son = deleted->left() ? deleted->left() : deleted->right();
    Node *fixup_node = remove_pick_fixup(deleted_son, deleted);
    remove_reformat_ptrs(deleted, deleted_son, fixup_node, target);
    if (deleted->color() == Node::color_t::black) {
      RB_remove_fixup(fixup_node);
    }
    remove_delete_fixup(deleted_son, fixup_node);
    remove_delete_node(deleted);
  }
  return target != nullptr;
}

template <typename K, typename T>
RBtree<K, T> &RBtree<K, T>::operator=(RBtree<K, T> &&tree) {
  if (this != &tree) {
    this->root_ = tree.root_;
    this->size_ = tree.size_;
    tree.root_ = nullptr;
    tree.size_ = 0;
  }
  return *this;
}

template <typename K, typename T>
RBtree<K, T> &RBtree<K, T>::operator=(const RBtree<K, T> &tree) {
  if (this == &tree) return *this;
  delete this->root_;
  if (tree.root_)
    this->root_ = new Node(*tree.root_);
  else
    this->root_ = tree.root_;
  this->size_ = tree.size_;
  return *this;
}

template <typename K, typename T>
void RBtree<K, T>::RB_insert_fixup(Node *node) {
  while (node && node->parent() &&
         node->parent()->color() == Node::color_t::red) {
    Node *parent = node->parent();
    Node *grand_parent = parent->parent();

    if (!grand_parent) break;

    if (parent == grand_parent->left()) {
      Node *uncle = grand_parent->right();
      if (uncle && uncle->color() == Node::color_t::red) {
        parent->set_color(Node::color_t::black);
        uncle->set_color(Node::color_t::black);
        grand_parent->set_color(Node::color_t::red);
        node = grand_parent;
      } else {
        if (node == parent->right()) {
          node = parent;
          left_rotation(node);
          parent = node->parent();
          grand_parent = parent ? parent->parent() : nullptr;
        }
        parent->set_color(Node::color_t::black);
        if (grand_parent) {
          grand_parent->set_color(Node::color_t::red);
          right_rotation(grand_parent);
        }
      }
    } else {
      Node *uncle = grand_parent->left();
      if (uncle && uncle->color() == Node::color_t::red) {
        parent->set_color(Node::color_t::black);
        uncle->set_color(Node::color_t::black);
        grand_parent->set_color(Node::color_t::red);
        node = grand_parent;
      } else {
        if (node == parent->left()) {
          node = parent;
          right_rotation(node);
          parent = node->parent();
          grand_parent = parent ? parent->parent() : nullptr;
        }
        parent->set_color(Node::color_t::black);
        if (grand_parent) {
          grand_parent->set_color(Node::color_t::red);
          left_rotation(grand_parent);
        }
      }
    }
  }
  this->root_->set_color(Node::color_t::black);
}

template <typename K, typename T>
void RBtree<K, T>::RB_remove_fixup(Node *node) {
  while (node != this->root_ && node->color() == Node::color_t::black) {
    if (node == node->parent()->left()) {
      Node *sibling = node->parent()->right();
      if (sibling && sibling->color() == Node::color_t::red) {
        sibling->set_color(Node::color_t::black);
        node->parent()->set_color(Node::color_t::red);
        left_rotation(node->parent());
        sibling = node->parent()->right();
      }
      if ((!sibling->left() ||
           sibling->left()->color() == Node::color_t::black) &&
          (!sibling->right() ||
           sibling->right()->color() == Node::color_t::black)) {
        sibling->set_color(Node::color_t::red);
        node = node->parent();
      } else {
        if (!sibling->right() ||
            sibling->right()->color() == Node::color_t::black) {
          if (sibling->left()) sibling->left()->set_color(Node::color_t::black);
          sibling->set_color(Node::color_t::red);
          right_rotation(sibling);
          sibling = node->parent()->right();
        }
        sibling->set_color(node->parent()->color());
        node->parent()->set_color(Node::color_t::black);
        if (sibling->right()) sibling->right()->set_color(Node::color_t::black);
        left_rotation(node->parent());
        node = this->root_;
      }
    } else {
      Node *sibling = node->parent()->left();
      if (sibling && sibling->color() == Node::color_t::red) {
        sibling->set_color(Node::color_t::black);
        node->parent()->set_color(Node::color_t::red);
        right_rotation(node->parent());
        sibling = node->parent()->left();
      }
      if ((!sibling->left() ||
           sibling->left()->color() == Node::color_t::black) &&
          (!sibling->right() ||
           sibling->right()->color() == Node::color_t::black)) {
        sibling->set_color(Node::color_t::red);
        node = node->parent();
      } else {
        if (!sibling->left() ||
            sibling->left()->color() == Node::color_t::black) {
          if (sibling->right())
            sibling->right()->set_color(Node::color_t::black);
          sibling->set_color(Node::color_t::red);
          left_rotation(sibling);
          sibling = node->parent()->left();
        }
        sibling->set_color(node->parent()->color());
        node->parent()->set_color(Node::color_t::black);
        if (sibling->left()) sibling->left()->set_color(Node::color_t::black);
        right_rotation(node->parent());
        node = this->root_;
      }
    }
  }
  node->set_color(Node::color_t::black);
}

template <typename K, typename T>
void RBtree<K, T>::left_rotation(Node *node) {
  if (!node || !node->right()) return;
  Node *x = node->right();
  node->set_right(x->left());
  if (x->left()) x->left()->set_parent(node);
  x->set_parent(node->parent());
  if (!node->parent()) {
    this->root_ = x;
  } else if (node == node->parent()->left()) {
    node->parent()->set_left(x);
  } else {
    node->parent()->set_right(x);
  }
  x->set_left(node);
  node->set_parent(x);
}

template <typename K, typename T>
void RBtree<K, T>::right_rotation(Node *node) {
  if (!node || !node->left()) return;
  Node *x = node->left();
  node->set_left(x->right());
  if (x->right()) x->right()->set_parent(node);
  x->set_parent(node->parent());
  if (!node->parent()) {
    this->root_ = x;
  } else if (node == node->parent()->right()) {
    node->parent()->set_right(x);
  } else {
    node->parent()->set_left(x);
  }
  x->set_right(node);
  node->set_parent(x);
}

template <typename K, typename T>
RBtree<K, T>::Node *RBtree<K, T>::left_most(Node *node) {
  Node *curr = node;
  while (curr->left()) curr = curr->left();
  return curr;
}

template <typename K, typename T>
RBtree<K, T>::Node *RBtree<K, T>::get_successor(Node *node) {
  Node *p;
  if (node->right()) {
    p = left_most(node->right());
  } else {  // not happening in remove; legacy
    p = node->parent();
    while (p && node == p->right()) {
      node = p;
      p = p->parent();
    }
  }
  return p;
}

}  // namespace s21

#endif