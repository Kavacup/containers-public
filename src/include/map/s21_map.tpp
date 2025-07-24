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
    tree_.Add(it->first, it->second);
  }
}

template <typename Key, typename T>
map<Key, T>::map(const map& m) {
  for (auto it = m.begin(); it != m.end(); ++it) {
    tree_.Add(it->first, it->second);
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
  return tree_.Get(key);
}

template <typename Key, typename T>
const typename map<Key, T>::mapped_type& map<Key, T>::at(const Key& key) const {
  // use const_cast?
  return tree_.Get(key);
}

template <typename Key, typename T>
typename map<Key, T>::mapped_type& map<Key, T>::operator[](const Key& key) {
  if (!tree_.Contains(key)) tree_.Add(key, mapped_type{});
  return tree_.Get(key);
}

template <typename Key, typename T>
typename map<Key, T>::iterator map<Key, T>::begin() noexcept {
  return iterator(this, true);
}

template <typename Key, typename T>
typename map<Key, T>::const_iterator map<Key, T>::begin() const noexcept {
  return const_iterator(this, true);
}

template <typename Key, typename T>
typename map<Key, T>::iterator map<Key, T>::end() noexcept {
  return iterator(this, false);
}

template <typename Key, typename T>
typename map<Key, T>::const_iterator map<Key, T>::end() const noexcept {
  return const_iterator(this, false);
}

template <typename Key, typename T>
bool map<Key, T>::empty() const noexcept {
  return tree_.Empty();
}

template <typename Key, typename T>
typename map<Key, T>::size_type map<Key, T>::size() const noexcept {
  return tree_.Size();
}

template <typename Key, typename T>
typename map<Key, T>::size_type map<Key, T>::max_size() const noexcept {
  return std::numeric_limits<size_type>::max() / sizeof(T) / 2;
}

template <typename Key, typename T>
void map<Key, T>::clear() noexcept {
  tree_.Clear();
}

template <typename Key, typename T>
std::pair<typename map<Key, T>::iterator, bool> map<Key, T>::insert(
    const value_type& value) {
  bool result = tree_.Add(value.first, value.second);
  iterator it = tree_.Find(value.first);
  return std::make_pair(it, result);
}

template <typename Key, typename T>
std::pair<typename map<Key, T>::iterator, bool> map<Key, T>::insert(
    const Key& key, const T& obj) {
  bool result = tree_.Add(key, obj);
  iterator it = tree_.Find(key);
  return std::make_pair(it, result);
}

template <typename Key, typename T>
std::pair<typename map<Key, T>::iterator, bool> map<Key, T>::insert_or_assign(
    const Key& key, const T& obj) {
  bool result = !tree_.Contains(key);
  if (result) {
    tree_.Add(key, obj);
  } else {
    tree_.Get(key) = obj;
  }
  iterator it = find(key);
  return std::make_pair(it, result);
}

template <typename Key, typename T>
void map<Key, T>::erase(iterator pos) {
  tree_.Remove(pos->first);
}

template <typename Key, typename T>
void map<Key, T>::erase(const_iterator pos) {
  tree_.Remove(pos->first);
}

template <typename Key, typename T>
void map<Key, T>::swap(map& other) {
  std::swap(tree_, other.tree_);
}

template <typename Key, typename T>
void map<Key, T>::merge(map& other) {
  for (auto it = other.begin(); it != other.end(); ++it) {
    bool inserted = tree_.Add(it->first, it->second);
    if (inserted) other.erase(it);
  }
}

template <typename Key, typename T>
bool map<Key, T>::contains(const Key& key) const {
  return tree_.Contains(key);
}

template <typename Key, typename T>
typename map<Key, T>::iterator map<Key, T>::find(const Key& key) {
  auto it = begin();
  while (it != end() && it.Key() != key) ++it;
  return it;
}

template <typename Key, typename T>
typename map<Key, T>::const_iterator map<Key, T>::find(const Key& key) const {
  auto it = begin();
  while (it != end() && it.Key() != key) ++it;
  return it;
}

template <typename Key, typename T>
map<Key, T>::MapIterator::MapIterator(const map<Key, T>* map, bool isSet) {
  map_rawptr_ = map;
  map_ptr_ = std::make_shared<s21::map<Key, T>>(*map);
  isSet_ = isSet;
  if (isSet_) key_ = map_ptr_->tree_.GetLeastKey();
}

template <typename Key, typename T>
map<Key, T>::MapIterator::MapIterator(const map<Key, T>::MapIterator& it) {
  map_rawptr_ = it.map_rawptr_;
  map_ptr_ = it.map_ptr_;
  isSet_ = it.isSet_;
  key_ = it.key_;
}

template <typename Key, typename T>
bool map<Key, T>::MapIterator::operator==(const MapIterator& it) const {
  bool isEqual = true;
  if (map_rawptr_ != it.map_rawptr_)
    isEqual = false;
  else if (isSet_ != it.isSet_)
    isEqual = false;
  else if (isSet_ && key_ != it.key_)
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
    map_rawptr_ = it.map_rawptr_;
    map_ptr_ = std::make_shared<s21::map<Key, T>>(*(it.map_ptr_));
    isSet_ = it.isSet_;
    key_ = it.key_;
  }
  return *this;
}

