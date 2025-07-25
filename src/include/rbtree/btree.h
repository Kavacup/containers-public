#pragma once
#ifndef BTREE_H
#define BTREE_H

#include <exception>
#include <functional>
#include <memory>
#include <string>

namespace s21 {

template <typename K, typename T>
class Btree {
 protected:
  class Node;
  Node *root_;
  size_t size_;

 public:
  Btree() : root_(nullptr), size_(0) {}
  Btree(const Btree<K, T> &tree) : size_(tree.size_) {
    if (tree.root_)
      root_ = new Node(*(tree.root_));
    else
      root_ = nullptr;
  }
  Btree(Btree<K, T> &&tree) {
    root_ = tree.root_;
    size_ = tree.size_;
    tree.root_ = nullptr;
    tree.size_ = 0;
  }
  ~Btree() { delete root_; }

  size_t Size() const { return size_; }

  bool Empty() const { return root_ == nullptr; }

  void Clear() {
    delete root_;
    root_ = nullptr;
    size_ = 0;
  }

  bool Contains(const K &key) const {
    Node *node = root_;
    while (node && key != node->Key()) {
      if (key < node->Key()) {
        node = node->Left();
      } else {
        node = node->Right();
      }
    }
    return node != nullptr;
  }

  T &Get(const K &key) const {
    Node *node = root_;
    while (node && key != node->Key()) {
      if (key < node->Key()) {
        node = node->Left();
      } else {
        node = node->Right();
      }
    }
    if (!node) throw std::out_of_range("Key not found");
    return node->Value();
  }

  virtual bool Add(const K &key, const T &value) {
    if (!root_) {
      root_ = new Node(key, value);
      size_++;
      return true;
    }
    Node *node = root_;
    Node *parent = nullptr;
    while (node) {
      parent = node;
      if (key == node->Key()) return false;
      if (key < node->Key()) {
        node = node->Left();
      } else {
        node = node->Right();
      }
    }
    Node *new_node = new Node(key, value);
    if (key < parent->Key()) {
      parent->SetLeft(new_node);
    } else {
      parent->SetRight(new_node);
    }
    size_++;
    return true;
  }

  virtual bool Remove(const K &key) {
    if (!root_) return false;
    Node *node = root_;
    Node *parent = nullptr;
    while (node && key != node->Key()) {
      parent = node;
      if (key < node->Key()) {
        node = node->Left();
      } else {
        node = node->Right();
      }
    }
    if (!node) return false;

    // parent = nullptr; // it's used further
    Node *temp_x, *temp_y;
    if (!node->Left() && !node->Right()) {
      temp_x = nullptr;
    } else if (!node->Left()) {
      temp_x = node->Right();
      node->SetRight(nullptr);  // else double free
    } else if (!node->Right()) {
      temp_x = node->Left();
      node->SetLeft(nullptr);  // else double free
    } else {
      parent = node;
      temp_y = node->Right();
      while (temp_y->Left()) {
        parent = temp_y;
        temp_y = temp_y->Left();
      }
      node->SetKey(temp_y->Key());
      node->SetValue(temp_y->Value());
      temp_x = temp_y->Right();
      node = temp_y;
      node->SetRight(nullptr);  // because right[temp_y] points to temp_x
    }
    if (!parent) {
      root_ = temp_x;
    } else {
      if (node->Key() < parent->Key()) {
        parent->SetLeft(temp_x);
      } else {
        parent->SetRight(temp_x);
      }
    }
    delete node;
    size_--;
    return true;
  }

  Btree<K, T> &operator=(const Btree<K, T> &tree) {
    if (this != &tree) {
      delete root_;
      if (tree.root_)
        root_ = new Node(*tree.root_);
      else
        root_ = tree.root_;
      size_ = tree.size_;
    }
    return *this;
  }

  Btree<K, T> &operator=(Btree<K, T> &&tree) {
    if (this != &tree) {
      root_ = tree.root_;
      size_ = tree.size_;
      tree.root_ = nullptr;
      tree.size_ = 0;
    }
    return *this;
  }

  size_t MaxSize() const {
    return std::numeric_limits<size_t>::max() / sizeof(Node);
  }

