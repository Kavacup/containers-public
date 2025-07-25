#pragma once
#ifndef RBTREE_H
#define RBTREE_H

#include <exception>
#include <functional>
#include <memory>
#include <string>

#include "btree.h"

namespace s21 {

template <typename K, typename T>
class RBtree : public Btree<K, T> {
  using typename Btree<K, T>::Node;

 public:
  RBtree() : Btree<K, T>() {}
  RBtree(const RBtree<K, T> &tree) : Btree<K, T>() {
    this->size_ = tree.size_;
    if (tree.root_)
      this->root_ = new Node(*(tree.root_));
    else
      this->root_ = nullptr;
  }
  RBtree(RBtree<K, T> &&tree) {
    this->root_ = tree.root_;
    this->size_ = tree.size_;
    tree.root_ = nullptr;
    tree.size_ = 0;
  }

  bool Add(const K &key, const T &value) override {
    Node *prev = nullptr;
    Node *node = this->root_;
    while (node) {
      prev = node;
      if (key == node->Key()) return false;
      if (key < node->Key()) {
        node = node->Left();
      } else {
        node = node->Right();
      }
    }
    Node *new_node = new Node(key, value);
    new_node->SetParent(prev);
    if (!prev) {
      this->root_ = new_node;
    } else if (key < prev->Key()) {
      prev->SetLeft(new_node);
    } else {
      prev->SetRight(new_node);
    }
    new_node->SetColor(Node::Color::red);
    RBInsertFixup(new_node);
    this->size_++;
    return true;
  }

  RBtree<K, T> &operator=(RBtree<K, T> &&tree) {
    if (this != &tree) {
      this->root_ = tree.root_;
      this->size_ = tree.size_;
      tree.root_ = nullptr;
      tree.size_ = 0;
    }
    return *this;
  }

  bool Remove(const K &key) override {
    Node *temp = this->root_;
    while (temp && key != temp->Key()) {
      temp = key < temp->Key() ? temp->Left() : temp->Right();
    }
    if (!temp) return false;

    Node *deleted = nullptr;
    if (!temp->Left() || !temp->Right()) {
      deleted = temp;
    } else {
      // deleted = this->DoTreeNext(this->root_, temp->Key()); // not
      // efficient, but iterative
      deleted = getSucc(temp);  // with use of parent, really fast
    }

    Node *deleted_son = deleted->Left() ? deleted->Left() : deleted->Right();
    Node *fixup_node = deleted_son;

    if (!deleted_son) {
      fixup_node = new Node();
      fixup_node->SetParent(deleted->Parent());
    } else {
      deleted_son->SetParent(deleted->Parent());
    }

    if (!deleted->Parent()) {
      this->root_ = deleted_son ? deleted_son : fixup_node;
    } else if (deleted->Parent()->Left() == deleted) {
      deleted->Parent()->SetLeft(deleted_son ? deleted_son : fixup_node);
    } else {
      deleted->Parent()->SetRight(deleted_son ? deleted_son : fixup_node);
    }

    if (deleted != temp) {
      temp->SetKey(deleted->Key());
      temp->SetValue(deleted->Value());
    }

    if (deleted->Color() == Node::Color::black) {
      RBRemoveFixup(fixup_node);
    }

    if (!deleted_son) {
      if (fixup_node->Parent()) {
        if (fixup_node->Parent()->Left() == fixup_node)
          fixup_node->Parent()->SetLeft(nullptr);
        else if (fixup_node->Parent()->Right() == fixup_node)
          fixup_node->Parent()->SetRight(nullptr);
      }
      if (fixup_node == this->root_) this->root_ = nullptr;
      delete fixup_node;
    }

    deleted->SetLeft(nullptr);
    deleted->SetRight(nullptr);
    delete deleted;
    this->size_--;
    return true;
  }

  RBtree<K, T> &operator=(const RBtree<K, T> &tree) {
    if (this == &tree) return *this;
    delete this->root_;
    if (tree.root_)
      this->root_ = new Node(*tree.root_);
    else
      this->root_ = tree.root_;
    this->size_ = tree.size_;
    return *this;
  }

