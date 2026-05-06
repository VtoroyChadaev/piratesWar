/**
 * @file ship.hpp
 * @brief Contains the definition of the Ship class and its related methods.
 */

#ifndef SHIP_HPP
#define SHIP_HPP

#include "../Point/point.hpp"
#include "captain.hpp"
#include <memory>
#include <string>

/**
 * @class Ship
 * @brief Represents a ship with attributes such as speed, health, and cost.
 */
struct Ship {
  std::string name_ = "";       ///< The name of the ship.
  std::string ship_model_ = ""; ///< The model of the ship.
  Captain captain_;             ///< The captain of the ship.
  double max_speed_ = 0.0;      ///< Maximum speed of the ship (in m/s).
  double current_speed_ = 0.0;  ///< Current speed of the ship (in m/s).
  double max_health_ = 0.0;     ///< Maximum health of the ship.
  double current_health_ = 0.0; ///< Current health of the ship.
  double cost_ = 0.0;           ///< Cost of the ship.
  Point coords_;                ///< Current coordinates of the ship.

  /**
   * @brief Clones the ship.
   * @return A shared pointer to the cloned ship.
   */
  virtual std::shared_ptr<Ship> clone() const {
    return std::make_shared<Ship>(*this);
  }

  /**
   * @brief Default constructor.
   */
  Ship() {};

  /**
   * @brief Parameterized constructor.
   * @param name The name of the ship.
   * @param ship_model_ The model of the ship.
   * @param captain The captain of the ship.
   * @param max_speed The maximum speed of the ship.
   * @param max_health The maximum health of the ship.
   * @param cost The cost of the ship.
   */
  Ship(const std::string &name, const std::string &ship_model_,
       const Captain &captain, const double &max_speed,
       const double &max_health, const double &cost)
      : name_(name), ship_model_(ship_model_), captain_(captain),
        max_speed_(max_speed), current_speed_(0.0), max_health_(max_health),
        current_health_(max_health), cost_(cost) {}

  /**
   * @brief Constructor without a captain.
   * @param ship_model_ The model of the ship.
   * @param max_speed The maximum speed of the ship.
   * @param max_health The maximum health of the ship.
   * @param cost The cost of the ship.
   */
  Ship(const std::string &ship_model_, const double &max_speed,
       const double &max_health, const double &cost)
      : ship_model_(ship_model_), max_speed_(max_speed), current_speed_(0.0),
        max_health_(max_health), current_health_(max_health), cost_(cost) {}

  /**
   * @brief Copy constructor.
   * @param ship The ship to copy from.
   */
  Ship(const Ship &ship) {
    name_ = ship.name_;
    ship_model_ = ship.ship_model_;
    captain_ = ship.captain_;
    max_speed_ = ship.max_speed_;
    current_speed_ = ship.current_speed_;
    max_health_ = ship.max_health_;
    current_health_ = ship.current_health_;
    cost_ = ship.cost_;
    coords_ = ship.coords_;
  }

  /**
   * @brief Sets the current speed of the ship.
   * @param speed The speed to set.
   */
  void set_speed(const double &speed) { current_speed_ = speed; }

  /**
   * @brief Applies damage to the ship.
   * @param amount The amount of damage.
   */
  virtual void take_damage(const double &amount) {
    if (amount >= current_health_) {
      current_health_ = 0.0;
      return;
    }

    current_health_ -= amount;
  };

  /**
   * @brief Moves the ship.
   * @param time The time duration.
   * @param radius_vector The direction vector.
   */
  void move(const double &time, const Point &radius_vector) {
    Point move_vector = radius_vector;
    move_vector *= current_speed_ * time;
    coords_ += move_vector;
  }

  /**
   * @brief Checks if the ship is destroyed.
   * @return True if the ship is destroyed, false otherwise.
   */
  bool is_destroyed() const { return current_health_ == 0.0; }

  /**
   * @brief Outputs the ship details to a stream.
   * @param os The output stream.
   */
  virtual void output(std::ostream &os) const {
    os << "Name: " << name_ << std::endl;
    os << "Model: " << ship_model_ << std::endl;
    os << "Captain: " << captain_ << std::endl;
    os << "Max speed: " << max_speed_ << std::endl;
    os << "Current speed: " << current_speed_ << std::endl;
    os << "Max health: " << max_health_ << std::endl;
    os << "Current health: " << current_health_ << std::endl;
    os << "Cost: " << cost_ << std::endl;
    os << "Coords: " << coords_;
  }

  /**
   * @brief Outputs the ship details for a shop context.
   * @param os The output stream.
   */
  virtual void shop_output(std::ostream &os) const {
    os << "Model: " << ship_model_ << std::endl;
    os << "Max speed: " << max_speed_ << std::endl;
    os << "Max health: " << max_health_ << std::endl;
    os << "Cost: " << cost_;
  }

  /**
   * @brief Outputs the ship details for a mission context.
   * @param os The output stream.
   */
  virtual void mission_output(std::ostream &os) const {
    os << "Name: " << name_ << std::endl;
    os << "Captain: " << captain_ << std::endl;
    os << "Speed: " << current_speed_ << std::endl;
    os << "Health: " << current_health_ << std::endl;
    os << "Location: " << coords_;
  }

  /**
   * @brief Outputs the ship using the << operator.
   * @param os The output stream.
   * @param ship The ship to output.
   * @return Reference to the output stream.
   */
  friend std::ostream &operator<<(std::ostream &os, const Ship &ship) noexcept;

  /**
   * @brief Virtual destructor.
   */
  virtual ~Ship() = default;
};

#endif // SHIP_HPP

