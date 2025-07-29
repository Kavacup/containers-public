#pragma once
#ifndef S21_MAP_H_
#define S21_MAP_H_

#include <initializer_list>

#include "../rbtree/rbtree.h"
#include "../vector/s21_vector.h"

namespace s21 {

template <typename Key, typename T>
class map {
 private:
  RBtree<Key, T> tree_;

 public:
  class MapIterator;
  class MapConstIterator;

  using key_type = Key;
  using mapped_type = T;
  using value_type = std::pair<const Key, T>;
  using size_type = size_t;
  using reference = value_type&;
  using const_reference = const value_type&;

  using iterator = MapIterator;
  using const_iterator = MapConstIterator;

  /**
   * Create empty map
   */
  map();
  /**
   * Create map from initializer list
   *
   * @param items initializer list
   */
  map(std::initializer_list<value_type> const& items);
  map(const map& m);
  map(map&& m);
  ~map();

  map& operator=(const map& m);
  map& operator=(map&& m);

  /**
   * Access specified element with bounds checking
   *
   * @param key key of element
   *
   * @returns A reference to the mapped value of the requested element
   *
   * @throws std::out_of_range if the container does not have an element with
   * the specified key
   */
  mapped_type& at(const Key& key);
  /**
   * Access specified element with bounds checking
   *
   * @param key key of element
   *
   * @returns A reference to the mapped value of the requested element
   *
   * @throws std::out_of_range if the container does not have an element with
   * the specified key
   */
  const mapped_type& at(const Key& key) const;
  /**
   * Access or insert specified element
   *
   * @param key key of element
   *
   * @returns A reference to the mapped value of the new element if no element
   * with key key existed. Otherwise, a reference to the mapped value of the
   * existing element whose key is equivalent to key
   */
  mapped_type& operator[](const Key& key);

  /**
   * @brief Returns an iterator to the first element of *this.
   * If *this is empty, the returned iterator will be equal to end()
   *
   * @returns Iterator to the first element
   */
  iterator begin() noexcept;
  /**
   * @brief Returns an iterator to the first element of *this.
   * If *this is empty, the returned iterator will be equal to end()
   *
   * @returns Iterator to the first element
   */
  const_iterator begin() const noexcept;
  /**
   * @brief Returns an iterator past the last element of *this.
   * This returned iterator only acts as a sentinel
   *
   * @returns Iterator past the last element
   */
  const_iterator cbegin() const noexcept;
  /**
   * @brief Returns an iterator past the last element of *this.
   * This returned iterator only acts as a sentinel
   *
   * @returns Iterator past the last element
   */
  iterator end() noexcept;
  /**
   * @brief Returns an iterator past the last element of *this.
   * This returned iterator only acts as a sentinel
   *
   * @returns Iterator past the last element
   */
  const_iterator end() const noexcept;
  /**
   * @brief Returns an iterator past the last element of *this.
   * This returned iterator only acts as a sentinel
   *
   * @returns Iterator past the last element
   */
  const_iterator cend() const noexcept;

  /**
   * Checks if the container has no elements
   *
   * @returns true if the container is empty, false otherwise.
   */
  bool empty() const noexcept;
  /**
   * Returns the number of elements in the container
   *
   * @returns Returns the number of hops from first to last
   */
  size_type size() const noexcept;
  /**
   * @brief Returns the maximum number of elements the container is able to hold
   * due to system or library implementation limitations.
   *
   * @returns Maximum number of elements
   */
  size_type max_size() const noexcept;

