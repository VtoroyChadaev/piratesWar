#include "escort_service.hpp"
#include "../Ships/cargo.hpp"
#include <algorithm>

EscortService::EscortService(
    vector::Vector<Elem<std::string, std::shared_ptr<Ship>>> &&ships) {
  ships_ = std::move(ships);
  recalc_max_speed();
}

void EscortService::recalc_max_speed() {
  double max_speed = std::numeric_limits<double>::max();

  std::for_each(ships_.begin(), ships_.end(), [&max_speed](const auto &elem) {
    max_speed = std::min(max_speed, elem.data_->max_speed_);
  });

  max_speed_ = max_speed;
}

// TODO: esli upadet, to izza etogo sto proz
void EscortService::set_coords(const Point &coords) {
  commander_ship_coords_ = coords;
  std::for_each(ships_.begin(), ships_.end(),
                [&coords](auto &elem) { elem.data_->coords_ = coords; });
}

void EscortService::depart() {
  recalc_max_speed();

  speed_ = max_speed_;

  for (auto &elem : ships_) {
    elem.data_->current_speed_ = speed_;
  }
}

void EscortService::add_ship(const std::shared_ptr<Ship> &ship) {
  ships_.add(ship->name_, ship);
  ++escort_size_;
  recalc_max_speed();

  for (auto &elem : ships_) {
    elem.data_->current_speed_ = max_speed_;
  }
}

void EscortService::remove_ship(const std::string &name) {
  if (escort_size_ == 0) {
    throw std::invalid_argument("ESCORT IS EMPTY");
  }

  Ship &ship_to_rm = get_ship(name);

  try {
    Cargo &c_ship = dynamic_cast<Cargo &>(ship_to_rm);
    lost_cargo_weight_ += c_ship.current_load();
  } catch (const std::bad_cast &bc) {
  }

  ships_.remove(name);

  --escort_size_;
  recalc_max_speed();
}

Ship &EscortService::get_ship(const std::string &name) {
  for (auto it = ships_.begin(); it != ships_.end(); ++it) {
    if (it->key_ == name) {
      Ship &ref = *(it->data_);
      return ref; //?
    }
  }

  throw std::invalid_argument("SHIPS NOT FOUND");
}

Ship &EscortService::get_ship(const Point &point) {
  for (auto it = ships_.begin(); it != ships_.end(); ++it) {
    const Point &ship_coords = it->data_->coords_;

    if (ship_coords == point) {
      Ship &ref = *(it->data_);
      return ref; //?
    }
  }

  throw std::invalid_argument("SHIPS NOT FOUND");
}

const Ship &EscortService::find_ship(const std::string &name) const {
  for (auto it = ships_.begin(); it != ships_.end(); ++it) {
    if (it->key_ == name) {
      const Ship &ref = *(it->data_);
      return ref; //?
    }
  }

  throw std::invalid_argument("SHIPS NOT FOUND");
}

const Ship &EscortService::find_ship(const Point &point) const {
  for (auto it = ships_.begin(); it != ships_.end(); ++it) {
    const Point &ship_coords = it->data_->coords_;

    if (ship_coords == point) {
      const Ship &ref = *(it->data_);
      return ref; //?
    }
  }

  throw std::invalid_argument("SHIPS NOT FOUND");
}

void EscortService::move_ships(const double &time, const Point &radius_vector) {
  for (auto it = ships_.begin(); it != ships_.end(); ++it) {
    const Captain &captain = it->data_->captain_;

    if (commander_.full_name_ == captain.full_name_) {
      Point move_vector = radius_vector;
      move_vector *= speed_ * time;

      commander_ship_coords_ += move_vector;
      it->data_->coords_ = commander_ship_coords_;
      break;
    }
  }

  size_t ship_number = 1;

  for (auto it = ships_.begin(); it != ships_.end(); ++it) {
    const Captain &captain = it->data_->captain_;

    if (commander_.full_name_ == captain.full_name_) {
      continue;
    }

    Point move_vector = radius_vector;
    move_vector *= speed_ * (time_interval * ship_number + time);
    it->data_->coords_ += move_vector;
    ++ship_number;
  }

  distance_covered_ += speed_ * time;
}

void EscortService::set_commander(const std::string &full_name) {
  for (auto &elem : ships_) {
    if (elem.data_->captain_.full_name_ == full_name) {
      commander_.full_name_ = full_name;
      commander_.rank_ = elem.data_->captain_.rank_;
      commander_ship_ = elem.data_;
      return;
    }
  }

  throw std::invalid_argument("NO CAPTAINS FOUND");
}
