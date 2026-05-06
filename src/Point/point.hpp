#ifndef POINT_HPP
#define POINT_HPP

#include <cmath>
#include <istream>

struct Point {
  double x_ = 0.0;
  double y_ = 0.0;

  Point &operator=(const Point &other) {
    if (this == &other) {
      return *this;
    }

    x_ = other.x_;
    y_ = other.y_;

    return *this;
  }

  // TODO: handle with hardcode?
  bool operator==(const Point &other) const {
    bool flag = 1;
    flag = flag && x_ <= other.x_ + 1.0 && x_ >= other.x_ - 1.0;
    flag = flag && y_ <= other.y_ + 1.0 && y_ >= other.x_ - 1.0;

    return flag;
  }

  friend Point operator-(Point p1, const Point &p2) {
    p1.x_ -= p2.x_;
    p1.y_ -= p2.y_;

    return p1;
  }

  friend Point operator*(Point p1, const Point &p2) {
    p1.x_ *= p2.x_;
    p1.y_ *= p2.y_;

    return p1;
  }

  Point &operator*=(const double &value) {
    x_ *= value;
    y_ *= value;
    return *this;
  }

  Point &operator+=(const Point &point) {
    x_ += point.x_;
    y_ += point.y_;
    return *this;
  }

  double calc_norm() const { return std::sqrt(pow(x_, 2) + pow(y_, 2)); }

  double calc_dist(const Point &other) const {
    Point radius_vector(x_ - other.x_, y_ - other.y_);
    return radius_vector.calc_norm();
  }

  friend std::istream &operator>>(std::istream &is, Point &point) {
    is >> point.x_ >> point.y_;
    return is;
  }

  friend std::ostream &operator<<(std::ostream &os,
                                  const Point &point) noexcept {
    os << "(" + std::to_string(point.x_) + ", " + std::to_string(point.y_) +
              ")";
    return os;
  }

  Point() {};
  Point(const double &x, const double &y) : x_(x), y_(y) {};
};

#endif // POINT_HPP
