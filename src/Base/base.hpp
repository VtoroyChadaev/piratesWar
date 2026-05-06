#ifndef BASE_HPP
#define BASE_HPP

#include "../Point/point.hpp"

struct Base {
  Point coords_;

  virtual bool check_arrival(const Point &point) const {
    return coords_ == point;
  };

  Base() {};
  Base(const Point &p) : coords_(p) {};
  virtual ~Base() = default;
};

#endif // BASE_HPP
