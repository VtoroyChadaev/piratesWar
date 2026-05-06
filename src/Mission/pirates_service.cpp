#include "pirates_service.hpp"
#include "../Ships/military.hpp"
#include <random>

Ship &PiratesService::get_ship(const std::string &name) {
  for (auto it = ships_.begin(); it != ships_.end(); ++it) {
    if (it->key_ == name) {
      if (it->data_) {
        Ship &ref = *(it->data_);
        return ref;
      }
    }
  }

  throw std::invalid_argument("SHIPS NOT FOUND");
}

Ship &PiratesService::get_ship(const Point &point) {
  for (auto it = ships_.begin(); it != ships_.end(); ++it) {
    if (it->data_ == nullptr) {
      continue;
    }

    const Point &ship_coords = it->data_->coords_;

    if (ship_coords == point) {
      Ship &ref = *(it->data_);
      return ref;
    }
  }

  throw std::invalid_argument("SHIPS NOT FOUND");
}

const Ship &PiratesService::find_ship(const std::string &name) const {
  for (auto it = ships_.begin(); it != ships_.end(); ++it) {
    if (it->key_ == name) {
      if (it->data_ != nullptr) {
        const Ship &ref = *(it->data_);
        return ref;
      }
    }
  }

  throw std::invalid_argument("SHIPS NOT FOUND");
}

const Ship &PiratesService::find_ship(const Point &point) const {
  for (auto it = ships_.begin(); it != ships_.end(); ++it) {
    if (it->data_ == nullptr) {
      continue;
    }

    const Point &ship_coords = it->data_->coords_;

    if (ship_coords == point) {
      const Ship &ref = *(it->data_);
      return ref;
    }
  }

  throw std::invalid_argument("SHIPS NOT FOUND");
}

//Works with first found base
bool PiratesService::update_battle_status(const Point &ship_coords) {
  for (auto i = 0; i < pirates_bases_.size(); ++i) {
    auto &base = pirates_bases_[i];

    if (base.check_arrival(ship_coords)) {
      current_base_index_ = i;
      current_base_range_ = base.range();
      current_ship_model_ = base.ships_model();
      current_weapon_model_ = base.weapon_model();
      return true;
    }
  }

  return false;
}

void PiratesService::move_ships(const double &time, const Point &radius_vector,
                                const Point &target_coords) {
  for (auto it = ships_.begin(); it != ships_.end(); ++it) {
    double x_offset = offset_range_(generator_);
    double y_offset = offset_range_(generator_);

    it->data_->coords_ = target_coords;

    it->data_->coords_.x_ += x_offset;
    it->data_->coords_.y_ += y_offset;

    Point move_vector = radius_vector;
    move_vector *= speed_ * time;
    it->data_->coords_ += move_vector;
  }
}

void PiratesService::spawn_ships(const double &speed, const Point &coords) {
  speed_ = speed;
  ships_.clear();
  current_ship_model_ = pirates_bases_[current_base_index_].ships_model();
  current_weapon_model_ = pirates_bases_[current_base_index_].weapon_model();

  for (size_t i = 0;
       i < pirates_bases_[current_base_index_].max_ships_capacity(); ++i) {
    const std::shared_ptr<Ship> &ship_from_shop =
        shop_.get_ship(current_ship_model_);

    const std::shared_ptr<Weapon> &weapon_from_shop =
        shop_.get_weapon(current_weapon_model_);

    try {
      std::shared_ptr<Ship> spawned_ship = ship_from_shop->clone();
      std::shared_ptr<Weapon> setted_weapon = weapon_from_shop->clone();

      spawned_ship->name_ = "PiratesShip" + std::to_string(i);
      spawned_ship->captain_.full_name_ = "Unknown";
      spawned_ship->captain_.rank_ = "SomaliCitizen";
      spawned_ship->coords_ = coords;

      double x_offset = offset_range_(generator_);
      double y_offset = offset_range_(generator_);
      spawned_ship->coords_.x_ += x_offset;
      spawned_ship->coords_.y_ += y_offset;

      auto m_ship = std::dynamic_pointer_cast<Military>(spawned_ship);

      if (!m_ship) {
        throw std::bad_cast();
      }

      for (size_t i = 0; i < m_ship->max_weapons_amount(); ++i) {
        m_ship->add_weapon(*setted_weapon);
      }

      ships_.add(spawned_ship->name_, spawned_ship);
      ++size_;
    } catch (std::bad_cast &bc) {
      throw std::runtime_error("INVALID SHIP MODEL FOR PIRATES");
    }
  }
}

void PiratesService::remove_ship(const std::string &name) {
  ships_.remove(name);

  if (size_ > 0) {
    --size_;
  }
}
