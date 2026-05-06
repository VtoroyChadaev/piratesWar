#ifndef CARGO_SHIP_HPP
#define CARGO_SHIP_HPP

#include "cargo.hpp"
#include "ship.hpp"
#include <stdexcept>

struct CargoShip : public Ship, Cargo {
  double max_load_ = 0.0; // ton
  double current_load_ = 0.0;
  double speed_decrease_rate_ = 0.001; // m/s per ton

  std::shared_ptr<Ship> clone() const override {
    return std::make_shared<CargoShip>(*this);
  }

  CargoShip(const std::string &name, const std::string &ship_model,
            const Captain &captain, const double &max_speed,
            const double &max_health, const double &cost,
            const double &max_load, const double &speed_decrease_rate)
      : Ship(name, ship_model, captain, max_speed, max_health, cost),
        max_load_(max_load), speed_decrease_rate_(speed_decrease_rate) {};

  CargoShip(const std::string &name, const std::string &ship_model,
            const Captain &captain, const double &max_speed,
            const double &max_health, const double &cost,
            const double &max_load)
      : Ship(name, ship_model, captain, max_speed, max_health, cost),
        max_load_(max_load) {};

  CargoShip(const std::string &ship_model, const double &max_speed,
            const double &max_health, const double &cost,
            const double &max_load)
      : Ship(ship_model, max_speed, max_health, cost), max_load_(max_load) {};

  CargoShip(const std::string &ship_model, const double &max_speed,
            const double &max_health, const double &cost,
            const double &max_load, const double &speed_decrease_rate)
      : Ship(ship_model, max_speed, max_health, cost), max_load_(max_load),
        speed_decrease_rate_(speed_decrease_rate) {};

  CargoShip(const CargoShip &ship) {
    name_ = ship.name_;
    ship_model_ = ship.ship_model_;
    captain_ = ship.captain_;
    max_speed_ = ship.max_speed_; // speed in m/s
    current_speed_ = ship.current_speed_;
    max_health_ = ship.max_health_;
    current_health_ = ship.current_health_;
    cost_ = ship.cost_;
    coords_ = ship.coords_; // coords in m
    max_load_ = ship.max_load_;
    speed_decrease_rate_ = ship.speed_decrease_rate_;
  }

  // UPGRADE: hadle hardcode
  void calc_max_speed() override {
    double decrease_amount = current_load_ * speed_decrease_rate_;

    if (decrease_amount >= max_speed_) {
      current_speed_ = 1.0;
      return;
    }

    max_speed_ -= decrease_amount;
  };

  void load_stuff(const double &amount) override {
    if (current_load_ + amount > max_load_) {
      throw std::invalid_argument("CAN'T LOAD SUCH AMOUNT OF CARGO");
    }

    current_load_ += amount;
    calc_max_speed();
  }

  double current_load() const override {
    return current_load_;
  }

  double max_load() const override {
    return max_load_;
  }

  // UPGRADE: unload_stuff (later)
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
    os << "Max load: " << max_load_ << std::endl;
    os << "Current load: " << current_load_;
  }

  void shop_output(std::ostream &os) const override {
    os << "Model: " << ship_model_ << std::endl;
    os << "Max speed: " << max_speed_ << std::endl;
    os << "Max health: " << max_health_ << std::endl;
    os << "Cost: " << cost_ << std::endl;
    os << "Max load: " << max_load_;
  }

  void mission_output(std::ostream &os) const override {
    os << "Name: " << name_ << std::endl;
    os << "Captain: " << captain_ << std::endl;
    os << "Speed: " << current_speed_ << std::endl;
    os << "Health: " << current_health_ << std::endl;
    os << "Location: " << coords_ << std::endl;
    os << "Cargo load: " << current_load_;
  }

};

#endif // CARGO_SHIP_HPP
