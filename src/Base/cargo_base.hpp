#ifndef CARGO_BASE_HPP
#define CARGO_BASE_HPP

#include "base.hpp"

class CargoBase : public Base {
private:
  double width_;
  double height_;

public:
  double width() const { return width_; }
  double height() const { return height_; }

  CargoBase() {};
  CargoBase(const Point &p, const double &width, const double &height)
      : Base(p), width_(width), height_(height) {};

  bool check_arrival(const Point &point) const override{
    double left_side = coords_.x_ - width_ / 2;
    double right_side = coords_.x_ + width_ / 2;
    double bottom_side = coords_.y_ - height_ / 2;
    double upper_side = coords_.y_ + height_ / 2;
    bool in_weidth = point.x_ >= left_side && point.x_ <= right_side;
    bool in_height = point.y_ >= bottom_side && point.y_ <= upper_side;

    return in_weidth && in_height;
  };
};

#endif // CARGO_BASE_HPP