 public:
  class Iterator {
   public:
    Iterator() : tree_rawptr_(nullptr), tree_ptr_(nullptr), isSet_(false) {}
    Iterator(const Btree<K, T> *tree, bool isSet)
        : tree_rawptr_(const_cast<Btree<K, T> *>(tree)),
          tree_ptr_(std::make_shared<Btree<K, T>>(*tree)),
          isSet_(isSet) {
      if (!tree) throw std::logic_error("No root present");
      if (isSet) key_ = tree->GetLeastKey();
    }

    Iterator(const Btree<K, T>::Iterator &it)
        : tree_rawptr_(it.tree_rawptr_),
          tree_ptr_(std::make_shared<Btree<K, T>>(*it.tree_ptr_)),
          isSet_(it.isSet_),
          key_(it.key_) {}

    Iterator(Btree<K, T>::Iterator &&it) {
      tree_rawptr_ = it.tree_rawptr_;
      tree_ptr_ = std::move(it.tree_ptr_);
      isSet_ = it.isSet_;
      key_ = it.key_;
      it.tree_rawptr_ = nullptr;
      it.tree_ptr_ = nullptr;
      it.isSet_ = false;
      it.key_ = 0;
    }

    bool operator==(const Iterator &it) const {
      bool isEqual = true;
      if (tree_rawptr_ != it.tree_rawptr_)
        isEqual = false;
      else if (isSet_ != it.isSet_)
        isEqual = false;
      else if (isSet_ && key_ != it.key_)
        isEqual = false;
      return isEqual;
    }
    bool operator!=(const Iterator &it) const { return !(*this == it); }
    Iterator &operator=(const Iterator &it) {
      tree_rawptr_ = it.tree_rawptr_;
      tree_ptr_ = std::make_shared<Btree<K, T>>(*(it.tree_ptr_));
      isSet_ = it.isSet_;
      key_ = it.key_;
      return *this;
    }

    Iterator &operator++() {
      if (isSet_) {
        try {
          key_ = tree_rawptr_->GetNextKey(key_);
        } catch (std::exception &e) {
          isSet_ = false;
        }
      }
      return *this;
    }
    Iterator operator++(int) {
      Iterator it = *this;
      if (isSet_) {
        try {
          key_ = tree_rawptr_->GetNextKey(key_);
        } catch (std::exception &e) {
          isSet_ = false;
        }
      }
      return it;
    }
    Iterator &operator--() {
      if (isSet_) {
        try {
          key_ = tree_rawptr_->GetPrevKey(key_);
        } catch (std::exception &ignored) {
        }
      }
      return *this;
    }
    Iterator operator--(int) {
      Iterator it = *this;
      if (isSet_) {
        try {
          key_ = tree_rawptr_->GetPrevKey(key_);
        } catch (std::exception &ignored) {
        }
      }
      return it;
    }

    K Key() const {
      if (isSet_) return key_;
      throw std::out_of_range("iterator is not set");
    }
    T &operator*() const {
      if (isSet_) return tree_rawptr_->Get(key_);
      throw std::out_of_range("iterator is not set");
    }

   private:
    Btree<K, T> *tree_rawptr_;
    std::shared_ptr<Btree<K, T>> tree_ptr_;
    bool isSet_;
    K key_;
  };
  friend class Iterator;

  class ReverseIterator {
   public:
    ReverseIterator()
        : tree_rawptr_(nullptr), tree_ptr_(nullptr), isSet_(false) {}
    ReverseIterator(const Btree<K, T> *tree, bool isSet)
        : tree_rawptr_(const_cast<Btree<K, T> *>(tree)),
          tree_ptr_(std::make_shared<Btree<K, T>>(*tree)),
          isSet_(isSet) {
      if (!tree) throw std::logic_error("No root present");
      if (isSet) key_ = tree->GetLargestKey();
    }

    ReverseIterator(const Btree<K, T>::ReverseIterator &it)
        : tree_rawptr_(it.tree_rawptr_),
          tree_ptr_(std::make_shared<Btree<K, T>>(*it.tree_ptr_)),
          isSet_(it.isSet_),
          key_(it.key_) {}

    ReverseIterator(Btree<K, T>::ReverseIterator &&it) {
      tree_rawptr_ = it.tree_rawptr_;
      tree_ptr_ = std::move(it.tree_ptr_);
      isSet_ = it.isSet_;
      key_ = it.key_;
      it.tree_rawptr_ = nullptr;
      it.tree_ptr_ = nullptr;
      it.isSet_ = false;
      it.key_ = 0;
    }

