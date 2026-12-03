#pragma once
#include <iostream>
#include <stdexcept>

template <typename T>
concept Subtractable = requires(const T &a, const T &b) {
  { a - b } -> std::convertible_to<T>;
};

template <typename T>
concept Addable = requires(const T &a, const T &b) {
  { a + b } -> std::convertible_to<T>;
};

template <typename T>
concept Multiplyable = requires(const T &a, const T &b) {
  { a * b } -> std::convertible_to<T>;
};

template <typename T> class Vector {
public:
  Vector() : capacity_(1), size_(0), data_(new T[1]) {};
  ~Vector() { delete[] data_; };

  T back() const { return data_[size_ - 1]; };
  T front() const { return data_[0]; };

  void push_back(const T &val) {
    if (size_ >= capacity_) {
      capacity_ *= 2;
      T *old     = data_;
      data_      = new T[capacity_];
      for (int i = 0; i < size_; ++i) data_[i] = old[i];
      delete[] old;
    };
    data_[size_] = val;
    ++size_;
  };
  void pop_back() {
    if (empty()) throw std::out_of_range("cant pop empty Vector");
    --size_;
  };

  bool empty() const { return size_ == 0; };
  int  size() const { return size_; };
  int  capacity() const { return capacity_; }

  Vector<T> operator+(const Vector<T> &o) const
    requires Addable<T>
  {
    if (size_ != o.size_)
      throw std::out_of_range(
        "cant sum Vectors with different sizes"
      );
    Vector<T> result;
    for (int i = 0; i < size_; ++i)
      result.push_back(data_[i] + o.data_[i]);
    return result;
  };

  Vector<T> operator-(const Vector<T> &o) const
    requires Subtractable<T>
  {
    if (size_ != o.size_)
      throw std::out_of_range(
        "cant subtract Vectors with different sizes"
      );
    Vector<T> result;
    for (int i = 0; i < size_; ++i)
      result.push_back(data_[i] - o.data_[i]);
    return result;
  };

  T operator*(const Vector<T> &o) const
    requires Multiplyable<T>
  {
    if (size_ != o.size_)
      throw std::out_of_range(
        "cant multiply Vectors with different sizes"
      );
    T result = 0;
    for (int i = 0; i < size_; ++i) result += data_[i] * o.data_[i];
    return result;
  };

  friend std::ostream &
  operator<<(std::ostream &os, const Vector<T> &vec) {
    os << "Vector<" << vec.size_ << ">{";
    for (int i = 0; i < vec.size_; ++i)
      os << vec.data_[i] << ((i != vec.size_ - 1) ? ", " : "");
    os << "}";
    return os;
  };
  friend std::istream &operator>>(std::istream &is, Vector<T> &vec) {
    T val;
    is >> val;
    vec.push_back(val);
    return is;
  };

private:
  int capacity_;
  int size_;
  T  *data_;
};
