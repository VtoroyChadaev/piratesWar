#ifndef PIRATES_SERVICE_HPP
#define PIRATES_SERVICE_HPP

#include "../Base/pirates_base.hpp"
#include "../Ships/ship.hpp"
#include "../Table/table.hpp"
#include "shop.hpp"
#include <random>

class PiratesService {
private:
  std::random_device rd_;
  std::mt19937 generator_;
  std::uniform_real_distribution<double> offset_range_;
  Table<std::string, Ship> ships_;
  vector::Vector<PiratesBase> &pirates_bases_;
  Shop &shop_;
  size_t current_base_index_ = 0;
  double current_base_range_ = 0;
  std::string current_ship_model_;
  std::string current_weapon_model_;
  size_t size_ = 0;
  double speed_ = 0.0;

public:
  size_t size() const { return size_; }
  std::string current_ship_model() const { return current_ship_model_; }
  std::string current_weapon_model() const { return current_weapon_model_; }

  friend std::ostream &operator<<(std::ostream &os,
                                  const PiratesService &) noexcept;

  TableIterator<std::string, Ship> begin() { return ships_.begin(); }

  TableIterator<std::string, Ship> end() { return ships_.end(); }

  std::reverse_iterator<TableIterator<std::string, Ship>> rbegin() {
    return ships_.rbegin();
  }

  std::reverse_iterator<TableIterator<std::string, Ship>> rend() {
    return ships_.rend();
  }

  PiratesService(vector::Vector<PiratesBase> &pirates_bases, Shop &shop)
      : generator_(rd_()), offset_range_(1.0, 10.0),
        pirates_bases_(pirates_bases), shop_(shop) {};

  void set_ship_model(const std::string &ship_model) {
    current_ship_model_ = ship_model;
  }

  void set_weapon_model(const std::string &weapon_model) {
    current_weapon_model_ = weapon_model;
  }

  void set_bases(vector::Vector<PiratesBase> &pirates_bases) {
    pirates_bases_ = pirates_bases;
  }

  Ship &get_ship(const std::string &name);

  Ship &get_ship(const Point &point);

  const Ship &find_ship(const std::string &name) const;

  const Ship &find_ship(const Point &point) const;

  bool update_battle_status(const Point &ship_coords);

  void move_ships(const double &time, const Point &radius_vector,
                  const Point &target_coords);

  void spawn_ships(const double &speed, const Point &coords);

  void remove_ship(const std::string &name);
  friend std::ostream &operator<<(std::ostream &os,
                                  const PiratesService &escort) noexcept;
};

#endif // PIRATES_SERVICE_HPP