    bool operator==(const ReverseIterator &it) const {
      bool isEqual = true;
      if (tree_rawptr_ != it.tree_rawptr_)
        isEqual = false;
      else if (isSet_ != it.isSet_)
        isEqual = false;
      else if (isSet_ && key_ != it.key_)
        isEqual = false;
      return isEqual;
    }
    bool operator!=(const ReverseIterator &it) const { return !(*this == it); }
    ReverseIterator &operator=(const ReverseIterator &it) {
      tree_rawptr_ = it.tree_rawptr_;
      tree_ptr_ = std::make_shared<Btree<K, T>>(*it.tree_ptr_);
      isSet_ = it.isSet_;
      key_ = it.key_;
      return *this;
    }

    ReverseIterator &operator++() {
      if (isSet_) {
        try {
          key_ = tree_rawptr_->GetPrevKey(key_);
        } catch (std::exception &e) {
          isSet_ = false;
        }
      }
      return *this;
    }
    ReverseIterator operator++(int) {
      ReverseIterator it = *this;
      if (isSet_) {
        try {
          key_ = tree_rawptr_->GetPrevKey(key_);
        } catch (std::exception &e) {
          isSet_ = false;
        }
      }
      return it;
    }
    ReverseIterator &operator--() {
      if (isSet_) {
        try {
          key_ = tree_rawptr_->GetNextKey(key_);
        } catch (std::exception &ignored) {
        }
      }
      return *this;
    }
    ReverseIterator operator--(int) {
      ReverseIterator it = *this;
      if (isSet_) {
        try {
          key_ = tree_rawptr_->GetNextKey(key_);
        } catch (std::exception &ignored) {
        }
      }
      return it;
    }

    K Key() const {
      if (isSet_) return key_;
      throw std::out_of_range("iterator is not set");
    }
    T &operator*() const {
      if (isSet_) return tree_rawptr_->Get(key_);
      throw std::out_of_range("iterator is not set");
    }

   private:
    Btree<K, T> *tree_rawptr_;
    std::shared_ptr<Btree<K, T>> tree_ptr_;
    bool isSet_;
    K key_;
  };
  friend class ReverseIterator;

  Iterator Begin() const {
    if (!root_) return End();
    return Iterator(this, true);
  }
  Iterator End() const { return Iterator(this, false); }
  ReverseIterator Rbegin() const {
    if (!root_) return Rend();
    return ReverseIterator(this, true);
  }
  ReverseIterator Rend() const { return ReverseIterator(this, false); }

  Iterator Find(const K &key) const {
    auto it = Begin();
    while (it != End() && it.Key() != key) ++it;
    return it;
  }

 protected:
  K GetLargestKey() const {
    if (!root_) throw std::logic_error("No root present");
    Node *node = root_;
    while (node->Right()) node = node->Right();
    return node->Key();
  }
  K GetLeastKey() const {
    if (!root_) throw std::logic_error("No root present");
    Node *node = root_;
    while (node->Left()) node = node->Left();
    return node->Key();
  }
  K GetNextKey(const K &key) const {
    if (!root_) throw std::logic_error("No root present");
    Node *result = DoTreeNext(root_, key);
    if (!result) throw std::logic_error("No next node");
    return result->Key();
  }
  Node *DoTreeNext(Node *node, const K &key) const {
    if (!node) return NULL;
    if (node->Key() > key) {
      Node *candidate = DoTreeNext(node->Left(), key);
      if (candidate) return candidate;
      return node;
    } else {
      return DoTreeNext(node->Right(), key);
    }
  }
  K GetPrevKey(const K &key) const {
    if (!root_) throw std::logic_error("No root present");
    Node *result = DoTreePrev(root_, key);
    if (!result) throw std::logic_error("No next node");
    return result->Key();
  }
  Node *DoTreePrev(Node *node, const K &key) const {
    if (!node) return NULL;
    if (node->Key() < key) {
      Node *candidate = DoTreePrev(node->Right(), key);
      if (candidate) return candidate;
      return node;
    } else {
      return DoTreePrev(node->Left(), key);
    }
  }

