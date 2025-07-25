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

  size_t size() const { return size_; }

  bool empty() const { return root_ == nullptr; }

  void clear() {
    delete root_;
    root_ = nullptr;
    size_ = 0;
  }

  bool contains(const K &key) const {
    Node *node = root_;
    while (node && key != node->key()) {
      if (key < node->key()) {
        node = node->left();
      } else {
        node = node->right();
      }
    }
    return node != nullptr;
  }

  T &get(const K &key) const {
    Node *node = root_;
    while (node && key != node->key()) {
      if (key < node->key()) {
        node = node->left();
      } else {
        node = node->right();
      }
    }
    if (!node) throw std::out_of_range("key not found");
    return node->value();
  }

  virtual bool add(const K &key, const T &value) {
    if (!root_) {
      root_ = new Node(key, value);
      size_++;
      return true;
    }
    Node *node = root_;
    Node *parent = nullptr;
    while (node) {
      parent = node;
      if (key == node->key()) return false;
      if (key < node->key()) {
        node = node->left();
      } else {
        node = node->right();
      }
    }
    Node *new_node = new Node(key, value);
    if (key < parent->key()) {
      parent->set_left(new_node);
    } else {
      parent->set_right(new_node);
    }
    size_++;
    return true;
  }

  virtual bool remove(const K &key) {
    if (!root_) return false;
    Node *node = root_;
    Node *parent = nullptr;
    while (node && key != node->key()) {
      parent = node;
      if (key < node->key()) {
        node = node->left();
      } else {
        node = node->right();
      }
    }
    if (!node) return false;

    // parent = nullptr; // it's used further
    Node *temp_x, *temp_y;
    if (!node->left() && !node->right()) {
      temp_x = nullptr;
    } else if (!node->left()) {
      temp_x = node->right();
      node->set_right(nullptr);  // else double free
    } else if (!node->right()) {
      temp_x = node->left();
      node->set_left(nullptr);  // else double free
    } else {
      parent = node;
      temp_y = node->right();
      while (temp_y->left()) {
        parent = temp_y;
        temp_y = temp_y->left();
      }
      node->set_key(temp_y->key());
      node->set_value(temp_y->value());
      temp_x = temp_y->right();
      node = temp_y;
      node->set_right(nullptr);  // because right[temp_y] points to temp_x
    }
    if (!parent) {
      root_ = temp_x;
    } else {
      if (node->key() < parent->key()) {
        parent->set_left(temp_x);
      } else {
        parent->set_right(temp_x);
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

  size_t max_size() const {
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
      if (isSet) key_ = tree->get_least_key();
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
          key_ = tree_rawptr_->get_next_key(key_);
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
          key_ = tree_rawptr_->get_next_key(key_);
        } catch (std::exception &e) {
          isSet_ = false;
        }
      }
      return it;
    }
    Iterator &operator--() {
      if (isSet_) {
        try {
          key_ = tree_rawptr_->get_prev_key(key_);
        } catch (std::exception &ignored) {
        }
      }
      return *this;
    }
    Iterator operator--(int) {
      Iterator it = *this;
      if (isSet_) {
        try {
          key_ = tree_rawptr_->get_prev_key(key_);
        } catch (std::exception &ignored) {
        }
      }
      return it;
    }

    K key() const {
      if (isSet_) return key_;
      throw std::out_of_range("iterator is not set");
    }
    T &operator*() const {
      if (isSet_) return tree_rawptr_->get(key_);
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
      if (isSet) key_ = tree->get_largest_key();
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
          key_ = tree_rawptr_->get_prev_key(key_);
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
          key_ = tree_rawptr_->get_prev_key(key_);
        } catch (std::exception &e) {
          isSet_ = false;
        }
      }
      return it;
    }
    ReverseIterator &operator--() {
      if (isSet_) {
        try {
          key_ = tree_rawptr_->get_next_key(key_);
        } catch (std::exception &ignored) {
        }
      }
      return *this;
    }
    ReverseIterator operator--(int) {
      ReverseIterator it = *this;
      if (isSet_) {
        try {
          key_ = tree_rawptr_->get_next_key(key_);
        } catch (std::exception &ignored) {
        }
      }
      return it;
    }

    K key() const {
      if (isSet_) return key_;
      throw std::out_of_range("iterator is not set");
    }
    T &operator*() const {
      if (isSet_) return tree_rawptr_->get(key_);
      throw std::out_of_range("iterator is not set");
    }

   private:
    Btree<K, T> *tree_rawptr_;
    std::shared_ptr<Btree<K, T>> tree_ptr_;
    bool isSet_;
    K key_;
  };
  friend class ReverseIterator;

  Iterator begin() const {
    if (!root_) return end();
    return Iterator(this, true);
  }
  Iterator end() const { return Iterator(this, false); }
  ReverseIterator rbegin() const {
    if (!root_) return rend();
    return ReverseIterator(this, true);
  }
  ReverseIterator rend() const { return ReverseIterator(this, false); }

  Iterator find(const K &key) const {
    auto it = begin();
    while (it != end() && it.key() != key) ++it;
    return it;
  }

 protected:
  K get_largest_key() const {
    if (!root_) throw std::logic_error("No root present");
    Node *node = root_;
    while (node->right()) node = node->right();
    return node->key();
  }
  K get_least_key() const {
    if (!root_) throw std::logic_error("No root present");
    Node *node = root_;
    while (node->left()) node = node->left();
    return node->key();
  }
  K get_next_key(const K &key) const {
    if (!root_) throw std::logic_error("No root present");
    Node *result = do_tree_next(root_, key);
    if (!result) throw std::logic_error("No next node");
    return result->key();
  }
  Node *do_tree_next(Node *node, const K &key) const {
    if (!node) return NULL;
    if (node->key() > key) {
      Node *candidate = do_tree_next(node->left(), key);
      if (candidate) return candidate;
      return node;
    } else {
      return do_tree_next(node->right(), key);
    }
  }
  K get_prev_key(const K &key) const {
    if (!root_) throw std::logic_error("No root present");
    Node *result = do_tree_prev(root_, key);
    if (!result) throw std::logic_error("No next node");
    return result->key();
  }
  Node *do_tree_prev(Node *node, const K &key) const {
    if (!node) return NULL;
    if (node->key() < key) {
      Node *candidate = do_tree_prev(node->right(), key);
      if (candidate) return candidate;
      return node;
    } else {
      return do_tree_prev(node->left(), key);
    }
  }

  void traverse_all_LRT(
      std::function<void(const Node *, size_t)> callback) const {
    traverse_node_LRT(root_, 0, callback);
  }
  void traverse_node_LRT(
      const Node *node, size_t level,
      std::function<void(const Node *, size_t)> callback) const {
    if (!node) return;
    Node *left = node->left();
    traverse_node_LRT(left, level + 1, callback);
    Node *right = node->right();
    traverse_node_LRT(right, level + 1, callback);
    callback(node, level);
  }
  void traverse_all(std::function<void(const Node *, size_t)> callback) const {
    traverse_node(root_, 0, callback);
  }
  void traverse_node(const Node *node, size_t level,
                     std::function<void(const Node *, size_t)> callback) const {
    if (!node) return;
    Node *right = node->right();
    traverse_node(right, level + 1, callback);
    callback(node, level);
    Node *left = node->left();
    traverse_node(left, level + 1, callback);
  }

  Node *merge(Node *t1, Node *t2) {
    if (!t1 && !t2) return nullptr;
    if (!t1) return new Node(*t2);
    if (!t2) return new Node(*t1);

    if (t1->key() == t2->key()) {
      Node *merged = t1;
      merged->set_left(merge(t1->left(), t2->left()));
      merged->set_right(merge(t1->right(), t2->right()));
      return merged;
    }

    Node *copied = t1;
    copied = insert_copy(copied, t2);  // returns root_
    return copied;
  }

  Node *insert_copy(Node *dest, Node *src) {
    if (!src) return dest;
    dest = root_insert(dest, src);
    insert_copy(dest, src->left());
    insert_copy(dest, src->right());
    return dest;
  }

  Node *root_insert(Node *dest, Node *newNode) {
    K key = newNode->key();
    T value = newNode->value();
    if (!dest) {  // not happening
      dest = new Node(key, value);
      size_++;
      return dest;
    }
    Node *node = dest;
    Node *parent = nullptr;
    while (node) {
      parent = node;
      if (key < node->key()) {
        node = node->left();
      } else if (key > node->key()) {
        node = node->right();
      } else {
        return dest;  // preserve as is
      }
    }
    Node *temp = new Node(key, value);
    if (key < parent->key()) {
      parent->set_left(temp);
    } else {
      parent->set_right(temp);
    }
    size_++;
    return dest;
  }

 protected:
  class Node {
   public:
    enum class color { red, black };
    Node() {
      value_ptr_ = nullptr;
      parent_ = nullptr;
      left_ = nullptr;
      right_ = nullptr;
      color_ = color::black;
    }
    Node(const K &key, const T &value, Node *parent, Node *left, Node *right,
         color color)
        : key_(key),
          value_ptr_(std::make_shared<T>(value)),
          parent_(parent),
          left_(left),
          right_(right),
          color_(color) {}
    Node(const K &key, const T &value)
        : Node(key, value, nullptr, nullptr, nullptr, color::black) {}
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

    K key() const { return key_; }
    T &value() const { return *value_ptr_; }
    Node *parent() const { return parent_; }
    Node *left() const { return left_; }
    Node *right() const { return right_; }

    void set_key(const K &key) { this->key_ = key; }
    void set_value(const T &value) { value_ptr_ = std::make_shared<T>(value); }
    void set_parent(Node *parent) { parent_ = parent; }
    void set_left(Node *left) { left_ = left; }
    void set_right(Node *right) { right_ = right; }

    enum color color() const { return color_; }
    void set_color(enum color color) { color_ = color; }

   private:
    K key_;
    std::shared_ptr<T> value_ptr_;
    Node *parent_;
    Node *left_;
    Node *right_;
    enum color color_;
  };
};

}  // namespace s21

#endif