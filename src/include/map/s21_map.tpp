#pragma once
#ifndef S21_MAP_TPP_
#define S21_MAP_TPP_

#include <exception>
#include <limits>
#include <memory>

#include "s21_map.h"

namespace s21 {

template <typename Key, typename T>
map<Key, T>::map() {}

template <typename Key, typename T>
map<Key, T>::map(std::initializer_list<value_type> const& items) {
  for (auto it = items.begin(); it != items.end(); ++it) {
    tree_.add(it->first, it->second);
  }
}

template <typename Key, typename T>
map<Key, T>::map(const map& m) {
  for (auto it = m.begin(); it != m.end(); ++it) {
    tree_.add((*it).first, (*it).second);
  }
}

template <typename Key, typename T>
map<Key, T>::map(map&& m) {
  tree_ = std::move(m.tree_);
}

template <typename Key, typename T>
map<Key, T>::~map() {}

template <typename Key, typename T>
map<Key, T>& map<Key, T>::operator=(const map& m) {
  tree_ = m.tree_;
  return *this;
}

template <typename Key, typename T>
map<Key, T>& map<Key, T>::operator=(map&& m) {
  tree_ = std::move(m.tree_);
  return *this;
}

template <typename Key, typename T>
typename map<Key, T>::mapped_type& map<Key, T>::at(const Key& key) {
  return tree_.get(key);
}

template <typename Key, typename T>
const typename map<Key, T>::mapped_type& map<Key, T>::at(const Key& key) const {
  // use const_cast?
  return tree_.get(key);
}

template <typename Key, typename T>
typename map<Key, T>::mapped_type& map<Key, T>::operator[](const Key& key) {
  if (!tree_.contains(key)) tree_.add(key, mapped_type{});
  return tree_.get(key);
}

template <typename Key, typename T>
typename map<Key, T>::iterator map<Key, T>::begin() noexcept {
  return iterator(*this, true);
}

template <typename Key, typename T>
typename map<Key, T>::const_iterator map<Key, T>::begin() const noexcept {
  return const_iterator(*this, true);
}

template <typename Key, typename T>
typename map<Key, T>::const_iterator map<Key, T>::cbegin() const noexcept {
  return const_iterator(*this, true);
}

template <typename Key, typename T>
typename map<Key, T>::iterator map<Key, T>::end() noexcept {
  return iterator(*this, false);
}

template <typename Key, typename T>
typename map<Key, T>::const_iterator map<Key, T>::end() const noexcept {
  return const_iterator(*this, false);
}

template <typename Key, typename T>
typename map<Key, T>::const_iterator map<Key, T>::cend() const noexcept {
  return const_iterator(*this, false);
}

template <typename Key, typename T>
bool map<Key, T>::empty() const noexcept {
  return tree_.empty();
}

template <typename Key, typename T>
typename map<Key, T>::size_type map<Key, T>::size() const noexcept {
  return tree_.size();
}

template <typename Key, typename T>
typename map<Key, T>::size_type map<Key, T>::max_size() const noexcept {
  return tree_.max_size();
}

template <typename Key, typename T>
void map<Key, T>::clear() noexcept {
  tree_.clear();
}

template <typename Key, typename T>
std::pair<typename map<Key, T>::iterator, bool> map<Key, T>::insert(
    const value_type& value) {
  bool result = tree_.add(value.first, value.second);
  iterator it = find(value.first);
  return std::make_pair(it, result);
}

template <typename Key, typename T>
std::pair<typename map<Key, T>::iterator, bool> map<Key, T>::insert(
    const Key& key, const T& obj) {
  bool result = tree_.add(key, obj);
  iterator it = find(key);
  return std::make_pair(it, result);
}

template <typename Key, typename T>
std::pair<typename map<Key, T>::iterator, bool> map<Key, T>::insert_or_assign(
    const Key& key, const T& obj) {
  bool result = !tree_.contains(key);
  if (result) {
    tree_.add(key, obj);
  } else {
    tree_.get(key) = obj;
  }
  iterator it = find(key);
  return std::make_pair(it, result);
}

template <typename Key, typename T>
void map<Key, T>::erase(iterator pos) {
  tree_.remove((*pos).first);
}

template <typename Key, typename T>
void map<Key, T>::erase(const_iterator pos) {
  tree_.remove((*pos).first);
}

template <typename Key, typename T>
void map<Key, T>::swap(map& other) {
  std::swap(tree_, other.tree_);
}

template <typename Key, typename T>
void map<Key, T>::merge(map& other) {
  for (auto it = other.begin(); it != other.end(); ++it) {
    bool inserted = tree_.add((*it).first, (*it).second);
    if (inserted) other.erase(it);
  }
}

template <typename Key, typename T>
bool map<Key, T>::contains(const Key& key) const {
  return tree_.contains(key);
}

template <typename Key, typename T>
typename map<Key, T>::iterator map<Key, T>::find(const Key& key) {
  auto it = begin();
  while (it != end() && (*it).first != key) ++it;
  return it;
}

template <typename Key, typename T>
typename map<Key, T>::const_iterator map<Key, T>::find(const Key& key) const {
  auto it = begin();
  while (it != end() && (*it).first != key) ++it;
  return it;
}

template <typename Key, typename T>
map<Key, T>::MapIterator::MapIterator() = default;

template <typename Key, typename T>
map<Key, T>::MapIterator::MapIterator(const map<Key, T>& map, bool isSet) {
  isSet_ = isSet;
  if (isSet) {
    try {
      it_ = map.tree_.begin();
    } catch (std::exception& e) {
      it_ = map.tree_.end();
    }
    if (it_ == map.tree_.end()) isSet_ = false;
  } else {
    it_ = map.tree_.end();
  }
}

template <typename Key, typename T>
map<Key, T>::MapIterator::MapIterator(const map<Key, T>::MapIterator& it) {
  it_ = it.it_;
  isSet_ = it.isSet_;
}

template <typename Key, typename T>
bool map<Key, T>::MapIterator::operator==(const MapIterator& it) const {
  bool isEqual = true;
  if (isSet_ != it.isSet_)
    isEqual = false;
  else if (it_ != it.it_)
    isEqual = false;
  return isEqual;
}

template <typename Key, typename T>
bool map<Key, T>::MapIterator::operator!=(const MapIterator& it) const {
  return !(*this == it);
}

template <typename Key, typename T>
typename map<Key, T>::MapIterator& map<Key, T>::MapIterator::operator=(
    const MapIterator& it) {
  if (this != &it) {
    it_ = it.it_;
    isSet_ = it.isSet_;
  }
  return *this;
}

template <typename Key, typename T>
typename map<Key, T>::MapIterator& map<Key, T>::MapIterator::operator++() {
  if (isSet_) {
    try {
      ++it_;
      *it_;
    } catch (std::exception& e) {
      isSet_ = false;
    }
  }
  return *this;
}

template <typename Key, typename T>
typename map<Key, T>::MapIterator map<Key, T>::MapIterator::operator++(int) {
  auto it = *this;
  if (isSet_) {
    try {
      ++it_;
      *it_;
    } catch (std::exception& e) {
      isSet_ = false;
    }
  }
  return it;
}

template <typename Key, typename T>
typename map<Key, T>::MapIterator& map<Key, T>::MapIterator::operator--() {
  if (isSet_) {
    try {
      --it_;
      *it_;
    } catch (std::exception& e) {
      isSet_ = false;
    }
  }
  return *this;
}

template <typename Key, typename T>
typename map<Key, T>::MapIterator map<Key, T>::MapIterator::operator--(int) {
  auto it = *this;
  if (isSet_) {
    try {
      --it_;
      *it_;
    } catch (std::exception& e) {
      isSet_ = false;
    }
  }
  return it;
}

template <typename Key, typename T>
typename map<Key, T>::value_type map<Key, T>::MapIterator::operator*() const {
  if (!isSet_) throw std::out_of_range("Out of range");
  auto key = it_.key();
  auto value = *it_;
  return std::make_pair(key, value);
}

template <typename Key, typename T>
map<Key, T>::MapConstIterator::MapConstIterator() = default;

template <typename Key, typename T>
map<Key, T>::MapConstIterator::MapConstIterator(const map<Key, T>& map,
                                                bool isSet) {
  isSet_ = isSet;
  if (isSet) {
    try {
      it_ = map.tree_.begin();
    } catch (std::exception& e) {
      it_ = map.tree_.end();
    }
    if (it_ == map.tree_.end()) isSet_ = false;
  } else {
    it_ = map.tree_.end();
  }
}

template <typename Key, typename T>
map<Key, T>::MapConstIterator::MapConstIterator(const MapConstIterator& it) {
  it_ = it.it_;
  isSet_ = it.isSet_;
}

template <typename Key, typename T>
bool map<Key, T>::MapConstIterator::operator==(
    const MapConstIterator& it) const {
  bool isEqual = true;
  if (isSet_ != it.isSet_)
    isEqual = false;
  else if (it_ != it.it_)
    isEqual = false;
  return isEqual;
}

template <typename Key, typename T>
bool map<Key, T>::MapConstIterator::operator!=(
    const MapConstIterator& it) const {
  return !(*this == it);
}

template <typename Key, typename T>
map<Key, T>::MapConstIterator& map<Key, T>::MapConstIterator::operator=(
    const MapConstIterator& it) {
  if (this != &it) {
    it_ = it.it_;
    isSet_ = it.isSet_;
  }
  return *this;
}

template <typename Key, typename T>
map<Key, T>::MapConstIterator& map<Key, T>::MapConstIterator::operator++() {
  if (isSet_) {
    try {
      ++it_;
      *it_;
    } catch (std::exception& e) {
      isSet_ = false;
    }
  }
  return *this;
}

template <typename Key, typename T>
map<Key, T>::MapConstIterator map<Key, T>::MapConstIterator::operator++(int) {
  auto it = *this;
  if (isSet_) {
    try {
      ++it_;
      *it_;
    } catch (std::exception& e) {
      isSet_ = false;
    }
  }
  return it;
}

template <typename Key, typename T>
map<Key, T>::MapConstIterator& map<Key, T>::MapConstIterator::operator--() {
  if (isSet_) {
    try {
      --it_;
      *it_;
    } catch (std::exception& e) {
      isSet_ = false;
    }
  }
  return *this;
}

template <typename Key, typename T>
map<Key, T>::MapConstIterator map<Key, T>::MapConstIterator::operator--(int) {
  auto it = *this;
  if (isSet_) {
    try {
      --it_;
      *it_;
    } catch (std::exception& e) {
      isSet_ = false;
    }
  }
  return it;
}

template <typename Key, typename T>
const typename map<Key, T>::value_type
map<Key, T>::MapConstIterator::operator*() const {
  if (!isSet_) throw std::out_of_range("Out of range");
  auto key = it_.key();
  auto value = *it_;
  return std::make_pair(key, value);  // const_cast?
}

template <typename Key, typename T>
template <typename... Args>
s21::vector<std::pair<typename map<Key, T>::iterator, bool>>
map<Key, T>::insert_many(Args&&... args) {
  s21::vector<std::pair<iterator, bool>> result;
  for (auto& arg : {args...}) {
    bool added = tree_.add(arg.first, arg.second);
    iterator it = find(arg.first);
    result.push_back(std::make_pair(it, added));
  }
  return result;
}

}  // namespace s21

#endif