#ifndef TABLE_HPP
#define TABLE_HPP

#include "vector.hpp"
#include <iostream>
#include <memory>

/**
 * @class Elem
 * @brief Represents an element in the table with a key-value pair.
 * @tparam K Type of the key.
 * @tparam PtrD Type of the shared pointer to the data.
 */
template <class K, class PtrD> class Elem {
public:
  K key_;             ///< Key of the element.
  PtrD data_;         ///< Shared pointer to the data of the element.
  bool busy_ = false; ///< Indicates if the element is in use.

  /**
   * @brief Default constructor.
   */
  Elem() {};

  /**
   * @brief Constructs an element with key and data.
   * @param key Key of the element.
   * @param data Shared pointer to the data of the element.
   */
  Elem(const K &key, const PtrD &data) : key_(key), data_(data), busy_(false) {}

  /**
   * @brief Constructs an element with key, data, and usage flag.
   * @param key Key of the element.
   * @param data Shared pointer to the data of the element.
   * @param flag Usage flag.
   */
  Elem(const K &key, const PtrD &data, const bool flag)
      : key_(key), data_(data), busy_(flag) {}

  /**
   * @brief Assignment operator.
   * @param other Another Elem object.
   * @return Reference to the current object.
   */
  Elem &operator=(const Elem &other) {
    if (this == &other) {
      return *this;
    }

    key_ = other.key_;
    busy_ = other.busy_;
    data_ = other.data_;
    return *this;
  }
};

/**
 * @class TableIterator
 * @brief Provides bidirectional iteration over elements in a table.
 * @tparam K Type of the key.
 * @tparam D Type of the data.
 */
template <class K, class D> struct TableIterator {
  using iterator_category = std::bidirectional_iterator_tag;
  using difference_type = std::ptrdiff_t;
  using value_type = Elem<K, std::shared_ptr<D>>;
  using pointer = value_type *;
  using reference = value_type &;

  /**
   * @brief Default constructor.
   */
  TableIterator() : start_ptr_(nullptr), end_ptr_(nullptr), ptr_(nullptr) {}

  /**
   * @brief Constructor with range and position.
   * @param start Start of the table.
   * @param end End of the table.
   * @param current Current position.
   */
  TableIterator(pointer start, pointer end, pointer current)
      : start_ptr_(start), end_ptr_(end), ptr_(current) {
    if (ptr_ != end_ptr_) {
      advance_to_next();
    }
  }

  /**
   * @brief Dereference operator.
   * @return Reference to the current element.
   */
  reference operator*() const noexcept { return *ptr_; }

  /**
   * @brief Arrow operator.
   * @return Pointer to the current element.
   */
  pointer operator->() const { return ptr_; }

  /**
   * @brief Pre-increment operator.
   * @return Reference to the current iterator.
   */
  TableIterator &operator++() {
    ++ptr_;
    advance_to_next();
    return *this;
  }

  /**
   * @brief Post-increment operator.
   * @return Copy of the iterator before increment.
   */
  TableIterator operator++(int) {
    TableIterator temp = *this;
    ++(*this);
    return temp;
  }

  /**
   * @brief Pre-decrement operator.
   * @return Reference to the current iterator.
   */
  TableIterator &operator--() {
    --ptr_;
    retreat_to_prev();
    return *this;
  }

  /**
   * @brief Post-decrement operator.
   * @return Copy of the iterator before decrement.
   */
  TableIterator operator--(int) {
    auto temp = *this;
    --(*this);
    return temp;
  }

  /**
   * @brief Equality operator.
   * @param other Another iterator.
   * @return True if equal, false otherwise.
   */
  bool operator==(const TableIterator &other) const {
    return ptr_ == other.ptr_;
  }

  /**
   * @brief Inequality operator.
   * @param other Another iterator.
   * @return True if not equal, false otherwise.
   */
  bool operator!=(const TableIterator &other) const {
    return !(*this == other);
  }

private:
  pointer ptr_;       ///< Current position.
  pointer end_ptr_;   ///< End of the table.
  pointer start_ptr_; ///< Start of the table.

  void advance_to_next() {
    while (ptr_ != end_ptr_ && ptr_->busy_ == 0) {
      ++ptr_;
    }
  }

  void retreat_to_prev() {
    while (ptr_ != start_ptr_ && ptr_->busy_ == 0) {
      --ptr_;
    }

    if (ptr_ == start_ptr_ && ptr_->busy_ == 0) {
      ptr_ = end_ptr_;
    }
  }
};

/**
 * @class Table
 * @brief Represents a table containing elements with keys and data.
 * @tparam K Type of the key.
 * @tparam D Type of the data.
 */
