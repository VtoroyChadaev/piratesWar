#ifndef MILITARY_SHIP_HPP
#define MILITARY_SHIP_HPP

#include "../Weapon/weapon.hpp"
#include "military.hpp"
#include "ship.hpp"
#include <algorithm>
#include <array>
#include <stdexcept>

struct MilitaryShip : public Ship, Military {
  const static unsigned places_amount_ = 4;
  std::array<Weapon, places_amount_> weapons_ =
      {}; // CCW starting from right side;
  double armour_ = 0.0;
  unsigned weapons_installed_ = 0;

  std::shared_ptr<Ship> clone() const override {
    return std::make_shared<MilitaryShip>(*this);
  }

  MilitaryShip() {};

  MilitaryShip(const std::string &name, const std::string &ship_model_,
               const Captain &captain, const double &max_speed,
               const double &max_health, const double &cost,
               const double &armour)
      : Ship(name, ship_model_, captain, max_speed, max_health, cost),
        armour_(armour) {};

  MilitaryShip(const std::string &ship_model_, const double &max_speed,
               const double &max_health, const double &cost,
               const double &armour)
      : Ship(ship_model_, max_speed, max_health, cost),
        armour_(armour) {};

  MilitaryShip(const MilitaryShip &ship) {
    name_ = ship.name_;
    ship_model_ = ship.ship_model_;
    captain_ = ship.captain_;
    max_speed_ = ship.max_speed_; // speed in m/s
    current_speed_ = ship.current_speed_;
    max_health_ = ship.max_health_;
    current_health_ = ship.current_health_;
    cost_ = ship.cost_;
    coords_ = ship.coords_; // coords in m
    armour_ = ship.armour_;
  }

  void add_weapon(const Weapon &weapon) override {
    if (weapons_installed_ == places_amount_) {
      throw std::invalid_argument("NO PLACES LEFT FOR WEAPONS");
    }

    weapons_[weapons_installed_++] = weapon;
    cost_ += weapon.cost();
  }

  void take_damage(const double &amount) override {
    double health_damage = amount - armour_;

    if (health_damage >= 0.0) {
      armour_ = 0.0;
    }

    if (health_damage < 0.0) {
      armour_ = (-1) * health_damage;
      return;
    }

    if (health_damage >= current_health_) {
      current_health_ = 0.0;
      return;
    }

    current_health_ -= health_damage;
  }

  void output(std::ostream &os) const override {
    os << "Name: " << name_ << std::endl;
    os << "Model: " << ship_model_ << std::endl;
    os << "Captain: " << captain_ << std::endl;
    os << "Max speed: " << max_speed_ << std::endl;
    os << "Current speed: " << current_speed_ << std::endl;
    os << "Max health: " << max_health_ << std::endl;
    os << "Current health: " << current_health_ << std::endl;
    os << "Cost: " << cost_ << std::endl;
    os << "Coords: " << coords_ << std::endl;
    os << "Armour: " << armour_ << std::endl;
    os << "Weapons installed: " << weapons_installed_;
  }

  void shop_output(std::ostream &os) const override {
    os << "Model: " << ship_model_ << std::endl;
    os << "Max speed: " << max_speed_ << std::endl;
    os << "Max health: " << max_health_ << std::endl;
    os << "Cost: " << cost_ << std::endl;
    os << "Armour: " << armour_;
  }

  void mission_output(std::ostream &os) const override {
    os << "Name: " << name_ << std::endl;
    os << "Captain: " << captain_ << std::endl;
    os << "Speed: " << current_speed_ << std::endl;
    os << "Health: " << current_health_ << std::endl;
    os << "Location: " << coords_ << std::endl;
    os << "Armour: " << armour_;
  }


  unsigned max_weapons_amount() const override {
    return places_amount_;
  }

  // UPGRADE: shoot only from valid side
  // UPGRADE: auto_shoot from weapon during time
  double try_shoot(const Point &target) override {
    double damage_amount = 0.0;
    std::for_each(weapons_.begin(), weapons_.end(), [&](Weapon &weapon) {
      damage_amount += weapon.single_shoot(coords_, target);
    });
    return damage_amount;
  };

  void try_shoot(std::shared_ptr<Ship> ship) override {
    double damage_amount = 0.0;

    std::for_each(weapons_.begin(), weapons_.end(), [&](Weapon &weapon) {
      damage_amount += weapon.single_shoot(coords_, ship->coords_);
    });
    
    ship->take_damage(damage_amount);
  }
};

#endif // MILITARY_SHIP_HPP
