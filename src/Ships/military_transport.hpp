#ifndef MILITARY_TRANSPORT_HPP
#define MILITARY_TRANSPORT_HPP

#include "../Weapon/weapon.hpp"
#include "cargo.hpp"
#include "military.hpp"
#include "ship.hpp"
#include <algorithm>
#include <array>
#include <stdexcept>

struct MilitaryTransport : public Ship, Military, Cargo {
  const static unsigned places_amount_ = 4;
  std::array<Weapon, places_amount_> weapons_ = {};
  std::array<bool, places_amount_> places_occupied = {false, false, false,
                                                      false};
  double armour_ = 0.0;
  unsigned weapons_installed_ = 0;
  double max_load_ = 0.0;
  double current_load_ = 0.0;
  double speed_decrease_rate_ = 0.001;

  std::shared_ptr<Ship> clone() const override {
    return std::make_shared<MilitaryTransport>(*this);
  }

  MilitaryTransport() {};

  MilitaryTransport(const std::string &name, const std::string &ship_model_,
                    const Captain &captain, const double &max_speed,
                    const double &max_health, const double &cost,
                    const double &armour, const double &max_load,
                    const double &speed_decrease_rate)
      : Ship(name, ship_model_, captain, max_speed, max_health, cost),
        armour_(armour), max_load_(max_load),
        speed_decrease_rate_(speed_decrease_rate) {};

  MilitaryTransport(const std::string &name, const std::string &ship_model_,
                    const Captain &captain, const double &max_speed,
                    const double &max_health, const double &cost,
                    const double &armour, const double &max_load)
      : Ship(name, ship_model_, captain, max_speed, max_health, cost),
        armour_(armour), max_load_(max_load) {};

  MilitaryTransport(const std::string &ship_model_, const double &max_speed,
                    const double &max_health, const double &cost,
                    const double &armour, const double &max_load,
                    const double &speed_decrease_rate)
      : Ship(ship_model_, max_speed, max_health, cost), armour_(armour),
        max_load_(max_load), speed_decrease_rate_(speed_decrease_rate) {};

  MilitaryTransport(const std::string &ship_model_, const double &max_speed,
                    const double &max_health, const double &cost,
                    const double &armour, const double &max_load)
      : Ship(ship_model_, max_speed, max_health, cost), armour_(armour),
        max_load_(max_load) {};

  MilitaryTransport(const MilitaryTransport &ship) {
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
    max_load_ = ship.max_load_;
    speed_decrease_rate_ = ship.speed_decrease_rate_;
  }

  void calc_max_speed() override {
    double decrease_amount = current_load_ * speed_decrease_rate_;

    if (decrease_amount >= max_speed_) {
      current_speed_ = 1.0;
      return;
    }

    max_speed_ -= decrease_amount;
  }

  void add_weapon(const Weapon &weapon) override {
    if (weapons_installed_ == places_amount_) {
      throw std::invalid_argument("NO PLACES LEFT FOR WEAPONS");
    }

    weapons_[weapons_installed_] = weapon;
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

  void load_stuff(const double &amount) override {
    if (current_load_ + amount > max_load_) {
      throw std::invalid_argument("CAN'T LOAD SUCH AMOUNT OF CARGO");
    }

    current_load_ += amount;
    calc_max_speed();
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
    os << "Weapons installed: " << weapons_installed_ << std::endl;
    os << "Max load: " << max_load_ << std::endl;
    os << "Current load: " << current_load_;
  }

  void shop_output(std::ostream &os) const override {
    os << "Model: " << ship_model_ << std::endl;
    os << "Max speed: " << max_speed_ << std::endl;
    os << "Max health: " << max_health_ << std::endl;
    os << "Cost: " << cost_ << std::endl;
    os << "Armour: " << armour_ << std::endl;
    os << "Max load: " << max_load_;
  }

  void mission_output(std::ostream &os) const override {
    os << "Name: " << name_ << std::endl;
    os << "Captain: " << captain_ << std::endl;
    os << "Speed: " << current_speed_ << std::endl;
    os << "Health: " << current_health_ << std::endl;
    os << "Location: " << coords_ << std::endl;
    os << "Armour: " << armour_ << std::endl;
    os << "Cargo load: " << current_load_;
  }

  unsigned max_weapons_amount() const override { return places_amount_; }

  double current_load() const override { return current_load_; }

  double max_load() const override { return max_load_; }

  double try_shoot(const Point &target) override {
    double damage_amount = 0.0;
    std::for_each(weapons_.begin(), weapons_.end(), [&](Weapon &weapon) {
      damage_amount += weapon.single_shoot(coords_, target);
    });
    return damage_amount;
  }

  void try_shoot(std::shared_ptr<Ship> ship) override {
    double damage_amount = 0.0;

    std::for_each(weapons_.begin(), weapons_.end(), [&](Weapon &weapon) {
      damage_amount += weapon.single_shoot(coords_, ship->coords_);
    });
    
    ship->take_damage(damage_amount);
  }
};

#endif // MILITARY_TRANSPORT_HPP
