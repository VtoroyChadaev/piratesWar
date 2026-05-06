#ifndef MILITARY_HPP
#define MILITARY_HPP

#include "../Point/point.hpp"
#include "../Weapon/weapon.hpp"
#include "../Ships/ship.hpp"

struct Military {
  virtual void add_weapon(const Weapon &weapon) = 0;
  virtual unsigned max_weapons_amount() const = 0;
  virtual double try_shoot(const Point &target) = 0;
  virtual void try_shoot(std::shared_ptr<Ship> ship) = 0;
  virtual ~Military() = default;
};

#endif // !DEBUG
