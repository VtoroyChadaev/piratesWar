#ifndef WEAPON_HPP
#define WEAPON_HPP

#include "../Point/point.hpp"
#include <iostream>
#include <memory>
#include <string>

class Weapon {
private:
  std::string model_ = "";
  double damage_ = 0.0;      // damage per bullet
  unsigned firing_rate_ = 0; // bullets per sec
  double shooting_range_ = 0.0;
  unsigned int max_ammo_size_ = 0;
  unsigned int curr_ammo_size_ = 0;
  double cost_ = 0.0;

public:
  Weapon() {};

  std::shared_ptr<Weapon> clone() const {
    return std::make_shared<Weapon>(*this);
  }

  const std::string &model() const { return model_; }

  Weapon(const std::string &model, const double &damage,
         const unsigned &firing_rate, const double &shooting_range,
         const unsigned &max_ammo, const double &cost)
      : model_(model), damage_(damage), firing_rate_(firing_rate),
        shooting_range_(shooting_range), max_ammo_size_(max_ammo),
        curr_ammo_size_(max_ammo), cost_(cost) {}

  Weapon(const Weapon &other) {
    model_ = other.model_;
    damage_ = other.damage_;
    firing_rate_ = other.firing_rate_;
    shooting_range_ = other.shooting_range_;
    max_ammo_size_ = other.max_ammo_size_;
    curr_ammo_size_ = other.curr_ammo_size_;
    cost_ = other.cost_;
  }

  double single_shoot(const Point &self_coords, const Point &target) {
    auto dist = self_coords.calc_dist(target);

    if (dist > shooting_range_) {
      return 0.0;
    }

    if (curr_ammo_size_ == 0) {
      return 0.0;
    }

    --curr_ammo_size_;
    return damage_ * firing_rate_;
  }

  /* UPGRADE:
  double auto_shoot(const Point &self_coords, const Point &target,
                    const double &time);
  */

  double cost() const { return cost_; }

  friend std::ostream &operator<<(std::ostream &os,
                                  const Weapon &weapon) noexcept;

  void output(std::ostream &os) const {
    os << "Model: " << model_ << std::endl;
    os << "Damage per bullet: " << damage_ << std::endl;
    os << "Bullets per second: " << firing_rate_ << std::endl;
    os << "Shooting range: " << shooting_range_ << std::endl;
    os << "Magazine capacity: " << max_ammo_size_ << std::endl;
    os << "Cost: " << cost_ << std::endl;
  }
};

#endif // WEAPON_HPP