  /**
   * @brief Erases all elements from the container. After this call, size()
   * returns zero. Invalidates any references, pointers, and iterators referring
   * to contained elements. Any past-the-end iterator remains valid.
   */
  void clear() noexcept;
  /**
   * Inserts value
   *
   * @param value element value to insert
   *
   * @returns A pair consisting of an iterator to the inserted element (or to
   * the element that prevented the insertion) and a bool value set to true if
   * and only if the insertion took place
   */
  std::pair<iterator, bool> insert(const value_type& value);
  /**
   * Inserts key-obj pair element
   *
   * @param key key of element
   * @param obj value of element
   *
   * @returns A pair consisting of an iterator to the inserted element (or to
   * the element that prevented the insertion) and a bool value set to true if
   * and only if the insertion took place
   */
  std::pair<iterator, bool> insert(const Key& key, const T& obj);
  /**
   * @brief If a key equivalent to k already exists in the container, assigns
   * obj to the mapped_type corresponding to the key k.
   * If the key does not exist, inserts the new value as if by insert,
   * constructing it from value_type(k, obj)
   *
   * @param key the key used both to look up and to insert if not found
   * @param obj the value to insert or assign
   *
   * @returns The bool component is true if the insertion took place and false
   * if the assignment took place. The iterator component is pointing at the
   * element that was inserted or updated
   */
  std::pair<iterator, bool> insert_or_assign(const Key& key, const T& obj);
  /**
   * Inserts new elements into the container
   *
   * @param args elements of value_type to insert
   *
   * @returns A vector of pairs, where the first element is an iterator to the
   * inserted element (or to the element that prevented the insertion) and the
   * second element is a bool value set to true if and only if the insertion
   * took place
   */
  template <typename... Args>
  s21::vector<std::pair<iterator, bool>> insert_many(Args&&... args);
  /**
   * Removes the element at pos
   *
   * @param pos iterator to the element to remove
   */
  void erase(iterator pos);
  /**
   * Removes the element at pos
   *
   * @param pos iterator to the element to remove
   */
  void erase(const_iterator pos);
  /**
   * @brief Exchanges the contents of the container with those of other. Does
   * not invoke any move, copy, or swap operations on individual elements.
   *
   * @param other container to exchange the contents with
   */
  void swap(map& other);
  /**
   * @brief Attempts to extract (“splice”) each element in source and insert it
   * into *this using the comparison object of *this. If there is an element in
   * *this with key equivalent to the key of an element from source, then that
   * element is not extracted from source.
   *
   * @param other compatible container to transfer the nodes from
   */
  void merge(map& other);
  /**
   * Checks if there is an element with key equivalent to key in the container
   *
   * @param key key value of the element to search for
   *
   * @returns true if there is such an element, otherwise false.
   */
  bool contains(const Key& key) const;

  /**
   * Finds an element with key equivalent to key
   *
   * @param key value of the element to search for
   *
   * @returns An iterator to the requested element. If no such element is found,
   * past-the-end (see end()) iterator is returned
   */
  iterator find(const Key& key);
  /**
   * Finds an element with key equivalent to key
   *
   * @param key value of the element to search for
   *
   * @returns An iterator to the requested element. If no such element is found,
   * past-the-end (see end()) iterator is returned
   */
  const_iterator find(const Key& key) const;

 public:
  class MapIterator {
   public:
    MapIterator();
    MapIterator(const map<Key, T>& map, bool isSet);
    MapIterator(const map<Key, T>::MapIterator& it);

    bool operator==(const MapIterator& it) const;
    bool operator!=(const MapIterator& it) const;
    MapIterator& operator=(const MapIterator& it);

    MapIterator& operator++();
    MapIterator operator++(int);
    MapIterator& operator--();
    MapIterator operator--(int);

    value_type operator*() const;

   private:
    RBtree<Key, T>::Iterator it_;
    bool isSet_;
  };
  friend class MapIterator;

  class MapConstIterator {
   public:
    MapConstIterator();
    MapConstIterator(const map<Key, T>& map, bool isSet);
    MapConstIterator(const map<Key, T>::MapConstIterator& it);

    bool operator==(const MapConstIterator& it) const;
    bool operator!=(const MapConstIterator& it) const;
    MapConstIterator& operator=(const MapConstIterator& it);

    MapConstIterator& operator++();
    MapConstIterator operator++(int);
    MapConstIterator& operator--();
    MapConstIterator operator--(int);

    const value_type operator*() const;

   private:
    RBtree<Key, T>::Iterator it_;
    bool isSet_;
  };
  friend class MapConstIterator;
};

}  // namespace s21

#include "s21_map.tpp"

#endif