#ifndef PIRATES_BASE_HPP
#define PIRATES_BASE_HPP

#include "base.hpp"
#include <cstddef>
#include <stdexcept>

class PiratesBase : public Base {
private:
  size_t max_ships_capacity_ = 0;
  size_t ships_existing_ = 0;
  double range_ = 0.0;
  std::string ships_model_ = "RubberBoat";
  std::string weapon_model_ = "AK-47";

public:
  double range() const { return range_; }
  std::string ships_model() const { return ships_model_; }
  std::string weapon_model() const { return weapon_model_; }

  PiratesBase() {};

  PiratesBase(const Point &p, const size_t &max_capacity, const double &range)
      : Base(p), max_ships_capacity_(max_capacity), range_(range) {};

  PiratesBase(const Point &p, const size_t &max_capacity, const double &range,
              const std::string &ships_model, const std::string &weapon_model)
      : Base(p), max_ships_capacity_(max_capacity), range_(range),
        ships_model_(ships_model), weapon_model_(weapon_model) {};

  void spawn_pirate_ships(const size_t &amount) {
    if (amount > max_ships_capacity_) {
      throw std::invalid_argument("TOO MUCH PIRATES FOR THIS BASE");
    }

    ships_existing_ += amount;
  }

  void remove_ship() {
    if (ships_existing_ > 0) {
      --ships_existing_;
      return;
    }

    throw std::invalid_argument("ALL PIRATES SHIPS WERE DESTROYED");
  };

  size_t max_ships_capacity() const { return max_ships_capacity_; }
  size_t ships_existing() const { return ships_existing_; }

  bool check_arrival(const Point &point) const override {
    return coords_.calc_dist(point) <= range_;
  }
};

#endif // PIRATES_BASE_HPP