template <class K, class D> class Table {
private:
  void collect_garbage();
  size_t find_index(const K &key) const;
  size_t max_size_ = 0;
  size_t current_size_ = 0;
  vector::Vector<Elem<K, std::shared_ptr<D>>> table_elems_;

public:
  /**
   * @brief Default constructor.
   */
  Table() {};

  /**
   * @brief Constructor from a vector of elements.
   * @param elems Vector of elements to initialize the table.
   */
  Table(vector::Vector<Elem<K, std::shared_ptr<D>>> &&elems) noexcept {
    table_elems_ = std::move(elems);
    current_size_ = table_elems_.size();
    max_size_ = table_elems_.capacity();
    for (auto &elem : table_elems_) {
      elem.busy_ = 1;
    }
  }

  /**
   * @brief Assignment operator for a vector of elements.
   * @param elems Vector of elements to assign.
   * @return Reference to the current object.
   */
  Table &operator=(vector::Vector<Elem<K, std::shared_ptr<D>>> &&elems) {
    table_elems_ = std::move(elems);
    current_size_ = table_elems_.size();
    max_size_ = table_elems_.capacity();
    for (auto &elem : table_elems_) {
      elem.busy_ = 1;
    }
    return *this;
  }

  /**
   * @brief Finds an element by its key.
   * @param key Key of the element.
   * @return Reference to the found element.
   * @throw std::invalid_argument if key not found.
   */
  const Elem<K, std::shared_ptr<D>> &find(const K &key) const;

  /**
   * @brief Adds a new element to the table.
   * @param key Key of the element.
   * @param data Shared pointer to the data of the element.
   * @throw std::invalid_argument if key already exists in table.
   */
  void add(const K &key, const std::shared_ptr<D> &data);

  /**
   * @brief Removes an element by its key.
   * @param key Key of the element to remove.
   * @throw std::invalid_argument if key not found.
   */
  void remove(const K &key);

  /**
   * @brief Clears all elements from the table.
   */
  void clear() {
    for (size_t i = 0; i < current_size_; ++i) {
      table_elems_[i].busy_ = 0;
    }

    current_size_ = 0;
  }

  template <class A, class B>
  friend std::ostream &operator<<(std::ostream &os,
                                  const Table<A, B> &table) noexcept;

  /**
   * @brief Gets the current size of the table.
   * @return Number of elements in the table.
   */
  const size_t current_size() const { return current_size_; }

  /**
   * @brief Outputs the table content to a stream.
   * @param os Output stream.
   */
  void output(std::ostream &os) const noexcept;

  TableIterator<K, D> begin() const {
    return TableIterator(table_elems_.elems_,
                         table_elems_.elems_ + table_elems_.size(),
                         table_elems_.elems_);
  }

  TableIterator<K, D> end() const {
    return TableIterator(table_elems_.elems_,
                         table_elems_.elems_ + table_elems_.size(),
                         table_elems_.elems_ + table_elems_.size());
  }

  std::reverse_iterator<TableIterator<K, D>> rbegin() const {
    return std::reverse_iterator<TableIterator<K, D>>(end());
  }

  std::reverse_iterator<TableIterator<K, D>> rend() const {
    return std::reverse_iterator<TableIterator<K, D>>(begin());
  }
};

///////////////////////////////////////////////////////////////////////////////
/// IMPLEMENTATION

template <class K, class D>
const Elem<K, std::shared_ptr<D>> &Table<K, D>::find(const K &key) const {
  if (!current_size_) {
    throw(std::invalid_argument("TABLE IS EMPTY"));
  }

  for (auto &elem : *this) {
    if (elem.key_ == key) {
      return elem;
    }
  }

  throw(std::invalid_argument("NO ELEMS FOUND"));
}

template <class K, class D> size_t Table<K, D>::find_index(const K &key) const {
  if (!current_size_) {
    throw(std::invalid_argument("TABLE IS EMPTY"));
  }

  size_t index = 0;

  for (auto &elem : table_elems_) {
    if (!elem.busy_) {
      index++;
      continue;
    }

    if (elem.key_ == key) {
      return index;
    }

    index++;
  }

  throw(std::invalid_argument("NO ELEMS FOUND"));
}

template <class K, class D>
void Table<K, D>::add(const K &key, const std::shared_ptr<D> &data) {

  bool elem_was_found = 1;

  try {
    find_index(key);
  } catch (std::invalid_argument &ia) {
    elem_was_found = 0;
  }

  if (elem_was_found) {
    throw std::invalid_argument("DUPLICATE KEY");
  }

  if (current_size_ == max_size_) {
    collect_garbage();
  }

  if (current_size_ == max_size_) {
    Elem<K, std::shared_ptr<D>> elem_to_add(key, data, 1);
    table_elems_.append(elem_to_add);
    ++max_size_;
  } else {
    table_elems_[current_size_].busy_ = 1;
    table_elems_[current_size_].key_ = key;
    table_elems_[current_size_].data_ = data;
  }

  ++current_size_;
}

template <class K, class D> void Table<K, D>::remove(const K &key) {
  size_t elem_index = find_index(key);

  table_elems_[elem_index].busy_ = 0;

  if (elem_index == current_size_ - 1) {
    --current_size_;
  }
}

template <class K, class D> void Table<K, D>::collect_garbage() {
  if (!current_size_) {
    return;
  }

  size_t i = 0;
  size_t j = max_size_ - 1;

  while (true) {
    while (table_elems_[i].busy_) {
      ++i;

      if (i == max_size_) {
        break;
      }
    }

    while (!table_elems_[j].busy_) {
      --j;

      if (j == 0) {
        break;
      }
    }

    if (i >= j) {
      break;
    }

    table_elems_[i].key_ = table_elems_[j].key_;
    table_elems_[i].data_ = table_elems_[j].data_;
    table_elems_[i].busy_ = 1;
    table_elems_[j].busy_ = 0;
  }

  if (j) {
    current_size_ = j + 1; // TODO:
  }
}

template <class K, class D>
std::ostream &operator<<(std::ostream &os, const Table<K, D> &table) noexcept {
  table.output(os);
  return os;
}

template <class K, class D>
void Table<K, D>::output(std::ostream &os) const noexcept {

  std::string sep = " ";

  for (auto &elem : *this) {
    os << elem.key_ << sep << *elem.data_ << std::endl;
  }
}

#endif