template <typename Key, typename T>
typename map<Key, T>::MapIterator& map<Key, T>::MapIterator::operator++() {
  if (isSet_) {
    try {
      key_ = map_rawptr_->tree_.GetNextKey(key_);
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
      key_ = map_rawptr_->tree_.GetNextKey(key_);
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
      key_ = map_rawptr_->tree_.GetPrevKey(key_);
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
      key_ = map_rawptr_->tree_.GetPrevKey(key_);
    } catch (std::exception& e) {
      isSet_ = false;
    }
  }
  return it;
}

template <typename Key, typename T>
typename map<Key, T>::value_type& map<Key, T>::MapIterator::operator*() const {
  if (!isSet_) throw std::out_of_range("Out of range");
  auto value = map_ptr_->tree_.Get(key_);
  return std::make_pair(key_, value);
}

template <typename Key, typename T>
map<Key, T>::MapConstIterator::MapConstIterator(const map<Key, T>* map,
                                                bool isSet) {
  map_rawptr_ = map;
  map_ptr_ = std::make_shared<s21::map<Key, T>>(*map);
  isSet_ = isSet;
  if (isSet_) key_ = map_ptr_->tree_.GetLeastKey();
}

template <typename Key, typename T>
map<Key, T>::MapConstIterator::MapConstIterator(const MapConstIterator& it) {
  map_rawptr_ = it.map_rawptr_;
  map_ptr_ = it.map_ptr_;
  isSet_ = it.isSet_;
  key_ = it.key_;
}

template <typename Key, typename T>
bool map<Key, T>::MapConstIterator::operator==(
    const MapConstIterator& it) const {
  bool isEqual = true;
  if (map_rawptr_ != it.map_rawptr_)
    isEqual = false;
  else if (isSet_ != it.isSet_)
    isEqual = false;
  else if (isSet_ && key_ != it.key_)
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
    map_rawptr_ = it.map_rawptr_;
    map_ptr_ = std::make_shared<map<Key, T>>(*(it.map_ptr_));
    isSet_ = it.isSet_;
    key_ = it.key_;
  }
  return *this;
}

template <typename Key, typename T>
map<Key, T>::MapConstIterator& map<Key, T>::MapConstIterator::operator++() {
  if (isSet_) {
    try {
      key_ = map_rawptr_->tree_.GetNextKey(key_);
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
      key_ = map_rawptr_->tree_.GetNextKey(key_);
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
      key_ = map_rawptr_->tree_.GetPrevKey(key_);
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
      key_ = map_rawptr_->tree_.GetPrevKey(key_);
    } catch (std::exception& e) {
      isSet_ = false;
    }
  }
  return it;
}

template <typename Key, typename T>
const typename map<Key, T>::value_type&
map<Key, T>::MapConstIterator::operator*() const {
  if (!isSet_) throw std::out_of_range("Out of range");
  auto value = map_ptr_->tree_.Get(key_);
  return std::make_pair(key_, value);  // const_casr
}

}  // namespace s21

#endif