 private:
  void RBInsertFixup(Node *node) {
    while (node && node->Parent() &&
           node->Parent()->Color() == Node::Color::red) {
      Node *parent = node->Parent();
      Node *grand_parent = parent->Parent();

      if (!grand_parent) break;

      if (parent == grand_parent->Left()) {
        Node *uncle = grand_parent->Right();
        if (uncle && uncle->Color() == Node::Color::red) {
          parent->SetColor(Node::Color::black);
          uncle->SetColor(Node::Color::black);
          grand_parent->SetColor(Node::Color::red);
          node = grand_parent;
        } else {
          if (node == parent->Right()) {
            node = parent;
            LeftRotation(node);
            parent = node->Parent();
            grand_parent = parent ? parent->Parent() : nullptr;
          }
          parent->SetColor(Node::Color::black);
          if (grand_parent) {
            grand_parent->SetColor(Node::Color::red);
            RightRotation(grand_parent);
          }
        }
      } else {
        Node *uncle = grand_parent->Left();
        if (uncle && uncle->Color() == Node::Color::red) {
          parent->SetColor(Node::Color::black);
          uncle->SetColor(Node::Color::black);
          grand_parent->SetColor(Node::Color::red);
          node = grand_parent;
        } else {
          if (node == parent->Left()) {
            node = parent;
            RightRotation(node);
            parent = node->Parent();
            grand_parent = parent ? parent->Parent() : nullptr;
          }
          parent->SetColor(Node::Color::black);
          if (grand_parent) {
            grand_parent->SetColor(Node::Color::red);
            LeftRotation(grand_parent);
          }
        }
      }
    }
    this->root_->SetColor(Node::Color::black);
  }

  void RBRemoveFixup(Node *node) {
    while (node != this->root_ && node->Color() == Node::Color::black) {
      if (node == node->Parent()->Left()) {
        Node *sibling = node->Parent()->Right();
        if (sibling && sibling->Color() == Node::Color::red) {
          sibling->SetColor(Node::Color::black);
          node->Parent()->SetColor(Node::Color::red);
          LeftRotation(node->Parent());
          sibling = node->Parent()->Right();
        }
        if ((!sibling->Left() ||
             sibling->Left()->Color() == Node::Color::black) &&
            (!sibling->Right() ||
             sibling->Right()->Color() == Node::Color::black)) {
          sibling->SetColor(Node::Color::red);
          node = node->Parent();
        } else {
          if (!sibling->Right() ||
              sibling->Right()->Color() == Node::Color::black) {
            if (sibling->Left()) sibling->Left()->SetColor(Node::Color::black);
            sibling->SetColor(Node::Color::red);
            RightRotation(sibling);
            sibling = node->Parent()->Right();
          }
          sibling->SetColor(node->Parent()->Color());
          node->Parent()->SetColor(Node::Color::black);
          if (sibling->Right()) sibling->Right()->SetColor(Node::Color::black);
          LeftRotation(node->Parent());
          node = this->root_;
        }
      } else {
        Node *sibling = node->Parent()->Left();
        if (sibling && sibling->Color() == Node::Color::red) {
          sibling->SetColor(Node::Color::black);
          node->Parent()->SetColor(Node::Color::red);
          RightRotation(node->Parent());
          sibling = node->Parent()->Left();
        }
        if ((!sibling->Left() ||
             sibling->Left()->Color() == Node::Color::black) &&
            (!sibling->Right() ||
             sibling->Right()->Color() == Node::Color::black)) {
          sibling->SetColor(Node::Color::red);
          node = node->Parent();
        } else {
          if (!sibling->Left() ||
              sibling->Left()->Color() == Node::Color::black) {
            if (sibling->Right())
              sibling->Right()->SetColor(Node::Color::black);
            sibling->SetColor(Node::Color::red);
            LeftRotation(sibling);
            sibling = node->Parent()->Left();
          }
          sibling->SetColor(node->Parent()->Color());
          node->Parent()->SetColor(Node::Color::black);
          if (sibling->Left()) sibling->Left()->SetColor(Node::Color::black);
          RightRotation(node->Parent());
          node = this->root_;
        }
      }
    }
    node->SetColor(Node::Color::black);
  }

  void LeftRotation(Node *node) {
    if (!node || !node->Right()) return;
    Node *x = node->Right();
    node->SetRight(x->Left());
    if (x->Left()) x->Left()->SetParent(node);
    x->SetParent(node->Parent());
    if (!node->Parent()) {
      this->root_ = x;
    } else if (node == node->Parent()->Left()) {
      node->Parent()->SetLeft(x);
    } else {
      node->Parent()->SetRight(x);
    }
    x->SetLeft(node);
    node->SetParent(x);
  }

  void RightRotation(Node *node) {
    if (!node || !node->Left()) return;
    Node *x = node->Left();
    node->SetLeft(x->Right());
    if (x->Right()) x->Right()->SetParent(node);
    x->SetParent(node->Parent());
    if (!node->Parent()) {
      this->root_ = x;
    } else if (node == node->Parent()->Right()) {
      node->Parent()->SetRight(x);
    } else {
      node->Parent()->SetLeft(x);
    }
    x->SetRight(node);
    node->SetParent(x);
  }

  Node *leftMost(Node *node) {
    Node *curr = node;
    while (curr->Left()) curr = curr->Left();
    return curr;
  }

  Node *getSucc(Node *node) {
    if (node->Right()) return leftMost(node->Right());
    Node *p = node->Parent();
    while (p && node == p->Right()) {
      node = p;
      p = p->Parent();
    }
    return p;
  }
};

}  // namespace s21

#endif