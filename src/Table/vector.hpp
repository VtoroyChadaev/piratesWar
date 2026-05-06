#ifndef VECTOR_HPP
#define VECTOR_HPP
#include <iterator>
#include <stdexcept>
#include <vector>

namespace vector {

/**
 * \brief A custom vector class to manage dynamic arrays.
 */
template <class T> class Vector {
public:
  /**
   * \brief Default constructor for an empty vector.
   */
  Vector() : size_(0), capacity_(0), elems_(nullptr) {};

  /**
   * \brief Constructs a vector from a standard vector.
   * \param elems Elements to add.
   */
  explicit Vector(const std::vector<T> &elems);

  /**
   * \brief Constructs a vector with a single element.
   * \param elem Element to add.
   */
  explicit Vector(const T &elem);

  /**
   * \brief Copy constructor.
   * \param vec Vector to copy from.
   */
  Vector(const Vector &vec);

  /**
   * \brief Move constructor.
   * \param vec Vector to move from.
   */
  Vector(Vector &&vec) noexcept;

  /**
   * \brief Copy assignment operator.
   * \param vec Vector to copy from.
   */
  Vector &operator=(const Vector &vec);

  /**
   * \brief Move assignment operator.
   * \param vec Vector to move from.
   */
  Vector &operator=(Vector &&vec) noexcept;

  /**
   * \brief Returns the number of elements in the vector.
   * \return Number of elements.
   */
  size_t size() const { return size_; }

  /**
   * \brief Returns the vector's capacity.
   * \return Current capacity.
   */
  size_t capacity() const { return capacity_; }

  /**
   * \brief Reserves memory for vector
   * \param new_capacity Capacity to reserve. new_capacity > current size
   * \throw std::logic_error if requested capacity is less than current size.
   */
  void reserve(const size_t new_capacity);

  /**
   * \brief Appends an element to the vector.
   * \param elem Element to add.
   * \throw std::bad_alloc if memory allocation fails.
   */
  void append(const T &elem);
  
  /**
   * \brief Adds an element using the += operator.
   * \param elem Element to add.
   * \return Reference to the updated vector.
   */
  Vector &operator+=(const T &elem);

  /**
   * \brief Accesses an element by index.
   * \param elem_index Index of the element.
   * \return Reference to the element.
   */
  T &operator[](const size_t elem_index);

  /**
   * \brief Accesses an element by index (const).
   * \param elem_index Index of the element.
   * \return Constant reference to the element.
   */
  const T &operator[](const size_t elem_index) const;

  /**
   * \brief Removes an element by index.
   * \param elem_index Index of the element to remove.
   * \throw std::out_of_range if index is invalid.
   */
  void remove(const size_t elem_index);

  ~Vector() { delete[] elems_; }

  /**
   * \brief Iterator class for the Vector.
   */
  class Iterator {
  public:
    using iterator_category = std::random_access_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T *;
    using reference = T &;

    /**
     * \brief Constructs an iterator at the specified pointer.
     * \param ptr Pointer to set the iterator.
     */
    Iterator(pointer ptr) : ptr_(ptr) {}

    reference operator*() const { return *ptr_; }

    pointer operator->() const { return ptr_; }

    // PreIncrement
    Iterator &operator++() {
      ++ptr_;
      return *this;
    }

    // PostIncrement
    Iterator operator++(int) {
      Iterator temp = *this;
      ++(*this);
      return temp;
    }

    // PreDecrement
    Iterator &operator--() {
      --ptr_;
      return *this;
    }

    // PostDecrement
    Iterator operator--(int) {
      Iterator temp = *this;
      --(*this);
      return temp;
    }

    Iterator &operator+=(difference_type n) {
      ptr_ += n;
      return *this;
    }

    // new_it = it + n;
    Iterator operator+(difference_type n) const { return Iterator(ptr_ + n); }

    // new_it = n + it;
    friend Iterator operator+(difference_type n, const Iterator &it) {
      return Iterator(it.ptr_ + n);
    }

    Iterator &operator-=(difference_type n) {
      ptr_ -= n;
      return *this;
    }

    // new_it = it - n;
    Iterator operator-(difference_type n) const { return Iterator(ptr_ - n); }

    // diff = it - other_it
    difference_type operator-(const Iterator &other) const {
      return ptr_ - other.ptr_;
    }

    bool operator==(const Iterator &other) const { return ptr_ == other.ptr_; }
    bool operator!=(const Iterator &other) const { return ptr_ != other.ptr_; }
    bool operator<(const Iterator &other) const { return ptr_ < other.ptr_; }
    bool operator<=(const Iterator &other) const { return ptr_ <= other.ptr_; }
    bool operator>(const Iterator &other) const { return ptr_ > other.ptr_; }
    bool operator>=(const Iterator &other) const { return ptr_ >= other.ptr_; }

    std::strong_ordering operator<=>(const Iterator &other) const {
      return ptr_ <=> other.ptr_;
    }

  private:
    pointer ptr_; ///< Pointer to the current element.
  };

  Iterator begin() const { return Iterator(elems_); }

  Iterator end() const { return Iterator(elems_ + size_); }

  std::reverse_iterator<Iterator> rbegin() const {
    return std::reverse_iterator<Iterator>(end());
  }

  std::reverse_iterator<Iterator> rend() const {
    return std::reverse_iterator<Iterator>(begin());
  }
  
  T *elems_;        ///< Array of elements in the vector.
  size_t size_;     ///< Number of elements.
private:
  size_t capacity_; ///< Allocated capacity of the vector.
};

/// IMPLEMENTATION
///////////////////////////////////////////////////////////////////////////////

template <class T> Vector<T>::Vector(const std::vector<T> &elems) {
  capacity_ = elems.size();
  size_ = capacity_;

  if (!size_) {
    return;
  }

  elems_ = new T[capacity_];

  for (size_t i = 0; i < size_; ++i) {
    elems_[i] = elems[i];
  }
}

template <class T> Vector<T>::Vector(const T &elem) {
  capacity_ = 1;
  size_ = 1;
  elems_ = new T[capacity_];
  elems_[size_ - 1] = elem;
}

template <class T>
Vector<T>::Vector(const Vector &vec)
    : size_(vec.size_), capacity_(vec.capacity_), elems_(nullptr) {
  if (capacity_) {
    elems_ = new T[capacity_];

    std::copy(vec.elems_, vec.elems_ + size_, elems_);
  }
}

template <class T>
Vector<T>::Vector(Vector &&vec) noexcept
    : size_(vec.size_), capacity_(vec.capacity_), elems_(vec.elems_) {
  vec.capacity_ = 0;
  vec.size_ = 0;
  vec.elems_ = nullptr;
}

// strong exception safety
template <class T> Vector<T> &Vector<T>::operator=(const Vector<T> &vec) {
  if (this != &vec) {
    if (vec.size() != 0) {
      T *new_elems = new T[vec.capacity()];

      if (elems_) {
        delete[] elems_;
      }

      elems_ = new_elems;
      size_ = vec.size_;
      capacity_ = vec.capacity_;

      std::copy(vec.begin(), vec.end(), this->begin());
    }
  }
  return *this;
}

template <class T> Vector<T> &Vector<T>::operator=(Vector<T> &&vec) noexcept {
  if (elems_) {
    delete[] elems_;
  }

  size_ = vec.size_;
  capacity_ = vec.capacity_;
  elems_ = vec.elems_;
  vec.elems_ = nullptr;
  vec.size_ = 0;
  vec.capacity_ = 0;

  return *this;
}

template <class T> void Vector<T>::reserve(const size_t new_capacity) {
  if (new_capacity == capacity_) {
    return;
  }

  if (new_capacity < size_) {
    throw std::logic_error("Can't reserve less capacity than size");
  }

  if (new_capacity < capacity_) {
    capacity_ = new_capacity;
  }

  T *new_elems = new T[new_capacity];

  std::copy(elems_, elems_ + size_, new_elems);

  if (elems_) {
    delete[] elems_;
  }

  elems_ = new_elems;
  capacity_ = new_capacity;
}

template <class T> void Vector<T>::append(const T &elem) {
  if (!elems_) {
    elems_ = new T[++(capacity_)];
    ++size_;
    elems_[0] = elem;
    return;
  }

  if (size_ < capacity_) {
    elems_[size_++] = elem;
    return;
  }

  T *new_arr = new T[capacity_ * 2]; // x2 capacity

  std::copy(elems_, elems_ + size_, new_arr);

  delete[] elems_;
  elems_ = new_arr;
  capacity_ *= 2;
  elems_[size_++] = elem;
}

template <class T> Vector<T> &Vector<T>::operator+=(const T &elem) {
  append(elem);
  return (*this);
}

template <class T> T &Vector<T>::operator[](const size_t elem_index) {
  if (elem_index >= size_) {
    throw std::out_of_range("elem index >= len of vector");
  }

  return elems_[elem_index];
}

template <class T>
const T &Vector<T>::operator[](const size_t elem_index) const {
  if (elem_index >= size_) {
    throw std::out_of_range("elem index >= len of vector");
  }

  return elems_[elem_index];
}

// size --
// capacity const
template <class T> void Vector<T>::remove(const size_t elem_index) {
  if (elem_index >= size_) {
    throw std::out_of_range("elem index >= len of vector");
  }

  for (size_t i = elem_index; i < size_ - 1; ++i) {
    elems_[i] = elems_[i + 1];
  }

  --size_;
}

} // namespace vector

#endif