  void TraverseAllLRT(
      std::function<void(const Node *, size_t)> callback) const {
    TraverseNodeLRT(root_, 0, callback);
  }
  void TraverseNodeLRT(
      const Node *node, size_t level,
      std::function<void(const Node *, size_t)> callback) const {
    if (!node) return;
    Node *left = node->Left();
    TraverseNodeLRT(left, level + 1, callback);
    Node *right = node->Right();
    TraverseNodeLRT(right, level + 1, callback);
    callback(node, level);
  }
  void TraverseAll(std::function<void(const Node *, size_t)> callback) const {
    TraverseNode(root_, 0, callback);
  }
  void TraverseNode(const Node *node, size_t level,
                    std::function<void(const Node *, size_t)> callback) const {
    if (!node) return;
    Node *right = node->Right();
    TraverseNode(right, level + 1, callback);
    callback(node, level);
    Node *left = node->Left();
    TraverseNode(left, level + 1, callback);
  }

  Node *Merge(Node *t1, Node *t2) {
    if (!t1 && !t2) return nullptr;
    if (!t1) return new Node(*t2);
    if (!t2) return new Node(*t1);

    if (t1->Key() == t2->Key()) {
      Node *merged = t1;
      merged->SetLeft(Merge(t1->Left(), t2->Left()));
      merged->SetRight(Merge(t1->Right(), t2->Right()));
      return merged;
    }

    Node *copied = t1;
    copied = InsertCopy(copied, t2);  // returns root_
    return copied;
  }

  Node *InsertCopy(Node *dest, Node *src) {
    if (!src) return dest;
    dest = RootInsert(dest, src);
    InsertCopy(dest, src->Left());
    InsertCopy(dest, src->Right());
    return dest;
  }

  Node *RootInsert(Node *dest, Node *newNode) {
    K key = newNode->Key();
    T value = newNode->Value();
    if (!dest) {  // not happening
      dest = new Node(key, value);
      size_++;
      return dest;
    }
    Node *node = dest;
    Node *parent = nullptr;
    while (node) {
      parent = node;
      if (key < node->Key()) {
        node = node->Left();
      } else if (key > node->Key()) {
        node = node->Right();
      } else {
        return dest;  // preserve as is
      }
    }
    Node *temp = new Node(key, value);
    if (key < parent->Key()) {
      parent->SetLeft(temp);
    } else {
      parent->SetRight(temp);
    }
    size_++;
    return dest;
  }

 protected:
  class Node {
   public:
    enum class Color { red, black };
    Node() {
      value_ptr_ = nullptr;
      parent_ = nullptr;
      left_ = nullptr;
      right_ = nullptr;
      color_ = Color::black;
    }
    Node(const K &key, const T &value, Node *parent, Node *left, Node *right,
         Color color)
        : key_(key),
          value_ptr_(std::make_shared<T>(value)),
          parent_(parent),
          left_(left),
          right_(right),
          color_(color) {}
    Node(const K &key, const T &value)
        : Node(key, value, nullptr, nullptr, nullptr, Color::black) {}
    Node(const Node &node)
        : key_(node.key_), value_ptr_(std::make_shared<T>(*(node.value_ptr_))) {
      parent_ = nullptr;
      left_ = node.left_ ? new Node(*(node.left_)) : nullptr;
      right_ = node.right_ ? new Node(*(node.right_)) : nullptr;
      color_ = node.color_;
    }
    ~Node() {
      if (left_) delete left_;
      if (right_) delete right_;
    }

    K Key() const { return key_; }
    T &Value() const { return *value_ptr_; }
    Node *Parent() const { return parent_; }
    Node *Left() const { return left_; }
    Node *Right() const { return right_; }

    void SetKey(const K &key) { this->key_ = key; }
    void SetValue(const T &value) { value_ptr_ = std::make_shared<T>(value); }
    void SetParent(Node *parent) { parent_ = parent; }
    void SetLeft(Node *left) { left_ = left; }
    void SetRight(Node *right) { right_ = right; }

    enum Color Color() const { return color_; }
    void SetColor(enum Color color) { color_ = color; }

   private:
    K key_;
    std::shared_ptr<T> value_ptr_;
    Node *parent_;
    Node *left_;
    Node *right_;
    enum Color color_;
  };
};

}  // namespace s21

#endif